/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#include "hb_ide_wrapper_drv_qnx.h"

int32_t ide_wrapper_probe_os(struct platform_device *pdev)
{
	int32_t ret = 0;
	struct resource *res = NULL;
	struct device *dev = &pdev->dev;
	dev_info(NULL, "ide wrapper probe begin\n");
	ide_wrapper = osal_kzalloc(sizeof(struct ide_wrapper_dev), 0);
	if (NULL == ide_wrapper) {
		dev_err(dev, "Fail to alloc struct ide_wrapper_dev\n");
		return -EFAULT;
	}

	ide_wrapper->dev = dev;
	ide_wrapper->pdev = pdev;

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	ide_wrapper->iomem = devm_ioremap_resource(dev, res);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(ide_wrapper->iomem)) {
		dev_err(dev, "Fail to ioremap ide wrapper register\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		return PTR_ERR(ide_wrapper->iomem);
	}
#ifndef CONFIG_DISP_SPARKLER_DEBUG
	ret = ide_wrapper_reset_init(ide_wrapper);
	if (ret != 0) {
		return ret;
	}
#endif
	ide_set_ioreg_addr(ide_wrapper->iomem);
	hb_ide_wrapper_path_default_set();
	osal_spin_init(&ide_wrapper->slock);
#if IS_ENABLED(CONFIG_HOBOT_IDE_STL)
	ide_fusa_enable();
#endif
	dev_info(NULL, "ide wrapper probe done\n");
	return ret;
}
