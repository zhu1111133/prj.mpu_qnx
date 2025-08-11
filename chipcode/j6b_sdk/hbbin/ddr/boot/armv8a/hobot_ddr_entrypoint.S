/*
 * Copyright (c) 2013-2022, ARM Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <boot/hb_tables_defs.h>
#include <generated/autoconf.h>

#define ENABLE_ASSERTIONS	1
/* Relocation codes */
#define	R_AARCH64_NONE		0
#define	R_AARCH64_RELATIVE	1027

	.global	ddr_entrypoint
	.global	fixup_gdt_reloc
	.global hb_ddr_get_module_addr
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
#if CONFIG_FVP
	adrp	x1, __STACK_END
	add	x1, x1, :lo12:__STACK_END
	mov	sp, x1
#endif
	stp	x1, x2, [sp,#-64]!
	stp	x3, x4, [sp,#16]
	stp	x6, x7, [sp,#32]
	str	x30, [sp,#48]

	adr	x0, ddr_inited
	ldr	x1, [x0]

	// 检查 x1 寄存器中的值
	cbnz x1, skip_global_init      // 如果 x1 为0，跳转到 zero_case 标签

	// x1 为0时执行的代码
	// 假设 ddr_inited 是一个全局变量，我们需要将其地址加载到一个寄存器，然后存储1到这个地址
	mov x1, #1
	str x1, [x0]           // 将 w2 的内容（1）存储到 x1 指向的地址（即 ddr_inited 的地址）

	ldr	x0, =ddr_entrypoint
	and	x0, x0, #~(PAGE_SIZE_MASK)
	adrp	x1, __DDR_START__
	add	x1, x1, :lo12:__DDR_START__
	adrp	x2, __DDR_END__
	add	x2, x2, :lo12:__DDR_END__
	sub	x1, x2, x1
	add	x1, x1, x0

	bl	fixup_gdt_reloc

	/* Initialize the bss section */
	ldr x0, =__bss_start
	ldr x1, =__bss_end
	sub x1, x1, x0
	bl arch_zero_block

skip_global_init:
	bl	hb_ddr_get_module_addr
	ldr	x30, [sp,#48]
	ldp	x6, x7, [sp,#32]
	ldp	x3, x4, [sp,#16]
	ldp	x1, x2, [sp],#64
	ret

	.type fixup_gdt_reloc, "function"
	.cfi_startproc
fixup_gdt_reloc:
	mov	x6, x0
	mov	x7, x1

	/*
	 * Calculate the offset based on return address in x30(LR).
	 * Assume that this function is called within a page at the start of
	 * fixup region.
	 */
	and	x2, x30, #~(PAGE_SIZE_MASK)
	subs	x0, x2, x6	/* Diff(S) = Current Address - Compiled Address */
	b.eq	3f		/* Diff(S) = 0. No relocation needed */

	adrp	x1, __GOT_START__
	add	x1, x1, :lo12:__GOT_START__
	adrp	x2, __GOT_END__
	add	x2, x2, :lo12:__GOT_END__

	/*
	 * GOT is an array of 64_bit addresses which must be fixed up as
	 * new_addr = old_addr + Diff(S).
	 * The new_addr is the address currently the binary is executing from
	 * and old_addr is the address at compile time.
	 */
1:	ldr	x3, [x1]

	/* Skip adding offset if address is < lower limit */
	cmp	x3, x6
	b.lo	2f

	/* Skip adding offset if address is > upper limit */
	cmp	x3, x7
	b.hi	2f
	add	x3, x3, x0
	str	x3, [x1]

2:	add	x1, x1, #8
	cmp	x1, x2
	b.lo	1b

	/* Starting dynamic relocations. Use adrp/adr to get RELA_START and END */
3:	adrp	x1, __RELA_START__
	add	x1, x1, :lo12:__RELA_START__
	adrp	x2, __RELA_END__
	add	x2, x2, :lo12:__RELA_END__

	/*
	 * According to ELF-64 specification, the RELA data structure is as
	 * follows:
	 *	typedef struct {
	 *		Elf64_Addr r_offset;
	 *		Elf64_Xword r_info;
	 *		Elf64_Sxword r_addend;
	 *	} Elf64_Rela;
	 *
	 * r_offset is address of reference
	 * r_info is symbol index and type of relocation (in this case
	 * code 1027 which corresponds to R_AARCH64_RELATIVE).
	 * r_addend is constant part of expression.
	 *
	 * Size of Elf64_Rela structure is 24 bytes.
	 */

	/* Skip R_AARCH64_NONE entry with code 0 */
1:	ldr	x3, [x1, #8]
	cbz	x3, 2f

#if ENABLE_ASSERTIONS
	/* Assert that the relocation type is R_AARCH64_RELATIVE */
	cmp	x3, #R_AARCH64_RELATIVE
	b.eq	300f
	mov 	x0, #0x0
	ret
#endif

300:
	ldr	x3, [x1]	/* r_offset */
	add	x3, x0, x3
	ldr	x4, [x1, #16]	/* r_addend */

	/* Skip adding offset if r_addend is < lower limit */
	cmp	x4, x6
	b.lo	2f

	/* Skip adding offset if r_addend entry is > upper limit */
	cmp	x4, x7
	b.hi	2f

	add	x4, x0, x4	/* Diff(S) + r_addend */
	str	x4, [x3]

2:	add	x1, x1, #24
	cmp	x1, x2
	b.lo	1b
4:
	ret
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
	str	x30, [sp,#-16]!
	adrp	x0, __TEXT_START__
	add	x0, x0, :lo12:__TEXT_START__
	adrp	x1, __DDR_END__
	add	x1, x1, :lo12:__DDR_END__
	sub	x1, x1, x0
	bl	dcache_clean_range
	ldr	x30, [sp],#16
	ret
	.cfi_endproc


	.type arch_zero_block, "function"
	.cfi_startproc
arch_zero_block:

	ubfx x2, x1, #0, #4
	cbnz x2, arch_zero_block_ret
	mov x3, x2
	add x0, x0, x1
arch_zero_block_loop:
	subs x1, x1, #16
	stp x2, x3, [x0, #-16]!
	b.ne arch_zero_block_loop
arch_zero_block_ret:
	mov x0, #0
	ret
	.cfi_endproc

/**
 * @brief clean specific address range data cache
 * @param addr start address
 * @param size address range in byte
 * @return
 * @note
 * @todo
 */
	.type dcache_clean_range, "function"
	.cfi_startproc
dcache_clean_range:
	add x1, x1, x0
	mrs x2, CTR_EL0
	ubfx x4, x2, #16, #4
	mov x3, #4
	lsl x3, x4, x3
	sub x4, x3, #1
	bic x4, x0, x4
dcache_clean_loop:
	dc cvac, x4
	add x4, x4, x3
	cmp x4, x1
	b.le dcache_clean_loop
	dsb ish
	isb
	ret
	.cfi_endproc

	runtime_start_add: .word 0
	page_align_size: .word 0

	.align 3
	ddr_inited: .quad 0