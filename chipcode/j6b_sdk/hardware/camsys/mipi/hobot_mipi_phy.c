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



#include "hobot_mipi_phy.h"
#include "hobot_mipi_phy_ops.h"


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
EXPORT_SYMBOL(hobot_mipi_phy_debug_setup); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */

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
int32_t hobot_mipi_phy_probe(struct platform_device *pdev)
{
	int32_t ret;
	struct mipi_pdev_s *p_pdev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_violation
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason 10_8_violation
	p_pdev = (struct mipi_pdev_s *)osal_kmalloc(sizeof(struct mipi_pdev_s), 0);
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


