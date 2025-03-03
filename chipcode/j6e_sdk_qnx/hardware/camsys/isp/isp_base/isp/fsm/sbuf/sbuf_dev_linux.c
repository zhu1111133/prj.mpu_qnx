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

#include "sbuf_mgr.h"
#include "isp_drv.h"
#include "module_ctrl.h"
#include "isp_vpf_driver.h"
#include "isp_frameid.h"
#include "system_chardev.h"
#include "sbuf_func.h"

#if defined(CUR_MOD_NAME)
#undef CUR_MOD_NAME
#define CUR_MOD_NAME LOG_MODULE_SBUF
#else
#define CUR_MOD_NAME LOG_MODULE_SBUF
#endif

static int g_sbuf_channel_major;
static uint32_t g_sbuf_channel_num;
static struct class *g_sbuf_channel_class;

int sbuf_alloc_share_memory_os(struct sbuf_mgr *p_sbuf_mgr)
{
	int i;
	//p_sbuf_mgr->buf_allocated = kzalloc( p_sbuf_mgr->len_allocated, GFP_KERNEL );

	p_sbuf_mgr->buf_allocated = vmalloc_user(p_sbuf_mgr->len_allocated);
	if (!p_sbuf_mgr->buf_allocated) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Alloc memory failed.", p_sbuf_mgr->hw_id, p_sbuf_mgr->slot_id);
		return -ENOMEM;
	}

	/* Make the used buffer page aligned. */
	p_sbuf_mgr->buf_used = (void *)(((unsigned long)p_sbuf_mgr->buf_allocated + PAGE_SIZE - 1) & PAGE_MASK);

	LOG(LOG_INFO, "[hw%d][slot%d]sbuf: len_needed: %zu, len_alloc: %u, len_used: %u, page_size: %lu, buf_alloc: %pK, buf_used: %pK.",
	    p_sbuf_mgr->hw_id, p_sbuf_mgr->slot_id, sizeof(struct fw_sbuf), p_sbuf_mgr->len_allocated, p_sbuf_mgr->len_used,
	    PAGE_SIZE, p_sbuf_mgr->buf_allocated, p_sbuf_mgr->buf_used);

	/* Set the page as reserved so that it won't be swapped out. */
	for (i = 0; i < p_sbuf_mgr->len_used; i += PAGE_SIZE) {
		SetPageReserved(vmalloc_to_page(p_sbuf_mgr->buf_used + i));
	}
	return 0;
}

int32_t sbuf_dev_init(uint32_t hw_id, uint32_t slot_id)
{
	int32_t rc;
	dev_t devno;

	system_memset(&sbuf_contexts[hw_id][slot_id], 0, sizeof(struct sbuf_context));
	rc = snprintf(sbuf_contexts[hw_id][slot_id].dev_name, SBUF_DEV_NAME_LEN, SBUF_DEV_FORMAT, hw_id, slot_id);
	if (rc > SBUF_DEV_NAME_LEN) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: snprintf is failed, ret: %d.", hw_id, slot_id, rc);
	}

	// alloc cdev
	if (g_sbuf_channel_major == 0) {
		rc = alloc_chrdev_region(&devno, 0, ISP_IP_MAX * FIRMWARE_SENSOR_NUMBER, SBUF_CHANNEL_NAME);
		if (rc) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error: alloc_chrdev_region is failed, ret: %d.", hw_id, slot_id, rc);
			return rc;
		}
		g_sbuf_channel_major = MAJOR(devno);
	}

	devno = MKDEV(g_sbuf_channel_major, (slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER)));
	sbuf_contexts[hw_id][slot_id].devno = devno;
	// init cdev
	cdev_init(&sbuf_contexts[hw_id][slot_id].ctrl_dev, &sbuf_mgr_fops);
	sbuf_contexts[hw_id][slot_id].ctrl_dev.owner = THIS_MODULE;

	// add cdev
	rc = cdev_add(&sbuf_contexts[hw_id][slot_id].ctrl_dev, devno, 1);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: register ISP sbuf device failed, ret: %d.", hw_id, slot_id, rc);
		goto failed_add_cdev;
	}

	if (!g_sbuf_channel_class) {
		g_sbuf_channel_class = class_create(THIS_MODULE, SBUF_CHANNEL_NAME);
		if (IS_ERR(g_sbuf_channel_class)) {
			rc = PTR_ERR(g_sbuf_channel_class);
			LOG(LOG_ERR, "[hw%d][slot%d]Error: alloc class is failed, ret: %d.", hw_id, slot_id, rc);
			g_sbuf_channel_class = NULL;
			goto failed_create_dev;
		}
	}

	sbuf_contexts[hw_id][slot_id].dev = device_create(g_sbuf_channel_class, NULL, devno,
							  NULL, sbuf_contexts[hw_id][slot_id].dev_name);
	if (IS_ERR(sbuf_contexts[hw_id][slot_id].dev)) {
		rc = PTR_ERR(sbuf_contexts[hw_id][slot_id].dev);
		LOG(LOG_ERR, "[hw%d][slot%d]Error: register ISP sbuf device failed, ret: %d.", hw_id, slot_id, rc);
		sbuf_contexts[hw_id][slot_id].dev = NULL;
		goto failed_create_class;
	}

	sbuf_contexts[hw_id][slot_id].dev_minor_id = slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER);

	sbuf_contexts[hw_id][slot_id].dev_inited = 1;
	g_sbuf_channel_num++;

	LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_init sbuf_context(%s) init OK.", hw_id, slot_id, sbuf_contexts[hw_id][slot_id].dev_name);

	return 0;

failed_create_class:
	if (g_sbuf_channel_num == 0) {
		if (g_sbuf_channel_class) {
			class_destroy(g_sbuf_channel_class);
			g_sbuf_channel_class = NULL;
		}
	}
failed_create_dev:
	cdev_del(&sbuf_contexts[hw_id][slot_id].ctrl_dev);
failed_add_cdev:
	if (g_sbuf_channel_num == 0) {
		if (g_sbuf_channel_major) {
			unregister_chrdev_region(MKDEV(g_sbuf_channel_major, 0), FIRMWARE_SENSOR_NUMBER);
		}
	}
	LOG(LOG_ERR, "[hw%d][slot%d]sbuf_context(%s) init failed.", hw_id, slot_id, sbuf_contexts[hw_id][slot_id].dev_name);

	return rc;
}

void sbuf_dev_deinit(uint32_t hw_id, uint32_t slot_id)
{
	uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

	if (slot_id >= context_number) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: Invalid FW context ID max is: %d.", hw_id, slot_id, context_number - 1);
		return;
	}

	LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_deinit sbuf_context(%s) status(%d) deinit start.",
		hw_id, slot_id, sbuf_contexts[hw_id][slot_id].dev_name, sbuf_contexts[hw_id][slot_id].dev_inited);
	if (sbuf_contexts[hw_id][slot_id].dev_inited) {
		device_destroy(g_sbuf_channel_class, MKDEV(g_sbuf_channel_major, (slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER))));
		cdev_del(&sbuf_contexts[hw_id][slot_id].ctrl_dev);
		sbuf_contexts[hw_id][slot_id].dev_inited = 0;
		g_sbuf_channel_num--;
		LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_deinit	unregister_chrdev_region.g_sbuf_channel_num = %d", hw_id, slot_id, g_sbuf_channel_num);
		if (g_sbuf_channel_num == 0) {
			if (g_sbuf_channel_major) {
				LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_deinit	unregister_chrdev_region", hw_id, slot_id);
				unregister_chrdev_region(MKDEV(g_sbuf_channel_major, 0), FIRMWARE_SENSOR_NUMBER);
			}
			if (g_sbuf_channel_class) {
				LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_deinit	class_destroy", hw_id, slot_id);
				class_destroy(g_sbuf_channel_class);
				g_sbuf_channel_class = NULL;
			}
		}
		LOG_PR_INFO("[hw%d][slot%d]Deinit dev: %s, devno: %d.",
		    hw_id, slot_id,
		    sbuf_contexts[hw_id][slot_id].dev_name,
		    sbuf_contexts[hw_id][slot_id].devno);
	} else {
		LOG(LOG_WARNING, "[hw%d][slot%d]dev not inited, do nothing.", hw_id, slot_id);
	}
}
