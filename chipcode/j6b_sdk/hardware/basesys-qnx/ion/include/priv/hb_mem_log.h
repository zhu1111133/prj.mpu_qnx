/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HB_MEM_LOG_H
#define HB_MEM_LOG_H

#define pr_info			osal_pr_info
#define pr_err			osal_pr_err
#define pr_warn			osal_pr_warn
#define pr_debug		osal_pr_debug
#define pr_warn_once	osal_pr_warn

void mem_osal_log(int32_t level, const char *format, ...);

#define MEMLOG mem_osal_log

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
enum {NONE = 0, INFO, WARN, ERR, TRACE, MAX_LOG_LEVEL};

#endif
