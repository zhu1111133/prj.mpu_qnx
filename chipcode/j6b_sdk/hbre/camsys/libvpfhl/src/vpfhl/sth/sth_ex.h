//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef VPS_STH_EX_H_
#define VPS_STH_EX_H_

#include "hb_vpfhl_interface.h"

#define STH_PIXEL_CLK 600000000

int32_t sth_buffer_process(hbn_vnode_handle_t handle, void *inputBufferY[HB_STH_MAX_SRC_CH],
					void *inputBufferUv[HB_STH_MAX_SRC_CH], sthAttr *sth_Attr,
					void *outputBufferY, void *outputBufferUv);

#endif //VPS_STH_EX_H_
