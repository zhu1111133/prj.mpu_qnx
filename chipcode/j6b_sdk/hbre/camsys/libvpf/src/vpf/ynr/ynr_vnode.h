//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: ynr_vnode.h
 * @
 * @NO{S090E01C01I}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#ifndef J5_VIO_YNR_VNODE_H_
#define J5_VIO_YNR_VNODE_H_

#include "vpf_inter_interface.h"
#include "hbn_vpf_interface.h"
#include "ynr_cfg.h"

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t ynr_vnode_open(vnode_entity_t *vnode);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t ynr_vnode_close(vnode_entity_t *vnode);
hbn_vnode_handle_t ynr_vnode_init(void *ynr);
hbn_vnode_handle_t ynr_vnode_cfg_init(void *root);
#endif