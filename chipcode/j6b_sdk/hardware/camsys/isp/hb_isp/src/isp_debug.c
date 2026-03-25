/**
 * @file: isp_supply_driver.c
 * @
 * @NO{S08E01C07}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#include "acamera_logger.h"
#include "isp_supply_driver.h"
#include "hb_comm_isp.h"
#include "acamera_command_api.h"
#include "isp_drv.h"
#include "acamera_command_api_impl.h"
#include "awb_statistics.h"
#include "ae_statistics.h"
#include "ae5bin_statistics.h"
#include "isp_context.h"
#include "isp_frameid.h"
#include "module_ctrl.h"
#include "hobot_sensor_iq_api.h"
#include "isp.h"
#include "runtime_initialization_settings.h"
#include "isp_debug.h"

#ifdef __linux
#include <linux/seq_file.h>
#include <linux/proc_fs.h>
#endif

extern acamera_settings settings[ISP_IP_MAX][FIRMWARE_CONTEXT_NUMBER];


/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief timer handler
 *
 * @param[in] arg: isp_hw_ctx_t;
 * @param[out] None
 *
 * @retval osal_timer_fn_ret_t: ret_val
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
/* code review E1: internal logic function, no need error return */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_timer_fn_ret_t timer_handler_frame_rate_stat(void *arg)
{
	int32_t ret;
	uint32_t tmr_state = OSAL_TIMER_NORESTART;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	uint32_t counter = 0;
	uint32_t i;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	isp_hw_ctx_t *p_hw_ctx = (isp_hw_ctx_t *)arg;

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
	for (i = 0; i < (uint32_t)FIRMWARE_CONTEXT_NUMBER; i++) {
		if (i < MODULE_MCFE_INPUT_PORT_MAX) {
			p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, (uint32_t)i);
			if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
				LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null!\n", p_hw_ctx->hw_id, i); /*PRQA S 3335*/
				tmr_state = OSAL_TIMER_NORESTART;
				return tmr_state;
			}

				//slot0~3,use the hw counter
			ret = isp_drv_get_input_port_counter(p_hw_ctx->hw_id, (uint32_t)i, &counter);
			if (HB_SUCCESS != ret) {
				tmr_state = OSAL_TIMER_NORESTART;
				return tmr_state;
			}

			p_hw_ctx->frame_monitor.input_counter[i] = counter;
		}

		p_hw_ctx->frame_monitor.input_frame[i] =
			p_hw_ctx->frame_monitor.input_counter[i] - p_hw_ctx->frame_monitor.last_input_counter[i];
		p_hw_ctx->frame_monitor.slot_mcbe_frame[i] = p_hw_ctx->frame_monitor.slot_mcbe_counter[i] -
							     p_hw_ctx->frame_monitor.last_slot_mcbe_counter[i];

		p_hw_ctx->frame_monitor.last_input_counter[i] = p_hw_ctx->frame_monitor.input_counter[i];
		p_hw_ctx->frame_monitor.last_slot_mcbe_counter[i] = p_hw_ctx->frame_monitor.slot_mcbe_counter[i];
	}

	p_hw_ctx->frame_monitor.safety_slot_mcbe_frame = p_hw_ctx->frame_monitor.safety_slot_mcbe_counter -
							 p_hw_ctx->frame_monitor.last_safety_slot_mcbe_counter;
	p_hw_ctx->frame_monitor.last_safety_slot_mcbe_counter = p_hw_ctx->frame_monitor.safety_slot_mcbe_counter;

	if (0 != osal_atomic_read(&p_hw_ctx->isp_open_cnt)) {
		tmr_state = osal_timer_restart(&p_hw_ctx->timer, SOFT_TIMER_PIT_10S);
	}

	return tmr_state;
}


/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief show blanking
 *
 * @param[in] dev: struct device*;
 * @param[in] attr: struct device_attribute*;
 * @param[in] buf: char*;
 * @param[out] None
 *
 * @retval osal_timer_fn_ret_t: ret_val
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
ssize_t isp_show_blanking(struct device *dev,
				 struct device_attribute *attr, char *buf)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = (isp_hw_ctx_t *)dev_get_drvdata(dev);

	return (ssize_t)snprintf(buf, 64, "%d\n", p_hw_ctx->isp_blanking);
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief set blanking
 *
 * @param[in] dev: struct device*;
 * @param[in] attr: struct device_attribute*;
 * @param[in] buf: char*;
 * @param[out] None
 *
 * @retval ssize_t: size
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
ssize_t isp_set_blanking(struct device *dev,
				struct device_attribute *attr, const char *buf, size_t size)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = (isp_hw_ctx_t *)dev_get_drvdata(dev);
	p_hw_ctx->isp_blanking = (uint32_t)simple_strtoul(buf, NULL, 0);

	if (p_hw_ctx->isp_blanking > ISP_HBLANK_MAX) {
		LOG(LOG_ERR, "[hw%d]g_isp_blanking = %d out of the range[0, 8191]\n", p_hw_ctx->hw_id, p_hw_ctx->isp_blanking);
		p_hw_ctx->isp_blanking = ISP_HBLANK_DEFAULT;
	}

	return (ssize_t)size;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief set cim crc
 *
 * @param[in] dev: struct device*;
 * @param[in] attr: struct device_attribute*;
 * @param[in] buf: char*;
 * @param[in] size: size_t;
 * @param[out] None
 *
 * @retval ssize_t: size
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
ssize_t isp_set_cim_crc(struct device *dev,
				struct device_attribute *attr, const char *buf, size_t size)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint32_t hw_id, slot_id;

	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	int32_t ret = 0;
	uint32_t flow_id;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = (isp_hw_ctx_t *)dev_get_drvdata(dev);
	flow_id = (uint32_t)simple_strtoul(buf, NULL, 0);

	ret = isp_get_hw_id_slot_id(flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_WARNING, "[S%d]is not start, ret = %d", flow_id, ret);
		return (ssize_t)size;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return (ssize_t)size;
	}

	if (HB_FALSE == p_isp_ctx->is_remote) {
		LOG(LOG_WARNING, "[hw%d][slot%d][S%d]local sensor is not support", hw_id, slot_id, flow_id);
		return (ssize_t)size;
	}

	p_isp_ctx->cimdma_crc_drop = HB_TRUE;
	LOG_PR_INFO("[hw%d][slot%d]sys ctrl enable crc mismatch to drop frame", hw_id, slot_id);

	return (ssize_t)size;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief 3a version store
 *
 * @param[in] dev: struct device*;
 * @param[in] attr: struct device_attribute*;
 * @param[in] buf: char*;
 * @param[in] len: size_t;
 * @param[out] None
 *
 * @retval ssize_t: size
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
ssize_t isp_v3a_store(struct device *dev,
			     struct device_attribute *attr,
			     const char *buf, size_t len)
{
	isp_fw_ctx_t *p_fw_ctx = HB_NULL;
	p_fw_ctx = isp_drv_get_fw_ctx();
	if ((isp_fw_ctx_t *)HB_NULL == p_fw_ctx) {
		LOG(LOG_ERR, "p_fw_ctx is = %pK null!\n", p_fw_ctx);

		return (ssize_t)HB_FAILURE;
	}
	size_t size = len;
	if (len > ISP_3A_VER_LENGTH) {
		size = ISP_3A_VER_LENGTH;
	}
	memcpy(p_fw_ctx->arm3a_version, buf, size);

	return (ssize_t)len;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief 3a version show
 *
 * @param[in] dev: struct device*;
 * @param[in] attr: struct device_attribute*;
 * @param[in] buf: char*;
 * @param[out] None
 *
 * @retval ssize_t: size
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
ssize_t isp_v3a_show(struct device *dev,
			    struct device_attribute *attr, char *buf)
{
	int32_t len = 0;
	isp_fw_ctx_t *p_fw_ctx = HB_NULL;
	p_fw_ctx = isp_drv_get_fw_ctx();
	if ((isp_fw_ctx_t *)HB_NULL == p_fw_ctx) {
		LOG(LOG_ERR, "p_fw_ctx is = %pK null!\n", p_fw_ctx);

		return (ssize_t)HB_FAILURE;
	}
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[0], ISP_3A_VER_LENGTH, "%s\n", p_fw_ctx->arm3a_version);

	return (ssize_t)len;
}


/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply isp hdr mode change
 *
 * @param[in] hdr_mode_e hdr_mode: isp hdr mode;
 * @param[out] None
 *
 * @retval char: isp hdr mode format char value
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static const char *isp_hdr_mode(hdr_mode_e hdr_mode)
{
	const char *ret;
	switch (hdr_mode) {
	case HDR_MODE_LINEAR:
		ret = "linear";
		break;

	case HDR_MODE_NATIVE:
		ret = "native";
		break;

	case HDR_MODE_2To1_LINE:
		ret = "2to1_line";
		break;

	case HDR_MODE_2To1_FRAME:
		ret = "2to1_frame";
		break;

	case HDR_MODE_3To1_LINE:
		ret = "3to1_line";
		break;

	case HDR_MODE_3To1_FRAME:
		ret = "3to1_frame";
		break;

	case HDR_MODE_4To1_LINE:
		ret = "4to1_line";
		break;

	case HDR_MODE_4To1_FRAME:
		ret = "4to1_frame";
		break;

	default:
		ret = "invaild hdr mode";
		break;
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply isp axi output format change
 *
 * @param[in] isp_axi_output_mode_e axi_output_mode: isp axi output mode;
 * @param[out] None
 *
 * @retval char: isp aix output format char value
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_02
static const char *isp_axi_output_format(isp_axi_output_mode_e axi_output_mode)
{
	const char *ret;
	switch (axi_output_mode) {
	case AXI_OUTPUT_MODE_DISABLE:
		ret = "disable";
		break;

	case AXI_OUTPUT_MODE_RGB888:
		ret = "rgb888";
		break;

	case AXI_OUTPUT_MODE_RAW8:
		ret = "raw8";
		break;

	case AXI_OUTPUT_MODE_RAW10:
		ret = "raw10";
		break;

	case AXI_OUTPUT_MODE_RAW12:
		ret = "raw12";
		break;

	case AXI_OUTPUT_MODE_RAW16:
		ret = "raw16";
		break;

	case AXI_OUTPUT_MODE_RAW16_LSB:
		ret = "raw16_lsb";
		break;

	case AXI_OUTPUT_MODE_RAW24:
		ret = "raw24";
		break;

	case AXI_OUTPUT_MODE_YUV444:
		ret = "yuv444";
		break;

	case AXI_OUTPUT_MODE_YUV422:
		ret = "yuv422";
		break;

	case AXI_OUTPUT_MODE_YUV420:
		ret = "yuv420";
		break;

	case AXI_OUTPUT_MODE_IR8:
		ret = "ir8";
		break;

	case AXI_OUTPUT_MODE_YUV420_RAW12:
		ret = "yuv420_raw12";
		break;

	case AXI_OUTPUT_MODE_YUV422_RAW12:
		ret = "yuv422_raw12";
		break;

	case AXI_OUTPUT_MODE_YUV420_RAW16:
		ret = "yuv420_raw16";
		break;

	case AXI_OUTPUT_MODE_YUV420_RAW16_LSB:
		ret = "yuv420_raw16_lsb";
		break;

	case AXI_OUTPUT_MODE_YUV422_RAW16:
		ret = "yuv422_raw16";
		break;
	case AXI_OUTPUT_MODE_YUV422_RAW16_LSB:
		ret = "yuv422_raw16_lsb";
		break;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	case AXI_OUTPUT_MODE_YUV420_10_8_8:
		ret = "yuv420_10_8_8";
		break;
	case AXI_OUTPUT_MODE_YUV420_12_8_8:
		ret = "yuv420_12_8_8";
		break;
	case AXI_OUTPUT_MODE_YUV422_10_8_8:
		ret = "yuv422_10_8_8";
		break;
	case AXI_OUTPUT_MODE_YUV422_12_8_8:
		ret = "yuv422_12_8_8";
		break;
#endif
	default:
		ret = "invaild";
		break;
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply isp stream output format change
 *
 * @param[in] isp_stream_output_mode_e stream_output_mode: isp stream output mode;
 * @param[out] None
 *
 * @retval char: isp output format char value
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static const char *isp_stream_output_format(uint32_t hw_id, isp_stream_output_mode_e stream_output_mode)
{
	const char *ret;

	if (hw_id >= ISP_IP_MAX) {
		ret = "invaild";
		return ret;
	}

	switch (stream_output_mode) {
	case STREAM_OUTPUT_MODE_DISABLE:
		ret = "disable";
		break;

	case STREAM_OUTPUT_MODE_ENABLE:
		#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
			ret = "yuv420";
		#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
			ret = "yuv422";
		#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
			if (ISP_HW0 == hw_id)
				ret = "yuv422";
			else
				ret = "yuv420";
		#endif
		break;
	default:
		ret = "invaild";
		break;
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply isp hw seq show internel function
 *
 * @param[in] struct seq_file *p_file: point to struct file data;
 * @param[in] uint32_t i: isp slot id;
 * @param[in] uint32_t flow_id：pipeline id ;
 * @param[in] isp_hw_ctx_t *p_hw_ctx: point to isp hw global data;
 * @param[in] isp_ctx_t *p_isp_ctx: point to struct isp_ctx_t global data;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void isp_seq_show_sensor_slot(struct seq_file *p_file, uint32_t i, uint32_t flow_id, isp_hw_ctx_t *p_hw_ctx,
				  isp_ctx_t *p_isp_ctx)
{
	seq_printf(p_file, "%-10s%-16s%-16s%-16s%-12s%-12s\n", "slot", "flow_id", "base_litmmu", "base_phy", "data_width", "buf_num");
	seq_printf(p_file, "%-10d%-16d0x%-14x0x%-16llx%-12d%-12d\n", i, flow_id, settings[p_hw_ctx->hw_id][i].isp_base,
		   settings[p_hw_ctx->hw_id][i].isp_base_u64, p_isp_ctx->ichn_data_width, p_isp_ctx->ochn_attr.buf_num);

	seq_printf(p_file, "%-10s%-16s%-16s%-10s%-12s\n", "slot", "usecase", "mode", "s_Width", "s_Height");
	seq_printf(p_file, "%-10d%-16s%-16s%-10d%-12d\n", i,
		   (HB_TRUE == p_isp_ctx->is_remote) ? "remote" : "local",
		   isp_hdr_mode(p_isp_ctx->isp_attr.hdr_mode), p_isp_ctx->isp_attr.size.width,
		   p_isp_ctx->isp_attr.size.height);

	seq_printf(p_file, "%-10s%-16s%-16s\n", "slot", "axi_output", "stream_output");
	seq_printf(p_file, "%-10d%-16s%-16s\n", i, isp_axi_output_format(p_isp_ctx->ochn_attr.axi_output_mode),
		   isp_stream_output_format(p_hw_ctx->hw_id, p_isp_ctx->ochn_attr.stream_output_mode));

	seq_printf(p_file, "%-10s%-16s%-16s%-10s%-12s%-12s\n", "slot", "input_crop", "rect.x", "rect.y", "rect.width",
		   "rect.height");
	seq_printf(p_file, "%-10d%-16s%-16d%-10d%-12d%-12d\n", i,
		   (HB_TRUE == p_isp_ctx->ichn_attr.input_crop_cfg.enable) ? "enable" : "disable",
		   p_isp_ctx->ichn_attr.input_crop_cfg.rect.x, p_isp_ctx->ichn_attr.input_crop_cfg.rect.y,
		   p_isp_ctx->ichn_attr.input_crop_cfg.rect.width, p_isp_ctx->ichn_attr.input_crop_cfg.rect.height);

	seq_printf(p_file, "%-10s%-16s%-16s%-10s%-12s%-12s\n", "slot", "output_crop", "rect.x", "rect.y", "rect.width",
		   "rect.height");
	seq_printf(p_file, "%-10d%-16s%-16d%-10d%-12d%-12d\n", i,
		   (HB_TRUE == p_isp_ctx->ochn_attr.output_crop_cfg.enable) ? "enable" : "disable",
		   p_isp_ctx->ochn_attr.output_crop_cfg.rect.x, p_isp_ctx->ochn_attr.output_crop_cfg.rect.y,
		   p_isp_ctx->ochn_attr.output_crop_cfg.rect.width, p_isp_ctx->ochn_attr.output_crop_cfg.rect.height);

	seq_printf(p_file, "%-10s%-16s%-16s%-17s\n", "slot", "awb_usernum", "awb_busynum", "awb_freenum");
	seq_printf(p_file, "%-10d%-16d%-16d%-17d\n", i, p_isp_ctx->isp_awb_stat.u32UserNum,
		   p_isp_ctx->isp_awb_stat.u32BusyNum, p_isp_ctx->isp_awb_stat.u32FreeNum);

	seq_printf(p_file, "%-10s%-16s%-16s%-17s\n", "slot", "ae_usernum", "ae_busynum", "ae_freenum");
	seq_printf(p_file, "%-10d%-16d%-16d%-17d\n", i, p_isp_ctx->isp_ae_stat.u32UserNum,
		   p_isp_ctx->isp_ae_stat.u32BusyNum, p_isp_ctx->isp_ae_stat.u32FreeNum);


#ifdef ISP_DEBUG
	if (SCHED_MODE_MANUAL == p_hw_ctx->sched_mode) {
		seq_printf(p_file, "%-10s%-16s%-16s%-17s%-17s\n", "slot", "cur_ustime", "max_ustime", "min_ustime",
			   "avg_ustime");
		seq_printf(p_file, "%-10d%-16lld%-16lld%-17lld%-17lld\n", i, p_isp_ctx->cur_ustime, p_isp_ctx->max_ustime,
			   p_isp_ctx->min_ustime, p_isp_ctx->avg_ustime);
	}
#endif
	seq_printf(p_file, "%-10s%-16s%-16s%-16s\n", "slot", "loss_interrupt", "crc_dead_count", "fusa_occured_drop");
	seq_printf(p_file, "%-10d%-16d%-16d%-16d\n", i, p_isp_ctx->loss_interrupt, p_isp_ctx->crc_dead_count,
		   p_isp_ctx->fusa_drop_count);

	seq_printf(p_file, "%-10s%-16s%-16s%-17s%-17s\n", "slot", "input_counter", "10s/input_frame", "mcbe_counter",
		   "10s/mcbe_frame");
	seq_printf(p_file, "%-10d%-16lld%-16lld%-17lld%-17lld\n", i, p_hw_ctx->frame_monitor.input_counter[i],
		   p_hw_ctx->frame_monitor.input_frame[i], p_hw_ctx->frame_monitor.slot_mcbe_counter[i],
		   p_hw_ctx->frame_monitor.slot_mcbe_frame[i]);

	seq_printf(p_file,
		   "----------------------------------------------------------------------------------------------\n");
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply isp hw seq show function
 *
 * @param[in] struct seq_file *p_file: point to struct file data;
 * @param[in] void *v: point to pass data;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_seq_show(struct seq_file *p_file, void *v)
{
	int32_t ret;
	uint32_t i;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	uint32_t flow_id;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	isp_hw_ctx_t *p_hw_ctx = (isp_hw_ctx_t *)p_file->private;
	uint32_t hw_id = p_hw_ctx->hw_id;

	p_hw_ctx->frame_monitor.active_cnt = 0;

	for (i = 0; i < FIRMWARE_SENSOR_NUMBER; i++) {
		p_isp_ctx = isp_drv_get_ctx(hw_id, (uint32_t)i);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null!\n", hw_id, i);
			return HB_FAILURE;
		}

		if (HB_TRUE != p_isp_ctx->slot_start) {
			continue;
		} else {
			p_hw_ctx->frame_monitor.active_cnt++;
		}
	}

	seq_printf(p_file, "%-18s%-16s%-16s\n", "fw_ctx_count", "active", "inactive");
	seq_printf(p_file, "%-18d%-16d%-16d\n", FIRMWARE_SENSOR_NUMBER, p_hw_ctx->frame_monitor.active_cnt,
		   (uint32_t)FIRMWARE_SENSOR_NUMBER - p_hw_ctx->frame_monitor.active_cnt);

	seq_printf(p_file, "%-18s\n", "sched_mode");
	if (SCHED_MODE_PASS_THRU == p_hw_ctx->sched_mode)
		seq_printf(p_file, "%-18s\n", "pass_thru");
	else
		seq_printf(p_file, "%-18s\n", (SCHED_MODE_TDMF == p_hw_ctx->sched_mode) ? "tdmf" : "soft_manual");
	seq_printf(p_file,
		   "----------------------------------------------------------------------------------------------\n");

#ifdef ISP_STL
	seq_printf(p_file, "%-18s%-16s%-16s\n", "safety_slots", "counter", "10s/counter");
	seq_printf(p_file, "%-18s%-16lld%-16lld\n",
		   (SAFETY_STATUS_START == p_hw_ctx->runtime_bist_status) ? "enable" : "disable",
		   p_hw_ctx->frame_monitor.safety_slot_mcbe_counter, p_hw_ctx->frame_monitor.safety_slot_mcbe_frame);
	seq_printf(p_file,
		   "----------------------------------------------------------------------------------------------\n");
#endif

	for (i = 0; i < FIRMWARE_SENSOR_NUMBER; i++) {
		p_isp_ctx = isp_drv_get_ctx(hw_id, (uint32_t)i);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d] p_isp_ctx is null!\n", hw_id, i);

			return HB_FAILURE;
		}

		if (i < MODULE_MCFE_INPUT_PORT_MAX) {
			if (osal_atomic_read(&p_hw_ctx->isp_open_cnt) != 0) {
				//slot0~3,use the hw counter
				ret = isp_drv_get_input_port_counter(p_hw_ctx->hw_id, (uint32_t)i,
								     &p_hw_ctx->frame_monitor.counter);
				if (HB_SUCCESS != ret) {
					return ret;
				}

				p_hw_ctx->frame_monitor.input_counter[i] = p_hw_ctx->frame_monitor.counter;
			}
		}

		(HB_VOID) isp_get_isp_flow_id(hw_id, i, &flow_id);

		isp_seq_show_sensor_slot(p_file, i, flow_id, p_hw_ctx, p_isp_ctx);
	}

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply isp proc open opts
 *
 * @param[in] struct inode *p_inode: point to inode struct;
 * @param[in] struct file *file: point to file struct;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_proc_open(struct inode *p_inode, struct file *p_file)
{
	return single_open(p_file, isp_seq_show, pde_data(p_inode));
}

/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply isp hw proc init
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_proc_init(uint32_t hw_id)
{
	LOG(LOG_NOTICE, "[hw%d]insmod ctx device!\n", hw_id);

	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx is = %pK null!\n", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	static struct proc_ops hb_isp_proc_fops = {.proc_open = isp_proc_open,
						.proc_read = seq_read,
						.proc_release = single_release
						};

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		p_hw_ctx->entry =
			proc_create_data("hb_isp", 0, (HB_VOID *)HB_NULL, &hb_isp_proc_fops, (void *)p_hw_ctx);
#else
	char proc_name[ISP_PROC_NAME_MAX_LEN] = {0};

	if (hw_id == ISP_HW0) {
		p_hw_ctx->entry =
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
			proc_create_data("hb_isp", 0, (HB_VOID *)HB_NULL, &hb_isp_proc_fops, (void *)p_hw_ctx);
	} else if (hw_id >= ISP_HW1 && hw_id < ISP_IP_MAX) {
		snprintf(proc_name, ISP_PROC_NAME_MAX_LEN, "hb_isp_hw%d", hw_id);
		p_hw_ctx->entry =
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
			proc_create_data(proc_name, 0, (HB_VOID *)HB_NULL, &hb_isp_proc_fops, (void *)p_hw_ctx);
	} else {
		LOG(LOG_ERR, "[hw%d]wrong hw id\n", hw_id);
	}
#endif

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS],	## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL(p_hw_ctx->entry)) {
		LOG(LOG_ERR, "[hw%d]Create hb_isp proc fail!\n", hw_id);
		return HB_FAILURE;
	}

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply isp hw proc deinit
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_proc_deinit(uint32_t hw_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx is = %pK null!\n", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS],	## violation reason SYSSW_V_11.2_01
	if (!IS_ERR_OR_NULL(p_hw_ctx->entry)) {
		proc_remove(p_hw_ctx->entry);
		p_hw_ctx->entry = NULL;
	}
	return HB_SUCCESS;
}
