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
#define test_err(fmt, ...) printf("hwlock_test: %s()[%d] error: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
#define test_dbg(fmt, ...) printf("hwlock_test: %s()[%d] debug: "fmt, __func__, __LINE__, ##__VA_ARGS__)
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
		return TEST_CASE_OK;       \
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
int32_t test_api_single_init(void);
int32_t test_api_single_deinit(void);
int32_t test_api_single_lock_valid_id(void);
int32_t test_api_single_lock_valid_timeout(void);
int32_t test_api_single_lock_valid_flags(void);
int32_t test_api_single_lock_invalid_id(void);
int32_t test_api_single_lock_invalid_flags(void);
int32_t test_api_single_lock_repeat(void);
int32_t test_api_single_unlock_valid_id(void);
int32_t test_api_single_unlock_valid_flags(void);
int32_t test_api_single_unlock_invalid_id(void);
int32_t test_api_single_unlock_invalid_flags(void);
int32_t test_api_single_unlock_repeat(void);
int32_t test_api_series_lock_unlock(void);
int32_t test_api_series_unlock(void);
int32_t test_api_series_lock_unlock(void);
int32_t test_api_all(void);

/*function testing*/
int32_t test_func_getkey_overflow(void);

/*performance testing*/

/*scenario testing*/
int32_t test_scen_cpu_and_os(void);

/*reliability testing*/
int32_t test_rely_cpu_os_24h(void);

/*testability testing*/

#endif /*COMM_TEST_H*/
