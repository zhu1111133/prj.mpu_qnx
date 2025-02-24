/**
 * Copyright 2024 <Copyright hobot>
 * @brief Invoking libbpu interface to implement model inference
 * @date 1/1/2024
 * @author yuan.liu
 */

#include <iostream>
#include <vector>
#include <pthread.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <cassert>
#include <map>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

#include <hb_bpu.h>
#include <hb_bpu_mem.h>
#include "hbrt4-c/hbrt4-c.h"
#include "hbrt4/hbrt4.hpp"

#include "bpu_os_libbpu.h"
#include "bpu_os_src.h"

int32_t test_bpu_core_init(hb_bpu_core_t &core, uint32_t core_mask,
			   hb_bpu_choose_t method)
{
	hb_bpu_err_t ret_status;

	ret_status = hb_bpu_core_open(&core, core_mask, method);
	FAIL_IF(ret_status != BPU_OK, "hb_bpu_core_open(%d) ret_status=%d\n",
		core_mask, ret_status);
	return 0;
}

int32_t test_bpu_task_process(hb_bpu_task_t  task_handle,
			      hb_task_type_t task_type, bpu_test_ctx_t *bpu_ctx)
{
	hb_bpu_err_t	ret_status;
	uint64_t	get_id = 0;
	int32_t		timeout = 3000;
	hb_bpu_task_t	wait_core_task;
	uint32_t	cap_num = 0;
	struct timespec task_set, task_done;

	// task_group
	if (bpu_ctx->group_prop > 0) {
		ret_status = hb_bpu_set_group_proportion(bpu_ctx->group_id,
							 bpu_ctx->group_prop);
		FAIL_IF(ret_status != BPU_OK,
			"hb_bpu_set_group_proportion(%d) ret_status=%d\n",
			bpu_ctx->group_id, ret_status);
	}
	if (bpu_ctx->group_id > 0) {
		ret_status =
			hb_bpu_task_set_group(task_handle, bpu_ctx->group_id);
		FAIL_IF(ret_status != BPU_OK,
			"hb_bpu_task_set_group(%d) ret_status=%d\n",
			bpu_ctx->group_id, ret_status);
	}

	// task_prio
	if (bpu_ctx->task_prio > 0) {
		ret_status =
			hb_bpu_task_set_prio(task_handle, bpu_ctx->task_prio);
		FAIL_IF(ret_status != BPU_OK,
			"hb_bpu_task_set_prio(%d) ret_status=%d\n",
			bpu_ctx->task_prio, ret_status);
	}

	// task_id
	if (bpu_ctx->task_id > 0) {
		ret_status = hb_bpu_task_set_id(task_handle, bpu_ctx->task_id);
		FAIL_IF(ret_status != BPU_OK,
			"hb_bpu_task_set_id(%ld) ret_status=%d\n",
			bpu_ctx->task_id, ret_status);
		ret_status = hb_bpu_task_get_id(task_handle, &get_id);
		FAIL_IF(ret_status != BPU_OK,
			"hb_bpu_task_get_id(%ld) ret_status=%d\n",
			bpu_ctx->task_id, ret_status);
		FAIL_IF(bpu_ctx->task_id != get_id,
			"hb_bpu_task_get_id(%ld) get_id != set_id.\n",
			bpu_ctx->task_id);
	}

	// process
	for (uint32_t i = 0; i < hb_bpu_core_num(); i++) {
		hb_bpu_core_cap(i, &cap_num);
		test_debug(BPU_TAG, "pipe(%d) hb_bpu_core_cap(%d) cap %d.\n",
			   bpu_ctx->thread_id, i, cap_num);
	}
	clock_gettime(CLOCK_MONOTONIC, &task_set);
	ret_status = hb_bpu_core_process(bpu_ctx->core, task_handle);

	test_debug(BPU_TAG, "pipe(%d) hb_bpu_core_process done.\n",
			   bpu_ctx->thread_id);

	// wait
	if (task_type == TASK_TYPE_TRIG_TASK) {
		ret_status = hb_bpu_task_wait(task_handle, timeout);
	} else if (task_type == TASK_TYPE_TRIG_CORE) {
		ret_status = hb_bpu_core_wait(bpu_ctx->core, &wait_core_task,
					      timeout);
		FAIL_IF(wait_core_task.opaque != task_handle.opaque,
			"hb_bpu_core_wait ret_status=%d\n", ret_status);
	}
	FAIL_IF(ret_status != BPU_OK, "hb_bpu_wait ret_status=%d\n",
		ret_status);
	clock_gettime(CLOCK_MONOTONIC, &task_done);
	bpu_ctx->bpu_time_sum += time_cost_ms(&task_set, &task_done);
	return 0;
}