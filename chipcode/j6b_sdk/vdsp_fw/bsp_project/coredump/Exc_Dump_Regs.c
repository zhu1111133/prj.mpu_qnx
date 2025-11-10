/*
 * Exc_Dump_Regs.c
 *
 *  Created on: Feb 2, 2018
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
#include <stdio.h>
#include <xtensa/xos.h>
#include "hb_vdsp_log.h"

#define OFFSET_SAR 1
#define OFFSET_PS 2

#if XCHAL_HAVE_XEA2
#define OFFSET_WINDOWSTART 3
#define OFFSET_WINDOWBASE 4
#define OFFSET_AR_REGS 9
#elif XCHAL_HAVE_XEA3
#define OFFSET_WB 3
#define OFFSET_AR_REGS 7
#endif
//#define OFFSET_WINDOWBASE 4

//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern unsigned int __a_my_Stack[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern void _RMCDump();

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
unsigned int InOrder_Dump_regs[64 +3];// to hold re-ordered AR's ( max 64 ) + Windowbase + Windowstart + ps //if only 32 AR's , then these 3 register values are stored immediately after 32 AR regs

//below function re-orders the AR registers as per the Windowbase plus also saves the Windowbase, Windowstart and PS for convenience
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int reorder_AR_regs(unsigned int *inbuf, unsigned int *outbuf )
{
	unsigned i;
#if XCHAL_HAVE_XEA2
	unsigned short windowbase, windowstart, num_AR_regs;
#elif XCHAL_HAVE_XEA3
	unsigned  num_AR_regs, WB, WBP;
#endif
	unsigned int ps;
	unsigned int *top_of_ARregs_ptr;
	unsigned int *dst_end_ptr, *curr_dst_ptr;

	//top_of_dump_ptr = (unsigned int *)__a_my_Stack;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	num_AR_regs = *(inbuf + OFFSET_SAR);
	ps = *(inbuf + OFFSET_PS);

#if XCHAL_HAVE_XEA2
	windowbase = *(inbuf + OFFSET_WINDOWBASE);
	windowstart = *(inbuf + OFFSET_WINDOWSTART);
	top_of_ARregs_ptr = (unsigned int *)(inbuf + OFFSET_AR_REGS);
	if ( (8==windowbase) && (32==num_AR_regs))
		windowbase = 0;

	if ( (16==windowbase) && (64==num_AR_regs))
			windowbase = 0;
#elif XCHAL_HAVE_XEA3
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	WB = (*(inbuf + OFFSET_WB));
	WBP = WB & 7U;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	top_of_ARregs_ptr = (unsigned int *)(inbuf + OFFSET_AR_REGS);
#endif
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	dst_end_ptr = (unsigned int *)(outbuf + num_AR_regs);
#if XCHAL_HAVE_XEA2
	curr_dst_ptr = (unsigned int *)(outbuf + windowbase *4);
#elif XCHAL_HAVE_XEA3
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	curr_dst_ptr = (unsigned int *)(outbuf + WBP * 8);
#endif

	for(i=0; i<num_AR_regs; i++) {
		*curr_dst_ptr++ = *top_of_ARregs_ptr++;
		if(curr_dst_ptr == dst_end_ptr)
			curr_dst_ptr = outbuf;
	}
	curr_dst_ptr = dst_end_ptr;
	*curr_dst_ptr++ = ps;
#if XCHAL_HAVE_XEA2
	*curr_dst_ptr++ = windowstart;
	*curr_dst_ptr = windowbase;
#elif XCHAL_HAVE_XEA3
	*curr_dst_ptr++ = WB;
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	return num_AR_regs;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
void Exc_Dump_Regs(void)
{
	int num_ARegs;
	short i;
	uint32_t ps;

	_RMCDump();

	num_ARegs = reorder_AR_regs((unsigned int *)__a_my_Stack, InOrder_Dump_regs);

	for (i=0;i<num_ARegs;i++)
		DSP_ERR(" set $ar%d = 0x%x\n ", i ,InOrder_Dump_regs[i] );

	DSP_ERR(" set $ps = 0x%x\n ",InOrder_Dump_regs[i++] );
#if XCHAL_HAVE_XEA2
	DSP_ERR(" set $windowstart = 0x%x\n ",InOrder_Dump_regs[i++] );
	DSP_ERR(" set $windowbase = 0x%x\n ",InOrder_Dump_regs[i] );
#elif XCHAL_HAVE_XEA3
	DSP_ERR(" set $wb = 0x%x\n ",InOrder_Dump_regs[i] );
#endif
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	DSP_ERR(" set $pc = 0x%x\n ", (unsigned int)&_RMCDump + 3);

	xos_preemption_disable();
	ps = xos_disable_interrupts();

	// The following func call causes xt-gdb coredump bt incomplete
	// XT_WAITI(5);
	while(1);
}

