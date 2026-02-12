// Copyright (c) 2020-2024 by Cadence Design Systems Inc.  ALL RIGHTS RESERVED.
// These coded instructions, statements, and computer programs are the
// copyrighted works and confidential proprietary information of Cadence Design Systems Inc.
// They may not be modified, copied, reproduced, distributed, or disclosed to
// third parties in any manner, medium, or form, in whole or in part, without
// the prior written consent of Cadence Design Systems Inc.
//
// STL Version RJ-2025.5-STL.1

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	.global		__reset_hook
	.section	.ResetHandler.text
	.literal_position

__reset_hook:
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
