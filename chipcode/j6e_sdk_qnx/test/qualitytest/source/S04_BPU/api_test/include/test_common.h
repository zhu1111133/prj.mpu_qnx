/**
 * @file test_common.h
 * @author zhen.fang@horizon.cc
 * @brief
 * @version 0.1
 * @date 2023-11-29
 *
 * @copyright Copyright (c) 2023
 *
 */

#include "stdbool.h"

/*g_test_result Used to determine if the test results are correct*/
bool g_test_result;

#ifndef SUCCESS
#define SUCCESS 0
#endif

#ifndef ERROR
#define ERROR -1
#endif

#ifndef SEND
#define SEND 1
#endif

#ifndef RECEIVE
#define RECEIVE 0
#endif

#define MaxTopicSize 32
#define MaxBufSize 1 * 1024 * 1024

/**
 * @brief Compare whether two numbers are equal
 * @param[in] param1: Expect result
 * @param[in] param2: Actual result
 */
#define TEST_ASSERT_EQUIE(param1, param2)                                 \
	if ((int)param1 != (int)param2) {                                 \
		g_test_result = false;                                    \
		printf("[FAILED]: Expect result: %d, Actual result: %d;		\
				Error generated from file %s  %d line\n", \
		       param1, param2, __BASE_FILE__, __LINE__);          \
	} else {                                                          \
		printf("[SUCCESS]: Expect result: %d, Actual result: %d,    \
				from file %s  %d line\n",                 \
		       param1, param2, __BASE_FILE__, __LINE__);          \
	}

/**
 * @brief Compare whether two numbers are not equal
 * @param[in] param1: Expect result not equal
 * @param[in] param2: Actual result
 */
#define TEST_ASSERT_NOT_EQUIE(param1, param2)                             \
	if (param1 == param2) {                                           \
		g_test_result = false;                                    \
		printf("[FAILED]: Expect not equal %d, The actual result is equal to %d;       \
				Error generated from file %s  %d line\n", \
		       param1, param2, __BASE_FILE__, __LINE__);          \
	}

/**
 * @brief Determine result after executing the case
 */
#define TEST_CASE_RESULT()                                        \
	if (g_test_result) {                                      \
		printf("\n\n!!! Test Result is Success !!!\n\n"); \
	} else {                                                  \
		printf("\n\n!!! Test Result is Failed !!!\n\n");  \
	}