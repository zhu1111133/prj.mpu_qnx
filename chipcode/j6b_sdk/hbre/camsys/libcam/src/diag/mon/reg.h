//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file reg.h
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#ifndef DIAG_MON_REG_H_
#define DIAG_MON_REG_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "diag/mon/mon.h"

void diag_reg_create(cam_diag_mon_s *reg, int32_t bus_num);
void diag_reg_destroy(cam_diag_mon_s *reg, int32_t bus_num);
int32_t diag_reg_init(cam_diag_mon_s *reg, int32_t bus_num);
void diag_reg_deinit(cam_diag_mon_s *reg, int32_t bus_num);

#ifdef __cplusplus
}
#endif

#endif	// DIAG_MON_REG_H_
