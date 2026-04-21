//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdarg.h> /* PRQA S 5130 */
#include "logging.h"
#include "utils/mem_log.h"
#ifdef __linux__
#include <sys/syscall.h>
#define hb_gettid() syscall(SYS_gettid)
#else
#include <process.h>
#define hb_gettid() gettid()
#endif

#define TAG "[MEMOSAL]"

#ifndef pr_info
#define pr_info(fmt, ...) \
	do { \
		(void)printf(fmt, ##__VA_ARGS__); \
	} while (0);
#endif
#ifndef pr_err
#define pr_err(fmt, ...) \
	do { \
		(void)printf(fmt, ##__VA_ARGS__); \
	} while (0);
#endif
#ifndef pr_warn
#define pr_warn(fmt, ...) \
	do { \
		(void)printf(fmt, ##__VA_ARGS__); \
	} while (0);
#endif
#ifndef pr_debug
#define pr_debug(fmt, ...) \
	do { \
		(void)printf(fmt, ##__VA_ARGS__); \
	} while (0);
#endif

#define MAX_PRINT_LENGTH 256
#define MAX_LARGE_PRINT_LENGTH 512

#define ANSI_COLOR_ERR      "\x1b[31m"       // RED
#define ANSI_COLOR_TRACE    "\x1b[32m"       // GREEN
#define ANSI_COLOR_WARN     "\x1b[33m"       // YELLOW
#define ANSI_COLOR_BLUE     "\x1b[34m"       // BLUE
#define ANSI_COLOR_INFO     ""
// For future
#define ANSI_COLOR_MAGENTA  "\x1b[35m"       // MAGENTA
#define ANSI_COLOR_CYAN     "\x1b[36m"       // CYAN
#define ANSI_COLOR_RESET    "\x1b[0m"        // RESET

/**
 * Purpose: Max log level, will not print log if the level is greater than max_log_level
 * Value: 5
 * Range: [0, 5]
 * Attention: NA
 */

static uint64_t mem_gettime_us(void)
{
	struct timespec tp;

	(void)clock_gettime(CLOCK_MONOTONIC, &tp);

	return ((uint64_t)tp.tv_sec * 1000000U + ((uint64_t)tp.tv_nsec / 1000U));
}

void mem_osal_log(int32_t level, const char *format, ...)
{
	int32_t max_log_level = MAX_LOG_LEVEL;
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list ptr;
	char    logBuf[MAX_LARGE_PRINT_LENGTH] = {0};
	char secPrefix[MAX_PRINT_LENGTH] = { 0 };

	if (level > max_log_level) {
		return;
	}

#ifdef __QNX__
	(void)snprintf(secPrefix, MAX_PRINT_LENGTH, "[%.5lf][%d:%d]",
		(float)mem_gettime_us()/1000000.0, getpid(), hb_gettid());
#else
	(void)snprintf(secPrefix, MAX_PRINT_LENGTH, "[%.5lf][%d:%ld]",
		(float)mem_gettime_us()/1000000.0, getpid(), hb_gettid());
#endif

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(ptr, format);/* PRQA S 5140 */
	(void)vsnprintf(logBuf, MAX_LARGE_PRINT_LENGTH, format, ptr);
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
		break;
	}

	return;
}

