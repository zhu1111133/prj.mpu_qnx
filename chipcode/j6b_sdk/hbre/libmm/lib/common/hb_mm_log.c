/****************************************************************************
 *                     COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                    All rights reserved.
 ****************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <errno.h>
#include <pthread.h>

#define LOG_TAG "ffmedia"

#ifdef ENABLE_SYSTEM_LOG
#include "logging.h"
#endif
#include <time.h>
#include "common/inc/hb_mm_log.h"
#ifdef __linux__
#include <sys/syscall.h>
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
#define gettid() syscall(SYS_gettid)
#endif

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int32_t max_log_level = MAX_LOG_LEVEL;
#ifndef pr_info
#define pr_info(fmt, ...) \
	do { \
		printf(fmt, ##__VA_ARGS__); \
	} while (0);
#endif
#ifndef pr_err
#define pr_err(fmt, ...) \
	do { \
		printf(fmt, ##__VA_ARGS__); \
	} while (0);
#endif
#ifndef pr_warn
#define pr_warn(fmt, ...) \
	do { \
		printf(fmt, ##__VA_ARGS__); \
	} while (0);
#endif
#ifndef pr_debug
#define pr_debug(fmt, ...) \
	do { \
		printf(fmt, ##__VA_ARGS__); \
	} while (0);
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint64_t mm_gettime_us(void) {
	struct timespec tp;

	clock_gettime(CLOCK_MONOTONIC, &tp);

	return ((uint64_t)tp.tv_sec * 1000000UL + (uint64_t)tp.tv_nsec / 1000UL);
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void logging(int32_t level, const char *format, ...) {
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list ptr;
	char logBuf[MAX_LARGE_PRINT_LENGTH] = {0};
	//char* prefix = "";
	char secPrefix[MAX_PRINT_LENGTH] = {0};

	if (level > max_log_level)
		return;

	(void)snprintf(secPrefix, sizeof(secPrefix), "[%.5lf][%d:%ld]",
		(double)mm_gettime_us()/1000000.0, getpid(), (int64_t)gettid());

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(ptr, format);
	(void)vsnprintf(logBuf, sizeof(logBuf), format, ptr);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end(ptr);

	switch (level) {
	case INFO:
		pr_info("%s%s", secPrefix, logBuf);
		break;
	case ERR:
		pr_err("%s%s", secPrefix, logBuf);
		break;
	case TRACE:
		pr_debug("%s%s", secPrefix, logBuf);
		break;
	case WARN:
		pr_warn("%s%s", secPrefix, logBuf);
		break;
	default:
		pr_debug("%s%s", secPrefix, logBuf);
	}
}
