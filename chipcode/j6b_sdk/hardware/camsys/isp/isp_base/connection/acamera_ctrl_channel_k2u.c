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
#ifdef __linux__
#include <linux/device.h>
#include <linux/cdev.h>
#endif

#define CTRL_CHANNEL_FIFO_INPUT_SIZE (4 * 1024)
#define CTRL_CHANNEL_FIFO_OUTPUT_SIZE (8 * 1024)

struct ctrl_channel_dev_context {
	uint8_t dev_inited;
	int dev_minor_id;
	char dev_name[CTRL_CHANNEL_DEV_NAME_LEN];
	int dev_opened;

#ifdef __linux__
	struct device *dev;
	struct cdev ctrl_dev;
	struct class *class;
#elif defined(__QNX__)
	struct qnx_cdev ctrl_dev;
#endif
	dev_t devno;
	osal_mutex_t fops_lock;

	osal_fifo_t ctrl_kfifo_in;
	osal_fifo_t ctrl_kfifo_out;

	struct ctrl_cmd_item cmd_item;
};

static struct class *g_ctrl_channel_class;
static int g_ctrl_channel_major;
static uint32_t g_ctrl_channel_num;
static struct ctrl_channel_dev_context ctrl_channel_ctx[ISP_IP_MAX][FIRMWARE_SENSOR_NUMBER];

static int ctrl_channel_fops_open(struct inode *inode, struct file *f)
{
	int rc;
	struct ctrl_channel_dev_context *p_ctx = NULL;
	int minor = iminor(inode);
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
		LOG(LOG_CRIT, "Not matched ID, major id = %d, minor_id: %d", g_ctrl_channel_major, minor);
		return -ERESTARTSYS;
	}

	rc = osal_mutex_lock_interruptible(&p_ctx->fops_lock);
	if (rc) {
		LOG(LOG_ERR, "Error: lock failed of dev: %s.", p_ctx->dev_name);
		goto lock_failure;
	}

	if (p_ctx->dev_opened) {
		LOG_PR_INFO("open(%s) duplicate, already opened.", p_ctx->dev_name);
		rc = -EBUSY;
	} else {
		p_ctx->dev_opened = 1;
		rc = 0;
		LOG(LOG_INFO, "open(%s) succeed.", p_ctx->dev_name);

		LOG(LOG_INFO, "Bf set, private_data: %pK.", f->private_data);
		f->private_data = p_ctx;
		LOG(LOG_INFO, "Af set, private_data: %pK.", f->private_data);
	}

	osal_mutex_unlock(&p_ctx->fops_lock);

lock_failure:
	return rc;
}

static int ctrl_channel_fops_release(struct inode *inode, struct file *f)
{
	int rc = 0;
	struct ctrl_channel_dev_context *p_ctx = (struct ctrl_channel_dev_context *)f->private_data;

	if (!p_ctx) {
		LOG(LOG_ERR, "Inalid paramter: %pK, error", p_ctx);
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
		osal_fifo_reset(&p_ctx->ctrl_kfifo_in);
		osal_fifo_reset(&p_ctx->ctrl_kfifo_out);
		LOG(LOG_INFO, "close(%s) succeed, private_data: %pK.", p_ctx->dev_name, p_ctx);
	} else {
		LOG(LOG_CRIT, "Fatal error: wrong state of dev: %s, dev_opened: %d.", p_ctx->dev_name, 
			p_ctx->dev_opened);
		rc = -EINVAL;
	}

	osal_mutex_unlock(&p_ctx->fops_lock);

	return 0;
}

static ssize_t ctrl_channel_fops_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	int rc;
	unsigned int copied;
	struct ctrl_channel_dev_context *p_ctx = (struct ctrl_channel_dev_context *)file->private_data;

	if (!p_ctx) {
		LOG(LOG_ERR, "Inalid paramter: %pK, error", p_ctx);
		return -EINVAL;
	}

	if (osal_mutex_lock_interruptible(&p_ctx->fops_lock)) {
		LOG(LOG_CRIT, "Fatal error: access lock failed.");
		return -ERESTARTSYS;
	}

	rc = osal_fifo_copy_from_user(&p_ctx->ctrl_kfifo_in, buf, count, &copied);

	osal_mutex_unlock(&p_ctx->fops_lock);

	LOG(LOG_DEBUG, "wake up reader.");

	return rc ? rc : copied;
}

static ssize_t ctrl_channel_fops_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	int rc = 0;
	unsigned int copied = 0;
	struct ctrl_channel_dev_context *p_ctx = (struct ctrl_channel_dev_context *)file->private_data;

	if (!p_ctx) {
		LOG(LOG_ERR, "Inalid paramter: %pK, error", p_ctx);
		return -EINVAL;
	}

	if (osal_mutex_lock_interruptible(&p_ctx->fops_lock)) {
		LOG(LOG_CRIT, "Fatal error: access lock failed.");
		return -ERESTARTSYS;
	}

	if (!osal_fifo_is_empty(&p_ctx->ctrl_kfifo_out)) {
		rc = osal_fifo_copy_to_user(&p_ctx->ctrl_kfifo_out, buf, count, &copied);
	}

	osal_mutex_unlock(&p_ctx->fops_lock);

	return rc ? rc : copied;
}

static struct file_operations isp_fops = {
	.owner = THIS_MODULE,
	.open = ctrl_channel_fops_open,
	.release = ctrl_channel_fops_release,
	.read = ctrl_channel_fops_read,
	.write = ctrl_channel_fops_write,
	.llseek = noop_llseek,
};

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
	int32_t rc;
	dev_t devno;

	system_memset(&ctrl_channel_ctx[hw_id][slot_id], 0, sizeof(struct ctrl_channel_dev_context));
	rc = snprintf(ctrl_channel_ctx[hw_id][slot_id].dev_name, CTRL_CHANNEL_DEV_NAME_LEN, CTRL_CHANNEL_DEV_NAME,
		      hw_id, slot_id);
	if (rc > CTRL_CHANNEL_DEV_NAME_LEN) {
		LOG(LOG_ERR, "Error: snprintf is failed, ret: %d.", rc);
	}
#ifdef __linux__
	// alloc cdev
	if (g_ctrl_channel_major == 0) {
		rc = alloc_chrdev_region(&devno, 0, ISP_IP_MAX * FIRMWARE_SENSOR_NUMBER, CTRL_CHANNEL_NAME);
		if (rc) {
			LOG(LOG_ERR, "Error: [hw%d][slot%d] alloc_chrdev_region is failed, ret: %d.", hw_id, slot_id,
			    rc);
			return rc;
		}
		g_ctrl_channel_major = MAJOR(devno);
	}

	devno = MKDEV(g_ctrl_channel_major, (slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER)));
	ctrl_channel_ctx[hw_id][slot_id].devno = devno;
	// init cdev
	cdev_init(&ctrl_channel_ctx[hw_id][slot_id].ctrl_dev, &isp_fops);
	ctrl_channel_ctx[hw_id][slot_id].ctrl_dev.owner = THIS_MODULE;

	// add cdev
	rc = cdev_add(&ctrl_channel_ctx[hw_id][slot_id].ctrl_dev, devno, 1);
	if (rc) {
		LOG(LOG_ERR, "Error: [hw%d][slot%d] register ISP ctrl channel device failed, ret: %d.", hw_id, slot_id,
		    rc);
		goto failed_add_cdev;
	}

	if (!g_ctrl_channel_class) {
		g_ctrl_channel_class = class_create(THIS_MODULE, CTRL_CHANNEL_NAME);
		if (IS_ERR(g_ctrl_channel_class)) {
			rc = PTR_ERR(g_ctrl_channel_class);
			LOG(LOG_ERR, "Error: [hw%d][slot%d] alloc class is failed, ret: %d.", hw_id, slot_id, rc);
			g_ctrl_channel_class = NULL;
			goto failed_create_dev;
		}
	}

	ctrl_channel_ctx[hw_id][slot_id].dev =
		device_create(g_ctrl_channel_class, NULL, devno, NULL, ctrl_channel_ctx[hw_id][slot_id].dev_name);
	if (IS_ERR(ctrl_channel_ctx[hw_id][slot_id].dev)) {
		rc = PTR_ERR(ctrl_channel_ctx[hw_id][slot_id].dev);
		LOG(LOG_ERR, "Error: [hw%d][slot%d] register ISP ctrl channel device failed, ret: %d.", hw_id, slot_id,
		    rc);
		ctrl_channel_ctx[hw_id][slot_id].dev = NULL;
		goto failed_create_class;
	}
#elif defined(__QNX__)
        devno = MKDEV(g_ctrl_channel_major, (slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER)));
        ctrl_channel_ctx[hw_id][slot_id].devno = devno;
        ctrl_channel_ctx[hw_id][slot_id].ctrl_dev.pool_attr.hi_water = 6U;
        rc = qnx_drv_register_ops_unlocked(&ctrl_channel_ctx[hw_id][slot_id].ctrl_dev, ctrl_channel_ctx[hw_id][slot_id].dev_name, devno, &isp_fops);
        if (rc) {
                LOG(LOG_ERR, "Error: [hw%d][slot%d] register ISP ctrl channel device failed, ret: %d.", hw_id, slot_id, rc);
		goto failed_register_device;
        }
#endif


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
#ifdef __linux__
failed_kfifo_in_alloc:
	device_destroy(g_ctrl_channel_class, MKDEV(g_ctrl_channel_major, slot_id));
failed_create_class:
	if (g_ctrl_channel_num == 0) {
		if (g_ctrl_channel_class) {
			class_destroy(g_ctrl_channel_class);
			g_ctrl_channel_class = NULL;
		}
	}
failed_create_dev:
	cdev_del(&ctrl_channel_ctx[hw_id][slot_id].ctrl_dev);
failed_add_cdev:
	if (g_ctrl_channel_num == 0) {
		if (g_ctrl_channel_major) {
			unregister_chrdev_region(MKDEV(g_ctrl_channel_major, 0), FIRMWARE_SENSOR_NUMBER);
		}
	}
	LOG(LOG_ERR, " [hw%d][slot%d] ctrl_channel_dev_context(%s) init failed.", hw_id, slot_id,
	    ctrl_channel_ctx[hw_id][slot_id].dev_name);
#elif defined(__QNX__)
failed_kfifo_in_alloc:
	qnx_drv_unregister(&ctrl_channel_ctx[hw_id][slot_id].ctrl_dev);
failed_register_device:
#endif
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
#ifdef __linux__
		device_destroy(g_ctrl_channel_class,
			       MKDEV(g_ctrl_channel_major, (slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER))));
		cdev_del(&ctrl_channel_ctx[hw_id][slot_id].ctrl_dev);
		ctrl_channel_ctx[hw_id][slot_id].dev_inited = 0;
		g_ctrl_channel_num--;
		if (g_ctrl_channel_num == 0) {
			if (g_ctrl_channel_major) {
				unregister_chrdev_region(MKDEV(g_ctrl_channel_major, 0), FIRMWARE_SENSOR_NUMBER);
			}
			if (g_ctrl_channel_class) {
				class_destroy(g_ctrl_channel_class);
				g_ctrl_channel_class = NULL;
			}
		}

#elif defined(__QNX__)
		g_ctrl_channel_num--;
		ctrl_channel_ctx[hw_id][slot_id].dev_inited = 0;
		qnx_drv_unregister(&ctrl_channel_ctx[hw_id][slot_id].ctrl_dev);
#endif
		LOG(LOG_INFO, "[hw%d][slot%d] misc_deregister dev: %s.", hw_id, slot_id,
		    ctrl_channel_ctx[hw_id][slot_id].dev_name);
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
