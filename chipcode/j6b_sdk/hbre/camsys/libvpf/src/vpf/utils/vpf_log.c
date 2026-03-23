//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: vpf_log.c
 * @
 * @NO{S09E05C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#include "log.h"
#include "logging.h"
#include "vpf_log.h"
#include "hb_camsys_osal.h"

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define android_printLog_dbg(fmt, ...) android_printLog(3, NULL, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define android_printLog_info(fmt, ...) android_printLog(4, NULL, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define android_printLog_warn(fmt, ...) android_printLog(5, NULL, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define android_printLog_err(fmt, ...) android_printLog(6, NULL, fmt, ##__VA_ARGS__)

#define MAX_VPF_PRINT_LENGTH 512 /**< max vpf print length  @NO{S09E05C02U} */
#define MAX_VPF_LARGE_PRINT_LENGTH 1024 /**< max vpf print large length @NO{S09E05C02U} */

#define HB_TIME_CALCULATE_UNIT_1000 1000
#define HB_TIME_CALCULATE_UNIT_1000000 1000000
#define HB_TIME_CALCULATE_UNIT_FLOAT_1000000 1000000.0f

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get system time
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval uint64_t timeTmp:system time
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static uint64_t vpf_gettime_us(void)
{
	struct timespec tp;
	uint64_t timeTmp;

	(void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp);
	timeTmp = (((uint64_t)tp.tv_sec * (uint64_t)HB_TIME_CALCULATE_UNIT_1000000) +
		   ((uint64_t)tp.tv_nsec / (uint64_t)HB_TIME_CALCULATE_UNIT_1000));

	return timeTmp;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get log level for debug
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval int32_t loglevel_value:log level
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static osal_inline int32_t vpf_get_loglevel(void)
{
	const char *loglevel_env = NULL;
	int32_t loglevel_value = ALOG_INFO_LEVEL;

	loglevel_env = getenv(LOGLEVEL_ENV);

	if (loglevel_env != NULL) {
		errno = 0;
		loglevel_value = (int32_t)strtol(loglevel_env, NULL, 0);
		if (errno != 0) {
			return -1;
		}
		/* loglevel value should in the configuration area */
		if (((loglevel_value >= ALOG_ERROR_LEVEL) && (loglevel_value <= ALOG_DEBUG_LEVEL)))
			return loglevel_value;
	}

	/* default log level */
	loglevel_value = ALOG_INFO_LEVEL;

	return loglevel_value;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief check the input log level is in the range or not
 *
 * @param[in] vpm_log_level_e level:log level value
 * @param[out] None
 *
 * @retval 0:log level is in the range that could print
 * @retval -1:log level is not the range that could print
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline int32_t loglevel_check(vpf_log_level_e level)
{
	int32_t loglevel = vpf_get_loglevel();

	//print only in alog rang
	if (((int32_t)level <= loglevel) && (loglevel >= (int32_t)VPF_ERR) && (loglevel <= (int32_t)VPF_DEBUG)) {
		return 0;
	} else {
		return -1;
	}
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Print log;
 *
 * @param[in] level: log level value
 * @param[in] format: log string;
 * @param[out] None
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void vpf_log_warpper(vpf_log_level_e level, const char *format, ...)
{
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list ptr;
	char logBuf[MAX_VPF_LARGE_PRINT_LENGTH] = { 0 };
	char secPrefix[MAX_VPF_PRINT_LENGTH] = { 0 };

	if (level >= MAX_VPF_LOG_LEVEL || (loglevel_check(level) == -1))
		return;

	(void)snprintf(secPrefix, MAX_VPF_PRINT_LENGTH, "[%.6lf]",
		       (float)vpf_gettime_us() / HB_TIME_CALCULATE_UNIT_FLOAT_1000000);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(ptr, format); /*PRQA S 5140*/
	(void)vsnprintf(logBuf, MAX_VPF_LARGE_PRINT_LENGTH, format, ptr);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end(ptr);

	switch (level) {
	case VPF_INFO:
		(void)android_printLog_info("%s%s", secPrefix, logBuf);
		break;
	case VPF_ERR:
		(void)android_printLog_err("%s%s", secPrefix, logBuf);
		break;
	case VPF_DEBUG:
		(void)android_printLog_dbg("%s%s", secPrefix, logBuf);
		break;
	case VPF_WARN:
		(void)android_printLog_warn("%s%s", secPrefix, logBuf);
		break;
	default:
		(void)android_printLog_dbg("%s%s", secPrefix, logBuf);
		break;
	}
}