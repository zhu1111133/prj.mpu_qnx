/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#ifndef HB_IPC_TEST__H
#define HB_IPC_TEST__H

#include <stdio.h>
#include <common.h>
#include "hb_ipc_interface.h"

#define DEBUG
/* convenience wrappers for printing errors and debug messages */
#define test_err(fmt, ...) printf("ipc_test: %s()[%d] error: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
#define test_dbg(fmt, ...) printf("ipc_test: %s()[%d] debug: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define test_dbg(fmt, ...)
#endif

/**equal: value == val2*/
#define EXPECT_EQ(val1, val2)                                           \
	do                                                              \
	{                                                               \
		if (val1 != val2)                                       \
		{                                                       \
			test_err("Expect %d, Actual %d\n", val1, val2); \
			return CMD_RET_FAILURE;                         \
		}                                                       \
	} while (0);

/**no equal: val1 != val2*/
#define EXPECT_NE(val1, val2)                                            \
	do                                                               \
	{                                                                \
		if (val1 == val2)                                        \
		{                                                        \
			test_err("Expect !%d, Actual %d\n", val1, val2); \
			return CMD_RET_FAILURE;                          \
		}                                                        \
	} while (0);

/**great than: val1 > val2*/
#define EXPECT_GT(val1, val2)                                                          \
	do                                                                             \
	{                                                                              \
		if (val1 <= val2)                                                      \
		{                                                                      \
			test_err("Expect val1 > val2, Actual %d <= %d\n", val1, val2); \
			return CMD_RET_FAILURE;                                        \
		}                                                                      \
	} while (0);

/**less than: val1 < val2*/
#define EXPECT_LT(val1, val2)                                                          \
	do                                                                             \
	{                                                                              \
		if (val1 >= val2)                                                      \
		{                                                                      \
			test_err("Expect val1 < val2, Actual %d >= %d\n", val1, val2); \
			return CMD_RET_FAILURE;                                        \
		}                                                                      \
	} while (0);

/**no null: val2 != NULL*/
#define EXPECT_UNNULL(ptr)                                       \
	do                                                       \
	{                                                        \
		if (NULL == ptr)                                 \
		{                                                \
			test_err("Expect !NULL, Actual NULL\n"); \
			return CMD_RET_FAILURE;                  \
		}                                                \
	} while (0);

/**null: val2 == NULL*/
#define EXPECT_NULL(ptr)                                         \
	do                                                       \
	{                                                        \
		if (NULL != ptr)                                 \
		{                                                \
			test_err("Expect NULL, Actual !NULL\n"); \
			return CMD_RET_FAILURE;                  \
		}                                                \
	} while (0);

/** return success log*/
#define TEST_CASE_PASS                        \
	do                                    \
	{                                     \
		test_dbg("test case pass\n"); \
		return CMD_RET_SUCCESS;       \
	} while (0);

#define NUM_TEST_INSTANCE (32)
#define NUM_TEST_CUSTOM (32)
#define NUM_TEST_CHAN (32)
#define NUM_TEST_POOL (32)

extern void ipc_test_handler(uint8_t *userdata, int32_t instance, int32_t chan_id,
			     uint8_t *buf, uint64_t size);
extern struct ipc_instance_cfg usercfg[NUM_TEST_INSTANCE];

#endif /*HB_IPC_TEST__H*/