//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#ifndef UTILITY_DESERIAL_RLC_COMMON_H_
#define UTILITY_DESERIAL_RLC_COMMON_H_

#include "hb_cam_utility.h"
#include "max_common.h"


/*
 * deserial_get_gmsl_speed() - Prase ser_type and link_speed form emode_name 'S' & 'L', than to determin the gmsl link speed
 * @gmsl_speed: assign the gmsl speed to the gmsl_speed
 */
int32_t rlc_deserial_get_gmsl_speed(deserial_info_t *deserial_if, int8_t *gmsl_speed, int32_t link_num);

#endif        // UTILITY_DESERIAL_MAX_COMMON_H_
