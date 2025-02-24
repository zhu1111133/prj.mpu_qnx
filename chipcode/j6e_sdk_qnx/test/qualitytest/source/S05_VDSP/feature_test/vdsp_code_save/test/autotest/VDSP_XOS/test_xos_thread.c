#include <stdio.h>
#include <assert.h>
#include <stdio.h>
#include <sys/time.h>
#include <time.h>
#include <xtensa/xos.h>
#include "hb_vdsp_common.h"
#include "hb_hardware_cfg.h"
#include "hb_vdsp_log.h"
#ifdef CONFIG_TEST_CASE
#include "hb_auto_test.h"
#endif

#define NUM_THREADS 4

static int32_t thread_work_start1(void *arg, int32_t unused) {
    xos_thread_sleep_msec(3000);
    return 0;
}

static int32_t thread_work_start2(void *arg, int32_t unused) {
    xos_thread_sleep_msec(3000);
    return 0;
}

static int32_t thread_work_start3(void *arg, int32_t unused) {
    xos_thread_sleep_msec(3000);
    return 0;
}

static int32_t thread_work_start4(void *arg, int32_t unused) {
    xos_thread_sleep_msec(3000);
    return 0;
}

static XosThread work_thread_tcb_server1;
static XosThread work_thread_tcb_server2;
static XosThread work_thread_tcb_server3;
static XosThread work_thread_tcb_server4;

static uint8_t thread_stack1[HB_THREAD_STACK_SIZE_1];
static uint8_t thread_stack2[HB_THREAD_STACK_SIZE_1];
static uint8_t thread_stack3[HB_THREAD_STACK_SIZE_1];
static uint8_t thread_stack4[HB_THREAD_STACK_SIZE_1];

int32_t test_xos_multi_thread(void)
{
	int32_t ret = 0;

	ret = xos_thread_create(&work_thread_tcb_server1, 0, thread_work_start1, NULL,
		"start_work_xos_test_thread1", thread_stack1, sizeof(thread_stack1)/sizeof(thread_stack1[0]), 7, 0, 0);
	if (ret < 0) {
		DSP_ERR("xos_thread_create failed\n");
		return ret;
	}

	ret = xos_thread_create(&work_thread_tcb_server2, 0, thread_work_start2, NULL,
		"start_work_xos_test_thread2", thread_stack2, sizeof(thread_stack2)/sizeof(thread_stack2[0]), 7, 0, 0);
	if (ret < 0) {
		DSP_ERR("xos_thread_create failed\n");
		return ret;
	}

	ret = xos_thread_create(&work_thread_tcb_server3, 0, thread_work_start3, NULL,
		"start_work_xos_test_thread3", thread_stack3, sizeof(thread_stack3)/sizeof(thread_stack3[0]), 7, 0, 0);
	if (ret < 0) {
		DSP_ERR("xos_thread_create failed\n");
		return ret;
	}

    ret = xos_thread_create(&work_thread_tcb_server4, 0, thread_work_start4, NULL,
		"start_work_xos_test_thread4", thread_stack4, sizeof(thread_stack4)/sizeof(thread_stack4[0]), 7, 0, 0);
	if (ret < 0) {
		DSP_ERR("xos_thread_create failed\n");
		return ret;
	}

	// Wait for them all to finish
	ret = xos_thread_join(&work_thread_tcb_server1, &ret);
	if (ret < 0) {
		xos_fatal_error(-1, "Error joining thread thread_work_start1\n");
	}
	ret = xos_thread_join(&work_thread_tcb_server2, &ret);
	if (ret < 0) {
		xos_fatal_error(-1, "Error joining thread thread_work_start2\n");
	}
	ret = xos_thread_join(&work_thread_tcb_server3, &ret);
	if (ret < 0) {
		xos_fatal_error(-1, "Error joining thread thread_work_start3\n");
	}
    ret = xos_thread_join(&work_thread_tcb_server4, &ret);
	if (ret < 0) {
		xos_fatal_error(-1, "Error joining thread thread_work_start3\n");
	}

	xos_thread_delete(&work_thread_tcb_server1);
	xos_thread_delete(&work_thread_tcb_server2);
	xos_thread_delete(&work_thread_tcb_server3);
    xos_thread_delete(&work_thread_tcb_server4);

	return 0;
}