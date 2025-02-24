#ifndef __TEST_COMMON_LOG_H__
#define __TEST_COMMON_LOG_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/syscall.h>
#ifdef TEST_USE_ALOG
#include "log.h"
#endif

#define CONSOLE_VERBOSE_LEVEL 4
#define CONSOLE_DEBUG_LEVEL 3
#define CONSOLE_WARNING_LEVEL 2
#define CONSOLE_ERROR_LEVEL 1
#define CONSOLE_PASS_LEVEL 1
#define CONSOLE_INFO_LEVEL 2

#define LOGLEVEL_ENV "TESTLOGLEVEL"

#define TEST_TIME_CALCULATE_UNIT_FLOAT_1000000 1000000.0f
#define TEST_TIME_CALCULATE_UNIT_1000 1000
#define MAX_TEST_PRINT_LENGTH 512
#define filename(x) strrchr(x, '/') ? strrchr(x, '/') + 1 : x

static inline int get_test_loglevel(void)
{
	char *loglevel_env = NULL;
	int   loglevel_value = CONSOLE_WARNING_LEVEL;

	loglevel_env = getenv(LOGLEVEL_ENV);
	if (loglevel_env != NULL) {
		loglevel_value = atoi(loglevel_env);
		/* loglevel value should in the configuration area */
		if ((loglevel_value >= 0) &&
		    (loglevel_value <= CONSOLE_VERBOSE_LEVEL))
			return loglevel_value;
	}

	/* default log level */
	loglevel_value = CONSOLE_WARNING_LEVEL;

	return loglevel_value;
}

static inline uint64_t test_gettime_us(void)
{
	struct timespec tp;
	uint64_t	timeTmp;

	(void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp);
	timeTmp = (((uint64_t)tp.tv_sec *
		    (uint64_t)TEST_TIME_CALCULATE_UNIT_FLOAT_1000000) +
		   ((uint64_t)tp.tv_nsec /
		    (uint64_t)TEST_TIME_CALCULATE_UNIT_1000));

	return timeTmp;
}

static inline int get_time(char *t)
{
	(void)snprintf(t, MAX_TEST_PRINT_LENGTH, "%.6lf",
		       (double)test_gettime_us() /
			       TEST_TIME_CALCULATE_UNIT_FLOAT_1000000);

	return 0;
}

static inline int get_date_time(char *t)
{
	time_t	   timep;
	struct tm *p;

	time(&timep);
	p = gmtime(&timep);
	sprintf(t, "%d-%d-%d %d:%d:%d", 1900 + p->tm_year, 1 + p->tm_mon,
		p->tm_mday, 8 + p->tm_hour, p->tm_min, p->tm_sec);
	return 0;
}

/* test_verbose defintion */
#define test_verbose(name, format, ...)                                  \
	do {                                                             \
		int  loglevel = get_test_loglevel();                     \
		char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
		get_time(time_local);                                    \
		if (loglevel >= CONSOLE_VERBOSE_LEVEL)                   \
			printf("[%s][TEST_LOG %s:%d][%ld][" name         \
			       "] V: " format " \n",                     \
			       time_local, filename(__FILE__), __LINE__, \
			       syscall(SYS_gettid), ##__VA_ARGS__);      \
	} while (0)

/* test_debug defintion */
#define test_debug(name, format, ...)                                    \
	do {                                                             \
		int  loglevel = get_test_loglevel();                     \
		char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
		get_time(time_local);                                    \
		if (loglevel >= CONSOLE_DEBUG_LEVEL)                     \
			printf("[%s][TEST_LOG %s:%d][%ld][" name         \
			       "] D: " format " \n",                     \
			       time_local, filename(__FILE__), __LINE__, \
			       syscall(SYS_gettid), ##__VA_ARGS__);      \
	} while (0)

/* test_warn defintion */
#define test_warn(name, format, ...)                                     \
	do {                                                             \
		int  loglevel = get_test_loglevel();                     \
		char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
		get_time(time_local);                                    \
		if (loglevel >= CONSOLE_WARNING_LEVEL)                   \
			printf("[%s][TEST_LOG %s:%d][%ld][" name         \
			       "] W: " format " \n",                     \
			       time_local, filename(__FILE__), __LINE__, \
			       syscall(SYS_gettid), ##__VA_ARGS__);      \
	} while (0)

/* test_err defintion */
#define test_err(name, format, ...)                                      \
	do {                                                             \
		int  loglevel = get_test_loglevel();                     \
		char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
		get_time(time_local);                                    \
		if (loglevel >= CONSOLE_ERROR_LEVEL)                     \
			printf("[%s][TEST_LOG %s:%d][%ld][" name         \
			       "] E: " format " \n",                     \
			       time_local, filename(__FILE__), __LINE__, \
			       syscall(SYS_gettid), ##__VA_ARGS__);      \
	} while (0)

/* test_info defintion */
#define test_info(name, format, ...)                                      \
	do {                                                             \
		int  loglevel = get_test_loglevel();                     \
		char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
		get_time(time_local);                                    \
		if (loglevel >= CONSOLE_INFO_LEVEL)                     \
			printf("[%s][TEST_LOG %s:%d][%ld][" name         \
			       "] I: " format " \n",                     \
			       time_local, filename(__FILE__), __LINE__, \
			       syscall(SYS_gettid), ##__VA_ARGS__);      \
	} while (0)

/* test_pass defintion */
#define test_pass(name, format, ...)                                     \
	do {                                                             \
		int  loglevel = get_test_loglevel();                     \
		char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
		get_time(time_local);                                    \
		if (loglevel >= CONSOLE_PASS_LEVEL)                      \
			printf("[%s][TEST_LOG %s:%d][%ld][" name         \
			       "] P: " format " \n",                     \
			       time_local, filename(__FILE__), __LINE__, \
			       syscall(SYS_gettid), ##__VA_ARGS__);      \
	} while (0)

#ifdef TEST_USE_ALOG
/* ALOG test_verbose defintion */
#define test_alog_verbose(format, ...)                                     \
	do {                                                               \
		int  loglevel = get_test_loglevel();                       \
		char time_local[MAX_TEST_PRINT_LENGTH];                    \
		get_time(time_local);                                      \
		ALOGV_IF(loglevel >= CONSOLE_VERBOSE_LEVEL,                \
			 "[%s][TEST_LOG %s:%d] " format " \n", time_local, \
			 filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
	} while (0)

/* ALOG test_debug defintion */
#define test_alog_debug(format, ...)                                       \
	do {                                                               \
		int  loglevel = get_test_loglevel();                       \
		char time_local[MAX_TEST_PRINT_LENGTH];                    \
		get_time(time_local);                                      \
		ALOGD_IF(loglevel >= CONSOLE_DEBUG_LEVEL,                  \
			 "[%s][TEST_LOG %s:%d] " format " \n", time_local, \
			 filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
	} while (0)

/* ALOG test_warn defintion */
#define test_alog_warn(format, ...)                                        \
	do {                                                               \
		int  loglevel = get_test_loglevel();                       \
		char time_local[MAX_TEST_PRINT_LENGTH];                    \
		get_time(time_local);                                      \
		ALOGW_IF(loglevel >= CONSOLE_WARNING_LEVEL,                \
			 "[%s][TEST_LOG %s:%d] " format " \n", time_local, \
			 filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
	} while (0)

/* ALOG test_info defintion */
#define test_alog_info(format, ...)                                         \
	do {                                                               \
		int  loglevel = get_test_loglevel();                       \
		char time_local[MAX_TEST_PRINT_LENGTH];                    \
		get_time(time_local);                                      \
		ALOGI_IF(loglevel >= CONSOLE_INFO_LEVEL,                  \
			 "[%s][TEST_LOG %s:%d] " format " \n", time_local, \
			 filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
	} while (0)

/* ALOG test_err defintion */
#define test_alog_err(format, ...)                                         \
	do {                                                               \
		int  loglevel = get_test_loglevel();                       \
		char time_local[MAX_TEST_PRINT_LENGTH];                    \
		get_time(time_local);                                      \
		ALOGE_IF(loglevel >= CONSOLE_ERROR_LEVEL,                  \
			 "[%s][TEST_LOG %s:%d] " format " \n", time_local, \
			 filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
	} while (0)

/* ALOG test_pass defintion */
#define test_alog_pass(format, ...)                                        \
	do {                                                               \
		int  loglevel = get_test_loglevel();                       \
		char time_local[MAX_TEST_PRINT_LENGTH];                    \
		get_time(time_local);                                      \
		ALOGI_IF(loglevel >= CONSOLE_PASS_LEVEL,                   \
			 "[%s][TEST_LOG %s:%d] " format " \n", time_local, \
			 filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
	} while (0)

#endif

#ifdef __cplusplus
}
#endif
#endif
