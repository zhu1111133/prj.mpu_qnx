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
 * @file hobot_mipi_phy.c
 *
 * @NO{S10E03C02}
 * @ASIL{B}
 */

#define osdev_pre	"[PHY]"
#ifdef __linux__
#include <linux/init.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/ioctl.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/platform_device.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/seq_file.h>
#include <linux/of.h>
#endif

#include "hobot_mipi_phy_ops.h"

/* module params of reged num */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
osal_module_param(host_num, uint, 0444); /* PRQA S 0605,0636,4501 */ /* module_param macro */

/* module params: rxdphy vref */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
osal_module_param(rxdphy_vrefcd_lprx, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
osal_module_param(rxdphy_v400_prog, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
osal_module_param(rxdphy_deskew_cfg, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
/* TODO: cdphy adapt to fix */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
osal_module_param(mipi_partial_good_rx0, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
osal_module_param(mipi_partial_good_rx1, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
#endif
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
osal_module_param(rx_debug, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
osal_module_param(rx_fixed_lane_rate, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
osal_module_param(rx_cfg_clk_enum, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
/* module params of cdphy lp0 itiminrx_set */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
osal_module_param(cdphy_lp0_itiminrx_set, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
osal_module_param_define(mipi_phy, MODULE_PARAM(host_num), MODULE_PARAM(rxdphy_vrefcd_lprx),
					MODULE_PARAM(rxdphy_v400_prog), MODULE_PARAM(rxdphy_deskew_cfg),
					MODULE_PARAM(mipi_partial_good_rx0), MODULE_PARAM(mipi_partial_good_rx0),
					MODULE_PARAM(rx_debug),MODULE_PARAM(rx_fixed_lane_rate),
					MODULE_PARAM(rx_cfg_clk_enum),MODULE_PARAM(cdphy_lp0_itiminrx_set));
#else
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
osal_module_param_define(mipi_phy, MODULE_PARAM(host_num), MODULE_PARAM(rxdphy_vrefcd_lprx),
					MODULE_PARAM(rxdphy_v400_prog), MODULE_PARAM(rxdphy_deskew_cfg),
					MODULE_PARAM(rx_debug),MODULE_PARAM(rx_fixed_lane_rate),
					MODULE_PARAM(rx_cfg_clk_enum),MODULE_PARAM(cdphy_lp0_itiminrx_set));
#endif


//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_phy_register); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_phy_unregister); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_phy_resume); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_host_phy_initialize); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_host_phy_reset); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_host_phy_wait_ready); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_dphy_get_ctl); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_dphy_set_ctl); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_dphy_get_freqrange); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_dphy_set_freqrange); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_dphy_get_lanemode); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_dphy_set_lanemode); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_dphy_outclk_config); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_dphy_force_rx_mode); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
#endif
#ifdef CONFIG_HOBOT_DIAG_FUSA
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(hobot_mipi_phy_stl_setup_do); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
#endif

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy device ioctl operation
 *
 * @param[in] cmd: ioctl command
 * @param[in] arg: ioctl arg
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
static int32_t mipi_phy_ioctl(uint32_t cmd, unsigned long arg)
{
	struct mipi_pdev_s *pdev = hobot_mipi_phy_pdev();

	if (pdev == NULL) {
		return -EEXIST;
	}

	return hobot_mipi_phy_ioctl_do(pdev, cmd, arg);
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy device sys operation
 *
 * @param[in] type: sys operation type
 * @param[in] sub: sys operation sub type show or stroe
 * @param[in] name: sys node name
 * @param[in] buf: info to show or store
 * @param[in] count: buf size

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
static int32_t mipi_phy_sys(int32_t type, int32_t sub, const char *name, char *buf, int32_t count)
{
	struct mipi_pdev_s *pdev = hobot_mipi_phy_pdev();

	if (pdev == NULL) {
		return -EEXIST;
	}

	return hobot_mipi_phy_sys_do(type, sub, pdev, name, buf, count);
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy device get osdev struct pointer operation
 *
 * @return !NULL:Success os_dev point, NULL:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static os_dev_t *mipi_phy_osdev(void)
{
	struct mipi_pdev_s *pdev = hobot_mipi_phy_pdev();

	if (pdev == NULL) {
		return NULL;
	}

	return &pdev->osdev;
}

/**
 * @brief mipi phy driver ops
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static const struct mipi_phy_ops_s mipi_phy_ops = {
	.ioctl = mipi_phy_ioctl,
	.sys = mipi_phy_sys,
	.osdev = mipi_phy_osdev,
};

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy debug setup
 *
 * @param[in] phy_dbg_ops: phy debug callback struct for setup
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_mipi_phy_debug_setup(const mipi_phy_dbg_ops_t *phy_dbg_ops)
{
	int32_t ret;
	static const struct mipi_phy_dbg_ops_s *g_phy_dbg_ops;

	if ((phy_dbg_ops != NULL) && (g_phy_dbg_ops != NULL))
		return -EBUSY;

	if ((phy_dbg_ops != NULL) && (phy_dbg_ops->setup != NULL)) {
		ret = phy_dbg_ops->setup(&mipi_phy_ops);
		if (ret < 0)
			return ret;
	} else if ((g_phy_dbg_ops != NULL) && (g_phy_dbg_ops->setup != NULL)) {
		g_phy_dbg_ops->setup(NULL);
	} else {
		/*do nothing*/
	}
	g_phy_dbg_ops = phy_dbg_ops;
	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(hobot_mipi_phy_debug_setup); /* PRQA S 0307 */ /* EXPORT_SYMBOL_macro */

#if defined __linux__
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
static int32_t hobot_mipi_phy_remove(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct mipi_pdev_s *p_pdev = (struct mipi_pdev_s *)platform_get_drvdata(pdev);
	struct mipi_dphy_s *dphy = &p_pdev->dphy;

	if (dphy->iomem != NULL) {
		devm_iounmap(&pdev->dev, dphy->iomem);
		dphy->iomem = NULL;
	}
#if MIPI_DPHY_CLK_24M_OUT_J5
	if (dphy->outclk.iomem != NULL) {
		devm_iounmap(&pdev->dev, dphy->outclk.iomem);
		dphy->outclk.iomem = NULL;
	}
#endif
	hobot_mipi_phy_remove_do(p_pdev);
	osal_kfree((void *)p_pdev);
	platform_set_drvdata(pdev, NULL);
	return 0;
}
#elif defined __QNX__
extern int32_t hobot_mipi_phy_remove(struct platform_device *pdev);
#endif

static void hobot_mipi_phy_probe_res(struct platform_device *pdev, struct mipi_pdev_s *p_pdev)
{
	struct mipi_dphy_s *dphy = &p_pdev->dphy;
	struct resource *res;

	res = platform_get_resource(pdev, IORESOURCE_MEM, MIPI_DPHY_MEM_RES_CTRL_IDX);
	if (res != NULL) {
		dphy->iomem = devm_ioremap_resource(&pdev->dev, res);
		if (IS_ERR(dphy->iomem)) {
			dphy->iomem = NULL;
		}
		dphy->reg.base = (uint32_t)(res->start);
		dphy->reg.size = (uint32_t)(res->end - res->start + 1U);
	}

#if MIPI_DPHY_CLK_24M_OUT_J5
	res = platform_get_resource(pdev, IORESOURCE_MEM, MIPI_DPHY_MEM_RES_OUTCLK_IDX);
	if (res != NULL) {
		dphy->outclk.iomem = devm_ioremap(&pdev->dev, res->start, resource_size(res));
		if (IS_ERR(dphy->outclk.iomem)) {
			dphy->outclk.iomem = NULL;
		}
		dphy->outclk.reg.base = (uint32_t)(res->start);
		dphy->outclk.reg.size = (uint32_t)(res->end - res->start + 1U);
	}
#endif
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy device probe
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_mipi_phy_probe(struct platform_device *pdev)
{
	int32_t ret;
	struct mipi_pdev_s *p_pdev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
	p_pdev = (struct mipi_pdev_s *)osal_kmalloc(sizeof(struct mipi_pdev_s), OSAL_KMALLOC_KERNEL);
	if (p_pdev == NULL) {
		mipi_err(NULL, "[%s] devm_kmalloc failed\n", __func__);
		return -ENOMEM;
	}
	(void)memset((void *)p_pdev, 0, sizeof(struct mipi_pdev_s));
	/* prepare: base */
	platform_set_drvdata(pdev, (void *)(p_pdev));
	/* prepare: reg */
	hobot_mipi_phy_probe_res(pdev, p_pdev);

	/* do: probe */
	ret = hobot_mipi_phy_probe_do(p_pdev);
	if (ret < 0) {
		hobot_mipi_phy_remove(pdev);
		return ret;
	}
	return 0;
}

#ifdef __linux__
static const struct of_device_id hobot_mipi_phy_match[] = {
	{.compatible = "hobot,mipi-dphy"},
	{.compatible = "hobot,mipi-phy"},
	{}
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, hobot_mipi_phy_match);

static struct platform_driver hobot_mipi_phy_driver = {
	.probe  = hobot_mipi_phy_probe,
	.remove = hobot_mipi_phy_remove,
	.driver	= {
		.name = MIPI_PHY_DNAME,
		.of_match_table = hobot_mipi_phy_match,
	},
};

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy driver init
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
static int32_t __init hobot_mipi_phy_module_init(void)
{
	int32_t ret;

	ret = platform_driver_register(&hobot_mipi_phy_driver);

	return ret;
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy driver exit
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit hobot_mipi_phy_module_exit(void)
{
	platform_driver_unregister(&hobot_mipi_phy_driver);
}

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
late_initcall(hobot_mipi_phy_module_init); /* PRQA S 0605 */ /* late_initcall_sync macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
module_exit(hobot_mipi_phy_module_exit); /* PRQA S 0605 */ /* module_exit macro */
MODULE_LICENSE("GPL"); /* PRQA S ALL */ /* linux macro */
MODULE_AUTHOR("Lan Mingang <mingang.lan@horizon.ai>"); /* PRQA S ALL */ /* linux macro */
MODULE_DESCRIPTION("HOBOT MIPI DPHY Driver"); /* PRQA S ALL */ /* linux macro */
#endif

