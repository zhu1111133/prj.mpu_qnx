/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <xtensa/xtutil.h>
#include <stdlib.h>
#include <stdio.h>
#include <xtensa/config/core-isa.h>
#include <xtensa/xos.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"

#define THREAD_STACK_SIZE (16*1024)

static XosThread	thread1;
static XosThread	thread2;

static XosBarrier	barrier;
static XosSem	sem;

// Per thread stack
static char thread1_stack[THREAD_STACK_SIZE];
static char thread2_stack[THREAD_STACK_SIZE];
static int32_t flag = 0;

static int thread_func(void *arg, int unused)
{
    int32_t ret = XOS_OK;
	int tid = *(int *)arg;

	DSP_INFO("thread(%d) entry\n\n", tid);

	if (0 == tid) {
		DSP_INFO("thread%d sleep start\n\n", tid);
		xos_thread_sleep_msec(100);
		flag = 1;
		DSP_INFO("thread%d sleep end\n\n", tid);
	}

	// Wait for all threads
	xos_barrier_wait(&barrier);

	ret = xos_sem_put(&sem);
	if (ret != XOS_OK) {
		return ret;
	}
	// Check test
	ret = xos_sem_test(&sem);
	DSP_INFO("%s-%d: xos_sem_test ret-%d\n", __func__, __LINE__, ret);

	DSP_INFO("thread(%d) return\n\n", tid);

	return 0;
}

int32_t test_xos_barrier(void)
{
    int32_t ret = XOS_OK;
	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);
	// Create barrier for all threads to sync at end
	xos_barrier_create(&barrier, 2);

	// Create worker thread
	int thread1_id = 0;
	xos_thread_create(&thread1, 0, thread_func, &thread1_id, "thread1\n",
					thread1_stack, THREAD_STACK_SIZE, 1, 0, 0);
	int thread2_id = 1;
	xos_thread_create(&thread2, 0, thread_func, &thread2_id, "thread2\n",
					thread2_stack, THREAD_STACK_SIZE, 1, 0, 0);

	ret = xos_sem_create(&sem, 0, 0);
	DSP_INFO("%s-%d: xos_sem_create ret-%d\n", __func__, __LINE__, ret);
	if (ret != XOS_OK) {
		return ret;
	}
	ret = xos_sem_test(&sem);
	DSP_INFO("%s-%d: xos_sem_test ret-%d\n", __func__, __LINE__, ret);

	ret = xos_sem_get(&sem);
	DSP_INFO("%s-%d: xos_sem_get ret-%d\n", __func__, __LINE__, ret);
	if (ret != XOS_OK) {
		return ret;
	}

	//thread2 wait thread1(sleep 100ms)
	if (1 != flag) {
		DSP_ERR("%s-%d: xos_sem_test ret-%d\n", __func__, __LINE__, ret);
		return -1;
	}

	xos_barrier_delete(&barrier);

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);
	return 0;
}
