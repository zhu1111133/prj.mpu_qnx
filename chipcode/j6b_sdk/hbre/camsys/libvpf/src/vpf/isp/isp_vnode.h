//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef J6_VIO_ISP_VNODE_H_
#define J6_VIO_ISP_VNODE_H_

#include "vpf_inter_interface.h"
#include "hbn_vpf_interface.h"
#include "isp_cfg.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

typedef struct {
	const char *isp_algo_module; /**< isp algo name. */
	int32_t (*algo_init)(uint32_t hw_id, uint32_t slot_id); /**< init isp algo. */
	int32_t (*algo_deinit)(uint32_t hw_id, uint32_t slot_id); /**< deinit isp algo. */
	int32_t (*algo_start)(uint32_t hw_id, uint32_t slot_id); /**< start isp algo. */
	int32_t (*algo_stop)(uint32_t hw_id, uint32_t slot_id); /**< stop isp algo. */
} isp_algo_module_t;

typedef struct isp_algo_s {
	void *isp_algo_fd;
	isp_algo_module_t *func;
	HB_BOOL algo_start;
} isp_algo_t;

/**
 * @enum _supply_id_t
 * @brief Define the descriptor of supply id.
 * @NO{S08E06C01}
 */
 //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
 //coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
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

extern int32_t isp_vnode_open(vnode_entity_t *vnode);
extern int32_t isp_vnode_close(vnode_entity_t *vnode);
hbn_vnode_handle_t isp_vnode_init(void *isp);
hbn_vnode_handle_t isp_vnode_cfg_init(void *root);
extern int32_t clear_isp_stat_fd(vnode_entity_t *vnode);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */
#endif //J6_VIO_ISP_VNODE_H_
