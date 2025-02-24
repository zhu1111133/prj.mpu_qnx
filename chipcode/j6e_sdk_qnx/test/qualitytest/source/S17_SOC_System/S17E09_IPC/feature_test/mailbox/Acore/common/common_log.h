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

#define NONE "\e[0m" //清除颜色，即之后的打印为正常输出，之前的不受影响
#define BLACK "\e[0;30m" //深黑
#define L_BLACK "\e[1;30m" //亮黑，偏灰褐
#define RED "\e[0;31m" //深红，暗红
#define L_RED "\e[1;31m" //鲜红
#define GREEN "\e[0;32m" //深绿，暗绿
#define L_GREEN "\e[1;32m" //鲜绿
#define BROWN "\e[0;33m" //深黄，暗黄
#define YELLOW "\e[1;33m" //鲜黄
#define BLUE "\e[0;34m" //深蓝，暗蓝
#define L_BLUE "\e[1;34m" //亮蓝，偏白灰
#define PURPLE "\e[0;35m" //深粉，暗粉，偏暗紫
#define L_PURPLE "\e[1;35m" //亮粉，偏白灰
#define CYAN "\e[0;36m" //暗青色
#define L_CYAN "\e[1;36m" //鲜亮青色
#define GRAY "\e[0;37m" //灰色
#define WHITE "\e[1;37m" //白色，字体粗一点，比正常大，比bold小
#define BOLD "\e[1m" //白色，粗体
#define UNDERLINE "\e[4m" //下划线，白色，正常大小
#define BLINK "\e[5m" //闪烁，白色，正常大小
#define REVERSE "\e[7m" //反转，即字体背景为白色，字体为黑色
#define HIDE "\e[8m" //隐藏
#define CLEAR "\e[2J" //清除
#define CLRLINE "\r\e[K" //清除行

#define TEST_TIME_CALCULATE_UNIT_FLOAT_1000000 1000000.0f
#define TEST_TIME_CALCULATE_UNIT_1000 1000
#define MAX_TEST_PRINT_LENGTH 512
#define filename(x) strrchr(x, '/') ? strrchr(x, '/') + 1 : x

static inline int get_loglevel(void)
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

	(void)clock_gettime(CLOCK_MONOTONIC, &tp);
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

static inline int set_clor(int value)
{
	//	return 1;

	if (value == 0)
		printf(NONE);
	else if (value == 1) //CONSOLE_ERROR_LEVEL
		printf(L_RED);
	else if (value == 2) //CONSOLE_WARNING_LEVEL
		printf(YELLOW);
	else if (value == 3) //CONSOLE_DEBUG_LEVEL
		printf(L_CYAN);
	else if (value == 4) //CONSOLE_VERBOSE_LEVEL
		printf(NONE);
	else if (value == 5) //CONSOLE_PASS_LEVEL
		printf(GREEN);

	return 0;
}

/* test_verbose defintion */
#define test_verbose(name, format, ...)                                  \
	do {                                                             \
		set_clor(4);                                             \
		int  loglevel = get_loglevel();                          \
		char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
		get_time(time_local);                                    \
		if (loglevel >= CONSOLE_VERBOSE_LEVEL)                   \
			printf("[%s][TEST_LOG %s:%d][%ld][" name         \
			       "] V: " format " \n",                     \
			       time_local, filename(__FILE__), __LINE__, \
			       syscall(SYS_gettid), ##__VA_ARGS__);      \
		set_clor(0);                                             \
	} while (0)

/* test_debug defintion */
#define test_debug(name, format, ...)                                    \
	do {                                                             \
		set_clor(3);                                             \
		int  loglevel = get_loglevel();                          \
		char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
		get_time(time_local);                                    \
		if (loglevel >= CONSOLE_DEBUG_LEVEL)                     \
			printf("[%s][TEST_LOG %s:%d][%ld][" name         \
			       "] D: " format " \n",                     \
			       time_local, filename(__FILE__), __LINE__, \
			       syscall(SYS_gettid), ##__VA_ARGS__);      \
		set_clor(0);                                             \
	} while (0)

/* test_warn defintion */
#define test_warn(name, format, ...)                                     \
	do {                                                             \
		set_clor(2);                                             \
		int  loglevel = get_loglevel();                          \
		char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
		get_time(time_local);                                    \
		if (loglevel >= CONSOLE_WARNING_LEVEL)                   \
			printf("[%s][TEST_LOG %s:%d][%ld][" name         \
			       "] W: " format " \n",                     \
			       time_local, filename(__FILE__), __LINE__, \
			       syscall(SYS_gettid), ##__VA_ARGS__);      \
		set_clor(0);                                             \
	} while (0)

/* test_err defintion */
#define test_err(name, format, ...)                                      \
	do {                                                             \
		set_clor(1);                                             \
		int  loglevel = get_loglevel();                          \
		char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
		get_time(time_local);                                    \
		if (loglevel >= CONSOLE_ERROR_LEVEL)                     \
			printf("[%s][TEST_LOG %s:%d][%ld][" name         \
			       "] E: " format " \n",                     \
			       time_local, filename(__FILE__), __LINE__, \
			       syscall(SYS_gettid), ##__VA_ARGS__);      \
		set_clor(0);                                             \
	} while (0)

/* test_info defintion */
#define test_info(name, format, ...)                                      \
	do {                                                             \
		set_clor(0);                                             \
		int  loglevel = get_loglevel();                          \
		char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
		get_time(time_local);                                    \
		if (loglevel >= CONSOLE_INFO_LEVEL)                     \
			printf("[%s][TEST_LOG %s:%d][%ld][" name         \
			       "] I: " format " \n",                     \
			       time_local, filename(__FILE__), __LINE__, \
			       syscall(SYS_gettid), ##__VA_ARGS__);      \
		set_clor(0);                                             \
	} while (0)

/* test_pass defintion */
#define test_pass(name, format, ...)                                     \
	do {                                                             \
		set_clor(5);                                             \
		int  loglevel = get_loglevel();                          \
		char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
		get_time(time_local);                                    \
		if (loglevel >= CONSOLE_PASS_LEVEL)                      \
			printf("[%s][TEST_LOG %s:%d][%ld][" name         \
			       "] P: " format " \n",                     \
			       time_local, filename(__FILE__), __LINE__, \
			       syscall(SYS_gettid), ##__VA_ARGS__);      \
		set_clor(0);                                             \
	} while (0)

#ifdef TEST_USE_ALOG
/* ALOG test_verbose defintion */
#define test_alog_verbose(format, ...)                                     \
	do {                                                               \
		int  loglevel = get_loglevel();                            \
		char time_local[MAX_TEST_PRINT_LENGTH];                    \
		get_time(time_local);                                      \
		ALOGV_IF(loglevel >= CONSOLE_VERBOSE_LEVEL,                \
			 "[%s][TEST_LOG %s:%d] " format " \n", time_local, \
			 filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
	} while (0)

/* ALOG test_debug defintion */
#define test_alog_debug(format, ...)                                       \
	do {                                                               \
		int  loglevel = get_loglevel();                            \
		char time_local[MAX_TEST_PRINT_LENGTH];                    \
		get_time(time_local);                                      \
		ALOGD_IF(loglevel >= CONSOLE_DEBUG_LEVEL,                  \
			 "[%s][TEST_LOG %s:%d] " format " \n", time_local, \
			 filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
	} while (0)

/* ALOG test_warn defintion */
#define test_alog_warn(format, ...)                                        \
	do {                                                               \
		int  loglevel = get_loglevel();                            \
		char time_local[MAX_TEST_PRINT_LENGTH];                    \
		get_time(time_local);                                      \
		ALOGW_IF(loglevel >= CONSOLE_WARNING_LEVEL,                \
			 "[%s][TEST_LOG %s:%d] " format " \n", time_local, \
			 filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
	} while (0)

/* ALOG test_info defintion */
#define test_alog_info(format, ...)                                         \
	do {                                                               \
		int  loglevel = get_loglevel();                            \
		char time_local[MAX_TEST_PRINT_LENGTH];                    \
		get_time(time_local);                                      \
		ALOGI_IF(loglevel >= CONSOLE_INFO_LEVEL,                  \
			 "[%s][TEST_LOG %s:%d] " format " \n", time_local, \
			 filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
	} while (0)

/* ALOG test_err defintion */
#define test_alog_err(format, ...)                                         \
	do {                                                               \
		int  loglevel = get_loglevel();                            \
		char time_local[MAX_TEST_PRINT_LENGTH];                    \
		get_time(time_local);                                      \
		ALOGE_IF(loglevel >= CONSOLE_ERROR_LEVEL,                  \
			 "[%s][TEST_LOG %s:%d] " format " \n", time_local, \
			 filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
	} while (0)

/* ALOG test_pass defintion */
#define test_alog_pass(format, ...)                                        \
	do {                                                               \
		int  loglevel = get_loglevel();                            \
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
