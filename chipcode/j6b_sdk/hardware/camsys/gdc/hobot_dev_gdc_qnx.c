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

#include "hobot_dev_gdc_os.h"
#include "hobot_dev_gdc.h"
#include "vio_debug_api.h"
#include "gdc_hw_api.h"
#include "hobot_gdc_ops.h"
#include "camsys.h"


//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
VPF_LOADING_SHOW_MACRO(gdc, struct hobot_gdc_dev, loading);

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
VPF_LOADING_STORE_MACRO(gdc, struct hobot_gdc_dev, loading);

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(loading, 0660, gdc_loading_show, gdc_loading_store);/*PRQA S 4501,0636*/

static ssize_t gdc_reg_dump(struct device *dev, struct device_attribute *attr, char* buf)
{
	struct hobot_gdc_dev *gdc;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	gdc = (struct hobot_gdc_dev *)dev_get_drvdata(dev);
	vio_clk_enable("cam_gdc");
	gdc_hw_dump(gdc->base_reg);
	vio_clk_disable("cam_gdc");

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static DEVICE_ATTR(regdump, 0444, gdc_reg_dump, NULL);/*PRQA S 4501,0636*/

/**
 * Purpose: debug sys attributes
 * Value: NA
 * Range: hobot_dev_gdc.c
 * Attention: NA
 */

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct attribute *debug_attributes[] = {
	&dev_attr_regdump.attr,
	&dev_attr_loading.attr,
	NULL,
};

/**
 * Purpose: debug sys group attributes
 * Value: NA
 * Range: hobot_dev_gdc.c
 * Attention: NA
 */

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief GDC isr handle interface
* @param[in] irq: irq number
* @param[in] *data: file to handle
* @retval "= 1": hanled interrupt
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief GDC isr handle interface
* @param[in] irq: irq number
* @param[in] *data: file to handle
* @retval "= 1": hanled interrupt
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
static irqreturn_t gdc_isr(s32 irq, void *data)
{
	u32 status;
	struct hobot_gdc_dev *gdc;

 	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	gdc = (struct hobot_gdc_dev *)data;
	status = gdc_get_irq_status(gdc->base_reg);
	if (status == 0u)
		vio_send_irq_missmatch_error(GDC_MODULE, gdc->hw_id);
	gdc_handle_interrupt(gdc, status);

	return IRQ_HANDLED;
}

/**
 * @NO{S09E03C01}
 * @ASIL{B}
 * @brief GDC suspend function of PM;
 * @param[in] *dev: point to struct device instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 gdc_suspend(struct device *dev)
{
	s32 ret = 0;
	struct hobot_gdc_dev *gdc;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	gdc = (struct hobot_gdc_dev *)dev_get_drvdata(dev);
	if (osal_atomic_read(&gdc->open_cnt) > 0) {
		dev_err(dev, "%s: open cnt %d > 0, failed to suspend\n", __func__, osal_atomic_read(&gdc->open_cnt));
		ret = -EBUSY;
	}
	dev_info(dev, "%s\n", __func__);

	return ret;
}

/**
 * @NO{S09E03C01}
 * @ASIL{B}
 * @brief GDC resume function of PM;
 * @param[in] *dev: point to struct device instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 gdc_resume(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief GDC platform driver probe interface
* @param[in] *pdev: platform device struct
* @retval "= 0": success
* @retval "< 0": failure
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 hobot_gdc_probe(struct platform_device *pdev)
{
	s32 ret;
	struct hobot_gdc_dev *gdc;
	struct resource *mem_res;
	struct device_node *dnode;
	struct device *dev;
	static struct attribute_group gdc_attr_group = {
		.attrs	= debug_attributes,
	};

	dev = &pdev->dev;
	dnode = dev->of_node;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	gdc = (struct hobot_gdc_dev *)osal_kzalloc(sizeof(struct hobot_gdc_dev), OSAL_KMALLOC_ATOMIC);
	if (gdc == NULL) {
		vio_err("%s is NULL", __func__);
		ret = -ENOMEM;
		return ret;
	}
	gdc->osdev.pdev = pdev;

	mem_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (mem_res == NULL) {
		vio_err("Failed to get io memory region(%pK)", mem_res);
		ret = -EBUSY;
		osal_kfree(gdc);
		return ret;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	gdc->base_reg = (void __iomem *)mmap_device_io(resource_size(mem_res), mem_res->start);
	if (gdc->base_reg == NULL) {
		vio_err("Failed to remap io region(%pK)", gdc->base_reg);
		osal_kfree(gdc);
		ret = -ENOMEM;
		return ret;
	}

	ret = of_property_read_u32(dnode, "id", &gdc->hw_id);
	if (ret != 0) {
		vio_err("id read is fail(%d)", ret);
	}

	ret = hobot_gdc_device_node_init(gdc);
	if (ret < 0) {
		return ret;
	}

	vio_reset_control(GDC_MODULE, gdc->hw_id, "gdc_rst");
	/* Get IRQ SPI number */
	gdc->irq = platform_get_irq(pdev, 0);
	if (gdc->irq < 0) {
		vio_err("Failed to get gdc_irq(%d)", gdc->irq);
		ret = -EBUSY;
		return ret;
	}

	ret = devm_request_irq(dev, (u32)gdc->irq, gdc_isr, IRQF_TRIGGER_HIGH, "gdc", (void *)gdc);
	if (ret != 0) {
		vio_err("request_irq(IRQ_GDC %d) is fail(%d)", gdc->irq, ret);
		return ret;
	}
	osal_disable_irq((u32)gdc->irq);

	ret = sysfs_create_group(&dev->kobj, &gdc_attr_group);
	if (ret < 0) {
		vio_err("%s: create debugfs failed (%d)\n", __func__, ret);
		return ret;
	}

	platform_set_drvdata(pdev, (void *)gdc);
	osal_mutex_init(&gdc->mlock);
	gdc_set_drvdata(gdc);

	vio_info("[FRT:D] %s(%d)\n", __func__, ret);

	return 0;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief GDC platform driver remove interface
* @param[in] *pdev: platform device struct
* @retval "= 0": success
* @retval "< 0": failure
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
static s32 hobot_gdc_remove(struct platform_device *pdev)
{
	s32 ret = 0;
	struct hobot_gdc_dev *gdc;
	struct device *dev;

	if (pdev == NULL) {
		vio_err("%s: pdev = NULL\n", __func__);
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	gdc = (struct hobot_gdc_dev *)platform_get_drvdata(pdev);
	dev = &pdev->dev;

	// sysfs_remove_group(&gdc->vps_device[0].osdev.dev.kobj, &gdc_attr_group);
	vio_unregister_device_node(&gdc->vps_device[0]);
	vio_unregister_device_node(&gdc->vps_device[1]);

	devm_free_irq(dev, (u32)gdc->irq, (void *)gdc);
	osal_kfree((void *)gdc);

	vio_info("%s\n", __func__);

	return ret;
}

/**
 * @NO{S09E03C01}
 * @brief GDC platform driver install thread
 *
 * @param[in] arg: instance id
 * @param[out] None
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void *gdc_thread(void *arg)
{
	u32 index;
	struct platform_device *pdev = NULL;
	static char gdc_of_node[GDC_MAX_NUM][32] = {"gdc0"};

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	struct camsys_thread_entity* gdc_entity = (struct camsys_thread_entity *)arg;
	if (gdc_entity == NULL) {
		vio_err("gdc_entity is null\n");
		return NULL;
	}

	index = gdc_entity->index;
	if (index > (uint32_t)GDC_MAX_NUM) {
		vio_err("gdc init index %d not support\n", index);
		return NULL;
	}

	pdev = qnx_drv_register_device_sysfs(gdc_of_node[index], NULL, hobot_gdc_probe, "/sys/class/vps/gdc0_src/");
	if (pdev != NULL) {
		vio_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		vio_err("Can not find gdc%d device\n", index);
	}
	osal_module_param_init(hobot_gdc);

	gdc_entity->func_driver_remove = hobot_gdc_remove;
	gdc_entity->pdev[index] = pdev;
	gdc_entity->func_driver_suspend = gdc_suspend;
	gdc_entity->func_driver_resume = gdc_resume;

	return NULL;
}
