/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                     All rights reserved.
 ***************************************************************************/
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"

#define XTUTIL_NO_OVERRIDE (1U)
#define COUNT (500U)

static int32_t cycle_check()
{
	// Test is over, read system cycle count now to avoid adding any subsequent
	// cycles to the test data.
	volatile uint64_t xsc = xos_system_cycles;
	XosThreadStats stats[16];
	uint64_t cycle_count = 0;
	int32_t  count = 16;
	int32_t  i;
	int32_t  ret;
	uint32_t pct_val;

	ret = xos_get_cpu_load(stats, &count, 0);
	if (ret != XOS_OK) {
		xos_thread_sleep_msec(6);
		ret = xos_get_cpu_load(stats, &count, 0);
		DSP_ERR("xos_get_cpu_load retry ret-%d.\n", ret);
	}

	DSP_INFO("  Thread          CPU Load    Cycles\n");
	for (i = 0; i < count; i++) {
		DSP_INFO(" %-16s   %2.2d %%    %8u\n",
			stats[i].thread == XOS_THD_STATS_INTR ? "intr" : xos_thread_get_name(stats[i].thread),
			stats[i].cpu_pct,
			(uint32_t)stats[i].cycle_count);
		cycle_count += stats[i].cycle_count;
	}

	if (cycle_count > xsc) {
		// DSP_INFO("ERROR: cycle count from stats exceeds cycle count from timer\n");
	}

	DSP_INFO("Total cycles from stats counters = %u\n", (uint32_t) cycle_count);
	DSP_INFO("Total cycles from timer counters = %u\n", (uint32_t) xsc);
	DSP_INFO("(delta = %u)\n", (uint32_t) xsc - (uint32_t) cycle_count);

	// Don't want to use floating point math or print functions.
	pct_val = (uint32_t) ((cycle_count * 10000) / xsc);
	DSP_INFO("Accounted for %2.2d.%2.2d%%\n", pct_val / 100, pct_val % 100);

	ret = xos_thread_get_stats(XOS_THD_STATS_IDLE, &stats[0]);
	if (ret != XOS_OK) {
		DSP_ERR("Error calling xos_thread_get_stats() for idle thread\n");
	}

	return ret;
}

int32_t cpuload_tc()
{
	int32_t ret;

	ret  = cycle_check();

	return ret;
}
