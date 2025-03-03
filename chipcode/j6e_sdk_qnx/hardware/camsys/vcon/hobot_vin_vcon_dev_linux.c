/*
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

/**
 * @file hobot_vin_vcon_dev_linux.c
 *
 * @NO{S10E01C02}
 * @ASIL{B}
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/ioctl.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/platform_device.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/delay.h>
#include <linux/suspend.h>
#include <linux/of.h>
#include <linux/timer.h>
#include <linux/pinctrl/consumer.h>


#include "hobot_vin_vcon_ops.h"
#include "hobot_vin_vcon_dev.h"

int32_t hobot_vin_vcon_get_index(struct platform_device *pdev)
{
	int32_t index;

	index = of_alias_get_id(pdev->dev.of_node, "vcon");
	if (index >= (int32_t)VCON_DEV_MAX_NUM) {
		vcon_err(NULL, "vcon %d >= %d overflow error\n", index,
				VCON_DEV_MAX_NUM);
		return -ERANGE;
	}
	if (index < 0)
		index = 0;

	return index;
}

/**
 * @NO{S10E01C02}
 * @ASIL{B}
 * @brief read vcon read int array from of platform dts
 *
 * @param[in] pdev: vin vcon platform device
 * @param[in] name: name string of dts array
 * @param[in] pvals: the array buffer to store values
 * @param[in] num: the array max size to read
 * @param[in] dft: the default value if not read done
 * @param[in] valid: valid value to return if not 0
 *
 * @return valid mask of read operation
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t hobot_vin_vcon_of_read_array(struct vcon_device_s *vcon, const char *name,
		int32_t *pvals, uint32_t num, int32_t dft, uint32_t valid)
{
	uint32_t i, mask;
	int32_t ret;

	ret = of_property_read_variable_u32_array(vcon->osdev.pdev->dev.of_node, name, (uint32_t *)pvals, 1U, num);
	if (ret < 0) {
		i = 0U;
		mask = 0U;
	} else {
		i = (uint32_t)ret;
		mask = (valid != 0U) ? valid : (((uint32_t)0x1U << i) - 1U);
	}
	while (i < num) {
		pvals[i] = dft;
		i++;
	}

	return mask;
}

/**
 * @NO{S10E01C02}
 * @ASIL{B}
 * @brief vin vcon device free to exit
 *
 * @param[in] pdev: vin vcon platform device
 * @param[in] vcon: vin vcon operation struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_vin_vcon_probe_free(struct platform_device *pdev, struct vcon_device_s *vcon)
{
	platform_set_drvdata(pdev, NULL);
	vcon_device_exit_put(vcon);
}

/**
 * @NO{S10E01C02}
 * @ASIL{B}
 * @brief vin vcon device probe from platform
 *
 * @param[in] pdev: vin vcon platform device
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
static int32_t hobot_vin_vcon_probe(struct platform_device *pdev)
{
	struct vcon_device_s *vcon = NULL;
	int32_t ret;
	int32_t index;
	/* uint32_t node_val; */

	/* prepare: hdev */
	index = hobot_vin_vcon_get_index(pdev);
	if (index < 0) {
		return -ERANGE;
	}
	ret = hobot_vin_vcon_probe_get_vcon(index, &vcon);
	if (ret != 0) {
		return ret;
	}
	vcon->osdev.pdev = pdev;
	/* prepare: base */
	platform_set_drvdata(pdev, (void *)vcon);
	/* prepare: reg */
	ret = hobot_vin_vcon_probe_attr_init(vcon);
	if(ret < 0) {
		hobot_vin_vcon_probe_free(pdev, vcon);
		return ret;
	}
	ret = vcon_device_attr_parse(vcon);
	if(ret < 0) {
		hobot_vin_vcon_probe_free(pdev, vcon);
		return ret;
	}
	vcon_device_attr_show(vcon);

	return 0;
}

/**
 * @NO{S10E01C02}
 * @ASIL{B}
 * @brief vin vcon device remove from platform
 *
 * @param[in] pdev: vin vcon platform device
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
static int32_t hobot_vin_vcon_remove(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct vcon_device_s *vcon = (struct vcon_device_s *)platform_get_drvdata(pdev);

	hobot_vin_vcon_probe_free(pdev, vcon);

	return 0;
}


#ifdef CONFIG_PM_SLEEP
/**
 * @NO{S10E01C02I}
 * @ASIL{B}
 * @brief vin vcon device suspend
 *
 * @param[in] dev: vin vcon device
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
static int32_t hobot_vin_vcon_suspend(struct device *dev)
{
	/* struct vcon_device_s *vcon = (struct vcon_device_s*)dev_get_drvdata(dev); */

	// TODO:

	return 0;
}

/**
 * @NO{S10E01C02I}
 * @ASIL{B}
 * @brief vin vcon device resume
 *
 * @param[in] dev: vin vcon device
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
static int32_t hobot_vin_vcon_resume(struct device *dev)
{
	/* struct vcon_device_s *vcon = (struct vcon_device_s*)dev_get_drvdata(dev); */

	// TODO:

	return 0;
}

static const struct dev_pm_ops hobot_vin_vcon_dev_pm_ops = {
	SET_SYSTEM_SLEEP_PM_OPS((hobot_vin_vcon_suspend),
			(hobot_vin_vcon_resume))
};
#endif

/**
 * @var hobot_vin_vcon_match
 * vcon driver match table
 */
static const struct of_device_id hobot_vin_vcon_match[] = {
	{.compatible = "hobot,vin-vcon"},
	{}
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6.01
MODULE_DEVICE_TABLE(of, hobot_vin_vcon_match);

/**
 * @var hobot_vin_vcon_driver
 * vcon driver struct
 */
static struct platform_driver hobot_vin_vcon_driver = {
	.probe	= hobot_vin_vcon_probe,
	.remove = hobot_vin_vcon_remove,
	.driver = {
		.name = VIN_VCON_DNAME,
		.of_match_table = hobot_vin_vcon_match,
#ifdef CONFIG_PM_SLEEP
		.pm = &hobot_vin_vcon_dev_pm_ops,
#endif
	},
};

/**
 * @NO{S10E01C02I}
 * @ASIL{B}
 * @brief vcon vin vcon driver init
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t __init hobot_vin_vcon_module_init(void)
{
	int32_t ret;

	ret = platform_driver_register(&hobot_vin_vcon_driver);
	if (ret < 0)
		return ret;

	ret = vcon_driver_init_done();
	if (ret < 0) {
		platform_driver_unregister(&hobot_vin_vcon_driver);
		return ret;
	}

	return ret;
}

/**
 * @NO{S10E01C02I}
 * @ASIL{B}
 * @brief vcon vin vcon driver exit
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit hobot_vin_vcon_module_exit(void)
{
	platform_driver_unregister(&hobot_vin_vcon_driver);
	vcon_driver_exit_done();
}
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5.01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6.01
late_initcall_sync(hobot_vin_vcon_module_init);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5.01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6.01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7.01
module_exit(hobot_vin_vcon_module_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Lan Mingang <mingang.lan@horizon.ai>");
MODULE_DESCRIPTION("HOBOT VIN VCON Driver");
