#ifndef __BPU_OS_SRC_H__
#define __BPU_OS_SRC_H__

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
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <string.h>

#include <hb_bpu.h>
#include <hb_bpu_mem.h>
#include "hbrt4-c/hbrt4-c.h"
#include "hbrt4/hbrt4.hpp"
#include "hb_mem_mgr.h"
#include "hbmem.h"

#include "common_log.h"
#include "bpu_os_src.h"

#define BPU_TAG "BPU_TEST"
#define MAX_BPU_THREAD_NUM (10)

#define FAIL_IF(expression, format, ...)                  \
	if (expression) {                                 \
		test_err(BPU_TAG, format, ##__VA_ARGS__); \
		return -1;                                \
	}

#define CHECK_STATUS(expr)                           \
	{                                            \
		const auto local_status = (expr);    \
		if (local_status) {                  \
			std::cerr << "API errors\n"; \
			abort();                     \
		}                                    \
	}

typedef struct bpu_test_cmd_s {
	uint32_t	      core_mask;
	hb_bpu_choose_t	      method;
	uint32_t	      task_type;
	char		     *task_id;
	char		     *task_prio;
	char		     *group_prop;
	char		     *group_id;
	uint32_t	      loop_time;
	uint32_t	      is_output;
	int32_t		      thread_control;
	char		     *input_file;
	char		     *pym_ratio;
	uint32_t	      input_stride;
	char		      hbm_file[100];
	const char	     *graph_name;
	char		     *output_dir;
	uint32_t	      alloc_type;
	uint32_t	      est_load;
	uint32_t	      compar_md5;
	uint32_t	      core_loop;
	uint32_t	      cap_mode;
	char		     *roi_data;
	int32_t		      task_pid;
	int32_t		      fps_ctl;
	int32_t		      error_mem_test;
	std::vector<uint32_t> task_id_vc;
	std::vector<uint32_t> task_prio_vc;
	std::vector<uint32_t> group_prop_vc;
	std::vector<uint32_t> group_id_vc;
	std::vector<uint32_t> pym_w_h;
	std::vector<uint32_t> roi_data_vc;

	bpu_test_cmd_s()
	{
		core_mask = 0x1;
		method = CHOOSE_BY_EST_LOAD;
		task_type = 0;
		task_id = nullptr;
		task_prio = nullptr;
		group_prop = nullptr;
		group_id = nullptr;
		loop_time = 10;
		is_output = 0;
		thread_control = 1;
		input_file = nullptr;
		pym_ratio = nullptr;
		input_stride = 0;
		graph_name = nullptr;
		output_dir = nullptr;
		alloc_type = 0;
		est_load = 0;
		compar_md5 = 0;
		core_loop = 1;
		cap_mode = 0;
		roi_data = nullptr;
		task_pid = 0;
		fps_ctl = 0;
		error_mem_test = 0;
	}
} bpu_test_cmd_t;

typedef struct bpu_test_ctx_s {
	// The value is the same for each thread
	hb_bpu_core_t	     core;
	uint32_t	     task_type;
	uint32_t	     loop_time;
	char		    *input_file;
	uint32_t	     is_output;
	uint32_t	     input_stride;
	uint32_t	     alloc_type;
	char		    *output_dir;
	Hbrt4Instance	     instance;
	Hbrt4Graph	     graph;
	// The value is different for each thread
	pthread_t	     bpu_thread;
	int32_t		     thread_id;
	uint32_t	     group_prop;
	uint32_t	     group_id;
	uint32_t	     task_prio;
	uint64_t	     task_id;
	char		    *addr_0;
	char		    *addr_1;
	uint32_t	     compar_md5;
	uint32_t	     compar_md5_count;
	uint32_t	     pym_w;
	uint32_t	     pym_h;
	uint32_t	     cap_mode;
	uint32_t	     bpu_time_sum;
	uint32_t	     bpu_core_node_sum;
	uint32_t	     task_pid;
	hb_mem_common_buf_t common_buf_ctx;
	hb_bpu_map_t     error_map;
	int32_t		      error_mem_test;

	bpu_test_ctx_s()
	{
		task_type = 0;
		loop_time = 1;
		input_file = nullptr;
		is_output = 0;
		input_stride = 0;
		alloc_type = 0;
		output_dir = nullptr;
		thread_id = 0;
		group_prop = 0;
		group_id = 0;
		task_prio = 0;
		task_id = 0;
		addr_0 = nullptr;
		addr_1 = nullptr;
		compar_md5 = 0;
		compar_md5_count = 0;
		pym_w = 0;
		pym_h = 0;
		cap_mode = 0;
		bpu_time_sum = 0;
		bpu_core_node_sum = 0;
		task_pid = 0;
		common_buf_ctx.virt_addr = nullptr;
		error_mem_test = 0;
	}
} bpu_test_ctx_t;

void test_config_thread_ctx(bpu_test_cmd_t bpu_cmd, hb_bpu_core_t core,
			    Hbrt4Instance instance, Hbrt4Graph graph,
			    uint32_t num, bpu_test_ctx_t &bpu_ctx);

void test_config_thread_ctx_dnn(bpu_test_cmd_t bpu_cmd, hb_bpu_core_t core,
			    uint32_t num, bpu_test_ctx_t &bpu_ctx);

int32_t read_input_file(char *file_name, char **buffer, uint32_t flag);

void user_data_deinit(char *buffer, uint32_t is_output, char *output_path);

void parse_input_int(char *cmd_str, std::vector<uint32_t> &u32_vc);

int time_cost_ms(struct timespec *start, struct timespec *end);

int test_shell_command(const char *user_command);

#endif