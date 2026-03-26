//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef LOG_UTILS_H
#define LOG_UTILS_H

#include <logging.h>
#include <log.h>
#ifdef __cplusplus
extern "C" {
#endif

#define MAX_DISP_PRINT_LENGTH 512
#define MAX_DISP_LARGE_PRINT_LENGTH 1024

typedef enum {
	DISP_NONE = 0,
	DISP_ERR,
	DISP_WARN,
	DISP_INFO,
	DISP_DEBUG,
	MAX_DISP_LOG_LEVEL
} disp_log_level_e;


#define __FILENAME__ (&__builtin_strrchr("/" __FILE__, '/')[1])
#define disp_pr_fmt(fmt)    "[%s]:[%s][%d]" fmt, __FILENAME__, __func__, __LINE__
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define android_printLog_dbg(fmt, ...)    android_printLog(3, NULL, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define android_printLog_info(fmt, ...)    android_printLog(4, NULL, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define android_printLog_warn(fmt, ...)    android_printLog(5, NULL, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define android_printLog_err(fmt, ...)    android_printLog(6, NULL, fmt, ##__VA_ARGS__)

static uint64_t disp_gettime_us(void)
{
	struct timespec tp;
	uint64_t	timeTmp;

	(void)clock_gettime(CLOCK_MONOTONIC, &tp);
	timeTmp = (((uint64_t)tp.tv_sec * (uint64_t)1000000) +
		   ((uint64_t)tp.tv_nsec / (uint64_t)1000));

	return timeTmp;
}

static int32_t disp_get_loglevel(void)
{
	const char   *loglevel_env = NULL;
	int32_t loglevel_value = ALOG_INFO_LEVEL;

	loglevel_env = getenv(LOGLEVEL_ENV);

	if (loglevel_env != NULL) {
		//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
		loglevel_value = atoi(loglevel_env);
		/* loglevel value should in the configuration area */
		if (((loglevel_value < ALOG_ERROR_LEVEL) ||
		     (loglevel_value > ALOG_DEBUG_LEVEL)))
			loglevel_value = ALOG_INFO_LEVEL;
	}

	return loglevel_value;
}

static int32_t loglevel_check(disp_log_level_e level)
{
	int32_t loglevel = disp_get_loglevel();

	//print only in alog rang
	if (((int32_t)level <= loglevel) && (loglevel >= (int32_t)DISP_ERR) &&
	    (loglevel <= (int32_t)DISP_DEBUG))
		return 0;

	return -1;
}

static void disp_utils_log_warpper(disp_log_level_e level, const char *format, ...)
{
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list ptr;
	char	logBuf[MAX_DISP_LARGE_PRINT_LENGTH] = { 0 };
	char	secPrefix[MAX_DISP_PRINT_LENGTH] = { 0 };

	if (level >= MAX_DISP_LOG_LEVEL || (loglevel_check(level) == -1)) {
		return;
	}

	(void)snprintf(secPrefix, MAX_DISP_PRINT_LENGTH, "[%.6lf]",
		       (float)disp_gettime_us() / 1000000.0f);

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(ptr, format); /*PRQA S 5140*/
	(void)vsnprintf(logBuf, MAX_DISP_LARGE_PRINT_LENGTH, format, ptr);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end(ptr);

	switch (level) {
	case DISP_INFO:
		(void)android_printLog_info("%s%s", secPrefix, logBuf);
		break;
	case DISP_ERR:
		(void)android_printLog_err("%s%s", secPrefix, logBuf);
		break;
	case DISP_DEBUG:
		(void)android_printLog_dbg("%s%s", secPrefix, logBuf);
		break;
	case DISP_WARN:
		(void)android_printLog_warn("%s%s", secPrefix, logBuf);
		break;
	default:
		(void)android_printLog_dbg("%s%s", secPrefix, logBuf);
		break;
	}
}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define disp_err(fmt, ...)		disp_utils_log_warpper(DISP_ERR, disp_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define disp_warn(fmt, ...)		disp_utils_log_warpper(DISP_WARN, disp_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define disp_dbg(fmt, ...)		disp_utils_log_warpper(DISP_DEBUG, disp_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define disp_log(fmt, ...)		disp_utils_log_warpper(DISP_INFO, disp_pr_fmt(fmt), ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif
#endif
