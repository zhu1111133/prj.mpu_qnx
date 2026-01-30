/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                     All rights reserved.
 ***************************************************************************/
#include <string.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"

#define NUM_THREADS  (3U)
#define REP_COUNT    (50)

/*
 * Below is Xosthread realated value
 * value/range:see xos_thread.h
 * Attention:None
*/
static XosThread test_thread;
static uint8_t test_stacks[STACK_SIZE];
static char* t_names = "THREADXX";
static XosThread test_threads[NUM_THREADS];
static uint8_t p_test_stacks[NUM_THREADS][STACK_SIZE];
static char *p_names[] = {
	"THREAD1",
	"THREAD2",
	"THREAD3",
};

/*
 *  Below is XosSem realated value
 *  value/range:see xos_semphore.h
 *  Attention:None
 */
static XosSem test_sem_1;
static const char *g_name;

static int32_t tc_func(void *arg, int32_t unused)
{
	uint32_t cnt  = 0;

	cnt++;
	g_name = xos_thread_get_name(xos_thread_id());
	return cnt;
}

int32_t thread_basic_tc()
{
	int32_t ret;
	int32_t val;
	uint32_t cnt = 0;

	ret = xos_thread_create(&test_thread,
							0,
							tc_func,
							&cnt,
							t_names,
							test_stacks,
							STACK_SIZE,
							1,
							0,
							0);
	if (ret != XOS_OK) {
		return ret;
	}

	ret = xos_thread_join(&test_thread, &val);
	if (ret != XOS_OK) {
		return ret;
	}

	ret = xos_thread_delete(&test_thread);
	if (ret != XOS_OK) {
		return ret;
	}

	return ret;
}

static int32_t sem_get_func(void *arg, int32_t unused)
{
	uint32_t * pval = (uint32_t *)arg; // Result storage
	uint32_t cnt  = 0;
	//char buf[64];
	int32_t ret;

	while (cnt < REP_COUNT && hb_is_thread_stop() != 1) {
		ret = xos_sem_get(&test_sem_1);

		if (ret != 0) {
			return cnt;
		}

		cnt++;
		*pval = cnt;
	}

	return cnt;
}

int32_t thread_priority_tc()
{
	uint32_t total = 0;
	uint32_t cnt[3];
	int32_t old_pri, new_pri_1, new_pri_2;
	int32_t ret;
	int32_t val;
	int32_t i;

	ret = xos_sem_create(&test_sem_1, XOS_SEM_WAIT_PRIORITY, 0);

	cnt[0] = cnt[1] = cnt[2] = 0;

	for (i = 0; i < 3; i++) {
		ret = xos_thread_create(&test_threads[i],
								0,
								sem_get_func,
								&cnt[i],
								p_names[i],
								p_test_stacks[i],
								STACK_SIZE,
								1,
								0,
								0);
		if (ret) {
			return ret;
		}
	}

	// Do some number with this thread at higher priority
	for (i = 0; i < REP_COUNT; i++) {
		xos_sem_put(&test_sem_1);
	}

	// Now lower the priority to be the same as the get threads
	old_pri = xos_thread_get_priority(XOS_THREAD_SELF);
	xos_thread_set_priority(XOS_THREAD_SELF, 2);
	new_pri_1 = xos_thread_get_priority(XOS_THREAD_SELF);


	for (i = 0; i < (2 * REP_COUNT); i++) {
		xos_sem_put(&test_sem_1);
		xos_thread_yield();
	}

	for (i = 0; i < 3; i++) {
		ret = xos_thread_join(&test_threads[i], &val);
		if (ret) {
			return ret;
		}
		total += val;
	}

	if (cnt[0] + cnt[1] + cnt[2] != total) {
		return 1;
	}
	if (total != 3 * REP_COUNT) {
		return 1;
	}

	//xos_list_threads();
	xos_thread_set_priority(XOS_THREAD_SELF, old_pri);
	new_pri_2 = xos_thread_get_priority(XOS_THREAD_SELF);

	for (i = 0; i < 3; i++) {
		xos_thread_delete(&test_threads[i]);
	}

	if(new_pri_1 != 2) {
		return AUTOTC_RESULT_ERR;
	}
	if(old_pri != new_pri_2) {
		return AUTOTC_RESULT_ERR;
	}

	return 0;
}

int32_t thread_state_tc()
{
	uint32_t total = 0;
	uint32_t cnt[3];
	int32_t  ret;
	int32_t  val;
	int32_t  i;

	ret = xos_sem_create(&test_sem_1, XOS_SEM_WAIT_PRIORITY, 0);

	cnt[0] = cnt[1] = cnt[2] = 0;

	for (i = 0; i < 3; i++) {
		ret = xos_thread_create(&test_threads[i],
								0,
								sem_get_func,
								&cnt[i],
								p_names[i],
								p_test_stacks[i],
								STACK_SIZE,
								1,
								0,
								0);
		if (ret) {
			return ret;
		}
	}

	// Do some number with this thread at higher priority
	for (i = 0; i < REP_COUNT; i++) {
		xos_sem_put(&test_sem_1);
	}

	for (i = 0; i < (2 * REP_COUNT); i++) {
		xos_sem_put(&test_sem_1);
		xos_thread_yield();
	}

	for (i = 0; i < 3; i++) {
		ret = xos_thread_join(&test_threads[i], &val);
		if (ret) {
			return ret;
		}
		total += val;
	}

	if (cnt[0] + cnt[1] + cnt[2] != total) {
		return 1;
	}
	if (total != 3 * REP_COUNT) {
		return 1;
	}

	for (i = 0; i < 3; i++) {
		if (xos_thread_get_state(&test_threads[i]) != XOS_THREAD_STATE_EXITED) {
			DSP_ERR("thread state error\n");
			return AUTOTC_RESULT_ERR;
		}
	}

	for (i = 0; i < 3; i++) {
		xos_thread_delete(&test_threads[i]);
	}

	return 0;
}

int32_t thread_id_tc()
{
	int32_t  ret;
	int32_t  val;
	uint32_t cnt = 0;

	ret = xos_thread_create(&test_thread,
							0,
							tc_func,
							&cnt,
							t_names,
							test_stacks,
							STACK_SIZE,
							1,
							0,
							0);
	if (ret != XOS_OK) {
		return ret;
	}

	ret = xos_thread_join(&test_thread, &val);
	if (ret != XOS_OK) {
		return ret;
	}

	ret = xos_thread_delete(&test_thread);
	if (ret != XOS_OK) {
		return ret;
	}

	if (strcmp(t_names, g_name) != 0) {
		DSP_ERR("g_name is %s\n", g_name);
		return AUTOTC_RESULT_ERR;
	}

	return ret;
}

int32_t thread_sleep_tc()
{
	int32_t  ret= xos_thread_sleep_msec(2000);

	return ret;
}

int32_t thread_clkfreq_tc(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	uint32_t clkfreq = xos_get_clock_freq();
	uint32_t target_clkfreq = param[0];

	DSP_INFO("xos_get_clock_freq %d, target clock freq: %d.\n", clkfreq, target_clkfreq);
	if (clkfreq != target_clkfreq) {
		ret = -1;
	}
	return ret;
}


int32_t xos_interrupt_test(void)
{
	int32_t ret = 0;
	uint32_t oldlevel = xos_get_int_pri_level();
	uint32_t newlevel = oldlevel + 1;

	DSP_ERR("xos_get_int_pri_level oldlevel %d newlevel %d.\n", oldlevel, newlevel);
	ret = xos_set_int_pri_level(newlevel);
	DSP_ERR("xos_set_int_pri_level ret %d.\n", ret);
	if (ret == oldlevel) {
		ret = xos_get_int_pri_level();
		DSP_ERR("xos_get_int_pri_level ret %d.\n", ret);
		if (ret == newlevel) {
			//must restore, Otherwise Can't kick the wwdt
			xos_restore_int_pri_level(oldlevel);
			ret = 0;
		} else {
			ret = -1;
		}
	} else {
		ret = -1;
	}

	return ret;
}
