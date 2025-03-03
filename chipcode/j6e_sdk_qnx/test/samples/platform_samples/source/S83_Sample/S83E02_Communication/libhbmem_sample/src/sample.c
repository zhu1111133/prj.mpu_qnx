/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <getopt.h>
#include <pthread.h>
#include <sys/stat.h>
#include <time.h>
#include <sys/time.h>
#include <signal.h>
#include <fcntl.h>
#include <ctype.h>

#include "sample_common.h"
int sample_mode = 0;

void print_usage(const char *prog)
{
	printf("Usage: %s \n", prog);
	puts("sample_hbmem -m 0 \n");
	exit(1);
}

void parse_opts(int argc, char *argv[])
{
	while (1) {
		static const char short_options[] =
			"s:m:a:";
		static const struct option long_options[] = {
			{"mode", 1, 0, 'm'},
			{NULL, 0, 0, 0},
		};

		int cmd_ret;

		cmd_ret =
			getopt_long(argc, argv, short_options, long_options, NULL);

		if (cmd_ret == -1)
			break;

		switch (cmd_ret) {
		case 'm':
			sample_mode = atoi(optarg);
			printf("sample_mode = %d\n", sample_mode);
			break;
		default:
			print_usage(argv[0]);
			break;
		}
	}
}

int main(int argc, char *argv[])
{
	parse_opts(argc, argv);

	if (sample_mode == 1) {
		sample_alloc_com_buf();
	} else if (sample_mode == 2) {
		sample_alloc_com_buf_with_cache();
	} else if (sample_mode == 3) {
		sample_alloc_com_buf_with_heapmask();
	} else if (sample_mode == 4) {
		sample_alloc_graph_buf();
	} else if (sample_mode == 5) {
		sample_alloc_graph_buf_with_heapmask();
	} else if (sample_mode == 6) {
		sample_alloc_graph_buf_group();
	} else if (sample_mode == 7) {
		sample_alloc_graph_buf_group_heapmask();
	} else if (sample_mode == 8) {
		sample_share_com_buffer();
	} else if (sample_mode == 9) {
		sample_share_com_buffer_use_consume_cnt();
	} else if (sample_mode == 10) {
		sample_share_com_buffer_fork_process_scenario();
	} else if (sample_mode == 11) {
		sample_share_graph_buffer();
	} else if (sample_mode == 12) {
		sample_share_graph_buffer_use_consume_cnt();
	} else if (sample_mode == 13) {
		sample_share_graph_buffer_fork_process_scenario();
	} else if (sample_mode == 14) {
		sample_share_graph_buffer_group();
	} else if (sample_mode == 15) {
		sample_share_graph_buffer_group_use_consume_cnt();
	} else if (sample_mode == 16) {
		sample_share_graph_buffer_group_fork_process_scenario();
	} else if (sample_mode == 17) {
		sample_share_pool_fork_process_scenario();
	} else if (sample_mode == 18) {
		sample_share_pool();
	} else if (sample_mode == 19) {
		sample_queue_producer_consumer();
	} else if (sample_mode == 20) {
		sample_pool();
	} else if (sample_mode == 21) {
		sample_change_com_graph_buf();
	} else if (sample_mode == 22) {
		sample_com_buf_user_consume_cnt();
	} else if (sample_mode == 23) {
		sample_graph_buf_user_consume_cnt();
	} else {
		printf("===sample alloc===\n");
		sample_alloc_com_buf();
		sample_alloc_com_buf_with_cache();
		sample_alloc_com_buf_with_heapmask();

		sample_alloc_graph_buf();
		sample_alloc_graph_buf_with_heapmask();

		sample_alloc_graph_buf_group();
		sample_alloc_graph_buf_group_heapmask();
		sample_change_com_graph_buf();

		sample_com_buf_user_consume_cnt();
		sample_graph_buf_user_consume_cnt();
		printf("===sample alloc done===\n");

		printf("\n\n===sample share===\n");
		sample_share_com_buffer();
		sample_share_com_buffer_use_consume_cnt();
		sample_share_com_buffer_fork_process_scenario();

		sample_share_graph_buffer();
		sample_share_graph_buffer_use_consume_cnt();
		sample_share_graph_buffer_fork_process_scenario();

		sample_share_graph_buffer_group();
		sample_share_graph_buffer_group_use_consume_cnt();
		sample_share_graph_buffer_group_fork_process_scenario();
		printf("\n\n===sample share done===\n");

		printf("\n\n===sample share pool===\n");
		sample_share_pool_fork_process_scenario();
		sample_share_pool();
		printf("\n\n===sample share pool done===\n");

		printf("\n\n===sample queue===\n");
		sample_queue_producer_consumer();
		printf("\n\n===sample queue done===\n");

		printf("\n\n===sample pool===\n");
		sample_pool();
		printf("\n\n===sample pool done===\n");
	}

	return 0;
}
