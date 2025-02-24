/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "gtest/gtest.h"
#include <getopt.h>

uint32_t g_device = 0;
uint32_t g_channel = 0;
uint32_t g_size = (1 << 20);
uint32_t g_run_time = 0;
uint32_t g_test_mode = 0;

void print_usage(const char *prog)
{
	printf("Usage: %s \n", prog);
	printf("  -d --device        Mdma device number\n"
	       "  -c --channel       Mdma channel number\n"
	       "  -s --size       The size of the test data in bytes\n"
	       "  -t --time       Time measured in seconds the program runs\n"
		   "  -p --mode       Storage mode only for j6P, 0:SRAM2DDR, 1:DDR2SRAM\n");
	// exit(1);
}

void parse_opts(int argc, char *argv[])
{
	int cmd_ret;
	static const struct option long_options[] = {
		{ "device", 1, 0, 'd' },
		{ "channel", 1, 0, 'c' },
		{ "size", 1, 0, 's' },
		{ "time", 1, 0, 't' },
		{ "mode", 1, 0, 'p' },
		{ NULL, 0, NULL, 0 },
	};
	while ((cmd_ret = getopt_long(argc, argv, "d:c:s:t:p:", long_options, NULL)) != -1) {
		printf("cmd_ret = %d, optarg %s\n", cmd_ret, optarg);
		switch (cmd_ret) {
		case 'd':
			g_device = atoi(optarg);
			printf("device = %u\n", g_device);
			break;
		case 'c':
			g_channel = atoi(optarg);
			printf("channel = %u\n", g_channel);
			break;
		case 's':
			g_size = atoi(optarg);
			printf("size = %u\n", g_size);
			break;
		case 't':
			g_run_time = atoi(optarg);
			printf("time = %u\n", g_run_time);
			break;
		case 'p':
			g_test_mode = atoi(optarg);
			printf("mode = %u\n", g_test_mode);
			break;
		default:
			print_usage(argv[0]);
			break;
		}
	}

	printf("test for mdma[%d/%d] with size %d bytes and run time %d seconds\n",
			g_device, g_channel, g_size, g_run_time);
}

int main(int argc, char **argv) {
	// init gtest
	::testing::InitGoogleTest(&argc, argv);
	print_usage(argv[0]);
	parse_opts(argc, argv);

	// run test case
	return RUN_ALL_TESTS();
}
