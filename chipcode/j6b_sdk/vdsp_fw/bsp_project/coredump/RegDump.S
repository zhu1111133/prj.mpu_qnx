/*
 * RegBump.S
 *
 *  Created on: Nov 23, 2017
 *      Author: rangav
 */

 // Copyright (c) 2003-2016 Cadence Design Systems, Inc.
//
// Permission is hereby granted, free of charge, to any person obtaining
// a copy of this software and associated documentation files (the
// "Software"), to deal in the Software without restriction, including
// without limitation the rights to use, copy, modify, merge, publish,
// distribute, sublicense, and/or sell copies of the Software, and to
// permit persons to whom the Software is furnished to do so, subject to
// the following conditions:
//
// The above copyright notice and this permission notice shall be included
// in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
// EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
// MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
// IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
// CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
// TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
// SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
#include <xtensa/coreasm.h>
#include "xtos-internal.h"
/*
* Register structure:
*/
STRUCT_BEGIN
STRUCT_FIELD (long,4,RMCD_,TOP_MARK)
STRUCT_FIELD (long,4,RMCD_,SAR) /* save num of AR registers */
STRUCT_FIELD (long,4,RMCD_,PS)
#if XCHAL_HAVE_XEA2
STRUCT_FIELD (long,4,RMCD_,WINDOWSTART)
STRUCT_FIELD (long,4,RMCD_,WINDOWBASE)
STRUCT_FIELD (long,4,RMCD_,EPC1)
#elif XCHAL_HAVE_XEA3
STRUCT_FIELD (long,4,RMCD_,WB)
STRUCT_FIELD (long,4,RMCD_,EPC)
#endif
STRUCT_FIELD (long,4,RMCD_,EXCCAUSE)
STRUCT_FIELD (long,4,RMCD_,EXCVADDR)
#if XCHAL_HAVE_XEA2
STRUCT_FIELD (long,4,RMCD_,EXCSAVE1)
#endif
STRUCT_AFIELD(long,4,RMCD_,AREG, 64) /* address registers ar0..ar63 */
#define RMCD_AR(n) RMCD_AREG+((n)*4)
STRUCT_END(__aRMCD_Frame)
/* future use
#if XCHAL_HAVE_MAC16
STRUCT_FIELD (long,4,RMCD_,ACCLO)
STRUCT_FIELD (long,4,RMCD_,ACCHI)
// STRUCT_AFIELD(long,4,RMCD_,MR, 4)
#endif

#if XCHAL_HAVE_LOOPS
STRUCT_FIELD (long,4,RMCD_,LCOUNT)
STRUCT_FIELD (long,4,RMCD_,LBEG)
STRUCT_FIELD (long,4,RMCD_,LEND)
#endif */
#define RMCD_TOTALSIZE __aRMCD_Frame+32 /* 32 bytes for interrupted code's save areas under SP */
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define TEMP_REG DDR
#else
#define TEMP_REG MISC1
#endif
#if XCHAL_HAVE_XEA1
# error "This code does not work with XEA1"
#endif
//default to 1 kB stack for each level-N handling
#define my_STACK_SIZE 1024

//Modify the below if you want to save the registers in a custom location , you can have a
//custom section allocated to a custom address

.section .bss, "aw"
.align 16
.global __a_my_Stack

__a_my_Stack: .space my_STACK_SIZE

.text
.align 4
.global _RMCDump

 _RMCDump:

// Save a few registers so we can do some work:
	abi_entry
	wsr a2, TEMP_REG // save a2
	movi a2, __a_my_Stack // get ptr to save area
	s32i a0, a2, RMCD_AR(0)
	xsr a0, TEMP_REG
	s32i a0, a2, RMCD_AR(2)
	s32i a1, a2, RMCD_AR(1)
	s32i a3, a2, RMCD_AR(3)
	s32i a4, a2, RMCD_AR(4)

	rsr a4, PS
	s32i a4, a2, RMCD_PS
#if XCHAL_HAVE_XEA2
	movi a3, 0x10
#elif XCHAL_HAVE_XEA3
	movi a3, 0x8
#endif
	or 	a4,a4,a3
	xsr.ps		a4
#if XCHAL_HAVE_XEA2
	rsr a3, EPC1
#elif XCHAL_HAVE_XEA3
	rsr a3, EPC
#endif
	rsr a4, EXCCAUSE
#if XCHAL_HAVE_XEA2
	s32i a3, a2, RMCD_EPC1
#elif XCHAL_HAVE_XEA3
	s32i a3, a2, RMCD_EPC
#endif
	s32i a4, a2, RMCD_EXCCAUSE

	//Build top mark w/o literal load
	movi a3,0x5f
	addmi a3,a3,0x5f
	slli a0,a3,16
	add a0,a0,a3
	s32i a0, a2, RMCD_TOP_MARK
	// Save basic ISA state

#if !XCHAL_HAVE_XEA1
	rsr a3, EXCVADDR
	s32i a3, a2, RMCD_EXCVADDR
#endif
/* no need to save EXCSAVE1*/
	//rsr a4, EXCSAVE1
	//s32i a4, a2, RMCD_EXCSAVE1

// Save remainder of entire address register file (!):
	s32i a5, a2, RMCD_AR(5)
	s32i a6, a2, RMCD_AR(6)
	s32i a7, a2, RMCD_AR(7)

#ifdef __XTENSA_WINDOWED_ABI__

	movi a3, XCHAL_NUM_AREGS
	s32i a3, a2, RMCD_SAR
#if XCHAL_HAVE_XEA2
	rsr a3, WINDOWSTART
	rsr a4, WINDOWBASE
	s32i a3, a2, RMCD_WINDOWSTART
	s32i a4, a2, RMCD_WINDOWBASE
#elif XCHAL_HAVE_XEA3
	rsr a3, WB
	s32i a3, a2, RMCD_WB
	movi a7, 0xFFFF
	and a3, a3, a7
	xsr.wb a3
#endif
	movi a0, XCHAL_NUM_AREGS - 8 // how many saved so far
#endif


//#ifdef __XTENSA_WINDOWED_ABI__

//#endif

1: 	s32i a8, a2, RMCD_AR(8)
	s32i a9, a2, RMCD_AR(9)
	s32i a10, a2, RMCD_AR(10)
	s32i a11, a2, RMCD_AR(11)
	s32i a12, a2, RMCD_AR(12)
	s32i a13, a2, RMCD_AR(13)
	s32i a14, a2, RMCD_AR(14)
	s32i a15, a2, RMCD_AR(15)

#ifdef __XTENSA_WINDOWED_ABI__
	addi a8, a0, -8
	l32i a0, a2, RMCD_AR(0) // restore the a0 as it holds the return address
	addi a10, a2, 8*4
#if XCHAL_HAVE_XEA2
	rotw 2
#elif XCHAL_HAVE_XEA3
	rotw 1
#endif
	bnez a0, 1b // loop until done
	//addi a2, a2, -32
	l32i a0, a2, RMCD_AR(0) // restore the a0 as it holds the return address
#if XCHAL_HAVE_XEA2
	rotw 2
#elif XCHAL_HAVE_XEA3
	rotw 1
#endif

#endif /* __XTENSA_WINDOWED_ABI__ */

//restore key state to return
	l32i a3, a2, RMCD_PS
	wsr.ps a3
#if XCHAL_HAVE_XEA3
	l32i a3, a2, RMCD_WB
	wsr.wb a3
#endif

	//l32i a0, a2, RMCD_AR(0)
	l32i a1, a2, RMCD_AR(1)
    l32i a3, a2, RMCD_AR(3)
    l32i a4, a2, RMCD_AR(4)
    l32i a2, a2, RMCD_AR(2)

	retw
