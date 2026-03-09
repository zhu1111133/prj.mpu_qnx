//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: chip_module_interface.h
 * @
 * @NO{S09E05C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#ifndef _VIO_CHIP_MODULE_H_
#define _VIO_CHIP_MODULE_H_

#include "hbn_vpf_interface.h"
#include "vpf_inter_data_info.h"

uint32_t vpf_get_support_list(hb_vnode_type **list);
uint32_t vpf_get_module_list(vnode_module_t **module_list);
int32_t vnode_type_cov_module_id(hb_vnode_type vnode_type);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
vnode_module_t *vnode_find_module(hb_vnode_type vnode_type);
hobot_status codec_vnode_get_channel_idx_jx(hbn_vnode_handle_t vnode_fd,
    int32_t encoder, int32_t *channel_idx);

int32_t vpf_init_ip_version(int32_t flow_fd);
uint32_t vpf_get_ip_version(hb_vnode_type vnode_type, uint32_t hw_id);
#endif