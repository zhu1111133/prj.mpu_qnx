/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
 #include "hb_mipi_tx_dphy_drv_qnx.h"

int32_t hobot_mipi_tx_dphy_probe_os(struct platform_device *pdev)
{
	int32_t ret = 0;
	struct hobot_mipi_tx_wrap_phy_s *tx_dphy;
	struct device *dev = &pdev->dev;

	tx_dphy = &g_dphy;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_spin_init(&tx_dphy->lock);
	tx_dphy->ops = &mipi_tx_dphy_hw_ops;

	hobot_mipi_tx_dphy_reg_init(pdev, tx_dphy);
	if (NULL == tx_dphy->regs) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		MIPI_ERR("Get iomem failed.\n");
		return  -ENOMEM;
	}

	tx_dphy->debugfs = mipi_tx_dphy_create_debugfs(&tx_dphy->debug);
	if (NULL == tx_dphy->debugfs) {
		dev_err(dev, "tx_dphy create debugfs failed(%d)", ret);
		ret = -EFAULT;
		return ret;
	}
	dev_set_drvdata(dev, tx_dphy);

	return ret;
}
