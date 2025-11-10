/**
 * @file module_ctrl.c
 *
 * @NO{S08E01C03}
 * @ASIL{B}
 */

#include "acamera_isp_ctx.h"
#include "acamera_configuration.h"
#include "acamera_out_format_lut_rgb_config.h"
#include "acamera_command_api_impl.h"
#include "acamera_calib_mgr_settings.h"
#include "isp_params.h"
#include "acamera.h"
#include "system_timer.h"
#include "module_ctrl.h"
#include "module_ctrl_ops.h"
#include "isp_supply_driver.h"
#include "hobot_sensor_iq_api.h"
#include "system_chardev.h"
#if FW_HAS_CONTROL_CHANNEL
#include "acamera_ctrl_channel.h"
#endif
#include "acamera_command_api.h"

#define OPS_CIM_GET_FRAME_ID         (31u)
#define OPS_CIM_READ_REG             (30u)
#define OPS_CIM_WRITE_REG			 (29u)
#define OPS_CIM_UPDATE_CALIB         (28u)
#define OPS_YNR_SET_FRAME_RANGE      (27u)
#define OPS_YNR_WRITE_REG            (26u)
#define OPS_YNR_READ_REG             (25u)
#define OPS_YNR_SET_PARAM            (24u)
#define OPS_YNR_SET_PARAM            (24u)
#define OPS_SENSOR_AWB_PARA          (15u)
#define OPS_SENSOR_GET_PARA          (14u)
#define OPS_SENSOR_WRITE_REG         (13u)
#define OPS_SENSOR_READ_REG          (12u)
#define OPS_SENSOR_UPDATE_PARA       (11u)
#define OPS_SENSOR_ALLOC_LINE        (10u)
#define OPS_SENSOR_ALLCO_DGAIN       (9u)
#define OPS_SENSOR_ALLOC_AGAIN       (8u)
#define OPS_IQ_SET_FIREWARE_STSTUS   (5u)
#define OPS_IQ_SET_IR_REMOVE_RATION  (4u)
#define OPS_IQ_GET_CALIB_NAME        (3u)
#define OPS_IQ_API_CALIB             (2u)
#define OPS_IQ_GET_CALIB_DATA        (1u)
#define OPS_IQ_CHANGE_RGBIR_MODE     (0u)

#if defined(CUR_MOD_NAME)
#undef CUR_MOD_NAME
#define CUR_MOD_NAME LOG_MODULE_CMOS
#else
#define CUR_MOD_NAME LOG_MODULE_CMOS
#endif

typedef struct sensor_register_param_s {
	uint32_t time_stamp; /**< last set algo parameter time stamp. */
	struct sensor_priv_old ae_info;
	uint32_t wbgain_buf[5];
} sensor_register_param_t;

static uint32_t isp_module_ops_log_flag;
static algo_register_param_t isp_record_param[ISP_IP_MAX][FIRMWARE_SENSOR_NUMBER];
static sensor_register_param_t sensor_record_param[ISP_IP_MAX][FIRMWARE_SENSOR_NUMBER];
static struct vio_callback_ops *isp_iq_cb_ops;
static struct vio_callback_ops *isp_sensor_cb_ops;
static struct vio_callback_ops *isp_ynr_cb_ops;
static struct vio_callback_ops *isp_cim_cb_ops;
static uint8_t isp_reload_calib_flag[ISP_IP_MAX][FIRMWARE_SENSOR_NUMBER][CALIBRATION_TOTAL_SIZE];

/**
 * @NO{S08E01C03I}
 * @brief clear record param
 *
 * @param[in] hw_id: hardware id
 * @param[in] slot_id: slot id
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_algo_param_record_clear(uint32_t hw_id, uint32_t slot_id)
{
	int32_t ret = 0;

	if ((hw_id >= ISP_IP_MAX) || (slot_id >= FIRMWARE_SENSOR_NUMBER)) {
		LOG(LOG_ERR, "[hw%d][fw%d] input info is err.", hw_id, slot_id);
		return -1;
	}

	system_memset(&isp_record_param[hw_id][slot_id], 0, (uint32_t)sizeof(algo_register_param_t));
	system_memset(&sensor_record_param[hw_id][slot_id], 0, (uint32_t)sizeof(sensor_register_param_t));
	LOG(LOG_WARNING, "[hw%d][slot%d]Clear record param", hw_id, slot_id);

	return ret;
}

/**
 * @NO{S08E01C03I}
 * @brief save sensor ae parameter
 *
 * @param[in] hw_id: hardware id
 * @param[in] slot_id: slot id
 * @param[in] ae_p: sensor parameter
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
int32_t isp_algo_sensor_sensor_param_init(uint32_t hw_id, uint32_t slot_id, struct sensor_priv_old *new_data)
{
	int32_t ret = 0;
	int32_t ret_value = 0;
	uint32_t cur_time = system_timer_timestamp();
	uint32_t sys_hz = system_timer_frequency();
	const uint32_t no_update_time = 1000;
	uint32_t flow_id = 0;
	uint32_t flag = 0;
	struct sensor_priv_old *update = &sensor_record_param[hw_id][slot_id].ae_info;

	if ((hw_id >= ISP_IP_MAX) || (slot_id >= FIRMWARE_SENSOR_NUMBER)) {
		LOG(LOG_ERR, "[hw%d][fw%d] input info is err.", hw_id, slot_id);
		return -1;
	}

	// param not update
	if (((uint64_t)sys_hz * no_update_time + (uint64_t)sensor_record_param[hw_id][slot_id].time_stamp) <
	    (uint64_t)cur_time) {
		ret = -1;
	}

	if (sensor_record_param[hw_id][slot_id].time_stamp == 0u) {
		ret = -1;
	}

	if ( (0 != ret) && (new_data->line_buf[0] != 0u)) {
		update->gain_buf[0] = new_data->gain_buf[0];
		update->dgain_buf[0] = new_data->dgain_buf[0];
		update->line_buf[0] = new_data->line_buf[0];
		ret = 0;
		flag = 1;
	} else {
		new_data->gain_buf[0] = update->gain_buf[0];
		new_data->dgain_buf[0] = update->dgain_buf[0];
		new_data->line_buf[0] = update->line_buf[0];
	}

	// update sensor param
    ret_value = isp_get_isp_flow_id(hw_id, slot_id, &flow_id);
	if ((HB_NULL != isp_sensor_cb_ops) && (0 == ret_value) && (0 == ret) && (get_ae_quick_start_flag() != 0u)) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		((struct sensor_isp_ops_s *)isp_sensor_cb_ops->cops)->sensor_update(flow_id, update, 1);
		LOG(LOG_DEBUG, "[hw%d][fw%d] flag %d, init line %d, again %d, dgain %d.", hw_id, slot_id, flag,
			update->line_buf[0], update->gain_buf[0], update->dgain_buf[0]);
	}

	return ret;
}

/**
 * @NO{S08E01C03I}
 * @brief save sensor ae parameter
 *
 * @param[in] hw_id: hardware id
 * @param[in] slot_id: slot id
 * @param[in] ae_p: sensor parameter
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_algo_sensor_ae_param_record_update(uint32_t hw_id, uint32_t slot_id, struct sensor_priv_old *updata)
{
	int32_t ret = 0;

	if ((hw_id >= ISP_IP_MAX) || (slot_id >= FIRMWARE_SENSOR_NUMBER)) {
		LOG(LOG_ERR, "[hw%d][fw%d] input info is err.", hw_id, slot_id);
		return -1;
	}

	// get time stamp
	sensor_record_param[hw_id][slot_id].time_stamp = system_timer_timestamp();
	system_memcpy(&sensor_record_param[hw_id][slot_id].ae_info, updata, (uint32_t)sizeof(struct sensor_priv_old));

	return ret;
}

/**
 * @NO{S08E01C03I}
 * @brief save sensor awb parameter
 *
 * @param[in] hw_id: hardware id
 * @param[in] slot_id: slot id
 * @param[in] ae_p: sensor parameter
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_algo_sensor_awb_param_record_update(uint32_t hw_id, uint32_t slot_id, uint32_t *wbgain_buf)
{
	int32_t ret = 0;

	if ((hw_id >= ISP_IP_MAX) || (slot_id >= FIRMWARE_SENSOR_NUMBER)) {
		LOG(LOG_ERR, "[hw%d][fw%d] input info is err.", hw_id, slot_id);
		return -1;
	}

	// get time stamp
	system_memcpy(&sensor_record_param[hw_id][slot_id].wbgain_buf[0], &wbgain_buf[0], (uint32_t)sizeof(uint32_t) * 5u);

	return ret;
}

/**
 * @NO{S08E01C03I}
 * @brief save isp ae parameter
 *
 * @param[in] hw_id: hardware id
 * @param[in] slot_id: slot id
 * @param[in] ae_p: ae parameter
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_algo_ae_param_record_update(uint32_t hw_id, uint32_t slot_id, algo_ae_param_t *ae_p)
{
	int32_t ret = 0;

	if ((hw_id >= ISP_IP_MAX) || (slot_id >= FIRMWARE_SENSOR_NUMBER)) {
		LOG(LOG_ERR, "[hw%d][fw%d] input info is err.", hw_id, slot_id);
		return -1;
	}

	// get time stamp
	isp_record_param[hw_id][slot_id].time_stamp = system_timer_timestamp();
	system_memcpy(&isp_record_param[hw_id][slot_id].ae_p, ae_p, (uint32_t)sizeof(algo_ae_param_t));

	return ret;
}

/**
 * @NO{S08E01C03I}
 * @brief save isp awb parameter
 *
 * @param[in] hw_id: hardware id
 * @param[in] slot_id: slot id
 * @param[in] awb_p: awb parameter
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_algo_awb_param_record_update(uint32_t hw_id, uint32_t slot_id, algo_awb_param_t *awb_p)
{
	int32_t ret = 0;

	if ((hw_id >= ISP_IP_MAX) || (slot_id >= FIRMWARE_SENSOR_NUMBER)) {
		LOG(LOG_ERR, "[hw%d][fw%d] input info is err.", hw_id, slot_id);
		return -1;
	}

	system_memcpy(&isp_record_param[hw_id][slot_id].awb_p, awb_p, (uint32_t)sizeof(algo_awb_param_t));

	return ret;
}

/**
 * @NO{S08E01C03I}
 * @brief save isp iridix parameter
 *
 * @param[in] hw_id: hardware id
 * @param[in] slot_id: slot id
 * @param[in] iridix_p: iridix parameter
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_algo_iridix_param_record_update(uint32_t hw_id, uint32_t slot_id, algo_iridix_param_t *iridix_p)
{
	int32_t ret = 0;

	if ((hw_id >= ISP_IP_MAX) || (slot_id >= FIRMWARE_SENSOR_NUMBER)) {
		LOG(LOG_ERR, "[hw%d][fw%d] input info is err.", hw_id, slot_id);
		return -1;
	}

	system_memcpy(&isp_record_param[hw_id][slot_id].iridix_p, iridix_p, (uint32_t)sizeof(algo_iridix_param_t));

	return ret;
}

/**
 * @NO{S08E01C03I}
 * @brief save isp gamma parameter
 *
 * @param[in] hw_id: hardware id
 * @param[in] slot_id: slot id
 * @param[in] gamma_p: gamma parameter
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_algo_gamma_param_record_update(uint32_t hw_id, uint32_t slot_id, algo_gamma_param_t *gamma_p)
{
	int32_t ret = 0;

	if ((hw_id >= ISP_IP_MAX) || (slot_id >= FIRMWARE_SENSOR_NUMBER)) {
		LOG(LOG_ERR, "[hw%d][fw%d] input info is err.", hw_id, slot_id);
		return -1;
	}

	system_memcpy(&isp_record_param[hw_id][slot_id].gamma_p, gamma_p, (uint32_t)sizeof(algo_gamma_param_t));

	return ret;
}

/**
 * @NO{S08E01C03I}
 * @brief get isp parameter
 *
 * @param[in] hw_id: hardware id
 * @param[in] slot_id: slot id
 * @param[out] iridix_p: isp parameter
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_algo_param_acquire(uint32_t hw_id, uint32_t slot_id, algo_register_param_t *ptr)
{
	int32_t ret = 0;
	uint32_t cur_time = system_timer_timestamp();
	uint32_t sys_hz = system_timer_frequency();
	const uint32_t no_update_time = 5000;

	if ((hw_id >= ISP_IP_MAX) || (slot_id >= FIRMWARE_SENSOR_NUMBER)) {
		LOG(LOG_ERR, "[hw%d][fw%d] input info is err.", hw_id, slot_id);
		return -1;
	}

	// param not update
	if (((uint64_t)sys_hz * no_update_time + (uint64_t)isp_record_param[hw_id][slot_id].time_stamp) <
	    (uint64_t)cur_time) {
		ret = -1;
	}

	if (isp_record_param[hw_id][slot_id].time_stamp == 0u) {
		ret = -1;
	}

	system_memcpy(ptr, &isp_record_param[hw_id][slot_id], (uint32_t)sizeof(algo_register_param_t));
	LOG(LOG_DEBUG, "[hw%d][fw%d] get info success.", hw_id, slot_id);

	return ret;
}

/**
 * @NO{S08E01C03I}
 * @brief general dynamic gamma data
 *
 * @param[in] p_fsm: cmos context data
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t isp_general_dynamic_gamma_update(cmos_fsm_ptr_t p_fsm)
{
	uint32_t dynamic_enable = 0;
	// ev1_th, ev2_th, status, exp_th
	const uint32_t gamma_threshold_num = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA_THRESHOLD);
	uint32_t gamma_change_threshold_exp = 0;
	uint32_t isp_base = ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base;

	if (gamma_threshold_num >= 3u) {
		dynamic_enable = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA_THRESHOLD)[2];
	} else {
		return -1;
	}

	if (gamma_threshold_num >= 4u) {
		gamma_change_threshold_exp = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA_THRESHOLD)[3] > gamma_change_threshold_exp ? calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA_THRESHOLD)[3] : gamma_change_threshold_exp;
	}

	// get current exposure value
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);
	uint32_t exposure_log2 = log2_fixed_to_fixed(get_context_param(acamera_isp_ctx_ptr, SYSTEM_EXPOSURE_PARAM), 6, LOG2_GAIN_SHIFT);

	// check exp_log2 is changed
	if ((exposure_log2 > p_fsm->last_gamma_lut_update_exp) && (exposure_log2 - p_fsm->last_gamma_lut_update_exp < gamma_change_threshold_exp)) {
		return 0;
	}
	if ((exposure_log2 < p_fsm->last_gamma_lut_update_exp) && (p_fsm->last_gamma_lut_update_exp - exposure_log2 < gamma_change_threshold_exp)) {
		return 0;
	}

	p_fsm->last_gamma_lut_update_exp = exposure_log2;
	if (0u == dynamic_enable) {
		return 0;
	}

	LOG(LOG_DEBUG, "dynamic gamma enable = %d, exp is %d, exp_th is %d", dynamic_enable, (int)exposure_log2, (int)gamma_change_threshold_exp);

	// update gamma here
	const uint32_t ev1_thresh = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA_THRESHOLD)[0];
	const uint32_t ev2_thresh = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA_THRESHOLD)[1];
	const uint32_t *gamma_ev1 = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA_EV1);
	const uint32_t *gamma_ev2 = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA_EV2);
	const uint32_t gamma_len_ev1 = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA_EV1);
	const uint32_t gamma_len_ev2 = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA_EV2);

	uint32_t expected_gamma_size = ((ACAMERA_OUT_FORMAT_LUT_RGB_SIZE >> 2) + 1u);

	if ((gamma_len_ev1 != expected_gamma_size) || (gamma_len_ev2 != expected_gamma_size)) {
		// wrong gamma lut size
		LOG(LOG_INFO, "wrong elements number in gamma_rgb_ev1 or ev2 -> ev1 size %d, ev2 size %d, expected %d",
				(int)gamma_len_ev1, (int)gamma_len_ev2, (int)expected_gamma_size);
		return 0;
	}

	if (ev1_thresh > ev2_thresh) {
		LOG(LOG_ERR, "ev1_thresh %d should small than ev2_thresh %d", ev1_thresh, ev2_thresh);
		return -1;
	}

	modulation_entry_32_t p_table[2];
	// gamma_y0/1 used to blending
	const uint32_t *gamma_y0 = gamma_ev1;
	const uint32_t *gamma_y1 = gamma_ev2;
	p_table[0].x = ev1_thresh;
	p_table[1].x = ev2_thresh;

	if (gamma_threshold_num >= 5u) {
		const uint32_t ev3_thresh = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA_THRESHOLD)[4];
		const uint32_t *gamma_ev3 = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA_EV3);
		const uint32_t gamma_len_ev3 = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA_EV3);
		if(gamma_len_ev3 != expected_gamma_size) {
			LOG(LOG_WARNING, "wrong elements number in gamma_rbg_ev3, size %d, expected %d", gamma_len_ev3, expected_gamma_size);
			return 0;
		}
		if (ev2_thresh > ev3_thresh) {
			LOG(LOG_ERR, "ev2_thresh %d should small than ev3_thresh %d", ev2_thresh, ev3_thresh);
			return -1;
		}
		if (exposure_log2 > ev2_thresh) {
			p_table[0].x = ev2_thresh;
			p_table[1].x = ev3_thresh;
			gamma_y0 = gamma_ev2;
			gamma_y1 = gamma_ev3;
		}
	}
	// Use EV1 gamma curve if EV < EV1_THRESHOLD
	// Use EV2 gamma curve if EV > EV2_THRESHOLD
	// Do alpha blending between EV1 and EV2 when EV1_THRESHOLD < EV < EV2_THRESHOLD
	uint32_t i;
	for (i = 0u; i < expected_gamma_size; i++) {
		p_table[0].y = gamma_y0[i];
		p_table[1].y = gamma_y1[i];
		// do alpha blending between two gammas for bin [i]
		uint32_t gamma_bin = calc_modulation_u32(exposure_log2, p_table, 2);
		// LOG(LOG_DEBUG, "Gamma update: ev %d, ev1 %d, ev2 %d, ref_gamma_ev1 %d, ref_gamma_ev2 %d,
		//	result %d", exposure_log2, ev1_thresh, ev2_thresh, gamma_ev1[i], gamma_ev2[i], gamma_bin);
		// update the hardware gamma curve for fr and ds
		p_fsm->gamma_lut[i] = gamma_bin;
	}
		// write reg
		// update the hardware gamma curve for fr and ds
	acamera_isp_out_format_lut_rgb_mem_data_r_last_write(isp_base, p_fsm->gamma_lut[i - 1u]);
	acamera_out_format_lut_rgb_array_lut_write(isp_base, p_fsm->gamma_lut,
			(expected_gamma_size - 1u) * (uint32_t)sizeof(uint32_t));

	return 0;
}

/**
 * @NO{S08E01C03I}
 * @brief general dynamic iridix lut data
 *
 * @param[in] p_fsm: cmos context data
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t isp_general_dynamic_iridix_lut_update(cmos_fsm_ptr_t p_fsm)
{
	int32_t ret = 0;
	// update iridix here
	const uint32_t *iridix_ev1 = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY_EV1);
	const uint32_t *iridix_ev2 = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY_EV2);
	const uint32_t iridix_len_ev1 = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY_EV1);
	const uint32_t iridix_len_ev2 = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY_EV2);
	uint32_t iridix_change_threshold_exp = 20000;

	uint32_t expected_iridix_size = ACAMERA_ISP_IRIDIX_LUT_ASYMMETRY_LUT_NODES;
	// ev1_th, ev2_th, status, exp_th
	const uint32_t iridix_threshold_num = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_THRESHOLD);
	uint32_t isp_base = ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base;

	uint32_t dynamic_enable = 0;
	static uint32_t ev1_thresh[ISP_IP_SLOTS] = {0};
	static uint32_t ev2_thresh[ISP_IP_SLOTS] = {0};

	if (iridix_threshold_num >= 3u) {
		dynamic_enable = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_THRESHOLD)[2];
	} else {
		return -1;
	}

	if (iridix_threshold_num >= 4u) {
		iridix_change_threshold_exp = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_THRESHOLD)[3];
	}

	// get current exposure value
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);
	uint32_t exposure_log2 = get_context_param(acamera_isp_ctx_ptr, STATUS_INFO_EXPOSURE_LOG2_ID_PARAM);

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	LOG(LOG_DEBUG, "exposure_log2: %d, last_iridix_lut_update_exp: %d, ev_diff: %d, iridix_change_threshold_exp: %d",
	    exposure_log2,
	    p_fsm->last_iridix_lut_update_exp,
	    ACAMERA_ABSDIFF(exposure_log2, p_fsm->last_iridix_lut_update_exp),
	    iridix_change_threshold_exp);

	// check exp_log2 or ev1_thresh or ev2_thresh is changed
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	if (ACAMERA_ABSDIFF(exposure_log2, p_fsm->last_iridix_lut_update_exp) < iridix_change_threshold_exp
	    && ev1_thresh[p_fsm->p_fsmgr->acamera_isp_ctx_ptr->slot_id] == calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_THRESHOLD)[0]
	    && ev2_thresh[p_fsm->p_fsmgr->acamera_isp_ctx_ptr->slot_id] == calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_THRESHOLD)[1]) {

		p_fsm->last_iridix_lut_update_exp = exposure_log2;

		return 0;
	}

	p_fsm->last_iridix_lut_update_exp = exposure_log2;
	if (0u == dynamic_enable) {
		return 0;
	}

	if ((iridix_len_ev1 == expected_iridix_size) && (iridix_len_ev2 == expected_iridix_size)) {
		uint32_t i = 0;
		ev1_thresh[p_fsm->p_fsmgr->acamera_isp_ctx_ptr->slot_id] = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_THRESHOLD)[0];
		ev2_thresh[p_fsm->p_fsmgr->acamera_isp_ctx_ptr->slot_id] = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_THRESHOLD)[1];

		modulation_entry_32_t p_table[2];
		p_table[0].x = ev1_thresh[p_fsm->p_fsmgr->acamera_isp_ctx_ptr->slot_id];
		p_table[1].x = ev2_thresh[p_fsm->p_fsmgr->acamera_isp_ctx_ptr->slot_id];
		// Use EV1 iridix curve if EV < EV1_THRESHOLD
		// Use EV2 iridix curve if EV > EV2_THRESHOLD
		// Do alpha blending between EV1 and EV2 when EV1_THRESHOLD < EV < EV2_THRESHOLD
		for (i = 0; i < expected_iridix_size; i++) {
			p_table[0].y = iridix_ev1[i];
			p_table[1].y = iridix_ev2[i];
			// do alpha blending between two gammas for bin [i]
			uint32_t iridix_bin = calc_modulation_u32(exposure_log2, p_table, 2);
			LOG(LOG_DEBUG, "IRIDIX update: ev %d, ev1 %d, ev2 %d, ref_gamma_ev1 %d, ref_gamma_ev2 %d, result %d",
			    exposure_log2, ev1_thresh[p_fsm->p_fsmgr->acamera_isp_ctx_ptr->slot_id],
			    ev2_thresh[p_fsm->p_fsmgr->acamera_isp_ctx_ptr->slot_id], iridix_ev1[i], iridix_ev2[i], iridix_bin);
			p_fsm->iridix_lut[i] = iridix_bin;
		}
		// update the hardware iridix curve for fr and ds
		acamera_isp_iridix_lut_asymmetry_lut_write(isp_base, p_fsm->iridix_lut, expected_iridix_size * (uint32_t)sizeof(uint32_t));
	} else {
		LOG(LOG_INFO, "wrong elements number in iridix_ev1 or ev2 -> ev1 size %d, ev2 size %d, expected %d", (int)iridix_len_ev1, (int)iridix_len_ev2, (int)expected_iridix_size);
	}

	return ret;
}

 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t isp_general_dynamic_gtm_lut_update(cmos_fsm_ptr_t p_fsm)
{
	int32_t ret = 0;
	// update iridix gtm here
	const uint32_t *gtm_y_lut_ev1 = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_LUT_Y_EV1);
	const uint32_t *gtm_y_lut_ev2 = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_LUT_Y_EV2);
	const uint32_t gtm_y_len_ev1 = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_LUT_Y_EV1);
	const uint32_t gtm_y_len_ev2 = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_LUT_Y_EV2);

	uint32_t expected_iridix_gtm_size = ACAMERA_ISP_IRIDIX_LUT_GLOBALTM_Y_LUT_NODES;
	// ev1_th, ev2_th, status, exp_th
	const uint32_t gtm_threshold_num = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_THRESHOLD);
	uint32_t isp_base = ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base;

	uint32_t dynamic_enable = 0;
	if (gtm_threshold_num == 3u) {
		dynamic_enable = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_THRESHOLD)[2];
	} else {
		return -1;
	}

	// get current exposure value
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);
	uint32_t exposure_log2 = get_context_param(acamera_isp_ctx_ptr, STATUS_INFO_EXPOSURE_LOG2_ID_PARAM);
	if (0u == dynamic_enable) {
		return 0;
	}

	if ((gtm_y_len_ev1 == expected_iridix_gtm_size) && (gtm_y_len_ev2 == expected_iridix_gtm_size)) {
		uint32_t i = 0;
		uint32_t ev1_thresh = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_THRESHOLD)[0];
		uint32_t ev2_thresh = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_THRESHOLD)[1];

		modulation_entry_32_t p_table[2];
		p_table[0].x = ev1_thresh;
		p_table[1].x = ev2_thresh;
		// Use EV1 iridix curve if EV < EV1_THRESHOLD
		// Use EV2 iridix curve if EV > EV2_THRESHOLD
		// Do alpha blending between EV1 and EV2 when EV1_THRESHOLD < EV < EV2_THRESHOLD
		for (i = 0; i < expected_iridix_gtm_size; i++) {
			p_table[0].y = gtm_y_lut_ev1[i];
			p_table[1].y = gtm_y_lut_ev2[i];
			// do alpha blending between two gammas for bin [i]
			uint32_t iridix_gtm_bin = calc_modulation_u32(exposure_log2, p_table, 2);
			LOG(LOG_INFO, "IRIDIX GTM update: ev %d, ev1 %d, ev2 %d, ref_gamma_ev1 %d, ref_gamma_ev2 %d, result %d", exposure_log2, ev1_thresh, ev2_thresh, gtm_y_lut_ev1[i], gtm_y_lut_ev2[i], iridix_gtm_bin);
			p_fsm->iridix_gtm_lut[i] = iridix_gtm_bin;
			acamera_isp_iridix_lut_globaltm_y_lut_write(isp_base, (uint8_t)i, iridix_gtm_bin);
		}
	} else {
		LOG(LOG_INFO, "wrong elements number in iridix_ev1 or ev2 -> ev1 size %d, ev2 size %d, expected %d", (int)gtm_y_len_ev1, (int)gtm_y_len_ev2, (int)expected_iridix_gtm_size);
	}

	return ret;
}

/**
 * @NO{S08E01C03I}
 * @brief update mesh shading temper threshold
 *
 * @param[in] p_fsm: cmos context data
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_lsc_temper_threshold_update(mesh_shading_fsm_ptr_t p_fsm)
{
	int32_t ret = 0;
	const uint32_t *shading_threshold_ptr = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_SHADING_TEMPER_THRESHOLD);
	uint32_t shading_threshold_len = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_SHADING_TEMPER_THRESHOLD);
	uint32_t temp_c = 1;
	if ((HB_NULL != shading_threshold_ptr) && (shading_threshold_len >= 4u)) {
		p_fsm->temperature_threshold[0] = shading_threshold_ptr[0];
		while (temp_c < shading_threshold_len) {
			if (shading_threshold_ptr[temp_c - 1u] >= shading_threshold_ptr[temp_c]) {
				break;
			}
			p_fsm->temperature_threshold[temp_c] = shading_threshold_ptr[temp_c];
			temp_c++;
		}
		if (temp_c != shading_threshold_len) {
			LOG(LOG_ERR, "CALIBRATION_SHADING_TEMPER_THRESHOLD is err, please check! Use default value.");
			p_fsm->temperature_threshold[0] = 3000;
			p_fsm->temperature_threshold[1] = 3900;
			p_fsm->temperature_threshold[2] = 4100;
			p_fsm->temperature_threshold[3] = 4900;
			p_fsm->temperature_threshold[4] = 0;
			p_fsm->temperature_threshold[5] = 0;
			p_fsm->temperature_threshold[6] = 0;
			p_fsm->temperature_threshold[7] = 0;
		}
	}
	return ret;
}

/**
 * @NO{S08E01C03I}
 * @brief update ccm temper threshold
 *
 * @param[in] p_fsm: awb context data
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_ccm_temper_threshold_update(AWB_fsm_t *p_fsm)
{
	int32_t ret = 0;
	uint32_t len = 0;
	uint32_t dark_ccm_flag = 1;
	if (calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CCM_TEMPER_THRESHOLD)) {
		const uint32_t *light_source_threshold_ptr = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CCM_TEMPER_THRESHOLD);
		uint32_t light_source_threshold_len = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CCM_TEMPER_THRESHOLD);
		if ((HB_NULL != light_source_threshold_ptr) && light_source_threshold_len >= 2u) {
			if (light_source_threshold_ptr[0] < light_source_threshold_ptr[1]) {
				p_fsm->light_source_threshold[0] = light_source_threshold_ptr[0];
				p_fsm->light_source_threshold[1] = light_source_threshold_ptr[1];
			} else {
				LOG(LOG_ERR, "CALIBRATION_CCM_TEMPER_THRESHOLD is err, please check value1[%d]-value2[%d]",
				    light_source_threshold_ptr[0], light_source_threshold_ptr[1]);
			}
		}
	}

	len = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_MT_ABSOLUTE_DARK_LS_A_CCM);
	if (len != 9u) {
		dark_ccm_flag = 0;
	}
	len = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_MT_ABSOLUTE_DARK_LS_D40_CCM);
	if (len != 9u) {
		dark_ccm_flag = 0;
	}
	len = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_MT_ABSOLUTE_DARK_LS_D50_CCM);
	if (len != 9u) {
		dark_ccm_flag = 0;
	}
	p_fsm->low_light_ccm_valid = dark_ccm_flag;

	return ret;
}

// ccm func
int32_t isp_ccm_light_source_update(AWB_fsm_t *p_fsm, uint32_t dark_flag)
{
	int32_t ret = 0;
	uint8_t light_source = 0;
	uint32_t temperature = p_fsm->temperature_detected;
	uint8_t high_low_check = 0;
	// low light && ccm is valid
	if ((0u != dark_flag) && (0u != p_fsm->low_light_ccm_valid)) {
		high_low_check = AWB_LIGHT_DARK_OFFSET;
	}

	if (temperature <= p_fsm->light_source_threshold[0]) {
		light_source = AWB_LIGHT_SOURCE_A + high_low_check;
	} else if (temperature <= p_fsm->light_source_threshold[1]) {
		light_source = AWB_LIGHT_SOURCE_D40 + high_low_check;
	} else {
		light_source = AWB_LIGHT_SOURCE_D50 + high_low_check;
	}

	p_fsm->light_source_candidate = light_source;

	return ret;
}

/**
 * @NO{S08E01C03I}
 * @brief change calibration parameter
 *
 * @param[in] p_fsm: coms context data
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
int32_t isp_tuning_param_change(cmos_fsm_ptr_t p_fsm)
{
	int32_t ret = 0;
	uint32_t flag = 0;
	uint32_t flow_id = 0;
	uint32_t hw_id = p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id;
	uint32_t slot_id = p_fsm->p_fsmgr->acamera_isp_ctx_ptr->slot_id;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);
	uint32_t exposure_log2 = log2_fixed_to_fixed(get_context_param(acamera_isp_ctx_ptr, SYSTEM_EXPOSURE_PARAM), 6, LOG2_GAIN_SHIFT);

	tuning_param_change_t *p_param = (tuning_param_change_t *)calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_TUNING_CHANGE_PARAM);

	uint32_t len = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_TUNING_CHANGE_PARAM);
	uint32_t brightness;

	if (len * (uint32_t)sizeof(uint32_t) < (uint32_t)sizeof(tuning_param_change_t)) {
		return ret;
	}
	AWB_fsm_t *p_awb_fsm = &acamera_isp_ctx_ptr->fsmgr.AWB_fsm;
	if (p_awb_fsm->ir_ratio_sw_flag == 0u) {
		return ret;
	}

	if (p_param->ev1 < p_param->ev_l_hold) {
		p_param->ev_l_hold = p_param->ev1;
	}

	if ((p_fsm->tuning_status == 0u) && (exposure_log2 > (p_param->ev1 + p_param->ev_h_hold))) {
		p_fsm->frame_count++;
	} else if ((p_fsm->tuning_status == 1u) && (exposure_log2 < (p_param->ev1 - p_param->ev_l_hold))) {
		p_fsm->frame_count++;
	} else {
		p_fsm->frame_count = 0;
	}

	if (p_param->frame_count < 3u) {
		p_param->frame_count = 3;
	}

	if ((p_fsm->tuning_status == 0u) && (p_fsm->frame_count > p_param->frame_count)) {
		p_fsm->tuning_status = 1;
		p_fsm->frame_count = 0;
		brightness = 100;
		flag = 1;
	} else if ((p_fsm->tuning_status == 1u) && (p_fsm->frame_count > p_param->frame_count)) {
		p_fsm->tuning_status = 0;
		p_fsm->frame_count = 0;
		brightness = 0;
		flag = 1;
	} else {
		flag = 0;
	}

	LOG(LOG_NOTICE, "%s exposre_log2 %d, status %d, frame_count %d, ev1 %d, h_hold %d, l_hold %d", __func__,
	    exposure_log2, p_fsm->tuning_status, p_fsm->frame_count, p_param->ev1, p_param->ev_h_hold, p_param->ev_l_hold);

	// change tuning param
	sensor_fsm_t* p_sensor_fsm = &acamera_isp_ctx_ptr->fsmgr.sensor_fsm;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	sensor_private_t *priv = (sensor_private_t *)(p_sensor_fsm->drv_priv);
	sensor_param_t *param = &priv->param;
	ret = isp_get_isp_flow_id(hw_id, slot_id, &flow_id);
	if ((ret == 0) && (0u != flag) && (HB_NULL != p_fsm->isp_iq_ops) && (HB_NULL != param->isp_sensor_ops)) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		((struct sensor_iq_ops_s *)p_fsm->isp_iq_ops->cops)->p_sensor_iq_change_rgbir_mode(flow_id, p_fsm->tuning_status);
		// change led brightness
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		((struct sensor_isp_ops_s *)param->isp_sensor_ops->cops)->sensor_set_led(flow_id, brightness);
		p_sensor_fsm->reload_calib = 1u;
	}

	return ret;
}

int32_t isp_ir_remove_ratio_ctrl(AWB_fsm_t *p_fsm)
{
	int32_t ret = 0;
	uint32_t flow_id = 0;
	uint32_t hw_id = p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id;
	uint32_t slot_id = p_fsm->p_fsmgr->acamera_isp_ctx_ptr->slot_id;

	// change tuning param
	ret = isp_get_isp_flow_id(hw_id, slot_id, &flow_id);
	if ((ret == 0) && (HB_NULL != p_fsm->isp_iq_ops)) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		((struct sensor_iq_ops_s *)p_fsm->isp_iq_ops->cops)->p_sensor_iq_set_ir_remove_ratio(flow_id,
			p_fsm->ir_ratio_ctrl, p_fsm->ir_ratio_out_id);
	}

	return ret;
}
#endif

/**
 * @NO{S08E01C03I}
 * @brief isp_module_bypass_ctrl
 *
 * @param[in] p_fsm: coms context data
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_09
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void isp_module_bypass_ctrl(cmos_fsm_ptr_t p_fsm)
{
	uint32_t bypass_param_len = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_MODULE_BYPASS_PARAM);
	isp_bypass_param_t *bypass_param = (isp_bypass_param_t *)calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm),
										       CALIBRATION_MODULE_BYPASS_PARAM);

	// ccm
	if (bypass_param_len > 18u) {
		acamera_isp_pipeline_bypass_color_matrix_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
								(uint8_t)bypass_param->bypass_ccm);
	}
	// pf
	if (bypass_param_len > 17u) {
		acamera_isp_pipeline_bypass_pf_correction_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
								(uint8_t)bypass_param->bypass_pf);
	}
	// ca correction
	if (bypass_param_len > 16u) {
		acamera_isp_pipeline_bypass_ca_correction_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
								(uint8_t)bypass_param->bypass_ca_correction);
	}
	// wdr gain
	if (bypass_param_len > 15u) {
		acamera_isp_pipeline_bypass_wdr_gain_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
							   (uint8_t)bypass_param->bypass_wdr_gain);
	}
	// sensor offset wdr
	if (bypass_param_len > 14u) {
		acamera_isp_pipeline_bypass_sensor_offset_wdr_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
								    (uint8_t)bypass_param->bypass_sensor_offset_wdr);
	}
	// cnr
	if (bypass_param_len > 13u) {
		acamera_isp_pipeline_bypass_cnr_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
						      (uint8_t)bypass_param->bypass_cnr);
	}
	// position digital gain
	if (bypass_param_len > 12u) {
		acamera_isp_pipeline_position_digital_gain_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
								 (uint8_t)bypass_param->bypass_position_digital_gain);
	}
	// digital gain iridix
	if (bypass_param_len > 11u) {
		acamera_isp_pipeline_bypass_digital_gain_iridix_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
								      (uint8_t)bypass_param->bypass_digital_gain_iridix);
	}
	// demosaic
	if (bypass_param_len > 10u) {
		acamera_isp_pipeline_bypass_demosaic_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
							   (uint8_t)bypass_param->bypass_demosaic);
	}
	// iridix
	if (bypass_param_len > 9u) {
		acamera_isp_pipeline_bypass_iridix_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
							 (uint8_t)bypass_param->bypass_iridix);
	}
	// mesh_shading
	if (bypass_param_len > 8u) {
		acamera_isp_pipeline_bypass_mesh_shading_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
							       (uint8_t)bypass_param->bypass_mesh_shading);
	}
	// radial_shading
	if (bypass_param_len > 7u) {
		acamera_isp_pipeline_bypass_radial_shading_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
								 (uint8_t)bypass_param->bypass_radial_shading);
	}
	// white_balance
	if (bypass_param_len > 6u) {
		acamera_isp_pipeline_bypass_white_balance_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
								(uint8_t)bypass_param->bypass_white_balance);
	}
	// sinter
	if (bypass_param_len > 5u) {
		acamera_isp_pipeline_bypass_sinter_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
							 (uint8_t)bypass_param->bypass_sinter);
	}
	// fs_channel_switch
	if (bypass_param_len > 4u) {
		acamera_isp_pipeline_bypass_fs_channel_switch_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
								    (uint8_t)bypass_param->bypass_fs_channel_switch);
	}
	// digital_gain
	if (bypass_param_len > 3u) {
		acamera_isp_pipeline_bypass_digital_gain_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
							       (uint8_t)bypass_param->bypass_digital_gain);
	}
	// dpc
	if (bypass_param_len > 2u) {
		acamera_isp_pipeline_bypass_defect_pixel_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base,
							       (uint8_t)bypass_param->bypass_dpc);
	}
	// dp
	if (bypass_param_len > 1u) {
		if (bypass_param->bypass_dp == 0u) {
			acamera_isp_raw_frontend_dp_enable_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 1u);
		} else {
			acamera_isp_raw_frontend_dp_enable_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 0u);
		}
	}
	// ge
	if (bypass_param_len > 0u) {
		if (bypass_param->bypass_ge == 0u) {
			acamera_isp_raw_frontend_ge_enable_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 1u);
		} else {
			acamera_isp_raw_frontend_ge_enable_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 0u);
		}
	}
}

/**
 * @NO{S08E01C03I}
 * @brief isp_module_iridix_param_calib
 *
 * @param[in] p_fsm: iridix context data
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void isp_module_iridix_param_calib(iridix_fsm_t *p_fsm)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);
	const uint32_t ldr_gain_log2 = get_context_param(acamera_isp_ctx_ptr, STATUS_INFO_LDR_GAIN_LOG2_ID_PARAM);
	uint32_t hw_id = p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id;
	uint32_t slot_id = p_fsm->p_fsmgr->acamera_isp_ctx_ptr->slot_id;
	uint32_t flag = 0;
	uint32_t isp_base = acamera_isp_ctx_ptr->settings.isp_base;

	modulation_entry_32_t * ivariance_lut = (modulation_entry_32_t *)calib_mgr_mod32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm),
			CALIBRATION_IRIDIX_IVARIANCE);
	uint32_t ivariance_lut_len = calib_mgr_lut_cols(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_IVARIANCE);

	modulation_entry_32_t * luma_slope_lut = (modulation_entry_32_t *)calib_mgr_mod32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm),
			CALIBRATION_IRIDIX_LUMA_SLOPE);
	uint32_t luma_slope_lut_len = calib_mgr_lut_cols(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_LUMA_SLOPE);

	modulation_entry_32_t * luma_th_lut = (modulation_entry_32_t *)calib_mgr_mod32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm),
			CALIBRATION_IRIDIX_LUMA_TH);
	uint32_t luma_th_lut_len = calib_mgr_lut_cols(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_LUMA_TH);

	if ((HB_NULL != ivariance_lut) && (0u != ivariance_lut_len)) {
		flag += 1u;
		p_fsm->iridix_ivariance = calc_modulation_u32(ldr_gain_log2, ivariance_lut, ivariance_lut_len);
		acamera_isp_iridix_ivariance_write(isp_base, (uint8_t)p_fsm->iridix_ivariance);
	}

	if ((HB_NULL != luma_slope_lut) && (0u != luma_slope_lut_len)) {
		flag += (1u << 1);
		p_fsm->iridix_luma_slope = calc_modulation_u32(ldr_gain_log2, luma_slope_lut, luma_slope_lut_len);
		acamera_isp_iridix_luma_slope_write(isp_base, (uint16_t)p_fsm->iridix_luma_slope);
	}

	if ((HB_NULL != luma_th_lut) && (0u != luma_th_lut_len)) {
		flag += (1u << 2);
		p_fsm->iridix_luma_th = calc_modulation_u32(ldr_gain_log2, luma_th_lut, luma_th_lut_len);
		acamera_isp_iridix_luma_th_write(isp_base, p_fsm->iridix_luma_th);
	}
	LOG(LOG_DEBUG, "[hw%d][slot%d] flag %d, ldr_gain %d, ivariance %d, luma_slope %d, luma_th %d.", hw_id, slot_id, flag,
			ldr_gain_log2, p_fsm->iridix_ivariance, p_fsm->iridix_luma_slope, p_fsm->iridix_luma_th);
}


/**
 * @NO{S08E01C03I}
 * @brief isp_combine_sensor_ae_ctrl
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @param[in] flow_id
 * @param[in] update
 * @param[in] effect
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_combine_sensor_ae_ctrl(uint32_t hw_id, uint32_t slot_id, uint32_t flow_id, struct sensor_priv_old *update, uint32_t effect)
{
	uint32_t m_hw_id = 0;
	uint32_t m_slot_id = 0;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	m_hw_id = acamera_isp_ctx_ptr->isp_combine.bind_channel.bind_hw_id;
	m_slot_id = acamera_isp_ctx_ptr->isp_combine.bind_channel.bind_slot_id;

	uint32_t len = calib_mgr_lut_len(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_COMBINE_CTRL);
	isp_combine_ctrl_t *combine = (isp_combine_ctrl_t *)calib_mgr_u32_lut_get(acamera_isp_ctx_ptr->calib_mgr_data,
									CALIBRATION_COMBINE_CTRL);

	if (len < (uint32_t)sizeof(isp_combine_ctrl_t)/(uint32_t)sizeof(uint32_t)) {
		return -1;
	}

	// slave share
	if ((acamera_isp_ctx_ptr->isp_combine.isp_channel_mode == ISP_CHANNEL_MODE_SLAVE) &&
		(combine->sensor_ctrl_ae_share_enable != 0u)) {
		return 0;
	}

	// master share
	if (acamera_isp_ctx_ptr->isp_combine.isp_channel_mode == ISP_CHANNEL_MODE_MASTER) {
		acamera_isp_ctx_ptr_t m_acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(m_hw_id, m_slot_id);
		if ((combine->sensor_ctrl_ae_share_enable == 0u) || (m_acamera_isp_ctx_ptr == NULL)) {
			return -1;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		sensor_private_t *priv = m_acamera_isp_ctx_ptr->fsmgr.sensor_fsm.drv_priv;
		sensor_param_t *param = &priv->param;
		uint32_t m_flow_id = priv->param.flow_id;

		if ((HB_NULL != param->isp_sensor_ops) && (0u != param->param_enable)) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
			((struct sensor_isp_ops_s *)param->isp_sensor_ops->cops)->sensor_update(m_flow_id, update, 0);
			LOG(LOG_DEBUG, "[hw%d][slot%d][flow%d] ae share to [hw%d][slot%d][flow%d].", hw_id, slot_id, flow_id,
				m_hw_id, m_slot_id, m_flow_id);
		}
	}

	return -1;
}

/**
 * @NO{S08E01C03I}
 * @brief isp_combine_sensor_awb_ctrl
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @param[in] flow_id
 * @param[in] gain
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_combine_sensor_awb_ctrl(uint32_t hw_id, uint32_t slot_id, uint32_t flow_id, uint32_t gain[5])
{
	uint32_t m_hw_id = 0;
	uint32_t m_slot_id = 0;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	m_hw_id = acamera_isp_ctx_ptr->isp_combine.bind_channel.bind_hw_id;
	m_slot_id = acamera_isp_ctx_ptr->isp_combine.bind_channel.bind_slot_id;

	uint32_t len = calib_mgr_lut_len(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_COMBINE_CTRL);
	isp_combine_ctrl_t *combine = (isp_combine_ctrl_t *)calib_mgr_u32_lut_get(acamera_isp_ctx_ptr->calib_mgr_data,
									CALIBRATION_COMBINE_CTRL);

	if (len < (uint32_t)sizeof(isp_combine_ctrl_t)/(uint32_t)sizeof(uint32_t)) {
		return -1;
	}

	// slave share
	if ((acamera_isp_ctx_ptr->isp_combine.isp_channel_mode == ISP_CHANNEL_MODE_SLAVE) &&
		(combine->sensor_ctrl_awb_share_enable != 0u)) {
		return 0;
	}

	// master share
	if (acamera_isp_ctx_ptr->isp_combine.isp_channel_mode == ISP_CHANNEL_MODE_MASTER) {
		acamera_isp_ctx_ptr_t m_acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(m_hw_id, m_slot_id);
		if ((combine->sensor_ctrl_awb_share_enable == 0u) || (m_acamera_isp_ctx_ptr == NULL)) {
			return -1;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		sensor_private_t *priv = m_acamera_isp_ctx_ptr->fsmgr.sensor_fsm.drv_priv;
		sensor_param_t *param = &priv->param;
		uint32_t m_flow_id = priv->param.flow_id;

		if ((HB_NULL != param->isp_sensor_ops) && (0u != param->param_enable)) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
			((struct sensor_isp_ops_s *)param->isp_sensor_ops->cops)->sensor_awb_para(m_flow_id, gain[0], gain[3], gain[1], gain[2], gain[4]);
			LOG(LOG_DEBUG, "[hw%d][slot%d][flow%d] awb share to [hw%d][slot%d][flow%d].", hw_id, slot_id, flow_id,
				m_hw_id, m_slot_id, m_flow_id);
		}
	}

	return -1;
}

#define ISP_PIC_DEBUG  0
void isp_reg_show(uint32_t hw_id, uint32_t slot_id, uint32_t reg_addr)
{
#if ISP_PIC_DEBUG
	uint32_t data = 0;
	uint32_t addr = 0;
	uint32_t i = 0;

	LOG(LOG_ERR, "[hw%d][slot%d] reg start", hw_id, slot_id);
	LOG(LOG_ERR, "iridix dgain reg", hw_id, slot_id);
	addr = 0xe3a8;
	for (i = 0; i < 2; i++) {
		data = system_isp_read_32(reg_addr + addr);
		LOG(LOG_ERR, "addr:0x%x, data:0x%x", addr, data);
		addr += 4;
	}
	LOG(LOG_ERR, "iridix reg", hw_id, slot_id);
	addr = 0xe440;
	for (i = 0; i < 16; i++) {
		data = system_isp_read_32(reg_addr + addr);
		LOG(LOG_ERR, "addr:0x%x, data:0x%x", addr, data);
		addr += 4;
	}
	LOG(LOG_ERR, "[hw%d][slot%d] reg end", hw_id, slot_id);
#endif
}

/**
 * @NO{S08E01C03I}
 * @brief check and clear flag
 *
 * @param[in] hw_id: hardware id
 * @param[in] slot_id: slot id
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_calib_flag_check_clear(uint32_t hw_id, uint32_t slot_id, uint32_t id)
{
	int32_t ret = -1;

	if ((hw_id >= ISP_IP_MAX) || (slot_id >= FIRMWARE_SENSOR_NUMBER) || (id >= CALIBRATION_TOTAL_SIZE)) {
		LOG(LOG_ERR, "[hw%d][fw%d][id%d] input info is err.", hw_id, slot_id, id);
		return -1;
	}

	if (0u != isp_reload_calib_flag[hw_id][slot_id][id]) {
		isp_reload_calib_flag[hw_id][slot_id][id] = 0;
		ret = 0;
		LOG(LOG_DEBUG, "[hw%d][fw%d] calibration[%d] reload success.", hw_id, slot_id, id);
	}

	return ret;
}

/**
 * @NO{S08E01C03I}
 * @brief check and clear flag
 *
 * @param[in] hw_id: hardware id
 * @param[in] slot_id: slot id
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void isp_calib_flag_set(uint32_t hw_id, uint32_t slot_id, uint32_t id)
{
	if ((hw_id >= ISP_IP_MAX) || (slot_id >= FIRMWARE_SENSOR_NUMBER) || (id >= CALIBRATION_TOTAL_SIZE)) {
		LOG(LOG_ERR, "[hw%d][fw%d][id%d] input info is err.", hw_id, slot_id, id);
		return;
	}

	isp_reload_calib_flag[hw_id][slot_id][id] = 1;
}

/**
 * @NO{S08E01C03I}
 * @brief init calib flag
 *
 * @param[in] hw_id: hardware id
 * @param[in] slot_id: slot id
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_calib_flag_init(uint32_t hw_id, uint32_t slot_id)
{
	int32_t ret = 0;
	uint32_t id = 0;

	if ((hw_id >= ISP_IP_MAX) || (slot_id >= FIRMWARE_SENSOR_NUMBER)) {
		LOG(LOG_ERR, "[hw%d][fw%d] input info is err.", hw_id, slot_id);
		return -1;
	}

	for (id = 0; id < CALIBRATION_TOTAL_SIZE; id++) {
		isp_reload_calib_flag[hw_id][slot_id][id] = 1;
	}
	return ret;
}

#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
void isp_calib_reload_all(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr)
{
	acamera_fsmgr_t *p_fsmgr = &acamera_isp_ctx_ptr->fsmgr;
	if (p_fsmgr->sensor_fsm.reload_calib == 1u) {
		// reload calib from iq to isp
		acamera_calib_mgr_clear_flag(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
		// reload calib from isp to cdma
		(void)isp_calib_flag_init(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
		acamera_fsmgr_raise_event(&acamera_isp_ctx_ptr->fsmgr, event_id_fsm_reload_calibration);
		// update sbuf
		sbuf_reload(&p_fsmgr->sbuf_fsm);
		// notify 2a updata calib
		ctrl_channel_handle_api_event(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id,
				CMD_IF_MODE_PASSIVE, API_EVENT_ID_CONFIG);
		p_fsmgr->sensor_fsm.reload_calib = 0u;
	}
	return;
}
#endif

/**
 * @NO{S08E01C03U}
 * @brief isp_sensor_iq_change_rgbir_mode
 *
 * @param[in] flow_id
 * @param[in] mode
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_sensor_iq_change_rgbir_mode(uint32_t flow_id, color_mode_t mode)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_IQ_CHANGE_RGBIR_MODE))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_IQ_CHANGE_RGBIR_MODE));
		LOG(LOG_ERR, "[flow%d] func %s is not register", flow_id, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief isp_sensor_iq_get_calib_data
 *
 * @param[in] flow_id
 * @param[in] lut
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_sensor_iq_get_calib_data(uint32_t flow_id, uint32_t index, calib_table *lut)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_IQ_GET_CALIB_DATA))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_IQ_GET_CALIB_DATA));
		LOG(LOG_ERR, "[flow%d] func %s is not register", flow_id, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief isp_sensor_iq_api_calib
 *
 * @param[in] flow_id
 * @param[in] id
 * @param[in] direction
 * @param[in] data
 * @param[in] data_size
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_sensor_iq_api_calib(uint32_t flow_id, uint32_t id, uint32_t direction, void *data, uint32_t data_size)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_IQ_API_CALIB))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_IQ_API_CALIB));
		LOG(LOG_ERR, "[flow%d] func %s is not register", flow_id, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief isp_sensor_iq_calib_name
 *
 * @param[in] flow_id
 * @param[in] name
 * @param[in] size
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_sensor_iq_calib_name(uint32_t flow_id, char *name, uint32_t size)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_IQ_GET_CALIB_NAME))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_IQ_GET_CALIB_NAME));
		LOG(LOG_ERR, "[flow%d] func %s is not register", flow_id, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief isp_sensor_iq_set_ir_remove_ratio
 *
 * @param[in] flow_id
 * @param[in] flag
 * @param[in] ratio_id
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_sensor_iq_set_ir_remove_ratio(uint32_t flow_id, uint32_t flag, uint32_t ratio_id)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_IQ_SET_IR_REMOVE_RATION))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_IQ_SET_IR_REMOVE_RATION));
		LOG(LOG_ERR, "[flow%d] func %s is not register", flow_id, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief isp_sensor_iq_set_fireware_status
 *
 * @param[in] flow_id
 * @param[in] status
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_sensor_iq_set_fireware_status(uint32_t flow_id, uint32_t status)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_IQ_SET_FIREWARE_STSTUS))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_IQ_SET_FIREWARE_STSTUS));
		LOG(LOG_ERR, "[flow%d] func %s is not register", flow_id, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief isp_sensor_alloc_analog_gain
 *
 * @param[in] flow_id
 * @param[in] gain_ptr
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_sensor_alloc_analog_gain(uint32_t chn, int32_t *gain_ptr)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_SENSOR_ALLOC_AGAIN))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_SENSOR_ALLOC_AGAIN));
		LOG(LOG_ERR, "[flow%d] func %s is not register", chn, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief isp_sensor_alloc_digital_gain
 *
 * @param[in] chn
 * @param[in] gain_ptr
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_sensor_alloc_digital_gain(uint32_t chn, int32_t *gain_ptr)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_SENSOR_ALLCO_DGAIN))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_SENSOR_ALLCO_DGAIN));
		LOG(LOG_ERR, "[flow%d] func %s is not register", chn, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief isp_sensor_alloc_integration_time
 *
 * @param[in] chn
 * @param[in] line_ptr
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_sensor_alloc_integration_time(uint32_t chn, uint32_t *line_ptr)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_SENSOR_ALLOC_LINE))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_SENSOR_ALLOC_LINE));
		LOG(LOG_ERR, "[flow%d] func %s is not register", chn, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief isp_sensor_update
 *
 * @param[in] chn
 * @param[in] updata
 * @param[in] effect
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_sensor_update(uint32_t chn, struct sensor_priv_old *updata, int32_t effect)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_SENSOR_UPDATE_PARA))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_SENSOR_UPDATE_PARA));
		LOG(LOG_ERR, "[flow%d] func %s is not register", chn, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief isp_sensor_read_register
 *
 * @param[in] chn
 * @param[in] address
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t isp_sensor_read_register(uint32_t chn, uint32_t address)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_SENSOR_READ_REG))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_SENSOR_READ_REG));
		LOG(LOG_ERR, "[flow%d] func %s is not register", chn, __func__);
	}
	return 0;
}

/**
 * @NO{S08E01C03U}
 * @brief isp_sensor_write_register
 *
 * @param[in] chn
 * @param[in] address
 * @param[in] data
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_sensor_write_register(uint32_t chn, uint32_t address, uint32_t data)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_SENSOR_WRITE_REG))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_SENSOR_WRITE_REG));
		LOG(LOG_ERR, "[flow%d] func %s is not register", chn, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief isp_sensor_get_para
 *
 * @param[in] chn
 * @param[in] user_para
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_sensor_get_para(uint32_t chn, struct _setting_param_t *user_para)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_SENSOR_GET_PARA))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_SENSOR_GET_PARA));
		LOG(LOG_ERR, "[flow%d] func %s is not register", chn, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief isp_sensor_awb_para
 *
 * @param[in] chn
 * @param[in] rgain
 * @param[in] bgain
 * @param[in] grgain
 * @param[in] gbgain
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_sensor_awb_para(uint32_t chn, uint32_t rgain, uint32_t bgain,
				   uint32_t grgain, uint32_t gbgain, uint32_t temper)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_SENSOR_AWB_PARA))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_SENSOR_AWB_PARA));
		LOG(LOG_ERR, "[flow%d] func %s is not register", chn, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief act_ynr_set_device_noise_reduction_parameter
 *
 * @param[in] flow_id
 * @param[in] slave_mode
 * @param[in] data
 * @param[in] m_choose
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t act_ynr_set_device_noise_reduction_parameter(uint32_t flow_id, uint32_t slave_mode,
							    struct hobot_ynr_channel_config_data *data, uint32_t m_choose)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_YNR_SET_PARAM))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_YNR_SET_PARAM));
		LOG(LOG_ERR, "[flow%d] func %s is not register", flow_id, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief act_hobot_ynr_tool_read32_register
 *
 * @param[in] flow_id
 * @param[in] slave_mode
 * @param[in] offset
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t act_hobot_ynr_tool_read32_register(uint32_t flow_id, uint32_t slave_mode, uint32_t offset)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_YNR_READ_REG))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_YNR_READ_REG));
		LOG(LOG_ERR, "[flow%d] func %s is not register", flow_id, __func__);
	}
	return 0;
}

/**
 * @NO{S08E01C03U}
 * @brief act_hobot_ynr_tool_write32_register
 *
 * @param[in] flow_id
 * @param[in] slave_mode
 * @param[in] offset
 * @param[in] value
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void act_hobot_ynr_tool_write32_register(uint32_t flow_id, uint32_t slave_mode, uint32_t offset, uint32_t value)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_YNR_WRITE_REG))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_YNR_WRITE_REG));
		LOG(LOG_ERR, "[flow%d] func %s is not register", flow_id, __func__);
	}
	return;
}

/**
 * @NO{S08E01C03U}
 * @brief act_ynr_set_reference_frame_deviation_range
 *
 * @param[in] flow_id
 * @param[in] slave_mode
 * @param[in] value
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t act_ynr_set_reference_frame_deviation_range(uint32_t flow_id, uint32_t slave_mode, uint32_t value)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_YNR_SET_FRAME_RANGE))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_YNR_SET_FRAME_RANGE));
		LOG(LOG_ERR, "[flow%d] func %s is not register", flow_id, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief act_ynr_get_status
 *
 * @param[in] flow_id
 * @param[in] slave_mode
 * @param[in] value
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t act_ynr_get_status(uint32_t flow_id, uint32_t slave_mode)
{
	LOG(LOG_ERR, "[flow%d] func %s is not register", flow_id, __func__);
	return 0;
}

/**
 * @NO{S08E01C03U}
 * @brief act_cim_isp_update_calib_param
 *
 * @param[in] flow_id
 * @param[in] module_type
 * @param[in] param
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t act_cim_isp_update_calib_param(uint32_t flow_id, uint32_t module_type, void *param)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_CIM_UPDATE_CALIB))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_CIM_UPDATE_CALIB));
		LOG(LOG_ERR, "[flow%d] func %s is not register", flow_id, __func__);
	}
	return -1;
}

/**
 * @NO{S08E01C03U}
 * @brief act_cim_isp_write_reg
 *
 * @param[in] flow_id
 * @param[in] offset
 * @param[in] value
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void act_cim_isp_write_reg(uint32_t flow_id, uint32_t offset, uint32_t *value)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_CIM_WRITE_REG))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_CIM_WRITE_REG));
		LOG(LOG_ERR, "[flow%d] func %s is not register", flow_id, __func__);
	}
	return;
}

/**
 * @NO{S08E01C03U}
 * @brief act_cim_isp_read_reg
 *
 * @param[in] flow_id
 * @param[in] offset
 * @param[in] value
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t act_cim_isp_read_reg(uint32_t flow_id, uint32_t offset, uint32_t *value)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_CIM_READ_REG))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_CIM_READ_REG));
		LOG(LOG_ERR, "[flow%d] func %s is not register", flow_id, __func__);
	}
	return 0;
}

/**
 * @NO{S08E01C03U}
 * @brief act_cim_get_frame_id
 *
 * @param[in] vnode
 * @param[in] frameid
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void act_cim_get_frame_id(struct vio_node *vnode, struct frame_id_desc *frameid)
{
	if (0u == (isp_module_ops_log_flag & (1u << OPS_CIM_GET_FRAME_ID))) {
		isp_module_ops_log_flag = (isp_module_ops_log_flag | (1u << OPS_CIM_GET_FRAME_ID));
		LOG(LOG_ERR, "func %s is not register", __func__);
	}
}

/**
 * @NO{S08E01C03I}
 * @brief isp_module_init_ops
 *
 * @param[in] void
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void isp_module_init_ops(void)
{
	static struct sensor_iq_ops_s isp_sensor_iq_cops = {
		.p_sensor_iq_calib_name = isp_sensor_iq_calib_name,
		.p_sensor_iq_change_rgbir_mode = isp_sensor_iq_change_rgbir_mode,
		.p_sensor_iq_get_calib_data = isp_sensor_iq_get_calib_data,
		.p_sensor_iq_api_calib = isp_sensor_iq_api_calib,
		.p_sensor_iq_set_ir_remove_ratio = isp_sensor_iq_set_ir_remove_ratio,
		.p_sensor_iq_set_fireware_status = isp_sensor_iq_set_fireware_status,
		.end_magic = (uint32_t)VIN_IQ_SUB_OPS_END_MAGIC((uint32_t)COPS_6)
	};

	static struct ynr_interface_ops ynr_interface_cops = {
		.hobot_ynr_set_device_noise_reduction_parameter = act_ynr_set_device_noise_reduction_parameter,
		.hobot_ynr_set_reference_frame_deviation_range = act_ynr_set_reference_frame_deviation_range,
		.hobot_ynr_tool_read32_register = act_hobot_ynr_tool_read32_register,
		.hobot_ynr_tool_write32_register = act_hobot_ynr_tool_write32_register,
		.hobot_ynr_get_status = act_ynr_get_status
	};

	static struct cim_interface_ops cim_interface_cops = {
		.get_frame_id = act_cim_get_frame_id,
		.cim_isp_write_reg = act_cim_isp_write_reg,
		.cim_isp_read_reg = act_cim_isp_read_reg,
		.cim_isp_update_calib_param = act_cim_isp_update_calib_param,
	};

	static struct sensor_isp_ops_s isp_sensor_common_ops = {
		.sensor_alloc_analog_gain = isp_sensor_alloc_analog_gain,
		.sensor_alloc_digital_gain = isp_sensor_alloc_digital_gain,
		.sensor_alloc_integration_time = isp_sensor_alloc_integration_time,
		.sensor_update = isp_sensor_update,
		.read_register = isp_sensor_read_register,
		.write_register = isp_sensor_write_register,
		.sensor_get_para = isp_sensor_get_para,
		.sensor_awb_para = isp_sensor_awb_para,
		.end_magic = SENSOR_OPS_END_MAGIC,
	};

	if (isp_iq_cb_ops == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		isp_iq_cb_ops = vio_get_callback_ops(&isp_sensor_iq_cops, VIN_MODULE, COPS_6);
	}
	if (isp_sensor_cb_ops == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		isp_sensor_cb_ops = vio_get_callback_ops(&isp_sensor_common_ops, VIN_MODULE, COPS_4);
	}
	if (isp_ynr_cb_ops == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		isp_ynr_cb_ops = vio_get_callback_ops(&ynr_interface_cops, YNR_MODULE, COPS_0);
	}
	if (isp_cim_cb_ops == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		isp_cim_cb_ops = vio_get_callback_ops(&cim_interface_cops, VIN_MODULE, COPS_0);
	}
}

/**
 * @NO{S08E01C03I}
 * @brief isp_module_deinit_ops
 *
 * @param[in] void
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void isp_module_deinit_ops(void)
{
	isp_iq_cb_ops = NULL;
	isp_sensor_cb_ops = NULL;
	isp_ynr_cb_ops = NULL;
	isp_cim_cb_ops = NULL;
}

/**
 * @NO{S08E01C03I}
 * @brief isp_module_sensor_func_ops
 *
 * @param[in] void
 *
 * @retval isp_sensor_cb_ops
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
struct vio_callback_ops *isp_module_sensor_func_ops(void)
{
	return isp_sensor_cb_ops;
}

/**
 * @NO{S08E01C03I}
 * @brief isp_module_iq_func_ops
 *
 * @param[in] void
 *
 * @retval vio_callback_ops
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
struct vio_callback_ops *isp_module_iq_func_ops(void)
{
	isp_module_ops_log_flag = 0;
	return isp_iq_cb_ops;
}

/**
 * @NO{S08E01C03I}
 * @brief isp_module_ynr_func_ops
 *
 * @param[in] void
 *
 * @retval vio_callback_ops
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
struct vio_callback_ops *isp_module_ynr_func_ops(void)
{
	return isp_ynr_cb_ops;
}

/**
 * @NO{S08E01C03I}
 * @brief isp_module_cim_func_ops
 *
 * @param[in] void
 *
 * @retval vio_callback_ops
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
struct vio_callback_ops *isp_module_cim_func_ops(void)
{
	return isp_cim_cb_ops;
}
