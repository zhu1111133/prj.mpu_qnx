/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                     All rights reserved.
 ***************************************************************************/
#include <time.h>
#include <sys/time.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"

static void timer_cb1(void *arg)
{
	uint32_t *p = (uint32_t *)arg;

	*p = xos_get_ccount();
}

int32_t timer_basic_tc(void)
{
	static volatile uint32_t t2;
	uint32_t delta;
	uint32_t t1;
	XosTimer timer1;
	int32_t ret;

	xos_timer_init(&timer1);

	delta = ((rand() % 50) + 1) * TICK_CYCLES * 10;
	t2 = 0;

	// Line up with a tick interval
	xos_thread_sleep(1000);

	t1 = xos_get_ccount();

	// Set a timer for the near future.
	ret = xos_timer_start(&timer1, delta, 0, timer_cb1, (void *)&t2);
	if (ret != XOS_OK) {
		return AUTOTC_RESULT_ERR;
	}

	// Wait for timer expiry
	while (t2 == 0) {}

	DSP_INFO("diff is %u, delta is %u\n", (unsigned int)(t2 - t1), (unsigned int)delta);
	if ((t2 - t1) - delta > TICK_CYCLES) {
		DSP_ERR("Timer basic test FAIL\n");
	} else {
		DSP_INFO("Timer basic test PASS\n");
	}

	ret = xos_timer_stop(&timer1);
	DSP_INFO("timer ret is %d\n", ret);
	return ret;
}

int32_t timer_period_tc(void)
{
	static volatile uint32_t t2;
	uint64_t delta;
	uint32_t t1;
	int32_t i = 0;
	XosTimer timer1;
	int32_t ret;
	uint64_t count;

	xos_timer_init(&timer1);

	delta = ((rand() % 50) + 1) * TICK_CYCLES * 10;
	t2 = 0;

	// Line up with a tick interval
	xos_thread_sleep(1000);

	t1 = xos_get_ccount();

	// Set a timer for the near future.
	ret = xos_timer_start(&timer1, delta, XOS_TIMER_PERIODIC, timer_cb1, (void *)&t2);
	if (ret != XOS_OK) {
		return AUTOTC_RESULT_ERR;
	}

	// Wait for timer expiry
	while (t2 == 0) {
		if (i == 0) {
			count = xos_timer_get_period(&timer1);
		}
		i++;
	}
	DSP_INFO("count is %llu,delta is %llu\n", count, delta);
	if (count != delta) {
		xos_timer_stop(&timer1);
		return AUTOTC_RESULT_ERR;
	}

	ret = xos_timer_stop(&timer1);

	return ret;
}

int32_t timer_period_change_tc()
{
	static volatile uint32_t t2;
	uint64_t delta;
	uint64_t deltachange;
	uint32_t t1;
	int32_t i = 0;
	XosTimer timer1;
	int32_t ret;
	uint64_t count;
	uint64_t countchange;

	xos_timer_init(&timer1);

	delta = ((rand() % 50) + 1) * TICK_CYCLES * 10;
	deltachange = delta + TICK_CYCLES * 30;
	t2 = 0;

	// Line up with a tick interval
	xos_thread_sleep(1000);

	t1 = xos_get_ccount();

	// Set a timer for the near future.
	ret = xos_timer_start(&timer1, delta, XOS_TIMER_PERIODIC, timer_cb1, (void *)&t2);
	if (ret != XOS_OK) {
		return AUTOTC_RESULT_ERR;
	}

	// Wait for timer expiry
	while (t2 == 0) {
		if (i == 0) {
			count = xos_timer_get_period(&timer1);
			xos_timer_set_period(&timer1, deltachange);
			xos_timer_restart(&timer1, deltachange);
			countchange = xos_timer_get_period(&timer1);
		}
		i++;
	}
	DSP_INFO("count is %llu,delta is %llu\n", count, delta);
	if (count != delta) {
		xos_timer_stop(&timer1);
		return AUTOTC_RESULT_ERR;
	}

	DSP_INFO("countchange is %llu,deltachange is %llu\n", countchange, deltachange);
	if (countchange != deltachange) {
		xos_timer_stop(&timer1);
		return AUTOTC_RESULT_ERR;
	}

	ret = xos_timer_stop(&timer1);

	return ret;
}

int32_t timestamp_tc(void)
{
	time_t tt;
	struct timeval tv;
	uint32_t count = 3;

	tv.tv_sec = 0;
	tv.tv_usec = 0;

	//settimeofday(&tv, 0);

	while (count--) {
		gettimeofday(&tv, 0);
		tt = time(0);

		DSP_INFO("tv -> %ld sec %ld usec, time() -> %ld\n", tv.tv_sec, tv.tv_usec, tt);
		DSP_INFO("ctime : %s\n", ctime(&tt));
		if (tt != tv.tv_sec) {
			DSP_INFO("WARNING: time() and gettimeofday() do not match.\n");
			return AUTOTC_RESULT_ERR;
		}

		xos_thread_sleep_msec(50);
	}

	return 0;
}
