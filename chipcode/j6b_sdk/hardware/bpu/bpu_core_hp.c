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
#ifdef __linux__
#include <linux/types.h>
#include <linux/slab.h>
#include <linux/poll.h>
#include <linux/irq.h>
#include <linux/io.h>
#include <linux/of.h>
#include <linux/of_irq.h>
#include <linux/platform_device.h>
#include <linux/delay.h>
#endif
#include "bpu.h"
#include "bpu_core.h"
#include "bpu_ctrl.h"
#include "bpu_core_hp.h"
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#include "hobot_j6b_rst.h"
#include "hb_pd_reset_notify.h"
#endif

/* Use for diagnose report payload code */
#define DIAG_ID	211

#define REG_BPU_SYS_REG_STATUS					(0x0040)
#define REG_BPU_SYS_REG_DUMMY0					(0x0080)
#define REG_BPU_SYS_REG_DUMMY1					(0x0084)
#define REG_BPU_SYS_REG_DUMMY2					(0x0088)
#define REG_BPU_SYS_REG_DUMMY3					(0x008C)
#define REG_BPU_SYS_REG_DUMMY4					(0x0090)
#define REG_BPU_SYS_REG_DUMMY5					(0x0094)
#define REG_BPU_SYS_REG_READY					(REG_BPU_SYS_REG_DUMMY0)
#define REG_BPU_SYS_REG_VERSION					(0x0100)
#define REG_BPU_SYS_REG_BC_ID					(0x0300U)
#define READY_VAL								(0xABCD1234U)

#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define REG_BPU_CTRL_CLK0_EN_UNSET	(0x1008)
#define REG_BPU_CTRL_CLK1_EN_UNSET	(0x1018)
#define REG_BPU_CTRL_RST0_EN_UNSET	(0x1028)
#define REG_BPU_CTRL_RST1_EN_UNSET	(0x1038)
#define REG_BPU_CTRL_PASSWORD		(0x1FFC)
#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int16_t g_bpu_core_hp_idx = 0;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
extern struct device *l2dma_get_smmu_dev(uint32_t sys_idx, uint32_t ch_idx);

static void bpu_core_l2dma_iommu_domain_info_release(struct bpu_core *core)
{
	uint32_t i,j;
	struct bpu_core_hp *core_hp;

	if (core == NULL) {
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;
	if (core_hp == NULL) {
		return;
	}

	for (i = 0u; i < L2_DMA_SYS_NUM; i++) {
		for (j = 0u; j < BPU_L2DMA_CHANNEL_NUM; j++) {
			if (core_hp->l2dma_iommu_domain[i][j] != NULL) {
				core_hp->l2dma_iommu_domain[i][j] = NULL;
			}
		}
	}
}

static int32_t bpu_core_l2dma_iommu_domain_info_get(struct bpu_core *core)
{
	uint32_t i,j;
	struct iommu_domain *l2dma_iommu_domain;
	struct device *l2dma_device;
	struct bpu_core_hp *core_hp;

	if (core == NULL) {
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;
	if (core_hp == NULL) {
		return -1;
	}

	for (i = 0u; i < L2_DMA_SYS_NUM; i++) {
		for (j = 0u; j < BPU_L2DMA_CHANNEL_NUM; j++) {
			l2dma_device = l2dma_get_smmu_dev(i, j + (uint32_t)core->index * BPU_L2DMA_CHANNEL_NUM);
			if (l2dma_device == NULL) {
				bpu_dev_err(core, "Get l2sram sys%d channel%d ion dev failed \n", i, j);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
				goto l2dma_init_err;
			}

			l2dma_iommu_domain = iommu_get_domain_for_dev(l2dma_device);
			if (l2dma_iommu_domain == NULL) {
				bpu_dev_err(core, "Get l2sram sys%d channel%d iommu domain failed \n", i, j);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
				goto l2dma_init_err;
			}

			core_hp->l2dma_iommu_domain[i][j] = l2dma_iommu_domain;
		}
	}

	return 0;

l2dma_init_err:

	bpu_core_l2dma_iommu_domain_info_release(core);

	return -1;
}

/**
 * @NO{S04E02C02I}
 * @brief map l2ram iommu memory for bpu core hyper
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] raw_addr: raw ddr address
 * @param[in] size: memory size
 * @param[in] iommu_prot: mapped iommu prot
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
static int32_t bpu_core_hp_l2sram_iommu_map(struct bpu_core *core, uint64_t iommu_raw_addr,
	size_t iommu_size, dma_addr_t iommu_map_host_addr, int32_t iommu_prot)
{
	int32_t ret;
	uint32_t i,j;
	size_t iova_map_size;
	struct bpu_core_hp *core_hp;
	uint8_t l2sam_state[L2_DMA_SYS_NUM][BPU_L2DMA_CHANNEL_NUM] = {0};
	size_t map_size_buf[L2_DMA_SYS_NUM][BPU_L2DMA_CHANNEL_NUM] = {0};

	if (core == NULL) {
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;
	if (core_hp == NULL) {
		return -1;
	}

	for (i = 0u; i < L2_DMA_SYS_NUM; i++) {
		for (j = 0u; j < BPU_L2DMA_CHANNEL_NUM; j++) {

			iova_map_size = ALIGN(iommu_size, PAGE_SIZE);

			map_size_buf[i][j] = iova_map_size;

			ret = iommu_map(core_hp->l2dma_iommu_domain[i][j], iommu_map_host_addr, iommu_raw_addr, iova_map_size, iommu_prot);
			if (ret < 0) {
				bpu_dev_err(core, "L2dma map  iommu_map_host_addr 0x%llx  iommu_raw_addr 0x%llx iova_map_size 0x%lx \n",iommu_map_host_addr, iommu_raw_addr, iova_map_size);
				bpu_dev_err(core, "L2dma sys%d channel%d iommu map failed \n", i, j);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
				goto l2dma_map_err;
			}

			l2sam_state[i][j] = 1;
		}
	}

	return 0;

l2dma_map_err:

	for (i = 0u; i < L2_DMA_SYS_NUM; i++) {
		for (j = 0u; j < BPU_L2DMA_CHANNEL_NUM; j++) {
			if (l2sam_state[i][j] != 0u) {
				iommu_unmap(core_hp->l2dma_iommu_domain[i][j], iommu_map_host_addr, map_size_buf[i][j]);
			}
		}
	}

	return -1;
}

static int32_t bpu_core_hp_l2sram_iommu_unmap(struct bpu_core_hp *core_hp, uint64_t iommu_map_host_addr, size_t iommu_size)
{
	uint32_t i,j;
	size_t iova_map_size;

	for (i = 0u; i < L2_DMA_SYS_NUM; i++) {
		for (j = 0u; j < BPU_L2DMA_CHANNEL_NUM; j++) {
			iova_map_size = ALIGN(iommu_size, PAGE_SIZE);
			if (core_hp->l2dma_iommu_domain[i][j] != NULL) {
				iommu_unmap(core_hp->l2dma_iommu_domain[i][j], iommu_map_host_addr, iova_map_size);
			}
		}
	}

	return 0;

}

#endif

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
static int bpu_core_hp_probe(struct platform_device *pdev)
{
	struct bpu_core_hp *core_hp;
	struct resource *res;
#ifdef __linux__
	uint32_t tmp_val;
	int32_t ret = 0;
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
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
#ifdef __linux__
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	ret = of_property_read_u32(pdev->dev.of_node, "id", &tmp_val);
	if (ret < 0) {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		tmp_val = g_bpu_core_hp_idx;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	core_hp->index = (int32_t)tmp_val;
#else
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
#endif

#ifdef __linux__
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

#ifdef __QNX__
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
#endif

#ifdef __linux__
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
static int bpu_core_hp_remove(struct platform_device *pdev)
{
	struct bpu_core_hp *core_hp = (struct bpu_core_hp *)dev_get_drvdata(&pdev->dev);

	g_bpu_core_hp_idx--;
	if (g_bpu_core_hp_idx < 0) {
		g_bpu_core_hp_idx = 0;
	}

	osal_kfree(core_hp);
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

static const struct of_device_id bpu_core_hp_of_match[] = {
	{ .compatible = "hobot,hobot-bpu-hp", },
	{ /* sentinel */ }
};

static struct platform_driver bpu_core_hp_platform_driver = {
	.probe	 = bpu_core_hp_probe,
	.remove  = bpu_core_hp_remove,
	.driver  = {
		.name = "bpu-core-hp",
		.of_match_table = bpu_core_hp_of_match,
#ifdef CONFIG_PM
		.pm = &bpu_core_hp_pm_ops,
#endif
	},
};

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
int32_t bpu_core_hp_init(void)
{
	int32_t ret;

	ret = platform_driver_register(&bpu_core_hp_platform_driver);
	if (ret != 0) {
		bpu_pr_err("BPU Core hypervisor driver register failed\n");
	}

	return ret;

}

/**
 * @brief remove bpu core hyper device
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_hp_exit(void)
{
	platform_driver_unregister(&bpu_core_hp_platform_driver);
}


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
int32_t bpu_core_bind_hp(const struct device_node *np, struct bpu_core *core)
{
	struct device_node *hp_node;

	hp_node = of_parse_phandle(np, "hyper", 0);
	if (hp_node != NULL) {
		core->hyper = dev_get_drvdata(hp_node->fwnode.dev);
		if (core->hyper != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
			((struct bpu_core_hp *)core->hyper)->core_num++;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
			core->hyper_idx = (uint8_t)((struct bpu_core_hp *)core->hyper)->index;
		}
	} else {
		core->hyper = NULL;
		core->hyper_idx = -1;
	}

	return 0;
};
#endif

#ifdef __QNX__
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
#endif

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
#ifdef __linux__
		dev_err(core_hp->dev, "Check bpu fw load failed(0x%x)(0x%x)\n",
				bpu_core_hp_readl(core_hp, REG_BPU_SYS_REG_READY),
				bpu_core_hp_readl(core_hp, REG_BPU_SYS_REG_DUMMY5));
#endif
		return -ENODEV;
	}

	return 0;
}

/**
 * @brief Get bpu core firmware heartbeat timestamp
 *
 * @param[in] core: bpu core  struct pointer
 *
 * @retval >0: timestamp
 * @retval =0: get core timestamp failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint64_t bpu_core_fw_heartbeat_timestamp(struct bpu_core *core)
{
	int32_t retry_times = 0;
	volatile uint64_t timestamp = 0;
	volatile uint64_t timestamp_temp = 0;
	struct bpu_core_hp *core_hp;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	if (core == NULL) {
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;
	if (core_hp == NULL) {
		return 0;
	}

	retry_times = CHECK_READY_TIMES;
	do {

		timestamp = ((uint64_t)bpu_core_hp_readl(core_hp, REG_BPU_SYS_REG_DUMMY2) << 32) | (uint64_t)bpu_core_hp_readl(core_hp, REG_BPU_SYS_REG_DUMMY3) ;
		timestamp_temp = ((uint64_t)bpu_core_hp_readl(core_hp, REG_BPU_SYS_REG_DUMMY2) << 32) | (uint64_t)bpu_core_hp_readl(core_hp, REG_BPU_SYS_REG_DUMMY3) ;
		//coverity[misra_c_2012_rule_13_2_violation:SUPPRESS] ## violation reason SYSSW_V_13.2_04
		if (timestamp == timestamp_temp) {
			break;
		}
		retry_times--;
	} while(retry_times > 0);

	if (retry_times <= 0) {
#ifdef __linux__
		dev_err(core_hp->dev, "Get bpu fw timestamp failed(0x%x)(0x%x)\n",
				bpu_core_hp_readl(core_hp, REG_BPU_SYS_REG_DUMMY2),
				bpu_core_hp_readl(core_hp, REG_BPU_SYS_REG_DUMMY3));
#endif
		return 0;
	}

	return timestamp;
}
EXPORT_SYMBOL(bpu_core_fw_heartbeat_timestamp);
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
static void do_config_smmu_sid(struct bpu_core *core, struct device *dev)
{
#ifdef __linux__
	struct property *prop = NULL;
	const __be32 *cur_ptr = NULL;
	struct iommu_fwspec *fwspec;
	uint32_t sid_reg_offset = 0, sid = 0;
#endif
	struct bpu_core_hp *core_hp;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;
	if (core_hp == NULL) {
		return;
	}
#ifdef __linux__

	fwspec = dev_iommu_fwspec_get(dev);
	if ((fwspec != NULL) && (core->use_iommu > 0u)) {
		sid = fwspec->ids[0];
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS] ## violation reason SYSSW_V_20.7_01
	of_property_for_each_u32(dev->of_node, "iommu-cfgs", prop, cur_ptr, sid_reg_offset) {
		bpu_core_hp_writel(core_hp, sid, sid_reg_offset);
	}
#else
	bpu_core_hp_writel(core_hp, 2, 0x30C);
	bpu_core_hp_writel(core_hp, 2, 0x310);
#endif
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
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
	do_config_smmu_sid(core, core_hp->dev);

	/* config core sid */
	do_config_smmu_sid(core, core->dev);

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
		core_hp->arch_magic = bpu_core_hp_readl(core_hp, REG_BPU_SYS_REG_VERSION);
		core_hp->bc_id = bpu_core_hp_readl(core_hp, REG_BPU_SYS_REG_BC_ID);

		ret = bpu_core_load_fw(core);
		if (ret < 0) {
			bpu_core_reset_use_count(core_hp);
			return ret;
		}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		hb_reset_notify(RST_IDX_BPU, 0);
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		(void)bpu_core_l2dma_iommu_domain_info_get(core);
#endif
	}
	core->inst.arch_magic = core_hp->arch_magic;
	ret = bpu_core_hp_config_smmu_sid(core);
	if (ret != 0) {
		core_hp->use_count--;
		bpu_dev_err(core, "BPU Config Core sid failed(%d)\n", ret);
		return ret;
	}

	ret = check_core_ready(core_hp);
	if (ret < 0) {
		core_hp->use_count--;
	}

	return ret;
}
EXPORT_SYMBOL(bpu_core_hp_enable);

#define BPU_STATUS_LOWPOWER_MASK	(0x3030u)
#define STATUS_CHECK_TIMES			(1000u)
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
#ifdef __QNX__
#if CONFIG_SMMU_READY
		if (core_hp->dev->iommu != NULL) {
			(void)ion_iommu_reset_mapping(core_hp->dev);
		}
#endif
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
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
			// disable cmm first
			hb_reset_notify(RST_IDX_BPU, 1);
#endif
			bpu_core_hp_writel(core_hp, 0x0, 0x0);
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
			bpu_core_hp_writel(core_hp, 0x42335541, REG_BPU_CTRL_PASSWORD);
			bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_CLK0_EN_UNSET);
			bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_CLK1_EN_UNSET);
			bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_RST0_EN_UNSET);
			bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_RST1_EN_UNSET);
			bpu_core_hp_writel(core_hp, 0, REG_BPU_CTRL_PASSWORD);
#endif
		}
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIP
		if (core_hp->dev->iommu != NULL) {
			(void)ion_iommu_reset_mapping(core_hp->dev);
		}
#endif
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
 * @param[in] iommu_prot: mapped iommu prot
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
#ifdef __linux__
	if ((core_hp->dev->iommu == NULL) || (core->use_iommu == 0u)) {
#else
	if ((core_hp->iommu == NULL) || (core->use_iommu == 0u)) {
#endif
		if (core->inst.is_sim > 0u) {
			*map_addr = raw_addr - 0x80000000;
		} else {
			*map_addr = raw_addr;
		}
		return 0;
	}
#ifdef __linux__
	ret = ion_iommu_map_ion_phys(core_hp->dev, raw_addr,
			size, (dma_addr_t *)map_addr, iommu_prot);
#else

#ifdef ENABLE_QNX_SMMU
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = ion_iommu_map_ion_phys(core_hp->dev, raw_addr,
			size, (dma_addr_t *)map_addr, IOMMU_READ | IOMMU_WRITE);
#else
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = ion_iommu_map_ion_phys(NULL, raw_addr,
			size, (dma_addr_t *)map_addr, IOMMU_READ | IOMMU_WRITE);
#endif

#endif
	if(ret < 0) {
		bpu_dev_err(core, "BPU core hp map iommu failed %d [0x%llx, 0x%llx]\n",
				ret, raw_addr, size);
		return ret;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	ret = bpu_core_hp_l2sram_iommu_map(core, raw_addr, size, *((dma_addr_t *)map_addr), iommu_prot);
	if(ret < 0) {
		ion_iommu_unmap_ion_phys(core_hp->dev, *((dma_addr_t *)map_addr), size);
		bpu_dev_err(core, "BPU core L2dma map iommu failed %d [0x%llx, 0x%llx]\n",
			ret, raw_addr, size);
		return ret;
	}
#endif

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
	struct bpu_core_hp *core_hp;
	if (core == NULL) {
		return;
	}

	if (core->hyper == NULL) {
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;
#ifdef __linux__
	if ((core_hp->dev->iommu == NULL) || (core->use_iommu == 0u)) {
#else
	if ((core_hp->iommu == NULL) || (core->use_iommu == 0u)) {
#endif
		return;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	(void)bpu_core_hp_l2sram_iommu_unmap(core_hp, map_addr, size);
#endif

	ion_iommu_unmap_ion_phys(core_hp->dev, (dma_addr_t)map_addr, size);

}
EXPORT_SYMBOL(bpu_core_hp_iommu_unmap);
#ifdef __linux__
/**
 * @NO{S04E02C02I}
 * @brief unmap iommu memory for bpu core hyper use ion fd
 *
 * @param[in] core: bpu core struct pointer
 * @param[out] dma_data: dma buf data
 * @param[in] buf_fd: dma buf fd
 * @param[in] iommu_prot: map port
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_hp_iommu_map_fd(struct bpu_core *core,
	struct ion_dma_buf_data *dma_data, int32_t buf_fd, int32_t iommu_prot)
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

	if ((core_hp->dev->iommu == NULL) || (core->use_iommu == 0u)) {
		bpu_dev_err(core, "BPU smmu not enabled, map fd failed\n");
		return 0;
	}

	ret = bpu_iommu_map_ion_fd(core_hp->dev, dma_data, buf_fd, iommu_prot);
	if(ret < 0) {
		bpu_dev_err(core,
			"BPU core hp map iommu fd failed %d [0x%llx, 0x%llx]\n", ret);
		return ret;
	}

	return ret;
}
EXPORT_SYMBOL(bpu_core_hp_iommu_map_fd);

/**
 * @NO{S04E02C02I}
 * @brief unmap iommu memory for bpu core hyper use ion fd
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] dma_data: dma buf data
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_hp_iommu_unmap_fd(struct bpu_core *core, struct ion_dma_buf_data *dma_data)
{
	struct bpu_core_hp *core_hp;
	if (core == NULL) {
		return;
	}

	if (core->hyper == NULL) {
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;

	if ((core_hp->dev->iommu == NULL) || (core->use_iommu == 0u)) {
		return;
	}

	bpu_iommu_unmap_ion_fd(core_hp->dev, dma_data);
}
EXPORT_SYMBOL(bpu_core_hp_iommu_unmap_fd);
#endif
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
