/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "gtest/gtest.h"
#include "ipcfhal_test.h"

int32_t g_RunTime = 5; //second
int32_t g_Period = 10; //ms
int32_t g_Length = 128; //bytes
int32_t g_Thread = 1; //N/A
int32_t g_Direction = 3; //0: nothing, 1: rx, 2:tx, 3: dual

typedef struct {
	const char *param;
	int32_t *value;
	const char *info;
} param_t;

static param_t usage[] = {
	{
		.param = "--runtime",
		.value = &g_RunTime,
		.info = "single test case run time, unit: second",
	},
	{
		.param = "--period",
		.value = &g_Period,
		.info = "single test case run period, unit: microsecond",
	},
	{
		.param = "--length",
		.value = &g_Length,
		.info = "single test case transfer length, uint: bytes",
	},
	{
		.param = "--thread",
		.value = &g_Thread,
		.info = "single test case thread number, uint: N/A",
	},
	{
		.param = "--direction",
		.value = &g_Direction,
		.info = "single test case thread number, uint: N/A",
	},
};

int main(int argc, char* argv[]) {
	// init gtest
	::testing::InitGoogleTest(&argc, argv);
	if (argc % 2 == 0) {
		std::cerr << "param format error" << std::endl;
		for (uint64_t i = 0; i < sizeof(usage)/sizeof(usage[0]); i++) {
			std::cerr << "\t" << usage[i].param << " xx" << std::endl;
		}
		return -1;
	}

	for (int32_t j = 1; j < argc; j+=2) {
		for (uint64_t i = 0; i < sizeof(usage)/sizeof(usage[0]); i++) {
			if (!strcmp(argv[j], usage[i].param)) {
				*(usage[i].value) = atoi(argv[j + 1]);
				break;
			}
		}
	}

	std::cout << "test case param:" << std::endl;
	for (uint64_t i = 0; i < sizeof(usage)/sizeof(usage[0]); i++) {
		std::cout << "\t" << usage[i].param << " " << *(usage[i].value) << std::endl;
	}
	// run test case
	return RUN_ALL_TESTS();
}
