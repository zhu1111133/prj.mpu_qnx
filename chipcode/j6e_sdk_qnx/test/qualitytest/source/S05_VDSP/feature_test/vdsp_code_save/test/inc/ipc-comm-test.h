/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

#ifndef COMM_TEST_H
#define COMM_TEST_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <stdio.h>

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define DEBUG
/* convenience wrappers for printing errors and debug messages */
#define test_err(fmt, ...) printf("ipc_test: %s()[%d] error: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
#define test_dbg(fmt, ...) printf("ipc_test: %s()[%d] debug: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define test_dbg(fmt, ...)
#endif

#define TEST_CASE_OK	(0)
#define TEST_CASE_ERR	(-1)

/**equal: value == val2*/
#define EXPECT_EQ(val1, val2)                                           \
	do                                                              \
	{                                                               \
		if (val1 != val2)                                       \
		{                                                       \
			test_err("Expect %d, Actual %d\n", val1, val2); \
			return TEST_CASE_ERR;                         \
		}                                                       \
	} while (0);

/**no equal: val1 != val2*/
#define EXPECT_NE(val1, val2)                                            \
	do                                                               \
	{                                                                \
		if (val1 == val2)                                        \
		{                                                        \
			test_err("Expect !%d, Actual %d\n", val1, val2); \
			return TEST_CASE_ERR;                          \
		}                                                        \
	} while (0);

/**great than: val1 > val2*/
#define EXPECT_GT(val1, val2)                                                          \
	do                                                                             \
	{                                                                              \
		if (val1 <= val2)                                                      \
		{                                                                      \
			test_err("Expect val1 > val2, Actual %d <= %d\n", val1, val2); \
			return TEST_CASE_ERR;                                        \
		}                                                                      \
	} while (0);

/**less than: val1 < val2*/
#define EXPECT_LT(val1, val2)                                                          \
	do                                                                             \
	{                                                                              \
		if (val1 >= val2)                                                      \
		{                                                                      \
			test_err("Expect val1 < val2, Actual %d >= %d\n", val1, val2); \
			return TEST_CASE_ERR;                                        \
		}                                                                      \
	} while (0);

/**no null: val2 != NULL*/
#define EXPECT_UNNULL(ptr)                                       \
	do                                                       \
	{                                                        \
		if (NULL == ptr)                                 \
		{                                                \
			test_err("Expect !NULL, Actual NULL\n"); \
			return TEST_CASE_ERR;                  \
		}                                                \
	} while (0);

/**null: val2 == NULL*/
#define EXPECT_NULL(ptr)                                         \
	do                                                       \
	{                                                        \
		if (NULL != ptr)                                 \
		{                                                \
			test_err("Expect NULL, Actual !NULL\n"); \
			return TEST_CASE_ERR;                  \
		}                                                \
	} while (0);

/** return success log*/
#define TEST_CASE_PASS                        \
	do                                    \
	{                                     \
		test_dbg("test case pass\n"); \
		return TEST_CASE_ERR;       \
	} while (0);

/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/
/*api testing*/
int32_t ipc_test_api_single_open_valid_ins(void);
int32_t ipc_test_api_single_open_valid_cfg(void);
int32_t ipc_test_api_single_open_invalid_ins(void);
int32_t ipc_test_api_single_open_invalid_cfg(void);
int32_t ipc_test_api_single_open_repeat(void);
int32_t ipc_test_api_single_close_valid_ins(void);
int32_t ipc_test_api_single_close_invalid_ins(void);
int32_t ipc_test_api_single_close_repeat(void);
int32_t ipc_test_api_series_close(void);
int32_t ipc_test_api_single_ready_valid_ins(void);
int32_t ipc_test_api_single_ready_invalid_ins(void);
int32_t ipc_test_api_single_ready_repeat(void);
int32_t ipc_test_api_series_ready(void);
int32_t ipc_test_api_series_close_ready(void);
int32_t ipc_test_api_single_acquire_valid_ins(void);
int32_t ipc_test_api_single_acquire_valid_chan(void);
int32_t ipc_test_api_single_acquire_valid_size(void);
int32_t ipc_test_api_single_acquire_valid_buf(void);
int32_t ipc_test_api_single_acquire_invalid_ins(void);
int32_t ipc_test_api_single_acquire_invalid_size(void);
int32_t ipc_test_api_single_acquire_invalid_buf(void);
int32_t ipc_test_api_single_acquire_repeat(void);
int32_t ipc_test_api_series_acquire(void);
int32_t ipc_test_api_series_close_acquire(void);
int32_t ipc_test_api_single_release_valid_ins(void);
int32_t ipc_test_api_single_release_valid_chan(void);
int32_t ipc_test_api_single_release_valid_buf(void);
int32_t ipc_test_api_single_release_invalid_ins(void);
int32_t ipc_test_api_single_release_invalid_chan(void);
int32_t ipc_test_api_single_release_invalid_buf(void);
int32_t ipc_test_api_single_release_repeat(void);
int32_t ipc_test_api_series_release(void);
int32_t ipc_test_api_series_open_release(void);
int32_t ipc_test_api_series_close_release(void);
int32_t ipc_test_api_single_send_valid_ins(void);
int32_t ipc_test_api_single_send_valid_chan(void);
int32_t ipc_test_api_single_send_valid_size(void);
int32_t ipc_test_api_single_send_valid_buf(void);
int32_t ipc_test_api_single_send_invalid_ins(void);
int32_t ipc_test_api_single_send_invalid_chan(void);
int32_t ipc_test_api_single_send_invalid_size(void);
int32_t ipc_test_api_single_send_invalid_buf(void);
int32_t ipc_test_api_single_send_repeat(void);
int32_t ipc_test_api_series_send(void);
int32_t ipc_test_api_series_open_send(void);
int32_t ipc_test_api_series_close_send(void);
int32_t ipc_test_api_series_normal(void);
int32_t ipc_test_api_loop_open_close(void);
int32_t ipc_test_api_loop_acquire_release(void);
int32_t ipc_test_api_all(void);

/*function testing*/

/*performance testing*/

/*scenario testing*/
int32_t ipc_test_scen_os_os_custom_irq_sync_sleep(void);
int32_t ipc_test_scen_os_os_custom_irq_sync_spin(void);
int32_t ipc_test_scen_os_os_custom_irq_async_spin(void);
int32_t ipc_test_scen_cpu_and_os(void);

/*reliability testing*/

/*testability testing*/

#endif /*COMM_TEST_H*/
