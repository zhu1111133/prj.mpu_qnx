//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __HBN_VPF_INTERFACE_LEGACY_H__
#define __HBN_VPF_INTERFACE_LEGACY_H__

#ifdef __cplusplus
extern "C" {
#endif

#undef hbn_vnode_set_attr
#undef hbn_vnode_get_attr
#undef hbn_vnode_set_attr_ex
#undef hbn_vnode_get_attr_ex
#undef hbn_vnode_set_ochn_attr
#undef hbn_vnode_set_ochn_attr_ex
#undef hbn_vnode_get_ochn_attr
#undef hbn_vnode_set_ichn_attr
#undef hbn_vnode_set_ichn_attr_ex
#undef hbn_vnode_get_ichn_attr

hobot_status hbn_vnode_set_attr(hbn_vnode_handle_t vnode_fd, void *attr );
hobot_status hbn_vnode_get_attr(hbn_vnode_handle_t vnode_fd, void *attr);
hobot_status hbn_vnode_set_attr_ex(hbn_vnode_handle_t vnode_fd, void *attr);
hobot_status hbn_vnode_get_attr_ex(hbn_vnode_handle_t vnode_fd, void *attr);
hobot_status hbn_vnode_set_ochn_attr(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, void *attr);
hobot_status hbn_vnode_set_ochn_attr_ex(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, void *attr);
hobot_status hbn_vnode_get_ochn_attr(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, void *attr);
hobot_status hbn_vnode_set_ichn_attr(hbn_vnode_handle_t vnode_fd, uint32_t ichn_id, void *attr);
hobot_status hbn_vnode_set_ichn_attr_ex(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, void *attr);
hobot_status hbn_vnode_get_ichn_attr(hbn_vnode_handle_t vnode_fd, uint32_t ichn_id, void *attr);

#ifdef __cplusplus
}
#endif

#endif
