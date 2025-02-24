/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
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

int32_t mGlobalUserWidth = 128;
int32_t mGlobalUserHeight = 128;
int32_t mGlobalTestTime = 5; //second
int32_t mGlobalLog = 0; // 0: off; 1: on
int32_t mGlobalThreadNum = 2; // thread number
int32_t mGlobalLoopTimes = 5;	//loop time
int32_t mGlobalTimeOut = 10;	//mirco second
int32_t mGlobalSleepTime = 1;	//second
int32_t mGloballoading = 60;	//loading
int32_t mGlobalLength = 240;	//bytes

int32_t g_i_vdsp_id = 0;
int32_t g_i_vdsp_rprocoffset = 1;
char g_str_vdsp_pathname[MAX_FILE_PATH] = "/app/testcase/S05_VDSP/testsuite/q8sample";
char g_str_yuv_pathname[MAX_FILE_PATH] = "/app/testcase/S05_VDSP/testsuite/pym128.yuv";
char g_str_flipyuv_pathname[MAX_FILE_PATH] = "/app/testcase/S05_VDSP/testsuite/pym128flip.yuv";
uint64_t g_u_size = 64 * 1024;
uint64_t g_p_va=0;
uint64_t g_p_iova=0;
uint64_t g_p_va2=0;
uint64_t g_p_iova2=0;

static void signal_handler(int32_t sig)
{
	printf("%s: signal %d entry.\n", __func__, sig);
	(void)hb_vdsp_stop(g_i_vdsp_id);
	(void)hb_vdsp_deinit(g_i_vdsp_id);
	printf("%s: signal %d exit.\n", __func__, sig);
	exit(1);
}

int main(int argc, char** argv) {
	::testing::InitGoogleTest(&argc, argv);
	char lineStr[MAX_FILE_PATH] = { 0, };
	int optindex = 1, length = 0;
	const char *optString;
	if (argc < 1) {
		std::cerr << "USAGE: " << std::string(argv[0]) << std::endl;
		return 1;
	}

	signal(SIGHUP, signal_handler);
	signal(SIGINT, signal_handler);
	signal(SIGTERM, signal_handler);
	signal(SIGQUIT, signal_handler);
	signal(SIGILL, signal_handler);
	signal(SIGABRT, signal_handler);
	signal(SIGFPE, signal_handler);
	signal(SIGKILL, signal_handler);
	signal(SIGSEGV, signal_handler);
	signal(SIGPIPE, signal_handler);

	OptionExt options_help[MAX_GETOPT_OPTIONS] = {
		{"--dsp_id",   1, NULL, 0, NULL, "dsp id(0~1).\n"},
		{"--dsp_pathname",   1, NULL, 0, NULL, "dsp path & name.\n"},
		{"--output_dir",   1, NULL, 0, NULL, "An output prefix path.\n"},
		{"--input_dir",    1, NULL, 0, NULL, "An input prefix path.\n"},
		{"--pic_width",   1, NULL, 0, NULL, "Input picture width, [256, 8192]\n"},
		{"--pic_height",    1, NULL, 0, NULL, "Input picture height, [128, 8192].\n"},
		{"--test_time",    1, NULL, 0, NULL, "Specify the test time duration, (0, ).\n"},
		{"--test_log",    1, NULL, 0, NULL, "Specify the log output, 0:off, 1:on\n"},
		{"--test_thread",    1, NULL, 0, NULL, "Specify the test thread number for stability test, (0, 32].\n"},
		{"--data_length",    1, NULL, 0, NULL, "Specify the test data length for ipc test.\n"},
		{NULL,          0, NULL, 0, NULL, 0},
	};

	while (optindex < argc) {
		optString = argv[optindex++];

		if (strstr(optString, "--dsp_id=")) {
			length = strlen("--dsp_id=");
			if (length < (int)strlen(optString)) {
				snprintf(lineStr, MAX_FILE_PATH, "%s", &optString[length]);
				g_i_vdsp_id = atoi(lineStr);
			}
		} else if (strstr(optString, "--dsp_pathname=")) {
			length = strlen("--dsp_pathname=");
			if (length < (int)strlen(optString)) {
				snprintf(g_str_vdsp_pathname, MAX_FILE_PATH, "%s", &optString[length]);
			}
		} else if (strstr(optString, "--input_dir=")) {
			length = strlen("--input_dir=");
			if (length < (int)strlen(optString)) {
				snprintf(g_str_yuv_pathname, MAX_FILE_PATH, "%s", &optString[length]);
			}
		} else if (strstr(optString, "--output_dir=")) {
			length = strlen("--output_dir=");
			if (length < (int)strlen(optString)) {
				snprintf(g_str_flipyuv_pathname, MAX_FILE_PATH, "%s", &optString[length]);
			}
		} else if (strstr(optString, "--pic_width=")) {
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
		} else if (strstr(optString, "--loop_times=")) {
			length = strlen("--loop_times=");
			if (length < (int)strlen(optString)) {
				snprintf(lineStr, MAX_FILE_PATH, "%s", &optString[length]);
				mGlobalLoopTimes = atoi(lineStr);
			}
		} else if (strstr(optString, "--timeout=")) {
			length = strlen("--timeout=");
			if (length < (int)strlen(optString)) {
				snprintf(lineStr, MAX_FILE_PATH, "%s", &optString[length]);
				mGlobalTimeOut = atoi(lineStr);
			}
		} else if (strstr(optString, "--sleeptimes=")) {
			length = strlen("--sleeptimes=");
			if (length < (int)strlen(optString)) {
				snprintf(lineStr, MAX_FILE_PATH, "%s", &optString[length]);
				mGlobalSleepTime = atoi(lineStr);
			}
		} else if (strstr(optString, "--loading=")) {
			length = strlen("--loading=");
			if (length < (int)strlen(optString)) {
				snprintf(lineStr, MAX_FILE_PATH, "%s", &optString[length]);
				mGloballoading = atoi(lineStr);
			}
		} else if (strstr(optString, "--data_length=")) {
			length = strlen("--data_length=");
			if (length < (int)strlen(optString)) {
				snprintf(lineStr, MAX_FILE_PATH, "%s", &optString[length]);
				mGlobalLength = atoi(lineStr);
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
					} else if (strstr(options_help[i].name, "--data_length")) {
						snprintf(def_val, MAX_FILE_PATH, "%d", mGlobalLength);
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
