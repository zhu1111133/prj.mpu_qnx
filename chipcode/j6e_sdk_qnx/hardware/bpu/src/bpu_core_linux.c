/**
 * @file bpu_core_linux.c
 *
 * @NO{S04E02C02U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#define pr_fmt(fmt) "bpu-core: " fmt
#include <linux/slab.h>
#include <linux/poll.h>
#include <linux/irq.h>
#include <linux/io.h>
#include <linux/types.h>
#include <linux/of.h>
#include <linux/of_irq.h>
#include <linux/module.h>
#include <linux/pm_runtime.h>
#include <linux/interrupt.h>
#include <linux/device.h>
#include <linux/of_address.h>
#include <linux/clk.h>
#include <linux/clk-provider.h>
#include <linux/regulator/consumer.h>
#include <linux/dma-map-ops.h>
#include <linux/random.h>
#include <linux/reset.h>
#include <linux/platform_device.h>
#ifdef CONFIG_HOBOT_J5
#include <linux/hobot_diag.h>
#endif
#include "../smmu/hobot_ion_iommu.h"

#include "bpu_ctrl.h"
#include "bpu_core.h"
#include "bpu_core_hp.h"

/* Use for diagnose report payload code */
#define DIAG_ID	212


/**
 * @NO{S04E02C02I}
 * @brief the bpu core irq handler callback
 *
 * @param[in] irq: irq number
 * @param[in] dev_id: bpu core struct pointer
 *
 * @return irq handler return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static irqreturn_t bpu_core_irq_handler(int32_t irq, void *dev_id)
{

	(void)bpu_core_irq_handler_impl(irq, dev_id);

	return IRQ_HANDLED;
}

/**
 * @brief get bpu freq
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] level: power level
 *
 * @return bpu freq level
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int16_t bpu_core_ioctl_get_freq_level(struct bpu_core *core)
{
	int16_t level = 0;
#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
	int32_t i;
	struct bpu_core_dvfs *dvfs = core->osdev.dvfs;
	if (dvfs != NULL) {
		for (i = 0; i < (int32_t)dvfs->level_num; i++) {
			if (dvfs->rate == dvfs->freq->freq_table[i]) {
				level = (int16_t)(i - (int32_t)dvfs->level_num + 1);
			}
		}
	}
#endif

	return level;
}


/**
 * @brief check if the bpu_core has attached the iommu
 *
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

bool bpu_ion_iommu_attached(struct bpu_core *core)
{
	return (core->osdev.dev->iommu != NULL);
}

/**
 * @NO{S17E08C01I}
 * @ASIL{B}
 * @brief reset all the mapping information for the core
 *
 * @param[in] core: the core
 *
 * @return "0":success
 * @return "<0":fail
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_ion_iommu_reset_mapping(struct bpu_core *core)
{
	return ion_iommu_reset_mapping(core->osdev.dev);
}

/**
 * @brief iommu map API used for OS independent code
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] phy_addr: physical address to map
 * @param[in] size: size of memory region to map
 * @param[in] mem: bpu core memory struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_ion_iommu_map_ion_phys(struct bpu_core *core, uint64_t phy_addr,
		size_t size, dma_addr_t *hb_iova)
{
	return ion_iommu_map_ion_phys(core->osdev.dev, phy_addr,
							size, hb_iova, IOMMU_READ | IOMMU_WRITE);
}

/**
 * @brief iommu unmap API used for OS independent code
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] phy_addr: physical address to map
 * @param[in] size: size of memory region to map
 * @param[in] mem: bpu core memory struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_ion_iommu_unmap_ion_phys(struct bpu_core *core, dma_addr_t hb_iova, size_t size)
{
	ion_iommu_unmap_ion_phys(core->osdev.dev, hb_iova, size);
}

int16_t bpu_core_dvfs_get_level_num(struct bpu_core *core)
{
	int32_t ret = -1;
#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
	if (core->osdev.dvfs != NULL) {
		ret = (int16_t)core->osdev.dvfs->level_num;
	}
#endif

	return ret;
}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops ioctl callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] cmd: ioctl command
 * @param[in] arg: parameter to pass data
 *
 * @return the VFS ioctl callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static long bpu_core_ioctl(struct file *filp, uint32_t cmd, unsigned long arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
	int ret;

	ret = bpu_core_ioctl_impl(buser, cmd, arg);

	return ret;
}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops poll callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] wait: linux vps poll table pointer
 *
 * @return the VFS poll callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int bpu_core_poll(struct file *filp, poll_table *wait)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
	uint32_t mask = 0;

	poll_wait(filp, &buser->poll_wait, wait);
	osal_mutex_lock(&buser->m_lock);

	if (osal_fifo_len(&buser->done_task_fifo)) {
		mask |= (uint32_t)POLLIN;
		mask |= (uint32_t)POLLRDNORM;
	}

	osal_mutex_unlock(&buser->m_lock);

	return mask;
}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops read callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[out] buf: buffer pointer to put read data
 * @param[in] len: max read data len
 * @param[in] f_pos: pos to read
 *
 * @return the VFS read callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t bpu_core_read(struct file *filp,
		char __user *buf, size_t len, loff_t *f_pos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)buser->host;

	return bpu_read_with_user(core, buser, buf, len);
}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops write callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] buf: write data pointer
 * @param[in] len: max read data len
 * @param[in] f_pos: pos to write
 *
 * @return the VFS write callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t bpu_core_write(struct file *filp,
		const char __user *buf, size_t len, loff_t *f_pos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)buser->host;

	return bpu_write_with_user(core, buser, buf, len);
}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops open callback
 *
 * @param[in] inode: inode pointer of the VFS framework
 * @param[in] filp: file pointer of the VFS framework
 *
 * @return the VFS open callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_open(struct inode *ind, struct file *filp)
{
	struct bpu_core_osdev *core_osdev =
		(struct bpu_core_osdev *)container_of(filp->private_data, struct bpu_core_osdev, miscdev);
	struct bpu_core *core = (struct bpu_core *)container_of(core_osdev, struct bpu_core, osdev);
	struct bpu_user *buser;
	int32_t ret;

	osal_mutex_lock(&core->m_lock);
	ret = bpu_core_check_to_open(core);
	if (ret != 0) {
		osal_mutex_unlock(&core->m_lock);
		return ret;
	}

	buser = bpu_core_create_user(core);
	if (buser == NULL) {
		osal_mutex_unlock(&core->m_lock);
		return -ENOMEM;
	}

	buser->is_alive = 1;
	buser->running_task_num = 0;
	/* replace user the private to store user */
	filp->private_data = (void *)buser;

	osal_atomic_inc(&core->open_counter);
	osal_mutex_unlock(&core->m_lock);

	return 0;
}

/**
 * @NO{S04E02C02I}
 * @brief bpu core deivce fops release callback
 *
 * @param[in] inode: inode pointer of the VFS framework
 * @param[in] filp: file pointer of the VFS framework
 *
 * @return the VFS release callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_release(struct inode *ind, struct file *filp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)buser->host;
	uint64_t flags;

	osal_mutex_lock(&core->m_lock);
	bpu_core_wait_user_tasks(core, buser);
	osal_mutex_unlock(&core->m_lock);

	osal_mutex_lock(&core->m_lock);
	osal_atomic_dec(&core->open_counter);

	bpu_core_release_fw_mem(core);

	osal_spin_lock_irqsave(&core->spin_lock, &flags);
	bpu_core_discard_user(buser);
	filp->private_data = NULL;
	osal_spin_unlock_irqrestore(&core->spin_lock, &flags);
	osal_mutex_unlock(&core->m_lock);

	return 0;
}

#ifdef CONFIG_PM
/**
 * @NO{S04E02C02I}
 * @brief  suspend callback for linux
 *
 * @param[in] dev: linux device pointer
 *
 * @return suspend callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_suspend(struct device *dev)
{
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	uint16_t tmp_hw_state;
	int32_t ret;

	osal_mutex_lock(&core->m_lock);
	tmp_hw_state = core->hw_enabled;
	ret = bpu_core_disable(core);
	if (ret != 0) {
		osal_mutex_unlock(&core->m_lock);
		bpu_dev_err(core, "BPU core%d suspend failed\n", core->index);
		return ret;
	}
	core->hw_enabled = tmp_hw_state;
	osal_mutex_unlock(&core->m_lock);

	return 0;
}

/**
 * @NO{S04E02C02I}
 * @brief  resume callback for linux
 *
 * @param[in] dev: linux device pointer
 *
 * @return resume callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_resume(struct device *dev)
{
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	int32_t ret;

#ifdef CONFIG_HOBOT_J5
	ret = diagnose_report_wakeup_status((uint16_t)(ModuleDiag_bpu0 + core->index),
			(uint8_t)MODULE_WAKEUP_BEGIN);
	if (ret != 0) {
		bpu_dev_err(core,
				"BPU Core%d report resume start event failed!\n",
				core->index);
	}
#endif
	osal_mutex_lock(&core->m_lock);
	if (core->hw_enabled == 0u) {
		osal_mutex_unlock(&core->m_lock);
#ifdef CONFIG_HOBOT_J5
		ret = diagnose_report_wakeup_status((uint16_t)(ModuleDiag_bpu0 + core->index),
				(uint8_t)MODULE_WAKEUP_END);
		if (ret != 0) {
			bpu_dev_err(core,
					"BPU Core%d report resume start event failed!\n",
					core->index);
		}
#endif
		return 0;
	}

	core->hw_enabled = 0u;
	ret = bpu_core_enable(core);
	if (ret != 0) {
		osal_mutex_unlock(&core->m_lock);
		bpu_dev_err(core, "BPU core%d resume failed\n", core->index);
		return ret;
	}

	ret = bpu_core_process_recover(core);
	if (ret != 0) {
		osal_mutex_unlock(&core->m_lock);
		bpu_dev_err(core, "BPU core%d recovery failed\n", core->index);
		return ret;
	}
	osal_mutex_unlock(&core->m_lock);
	bpu_prio_trig_out(core->prio_sched);

#ifdef CONFIG_HOBOT_J5
	ret = diagnose_report_wakeup_status((uint16_t)(ModuleDiag_bpu0 + core->index),
			(uint8_t)MODULE_WAKEUP_END);
	if (ret != 0) {
		bpu_dev_err(core,
				"BPU Core%d report resume start event failed!\n",
				core->index);
	}
#endif

	return ret;
}

static SIMPLE_DEV_PM_OPS(bpu_core_pm_ops,
			 bpu_core_suspend, bpu_core_resume);
#endif

/**
 * @brief parse bpu clock dts
 *
 * @param[in] pdev: bpu core platform device pointer
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void bpu_core_parse_clk_dts(struct platform_device *pdev, struct bpu_core *core)
{
	int32_t i;
	int32_t ret;
	struct clk *clock;
	static struct bpu_clocks bpu_clks = {
		.clks = {NULL},
		.names = {
			"bpu_clk0",
			"bpu_clk1",
			"bpu_clk2",
			"bpu_clk3",
			"bpu_clk4",
			"bpu_clk5",
		}
	};

	core->osdev.clks = &bpu_clks;

	for (i = 0; i < 6; i++) {
		clock = devm_clk_get(&pdev->dev, bpu_clks.names[i]);
		if (IS_ERR(clock)) {
			osal_pr_debug("Can't get bpu clk: %s\n", bpu_clks.names[i]);
			clock = NULL;
		} else {
			ret = clk_prepare_enable(clock);
			if (ret != 0) {
				osal_pr_debug("bpu core[%d] clk enable failed\n",core->index);
			}

			clk_disable_unprepare(clock);
		}
		bpu_clks.clks[i] = clock;
	}
}

/**
 * @brief parse bpu core power related device information which from device tree
 *
 * @param[in] pdev: bpu core platform device pointer
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void bpu_core_parse_power_dts(struct platform_device *pdev, struct bpu_core *core)
{
	struct device *dev = &pdev->dev;
	struct regulator *regu;
	struct reset_control *rst;

	regu = devm_regulator_get_optional(dev, "bpu_regu");
	if (IS_ERR(regu)) {
		/* some platform not has regulator, so just report error info */
		regu = NULL;
		osal_pr_debug("Can't get bpu core regulator\n");
	}
	core->osdev.regu = regu;

	rst = devm_reset_control_get(dev, "bpu_rst");
	if (IS_ERR(rst)) {
		/* some platform not has rst, so just report error info */
		rst = NULL;
		osal_pr_debug("Can't get bpu core rst\n");
	}
	core->osdev.rst = rst;

	bpu_core_parse_clk_dts(pdev, core);
}

/**
 * @brief parse bpu memory dts
 *
 * @param[in] pdev: bpu core platform device pointer
 * @param[in] core: bpu core struct pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_parse_mem_dts(struct platform_device *pdev, struct bpu_core *core)
{
	struct resource *res;
	struct device *dev = &pdev->dev;

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (res == NULL) {
		bpu_dev_err(core, "Can't get bpu core resource error\n");
		return -ENODEV;
	}

	core->inst.base = devm_ioremap_resource(dev, res);
	if (IS_ERR(core->inst.base)) {
		bpu_dev_err(core, "Can't get bpu core resource failed\n");
		return (int32_t)PTR_ERR(core->inst.base);
	}

#ifdef CONFIG_HOBOT_XJ3
	/* try to get the extra mem resorece */
	resource = platform_get_resource(pdev, IORESOURCE_MEM, 1);
	if (resource != NULL) {
		core->inst.reserved[1] = (uint64_t)devm_ioremap(dev,
				resource->start, resource_size(resource));
		if (IS_ERR((void *)core->inst.reserved[1])) {
			bpu_dev_err(core, "Can't get bpu core extra resource failed[%ld]\n",
					PTR_ERR((void *)core->inst.reserved[1]));
			core->inst.reserved[1] = 0;
		}
	} else {
		core->inst.reserved[1] = 0;
	}
#endif

	return 0;
}

/**
 * @brief parse bpu core device information which from device tree
 *
 * @param[in] pdev: bpu core platform device pointer
 * @param[in] core: bpu core struct pointer
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_parse_dts(struct platform_device *pdev, struct bpu_core *core)
{
	struct device_node *np, *sub_np;
	bpu_core_hw_inst_t *inst;
	struct device *dev;
	uint32_t tmp_val;
	int32_t ret;

	inst = &core->inst;
	np = pdev->dev.of_node;
	dev = &pdev->dev;
	core->osdev.dev = dev;
	ret = bpu_core_bind_hp(np, core);
	if (ret < 0) {
		core->hyper = NULL;
		bpu_dev_err(core, "Can't get bpu core hp resource error\n");
	}
	sub_np = of_parse_phandle(np, "stl", 0);
	if (sub_np != NULL) {
		core->osdev.stl_dev = sub_np->fwnode.dev;
	} else {
		core->osdev.stl_dev = NULL;
	}

	ret = bpu_core_parse_mem_dts(pdev, core);
	if (ret != 0) {
		return ret;
	}

	ret = of_property_read_u32(np, "vm_thres", &inst->vm_thres);
	if (ret < 0) {
		inst->vm_thres = PERSENT;
	} else {
		if (inst->vm_thres > PERSENT) {
			inst->vm_thres = PERSENT;
		}
	}

	inst->is_sim = 0;
	ret = of_property_read_u32(np, "simulator", &tmp_val);
	if ( ret == 0) {
		if (tmp_val > 0u) {
			inst->is_sim = 1;
		}
	}

	ret = of_property_read_u32(np, "mem-heap-size", &inst->mem_heap_size);
	if (ret < 0) {
		inst->mem_heap_size = 0x100000;
	}

	ret = of_property_read_u32(np, "cnn-id", &tmp_val);
	if (ret < 0) {
		ret = of_property_read_u32(np, "id", &tmp_val);
		if (ret < 0) {
			bpu_dev_err(core, "Can't get bpu core index\n");
			return ret;
		}
	}
	core->index = (int32_t)tmp_val;

	ret = of_property_read_u32(np, "power_delay", &core->power_delay);
	if (ret < 0) {
		core->power_delay = 600;
	}

	bpu_core_parse_power_dts(pdev, core);

	core->irq = irq_of_parse_and_map(np, 0);
	if (core->irq <= 0u) {
		bpu_dev_err(core, "Can't find bpu core irq\n");
		return -EFAULT;
	}

	if (dev->iommu != NULL) {
		core->use_iommu = 1u;
	} else {
		core->use_iommu = 0u;
	}

	/* BPU IP support 36bit address */
	ret = dma_set_mask_and_coherent(dev, DMA_BIT_MASK(36));
	if (ret != 0) {
		dev_err(dev, "Set iommu address mask width failed\n");
	}

	return 0;
}

/**
 * @brief request irq and install irq handler
 *
 * @param[in] pdev: bpu core platform device pointer
 * @param[in] core: bpu core struct pointer
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_irq_init(struct platform_device *pdev, struct bpu_core *core)
{
	int32_t ret;

	ret = devm_request_irq(&pdev->dev, core->irq, bpu_core_irq_handler,
			0, NULL, core);
	if (ret != 0) {
		bpu_dev_err(core, "request '%d' for bpu core failed with %d\n",
			core->irq, ret);
		return ret;
	}

	disable_irq(core->irq);

	return 0;
}

/**
 * @brief release irq
 *
 * @param[in] pdev: bpu core platform device pointer
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_core_irq_deinit(struct platform_device *pdev, struct bpu_core *core)
{
	devm_free_irq(&pdev->dev, core->irq, core);
}

/**
 * @brief alloc misc device
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_alloc_misc_dev(struct bpu_core *core)
{
	int32_t ret;
	char name[NAME_LEN];
	static atomic_t bpu_core_fd_idx = ATOMIC_INIT(0);
	static const struct file_operations bpu_core_fops = {
		.owner		= THIS_MODULE,
		.open		= bpu_core_open,
		.release	= bpu_core_release,
		.read		= bpu_core_read,
		.write		= bpu_core_write,
		.poll		= bpu_core_poll,
		.unlocked_ioctl = bpu_core_ioctl,
		.compat_ioctl = bpu_core_ioctl,
	};

	ret = snprintf(name, NAME_LEN, "bpu_core%d", atomic_fetch_add(1, &bpu_core_fd_idx));
	if (ret <= 0) {
		bpu_dev_err(core, "BPU core%d name create failed\n", core->index);
	}

	core->osdev.miscdev.minor	= MISC_DYNAMIC_MINOR;
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	core->osdev.miscdev.name	= kstrdup(name, GFP_KERNEL);
	core->osdev.miscdev.fops	= &bpu_core_fops;

	ret = misc_register(&core->osdev.miscdev);
	if (ret != 0) {
		kfree(core->osdev.miscdev.name);
		bpu_dev_err(core, "Register bpu core device failed\n");
		return -1;
	}

	return 0;
}

/**
 * @brief free misc device
 *
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_core_free_misc_dev(struct bpu_core *core)
{
	misc_deregister(&core->osdev.miscdev);
	kfree(core->osdev.miscdev.name);
}


/**
 * @NO{S04E02C02I}
 * @brief Linux driver probe function
 *
 * @param[in] pdev: bpu core platform device pointer
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_probe(struct platform_device *pdev) // TODO: 拆分出OS无关代码
{
	struct bpu_core *core;
	struct bpu_core_mem *log_mem;
	int32_t ret;
#ifdef CONFIG_HOBOT_J5
	int32_t index;
#endif

	core = bpu_core_dev_alloc();
	if (core == NULL) {
		return -ENOMEM;
	}
	core->osdev.dev = &pdev->dev;
	dev_set_drvdata(&pdev->dev, core);

	log_mem = &core->log_mem;

	ret = bpu_core_parse_dts(pdev, core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU Core parse dts failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_dev_free;
	}

	ret = bpu_core_pm_ctrl(core, 1, 1);
	if (ret != 0) {
		bpu_dev_err(core, "BPU Core PM enable failed when probe!\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_dev_free;
	}

	ret = bpu_core_mem_alloc(core, LOG_MEM_SIZE, log_mem);
	if (ret != 0) {
		bpu_dev_err(core, "bpu core log mem alloc failed[0x%llx]\n", LOG_MEM_SIZE);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_pm_off;
	}

	ret = bpu_core_alloc_misc_dev(core);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_log_mem_free;
	}

	ret = bpu_core_create_sys(core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU core registe sys failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_misc_dev_free;
	}

	ret = bpu_core_msg_init(core); //proc
	if (ret != 0) {
		pr_warn("BPU proc msg create fail\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_discard_sys;
	}

	ret = bpu_core_dvfs_register(core, NULL);
	if (ret != 0) {
		pr_warn("BPU core dvfs register fail\n");
	}

	ret = bpu_core_register(core);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_unregister_dvfs;
	}

	bpu_core_hw_inst_data_init(core);

	ret = bpu_core_irq_init(pdev, core);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_unregister_core;
	}

	ret = bpu_core_pm_ctrl(core, 0, 0);
	if (ret != 0) {
		pr_warn("BPU core pm ctrl fail\n");
	}

#ifdef CONFIG_HOBOT_J5
	index = core->index;
	ret = diagnose_report_startup_status((uint16_t)(ModuleDiag_bpu0 + index),
			(uint8_t)MODULE_STARTUP_END);
	if (ret != 0) {
		bpu_dev_err(core,
				"BPU Core%d report probe end event failed!\n", index);
	}

	core->hwlock = hwspin_lock_request_specific(
			(uint32_t)HWLOCK_BPU_ID_BASE + (uint32_t)index);
	if (core->hwlock == NULL) {
		bpu_dev_err(core, "BPU CORE%d request hwlock failed\n",
				index);
	}
#endif

	return 0;

err_unregister_core:
	bpu_core_unregister(core);
err_unregister_dvfs:
	bpu_core_dvfs_unregister(core);
	bpu_core_msg_deinit(core);
err_discard_sys:
	bpu_core_discard_sys(core);
err_misc_dev_free:
	bpu_core_free_misc_dev(core);
err_log_mem_free:
	(void)bpu_core_mem_free(core, log_mem);
err_pm_off:
	(void)bpu_core_pm_ctrl(core, 1, 0);
err_bpu_dev_free:
	vfree((void *)core->run_task_buf);
	kfree((void *)core);

	return -1;
}

/**
 * @NO{S04E02C02I}
 * @brief Linux driver remove function
 *
 * @param[in] pdev: bpu core platform device pointer
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_remove(struct platform_device *pdev)
{
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(&pdev->dev);

#ifdef CONFIG_HOBOT_J5
	if (core->hwlock != NULL) {
		ret = hwspin_lock_free(core->hwlock);
		if (ret == 0) {
			core->hwlock = NULL;
		} else {
			bpu_dev_err(core, "BPU Core%d release hwlock failed\n", core->index);
		}
	}
#endif

	bpu_core_irq_deinit(pdev, core);
	bpu_core_unregister(core);
	bpu_core_dvfs_unregister(core);
	bpu_core_msg_deinit(core);
	bpu_core_discard_sys(core);
	bpu_core_free_misc_dev(core);
	bpu_core_free_fifos(core);
	(void)bpu_core_mem_free(core, &core->log_mem);
	(void)bpu_core_pm_ctrl(core, 1, 0);
	vfree((void *)core->run_task_buf);
	kfree((void *)core);

	return 0;
}

static const struct of_device_id bpu_core_of_match[] = {
	{ .compatible = "hobot,hobot-bpu", },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, bpu_core_of_match);

static struct platform_driver bpu_core_platform_driver = {
	.probe	 = bpu_core_probe,
	.remove  = bpu_core_remove,
	.driver  = {
		.name = "bpu-core",
		.of_match_table = bpu_core_of_match,
#ifdef CONFIG_PM
		.pm = &bpu_core_pm_ops,
#endif
#ifdef CONFIG_FAULT_INJECTION_ATTR
		.fault_injection_store = bpu_core_fault_injection_store,
		.fault_injection_show = bpu_core_fault_injection_show,
#endif
	},
};

/**
 * @NO{S04E02C02I}
 * @brief Linux module init function
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t __init bpu_core_init(void)
{
	int32_t ret;

	bpu_core_hp_init();
	ret = platform_driver_register(&bpu_core_platform_driver);
	if (ret != 0) {
		bpu_pr_err("BPU Core driver register failed\n");
	}

	return ret;
}

/**
 * @NO{S04E02C02I}
 * @brief Linux module exit function
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit bpu_core_exit(void)
{
	platform_driver_unregister(&bpu_core_platform_driver);
	bpu_core_hp_exit();
}

module_init(bpu_core_init);
module_exit(bpu_core_exit);
MODULE_DESCRIPTION("Driver for Horizon BPU Process Core");
MODULE_AUTHOR("Zhang Guoying<guoying.zhang@horizon.ai>");
MODULE_LICENSE("GPL v2");

