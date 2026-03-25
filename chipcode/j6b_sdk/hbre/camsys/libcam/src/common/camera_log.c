//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_log.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>

#include "camera_sys.h"
#include "camera_log.h"
#include "camera_env.h"

/**
 * @NO{S10E01C02}
 * @ASIL{B}
 * @brief get loglevel from env
 *
 * @return loglevel value to get
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_get_loglevel(void)
{
	int32_t loglevel_value;

#ifdef CAMENV_CAM_LOGLEVEL
	/* CAM_LOGLEVEL env first */
	loglevel_value = camera_env_get_long(CAMENV_CAM_LOGLEVEL, -1);
	if (loglevel_value >= 0)
		return loglevel_value;
#endif

#ifdef CAM_CONFIG_LOG_USE_ALOG
	loglevel_value = camera_env_get_long(LOGLEVEL_ENV, ALOG_INFO_LEVEL);

	/* loglevel value should in the configuration area */
	if (((loglevel_value >= ALOG_ERROR_LEVEL) && (loglevel_value <= ALOG_DEBUG_LEVEL)))
		return loglevel_value;

	return ALOG_INFO_LEVEL;
#else
	loglevel_value = camera_env_get_long(CAMENV_LOGLEVEL, CAM_INFO);

	if (((loglevel_value >= CAM_ERR) && (loglevel_value <= CAM_DEBUG)))
		return loglevel_value;

	return CAM_INFO;
#endif
}

/**
 * @NO{S10E01C02}
 * @ASIL{B}
 * @brief check loglevel if valid to show?
 *
 * @param[in] level: the level of log to check
 *
 * @return 0:Success to log output, <0:Failure not log output
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_loglevel_check(camera_loglevel_t level)
{
	int32_t loglevel = camera_get_loglevel();

	//print only in alog rang
	return ((((int32_t)level <= loglevel) && (loglevel >= (int32_t)CAM_ERR) &&
		 (loglevel <= (int32_t)CAM_DEBUG)) ? 0 : -1);
}


/**
 * @NO{S10E01C02}
 * @ASIL{B}
 * @brief camera log output warpper
 *
 * @param[in] level: the level of this log
 * @param[in] format: the log format string
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_log_warpper(camera_loglevel_t level, const char *format, ...)
{
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list ptr;

	if ((level >= CAM_LOGLEVEL_MAX) || (camera_loglevel_check(level) == -1))
		return;

	{
		char secPrefix[CAMERA_LOG_PREFIX_LENGTH] = {0};
		char logBuf[CAMERA_LOG_BUFFER_LENGTH] = {0};

		(void)snprintf(secPrefix, sizeof(secPrefix), "[%.6lf]",
			(float)camera_sys_gettime_us()/(float)CAMERA_TIME_CAL_UNIT_S2US);/*PRQA S 5209*/

		//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
		va_start(ptr, format);/*PRQA S 0315,5140*/
		(void)vsnprintf(logBuf, sizeof(logBuf), format, ptr);
		//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
		va_end(ptr);

		switch (level) {
		case CAM_INFO:
			(void)camera_printLog_info("%s%s", secPrefix, logBuf);
			break;
		case CAM_ERR:
			(void)camera_printLog_err("%s%s", secPrefix, logBuf);
			break;
		case CAM_DEBUG:
			(void)camera_printLog_dbg("%s%s", secPrefix, logBuf);
			break;
		case CAM_WARN:
			(void)camera_printLog_warn("%s%s", secPrefix, logBuf);
			break;
		default:
			(void)camera_printLog_dbg("%s%s", secPrefix, logBuf);
			break;
		}
	}
}

