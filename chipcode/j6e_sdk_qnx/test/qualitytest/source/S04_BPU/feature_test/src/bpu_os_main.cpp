/**
 * Copyright 2024 <Copyright hobot>
 * @brief Invoking libbpu interface to implement model inference
 * @date 1/1/2024
 * @author yuan.liu
 */

#include <argp.h>
#include <hb_bpu.h>
#include <hb_bpu_mem.h>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

#include <cassert>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>

#include "bpu_os_hbrt4.h"
#include "bpu_os_libbpu.h"
#include "bpu_os_src.h"
#include "common_log.h"
#include "hb_mem_mgr.h"
#include "hbmem.h"
#include "hbrt4-c/hbrt4-c.h"
#include "hbrt4/hbrt4.hpp"

bpu_test_cmd_t g_bpu_cmd;

struct argp_option options[] = {
	{ "core_mask", 'c', "NUM", 0,
	  "bpu core mask, calculated in bit 1:bpu0 2:bpu1 3:bpu0 bpu1" },
	{ "method", 'e', "NUM", 0, "bpu core choose method" },
	{ "task_type", 't', "NUM", 0,
	  "task type, synchronous or asynchronous" },
	{ "task_id", 'i', "STR", 0, "task id of the user tag" },
	{ "task_prio", 'p', "STR", 0, "hardware priority of the task" },
	{ "group_prop", 'r', "STR", 0,
	  "set one group use bpu proportion for limit special group's tasks" },
	{ "group_id", 'g', "STR", 0, "set the group id of the task" },
	{ "loop_time", 'l', "NUM", 0, "execution cycle time" },
	{ "is_output", 'o', "NUM", 0, "enable model inference output" },
	{ "input_data", 'd', "STR", 0, "input source path of model inference" },
	{ "pym_ratio", 'y', "STR", 0, "resolution ratio of pym data" },
	{ "input_stride", 's', "NUM", 0, "pyramid/resizer stride" },
	{ "hbm_file", 'm', "STR", 0, "model file path" },
	{ "graph_name", 'a', "STR", 0, "graph name" },
	{ "output_dir", 'u', "STR", 0, "inference result output path" },
	{ "thread_control", 'n', "NUM", 0, "number of concurrent tasks" },
	{ "alloc_type", 'j', "NUM", 0, "request the input data memory mode" },
	{ "est_load", 'b', "NUM", 0,
	  "get the left estimate processing time which tasks in bpu core buffer "
	  "ffo." },
	{ "compar_md5", 'f', "NUM", 0,
	  "the inference result is compared with the md5 of the local file" },
	{ "core_loop", 'k', "NUM", 0,
	  "number of times the bpu core is repeatedly opened and closed" },
	{ "cap_mode", 'h', "NUM", 0,
	  "distinguish between different sampling modes" },
	{ "roi_data", 'q', "STR", 0,
	  "the coordinate value of the roi data combined" },
	{ "task_pid", 'v', "STR", 0,
	  "id of the process in which the bpu task is running" },
	{ "fps_ctl", 'w', "NUM", 0, "frame rate control" },
	{ "error_mem_test", 'z', "NUM", 0, "test deal the error mem" },

	{ 0 }
};

error_t parse_opt(int key, char *arg, struct argp_state *state)
{
	switch (key) {
	case 'c':
		g_bpu_cmd.core_mask = atoi(arg);
		break;
	case 'e':
		g_bpu_cmd.method = static_cast<hb_bpu_choose_t>(atoi(arg));
		break;
	case 't':
		g_bpu_cmd.task_type = atoi(arg);
		break;
	case 'i':
		g_bpu_cmd.task_id = arg;
		parse_input_int(g_bpu_cmd.task_id, g_bpu_cmd.task_id_vc);
		break;
	case 'p':
		g_bpu_cmd.task_prio = arg;
		parse_input_int(g_bpu_cmd.task_prio, g_bpu_cmd.task_prio_vc);
		break;
	case 'r':
		g_bpu_cmd.group_prop = arg;
		parse_input_int(g_bpu_cmd.group_prop, g_bpu_cmd.group_prop_vc);
		break;
	case 'g':
		g_bpu_cmd.group_id = arg;
		parse_input_int(g_bpu_cmd.group_id, g_bpu_cmd.group_id_vc);
		break;
	case 'l':
		g_bpu_cmd.loop_time = atoi(arg);
		break;
	case 'o':
		g_bpu_cmd.is_output = atoi(arg);
		break;
	case 'n':
		g_bpu_cmd.thread_control = atoi(arg);
		break;
	case 'd':
		g_bpu_cmd.input_file = arg;
		break;
	case 'y':
		g_bpu_cmd.pym_ratio = arg;
		parse_input_int(g_bpu_cmd.pym_ratio, g_bpu_cmd.pym_w_h);
		break;
	case 's':
		g_bpu_cmd.input_stride = atoi(arg);
		break;
	case 'm':
		strcpy(g_bpu_cmd.hbm_file, arg);
		break;
	case 'a':
		g_bpu_cmd.graph_name = arg;
		break;
	case 'u':
		g_bpu_cmd.output_dir = arg;
		break;
	case 'j':
		g_bpu_cmd.alloc_type = atoi(arg);
		break;
	case 'b':
		g_bpu_cmd.est_load = atoi(arg);
		break;
	case 'f':
		g_bpu_cmd.compar_md5 = atoi(arg);
		break;
	case 'k':
		g_bpu_cmd.core_loop = atoi(arg);
		break;
	case 'h':
		g_bpu_cmd.cap_mode = atoi(arg);
		break;
	case 'q':
		g_bpu_cmd.roi_data = arg;
		parse_input_int(g_bpu_cmd.roi_data, g_bpu_cmd.roi_data_vc);
		break;
	case 'v':
		g_bpu_cmd.task_pid = atoi(arg);
		break;
	case 'w':
		g_bpu_cmd.fps_ctl = atoi(arg);
		break;
	case 'z':
		g_bpu_cmd.error_mem_test = atoi(arg);
		break;
	default:
		break;
	}

	return 0;
}

void *test_est_load_thread(void *arg)
{
	uint32_t *est_load = (uint32_t *)arg;
	uint64_t  time = 0;
	uint32_t  max_prio = 1;

	while (*est_load) {
		for (uint32_t i = 0; i < hb_bpu_core_num(); i++) {
			for (uint32_t j = 0; j < max_prio + 1; j++) {
				hb_bpu_core_est_load(i, j, &time);
				test_debug(
					BPU_TAG,
					"hb_bpu_core_est_load(%d) prio(%d) time %lu.\n",
					i, j, time);
			}
		}
		usleep(500 * 1000); // 500ms
	}

	pthread_exit(nullptr);
}

void *test_bpu_task_send_thread(void *arg)
{
	int32_t			   ret = 0;
	Hbrt4VariableInputSemantic input_semantic;
	bpu_test_ctx_t		  *bpu_ctx = (bpu_test_ctx_t *)arg;
	// user configuration
	char			  *input_data = nullptr;
	std::map<Hbrt4Memspace, Hbrt4Buffer,
		 hbrt4::CmpObjectByPtr<Hbrt4Memspace> >
		buffers;
	std::map<Hbrt4Variable, Hbrt4Value, hbrt4::CmpObjectByPtr<Hbrt4Variable> >
						values;
	std::vector<hb_bpu_map_t>		buffers_map;
	std::vector<std::vector<hb_bpu_map_t> > values_map;
	std::vector<std::vector<size_t> >	user_strides = {
		      std::vector<size_t>(4), std::vector<size_t>(4),
		      std::vector<size_t>(4)
	};
	std::vector<std::vector<size_t> > user_dims = {
		std::vector<size_t>(4), std::vector<size_t>(4),
		std::vector<size_t>(4)
	};
	struct timespec graph_set, graph_done;
	int32_t		time_ms = -1;
	char	       *output_path = new char[50];

	// Read input file data
	ret = read_input_file(bpu_ctx->input_file, &input_data,
			      g_bpu_cmd.cap_mode);
	CHECK_STATUS(ret);

	// The application graph uses memory
	allocateBuffers(buffers, buffers_map, bpu_ctx);

	// 通过-h入参来控制解析的输入数据模式
	if (g_bpu_cmd.cap_mode == 0) {
		//处理DDR数据
		input_semantic = prepareInputData(input_data, NULL,
						  user_strides, buffers, values,
						  values_map, bpu_ctx,
						  user_dims);
	} else if (g_bpu_cmd.cap_mode == 1) {
		//处理pyramid数据
		input_semantic = prepareInputData(
			input_data,
			input_data + bpu_ctx->pym_w * bpu_ctx->pym_h,
			user_strides, buffers, values, values_map, bpu_ctx,
			user_dims);
	} else if (g_bpu_cmd.cap_mode == 2) {
		//处理resizer数据
		user_dims[0][0] = 1;
		user_dims[0][1] = bpu_ctx->pym_w;
		user_dims[0][2] = bpu_ctx->pym_h;
		user_dims[0][3] = 1;

		user_dims[1][0] = 1;
		user_dims[1][1] = bpu_ctx->pym_w / 2;
		user_dims[1][2] = bpu_ctx->pym_h / 2;
		user_dims[1][3] = 2;

		user_dims[2][0] = 1;
		user_dims[2][1] = 4;

		user_strides[0][3] = 1;
		user_strides[0][2] = 1;
		user_strides[0][1] = user_dims[0][2] * user_strides[0][2];
		user_strides[0][0] = user_dims[0][1] * user_strides[0][1];

		user_strides[1][3] = 1;
		user_strides[1][2] = 2;
		user_strides[1][1] = user_dims[1][2] * user_strides[1][2];
		user_strides[1][0] = user_dims[1][1] * user_strides[1][1];

		user_strides[2][0] = 4;
		user_strides[2][1] = 16;

		size_t input_data_length = strlen(input_data);
		memcpy(input_data + input_data_length - 16,
		       g_bpu_cmd.roi_data_vc.data(),
		       g_bpu_cmd.roi_data_vc.size());

		input_semantic = prepareInputData(
			input_data,
			input_data + bpu_ctx->pym_w * bpu_ctx->pym_h,
			user_strides, buffers, values, values_map, bpu_ctx,
			user_dims);
	} else {
		test_err(BPU_TAG, "create test_bpu_task_send ret=%d\n", -1);
	}

	if (bpu_ctx->is_output) {
		snprintf(output_path, 50, "%s_%d", bpu_ctx->output_dir,
			 bpu_ctx->thread_id);
	}
	if (bpu_ctx->loop_time == 0) {
		while (1) {
			clock_gettime(CLOCK_MONOTONIC, &graph_set);
			// Loop inference using the same model data
			runGraph(buffers, values, bpu_ctx);
			clock_gettime(CLOCK_MONOTONIC, &graph_done);
			time_ms = time_cost_ms(&graph_set, &graph_done);
			test_debug(BPU_TAG, "graph delay(%d).\n", time_ms);

			// Save model inference results, md5 comparison Optional
			if (bpu_ctx->is_output) {
				saveOutput(bpu_ctx->graph, buffers, output_path,
					   bpu_ctx->compar_md5,
					   bpu_ctx->compar_md5_count);
			}

			if (g_bpu_cmd.fps_ctl) {
				float delay_time =
					(float)(1000 / g_bpu_cmd.fps_ctl);
				if ((delay_time - (float)time_ms) > 0) {
					usleep((delay_time - (float)time_ms) *
					       1000);
				}
			}
		}
	}
	for (uint32_t i = 0; i < bpu_ctx->loop_time; i++) {
		clock_gettime(CLOCK_MONOTONIC, &graph_set);
		// Loop inference using the same model data
		runGraph(buffers, values, bpu_ctx);
		clock_gettime(CLOCK_MONOTONIC, &graph_done);
		time_ms = time_cost_ms(&graph_set, &graph_done);
		test_debug(BPU_TAG, "graph delay(%d).\n", time_ms);

		// Save model inference results, md5 comparison Optional
		if (bpu_ctx->is_output) {
			saveOutput(bpu_ctx->graph, buffers, output_path,
				   bpu_ctx->compar_md5,
				   bpu_ctx->compar_md5_count);
		}

		if (g_bpu_cmd.fps_ctl) {
			float delay_time = (float)(1000 / g_bpu_cmd.fps_ctl);
			if ((delay_time - (float)time_ms) > 0) {
				usleep((delay_time - (float)time_ms) * 1000);
			}
		}
	}

	// Free all user memory
	freeBuffers(buffers, bpu_ctx->alloc_type, buffers_map, bpu_ctx);
	if (input_semantic != HBRT4_VARIABLE_INPUT_SEMANTIC_NORMAL) {
		freeValues(values, bpu_ctx->alloc_type, values_map, bpu_ctx);
	}
	user_data_deinit(input_data, bpu_ctx->is_output, output_path);

	pthread_exit(nullptr);
}

int main(int argc, char **argv)
{
	int32_t			    ret = 0;
	int32_t			    thread_status;
	std::vector<bpu_test_ctx_t> bpu_ctx(MAX_BPU_THREAD_NUM);
	struct argp		    argp = { options, parse_opt, 0, 0 };
	pthread_t		    est_load_th;
	int32_t			    est_load_th_status = -1;
	uint32_t		    est_load = 0;
	Hbrt4Graph		    graph;
	hb_bpu_core_t		    core;

	argp_parse(&argp, argc, argv, 0, 0, 0);

	ret = hb_mem_module_open();
	FAIL_IF(ret != 0, "hb_mem_module_open() ret=%d\n", ret);

	// Model loading preparation
	Hbrt4Logger   logger = createLogger();
	Hbrt4Instance instance = createInstance(logger);
	Hbrt4Hbm      hbm = loadHbm(g_bpu_cmd.hbm_file, instance);
	size_t	      GraphNum = getGraphNum(hbm);
	size_t        Grap_Idx = 0;

	// repeatedly turn the bpu core on and off
	for (uint32_t r = 0; r < g_bpu_cmd.core_loop; r++) {
		thread_status = 0xffffffff;
		est_load = g_bpu_cmd.est_load;
		// Open the bpu core / hb_mem
		ret = test_bpu_core_init(core, g_bpu_cmd.core_mask,
					 g_bpu_cmd.method);
		if (ret) {
			goto exit;
		}
		
        graph = getGraph(hbm, g_bpu_cmd.graph_name, Grap_Idx);
		// Traverse multiple models in hbm
		for (; Grap_Idx < GraphNum; Grap_Idx++) {
			for (int32_t i = 0; i < g_bpu_cmd.thread_control; i++) {
				// Configure the context for each thread
				test_config_thread_ctx(g_bpu_cmd, core,
						       instance, graph, i,
						       bpu_ctx[i]);

				// Create thread
				ret = pthread_create(&bpu_ctx[i].bpu_thread,
						     nullptr,
						     test_bpu_task_send_thread,
						     (void *)&bpu_ctx[i]);
				if (ret != 0) {
					test_err(
						BPU_TAG,
						"create test_bpu_task_send ret=%d\n",
						ret);
					thread_status ^= 1 << i;
				}
			}

			if (est_load) {
				est_load_th_status =
					pthread_create(&est_load_th, nullptr,
						       test_est_load_thread,
						       (void *)&est_load);
			}

			for (int32_t i = 0; i < g_bpu_cmd.thread_control; i++) {
				if (thread_status & ((1 << i))) {
					pthread_join(bpu_ctx[i].bpu_thread,
						     nullptr);
				}
			}

			if (est_load && est_load_th_status == 0) {
				est_load = 0;
				pthread_join(est_load_th, nullptr);
			}
		}

		// release resource
		hb_bpu_core_close(core);
	}

exit:
	hb_mem_module_close();
	hbrt4HbmDestroy(&hbm);
	hbrt4InstanceDestroy(&instance);
	hbrt4LoggerDestroy(&logger);

	return 0;
}