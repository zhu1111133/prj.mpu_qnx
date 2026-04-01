//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
#ifndef HB_POWERCTL_H_
#define HB_POWERCTL_H_
#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#define RESTART		0   /* CMD  RESTART */
#define POWEROFF	1   /* CMD  POWEROFF */


/**
 * @NO{S15E06C01I}
 * @ASIL{B}
 * @brief Interface to control system safe restart
 *
 * @param[in] cmd: reboot cmd
 * @param[in] arg: reboot args
 * @param[out] None
 *
 * @retval -1: invalid args
 * @retval others: reboot cmd ret
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J5/J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t hb_powerctl_reboot(uint32_t cmd, char *arg);


#ifdef __cplusplus
}
#endif

#endif
