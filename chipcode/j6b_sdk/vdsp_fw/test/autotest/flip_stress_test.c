/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <xtensa/xtutil.h>
#include <xtensa/hal.h>
#include <string.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"

struct flip_thread_arg {
	int32_t threadidx;
	rpmsg_handle * arg_handle_test;
	int32_t *arg_param;
};

#define THREAD_LOADING_SHOW_TIME		1
#define THREAD_NAME_LENGTH			32
#define FLIP_STRESSTEST_THREAD_NAME		"flipstress"
#define FLIP_STRESSTEST_THREAD_PRIO		6
#define FLIP_STRESSTEST_THREAD_MAXCNT		6
#define FLIP_STRESSTEST_THREAD_MAXLOADING	100
#define FLIP_STACK_SIZE				(XOS_STACK_MIN_SIZE + 1024 * 10)

static XosThread flipstresstest_thread_tcb[FLIP_STRESSTEST_THREAD_MAXCNT];
static uint8_t flipstresstest_thread_stack[FLIP_STRESSTEST_THREAD_MAXCNT][FLIP_STACK_SIZE];
static char flipthreadname[FLIP_STRESSTEST_THREAD_MAXCNT][THREAD_NAME_LENGTH];
static struct flip_thread_arg gfliparg[FLIP_STRESSTEST_THREAD_MAXCNT];
static XosSem	gflipsem;

int32_t hb_flipstresstest_func(void * arg, int32_t unused)
{
	int32_t ret = 0;
	//show loading
	int32_t idx = 0;
	XosThreadStats stats[16];
	int32_t  cpucount = 16;
	uint32_t count1, count2;
	//time & Hz
	uint64_t start_time_in_s = 0, current_time_in_s = 0, execute_time_in_s = 0;
	uint64_t timecnt = 0;
	//param
	struct flip_thread_arg *fliparg = arg;
	int32_t thdidx = fliparg->threadidx;
	rpmsg_handle *handle_test = fliparg->arg_handle_test;
	int32_t *param = fliparg->arg_param;
	int32_t itesttime = param[3];
	int32_t isleeptime = param[4];

	//sleeptime
	if (isleeptime > 96) { // // > 96 = loading no sleeptime
		isleeptime = 0;
	} else if (isleeptime > 93) { // 93 ~ 96 = loading 93
		isleeptime = 93;
	} else if (isleeptime >= 3) { // 3 ~ 93 = loading by sleeptime
		isleeptime /= 3;
	}
	if (isleeptime >= 10) {
		isleeptime -= 1;
	}

	start_time_in_s = xos_get_system_cycles()/DSP_FREQ;
	printf("%s-%d entry itesttime=%d start_time_in_s=%d.\n", __func__, thdidx, itesttime, start_time_in_s);
	count1 = XT_RSR_CCOUNT();
	while (execute_time_in_s <= itesttime && hb_is_thread_stop() != 1) {
		flip_ivp_test(handle_test, fliparg->arg_param);
		count2 = XT_RSR_CCOUNT();
		++timecnt;
		if ((count2 - count1) > (THREAD_LOADING_SHOW_TIME * DSP_FREQ)) {
			count1 = XT_RSR_CCOUNT();
			xos_get_cpu_load(stats, &cpucount, 0);
			DSP_INFO("vdsp%d  Thread         CPU Load\n", xthal_get_prid());
			for (idx = 0; idx < cpucount; idx++) {
				if (stats[idx].cpu_pct) {
					DSP_INFO("       %-13s  %d %%\n",
						stats[idx].thread == XOS_THD_STATS_INTR ? "intr" : xos_thread_get_name(stats[idx].thread),
						stats[idx].cpu_pct);
				}
			}
			if (execute_time_in_s > 0)
				DSP_INFO("flip run %d Hz.\n", timecnt / execute_time_in_s);
			DSP_INFO("\n");
		}

		if ( (isleeptime > 0) && ((timecnt % isleeptime) == 0)) {
			xos_thread_sleep_usec(1);
		}
		current_time_in_s = xos_get_system_cycles()/DSP_FREQ;
		execute_time_in_s = current_time_in_s - start_time_in_s;
	}

	printf("%s-%d exit.\n", __func__, thdidx);

	ret = xos_sem_put(&gflipsem);
	if (ret != XOS_OK) {
		return ret;
	}


	return ret;
}

int32_t flip_stress_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int32_t idx = 0;
	int32_t ithreadcnt = param[2];
	int32_t itesttime = param[3];
	int32_t isleeptime = param[4];

	DSP_INFO("%s param0 0x%x.\n", __func__, param[0]);
	DSP_INFO("%s param1 0x%x.\n", __func__, param[1]);
	DSP_INFO("%s param2 ithreadcnt %d.\n", __func__, param[2]);
	DSP_INFO("%s param3 itesttime %d.\n", __func__, param[3]);
	DSP_INFO("%s param4 iloading %d.\n", __func__, param[4]);

	if (isleeptime < 3 ) {
		isleeptime = 3;
	}

	if (isleeptime > FLIP_STRESSTEST_THREAD_MAXLOADING) {
		isleeptime = FLIP_STRESSTEST_THREAD_MAXLOADING;
	}

	// if (ithreadcnt < 1 ) {
	// 	ithreadcnt = 1;
	// }

	// if (ithreadcnt > FLIP_STRESSTEST_THREAD_MAXCNT) {
	// 	ithreadcnt = FLIP_STRESSTEST_THREAD_MAXCNT;
	// }

	// for (idx=0; idx < ithreadcnt; ++idx) {
	#ifdef THREAD_STACK_CHECK
		(void)hb_enable_stack_track(flipstresstest_thread_stack[idx], sizeof(flipstresstest_thread_stack[idx])/sizeof(flipstresstest_thread_stack[idx][0]));
	#endif
		gfliparg[idx].arg_handle_test = handle_test,
		gfliparg[idx].arg_param = param,
		gfliparg[idx].threadidx = idx;
		memset(flipthreadname[idx], '\0', sizeof(flipthreadname[idx]));
		snprintf(flipthreadname[idx], THREAD_NAME_LENGTH, "%s%d", FLIP_STRESSTEST_THREAD_NAME, idx);
		ret = xos_thread_create(&flipstresstest_thread_tcb[idx], 0, hb_flipstresstest_func, &gfliparg[idx], flipthreadname[idx],
				flipstresstest_thread_stack[idx], sizeof(flipstresstest_thread_stack[idx])/sizeof(flipstresstest_thread_stack[idx][0]),
				FLIP_STRESSTEST_THREAD_PRIO, 0, 0);
		DSP_INFO("%s %d %s.\n", __func__, idx, flipthreadname[idx]);
	// }
	ret = xos_sem_create(&gflipsem, 0, 0);
	DSP_INFO("%s-%d: xos_sem_create ret-%d\n", __func__, __LINE__, ret);
	if (ret != XOS_OK) {
		return ret;
	}
	ret = xos_sem_test(&gflipsem);
	DSP_INFO("%s-%d: xos_sem_test ret-%d\n", __func__, __LINE__, ret);

	ret = xos_sem_get(&gflipsem);
	DSP_INFO("%s-%d: xos_sem_get ret-%d\n", __func__, __LINE__, ret);
	if (ret != XOS_OK) {
		return ret;
	}
	return ret;
}
