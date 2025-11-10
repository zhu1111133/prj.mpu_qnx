/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright 2023 Horizon Robotics Co., Ltd
 */

#include <config.h>
#include <asm/macro.h>

.align 8
.global boot_start_addr
boot_start_addr:
	.space 64
.global config_dtb_addr
config_dtb_addr:
    .space 64

/*
 * Routine: save_boot_params (called after reset from start.S)
 */

.global save_boot_params
save_boot_params:
    adr x1, config_dtb_addr
    str x0, [x1]
	adr	x0, boot_start_addr
	adr x1, _start
	str	x1, [x0]
#if defined(CONFIG_HOBOT_J6B)
#if defined(CONFIG_SPL_BUILD)
	mrs x6, sctlr_el3
	bic x6, x6, #(1 << 19)    /* clear WXN to enable MMU in Secure-EL3 */
	msr sctlr_el3, x6
	dsb sy
	isb
#endif
#endif

	/* Returns */
	b save_boot_params_ret

.global lowlevel_init
lowlevel_init:
	mov	x29, lr			/* Save LR */
#if defined(CONFIG_HOBOT_SWITCH_TO_EL2)
	/*
	 * All CPU will enter EL2.
	 */
	adr	x4, lowlevel_in_el2
	ldr	x5, =ES_TO_AARCH64
	bl	armv8_switch_to_el2
lowlevel_in_el2:
#endif

	mov	lr, x29			/* Restore LR */
	ret
