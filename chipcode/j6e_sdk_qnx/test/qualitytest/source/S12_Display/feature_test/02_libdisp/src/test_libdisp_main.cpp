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

#include "test_libdisp_common.h"

using namespace ::testing;

struct argp_option options[] = {
	{ "idu_cfg_file", 'c', "STR", 0, "idu cfg file path" },
	{ "idu_id_mask", 'd', "NUM", 0, "enabled idu id mask" },
	{ "layer_mask", 'l', "NUM", 0, "enabled idu layer mask" },
	{ "api_layer_on", 'e', "NUM", 0, "enable the layer through the api" },
	{ "capture", 'p', "NUM", 0, "enabled idu capture" },
	{ "run_time", 'r', "NUM", 0, "case execution time" },
	{ "image_file", 'i', "STR", 0,
	  "enter source file names separated by ',', in layer order" },
	{ "image_format", 'f', "STR", 0,
	  "enter source file format separated by ',', in layer order" },
	{ "image_size", 's', "STR", 0,
	  "enter source file size separated by ',', in layer order" },
	{ "interface_with_id", 'n', "NUM", 0,
	  "whether the interface has an idu id, default 0: with _id, 1: without _id" },
	{ "wait_interface", 'w', "NUM", 0,
	  "type of the waiting interface, default 0 synchronous, 1 asynchronous" },
	{ "check_tx_stl", 'x', "NUM", 0,
	  "enable set_video_bufaddr to check tx stl, default 0 synchronous, 1 asynchronous" },
	{ "set_interface_type", 't', "NUM", 0,
	  "type of the set interface, default 0: set_channel set_output, 1: set_layer set_gamma" },
	{ "md5_value", 'm', "STR", 0, "check md5 value" },
	{ 0 }
};

static int parse_opt(int key, char *arg, struct argp_state *state)
{
	// int *arg_count = state->input;
	switch (key) {
	case 'c': {
		g_display_ctx.idu_cfg_file = arg;
		break;
	}
	case 'd': {
		g_display_ctx.idu_id_mask = atoi(arg);
		break;
	}
	case 'l': {
		g_display_ctx.layer_mask = atoi(arg);
		break;
	}
	case 'e': {
		g_display_ctx.api_layer_on = atoi(arg);
		break;
	}
	case 'p': {
		g_display_ctx.capture = atoi(arg);
		break;
	}
	case 'r': {
		g_display_ctx.run_time = atoi(arg);
		break;
	}
	case 'i': {
		g_display_ctx.image_file = arg;
		// parse input layer_image
		parse_input_str(g_display_ctx.image_file,
				g_display_ctx.layer_image);
		break;
	}
	case 'f': {
		g_display_ctx.image_format = arg;
		// parse input layer_format
		parse_input_num(g_display_ctx.image_format,
				g_display_ctx.layer_format);
		break;
	}
	case 's': {
		g_display_ctx.image_size = arg;
		// parse input layer_size
		parse_input_num(g_display_ctx.image_size,
				g_display_ctx.layer_size);
		
		break;
	}
	case 'n': {
		g_display_ctx.interface_with_id = atoi(arg);
		break;
	}
	case 'w': {
		g_display_ctx.wait_interface = atoi(arg);
		break;
	}
	case 'x': {
		g_display_ctx.check_tx_stl = atoi(arg);
		break;
	}
	case 't': {
		g_display_ctx.set_interface_type = atoi(arg);
		break;
	}
	case 'm': {
		g_display_ctx.md5_value = arg;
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

	memset(&g_display_ctx, 0x0, sizeof(test_display_ctx_t));
	// parse command line arguments
	argp_parse(&argp, argc, argv, 0, 0, 0);

	return RUN_ALL_TESTS();
}