//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef J6_VIO_PYM_VNODE_H_
#define J6_VIO_PYM_VNODE_H_

#include "vpf_inter_interface.h"
#include "pym_cfg.h"
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t pym_vnode_open(vnode_entity_t *vnode);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t pym_vnode_close(vnode_entity_t *vnode);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
hbn_vnode_handle_t pym_vnode_init(void *pym);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
hbn_vnode_handle_t pym_vnode_cfg_init(void *root);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t pym_attr_check(void *attr, vpf_attr_type attr_type);
#endif //J6_VIO_PYM_VNODE_H_
