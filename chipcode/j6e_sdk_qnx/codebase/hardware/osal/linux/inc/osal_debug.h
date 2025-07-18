/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_DEBUG_H__
#define __OSAL_DEBUG_H__
/**
 * @NO{S21E13C15U}
 * @ASIL{B}
 *
 * @brief print critical log
 *
 * @param[in] fmt log format
 */
#define osal_pr_crit pr_crit

/**
 * @NO{S21E13C15U}
 * @ASIL{B}
 *
 * @brief print alert log
 *
 * @param[in] fmt log format
 */
#define osal_pr_alert pr_alert


/**
 * @NO{S21E13C15U}
 * @ASIL{B}
 *
 * @brief print emergency log
 *
 * @param[in] fmt log format
 */
#define osal_pr_emerg pr_emerg

/**
 * @NO{S21E13C15U}
 * @ASIL{B}
 *
 * @brief print error log
 *
 * @param[in] fmt log format
 */
#define osal_pr_err pr_err

/**
  * @NO{S21E13C15U}
  * @ASIL{B}
  *
  * @brief print warning log
  *
  * @param[in] fmt log format
  */
#define osal_pr_warn pr_warn

/**
  * @NO{S21E13C15U}
  * @ASIL{B}
  *
  * @brief print info log
  *
  * @param[in] fmt log format
  */
#define osal_pr_info pr_info

/**
  * @NO{S21E13C15U}
  * @ASIL{B}
  *
  * @brief print debug log, support dynamic control
  *
  * @param[in] fmt log format
  */
#define osal_pr_debug pr_debug
#define osal_pr_dbg pr_debug

/**
  * @NO{S21E13C15U}
  * @ASIL{B}
  *
  * @brief print debug log with default loglevel
  *
  * @param[in] fmt log format
  */
#define osal_print printk

/**
  * @NO{S21E13C15U}
  * @ASIL{B}
  *
  * @brief assert if expression is false
  *
  * @param[in] expression if expression is false, assert it
  */
#define OSAL_ASSERT(assert)                                              \
	do {                                                             \
		if (unlikely(!(assert))) {                               \
			pr_emerg("Assertion failure in %s() at %s:%d\n", \
				 __func__, __FILE__, __LINE__);          \
			BUG();                                           \
		}                                                        \
	} while (0)

#endif