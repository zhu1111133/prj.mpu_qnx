//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: sth_vnode.h
 * @
 * @NO{S09E04C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#ifndef J6_VIO_STH_VNODE_H_
#define J6_VIO_STH_VNODE_H_

#include "vpf_inter_interface.h"
#include "hbn_vpf_interface.h"
#include "sth_cfg.h"

int32_t sth_vnode_open(vnode_entity_t *vnode);
int32_t sth_vnode_close(vnode_entity_t *vnode);
hbn_vnode_handle_t sth_vnode_init(void *sth);
hbn_vnode_handle_t sth_vnode_cfg_init(void *root);
#endif