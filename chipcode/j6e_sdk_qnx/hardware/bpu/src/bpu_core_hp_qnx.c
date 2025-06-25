/**
 * @file bpu_core_hp.c
 *
 * @NO{S04E02C02U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#define pr_fmt(fmt) "bpu-core_hp: " fmt

#include "bpu.h"
#include "bpu_core.h"
#include "bpu_ctrl.h"
#include "bpu_core_hp.h"
#include "bpu_osdep.h"
/* Use for diagnose report payload code */
#define DIAG_ID	211

#define REG_BPU_SYS_REG_STATUS                  (0x0040)
#define REG_BPU_SYS_REG_DUMMY0					(0x0080)
#define REG_BPU_SYS_REG_DUMMY1					(0x0084)
#define REG_BPU_SYS_REG_DUMMY2					(0x0088)
#define REG_BPU_SYS_REG_DUMMY3					(0x008C)
#define REG_BPU_SYS_REG_DUMMY4					(0x0090)
#define REG_BPU_SYS_REG_DUMMY5					(0x0094)
#define REG_BPU_SYS_REG_READY					(REG_BPU_SYS_REG_DUMMY0)
#define REG_BPU_SYS_REG_VERSION					(0x0100)
#define READY_VAL								(0xABCD1234U)

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int16_t g_bpu_core_hp_idx = 0;

/**
 * @brief Linux driver probe function
 *
 * @param[in] pdev: bpu core hyper platform device pointer
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read g_bpu_core_hp_idx: global bpu core hyper index
 * @data_updated g_bpu_core_hp_idx: global bpu core hyper index
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_hp_probe(struct platform_device *pdev)
{
    struct bpu_core_hp *core_hp;
	struct resource *res;
#ifdef ENABLE_QNX_SMMU_HP
	int32_t ret = 0;
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    core_hp = (struct bpu_core_hp *)osal_kzalloc(sizeof(struct bpu_core_hp), OSAL_KMALLOC_KERNEL);
    if (core_hp == NULL) {
       bpu_pr_err("bpu core hp probe failed\n");
       return -ENOMEM;
    }

    core_hp->dev = &pdev->dev;
    osal_spin_init(&core_hp->spin_lock);

    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (res == NULL) {
        osal_kfree(core_hp);
		bpu_pr_err("Can't get bpu core hp resource error\n");
		return -ENODEV;
	}

	core_hp->base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(core_hp->base)) {
        osal_kfree(core_hp);
		bpu_pr_err("Can't get bpu core resource failed\n");
		return -1;
	}

    core_hp->core_num = 0;
    core_hp->use_count = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
    core_hp->index = g_bpu_core_hp_idx;
#ifdef ENABLE_QNX_SMMU_HP
	ret = bpu_smmu_client_register(core_hp->dev);
	if (ret != 0) {
		bpu_pr_err("Can't register smmu client for hp\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		return -1;
	}
#endif
#if CONFIG_DMA_READY
	/* BPU IP support 36bit address */
	ret = dma_set_mask_and_coherent(core_hp->dev, DMA_BIT_MASK(36));
	if (ret != 0) {
		dev_err(core_hp->dev, "Set iommu address mask width failed\n");
	}
#endif

	g_bpu_core_hp_idx++;

    dev_set_drvdata(&pdev->dev, core_hp);

    return 0;
}

/**
 * @brief init bpu core hyper device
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
struct bpu_core_hp *bpu_core_hp_init(void)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device("bpu_hp", "hobot,hobot-bpu-hp", bpu_core_hp_probe);
	if (pdev == NULL) {
		bpu_pr_err("BPU Core hypervisor driver register failed\n");
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	return (struct bpu_core_hp *)dev_get_drvdata(&pdev->dev);
}
#if 0
/**
 * @brief Linux driver remove function
 *
 * @param[in] pdev: bpu core hyper platform device pointer
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read g_bpu_core_hp_idx: global bpu core hyper index
 * @data_updated g_bpu_core_hp_idx: global bpu core hyper index
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int bpu_core_hp_remove(struct bpu_core_hp *core_hp)
{

	g_bpu_core_hp_idx--;
	if (g_bpu_core_hp_idx < 0) {
		g_bpu_core_hp_idx = 0;
	}
#ifdef ENABLE_QNX_SMMU
	bpu_smmu_client_unregister(core_hp->dev);
#endif
    osal_kfree(core_hp);
    return 0;
}
#endif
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
static int bpu_core_hp_suspend(struct device *dev)
{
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
static int bpu_core_hp_resume(struct device *dev)
{
    return 0;
}

static SIMPLE_DEV_PM_OPS(bpu_core_hp_pm_ops,
			 bpu_core_hp_suspend, bpu_core_hp_resume);
#endif


/**
 * @brief bind bpu core to the hyper
 *
 * @param[in] np: device node from dts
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
int32_t bpu_core_bind_hp(struct bpu_core_hp *core_hp, struct bpu_core *core)
{

    core->hyper = core_hp;
	if (core->hyper != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		((struct bpu_core_hp *)core->hyper)->core_num++;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		core->hyper_idx = (uint8_t)((struct bpu_core_hp *)core->hyper)->index;
    } else {
        core->hyper_idx = -1;
    }

    return 0;
};

#define CHECK_READY_TIMES		(100)
/**
 * @brief check if bpu core hyper is ready
 *
 * @param[in] core_hp: bpu core hyper struct pointer
 *
 * @retval <0: not ready
 * @retval =0: ready
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t check_core_ready(struct bpu_core_hp *core_hp)
{
	int32_t wait_ready_times;

	wait_ready_times = CHECK_READY_TIMES;
	do {
		if (bpu_core_hp_readl(core_hp, REG_BPU_SYS_REG_READY) == READY_VAL) {
			break;
		}
		wait_ready_times--;

		osal_msleep(50);
	} while(wait_ready_times > 0);

	if (wait_ready_times <= 0) {
		return -ENODEV;
	}

	return 0;
}

/**
 * @brief reset bpu core use count in hyper
 *
 * @param[in] core_hp: bpu core hyper struct pointer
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
static void bpu_core_reset_use_count(struct bpu_core_hp *core_hp)
{
	uint64_t flags;

	osal_spin_lock_irqsave(&core_hp->spin_lock, &flags);
	core_hp->use_count = 0;
	osal_spin_unlock_irqrestore(&core_hp->spin_lock, &flags);
}


/**
 * @brief config smmu sid for device
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] dev: device pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void do_config_smmu_sid(struct bpu_core *core)
{
//#if CONFIG_SMMU_READY
	// struct property *prop = NULL;
	// const __be32 *cur_ptr = NULL;
	// struct iommu_fwspec *fwspec;
	struct bpu_core_hp *core_hp;
	// uint32_t sid_reg_offset = 0, sid = 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;
	if (core_hp == NULL) {
		return;
	}
#if 0
	// fwspec = dev_iommu_fwspec_get(dev);
	// if ((fwspec != NULL) && (core->use_iommu > 0u)) {
	// 	sid = fwspec->ids[0];
	// }

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS] ## violation reason SYSSW_V_20.7_01
	// of_property_for_each_u32(dev->of_node, "iommu-cfgs", prop, cur_ptr, sid_reg_offset) {
	// 	bpu_core_hp_writel(core_hp, sid, sid_reg_offset);
	// }
#endif
	bpu_core_hp_writel(core_hp, 2, 0x30C);
	bpu_core_hp_writel(core_hp, 2, 0x310);
//#endif
}

/**
 * @NO{S04E02C02I}
 * @brief config bpu smmu sid for bpu core and core hyper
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
int32_t bpu_core_hp_config_smmu_sid(struct bpu_core *core)
{
    struct bpu_core_hp *core_hp;

    if (core == NULL) {
        return -EINVAL;
    }

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;
    if (core_hp == NULL) {
        return 0;
    }

	/* config hyper sid */
	do_config_smmu_sid(core);

	/* config core sid */
	do_config_smmu_sid(core);

	return 0;
}
EXPORT_SYMBOL(bpu_core_hp_config_smmu_sid);

/**
 * @NO{S04E02C02I}
 * @brief enable bpu core, load bpu fw and config smmu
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
int32_t bpu_core_hp_enable(struct bpu_core *core)
{
    struct bpu_core_hp *core_hp;
	uint64_t flags;
    int32_t ret;
	uint32_t use_count;

    if (core == NULL) {
        return -EINVAL;
    }

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;
    if (core_hp == NULL) {
        return 0;
    }

	osal_spin_lock_irqsave(&core_hp->spin_lock, &flags);
	core_hp->use_count++;
	use_count = core_hp->use_count;
	osal_spin_unlock_irqrestore(&core_hp->spin_lock, &flags);

    if (use_count == 1u) {
		//first time init
		if (core->inst.is_sim == 0u) {
			bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_READY);
		}
		core->inst.arch_magic = bpu_core_hp_readl(core_hp, REG_BPU_SYS_REG_VERSION);
		ret = bpu_core_load_fw(core);
		if (ret < 0) {
			bpu_core_reset_use_count(core_hp);
			return ret;
		}
	}
#if CONFIG_SMMU_READY
	ret = bpu_core_hp_config_smmu_sid(core);
	if (ret != 0) {
		core_hp->use_count--;
		bpu_dev_err(core, "BPU Config Core sid failed(%d)\n", ret);
		return ret;
	}
#endif
	return check_core_ready(core_hp);
}
EXPORT_SYMBOL(bpu_core_hp_enable);

#define BPU_STATUS_LOWPOWER_MASK       (0x3030u)
#define STATUS_CHECK_TIMES                     (1000u)
/**
 * @NO{S04E02C02I}
 * @brief disable bpu core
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
int32_t bpu_core_hp_disable(struct bpu_core *core)
{
    struct bpu_core_hp *core_hp;
	uint64_t flags;
    int32_t ret = 0;
	uint32_t tmp_val, delay_count = 0;

    if (core == NULL) {
        return -EINVAL;
    }

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;

    if (core_hp == NULL) {
        return 0;
    }

	osal_spin_lock_irqsave(&core_hp->spin_lock, &flags);
    if (core_hp->use_count > 0u) {
        core_hp->use_count--;
    }
	osal_spin_unlock_irqrestore(&core_hp->spin_lock, &flags);
	if (core_hp->use_count == 0U) {
#if CONFIG_SMMU_READY
		if (core_hp->dev->iommu != NULL) {
			(void)ion_iommu_reset_mapping(core_hp->dev);

		}
#endif
			do {
			osal_mdelay(1);
			tmp_val = bpu_core_hp_readl(core_hp, REG_BPU_SYS_REG_STATUS);
			delay_count++;
			if (delay_count >= STATUS_CHECK_TIMES) {
				osal_pr_info("bpu hp diable delay count(%d) (0x%x)\n", delay_count, tmp_val);
			}
		} while(((tmp_val & (uint32_t)BPU_STATUS_LOWPOWER_MASK) != 0u) && (delay_count < STATUS_CHECK_TIMES));
		if (delay_count < STATUS_CHECK_TIMES) {
			bpu_core_hp_writel(core_hp, 0x0, 0x0);
		}
	}
    return ret;
};
EXPORT_SYMBOL(bpu_core_hp_disable);

/**
 * @NO{S04E02C02I}
 * @brief map iommu memory for bpu core hyper
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] raw_addr: raw ddr address
 * @param[in] size: memory size
 * @param[in] map_addr: mapped iommu address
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

int32_t bpu_core_hp_iommu_map(struct bpu_core *core, uint64_t raw_addr,
		size_t size, uint64_t *map_addr, int32_t iommu_prot)
{

    struct bpu_core_hp *core_hp;
	int32_t ret;

    if (core == NULL) {
        return -EINVAL;
    }

    if (core->hyper == NULL) {
        return -ENODEV;
    }

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;

	if ((core_hp->iommu == NULL) || (core->use_iommu == 0u)) {
		if (core->inst.is_sim > 0u) {
			*map_addr = raw_addr - 0x80000000;
		} else {
			*map_addr = raw_addr;
		}
        return 0;
	}
#ifdef ENABLE_QNX_SMMU
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = ion_iommu_map_ion_phys(core_hp->dev, raw_addr,
			size, (dma_addr_t *)map_addr, IOMMU_READ | IOMMU_WRITE);
#else
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = ion_iommu_map_ion_phys(NULL, raw_addr,
			size, (dma_addr_t *)map_addr, IOMMU_READ | IOMMU_WRITE);
#endif
	if(ret < 0) {
		bpu_dev_err(core, "BPU core hp map iommu failed %d [0x%llx, 0x%llx]\n",
				ret, raw_addr, size);
		return ret;
	}

	return 0;
}
EXPORT_SYMBOL(bpu_core_hp_iommu_map);

/**
 * @NO{S04E02C02I}
 * @brief unmap iommu memory for bpu core hyper
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] map_addr: mapped iommu address
 * @param[in] size: memory size
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_hp_iommu_unmap(struct bpu_core *core, uint64_t map_addr, size_t size)
{
#if CONFIG_SMMU_READY
	struct bpu_core_hp *core_hp;
	if (core == NULL) {
		return;
	}

	if (core->hyper == NULL) {
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;

	if ((core_hp->iommu == NULL) || (core->use_iommu == 0u)) {
		return;
	}

	ion_iommu_unmap_ion_phys(core_hp->dev, (dma_addr_t)map_addr, size);
#endif
}
EXPORT_SYMBOL(bpu_core_hp_iommu_unmap);

/**
 * @NO{S04E02C02I}
 * @brief update timestamp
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
void bpu_core_hp_time_update(struct bpu_core *core)
{
    struct bpu_core_hp *core_hp;
	uint64_t time_point;
	uint64_t flags;

	if (core == NULL) {
		return;
	}

    if (core->hyper == NULL) {
        return;
    }

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
    core_hp = (struct bpu_core_hp *)core->hyper;

	osal_spin_lock_irqsave(&core_hp->spin_lock, &flags);
	time_point = bpu_get_time_point();
	bpu_core_hp_writel(core_hp, (uint32_t)(time_point >> 32), REG_BPU_SYS_REG_DUMMY4);
	bpu_core_hp_writel(core_hp, (uint32_t)(time_point & 0xffffffff), REG_BPU_SYS_REG_DUMMY5);
	osal_spin_unlock_irqrestore(&core_hp->spin_lock, &flags);
}
EXPORT_SYMBOL(bpu_core_hp_time_update);
