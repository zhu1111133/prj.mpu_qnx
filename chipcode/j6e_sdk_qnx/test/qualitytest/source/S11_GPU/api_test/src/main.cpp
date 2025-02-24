/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdio.h>
#include <string>
#include <getopt.h>
#include <gtest/gtest.h>
#include "api_test_common_flag.hpp"

int32_t debug_option = 0;
const char *default_drm_device = "/dev/dri/card0";

static void usage(char *prog_name) {
	std::cout << "Usage: " << prog_name << " [options]" << std::endl;
	std::cout << "--debug <n>, -d" << std::endl;
}

int main(int argc, char **argv)
{
	int32_t opt_long_case;

	::testing::InitGoogleTest(&argc, argv);

	while (1) {
		static struct option long_options[] = {
			{"debug", no_argument, NULL, 'd'},
			{0, 0, 0, 0}
		};

		opt_long_case = getopt_long(argc, argv, "d", long_options, NULL);
		if (opt_long_case == -1) {
			break;
		}

		switch (opt_long_case) {
			case 'd':
				debug_option = TEST_WITH_WAYLAND;
				break;
			default:
				std::cout << "Unknown option: " << (char)opt_long_case << std::endl;
				usage(*argv);
				return 0;
		}
	}
	return RUN_ALL_TESTS();
}