/**
 * @file ota_log.h
 *
 * @NO{S21E03C04U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef __OTA_SERVICE_OTA_LOG_H__
#define __OTA_SERVICE_OTA_LOG_H__
#include <stdint.h>
#include <stdlib.h>
#ifdef __linux__
#include <linux/fs.h>
#endif
#include "log.h"

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define STRINGIZE_NO_EXPANSION(x) #x
#define STRINGIZE(x) STRINGIZE_NO_EXPANSION(x)
#define HERE __FILE__ ":" STRINGIZE(__LINE__)
#define L_INFO "[OTA_INFO][" HERE "] "
#define L_WARNING "[OTA_WARNING][" HERE "] "
#define L_ERROR "[OTA_ERROR][" HERE "] "
#define L_DEBUG "[OTA_DEBUG][" HERE "] "

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief check system debug level
 *
 * @return debug level
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline int32_t check_debug_level(void)
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	static int32_t debug_flag = -1;
	const char    *dbg_env;
	int32_t	       ret;

	if (debug_flag >= 0) {
		return debug_flag;
	} else {
		dbg_env = getenv("OTA_DEBUG_FLAG");
		if (dbg_env != NULL) {
			//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
			ret = atoi(dbg_env);
			if (ret <= 0) {
				debug_flag = 0;
			} else {
				debug_flag = ret;
			}
		} else {
			debug_flag = 0;
		}
	}

	return debug_flag;
}

#ifndef pr_fmt
#define pr_fmt(fmt) fmt
#endif

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define OTA_LOGERR(fmt, ...)                                            \
	do {                                                            \
		(void)fprintf(stderr, L_ERROR "" pr_fmt(fmt), ##__VA_ARGS__); \
		ALOGE(L_ERROR "" fmt, ##__VA_ARGS__);                   \
	} while (0); /**< OTA error information */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define OTA_LOGWARN(fmt, ...)                                             \
	do {                                                              \
		(void)fprintf(stderr, L_WARNING "" pr_fmt(fmt), ##__VA_ARGS__); \
		ALOGW(L_WARNING "" fmt, ##__VA_ARGS__);                   \
	} while (0); /**< OTA warn information */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define OTA_LOGINFO(fmt, ...)                                          \
	do {                                                           \
		(void)fprintf(stdout, "\r\033[K" L_INFO "" pr_fmt(fmt), ##__VA_ARGS__); \
		ALOGI(L_INFO "" fmt, ##__VA_ARGS__);                   \
	} while (0); /**< OTA info information */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define OTA_LOGDEBUG(fmt, ...)                                  \
	do {                                                    \
		int loglevel = check_debug_level();             \
		if (loglevel > 0)                               \
		(void)fprintf(stdout, "\r\033[K" L_DEBUG "" pr_fmt(fmt), \
				##__VA_ARGS__);                 \
		ALOGD(L_DEBUG "" fmt, ##__VA_ARGS__);           \
	} while (0); /**< OTA debug information */

#endif
