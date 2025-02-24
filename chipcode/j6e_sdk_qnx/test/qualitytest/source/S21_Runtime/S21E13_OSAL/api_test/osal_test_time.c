#include "osal.h"
#include "osal_test.h"

static osal_timer_t timer;
static int timer_cnt;
#define TEST_TIMER_INTERVAL_US 100000
#define TEST_TIMER_TIME_MS     1000
#define TEST_TIMER_CNT      7

static osal_timer_fn_ret_t osal_test_timer_fn(void *data)
{
	osal_timer_t *timer = (osal_timer_t *)data;
	uint32_t ret = OSAL_TIMER_NORESTART;


	if (timer_cnt++ <= TEST_TIMER_CNT)
		ret = osal_timer_restart(timer, TEST_TIMER_INTERVAL_US);
	else
		ret = OSAL_TIMER_NORESTART;

	osal_pr_info("%s green green timer_cnt:%d, ret:%d\n", __func__, timer_cnt, ret);
	return ret;
}

void test_osal_time(void)
{
	osal_time_t time;

	uint64_t ts_ns;
	ts_ns = osal_time_get_ns();
	osal_usleep(1000);
	osal_msleep(12);
	osal_udelay(111);
	osal_mdelay(11);
	memset(&time, 0, sizeof(time));
	osal_time_get(&time);
	CHECK_RESULT(1, time.tv_sec > 0, 0);
	osal_pr_info("mono time.tv_sec:%lld, time.tv_nsec:%llu, ts_ns:%lld\n", time.tv_sec, time.tv_nsec, ts_ns);

	ts_ns = osal_time_get_real_ns();
	osal_mdelay(11);
	osal_time_get_real(&time);
	osal_pr_info("real time.tv_sec:%lld, time.tv_nsec:%llu, ts_ns:%lld\n", time.tv_sec, time.tv_nsec, ts_ns);

	osal_timer_init(&timer, osal_test_timer_fn, &timer);
	osal_pr_info("start time, timeout :%d us\n", TEST_TIMER_INTERVAL_US);
	osal_timer_start(&timer, TEST_TIMER_INTERVAL_US);
	osal_msleep(TEST_TIMER_TIME_MS);
	osal_timer_stop(&timer);

	CHECK_RESULT(2, timer_cnt >= TEST_TIMER_CNT , 0)
}

