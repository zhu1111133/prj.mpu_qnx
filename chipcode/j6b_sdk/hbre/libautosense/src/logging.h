//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 - 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/

/**
 * @file log.h
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */
#ifndef _SRC_LOG_H_
#define _SRC_LOG_H_

#ifdef LOG_TAG
#undef LOG_TAG
#endif

#define LOG_TAG "[libautosense]"

#ifdef XX_ALOG_SUPPORT /* temp for coverity */
#include <logging.h> /* come from hbre/liblog */
#else
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#define LOGLEVEL_ENV	"LOGLEVEL"


#define CONSOLE_VERBOSE_LEVEL	15
#define CONSOLE_DEBUG_LEVEL		14
#define CONSOLE_INFO_LEVEL		13
#define CONSOLE_WARNING_LEVEL	12
#define CONSOLE_ERROR_LEVEL		11
#define CONSOLE_FATAL_LEVEL     10

#define CONSOLE_DEFAULT_LEVEL	CONSOLE_ERROR_LEVEL

#define here_fmt(fmt)		"[%s:%d] " fmt, __func__, __LINE__

static inline int32_t get_loglevel(void)
{
	const char *loglevel_env = NULL;
	int32_t loglevel_value = CONSOLE_DEFAULT_LEVEL;

	loglevel_env = getenv(LOGLEVEL_ENV);
	if (loglevel_env != NULL) {
		errno = 0;
		loglevel_value = (int32_t)strtol(loglevel_env, NULL, 10);
		if (errno != 0) {
			loglevel_value = CONSOLE_DEFAULT_LEVEL;
	    }
	}

	return loglevel_value;
}
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_verbose(fmt, ...)	\
	do {	\
		if (get_loglevel() >= CONSOLE_VERBOSE_LEVEL)	\
			(void)fprintf(stdout, LOG_TAG "[DEBUG]" here_fmt(fmt), ##__VA_ARGS__);	\
	} while (0);
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_debug(fmt, ...)	\
	do {	\
		if (get_loglevel() >= CONSOLE_DEBUG_LEVEL)	\
			(void)fprintf(stdout, LOG_TAG "[DEBUG]" here_fmt(fmt), ##__VA_ARGS__);	\
	} while (0);
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_info(fmt, ...)	\
	do {	\
		if (get_loglevel() >= CONSOLE_INFO_LEVEL)	\
			(void)fprintf(stdout, LOG_TAG "[INFO]" here_fmt(fmt), ##__VA_ARGS__);	\
	} while (0);
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_warn(fmt, ...)	\
	do {	\
		if (get_loglevel() >= CONSOLE_WARNING_LEVEL)	\
			(void)fprintf(stdout, LOG_TAG "[WARN]" here_fmt(fmt), ##__VA_ARGS__);	\
	} while (0);
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_err(fmt, ...)	\
	do {	\
		if (get_loglevel() >= CONSOLE_ERROR_LEVEL)	\
			(void)fprintf(stdout, LOG_TAG "[ERROR]" here_fmt(fmt), ##__VA_ARGS__);	\
	} while (0);
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_fatal(fmt, ...)	\
	do {	\
		if (get_loglevel() >= CONSOLE_FATAL_LEVEL)	\
			(void)fprintf(stdout, LOG_TAG "[FATAL]" here_fmt(fmt), ##__VA_ARGS__);	\
	} while (0);

#endif /* ALOG_SUPPORT */
#endif /* _SRC_LOG_H_ */
