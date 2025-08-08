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
 * @file hobot_mipi_host.c
 *
 * @NO{S10E03C01}
 * @ASIL{B}
 */



#include "hobot_mipi_csi.h"
#include "hobot_mipi_host.h"
#include "hobot_mipi_host_ops.h"

#ifdef CONFIG_HOBOT_DIAG_FUSA
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS] ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(hobot_mipi_host_stl_setup_do); /* PRQA S 0307 */ /* EXPORT_SYMBOL macro */
#endif

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi host(rx) device open
 *
 * @param[in] index: mipi host(rx) device index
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
static int32_t mipi_host_open(int32_t index)
{
	struct mipi_hdev_s *hdev = hobot_mipi_host_hdev((uint32_t)index);

	if (hdev == NULL) {
		return -EEXIST;
	}

	return hobot_mipi_host_open_do(hdev);
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi host(rx) device close
 *
 * @param[in] index: mipi host(rx) device index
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
static int32_t mipi_host_close(int32_t index)
{
	struct mipi_hdev_s *hdev = hobot_mipi_host_hdev((uint32_t)index);

	if (hdev == NULL) {
		return -EEXIST;
	}

	return hobot_mipi_host_close_do(hdev);
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi host(rx) device ioctl operation
 *
 * @param[in] index: mipi host(rx) device index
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
static int32_t mipi_host_ioctl(int32_t index, uint32_t cmd, unsigned long arg)
{
	struct mipi_hdev_s *hdev = hobot_mipi_host_hdev((uint32_t)index);

	if (hdev == NULL) {
		return -EEXIST;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return hobot_mipi_host_ioctl_do(hdev, cmd, arg);
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi host(rx) device callback set
 *
 * @param[in] index: mipi host(rx) device index
 * @param[in] drop_cb: frame drop callbcak
 * @param[in] int_cb: interrupt callback for error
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
static int32_t mipi_host_setcb(int32_t index, MIPI_DROP_CB drop_cb,
	MIPI_INT_CB int_cb, MIPI_RESET_CB reset_cb)
{
	struct mipi_hdev_s *hdev = hobot_mipi_host_hdev((uint32_t)index);

	if (hdev == NULL) {
		return -EEXIST;
	}

	return hobot_mipi_host_setcb_do(hdev, drop_cb, int_cb, reset_cb);
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi host(rx) device sys operation
 *
 * @param[in] index: mipi host(rx) device index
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
static int32_t mipi_host_sys(int32_t index, int32_t type, int32_t sub, const char *name, char *buf, int32_t count)
{
	struct mipi_hdev_s *hdev = hobot_mipi_host_hdev((uint32_t)index);

	if (hdev == NULL) {
		return -EEXIST;
	}

	return hobot_mipi_host_sys_do(type, sub, hdev, name, buf, count);
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi host(rx) device get osdev struct pointer operation
 *
 * @param[in] index: mipi host(rx) device index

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
static os_dev_t *mipi_host_osdev(int32_t index)
{
	struct mipi_hdev_s *hdev = hobot_mipi_host_hdev((uint32_t)index);

	if (hdev == NULL) {
		return NULL;
	}

	return &hdev->osdev;
}

/**
 * @brief mipi host driver ops
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
const struct mipi_sub_ops_s mipi_host_ops = {
	.open = mipi_host_open,
	.close = mipi_host_close,
	.ioctl = mipi_host_ioctl,
	.setcb = mipi_host_setcb,
	.sys = mipi_host_sys,
	.osdev = mipi_host_osdev,
};

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi host(rx) device probe from platform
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
int32_t hobot_mipi_host_probe(struct platform_device *pdev)
{
	struct mipi_hdev_s *hdev;
	int32_t ret;

	/* prepare: hdev */
	ret = hobot_mipi_host_probe_alloc_hdev(pdev, &hdev);
	if (ret != 0) {
		return ret;
	}
	/* prepare: base */
	platform_set_drvdata(pdev, (void *)hdev);
	/* prepare: reg */
	ret = hobot_mipi_host_probe_iomem_init(pdev, hdev);
	if(ret != 0) {
		hobot_mipi_host_probe_free(pdev, hdev);
		return ret;
	}
	/* prepare: irq */
#if MIPI_HOST_INT_DBG
	ret = hobot_mipi_host_probe_irq_init(pdev, hdev);
	if (ret != 0) {
		hobot_mipi_host_probe_free(pdev, hdev);
		return ret;
	}
#endif
	/* prepare: snrclk */
	hobot_mipi_host_probe_snrclk_init(pdev, hdev);

	/* do: probe */
	ret = hobot_mipi_host_probe_do(hdev);
	if (ret < 0) {
		hobot_mipi_host_probe_free(pdev, hdev);
		return ret;
	}

	return 0;
}
