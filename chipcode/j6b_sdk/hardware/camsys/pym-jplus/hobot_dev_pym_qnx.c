/**
 * @file: hobot_dev_pym_qnx.c
 * @brief       pym linux driver
 * @details     provide device driver interface
 * @author      kaikai.sun@horizon.ai
 * @date        2023-3-31
 * @version     v0.0.1
 * @copyright   Copyright (C) 2023 Horizon Robotics Inc.
 * @NO{S09E02C01}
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

#include "hobot_dev_pym.h"
#include "hobot_pym_ops.h"
#include "pym_hw_api.h"
#include "osal.h"
#include "camsys.h"

#define MODULE_NAME "J6 PYM"


/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Print all registers value of pym;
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
static ssize_t pym_reg_dump(struct device *dev, struct device_attribute *attr, char* buf)
{
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	pym = (struct j6_pym_dev *)dev_get_drvdata(dev);
	pym_set_clk_enable(pym, 1);
	pym_hw_dump(pym->base_reg);
	pym_set_clk_enable(pym, 0);

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(regdumps, 0444, pym_reg_dump, NULL);/*PRQA S 4501,0636*/

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Debug interface that show pym hw loading;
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
VPF_LOADING_SHOW_MACRO(pym, struct j6_pym_dev, loading);

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Debug interface that set sampling time of pym hw loading;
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
VPF_LOADING_STORE_MACRO(pym, struct j6_pym_dev, loading);

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(loading, 0660, pym_loading_show, pym_loading_store);/*PRQA S 4501,0636*/

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Debug interface that show pym pipeline information and buffer information;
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
 //coverity[HIS_metric_violation:SUPPRESS]
static ssize_t pym_stat_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	u32 i, j;
	s32 len;
	size_t offset = 0;
	struct j6_pym_dev *pym;
	struct pym_subdev *subdev;
	struct vio_node *vnode;
	pym_cfg_t *pym_cfg;
	chn_ctrl_t *chn_ctrl;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	pym = (struct j6_pym_dev *)dev_get_drvdata(dev);
	for (i = 0; i < PYM_CTX_MAXIMUM; i++) {
		if ((pym->stat_info_flag & (u32)1u << i) == 0u)
			continue;
		vnode = &pym->vnode[i];
		subdev = &pym->subdev[i][PYM_SRC_DEV];
		pym_cfg = &subdev->pym_cfg;
		chn_ctrl = &pym_cfg->chn_ctrl;
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset,
				"==================== flow%d ctx %d info ====================\n",
				vnode->flow_id, i);
		offset += (size_t)len;

		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset,
				"pym_mode: %d\n", pym_cfg->pym_mode);
		offset += (size_t)len;

		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset, "input:\n");
		offset += (size_t)len;

		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset,
				"       src-(%d x %d) stride %d\n",
				chn_ctrl->src_in_width, chn_ctrl->src_in_height, chn_ctrl->src_in_stride_y);
		offset += (size_t)len;

		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset, "output:\n");
		offset += (size_t)len;
		for (j = 0; j < MAX_DS_NUM; j++) {
			if (((u32)1u << j & chn_ctrl->ds_roi_en) == 0u)
				continue;
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset,
				"       ds%d-roi (%d, %d, %d, %d) tgt (%d x %d) stride (%d x %d)\n", j,
				chn_ctrl->ds_roi_info[j].start_left, chn_ctrl->ds_roi_info[j].start_top,
				chn_ctrl->ds_roi_info[j].region_width, chn_ctrl->ds_roi_info[j].region_height,
				chn_ctrl->ds_roi_info[j].out_width, chn_ctrl->ds_roi_info[j].out_height,
				chn_ctrl->ds_roi_info[j].wstride_y, chn_ctrl->ds_roi_info[j].vstride);
			offset += (size_t)len;
		}
	}

	return (ssize_t)offset;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(pym_stat, 0444, pym_stat_show, NULL);/*PRQA S 4501,0636*/

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Debug interface that call pym_force_drop;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[in] buf: store input information string;
 * @param[in] len: information string length;
 * @retval ">= 0": success
 * @retval "< 0": failure
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t pym_force_drop_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	s32 ret;
	u32 hw_id;

	ret = kstrtouint(buf, 10, &hw_id);
	if (ret < 0)
		return ret;

	pym_force_drop(hw_id);

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(force_drop, 0220, NULL, pym_force_drop_store);/*PRQA S 4501,0636*/

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Debug interface that show pym capability;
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
 //coverity[HIS_metric_violation:SUPPRESS]
static ssize_t pym_caps_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	u32 i;
	s32 len;
	size_t offset = 0;
	struct j6_pym_dev *pym;

	for (i = 0; i < PYM_MAX_HW_ID; i++) {
		pym = pym_get_drvdata(i);
		if (pym == NULL)
			continue;
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset,
			"PYM%d: %d x %d@%dMhz\n", i, pym->max_witdh, pym->max_height, pym->max_frequency / 1000000u);
		offset += (size_t)len;
	}

	return (ssize_t)offset;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(pym_capability, 0444, pym_caps_show, NULL);/*PRQA S 4501,0636*/
/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Debug interface that set special crc value;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[in] buf: store input information string;
 * @param[in] len: information string length;
 * @retval ">= 0": success
 * @retval "< 0": failure
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t pym_set_crc_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	s32 ret;
	u32 crc_value;
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	pym = (struct j6_pym_dev *)dev_get_drvdata(dev);
	ret = kstrtouint(buf, 16, &crc_value);
	if (ret < 0)
		return ret;

	pym->crc_value = crc_value;

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(crc_value, 0220, NULL, pym_set_crc_store);/*PRQA S 4501,0636*/

/**
 * Purpose: debug sys attributes
 * Value: NA
 * Range: hobot_dev_pym.c
 * Attention: NA
 */
static struct attribute *debug_attributes[] = {
	&dev_attr_pym_stat.attr,
	&dev_attr_regdumps.attr,
	&dev_attr_loading.attr,
	&dev_attr_force_drop.attr,
	&dev_attr_crc_value.attr,
	&dev_attr_pym_capability.attr,
	NULL,
};

/**
 * Purpose: debug sys group attributes
 * Value: NA
 * Range: hobot_dev_pym.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct attribute_group pym_attr_group = {
	.attrs	= debug_attributes,
};


/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief PYM interrupt service routine;
 * @param[in] irq: irq number;
 * @param[in] *data: point to struct j6_pym_dev instance;
 * @retval IRQ_HANDLED
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_isr(int irq, void *data)
{
	u32 status = 0;
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	pym = (struct j6_pym_dev *)data;
	pym_get_intr_status(pym->base_reg, &status);
	vio_dbg("[P%d] %s: status = 0x%x\n", pym->hw_id, __func__, status);
	if (status == 0u)
		vio_send_irq_missmatch_error(PYM_MODULE, pym->hw_id);
	pym_handle_interrupt(pym, status);

	return;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief PYM water level interrupt service routine;
 * @param[in] irq: irq number;
 * @param[in] *data: point to struct j6_pym_dev instance;
 * @retval IRQ_HANDLED
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_preint_isr(int irq, void *data)
{
	u32 status = 0;
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	pym = (struct j6_pym_dev *)data;
	pym_get_pre_intr_status(pym->base_reg, &status);
	vio_dbg("[P%d] %s: status = 0x%x\n", pym->hw_id, __func__, status);
	pym_handle_pre_interrupt(pym, status);

	return;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief PYM suspend function of PM;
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
static s32 j6_pym_suspend(struct device *dev)
{
	s32 ret = 0;
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	pym = (struct j6_pym_dev *)dev_get_drvdata(dev);
	if (osal_atomic_read(&pym->open_cnt) > 0) {
		dev_err(dev, "%s: open cnt %d\n", __func__, osal_atomic_read(&pym->open_cnt));
		ret = -EBUSY;
	}
	dev_info(dev, "%s\n", __func__);

	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief PYM resume function of PM;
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
static s32 j6_pym_resume(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}


/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Probe function of pym driver to parse dts config and request resource;
 * @param[in] *pdev: Point to struct platform_device instance;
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static s32 j6_pym_probe(struct platform_device *pdev)
{
	s32 ret;
	struct j6_pym_dev *pym;
	struct resource *mem_res;
	struct device_node *dnode;
	struct device *dev;

	dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	pym = (struct j6_pym_dev *)osal_kzalloc(sizeof(struct j6_pym_dev), OSAL_KMALLOC_ATOMIC);
	if (pym == NULL) {
		vio_err("pym is NULL");
		return -ENOMEM;
	}
	pym->osdev.pdev = pdev;

	mem_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (mem_res == NULL) {
		vio_err("Failed to get io memory region(%pK)", mem_res);
		osal_kfree(pym);
		return -EBUSY;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	pym->base_reg = (void __iomem *)mmap_device_io(
					resource_size(mem_res),
					mem_res->start);
	if (pym->base_reg == NULL) {
		vio_err("Failed to remap io region(%pK)", pym->base_reg);
		return -ENOMEM;
	}

	dnode = dev->of_node;
	ret = of_property_read_u32(dnode, "id", &pym->hw_id);
	if (ret < 0) {
		vio_err("id read is fail(%d)", ret);
		return ret;
	}

	ret = j6_pym_device_node_init(pym);
	if (ret < 0) {
		return ret;
	}

	vio_reset_control(PYM_MODULE, pym->hw_id, "pym_apb");
	vio_reset_control(PYM_MODULE, pym->hw_id, "pym_pa");

	/* Get IRQ SPI number */
	pym->irq = platform_get_irq(pdev, 0);
	if (pym->irq < 0) {
		vio_err("Failed to get pym_irq(%d)", pym->irq);
		return -EBUSY;
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	ret = devm_request_irq(&pdev->dev, (u32)pym->irq, (void *)pym_isr, IRQF_TRIGGER_HIGH, "pym", pym);
	if (ret < 0) {
		vio_err("request_irq(IRQ_PYM %d) is fail(%d)", pym->irq, ret);
		return ret;
	}
	osal_disable_irq((u32)pym->irq);

	pym->pre_irq = platform_get_irq(pdev, 1);
	if (pym->pre_irq < 0) {
		vio_warn("Failed to get pre_irq(%d)", pym->pre_irq);
	} else {
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		ret = devm_request_irq(&pdev->dev, (u32)pym->pre_irq, (void *)pym_preint_isr,
			IRQF_TRIGGER_HIGH, "pym_preint", pym);
		if (ret < 0)
			vio_warn("request_irq(pre_irq %d) is fail(%d)", pym->pre_irq, ret);
		osal_disable_irq((u32)pym->pre_irq);
	}

	ret = of_property_read_u32(dnode, "max-frequency", &pym->max_frequency);
	if (ret < 0) {
		pym->max_frequency = PYM_MAX_FREQ;
	}

	ret = of_property_read_u32(dnode, "max-width", &pym->max_witdh);
	if (ret < 0) {
		pym->max_witdh = PYM_MAX_WIDTH;
	}

	ret = of_property_read_u32(dnode, "max-height", &pym->max_height);
	if (ret < 0) {
		pym->max_height = PYM_MAX_HEIGHT;
	}

	ret = sysfs_create_group(&dev->kobj, &pym_attr_group);
	if (ret < 0) {
		vio_err("%s: create debugfs failed (%d)\n", __func__, ret);
		return ret;
	}

	platform_set_drvdata(pdev, (void *)pym);
	osal_spin_init(&pym->slock);
	osal_mutex_init(&pym->mlock);
	osal_atomic_set(&pym->rsccount, 0);
	osal_atomic_set(&pym->open_cnt, 0);
	pym_set_drvdata(pym);

	vio_info("%s: done, ret(%d)\n", __func__, ret);

	return 0;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Release related resource which request in probe function;
 * @param[in] *pdev: Point to struct platform_device instance;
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
static s32 j6_pym_remove(struct platform_device *pdev)
{
	s32 ret = 0;
	struct j6_pym_dev *pym;
	struct device *dev;

	if (pdev == NULL) {
		vio_err("%s: pdev = NULL\n", __func__);
		return -EFAULT;
	}
	dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	pym = (struct j6_pym_dev *)platform_get_drvdata(pdev);

	// sysfs_remove_group(&pym->vps_device[0].osdev.dev.kobj, &pym_attr_group);
	devm_free_irq(dev, (u32)pym->irq, pym);
	devm_free_irq(dev, (u32)pym->pre_irq, pym);
	vio_unregister_device_node(&pym->vps_device[0]);
	vio_unregister_device_node(&pym->vps_device[1]);

	osal_kfree((void *)pym);

	vio_warn("%s: done\n", __func__);

	return ret;
}

/**
 * @NO{S09E02C01}
 * @brief PYM platform driver install thread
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
//coverity[HIS_metric_violation:SUPPRESS]
void *pym_thread(void *arg)
{
	int ret = 0;
	char path[128];
	u32 index;
	struct platform_device *pdev = NULL;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	static char pym_of_node[PYM_MAX_NUM][32] = {"pym0", "pym4"};
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	static char pym_of_node[PYM_MAX_NUM][32] = {"pym0", "pym1", "pym4"};
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	struct camsys_thread_entity* pym_entity = (struct camsys_thread_entity *)arg;
	if (pym_entity == NULL) {
		vio_err("pym_entity is null\n");
		return NULL;
	}

	index = pym_entity->index;
	ret = snprintf(path, sizeof(path), "/sys/class/vps/%s_src/", pym_of_node[index]);
	if (ret > 0) {
		pdev = qnx_drv_register_device_sysfs(pym_of_node[index], NULL, j6_pym_probe, path);
		if (pdev != NULL) {
			vio_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
		} else {
			vio_err("Can not find pym%d device\n", index);
		}
	}
	osal_module_param_init(hobot_pym_jplus);
	pym_entity->func_driver_remove = j6_pym_remove;
	pym_entity->pdev[index] = pdev;
	pym_entity->func_driver_suspend = j6_pym_suspend;
	pym_entity->func_driver_resume = j6_pym_resume;
	return NULL;
}

