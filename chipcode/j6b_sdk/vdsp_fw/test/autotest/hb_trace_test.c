/*************************************************************************
 *					 COPYRIGHT NOTICE
 *			Copyright (C) 2025-2025, Horizon Robotics Co., Ltd.
 *					All rights reserved.
 *************************************************************************/
#include <string.h>
#include <stdlib.h>
#include <xtensa/xtutil.h>
#include <xtensa/xos.h>

#include "hb_vdsp_log.h"
#include "hb_rpmsg_interface.h"
#include "hb_auto_test.h"
#include "hb_vdsp_common.h"
#include "hb_time_sync.h"
#include "hb_trace_interface.h"

#define test_info(fmt, ...)	DSP_INFO("trace-test: %s()[%d] "fmt, __func__, __LINE__, ##__VA_ARGS__)
#define FAIL(a, b) {test_info("Failure, %d : %d\n", a, b); return -1;}
#define SUSS() {test_info("Success\n");}

#define ASSERT_EQ(a, b) \
	if ((a) == (b)) \
		SUSS() \
	else \
		FAIL(a, b)

#define ASSERT_LE(a, b) \
	if ((a) < (b)) \
		SUSS() \
	else \
		FAIL(a, b)

#define EXPECT_STREQ(a, b) \
	if (strcmp(a, b) == 0) \
		test_info("Success\n"); \
	else \
		test_info("Failure, %s : %s\n", a, b);

#define TRACE_WRITE_POINT_TEST			(1)
#define TRACE_API_TEST				(2)
#define TRACE_ABNORMAL_TEST			(3)
#define TEST_S_TO_NS				(1000000000llu)
#define TEST_S_TO_US				(1000000llu)
#define TEST_S_TO_MS				(1000llu)
#define TRACE_LEN				(32)
#define TRACE_THREAD_PRIO    			(8)
#define APP_START_TASK_STK_SIZE (XOS_STACK_MIN_SIZE + 0x2000)
#define INACCURATE_SLEEP			(0u)
#define ACCURATE_SLEEP				(1u)
#define THREAD_NUM_MAX				(3)

struct th_arg_t {
	bool Is_Enable;
	int32_t runtime;
	int32_t w_interval;
	int32_t result;
	int32_t th_id;
	int32_t cmd;
};

static uint8_t trace_thread_stack[THREAD_NUM_MAX][APP_START_TASK_STK_SIZE];

static void test_usleep(int32_t usec, uint32_t flag)
{

	if (flag) {
		uint64_t count0;
		uint64_t curtime = 0llu;
		uint64_t freq = (uint64_t)xos_get_clock_freq();

		count0 = (uint64_t)xos_get_system_cycles();
		while (curtime < usec * 1000llu) {
			xos_thread_yield();
			curtime = ((((uint64_t)xos_get_system_cycles() - count0) * TEST_S_TO_US / freq) * TEST_S_TO_MS);
		}
	} else {
		xos_thread_sleep_usec(usec);
	}
}

/* int32_t hb_ipcfhal_trans_err(int32_t err_code, char **err_str); */
static int32_t trace_write_point_thread(void *arg, int32_t wake_value)
{
	dsp_trace_t trace = {0,};
	uint64_t trace_cnt = 0llu;
	struct th_arg_t *pth_arg = (struct th_arg_t *)arg;
	uint64_t count0;
	uint64_t freq = (uint64_t)xos_get_clock_freq();
	uint64_t curtime = 0llu;
	uint64_t runtime_ns = (uint64_t)pth_arg->runtime * TEST_S_TO_NS;

	test_info("entry\n");
	count0 = (uint64_t)xos_get_system_cycles();
	while (hb_is_thread_stop() != 1 && curtime < runtime_ns && true == pth_arg->Is_Enable) {
		trace.u_id = trace_cnt;
		trace.p_id = (uint8_t)pth_arg->th_id;
		trace.model_id = 0u;
		trace.prio = TRACE_THREAD_PRIO;
		trace.type = 1u;
		hb_trace_event_point(&trace, trace_cnt == 0llu ? TYPE_START : TYPE_MID, __func__);
		test_usleep(pth_arg->w_interval, pth_arg->cmd);
		trace_cnt++;
		curtime = ((((uint64_t)xos_get_system_cycles() - count0) * TEST_S_TO_MS / freq) * TEST_S_TO_US);
	}

	trace.u_id = trace_cnt;
	hb_trace_event_point(&trace, TYPE_END, __func__);

	pth_arg->Is_Enable = false;
	test_info("exit\n");

	return 0;
}

static int32_t trace_write_point_test(rpmsg_handle *handle_test, int32_t *param)
{
	XosThread tid_trace[THREAD_NUM_MAX];
	struct th_arg_t trace_arg[THREAD_NUM_MAX];
	xos_thread_state_t thread_state;
	char name[64] = {0,};
	int32_t th_num = param[3];
	bool status = true;

	test_info("entry, runtime[%d s] w_interval[%d us] thread_num %d\n", param[1], param[2], param[3]);
	for (int i = 0; i < th_num; i++) {
		trace_arg[i].Is_Enable = true;
		trace_arg[i].runtime = param[1];
		trace_arg[i].w_interval = param[2];
		trace_arg[i].th_id = i;
		trace_arg[i].cmd = param[4];
		(void)snprintf(name, sizeof(name), "trace_write_point_test_th%d", i);
		(void)hb_enable_stack_track(trace_thread_stack[i], sizeof(trace_thread_stack[i])/sizeof(trace_thread_stack[i][0]));
		ASSERT_EQ(XOS_OK, xos_thread_create(&tid_trace[i], NULL,
						(XosThreadFunc *)trace_write_point_thread, (void *)&trace_arg[i],
						name,
						trace_thread_stack[i],
						sizeof(trace_thread_stack[i])/sizeof(trace_thread_stack[i][0]),
						TRACE_THREAD_PRIO, NULL, 0));
	}
	while (true == status) {
		xos_thread_sleep_msec(10);
		status = false;
		for (int i = 0; i < th_num; i++) {
			status = (status || trace_arg[i].Is_Enable);
		}
	}

	xos_thread_sleep_msec(10);

	for (int i = 0; i < th_num; i++) {
		thread_state = xos_thread_get_state(&tid_trace[i]);
		if ((thread_state != XOS_THREAD_STATE_INVALID)
			&& (thread_state != XOS_THREAD_STATE_EXITED)) {
			/*
			* thread abortion is not guaranteed to be immediate after this
			* call, so join the thread until we make sure is exited to
			* delete it and free up all its resources
			*/
			if (xos_thread_abort(&tid_trace[i], 0) == XOS_OK) {
				xos_thread_join(&tid_trace[i], NULL);
				xos_thread_delete(&tid_trace[i]);
			}
		}
	}
	xos_thread_sleep_msec(10);
	test_info("exit, runtime[%d s] w_interval[%d us] thread_num %d\n", param[1], param[2], param[3]);

	return 0;
}

static int32_t trace_api_test(rpmsg_handle *handle_test, int32_t *param)
{
	dsp_trace_t trace = {0,};

	/*trace is NULL*/
	hb_trace_event_point(NULL, TYPE_START, __func__);

	/*t_type is invalid*/
	hb_trace_event_point(&trace, 0xff, __func__);

	/*info is NULL*/
	hb_trace_event_point(&trace, TYPE_START, NULL);

	return 0;
}

static int32_t trace_abnormal_test(rpmsg_handle *handle_test, int32_t *param)
{
	dsp_trace_t trace = {0,};

	/*trace is disabled*/
	hb_trace_event_point(&trace, TYPE_START, __func__);

	return 0;
}

int32_t hb_trace_test_func(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	test_info("test start\n");
	switch(param[0]) {
		case TRACE_WRITE_POINT_TEST:
			ret = trace_write_point_test(handle_test, param);
			break;
		case TRACE_API_TEST:
			ret = trace_api_test(handle_test, param);
			break;
		case TRACE_ABNORMAL_TEST:
			ret = trace_abnormal_test(handle_test, param);
			break;
		default:
			test_info("invalid parameter: %d\n", param[0]);
			break;
	}

	test_info("test end\n");

	return ret;
}
