/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt)    "hobot_iommu: " fmt

#ifndef __QNX__
#include <linux/debugfs.h>
#include <linux/dma-mapping.h>
#include <linux/module.h>
#include <linux/of_platform.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <linux/pm_runtime.h>
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#include <linux/platform_device.h>
#include "dma-iommu.h"
#include "hobot_iommu.h"
#include "syscon-tee.h"

#else
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>
//#include <err.h>
#include <debugfs.h>

#include "osal.h"
#include "osal_log_ctx.h"
#include "hobot_iommu.h"
#include "hobot_iommu_stl.h"

#endif

#define HOBOT_PHY_PAGE_MASK       (0x0fffffffU)
#define HOBOT_PHY_MAX_PAGE_MASK   (0xfffffffffU)
#define HOBOT_PHY_PTE_MASK        (0xff0000000U)
#define HOBOT_PHY_PTE_SHIFT       (28U)
#define HOBOT_SRC_CFG_MASK        (0x0fU)
#define HOBOT_MIN_SECTION_SIZE    (0x10000000U)
#define HOBOT_REG_BIT_MASK        (0xFFU)
#define HOBOT_REG_BIT_WIDTH       (0x8U)

#define HOBOT_REG_EN_SIZE           4U
#define HOBOT_REG_EN_OFFSET			0x404U
#define HOBOT_REG_ENABLE			1U
#define HOBOT_REG_DISABLE			0U

#define HOBOT_REG_WORK_MODE			1U
#define HOBOT_REG_WM_OFFSET			0x408U

#define HOBOT_LITEMMU_CFG_LOCK_OFFSET	0x400U
#define HOBOT_LITEMMU_CFG_LOCK_VALUE	0xA5A5A5A5U

#define HOBOT_IOMMU_NAME_LEN		(32U)

 /*
  * Support mapping any size that fits in one page table:
  *   2B to 256 MiB
  */
#define HOBOT_IOMMU_PGSIZE_BITMAP (0x1ffffffeU)

/**
 * Purpose: LiteMMU debug fs dirctory entry of IOMMU
 * Value: struct dentry
 * Range: NA
 * Attention: NA
 */
static struct dentry *hobot_iommu_debugfs_root;

static struct hobot_iommu *g_hb_iommu_dev[LITEMMU_MAX_HW_ID];

// Call this with lock
static inline u32 hobot_iommu_read_cfg(const struct hobot_iommu *iommu,
				       const void __iomem *base, u32 offset)
{
	int ret = 0;
	u32 value = 0;

	if (iommu->map != NULL) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS]
		// ret = regmap_read(iommu->map, (uint32_t)(base + offset - iommu->reg),/*PRQA S 0497*//*pointer manipulation*/
		// 		  &value);
		BUG_ON(ret);
		return value;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	return readl(base + offset);/*PRQA S 0497*//*pointer manipulation*/
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct hobot_iommu_domain *hobot_iommu_to_hobot_domain(const struct iommu_domain *dom)
{
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS]
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS]
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	return container_of(dom, struct hobot_iommu_domain, domain);/*PRQA S 0497, 0311*//*kernel function*//*pointer manipulation*/
}

/* code review E1: No need to return value */
// Call this with lock
static void hobot_iommu_write_cfg(const struct hobot_iommu *iommu,
				void __iomem *base, u32 offset, uint32_t value)
{
	int ret = 0;

	if (iommu == NULL) {
		return;
	}
	if (iommu->map != NULL) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS]
		// ret = regmap_write(iommu->map, (uint32_t)(base + offset - iommu->reg),/*PRQA S 0497*//*pointer manipulation*/
		// 		   value);
		BUG_ON(ret);
	} else {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		writel(value, base + offset);/*PRQA S 0497*//*pointer manipulation*/
	}
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void hobot_iommu_dump_reg(struct seq_file *s, struct hobot_iommu *iommu)
{
	unsigned long flags;
	uint32_t value, i;
#ifndef __QNX__
	int32_t ret;
#endif

#ifndef __QNX__
	if (iommu->rpm_on == HOBOT_LITEMMU_RPM_ON) {
		ret = pm_runtime_get_sync(iommu->dev);
		if (ret < 0) {
			pm_runtime_put_noidle(iommu->dev);
			dev_err(iommu->dev, "%s: PM runtime get sync failed.\n", __func__);
			return;
		}
	}
#endif

	osal_spin_lock_irqsave(&iommu->lock, &flags);/*PRQA S 2996*//*kernel function*/
	seq_printf(s, "%.10s\n", "Register:");
	for(i = 0; i < iommu->reg_num; i++) {
		value = hobot_iommu_read_cfg(iommu, iommu->reg_cfg[i], 0);
		seq_printf(s, "Reg[%d]: %pS %x\n", i, iommu->reg_cfg[i], value);
	}

	value = HOBOT_REG_BIT_MASK;
	if (iommu->reg_en != NULL) {
		value = hobot_iommu_read_cfg(iommu, iommu->reg_en, 0);
	}
	seq_printf(s, "Reg[En]: %pS %x\n", iommu->reg_en, value);
	osal_spin_unlock_irqrestore(&iommu->lock, &flags);/*PRQA S 2996*//*kernel function*/

#ifndef __QNX__
	if (iommu->rpm_on == HOBOT_LITEMMU_RPM_ON) {
		ret = pm_runtime_put_sync(iommu->dev);
		if (ret < 0) {
			dev_err(iommu->dev, "%s: PM runtime put sync failed.\n", __func__);
			return;
		}
	}
#endif
}

static int32_t hobot_iommu_debug_show(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_iommu *iommu = (struct hobot_iommu *)s->private;

	seq_printf(s, "%.10s: %s\n", "IOMMU", dev_name(iommu->dev));
	/* seq_printf(s, "%.10s: %s\n", "Master", (iommu->master != NULL) ?
		dev_name(iommu->master) : NULL); */
	seq_printf(s, "%.10s: %pS, size: %lld\n", "Cfg Reg",
		iommu->reg, iommu->reg_size);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS]
	seq_printf(s, "%.10s: %pS, size: %d\n", "En Reg", iommu->reg_en,
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		iommu->reg_en != NULL ? HOBOT_REG_EN_SIZE : 0);
	hobot_iommu_dump_reg(s, iommu);

	return 0;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hobot_iommu_debug_open(struct inode *inode, struct file *file)
{
	return single_open(file, hobot_iommu_debug_show, inode->i_private);
}

static ssize_t hobot_iommu_debug_write(struct file *filp, const char __user *p,
				size_t len, loff_t *off)
{
	return (ssize_t)len;
}

struct hobot_iommu *hobot_iommu_get_drvdata(uint32_t hw_id)
{
	if (hw_id >= LITEMMU_MAX_HW_ID) {
		osal_pr_err("%s(%d) invalid hw id:%d, should be in range [0:%d)\n", __func__, __LINE__, hw_id, LITEMMU_MAX_HW_ID);

		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		return (struct hobot_iommu*)ERR_PTR(-EINVAL);
	}

	return g_hb_iommu_dev[hw_id];
}

uint32_t hobot_iommu_stl_get_module_id(uint32_t hw_id)
{
	if (hw_id >= LITEMMU_MAX_HW_ID) {
		osal_pr_err("%s(%d) invalid hw id:%d, should be in range [0:%d)\n", __func__, __LINE__, hw_id, LITEMMU_MAX_HW_ID);

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return -EINVAL;
	}

	return g_hb_iommu_dev[hw_id]->module_id;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_iommu_reset_mapping(const struct iommu_domain *domain)
{
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_iommu_save_mapping(const struct iommu_domain *domain)
{
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_iommu_restore_mapping(const struct iommu_domain *domain)
{
	return 0;
}

void hobot_iommu_set_clk_enable(struct hobot_iommu *iommu, uint32_t enable)
{
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct file_operations hobot_iommu_debug_fops = {
	.open = hobot_iommu_debug_open,
	.read = seq_read,
	.write = hobot_iommu_debug_write,
	.llseek = seq_lseek,
	.release = single_release,
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_iommu_init_resource(struct platform_device *pdev,
				struct hobot_iommu *iommu) {
	struct device *dev = &pdev->dev;
	struct resource *res;
	int32_t ret;
	uint32_t i;

	platform_set_drvdata(pdev, (void *)iommu);
	iommu->dev = dev;

	iommu->map = NULL;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (res == NULL) {
		ret = -EINVAL;
		return ret;
	}

	iommu->reg = devm_ioremap_resource(dev, res);
	if (IS_ERR(iommu->reg)) {
		dev_err(dev, "%s: Invalid register info.\n", __func__);
		return -EINVAL;
	}
	iommu->reg_size = resource_size(res);
	dev_dbg(&pdev->dev, "%s reg_size = %lu\n", __func__, iommu->reg_size);/*PRQA S 0685, 1294*//*kernel function*/

	for (i = 0; i < iommu->reg_num; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		iommu->reg_cfg[i] = iommu->reg + (i * HOBOT_CFG_REG_SIZE);/*PRQA S 0497*//*pointer manipulation*/
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	iommu->reg_en = iommu->reg + HOBOT_REG_EN_OFFSET;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS]
	ret = of_property_read_bool(pdev->dev.of_node, "litemmu-rpm-on");
	if (ret != 0) {
		iommu->rpm_on = HOBOT_LITEMMU_RPM_ON;
	} else {
		iommu->rpm_on = HOBOT_LITEMMU_RPM_OFF;
	}

	iommu->module_id = 0U;
	if (of_property_read_u32(dev->of_node, "module-id", &iommu->module_id)) {
		dev_err(dev, "failed to get litemmu module id\n");
		return -EINVAL;
	}
	dev_info(dev, "get litemmu module id %d\n", iommu->module_id);

	iommu->hw_id = 0U;
	if (of_property_read_u32(dev->of_node, "hw-id", &iommu->hw_id)) {
		dev_err(dev, "failed to get litemmu hw id\n");
		return -EINVAL;
	}
	dev_info(dev, "get litemmu hw id %d\n", iommu->hw_id);

	return 0;
}

static void hobot_iommu_reg_set(struct hobot_iommu *iommu)
{
	int32_t i = 0;

	for (i = 0; (uint32_t)i < HOBOT_MAX_CFG_REG_NUM; i++) {
		//unlock cfg register
		hobot_iommu_write_cfg(iommu, iommu->reg, HOBOT_LITEMMU_CFG_LOCK_OFFSET,
					HOBOT_LITEMMU_CFG_LOCK_VALUE);
		//write cfg register value
		hobot_iommu_write_cfg(iommu, iommu->reg_cfg[i], 0U, iommu->reg_val[i]);
	}

	//enable litemmu
	hobot_iommu_write_cfg(iommu, iommu->reg_en, 0U, HOBOT_REG_ENABLE);
}

static int32_t hobot_iommu_reg_init(struct platform_device *pdev,
				struct hobot_iommu *iommu) {
	struct device *dev = &pdev->dev;
	int32_t index = 0;
	struct property *prop = NULL;
	const __be32 *cur_ptr = NULL;
	struct device_node *np = NULL;
	uint32_t reg_value;

	np = dev->of_node;
	index = 0;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	of_property_for_each_u32(np, "reg_cfg", prop, cur_ptr, reg_value) {
		iommu->reg_val[index] = reg_value;
		index++;
		if ((uint32_t)index >= HOBOT_MAX_CFG_REG_NUM) {
			dev_warn(dev, "Get %d register value done, others data will be drop\n", HOBOT_MAX_CFG_REG_NUM);
			break;
		}
	}

	if ((uint32_t)index < HOBOT_MAX_CFG_REG_NUM) {
		dev_err(dev, "register value is less than %d, register initail failed\n", HOBOT_MAX_CFG_REG_NUM);
		return -EINVAL;
	}
	hobot_iommu_reg_set(iommu);

	return 0;
}

static void hobot_iommu_reg_deinit(struct platform_device *pdev,
				struct hobot_iommu *iommu)
{
	hobot_iommu_write_cfg(iommu, iommu->reg_en, 0U, HOBOT_REG_DISABLE);
}


#ifdef __QNX__
static int32_t hobot_iommu_suspend(struct device *dev)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_iommu *iommu = (struct hobot_iommu *)dev_get_drvdata(dev);

	osal_pr_info("suspend for %s %d\n", dev->name, getpid());

	ret = hobot_iommu_stl_deinit_with_id(iommu->hw_id);
	if (ret < 0) {
		osal_pr_err("suspend for %s failed, ret:%d\n", dev->name, ret);
	}

	return ret;
}

static int32_t hobot_iommu_resume(struct device *dev)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_iommu *iommu = (struct hobot_iommu *)dev_get_drvdata(dev);

	osal_pr_info("resume for %s %d\n", dev->name, getpid());

	ret = hobot_iommu_stl_init_with_id(iommu->hw_id);
	if (ret < 0) {
		osal_pr_err("resume for %s failed, ret:%d\n", dev->name, ret);
	}
	hobot_iommu_reg_set(iommu);

	return ret;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hb_powman_pm_ops pm_ops = {
	.suspend = hobot_iommu_suspend,
	.resume = hobot_iommu_resume,
};
#endif

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_iommu_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct hobot_iommu *iommu;
	int32_t ret;
	struct hb_powman *powman;
	char name[HOBOT_IOMMU_NAME_LEN];

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS]
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	iommu = (struct hobot_iommu *)osal_kzalloc(sizeof(*iommu), OSAL_KMALLOC_KERNEL);
	if (iommu == NULL)
		return -ENOMEM;

	iommu->reg_num = HOBOT_MAX_CFG_REG_NUM;
	ret = hobot_iommu_init_resource(pdev, iommu);
	if (ret != 0) {
		osal_kfree(iommu);
		return ret;
	}
	dev_info(dev, "%s: hobot_iommu_init_resource done.\n", __func__);

#ifndef __QNX__
	if (iommu->rpm_on == HOBOT_LITEMMU_RPM_ON) {
		dev_info(dev, "%s: Enable litemmu rpm.\n", __func__);
		pm_runtime_set_autosuspend_delay(dev, 0);
		pm_runtime_enable(dev);
	}

	if (iommu->rpm_on == HOBOT_LITEMMU_RPM_ON) {
		ret = pm_runtime_get_sync(iommu->dev);
		if (ret < 0) {
			pm_runtime_put_noidle(iommu->dev);
			dev_err(iommu->dev, "%s: PM runtime get sync failed.\n", __func__);
			return ret;
		}
	}
#endif

	ret = hobot_iommu_reg_init(pdev, iommu);
	if (ret != 0) {
		dev_err(dev, "%s: Failed to init register.\n", __func__);
#ifndef __QNX__
		if (iommu->rpm_on == HOBOT_LITEMMU_RPM_ON) {
			pm_runtime_disable(&pdev->dev);
		}
#endif
		osal_kfree(iommu);
		return ret;
	}
	dev_info(dev, "%s: hobot_iommu_reg_init done.\n", __func__);

#ifndef __QNX__
	if (iommu->rpm_on == HOBOT_LITEMMU_RPM_ON) {
		ret = pm_runtime_put_sync(iommu->dev);
		if (ret < 0) {
			hobot_iommu_reg_deinit(pdev, iommu);
			pm_runtime_disable(&pdev->dev);
			osal_kfree(iommu);
			dev_err(iommu->dev, "%s: PM runtime put sync failed.\n", __func__);
			return ret;
		}
	}
#endif

#ifndef __QNX__
	ret = iommu_device_sysfs_add(&iommu->iommu, dev, NULL, dev_name(dev));
	if (ret != 0) {
		hobot_iommu_reg_deinit(pdev, iommu);
		if (iommu->rpm_on == HOBOT_LITEMMU_RPM_ON) {
			pm_runtime_disable(&pdev->dev);
		}
		osal_kfree(iommu);
		dev_err(dev, "%s: Failed to add iommu sysfs.\n", __func__);
		return ret;
	}
	dev_info(dev, "%s: iommu_device_sysfs_add done.\n", __func__);
#endif
	osal_spin_init(&iommu->lock);/*PRQA S 3334*//*kernel function*/

	if (hobot_iommu_debugfs_root != NULL) {
		iommu->mmu_dbg_fs = debugfs_create_file(dev_name(dev), 0664,
				hobot_iommu_debugfs_root, (void *)iommu, &hobot_iommu_debug_fops);
		if (iommu->mmu_dbg_fs == NULL) {
#ifndef __QNX__
			iommu_device_sysfs_remove(&iommu->iommu);
			if (iommu->rpm_on == HOBOT_LITEMMU_RPM_ON) {
				pm_runtime_disable(&pdev->dev);
			}
#endif
			hobot_iommu_reg_deinit(pdev, iommu);
			osal_kfree(iommu);
			dev_err(dev, "%s: Failed to create debug fs.\n", __func__);
			return ret;
		}
	}
	dev_info(dev, "%s: debugfs_create_file done.\n", __func__);

#ifndef __QNX__
	ret = iommu_device_register(&iommu->iommu, &hobot_iommu_ops, dev);
	if (ret) {
		dev_err(dev, "%s(%d): Failed to register iommu\n", __func__, __LINE__);
		debugfs_remove(iommu->mmu_dbg_fs);
		iommu_device_sysfs_remove(&iommu->iommu);
		if (iommu->rpm_on == HOBOT_LITEMMU_RPM_ON) {
			pm_runtime_disable(&pdev->dev);
		}
		hobot_iommu_reg_deinit(pdev, iommu);
		osal_kfree(iommu);
		return ret;
	}
	dev_info(dev, "%s: iommu_device_register done.\n", __func__);
#endif
	platform_set_drvdata(pdev, iommu);

#ifdef __QNX__
	snprintf(name, NAME_MAX_LEN, "hbp_litemmu%d", iommu->hw_id);
	powman = hb_powman_register(dev, name, (int32_t)HB_PM_PRIORITY_DEVICE_DRIVER_LOWEST + 90, &pm_ops);
	if (IS_ERR_OR_NULL(powman)) {
		dev_err(dev, "%s(%d): Failed to register hobot power manangement\n", __func__, __LINE__);
		debugfs_remove(iommu->mmu_dbg_fs);
		hobot_iommu_reg_deinit(pdev, iommu);
		osal_kfree(iommu);

		return (int32_t)PTR_ERR(powman);
	}
	iommu->powman = powman;
#endif

	g_hb_iommu_dev[iommu->hw_id] = iommu;

	return ret;
}
static int32_t hobot_iommu_remove(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_iommu *iommu = (struct hobot_iommu *)platform_get_drvdata(pdev);

	if (iommu != NULL) {
#ifndef __QNX__
		if (iommu->rpm_on == HOBOT_LITEMMU_RPM_ON) {
			pm_runtime_disable(&pdev->dev);
		}
#else
		hb_powman_unregister(iommu->powman);
#endif
		debugfs_remove(iommu->mmu_dbg_fs);
#ifndef __QNX__
		iommu_device_unregister(&iommu->iommu);
		iommu_device_sysfs_remove(&iommu->iommu);
#endif
		hobot_iommu_reg_deinit(pdev, iommu);
		g_hb_iommu_dev[iommu->hw_id] = NULL;
		osal_kfree(iommu);
	}

	return 0;
}

/* static void *litemmu_probe_thread(void *arg)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(NULL, "hobot,hobot-iommu", hobot_iommu_probe);
	if (pdev != NULL) {
		osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->full_name);
	}

	return NULL;
} */

static int32_t hobot_litemmu_module_init(void)
{
	int32_t ret = 0;
	struct platform_device *pdev = NULL;

	hobot_iommu_debugfs_root = debugfs_create_dir("iommu", NULL);
	if (hobot_iommu_debugfs_root == NULL) {
		osal_pr_err("%s(%d): Failed to create debugfs entry\n", __func__, __LINE__);
		ret = -EFAULT;
		return ret;
	}
	osal_pr_info("%s(%d): Created debugfs entry at debugfs/iommu\n", __func__, __LINE__);

	pdev = qnx_drv_register_device(NULL, "hobot,hobot-iommu", hobot_iommu_probe);
	if (pdev != NULL) {
		osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->full_name);
	}

#ifndef __QNX__
	ret = hobot_iovmm_create_debugfs();
#endif

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int main(int argc, char *argv[])
{
    int ret = 0;

	osal_pr_info("----------- init litemmu ------------\n");
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ThreadCtl( _NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1 );

	ret = hobot_litemmu_module_init();
	if (ret != 0) {
		osal_pr_err("litemmu init error\n");
		return -1;
	}
	osal_pr_info("----------- init litemmu done------------\n");

	osal_pr_info("----------- init litemmu fusa------------\n");
	ret = hobot_iommu_stl_init();
	if (ret != 0) {
		osal_pr_err("litemmu init fusa error\n");
		return -1;
	}
	osal_pr_info("----------- init litemmu fusa done------------\n");

	while(1) {
		osal_msleep(1000);
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return ret;
}