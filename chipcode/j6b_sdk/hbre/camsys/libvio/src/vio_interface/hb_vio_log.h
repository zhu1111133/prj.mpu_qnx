//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 * COPYRIGHT NOTICE
 * Copyright 2020 Horizon Robotics, Inc.
 * All rights reserved.
 ***************************************************************************/

#ifndef HB_VIO_LOG_H__
#define HB_VIO_LOG_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <sys/time.h>
#include <hb_utils.h>

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vcs_err(fmt, ...) hb_utils_log_warpper(VPM_ERR, vpm_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vcs_warn(fmt, ...) hb_utils_log_warpper(VPM_WARN, vpm_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vcs_dbg(fmt, ...) hb_utils_log_warpper(VPM_DEBUG, vpm_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vcs_log(fmt, ...) hb_utils_log_warpper(VPM_INFO, vpm_pr_fmt(fmt), ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif // HB_VIO_LOG_H__
