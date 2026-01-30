/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __ISP_DRV_H__
#define __ISP_DRV_H__ /*PRQA S 0603*/

#include "isp.h"
#include "system_timer.h"
#include "isp_supply_driver.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#define ISP_MODULE_CONTROL_REG1_RSV_MASK (0x5A800083u)
#define ISP_MODULE_CONTROL_REG2_RSV_MASK (0xFFFFFFC0u)

extern int32_t isp_drv_check_ichn_attr(isp_attr_t *isp_attr, const isp_ichn_attr_t *ichn_attr,
				       isp_ochn_attr_t *ochn_attr);
extern int32_t isp_drv_check_set_attr(const isp_attr_t *isp_attr);
extern int32_t isp_drv_check_output_attr(uint32_t hw_id, uint32_t slot_id, const isp_ochn_attr_t *ochn_attr);
extern int32_t isp_drv_set_input_crop(uint32_t hw_id, uint32_t slot_id, const crop_cfg_t *input_crop_cfg);
extern int32_t isp_drv_set_module_control(uint32_t hw_id, uint32_t slot_id, const isp_module_ctrl_u *mod_ctrl);
extern int32_t isp_drv_get_module_control(uint32_t hw_id, uint32_t slot_id, isp_module_ctrl_u *mod_ctrl);
extern int32_t isp_drv_set_tpg_mode(uint32_t hw_id, uint32_t slot_id);
extern int32_t isp_drv_set_raw_pos(uint32_t hw_id, uint32_t slot_id, isp_ctx_t *p_isp_ctx, isp_ochn_attr_t *ochn_attr);
extern int32_t isp_drv_set_stream_output_mode(uint32_t hw_id, uint32_t slot_id,
					      const isp_stream_output_mode_e stream_output_mode);
extern int32_t isp_drv_get_input_port_counter(uint32_t hw_id, uint32_t i, uint32_t *p_counter);
extern int32_t isp_drv_set_fault_enable(uint32_t hw_id);
extern uint8_t isp_drv_check_rsf_error_status(uint32_t hw_id, uint32_t slot_id);
extern uint8_t isp_drv_check_rsf_warning_status(uint32_t hw_id, uint32_t slot_id);
extern uint8_t isp_drv_get_axi_frame_drop_status(uint32_t hw_id, uint32_t slot_id);
extern uint8_t isp_drv_get_sensor_error_extra_field_status(uint32_t hw_id, uint8_t slot_id);
extern int32_t isp_drv_get_scoreboard_crc_mismatch_status(uint32_t hw_id, uint32_t slot_id);
extern int32_t isp_drv_get_local_sensor_raw_buffer_status(uint32_t hw_id, uint32_t slot_id, uint32_t *buf0_status,
							  uint32_t *buf1_status, uint32_t *buf0_idx,
							  uint32_t *buf1_idx);
extern int32_t isp_drv_set_isp_output_check(uint32_t hw_id, uint32_t slot_id, isp_ichn_attr_t *ichn_attr,
					    const isp_ochn_attr_t *ochn_attr);
extern void isp_drv_tpg_trigger(uint32_t hw_id, uint32_t slot_id);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
