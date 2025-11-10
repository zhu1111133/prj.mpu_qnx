/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2021 ARM or its affiliates
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; version 2.
* This program is distributed in the hope that it will be useful, but
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
* or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
* for more details.
* You should have received a copy of the GNU General Public License along
* with this program; if not, write to the Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*
*/

#include "system_chardev.h"

#include "osal.h"
#include "osal_waitqueue.h"
#include "osal_fifo.h"
#include "system_stdlib.h"
#include "acamera_logger.h"
#include "hb_comm_isp.h"
#include "system_types.h"
#include "acamera_command_api.h"
#include "isp_supply_driver.h"
#include "module_ctrl.h"

#define SYSTEM_CHARDEV_FIFO_SIZE 4 * 8192

#define SYSTEM_CHARDEV_NAME "ac_isp"
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
uint32_t passthru_delay = 0u;
#endif
struct isp_dev_context {
	uint8_t dev_inited;
	int dev_minor_id;
	char *dev_name;
	int dev_opened;

	struct miscdevice isp_dev;

	osal_mutex_t fops_lock;

	osal_fifo_t isp_kfifo_in;
	osal_fifo_t isp_kfifo_out;

	osal_waitqueue_t kfifo_in_queue;
	osal_waitqueue_t kfifo_out_queue;
};


struct isp_system_chardev {
	char *chardev_name;
	struct miscdevice isp_chardev;
	uint32_t start_flag;
};

/* First item for ACT Control, second for user-FW. */
static struct isp_dev_context isp_dev_ctx;
struct isp_system_chardev g_system_chardev;

int acamera_chardev_init(void)
{
	return system_chardev_init();
}

int acamera_chardev_read(uint32_t hw_id, void *unused, uint8_t *data, int size)
{
	return system_chardev_read((char *)data, size);
}

int acamera_chardev_write(uint32_t hw_id, void *unused, const uint8_t *data, int size)
{
	return system_chardev_write((char *)data, size);
}

int acamera_chardev_destroy(void)
{
	return system_chardev_destroy();
}

/**
 * @NO{S08E02C02}
 * @ASIL{B}
 * @brief Open control tool driver node
 *
 * @param[in] inode: inode to handle
 * @param[in] f: file to handle
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int isp_fops_open(struct inode *inode, struct file *f)
{
	int rc;
	struct isp_dev_context *p_ctx = NULL;
	int minor = iminor(inode);

	LOG(LOG_DEBUG, "Client is opening..., minor: %d.", minor);

	if (!isp_dev_ctx.dev_inited) {
		LOG(LOG_ERR, "Dev is not initialized, failed to open.");
		return -ERESTARTSYS;
	}

	if (minor == isp_dev_ctx.dev_minor_id)
		p_ctx = &isp_dev_ctx;

	if (!p_ctx) {
		LOG(LOG_CRIT, "Fatal error, isp dev contexts are wrong, contents dump:");
		LOG(LOG_CRIT, "    minor_id: %d, name: %s.", isp_dev_ctx.dev_minor_id, isp_dev_ctx.dev_name);

		return -ERESTARTSYS;
	}

	rc = osal_mutex_lock_interruptible(&p_ctx->fops_lock);
	if (rc) {
		LOG(LOG_ERR, "Error: lock failed of dev: %s.", p_ctx->dev_name);
		goto lock_failure;
	}

	if (p_ctx->dev_opened) {
		LOG(LOG_ERR, "Open(%s) failed, already opened.", p_ctx->dev_name);
		rc = -EBUSY;
	} else {
		p_ctx->dev_opened = 1;
		rc = 0;
		LOG(LOG_INFO, "Open(%s) succeed.", p_ctx->dev_name);

		LOG(LOG_DEBUG, "Bf set, private_data: %pK.", f->private_data);
		f->private_data = p_ctx;
		LOG(LOG_DEBUG, "Af set, private_data: %pK.", f->private_data);
	}

	osal_mutex_unlock(&p_ctx->fops_lock);

lock_failure:
	return rc;
}

/**
 * @NO{S08E02C02}
 * @ASIL{B}
 * @brief Open control tool driver node
 *
 * @param[in] inode: inode to handle
 * @param[in] f: file to handle
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int isp_fops_release(struct inode *inode, struct file *f)
{
	int rc = 0;
	struct isp_dev_context *p_ctx = (struct isp_dev_context *)f->private_data;

	if (p_ctx != &isp_dev_ctx) {
		LOG(LOG_ERR, "Invalid parameter: %pK.", p_ctx);
		return -EINVAL;
	}

	rc = osal_mutex_lock_interruptible(&p_ctx->fops_lock);
	if (rc) {
		LOG(LOG_ERR, "Error: lock failed of dev: %s.", p_ctx->dev_name);
		return rc;
	}

	if (p_ctx->dev_opened) {
		p_ctx->dev_opened = 0;
		f->private_data = NULL;
		osal_fifo_reset(&p_ctx->isp_kfifo_in);
		osal_fifo_reset(&p_ctx->isp_kfifo_out);
	} else {
		LOG(LOG_WARNING, "incorrect state of dev: %s, dev_opened: %d.", p_ctx->dev_name, p_ctx->dev_opened);
		rc = -EINVAL;
	}

	osal_mutex_unlock(&p_ctx->fops_lock);

	return 0;
}

/**
 * @NO{S08E02C02}
 * @ASIL{B}
 * @brief write data to control tool driver
 *
 * @param[in] file: file to handle
 * @param[in] buf: write data
 * @param[in] count: write data size
 * @param[in] ppos: data offset
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t isp_fops_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	int rc;
	unsigned int copied;
	struct isp_dev_context *p_ctx = (struct isp_dev_context *)file->private_data;

	/* isp_dev_uf device only supports read at the moment */
	if (p_ctx != &isp_dev_ctx) {
		LOG(LOG_ERR, "Invalid parameter: %pK.", p_ctx);
		return -EINVAL;
	}

	if (osal_mutex_lock_interruptible(&p_ctx->fops_lock)) {
		LOG(LOG_CRIT, "Fatal error: access lock failed.");
		return -ERESTARTSYS;
	}

	rc = osal_fifo_copy_from_user(&p_ctx->isp_kfifo_in, buf, count, &copied);

	/* Awake any reader */
	osal_wake_up_interruptible(&p_ctx->kfifo_in_queue);

	LOG(LOG_DEBUG, "Wake up reader.");

	osal_mutex_unlock(&p_ctx->fops_lock);

	return rc ? rc : copied;
}

/**
 * @NO{S08E02C02}
 * @ASIL{B}
 * @brief read data from control tool driver
 *
 * @param[in] file: file to handle
 * @param[in] count: write data size
 * @param[in] ppos: data offset
 * @param[out] buf: read data
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t isp_fops_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	int rc;
	unsigned int copied;
	struct isp_dev_context *p_ctx = (struct isp_dev_context *)file->private_data;

	if (p_ctx != &isp_dev_ctx) {
		LOG(LOG_ERR, "Invalid parameter: %pK.", p_ctx);
		return -EINVAL;
	}

	if (osal_mutex_lock_interruptible(&p_ctx->fops_lock)) {
		LOG(LOG_CRIT, "Fatal error: access lock failed.");
		return -ERESTARTSYS;
	}

	if (osal_fifo_is_empty(&p_ctx->isp_kfifo_out)) {
		long time_out_in_jiffies = 1; /* Jiffies is depend on HW, in x86 Ubuntu, it's 4 ms, 1 is 4ms. */
		osal_mutex_unlock(&p_ctx->fops_lock); /* Unlock before we return or go sleeping. */

		/* Return if it's a non-blocking reading. */
		if (file->f_flags & O_NONBLOCK)
			return -EAGAIN;

		/* Wait for the event */
		LOG(LOG_DEBUG, "Input FIFO is empty, wait for data, timeout_in_jiffies: %ld, HZ: %d.", time_out_in_jiffies, HZ);
		// coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_01
		// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_04
		// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
		// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
		rc = osal_wait_event_interruptible_timeout(p_ctx->kfifo_out_queue, !osal_fifo_is_empty(&p_ctx->isp_kfifo_out), time_out_in_jiffies);

		LOG(LOG_DEBUG, "Data is coming or timeout, kfifo_out size: %u, rc: %d.", osal_fifo_len(&p_ctx->isp_kfifo_out), rc);

		/* After wake up, we need to re-gain the mutex. */
		if (osal_mutex_lock_interruptible(&p_ctx->fops_lock)) {
			LOG(LOG_CRIT, "Fatal error: access lock failed.");
			return -ERESTARTSYS;
		}
	}

	rc = osal_fifo_copy_to_user(&p_ctx->isp_kfifo_out, buf, count, &copied);
	osal_mutex_unlock(&p_ctx->fops_lock);

	return rc ? rc : copied;
}

struct file_operations isp_fops = {
	.owner = THIS_MODULE,
	.open = isp_fops_open,
	.release = isp_fops_release,
	.read = isp_fops_read,
	.write = isp_fops_write,
	.llseek = noop_llseek,
};

isp_iq_param_t *get_isp_iq_param(void)
{
	static isp_iq_param_t isp_iq_param[ISP_IQ_OPS_MAX] = {
		{(uint32_t)ISP_IQ_OPS_NULL, 0u, "isp_iq_null"},
		{(uint32_t)ISP_IQ_OPS_LOG_MASK, (uint32_t)0xFFFFFFFF, "log_mask"},
		{(uint32_t)ISP_IQ_OPS_LOG_LEVEL, (uint32_t)SYSTEM_LOGGER_NOTICE, "log_level"},
		{(uint32_t)ISP_IQ_OPS_QUICK_START_FLAG, (uint32_t)0, "quick_start_flag"},
		{(uint32_t)ISP_IQ_OPS_CALIB_INFO, (uint32_t)0, "calib_info"},
		{(uint32_t)ISP_IQ_OPS_FLOW_ID, (uint32_t)0, "flow_id"},
		{(uint32_t)ISP_IQ_OPS_COMBINE_PERFOR_INFO, (uint32_t)0, "combine_perfor_info"},
		{(uint32_t)ISP_IQ_OPS_MEDADATA_2A_INFO, (uint32_t)0, "metadata_2a_info"},
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
		{(uint32_t)ISP_IQ_OPS_RGBIR_CALIB_ID, (uint32_t)0, "rgbir_calib_id"},
		{(uint32_t)ISP_IQ_OPS_RGBIR_IRREMOVE_ID, (uint32_t)0, "rgbir_irremove_id"},
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		{(uint32_t)ISP_IQ_OPS_PASSTHRU_DELAY, (uint32_t)0, "passthru_delay"},
#endif
	};

	return &isp_iq_param[ISP_IQ_OPS_NULL];
}

uint32_t get_ae_quick_start_flag(void)
{
	isp_iq_param_t *p_node = get_isp_iq_param();
	return p_node[ISP_IQ_OPS_QUICK_START_FLAG].val;
}

uint32_t get_metadata_2a_flag(void)
{
	isp_iq_param_t *p_node = get_isp_iq_param();
	return p_node[ISP_IQ_OPS_MEDADATA_2A_INFO].val;
}

static int32_t isp_iq_get_flow_info(isp_iq_param_t *p_node, uint32_t *hw_id, uint32_t *slot_id)
{
	int32_t ret = 0;
	uint32_t flow_id = p_node[ISP_IQ_OPS_FLOW_ID].val;

	ret = isp_get_hw_id_slot_id(flow_id, hw_id, slot_id);
	if (ret) {
		LOG(LOG_ERR, "no flow id is exist");
	}

	return ret;
}

static int32_t isp_iq_param_log_ctrl(isp_iq_param_t *p_node, uint32_t cmd,
		uint32_t direction, uint32_t val, uint32_t *ret_val)
{
	int32_t ret = 0;
	uint8_t u8ret = 0u;
	uint32_t hw_id = 0u;
	uint32_t slot_id = 0u;

	ret = isp_iq_get_flow_info(p_node, &hw_id, &slot_id);
	if (ret == 0) {
		u8ret = acamera_command(hw_id, slot_id, (uint32_t)LOG_LIST, cmd, val, direction, ret_val);
	}

	if (u8ret != 0u) {
		ret = -EINVAL;
	}

	return ret;
}

static int32_t isp_iq_get_calib_info(uint32_t flow_id, char *buf, uint32_t buf_size)
{
	int32_t ret = -EINVAL;
	HB_BOOL status;
	struct sensor_iq_ops_s *isp_iq_cb_ops = (isp_module_iq_func_ops())->cops;

	status = isp_get_start_status(flow_id);
	if (status == HB_FALSE) {
		return ret;
	}

	if (NULL != isp_iq_cb_ops) {
		ret = isp_iq_cb_ops->p_sensor_iq_calib_name(flow_id, buf, buf_size);
	} else {
		LOG(LOG_ERR, "[S%d]isp_ops is null", flow_id);
	}

	return ret;
}

static int32_t isp_iq_get_combine_perfor_info(isp_iq_param_t *p_node, uint32_t id, isp_combine_perfor_t *info)
{
	int32_t ret = 0;
	uint32_t hw_id = 0u;
	uint32_t slot_id = 0u;
	uint32_t len = 0u;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = NULL;

	ret = isp_iq_get_flow_info(p_node, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[hw%d][slot%d] get isp info failed", hw_id, slot_id);
		return ret;
	}

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if (acamera_isp_ctx_ptr == NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d] get isp ctx failed", hw_id, slot_id);
		return -EINVAL;
	}

	len = calib_mgr_lut_len(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_COMBINE_CTRL);
	isp_combine_ctrl_t *combine = (isp_combine_ctrl_t *)calib_mgr_u32_lut_get(acamera_isp_ctx_ptr->calib_mgr_data,
			CALIBRATION_COMBINE_CTRL);
	if (len < (uint32_t)(sizeof(isp_combine_ctrl_t)/sizeof(uint32_t))) {
		LOG(LOG_ERR, "[hw%d][slot%d] calibration combine is not right", hw_id, slot_id);
		return -EINVAL;
	}

	system_memset((void *)info, 0, sizeof(isp_combine_perfor_t));
	if ((id == (uint32_t)ISP_COMBINE_PERFOR_AE) && (combine->ae_share_enable != 0u) &&
			(acamera_isp_ctx_ptr->isp_combine.isp_channel_mode == ISP_CHANNEL_MODE_SLAVE)) {
		system_memcpy((void *)info, (void *)&acamera_isp_ctx_ptr->ae_info, sizeof(isp_combine_perfor_t));
	} else if ((id == (uint32_t)ISP_COMBINE_PERFOR_AWB) && (combine->awb_share_enable != 0u) &&
			(acamera_isp_ctx_ptr->isp_combine.isp_channel_mode == ISP_CHANNEL_MODE_SLAVE)) {
		system_memcpy((void *)info, (void *)&acamera_isp_ctx_ptr->awb_info, sizeof(isp_combine_perfor_t));
	} else if ((id == (uint32_t)ISP_COMBINE_PERFOR_IRIDIX) && (combine->iridix_share_enable != 0u) &&
			(acamera_isp_ctx_ptr->isp_combine.isp_channel_mode == ISP_CHANNEL_MODE_SLAVE)) {
		system_memcpy((void *)info, (void *)&acamera_isp_ctx_ptr->iridix_info, sizeof(isp_combine_perfor_t));
	} else {
		return -EINVAL;
	}

	return ret;
}

static uint32_t isp_iq_param_idx(isp_iq_param_t *p_node, uint32_t max_node, const char *name)
{
	uint32_t i = 1u;

	for (i = 1u; i < max_node; i++) {
		if (strcmp(p_node[i].name, name) == 0) {
			return i;
		}
	}
	return 0;
}

int32_t isp_iq_device_param_show(isp_iq_param_t *p_node, uint32_t max_node,
		const char *name, char *buf)
{
	char *s = buf;
	uint32_t idx = 0u;
	int32_t l = 0;
	int32_t ret = 0;
	uint32_t ret_val = 0u;
	char calib_ver[100] = {0};
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;
	cmos_fsm_t* p_cmos_fsm;
	AWB_fsm_t* p_awb_fsm;
	uint32_t i = 0u;
	uint32_t j = 0u;
	uint32_t flow_id = 0u;
#endif

	if ((p_node == NULL) || (name == NULL) || (s == NULL)) {
		return -EFAULT;
	}

	idx = isp_iq_param_idx(p_node, max_node, name);
	switch (idx) {
		case (uint32_t)ISP_IQ_OPS_LOG_MASK: {
			ret = isp_iq_param_log_ctrl(p_node, (uint32_t)ALOG_LOGGER_MASK,
				(uint32_t)COMMAND_GET, 0u, &ret_val);
			if (ret == 0) {
				p_node[idx].val = ret_val;
			}
			l += sprintf(&s[l], "%d\n", p_node[idx].val);
		}
		break;
		case (uint32_t)ISP_IQ_OPS_LOG_LEVEL: {
			ret = isp_iq_param_log_ctrl(p_node, (uint32_t)ALOG_LOGGER_LEVEL,
				(uint32_t)COMMAND_GET, 0u, &ret_val);
			if (ret == 0) {
				p_node[idx].val = ret_val;
			}
			l += sprintf(&s[l], "%d\n", p_node[idx].val);
		}
		break;
		case (uint32_t)ISP_IQ_OPS_QUICK_START_FLAG: {
			l += sprintf(&s[l], "%d\n", p_node[idx].val);
		}
		break;
		case (uint32_t)ISP_IQ_OPS_CALIB_INFO: {
			uint32_t i = 0u;
			l += sprintf(&s[l], "------calib info------\n");
			for (i = 0u; i < (uint32_t)ISP_SOC_SLOTS_MAX; i++) {
				memset(calib_ver, 0, sizeof(calib_ver));
				ret = isp_iq_get_calib_info(i, calib_ver, sizeof(calib_ver));
				if (ret == 0) {
					l += sprintf(&s[l], "flow[%d] calib: ", i);
					l += sprintf(&s[l], "%s\n", calib_ver);
				}
			}
			l += sprintf(&s[l], "---------end---------\n");
		}
		break;
		case (uint32_t)ISP_IQ_OPS_FLOW_ID: {
			l += sprintf(&s[l], "%d\n", p_node[idx].val);
		}
		break;
		case (uint32_t)ISP_IQ_OPS_COMBINE_PERFOR_INFO: {
			isp_combine_perfor_t info = {0};
			ret = isp_iq_get_combine_perfor_info(p_node, (uint32_t)ISP_COMBINE_PERFOR_AE, &info);
			if (ret == 0u) {
				l += sprintf(&s[l], "ae: total_frame_count: %d, delay_count: %d, sync_failed_count: %d\n",
						info.total_frame_count, info.delay_count, info.sync_failed_count);
				l += sprintf(&s[l], "ae: last_failed_ts: %lld, last_failed_frame: %d\n",
						info.last_failed_ts, info.last_failed_frame);
			} else {
				l += sprintf(&s[l], "ae is not combine mode!\n");
			}
			ret = isp_iq_get_combine_perfor_info(p_node, (uint32_t)ISP_COMBINE_PERFOR_AWB, &info);
			if (ret == 0u) {
				l += sprintf(&s[l], "awb: total_frame_count: %d, delay_count: %d, sync_failed_count: %d\n",
						info.total_frame_count, info.delay_count, info.sync_failed_count);
				l += sprintf(&s[l], "awb: last_failed_ts: %lld, last_failed_frame: %d\n",
						info.last_failed_ts, info.last_failed_frame);
			} else {
				l += sprintf(&s[l], "awb is not combine mode!\n");
			}
			ret = isp_iq_get_combine_perfor_info(p_node, (uint32_t)ISP_COMBINE_PERFOR_IRIDIX, &info);
			if (ret == 0u) {
				l += sprintf(&s[l], "iridix: total_frame_count: %d, delay_count: %d, sync_failed_count: %d\n",
						info.total_frame_count, info.delay_count, info.sync_failed_count);
				l += sprintf(&s[l], "iridix: last_failed_ts: %lld, last_failed_frame: %d\n",
						info.last_failed_ts, info.last_failed_frame);
			} else {
				l += sprintf(&s[l], "iridix is not combine mode!\n");
			}
		}
		break;
		case (uint32_t)ISP_IQ_OPS_MEDADATA_2A_INFO: {
			l += sprintf(&s[l], "%d\n", p_node[idx].val);
		}
		break;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		case (uint32_t)ISP_IQ_OPS_PASSTHRU_DELAY: {
			l += sprintf(&s[l], "%d\n", passthru_delay);
		}
		break;
#endif
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
		case (uint32_t)ISP_IQ_OPS_RGBIR_CALIB_ID: {
			l += sprintf(&s[l], "------regbir_calib_id-----\n");
			for (i = 0u; i < (uint32_t)ISP_IP_MAX; i++) {
				for (j = 0u; j < (uint32_t)ISP_IP_SLOTS; j++) {
					ret = isp_get_isp_flow_id(i, j, &flow_id);
					if (ret == 0) {
						acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(i, j);
						p_cmos_fsm = &acamera_isp_ctx_ptr->fsmgr.cmos_fsm;
						l += sprintf(&s[l], "flow[%d] id:%d\n",
								flow_id, p_cmos_fsm->tuning_status);
					}
				}
			}
			l += sprintf(&s[l], "-----------end-----------\n");
		}
		break;
		case (uint32_t)ISP_IQ_OPS_RGBIR_IRREMOVE_ID: {
			const char *id_strings[] = { "[A]", "[TL84]", "[D50]" };
			const char *unknown_string = "[unknown]";
			l += sprintf(&s[l], "------rgbir_irremove_id-----\n");
			for (i = 0u; i < (uint32_t)ISP_IP_MAX; i++) {
				for (j = 0u; j < (uint32_t)ISP_IP_SLOTS; j++) {
					ret = isp_get_isp_flow_id(i, j, &flow_id);
					if (ret == 0) {
						acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(i, j);
						p_awb_fsm = &acamera_isp_ctx_ptr->fsmgr.AWB_fsm;
						if((p_awb_fsm->ir_ratio_sw_flag != 0u) && (p_awb_fsm->ir_ratio_ctrl != 0u)) {
							if (p_awb_fsm->ir_ratio_out_id >= sizeof(id_strings) / sizeof(id_strings[0])) {
								l += sprintf(&s[l], "flow[%d] id:%d%s\n",
									flow_id, p_awb_fsm->ir_ratio_out_id, unknown_string);
							} else {
								l += sprintf(&s[l], "flow[%d] id:%d%s\n",
									flow_id, p_awb_fsm->ir_ratio_out_id,
									id_strings[p_awb_fsm->ir_ratio_out_id]);
							}
						} else {
							l += sprintf(&s[l], "flow[%d] disable_ir_ratio_ctrl\n", flow_id);
						}
					}
				}
			}
			l += sprintf(&s[l], "-----------end-----------\n");
		}
		break;
#endif
	}

	return l;
}

int32_t isp_iq_device_param_store(isp_iq_param_t *p_node, uint32_t max_node,
		const char *name, const char *buf, int32_t count)
{
	int32_t ret = -EINVAL;
	uint32_t idx = 0u;
	int32_t val = 0;
	uint32_t ret_val = 0u;

	if ((p_node == NULL) || (buf == NULL)){
		return -EFAULT;
	}

	ret = kstrtoint(buf, 0, &val);
	if (ret != 0) {
		return -EFAULT;
	}

	idx = isp_iq_param_idx(p_node, max_node, name);
	if (idx > 0) {
		// set param & ctrl
		p_node[idx].val = (uint32_t)val;
		switch (idx) {
			case (uint32_t)ISP_IQ_OPS_LOG_MASK:
				ret = isp_iq_param_log_ctrl(p_node, (uint32_t)ALOG_LOGGER_MASK,
					(uint32_t)COMMAND_SET, p_node[idx].val, &ret_val);
				break;
			case (uint32_t)ISP_IQ_OPS_LOG_LEVEL:
				ret = isp_iq_param_log_ctrl(p_node, (uint32_t)ALOG_LOGGER_LEVEL,
					(uint32_t)COMMAND_SET, p_node[idx].val, &ret_val);
				break;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
			case (uint32_t)ISP_IQ_OPS_PASSTHRU_DELAY:
				if (val > 50)
					val = 50;
				passthru_delay = val;
				LOG(LOG_WARNING, "passthru_dalay=%d", passthru_delay);
				break;
#endif
			break;
		}
	}
	return ((ret < 0) ? ret : count);
}

static ssize_t isp_iq_param_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	isp_iq_param_t *p_node = get_isp_iq_param();
	return isp_iq_device_param_show(p_node, (uint32_t)ISP_IQ_OPS_MAX, attr->attr.name, buf);
}

static ssize_t isp_iq_param_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	isp_iq_param_t *p_node = get_isp_iq_param();
	return isp_iq_device_param_store(p_node, (uint32_t)ISP_IQ_OPS_MAX, attr->attr.name, buf, (int32_t)count);
}

/* sysfs for sensor devices' param */
static DEVICE_ATTR(log_mask, (S_IWUSR | S_IRUGO), isp_iq_param_show, isp_iq_param_store);
static DEVICE_ATTR(log_level, (S_IWUSR | S_IRUGO), isp_iq_param_show, isp_iq_param_store);
static DEVICE_ATTR(quick_start_flag, (S_IWUSR | S_IRUGO), isp_iq_param_show, isp_iq_param_store);
static DEVICE_ATTR(calib_info, S_IRUGO, isp_iq_param_show, NULL);
static DEVICE_ATTR(flow_id, (S_IWUSR | S_IRUGO), isp_iq_param_show, isp_iq_param_store);
static DEVICE_ATTR(combine_perfor_info, S_IRUGO, isp_iq_param_show, NULL);
static DEVICE_ATTR(metadata_2a_info, (S_IWUSR | S_IRUGO), isp_iq_param_show, isp_iq_param_store);
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
static DEVICE_ATTR(rgbir_calib_id, S_IRUGO, isp_iq_param_show, NULL);
static DEVICE_ATTR(rgbir_irremove_id, S_IRUGO, isp_iq_param_show, NULL);
#endif
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
static DEVICE_ATTR(passthru_delay, S_IWUSR | S_IRUGO, isp_iq_param_show, isp_iq_param_store);
#endif

static struct attribute *param_attr[] = {
	&dev_attr_log_mask.attr,
	&dev_attr_log_level.attr,
	&dev_attr_quick_start_flag.attr,
	&dev_attr_calib_info.attr,
	&dev_attr_flow_id.attr,
	&dev_attr_combine_perfor_info.attr,
	&dev_attr_metadata_2a_info.attr,
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
	&dev_attr_rgbir_calib_id.attr,
	&dev_attr_rgbir_irremove_id.attr,
#endif
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
	&dev_attr_passthru_delay.attr,
#endif
	NULL,
};

static const struct attribute_group param_attr_group = {
	.name = __stringify(param),
	.attrs = param_attr,
};

/* sysfs attr groups */
static const struct attribute_group *attr_groups[] = {
	&param_attr_group,
	NULL,
};

static int isp_dev_context_init(struct isp_dev_context *p_ctx)
{
	int rc;

	rc = osal_fifo_alloc(&p_ctx->isp_kfifo_in, SYSTEM_CHARDEV_FIFO_SIZE, OSAL_KMALLOC_KERNEL);
	if (rc) {
		LOG(LOG_ERR, "Error: osal_fifo_in alloc failed, ret: %d.", rc);
		return rc;
	}

	rc = osal_fifo_alloc(&p_ctx->isp_kfifo_out, SYSTEM_CHARDEV_FIFO_SIZE, OSAL_KMALLOC_KERNEL);
	if (rc) {
		LOG(LOG_ERR, "Error: kfifo_out alloc failed, ret: %d.", rc);
		goto failed_kfifo_out_alloc;
	}

	osal_mutex_init(&p_ctx->fops_lock);
	osal_waitqueue_init(&p_ctx->kfifo_in_queue);
	osal_waitqueue_init(&p_ctx->kfifo_out_queue);

	p_ctx->dev_inited = 1;

	LOG(LOG_INFO, "isp_dev_context(%s) init OK.", p_ctx->dev_name);

	return 0;

failed_kfifo_out_alloc:
	osal_fifo_free(&p_ctx->isp_kfifo_in);

	return rc;
}

int32_t system_chardev_init(void)
{
	int rc = 0;

	struct isp_dev_context *p_ctx0 = &isp_dev_ctx;

	LOG(LOG_INFO, "system init");

	system_memset(p_ctx0, 0, sizeof(*p_ctx0));
	p_ctx0->isp_dev.name = SYSTEM_CHARDEV_NAME;
	p_ctx0->dev_name = SYSTEM_CHARDEV_NAME;
	p_ctx0->dev_minor_id = g_system_chardev.isp_chardev.minor;
	rc = isp_dev_context_init(p_ctx0);
	if (rc) {
		LOG(LOG_ERR, "Error: isp_dev_context_init failed for dev: %s.", p_ctx0->isp_dev.name);
		return rc;
	}

	return 0;
}

int system_chardev_read(char *data, int size)
{
	int rc;

	if (!isp_dev_ctx.dev_inited) {
		LOG(LOG_ERR, "Dev is not initialized, failed to read.");
		return -1;
	}

	osal_mutex_lock(&isp_dev_ctx.fops_lock);

	if (osal_fifo_is_empty(&isp_dev_ctx.isp_kfifo_in)) {
		long time_out_in_jiffies = 2; /* Jiffies is depend on HW, in x86 Ubuntu, it's 4 ms, 2 is 8ms. */
		osal_mutex_unlock(&isp_dev_ctx.fops_lock); /* Unlock before we return or go sleeping */

		/* Wait for the event. */
		LOG(LOG_DEBUG, "Input FIFO is empty, wait for data, timeout_in_jiffies: %ld, HZ: %d.", time_out_in_jiffies, HZ);
		// coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_01
		// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_04
		// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
		// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
		rc = osal_wait_event_interruptible_timeout(isp_dev_ctx.kfifo_in_queue, !osal_fifo_is_empty(&isp_dev_ctx.isp_kfifo_in), time_out_in_jiffies);

		LOG(LOG_DEBUG, "Data is coming or timeout, osal_fifo_in size: %u, rc: %d.", osal_fifo_len(&isp_dev_ctx.isp_kfifo_in), rc);

		/* After wake up, we need to re-gain the mutex. */
		osal_mutex_lock(&isp_dev_ctx.fops_lock);
	}

	rc = osal_fifo_out(&isp_dev_ctx.isp_kfifo_in, data, size);

	osal_mutex_unlock(&isp_dev_ctx.fops_lock);
	return rc;
}

int system_chardev_write(const char *data, int size)
{
	int rc;

	if (!isp_dev_ctx.dev_inited) {
		LOG(LOG_ERR, "Dev is not initialized, failed to write.");
		return -1;
	}

	osal_mutex_lock(&isp_dev_ctx.fops_lock);

	rc = osal_fifo_in(&isp_dev_ctx.isp_kfifo_out, (void *)data, size);

	/* Awake any reader. */
	osal_wake_up_interruptible(&isp_dev_ctx.kfifo_out_queue);
	LOG(LOG_DEBUG, "Wake up reader waiting on kfifo out.");

	osal_mutex_unlock(&isp_dev_ctx.fops_lock);
	return rc;
}

int system_chardev_destroy(void)
{
	if (isp_dev_ctx.dev_inited) {
		osal_fifo_free(&isp_dev_ctx.isp_kfifo_in);
		osal_fifo_free(&isp_dev_ctx.isp_kfifo_out);
	} else {
		LOG(LOG_INFO, "Dev not initialized, do nothing.");
	}

	return 0;
}

/**
 * @NO{S08E02C02}
 * @ASIL{B}
 * @brief register control tool driver node
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t system_chardev_register(void)
{
	int32_t rc = 0;
	struct miscdevice *p_chardev = NULL;

	if (g_system_chardev.start_flag) {
		return 0;
	}

	LOG(LOG_INFO, "system char init");

	p_chardev = &g_system_chardev.isp_chardev;
	system_memset(p_chardev, 0, sizeof(*p_chardev));
	p_chardev->name = SYSTEM_CHARDEV_NAME;
	g_system_chardev.chardev_name = SYSTEM_CHARDEV_NAME;
#ifdef __QNX__
	p_chardev->cdev.pool_attr.hi_water = 6U;
#endif
	p_chardev->minor = MISC_DYNAMIC_MINOR;
	p_chardev->fops = &isp_fops;

	p_chardev->groups = attr_groups;

	rc = misc_register(p_chardev);
	if (rc) {
		LOG(LOG_ERR, "Error: register ISP device failed, ret: %d.", rc);
		return rc;
	}
	g_system_chardev.start_flag = 1;

	return rc;
}

/**
 * @NO{S08E02C02}
 * @ASIL{B}
 * @brief unregister control tool driver node
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void system_chardev_unregister(void)
{
	struct miscdevice *p_chardev = NULL;
	p_chardev = &g_system_chardev.isp_chardev;

	if (!g_system_chardev.start_flag) {
		return;
	}

	if (!p_chardev->name) {
		LOG(LOG_INFO, "Skip chardev deregister due to NULL name.");
		return;
	} else {
		misc_deregister(p_chardev);
		LOG(LOG_DEBUG, "misc_deregister dev: %s.", p_chardev->name);
	}
	g_system_chardev.start_flag = 0;
}
