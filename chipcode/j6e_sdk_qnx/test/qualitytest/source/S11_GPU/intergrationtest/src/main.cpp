/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gtest/gtest.h>
#include <limits.h>
#include <libgen.h>
#include <iostream>
#include <stdio.h>
#include <getopt.h>
#include <stdint.h>
#include <exception>

/* These are global variables used by all test cases */
int32_t debug_option = 0;
int32_t repeat_times = 1;
int32_t test_time = 0;
char picture_dir[PATH_MAX] = {'\0'};
const char *default_drm_device = "/dev/dri/card0";

static int32_t phase_test_path(int32_t argc, char **argv);
static int32_t phase_option(int32_t argc, char **argv);

int main(int argc, char* argv[]){

	if (phase_test_path(argc, argv) != 0) {
		std::cout << "[ERR]: Phase test path error" << std::endl;
		return -1;
	}

	::testing::InitGoogleTest(&argc, argv);

	if (phase_option(argc, argv) != 0) {
		std::cout << "[ERR]: Phase option error" << std::endl;
		return -1;
	}

	return RUN_ALL_TESTS();
}

static int32_t phase_test_path(int32_t argc, char **argv) {
	char resolved_path[PATH_MAX] = {'\0'};
	char *ret_string_ptr = NULL;
	const char *testsuit_path = "/testsuit/";
	const char *picture_data_path = "/pictures/";
	const char *pre_path_suffix = "/../";
	uint32_t str_length = 0;
	uint32_t ret_num = 0;

	/*generate data path*/
	ret_string_ptr = realpath(argv[0], resolved_path);
	if (ret_string_ptr != resolved_path) {
		printf("An unexpected error occured at %s, line: %d\n", __FILE__, __LINE__);
		return -1;
	}
	ret_string_ptr = dirname(ret_string_ptr);
	if (ret_string_ptr != resolved_path) {
		printf("An unexpected error occured at %s, line: %d\n", __FILE__, __LINE__);
		return -1;
	}
	/* if new path is added, judge length in this if using || */
	if (sizeof(resolved_path) < strlen(ret_string_ptr) +
	    strlen(pre_path_suffix) + strlen(testsuit_path) + strlen(picture_data_path)) {
		printf("path name is too long. "
		       "sizeof(resolved_path): %ld, "
		       "strlen(ret_string_ptr): %ld, "
		       "strlen(pre_path_suffix): %ld, "
		       "strlen(testsuit_path): %ld, "
		       "strlen(picture_data_path): %ld\n",
		       sizeof(resolved_path),
		       strlen(ret_string_ptr),
		       strlen(pre_path_suffix),
		       strlen(testsuit_path),
		       strlen(picture_data_path));
		return -1;
	}
	str_length = strlen(ret_string_ptr) + strlen(pre_path_suffix) + strlen(testsuit_path);
	ret_num = snprintf(picture_dir, str_length + 1, "%s%s%s", ret_string_ptr, pre_path_suffix, testsuit_path);
	if (ret_num != str_length) {
		printf("An unexpected error occured at %s, line: %d\n", __FILE__, __LINE__);
		return -1;
	}
	ret_string_ptr = realpath(picture_dir, resolved_path);
	if (ret_string_ptr != resolved_path) {
		printf("%s\n", resolved_path);
		printf("An unexpected error occured at %s, line: %d\n", __FILE__, __LINE__);
		return -1;
	}

	/* data directory generate start */
	str_length = strlen(ret_string_ptr) + strlen(picture_data_path);
	ret_num = snprintf(picture_dir, str_length + 1, "%s%s", ret_string_ptr, picture_data_path);
	if (ret_num != str_length) {
		printf("An unexpected error occured at %s, line: %d\n", __FILE__, __LINE__);
		return -1;
	}
	/* other path can be generated here */
	/* data directory generate end */

	return 0;
}

static void usage(char *prog_name) noexcept {
	std::cout << "Usage: " << prog_name << " [options]" << std::endl;
	std::cout << "--debug=<n>, -d <n>" << std::endl;
	std::cout << "--repeat=<n>, -r <n>, this is used to repeat inside gtest case" << std::endl;
	std::cout << "--test_time=<n>, -t <n>, if test_time=10, some test cases will run at least for 10 mins" << std::endl;
}

static int32_t phase_option(int32_t argc, char **argv) {
	int32_t opt_long_case;
	struct option long_options[] = {
		{"debug", required_argument, NULL, 'd'},
		{"repeat", required_argument, NULL, 'r'},
		{"test_time", required_argument, NULL, 't'},
		{0, 0, 0, 0}
	};

	while (1) {

		opt_long_case = getopt_long(argc, argv, "d:r:t:", long_options, NULL);
		if (opt_long_case == -1) {
			break;
		}

		try {
			switch (opt_long_case) {
			case 'd':
				debug_option = std::stoi(optarg);;
				break;
			case 'r':
				repeat_times = std::stoi(optarg);
				break;
			case 't':
				test_time = std::stoi(optarg);
				break;
			default:
				std::cout << "Unknown option: " << (char)opt_long_case << std::endl;
				usage(*argv);
			}
		} catch (const std::bad_exception &bex){
			std::cout << "Caught bad exeption:"
				  << bex.what()
				  << __FILE__
				  << __LINE__
				  << __func__
				  << std::endl;
		}
	}

	return 0;
}