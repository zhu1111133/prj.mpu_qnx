/**
 * @file: hobot_dev_pym_linux.c
 * @brief       pym linux driver
 * @details     provide device driver interface
 * @author      kaikai.sun@horizon.ai
 * @date        2023-3-31
 * @version     v0.0.1
 * @copyright   Copyright (C) 2023 Horizon Robotics Inc.
 * @NO{S09E02C01}
 * @ASIL{B}
 */

#include <linux/module.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <linux/poll.h>

#include "hobot_dev_pym.h"
#include "hobot_pym_ops.h"
#include "pym_hw_api.h"

#define MODULE_NAME "J6 PYM"

#ifdef CONFIG_PCIE_HOBOT_EP_FUN_AI
/**
 * Purpose: pym pac mode flag
 * Value: 1: pac mode; 0: normal mode.
 * Range: hobot_dev_pym.c
 * Attention: NA
 */
static bool pac_ai_mode = true;
module_param(pac_ai_mode, bool, S_IRUSR | S_IWUSR);
MODULE_PARM_DESC(pac_ai_mode , "Whether pac is in AI mode");

extern int32_t pym_pac_notifier_register(struct notifier_block *nb);
extern int32_t pym_pac_notifier_unregister(struct notifier_block *nb);
extern void pym_pac_raise_irq(uint32_t cmd, void *res);

#define PAC_PYM_CMD_MEM 1
#define PAC_PYM_CMD_IRQ 2
#define PAC_PYM_CMD_CLKON 3
#define PAC_PYM_CMD_CLKOFF 4
#define PAC_PYM_CMD_IRQON 5
#define PAC_PYM_CMD_IRQOFF 6

typedef struct hb_pym_resmem_s {
        /* size of this structure */
        uint64_t ion_phys;
        uint64_t ion_vaddr;
        size_t size;
} hb_pym_resmem_t;

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief do iommu map for pac memory;
 * @param[in] *pym: point to struct j6_pym_dev;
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
static s32 pac_mem_map(struct j6_pym_dev *pym)
{
	s32 ret;
    hb_pym_resmem_t res_mem;
	struct device *dev;

	dev = &pym->pdev->dev;
	ret = ion_get_heap_range(&res_mem.ion_phys, &res_mem.size);
	if (ret < 0) {
		dev_err(dev, "ion_get_heap_range failed, ret=%d\n", ret);
		return ret;
	}

	ret = ion_iommu_map_ion_phys(dev, res_mem.ion_phys,
			res_mem.size, &res_mem.ion_vaddr, 0);
	if (ret < 0) {
		dev_err(dev, "Failed to map ion phys, ret = %d.\n", ret);
		return ret;
	}

	dev_info(dev, "Success to map ion phys, phys:0x%llx, vaddr:0x%llx, size:%ld.\n",
			res_mem.ion_phys, res_mem.ion_vaddr, res_mem.size);

	pym_pac_raise_irq(PAC_PYM_CMD_MEM, (void *)&(res_mem));

	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Process notifier event;
 * @param[in] *this: point to struct notifier_block;
 * @param[in] event: pac event;
 * @param[in] ptr: private pointer;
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
static s32 pym_pac_dev_event(struct notifier_block *this, unsigned long event,
                             void *ptr)
{
	u32 hw_id = *(u32*) ptr;
	struct j6_pym_dev *pym;

	vio_info("%s:hw_id=%d\t event=%ld\n", __func__, hw_id, event);

	pym = pym_get_drvdata(hw_id);
	if (pym == NULL)
		return NOTIFY_BAD;

	switch (event) {
		case PAC_PYM_CMD_CLKON:
			pym_set_clk_enable(pym, 1u);
			break;
		case PAC_PYM_CMD_CLKOFF:
			pym_set_clk_enable(pym, 0u);
			break;
		case PAC_PYM_CMD_IRQOFF:
			osal_disable_irq((u32)pym->irq);
			break;
		case PAC_PYM_CMD_IRQON:
			osal_enable_irq((u32)pym->irq);
			break;
		case PAC_PYM_CMD_MEM:
			pac_mem_map(pym);
			break;
		default:
			vio_err("Invalid pym event, event=%ld.\n", event);
			return NOTIFY_BAD;
	}

	return NOTIFY_OK;
}

/**
 * Purpose: pym pac notifier
 * Value: NA.
 * Range: hobot_dev_pym.c
 * Attention: NA
 */
static struct notifier_block pym_pac_notifier = {
    .notifier_call  = pym_pac_dev_event,
};
#endif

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
static irqreturn_t pym_isr(int irq, void *data)
{
	u32 status = 0;
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	pym = (struct j6_pym_dev *)data;
	pym_get_intr_status(pym->base_reg, &status);
	vio_dbg("[P%d] %s: status = 0x%x\n", pym->hw_id, __func__, status);

#ifdef CONFIG_PCIE_HOBOT_EP_FUN_AI
	if (pac_ai_mode == 1) {
		pym_pac_raise_irq((pym->hw_id << 4) | PAC_PYM_CMD_IRQ, &status);
		return IRQ_HANDLED;
	}
#endif
	pym_handle_interrupt(pym, status);

	return IRQ_HANDLED;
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
static irqreturn_t pym_preint_isr(int irq, void *data)
{
	u32 status = 0;
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	pym = (struct j6_pym_dev *)data;
	pym_get_pre_intr_status(pym->base_reg, &status);
	vio_dbg("[P%d] %s: status = 0x%x\n", pym->hw_id, __func__, status);
	pym_handle_pre_interrupt(pym, status);

	return IRQ_HANDLED;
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
 * Purpose: PYM runtime power manager ops
 * Value: NA
 * Range: hobot_dev_pym.c
 * Attention: NA
 */
static const struct dev_pm_ops j6_pym_pm_ops = {
	.suspend = j6_pym_suspend,
	.resume = j6_pym_resume,
	.runtime_suspend = NULL,
	.runtime_resume = NULL,
};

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
static DEVICE_ATTR(regdump, 0444, pym_reg_dump, NULL);/*PRQA S 4501,0636*/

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
		len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset,
				"==================== flow%d ctx %d info ====================\n",
				vnode->flow_id, i);
		offset += (size_t)len;

		len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset,
				"pym_mode: %d\n", pym_cfg->pym_mode);
		offset += (size_t)len;

		len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset, "input:\n");
		offset += (size_t)len;

		len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset,
				"       src-(%d x %d) stride %d\n",
				chn_ctrl->src_in_width, chn_ctrl->src_in_height, chn_ctrl->src_in_stride_y);
		offset += (size_t)len;

		len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset, "output:\n");
		offset += (size_t)len;
		for (j = 0; j < MAX_DS_NUM; j++) {
			if (((u32)1u << j & chn_ctrl->ds_roi_en) == 0u)
				continue;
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

	ret = kstrtou32(buf, 10, &hw_id);
	if (ret < 0)
		return ret;

	pym_force_drop(hw_id);

	return (ssize_t)len;
}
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
		len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset,
			"PYM%d: %d x %d@%dMhz\n", i, pym->max_witdh, pym->max_height, pym->max_frequency / 1000000u);
		offset += (size_t)len;
	}

	return (ssize_t)offset;
}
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
	ret = kstrtou32(buf, 16, &crc_value);
	if (ret < 0)
		return ret;

	pym->crc_value = crc_value;

	return (ssize_t)len;
}
static DEVICE_ATTR(crc_value, 0220, NULL, pym_set_crc_store);/*PRQA S 4501,0636*/

/**
 * Purpose: debug sys attributes
 * Value: NA
 * Range: hobot_dev_pym.c
 * Attention: NA
 */
static struct attribute *debug_attributes[] = {
	&dev_attr_pym_stat.attr,
	&dev_attr_regdump.attr,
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
static struct attribute_group pym_attr_group = {
	.attrs	= debug_attributes,
};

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
//coverity[HIS_metric_violation:SUPPRESS]
static s32 j6_pym_probe(struct platform_device *pdev)
{
	s32 ret;
	struct j6_pym_dev *pym;
	struct resource *mem_res;
	struct device_node *dnode;
	struct device *dev;

	dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	pym = (struct j6_pym_dev *)devm_kzalloc(&pdev->dev, sizeof(struct j6_pym_dev), GFP_ATOMIC);
	if (pym == NULL) {
		dev_err(dev, "pym is NULL");
		return -ENOMEM;
	}
	pym->osdev.pdev = pdev;

	mem_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (mem_res == NULL) {
		dev_err(dev, "Failed to get io memory region(%pK)", mem_res);
		return -EBUSY;
	}

	pym->base_reg = devm_ioremap(&pdev->dev,
					mem_res->start,
					resource_size(mem_res));
	if (pym->base_reg == NULL) {
		dev_err(dev, "Failed to remap io region(%pK)", pym->base_reg);
		return -ENOMEM;
	}

	/* Get IRQ SPI number */
	pym->irq = platform_get_irq(pdev, 0);
	if (pym->irq < 0) {
		dev_err(dev, "Failed to get pym_irq(%d)", pym->irq);
		return -EBUSY;
	}

	ret = devm_request_irq(&pdev->dev, (u32)pym->irq, pym_isr, IRQF_TRIGGER_HIGH, "pym", pym);
	if (ret < 0) {
		dev_err(dev, "request_irq(IRQ_PYM %d) is fail(%d)", pym->irq, ret);
		return ret;
	}
	osal_disable_irq((u32)pym->irq);

	pym->pre_irq = platform_get_irq(pdev, 1);
	if (pym->pre_irq < 0) {
		dev_warn(dev, "Failed to get pre_irq(%d)", pym->pre_irq);
	} else {
		ret = devm_request_irq(&pdev->dev, (u32)pym->pre_irq, pym_preint_isr,
			IRQF_TRIGGER_HIGH, "pym_preint", pym);
		if (ret < 0)
			dev_warn(dev, "request_irq(pre_irq %d) is fail(%d)", pym->pre_irq, ret);
		osal_disable_irq((u32)pym->pre_irq);
	}

	dnode = dev->of_node;
	ret = of_property_read_u32(dnode, "id", &pym->hw_id);
	if (ret < 0) {
		dev_err(dev, "id read is fail(%d)", ret);
		return ret;
	}
	pym->hw_id = vio_get_alias_id(pym->hw_id);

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

	ret = j6_pym_device_node_init(pym);
	if (ret < 0) {
		return ret;
	}

	ret = sysfs_create_group(&pym->vps_device[0].osdev.dev.kobj, &pym_attr_group);
	if (ret < 0) {
		vio_err("%s: create debugfs failed (%d)\n", __func__, ret);
		return ret;
	}

#ifdef CONFIG_PCIE_HOBOT_EP_FUN_AI
	if (pac_ai_mode == 1 && pym->hw_id == PYM0_HW_ID) {
		ret = pym_pac_notifier_register(&pym_pac_notifier);
		if (ret < 0) {
			dev_err(dev, "%s: Register notifier failed, ret=%d\n", __func__, ret);
			return ret;
		}
	}
#endif
	platform_set_drvdata(pdev, (void *)pym);
	osal_spin_init(&pym->slock);
	osal_mutex_init(&pym->mlock);
	osal_atomic_set(&pym->rsccount, 0);
	osal_atomic_set(&pym->open_cnt, 0);
	pym_set_drvdata(pym);

	dev_info(dev, "%s: done, ret(%d)\n", __func__, ret);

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

	sysfs_remove_group(&pym->vps_device[0].osdev.dev.kobj, &pym_attr_group);
	devm_free_irq(dev, (u32)pym->irq, pym);
	devm_free_irq(dev, (u32)pym->pre_irq, pym);
	vio_unregister_device_node(&pym->vps_device[0]);
	vio_unregister_device_node(&pym->vps_device[1]);

#ifdef CONFIG_PCIE_HOBOT_EP_FUN_AI
	if (pac_ai_mode == 1 && pym->hw_id == PYM0_HW_ID) {
		ret = pym_pac_notifier_unregister(&pym_pac_notifier);
		if (ret < 0)
			dev_err(dev, "%s: Register notifier failed, ret=%d\n", __func__, ret);
	}
#endif
	devm_kfree(dev, (void *)pym);

	dev_info(dev, "%s: done\n", __func__);

	return ret;
}

static const struct of_device_id j6_pym_match[] = {
	{
	 .compatible = "hobot,j6-pym",
	},
	{},
};

MODULE_DEVICE_TABLE(of, j6_pym_match);

static struct platform_driver j6_pym_driver = {
	.probe = j6_pym_probe,
	.remove = j6_pym_remove,
	.driver = {
			.name = MODULE_NAME,
			.owner = THIS_MODULE,
			.pm = &j6_pym_pm_ops,
			.of_match_table = j6_pym_match,
		   }
};

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief PYM device intialization function;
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
static s32 __init j6_pym_init(void)
{
	s32 ret;

	ret = platform_driver_register(&j6_pym_driver);
	if (ret != 0)
		vio_err("%s: platform_driver_register failed(%d)\n", __func__, ret);

	return ret;
}

late_initcall(j6_pym_init);/*PRQA S 0605*/

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief PYM device deintialization function;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit j6_pym_exit(void)
{
	platform_driver_unregister(&j6_pym_driver);
}

module_exit(j6_pym_exit);/*PRQA S 0605*/

MODULE_AUTHOR("Sun Kaikai<kaikai.sun@horizon.cc>");
MODULE_DESCRIPTION("J6 PYM driver");
MODULE_LICENSE("GPL");
