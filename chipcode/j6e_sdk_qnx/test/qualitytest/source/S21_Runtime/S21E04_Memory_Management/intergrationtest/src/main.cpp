/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
//#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "include/common.h"

using namespace ::testing;

#define MAX_GETOPT_OPTIONS 100
//extension of option struct in getopt
typedef struct OptionExt {
	const char *name;
	int has_arg;
	int *flag;
	int val;
	const char *def_val;
	const char *help;
} OptionExt;


int32_t mGlobalUserWidth = 640;
int32_t mGlobalUserHeight = 480;
int32_t mGlobalTestTime = 5; //second
int32_t mGlobalLog = 0; // 0: off; 1: on
int32_t mGlobalThreadNum = 4; // thread number
int32_t mGlobalMainProcess = 0; //main process
int32_t mGlobalLoopNum = 10;	//loop time loop num
int64_t mGlobalTestSize = 4 * 1024 * 1024;	//test size

int main(int argc, char** argv) {
	::testing::InitGoogleTest(&argc, argv);
	char lineStr[MAX_FILE_PATH] = { 0, };
	int optindex = 1, length = 0;
	const char *optString;
	if (argc < 1) {
		std::cerr << "USAGE: " << std::string(argv[0]) << std::endl;
		return 1;
	}

	OptionExt options_help[MAX_GETOPT_OPTIONS] = {
		{"--output_dir",   1, NULL, 0, NULL, "An output prefix path.\n"},
		{"--input_dir",    1, NULL, 0, NULL, "An input prefix path.\n"},
		{"--pic_width",   1, NULL, 0, NULL, "Input picture width, [256, 8192]\n"},
		{"--pic_height",    1, NULL, 0, NULL, "Input picture height, [128, 8192].\n"},
		{"--test_time",    1, NULL, 0, NULL, "Specify the test time duration, (0, ).\n"},
		{"--test_log",    1, NULL, 0, NULL, "Specify the log output, 0:off, 1:on\n"},
		{"--test_thread",    1, NULL, 0, NULL, "Specify the test thread number for stability test, (0, 32].\n"},
		{"--process",	1, NULL, 0, NULL, "Specift the test process, 1: main process; 0: child process\n"},
		{"--loop_num",	1, NULL, 0, NULL, "Specift the loop number for loop test\n"},
		{"--test_size",	1, NULL, 0, NULL, "Specift the test size for performance test\n"},
		{NULL,          0, NULL, 0, NULL, 0},
	};

	while (optindex < argc) {
		optString = argv[optindex++];

		if (strstr(optString, "--pic_width=")) {
			length = strlen("--pic_width=");
			if (length < (int)strlen(optString)) {
				snprintf(lineStr, MAX_FILE_PATH, "%s", &optString[length]);
				mGlobalUserWidth = atoi(lineStr);
			}
		} else if (strstr(optString, "--pic_height=")) {
			length = strlen("--pic_height=");
			if (length < (int)strlen(optString)) {
				snprintf(lineStr, MAX_FILE_PATH, "%s", &optString[length]);
				mGlobalUserHeight = atoi(lineStr);
			}
		} else if (strstr(optString, "--test_time=")) {
			length = strlen("--test_time=");
			if (length < (int)strlen(optString)) {
				snprintf(lineStr, MAX_FILE_PATH, "%s", &optString[length]);
				mGlobalTestTime = atoi(lineStr);
			}
		} else if (strstr(optString, "--test_log=")) {
			length = strlen("--test_log=");
			if (length < (int)strlen(optString)) {
				snprintf(lineStr, MAX_FILE_PATH, "%s", &optString[length]);
				mGlobalLog = atoi(lineStr) ? 1 : 0;
			}
		} else if (strstr(optString, "--test_thread=")) {
			length = strlen("--test_thread=");
			if (length < (int)strlen(optString)) {
				snprintf(lineStr, MAX_FILE_PATH, "%s", &optString[length]);
				mGlobalThreadNum = atoi(lineStr);
			}
		} else if (strstr(optString, "--process=")) {
			length = strlen("--process=");
			if (length < (int)strlen(optString)) {
				snprintf(lineStr, MAX_FILE_PATH, "%s", &optString[length]);
				mGlobalMainProcess = atoi(lineStr);
			}
		} else if (strstr(optString, "--loop_num=")) {
			length = strlen("--loop_num=");
			if (length < (int)strlen(optString)) {
				snprintf(lineStr, MAX_FILE_PATH, "%s", &optString[length]);
				mGlobalLoopNum = atoi(lineStr);
			}
		} else if (strstr(optString, "--test_size=")) {
			length = strlen("--test_size=");
			if (length < (int)strlen(optString)) {
				snprintf(lineStr, MAX_FILE_PATH, "%s", &optString[length]);
				mGlobalTestSize = strtol(lineStr, NULL, 0);
			}
		} else {
			if (strstr(optString, "--help")) {
				printf("\n[Multimedia Test] Please use the following test parameters.\n");
				char def_val[MAX_FILE_PATH] = { '\0', };
				for (uint32_t i = 0; ((i < (uint32_t)MAX_GETOPT_OPTIONS) && (options_help[i].name != NULL)); i++) {
					if (strstr(options_help[i].name, "--pic_width")) {
						snprintf(def_val, MAX_FILE_PATH, "%d", mGlobalUserWidth);
					} else if (strstr(options_help[i].name, "--pic_height")) {
					snprintf(def_val, MAX_FILE_PATH, "%d", mGlobalUserHeight);
					} else if (strstr(options_help[i].name, "--test_time")) {
						snprintf(def_val, MAX_FILE_PATH, "%d", mGlobalTestTime);
					} else if (strstr(options_help[i].name, "--test_log")) {
						snprintf(def_val, MAX_FILE_PATH, "%d", mGlobalLog);
					} else if (strstr(options_help[i].name, "--test_thread")) {
						snprintf(def_val, MAX_FILE_PATH, "%d", mGlobalThreadNum);
					} else if (strstr(options_help[i].name, "--process")) {
						snprintf(def_val, MAX_FILE_PATH, "%d", mGlobalMainProcess);
					} else if (strstr(options_help[i].name, "--loop_num")) {
						snprintf(def_val, MAX_FILE_PATH, "%d", mGlobalLoopNum);
					}
					printf("%s=%-20s  %s", options_help[i].name,
						def_val, options_help[i].help);
				}
				return 1;
			}
		}
	}

	return RUN_ALL_TESTS();
}
