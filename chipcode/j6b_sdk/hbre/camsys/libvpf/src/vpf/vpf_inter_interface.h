//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __HB_VPF_INTER_INTERFACE_H__
#define __HB_VPF_INTER_INTERFACE_H__

#ifdef __cplusplus
extern "C" {
#endif
#include "vpf_inter_data_info.h"
#include "interface/chip_module_interface.h"

//internal interface
vnode_entity_t *magic_fd_trans_vnode(int64_t val);
vflow_entity_t *magic_fd_trans_vflow(uint32_t val);
hobot_status vnode_set_mode(hbn_vnode_handle_t vnode_fd, uint32_t mode);
hobot_status hbn_vflow_create_pipeline(hbn_vflow_handle_t *vflow_fd, uint32_t id);
hobot_status hbn_vnode_set_inter_attr_s(hbn_vnode_handle_t vnode_fd, void *attr, size_t size);
#define hbn_vnode_set_inter_attr(vnode_fd, pattr) hbn_vnode_set_inter_attr_s((vnode_fd), (pattr), sizeof(*(pattr)))
hobot_status hbn_vnode_flushframe(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id);
hobot_status hbn_check_version(int32_t fd, hbn_version_t *version);
hobot_status hbn_vflow_get_id(hbn_vflow_handle_t vflow_fd);
int32_t vflow_register_vflow_fd(hbn_vflow_handle_t vflow_fd, uint8_t config_id);
void vflow_unregister_vflow_fd(hbn_vflow_handle_t vflow_fd, uint8_t config_id);
hobot_status hbn_vnode_set_event_filter(hbn_vnode_handle_t vnode_fd, vnode_event_fliter_t *evt_filter);
hobot_status hbn_vnode_set_event_callback(hbn_vnode_handle_t vnode_fd,
    void (*event_callback)(void *event_info));
uint32_t hbn_get_ip_version(hb_vnode_type vnode_type, uint32_t hw_id);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
void hbn_get_buf_info(vnode_buffer_mgr_t *buf_mgr, hbn_buf_info_t *buf_info);
#ifdef __cplusplus
}
#endif
#endif
