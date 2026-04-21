/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef LOG_H
#define LOG_H

#include <stdint.h>
#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>
#include <process.h>
#include <time.h>
#include "logging.h"

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
enum {NONE = 0, INFO, WARN, ERR, TRACE, MAX_LOG_LEVEL};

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

static unsigned long gettime_us(void)
{
	struct timespec tp;

	clock_gettime(CLOCK_MONOTONIC, &tp);

	return ((uint64_t)tp.tv_sec * 1000000U + (uint64_t)tp.tv_nsec / 1000U);
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static void ion_printf(int32_t level, const char *format, ...)
{
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list ptr;
	char    logBuf[MAX_LARGE_PRINT_LENGTH] = {0};
	char*   prefix = "";
	char*   postfix = "";
	char secPrefix[MAX_PRINT_LENGTH] = { 0 };

	if (level > MAX_LOG_LEVEL) {
		return;
	}

	postfix = ANSI_COLOR_RESET;
	switch (level) {
	case INFO:
		prefix = ANSI_COLOR_INFO;
		break;
	case ERR:
		prefix = ANSI_COLOR_ERR"[ERROR]";
		break;
	case TRACE:
		prefix = ANSI_COLOR_TRACE;
		break;
	case WARN:
		prefix = ANSI_COLOR_WARN"[WARN]";
		break;
	default:
		prefix = "";
		break;
	}

	(void)snprintf(secPrefix, sizeof(secPrefix), "[%.5lf][%d:%d]",
		(double)gettime_us()/1000000.0, getpid(), gettid());

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(ptr, format);
	(void)vsnprintf(logBuf, sizeof(logBuf), format, ptr);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end(ptr);

	switch (level) {
	case INFO:
		pr_info("%s%s%s%s", prefix, secPrefix, logBuf, postfix);
		break;
	case ERR:
		pr_err("%s%s%s%s", prefix, secPrefix, logBuf, postfix);
		break;
	case TRACE:
		pr_debug("%s%s%s%s", prefix, secPrefix, logBuf, postfix);
		break;
	case WARN:
		pr_warn("%s%s%s%s", prefix, secPrefix, logBuf, postfix);
		break;
	default:
		pr_debug("%s%s%s%s", prefix, secPrefix, logBuf, postfix);
		break;
	}

	return;
}

#define MEMLOG ion_printf

#endif
