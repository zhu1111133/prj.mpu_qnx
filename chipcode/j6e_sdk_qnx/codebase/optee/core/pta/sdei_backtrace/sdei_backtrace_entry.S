/*
 * Copyright (c) 2021, Horizon Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <arm64_macros.S>
#include <arm.h>
#include <asm.S>
#include <generated/asm-defines.h>
#include <keep.h>
#include <kernel/thread.h>
#include <sm/optee_smc.h>
#include <sm/teesmc_opteed.h>
#include <sm/teesmc_opteed_macros.h>

	.global	sdei_backtrace_entry
	.global	no_return_smc

.section .text

FUNC sdei_backtrace_entry , :
	bl __get_core_pos
	mov x2, x0
	mov x1, #0x1000
	madd x1, x1, x2, x1
	adr_l x0, backtrace_stack
	add x0, x0, x1
	mov sp, x0
	mov x0, x2
	b sdei_backtrace
END_FUNC sdei_backtrace_entry

FUNC no_return_smc , :
	smc #0
	/* SMC should not return */
	panic_at_smc_return
END_FUNC no_return_smc
