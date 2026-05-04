/**
 * @file iq_ctrl.c
 *
 * @NO{S10E02C09}
 * @ASIL{B}
 */

#define osdev_pre	"[IQ]"
#ifdef __linux__
#include <asm/io.h>
#include "linux/string.h"
#endif
#include "iq_ctrl.h"
#include "sensor_iq_math.h"
#include "iq_ctrl_ops.h"
#include "hobot_sensor_ops.h"
#include "camera_subdev.h"

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
extern sensor_iq_ctx_t *calib_param_ctx;
#endif
static struct vio_callback_ops *ynr_ops;
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static struct vio_callback_ops *cim_ops;

// inter
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void sensor_iq_update_ae_param(sensor_iq_ctx_ptr_t p_ictx, uint32_t line, uint32_t again, uint32_t dgain,
				      uint32_t isp_dgain)
{
	uint32_t flag = 0u;
	uint32_t use_id = 0u;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	if (p_ictx->ae_param.line != line) {
		p_ictx->ae_param.line = line;
		flag |= 1u;
	}

	if (p_ictx->ae_param.again != again) {
		p_ictx->ae_param.again = again;
		flag |= 1u << 1u;
	}

	if (p_ictx->ae_param.dgain != dgain) {
		p_ictx->ae_param.dgain = dgain;
		flag |= 1u << 2u;
	}

	if (p_ictx->ae_param.isp_dgain != isp_dgain) {
		p_ictx->ae_param.isp_dgain = isp_dgain;
		flag |= 1u << 3u;
	}

	// update param
	if (p_ictx->update_all_flag != 0u) {
		use_id = p_ictx->calib_sw_mode;
		if ((use_id >= (uint32_t)IQ_CALIBRATION_MAX_ID) || (use_id >= p_ictx->calib.total_calib)) {
			sen_debug(dev, "[S%d] set calibration use_id %d is not support.\n", p_ictx->flow_id, use_id);
		} else {
			p_ictx->calib.used_id = use_id;
			flag |= 1u << 4u;
		}
	}

	if (flag) {
		sen_debug(dev, "[S%d] request update 0x%x.\n", p_ictx->flow_id, flag);
		sen_debug(dev, "[S%d] again %d, dgain %d, isp_dgain %d.\n", p_ictx->flow_id, p_ictx->ae_param.again,
				p_ictx->ae_param.dgain, p_ictx->ae_param.isp_dgain);
		p_ictx->update_dynamic_flag = 1u;
	}
}

static inline calib_table *iq_calib_lookup_get(IQCameraCalibrations *entry, uint32_t idx)
{
	if (idx < IQ_CALIBRATION_TOTAL_SIZE) {
		return ((entry != NULL) ? (&entry->lut[idx]) : NULL);
	} else {
		return NULL;
	}
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t iq_calib_lut_read(IQCameraCalibrations *entry, void *data, uint32_t data_size, uint32_t idx)
{
	uint32_t lut_size = 0;
	calib_table *lut = iq_calib_lookup_get(entry, idx);

	if (lut == NULL || lut->ptr == NULL || data == NULL) {
		sen_err(NULL, "get calibration[%d] is not support.\n", idx);
		return 0;
	}

	lut_size = (uint32_t)lut->cols * (uint32_t)lut->rows * (uint32_t)lut->width;

	if (data_size != lut_size) {
		sen_err(NULL, "get calibration size is lut_size %d, data size %d.\n", lut_size, data_size);
		return 0;
	}

	memcpy(data, lut->ptr, lut_size);

	return lut_size;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t iq_calib_lut_write(IQCameraCalibrations *entry, const void *data, uint32_t data_size, uint32_t idx)
{
	uint32_t lut_size = 0;
	calib_table *lut = iq_calib_lookup_get(entry, idx);

	if (lut == NULL || lut->ptr == NULL || data == NULL) {
		sen_err(NULL, "set calibration[%d] is not support.\n", idx);
		return 0;
	}

	lut_size = (uint32_t)lut->cols * (uint32_t)lut->rows * (uint32_t)lut->width;

	if (data_size != lut_size) {
		sen_err(NULL, "set calibration[%d] size is lut_size %d, data size %d.\n", idx, lut_size, data_size);
		return 0;
	}

	memcpy((void *)lut->ptr, data, lut_size);

	return lut_size;
}

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t sensor_iq_calibration_update(sensor_iq_ctx_ptr_t p_ictx, uint32_t id, uint32_t direction, void *data,
					    uint32_t data_size)
{
	int32_t ret = HB_IQ_SUCCESS;
	uint32_t use_id = 0;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	if (p_ictx->calib.initialized == 0u) {
		sen_err(dev, "[S%d] calibration is not init.\n", p_ictx->flow_id);
		return -HB_IQ_FAILURE;
	}

	use_id = p_ictx->calib.used_id;
	if ((use_id >= (uint32_t)IQ_CALIBRATION_MAX_ID) || (use_id >= p_ictx->calib.total_calib)) {
		sen_err(dev, "[S%d]calibration id %d is error, max is %d.\n", p_ictx->flow_id, use_id, p_ictx->calib.total_calib);
		return -HB_IQ_FAILURE;
	}

	if (direction == HB_IQ_COMMAND_GET) {
		if (data_size == iq_calib_lut_read(&p_ictx->calib.param[use_id], data, data_size, id)) {
			ret = HB_IQ_SUCCESS;
		} else {
			sen_err(dev, "[S%d] sensor iq read lut failed.\n", p_ictx->flow_id);
			ret = -HB_IQ_FAILURE;
		}
	} else if (direction == HB_IQ_COMMAND_SET) {
		if (data_size == iq_calib_lut_write(&p_ictx->calib.param[use_id], data, data_size, id)) {
			ret = HB_IQ_SUCCESS;
		} else {
			sen_err(dev, "[S%d] sensor iq write lut failed.\n", p_ictx->flow_id);
			ret = -HB_IQ_FAILURE;
		}
	} else {
		sen_err(dev, "[S%d] direction is error.\n", p_ictx->flow_id);
		ret = -HB_IQ_NOT_SUPPORTED;
	}

	return ret;
}

static inline uint32_t iq_calib_lut_rows(IQCameraCalibrations *entry, uint32_t idx)
{
	uint32_t size = 0;

	calib_table *lut = iq_calib_lookup_get(entry, idx);
	if (lut != NULL) {
		size = (uint32_t)lut->rows;
	}

	return size;
}

static inline uint32_t iq_calib_lut_cols(IQCameraCalibrations *entry, uint32_t idx)
{
	uint32_t size = 0;

	calib_table *lut = iq_calib_lookup_get(entry, idx);
	if (lut != NULL) {
		size = (uint32_t)lut->cols;
	}

	return size;
}

static inline uint32_t iq_calib_lut_len(IQCameraCalibrations *entry, uint32_t idx)
{
	uint32_t size = 0;

	calib_table *lut = iq_calib_lookup_get(entry, idx);
	if (lut != NULL) {
		size = (uint32_t)lut->rows * (uint32_t)lut->cols;
	}

	return size;
}

static inline uint32_t iq_calib_lut_width(IQCameraCalibrations *entry, uint32_t idx)
{
	uint32_t size = 0;

	calib_table *lut = iq_calib_lookup_get(entry, idx);
	if (lut != NULL) {
		size = (uint32_t)lut->width;
	}

	return size;
}

static inline uint32_t iq_calib_lut_size(IQCameraCalibrations *entry, uint32_t idx)
{
	uint32_t size = 0;

	calib_table *lut = iq_calib_lookup_get(entry, idx);
	if (lut != NULL) {
		size = (uint32_t)lut->rows * (uint32_t)lut->cols * (uint32_t)lut->width;
	}

	return size;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static inline void *sensor_iq_get_calib_data(sensor_iq_ctx_ptr_t p_ictx, uint32_t idx, uint32_t *rows, uint32_t *cols,
					     uint32_t *width)
{
	void *ptr = NULL;
	uint32_t use_id = 0;
	calib_table *lut = NULL;
	struct os_dev *dev = NULL;

	dev = sensor_osdev_get(p_ictx->flow_id);

	if (p_ictx->calib.initialized == (uint32_t)0) {
		sen_debug(dev, "[S%d] calibration is not init.\n", p_ictx->flow_id);
		return NULL;
	}

	use_id = p_ictx->calib.used_id;
	sen_debug(dev, "[S%d] calib use_id is %d.\n", p_ictx->flow_id, use_id);
	if ((use_id >= (uint32_t)IQ_CALIBRATION_MAX_ID) || (use_id >= p_ictx->calib.total_calib)) {
		sen_err(dev, "[S%d] use_id[%d] is error.\n", p_ictx->flow_id, use_id);
		return NULL;
	}

	lut = iq_calib_lookup_get(&p_ictx->calib.param[use_id], idx);
	if (lut != NULL) {
		ptr = lut->ptr;
	}

	*rows = iq_calib_lut_rows(&p_ictx->calib.param[use_id], idx);
	*cols = iq_calib_lut_cols(&p_ictx->calib.param[use_id], idx);
	*width = iq_calib_lut_width(&p_ictx->calib.param[use_id], idx);

	return ptr;
}

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
sensor_iq_ctx_ptr_t sensor_iq_get_ctx(uint32_t flow_id)
{
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	static sensor_iq_ctx_t calib_param_ctx[SENSOR_IQ_MAX_CTX_NUM];
#endif
	struct os_dev *dev = sensor_osdev_get(flow_id);

	if (flow_id >= SENSOR_IQ_MAX_CTX_NUM) {
		sen_err(dev, "[S%d] is max than %d.\n", flow_id, SENSOR_IQ_MAX_CTX_NUM);
		return NULL;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (calib_param_ctx != NULL && flow_id < sensor_global()->sen_num)
		return &calib_param_ctx[flow_id];
	else
		return NULL;
#else
	return &calib_param_ctx[flow_id];
#endif
}

// check calibration param right or not
static int32_t sensor_iq_tuning_param_check(sensor_iq_ctx_ptr_t p_ictx)
{
	int32_t ret = HB_IQ_SUCCESS;

	// check tuning param

	return ret;
}

//-----------------calc 2dnr param
#define DNR_Y_SIGMA_NUM (32u)
#define DNR_UV_SIGMA_NUM (16u)

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void sensor_iq_calc_2dnr_multi_lut(uint32_t x, uint32_t len, uint32_t *gain, uint32_t size, uint32_t *i_lut,
					  uint32_t *o_lut)
{
	uint32_t alpha = 0;
	uint32_t temp = 0;
	uint32_t j = 0;
	uint32_t g_i = 0;

	if (x <= gain[0u]) {
		x = gain[0u];
		g_i = 1;
	} else if (x >= gain[len - 1u]) {
		x = gain[len - 1u];
		g_i = len - 1u;
	} else {
		// find g_i
		for (g_i = 1; g_i < len; ++g_i) {
			if (x < gain[g_i]) {
				break;
			}
		}
	}

	// get o_lut data
	for (j = 0; j < size; j++) {
		if (gain[g_i] >= gain[g_i - 1u]) {
			alpha = ((x - gain[g_i - 1u]) * 256u) / (gain[g_i] - gain[g_i - 1u]);
			temp = (i_lut[g_i * size + j] * alpha + i_lut[(g_i - 1u) * size + j] * (256u - alpha)) >> 8u;
			o_lut[j] = temp;
		} else {
			o_lut[j] = 255u;
		}
		sen_debug(NULL, "len %d, gain_total %d, alpha %d, id[%d]-i[%d]: i_x[%d], i_x[%d], o_y1[%d], o_y2[%d], y %d.\n",
			 len, x, alpha, j, g_i, gain[g_i - 1u], gain[g_i], i_lut[(g_i - 1u) * size + j],
			 i_lut[g_i * size + j], o_lut[j]);
	}
}

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void sensor_iq_calc_2dnr_y_lut_multi_lut(uint32_t x, uint32_t len, uint32_t *gain, uint32_t size, uint32_t *i_lut,
					  uint32_t *o_lut, const uint32_t *i_data, uint32_t *o_slope)
{
	uint32_t temp = 0;
	uint32_t j = 0;

	sensor_iq_calc_2dnr_multi_lut(x, len, gain, size, i_lut, o_lut);

	// get o_slope data
	for (j = 0; j < size - 1u; j++) {
		if (i_data[j + 1u] >= i_data[j]) {
			if (o_lut[j + 1u] >= o_lut[j]) {
				temp = ((o_lut[j + 1u] - o_lut[j]) << 8u) / (i_data[j + 1u] - i_data[j]);
				o_slope[j] = temp;
			} else {
				temp = ((o_lut[j] - o_lut[j + 1u]) << 8u) / (i_data[j + 1u] - i_data[j]);
				o_slope[j] = temp  + (1u << 13u); // s_5_8
			}
		} else {
			o_slope[j] = 0u;
		}
		sen_debug(NULL, "id[%d]: i_lut1[%d], i_lut2[%d], o_lut1[%d], o_lut2[%d], slope[%d].\n",
			 j, i_data[j], i_data[j + 1u], o_lut[j], o_lut[j + 1u], o_slope[j]);
	}
	o_slope[size - 1u] = 0u;
}

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void sensor_iq_calc_2dnr_uv_lut_multi_lut(uint32_t x, uint32_t len, uint32_t *gain, uint32_t size, uint32_t *i_lut,
					  uint32_t *o_lut, const uint32_t *i_data, uint32_t *o_slope)
{
	uint32_t temp = 0;
	uint32_t j = 0;

	sensor_iq_calc_2dnr_multi_lut(x, len, gain, size, i_lut, o_lut);

	// get o_slope data
	for (j = 0; j < size - 1u; j++) {
		if (i_data[j + 1u] >= i_data[j]) {
			if (o_lut[j + 1u] >= o_lut[j]) {
				temp = ((o_lut[j + 1u] - o_lut[j]) << 8u) / (i_data[j + 1u] - i_data[j]);
				o_slope[j] = temp;
			} else {
				temp = ((o_lut[j] - o_lut[j + 1u]) << 8u) / (i_data[j + 1u] - i_data[j]);
				o_slope[j] = temp + (1u << 12u); // s_4_8
			}
		} else {
			o_slope[j] = 0u;
		}
		sen_debug(NULL, "id[%d]: i_lut1[%d], i_lut2[%d], o_lut1[%d], o_lut2[%d], slope[%d].\n",
			 j, i_data[j], i_data[j + 1u], o_lut[j], o_lut[j + 1u], o_slope[j]);
	}
	o_slope[size - 1u] = 0u;
}

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t sensor_iq_calc_2dnr_param(sensor_iq_ctx_ptr_t p_ictx, struct hobot_ynr_channel_config_data *ynr_ptr)
{
	int32_t ret = HB_IQ_SUCCESS;
	uint32_t rows = 0;
	uint32_t cols = 0;
	uint32_t width = 0;
	uint32_t size = 0;
	uint32_t temp = 0;
	uint32_t *gain_table = NULL;
	uint32_t *lut_table = NULL;
	uint32_t total_gain = (p_ictx->ae_param.again + p_ictx->ae_param.dgain + p_ictx->ae_param.isp_dgain) * 8u;
	modulation_entry_32_t *y_match_table = NULL;
	modulation_entry_32_t *uv_match_table = NULL;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	static const uint32_t dnr_y_sigma_i[DNR_Y_SIGMA_NUM + 1u] = { 0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80,
							     88, 96, 104, 112, 120, 128, 136, 144, 152, 160, 168,
							     176, 184, 192, 200, 208, 216, 224, 232, 240, 248, 255 };
	static const uint32_t dnr_uv_sigma_i[DNR_UV_SIGMA_NUM + 1u] = { 0, 16, 32, 48, 64, 80, 96, 112, 128,
							       144, 160, 176, 192, 208, 224, 240, 255 };

	// get 2dnr state
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	iq_ynr_config_t *cfg =
		(iq_ynr_config_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_YNR_CONFIG, &rows, &cols, &width);
	size = rows * cols * width;
	if ((cfg != NULL) && (size >= sizeof(iq_ynr_config_t))) {
		ynr_ptr->ch0_nr2d_en = cfg->dnr_ctrl;
	} else {
		ynr_ptr->ch0_nr2d_en = 0;
		return -HB_IQ_NOT_INIT;
	}

	if ((p_ictx->ynr_2dnr_status > 0u) && (ynr_ptr->ch0_nr2d_en == 0u)) {
		p_ictx->ynr_2dnr_status--;
	} else if (ynr_ptr->ch0_nr2d_en == 1u) {
		p_ictx->ynr_2dnr_status = IQ_STATUS_INIT;
	} else {
		return -HB_IQ_NOT_INIT;
	}

	// distance y
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	y_match_table = (modulation_entry_32_t *)sensor_iq_get_calib_data(
		p_ictx, CALIBRATION_YNR_2DNR_Y_MATCH_DISTANCE_THRESHOLD, &rows, &cols, &width);
	size = rows * cols;
	if ((y_match_table != NULL) && ((size % 2u) == 0u)) {
		temp = calc_modulation_u32(total_gain, y_match_table, size / 2u);
		ynr_ptr->channel_dynamic_config_2dnr_data.ch_nr2d_y_match_dist_thd = temp;
	} else {
		sen_debug(dev, "[S%d] YNR_2DNR_Y_MATCH_DISTANCE_THRESHOLD param is not right.\n", p_ictx->flow_id);
		return -HB_IQ_NOT_INIT;
	}

	// distance uv
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	uv_match_table = (modulation_entry_32_t *)sensor_iq_get_calib_data(
		p_ictx, CALIBRATION_YNR_2DNR_UV_MATCH_DISTANCE_THRESHOLD, &rows, &cols, &width);
	size = rows * cols;
	if ((uv_match_table != NULL) && ((size % 2u) == 0u)) {
		temp = calc_modulation_u32(total_gain, uv_match_table, size / 2u);
		ynr_ptr->channel_dynamic_config_2dnr_data.ch_nr2d_uv_match_dist_thd = temp;
	} else {
		sen_debug(dev, "[S%d] YNR_2DNR_UV_MATCH_DISTANCE_THRESHOLD param is not right.\n", p_ictx->flow_id);
		return -HB_IQ_NOT_INIT;
	}

	sen_debug(dev, "[S%d] y_match_dist %d, uv_match_dist %d.\n",
			p_ictx->flow_id, ynr_ptr->channel_dynamic_config_2dnr_data.ch_nr2d_y_match_dist_thd,
			ynr_ptr->channel_dynamic_config_2dnr_data.ch_nr2d_uv_match_dist_thd);

	// y sigma; rows = n; cols = 32;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gain_table =
		(uint32_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_YNR_2DNR_Y_SIGMA_GAIN, &rows, &cols, &width);
	size = rows * cols;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	lut_table =
		(uint32_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_YNR_2DNR_Y_SIGMA_LUT, &rows, &cols, &width);
	if ((gain_table != NULL) && (lut_table != NULL) && (size <= rows) && (cols == DNR_Y_SIGMA_NUM)) {
		sensor_iq_calc_2dnr_y_lut_multi_lut(total_gain, size, gain_table, cols, lut_table,
					      ynr_ptr->channel_dynamic_config_2dnr_data.ch_nr2d_y_sigma_lut_thd_o,
					      dnr_y_sigma_i,
					      ynr_ptr->channel_dynamic_config_2dnr_data.ch_nr2d_y_sigma_lut_slope);
	} else {
		sen_debug(dev, "[S%d] YNR_2DNR_Y_SIGMA param is not right, size %d, rows %d, cols %d.\n",
				p_ictx->flow_id, size, rows, cols);
		return -HB_IQ_NOT_INIT;
	}

	// uv sigma; rows = n; cols = 16;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gain_table =
		(uint32_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_YNR_2DNR_UV_SIGMA_GAIN, &rows, &cols, &width);
	size = rows * cols;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	lut_table =
		(uint32_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_YNR_2DNR_UV_SIGMA_LUT, &rows, &cols, &width);
	if ((gain_table != NULL) && (lut_table != NULL) && (size <= rows) && (cols == DNR_UV_SIGMA_NUM)) {
		sensor_iq_calc_2dnr_uv_lut_multi_lut(total_gain, size, gain_table, cols, lut_table,
					      ynr_ptr->channel_dynamic_config_2dnr_data.ch_nr2d_uv_sigma_lut_thd_o,
					      dnr_uv_sigma_i,
					      ynr_ptr->channel_dynamic_config_2dnr_data.ch_nr2d_uv_sigma_lut_slope);
	} else {
		sen_debug(dev, "[S%d] YNR_2DNR_UV_SIGMA param is not right, size %d, rows %d, cols %d.\n",
				p_ictx->flow_id, size, rows, cols);
		return -HB_IQ_NOT_INIT;
	}

	return ret;
}

//-----------------calc 3dnr param
#define TNR_MD_MAP_NUM (5u)
static void sensor_iq_3dnr_state_sw_md(uint32_t t_g, iq_ynr_3dnr_md_config_t *tnr_md_cfg)
{
	uint32_t state = tnr_md_cfg->state;
	if ((state == tnr_md_cfg->state_0) && (t_g >= (tnr_md_cfg->gain + tnr_md_cfg->h_hold))) {
		state = tnr_md_cfg->state_1;
		tnr_md_cfg->state = state;
	} else if ((state == tnr_md_cfg->state_1) && (t_g <= ((tnr_md_cfg->gain > tnr_md_cfg->l_hold) ?
					(tnr_md_cfg->gain - tnr_md_cfg->l_hold) : 0u))) {
		state = tnr_md_cfg->state_0;
		tnr_md_cfg->state = state;
	} else {
		tnr_md_cfg->state = state;
	}
}

static uint32_t sensor_iq_3dnr_md_mode_sw(uint32_t t_g, modulation_entry_32_t *lut, uint32_t size)
{
	uint32_t temp = 0u;
	uint32_t g_i = 0u;

	if (t_g <= lut[0u].x) {
		temp = lut[0u].y;
	} else if (t_g >= lut[size - 1u].x) {
		temp = lut[size - 1u].y;
	} else {
		// find g_i
		for (g_i = 0u; g_i < size; g_i++) {
			if (t_g < lut[g_i].x) {
				temp = lut[g_i].y;
				break;
			}
		}
	}

	return temp;
}

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
// coverity[HIS_PARAM:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM_01
static void sensor_iq_calc_3dnr_multi_lut(uint32_t x, uint32_t len, uint32_t *gain, uint32_t size, uint32_t *i_lut,
					  uint32_t *o_lut, uint32_t *i_data, uint32_t *o_data, uint32_t *o_slope)
{
	uint32_t alpha = 0u;
	uint32_t temp = 0u;
	uint32_t j = 0u;
	uint32_t g_i = 0u;

	if (x <= gain[0u]) {
		x = gain[0u];
		g_i = 1;
	} else if (x >= gain[len - 1u]) {
		x = gain[len - 1u];
		g_i = len - 1u;
	} else {
		// find g_i
		for (g_i = 1; g_i < len; ++g_i) {
			if (x < gain[g_i]) {
				break;
			}
		}
	}

	// get i_lut data
	for (j = 0u; j < size; j++) {
		if (gain[g_i] >= gain[g_i - 1u]) {
			alpha = ((x - gain[g_i - 1u]) * 256u) / (gain[g_i] - gain[g_i - 1u]);
			temp = (i_lut[g_i * size + j] * alpha + i_lut[(g_i - 1u) * size + j] * (256u - alpha)) >> 8u;
			i_data[j] = temp;
			temp = (o_lut[g_i * size + j] * alpha + o_lut[(g_i - 1u) * size + j] * (256u - alpha)) >> 8u;
			o_data[j] = temp;
		} else {
			i_data[j] = i_lut[g_i * size + j];
			o_data[j] = o_lut[g_i * size + j];
		}
		sen_debug(NULL,
			"len %d, gain_total %d, alpha %d, id[%d]-i[%d]: i_g[%d], i_g[%d], i_i1[%d], i_i2[%d], i_data %d, o_o1[%d], o_o2[%d], o_data %d.\n",
			len, x, alpha, j, g_i, gain[g_i - 1u], gain[g_i], i_lut[(g_i - 1u) * size + j],
			i_lut[g_i * size + j], i_data[j], o_lut[(g_i - 1u) * size + j], o_lut[g_i * size + j],
			o_data[j]);
	}

	// get o_slope data
	for (j = 0u; j < size - 1u; j++) {
		if ((i_data[j + 1u] > i_data[j]) && (o_data[j + 1u] > o_data[j])) {
			temp = ((o_data[j + 1u] - o_data[j]) << 8u) / (i_data[j + 1u] - i_data[j]);
			o_slope[j] = temp;
		} else {
			o_slope[j] = 0u;
		}
		sen_debug(NULL, "id[%d]: i_lut1[%d], i_lut2[%d], o_lut1[%d], o_lut2[%d], slope[%d].\n",
				j, i_data[j], i_data[j + 1u], o_data[j], o_data[j + 1u], o_slope[j]);
	}
}

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t sensor_iq_calc_3dnr_param(sensor_iq_ctx_ptr_t p_ictx, struct hobot_ynr_channel_config_data *ynr_ptr)
{
	int32_t ret = HB_IQ_SUCCESS;
	uint32_t rows = 0u;
	uint32_t cols = 0u;
	uint32_t width = 0u;
	uint32_t rows1 = 0u;
	uint32_t cols1 = 0u;
	uint32_t width1 = 0u;
	uint32_t size = 0u;
	uint32_t temp = 0u;
	uint32_t total_gain = (p_ictx->ae_param.again + p_ictx->ae_param.dgain + p_ictx->ae_param.isp_dgain) * 8u;
	iq_ynr_3dnr_md_config_t *tnr_md_cfg = NULL;
	iq_ynr_config_t *cfg = NULL;
	uint32_t *gain_table = NULL;
	uint32_t *lut_table_in = NULL;
	uint32_t *lut_table_out = NULL;
	modulation_entry_32_t *tnr_ctrl_table = NULL;
	modulation_entry_32_t *md_mode = NULL;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	// get tnr state
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cfg = (iq_ynr_config_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_YNR_CONFIG, &rows, &cols, &width);
	size = rows * cols * width;
	if ((cfg != NULL) && (size >= sizeof(iq_ynr_config_t))) {
		ynr_ptr->ch0_nr3d_en = cfg->tnr_ctrl;
	} else {
		ynr_ptr->ch0_nr3d_en = 0u;
		return -HB_IQ_NOT_INIT;
	}

	if ((p_ictx->ynr_3dnr_status > 0u) && (ynr_ptr->ch0_nr3d_en == 0u)) {
		p_ictx->ynr_3dnr_status--;
	} else if (ynr_ptr->ch0_nr3d_en == 1u) {
		p_ictx->ynr_3dnr_status = IQ_STATUS_INIT;
	} else {
		return -HB_IQ_NOT_INIT;
	}

	// pix_blk_en
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	tnr_md_cfg = (iq_ynr_3dnr_md_config_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_YNR_3DNR_PIX_BLK_CTRL,
									 &rows, &cols, &width);
	size = rows * cols * width;
	if ((tnr_md_cfg != NULL) && (size >= sizeof(iq_ynr_3dnr_md_config_t))) {
		sensor_iq_3dnr_state_sw_md(total_gain, tnr_md_cfg);
		ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_pix_blk_en = tnr_md_cfg->state;
	} else {
		sen_debug(dev, "[S%d] YNR_3DNR_PIX_BLK_CTRL param is not right.\n", p_ictx->flow_id);
		return -HB_IQ_NOT_INIT;
	};

	// blk_uvd_en
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	tnr_md_cfg = (iq_ynr_3dnr_md_config_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_YNR_3DNR_BLK_UV_CTRL,
									 &rows, &cols, &width);
	size = rows * cols * width;
	if ((tnr_md_cfg != NULL) && (size >= (uint32_t)sizeof(iq_ynr_3dnr_md_config_t))) {
		sensor_iq_3dnr_state_sw_md(total_gain, tnr_md_cfg);
		ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_blk_uvd_en = tnr_md_cfg->state;
	} else {
		sen_debug(dev, "[S%d] YNR_3DNR_BLK_UV_CTRL param is not right.\n", p_ictx->flow_id);
		return -HB_IQ_NOT_INIT;
	};

	// md mode
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	md_mode = (modulation_entry_32_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_YNR_3DNR_MD_MODE_CTRL, &rows, &cols, &width);
	size = rows * cols;
	if ((md_mode != NULL) && ((size % 2u) == 0u)) {
		temp = sensor_iq_3dnr_md_mode_sw(total_gain, md_mode, size / 2u);
		ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_md_mode = temp;
	} else {
		sen_debug(dev, "[S%d] YNR_3DNR_MD_MODE_CTRL param is not right.\n", p_ictx->flow_id);
	}

	sen_debug(dev, "[S%d] pix_blk:%d, blk_uv:%d, md_mode:%d.\n", p_ictx->flow_id,
		 ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_pix_blk_en,
		 ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_blk_uvd_en,
		 ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_md_mode);

	// pix strength
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	tnr_ctrl_table = (modulation_entry_32_t *)sensor_iq_get_calib_data(
		p_ictx, CALIBRATION_YNR_3DNR_MD_PIX_STRENGTH_CTRL, &rows, &cols, &width);
	size = rows * cols;
	if ((tnr_ctrl_table != NULL) && ((size % 2u) == 0u)) {
		temp = calc_modulation_u32(total_gain, tnr_ctrl_table, size / 2u);
		ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_md_pix_strength = temp;
	} else {
		sen_debug(dev, "[S%d] YNR_3DNR_MD_PIX_STRENGTH_CTRL param is not right.\n", p_ictx->flow_id);
		return -HB_IQ_NOT_INIT;
	}

	// blk strength
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	tnr_ctrl_table = (modulation_entry_32_t *)sensor_iq_get_calib_data(
		p_ictx, CALIBRATION_YNR_3DNR_MD_BLK_STRENGTH_CTRL, &rows, &cols, &width);
	size = rows * cols;
	if ((tnr_ctrl_table != NULL) && ((size % 2u) == 0u)) {
		temp = calc_modulation_u32(total_gain, tnr_ctrl_table, size / 2u);
		ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_md_blk_strength = temp;
	} else {
		sen_debug(dev, "[S%d] YNR_3DNR_MD_BLK_STRENGTH_CTRL param is not right.\n", p_ictx->flow_id);
		return -HB_IQ_NOT_INIT;
	}

	// mr thrd l
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	tnr_ctrl_table = (modulation_entry_32_t *)sensor_iq_get_calib_data(
		p_ictx, CALIBRATION_YNR_3DNR_TNR_MR_THRD_L_CTRL, &rows, &cols, &width);
	size = rows * cols;
	if ((tnr_ctrl_table != NULL) && ((size % 2u) == 0u)) {
		temp = calc_modulation_u32(total_gain, tnr_ctrl_table, size / 2u);
		ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_mr_thd_l = temp;
	} else {
		sen_debug(dev, "[S%d] YNR_3DNR_TNR_MR_THRD_L_CTRL param is not right.\n", p_ictx->flow_id);
		return -HB_IQ_NOT_INIT;
	}

	// mr thrd h
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	tnr_ctrl_table = (modulation_entry_32_t *)sensor_iq_get_calib_data(
		p_ictx, CALIBRATION_YNR_3DNR_TNR_MR_THRD_H_CTRL, &rows, &cols, &width);
	size = rows * cols;
	if ((tnr_ctrl_table != NULL) && ((size % 2u) == 0u)) {
		temp = calc_modulation_u32(total_gain, tnr_ctrl_table, size / 2u);
		ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_mr_thd_h = temp;
	} else {
		sen_debug(dev, "[S%d] YNR_3DNR_TNR_MR_THRD_H_CTRL param is not right.\n", p_ictx->flow_id);
		return -HB_IQ_NOT_INIT;
	}

	// blk blend wt ctrl
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	tnr_ctrl_table = (modulation_entry_32_t *)sensor_iq_get_calib_data(
		p_ictx, CALIBRATION_YNR_3DNR_BLK_BLEND_WT_CTRL, &rows, &cols, &width);
	size = rows * cols;
	if ((tnr_ctrl_table != NULL) && ((size % 2u) == 0u)) {
		temp = calc_modulation_u32(total_gain, tnr_ctrl_table, size / 2u);
		ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_mr_blend_wgt = temp;
	} else {
		sen_debug(dev, "[S%d] YNR_3DNR_BLK_BLEND_WT_CTRL param is not right.\n", p_ictx->flow_id);
		return -HB_IQ_NOT_INIT;
	}

	sen_debug(dev, "[S%d] total_gain %d, md_pix_str:%d, md_blk_str:%d, mr_thd_l:%d, mr_thd_h:%d, mr_blend_wgt %d.\n",
		 p_ictx->flow_id, total_gain, ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_md_pix_strength,
		 ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_md_blk_strength,
		 ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_mr_thd_l,
		 ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_mr_thd_h,
		 ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_mr_blend_wgt);

	// tnr md map
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gain_table = (uint32_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_YNR_3DNR_MOTION_MAP_GAIN, &rows, &cols,
							  &width);
	size = rows * cols;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	lut_table_in = (uint32_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_YNR_3DNR_MOTION_MAP_IN_LUT, &rows,
							    &cols, &width);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	lut_table_out = (uint32_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_YNR_3DNR_MOTION_MAP_OUT_LUT, &rows1,
							     &cols1, &width1);
	if ((gain_table != NULL) && (lut_table_in != NULL) && (lut_table_out != NULL) &&
		(size <= rows) && (cols == TNR_MD_MAP_NUM) &&
	    (rows * cols * width == rows1 * cols1 * width1)) {
		sensor_iq_calc_3dnr_multi_lut(total_gain, size, gain_table, cols, lut_table_in, lut_table_out,
					      ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_motion_lut_thd_i,
					      ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_motion_lut_thd_o,
					      ynr_ptr->channel_dynamic_config_3dnr_data.ch_nr3d_motion_lut_slope);
	} else {
		sen_debug(dev, "[S%d] YNR_3DNR_MOTION_MAP param is not right, size %d, rows %d, cols %d, num_in %d, num_out %d.\n",
			p_ictx->flow_id, size, rows, cols, rows*cols*width, rows1 * cols1 * width1);
		return -HB_IQ_NOT_INIT;
	}

	return ret;
}

//-----------------calc cpd param, update data by calibration
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t sensor_iq_calc_cim_cpd_param(sensor_iq_ctx_ptr_t p_ictx, cim_isp_cpd_param_t *cpd_ptr)
{
	int32_t ret = HB_IQ_SUCCESS;
	uint32_t i = 0u;
	uint32_t rows = 0u;
	uint32_t cols = 0u;
	uint32_t width = 0u;
	uint32_t size = 0u;
	uint32_t *lut_in = NULL;
	uint32_t lut_in_size = 0u;
	uint32_t *lut_out = NULL;
	uint32_t lut_out_size = 0u;
	uint32_t *slope = NULL;
	uint32_t slope_size = 0u;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	iq_cim_cpd_config_t *cfg_ptr = (iq_cim_cpd_config_t *)sensor_iq_get_calib_data(
		p_ictx, CALIBRATION_CIM_CPD_CONFIG, &rows, &cols, &width);
	size = rows * cols;
	if ((cfg_ptr != NULL) && ((size * width) >= (uint32_t)sizeof(iq_cim_cpd_config_t))) {
		cpd_ptr->cpd_on = cfg_ptr->cpd_ctrl;
		cpd_ptr->cpd_valid_idx = cfg_ptr->cpd_valid_id;
		cpd_ptr->cpd_clip_h = cfg_ptr->cpd_h_clip;
		cpd_ptr->cpd_clip_l = cfg_ptr->cpd_l_clip;
	} else {
		cpd_ptr->cpd_on = 0u;
		return -HB_IQ_NOT_INIT;
	}

	if ((p_ictx->cpd_status > 0u) && (cpd_ptr->cpd_on == 0u)) {
		p_ictx->cpd_status--;
	} else if (cpd_ptr->cpd_on == 1u) {
		p_ictx->cpd_status = IQ_STATUS_INIT;
	} else {
		return -HB_IQ_NOT_INIT;
	}

	sen_debug(dev, "[S%d] cpd_on %d, valid_idx %d, clip_h %d, clip_l %d.\n", p_ictx->flow_id,
			cpd_ptr->cpd_on, cpd_ptr->cpd_valid_idx, cpd_ptr->cpd_clip_h, cpd_ptr->cpd_clip_l);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	lut_in = sensor_iq_get_calib_data(p_ictx, CALIBRATION_CIM_CPD_LUT_IN, &rows, &cols, &width);
	lut_in_size = rows * cols;
	if ((lut_in != NULL) && (lut_in_size <= SENSOR_IQ_DEC_CPD_LUT_MAX)) {
		for (i = 0u; i < lut_in_size; i++) {
			cpd_ptr->cpd_lut_in[i] = lut_in[i];
		}
	} else {
		sen_debug(dev, "[S%d] CIM_CPD_LUT_IN param is not right.\n", p_ictx->flow_id);
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	lut_out = sensor_iq_get_calib_data(p_ictx, CALIBRATION_CIM_CPD_LUT_OUT, &rows, &cols, &width);
	lut_out_size = rows * cols;
	if ((lut_out != NULL) && (lut_out_size <= SENSOR_IQ_DEC_CPD_LUT_MAX)) {
		for (i = 0u; i < lut_out_size; i++) {
			cpd_ptr->cpd_lut_out[i] = lut_out[i];
		}
	} else {
		sen_debug(dev, "[S%d] CIM_CPD_LUT_OUT param is not right.\n", p_ictx->flow_id);
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	slope = sensor_iq_get_calib_data(p_ictx, CALIBRATION_CIM_CPD_SLOPE, &rows, &cols, &width);
	slope_size = rows * cols;
	if ((slope != NULL) && (slope_size <= (SENSOR_IQ_DEC_CPD_LUT_MAX - 1u))) {
		for (i = 0u; i < slope_size; i++) {
			cpd_ptr->cpd_lut_slope[i] = slope[i];
		}
	} else {
		sen_debug(dev, "[S%d] CIM_CPD_LUT_SLOPE param is not right.\n", p_ictx->flow_id);
	}

	return ret;
}

//-----------------calc dec param, update data by calibration
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t sensor_iq_calc_cim_dec_param(sensor_iq_ctx_ptr_t p_ictx, cim_isp_dec_param_t *dec_ptr)
{
	int32_t ret = HB_IQ_SUCCESS;
	uint32_t i = 0u;
	uint32_t rows = 0u;
	uint32_t cols = 0u;
	uint32_t width = 0u;
	uint32_t size = 0u;
	uint32_t *lut_in = NULL;
	uint32_t lut_in_size = 0u;
	uint32_t *lut_out = NULL;
	uint32_t lut_out_size = 0u;
	uint32_t *slope = NULL;
	uint32_t slope_size = 0u;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	iq_cim_dec_config_t *cfg_ptr = (iq_cim_dec_config_t *)sensor_iq_get_calib_data(
		p_ictx, CALIBRATION_CIM_DEC_CONFIG, &rows, &cols, &width);
	size = rows * cols;
	if ((cfg_ptr != NULL) && ((size * width) >= (uint32_t)sizeof(iq_cim_dec_config_t))) {
		dec_ptr->dec_on = cfg_ptr->dec_ctrl;
		dec_ptr->dec_valid_idx = cfg_ptr->dec_valid_id;
		dec_ptr->dec_clip_h = cfg_ptr->dec_h_clip;
		dec_ptr->dec_clip_l = cfg_ptr->dec_l_clip;
	} else {
		dec_ptr->dec_on = 0u;
		return -HB_IQ_NOT_INIT;
	}

	if ((p_ictx->dec_status > 0u) && (dec_ptr->dec_on == 0u)) {
		p_ictx->dec_status--;
	} else if (dec_ptr->dec_on == 1u) {
		p_ictx->dec_status = IQ_STATUS_INIT;
	} else {
		return -HB_IQ_NOT_INIT;
	}

	sen_debug(dev, "[S%d] dec_on %d, valid_idx %d, clip_h %d, clip_l %d.\n", p_ictx->flow_id,
			dec_ptr->dec_on, dec_ptr->dec_valid_idx, dec_ptr->dec_clip_h, dec_ptr->dec_clip_l);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	lut_in = sensor_iq_get_calib_data(p_ictx, CALIBRATION_CIM_DEC_LUT_IN, &rows, &cols, &width);
	lut_in_size = rows * cols;
	if ((lut_in != NULL) && (lut_in_size <= SENSOR_IQ_DEC_CPD_LUT_MAX)) {
		for (i = 0u; i < lut_in_size; i++) {
			dec_ptr->dec_lut_in[i] = lut_in[i];
		}
	} else {
		sen_debug(dev, "[S%d] CIM_DEC_LUT_IN param is not right.\n", p_ictx->flow_id);
		return -HB_IQ_NOT_INIT;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	lut_out = sensor_iq_get_calib_data(p_ictx, CALIBRATION_CIM_DEC_LUT_OUT, &rows, &cols, &width);
	lut_out_size = rows * cols;
	if ((lut_out != NULL) && (lut_out_size <= SENSOR_IQ_DEC_CPD_LUT_MAX)) {
		for (i = 0u; i < lut_out_size; i++) {
			dec_ptr->dec_lut_out[i] = lut_out[i];
		}
	} else {
		sen_debug(dev, "[S%d] CIM_DEC_LUT_OUT param is not right.\n", p_ictx->flow_id);
		return -HB_IQ_NOT_INIT;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	slope = sensor_iq_get_calib_data(p_ictx, CALIBRATION_CIM_DEC_SLOPE, &rows, &cols, &width);
	slope_size = rows * cols;
	if ((slope != NULL) && (slope_size <= (SENSOR_IQ_DEC_CPD_LUT_MAX - 1u))) {
		for (i = 0u; i < slope_size; i++) {
			dec_ptr->dec_lut_slope[i] = slope[i];
		}
	} else {
		sen_debug(dev, "[S%d] CIM_DEC_LUT_SLOPE param is not right.\n", p_ictx->flow_id);
		return -HB_IQ_NOT_INIT;
	}

	return ret;
}

//-----------------calc blc param, update data by calibration
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t sensor_iq_calc_cim_blc_param(sensor_iq_ctx_ptr_t p_ictx, cim_isp_blc_param_t *blc_ptr)
{
	uint32_t rows = 0u;
	uint32_t cols = 0u;
	uint32_t width = 0u;
	uint32_t size = 0u;
	uint32_t temp = 0u;
	uint32_t blc_shift = 0u;
	uint32_t total_gain = (p_ictx->ae_param.again + p_ictx->ae_param.dgain + p_ictx->ae_param.isp_dgain) * 8u;
	modulation_entry_32_t *r_table = NULL;
	modulation_entry_32_t *gr_table = NULL;
	modulation_entry_32_t *gb_table = NULL;
	modulation_entry_32_t *b_table = NULL;
	modulation_entry_32_t *ir_table = NULL;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	iq_cim_blc_config_t *cfg = (iq_cim_blc_config_t *)sensor_iq_get_calib_data(
		p_ictx, CALIBRATION_CIM_BLC_CONFIG_LUT, &rows, &cols, &width);
	size = rows * cols * width;
	if ((cfg != NULL) && (size >= sizeof(iq_cim_blc_config_t))) {
		blc_ptr->blc_on = cfg->blc_enable;
		blc_ptr->blc_add_back_on = cfg->blc_add_back_enable;
	} else {
		blc_ptr->blc_on = 0u;
		blc_ptr->blc_add_back_on = 0u;
		return -HB_IQ_NOT_INIT;
	}

	if ((p_ictx->blc_status > 0u) && (blc_ptr->blc_on == 0u)) {
		p_ictx->blc_status--;
	} else if (blc_ptr->blc_on == 1u) {
		p_ictx->blc_status = IQ_STATUS_INIT;
	} else {
		return -HB_IQ_NOT_INIT;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	r_table = sensor_iq_get_calib_data(p_ictx, CALIBRATION_CIM_BLC_R_LUT, &rows, &cols, &width);
	size = rows * cols;
	if ((r_table != NULL) && ((size % 2u) == 0u)) {
		temp = calc_modulation_u32(total_gain, r_table, size / 2u);
		blc_ptr->blc_r = temp;
	} else {
		blc_ptr->blc_r = 0u;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gr_table = sensor_iq_get_calib_data(p_ictx, CALIBRATION_CIM_BLC_GR_LUT, &rows, &cols, &width);
	size = rows * cols;
	if ((gr_table != NULL) && ((size % 2u) == 0u)) {
		temp = calc_modulation_u32(total_gain, gr_table, size / 2u);
		blc_ptr->blc_gr = temp;
	} else {
		blc_ptr->blc_gr = 0u;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gb_table = sensor_iq_get_calib_data(p_ictx, CALIBRATION_CIM_BLC_GB_LUT, &rows, &cols, &width);
	size = rows * cols;
	if ((gb_table != NULL) && ((size % 2u) == 0u)) {
		temp = calc_modulation_u32(total_gain, gb_table, size / 2u);
		blc_ptr->blc_gb = temp;
	} else {
		blc_ptr->blc_gb = 0u;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	b_table = sensor_iq_get_calib_data(p_ictx, CALIBRATION_CIM_BLC_B_LUT, &rows, &cols, &width);
	size = rows * cols;
	if ((b_table != NULL) && ((size % 2u) == 0u)) {
		temp = calc_modulation_u32(total_gain, b_table, size / 2u);
		blc_ptr->blc_b = temp;
	} else {
		blc_ptr->blc_b = 0u;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ir_table = sensor_iq_get_calib_data(p_ictx, CALIBRATION_CIM_BLC_IR_LUT, &rows, &cols, &width);
	size = rows * cols;
	if ((ir_table != NULL) && ((size % 2u) == 0u)) {
		temp = calc_modulation_u32(total_gain, ir_table, size / 2u);
		blc_ptr->blc_ir = temp;
	} else {
		blc_ptr->blc_ir = 0u;
	}

	// shift to msb
	if (p_ictx->exposure_max_bit_width > RGBIR_PIPELINE_MAX_DEPTH) {
		blc_shift = p_ictx->exposure_max_bit_width - RGBIR_PIPELINE_MAX_DEPTH;
		blc_ptr->blc_r = blc_ptr->blc_r >> blc_shift;
		blc_ptr->blc_gr = blc_ptr->blc_gr >> blc_shift;
		blc_ptr->blc_gb = blc_ptr->blc_gb >> blc_shift;
		blc_ptr->blc_b = blc_ptr->blc_b >> blc_shift;
		blc_ptr->blc_ir = blc_ptr->blc_ir >> blc_shift;
	} else {
		blc_shift = RGBIR_PIPELINE_MAX_DEPTH - p_ictx->exposure_max_bit_width;
		blc_ptr->blc_r = blc_ptr->blc_r << blc_shift;
		blc_ptr->blc_gr = blc_ptr->blc_gr << blc_shift;
		blc_ptr->blc_gb = blc_ptr->blc_gb << blc_shift;
		blc_ptr->blc_b = blc_ptr->blc_b << blc_shift;
		blc_ptr->blc_ir = blc_ptr->blc_ir << blc_shift;
	}

	// clip_val_diff_blc = 2^20 - 1 - min(r,gr,gb,b,ir)
	temp = blc_ptr->blc_r;
	temp = (blc_ptr->blc_gr > temp) ? temp : blc_ptr->blc_gr;
	temp = (blc_ptr->blc_gb > temp) ? temp : blc_ptr->blc_gb;
	temp = (blc_ptr->blc_b > temp) ? temp : blc_ptr->blc_b;
	temp = (blc_ptr->blc_ir > temp) ? temp : blc_ptr->blc_ir;
	if (0xfffffu > temp) {
		blc_ptr->clip_val_diff_blc = 0xfffffu - temp;
	} else {
		blc_ptr->clip_val_diff_blc = 0u;
	}
	p_ictx->clip_val_diff_blc = blc_ptr->clip_val_diff_blc;

	sen_debug(dev, "[S%d] blc_r %d, blc_gr %d, blc_gb %d, blc_b %d, blc_ir %d, diff_blc %d, bits depth %d.\n",
			p_ictx->flow_id, blc_ptr->blc_r, blc_ptr->blc_gr, blc_ptr->blc_gb, blc_ptr->blc_b,
			blc_ptr->blc_ir, blc_ptr->clip_val_diff_blc, p_ictx->exposure_max_bit_width);

	return HB_IQ_SUCCESS;
}

//-----------------calc dpc param, update data by calibration
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t sensor_iq_calc_cim_dpc_param(sensor_iq_ctx_ptr_t p_ictx, cim_isp_dpc_param_t *dpc_ptr)
{
	uint32_t rows = 0u;
	uint32_t cols = 0u;
	uint32_t width = 0u;
	uint32_t size = 0u;
	iq_cim_dpc_config_t *dpc_cfg = NULL;
	cim_dpc_range_threshold_t *range_cfg = NULL;
	iq_cim_dpc_diff_threshold_config_t *diff_cfg = NULL;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	dpc_cfg = (iq_cim_dpc_config_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_CIM_DPC_CONFIG_LUT, &rows, &cols,
								  &width);
	size = rows * cols * width;
	if ((dpc_cfg != NULL) && (size >= sizeof(iq_cim_dpc_config_t))) {
		dpc_ptr->dpc_on = dpc_cfg->dpc_on;
		dpc_ptr->cluster_num_max = dpc_cfg->cluster_num_max;
		dpc_ptr->pred_hot_pixel_thr = dpc_cfg->pred_hot_pixel_thr;
		dpc_ptr->pred_cold_pixel_thr = dpc_cfg->pred_cold_pixel_thr;
		dpc_ptr->pred_g_range_len = dpc_cfg->pred_g_range_len;
		dpc_ptr->pred_g_avg_max = dpc_cfg->pred_g_avg_max;
		dpc_ptr->pred_interp_diff_thres_g = dpc_cfg->pred_interp_diff_thres_g;
		dpc_ptr->pred_interp_diff_thres_rb = dpc_cfg->pred_interp_diff_thres_rb;
		dpc_ptr->pred_diff_rb_thres = dpc_cfg->pred_diff_rb_thres;
		dpc_ptr->pred_diff_side_thres = dpc_cfg->pred_diff_side_thres;
		dpc_ptr->pred_direction_diff_thr = dpc_cfg->direction_diff_thr;
		dpc_ptr->alpha_blending_manual_value = dpc_cfg->alpha_blending_manual_value;
	} else {
		dpc_ptr->dpc_on = 0u;
		return -HB_IQ_NOT_INIT;
	}

	if ((p_ictx->dpc_status > 0u) && (dpc_ptr->dpc_on == 0u)) {
		p_ictx->dpc_status--;
	} else if (dpc_ptr->dpc_on == 1u) {
		p_ictx->dpc_status = IQ_STATUS_INIT;
	} else {
		return -HB_IQ_NOT_INIT;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	range_cfg = (cim_dpc_range_threshold_t *)sensor_iq_get_calib_data(
		p_ictx, CALIBRATION_CIM_DPC_RANGE_THRESHOLD_LUT, &rows, &cols, &width);
	size = rows * cols * width;
	if ((range_cfg != NULL) && (size >= sizeof(cim_dpc_range_threshold_t))) {
		// update dpc range param
		dpc_ptr->pred_range_g_for_rb_l = range_cfg->pred_range_g_for_rb_l;
		dpc_ptr->pred_range_g_for_rb_h = range_cfg->pred_range_g_for_rb_h;
		dpc_ptr->pred_range_g_for_g_l = range_cfg->pred_range_g_for_g_l;
		dpc_ptr->pred_range_g_for_g_h = range_cfg->pred_range_g_for_g_h;
		dpc_ptr->pred_range_g_for_ir_l = range_cfg->pred_range_g_for_ir_l;
		dpc_ptr->pred_range_g_for_ir_h = range_cfg->pred_range_g_for_ir_h;
	} else {
		sen_debug(dev, "[S%d] CIM_DPC_RANGE_THRESHOLD_LUT param is not right.\n", p_ictx->flow_id);
		dpc_ptr->dpc_on = 0;
		return -HB_IQ_NOT_INIT;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	diff_cfg = (iq_cim_dpc_diff_threshold_config_t *)sensor_iq_get_calib_data(
		p_ictx, CALIBRATION_CIM_DPC_DIFF_THRESHOLD_LUT, &rows, &cols, &width);
	size = rows * cols * width;
	if ((diff_cfg != NULL) && (size >= sizeof(iq_cim_dpc_diff_threshold_config_t))) {
		// update dpc diff param
		dpc_ptr->pred_diff_rb_high_thr = diff_cfg->pred_diff_rb_high_thr;
		dpc_ptr->pred_diff_rb_low_thr = diff_cfg->pred_diff_rb_low_thr;
		dpc_ptr->pred_diff_g_high_thr = diff_cfg->pred_diff_g_high_thr;
		dpc_ptr->pred_diff_g_low_thr = diff_cfg->pred_diff_g_low_thr;
		dpc_ptr->pred_diff_ir_high_thr = diff_cfg->pred_diff_ir_high_thr;
		dpc_ptr->pred_diff_ir_low_thr = diff_cfg->pred_diff_ir_low_thr;
	} else {
		sen_debug(dev, "[S%d] CIM_DPC_DIFF_THRESHOLD_LUT param is not right.\n", p_ictx->flow_id);
		dpc_ptr->dpc_on = 0;
		return -HB_IQ_NOT_INIT;
	}

	if ((range_cfg->pred_range_g_for_rb_h <= range_cfg->pred_range_g_for_rb_l) ||
	    (range_cfg->pred_range_g_for_g_h <= range_cfg->pred_range_g_for_g_l) ||
	    (range_cfg->pred_range_g_for_ir_h <= range_cfg->pred_range_g_for_ir_l)) {
		// log
		sen_err(dev, "[S%d] rb_h %d, rb_l %d, g_h %d, g_l %d, ir_h %d, ir_l %d.\n",
				p_ictx->flow_id, range_cfg->pred_range_g_for_rb_h, range_cfg->pred_range_g_for_rb_l,
				range_cfg->pred_range_g_for_g_h, range_cfg->pred_range_g_for_g_l,
				range_cfg->pred_range_g_for_ir_h, range_cfg->pred_range_g_for_ir_l);
		return -HB_IQ_FAILURE;
	}

	// coef_rb = ((high_thr - low_thr) << 8) / (range_g_h - range_g_l)
	dpc_ptr->pred_diff_coef_rb = ((diff_cfg->pred_diff_rb_high_thr - diff_cfg->pred_diff_rb_low_thr) << 8) /
				     (range_cfg->pred_range_g_for_rb_h - range_cfg->pred_range_g_for_rb_l);

	sen_debug(dev, "[S%d] pred_diff_rb_high_thr %d, pred_diff_rb_low_thr %d, pred_range_g_for_rb_h %d, pred_range_g_for_rb_l %d, diff_coef_rb %d.\n",
			p_ictx->flow_id, diff_cfg->pred_diff_rb_high_thr, diff_cfg->pred_diff_rb_low_thr,
			range_cfg->pred_range_g_for_rb_h, range_cfg->pred_range_g_for_rb_l, dpc_ptr->pred_diff_coef_rb);

	// coef_g
	dpc_ptr->pred_diff_coef_g = ((diff_cfg->pred_diff_g_high_thr - diff_cfg->pred_diff_g_low_thr) << 8) /
				    (range_cfg->pred_range_g_for_g_h - range_cfg->pred_range_g_for_g_l);

	sen_debug(dev, "[S%d] pred_diff_g_high_thr %d, pred_diff_g_low_thr %d, pred_range_g_for_rb_h %d, pred_range_g_for_g_l %d, diff_coef_g %d.\n",
			p_ictx->flow_id, diff_cfg->pred_diff_g_high_thr, diff_cfg->pred_diff_g_low_thr,
			range_cfg->pred_range_g_for_rb_h, range_cfg->pred_range_g_for_rb_l, dpc_ptr->pred_diff_coef_g);

	// coef_ir
	dpc_ptr->pred_diff_coef_ir = ((diff_cfg->pred_diff_ir_high_thr - diff_cfg->pred_diff_ir_low_thr) << 8) /
				     (range_cfg->pred_range_g_for_ir_h - range_cfg->pred_range_g_for_ir_l);

	sen_debug(dev, "[S%d] pred_diff_ir_high_thr %d, pred_diff_ir_low_thr %d, pred_range_g_for_ir_h %d, pred_range_g_for_ir_l %d, diff_coef_ir %d.\n",
			p_ictx->flow_id, diff_cfg->pred_diff_ir_high_thr, diff_cfg->pred_diff_ir_low_thr,
			range_cfg->pred_range_g_for_ir_h, range_cfg->pred_range_g_for_ir_l, dpc_ptr->pred_diff_coef_ir);

	return HB_IQ_SUCCESS;
}

//-----------------calc rgbir param, update data by calibration
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t sensor_iq_calc_cim_rgbir_param(sensor_iq_ctx_ptr_t p_ictx, cim_isp_rgbir_param_t *rgbir_ptr)
{
	uint32_t rows = 0u;
	uint32_t cols = 0u;
	uint32_t width = 0u;
	uint32_t size = 0u;
	iq_cim_rgbir_blending_config_t *blend_cfg = NULL;
	iq_cim_rgbir_irremove_config_t *remove_cfg = NULL;
	iq_cim_rgbir_config_t *cfg = NULL;
	iq_cim_rgbir_shift_config_t *shift_cfg = NULL;

	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);
	uint32_t rgbir_blend_lut_id = CALIBRATION_CIM_RGBIR_BLENDING_LUT;
	uint32_t rgbir_remove_lut_id = CALIBRATION_CIM_RGBIR_IRREMOVE_LUT;
	uint64_t numerator = 0u;
	uint64_t denominator = 0u;
	uint32_t negative = 0u;
	uint32_t bit_width = 38u;

	if (p_ictx->calib_ir_remove_ratio == 0u) {
		rgbir_blend_lut_id = CALIBRATION_CIM_RGBIR_BLENDING_LUT_A;
		rgbir_remove_lut_id = CALIBRATION_CIM_RGBIR_IRREMOVE_LUT_A;
	} else if (p_ictx->calib_ir_remove_ratio == 1u) {
		rgbir_blend_lut_id = CALIBRATION_CIM_RGBIR_BLENDING_LUT_TL84;
		rgbir_remove_lut_id = CALIBRATION_CIM_RGBIR_IRREMOVE_LUT_TL84;;
	} else if (p_ictx->calib_ir_remove_ratio == 2u) {
		rgbir_blend_lut_id = CALIBRATION_CIM_RGBIR_BLENDING_LUT_D50;
		rgbir_remove_lut_id = CALIBRATION_CIM_RGBIR_IRREMOVE_LUT_D50;
	} else {
		rgbir_blend_lut_id = CALIBRATION_CIM_RGBIR_BLENDING_LUT;
		rgbir_remove_lut_id = CALIBRATION_CIM_RGBIR_IRREMOVE_LUT;
	}

	// lsb, max_value = 2^20 - 1
	rgbir_ptr->max_value = 0xfffffu;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cfg = (iq_cim_rgbir_config_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_CIM_RGBIR_CONFIG_LUT, &rows, &cols,
								&width);
	size = rows * cols * width;
	if ((cfg != NULL) && (size >= sizeof(iq_cim_rgbir_config_t))) {
		rgbir_ptr->rgbir_remosaic_on = cfg->rgbir_remosaic_on;
		rgbir_ptr->switch_mode = (cfg->switch_mode > 3u) ? 3u : cfg->switch_mode;
		rgbir_ptr->rgb_mode_irremove_on = cfg->rgb_mode_irremove_on;
		rgbir_ptr->green_grad_thre = cfg->green_grad_thre;
	} else {
		rgbir_ptr->rgbir_remosaic_on = 0u;
		return -HB_IQ_NOT_INIT;
	}

	if ((p_ictx->rgbir_status > 0u) && (rgbir_ptr->rgbir_remosaic_on == 0u)) {
		p_ictx->rgbir_status--;
	} else if (rgbir_ptr->rgbir_remosaic_on == 1u) {
		p_ictx->rgbir_status = IQ_STATUS_INIT;
	} else {
		return -HB_IQ_NOT_INIT;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	remove_cfg = (iq_cim_rgbir_irremove_config_t *)sensor_iq_get_calib_data(
		p_ictx, rgbir_remove_lut_id, &rows, &cols, &width);
	size = rows * cols * width;
	if ((remove_cfg != NULL) && (size >= sizeof(iq_cim_rgbir_irremove_config_t))) {
		// update remove_cfg
		rgbir_ptr->irremove_global_rate = remove_cfg->irremove_global_rate;
		rgbir_ptr->irremove_r_rate_l = remove_cfg->irremove_r_rate_l;
		rgbir_ptr->irremove_g_rate_l = remove_cfg->irremove_g_rate_l;
		rgbir_ptr->irremove_b_rate_l = remove_cfg->irremove_b_rate_l;
		rgbir_ptr->irremove_highlight_r_max = remove_cfg->irremove_highlight_r_max;
		rgbir_ptr->irremove_highlight_g_max = remove_cfg->irremove_highlight_g_max;
		rgbir_ptr->irremove_highlight_b_max = remove_cfg->irremove_highlight_b_max;
		rgbir_ptr->ir_mode_blending_weight = remove_cfg->ir_mode_blending_weight;
		rgbir_ptr->blending_rgb_cal_mode = remove_cfg->blending_rgb_cal_mode;
		rgbir_ptr->blending_rgb_rate = remove_cfg->blending_rgb_rate;
	} else {
		sen_err(dev, "[S%d] CIM_RGBIR_IRREMOVE_LUT param is not right, irremove_ratio=%d, size=%d.\n", p_ictx->flow_id,
				p_ictx->calib_ir_remove_ratio, size);
		rgbir_ptr->rgbir_remosaic_on = 0u;
		return -HB_IQ_NOT_INIT;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	blend_cfg = (iq_cim_rgbir_blending_config_t *)sensor_iq_get_calib_data(
		p_ictx, rgbir_blend_lut_id, &rows, &cols, &width);
	size = rows * cols * width;
	if ((blend_cfg != NULL) && (size >= sizeof(iq_cim_rgbir_blending_config_t))) {
		// update blend_cfg
		rgbir_ptr->blending_thres_l = blend_cfg->blending_thres_l;
		rgbir_ptr->blending_thres_h = blend_cfg->blending_thres_h;
		rgbir_ptr->scale_rate_min = blend_cfg->scale_rate_min;
		rgbir_ptr->scale_rate_max = blend_cfg->scale_rate_max;
	} else {
		sen_err(dev, "[S%d] CIM_RGBIR_BLENDING_LUT param is not right.\n", p_ictx->flow_id);
		rgbir_ptr->rgbir_remosaic_on = 0;
		return -HB_IQ_NOT_INIT;
	}

	if (blend_cfg->blending_thres_h <= blend_cfg->blending_thres_l) {
		sen_err(dev, "[S%d] blending_thres_h %d is small than blending_thres_l %d.\n",
				p_ictx->flow_id, blend_cfg->blending_thres_h, blend_cfg->blending_thres_l);
		return -HB_IQ_FAILURE;
	}

	if (blend_cfg->scale_rate_max < blend_cfg->scale_rate_min) {
		sen_err(dev, "[S%d] scale_rate_max %d is small than scale_rate_min %d.\n",
				p_ictx->flow_id, blend_cfg->scale_rate_max, blend_cfg->scale_rate_min);
		return -HB_IQ_FAILURE;

	}

	rgbir_ptr->thres_gap_reciprocal =
		((uint64_t)1 << 36u) / ((uint64_t)blend_cfg->blending_thres_h - (uint64_t)blend_cfg->blending_thres_l);

	sen_debug(dev, "[S%d] blending_thres_h %d, blending_thres_l %d, thres_gap_reciprocal %lld.\n",
			p_ictx->flow_id, blend_cfg->blending_thres_h, blend_cfg->blending_thres_l,
			rgbir_ptr->thres_gap_reciprocal);

	if (p_ictx->clip_val_diff_blc < remove_cfg->irremove_highlight_r_max ||
			p_ictx->clip_val_diff_blc < remove_cfg->irremove_highlight_g_max ||
			p_ictx->clip_val_diff_blc < remove_cfg->irremove_highlight_b_max) {
		sen_err(dev, "[S%d] diff_blc %d is less than highligit r_max %d or g_max %d or b_max %d.\n",
				p_ictx->flow_id, p_ictx->clip_val_diff_blc, remove_cfg->irremove_highlight_r_max,
				remove_cfg->irremove_highlight_g_max, remove_cfg->irremove_highlight_b_max);
		return -HB_IQ_FAILURE;
	}

	denominator = (uint64_t)p_ictx->clip_val_diff_blc - (uint32_t)remove_cfg->irremove_highlight_r_max;
	if (remove_cfg->irremove_r_rate_h >= remove_cfg->irremove_r_rate_l) {
		numerator = (uint64_t)remove_cfg->irremove_r_rate_h - (uint64_t)remove_cfg->irremove_r_rate_l;
		negative = 0;
	} else {
		numerator = (uint64_t)remove_cfg->irremove_r_rate_l - (uint64_t)remove_cfg->irremove_r_rate_h;
		negative = 1;
	}
	numerator = numerator * (uint64_t)remove_cfg->irremove_global_rate << 20u;
	rgbir_ptr->coef_r = calc_saturated_division(numerator, denominator, bit_width, negative);

	sen_debug(dev, "[S%d] irremove_r_rate_h %d, irremove_r_rate_l %d, irremove_global_rate %d, clip_val_diff_blc %d, irremove_highlight_r_max %d, coef_r %lld.\n",
			p_ictx->flow_id, remove_cfg->irremove_r_rate_h, remove_cfg->irremove_r_rate_l, remove_cfg->irremove_global_rate,
			p_ictx->clip_val_diff_blc, remove_cfg->irremove_highlight_r_max, rgbir_ptr->coef_r);

	denominator = (uint64_t)p_ictx->clip_val_diff_blc - (uint32_t)remove_cfg->irremove_highlight_g_max;
	if (remove_cfg->irremove_g_rate_h >= remove_cfg->irremove_g_rate_l) {
		numerator = (uint64_t)remove_cfg->irremove_g_rate_h - (uint64_t)remove_cfg->irremove_g_rate_l;
		negative = 0;
	} else {
		numerator = (uint64_t)remove_cfg->irremove_g_rate_l - (uint64_t)remove_cfg->irremove_g_rate_h;
		negative = 1;
	}
	numerator = numerator * (uint64_t)remove_cfg->irremove_global_rate << 20u;
	rgbir_ptr->coef_g = calc_saturated_division(numerator, denominator, bit_width, negative);

	sen_debug(dev, "[S%d] irremove_g_rate_h %d, irremove_g_rate_l %d, irremove_global_rate %d, clip_val_diff_blc %d, irremove_highlight_g_max %d, coef_g %lld.\n",
			p_ictx->flow_id, remove_cfg->irremove_g_rate_h, remove_cfg->irremove_g_rate_l, remove_cfg->irremove_global_rate,
			p_ictx->clip_val_diff_blc, remove_cfg->irremove_highlight_g_max, rgbir_ptr->coef_g);

	denominator = (uint64_t)p_ictx->clip_val_diff_blc - (uint32_t)remove_cfg->irremove_highlight_b_max;
	if (remove_cfg->irremove_b_rate_h >= remove_cfg->irremove_b_rate_l) {
		numerator = (uint64_t)remove_cfg->irremove_b_rate_h - (uint64_t)remove_cfg->irremove_b_rate_l;
		negative = 0;
	} else {
		numerator = (uint64_t)remove_cfg->irremove_b_rate_l - (uint64_t)remove_cfg->irremove_b_rate_h;
		negative = 1;
	}
	numerator = numerator * (uint64_t)remove_cfg->irremove_global_rate << 20u;
	rgbir_ptr->coef_b = calc_saturated_division(numerator, denominator, bit_width, negative);

	sen_debug(dev, "[S%d] irremove_b_rate_h %d, irremove_b_rate_l %d, irremove_global_rate %d, clip_val_diff_blc %d, irremove_highlight_b_max %d, coef_b %lld.\n",
			p_ictx->flow_id, remove_cfg->irremove_b_rate_h, remove_cfg->irremove_b_rate_l, remove_cfg->irremove_global_rate,
			p_ictx->clip_val_diff_blc, remove_cfg->irremove_highlight_b_max, rgbir_ptr->coef_b);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	shift_cfg = (iq_cim_rgbir_shift_config_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_CIM_RGBIR_SHIFT, &rows, &cols, &width);
	size = rows * cols * width;
	if ((shift_cfg != NULL) && (size >= sizeof(iq_cim_rgbir_shift_config_t))) {
		// update shift_cfg
		rgbir_ptr->dec_shift_bit = shift_cfg->dec_shift_bit;
		rgbir_ptr->cpd_shift_bit = shift_cfg->cpd_shift_bit;
	} else {
		sen_debug(dev, "[S%d] CALIBRATION_CIM_RGBIR_SHIFT param is not right.\n", p_ictx->flow_id);
		rgbir_ptr->dec_shift_bit = 0;
		rgbir_ptr->cpd_shift_bit = 0;
	}

	return HB_IQ_SUCCESS;
}

static int32_t sensor_iq_update_ynr_2dnr_image_param(sensor_iq_ctx_ptr_t p_ictx)
{
	int32_t ret = 0;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	ret = sensor_iq_calc_2dnr_param(p_ictx, &p_ictx->ynr_info);
	if (ret) {
		ret = (ret == -HB_IQ_NOT_INIT) ? HB_IQ_SUCCESS: ret;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit_flag;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ret = ((struct ynr_interface_ops *)(ynr_ops->cops))->hobot_ynr_set_device_noise_reduction_parameter(p_ictx->flow_id, 0, &p_ictx->ynr_info, YNR_2D_CHOOSE);
	if (ret < HB_IQ_SUCCESS) {
		sen_debug(dev, "[S%d] sensor iq update ynr param is not success.\n", p_ictx->flow_id);
	} else {
		ret = 0;
	}

err_exit_flag:
	return ret;
}

static int32_t sensor_iq_update_ynr_3dnr_image_param(sensor_iq_ctx_ptr_t p_ictx)
{
	int32_t ret = 0;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	ret = sensor_iq_calc_3dnr_param(p_ictx, &p_ictx->ynr_info);
	if (ret) {
		ret = (ret == -HB_IQ_NOT_INIT) ? HB_IQ_SUCCESS: ret;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit_flag;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ret = ((struct ynr_interface_ops *)(ynr_ops->cops))->hobot_ynr_set_device_noise_reduction_parameter(p_ictx->flow_id, 0, &p_ictx->ynr_info, YNR_3D_CHOOSE);
	if (ret < HB_IQ_SUCCESS) {
		sen_debug(dev, "[S%d] sensor iq update ynr param is not success.\n", p_ictx->flow_id);
	} else {
		ret = 0;
	}

err_exit_flag:
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t sensor_iq_update_ynr_image_param(sensor_iq_ctx_ptr_t p_ictx)
{
	int32_t ret_2dnr = 0;
	int32_t ret_3dnr = 0;
	uint32_t status = 0u;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	status = ((struct ynr_interface_ops *)(ynr_ops->cops))->hobot_ynr_get_status(p_ictx->flow_id, 0);
	if (status == 0u) {
		if ((p_ictx->ynr_2dnr_status != 0u) || (p_ictx->ynr_3dnr_status != 0u)) {
			sen_debug(dev, "[S%d] sensor iq check ynr param is not valid.\n", p_ictx->flow_id);
		}
		return 0;
	}

	ret_2dnr = sensor_iq_update_ynr_2dnr_image_param(p_ictx);
	if (ret_2dnr < HB_IQ_SUCCESS) {
		sen_err(dev, "[S%d] sensor iq update 2dnr param is not success.\n", p_ictx->flow_id);
	}

	ret_3dnr = sensor_iq_update_ynr_3dnr_image_param(p_ictx);
	if (ret_3dnr < HB_IQ_SUCCESS) {
		sen_err(dev, "[S%d] sensor iq update 3dnr param is not success.\n", p_ictx->flow_id);
	}

	return (ret_2dnr + ret_3dnr);
}

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t sensor_iq_update_ynr_frame_deviation_param(sensor_iq_ctx_ptr_t p_ictx)
{
	int32_t ret = 0;
	uint32_t rows = 0;
	uint32_t cols = 0;
	uint32_t width = 0;
	uint32_t size = 0;
	uint32_t *cfg = NULL;
	uint32_t status = 0u;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	status = ((struct ynr_interface_ops *)(ynr_ops->cops))->hobot_ynr_get_status(p_ictx->flow_id, 0);
	if (status == 0u) {
		if (p_ictx->ynr_3dnr_status != 0u) {
			sen_debug(dev, "[S%d] sensor iq check ynr param is not valid.\n", p_ictx->flow_id);
		}
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cfg = (uint32_t *)sensor_iq_get_calib_data(p_ictx, CALIBRATION_YNR_3DNR_FRAME_DEVIATION_LUT, &rows, &cols,
						   &width);
	size = rows * cols;
	if ((cfg != NULL) && (size > 0u)) {
		if ((cfg[0] > 5u) || (cfg[0] == 0u)) {
			cfg[0] = 3u;
		}
		p_ictx->tnr_frame_deviation = cfg[0];
	} else {
		sen_debug(dev, "[S%d] 3DNR_FRAME_DEVIATION_LUT param is not right.\n", p_ictx->flow_id);
		p_ictx->tnr_frame_deviation = 3;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit_flag;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ret = ((struct ynr_interface_ops *)(ynr_ops->cops))->hobot_ynr_set_reference_frame_deviation_range(p_ictx->flow_id, 0,
									     p_ictx->tnr_frame_deviation);
	if (ret < HB_IQ_SUCCESS) {
		sen_debug(dev, "[S%d] sensor iq update ynr param is not success.\n", p_ictx->flow_id);
	} else {
		sen_debug(dev, "[S%d] sensor iq update deviation_lut param is %d.\n", p_ictx->flow_id, p_ictx->tnr_frame_deviation);
		ret = 0;
	}

err_exit_flag:
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t sensor_iq_update_dec_image_param(sensor_iq_ctx_ptr_t p_ictx)
{
	int32_t ret = HB_IQ_SUCCESS;
	uint32_t module_type = (uint32_t)CIM_ISP_DEC;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ret = ((struct cim_interface_ops *)(cim_ops->cops))->cim_check_module_support(p_ictx->flow_id, module_type);
	if (ret != 1) {
		ret = 0;
		if (p_ictx->dec_status != 0u) {
			sen_debug(dev, "[S%d] sensor iq check dec param is not valid.\n", p_ictx->flow_id);
		}
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit_flag;
	}

	ret = sensor_iq_calc_cim_dec_param(p_ictx, &p_ictx->dec_info);
	if (ret) {
		ret = (ret == -HB_IQ_NOT_INIT) ? HB_IQ_SUCCESS: ret;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit_flag;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ret = ((struct cim_interface_ops *)(cim_ops->cops))->cim_isp_update_calib_param(p_ictx->flow_id, module_type, &p_ictx->dec_info);
	if (ret < HB_IQ_SUCCESS) {
		sen_debug(dev, "[S%d] sensor iq update dec param is not success.\n", p_ictx->flow_id);
	} else {
		ret = 0;
	}

err_exit_flag:
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t sensor_iq_update_cpd_image_param(sensor_iq_ctx_ptr_t p_ictx)
{
	int32_t ret = HB_IQ_SUCCESS;
	uint32_t module_type = (uint32_t)CIM_ISP_CPD;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ret = ((struct cim_interface_ops *)(cim_ops->cops))->cim_check_module_support(p_ictx->flow_id, module_type);
	if (ret != 1) {
		ret = 0;
		if (p_ictx->cpd_status != 0u) {
			sen_debug(dev, "[S%d] sensor iq check cpd param is not valid.\n", p_ictx->flow_id);
		}
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit_flag;
	}

	ret = sensor_iq_calc_cim_cpd_param(p_ictx, &p_ictx->cpd_info);
	if (ret) {
		ret = (ret == -HB_IQ_NOT_INIT) ? HB_IQ_SUCCESS: ret;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit_flag;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ret = ((struct cim_interface_ops *)(cim_ops->cops))->cim_isp_update_calib_param(p_ictx->flow_id, module_type, &p_ictx->cpd_info);
	if (ret < HB_IQ_SUCCESS) {
		sen_debug(dev, "[S%d] sensor iq update cpd param is not success.\n", p_ictx->flow_id);
	} else {
		ret = 0;
	}

err_exit_flag:
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01S
static int32_t sensor_iq_update_dpc_image_param(sensor_iq_ctx_ptr_t p_ictx)
{
	int32_t ret = HB_IQ_SUCCESS;
	uint32_t module_type = (uint32_t)CIM_ISP_DPC;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ret = ((struct cim_interface_ops *)(cim_ops->cops))->cim_check_module_support(p_ictx->flow_id, module_type);
	if (ret != 1) {
		ret = 0;
		if (p_ictx->dpc_status != 0u) {
			sen_debug(dev, "[S%d] sensor iq check dpc param is not valid.\n", p_ictx->flow_id);
		}
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit_flag;
	}

	ret = sensor_iq_calc_cim_dpc_param(p_ictx, &p_ictx->dpc_info);
	if (ret) {
		ret = (ret == -HB_IQ_NOT_INIT) ? HB_IQ_SUCCESS: ret;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit_flag;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ret = ((struct cim_interface_ops *)(cim_ops->cops))->cim_isp_update_calib_param(p_ictx->flow_id, module_type, &p_ictx->dpc_info);
	if (ret < HB_IQ_SUCCESS) {
		sen_debug(dev, "[S%d] sensor iq update dpc param is not success.\n", p_ictx->flow_id);
	} else {
		ret = 0;
	}

err_exit_flag:
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t sensor_iq_update_blc_image_param(sensor_iq_ctx_ptr_t p_ictx)
{
	int32_t ret = HB_IQ_SUCCESS;
	uint32_t module_type = (uint32_t)CIM_ISP_BLC;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ret = ((struct cim_interface_ops *)(cim_ops->cops))->cim_check_module_support(p_ictx->flow_id, module_type);
	if (ret != 1) {
		ret = 0;
		if (p_ictx->blc_status != 0u) {
			sen_debug(dev, "[S%d] sensor iq check blc param is not valid.\n", p_ictx->flow_id);
		}
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit_flag;
	}

	ret = sensor_iq_calc_cim_blc_param(p_ictx, &p_ictx->blc_info);
	if (ret) {
		ret = (ret == -HB_IQ_NOT_INIT) ? HB_IQ_SUCCESS: ret;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit_flag;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ret = ((struct cim_interface_ops *)(cim_ops->cops))->cim_isp_update_calib_param(p_ictx->flow_id, module_type, &p_ictx->blc_info);
	if (ret < HB_IQ_SUCCESS) {
		sen_debug(dev, "[S%d] sensor iq update blc param is not success.\n", p_ictx->flow_id);
	} else {
		ret = 0;
	}

err_exit_flag:
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t sensor_iq_update_rgbir_image_param(sensor_iq_ctx_ptr_t p_ictx)
{
	int32_t ret = HB_IQ_SUCCESS;
	uint32_t module_type = (uint32_t)CIM_ISP_RGBIR;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ret = ((struct cim_interface_ops *)(cim_ops->cops))->cim_check_module_support(p_ictx->flow_id, module_type);
	if (ret != 1) {
		ret = 0;
		if (p_ictx->rgbir_status != 0u) {
			sen_debug(dev, "[S%d] sensor iq check rgbir param is not valid.\n", p_ictx->flow_id);
		}
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit_flag;
	}

	ret = sensor_iq_calc_cim_rgbir_param(p_ictx, &p_ictx->rgbir_info);
	if (ret) {
		ret = (ret == -HB_IQ_NOT_INIT) ? HB_IQ_SUCCESS: ret;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit_flag;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ret = ((struct cim_interface_ops *)(cim_ops->cops))->cim_isp_update_calib_param(p_ictx->flow_id, module_type, &p_ictx->rgbir_info);
	if (ret < HB_IQ_SUCCESS) {
		sen_debug(dev, "[S%d] sensor iq update rgbir param is not success.\n", p_ictx->flow_id);
	} else {
		ret = 0;
	}

err_exit_flag:
	return ret;
}

static int32_t sensor_iq_update_dynamic_image_param(sensor_iq_ctx_ptr_t p_ictx)
{
	int32_t ret = HB_IQ_SUCCESS;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);
	uint32_t flag = 0u;

	// data is not update
	if (p_ictx->update_dynamic_flag == 0u) {
		return ret;
	}

	p_ictx->update_dynamic_flag = 0;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	ret = sensor_iq_update_ynr_image_param(p_ictx);
	if (ret != 0) {
		flag |= 1u << 0u;
	}
#endif

	ret = sensor_iq_update_blc_image_param(p_ictx);
	if (ret != 0) {
		flag |= 1u << 1u;
	}

	if (flag != 0u) {
		sen_debug(dev, "[S%d] update dynamic param is not success, flag is %d.\n",
			p_ictx->flow_id, flag);
		p_ictx->update_dynamic_flag = 1;
		ret = -HB_IQ_FAILURE;
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t sensor_iq_update_all_image_param(sensor_iq_ctx_ptr_t p_ictx)
{
	int32_t ret = HB_IQ_SUCCESS;
	struct os_dev *dev = sensor_osdev_get(p_ictx->flow_id);
	uint32_t flag = 0u;

	// data is not update
	if (p_ictx->update_all_flag == 0u) {
		return ret;
	}

	p_ictx->update_all_flag = 0u;
	p_ictx->update_dynamic_flag = 0u;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	ret = sensor_iq_update_ynr_frame_deviation_param(p_ictx);
	if (ret != 0) {
		flag |= 1u << 0u;
	}
	ret = sensor_iq_update_ynr_image_param(p_ictx);
	if (ret != 0) {
		flag |= 1u << 1u;
	}
#endif
	ret = sensor_iq_update_dec_image_param(p_ictx);
	if (ret != 0) {
		flag |= 1u << 2u;
	}
	ret = sensor_iq_update_cpd_image_param(p_ictx);
	if (ret != 0) {
		flag |= 1u << 3u;
	}
	ret = sensor_iq_update_blc_image_param(p_ictx);
	if (ret != 0) {
		flag |= 1u << 4u;
	}
	ret = sensor_iq_update_dpc_image_param(p_ictx);
	if (ret != 0) {
		flag |= 1u << 5u;
	}
	ret = sensor_iq_update_rgbir_image_param(p_ictx);
	if (ret != 0) {
		flag |= 1u << 6u;
	}

	if (flag != 0u) {
		sen_debug(dev, "[S%d] update all param is not success, flag 0x%x, all_flag %d, dynamic_flag %d.\n",
			p_ictx->flow_id, flag, p_ictx->update_all_flag, p_ictx->update_dynamic_flag);
		p_ictx->update_all_flag = 1u;
		p_ictx->update_dynamic_flag = 1u;
		ret = -HB_IQ_FAILURE;
	}

	return ret;
}

static void sensor_iq_init_cim_param(cim_isp_blc_param_t *blc_info, cim_isp_dec_param_t *dec_info,
				     cim_isp_cpd_param_t *cpd_info, cim_isp_dpc_param_t *dpc_info,
				     cim_isp_rgbir_param_t *rgbir_info)
{
	blc_info->blc_on = 0;
	blc_info->blc_add_back_on = 0;
	dec_info->dec_on = 0;
	cpd_info->cpd_on = 0;
	dpc_info->dpc_on = 0;
	rgbir_info->rgbir_remosaic_on = 0;
}

static void sensor_iq_init_ynr_param(struct hobot_ynr_channel_config_data *ynr_info)
{
	ynr_info->ch0_nr2d_en = 0;
	ynr_info->ch0_nr3d_en = 0;
}

void sensor_iq_init_ops(void)
{
	cim_ops = sensor_iq_get_cim_func_ops();
	ynr_ops = sensor_iq_get_ynr_func_ops();
}

static void sensor_param_update(uint32_t flow_id, sensor_iq_ctx_ptr_t p_ictx)
{
	int32_t ret = HB_IQ_SUCCESS;
	struct _setting_param_t sensor_para = {0};

	// update sensor info
	ret = common_get_param(flow_id, &sensor_para);
	p_ictx->exposure_max_bit_width = sensor_para.exposure_max_bit_width;

	// max bit width == 24
	if (p_ictx->exposure_max_bit_width > 24u) {
		p_ictx->exposure_max_bit_width = 24u;
	}

	if (p_ictx->exposure_max_bit_width == 0u) {
		p_ictx->exposure_max_bit_width = 20u;
	}
}

// user by sensor iq other files
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void sensor_iq_init_image_param(uint32_t flow_id)
{
	int32_t ret = HB_IQ_SUCCESS;
	struct os_dev *dev =sensor_osdev_get(flow_id);

	// get iq ctx
	sensor_iq_ctx_ptr_t p_ictx = sensor_iq_get_ctx(flow_id);

	if (p_ictx == NULL) {
		return;
	}

	// init rgbir param
	p_ictx->calib.used_id = (uint32_t)RGB_Mode;
	p_ictx->calib_sw_mode = (uint32_t)RGB_Mode;
	p_ictx->calib_ir_remove_ratio = 0xffu;
	p_ictx->clip_val_diff_blc = 0xfffffu;
	p_ictx->tnr_frame_deviation = 3u;

	p_ictx->update_all_flag = 1u;
	p_ictx->update_dynamic_flag = 0u;
	p_ictx->iq_fireware_free = 0u;

	p_ictx->blc_status = IQ_STATUS_INIT;
	p_ictx->dec_status = IQ_STATUS_INIT;
	p_ictx->cpd_status = IQ_STATUS_INIT;
	p_ictx->rgbir_status = IQ_STATUS_INIT;
	p_ictx->dpc_status = IQ_STATUS_INIT;
	p_ictx->ynr_2dnr_status = IQ_STATUS_INIT;
	p_ictx->ynr_3dnr_status = IQ_STATUS_INIT;

	// update sensor param
	sensor_param_update(flow_id, p_ictx);

	sensor_iq_init_cim_param(&p_ictx->blc_info, &p_ictx->dec_info, &p_ictx->cpd_info, &p_ictx->dpc_info,
				 &p_ictx->rgbir_info);
	sensor_iq_init_ynr_param(&p_ictx->ynr_info);
	// check calibration is right or not
	sensor_iq_tuning_param_check(p_ictx);

	// if update cim_isp/ynr failed, update again;
	ret = sensor_iq_update_all_image_param(p_ictx);
	if (ret != 0) {
		sen_err(dev, "[S%d] tuning param init failed.\n", flow_id);
	}
}

/**
 * @NO{S10E02C09I}
 * @ASIL{B}
 * @brief Get calibration lut info from iq
 *
 * @param[in] flow_id: data flow path number
 *                   range: [0, SENSOR_IQ_MAX_CTX_NUM);
 * @param[in] index: calibration lut index
 *                   range: [0,IQ_CALIBRATION_TOTAL_SIZE;
 * @param[out] lut: calibration info lut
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t sensor_iq_get_calibration_data(uint32_t flow_id, uint32_t index, calib_table *lut)
{
	int32_t result = HB_IQ_SUCCESS;
	uint32_t rows = 0;
	uint32_t cols = 0;
	uint32_t width = 0;

	// get iq ctx
	sensor_iq_ctx_ptr_t p_ictx = sensor_iq_get_ctx(flow_id);
	struct os_dev *dev = sensor_osdev_get(flow_id);
	if (p_ictx == NULL) {
		return -HB_IQ_FAILURE;
	}

	if (index >= IQ_CALIBRATION_TOTAL_SIZE) {
		sen_err(dev, "[S%d] trying to get an access with an invalid LUT index %d\n", flow_id, index);
		return -HB_IQ_FAILURE;
	}

	// update an internal look-up table
	lut->ptr = sensor_iq_get_calib_data(p_ictx, index, &rows, &cols, &width);
	lut->rows = (uint16_t)rows;
	lut->cols = (uint16_t)cols;
	lut->width = (uint16_t)width;
	sen_debug(dev, "[S%d] lut ptr %pK, rows %d, cols %d, width %d\n", flow_id, lut->ptr, lut->rows, lut->cols,
		 lut->width);

	if (lut->ptr == NULL) {
		result = -HB_IQ_FAILURE;
	}

	return result;
}

/**
 * @NO{S10E02C09I}
 * @ASIL{B}
 * @brief Set ae info to iq
 *
 * @param[in] flow_id: data flow path number
 *                   range: [0, SENSOR_IQ_MAX_CTX_NUM);
 * @param[in] line: sensor exposure time
 * @param[in] again: sensor analog gain
 * @param[in] dgain: sensor digital gain
 * @param[in] isp_dgain: isp digital gain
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
int32_t sensor_iq_set_exposure_param(uint32_t flow_id, uint32_t line, uint32_t again, uint32_t dgain,
				     uint32_t isp_dgain)
{
	int32_t ret = HB_IQ_SUCCESS;
	int32_t ret1 = HB_IQ_SUCCESS;

	sensor_iq_ctx_ptr_t p_ictx = sensor_iq_get_ctx(flow_id);
	if (p_ictx == NULL) {
		return -HB_IQ_FAILURE;
	}

	if (p_ictx->iq_fireware_free != 0u) {
		return ret;
	}

	// update ae param
	sensor_iq_update_ae_param(p_ictx, line, again, dgain, isp_dgain);

	// calic cim-isp/ynr data
	ret = sensor_iq_update_all_image_param(p_ictx);

	ret1 = sensor_iq_update_dynamic_image_param(p_ictx);

	return (ret == 0) ? ret1 : ret;
}

/**
 * @NO{S10E02C09I}
 * @ASIL{B}
 * @brief Get/Set calibration info
 *
 * @param[in] flow_id: data flow path number
 *                   range: [0, SENSOR_IQ_MAX_CTX_NUM);
 * @param[in] id: calibration lut index
 * @param[in] direction: set mode or get mode select
 * @param[in] data_size: data lut size
 * @param[in] data: set mode, input lut data
 * @param[out] data: get mode, output lut data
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t sensor_iq_api_calibration(uint32_t flow_id, uint32_t id, uint32_t direction, void *data, uint32_t data_size)
{
	int32_t result = HB_IQ_SUCCESS;

	// get iq ctx
	sensor_iq_ctx_ptr_t p_ictx = sensor_iq_get_ctx(flow_id);
	struct os_dev *dev = sensor_osdev_get(flow_id);

	if (p_ictx == NULL) {
		sen_err(dev, "[S%d] get calibration p_ictx is error.\n", flow_id);
		return -HB_IQ_FAILURE;
	}
	dev = sensor_osdev_get(p_ictx->flow_id);

	if (id >= IQ_CALIBRATION_TOTAL_SIZE) {
		sen_err(dev, "[S%d] trying to get an access with an invalid LUT index %d.\n", flow_id, id);
		return -HB_IQ_FAILURE;
	}

	// update an internal look-up table
	result = sensor_iq_calibration_update(p_ictx, id, direction, data, data_size);
	if ((direction == HB_IQ_COMMAND_GET) || (result != HB_IQ_SUCCESS)) {
		return result;
	}

	// check calibration is right or not
	sensor_iq_tuning_param_check(p_ictx);
	// set update flag
	p_ictx->update_all_flag = 1u;

	return result;
}

/**
 * @NO{S10E02C09I}
 * @ASIL{B}
 * @brief change calibration mode
 *
 * @param[in] flow_id: data flow path number
 *                   range: [0, SENSOR_IQ_MAX_CTX_NUM);
 * @param[in] mode: calibration mode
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t sensor_iq_change_rgbir_mode(uint32_t flow_id, color_mode_t mode)
{
	int32_t ret = HB_IQ_SUCCESS;
	// calic cim-isp/ynr data
	sensor_iq_ctx_ptr_t p_ictx = sensor_iq_get_ctx(flow_id);
	struct os_dev *dev = NULL;

	if (p_ictx == NULL) {
		return -HB_IQ_FAILURE;
	}
	dev = sensor_osdev_get(p_ictx->flow_id);

	// change calib mode
	switch (mode) {
	case RGB_Mode:
		p_ictx->calib_sw_mode = (uint32_t)RGB_Mode;
		break;
	case GREY_Mode:
		p_ictx->calib_sw_mode = (uint32_t)GREY_Mode;
		break;
	default:
		sen_err(dev, "[S%d]: mode %d is not right.\n", flow_id, mode);
		break;
	}

	sen_debug(dev, "[S%d]: sw mode to %d.\n", flow_id, p_ictx->calib_sw_mode);

	// set update flag
	p_ictx->update_all_flag = 1u;
	return ret;
}

/**
 * @NO{S10E02C09I}
 * @ASIL{B}
 * @brief start flow
 *
 * @param[in] flow_id: data flow path number
 *                   range: [0, SENSOR_IQ_MAX_CTX_NUM);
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
int32_t sensor_iq_start_flow(uint32_t flow_id)
{
	int32_t ret = HB_IQ_SUCCESS;
	// get iq ctx
	sensor_iq_ctx_ptr_t p_ictx = sensor_iq_get_ctx(flow_id);
	struct os_dev *dev = (p_ictx != NULL) ? sensor_osdev_get(p_ictx->flow_id) : NULL;

	if (p_ictx == NULL) {
		return -HB_IQ_FAILURE;
	}

	// update sensor param
	sensor_param_update(flow_id, p_ictx);

	// if update cim_isp/ynr failed, update again;
	ret = sensor_iq_update_all_image_param(p_ictx);
	if (ret) {
		sen_err(dev, "[S%d] tuning param init failed.\n", flow_id);
	}

	return ret;
}

/**
 * @NO{S10E02C09I}
 * @ASIL{B}
 * @brief get_calib_name
 *
 * @param[in] flow_id: data flow path number
 *                   range: [0, SENSOR_IQ_MAX_CTX_NUM);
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
int32_t sensor_iq_get_calib_name(uint32_t flow_id, char *name, uint32_t size)
{
	int32_t ret = HB_IQ_SUCCESS;
	uint32_t len = size > IQ_CALIB_NUM_LENGTH ? IQ_CALIB_NUM_LENGTH : size;
	static char t_name[] = "calib_diable";
	// get iq ctx
	sensor_iq_ctx_ptr_t p_ictx = sensor_iq_get_ctx(flow_id);
	if ((p_ictx == NULL) || (name == NULL)) {
		return -HB_IQ_FAILURE;
	}

	if (p_ictx->calib.initialized != 0u) {
		memcpy(name, p_ictx->name, len);
	} else {
		memcpy(name, t_name, sizeof(t_name));
	}

	return ret;
}

/**
 * @NO{S10E02C09I}
 * @ASIL{B}
 * @brief change rgbir ir remove remove ratio.
 *
 * @param[in] flow_id: data flow path number
 *              flag: update irremove remove ratio flag
 *              ratio: irremove ratio.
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
int32_t sensor_iq_set_ir_remove_ratio(uint32_t flow_id, uint32_t flag, uint32_t ratio)
{
	int32_t ret = HB_IQ_SUCCESS;
	// get iq ctx
	sensor_iq_ctx_ptr_t p_ictx = sensor_iq_get_ctx(flow_id);
	struct os_dev *dev = NULL;

	if (p_ictx == NULL) {
		return -HB_IQ_FAILURE;
	}
	dev = sensor_osdev_get(p_ictx->flow_id);

	if (flag) {
		p_ictx->calib_ir_remove_ratio = ratio;
	} else {
		p_ictx->calib_ir_remove_ratio = 0xff;
	}

	sen_debug(dev, "[S%d]: irremove ratio change to %d, flag %d.\n", flow_id, ratio, flag);

	// set update flag
	p_ictx->update_all_flag = 1u;

	return ret;
}

int32_t sensor_iq_set_fireware_status(uint32_t flow_id, uint32_t status)
{
	int32_t ret = HB_IQ_SUCCESS;

	// get iq ctx
	sensor_iq_ctx_ptr_t p_ictx = sensor_iq_get_ctx(flow_id);
	struct os_dev *dev = NULL;

	if (p_ictx == NULL) {
		return -HB_IQ_FAILURE;
	}
	dev = sensor_osdev_get(p_ictx->flow_id);

	// set update flag
	p_ictx->iq_fireware_free = status;
	if (status == 0u) {
		p_ictx->update_all_flag = 1u;
	}

	sen_debug(dev, "[S%d]: sensor iq fireware change to %d.\n", flow_id, status);
	return ret;
}
