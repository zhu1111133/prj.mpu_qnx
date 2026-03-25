//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef VPS_GDC_EX_H_
#define VPS_GDC_EX_H_

#include "gdc_cfg.h"
#define MAGIC_NUMBER 0x12345678

int32_t gdc_userbuff_to_src_image(hbn_vnode_image_t *dst_img, void *src_viry, void *src_viruv);
int32_t gdc_userbuff_to_dst_image(hbn_vnode_image_t *dst_img, void *ds_viry, void *ds_viruv);

#endif //VPS_GDC_EX_H_
