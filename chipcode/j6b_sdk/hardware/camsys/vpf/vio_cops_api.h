/**
 * @file: vio_cops_api.h
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef VIO_COPS_API_H
#define VIO_COPS_API_H

#include "../ynr/hobot_ynr_api.h"
#include "../sensor/inc/hobot_sensor_iq_api.h"
#include "../sensor/inc/common_camera.h"
#include "../j6_cim/cim_isp_param.h"

#include "vio_framemgr.h"

/**
 * @struct vio_callback_ops
 * @brief Describes vio callback ops;
 * @NO{S09E05C01}
 */
struct vio_callback_ops {
	u32 magic;
	char name[32];
	void *cops;
	void *empty_ops;
};

/**
 * @enum cops_type
 * Describe callback ops number
 * @NO{S09E05C01}
 */
enum cops_type {
	COPS_0,
	COPS_1,
	COPS_2,
	COPS_3,
	COPS_4,
	COPS_5,
	COPS_6,
	COPS_7,
	COPS_8,
	COPS_9,
	COPS_10,
	COPS_NUM,
};

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define DECLARE_VIO_CALLBACK_OPS(_name, _magic, _cops)  \
    static struct vio_callback_ops cb_##_name = {            \
		.name = #_name,									\
		.magic = (_magic),								\
		.cops = (_cops),									\
    };                                                  \

s32 vio_register_callback_ops(struct vio_callback_ops *vpf_cops, u32 module_id, enum cops_type ctype);
void vio_unregister_callback_ops(u32 module_id, enum cops_type ctype);
void *vio_get_callback_ops(void *empty_ops, u32 module_id, enum cops_type ctype);

struct vio_node;
struct vio_core;
struct vpf_device;

/**
 * @struct camsys_interface_ops
 * @brief Describes camsys callback ops;
 * @NO{S09E05C01}
 */
struct camsys_interface_ops {
	s32 (*ip_reset_func)(u32 module_id, u32 rst_flag);
	s32 (*cam_clk_enable)(const char *name);
	s32 (*cam_clk_disable)(const char *name);
	u64 (*cam_clk_get_rate)(const char *name);
	s32 (*cam_clk_set_rate)(const char *name, u64 frequence);
	u32 (*cam_get_hw_id)(u32 alias_id);
	u32 (*cam_get_alias_id)(u32 hw_id);
};

/**
 * @struct cim_interface_ops
 * @brief Describes cim callback ops;
 * @NO{S09E05C01}
 */
struct cim_interface_ops {
	void (*get_frame_id)(struct vio_node *vnode, struct frame_id_desc *frameid);
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	void (*cim_isp_write_reg)(uint32_t flow_id, uint32_t offset, uint32_t *value);
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	s32 (*cim_isp_read_reg)(uint32_t flow_id, uint32_t offset, uint32_t *value);
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	s32 (*cim_isp_update_calib_param)(uint32_t flow_id, uint32_t module_type, void *param);
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	u64 (*cim_get_lpwm_timestamps)(uint32_t lpwm_chn);
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	s32 (*cim_mipi_drop_notify)(uint32_t rx_index, uint32_t vc_mask);
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	s32 (*cim_mipi_reset_notify)(uint32_t rx_index, uint32_t ipi_index);
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	s32 (*cim_check_module_support)(uint32_t flow_id, uint32_t module_type);
	s32 (*cim_sensor_pre_stop)(uint32_t flow_id);
	s32 (*cim_sensor_pre_start)(uint32_t flow_id);
};

/**
 * @struct isp_interface_ops
 * @brief Describes isp callback ops;
 * @NO{S09E05C01}
 */
struct isp_interface_ops {
	void (*ipi_lost_fe_state)(struct vio_node *vnode);
	void (*cim_trans_raw_frameid)(struct vio_node *vnode);
	s32 (*isp_trans_frameid)(uint32_t flow_id, struct frame_id_desc *frameid);
	int32_t (*get_isp_hw_fault_status)(struct vio_node *vnode);
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	int32_t (*isp_switch_crossbar)(struct vio_node *vnode, uint32_t switch_slot);
};

/**
 * @struct ynr_interface_ops
 * @brief Describes ynr callback ops;
 * @NO{S09E05C01}
 */
struct ynr_interface_ops {
	int32_t (*hobot_ynr_set_device_noise_reduction_parameter)(uint32_t flow_id, uint32_t slave_mode,
															  struct hobot_ynr_channel_config_data *data, uint32_t m_choose);
	int32_t (*hobot_ynr_set_reference_frame_deviation_range)(uint32_t flow_id, uint32_t slave_mode, uint32_t value);
	uint32_t (*hobot_ynr_tool_read32_register)(uint32_t flow_id, uint32_t slave_mode, uint32_t offset);
	void (*hobot_ynr_tool_write32_register)(uint32_t flow_id, uint32_t slave_mode, uint32_t offset, uint32_t value);
	int32_t (*hobot_ynr_pre_bypass_init)(uint32_t slot_id, uint32_t mode, uint32_t width, uint32_t height);
	int32_t (*hobot_ynr_pre_bypass_deinit)(uint32_t slot_id);
	int32_t (*hobot_ynr_bypass_shadow_updata)(uint32_t slot_id);
	uint32_t (*hobot_ynr_get_status)(uint32_t flow_id, uint32_t slave_mode);
};

/**
 * @struct dbg_interface_ops
 * @brief Describes debug callback ops;
 * @NO{S09E05C01}
 */

struct dbg_interface_ops {
	int32_t (*vtrace_send)(uint32_t module_type, uint32_t param_type, uint32_t *param,
		uint32_t flow_id, uint32_t frame_id, uint32_t ctx_id, uint32_t chnid);
};
#endif
