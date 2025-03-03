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

#ifndef __SYSTEM_CHARDEV_H__
#define __SYSTEM_CHARDEV_H__

#include "system_types.h"
#ifdef __QNX__
#include "qnx_cdev.h"
#endif
/**
 *   Spawn (misc) character device as the access channel for the Control Software.
 *   Make sense only for the Firmware running in Linux kernel space.
 *   One client at a time supported.
 *
 *   @return  0 - on success
 *           -1 - on error
 */
int32_t system_chardev_init(void);

/**
 *   Nonblocking read from the character device.
 *
 *   @return  number of bytes read on success
 *           -1 is returned after userspace application connected or disconnected
 */
int system_chardev_read(char *data, int size);

/**
 *   Nonblocking write to the character device.
 *
 *   @return  number of bytes written on success
 *           -1 is returned after userspace application connected or disconnected
 */
int system_chardev_write(const char *data, int size);

/**
 *   Deregister character device.
 *
 *   @return  0 - on success
 *           -1 - on error
 */
int system_chardev_destroy(void);

int acamera_chardev_init(void);
int acamera_chardev_read(uint32_t hw_id, void *unused, uint8_t *data, int size);
int acamera_chardev_write(uint32_t hw_id, void *unused, const uint8_t *data, int size);
int acamera_chardev_destroy(void);
int32_t system_chardev_register(void);
void system_chardev_unregister(void);

enum ISP_IQ_OPS_INFO_E {
	ISP_IQ_OPS_NULL = 0u,
	ISP_IQ_OPS_LOG_MASK,
	ISP_IQ_OPS_LOG_LEVEL,
	ISP_IQ_OPS_QUICK_START_FLAG,
	ISP_IQ_OPS_CALIB_INFO,
	ISP_IQ_OPS_FLOW_ID,
	ISP_IQ_OPS_COMBINE_PERFOR_INFO,
	ISP_IQ_OPS_MEDADATA_2A_INFO,
	ISP_IQ_OPS_MAX,
};

typedef struct isp_iq_param_s {
	uint32_t id;
	uint32_t val;
	char *name;
} isp_iq_param_t;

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

extern uint32_t get_ae_quick_start_flag(void);
extern uint32_t get_metadata_2a_flag(void);

isp_iq_param_t *get_isp_iq_param(void);
int32_t isp_iq_device_param_show(isp_iq_param_t *p_node, uint32_t max_node,
		const char *name, char *buf);
int32_t isp_iq_device_param_store(isp_iq_param_t *p_node, uint32_t max_node,
		const char *name, const char *buf, int32_t count);

extern struct file_operations isp_fops;
extern struct isp_system_chardev g_system_chardev;
#endif /* __SYSTEM_CHARDEV_H__ */
