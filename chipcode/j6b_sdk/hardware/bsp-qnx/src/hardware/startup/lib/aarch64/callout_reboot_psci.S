#
# Copyright 2016, QNX Software Systems.
#
# Licensed under the Apache License, Version 2.0 (the "License"). You
# may not reproduce, modify or distribute this software except in
# compliance with the License. You may obtain a copy of the License
# at: http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" basis,
# WITHOUT WARRANTIES OF ANY KIND, either express or implied.
#
# This file may contain contributions from others, either as
# contributors under the License or as licensors under other terms.
# Please review this entire file for other proprietary rights or license
# notices, as well as the QNX Development Suite License Guide at
# http://licensing.qnx.com/license-guide/ for other information.
#
/*
 * requests PSCI:SYSTEM_RESET (0x84000009) to reset the system
 */

#include <aarch64/callout.ah>

CALLOUT_START(reboot_psci_hvc, 0, 0)
	tbz		w1, #0,do_reboot_hvc	// w1 == abnormal reboot flag
	ldurh	w2, [x0, #SYSPAGE_SYSTEM_PRIVATE] // offset to system_private
	add		x0, x0, x2			  // system_private address
	ldr		x2, [x0, #SP_PRIVATE_FLAGS]
	tst		x2, #SYSTEM_PRIVATE_FLAG_ABNORMAL_REBOOT
	beq		spin_hvc		// spin if ABNORMAL_REBOOT is NOT set

do_reboot_hvc:
	mov		x0,#0x0009
	movk	x0,#0x8400, lsl #16
	hvc		#0
	// spin in case something goes wrong with request
spin_hvc:
	b		spin_hvc
CALLOUT_END(reboot_psci_hvc)

CALLOUT_START(reboot_psci_smc, 0, 0)
	msr		daifset, #0xf		// disable system interrupts

	tbz		w1, #0, do_reboot_smc	// w1 == abnormal reboot flag
	ldurh	w2, [x0, #SYSPAGE_SYSTEM_PRIVATE] // offset to system_private
	add		x0, x0, x2			  // system_private address
	ldr		x2, [x0, #SP_PRIVATE_FLAGS]
	tst		x2, #SYSTEM_PRIVATE_FLAG_ABNORMAL_REBOOT
	beq		spin_smc		// spin if ABNORMAL_REBOOT is NOT set
	// smc for set panic reset_reason
	mov		x0, #0x0014
	movk		x0, #0x8200, lsl #16	// set fid
	mov		x1, #0x1		// set s_cmd
	mov		x2, #0x0002
	movk		x2, #0xdead, lsl #16	// set magic
	mov		x7, #0x0000
	movk		x7, #0xdead, lsl #16	// set SMC_CLIENT_ID
	smc		#0
do_reboot_smc:
	mov		x0,#0x0009
	movk	x0,#0x8400, lsl #16
	smc		#0
	// spin in case something goes wrong with request
spin_smc:
	b		spin_smc
CALLOUT_END(reboot_psci_smc)
