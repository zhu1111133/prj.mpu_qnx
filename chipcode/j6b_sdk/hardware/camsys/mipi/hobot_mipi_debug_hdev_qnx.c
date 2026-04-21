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
//#include "hobot_mipi_debug.h"
#define MIPIHOST_SYSFS_PATH	"/sys/class/vps/"

extern const struct file_operations hobot_mipi_host_fops;
extern const struct attribute_group *host_attr_groups[];
extern uint32_t g_mh_major;

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hobot_mipi_host_probe_cdev(struct mipi_dhdev_s *dhdev)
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
	p_cdev->pool_attr.hi_water = 6U;
	(void)snprintf(device_name, sizeof(device_name), "%s%d", MIPI_HOST_DNAME, dhdev->port);
	ret = qnx_drv_register_ops_unlocked(p_cdev, device_name, devno, &hobot_mipi_host_fops);
	if (ret != 0) {
		mipi_err(NULL, "[%s] qnx cdev add error %d\n", __func__, ret);
		dhdev->dops->class_host(0);
		return ret;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	osdev->dev = osal_malloc(sizeof (struct device));
	if (osdev->dev == NULL) {
		mipi_err(NULL, "[%s] malloc osdev->dev error\n", __func__);
		qnx_drv_unregister(p_cdev);
		dhdev->dops->class_host(0);
		return -ENOMEM;
	}
	memset(osdev->dev, 0, sizeof (struct device));
	(void)snprintf(osdev->dev->kobj.sfs.path, sizeof(osdev->dev->kobj.sfs.path), "%s%s",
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

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void hobot_mipi_host_remove_cdev(struct mipi_dhdev_s *dhdev)
{
	struct os_dev *osdev = &dhdev->osdev;

	if (dhdev->p_class != NULL) {
		sysfs_remove_groups(&osdev->dev->kobj, host_attr_groups);
		osal_free(osdev->dev);
		qnx_drv_unregister(&osdev->cdev_s);
	}

	osdev->dev = NULL;
}
