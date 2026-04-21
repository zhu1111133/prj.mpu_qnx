/**
 * @file: hobot_dev_gdc_linux.c
 * @brief       gdc linux driver
 * @details     provide device driver interface
 * @author      kaikai.sun@horizon.ai
 * @date        2023-3-31
 * @version     v0.0.1
 * @copyright   Copyright (C) 2023 Horizon Robotics Inc.
 * @NO{S09E03C01}
 * @ASIL{B}
 */

#include <linux/module.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/poll.h>

#include "hobot_dev_gdc_os.h"
#include "hobot_dev_gdc.h"
#include "vio_debug_api.h"
#include "gdc_hw_api.h"
#include "hobot_gdc_ops.h"

/**
 * @def MODULE_NAME
 * module name
 * @NO{S09E03C01}
 */
#define MODULE_NAME "HOBOT GDC"

/**
 * @NO{S09E03C01}
 * @ASIL{B}
 * @brief Debug interface that show gdc hw loading;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[out] buf: store output nformation string;
 * @retval "> 0": success
 * @retval "<= 0": failure
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
VPF_LOADING_SHOW_MACRO(gdc, struct hobot_gdc_dev, loading);

/**
 * @NO{S09E03C01}
 * @ASIL{B}
 * @brief Debug interface that set sampling time of gdc hw loading;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[in] buf: store input information string;
 * @param[in] len: information string length;
 * @retval "> 0": success
 * @retval "<= 0": failure
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
VPF_LOADING_STORE_MACRO(gdc, struct hobot_gdc_dev, loading);

static DEVICE_ATTR(loading, 0660, gdc_loading_show, gdc_loading_store);/*PRQA S 4501,0636*/

/**
 * @NO{S09E03C01}
 * @ASIL{B}
 * @brief Print all registers value of gdc;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @retval "=0";
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t gdc_reg_dump(struct device *dev, struct device_attribute *attr, char* buf)
{
	struct hobot_gdc_dev *gdc;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	gdc = (struct hobot_gdc_dev *)dev_get_drvdata(dev);
	gdc_set_clk_enable(gdc, 1);
	gdc_hw_dump(gdc->base_reg);
	gdc_set_clk_enable(gdc, 0);

	return 0;
}
static DEVICE_ATTR(regdump, 0444, gdc_reg_dump, NULL);/*PRQA S 4501,0636*/

/**
 * Purpose: debug sys attributes
 * Value: NA
 * Range: hobot_dev_gdc.c
 * Attention: NA
 */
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

static struct attribute_group gdc_attr_group = {
	.attrs	= debug_attributes,
};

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
	gdc_handle_interrupt(gdc, status);

	return IRQ_HANDLED;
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
static s32 hobot_gdc_probe(struct platform_device *pdev)
{
	s32 ret;
	struct hobot_gdc_dev *gdc;
	struct resource *mem_res;
	struct device_node *dnode;
	struct device *dev;

	dev = &pdev->dev;
	dnode = dev->of_node;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	gdc = (struct hobot_gdc_dev *)devm_kzalloc(dev, sizeof(struct hobot_gdc_dev), GFP_ATOMIC);
	if (gdc == NULL) {
		dev_err(dev, "%s is NULL", __func__);
		ret = -ENOMEM;
		return ret;
	}
	gdc->osdev.pdev = pdev;

	mem_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (mem_res == NULL) {
		dev_err(dev, "Failed to get io memory region(%pK)", mem_res);
		ret = -EBUSY;
		return ret;
	}

	gdc->base_reg = devm_ioremap(&pdev->dev, mem_res->start, resource_size(mem_res));
	if (gdc->base_reg == NULL) {
		dev_err(dev, "Failed to remap io region(%pK)", gdc->base_reg);
		ret = -ENOMEM;
		return ret;
	}

	/* Get IRQ SPI number */
	gdc->irq = platform_get_irq(pdev, 0);
	if (gdc->irq < 0) {
		dev_err(dev, "Failed to get gdc_irq(%d)", gdc->irq);
		ret = -EBUSY;
		return ret;
	}

	ret = devm_request_irq(dev, (u32)gdc->irq, gdc_isr, IRQF_TRIGGER_HIGH, "gdc", (void *)gdc);
	if (ret != 0) {
		dev_err(dev, "request_irq(IRQ_GDC %d) is fail(%d)", gdc->irq, ret);
		return ret;
	}
	osal_disable_irq((u32)gdc->irq);

	ret = of_property_read_u32(dnode, "id", &gdc->hw_id);
	if (ret != 0) {
		dev_err(dev, "id read is fail(%d)", ret);
	}

	ret = hobot_gdc_device_node_init(gdc);
	if (ret < 0) {
		device_remove_file(&pdev->dev, &dev_attr_loading);
		device_remove_file(dev, &dev_attr_regdump);
		return ret;
	}

	ret = sysfs_create_group(&gdc->vps_device[0].osdev.dev.kobj, &gdc_attr_group);
	if (ret < 0) {
		vio_err("%s: create debugfs failed (%d)\n", __func__, ret);
		return ret;
	}

	platform_set_drvdata(pdev, (void *)gdc);
	osal_mutex_init(&gdc->mlock);
	gdc_set_drvdata(gdc);

	dev_info(dev, "[FRT:D] %s(%d)\n", __func__, ret);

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

	sysfs_remove_group(&gdc->vps_device[0].osdev.dev.kobj, &gdc_attr_group);
	vio_unregister_device_node(&gdc->vps_device[0]);
	vio_unregister_device_node(&gdc->vps_device[1]);

	devm_free_irq(dev, (u32)gdc->irq, (void *)gdc);
	devm_kfree(dev, (void *)gdc);

	dev_info(dev, "%s\n", __func__);

	return ret;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief gdc's sleep processing function
* @param[in] *dev: device abstraction
* @retval 0: success
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
static s32 hobot_gdc_suspend(struct device *dev)
{
	s32 ret = 0;
	struct hobot_gdc_dev *gdc;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	gdc = (struct hobot_gdc_dev *)dev_get_drvdata(dev);
	if (osal_atomic_read(&gdc->open_cnt) > 0) {
		dev_err(dev, "%s open cnt %d\n", __func__, osal_atomic_read(&gdc->open_cnt));
		ret = -EBUSY;
	}

	dev_info(dev, "%s\n", __func__);

	return ret;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief Wake-up function of GDC
* @param[in] *dev: device abstraction
* @retval 0: success
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
static s32 hobot_gdc_resume(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief gdc's runtime sleep processing function
* @param[in] *dev: device abstraction
* @retval 0: success
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
static s32 hobot_gdc_runtime_suspend(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief Wake-up runtime function of GDC
* @param[in] *dev: device abstraction
* @retval 0: success
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
static s32 hobot_gdc_runtime_resume(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

static const struct dev_pm_ops hobot_gdc_pm_ops = {
	.suspend = hobot_gdc_suspend,
	.resume = hobot_gdc_resume,
	.runtime_suspend = hobot_gdc_runtime_suspend,
	.runtime_resume = hobot_gdc_runtime_resume,
};

static const struct of_device_id hobot_gdc_match[] = {
	{
	 .compatible = "hobot,gdc",
	},
	{},
};

MODULE_DEVICE_TABLE(of, hobot_gdc_match);

static struct platform_driver hobot_gdc_driver = {
	.probe = hobot_gdc_probe,
	.remove = hobot_gdc_remove,
	.driver = {
			.name = MODULE_NAME,
			.owner = THIS_MODULE,
			.pm = &hobot_gdc_pm_ops,
			.of_match_table = hobot_gdc_match,
		   }
};

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief GDC platform driver register interface
* @param[in] None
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
static s32 __init hobot_gdc_init(void)
{
	s32 ret = platform_driver_register(&hobot_gdc_driver);
	if (ret != 0)
		vio_err("platform_driver_register failed: %d\n", ret);

	return ret;
}

late_initcall(hobot_gdc_init);/*PRQA S 0605*/

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief GDC platform driver unregister interface
* @param[in] None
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
static void __exit hobot_gdc_exit(void)
{
	platform_driver_unregister(&hobot_gdc_driver);
}

module_exit(hobot_gdc_exit);/*PRQA S 0605*/

MODULE_AUTHOR("Sun Kaikai<kaikai.sun@horizon.com>");
MODULE_DESCRIPTION("Hobot GDC driver");
MODULE_LICENSE("GPL v2");

