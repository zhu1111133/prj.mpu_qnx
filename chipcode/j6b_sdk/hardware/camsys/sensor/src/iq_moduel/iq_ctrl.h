/**
 * @file iq_ctrl.h
 *
 * @NO{S10E02C09}
 * @ASIL{B}
 */

#ifndef __CALIB_IQ_CTRL_H__
#define __CALIB_IQ_CTRL_H__ /* PRQA S 0603*/ /*macro*/
#if defined __linux__
#include <linux/types.h>
#elif defined __QNX__
#include "osal.h"
#endif
#include "iq_ctrl_ops.h"
#include "hobot_sensor_uapi.h"

#define HB_IQ_SUCCESS (0) /**< return param, success */
#define HB_IQ_FAILURE (1) /**< return param, failed */
#define HB_IQ_NOT_SUPPORTED (2) /**< return param, not support */
#define HB_IQ_ERR_BAD_ARGUMENT (3) /**< return param, bad argument */
#define HB_IQ_NOT_INIT (4) /**< return param, not init */

#define HB_IQ_COMMAND_SET (0u) /**< direction param, set parament */
#define HB_IQ_COMMAND_GET (1u) /**< direction param, get parament */

#define CALIBRATION_CIM_OFFSET (300u) /**< calibration param, cim offset */
#define CALIBRATION_CIM_DEC_CONFIG (301u) /**< calibration param, cim dec config */
#define CALIBRATION_CIM_DEC_LUT_IN (302u) /**< calibration param, cim dec lut in */
#define CALIBRATION_CIM_DEC_LUT_OUT (303u) /**< calibration param, cim dec lut out */
#define CALIBRATION_CIM_DEC_SLOPE (304u) /**< calibration param, cim dec slope */
#define CALIBRATION_CIM_CPD_CONFIG (305u) /**< calibration param, cim cpd config */
#define CALIBRATION_CIM_CPD_LUT_IN (306u) /**< calibration param, cim cpd lut in */
#define CALIBRATION_CIM_CPD_LUT_OUT (307u) /**< calibration param, cim cpd lut out */
#define CALIBRATION_CIM_CPD_SLOPE (308u) /**< calibration param, cim cpd slope */
#define CALIBRATION_CIM_RGBIR_CONFIG_LUT (309u) /**< calibration param, cim rgbir config parameter */
#define CALIBRATION_CIM_RGBIR_IRREMOVE_LUT (310u) /**< calibration param, cim rgbir irremove config parameter */
#define CALIBRATION_CIM_RGBIR_BLENDING_LUT (311u) /**< calibration param, cim rgbir blend config parameter */
#define CALIBRATION_CIM_BLC_CONFIG_LUT (312u) /**< calibration param, cim blc config parameter */
#define CALIBRATION_CIM_BLC_R_LUT (313u) /**< calibration param, cim blc r channel parameter */
#define CALIBRATION_CIM_BLC_GR_LUT (314u) /**< calibration param, cim blc gr channel parameter */
#define CALIBRATION_CIM_BLC_GB_LUT (315u) /**< calibration param, cim blc gb channel parameter */
#define CALIBRATION_CIM_BLC_B_LUT (316u) /**< calibration param, cim blc b channel parameter */
#define CALIBRATION_CIM_BLC_IR_LUT (317u) /**< calibration param, cim blc ir channel parameter */
#define CALIBRATION_CIM_DPC_CONFIG_LUT (318u) /**< calibration param, cim dpc config parameter */
#define CALIBRATION_CIM_DPC_RANGE_THRESHOLD_LUT (319u) /**< calibration param, cim dpc range thershold parameter */
#define CALIBRATION_CIM_DPC_DIFF_THRESHOLD_LUT (320u) /**< calibration param, cim dpc diff threshold parameter */

//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define CALIBRATION_CIM_RGBIR_IRREMOVE_LUT_A (321u) /**< calibration param, cim rgbir irremove config parameter */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define CALIBRATION_CIM_RGBIR_IRREMOVE_LUT_TL84 (322u) /**< calibration param, cim rgbir irremove config parameter */
#define CALIBRATION_CIM_RGBIR_IRREMOVE_LUT_D50 (323u) /**< calibration param, cim rgbir irremove config parameter */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define CALIBRATION_CIM_RGBIR_BLENDING_LUT_A (324u) /**< calibration param, cim rgbir blend config parameter */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define CALIBRATION_CIM_RGBIR_BLENDING_LUT_TL84 (325u) /**< calibration param, cim rgbir blend config parameter */
#define CALIBRATION_CIM_RGBIR_BLENDING_LUT_D50 (326u) /**< calibration param, cim rgbir blend config parameter */
#define CALIBRATION_CIM_RGBIR_SHIFT (327u) /**< calibration param, cim rgbir shift bit parameter */

#define CALIBRATION_YNR_OFFSET (400u) /**< calibration param, ynr parameter offset */
#define CALIBRATION_YNR_CONFIG (401u) /**< calibration param, ynr config parameter */
#define CALIBRATION_YNR_2DNR_Y_MATCH_DISTANCE_THRESHOLD (402u) /**< calibration param, ynr 2dnr y match parameter */
#define CALIBRATION_YNR_2DNR_UV_MATCH_DISTANCE_THRESHOLD (403u) /**< calibration param, ynr 2dnr uv match parameter */
#define CALIBRATION_YNR_2DNR_Y_SIGMA_GAIN (404u) /**< calibration param, ynr 2dnr y sigma gain lut */
#define CALIBRATION_YNR_2DNR_Y_SIGMA_LUT (405u) /**< calibration param, ynr 2dnr uv sigma lut */
#define CALIBRATION_YNR_2DNR_UV_SIGMA_GAIN (406u) /**< calibration param, ynr 2dnr uv sigma gain lut */
#define CALIBRATION_YNR_2DNR_UV_SIGMA_LUT (407u) /**< calibration param, ynr 2dnr uv sigma lut */
#define CALIBRATION_YNR_3DNR_PIX_BLK_CTRL (408u) /**< calibration param, ynr 3dnr pix blk parameter */
#define CALIBRATION_YNR_3DNR_BLK_UV_CTRL (409u) /**< calibration param, ynr 3dnr blk uv parameter */
#define CALIBRATION_YNR_3DNR_MD_MODE_CTRL (410u) /**< calibration param, ynr 3dnr motion detect mode parameter */
#define CALIBRATION_YNR_3DNR_MD_PIX_STRENGTH_CTRL \
	(411u) /**< calibration param, ynr 3dnr motion pixel strength parameter */
#define CALIBRATION_YNR_3DNR_MD_BLK_STRENGTH_CTRL \
	(412u) /**< calibration param, ynr 3dnr motion blk strength parameter */
#define CALIBRATION_YNR_3DNR_BLK_BLEND_WT_CTRL (413u) /**< calibration param, ynr 3dnr blk blend parameter  */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define CALIBRATION_YNR_3DNR_TNR_MR_THRD_L_CTRL (414u) /**< calibration param, ynr 3dnr mr low threshold parameter */
#define CALIBRATION_YNR_3DNR_TNR_MR_THRD_H_CTRL (415u) /**< calibration param, ynr 3dnr mr high threshold parameter */
#define CALIBRATION_YNR_3DNR_MOTION_MAP_GAIN (416u) /**< calibration param, ynr 3dnr motion map gain parameter */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define CALIBRATION_YNR_3DNR_MOTION_MAP_IN_LUT (417u) /**< calibration param, ynr 3dnr motion map in lut */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define CALIBRATION_YNR_3DNR_MOTION_MAP_OUT_LUT (418u) /**< calibration param, ynr 3dnr motion map out lut */
#define CALIBRATION_YNR_3DNR_FRAME_DEVIATION_LUT (419u)

#define SENSOR_IQ_MAX_CALIB_DATA_SIZE (131072u) /**< malloc calib data size, 128* 1024 */
#define SENSOR_IQ_MAX_CTX_NUM (24u) /**< iq max pipeline id */
#define IQ_CALIBRATION_TOTAL_SIZE (500u) /**< calibration lut cols total size */

#define RGBIR_PIPELINE_MAX_DEPTH (20u) /**< rgbir pipeline max depath */

#define IQ_STATUS_INIT   (3u)

/**
 * @struct LookupTable
 * Define the parameter look up table.
 * @NO{S10E02C09}
 */
// typedef struct LookupTable {
// 	void *ptr;       /**< calibration data. */
// 	uint16_t rows;   /**< the rows of calibration lut. */
// 	uint16_t cols;   /**< the cols of calibration lut. */
// 	uint16_t width;  /**< the data width of calibration lut. */
// } LookupTable;

// Calibration table
typedef struct _IQ_CameraCalibrations {
	calib_table lut[IQ_CALIBRATION_TOTAL_SIZE];
} IQCameraCalibrations;

typedef struct _sensor_iq_ae_param_s {
	uint32_t line;
	uint32_t again;
	uint32_t dgain;
	uint32_t isp_dgain;
} sensor_iq_ae_param_t;

// Calibration manager entry
typedef struct _iq_calib_param_s {
	volatile uint32_t initialized;
	uint32_t total_calib;
	uint32_t used_id;
	IQCameraCalibrations param[IQ_CALIBRATION_MAX_ID];
	IQCameraCalibrations temp;
	char calib_mem[IQ_CALIBRATION_MAX_ID][SENSOR_IQ_MAX_CALIB_DATA_SIZE];
	uint32_t calib_mem_size;
} iq_calib_param_t;

typedef struct _iq_cim_rgbir_state_s {
	uint32_t rgbir_mode;
} iq_cim_rgbir_state_t;

typedef struct _iq_cim_ynr_state_s {
	uint32_t pix_blk_s; // user for save tnr pix_blk_en status
	uint32_t pix_uv_s; // user for save tnr blk_uv_en status
	uint32_t md_mode; // user for save tnr status
} iq_cim_ynr_state_t;

struct _sensor_iq_ctx_t {
	uint32_t flow_id;
	volatile uint32_t update_all_flag; // trigger update all param times
	volatile uint32_t update_dynamic_flag; // trigger update dynamic param times
	uint32_t calib_sw_mode; // update calibration to a new mode
	uint32_t calib_ir_remove_ratio; // rgbir irmove
	uint32_t clip_val_diff_blc; // diff blc
	uint32_t exposure_max_bit_width; // decomp bit width
	sensor_iq_ae_param_t ae_param;
	iq_calib_param_t calib;
	char name[IQ_CALIB_NUM_LENGTH];
	uint32_t tnr_frame_deviation;
	struct hobot_ynr_channel_config_data ynr_info; // add param to ctx
	cim_isp_blc_param_t blc_info;
	cim_isp_dec_param_t dec_info;
	cim_isp_cpd_param_t cpd_info;
	cim_isp_dpc_param_t dpc_info;
	cim_isp_rgbir_param_t rgbir_info;
	uint32_t blc_status;
	uint32_t dec_status;
	uint32_t cpd_status;
	uint32_t rgbir_status;
	uint32_t dpc_status;
	uint32_t ynr_2dnr_status;
	uint32_t ynr_3dnr_status;
	uint32_t iq_fireware_free;
};

typedef struct _sensor_iq_ctx_t sensor_iq_ctx_t;
typedef struct _sensor_iq_ctx_t *sensor_iq_ctx_ptr_t;

#define SENSOR_IQ_DEC_CPD_LUT_MAX (34u)
// cim-isp
typedef struct iq_cim_dec_config_s {
	uint32_t dec_ctrl; // range [0, 1]
	uint32_t dec_valid_id; // range [0, 16]
	uint32_t dec_l_clip; // range [0, 2^N-1]
	uint32_t dec_h_clip; // range [0, 2^N-1]
} iq_cim_dec_config_t;

typedef struct iq_cim_dec_param_s {
	iq_cim_dec_config_t cfg;
	uint32_t lut_in[SENSOR_IQ_DEC_CPD_LUT_MAX];
	uint32_t lut_out[SENSOR_IQ_DEC_CPD_LUT_MAX];
	uint32_t slope[SENSOR_IQ_DEC_CPD_LUT_MAX - 1];
} iq_cim_dec_param_t;

typedef struct iq_cim_cpd_config_s {
	uint32_t cpd_ctrl; // range [0, 1]
	uint32_t cpd_valid_id; // range [0, 16]
	uint32_t cpd_l_clip; // range [0, 2^N-1]
	uint32_t cpd_h_clip; // range [0, 2^N-1]
} iq_cim_cpd_config_t;

typedef struct iq_cim_cpd_param_s {
	iq_cim_cpd_config_t cfg;
	uint32_t lut_in[SENSOR_IQ_DEC_CPD_LUT_MAX];
	uint32_t lut_out[SENSOR_IQ_DEC_CPD_LUT_MAX];
	uint32_t slope[SENSOR_IQ_DEC_CPD_LUT_MAX - 1];
} iq_cim_cpd_param_t;

typedef struct iq_cim_rgbir_config_s {
	uint32_t rgbir_remosaic_on; // range [0, 1]
	uint32_t switch_mode; // range [1, 3]
	uint32_t rgb_mode_irremove_on; // range [0, 1]
	uint32_t green_grad_thre; // range [0, 1048575]
} iq_cim_rgbir_config_t;

typedef struct iq_cim_rgbir_irremove_config_s {
	uint32_t irremove_global_rate; // range [0, 256]
	uint32_t blending_rgb_rate; // range [0, 256]
	uint32_t irremove_r_rate_l; // range [0, 256]
	uint32_t irremove_r_rate_h; // range []
	uint32_t irremove_g_rate_l; // range [0, 256]
	uint32_t irremove_g_rate_h; // range []
	uint32_t irremove_b_rate_l; // range [0, 256]
	uint32_t irremove_b_rate_h; // range []
	uint32_t irremove_highlight_r_max; // range [0, clip_val_diff_blc]
	uint32_t irremove_highlight_g_max; // range [0, clip_val_diff_blc]
	uint32_t irremove_highlight_b_max; // range [0, clip_val_diff_blc]
	uint32_t ir_mode_blending_weight; // range [0, 256]
	uint32_t blending_rgb_cal_mode; // range [0, 1]
} iq_cim_rgbir_irremove_config_t;

typedef struct iq_cim_rgbir_blending_config_s {
	uint32_t blending_thres_l; // range [0, blending_thres_h]
	uint32_t blending_thres_h; // range [0, clip_val_diff_blc]
	uint32_t scale_rate_min; // range [0, scale_rate_max]
	uint32_t scale_rate_max; // range [0, 1792]
} iq_cim_rgbir_blending_config_t;

typedef struct iq_cim_rgbir_shift_config_s {
	uint32_t dec_shift_bit; // range [0, blending_thres_h]
	uint32_t cpd_shift_bit; // range [0, clip_val_diff_blc]
} iq_cim_rgbir_shift_config_t;

typedef struct iq_cim_blc_config_s {
	uint32_t blc_enable; // range [0, 1]
	uint32_t blc_add_back_enable; // range [0, 1]
} iq_cim_blc_config_t;

typedef struct iq_cim_dpc_config_s {
	uint32_t dpc_on; // range [0, 1]
	uint32_t cluster_num_max; // range [0, 1]
	uint32_t pred_hot_pixel_thr; // range [0, 8191]
	uint32_t pred_cold_pixel_thr; // range [0, 8191]
	uint32_t pred_g_range_len; // range [0, 2]
	uint32_t pred_g_avg_max; // range [0, 1048575]
	uint32_t pred_interp_diff_thres_g; // range [0, 1048575]
	uint32_t pred_interp_diff_thres_rb; // range [0, 4194302]
	uint32_t pred_diff_rb_thres; // range [0, 1048575]
	uint32_t pred_diff_side_thres; // range [0, 1048575]
	uint32_t direction_diff_thr; // range [0, 1048575]
	uint32_t alpha_blending_manual_value; // range [0, 65536]
} iq_cim_dpc_config_t;

typedef struct cim_dpc_range_threshold_s {
	uint32_t pred_range_g_for_rb_l; // range [0, 1048575]
	uint32_t pred_range_g_for_rb_h; // range [0, 1048575]
	uint32_t pred_range_g_for_g_l; // range [0, 1048575]
	uint32_t pred_range_g_for_g_h; // range [0, 1048575]
	uint32_t pred_range_g_for_ir_l; // range [0, 1048575]
	uint32_t pred_range_g_for_ir_h; // range [0, 1048575]
} cim_dpc_range_threshold_t;

typedef struct iq_cim_dpc_diff_threshold_config_s {
	uint32_t pred_diff_rb_high_thr; // range [0, 1048575]
	uint32_t pred_diff_rb_low_thr; // range [0, 1048575]
	uint32_t pred_diff_g_high_thr; // range [0, 1048575]
	uint32_t pred_diff_g_low_thr; // range [0, 1048575]
	uint32_t pred_diff_ir_high_thr; // range [0, 1048575]
	uint32_t pred_diff_ir_low_thr; // range [0, 1048575]
} iq_cim_dpc_diff_threshold_config_t;

// 2dnr
typedef struct iq_ynr_config_s {
	uint32_t dnr_ctrl; // range [0, 1]
	uint32_t tnr_ctrl; // range [0, 1]
} iq_ynr_config_t;

typedef struct iq_ynr_2dnr_param_s {
	uint32_t ynr_2dnr_y_sigma[32][16];
	uint32_t ynr_2dnr_uv_sigma[32][16];
} iq_ynr_2dnr_param_t;

// 3dnr
typedef struct iq_ynr_3dnr_md_config_s {
	uint32_t state; // range [0, 1]
	uint32_t state_0; // range [0, 1]
	uint32_t state_1; // range [0, 1]
	uint32_t l_hold; // range NA
	uint32_t gain; // range NA
	uint32_t h_hold; // range NA
} iq_ynr_3dnr_md_config_t;

sensor_iq_ctx_ptr_t sensor_iq_get_ctx(uint32_t flow_id);
void sensor_iq_init_image_param(uint32_t flow_id);
int32_t sensor_iq_start_flow(uint32_t flow_id);
int32_t sensor_iq_change_rgbir_mode(uint32_t flow_id, color_mode_t mode);
int32_t sensor_iq_api_calibration(uint32_t flow_id, uint32_t id, uint32_t direction, void *data, uint32_t data_size);
int32_t sensor_iq_get_calibration_data(uint32_t flow_id, uint32_t index, calib_table *lut);

int32_t sensor_iq_get_calib_name(uint32_t flow_id, char *name, uint32_t size);
int32_t sensor_iq_set_ir_remove_ratio(uint32_t flow_id, uint32_t flag, uint32_t ratio);

int32_t sensor_iq_set_exposure_param(uint32_t flow_id, uint32_t line, uint32_t again, uint32_t dgain,
				     uint32_t isp_dgain);

int32_t sensor_iq_set_fireware_status(uint32_t flow_id, uint32_t status);

void sensor_iq_init_ops(void);

#endif /* __CALIB_CHARDEV_H__ */
