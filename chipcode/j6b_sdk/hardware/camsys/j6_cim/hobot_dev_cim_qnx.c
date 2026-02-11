/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright TIMEOUT_CNT19 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "cim_hw_api.h"
#include "hobot_cim_ops.h"
#include "hobot_dev_cim.h"
#include "osal.h"
#include "camsys.h"
#include "global_time.h"

extern uint32_t g_cim_tp_blank;
extern int g_clk_freq;
extern struct sensor_cim_ops_s g_cim_sensor_cops;
extern struct isp_interface_ops g_cim_isp_cops;


#define CIM_INTER_SCHED_PRIORITY (OSAL_THREAD_PRI_IRQ + 1)
/**
 * @def MODULE_NAME
 * dirver name
 * @NO{S10E04C01}/
 */
#define MODULE_NAME "j6 CIM"

extern struct cim_interface_ops cim_cops;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
DECLARE_VIO_CALLBACK_OPS(cim_interface, 0, &cim_cops);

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
	s32 ret, i;
	struct j6_cim_dev *cim;
	struct resource *mem_res;
	struct device *dev;

	struct device_node *dnode;
	struct cim_capacity *cim_cap;


	dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim = (struct j6_cim_dev *)osal_kzalloc(sizeof(struct j6_cim_dev), OSAL_KMALLOC_ATOMIC);
	if (cim == NULL) {
		vio_err( "cim is NULL");
		return -ENOMEM;
	}

	cim->pdev = pdev;
	mem_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (mem_res == NULL) {
		vio_err( "Failed to get io memory region(%pK)", mem_res);
		osal_kfree(cim);
		return -EBUSY;
	}

	cim->regs_start = mem_res->start;
	cim->regs_end = mem_res->end;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	cim->base_reg = (void __iomem *)mmap_device_io(resource_size(mem_res), mem_res->start);
	if (cim->base_reg == NULL) {
		vio_err( "Failed to remap io region(%pK)", cim->base_reg);
		return -ENOMEM;
	}

#ifdef CIM_DEBUG
	cim->base_reg = devm_kzalloc(&pdev->dev, 0x20000, GFP_KERNEL);
	vio_err("fake reg addr %pK\n", cim->base_reg);
#endif

	dnode = dev->of_node;
	ret = of_property_read_u32(dnode, "id", &cim->hw_id);
	if (ret < 0)
		vio_err("id read is fail(%d)", ret);

	cim_cap = &cim->cim_cap;
	if (of_property_read_u32_array(dnode, "max-width", cim_cap->max_width, CIM_IPI_MAX_NUM) == 0) {
		vio_info("[FRT:D] %s max_width defined\n", __func__);
	} else {
		vio_info("max_width not define, use default 4096\n");
		for (uint32_t ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++)
			cim_cap->max_width[ipi_index] = WIDTH_MAX;
	}
	ret = of_property_read_u32(dnode, "max-frequency", &cim_cap->max_frequency);
	if (ret < 0) {
		cim_cap->max_frequency = CIM_DEFALUT_CLK;
	}

	of_property_read_u32_array(dnode, "rdma-support", cim_cap->rdma_support, CIM_IPI_MAX_NUM);
	of_property_read_u32_array(dnode, "rgbir-support", cim_cap->rgbir_support, CIM_IPI_MAX_NUM);
	of_property_read_u32_array(dnode, "dpc-support", cim_cap->dpc_support, CIM_IPI_MAX_NUM);
	of_property_read_u32_array(dnode, "cpd-support", cim_cap->cpd_support, CIM_IPI_MAX_NUM);
	of_property_read_u32_array(dnode, "dec-support", cim_cap->dec_support, CIM_IPI_MAX_NUM);

	if (g_clk_freq != 0 && g_clk_freq != (s32)cim_cap->max_frequency)
		vio_warn("mismatch max_frequency %d\n", cim_cap->max_frequency);

	g_clk_freq = (s32)cim_cap->max_frequency;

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
	// vio_reset_module((u32)CIM_RST, SOFT_RST_ALL);
	vio_reset_control(VIN_MODULE, cim->hw_id, "cim_rst");
	/* Get IRQ SPI number */
	cim->irq = platform_get_irq(pdev, 0);
	if (cim->irq < 0) {
		vio_err("Failed to get cim_irq(%d)", cim->irq);
		return -EBUSY;
	}
	ret = devm_request_irq(&pdev->dev, (u32)cim->irq, cim_isr, IRQF_TRIGGER_HIGH, "cim", cim);
	if (ret < 0) {
		vio_err("request_irq(IRQ_CIM %d) is fail(%d)", cim->irq, ret);
		return ret;
	}
	osal_disable_irq((u32)cim->irq);
	qnx_drv_set_irq_priority((uint32_t)cim->irq, CIM_INTER_SCHED_PRIORITY);

	ret = sysfs_create_group(&pdev->dev.kobj, &cim_attr_group);
	if (ret < 0) {
		vio_err("cim sysfs create failed (%d)\n", ret);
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

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < CIM_IPI_MAX_NUM; i++)
		osal_spin_init(&cim->ipi_slock[i]);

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

	sysfs_remove_group(&pdev->dev.kobj, &cim_attr_group);

	devm_free_irq(dev, (u32)cim->irq, cim);
	vio_unregister_callback_ops(VIN_MODULE, COPS_0);
	vio_unregister_callback_ops(VIN_MODULE, COPS_1);
	vio_unregister_callback_ops(VIN_MODULE, COPS_8);
	vio_unregister_callback_ops(VIN_MODULE, COPS_9);
	vio_unregister_callback_ops(VIN_MODULE, COPS_10);
	vin_node_device_node_deinit((u8)cim->hw_id);
	vin_device_node_deinit(cim->hw_id);
	cim_set_dev(NULL, cim->hw_id);
	osal_kfree((void *)cim);
	vio_info("%s\n", __func__);
	return ret;
}


//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
void *cim_thread(void *arg)
{
	u32 index;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	static char cim_of_node[CIM_MAX_NUM][32] = {"cim0", "cim4"};
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	static char cim_of_node[CIM_MAX_NUM][32] = {"cim0", "cim1", "cim4"};
#endif
	int ret = 0;
	static int node_init = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct camsys_thread_entity* cim_entity = (struct camsys_thread_entity *)arg;
	if (cim_entity == NULL) {
		vio_err("cim_entity is null\n");
		return NULL;
	}
	struct platform_device *pdev = NULL;
	char path[128];
#ifdef CIM_TIME_SYNC
	hobot_global_time_init();
#endif

	index = cim_entity->index;
	ret = snprintf(path, sizeof(path), "/sys/devices/platform/soc/%s/", cim_of_node[index]);
	pdev = qnx_drv_register_device_sysfs(cim_of_node[index], NULL, j6_cim_probe, path);
	if (pdev != NULL) {
		vio_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		vio_err("Can not find cim%d device\n", index);
	}

	if (node_init == 0) {
		node_init = 1;
		ret = j6_cim_device_node_init();
		if (ret < 0) {
			vio_err("j6_cim_device_node_init fail\n");
		}
		osal_module_param_init(hobot_cim);
	}
	cim_entity->func_driver_remove = j6_cim_remove;
	cim_entity->pdev[index]= pdev;
	cim_entity->func_driver_resume = j6_cim_resume;
	cim_entity->func_driver_suspend = j6_cim_suspend;
	return NULL;
}

