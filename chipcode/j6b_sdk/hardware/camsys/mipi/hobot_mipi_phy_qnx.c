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
#include "hobot_mipi_phy.h"
#include "hobot_mipi_phy_ops.h"
#include "qnx_cdev.h"
#include "camsys.h"
/**
 * @file hobot_mipi_phy_qnx.c
 *
 * @NO{S10E03C02}
 * @ASIL{B}
 */

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy device remove
 *
 * @param[in] pdev: mipi phy platform device
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
extern int mipi_csi_init(void);
extern int mipi_csi_deinit(void);
extern int32_t hobot_mipi_phy_probe(struct platform_device *pdev);

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy device remove
 *
 * @param[in] pdev: mipi phy platform device
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hobot_mipi_phy_remove(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct mipi_pdev_s *p_pdev = (struct mipi_pdev_s *)platform_get_drvdata(pdev);
	struct mipi_dphy_s *dphy = &p_pdev->dphy;

	// first  deinit mipi host
	mipi_csi_deinit();

	// second remove  mipi phy
	if (dphy->iomem != NULL) {
		osal_iounmap(dphy->iomem);
		dphy->iomem = NULL;
	}
	hobot_mipi_phy_remove_do(p_pdev);
	osal_kfree((void *)p_pdev);
	platform_set_drvdata(pdev, NULL);
	return 0;
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy & mipi csi init thread
 *
 * @param[in] arg: thread data
 *
 * @return (void *) 0:Success, NULL:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void *hobot_mipi_phy_thread(void *arg)
{
	struct platform_device *pdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct camsys_thread_entity* mipihost_entity = (struct camsys_thread_entity *)arg;
	int ret;
	if (mipihost_entity == NULL) {
		mipi_err(NULL, "mipihost_entity is null\n");
		return NULL;
	}
	pdev = qnx_drv_register_device(NULL, "hobot,mipi-phy", hobot_mipi_phy_probe);
	if (pdev == NULL) {
		mipi_err(NULL, "%s %dfailed\n", __func__, __LINE__);
		return NULL;
	}
	mipihost_entity->func_driver_remove = hobot_mipi_phy_remove;
	mipihost_entity->pdev[0] = pdev;
	ret = mipi_csi_init();
	if (ret < 0) {
		mipi_err(NULL, "%s %dfailed\n", __func__, __LINE__);
		return NULL;
	}
	osal_module_param_init(mipi_phy);

	return ((void *)0);
}
