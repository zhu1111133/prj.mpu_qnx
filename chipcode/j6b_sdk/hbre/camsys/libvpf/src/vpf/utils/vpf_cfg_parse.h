//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary

/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __HB_VPF_CFG_H__
#define __HB_VPF_CFG_H__

#include <stdint.h>
#include "cJSON.h"
#include "hbn_vpf_interface.h"
#include "vpf_inter_data_info.h"
#include "vpf_osal.h"

#define JSON_DIR_SIZE (256u)
typedef struct vnode_json_s {
	cJSON *vnode_root[HBN_MAX_VNODE_CONFIG];
} vnode_json_t;

typedef struct vflow_json_s {
	cJSON *root;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	cJSON *bind;
	vnode_json_t vnode_json[MAX_MODULE_NUM];
} vflow_json_t;

typedef struct vflow_pipeline_json_s {
	cJSON *root;
	cJSON *pipeline[HBN_VFLOW_PIPELINE_MAX];
	vflow_json_t vflow_json[HBN_VFLOW_PIPELINE_MAX];
} vflow_pipeline_json_t;

typedef struct vpf_bind_ctrl_s {
	hbn_vnode_handle_t src_vnode_fd; /**< source vnode */
	uint32_t src_out_chn; /**< source output channel */
	hbn_vnode_handle_t dst_vnode_fd; /**< destination vnode */
	uint32_t dst_input_chn; /**< destination input channel */
} vpf_bind_ctrl_t;

char *vpf_combine_json_name(char *dst_name, char *src_name);
int32_t vpf_get_json_value(const cJSON *node, const char *json_string);
int32_t vpf_get_json_value_default(const cJSON *node, const char *json_string, int32_t default_val);
int32_t vflow_json_parse_bind_cfg(hbn_vflow_handle_t vflow_fd, const cJSON *bind);
int32_t vflow_pipeline_json_parse(const char *cfg_file, vflow_pipeline_json_t *vflow_pipeline_json);
int32_t vflow_create_json_cfg(const char *cfg_file, hbn_vflow_handle_t *vflow_fd);
int32_t vnode_parse_and_create(hbn_vflow_handle_t vflow_fd, const vnode_json_t *vnode_json, hb_vnode_type type,
				hbn_vnode_handle_t *vnode_fd);
#endif //__HB_VPF_CFG_H__
