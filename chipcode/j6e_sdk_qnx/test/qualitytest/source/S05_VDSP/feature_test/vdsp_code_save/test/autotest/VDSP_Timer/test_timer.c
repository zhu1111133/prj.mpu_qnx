#include <time.h>
//#include <xtensa/xtutil.h>
#include <sys/time.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"

static void timer_cb1(void *arg)
{
	uint32_t *p = (uint32_t *)arg;

	*p = xos_get_ccount();
	DSP_INFO("timer_cb ccount=%ld\n", *p);
}

int32_t test_timer_get_time(void)
{
	uint32_t time_now;
	xos_thread_sleep(1000);
	time_now = xos_get_ccount();
    DSP_INFO("test_timer_case1 ccount = %u\n", time_now);
	return 0;
}

int32_t test_timer_set_time(void)
{
	uint32_t time_now;
    struct timeval tv;
    struct tm datetime;
    //set time 2023/11/28 24:00
    datetime.tm_year = 2023 - 1900;
    datetime.tm_mon = 11 - 1;
    datetime.tm_mday = 28;
    datetime.tm_hour = 0;
    datetime.tm_min = 0;
    datetime.tm_sec = 0;

    time_t time = mktime(&datetime);

	xos_thread_sleep(1000);
	time_now = xos_get_ccount();
    DSP_INFO("test_timer_case2 ccount = %u\n", time_now);
	return 0;
}


int32_t test_timer_change_period(void)
{
    static volatile uint32_t t2 = 0;
	uint64_t delta;
	uint32_t t1;
	int32_t i = 0;
	XosTimer timer1;
	int32_t ret;
	uint64_t count;

	xos_timer_init(&timer1);
	xos_thread_sleep(1000);

	t1 = xos_get_ccount();
    DSP_INFO("test_timer_case3to5 ccount1 = %u\n", t1);

	// Set a timer for the near future.
	ret = xos_timer_start(&timer1, 1000, XOS_TIMER_PERIODIC, timer_cb1, (void *)&t2);
	if (ret != XOS_OK) {
		return AUTOTC_RESULT_ERR;
	}
    count = xos_timer_get_period(&timer1);
	DSP_INFO("count is %llu\n", count);
    uint64_t period_in_ms = 2000;
    ret = xos_timer_set_period(&timer1, period_in_ms);
    count = xos_timer_get_period(&timer1);
	DSP_INFO("count is %llu\n", count);
    
    // Wait for timer expiry
	while (t2 == 0) {}
    t1 = xos_get_ccount();
    DSP_INFO("test_timer_case3to5 ccount2 = %u\n", t1);

    xos_thread_sleep(1000);
	ret = xos_timer_stop(&timer1);
	return ret;

}

int32_t test_timer_trigger(void)
{
	static volatile uint32_t t2 = 0;
	uint32_t delta;
	uint32_t t1;
	XosTimer timer1;
	int32_t ret;
    uint64_t count;

	xos_timer_init(&timer1);

	delta = 1000;
	xos_thread_sleep(1000);

	t1 = xos_get_ccount();
    DSP_INFO("test_timer_case6 ccount1 = %u\n", t1);

	// Set a timer for the near future.
	ret = xos_timer_start(&timer1, delta, 0, timer_cb1, (void *)&t2);
	if (ret != XOS_OK) {
		return AUTOTC_RESULT_ERR;
	}

    // Wait for timer expiry
	while (t2 == 0) {}
    t1 = xos_get_ccount();
    DSP_INFO("test_timer_case6 ccount2 = %u\n", t1);
    
	ret = xos_timer_stop(&timer1);
	DSP_INFO("timer ret is %d\n", ret);
	return ret;
}

int32_t test_timer_more_trigger(void)
{
	static volatile uint32_t t2, t3, t4 = 0;
	uint32_t delta;
	uint32_t t1;
	XosTimer timer1,timer2,timer3;
	int32_t ret;
    uint64_t count;

	xos_timer_init(&timer1);
    xos_timer_init(&timer2);
    xos_timer_init(&timer3);

	delta = 1000;
	xos_thread_sleep(1000);

	t1 = xos_get_ccount();
    DSP_INFO("test_timer_case6 ccount1 = %u\n", t1);

	// Set a timer for the near future.
	ret = xos_timer_start(&timer1, delta, 0, timer_cb1, (void *)&t2);
	if (ret != XOS_OK) {
		return AUTOTC_RESULT_ERR;
	}
    ret = xos_timer_start(&timer2, delta, 0, timer_cb1, (void *)&t3);
	if (ret != XOS_OK) {
		return AUTOTC_RESULT_ERR;
	}
    ret = xos_timer_start(&timer3, delta, 0, timer_cb1, (void *)&t4);
	if (ret != XOS_OK) {
		return AUTOTC_RESULT_ERR;
	}

    // Wait for timer expiry
	while (t2 == 0) {}
    while (t3 == 0) {}
    while (t4 == 0) {}
    t1 = xos_get_ccount();
    DSP_INFO("test_timer_case6 ccount2 = %u\n", t1);
    
	ret = xos_timer_stop(&timer1);
	ret = xos_timer_stop(&timer2);
	ret = xos_timer_stop(&timer3);
	DSP_INFO("timer ret is %d\n", ret);
	return ret;
}

int32_t test_timer_period_trigger(void)
{
	static volatile uint32_t t2 = 0;
	uint32_t delta;
	uint32_t t1;
	XosTimer timer1;
	int32_t ret;
    uint64_t count;

	xos_timer_init(&timer1);

	delta = 1000;
	xos_thread_sleep(1000);

	t1 = xos_get_ccount();
    DSP_INFO("test_timer_case6 ccount1 = %u\n", t1);

	// Set a timer for the near future.
	ret = xos_timer_start(&timer1, delta, 0, timer_cb1, (void *)&t2);
	if (ret != XOS_OK) {
		return AUTOTC_RESULT_ERR;
	}

	uint64_t period_in_ms = 2000;
    ret = xos_timer_set_period(&timer1, period_in_ms);
    count = xos_timer_get_period(&timer1);
	DSP_INFO("count is %llu\n", count);

    // Wait for timer expiry
	while (t2 == 0) {}
    t1 = xos_get_ccount();
    DSP_INFO("test_timer_case6 ccount2 = %u\n", t1);
    
	ret = xos_timer_stop(&timer1);
	DSP_INFO("timer ret is %d\n", ret);
	return ret;
}


int32_t test_timer_timestamp(void)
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
