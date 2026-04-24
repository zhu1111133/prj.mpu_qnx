/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                     All rights reserved.
 ***************************************************************************/
#include <string.h>
#include <xtensa/xtutil.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"
#include "hb_rpmsg_interface.h"
#include "rpmsg_lib_internal.h"
#include "hb_hardware_cfg.h"
#include "hb_vdsp_common.h"
#include "driver/platform.h"

#define MAX_PARAM			(8)

rpmsg_handle *handle_gtest = NULL;

typedef int32_t (*auto_test_func)(void);
typedef int32_t (*auto_test_func_wp)(rpmsg_handle *handle_test, int32_t *param);

union func_ptr {
	auto_test_func test_cb;
	auto_test_func_wp test_cb_wp;
};

struct auto_test_st
{
	char *auto_test_name;
	union func_ptr fptr;
};

static struct auto_test_st auto_test_items[] = {
	{"meminitfunc", .fptr.test_cb = hb_mem_heap_initialize_test_flow_func},
	{"meminitparam", .fptr.test_cb = hb_mem_heap_initialize_test_param_check},
	{"meminitexp", .fptr.test_cb = hb_mem_heap_initialize_test_flow_exp},
	{"memdeinitfunc", .fptr.test_cb = hb_mem_heap_deinitialize_test_flow_func},
	{"memdeinitparam", .fptr.test_cb = hb_mem_heap_deinitialize_test_param_check},
	{"memdeinitexp", .fptr.test_cb = hb_mem_heap_deinitialize_test_flow_exp},
	{"memallocfunc", .fptr.test_cb = hb_mem_heap_alloc_test_flow_func},
	{"memallocparam", .fptr.test_cb = hb_mem_heap_alloc_test_param_check},
	{"memallocexp", .fptr.test_cb = hb_mem_heap_alloc_test_flow_exp},
	{"memfreefunc", .fptr.test_cb = hb_mem_heap_free_test_flow_func},
	{"memfreeparam", .fptr.test_cb = hb_mem_heap_free_test_param_check},
	{"memfreeexp", .fptr.test_cb = hb_mem_heap_free_test_flow_exp},
	{"memfreeexp2", .fptr.test_cb = hb_mem_heap_free_test_flow_exp2},
	{"memstatusfunc", .fptr.test_cb = hb_mem_heap_get_status_test_flow_func},
	{"memstatusparam", .fptr.test_cb = hb_mem_heap_get_status_test_param_check},
	{"memstatusexp", .fptr.test_cb = hb_mem_heap_get_status_test_flow_exp},
	{"memallfunc", .fptr.test_cb = hb_mem_heap_allflow_func},
	{"meminitloop", .fptr.test_cb = hb_mem_heap_initialize_deinit_test_loop},
	{"memallocloop", .fptr.test_cb = hb_mem_heap_alloc_free_test_loop},
	{"memallloop", .fptr.test_cb = hb_mem_heap_all_test_loop},
	{"memmthread", .fptr.test_cb = hb_mem_heap_multi_thread_test},

	{"xosthread", .fptr.test_cb = thread_basic_tc},
	{"xosthreadcond", .fptr.test_cb = XosCond_test},
	{"xosbarrier", .fptr.test_cb = XosBarrier_test},
	{"xosmutex", .fptr.test_cb = mutex_tc},
	{"xossemphore", .fptr.test_cb = sem_tc},
	{"xosloading", .fptr.test_cb = cpuload_tc},
	{"xosinterrupt", .fptr.test_cb = xos_interrupt_test},
	{"xosexception", .fptr.test_cb = exception_test_entry},
	{"xosclk", .fptr.test_cb_wp = thread_clkfreq_tc},
	{"xosthreadprio", .fptr.test_cb = thread_priority_tc},
	{"xosthreadsta", .fptr.test_cb = thread_state_tc},
	{"xosthreadid", .fptr.test_cb = thread_id_tc},

	{"idma_init", .fptr.test_cb = hb_idma_init},
	{"idma_task_add_then_sched", .fptr.test_cb = hb_idma_task_mode_add_then_sched_test},
	{"idma_task_add_and_sched", .fptr.test_cb = hb_idma_task_mode_add_and_sched_test},
	{"idma_fixbuf_add_and_sched", .fptr.test_cb = hb_idma_fixbuffer_add_and_sched_test},
	{"idma_fixbuf_add_then_sched", .fptr.test_cb = hb_idma_fixbuffer_add_then_sched_test},
	{"idma_perf", .fptr.test_cb = hb_idma_test_performance},
	{"mem_perf", .fptr.test_cb_wp = hb_mem_test_performance},
	{"l2sram_idma_perf", .fptr.test_cb = hb_idma_test_performance},  // only for j6p
	{"l2sram_memcpy_perf", .fptr.test_cb_wp = hb_mem_test_performance},  // only for j6p

	{"timer_sleep", .fptr.test_cb = thread_sleep_tc},
	{"timer_timestamp", .fptr.test_cb = timestamp_tc},
	{"timer_control", .fptr.test_cb = timer_basic_tc},
	{"timer_period", .fptr.test_cb = timer_period_tc},
	{"timer_freq", .fptr.test_cb = timer_period_change_tc},

	{"wdt_init", .fptr.test_cb = hb_wdt_init_test},
	{"wdt_kick", .fptr.test_cb = hb_wdt_kick_test},
	{"wdt_state", .fptr.test_cb = hb_wdt_init_test},
	{"wwdt_inject", .fptr.test_cb = hb_wwdt_inject_test},
	{"wwdt_enable", .fptr.test_cb = hb_wwdt_enable_test},
	{"wwdt_disable", .fptr.test_cb = hb_wwdt_disable_test},

	{"cacheflush", .fptr.test_cb_wp = hb_cache_flush_test},
	{"cacheinv", .fptr.test_cb_wp = hb_cache_invalidate_test},
	{"cachebypass", .fptr.test_cb_wp = hb_cache_bypass_test},
	{"cachethr", .fptr.test_cb_wp = hb_cache_through_test},
	{"cachenoop", .fptr.test_cb_wp = hb_cache_noop_test},

	{"uartgp", .fptr.test_cb = hb_uart_getparam_test},
	{"uartcheck", .fptr.test_cb_wp = hb_uart_check_test},
	{"loglevel", .fptr.test_cb_wp = hb_loglevel_check_test},
	{"coredump", .fptr.test_cb_wp = hb_coredump_test},

	{"mpu_test", .fptr.test_cb = mpu_test},
	{"smmu_test", .fptr.test_cb_wp = smmu_test},
#ifdef CONFIG_STRESS_TEST
	{"stress_test", .fptr.test_cb = hb_stresstest_start},
#endif
	{"flip", .fptr.test_cb_wp = flip_ivp_test},
	{"flipstress", .fptr.test_cb_wp = flip_stress_test},
	{"memstress", .fptr.test_cb_wp = memstress_test},
	{"idmacp", .fptr.test_cb_wp = memstress_test},
	{"getsystimes", .fptr.test_cb_wp = hb_getsystimes_test},

	// {"timer_slee", {mpu_test_cadence}},
	{"Acorerpmsgtest1", .fptr.test_cb_wp = hb_mem_vdsp_acore_rpmsg_test1_func},
	{"Acorerpmsgtest2", .fptr.test_cb_wp = hb_mem_vdsp_acore_rpmsg_test2_func},
	{"Acorerpmsgtest3", .fptr.test_cb_wp = hb_mem_vdsp_acore_rpmsg_test3_func},
	{"Acorerpmsgtest4", .fptr.test_cb_wp = hb_mem_vdsp_acore_rpmsg_test4_func},
	{"Vdsprpmsgapitest", .fptr.test_cb_wp = hb_mem_rpmsg_vdsp_api_test_func},
	{"VdspIpcfHalapitest", .fptr.test_cb_wp = hb_libipcfhal_vdsp_api_test_func},
	{"IpcfhalMultiThreadtest", .fptr.test_cb_wp = hb_libipcfhal_multi_thread_test_func},
	{"VdspHwlocktest", .fptr.test_cb_wp = hb_hwlock_test_func},

	{"fpMatrixMultiply128x128_F32_Q8_test", .fptr.test_cb_wp = fpMatrixMultiply128x128_F32_test},
	{"fpMatrixMultiply128x128_F32_test", .fptr.test_cb_wp = fpMatrixMultiply128x128_F32_test},
	{"Vdsptracetest", .fptr.test_cb_wp = hb_trace_test_func},
	{"vdsp_msg", .fptr.test_cb_wp = hb_vdsp_msg_test},
	{"Vdspmsgapitest", .fptr.test_cb_wp = hb_msg_vdsp_api_test_func},
	{"Vdspstltest", .fptr.test_cb_wp = hb_stl_test_func},
};

int32_t exec_auto_test(rpmsg_handle *handle_test, int8_t *buffer, int32_t *param)
{
	int32_t result = -1;
	uint32_t idx = 0;
	uint32_t item_cnt = sizeof(auto_test_items)/sizeof(struct auto_test_st);

	DSP_DBG("%s: buffer-%s item_cnt-%d.\n", __func__, buffer, item_cnt);
	for(idx = 0; idx < item_cnt; ++idx) {
		if (strcmp((char *)buffer, auto_test_items[idx].auto_test_name) == 0) {
			if (NULL != auto_test_items[idx].fptr.test_cb) {
				if (0 == param[0]) {
					result = auto_test_items[idx].fptr.test_cb();
				} else {
					result = auto_test_items[idx].fptr.test_cb_wp(handle_test, param);
				}
				DSP_INFO("%s: idx-%d-%s result=%d.\n", __func__, idx, auto_test_items[idx].auto_test_name, result);
			}
			break;
		}
	}

	return result;
}

/*
Format Description：
Params of rpmsg receive buffer were distinguished by "#", with a maximum of eight parameters supported

Attention: Only decimal is supported

For example:
/app/bin/vdsp/vdsp_test 0 vdsp_bpu_test#3#12#100#11#45#6

The param was parsed as follow：
param[0] = 3
param[1] = 12
param[2] = 100
param[3] = 11
param[4] = 45
param[5] = 6
param[6] = 0
param[7] = 0
*/
static void vdsp_parse_param(int8_t *buffer, int32_t *param)
{
	int32_t i = 0, j = 0, k = 0, m = 0;
	int8_t temp_rev[MAX_RPMASG_SIZE] = {0};

	memset(param, 0 , MAX_PARAM * sizeof(int));
	for (i = 0; i < MAX_RPMASG_SIZE; i++) {
		if (buffer[i] == '#') {
			buffer[i] = '\0';
			if ((i + 1) < MAX_RPMASG_SIZE) {
				k = i;
				for (j = 0; j < MAX_RPMASG_SIZE - i; j++) {
					temp_rev[j] = buffer[k + 1];
					k++;

					if (temp_rev[j] == '#') {
						temp_rev[j] = '\0';
					}
				}

				if (m < MAX_PARAM) {
					param[m]= atoi((char *)temp_rev);
					m++;
				}
			}
		}
	}

	if (m == 0) {
		param[0] = 0;
	}
#if 0
	for (i = 0; i < MAX_PARAM; i++) {
		DSP_INFO("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@param[%d] = %d\n", i, param[i]);
	}
#endif
}

void hb_auto_test_service()
{
	int32_t ret, result, param[MAX_PARAM] = {0};
	int8_t buffer_rev[MAX_RPMASG_SIZE] = {0};
	char rb_success_buf[RPMASG_SIZE] = "success";
	char rb_fail_buf[RPMASG_SIZE] = "failed";

	DSP_INFO("hb_auto_test_service!!\n");
	wait_link_up();
	ret = hb_rpmsg_start_server("dcore%d_rpmsg_op", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_gtest);
	if (ret != 0) {
		DSP_ERR("hb_rpmsg_start_server fail!!!!!!!!!!!!!!!!!\n");
	}
	/* Receive test commands from ARM in a loop,
	 * and the internal rpmsg receiving API is a blocking function
	 */
	DSP_INFO("ATTENTION!!! This Firmware is only used to test!!!\n");
	ret = vdsp_server_ready(BOOT_COMPLETE_EVENT_MASK_BIT1);
	if (ret != VDSP_OK) {
		DSP_ERR("vdsp_server_ready rpmsg_op fail.\n");
		hb_rpmsg_stop_server(handle_gtest);
		return;
	} else {
		DSP_INFO("vdsp_server_ready rpmsg_op success.\n");
	}

	while (hb_is_thread_stop() != 1) {
		ret = hb_rpmsg_recv(handle_gtest, (char *)buffer_rev, MAX_RPMASG_SIZE);
		DSP_INFO("%s:hb_rpmsg_recv,cmd is %s\n", __func__, buffer_rev);
		if (ret < 0) {
			DSP_ERR("%s:hb_rpmsg_recv,cmd is NULL\n", __func__);
			break;
		}

		vdsp_parse_param(buffer_rev, param);
/*
Parameter meaning of the test case:
(1)hb_bpu_test
	IN: param[0]
		meaning: bpu test case execute time(Unit: seconds), 0 or no parameter for executing only one time.
		range: [0, 4294967295]

(2)...
*/
		result = exec_auto_test(handle_gtest, buffer_rev, param);
		DSP_INFO("%s test result is %d\n", buffer_rev, result);

		if (0 == result) {
			strncpy((void *)buffer_rev, (void *)rb_success_buf, RPMASG_SIZE);
		} else {
			strncpy((void *)buffer_rev, (void *)rb_fail_buf, RPMASG_SIZE);
		}
		ret = hb_rpmsg_send(handle_gtest, (char *)buffer_rev, RPMASG_SIZE);
		if (ret < 0) {
			DSP_ERR("rpmsg_send error !!!!!!!!!!!!!!!!!!!!!!!!!!![[[%d]]]\n", ret);
		}
	}
}

void hb_auto_test_service_bpu(void)
{
	int32_t ret, result, param[MAX_PARAM] = {0};
	int8_t buffer_rev[MAX_RPMASG_SIZE] = {0};
	char rb_success_buf[RPMASG_SIZE] = "success";
	char rb_fail_buf[RPMASG_SIZE] = "failed";
	rpmsg_handle *handle_gtest_bpu = NULL;

	DSP_INFO("hb_auto_test_service_bpu!!\n");
	wait_link_up();

	ret = hb_rpmsg_start_server("dcore%d_rpmsg_bpu", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_gtest_bpu);
	if (ret != 0) {
		DSP_ERR("hb_rpmsg_bpu_start_server fail!!!!!!!!!!!!!!!!!\n");
	}

	/* Receive test commands from ARM in a loop,
	 * and the internal rpmsg receiving API is a blocking function
	 */
	DSP_INFO("Waiting event[0x%x] ready...\n", BOOT_COMPLETE_EVENT_MASK_BIT2);
	ret = vdsp_server_ready(BOOT_COMPLETE_EVENT_MASK_BIT2);
	if (ret != VDSP_OK) {
		DSP_ERR("vdsp_server_ready rpmsg_bpu fail.\n");
		hb_rpmsg_stop_server(handle_gtest_bpu);
		return;
	} else {
		DSP_INFO("vdsp_server_ready rpmsg_bpu success.\n");
	}

	while (hb_is_thread_stop() != 1) {
		ret = hb_rpmsg_recv(handle_gtest_bpu, (char *)buffer_rev, MAX_RPMASG_SIZE);
		DSP_INFO("%s: dcore*_rpmsg_bpu hb_rpmsg_recv,cmd is %s\n", __func__, buffer_rev);
		if (ret < 0) {
			DSP_ERR("%s: dcore*_rpmsg_bpu hb_rpmsg_recv,cmd is NULL\n", __func__);
			break;
		}

		vdsp_parse_param(buffer_rev, param);
/*
Parameter meaning of the test case:
(1)hb_bpu_test
	IN: param[0]
		meaning: bpu test case execute time(Unit: seconds), 0 or no parameter for executing only one time.
		range: [0, 4294967295]

(2)...
*/
		result = exec_auto_test(handle_gtest_bpu, buffer_rev, param);
		DSP_INFO("dcore*_rpmsg_bpu %s test result is %d\n", buffer_rev, result);

		if (0 == result) {
			strncpy((void *)buffer_rev, (void *)rb_success_buf, RPMASG_SIZE);
		} else {
			strncpy((void *)buffer_rev, (void *)rb_fail_buf, RPMASG_SIZE);
		}
		ret = hb_rpmsg_send(handle_gtest_bpu, (char *)buffer_rev, RPMASG_SIZE);
		if (ret < 0) {
			DSP_ERR("dcore*_rpmsg_bpu rpmsg_send error !!!!!!!!!!!!!!!!!!!!!!!!!!![[[%d]]]\n", ret);
		}

		DSP_INFO("\n");
	}
}

/**
 * test support threads
 */
static struct thread_cxt_s rpmsg_op_thread_cxt = {
	.th_name = "rpmsg_op",
	.stack_track = true,
	.prio = 7,
};

static struct thread_cxt_s rpmsg_bpu_thread_cxt = {
	.th_name = "rpmsg_bpu",
	.stack_track = true,
	.prio = 7,
};

static int32_t rpmsg_op_thread_func(void * arg, int32_t unused)
{
	hb_auto_test_service();
	return 0;
}

static int32_t rpmsg_bpu_thread_func(void * arg, int32_t unused)
{
	hb_auto_test_service_bpu();
	return 0;
}

int32_t hb_test_start()
{
	int32_t ret;

	// rpmsg_op
	if (rpmsg_op_thread_cxt.stack_track) {
		hb_enable_stack_track(rpmsg_op_thread_cxt.stack, sizeof(rpmsg_op_thread_cxt.stack));
	}
	ret = xos_thread_create(
		&rpmsg_op_thread_cxt.th, XOS_NULL,
		rpmsg_op_thread_func, XOS_NULL,
		rpmsg_op_thread_cxt.th_name,
		rpmsg_op_thread_cxt.stack, sizeof(rpmsg_op_thread_cxt.stack),
		rpmsg_op_thread_cxt.prio, XOS_NULL, 0);

	// 	rpmsg_bpu
	if (rpmsg_bpu_thread_cxt.stack_track) {
		hb_enable_stack_track(rpmsg_bpu_thread_cxt.stack, sizeof(rpmsg_bpu_thread_cxt.stack));
	}
	ret = xos_thread_create(
		&rpmsg_bpu_thread_cxt.th, XOS_NULL,
		rpmsg_bpu_thread_func, XOS_NULL,
		rpmsg_bpu_thread_cxt.th_name,
		rpmsg_bpu_thread_cxt.stack, sizeof(rpmsg_bpu_thread_cxt.stack),
		rpmsg_bpu_thread_cxt.prio, XOS_NULL, 0);

	return ret;
}

int32_t hb_test_stop()
{
	return 0;
}
