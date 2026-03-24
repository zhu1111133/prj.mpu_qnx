//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __HB_VPF_LOG_H__
#define __HB_VPF_LOG_H__

#include <string.h>
#include <errno.h>
#include "vpf_osal.h"

#define ALIGN_UP(a, size) (((a) + (size)-1u) & (~((size)-1u)))
/**
 * @enum vpm_log_level
 * vpf log level  @NO{S09E06C01U}
 */
typedef enum vpf_log_level {
    VPF_NONE = 0,
    VPF_ERR,
    VPF_WARN,
    VPF_INFO,
    VPF_DEBUG,
    MAX_VPF_LOG_LEVEL
} vpf_log_level_e;

#ifdef HOBOT_MCU_CAMSYS
#include <camsys_common.h>
#else
void vpf_log_warpper(vpf_log_level_e level, const char *format, ...);

#define __FILENAME__ (&__builtin_strrchr("/" __FILE__, '/')[1])
#define vpm_pr_fmt(fmt) "[%s]:[%s][%d]" fmt, __FILENAME__, __func__, __LINE__
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vpf_err(fmt, ...) vpf_log_warpper(VPF_ERR, vpm_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vpf_warn(fmt, ...) vpf_log_warpper(VPF_WARN, vpm_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vpf_dbg(fmt, ...) vpf_log_warpper(VPF_DEBUG, vpm_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vpf_log(fmt, ...) vpf_log_warpper(VPF_INFO, vpm_pr_fmt(fmt), ##__VA_ARGS__)
#endif

#endif //__HB_VPF_LOG_H__
