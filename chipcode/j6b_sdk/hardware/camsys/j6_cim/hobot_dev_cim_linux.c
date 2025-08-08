/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright TIMEOUT_CNT19 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "cim_hw_api.h"
#include "hobot_cim_ops.h"
/* #include "hobot_cim_stl.h" */
/* #include "hobot_dev_vin_node.h" */
#include "hobot_dev_cim.h"
#include "osal.h"

extern uint32_t g_cim_tp_blank;
extern struct sensor_cim_ops_s g_cim_sensor_cops;
extern struct isp_interface_ops g_cim_isp_cops;

extern struct cim_interface_ops cim_cops;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
DECLARE_VIO_CALLBACK_OPS(cim_interface, 0, &cim_cops);

/**
 * @def MODULE_NAME
 * dirver name
 * @NO{S10E04C01}/
 */
#define MODULE_NAME "j6 CIM"

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: cimdriver detection registration function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *pdev: platform_device
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 j6_cim_probe(struct platform_device *pdev)
{
	s32 ret;
	struct j6_cim_dev *cim;
	struct resource *mem_res;
	struct device *dev;
#ifdef CONFIG_OF
	struct device_node *dnode;
	struct cim_capacity *cim_cap;
#endif

	dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim = (struct j6_cim_dev *)devm_kzalloc(&pdev->dev, sizeof(struct j6_cim_dev), GFP_KERNEL);
	if (cim == NULL) {
		dev_err(dev, "cim is NULL");
		return -ENOMEM;
	}
	cim->osdev.pdev = pdev;
	mem_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (mem_res == NULL) {
		dev_err(dev, "Failed to get io memory region(%pK)", mem_res);
		return -EBUSY;
	}

	cim->regs_start = mem_res->start;
	cim->regs_end = mem_res->end;
	cim->base_reg = devm_ioremap(&pdev->dev,
			mem_res->start,
			resource_size(mem_res));
	if (cim->base_reg == NULL) {
		dev_err(dev, "Failed to remap io region(%pK)", cim->base_reg);
		return -ENOMEM;
	}

#ifdef CIM_DEBUG
	cim->base_reg = devm_kzalloc(&pdev->dev, 0x20000, GFP_KERNEL);
	dev_err(dev, "fake reg addr %pK\n", cim->base_reg);
#endif

	/* Get IRQ SPI number */
	cim->irq = platform_get_irq(pdev, 0);
	if (cim->irq < 0) {
		dev_err(dev, "Failed to get cim_irq(%d)", cim->irq);
		return -EBUSY;
	}
	ret = devm_request_irq(&pdev->dev, (u32)cim->irq, cim_isr, IRQF_TRIGGER_HIGH, "cim", cim);
	if (ret < 0) {
		dev_err(dev, "request_irq(IRQ_CIM %d) is fail(%d)", cim->irq, ret);
		return ret;
	}
	osal_disable_irq((u32)cim->irq);

#ifdef CONFIG_OF
	dnode = dev->of_node;
	ret = of_property_read_u32(dnode, "id", &cim->hw_id);
	if (ret < 0)
		dev_err(dev, "id read is fail(%d)", ret);

	cim_cap = &cim->cim_cap;
	if (of_property_read_u32_array(dnode, "max-width", cim_cap->max_width, CIM_IPI_MAX_NUM) == 0) {
		dev_info(dev, "[FRT:D] %s max_width defined\n", __func__);
	} else {
		dev_info(dev, "max_width not define, use default 4096\n");
		for (u8 ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++)
			cim_cap->max_width[ipi_index] = WIDTH_MAX;
	}
	of_property_read_u32_array(dnode, "rdma-support", cim_cap->rdma_support, CIM_IPI_MAX_NUM);
	of_property_read_u32_array(dnode, "rgbir-support", cim_cap->rgbir_support, CIM_IPI_MAX_NUM);
	of_property_read_u32_array(dnode, "dpc-support", cim_cap->dpc_support, CIM_IPI_MAX_NUM);
	of_property_read_u32_array(dnode, "cpd-support", cim_cap->cpd_support, CIM_IPI_MAX_NUM);
	of_property_read_u32_array(dnode, "dec-support", cim_cap->dec_support, CIM_IPI_MAX_NUM);
#endif
	/* ret = diagnose_report_startup_status((u16)ModuleDiag_cim + (u16)cim->hw_id, (u8)MODULE_STARTUP_BEGIN); */
	/* if (ret != 0) */
		/* dev_warn(dev, "diagnose_report_startup_status fail! ret=%d\n", ret); */

	ret = vin_device_node_init(cim->hw_id, (void *)cim);
	if (ret < 0) {
		vio_err("vin_device_node_init fail\n");
	}

	ret = vin_node_device_node_init((u8)cim->hw_id);
	if (ret < 0) {
		vio_err("vin_node_device_node_init fail\n");
		return ret;
	}
	ret = device_create_file(dev, &dev_attr_regdump);
	if (ret < 0) {
		dev_err(dev, "create regdump failed (%d)\n", ret);
		return ret;
	}

#ifdef CIM_DEBUG
	ret = device_create_file(dev, &dev_attr_simu_irq);
	if (ret < 0) {
		dev_err(dev, "create simu_irq failed (%d)\n", ret);
		return ret;
	}
#endif

	ret = device_create_file(dev, &dev_attr_cim_stat);
	if (ret < 0) {
		dev_err(dev, "create cim_stat failed (%d)\n", ret);
		return ret;
	}

	ret = device_create_file(dev, &dev_attr_cim_sync);
	if (ret < 0) {
		dev_err(dev, "create cim_sync failed (%d)\n", ret);
		return ret;
	}

	ret = device_create_file(dev, &dev_attr_tp_blank);
	if (ret < 0) {
		dev_err(dev, "create tp_blank failed (%d)\n", ret);
		return ret;
	}

	ret = device_create_file(dev, &dev_attr_isp_param);
	if (ret < 0) {
		dev_err(dev, "create isp_param failed (%d)\n", ret);
		return ret;
	}

	ret = device_create_file(dev, &dev_attr_simu_size_err);
	if (ret < 0) {
		dev_err(dev, "create simu sizeerr failed (%d)\n", ret);
		return ret;
	}

	vio_register_callback_ops(&cb_cim_interface, VIN_MODULE, COPS_0);
	vio_register_callback_ops(&cb_cim_interface, VIN_MODULE, COPS_1);
	vio_register_callback_ops(&cb_cim_interface, VIN_MODULE, COPS_8);
	vio_register_callback_ops(&cb_cim_interface, VIN_MODULE, COPS_9);
	vio_register_callback_ops(&cb_cim_interface, VIN_MODULE, COPS_10);
#ifdef CIM_ISP_COPS
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim->isp_cops = vio_get_callback_ops(&g_cim_isp_cops, ISP_MODULE, COPS_0);
#endif
#ifdef CIM_SENSOR_COPS
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim->sensor_cops = vio_get_callback_ops(&g_cim_sensor_cops, VIN_MODULE, COPS_5);
#endif

	platform_set_drvdata(pdev, (void *)cim);
	osal_spin_init(&cim->slock);
	osal_mutex_init(&cim->mlock);/*PRQA S 3334*/
	osal_sema_init(&cim->sem, 0);
	osal_atomic_set(&cim->rsccount, 0);
	osal_atomic_set(&cim->open_cnt, 0);

#ifdef CONFIG_HOBOT_VIO_STL
	ret = of_property_read_u32(dnode, "stl_enable",
			&cim->stl.stl_enable);
	if (ret != 0)
		dev_err(dev, "Failed to get stl_enable.\n");

	cim_fusa_setup_ops(cim);
	if(cim->stl.stl_ops->stl_init != NULL)
		cim->stl.stl_ops->stl_init((void *)cim);
#endif

	// cim_set_irq_thread_priority(cim);
	dev_info(dev, "[FRT:D] %s(%d)\n", __func__, ret);
       /*  ret = diagnose_report_startup_status((u16)ModuleDiag_cim + (u16)cim->hw_id, (u8)MODULE_STARTUP_END); */
	/* if (ret != 0) */
		/* dev_warn(dev, "diagnose_report_startup_status fail! ret=%d\n", ret); */
	cim_set_dev(cim, cim->hw_id);

	vio_info("%s hw_id %d done\n", __func__, cim->hw_id);
	return 0;
}


/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: cim driver removal function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *pdev: platform_device
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 j6_cim_remove(struct platform_device *pdev)
{
	s32 ret = 0;
	struct j6_cim_dev *cim;
	struct device *dev;

	if (pdev == NULL) {
		vio_err("%s failed\n", __func__);
		return -EFAULT;
	}

	dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim = (struct j6_cim_dev *)platform_get_drvdata(pdev);
#ifdef CONFIG_HOBOT_VIO_STL
	if (cim->stl.stl_ops != NULL && cim->stl.stl_ops->stl_deinit != NULL)
		cim->stl.stl_ops->stl_deinit((void *)cim);
#endif

	device_remove_file(&pdev->dev, &dev_attr_regdump);
	device_remove_file(&pdev->dev, &dev_attr_cim_stat);
	device_remove_file(&pdev->dev, &dev_attr_cim_sync);
	device_remove_file(&pdev->dev, &dev_attr_tp_blank);
	device_remove_file(&pdev->dev, &dev_attr_isp_param);
	device_remove_file(&pdev->dev, &dev_attr_simu_size_err);
	devm_free_irq(dev, (u32)cim->irq, cim);
	vio_unregister_callback_ops(VIN_MODULE, COPS_0);
	vio_unregister_callback_ops(VIN_MODULE, COPS_1);
	vio_unregister_callback_ops(VIN_MODULE, COPS_8);
	vio_unregister_callback_ops(VIN_MODULE, COPS_9);
	vio_unregister_callback_ops(VIN_MODULE, COPS_10);
	vin_node_device_node_deinit((u8)cim->hw_id);
	vin_device_node_deinit(cim->hw_id);
	cim_set_dev(NULL, cim->hw_id);
	devm_kfree(dev, (void *)cim);
	dev_info(dev, "%s\n", __func__);
	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief cim sleep processing function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *dev: device abstraction
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 j6_cim_suspend(struct device *dev)
{
	s32 ret = 0;
	struct j6_cim_dev *cim;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim = (struct j6_cim_dev *)dev_get_drvdata(dev);
	if (osal_atomic_read(&cim->open_cnt) > 0) {
		dev_err(dev, "%s open cnt %d\n", __func__, osal_atomic_read(&cim->open_cnt));
		ret = -EBUSY;
	}

	dev_info(dev, "%s\n", __func__);

	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Wake-up function of cim
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *dev: device abstraction
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 j6_cim_resume(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief cim's runtime sleep processing function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *dev: device abstraction
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 j6_cim_runtime_suspend(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Wake-up runtime function of cim
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *dev: device abstraction
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 j6_cim_runtime_resume(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

static const struct dev_pm_ops j6_cim_pm_ops = {
	.suspend = j6_cim_suspend,
	.resume = j6_cim_resume,
	.runtime_suspend = j6_cim_runtime_suspend,
	.runtime_resume = j6_cim_runtime_resume,
};

#ifdef CONFIG_OF
static const struct of_device_id j6_cim_match[] = {
	{
		.compatible = "hobot,j6-cim",
	},
	{},
};

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, j6_cim_match);

static struct platform_driver j6_cim_driver = {
	.probe = j6_cim_probe,
	.remove = j6_cim_remove,
	.driver = {
		.name = MODULE_NAME,
		.owner = THIS_MODULE,
		.pm = &j6_cim_pm_ops,
		.of_match_table = j6_cim_match,
#if defined(CONFIG_FAULT_INJECTION_ATTR) && defined(CONFIG_HOBOT_CAMSYS_STL)
		.fault_injection_store = j6_cim_fault_injection_store,
		.fault_injection_show = j6_cim_fault_injection_show,
#endif
	}
};

#else
static struct platform_device_id j6_cim_driver_ids[] = {
	{
		.name = MODULE_NAME,
		.driver_data = 0,
	},
	{},
};

MODULE_DEVICE_TABLE(platform, j6_cim_driver_ids);

static struct platform_driver j6_cim_driver = {
	.probe = j6_cim_probe,
	.remove = __devexit_p(j6_cim_remove),
	.id_table = j6_cim_driver_ids,
	.driver = {
		.name = MODULE_NAME,
		.owner = THIS_MODULE,
		.pm = &j6_cim_pm_ops,
	}
};
#endif

static s32 __init j6_cim_init(void)
{
	s32 ret = platform_driver_register(&j6_cim_driver);
	if (ret != 0)
		vio_err("platform_driver_register failed: %d\n", ret);

	ret = j6_cim_device_node_init();
	if (ret < 0) {
		vio_err("j6_cim_device_node_init fail\n");
	}
	return ret;
}

late_initcall(j6_cim_init);/*PRQA S 0605*/

static void __exit j6_cim_exit(void)
{
	platform_driver_unregister(&j6_cim_driver);
}

module_exit(j6_cim_exit);/*PRQA S 0605*/
MODULE_AUTHOR("Wang Fenfen<fenfen.wang@horizon.com>");
MODULE_DESCRIPTION("j6 CIM DMA driver");
MODULE_LICENSE("GPL");

