/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2023 ARM or its affiliates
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

#include "osal.h"
#include "system_stdlib.h"
#include "acamera_command_api.h"
#include "acamera_ctrl_channel.h"
#include "acamera_logger.h"
#include "system_types.h"

#include "acamera_ctrl_channel_k2u.h"

uint32_t g_ctrl_channel_num;
static struct ctrl_channel_dev_context ctrl_channel_ctx[ISP_IP_MAX][FIRMWARE_SENSOR_NUMBER];


int ctrl_channel_fops_open_inter(int major, int minor, void **pdata)
{
	int rc;
	struct ctrl_channel_dev_context *p_ctx = NULL;
	uint32_t idx, j = 0;

	LOG(LOG_INFO, "client is opening..., minor: %d.", minor);

	for (j = 0; j < ISP_IP_MAX; j++) {
		for (idx = 0; idx < FIRMWARE_SENSOR_NUMBER; idx++) {
			if (minor == ctrl_channel_ctx[j][idx].dev_minor_id) {
				p_ctx = &ctrl_channel_ctx[j][idx];
				break;
			}
		}
		if (idx < FIRMWARE_SENSOR_NUMBER)
			break;
	}
	if (idx >= FIRMWARE_SENSOR_NUMBER && j >= ISP_IP_MAX) {
		LOG(LOG_CRIT, "Not matched ID, major id = %d, minor_id: %d", major, minor);
		return -ERESTARTSYS;
	}

	osal_mutex_lock(&p_ctx->fops_lock);

	if (p_ctx->dev_opened) {
		LOG(LOG_WARNING, "open(%s) duplicate, already opened.", p_ctx->dev_name);
		rc = -EBUSY;
	} else {
		p_ctx->dev_opened = 1;
		rc = 0;
		LOG(LOG_INFO, "open(%s) succeed.", p_ctx->dev_name);

		LOG(LOG_INFO, "Bf set, private_data: %pK.", *pdata);
		*pdata = p_ctx;
		LOG(LOG_INFO, "Af set, private_data: %pK.", *pdata);
	}

	osal_mutex_unlock(&p_ctx->fops_lock);

	return rc;
}

int ctrl_channel_fops_release_inter(struct ctrl_channel_dev_context *p_ctx, void **pdata)
{
	int rc;

	if (!p_ctx) {
		LOG(LOG_ERR, "Inalid paramter: %pK, error", p_ctx);
		return -EINVAL;
	}

	osal_mutex_lock(&p_ctx->fops_lock);

	if (p_ctx->dev_opened) {
		p_ctx->dev_opened = 0;
		*pdata = NULL;
		osal_fifo_reset(&p_ctx->ctrl_kfifo_in);
		osal_fifo_reset(&p_ctx->ctrl_kfifo_out);
		LOG(LOG_INFO, "close(%s) succeed, private_data: %pK.", p_ctx->dev_name, p_ctx);
	} else {
		LOG(LOG_CRIT, "Fatal error: wrong state of dev: %s, dev_opened: %d.", p_ctx->dev_name, 
			p_ctx->dev_opened);
		rc = -EINVAL;
	}

	osal_mutex_unlock(&p_ctx->fops_lock);

	return rc;
}

ssize_t ctrl_channel_fops_write_inter(struct ctrl_channel_dev_context *p_ctx, const char __user *buf, size_t count, loff_t *ppos)
{
	int rc;
	unsigned int copied;

	if (!p_ctx) {
		LOG(LOG_ERR, "Inalid paramter: %pK, error", p_ctx);
		return -EINVAL;
	}

	osal_mutex_lock(&p_ctx->fops_lock);

	rc = osal_fifo_copy_from_user(&p_ctx->ctrl_kfifo_in, buf, count, &copied);

	osal_mutex_unlock(&p_ctx->fops_lock);

	LOG(LOG_DEBUG, "wake up reader.");

	return rc ? rc : copied;
}

ssize_t ctrl_channel_fops_read_inter(struct ctrl_channel_dev_context *p_ctx, char __user *buf, size_t count, loff_t *ppos)
{
	int rc = 0;
	unsigned int copied = 0;

	if (!p_ctx) {
		LOG(LOG_ERR, "Inalid paramter: %pK, error", p_ctx);
		return -EINVAL;
	}

	osal_mutex_lock(&p_ctx->fops_lock);

	if (!osal_fifo_is_empty(&p_ctx->ctrl_kfifo_out)) {
		rc = osal_fifo_copy_to_user(&p_ctx->ctrl_kfifo_out, buf, count, &copied);
	}

	osal_mutex_unlock(&p_ctx->fops_lock);

	return rc ? rc : copied;
}

static int32_t ctrl_channel_write(uint32_t hw_id, uint32_t slot_id, const struct ctrl_cmd_item *p_cmd, const void *data,
				  uint32_t data_size)
{
	if (!ctrl_channel_ctx[hw_id][slot_id].dev_inited) {
		LOG(LOG_ERR, "dev is not inited, failed to write.");
		return -1;
	}

	// check kfifo out is full or not
	if (osal_fifo_avail(&ctrl_channel_ctx[hw_id][slot_id].ctrl_kfifo_out) <
	    (sizeof(struct ctrl_cmd_item) + data_size)) {
		LOG(LOG_WARNING, "kfifo is full, cannot to write.");
		return -1;
	}

	int32_t rc = osal_fifo_in(&ctrl_channel_ctx[hw_id][slot_id].ctrl_kfifo_out, (void *)p_cmd, sizeof(struct ctrl_cmd_item));
	if (data)
		osal_fifo_in(&ctrl_channel_ctx[hw_id][slot_id].ctrl_kfifo_out, (void *)data, data_size);

	return rc;
}

int32_t ctrl_channel_init(uint32_t hw_id, uint32_t slot_id)
{
	int32_t rc = 0;

	system_memset(&ctrl_channel_ctx[hw_id][slot_id], 0, sizeof(struct ctrl_channel_dev_context));
	rc = snprintf(ctrl_channel_ctx[hw_id][slot_id].dev_name, CTRL_CHANNEL_DEV_NAME_LEN, CTRL_CHANNEL_DEV_NAME,
		      hw_id, slot_id);
	if (rc > CTRL_CHANNEL_DEV_NAME_LEN) {
		LOG(LOG_ERR, "Error: snprintf is failed, ret: %d.", rc);
	}
	rc = isp_register_contrl_channel_device_os(&ctrl_channel_ctx[hw_id][slot_id], hw_id, slot_id);

	if (rc < 0)
		return rc;

	ctrl_channel_ctx[hw_id][slot_id].dev_minor_id = slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER);
	osal_mutex_init(&ctrl_channel_ctx[hw_id][slot_id].fops_lock);

	rc = osal_fifo_alloc(&ctrl_channel_ctx[hw_id][slot_id].ctrl_kfifo_in, CTRL_CHANNEL_FIFO_INPUT_SIZE, OSAL_KMALLOC_KERNEL);
	if (rc) {
		LOG(LOG_ERR, "Error: [hw%d][slot%d] osal_fifo_in alloc failed, ret: %d.", hw_id, slot_id, rc);
		goto failed_kfifo_in_alloc;
	}

	rc = osal_fifo_alloc(&ctrl_channel_ctx[hw_id][slot_id].ctrl_kfifo_out, CTRL_CHANNEL_FIFO_OUTPUT_SIZE, OSAL_KMALLOC_KERNEL);
	if (rc) {
		LOG(LOG_ERR, "Error: [hw%d][slot%d] kfifo_out alloc failed, ret: %d.", hw_id, slot_id, rc);
		goto failed_kfifo_out_alloc;
	}

	ctrl_channel_ctx[hw_id][slot_id].dev_inited = 1;
	g_ctrl_channel_num++;

	LOG(LOG_INFO, "[hw%d][slot%d] ctrl_channel_dev_context(%s) init OK.", hw_id, slot_id,
	    ctrl_channel_ctx[hw_id][slot_id].dev_name);
	return 0;

failed_kfifo_out_alloc:
	osal_fifo_free(&ctrl_channel_ctx[hw_id][slot_id].ctrl_kfifo_in);
failed_kfifo_in_alloc:
	isp_unregister_contrl_channel_device_os(&ctrl_channel_ctx[hw_id][slot_id], hw_id, slot_id);
	return rc;
}

void ctrl_channel_process(void)
{
}

void ctrl_channel_deinit(uint32_t hw_id, uint32_t slot_id)
{

	if (ctrl_channel_ctx[hw_id][slot_id].dev_inited) {
		osal_fifo_free(&ctrl_channel_ctx[hw_id][slot_id].ctrl_kfifo_in);

		osal_fifo_free(&ctrl_channel_ctx[hw_id][slot_id].ctrl_kfifo_out);

		isp_unregister_contrl_channel_device_os(&ctrl_channel_ctx[hw_id][slot_id], hw_id, slot_id);
	} else {
		LOG(LOG_INFO, "[hw%d][slot%d] dev not initialized, do nothing.", hw_id, slot_id);
	}
}

static uint8_t is_uf_needed_command(uint8_t command_type, uint8_t command, uint8_t direction)
{
	uint8_t rc = 0;

	// We only support SET in user-FW.
	if (COMMAND_GET == direction) {
		return rc;
	}

	switch (command_type) {
	// If we need not to blacklist some commands add corresponding case statement
	case TALGORITHMS:
		rc = 0;
		break;
	case TSYSTEM:
		switch (command) {
		case AE_EXPOSURE:
		case SYSTEM_LUX_ID:
		case SYSTEM_MIN_INTEGRATION_TIME:
		case SYSTEM_AWB_RED_GAIN_ACTUAL:
		case SYSTEM_AWB_BLUE_GAIN_ACTUAL:
			rc = 0;
			break;
		default:
			rc = 1;
			break;
		}
		break;
	case TSENSOR:
		rc = 0;
		break;
	case TGENERAL:
		rc = 0;
		break;
	case TREGISTERS:
		rc = 0;
		break;
	case TSTATUS:
		rc = 0;
		break;
	case TSELFTEST:
		rc = 0;
		break;
	default:
		// default send to userspace
		rc = 1;
		break;
	}

	return rc;
}

static uint8_t is_uf_needed_calibration(uint8_t type, uint8_t idx, uint8_t direction)
{
	uint8_t rc = 0;

	// we only support SET in user-FW.
	if (COMMAND_GET == direction) {
		return rc;
	}

	switch (idx) {
	default:
		// default send to userspace
		rc = 1;
		break;
	}

	return rc;
}

void ctrl_channel_handle_api_command(uint32_t hw_id, uint32_t slot_id, uint32_t cmd_if_mode, uint32_t type,
				     uint32_t command, uint32_t value, uint32_t direction)
{
	if (!ctrl_channel_ctx[hw_id][slot_id].dev_inited) {
		LOG(LOG_ERR, "[hw%d][slot%d] FW ctrl channel is not inited.", hw_id, slot_id);
		return;
	}

	if (!ctrl_channel_ctx[hw_id][slot_id].dev_opened) {
		LOG(LOG_DEBUG, "[hw%d][slot%d] FW ctrl channel is not opened, skip.", hw_id, slot_id);
		return;
	}

	/* If user-FW is not needed this command, we do nothing */
	if (!is_uf_needed_command(type, command, direction)) {
		return;
	}
	osal_mutex_lock(&ctrl_channel_ctx[hw_id][slot_id].fops_lock);

	struct ctrl_cmd_item *p_cmd = &ctrl_channel_ctx[hw_id][slot_id].cmd_item;
	p_cmd->cmd_category = CTRL_CMD_CATEGORY_API_COMMAND;
	p_cmd->cmd_len = sizeof(struct ctrl_cmd_item);
	p_cmd->cmd_ctx_id = slot_id;
	p_cmd->cmd_if_mode = cmd_if_mode;
	p_cmd->cmd_type = type;
	p_cmd->cmd_id = command;
	p_cmd->cmd_direction = direction;
	p_cmd->cmd_value = value;

	LOG(LOG_INFO,
	    "api_command: [hw%d][slot%d] cmd_ctx_id: %u, cmd_if_mode: %u, cmd_type: %u, cmd_id: %u, cmd_direction: %u, cmd_value: %u.",
	    hw_id, slot_id, p_cmd->cmd_ctx_id, p_cmd->cmd_if_mode, p_cmd->cmd_type, p_cmd->cmd_id, p_cmd->cmd_direction,
	    p_cmd->cmd_value);

	ctrl_channel_write(hw_id, slot_id, p_cmd, NULL, 0);

	osal_mutex_unlock(&ctrl_channel_ctx[hw_id][slot_id].fops_lock);
}

void ctrl_channel_handle_api_calibration(uint32_t hw_id, uint32_t slot_id, uint32_t type, uint32_t id,
					 uint32_t direction, void *data, uint32_t data_size)
{
	if (!ctrl_channel_ctx[hw_id][slot_id].dev_inited) {
		LOG(LOG_ERR, "[hw%d][slot%d] FW ctrl channel is not inited.", hw_id, slot_id);
		return;
	}

	if (!ctrl_channel_ctx[hw_id][slot_id].dev_opened) {
		LOG(LOG_DEBUG, "[hw%d][slot%d] FW ctrl channel is not opened, skip.", hw_id, slot_id);
		return;
	}
	/* If user-FW is not needed this command, we do nothing */
	if (!is_uf_needed_calibration(type, id, direction)) {
		return;
	}

	osal_mutex_lock(&ctrl_channel_ctx[hw_id][slot_id].fops_lock);

	struct ctrl_cmd_item *p_cmd = &ctrl_channel_ctx[hw_id][slot_id].cmd_item;
	p_cmd->cmd_category = CTRL_CMD_CATEGORY_API_CALIBRATION;
	p_cmd->cmd_len = sizeof(struct ctrl_cmd_item) + data_size;
	p_cmd->cmd_ctx_id = slot_id;
	p_cmd->cmd_type = type;
	p_cmd->cmd_id = id;
	p_cmd->cmd_direction = direction;
	p_cmd->cmd_value = data_size;

	LOG(LOG_INFO,
	    "api_calibration: [hw%d][slot%d] cmd_ctx_id: %u, cmd_type: %u, cmd_id: %u, cmd_direction: %u, cmd_value: %u.",
	    hw_id, slot_id, p_cmd->cmd_ctx_id, p_cmd->cmd_type, p_cmd->cmd_id, p_cmd->cmd_direction, p_cmd->cmd_value);

	ctrl_channel_write(hw_id, slot_id, p_cmd, data, data_size);

	osal_mutex_unlock(&ctrl_channel_ctx[hw_id][slot_id].fops_lock);
}

void ctrl_channel_handle_api_event(uint32_t hw_id, uint32_t slot_id, uint32_t cmd_if_mode, uint32_t event_id)
{
	if (!ctrl_channel_ctx[hw_id][slot_id].dev_inited) {
		LOG(LOG_ERR, "[hw%d][slot%d] FW ctrl channel is not inited.", hw_id, slot_id);
		return;
	}

	if (!ctrl_channel_ctx[hw_id][slot_id].dev_opened) {
		LOG(LOG_DEBUG, "[hw%d][slot%d] FW ctrl channel is not opened, skip.", hw_id, slot_id);
		return;
	}

	// If Command interface is not in passive mode - skip
	if (cmd_if_mode != CMD_IF_MODE_PASSIVE) {
		return;
	}
	osal_mutex_lock(&ctrl_channel_ctx[hw_id][slot_id].fops_lock);

	struct ctrl_cmd_item *p_cmd = &ctrl_channel_ctx[hw_id][slot_id].cmd_item;
	p_cmd->cmd_category = CTRL_CMD_CATEGORY_API_EVENT;
	p_cmd->cmd_len = sizeof(struct ctrl_cmd_item);
	p_cmd->cmd_ctx_id = slot_id;
	p_cmd->cmd_if_mode = cmd_if_mode;
	p_cmd->cmd_value = event_id;

	LOG(LOG_INFO, "api_event: [hw%d][slot%d] cmd_ctx_id: %u, cmd_if_mode: %u, cmd_value: %u.", hw_id, slot_id,
	    p_cmd->cmd_ctx_id, p_cmd->cmd_if_mode, p_cmd->cmd_value);

	ctrl_channel_write(hw_id, slot_id, p_cmd, NULL, 0);

	osal_mutex_unlock(&ctrl_channel_ctx[hw_id][slot_id].fops_lock);
}
