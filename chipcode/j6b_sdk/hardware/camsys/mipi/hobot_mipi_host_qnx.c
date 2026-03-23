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
 * @file hobot_mipi_host_qnx.c
 *
 * @NO{S10E03C01}
 * @ASIL{B}
 */

#include "hobot_mipi_csi.h"
#include "hobot_mipi_host.h"
#include "hobot_mipi_host_ops.h"
#include "qnx_cdev.h"

extern const struct mipi_sub_ops_s mipi_host_ops;
extern int32_t hobot_mipi_host_probe(struct platform_device *pdev);
/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi host(rx) device remove
 *
 * @param[in] pdev: mipi host(rx) platform device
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_mipi_host_remove(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	uint32_t i;
	struct mipi_hdev_s *hdev;
	for (i = 0; i < (uint32_t)MIPI_HOST_MAX_NUM; i++) {
		hdev = hobot_mipi_host_hdev(i);
		if (hdev == NULL)
			continue;
		struct mipi_host_s *host = &hdev->host;

	#if MIPI_HOST_INT_DBG
	#ifdef MIPI_HOST_INT_USE_TIMER
		(void)osal_timer_stop(&hdev->irq_timer);
	#else
		(void)devm_free_irq(&pdev->dev, (uint32_t)host->irq, (void *)hdev);
	#endif
	#endif
		osal_iounmap(host->iomem);
		if (host->phy_iomem != NULL)
			osal_iounmap(host->phy_iomem);
		hobot_mipi_host_remove_do(hdev);
		osal_kfree((void *)hdev);
	}
	return 0;
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi host(rx) driver setup to probe devices
 *
 * @param[in] rx_ops: rx ops struct to store for csi driver
 *
 * @return >=0:Success and return host device valid mask, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
int32_t hobot_mipi_host_setup(const struct mipi_sub_ops_s **rx_ops)
{
	uint32_t retval, ret = 0;
	uint32_t i;
	struct platform_device *pdev;
	retval = 0;
	if (rx_ops != NULL) {
		pdev = qnx_drv_register_device(NULL, "hobot,mipi-host", hobot_mipi_host_probe);
		if (pdev == NULL) {
			mipi_err(NULL, "%s failed\n", __func__);
			return -ENODEV;
		} else {
			for (i = 0; i < (uint32_t)MIPI_HOST_MAX_NUM; i++) {
				if (hobot_mipi_host_hdev(i) != NULL)
					retval |= ((uint32_t)0x1 << i);
			}
			*rx_ops = &mipi_host_ops;
			ret = retval;
		}
	} else {
		hobot_mipi_host_remove(NULL);
	}
	return (int32_t)ret;
}

