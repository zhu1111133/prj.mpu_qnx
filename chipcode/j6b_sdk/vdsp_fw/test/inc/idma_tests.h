/*
 * Copyright (c) 2015 by Cadence Design Systems. ALL RIGHTS RESERVED.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */
#include <stdlib.h>
#include <xtensa/idma.h>
#include <xtensa/hal.h>
#include <xtensa/xtruntime.h>

#ifdef _XOS
#include <xtensa/xos.h>
#include <xtensa/xtutil.h>
#define printf      xt_printf
#endif

#ifdef LIBIDMA_USE_CHANNEL0
#define IDMA_CHANNEL (0U)
#endif
#ifdef LIBIDMA_USE_CHANNEL1
#define IDMA_CHANNEL (1U)
#endif

#if defined LIBIDMA_USE_CHANNEL0 || defined (LIBIDMA_USE_CHANNEL1)
#define LIBIDMA_USE_MULTICHANNEL
#define IDMA_CH_ARG            IDMA_CHANNEL,
#define IDMA_CH_ARG_SINGLE     IDMA_CHANNEL
#else
#define IDMA_CH_ARG
#define IDMA_CH_ARG_SINGLE
#endif

#define IDMA_DEBUG
#ifdef IDMA_DEBUG
#define DPRINT(fmt...)	do { printf(fmt);} while (0);
#else
#define DPRINT(fmt...)	do {} while (0);
#endif

#define DMA_ERR (-1)


//************** XOS STUFF *****************//
#ifdef _XOS
#define NUM_THREADS (1U)

#define STACK_SIZE       (0x400 + XCHAL_TOTAL_SA_SIZE)
#define TICK_CYCLES      (xos_get_clock_freq()/100)
#define TIMER_INTERVAL   (0x1423)

XosThread test_tcb;
char test_stack[STACK_SIZE];

int test(void* arg, int unused);

XosThread test_threads[NUM_THREADS];
char test_stacks[NUM_THREADS][STACK_SIZE];

int test_xos()
{
	int32_t ret;

	xos_set_clock_freq(XOS_CLOCK_FREQ);
	ret = xos_thread_create(&test_tcb,
							0,
							test,
							0,
							"test",
							test_stack,
							STACK_SIZE,
							7,
							0,
							0);
	xos_start(0);

	return -1; // should never get here
}
#endif
