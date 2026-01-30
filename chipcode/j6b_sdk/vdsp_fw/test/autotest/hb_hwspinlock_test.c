/*************************************************************************
 *					 COPYRIGHT NOTICE
 *			Copyright (C) 2020-2024, Horizon Robotics Co., Ltd.
 *					All rights reserved.
 *************************************************************************/
#include <string.h>
#include <stdlib.h>
#include <xtensa/xtutil.h>
#include <xtensa/xos.h>
#include <xtensa/xos.h>
#include <xtensa/xtutil.h>
#include <xtensa/xos_common.h>

#include "hb_vdsp_log.h"
#include "ipcf_hal_errno.h"
#include "hb_rpmsg_interface.h"
#include "hb_auto_test.h"
#include "hb_vdsp_common.h"
#include "hwlock_test/comm_test.h"
#include "../../bsp_project/driver/hwspinlock/common/hb_hwspinlock.h"
#include "../../bsp_project/driver/hwspinlock/common/hwspinlock_hardware.h"

#define FAIL(x) {fprintf(stderr, "%s:%d Failure\n", x, __LINE__); return -1;}
#define SUSS(x) {fprintf(stdout, "%s:%d Success\n", x, __LINE__);}

#define ASSERT_EQ(f, a, b) \
	if ((a) == (b)) \
		SUSS(f) \
	else \
		FAIL(f)

#define ASSERT_LE(f, a, b) \
	if ((a) < (b)) \
		SUSS(f) \
	else \
		FAIL(f)

#define HWLOCK_VDSP_API_TEST			(1)
#define HWLOCK_VDSP_SCEN_TEST			(2)
#define HWLOCK_VDSP_GETKY_INCREASE_TEST		(3)
#define HWLOCK_VDSP_RESET_TEST			(4)
#define TEST_SLEEP_1US				(1u)//us
#define TEST_SLEEP_10US				(10u)//us
#define TEST_SLEEP_100US			(100u)//us
#define TEST_SLEEP_1MS				(1u)//ms
#define TEST_SLEEP_5MS				(5u)//ms
#define HWLOCK_THREAD_PRIO    			(8)
#define HWLOCK_THREAD_NUM    			(2)
#define APP_START_TASK_STK_SIZE (XOS_STACK_MIN_SIZE + 0x2000)
#define test_info(fmt, ...)	printf("vdsp-hwlock-test: %s()[%d] info: "fmt, __func__, __LINE__, ##__VA_ARGS__)

struct th_arg_t {
	uint32_t lock_id;
	int32_t Is_Enable;
	XosThread tid;
};

static uint8_t hwlock_stack[HWLOCK_THREAD_NUM][APP_START_TASK_STK_SIZE];
static struct th_arg_t thread_arg[HWLOCK_THREAD_NUM];

static int32_t hwlock_thread(void *arg, int32_t wake_value)
{
	int32_t ret = 0;
	struct th_arg_t *pth_arg = (struct th_arg_t *)arg;
	uint32_t timeout = 100u;
	uint32_t lock_cnt = 0u;

	if (pth_arg == NULL) {
		return NULL;
	}

	while (pth_arg->Is_Enable && hb_is_thread_stop() != 1) {
		lock_cnt++;
		ret = hb_hwspinlock_lock(pth_arg->lock_id, timeout, SWLOCK_MODE);
		if (ret < 0) {
			test_info("hb_hwspinlock_lock error, ret = %d\n", ret);
			pth_arg->Is_Enable = -1;
		}

		xos_thread_sleep_msec(TEST_SLEEP_1MS);
		ret = hb_hwspinlock_unlock(pth_arg->lock_id);
		if (ret < 0) {
			test_info("hb_hwspinlock_unlock error, ret = %d\n", ret);
			pth_arg->Is_Enable = -1;
		}
		if (lock_cnt % 1000u == 10u) {
			test_info("LockId[%u]\t LockCount[%u]\n",
				pth_arg->lock_id, lock_cnt);
		}

		xos_thread_sleep_msec(TEST_SLEEP_1MS);
	}

	return XOS_OK;
}

static int32_t start_hwlock_thread(struct th_arg_t *th_arg, uint8_t *th_stack, uint32_t lock_id)
{
	th_arg->lock_id = lock_id;
	th_arg->Is_Enable = 0;
	(void)hb_enable_stack_track(th_stack, APP_START_TASK_STK_SIZE);
	ASSERT_EQ(__FUNCTION__, XOS_OK, xos_thread_create(&th_arg->tid, NULL, 
						(XosThreadFunc *)hwlock_thread, (void *)th_arg,
						"hwlock_thread",
						th_stack,
						APP_START_TASK_STK_SIZE,
						HWLOCK_THREAD_PRIO, NULL, 0));
	return 0;
}

static int32_t stop_hwlock_thread(struct th_arg_t *th_arg)
{
	xos_thread_state_t thread_state;
	int32_t ret = 0;

	ret = th_arg->Is_Enable;
	th_arg->Is_Enable = 0;
	xos_thread_sleep_msec(TEST_SLEEP_1MS);
	thread_state = xos_thread_get_state(&th_arg->tid);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		/*
		* thread abortion is not guaranteed to be immediate after this
		* call, so join the thread until we make sure is exited to
		* delete it and free up all its resources
		*/
		if (xos_thread_abort(&th_arg->tid, 0) == XOS_OK) {
			xos_thread_join(&th_arg->tid, NULL);
			xos_thread_delete(&th_arg->tid);
		}
	}

	ASSERT_EQ(__FUNCTION__, 0, ret);

	return 0;
}

static int32_t hb_hwlock_vdsp_api_test(rpmsg_handle *handle_test, int32_t *param)
{
	test_info("hb_hwlock_vdsp_api_test entry\n");
	ASSERT_EQ(__FUNCTION__, 0, test_api_single_lock_valid_id());
	ASSERT_EQ(__FUNCTION__, 0, test_api_single_lock_valid_timeout());
	ASSERT_EQ(__FUNCTION__, 0, test_api_single_lock_valid_flags());
	ASSERT_EQ(__FUNCTION__, 0, test_api_single_lock_invalid_id());
	ASSERT_EQ(__FUNCTION__, 0, test_api_single_lock_invalid_flags());
	ASSERT_EQ(__FUNCTION__, 0, test_api_single_lock_repeat());
	ASSERT_EQ(__FUNCTION__, 0, test_api_single_unlock_valid_id());
	ASSERT_EQ(__FUNCTION__, 0, test_api_single_unlock_valid_flags());
	ASSERT_EQ(__FUNCTION__, 0, test_api_single_unlock_invalid_id());
	ASSERT_EQ(__FUNCTION__, 0, test_api_single_unlock_invalid_flags());
	ASSERT_EQ(__FUNCTION__, 0, test_api_single_unlock_repeat());
	ASSERT_EQ(__FUNCTION__, 0, test_api_series_lock_unlock());
	ASSERT_EQ(__FUNCTION__, 0, test_api_series_unlock());
	ASSERT_EQ(__FUNCTION__, 0, test_api_series_lock_unlock());
	test_info("hb_hwlock_vdsp_api_test pass\n");

	return 0;
}

static int32_t hb_hwlock_vdsp_scen_test(rpmsg_handle *handle_test, int32_t *param)
{
	test_info("hb_hwlock_vdsp_scen_test entry\n");

	if (param[1] == 1) {//start
		ASSERT_EQ(__FUNCTION__, 0, start_hwlock_thread(&thread_arg[param[2]], hwlock_stack[param[2]], param[3]));
		return 0;
	} else if (param[1] == 2) {//stop
		ASSERT_EQ(__FUNCTION__, 0, stop_hwlock_thread(&thread_arg[param[2]]));
		return 0;
	}

	test_info("hb_hwlock_vdsp_scen_test pass\n");

	return 0;
}

static int32_t hb_hwlock_vdsp_getkey_increase_test(rpmsg_handle *handle_test, int32_t *param)
{
	uint32_t lockid_offset;
	uint32_t base;

	test_info("hb_hwlock_vdsp_scen_test entry\n");

	if (param[1] < CPU_INS1_BASE_ID) {
		base = CPU_INS0_BASE;
		lockid_offset = param[2] - CPU_INS0_BASE_ID;
	} else {
		base = CPU_INS1_BASE;
		lockid_offset = param[2] - CPU_INS1_BASE_ID;
	}

	for (int32_t i = 0; i < param[1]; i++) {
		(void)*((volatile uint32_t *)(base + SINGLE_LOCK_SIZE * lockid_offset));
	}

	test_info("hb_hwlock_vdsp_scen_test pass\n");

	return 0;
}

static int32_t hb_hwlock_vdsp_getkey_reset_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	(void)hb_hwlock_vdsp_getkey_increase_test(handle_test, param);
	ret = hb_hwspinlock_lock(param[2], 300u, SWLOCK_MODE);
	if (ret == 0) {

		test_info("hb_hwlock_vdsp_getkey_reset_test faild\n");
		(void)hb_hwspinlock_unlock(param[2]);
		return -1;
	}

	ASSERT_EQ(__FUNCTION__, 0, hb_hwspinlock_reset(param[2]));
	ASSERT_EQ(__FUNCTION__, 0, hb_hwspinlock_lock(param[2], 300u, SWLOCK_MODE));
	ASSERT_EQ(__FUNCTION__, 0, hb_hwspinlock_unlock(param[2]));

	return 0;
}

int32_t hb_hwlock_test_func(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	switch(param[0]) {
		case HWLOCK_VDSP_API_TEST:
			ret = hb_hwlock_vdsp_api_test(handle_test, param);
			break;
		case HWLOCK_VDSP_SCEN_TEST:
			ret = hb_hwlock_vdsp_scen_test(handle_test, param);
			break;
		case HWLOCK_VDSP_GETKY_INCREASE_TEST:
			ret = hb_hwlock_vdsp_getkey_increase_test(handle_test, param);
			break;
		case HWLOCK_VDSP_RESET_TEST:
			ret = hb_hwlock_vdsp_getkey_reset_test(handle_test, param);
			break;
		default:
			fprintf(stderr, "%s:%d invalid parameter: %d\n", __FUNCTION__, __LINE__, param[0]);
		break;
	}

	return ret;
}
