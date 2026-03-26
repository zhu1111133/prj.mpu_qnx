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
#include "camsys.h"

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

#include "hb_mipi_tx_dphy_drv_qnx.h"
#include "hb_mipi_csi_device_ops.h"
#include "hb_mipi_csi_device_debug.h"
#include "hb_mipi_dsi_host.h"
#include "hb_mipi_dsi_host_ops.h"
#include "hb_ide_wrapper_drv_qnx.h"


/*idu vnode head file*/
#include "hobot_idu_vnode_ops.h"
#include "hobot_idu_vnode_dev.h"
#include "hobot_idu_vnode_debug.h"


//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hobot_mipi_csi_tx_probe_os(struct platform_device *pdev)
{
	struct mipi_csi_dev_priv_s *csi_priv;
	int32_t ret = 0;
	int32_t port;
	struct resource *res;
	struct device	     *dev = &pdev->dev;
	struct hobot_mipi_tx_dphy_state *ctrl;

	port = of_alias_get_id(dev->of_node, "mipidev");
	if (port >= MAX_MIPI_TX) {
		MIPI_ERR("Port %d >= %d overflow error\n", port,
			      MAX_MIPI_TX);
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

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_csi_dev_cmm_assert_ctrl(csi_priv->port, 1U);
	csi_priv->gp_lanebyte_clk = devm_clk_get(dev, "mipi_tx_gp_clk");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(csi_priv->gp_lanebyte_clk)) {
		ret = -ENOMEM;
		IDU_VNODE_ERR("Failed to get mipi_tx_gp_clk[%d].\n", ret);
		return ret;
	}
	(void)clk_prepare_enable(csi_priv->gp_lanebyte_clk);
#endif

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
		IDU_VNODE_ERR("csi_priv create debugfs file(%d)", ret);
		ret = -EFAULT;
		return ret;
	}
	platform_set_drvdata(pdev, csi_priv);

	return 0;

}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_mipi_csi_tx_remove_os(struct platform_device *pdev)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_priv_s *csi_priv = platform_get_drvdata(pdev);

	csi_priv = mipi_csi_get_priv_data(csi_priv->port);
	if (IS_ERR_OR_NULL(csi_priv)) {
		IDU_VNODE_ERR("Failed to get mipi csi dev priv data.\n");
		return -ENOMEM;
	}

	debugfs_remove(csi_priv->debugfs);

	ret = hobot_mipi_tx_dphy_unregister(MIPI_CSI_TX_TYPE, csi_priv->port);
	if (ret) {
		return ret;
	}
	osal_pr_info("hobot mipi csi tx remove.\n");

	return 0;
}

static int32_t hb_idu_vnode_suspend(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_idu_dev *idu = dev_get_drvdata(dev);

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_atomic_read(&idu->open_cnt) != 0U) {
		IDU_VNODE_WARN("suspend stop, device node cnt = %d\n", osal_atomic_read(&idu->open_cnt));
		return -1;
	}

	vio_info("idu%d suspend.\n", idu->port);

	return 0;
}

static int32_t hb_idu_vnode_resume(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_idu_dev *idu = dev_get_drvdata(dev);

	vio_info("idu%d resume.\n", idu->port);

	return 0;
}

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mipi_dsi_host_probe_qnx(struct platform_device *pdev)
{
	struct mipi_dsi_host_priv_s *dsi_priv;
	struct device	     *dev = &pdev->dev;
	struct hobot_mipi_tx_dphy_state *ctrl;
	int32_t ret, port;
	struct resource *res;

	port = of_alias_get_id(dev->of_node, "mipidsi");
	if (port >= MAX_MIPI_TX) {
		MIPI_ERR("Port %d >= %d overflow error\n", port,
			      MAX_MIPI_TX);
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
	platform_set_drvdata(pdev, dsi_priv);

	return ret;
}

static int32_t hb_mipi_dsi_host_remove_os(struct platform_device *pdev)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct mipi_dsi_host_priv_s *priv = platform_get_drvdata(pdev);

	if (NULL != priv) {
		ret = hobot_mipi_tx_dphy_unregister(MIPI_DSI_TYPE, (int32_t)priv->port);
		if (ret) {
			osal_pr_err("hobot mipi_dsi%d detach fail.\n", priv->port);
		}
		debugfs_remove(priv->debugfs);
	}
	osal_pr_info("hobot mipi dsi host remove.\n");

	return ret;
}
#endif

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void *ide_thread(void *arg)
{
	static char ide_of_node[MAX_DISP_NUM][32] = {"ide"};
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(ide_of_node[0], NULL, ide_wrapper_probe_os);
	if (pdev != NULL) {
		IDU_VNODE_INFO("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		IDU_VNODE_ERR("Can not probe ide wrapper device\n");
	}

	return NULL;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void *mipidphy_thread(void *arg)
{
	static char mipidphy_of_node[MAX_DISP_NUM][32] = {"mipi_tx_dphy"};
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(mipidphy_of_node[0], NULL, hobot_mipi_tx_dphy_probe_os);
	if (pdev != NULL) {
		IDU_VNODE_INFO("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		IDU_VNODE_ERR("Can not probe mipi tx dphy device\n");
	}

	return NULL;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void *idu_thread(void *arg)
{
  	uint32_t index;
	struct platform_device *pdev = NULL;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	static char idu_of_node[MAX_DISP_NUM][32] = {"idu0"};
#else
	static char idu_of_node[MAX_DISP_NUM][32] = {"idu0", "idu1"};
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct camsys_thread_entity* idu_entity = (struct camsys_thread_entity *)arg;
	if (idu_entity == NULL) {
		vio_err("idu_entity is null\n");
		return NULL;
	}

	index = idu_entity->index;
	pdev = qnx_drv_register_device(idu_of_node[index], NULL, hobot_idu_probe);
	if (pdev != NULL) {
		IDU_VNODE_INFO("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		IDU_VNODE_ERR("Can not probe idu%d device\n", index);
	}

	idu_entity->func_driver_remove = hobot_idu_remove;
	idu_entity->pdev[index]= pdev;
	idu_entity->func_driver_suspend = hb_idu_vnode_suspend;
	idu_entity->func_driver_resume = hb_idu_vnode_resume;
	return NULL;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void *mipidev_thread(void *arg)
{
	uint32_t index;
	struct platform_device *pdev = NULL;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	static char mipidev_of_node[MAX_DISP_NUM][32] = {"mipi_dev0"};
#else
	static char mipidev_of_node[MAX_DISP_NUM][32] = {"mipi_dev0", "mipi_dev1"};
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct camsys_thread_entity* mipi_dev_entity = (struct camsys_thread_entity *)arg;
	if (mipi_dev_entity == NULL) {
		vio_err("mipi_dev_entity is null\n");
		return NULL;
	}

	index = mipi_dev_entity->index;
	pdev = qnx_drv_register_device(mipidev_of_node[index], NULL, hobot_mipi_csi_tx_probe_os);
	if (pdev != NULL) {
		IDU_VNODE_INFO("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		IDU_VNODE_ERR("Can not probe mipi dev %d device\n", index);
	}

	mipi_dev_entity->func_driver_remove = hobot_mipi_csi_tx_remove_os;
	mipi_dev_entity->pdev[index]= pdev;
	return NULL;
}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void *mipidsi_thread(void *arg)
{
  	uint32_t index ;
	struct platform_device *pdev = NULL;
	static char mipidsi_of_node[MAX_DISP_NUM][32] = {"mipi_dsi_host0", "mipi_dsi_host1"};

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct camsys_thread_entity* mipi_dsi_entity = (struct camsys_thread_entity *)arg;
	if (mipi_dsi_entity == NULL) {
		vio_err("mipi_dsi_entity is null\n");
		return NULL;
	}

	index = mipi_dsi_entity->index;
	pdev = qnx_drv_register_device(mipidsi_of_node[index], NULL, hb_mipi_dsi_host_probe_qnx);
	if (pdev != NULL) {
		IDU_VNODE_INFO("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		IDU_VNODE_ERR("Can not probe mipi dsi %d device\n", index);
	}

	mipi_dsi_entity->func_driver_remove = hb_mipi_dsi_host_remove_os;
	mipi_dsi_entity->pdev[index]= pdev;
	return NULL;
}
#endif

