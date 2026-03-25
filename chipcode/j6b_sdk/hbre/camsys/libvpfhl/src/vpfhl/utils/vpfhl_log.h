//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __HB_VPFHL_LOG_H__
#define __HB_VPFHL_LOG_H__

#include <string.h>
#include <errno.h>

#define ALIGN_UP(a, size) (((a) + (size)-1u) & (~((size)-1u)))
/**
 * @enum vpm_log_level
 * vpfhl log level  @NO{S09E06C01U}
 */
typedef enum vpfhl_log_level {
    VPFHL_NONE = 0,
    VPFHL_ERR,
    VPFHL_WARN,
    VPFHL_INFO,
    VPFHL_DEBUG,
    MAX_VPFHL_LOG_LEVEL
} vpfhl_log_level_e;

#ifdef HOBOT_MCU_CAMSYS
#include <camsys_common.h>
#else
void vpfhl_log_warpper(vpfhl_log_level_e level, const char *format, ...);

#define __FILENAME__ (&__builtin_strrchr("/" __FILE__, '/')[1])
#define vpm_pr_fmt(fmt) "[%s]:[%s][%d]" fmt, __FILENAME__, __func__, __LINE__
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vpfhl_err(fmt, ...)  vpfhl_log_warpper(VPFHL_ERR, vpm_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vpfhl_warn(fmt, ...) vpfhl_log_warpper(VPFHL_WARN, vpm_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vpfhl_dbg(fmt, ...)  vpfhl_log_warpper(VPFHL_DEBUG, vpm_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vpfhl_log(fmt, ...)  vpfhl_log_warpper(VPFHL_INFO, vpm_pr_fmt(fmt), ##__VA_ARGS__)
#endif

#endif //__HB_VPFHL_LOG_H__
