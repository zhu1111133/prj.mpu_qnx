//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __HBN_VPF_INTERFACE_QNX_LEGACY_H__
#define __HBN_VPF_INTERFACE_QNX_LEGACY_H__

#ifdef __cplusplus
extern "C" {
#endif

hobot_status hbn_vnode_set_attr_i(hbn_vnode_handle_t vnode_fd, void *attr, size_t size);
hobot_status hbn_vnode_get_attr_i(hbn_vnode_handle_t vnode_fd, void *attr, size_t size);
hobot_status hbn_vnode_set_attr_ex_i(hbn_vnode_handle_t vnode_fd, void *attr, size_t size);
hobot_status hbn_vnode_get_attr_ex_i(hbn_vnode_handle_t vnode_fd, void *attr, size_t size);
hobot_status hbn_vnode_set_ochn_attr_i(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, void *attr, size_t size);
hobot_status hbn_vnode_set_ochn_attr_ex_i(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, void *attr, size_t size);
hobot_status hbn_vnode_get_ochn_attr_i(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, void *attr, size_t size);
hobot_status hbn_vnode_set_ichn_attr_i(hbn_vnode_handle_t vnode_fd, uint32_t ichn_id, void *attr, size_t size);
hobot_status hbn_vnode_set_ichn_attr_ex_i(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, void *attr, size_t size);
hobot_status hbn_vnode_get_ichn_attr_i(hbn_vnode_handle_t vnode_fd, uint32_t ichn_id, void *attr, size_t size);

#ifdef __cplusplus
}
#endif

#endif
