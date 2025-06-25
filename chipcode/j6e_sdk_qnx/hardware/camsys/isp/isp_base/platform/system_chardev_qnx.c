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
#include "system_chardev.h"

#define SYSTEM_CHARDEV_FIFO_SIZE 4 * 8192

#define SYSTEM_CHARDEV_NAME "ac_isp"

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

static struct attribute *param_attr[] = {
	&dev_attr_log_mask.attr,
	&dev_attr_log_level.attr,
	&dev_attr_quick_start_flag.attr,
	&dev_attr_calib_info.attr,
	&dev_attr_flow_id.attr,
	&dev_attr_combine_perfor_info.attr,
	&dev_attr_metadata_2a_info.attr,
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
 * @callergraph	if (rc) {
		LOG(LOG_ERR, "Error: register ISP device failed, ret: %d.", rc);
		return rc;
	}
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
	p_chardev->cdev.pool_attr.hi_water = 2U;
#endif

	p_chardev->minor = MISC_DYNAMIC_MINOR;
	p_chardev->fops = &isp_fops;

	p_chardev->groups = (const struct attribute_group **)&attr_groups;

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
