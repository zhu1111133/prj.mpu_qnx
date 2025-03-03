/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef J6_VIO_PYM_VNODE_H_
#define J6_VIO_PYM_VNODE_H_

#include "vpf_inter_interface.h"
#include "pym_cfg.h"

int32_t pym_vnode_open(vnode_entity_t *vnode);
int32_t pym_vnode_close(vnode_entity_t *vnode);
hbn_vnode_handle_t pym_vnode_init(void *pym);
hbn_vnode_handle_t pym_vnode_cfg_init(void *root);
int32_t pym_attr_check(void *attr, vpf_attr_type attr_type);
#endif //J6_VIO_PYM_VNODE_H_
