/*
 * Copyright (c) 2021 Horizon Robotics.All Rights Reserved.
 *  \file   crypto_test_ta.c
 *  \brief  Linux CLI tool to call crypto TA
 *  \author yinling.he
 *  \date   2024.02.01
 */
#include <err.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#include <tee_client_api.h>
#include "crypto_test_ta.h"
#include "osal.h"

/* TA's command id are pre-mapped with case id */
#define	BIT_CASE_ID_AK			0	// 0x01
#define	BIT_CASE_ID_AEAD		1	// 0x02
#define	BIT_CASE_ID_SK			2	// 0x04
#define	BIT_CASE_ID_HASH		3	// 0x08
#define	BIT_CASE_ID_KPP			4	// 0x10
#define	BIT_CASE_ID_SM9			5	// 0x20
#define BIT_CASE_ID_MAX			(BIT_CASE_ID_SM9 + 1)

#define MAX_THREADS_SUPPORTED	(8 * BIT_CASE_ID_MAX)

typedef struct {
	int 		error;
	uint32_t	case_id;
	uint32_t	task_id;
	uint64_t	timeout;
	pthread_t	thread_handle;
} thread_context_t;

static thread_context_t g_thread_context[MAX_THREADS_SUPPORTED];

static uint32_t get_command_id_from_case_id(uint32_t case_id)
{
	uint32_t command_id = 0;

	assert(case_id != 0);

	while ((case_id & 1) == 0) {
		case_id >>= 1;
		command_id++;
	}

	return command_id;
}

static int test_thread_impl(uint32_t command_id, uint32_t task_id)
{
	TEEC_Result res;
	TEEC_Context ctx;
	TEEC_Session sess;
	TEEC_UUID uuid = TA_CRYPTO_TEST_TA_UUID;
	uint32_t err_origin;
	TEEC_Operation op;

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,
				TEEC_NONE,
				TEEC_NONE,
				TEEC_NONE);
	op.params[0].value.a = task_id;

	res = TEEC_InitializeContext(NULL, &ctx);
	if (res != TEEC_SUCCESS) {
        osal_pr_err("TEEC_InitializeContext failed with code 0x%x", res);
    }

	res = TEEC_OpenSession(&ctx, &sess, &uuid,
				   TEEC_LOGIN_PUBLIC, NULL, NULL, &err_origin);
	if (res != TEEC_SUCCESS) {
		osal_pr_err("TEEC_Opensession failed with code 0x%x origin 0x%x",
			res, err_origin);
		return res;
    }

	res = TEEC_InvokeCommand(&sess, command_id, &op, &err_origin);
	if (res != TEEC_SUCCESS) {
		osal_pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x",
			res, err_origin);
    }

	TEEC_CloseSession(&sess);

	TEEC_FinalizeContext(&ctx);

	return res;
}

static void * test_thread(void *arg)
{
	struct timespec start_time, current_time;
	thread_context_t *context = (thread_context_t *) arg;
	uint32_t command_id = get_command_id_from_case_id(context->case_id);

	clock_gettime(CLOCK_REALTIME, &start_time);
	while(1) {
		context->error = test_thread_impl(command_id, context->task_id);
		if (context->error != 0) {
			break;
		}
		clock_gettime(CLOCK_REALTIME, &current_time);
		if (current_time.tv_sec - start_time.tv_sec > context->timeout) {
			/* only calculate seconds could introduce error (less than 1s).
			   timeout is a large number, we can ignore this error */
			break;
		}
	};

	return NULL;
}

static int run_tests(uint32_t case_masks, uint32_t thread_number, uint64_t timeout)
{
	int ret = 0;
	uint32_t i, j;
	uint32_t case_id;
	uint32_t thread_count = 0;
	thread_context_t *context;
	uint32_t base_task_id = (uint32_t) rand();

	for (i = 0; i < BIT_CASE_ID_MAX; i++) {
		case_id = (0x01 << i);
		if (case_masks & case_id) {
			for (j = 0; j < thread_number; j++) {
				context = &g_thread_context[thread_count];
				thread_count++;
				context->case_id = case_id;
				context->timeout = timeout;
				context->task_id = base_task_id;
				base_task_id++;
				ret = pthread_create(&context->thread_handle, NULL, test_thread, (void *) context);
				assert(ret == 0);
			}
		}
	}
	for (i = 0; i < thread_count; i++) {
		context = &g_thread_context[i];
		pthread_join(context->thread_handle, NULL);
		if (context->error) {
			osal_pr_err("thread %u failed with error %d\n", i, context->error);
			ret = -1;
		}
	}
	return ret;
}

int main(int argc, char *argv[])
{
	int opt;
	uint32_t case_masks = 0;
	uint32_t case_count = 0;
	uint32_t thread_number = 0;
	uint64_t timeout = 0;

	while ((opt = getopt(argc, argv, "c:n:t:")) != -1) {
		switch (opt) {
			case 'c':
				case_masks = strtoul(optarg, NULL, 16);
				break;
			case 'n':
				thread_number = strtoul(optarg, NULL, 10);
				break;
			case 't':
				timeout = strtoul(optarg, NULL, 10);
				break;
			default:
				break;
		}
	}

	for (uint32_t i = 0; i < BIT_CASE_ID_MAX; i++) {
		if (case_masks & (0x01 << i)) {
			case_count ++;
		}
	}
	if (case_count == 0) {
		osal_pr_err("incorrect case id\ncase id is bit mask, less than 0x%x\n",
            0x01 << BIT_CASE_ID_MAX);
		return -1;
	}
	if (thread_number == 0 || thread_number * case_count > MAX_THREADS_SUPPORTED) {
		osal_pr_err("incorrect thread_number, valid range is: 1 - %u",
            MAX_THREADS_SUPPORTED);
		return -1;
	}
	if (timeout == 0) {
		osal_pr_err("please set timeout as non-zero value");
		return -1;
	}

	return run_tests(case_masks, thread_number, timeout);
}
