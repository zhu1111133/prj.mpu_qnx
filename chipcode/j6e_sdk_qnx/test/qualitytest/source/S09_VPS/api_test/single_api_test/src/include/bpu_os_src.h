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

#include <hb_bpu.h>
#include <hb_bpu_mem.h>
#include "hbrt4-c/hbrt4-c.h"
#include "hbrt4/hbrt4.hpp"
#include "hb_mem_mgr.h"
#include "hbmem.h"

//#include "isp_test_utils.h"
#include "common_utils.h"

#define BPU_TAG "BPU_TEST"
#define MAX_BPU_THREAD_NUM (10)

#define FAIL_IF(expression, format, ...)                  \
	if (expression) {                                 \
		vio_gtest_info(BPU_TAG, format, ##__VA_ARGS__); \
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
	const char	     *hbm_file;
	const char	     *graph_name;
	char		     *output_dir;
	uint32_t	      alloc_type;
	uint32_t	      est_load;
	uint32_t	      compar_md5;
	std::vector<uint32_t> task_id_vc;
	std::vector<uint32_t> task_prio_vc;
	std::vector<uint32_t> group_prop_vc;
	std::vector<uint32_t> group_id_vc;
	std::vector<uint32_t> pym_w_h;
} bpu_test_cmd_t;

typedef struct bpu_test_ctx_s {
	// The value is the same for each thread
	hb_bpu_core_t core;
	uint32_t      task_type;
	uint32_t      loop_time;
	char	     *input_file;
	uint32_t      is_output;
	uint32_t      input_stride;
	uint32_t      alloc_type;
	char	     *output_dir;
	Hbrt4Instance instance;
	Hbrt4Graph    graph;
	// The value is different for each thread
	pthread_t     bpu_thread;
	int32_t	      thread_id;
	uint32_t      group_prop;
	uint32_t      group_id;
	uint32_t      task_prio;
	uint64_t      task_id;
	char	     *addr_0;
	char	     *addr_1;
	uint32_t      compar_md5;
	uint32_t      compar_md5_count;
	uint32_t      pym_w;
	uint32_t      pym_h;
} bpu_test_ctx_t;

void test_config_thread_ctx(bpu_test_cmd_t bpu_cmd, hb_bpu_core_t core,
			    Hbrt4Instance instance, Hbrt4Graph graph,
			    uint32_t num, bpu_test_ctx_t &bpu_ctx);

int32_t read_input_file(char *file_name, char **buffer);

void user_data_deinit(char *buffer, uint32_t is_output, char *output_path);

void parse_input_int(char *cmd_str, std::vector<uint32_t> &u32_vc);

#endif