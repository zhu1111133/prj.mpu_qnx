/**
 * @file module_ctrl.h
 *
 * @NO{S08E01C03}
 * @ASIL{B}
 */

#ifndef __MODULE_CTRL_H__
#define __MODULE_CTRL_H__



#include "acamera_isp_ctx.h"

#define AWB_LIGHT_DARK_OFFSET 0x03u

/**
 * @struct algo_ae_param_t
 * @brief Define the descriptor of ae algo parameter.
 * @NO{S08E01C03}
 */
typedef struct algo_ae_param_s {
	uint32_t exposure_log2; /**< ae exposure_log2. */
	uint32_t m1; /**< pixels mean. */
} algo_ae_param_t;

/**
 * @struct algo_awb_param_t
 * @brief Define the descriptor of awb algo parameter.
 * @NO{S08E01C03}
 */
typedef struct algo_awb_param_s {
	uint32_t rg_coef; /**< awb rgain parameter. */
	uint32_t bg_coef; /**< awb bgain parameter. */
	uint32_t temperature; /**< awb temperature. */
} algo_awb_param_t;

/**
 * @struct algo_iridix_param_t
 * @brief Define the descriptor of iridix algo parameter.
 * @NO{S08E01C03}
 */
typedef struct algo_iridix_param_s {
	uint32_t strength; /**< iridix inroi strength parameter. */
	uint32_t dark_enh; /**< iridix dark enhance parameter. */
	uint32_t iridix_dg; /**< iridix digital gain parameter. */
	uint32_t contrast; /**< iridix contrast parameter. */
} algo_iridix_param_t;

/**
 * @struct algo_gamma_param_t
 * @brief Define the descriptor of gamma algo parameter.
 * @NO{S08E01C03}
 */
typedef struct algo_gamma_param_s {
	uint32_t gain; /**< gamma gain parameter. */
	uint32_t offset; /**< gamma offset parameter. */
} algo_gamma_param_t;

/**
 * @struct algo_register_param_t
 * @brief Define the descriptor of isp algo parameter.
 * @NO{S08E01C03}
 */
typedef struct algo_register_param_s {
	uint32_t time_stamp; /**< last set algo parameter time stamp. */
	algo_ae_param_t ae_p; /**< isp ae algo parameter. */
	algo_awb_param_t awb_p; /**< isp awb algo parameter. */
	algo_iridix_param_t iridix_p; /**< isp iridix algo parameter. */
	algo_gamma_param_t gamma_p; /**< isp gamma algo parameter. */
} algo_register_param_t;

/**
 * @struct isp_combine_ctrl_t
 * @brief Define the descriptor of isp combine paramter.
 * @NO{S08E01C03}
 */
typedef struct isp_combine_ctrl_s {
	uint32_t ae_blend_enable;
	uint32_t ae_share_enable;
	uint32_t awb_blend_enable;
	uint32_t awb_share_enable;
	uint32_t iridix_blend_enable;
	uint32_t iridix_share_enable;
	uint32_t gamma_blend_enable;
	uint32_t gamma_share_enable;
	uint32_t sensor_ctrl_ae_share_enable;
	uint32_t sensor_ctrl_awb_share_enable;
} isp_combine_ctrl_t;

/**
 * @enum reg_flag_t
 * Describe reg_flag_t
 * @NO{S08E01C03}
 */
typedef enum reg_flag_e {
	ISP_FLAG = 0x00, /**< isp register. */
	CIM_CPD_FLAG = 0x10, /**< cpd register. */
	CIM_DEC_FLAG = 0x11, /**< dec register. */
	CIM_DPC_FLAG = 0x12, /**< dpc register. */
	CIM_RGBIR_FLAG = 0x13, /**< rgbir register. */
	YNR_FLAG = 0x20, /**< ynr register. */
} reg_flag_t;

/**
 * @struct tuning_param_change_t
 * @brief Define the descriptor of isp tuning change param.
 * @NO{S08E01C03}
 */
typedef struct tuning_param_change_s {
	uint32_t ev1; /**< isp tuning param change ev threshold. */
	uint32_t ev_l_hold; /**< low hold ev threshold. */
	uint32_t ev_h_hold; /**< high hold ev threshold. */
	uint32_t frame_count; /**< tuning change frame count. */
} tuning_param_change_t;

int32_t isp_algo_param_record_clear(uint32_t hw_id, uint32_t slot_id);
int32_t isp_algo_ae_param_record_update(uint32_t hw_id, uint32_t slot_id, algo_ae_param_t *ae_p);
int32_t isp_algo_awb_param_record_update(uint32_t hw_id, uint32_t slot_id, algo_awb_param_t *awb_p);
int32_t isp_algo_iridix_param_record_update(uint32_t hw_id, uint32_t slot_id, algo_iridix_param_t *iridix_p);
int32_t isp_algo_gamma_param_record_update(uint32_t hw_id, uint32_t slot_id, algo_gamma_param_t *gamma_p);
int32_t isp_algo_param_acquire(uint32_t hw_id, uint32_t slot_id, algo_register_param_t *ptr);

int32_t isp_general_dynamic_gamma_update(cmos_fsm_ptr_t p_fsm);
int32_t isp_general_dynamic_gtm_lut_update(cmos_fsm_ptr_t p_fsm);
int32_t isp_general_dynamic_iridix_lut_update(cmos_fsm_ptr_t p_fsm);
int32_t isp_lsc_temper_threshold_update(mesh_shading_fsm_ptr_t p_fsm);
int32_t isp_ccm_temper_threshold_update(AWB_fsm_t *p_fsm);
int32_t isp_ccm_light_source_update(AWB_fsm_t *p_fsm, uint32_t dark_flag);
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
int32_t isp_tuning_param_change(cmos_fsm_ptr_t p_fsm);
int32_t isp_ir_remove_ratio_ctrl(AWB_fsm_t *p_fsm);
#endif

typedef struct isp_bypass_param_s {
	uint32_t bypass_ge;
	uint32_t bypass_dp;
	uint32_t bypass_dpc;
	uint32_t bypass_digital_gain;
	uint32_t bypass_fs_channel_switch;
	uint32_t bypass_sinter;
	uint32_t bypass_white_balance;
	uint32_t bypass_radial_shading;
	uint32_t bypass_mesh_shading;
	uint32_t bypass_iridix;
	uint32_t bypass_demosaic;
	uint32_t bypass_digital_gain_iridix;
	uint32_t bypass_position_digital_gain;
	uint32_t bypass_cnr;
	uint32_t bypass_sensor_offset_wdr;
	uint32_t bypass_wdr_gain;
	uint32_t bypass_ca_correction;
	uint32_t bypass_pf;
	uint32_t bypass_ccm;
} isp_bypass_param_t;

void isp_module_bypass_ctrl(cmos_fsm_ptr_t p_fsm);
int32_t isp_combine_sensor_ae_ctrl(uint32_t hw_id, uint32_t slot_id, uint32_t flow_id,
		struct sensor_priv_old *update, uint32_t effect);
int32_t isp_combine_sensor_awb_ctrl(uint32_t hw_id, uint32_t slot_id, uint32_t flow_id, uint32_t gain[5]);
void isp_module_iridix_param_calib(iridix_fsm_t *p_fsm);

int32_t isp_algo_sensor_ae_param_record_update(uint32_t hw_id, uint32_t slot_id, struct sensor_priv_old *updata);
int32_t isp_algo_sensor_awb_param_record_update(uint32_t hw_id, uint32_t slot_id, uint32_t *wbgain_buf);
int32_t isp_algo_sensor_sensor_param_init(uint32_t hw_id, uint32_t slot_id, struct sensor_priv_old *new_data);
extern void isp_reg_show(uint32_t hw_id, uint32_t slot_id, uint32_t reg_addr);

extern int32_t isp_calib_flag_init(uint32_t hw_id, uint32_t slot_id);
extern void isp_calib_flag_set(uint32_t hw_id, uint32_t slot_id, uint32_t id);
extern int32_t isp_calib_flag_check_clear(uint32_t hw_id, uint32_t slot_id, uint32_t id);
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
void isp_calib_reload_all(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr);
#endif

#endif /* __CALIB_CHARDEV_H__ */
