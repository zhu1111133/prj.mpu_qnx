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
#include <linux/fs.h>
#include <linux/kfifo.h>
#include <linux/types.h>
#include <linux/device.h>
#include <linux/cdev.h>

#include "osal.h"
#include "system_stdlib.h"
#include "acamera_command_api.h"
#include "acamera_ctrl_channel.h"
#include "acamera_logger.h"
#include "system_types.h"

#include "acamera_ctrl_channel_k2u.h"

static struct class *g_ctrl_channel_class;
static int g_ctrl_channel_major;
extern uint32_t g_ctrl_channel_num;

static int ctrl_channel_fops_open(struct inode *inode, struct file *f)
{
	int minor = iminor(inode);
	return ctrl_channel_fops_open_inter(g_ctrl_channel_major, minor, &f->private_data);
}

static int ctrl_channel_fops_release(struct inode *inode, struct file *f)
{
	struct ctrl_channel_dev_context *p_ctx = (struct ctrl_channel_dev_context *)f->private_data;

	return ctrl_channel_fops_release_inter(p_ctx, &f->private_data);
}

static ssize_t ctrl_channel_fops_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	struct ctrl_channel_dev_context *p_ctx = (struct ctrl_channel_dev_context *)file->private_data;
	return ctrl_channel_fops_write_inter(p_ctx, buf, count, ppos);
}

static ssize_t ctrl_channel_fops_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	struct ctrl_channel_dev_context *p_ctx = (struct ctrl_channel_dev_context *)file->private_data;
	return ctrl_channel_fops_read_inter(p_ctx, buf, count, ppos);
}

static struct file_operations isp_ctrl_fops = {
	.owner = THIS_MODULE,
	.open = ctrl_channel_fops_open,
	.release = ctrl_channel_fops_release,
	.read = ctrl_channel_fops_read,
	.write = ctrl_channel_fops_write,
	.llseek = noop_llseek,
};


int32_t isp_register_contrl_channel_device_os(struct ctrl_channel_dev_context *ctx, uint32_t hw_id, uint32_t slot_id)
{
	dev_t devno;
	int32_t rc = 0;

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
	ctx->devno = devno;
	// init cdev
	cdev_init(&ctx->ctrl_dev, &isp_ctrl_fops);
	ctx->ctrl_dev.owner = THIS_MODULE;

	// add cdev
	rc = cdev_add(&ctx->ctrl_dev, devno, 1);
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

	ctx->dev =
		device_create(g_ctrl_channel_class, NULL, devno, NULL, ctx->dev_name);
	if (IS_ERR(ctx->dev)) {
		rc = PTR_ERR(ctx->dev);
		LOG(LOG_ERR, "Error: [hw%d][slot%d] register ISP ctrl channel device failed, ret: %d.", hw_id, slot_id,
		    rc);
		ctx->dev = NULL;
		goto failed_create_class;
	}

failed_create_class:
	if (g_ctrl_channel_num == 0) {
		if (g_ctrl_channel_class) {
			class_destroy(g_ctrl_channel_class);
			g_ctrl_channel_class = NULL;
		}
	}
failed_create_dev:
	cdev_del(&ctx->ctrl_dev);
failed_add_cdev:
	if (g_ctrl_channel_num == 0) {
		if (g_ctrl_channel_major) {
			unregister_chrdev_region(MKDEV(g_ctrl_channel_major, 0), FIRMWARE_SENSOR_NUMBER);
		}
	}
	LOG(LOG_ERR, " [hw%d][slot%d] ctrl_channel_dev_context(%s) init failed.", hw_id, slot_id,
	    ctx->dev_name);
	return rc;
}


void isp_unregister_contrl_channel_device_os(struct ctrl_channel_dev_context *ctx, uint32_t hw_id, uint32_t slot_id)
{
		device_destroy(g_ctrl_channel_class,
			       MKDEV(g_ctrl_channel_major, (slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER))));
		cdev_del(&ctx->ctrl_dev);
		ctx->dev_inited = 0;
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

		LOG(LOG_INFO, "[hw%d][slot%d] misc_deregister dev: %s.", hw_id, slot_id,
		    ctx->dev_name);
}
