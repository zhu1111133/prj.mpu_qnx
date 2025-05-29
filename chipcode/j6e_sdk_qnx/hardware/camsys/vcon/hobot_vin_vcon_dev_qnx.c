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
 * @file hobot_vin_vcon_dev_qnx.c
 *
 * @NO{S10E01C02}
 * @ASIL{B}
 */

#include "hobot_vin_vcon_ops.h"
#include "hobot_vin_vcon_dev.h"
#include "hobot_vin_vcon_dev_os.h"
#include "of_fdt.h"
#include "pinctrl-client.h"

/**
 * @NO{S10E01C02}
 * @ASIL{B}
 * @brief read vcon aliase idx in platform dts
 *
 * @param[in] pdev: vin vcon platform device
 *
 * @return >0:index of vcon, -ERANGE:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
static int32_t hobot_vin_vcon_get_index(struct platform_device *pdev)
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
 * @brief vin vcon set pinctrl
 *
 * @param[in] pdev: vin vcon platform device
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vcon_set_pinctrl(struct platform_device *pdev)
{

	int ret;
	ret = devm_pinctrl_set(pdev->dev.of_node->index, "default");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (ret) {
		vcon_err(NULL, "vcon pinctrl set failed\n");
	}
	return ret;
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
	struct property *prop = NULL;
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
	if (ret < 0) {
		hobot_vin_vcon_probe_free(pdev, vcon);
		return ret;
	}
	ret = vcon_device_attr_parse(vcon);
	if (ret < 0) {
		hobot_vin_vcon_probe_free(pdev, vcon);
		return ret;
	}
	vcon_device_attr_show(vcon);

	/* if need, vcon set pinctrl */
	prop = of_find_property(pdev->dev.of_node, "pinctrl-names", NULL);
	if (prop != NULL)
		ret = vcon_set_pinctrl(pdev);

	return ret;
}

/**
 * @NO{S10E01C02I}
 * @ASIL{B}
 * @brief vcon vin vcon driver init
 *
 * @return 0:Success, -ENODEV:Failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int hobot_vin_vcon_module_init(void)
{
	int32_t ret;
	struct platform_device *pdev;
	pdev = qnx_drv_register_device(NULL, "hobot,vin-vcon", hobot_vin_vcon_probe);
	if (pdev == NULL) {
		vcon_err(NULL, "%s failed\n", __func__);
		return -ENODEV;
	}
	ret = vcon_driver_init_done();
	return ret;
}
