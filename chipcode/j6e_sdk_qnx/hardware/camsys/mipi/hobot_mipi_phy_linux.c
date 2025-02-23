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
#include "hobot_mipi_phy_os.h"
#include "hobot_mipi_phy_ops.h"
/**
 * @file hobot_mipi_phy_linux.c
 *
 * @NO{S10E03C02}
 * @ASIL{B}
 */

/* module params of reged num */
module_param(host_num, uint, 0444); /* PRQA S 0605,0636,4501 */ /* module_param macro */

/* module params: rxdphy vref */
module_param(rxdphy_vrefcd_lprx, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
module_param(rxdphy_v400_prog, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
module_param(rxdphy_deskew_cfg, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
/* TODO: cdphy adapt to fix */
module_param(mipi_csi_host_partial_good, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
module_param(rx_debug, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
module_param(rx_fixed_lane_rate, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
module_param(rx_cfg_clk_enum, uint, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */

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
int32_t hobot_mipi_phy_remove(struct platform_device *pdev)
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
	devm_kfree(&pdev->dev, (void *)p_pdev);
	platform_set_drvdata(pdev, NULL);
	return 0;
}

void hobot_mipi_phy_probe_res(struct platform_device *pdev, struct mipi_pdev_s *p_pdev)
{
	struct mipi_dphy_s *dphy = &p_pdev->dphy;
	struct resource *res;

	res = platform_get_resource(pdev, IORESOURCE_MEM, MIPI_DPHY_MEM_RES_CTRL_IDX);
	if (res != NULL) {
		dphy->iomem = devm_ioremap(&pdev->dev, res->start, resource_size(res));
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

