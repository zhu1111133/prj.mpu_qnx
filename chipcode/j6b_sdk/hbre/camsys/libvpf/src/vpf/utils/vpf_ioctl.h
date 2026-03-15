//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __HB_VPF_UTILS_H__
#define __HB_VPF_UTILS_H__

#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include "hbn_vpf_interface.h"
#include "vpf_inter_data_info.h"
#include "vpf_osal.h"

#define ALIGN_UP(a, size) (((a) + (size)-1u) & (~((size)-1u)))

int32_t vpf_node_open(const char *filename);
void vpf_node_close(int32_t fd);
int32_t vpf_ioc_bind_ctx(int32_t fd, int32_t *value);
int32_t vpf_ioc_set_attr(int32_t fd, void *attr, size_t size);
int32_t vpf_ioc_get_attr(int32_t fd, void *attr, size_t size);
int32_t vpf_ioc_set_attr_ex(int32_t fd, void *attr, size_t size);
int32_t vpf_ioc_get_attr_ex(int32_t fd, void *attr, size_t size);
int32_t vpf_ioc_reqbufs(int32_t fd, void *alloc_attr, size_t size);
int32_t vpf_ioc_querybuf(int32_t fd, void *buf_info, size_t size);
int32_t vpf_ioc_set_och_attr(int32_t fd, void *attr, size_t size);
int32_t vpf_ioc_set_och_attr_ex(int32_t fd, void *attr, size_t size);
int32_t vpf_ioc_get_ochn_attr(int32_t fd, void *attr, size_t size);
int32_t vpf_ioc_set_ich_attr(int32_t fd, void *attr, size_t size);
int32_t vpf_ioc_set_ich_attr_ex(int32_t fd, void *attr, size_t size);
int32_t vpf_ioc_get_ich_attr(int32_t fd, void *attr, size_t size);
int32_t vpf_ioc_set_ctrl(int32_t fd, void *ext_ctrl, size_t size);
int32_t vpf_ioc_get_ctrl(int32_t fd, void *ext_ctrl, size_t size);
int32_t vpf_ioc_set_inter_attr(int32_t fd, void *attr, size_t size);
int32_t vpf_ioc_get_version(int32_t fd, hbn_version_t *version);

int32_t vpf_ioc_start(int32_t fd);
int32_t vpf_ioc_stop(int32_t fd);
int32_t vpf_ioc_dqbuf(int32_t fd, frame_desc_t *framedesc);
int32_t vpf_ioc_qbuf(int32_t fd, frame_desc_t *framedesc);
int32_t vpf_ioc_flush_frame(int32_t fd);
int32_t vpf_ioc_bind_flow(int32_t fd, uint32_t *flow_id);
int32_t vpf_ioc_add_node(int32_t fd, uint32_t flow_id);
int32_t vpf_ioc_del_node(int32_t fd, uint32_t flow_id);
int32_t vpf_ioc_bind_node(int32_t fd, uint32_t bind_flag);
int32_t vpf_ioc_unbind_node(int32_t fd, uint32_t bind_flag);
int32_t vpf_ioc_event_callback(int32_t fd, void *data, size_t size);
int32_t vpf_ioc_set_event_filter(int32_t fd, uint32_t event_filter);

int32_t vio_dev_node_dqbuf_poll(int32_t fd, frame_desc_t *frame_desc, int32_t time_out);
int32_t vpf_ioc_check_hw_status(int32_t fd);
int32_t vpf_ioc_get_sys_info(int32_t fd, void *param, size_t size);
#ifdef __QNX__
int32_t vpf_node_get_shm_buffer(int32_t dev_fd, vpf_shm_buf_t *share_buf, uint32_t size);
int32_t vpf_node_put_shm_buffer(vpf_shm_buf_t *share_buf);
#endif
#endif
