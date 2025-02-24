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
#include <fstream>
#include <time.h>

#include "bpu_os_src.h"

void test_config_thread_ctx(bpu_test_cmd_t bpu_cmd, hb_bpu_core_t core,
			    Hbrt4Instance instance, Hbrt4Graph graph,
			    uint32_t num, bpu_test_ctx_t &bpu_ctx)
{
	// The value is the same for each thread
	bpu_ctx.core = core;
	bpu_ctx.task_type = bpu_cmd.task_type;
	bpu_ctx.loop_time = bpu_cmd.loop_time;
	bpu_ctx.is_output = bpu_cmd.is_output;
	bpu_ctx.input_stride = bpu_cmd.input_stride;
	bpu_ctx.alloc_type = bpu_cmd.alloc_type;
	bpu_ctx.input_file = bpu_cmd.input_file;
	bpu_ctx.alloc_type = bpu_cmd.alloc_type;
	bpu_ctx.output_dir = bpu_cmd.output_dir;
	bpu_ctx.compar_md5 = bpu_cmd.compar_md5;
	bpu_ctx.instance = instance;
	bpu_ctx.graph = graph;
	bpu_ctx.cap_mode = bpu_cmd.cap_mode;
	bpu_ctx.task_pid = bpu_cmd.task_pid;
	bpu_ctx.error_mem_test = bpu_cmd.error_mem_test;
	if (bpu_cmd.pym_ratio != nullptr) {
		bpu_ctx.pym_w = bpu_cmd.pym_w_h[0];
		bpu_ctx.pym_h = bpu_cmd.pym_w_h[1];
	}

	// The value is different for each thread
	bpu_ctx.thread_id = num;
	if (bpu_cmd.task_id != nullptr) {
		bpu_ctx.task_id = bpu_cmd.task_id_vc[num];
	}
	if (bpu_cmd.task_prio != nullptr) {
		bpu_ctx.task_prio = bpu_cmd.task_prio_vc[num];
	}
	if (bpu_cmd.group_prop != nullptr) {
		bpu_ctx.group_prop = bpu_cmd.group_prop_vc[num];
	}
	if (bpu_cmd.group_id != nullptr) {
		bpu_ctx.group_id = bpu_cmd.group_id_vc[num];
	}

	return;
}

void test_config_thread_ctx_dnn(bpu_test_cmd_t bpu_cmd, hb_bpu_core_t core,
				uint32_t num, bpu_test_ctx_t &bpu_ctx)
{
	// The value is the same for each thread
	bpu_ctx.core = core;
	bpu_ctx.task_type = bpu_cmd.task_type;
	bpu_ctx.loop_time = bpu_cmd.loop_time;
	bpu_ctx.is_output = bpu_cmd.is_output;
	bpu_ctx.input_stride = bpu_cmd.input_stride;
	bpu_ctx.alloc_type = bpu_cmd.alloc_type;
	bpu_ctx.input_file = bpu_cmd.input_file;
	bpu_ctx.alloc_type = bpu_cmd.alloc_type;
	bpu_ctx.output_dir = bpu_cmd.output_dir;
	bpu_ctx.compar_md5 = bpu_cmd.compar_md5;
	bpu_ctx.cap_mode = bpu_cmd.cap_mode;
	bpu_ctx.task_pid = bpu_cmd.task_pid;
	if (bpu_cmd.pym_ratio != nullptr) {
		bpu_ctx.pym_w = bpu_cmd.pym_w_h[0];
		bpu_ctx.pym_h = bpu_cmd.pym_w_h[1];
	}

	// The value is different for each thread
	bpu_ctx.thread_id = num;
	if (bpu_cmd.task_id != nullptr) {
		bpu_ctx.task_id = bpu_cmd.task_id_vc[num];
	}
	if (bpu_cmd.task_prio != nullptr) {
		bpu_ctx.task_prio = bpu_cmd.task_prio_vc[num];
	}
	if (bpu_cmd.group_prop != nullptr) {
		bpu_ctx.group_prop = bpu_cmd.group_prop_vc[num];
	}
	if (bpu_cmd.group_id != nullptr) {
		bpu_ctx.group_id = bpu_cmd.group_id_vc[num];
	}

	return;
}

int32_t read_input_file(char *file_name, char **buffer, uint32_t flag)
{
	uint32_t file_size;

	if (file_name == nullptr) {
		test_err(BPU_TAG, "file_name is nullptr\n");
		return -1;
	}

	std::ifstream input_file(file_name, std::ifstream::binary);
	if (!input_file.is_open()) {
		test_err(BPU_TAG, "input_file is nullptr\n");
		return -1;
	}
	input_file.seekg(0, std::ifstream::end);
	file_size = input_file.tellg();
	if (file_size == 0) {
		test_err(BPU_TAG, "file_size is 0\n");
		return -1;
	}
	input_file.seekg(0, std::ifstream::beg);
	if (flag == 2) {
		*buffer = new char[sizeof(char) * file_size + 16];
	} else {
		*buffer = new char[sizeof(char) * file_size];
	}
	if (!(*buffer)) {
		test_err(BPU_TAG, "buffer is nullptr\n");
		return -1;
	}
	input_file.read(*buffer, file_size);

	input_file.close();

	return 0;
}

void user_data_deinit(char *buffer, uint32_t is_output, char *output_path)
{
	if (buffer != nullptr) {
		delete[] buffer;
	}

	if (is_output && output_path != nullptr) {
		delete[] output_path;
	}

	return;
}

void parse_input_int(char *cmd_str, std::vector<uint32_t> &u32_vc)
{
	char   *p = cmd_str;
	char   *f = nullptr;
	int32_t i = 0;
	char	delim[] = ",";

	if (cmd_str == nullptr) {
		printf("parse cmd_str is nullptr\n");
		return;
	}

	f = strtok(p, delim);
	while (f != nullptr) {
		u32_vc.push_back(atoi(f));
		i++;
		f = strtok(nullptr, delim);
	}

	return;
}

int time_cost_ms(struct timespec *start, struct timespec *end)
{
	int time_ms = -1;
	time_ms = (end->tv_sec - start->tv_sec) * 1000 +
		  (end->tv_nsec - start->tv_nsec) / 1000000;
	return time_ms;
}

int test_shell_command(const char *user_command)
{
	FILE *fp;
	char  command[50];

	snprintf(command, 50, "%s", user_command);
	fp = popen(command, "r");
	if (fp == NULL) {
		printf("popen error");
		return -1;
	}

	pclose(fp);

	return 0;
}