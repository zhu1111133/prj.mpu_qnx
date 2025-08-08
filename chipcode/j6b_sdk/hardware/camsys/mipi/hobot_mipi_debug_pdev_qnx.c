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
 * @file hobot_mipi_debug_pdev_qnx.c
 *
 * @NO{S10E03C01}
 * @ASIL{B}
 */

#include "hobot_mipi_phy.h"
#include "hobot_mipi_phy_ops.h"
#include "hobot_mipi_csi.h"
#include "hobot_mipi_debug.h"
#define MIPIPHY_SYSFS_PATH	"/sys/class/vps/"

extern const struct attribute_group *phy_attr_groups[];
extern const struct file_operations hobot_mipi_phy_regs_fops;
extern struct mipi_dpdev_s g_dpdevs;
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
/* global var */
/* the major id of device, valid if not 0.
 * see: hobot_mipi_dphy_probe_cdev, hobot_mipi_dphy_remove_cdev
 */
static uint32_t g_mp_major;
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_mipi_phy_probe_cdev(struct mipi_dpdev_s *dpdev)
{
	int32_t ret;
	struct os_dev *osdev = &dpdev->osdev;
	struct qnx_cdev *p_cdev = &osdev->cdev_s;
	struct class *p_class = NULL;

	if ((dpdev->dops != NULL) && (dpdev->dops->class_phy != NULL))
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		p_class = (struct class *)dpdev->dops->class_phy(1);
	if(p_class == NULL) {
		mipi_info(NULL, "[%s] no class support\n", __func__);
		return 0;
	}

	osdev->devno = MKDEV(g_mp_major, 0U);
	//cdev_init(p_cdev, &hobot_mipi_phy_regs_fops);
	p_cdev->pool_attr.hi_water = 1U;
	ret = qnx_drv_register_ops_unlocked(p_cdev, MIPI_PHY_DNAME, osdev->devno, &hobot_mipi_phy_regs_fops);
	if (ret != 0) {
		mipi_err(NULL, "[%s] qnx cdev add error %d\n", __func__, ret);
		qnx_drv_unregister(p_cdev);
		dpdev->dops->class_phy(0);
		return ret;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	osdev->dev = osal_malloc(sizeof (struct device));
	memset(osdev->dev, 0, sizeof (struct device));
	snprintf(osdev->dev->kobj.sfs.path, sizeof(osdev->dev->kobj.sfs.path), "%s%s",
					MIPIPHY_SYSFS_PATH, MIPI_PHY_DNAME);
	ret = sysfs_create_groups(&osdev->dev->kobj, phy_attr_groups);
	if (ret < 0) {
		mipi_err(NULL, "[%s] sysfs create error %d\n", __func__, ret);
		sysfs_remove_groups(&osdev->dev->kobj, phy_attr_groups);
		osal_free(osdev->dev);
		dpdev->dops->class_phy(0);
		return ret;
	}
	dev_set_drvdata(osdev->dev, (void *)dpdev);
	osdev->dev->kobj.dev = osdev->dev; 
	dpdev->p_class = p_class;

	return 0;
}

static void hobot_mipi_phy_remove_cdev(struct mipi_dpdev_s *dpdev)
{
	struct os_dev *osdev = &dpdev->osdev;

	if (dpdev->p_class != NULL) {
		sysfs_remove_groups(&osdev->dev->kobj, phy_attr_groups);
		osal_free(osdev->dev);
		qnx_drv_unregister(&osdev->cdev_s);
	}

	osdev->dev = NULL;
	return;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_mipi_phy_debug_remove(void)
{
	struct mipi_dpdev_s *dpdev = &g_dpdevs;

	mipi_info(NULL, "phy debug remove\n");
	(void)hobot_mipi_phy_remove_cdev(dpdev);

	if ((dpdev->dops != NULL) && (dpdev->dops->class_phy != NULL))
		dpdev->dops->class_phy(0);

	if (g_mp_major != 0U) {
		//unregister_chrdev_region((dev_t)(MKDEV(g_mp_major, 0U)), 1U);
		g_mp_major = 0U;
	}

	return 0;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_mipi_phy_debug_probe(const struct mipi_phy_ops_s *ops,
		const struct mipi_phy_dbg_ops_s *dops)
{
	struct mipi_dpdev_s *p_dpdev;
	int32_t ret = 0;

	p_dpdev = &g_dpdevs;
	(void)memset((void *)p_dpdev, 0, sizeof(struct mipi_dpdev_s));

	if (g_mp_major == 0U) {
		//ret = alloc_chrdev_region(&devno, 0, 1U, MIPI_PHY_DNAME);
		//if (ret < 0) {
		//	mipi_err(NULL, "[%s] alloc chrdev %s error %d\n", __func__,
		//			MIPI_PHY_DNAME, ret);
		//	return ret;
		//}
		//g_mp_major = MAJOR(devno);
		g_mp_major = 2;
	}

	/* prepare: base */
	p_dpdev->ops = ops;
	p_dpdev->dops = dops;
	/* prepare: cdev */
	ret = hobot_mipi_phy_probe_cdev(p_dpdev);
	if (ret != 0) {
		mipi_err(NULL, "[%s] hobot_mipi_phy_probe_cdev error %d\n", __func__, ret);
		return ret;
	}
	if ((p_dpdev->ops != NULL) && (p_dpdev->ops->osdev != NULL)) {
		struct os_dev *osdev = p_dpdev->ops->osdev();
		if ((osdev != NULL) && (osdev->dev == NULL))  {
			osdev->dev = p_dpdev->osdev.dev;
		}
	}
	mipi_info(NULL, "phy debug probed\n");

	return 0;
}

