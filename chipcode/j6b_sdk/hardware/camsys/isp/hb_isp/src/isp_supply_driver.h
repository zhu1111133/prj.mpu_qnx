/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef ISP_SUPPLY_DRIVER_H
#define ISP_SUPPLY_DRIVER_H

#ifndef HOBOT_MCU_CAMSYS
#include "vio_node_api.h" //Temporary modification for mcu
#endif

#include "isp.h"
typedef enum _supply_id_t {
	supply_id_set_algo,
	supply_id_get_algo,
	supply_id_set_module_control,
	supply_id_get_module_control,
	supply_id_get_ae_statistics,
	supply_id_release_ae_statistics,
	supply_id_get_awb_statistics,
	supply_id_release_awb_statistics,
	supply_id_get_ae5bin_statistics,
	supply_id_release_ae5bin_statistics,
	supply_id_command,
	supply_id_get_cdma_base,
	supply_id_get_context,
	supply_id_free_context,
	supply_id_set_exposure,
	supply_id_get_exposure,
	supply_id_set_wb,
	supply_id_get_wb,
	supply_id_set_attach_status,
	supply_id_get_attach_status,
	supply_id_write_reg,
	supply_id_read_reg,
	supply_id_calibration_param,
	supply_id_lut_reg_wr,
	supply_id_get_ctx_id,
	supply_id_get_calib_ver,
	supply_id_get_pixel_consistency,
	supply_id_release_pixel_consistency,
	number_of_supply_ids
} supply_id_t;

extern int32_t isp_supply_s_ctrl(struct vio_video_ctx *vctx, uint32_t cmd, unsigned long arg);
extern int32_t isp_supply_g_ctrl(struct vio_video_ctx *vctx, uint32_t cmd, unsigned long arg);

extern isp_ctx_t *isp_drv_get_ctx(uint32_t hw_id, uint32_t slot_id);
extern isp_fw_ctx_t *isp_drv_get_fw_ctx(void);
extern isp_hw_ctx_t *isp_drv_get_hw_ctx(uint32_t hw_id);
extern int32_t isp_drv_check_flow_and_pipe(const uint32_t flow_pipe_id);
extern int32_t isp_drv_check_sensor_slot(const uint32_t slot_id);

extern int32_t isp_get_isp_flow_id(uint32_t hw_id, uint32_t slot_id, uint32_t *flow_id);
extern int32_t isp_get_slot_by_ctx(struct vio_video_ctx *vctx, uint32_t *slot_id);
extern int32_t isp_get_ctx_id(uint32_t isp_pipe, uint32_t *ctx_id);
extern int32_t isp_get_hw_id_slot_id(uint32_t flow_id, uint32_t *hw_id, uint32_t *slot_id);

extern int32_t isp_proc_init(uint32_t hw_id);
extern int32_t isp_proc_deinit(uint32_t hw_id);
extern void isp_ipi_lost_fe_state(struct vio_node *vnode);
extern HB_BOOL isp_get_start_status(uint32_t flow_id);
extern void isp_cim_trans_raw_frameid(struct vio_node *vnode);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
extern int32_t isp_switch_crossbar(struct vio_node *vnode, uint32_t switch_slot);
extern void switch_crossbar(uint32_t hw_id, uint32_t switch_slot);
#endif

#endif
