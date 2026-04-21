//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * SPDX-License-Identifier: LicenseRef-HorizonRobotics-Proprietary
 */
#ifndef __STL_SERVICE_QNX_H_
#define __STL_SERVICE_QNX_H_

#include "osal.h"
#include "diag_lib_internal.h"
#include "diag_lib_osal.h"
#include "stl_service.h"

void stl_service_set_period_permit(struct diaglib_period_permit *set_period_permit);

#endif
