//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef __MCU_CAMERA_LIST_H__
#define __MCU_CAMERA_LIST_H__

#include "camera_mod_sensor.h"
#include "camera_mod_deserial.h"
#include "camera_mod_poc.h"

int32_t camera_sensor_get_ops(char *name, void **ops);

int32_t camera_poc_get_ops(char *name, void **ops);

int32_t camera_deserial_get_ops(char *name, void **ops);

#endif // __MCU_CAMERA_LIST_H__
