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
//#include "hobot_mipi_debug.h"
#define MIPIPHY_SYSFS_PATH	"/sys/class/vps/"

extern const struct attribute_group *phy_attr_groups[];
extern const struct file_operations hobot_mipi_phy_regs_fops;
extern uint32_t g_mp_major;
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hobot_mipi_phy_probe_cdev(struct mipi_dpdev_s *dpdev)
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
	p_cdev->pool_attr.hi_water = 6U;
	ret = qnx_drv_register_ops_unlocked(p_cdev, MIPI_PHY_DNAME, osdev->devno, &hobot_mipi_phy_regs_fops);
	if (ret != 0) {
		mipi_err(NULL, "[%s] qnx cdev add error %d\n", __func__, ret);
		dpdev->dops->class_phy(0);
		return ret;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	osdev->dev = osal_malloc(sizeof (struct device));
	if (osdev->dev == NULL) {
		mipi_err(NULL, "[%s] malloc osdev->dev error\n", __func__);
		qnx_drv_unregister(p_cdev);
		dpdev->dops->class_phy(0);
		return -ENOMEM;
	}
	memset(osdev->dev, 0, sizeof (struct device));
	(void)snprintf(osdev->dev->kobj.sfs.path, sizeof(osdev->dev->kobj.sfs.path), "%s%s",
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

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void hobot_mipi_phy_remove_cdev(struct mipi_dpdev_s *dpdev)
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
