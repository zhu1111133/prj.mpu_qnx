//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __HB_VPF_BUF_MGR_H__
#define __HB_VPF_BUF_MGR_H__

#include "vpf_inter_data_info.h"
#include "vpf_osal.h"
vnode_buffer_mgr_t *vnode_buf_mgr_create(uint32_t buffer_num, int8_t image_group);
void vnode_buf_mgr_destroy(vnode_buffer_mgr_t *this);
int32_t buffer_mgr_image_group_map(hbn_vnode_image_group_t *this, struct vbuf_group_info *buffer);
int32_t buffer_mgr_image_map(hbn_vnode_image_t *this, struct vbuf_group_info *buffer);
#endif //__HB_VPF_BUF_MGR_H__