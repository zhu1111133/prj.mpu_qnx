/**
 * Copyright 2024 <Copyright hobot>
 * @brief Invoking libbpu interface to implement model inference
 * @date 1/1/2024
 * @author yuan.liu
 */

#include <argp.h>
#include <cassert>
#include <iostream>
#include <map>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <vector>
#include <hb_bpu.h>
#include <hb_bpu_mem.h>
#include <cstring>
#include "hbrt4-c/hbrt4-c.h"
#include "hbrt4/hbrt4.hpp"
#include "hb_mem_mgr.h"
#include "hbmem.h"

#include "bpu_os_hbrt4.h"
#include "bpu_os_libbpu.h"
#include "bpu_os_src.h"
#include "bpu_process_with_model.h"
#include "common_utils.h"

#define vio_test_pr_fmt(fmt) "[SCENARIO BPU]:[%s][%d]" fmt, __func__, __LINE__

bpu_test_cmd_t g_bpu_cmd;
Hbrt4Logger g_logger;
Hbrt4Instance g_instance;
Hbrt4Hbm g_bpu_hbm;
Hbrt4Graph g_graph;
hb_bpu_core_t g_core;
bpu_test_ctx_t g_bpu_ctx[MAX_BPU_THREAD_NUM];

struct argp_option options[] = {
	{ "core_mask", 'c', "NUM", 0, "bpu core mask, calculated in bit 1:bpu0 2:bpu1 3:bpu0 bpu1" },
	{ "method", 'e', "NUM", 0, "bpu core choose method" },
	{ "task_type", 't', "NUM", 0, "task type, synchronous or asynchronous" },
	{ "task_id", 'i', "STR", 0, "task id of the user tag" },
	{ "task_prio", 'p', "STR", 0, "hardware priority of the task" },
	{ "group_prop", 'g', "STR", 0, "set one group use bpu proportion for limit special group's tasks" },
	{ "group_id", 'r', "STR", 0, "set the group id of the task" },
	{ "loop_time", 'l', "NUM", 0, "execution cycle time" },
	{ "is_output", 'o', "NUM", 0, "enable model inference output" },
	{ "input_data", 'd', "STR", 0, "input source path of model inference" },
	{ "pym_ratio", 'y', "STR", 0, "resolution ratio of pym data" },
	{ "input_stride", 's', "NUM", 0, "pyramid/resizer stride" },
	{ "hbm_file", 'm', "STR", 0, "model file path" },
	{ "graph_name", 'a', "STR", 0, "graph name" },
	{ "output_dir", 'u', "STR", 0, "inference result output path" },
	{ "thread_control", 'n', "NUM", 0, "number of concurrent tasks" },
	{ "est_load", 'b', "NUM", 0, "get the left estimate processing time which tasks in bpu core buffer ffo." },
	{ "compar_md5", 'f', "NUM", 0, "the inference result is compared with the md5 of the local file" },
	{ 0 }
};

void init_bpu_cmd(const char *bpu_hbm_file)
{
	vio_gtest_info("init_bpu_cmd start \n");
	//memset(&g_bpu_cmd, 0, sizeof(bpu_test_cmd_t));
	g_bpu_cmd.core_mask = 1;
	g_bpu_cmd.method = CHOOSE_BY_CAP;
	g_bpu_cmd.task_type = 0;
	g_bpu_cmd.task_prio_vc.push_back(0);
	g_bpu_cmd.task_prio_vc.push_back(1);
	g_bpu_cmd.task_prio_vc.push_back(2);
	g_bpu_cmd.task_prio_vc.push_back(3);
	g_bpu_cmd.loop_time = 1;
	g_bpu_cmd.thread_control = 1;
	g_bpu_cmd.input_file = NULL;
	g_bpu_cmd.pym_w_h.push_back(640);
	g_bpu_cmd.pym_w_h.push_back(448);
	g_bpu_cmd.input_stride = 640;
	g_bpu_cmd.hbm_file = bpu_hbm_file;
	g_bpu_cmd.is_output = 1;
	g_bpu_cmd.output_dir = "/app/testcase/S09_VPS/testsuite/";
	g_bpu_cmd.est_load = 0;
	g_bpu_cmd.compar_md5 = 0;
	g_bpu_cmd.alloc_type = 0;
	vio_gtest_info("init_bpu_cmd end \n");
}

void *test_est_load_thread(void *arg)
{
	uint32_t *est_load = (uint32_t *)arg;
	uint64_t time = 0;
	uint32_t max_prio = 1;

	while (*est_load) {
		for (uint32_t i = 0; i < hb_bpu_core_num(); i++) {
			for (uint32_t j = 0; j < max_prio + 1; j++) {
				hb_bpu_core_est_load(i, j, &time);
				vio_gtest_info("hb_bpu_core_est_load(%d) prio(%d) time %llu.\n", i, j, time);
			}
		}
		usleep(500 * 1000); // 500ms
	}

	pthread_exit(nullptr);
}

void bpu_task_process(bpu_test_ctx_t *bpu_ctx, char *address, uint32_t size)
{
	//int32_t			   ret = 0;
	Hbrt4VariableInputSemantic input_semantic;
	// user configuration
	char *input_data = nullptr;
	std::map<Hbrt4Memspace, Hbrt4Buffer, hbrt4::CmpObjectByPtr<Hbrt4Memspace> > buffers;
	std::map<Hbrt4Variable, Hbrt4Value, hbrt4::CmpObjectByPtr<Hbrt4Variable> > values;
	std::vector<hb_bpu_map_t> buffers_map;
	std::vector<std::vector<hb_bpu_map_t> > values_map;
	std::vector<std::vector<size_t> > user_strides = { std::vector<size_t>(4), std::vector<size_t>(4) };
	char output_path[50];

	// Read input file data
	//ret = read_input_file(bpu_ctx->input_file, &input_data);
	//CHECK_STATUS(ret);

	input_data = address;

	vio_gtest_info("bpu_task_process,address = %p, size =%d \n", (void *)address, size);

	// The application graph uses memory
	allocateBuffers(buffers, buffers_map, bpu_ctx);

	vio_gtest_info("bpu_task_process,bpu_ctx->pym_w =%d, bpu_ctx->pym_h =%d \n", bpu_ctx->pym_w, bpu_ctx->pym_h);
	// Request user memory and populate user data
	if (!bpu_ctx->pym_w) {
		input_semantic = prepareInputData(input_data, NULL, user_strides, buffers, values, values_map, bpu_ctx);
	} else {
		input_semantic = prepareInputData(input_data, input_data + bpu_ctx->pym_w * bpu_ctx->pym_h,
						  user_strides, buffers, values, values_map, bpu_ctx);
	}

	vio_gtest_info("bpu_task_process,prepareInputData end\n");
	if (bpu_ctx->is_output) {
		snprintf(output_path, 50, "%s_%d", bpu_ctx->output_dir, bpu_ctx->thread_id);
	}
	for (int32_t i = 0; i < bpu_ctx->loop_time; i++) {
		// Loop inference using the same model data
		runGraph(buffers, values, bpu_ctx);
		vio_gtest_info("bpu_task_process,runGraph end\n");
		// Save model inference results, md5 comparison Optional
		if (bpu_ctx->is_output) {
			saveOutput(bpu_ctx->graph, buffers, output_path, bpu_ctx->compar_md5,
				   bpu_ctx->compar_md5_count);
		}
	}

	// Free all user memory
	freeBuffers(buffers, bpu_ctx->alloc_type, buffers_map);
	if (input_semantic != HBRT4_VARIABLE_INPUT_SEMANTIC_NORMAL) {
		freeValues(values, bpu_ctx->alloc_type, values_map);
	}
	vio_gtest_info("bpu_task_process,freeBuffers\n");
	//user_data_deinit(NULL, bpu_ctx->is_output, output_path);
}

int32_t bpu_init_with_model(const char *bpu_hbm_file)
{
	int32_t ret = 0;
	vio_gtest_info("bpu_init_with_model start\n");
	ret = hb_mem_module_open();
	FAIL_IF(ret != 0, "hb_mem_module_open() ret=%d\n", ret);

	init_bpu_cmd(bpu_hbm_file);
	vio_gtest_info("init_bpu_cmd end\n");
	// Model loading preparation
	Hbrt4Logger logger = createLogger();
	Hbrt4Instance instance = createInstance(logger);
	Hbrt4Hbm hbm = loadHbm(g_bpu_cmd.hbm_file, instance);
	Hbrt4Graph graph = getGraph(hbm, g_bpu_cmd.graph_name);

	vio_gtest_info("test_bpu_core_init start\n");
	// Open the bpu core / hb_mem
	hb_bpu_core_t core;
	ret = test_bpu_core_init(core, g_bpu_cmd.core_mask, g_bpu_cmd.method);
	if (ret) {
		printf("test_bpu_core_init fail, ret =%d\n", ret);
		return ret;
	}
	vio_gtest_info("test_bpu_core_init end\n");
	g_logger = logger;
	g_instance = instance;
	g_bpu_hbm = hbm;
	g_graph = graph;
	g_core = core;

	return 0;
}

void bpu_process(uint32_t pipe_id, char *address, uint32_t size)
{
	if (pipe_id >= MAX_BPU_THREAD_NUM) {
		vio_gtest_err("invalid pipe_id=%d\n", pipe_id);
		return;
	}
	// Configure the context
	test_config_thread_ctx(g_bpu_cmd, g_core, g_instance, g_graph, pipe_id, g_bpu_ctx[pipe_id]);

	bpu_task_process(&g_bpu_ctx[pipe_id], address, size);
}
void bpu_deinit_with_model(void)
{
	// release resource
	hb_mem_module_close();
	hb_bpu_core_close(g_core);
	hbrt4HbmDestroy(&g_bpu_hbm);
	hbrt4InstanceDestroy(&g_instance);
	hbrt4LoggerDestroy(&g_logger);
}