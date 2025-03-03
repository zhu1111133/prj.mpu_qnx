#include <getopt.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>
#include <argp.h>
#include <gtest/gtest.h>

#include "openwfd_common.h"

using namespace ::testing;

#define TAG "openwfd"

struct argp_option options[] = {
	{ "dev_id_mask", 'd', "NUM", 0, "enabled dev id mask" },
	{ "pipe_mask", 'l', "NUM", 0, "enabled pipe mask" },
	{ "run_time", 'r', "NUM", 0, "case execution time" },
	{ 0 }
};

static int parse_opt(int key, char *arg, struct argp_state *state)
{
	// int *arg_count = state->input;
	switch (key) {
	case 'd': {
		g_openwfd_ctx.dev_id_mask = atoi(arg);
		break;
	}
	case 'l': {
		g_openwfd_ctx.pipe_mask = atoi(arg);
		break;
	}
	case 'r': {
		g_openwfd_ctx.run_time = atoi(arg);
		break;
	}
	default:
		break;
	}
	return 0; //must have returned 0
}

int main(int argc, char **argv)
{
	struct argp argp = { options, parse_opt, 0, 0 };

	// parse gtest related command line parameters
	::testing::InitGoogleTest(&argc, argv);

	memset(&g_openwfd_ctx, 0x0, sizeof(test_openwfd_ctx_t));
	// parse command line arguments
	argp_parse(&argp, argc, argv, 0, 0, 0);

	return RUN_ALL_TESTS();
}