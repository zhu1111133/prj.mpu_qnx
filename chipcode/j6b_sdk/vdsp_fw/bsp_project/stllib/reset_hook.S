// Copyright (c) 2020-2024 by Cadence Design Systems Inc.  ALL RIGHTS RESERVED.
// These coded instructions, statements, and computer programs are the
// copyrighted works and confidential proprietary information of Cadence Design Systems Inc.
// They may not be modified, copied, reproduced, distributed, or disclosed to
// third parties in any manner, medium, or form, in whole or in part, without
// the prior written consent of Cadence Design Systems Inc.
//
// STL Version RJ-2025.5-STL.1

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#include <xtensa/hal.h>
	.global		__reset_hook
	.section	.ResetHandler.text
	.literal_position

__reset_hook:
#if XCHAL_HAVE_XEA2
    movi    a12, PS_UM | PS_INTLEVEL(0xF)
    xsr.ps  a12
#endif
    rsync

#if XCHAL_USE_MEMCTL
    // Enable caches
    movi    a13, 0x00FFFF00
    xsr.memctl a13
#endif

// Save a0 (return address) before calling other functions.
// There is no stack so save in a register. We know that the
// functions being called do not use a12-a15.
// NOTE: -mlongcalls will convert to callx0 if required.
// NOTE: Not checking the return values for the following
// calls. A real system will need to check them.

    mov     a14, a0
    call0   xtos_init_localmem
    call0   xtos_init_cachemem
    mov     a0, a14

#if XCHAL_USE_MEMCTL
    // Restore original value
    xsr.memctl a13
#endif

#if XCHAL_HAVE_XEA2
    // Restore original PS
    xsr.ps  a12
#endif
	wsr.excvaddr	a0
	rsr.excvaddr	a2
	beq		a0, a2, 1f
	movi		a2, STL_POC_FAIL
	jx		a2
	ill		// forces illegal inst exception if J doesn't jump
1:
	movi		a2, xtstl_poc_wrapper
	callx0		a2
	movi        a6, 0x50415353
	bne         a6, a3, POC_FAIL

// User's desired reset_hook code goes here.

	rsr.excvaddr	a0
	ret

POC_FAIL:
    movi        a2, POC_FAIL_EXIT
    jx a2
    ill

    .section .text
    .literal_position
	.begin	no-schedule
   	.align	4
POC_FAIL_EXIT:
	movi	a2, 2
      	rsr.prid a3
	slli 	a3, a3, 4
	movi 	a7, 240
	and 	a3, a3, a7
	or 	a2, a2, a3
	movi 	    a4, _reftb_exit_location
	l32i 	    a5, a4, 0
	movi 	    a4, 0xd
	s32i 	    a4, a5, 0
	memw
	s32i 	    a2, a5, 0
	memw
	j .
	.end 	no-schedule
#endif
