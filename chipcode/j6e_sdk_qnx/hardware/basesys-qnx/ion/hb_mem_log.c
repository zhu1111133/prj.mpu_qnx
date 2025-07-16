/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdint.h>
#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>
#include <process.h>
#include <time.h>

#include "osal.h"
#include "hb_mem_log.h"

#define TAG "[MEMOSAL]"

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

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static int32_t max_log_level = MAX_LOG_LEVEL;

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint64_t mem_gettime_us(void)
{
	struct timespec tp;

	clock_gettime(CLOCK_MONOTONIC, &tp);

	return ((uint64_t)tp.tv_sec * 1000000U + (uint64_t)tp.tv_nsec / 1000U);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void mem_osal_log(int32_t level, const char *format, ...)
{
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list ptr;
	char    logBuf[MAX_LARGE_PRINT_LENGTH] = {0};
	char*   prefix = "";
	char*   postfix = "";
	char secPrefix[MAX_PRINT_LENGTH] = { 0 };

	if (level > max_log_level) {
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

	snprintf(secPrefix, MAX_PRINT_LENGTH, "[%.5lf][%d:%d]",
		(float)mem_gettime_us()/1000000.0, getpid(), gettid());

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(ptr, format);
	vsnprintf(logBuf, MAX_LARGE_PRINT_LENGTH, format, ptr);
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

