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
#include "hobot_mipi_host_os.h"
#include "hobot_mipi_host_ops.h"
#include "qnx_cdev.h"

#define MIPI_HOST_NAME		"mipi_host"

extern const struct mipi_sub_ops_s mipi_host_ops;
/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi host(rx) device interrupt handle
 *
 * @param[in] this_irq: mipi host(rx) irq number
 * @param[in] data: mipi host(rx) device struct
 *
 * @return IRQ_HANDLED:Success, IRQ_NONE:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
irqreturn_t mipi_host_irq_func(int32_t this_irq, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_hdev_s *hdev = (struct mipi_hdev_s *)data;

	if (hdev == NULL) {
		return IRQ_NONE;
	}

	if (this_irq >= 0) {
		osal_disable_irq((uint32_t)this_irq);
	}

	hobot_mipi_host_irq_func_do(hdev);

	if (this_irq >= 0) {
		osal_enable_irq((uint32_t)this_irq);
	}

	return IRQ_HANDLED;
}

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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hobot_mipi_host_remove(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	int i;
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
 * @brief mipi host(rx) device creat from platfrom
 *
 * @param[in] pdev: mipi host(rx) platform device
 * @param[out] phdev: hdev point alloc created with port index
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_mipi_host_probe_alloc_hdev(struct platform_device *pdev, struct mipi_hdev_s **phdev)
{
	struct mipi_hdev_s *hdev;
	int32_t port, ret;
	uint32_t node_val;
	port = of_alias_get_id(pdev->dev.of_node, "mipihost");
	if (port >= MIPI_HOST_MAX_NUM) {
		mipi_err(NULL, "[%s] port %d >= %d overflow error\n", __func__, port,
				MIPI_HOST_MAX_NUM);
		return -ERANGE;
	}
	if (port < 0) {
		port = 0;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_violation
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	hdev = (struct mipi_hdev_s *)osal_kmalloc(sizeof(struct mipi_hdev_s), OSAL_KMALLOC_KERNEL);
	if (hdev == NULL) {
		mipi_err(NULL, "[%s] devm_kmalloc failed\n", __func__);
		return -ENOMEM;
	}
	(void)memset((void *)hdev, 0, sizeof(struct mipi_hdev_s));
	/* prepare: report */
	hdev->port = port;
	hdev->osdev.devno = (uint32_t)port;
	/* prepare: mode */
	ret = of_property_read_u32(pdev->dev.of_node,
			"ap-mode", &node_val);
	if (ret != 0) {
		node_val = 0U;
	}
	hdev->host.ap = (int32_t)node_val;
	ret = of_property_read_u32(pdev->dev.of_node,
			"hw-mode", &node_val);
	if (ret != 0) {
		node_val = 0U;
	}
	hdev->host.hw = (int32_t)node_val;
	*phdev = hdev;
	return 0;
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi host(rx) device iomem map from platform
 *
 * @param[in] pdev: mipi host(rx) platform device
 * @param[in] hdev: mipi host(rx) operation hdev struct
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
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_mipi_host_probe_iomem_init(struct platform_device *pdev, struct mipi_hdev_s *hdev)
{
	struct mipi_host_s *host = &hdev->host;
	struct resource *res;
	int32_t ret = 0;

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (res == NULL) {
		mipi_err(NULL, "[%s] get base mem res error\n", __func__);
		return -ENOMEM;
	}
	host->iomem = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(host->iomem)) {
		mipi_err(NULL, "[%s] remap base mem res error\n", __func__);
		host->iomem = NULL;
		ret = (int32_t)PTR_ERR(host->iomem);
	} else {
		host->reg.base = (uint32_t)res->start;
		host->reg.size = (uint32_t)(res->end - res->start + 1U);

		res = platform_get_resource(pdev, IORESOURCE_MEM, 1);
		if (res != NULL) {
			host->phy_iomem = devm_ioremap_resource(&pdev->dev, res);
			if (IS_ERR(host->phy_iomem)) {
				mipi_err(NULL, "[%s] remap phy mem res error\n", __func__);
				ret = (int32_t)PTR_ERR(host->phy_iomem);
				host->phy_iomem = NULL;
				osal_iounmap(host->iomem);
				host->iomem = NULL;
			} else {
				host->phy_reg.base = (uint32_t)res->start;
				host->phy_reg.size = (uint32_t)(res->end - res->start + 1U);
			}
		}
	}

	return ret;
}
/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi host(rx) device irq requeset from platform
 *
 * @param[in] pdev: mipi host(rx) platform device
 * @param[in] hdev: mipi host(rx) operation hdev struct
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_mipi_host_probe_irq_init(struct platform_device *pdev, struct mipi_hdev_s *hdev)
{
#ifdef MIPI_HOST_INT_USE_TIMER
	osal_timer_init(&hdev->irq_timer, mipi_host_irq_timer_func, hdev);

	return 0;
#else
	struct mipi_host_s *host = &hdev->host;
	int32_t ret;

	host->irq = platform_get_irq(pdev, 0);
	if (host->irq < 0) {
		mipi_err(NULL, "[%s] get irq num error\n", __func__);
		host->irq = 0;
		return -ENODEV;
	}

	ret = devm_request_irq(&pdev->dev, (uint32_t)host->irq,
				mipi_host_irq_func,
				IRQF_TRIGGER_HIGH,
				dev_name(&pdev->dev),
				(void *)hdev);
	if (ret != 0) {
		mipi_err(NULL, "[%s] request irq error %d\n", __func__, ret);
	}
	return ret;
#endif
}
/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi host(rx) device snrclk init from platform
 *
 * @param[in] pdev: mipi host(rx) platform device
 * @param[in] hdev: mipi host(rx) operation hdev struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void hobot_mipi_host_probe_snrclk_init(struct platform_device *pdev, struct mipi_hdev_s *hdev)
{
#ifdef CONFIG_HOBOT_MIPI_HOST_SNRCLK
	struct mipi_host_s *host = &hdev->host;
	uint32_t node_val;
	int32_t ret;

	host->snrclk.pinctrl = (void *)devm_pinctrl_get(&pdev->dev);
	if (IS_ERR(host->snrclk.pinctrl)) {
		host->snrclk.pinctrl = NULL;
	} else {
		host->snrclk.enable = (void *)pinctrl_lookup_state(host->snrclk.pinctrl,
			"enable");
		if (IS_ERR(host->snrclk.enable)) {
			host->snrclk.enable = NULL;
		}
		host->snrclk.disable = (void *)pinctrl_lookup_state(host->snrclk.pinctrl,
			"disable");
		if (IS_ERR(host->snrclk.disable)) {
			host->snrclk.disable = NULL;
		}
	}

	ret = of_property_read_u32(pdev->dev.of_node,
			"snrclk-idx", &node_val);
	host->snrclk.index = (ret != 0) ? -1 : (int32_t)node_val;

	ret = of_property_read_u32(pdev->dev.of_node,
			"clock-frequency", &node_val);
	if (ret == 0) {
		host->snrclk.probe_init = 1U;
		host->snrclk.probe_freq = node_val;
	} else {
		host->snrclk.probe_init = 0U;
		host->snrclk.probe_freq = 0U;
	}
#endif
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi host(rx) device free to exit
 *
 * @param[in] pdev: mipi host(rx) platform device
 * @param[in] hdev: mipi host(rx) operation hdev struct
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
void hobot_mipi_host_probe_free(struct platform_device *pdev, struct mipi_hdev_s *hdev)
{
	struct mipi_host_s *host = &hdev->host;
#if MIPI_HOST_INT_DBG
#ifdef MIPI_HOST_INT_USE_TIMER
	if (hdev->irq_timer.function != NULL) {
		(void)osal_timer_stop(&hdev->irq_timer);
		hdev->irq_timer.function = NULL;
	}
#else
	if (host->irq != 0) {
		(void)devm_free_irq(&pdev->dev, (uint32_t)host->irq, (void *)hdev);
		host->irq = 0;;
	}
#endif
#endif
	if (host->iomem != NULL) {
		osal_iounmap(host->iomem);
		host->iomem = NULL;
	}
	if (host->phy_iomem != NULL) {
		osal_iounmap(host->phy_iomem);
		host->phy_iomem = NULL;
	}
	osal_kfree((void *)hdev);
	platform_set_drvdata(pdev, NULL);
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
		ret = hobot_mipi_host_remove(NULL);
	}
	return (int32_t)ret;
}

