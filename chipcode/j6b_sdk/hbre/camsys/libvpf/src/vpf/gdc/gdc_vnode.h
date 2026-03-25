//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/** 
 * @file: gdc_vnode.h
 * @
 * @NO{S090E03C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved. 
 */
#ifndef J6_VIO_GDC_VNODE_H_
#define J6_VIO_GDC_VNODE_H_

#include "vpf_inter_interface.h"
#include "hbn_vpf_interface.h"
#include "gdc_cfg.h"

int32_t gdc_vnode_open(vnode_entity_t *vnode);
int32_t gdc_vnode_close(vnode_entity_t *vnode);
hbn_vnode_handle_t gdc_vnode_init(void *gdc);
hbn_vnode_handle_t gdc_vnode_cfg_init(void *root);
int32_t gdc_attr_check(void *attr, vpf_attr_type attr_type);
#endif //J6_VIO_GDC_VNODE_H_
