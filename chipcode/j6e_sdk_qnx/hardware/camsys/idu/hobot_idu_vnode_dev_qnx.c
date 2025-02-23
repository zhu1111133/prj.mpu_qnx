/**
 * @file: hobot_dev_gdc_qnx.c
 * @brief       gdc qnx driver
 * @details     provide device driver interface
 * @author      haipeng.yu @horizon.ai
 * @date        2024-6-7
 * @version     v0.0.1
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S09E03C01}
 * @ASIL{B}
 */
#include <sys/procmgr.h>
#include <hw/sysinfo.h>
#include <drvr/hwinfo.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#include <devctl.h>
#include <sys/poll.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

/*common helper function*/
#include "osal.h"

/*vio common head file*/
#include <vio_config.h>
#include <hobot_vpf_manager.h>
#include "vio_framemgr.h"
#include "vio_node_api.h"

/*idu  common head file*/
#include <idu_cfg.h>
#include <hb_idu_common.h>
#include <hb_idu_hw.h>

#include "hb_mipi_tx_dphy_drv.h"
#include "hb_mipi_csi_device_ops.h"
#include "hb_mipi_csi_device_debug.h"
#include "hb_mipi_dsi_host.h"
#include "hb_mipi_dsi_host_ops.h"
#include "hb_ide_wrapper_drv.h"


/*idu vnode head file*/
#include "hobot_idu_vnode_ops.h"
#include "hobot_idu_vnode_dev.h"
#include "hobot_idu_vnode_debug.h"

static char idu_of_node[MAX_DISP_NUM][32] = {"idu0", "idu1"};
static char mipidev_of_node[MAX_DISP_NUM][32] = {"mipi_dev0", "mipi_dev1"};
static char mipidsi_of_node[MAX_DISP_NUM][32] = {"mipi_dsi_host0", "mipi_dsi_host1"};
static char mipidphy_of_node[MAX_DISP_NUM][32] = {"mipi_tx_dphy"};
static char ide_of_node[MAX_DISP_NUM][32] = {"ide"};

int32_t hobot_mipi_csi_tx_probe_os(struct platform_device *pdev)
{
	struct mipi_csi_dev_priv_s *csi_priv;
	int32_t ret = 0;
	int32_t port;
	uint64_t clk_rate;
	struct resource *res;
	struct device	     *dev = &pdev->dev;
	struct hobot_mipi_tx_dphy_state *ctrl;

	port = of_alias_get_id(dev->of_node, "mipidev");
	if (port >= MIPI_DEV_MAX_NUM) {
		MIPI_ERR("Port %d >= %d overflow error\n", port,
			      MIPI_DEV_MAX_NUM);
		return -ERANGE;
	}

	csi_priv = mipi_csi_get_priv_data(port);
	if (IS_ERR_OR_NULL(csi_priv)) {
		MIPI_ERR("Failed to get mipi csi dev priv data.\n");
		return -ENOMEM;
	}

	csi_priv->port = port;
	csi_priv->status = 0;
	csi_priv->cur_dev = NULL;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	csi_priv->status = BIT(MIPI_CSI_DEV_DEINIT);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_spin_init(&csi_priv->hw_lock);

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	csi_priv->regs = devm_ioremap_resource(dev, res);
	if (IS_ERR_OR_NULL(csi_priv->regs)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = PTR_ERR(csi_priv->regs);
		csi_priv->regs = NULL;

		return -EINVAL;
	}

	// csi_priv->cfgclk = devm_clk_get_optional(dev, "mipi_dphy_cfg");
	// //coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	// if (IS_ERR_OR_NULL(csi_priv->cfgclk)) {
	// 	ret = -ENOMEM;
	// 	MIPI_ERR("Failed to get cfgclk[%d].\n", ret);
	// 	return ret;
	// }

	// ret = mipi_csi_clock_configure(csi_priv, csi_priv->cfgclk, MIPI_CSI_TX_CFGCLK_MHZ);
	// if (0 != ret) {
	// 	MIPI_ERR(csi_tx->dev, "cfgclk:%s configure failed[%d].\n",
	// 			 "mipi_dphy_cfg", ret);
	// 	return ret;
	// }
	// clk_rate = clk_get_rate(csi_priv->cfgclk);

	// csi_priv->apbclk = devm_clk_get_optional(dev, "mipi_dev_apb");
	// //coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	// if (IS_ERR_OR_NULL(csi_priv->apbclk)) {
	// 	ret = -ENOMEM;
	// 	MIPI_ERR("Failed to get apbclk[%d].\n", ret);
	// 	return ret;
	// }

	// csi_priv->refclk = devm_clk_get_optional(dev, "mipi_dphy_ref");
	// //coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	// if (IS_ERR_OR_NULL(csi_priv->refclk)) {
	// 	ret = -ENOMEM;
	// 	MIPI_ERR("Failed to get refclk[%d].\n", ret);
	// 	return ret;
	// }

	csi_priv->ops = mipi_csi_dev_ops;
	ctrl = &csi_priv->state;
	ctrl->ctrl_base = csi_priv->regs;
	ctrl->ctrl_dev = dev;
	ctrl->ctrl_port = csi_priv->port;
	ctrl->ctrl_type = MIPI_CSI_TX_TYPE;
	ctrl->set_cb = mipi_csi_dev_dphy_testdata;
	ctrl->get_cb = mipi_csi_dev_dphy_testdata_read;
	ret = hobot_mipi_tx_dphy_register(MIPI_CSI_TX_TYPE, ctrl);
	if (0 != ret) {
		MIPI_ERR("csi_dev%d register to dphy failed[%d].\n", port, ret);
	}

	csi_priv->debugfs = mipi_csi_dev_create_debugfs(&csi_priv->debug, (uint8_t)csi_priv->port);
	if (NULL == csi_priv->debugfs) {
		DRM_DEV_ERROR(dev, "csi_priv create debugfs file(%d)", ret);
		ret = -EFAULT;
		return ret;
	}

	return 0;

}

int32_t hb_mipi_dsi_host_probe_qnx(struct platform_device *pdev)
{
	struct mipi_dsi_host_priv_s *dsi_priv;
	struct device	     *dev = &pdev->dev;
	struct hobot_mipi_tx_dphy_state *ctrl;
	int32_t ret, port;
	struct resource *res;

	port = of_alias_get_id(dev->of_node, "mipidsi");
	if (port >= MIPI_DEV_MAX_NUM) {
		MIPI_ERR("Port %d >= %d overflow error\n", port,
			      MIPI_DEV_MAX_NUM);
		return -ERANGE;
	}

	dsi_priv = mipi_dsi_host_get_priv_data((int32_t)port);
	if (IS_ERR_OR_NULL(dsi_priv)) {
		MIPI_ERR("mipi_dsi%d priv data get failed.\n", port);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return PTR_ERR(dsi_priv);
	}

	dsi_priv->port = port;
	dsi_priv->status = 0;
	dsi_priv->cur_dev = NULL;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dsi_priv->status = BIT(MIPI_DSI_HOST_DEINIT);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_spin_init(&dsi_priv->hw_lock);

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	dsi_priv->regs = devm_ioremap_resource(dev, res);
	if (IS_ERR_OR_NULL(dsi_priv->regs)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = PTR_ERR(dsi_priv->regs);
		dsi_priv->regs = NULL;
	}

	dsi_priv->debugfs = mipi_dsi_host_create_debugfs(&dsi_priv->debug, (uint8_t)port);
	if (NULL == dsi_priv->debugfs) {
		MIPI_ERR("dsi create debugfs file(%d)", ret);
		ret = -EFAULT;
		return ret;
	}

	dsi_priv->ops = hobot_mipi_dsi_host_hw_ops;
	ctrl = &dsi_priv->state;
	ctrl->ctrl_base = dsi_priv->regs;
	ctrl->ctrl_port = dsi_priv->port;
	ctrl->ctrl_dev = dev;
	ctrl->ctrl_type = MIPI_DSI_TYPE;
	ctrl->set_cb = mipi_dsi_host_dphy_testdata;
	ctrl->get_cb = mipi_dsi_host_dphy_testdata_read;
	ret = hobot_mipi_tx_dphy_register(MIPI_DSI_TYPE, ctrl);
	if (0 != ret) {
		MIPI_ERR("mipi_dsi%d register to dphy failed[%d].\n", dsi_priv->port, ret);
	}

	return ret;
}

void *ide_thread(void *arg)
{
	int ret = 0;
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(ide_of_node[0], NULL, ide_wrapper_probe_os);
	if (pdev) {
		IDU_VNODE_INFO("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		IDU_VNODE_ERR("Can not probe ide wrapper device\n");
	}

	return NULL;
}

void *mipidphy_thread(void *arg)
{
	int ret = 0;
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(mipidphy_of_node[0], NULL, hobot_mipi_tx_dphy_probe_os);
	if (pdev) {
		IDU_VNODE_INFO("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		IDU_VNODE_ERR("Can not probe mipi tx dphy device\n");
	}

	return NULL;
}

void *idu_thread(void *arg)
{
	int ret = 0;
  	uint32_t index = *(uint32_t *)arg;
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(idu_of_node[index], NULL, hobot_idu_probe);
	if (pdev) {
		IDU_VNODE_INFO("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		IDU_VNODE_ERR("Can not probe idu%d device\n", index);
	}

	return NULL;
}

void *mipidev_thread(void *arg)
{
	int ret = 0;
  	uint32_t index = *(uint32_t *)arg;
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(mipidev_of_node[index], NULL, hobot_mipi_csi_tx_probe_os);
	if (pdev) {
		IDU_VNODE_INFO("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		IDU_VNODE_ERR("Can not probe mipi dev %d device\n", index);
	}

	return NULL;
}

void *mipidsi_thread(void *arg)
{
	int ret = 0;
  	uint32_t index = *(uint32_t *)arg;
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(mipidsi_of_node[index], NULL, hb_mipi_dsi_host_probe_qnx);
	if (pdev) {
		IDU_VNODE_INFO("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		IDU_VNODE_ERR("Can not probe mipi dsi %d device\n", index);
	}

	return NULL;
}


