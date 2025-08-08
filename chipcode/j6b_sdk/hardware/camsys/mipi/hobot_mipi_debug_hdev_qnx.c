/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

/**
 * @file hobot_mipi_debug_hdev_qnx.c
 *
 * @NO{S10E03C01}
 * @ASIL{B}
 */

#include "hobot_mipi_csi.h"
#include "hobot_mipi_host_ops.h"
#include "hobot_mipi_debug.h"
#define MIPIHOST_SYSFS_PATH	"/sys/class/vps/"
extern const struct file_operations hobot_mipi_host_fops;
extern const struct attribute_group *host_attr_groups[];

/* global var */
/**
 * @var g_mh_majo
 * the major id of device, valid if not 0.
 * see: hobot_mipi_host_probe_cdev, hobot_mipi_host_remove_cdev
 */
static uint32_t g_mh_major;

/**
 * @var g_dhdev_mask
 * the number mask of debug devices.
 */
static uint32_t g_dhdev_mask;

/**
 * @var g_dhdevs
 * the struct array of debug devices.
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
struct mipi_dhdev_s *g_dhdevs;

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_mipi_host_probe_cdev(struct mipi_dhdev_s *dhdev)
{
	int32_t ret;
	dev_t devno;
	char device_name[20];
	struct os_dev *osdev = &dhdev->osdev;
	struct qnx_cdev *p_cdev;
	struct class *p_class = NULL;


	if ((dhdev->dops != NULL) && (dhdev->dops->class_host != NULL))
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		p_class = (struct class *)dhdev->dops->class_host(1);
	if(p_class == NULL) {
		mipi_info(NULL, "[%s] no class support\n", __func__);
		return 0;
	}

	devno = MKDEV(g_mh_major, (uint32_t)(dhdev->port));
	osdev->devno = devno;
	p_cdev = &osdev->cdev_s;
	p_cdev->pool_attr.hi_water = 1U;
	snprintf(device_name, sizeof(device_name), "%s%d", MIPI_HOST_DNAME, dhdev->port);
	ret = qnx_drv_register_ops_unlocked(p_cdev, device_name, devno, &hobot_mipi_host_fops);
	if (ret != 0) {
		mipi_err(NULL, "[%s] qnx cdev add error %d\n", __func__, ret);
		qnx_drv_unregister(p_cdev);
		dhdev->dops->class_host(0);
		return ret;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	osdev->dev = osal_malloc(sizeof (struct device));
	memset(osdev->dev, 0, sizeof (struct device));
	snprintf(osdev->dev->kobj.sfs.path, sizeof(osdev->dev->kobj.sfs.path), "%s%s",
					MIPIHOST_SYSFS_PATH, device_name);
	ret = sysfs_create_groups(&osdev->dev->kobj, host_attr_groups);
	if (ret < 0) {
		mipi_err(NULL, "[%s] sysfs create error %d\n", __func__, ret);
		sysfs_remove_groups(&osdev->dev->kobj, host_attr_groups);
		osal_free(osdev->dev);
		dhdev->dops->class_host(0);
		return ret;
	}
	dev_set_drvdata(osdev->dev, (void *)dhdev);
	osdev->dev->kobj.dev = osdev->dev; 

	dhdev->p_class = p_class;

	return 0;
}

static void hobot_mipi_host_remove_cdev(struct mipi_dhdev_s *dhdev)
{
	struct os_dev *osdev = &dhdev->osdev;

	if (dhdev->p_class != NULL) {
		sysfs_remove_groups(&osdev->dev->kobj, host_attr_groups);
		osal_free(osdev->dev);
		qnx_drv_unregister(&osdev->cdev_s);
	}

	osdev->dev = NULL;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
int32_t hobot_mipi_host_debug_remove(uint32_t mask)
{
	struct mipi_dhdev_s *dhdev;
	uint32_t i;
	uint32_t n = (mask == (uint32_t)0) ? g_dhdev_mask : mask;

	if (g_dhdevs != NULL) {
		for (i = 0; i < (uint32_t)MIPI_CSI_RXNUM; i++) {
			if ((n & ((uint32_t)0x1 << i)) == 0U)
				continue;
			dhdev = &g_dhdevs[i];

			mipi_info(&dhdev->osdev, "debug remove\n");
			hobot_mipi_host_remove_cdev(dhdev);
			if ((dhdev->ops != NULL) && (dhdev->ops->osdev != NULL)) {
				struct os_dev *osdev = dhdev->ops->osdev(i);
				if ((osdev != NULL) && (osdev->dev != NULL))  {
					osdev->dev = NULL;
				}
			}
			if ((dhdev->dops != NULL) && (dhdev->dops->class_host != NULL))
				dhdev->dops->class_host(0);
		}
		g_dhdev_mask &= ~n;
		if (g_dhdev_mask == 0U) {
			osal_free(g_dhdevs);
			g_dhdevs = NULL;

			if (g_mh_major != 0U) {
				g_mh_major = 0U;
			}
		}
	}

	return 0;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_mipi_host_debug_probe(uint32_t mask, const struct mipi_sub_ops_s *ops,
		const struct mipi_dbg_ops_s *dops)
{
	struct mipi_dhdev_s *dhdev;
	int32_t ret;
	uint32_t done = 0U;
	uint32_t size = 0;
	uint32_t i;

	if (mask == (uint32_t)0)
		return -ENODEV;
	if (g_dhdev_mask != 0U)
		return -EBUSY;

	for (i = 0; i < (uint32_t)MIPI_CSI_RXNUM; i++) {
		if ((mask & ((uint32_t)0x1 << i)) != 0U)
			size = i + (uint32_t)1;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	g_dhdevs = (struct mipi_dhdev_s *)osal_malloc(sizeof(struct mipi_dhdev_s) * size);
	if (IS_ERR(g_dhdevs)) {
		mipi_err(NULL, "[%s] malloc failed\n", __func__);
		g_dhdevs = NULL;
		return -ENOMEM;
	}
	(void)memset((void *)g_dhdevs, 0, sizeof(struct mipi_dhdev_s) * size);

	if (g_mh_major == 0U) {
		g_mh_major = 1;
	}

	for (i = 0; i < (uint32_t)MIPI_CSI_RXNUM; i++) {
		if ((mask & ((uint32_t)0x1 << i)) == 0U)
			continue;
		/* prepare: dhdev */
		dhdev = &g_dhdevs[i];
		/* prepare: base */
		dhdev->port = i;
		dhdev->ops = ops;
		dhdev->dops = dops;
		/* prepare: cdev */
		ret = hobot_mipi_host_probe_cdev(dhdev);
		if (ret != 0) {
			mipi_err(NULL, "[%s] hobot_mipi_host_probe_cdev error %d\n", __func__, ret);
			g_mh_major = 0U;
			hobot_mipi_host_debug_remove(done);
			return ret;
		}
		if ((dhdev->ops != NULL) && (dhdev->ops->osdev != NULL)) {
			struct os_dev *osdev = dhdev->ops->osdev(i);
			if ((osdev != NULL) && (osdev->dev == NULL))  {
				osdev->dev = dhdev->osdev.dev;
			}
		}
		done |= ((uint32_t)0x1 << i);
		mipi_info(&dhdev->osdev, "debug probed\n");
	}
	g_dhdev_mask = mask;

	return 0;
}
