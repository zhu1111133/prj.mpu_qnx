/*
 * Copyright (c) 2013-2022, ARM Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <boot/hb_tables_defs.h>

#define ENABLE_ASSERTIONS	1

/* Relocation codes */
#define R_ARM_RELATIVE 	23

#define PAGE_START_MASK		~(PAGE_SIZE_MASK)

	.global	ddr_entrypoint
	.global	fixup_gdt_reloc
	.global hb_ddr_get_module_addr
	.global dcache_invalidate_range
	.global ddr_inited

	/* -----------------------------------------------------
	 * ddr_entrypoint() is the cold boot entrypoint,
	 * executed only by the primary cpu.
	 * -----------------------------------------------------
	 */
ddr_entrypoint:
	/*
	 * ------------------------------------------------------------
	 * If PIE is enabled fixup the Global descriptor Table only
	 * once during primary core cold boot path.
	 *
	 * Compile time base address, required for fixup, is calculated
	 * using "ddr_entrypoint" label present within first page.
	 * ------------------------------------------------------------
	 */

	push	{r1-r4, r6, r7, lr}

	adr	r0, ddr_inited		// r0 = &ddr_inited
	ldr	r1, [r0]		// r1 = ddr_inited

	cmp	r1, #0			// compare r1 if is 0
	bne	skip_global_init	// if not 0, jump

	mov	r1, #1
	str	r1, [r0]		// ddr_inited = 1

	ldr	r0, =ddr_entrypoint
	ldr	r1, =PAGE_START_MASK
	and	r0, r0, r1
	ldr	r1, =__DDR_START__
	ldr 	r2, =__DDR_END__
	sub	r1, r2, r1
	add	r1, r1, r0
	#if !defined(CONFIG_EDA) || defined(CONFIG_QEMU)
	bl	fixup_gdt_reloc
	#endif

	ldr	r0, =__bss_start
	ldr	r1, =__bss_end
	sub	r1, r1, r0
	bl	arch_zero_block

skip_global_init:
	bl	hb_ddr_get_module_addr
	pop	{r1-r4, r6, r7, lr}
	bx	lr

/* ---------------------------------------------------------------------------
 * Helper to fixup Global Descriptor table (GDT) and dynamic relocations
 * (.rel.dyn) at runtime.
 *
 * This function is meant to be used when the firmware is compiled with -fpie
 * and linked with -pie options. We rely on the linker script exporting
 * appropriate markers for start and end of the section. For GOT, we
 * expect __GOT_START__ and __GOT_END__. Similarly for .rela.dyn, we expect
 * __RELA_START__ and __RELA_END__.
 *
 * The function takes the limits of the memory to apply fixups to as
 * arguments (which is usually the limits of the relocable DDR image).
 *   r0 -  the start of the fixup region
 *   r1 -  the limit of the fixup region
 * These addresses have to be 4KB page aligned.
 * ---------------------------------------------------------------------------
 */
	.type fixup_gdt_reloc, "function"
	.cfi_startproc
fixup_gdt_reloc:
	mov	r6, r0
	mov	r7, r1

	/*
	 * Calculate the offset based on return address in lr.
	 * Assume that this function is called within a page at the start of
	 * fixup region.
	 */
	ldr	r1, =PAGE_START_MASK
	and	r2, lr, r1
	subs	r0, r2, r6	/* Diff(S) = Current Address - Compiled Address */
	beq	3f		/* Diff(S) = 0. No relocation needed */

	ldr	r1, =__GOT_START__
	add	r1, r1, r0
	ldr	r2, =__GOT_END__
	add	r2, r2, r0

	/*
	 * GOT is an array of 32_bit addresses which must be fixed up as
	 * new_addr = old_addr + Diff(S).
	 * The new_addr is the address currently the binary is executing from
	 * and old_addr is the address at compile time.
	 */
1:	ldr	r3, [r1]

	/* Skip adding offset if address is < lower limit */
	cmp	r3, r6
	blo	2f

	/* Skip adding offset if address is > upper limit */
	cmp	r3, r7
	bhi	2f
	add	r3, r3, r0
	str	r3, [r1]

2:	add	r1, r1, #4
	cmp	r1, r2
	blo	1b

	/* Starting dynamic relocations. Use ldr to get RELA_START and END */
3:	ldr	r1, =__RELA_START__
	add	r1, r1, r0
	ldr	r2, =__RELA_END__
	add	r2, r2, r0

	/*
	 * According to ELF-32 specification, the RELA data structure is as
	 * follows:
	 *	typedef struct {
	 *		Elf32_Addr r_offset;
	 *		Elf32_Xword r_info;
	 *	} Elf32_Rela;
	 *
	 * r_offset is address of reference
	 * r_info is symbol index and type of relocation (in this case
	 * code 23  which corresponds to R_ARM_RELATIVE).
	 *
	 * Size of Elf32_Rela structure is 8 bytes.
	 */

	/* Skip R_ARM_NONE entry with code 0 */
1:	ldr	r3, [r1, #4]
	ands	r3, r3, #0xff
	beq	2f

#if ENABLE_ASSERTIONS
	/* Assert that the relocation type is R_ARM_RELATIVE */
	cmp	r3, #R_ARM_RELATIVE
	beq	300f
	mov 	r0, #0x0
	bx	lr
#endif
300:
	ldr	r3, [r1]	/* r_offset */
	add	r3, r0, r3	/* Diff(S) + r_offset */
	ldr 	r4, [r3]

	/* Skip adding offset if address is < lower limit */
	cmp	r4, r6
	blo	2f

	/* Skip adding offset if address is > upper limit */
	cmp	r4, r7
	bhi	2f

	add 	r4, r0, r4
	str	r4, [r3]

2:	add	r1, r1, #8
	cmp	r1, r2
	blo	1b
	bx	lr
	.cfi_endproc

/* -------------------------------------------------------------
 * Invalidate the RW memory used by the DDR image. This
 * includes the data and NOBITS sections. This is done to
 * safeguard against possible corruption of this memory by
 * dirty cache lines in a system cache as a result of use by
 * an earlier boot loader stage. If PIE is enabled however,
 * RO sections including the GOT may be modified during
 * pie fixup. Therefore, to be on the safe side, invalidate
 * the entire image region if PIE is enabled.
 * -------------------------------------------------------------
 */
	.type fixup_gdt_reloc, "function"
	.cfi_startproc
invalid_dcache:
	push	{lr}
	ldr	r0, =__TEXT_START__
	ldr	r1, =__DDR_END__
	sub	r1, r1, r0
	bl	dcache_invalidate_range
	pop	{lr}
	bx	lr
	.cfi_endproc

	ddr_inited: .word 0
