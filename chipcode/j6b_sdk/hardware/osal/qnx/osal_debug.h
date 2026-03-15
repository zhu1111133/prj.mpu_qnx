/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_DEBUG_H__
#define __OSAL_QNX_DEBUG_H__
#include <stdio.h>
#include <assert.h>
#ifdef CONFIG_HB_DYNAMIC_DEBUG
#include "../../basesys-qnx/dynamic_debug/dynamic_debug.h"
#endif

#ifdef ENABLE_OSAL_PR_SLOG2

#ifndef pr_fmt
#define pr_fmt(fmt) fmt
#endif

#include <qh/log.h>

#define OSAL_DISABLE_DEBUG_LOG 1

/*
 * @brief print crit log
 *
 * @param[in] fmt log format
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define osal_pr_crit(fmt, ...)    \
	qh_log_noloc_critical(pr_fmt(fmt), ##__VA_ARGS__)

/*
 * @brief print alert log
 *
 * @param[in] fmt log format
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define osal_pr_alert(fmt, ...)    \
	qh_log_noloc_critical(pr_fmt(fmt), ##__VA_ARGS__)

/**
 * @brief print emergency log
 *
 * @param[in] fmt log format
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define osal_pr_emerg(fmt, ...)    \
	qh_log_noloc_shutdown(pr_fmt(fmt), ##__VA_ARGS__)

 /**
  * @brief print error log
  *
  * @param[in] fmt log format
  */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define osal_pr_err(fmt, ...)    \
	qh_log_noloc_error(pr_fmt(fmt), ##__VA_ARGS__)

 /**
  * @brief print warning log
  *
  * @param[in] fmt log format
  */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define osal_pr_warn(fmt, ...)    \
	qh_log_noloc_warning(pr_fmt(fmt), ##__VA_ARGS__)

 /**
  * @brief print info log
  *
  * @param[in] fmt log format
  */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define osal_pr_info(fmt, ...)    \
	qh_log_noloc_info(pr_fmt(fmt), ##__VA_ARGS__)

 /**
  * @brief print debug log, support dynamic control
  *
  * @param[in] fmt log format
  */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#ifndef OSAL_DISABLE_DEBUG_LOG
#ifdef CONFIG_HB_DYNAMIC_DEBUG
#define osal_pr_debug(fmt, ...) qnx_pr_debug(fmt, ##__VA_ARGS__)
#else
#define osal_pr_debug(fmt, ...) qh_log_noloc_debug1(pr_fmt(fmt), ##__VA_ARGS__)
#endif
#else
#define osal_pr_debug(fmt, ...) 	((void)0)
#endif

 /**
  * @brief print debug log with default loglevel
  *
  * @param[in] fmt log format
  */
#define osal_print printf
#else
/*
 * @brief print crit log
 *
 * @param[in] fmt log format
 */
#define osal_pr_crit printf

/*
 * @brief print alert log
 *
 * @param[in] fmt log format
 */
#define osal_pr_alert printf

/**
 * @brief print emergency log
 *
 * @param[in] fmt log format
 */
#define osal_pr_emerg printf

 /**
  * @brief print error log
  *
  * @param[in] fmt log format
  */
#define osal_pr_err printf

 /**
  * @brief print warning log
  *
  * @param[in] fmt log format
  */
#define osal_pr_warn printf

 /**
  * @brief print info log
  *
  * @param[in] fmt log format
  */
#define osal_pr_info printf

 /**
  * @brief print debug log, support dynamic control
  *
  * @param[in] fmt log format
  */
#ifdef CONFIG_HB_DYNAMIC_DEBUG
	#define osal_pr_debug(fmt, ...) qnx_pr_debug(fmt, ##__VA_ARGS__)
#else
	#define osal_pr_debug printf
#endif
 /**
  * @brief print debug log with default loglevel
  *
  * @param[in] fmt log format`
  */
#define osal_print printf
#endif

#define osal_pr_dbg osal_pr_debug

 /**
  * @brief assert if expression is false
  *
  * @param[in] expression if expression is false, assert it
  */
#define OSAL_ASSERT(expr) \
	do { \
		if (!(expr)) { \
			osal_pr_emerg("Assertion failure in %s() at %s:%d\n", \
				__func__, __FILE__, __LINE__); \
			assert(0); \
		} \
	} while (0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define OSAL_DBG(fmt, ...) osal_pr_err("[OSAL] %s:%d: " fmt "\n", __func__, __LINE__, ##__VA_ARGS__)

#endif
