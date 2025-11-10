/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                     All rights reserved.
 ***************************************************************************/
#include <string.h>
#include <xtensa/xtutil.h>
#include <xtensa/xos.h>
#include <sys/time.h>
#include "hb_vdsp_log.h"
#include "hb_vdsp_common.h"
#include "hb_auto_test.h"

#ifdef CONFIG_STRESS_TEST

#define VDSP_STRESSTEST_CNT_MAX         (20000000)

#define STRESSTEST_THREAD_NAME    "stress"
#define STRESSTEST_THREAD_PRIO    7
static XosThread stresstest_thread_tcb;
static uint8_t stresstest_thread_stack[HB_THREAD_STACK_SIZE_1];

int32_t hb_stresstest_func(void * arg, int32_t unused)
{
	int32_t ret = 0;
	uint32_t vdspnum = xthal_get_prid();
	int32_t idx = 0;
	int64_t sum = 0;

	XosThreadStats stats[16];
	int32_t  count = 16;
	int32_t  i = 0;

	xos_thread_sleep_msec(6000);
	DSP_INFO("%s: vdsp%d entry!\n", __FUNCTION__, vdspnum, sum);

	while (hb_is_thread_stop() != 1) {
		for (idx=0, sum=0; idx<VDSP_STRESSTEST_CNT_MAX; ++idx) {
			sum += idx;

			if (0 == (idx % 1000000)) {
				xos_get_cpu_load(stats, &count, 0);
				DSP_INFO("vdsp%d  Thread    CPU Load\n", vdspnum);
				for (i = 0; i < count; i++) {
					if (stats[i].cpu_pct) {
						DSP_INFO("       %-8s   %d %%\n",
							stats[i].thread == XOS_THD_STATS_INTR ? "intr" : xos_thread_get_name(stats[i].thread),
							stats[i].cpu_pct);
					}
				}
				DSP_INFO("\n");
				if (hb_is_thread_stop()) {
					DSP_INFO("stress_stop for\n");
					break;
				}
			}
		}
		if (hb_is_thread_stop()) {
			DSP_INFO("stress_stop while\n");
			break;
		}
	}
	DSP_INFO("stress_stop out\n");

	return ret;
}

int32_t hb_stresstest_start(void)
{
	int32_t ret = 0;

#ifdef THREAD_STACK_CHECK
	(void)hb_enable_stack_track(stresstest_thread_stack, sizeof(stresstest_thread_stack)/sizeof(stresstest_thread_stack[0]));
#endif
	ret = xos_thread_create(&stresstest_thread_tcb, 0, hb_stresstest_func, 0, STRESSTEST_THREAD_NAME,
			stresstest_thread_stack, sizeof(stresstest_thread_stack)/sizeof(stresstest_thread_stack[0]),
			STRESSTEST_THREAD_PRIO, 0, 0);

	return ret;
}

#endif
