/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file hobot_iovmm.c
 *
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @Requirement ID {SYSSW-SSR-S17E08C02-00027}
 */
#include <linux/acpi.h>
#include <linux/acpi_iort.h>
#include <linux/bitops.h>
#include <linux/crash_dump.h>
#include <linux/delay.h>
#include <linux/err.h>
#include <linux/interrupt.h>
#include <linux/io-pgtable.h>
#include <linux/iopoll.h>
#include <linux/module.h>
#include <linux/msi.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_platform.h>
#include <linux/pci.h>
#include <linux/pci-ats.h>
#include <linux/platform_device.h>
#include <linux/debugfs.h>
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>

#include <linux/amba/bus.h>
#include <linux/pm_runtime.h>
#include <linux/hobot_diag.h>
#include <linux/pm_domain.h>

#include "kernel_smmu/arm-smmu-v3.h"
#include "kernel_smmu/dma-iommu.h"
#include "hobot_iovmm.h"
#include "hobot_ion_iommu.h"
#include "hobot_smmu_v3.h"

#define ARRAY_CNTS      2
#define HOBOT_SMMU_CLK_NUM		4
#define HOBOT_SMMU_CLK_NAME_LEN		32
#define SMMU_REG_CHECK_TIME		3U

#define HOBOT_IOMMU_SID_MASK	0x0000FFFFU
#define HOBOT_IOMMU_SSID_MASK	0x000FFFFFU
#define HOBOT_IOMMU_SSID_EN_BIT	0x00100000U

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static char smmu_clk_name[HOBOT_SMMU_CLK_NUM][HOBOT_SMMU_CLK_NAME_LEN] = {
	"bpu_smmu_clk",
	"hsi_smmu_tbu0_clk",
	"hsi_smmu_tbu1_clk",
	"hsi_smmu_tcu_clk"
};

static void hobot_smmu_readlcheck(struct arm_smmu_device *smmu, void __iomem* reg_addr, uint32_t data)
{
	uint32_t i = 0;
	uint32_t readback_val = 0;
	int32_t ret = 0;

	for (i = 0; i < SMMU_REG_CHECK_TIME; i++) {
		readback_val = readl(reg_addr);

		if (readback_val == data) {
			/* update reg value record */
			break;
		}
	}

	if (SMMU_REG_CHECK_TIME == i) {
		dev_err(smmu->dev, "write-readback ckecking failed:[0x%pK] wish[0x%x] but[0x%x].\n",
				reg_addr, data, readback_val);
		ret = diag_send_event_software((uint16_t)smmu->module_id, (uint16_t)EventId_RBackErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
		if (ret != 0) {
			dev_err(smmu->dev, "diag send event software failed\n");
		}
	}
}

static int32_t hobot_smmu_set_sid_with_regmap(struct device *dev)
{
	int32_t ret = 0, map_count = 0, i;
	uint32_t sid_reg_offset = 0, sid;
	uint32_t val, index;
	uint32_t same_sid_flag = 0;
	struct regmap **array;
	struct property *prop = NULL;
	const __be32 *cur_ptr = NULL;
	struct arm_smmu_master *master = NULL;
	struct device_node *np = NULL;

	if (dev == NULL) {
		pr_err("%s: invalid paramter dev: %pK\n", __func__, dev);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	master = dev_iommu_priv_get(dev);
	if (master == NULL) {
		(void)dev_err(dev, "%s: No System MMU attached for %s\n",
				__func__, dev_name(dev));
		return -EINVAL;
	}

	//get regmap count
	np = dev->of_node;
	map_count = of_property_count_elems_of_size(np, "regmap-reg", (int)sizeof(uint32_t));
	if (map_count <= 0) {
		dev_info(dev, "Miss regmap-reg property\n");

		return -ENODEV;
	}

	array = (struct regmap **)kzalloc((size_t)map_count * sizeof(struct regmap *), GFP_KERNEL);
	if (array == NULL) {
		dev_err(dev, "Alloc regmap array memory failed\n");

		return -ENOMEM;
	}

	//whether use same id
	if (of_property_read_u32(np, "iommu_same_sid", &same_sid_flag)) {
		dev_warn(dev, "Miss iommu_same_sid property\n");
	}

	//get regmap struct
	for (i = 0; i < map_count; i++) {
		array[i] = syscon_ipc_node_to_regmap(np, (uint32_t)i);
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		if (IS_ERR(array[i])) {
			//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
			dev_err(dev, "Get regmap %d failed, ret is %d", i, (int32_t)PTR_ERR(array[i]));
			kfree(array);
			return -EFAULT;
		}
	}

	index = 0;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	of_property_for_each_u32(np, "iommu-cfgs", prop, cur_ptr, sid_reg_offset) {	// parse sid_reg_offset
		if (1U == same_sid_flag) {
			sid = master->streams[0].id;
		} else {
			sid = master->streams[index].id;
		}

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		ret = regmap_write_bits(array[0], sid_reg_offset, (uint32_t)GENMASK(15, 0), sid);
		if (ret != 0) {
			dev_err(dev, "sid %u set failed, offset %u, index %d\n", sid, sid_reg_offset, index);
			kfree(array);
			return -EFAULT;
		}
		ret = regmap_read(array[0], sid_reg_offset, &val);
		if (ret != 0) {
			dev_err(dev, "read after set failed\n");
			kfree(array);
			return -EFAULT;
		}
		dev_info(dev, "%s: write sid okay, read val is 0x%x to reg offset 0x%x, index: %d\n", __func__,
			 val, sid_reg_offset, index);
		index++;
		if ((same_sid_flag != 1U) && (index > master->num_streams)) {
			dev_err(dev, "sid numbers are less than sid_reg_offset number, please check dts\n");
			kfree(array);
			return -EINVAL;
		}
	}
	kfree(array);

	return ret;
}

int32_t hobot_iommu_create_vmm(struct device *dev, struct iommu_domain *domain)
{
	struct hobot_iovmm *vmm;
	struct arm_smmu_master *master;
	//struct arm_smmu_domain *smmu_domain;
	//unsigned long flags;

	if ((dev == NULL) || (domain == NULL)) {
		pr_err("%s: invalid paramter dev: %pK, domain: %pK\n", __func__, dev, domain);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	master = (struct arm_smmu_master *)dev_iommu_priv_get(dev);
	if (master == NULL) {
		(void)dev_err(dev, "%s: No System MMU attached for %s\n",
				__func__, dev_name(dev));
		return -EINVAL;
	}

	vmm = hobot_iovmm_create_single_iovmm(dev, dev_name(dev), domain);
	if (IS_ERR_OR_NULL((const void *)vmm)) {
		(void)dev_err(dev, "%s: Failed to create IOVM space of %s\n",
			__func__, dev_name(dev));
		return -ENOMEM;
	}
	master->vmm_data = (void *)vmm;

	dev_info(dev, "%s: create IOVMM device node : %s\n",
		__func__, dev_name(dev));

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_iommu_create_vmm);

int32_t hobot_iommu_destroy_vmm(struct device *dev)
{
	int32_t ret;
	struct hobot_iovmm *vmm;
	struct arm_smmu_device *smmu;
	struct arm_smmu_master *master;

	if (dev == NULL) {
		pr_err("%s: invalid paramter dev: %pK\n", __func__, dev);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	master = dev_iommu_priv_get(dev);

	if (master == NULL) {
		(void)dev_err(dev, "%s: master IP in %s not found\n",
				__func__, dev_name(dev));
		return -EINVAL;
	}
	smmu = master->smmu;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	vmm = (struct hobot_iovmm *)master->vmm_data;

	ret = hobot_iovmm_destroy_single_iovmm(dev, vmm);
	if (ret != 0) {
		(void)dev_err(dev, "%s: Fail to destroy iovmm.\n", __func__);
	}
	master->vmm_data = NULL;

	dev_info(dev, "%s: destroy IOVMM device node : %s\n",
		__func__, dev_name(dev));

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_iommu_destroy_vmm);

void hobot_smmu_get_resv_regions(struct device *dev, struct list_head *head)
{
	struct iommu_resv_region *region;
	int32_t write_prot = 0, noexec_prot = 0, mmio_prot = 0;
	uint32_t tmp_prot = 0;
	int prot = 0;
	int32_t reserved_num = 0, i = 0;
	struct device_node *np = NULL;
	uint32_t *reserved_reg;
	int32_t array_index = 0;
	size_t reserved_array_num;

	if ((dev == NULL) || (head == NULL)) {
			pr_err("%s: invalid paramter dev: %pK, head: %pK\n", __func__, dev, head);
			return;
	}
	np = dev->of_node;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	write_prot = IOMMU_WRITE;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	noexec_prot = IOMMU_NOEXEC;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	mmio_prot = IOMMU_MMIO;
	tmp_prot = (uint32_t)write_prot | (uint32_t)noexec_prot | (uint32_t)mmio_prot;
	prot = (int32_t)tmp_prot;

	if(of_property_read_u32(np, "reserved-num", &reserved_num)) {
		dev_info(dev, "Miss reserved-num properth\n");
		return;
	} else {
		//do nothing
		;
	}

	reserved_array_num = (size_t)ARRAY_CNTS * (size_t)reserved_num;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	reserved_reg = kzalloc(reserved_array_num * sizeof(uint32_t), GFP_KERNEL);
	if (NULL == reserved_reg) {
		dev_err(dev, "alloc reserved reg array failed\n");
		return;
	}

	if (of_property_read_u32_array(np, "reserved-iova", reserved_reg, reserved_array_num)) {
		dev_err(dev, "Failed to get reserved-iova base\n");
		kfree(reserved_reg);
		return;
	}
	for(i = 0; i < reserved_num; i++)
	{
		array_index = i * ARRAY_CNTS;
		region = iommu_alloc_resv_region(reserved_reg[array_index], reserved_reg[array_index + 1],
						prot, IOMMU_RESV_DIRECT, GFP_KERNEL);
		if (NULL == region)
			continue;

		list_add_tail(&region->list, head);
	}
	kfree(reserved_reg);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_smmu_get_resv_regions);

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief configure the sid to sid register
 *
 * @param[in] dev: the master device structure
 * @param[in] master: the smmu master of master device structure
 * @param[in] membase: the configure register address
 * @param[in] reg_base: the configure register address
 * @param[in] iommu_cfg: the iommu configure property
 *
 * @retval "=0": succeed
 * @retval "<0": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t arm_smmu_parse_device_cfg(const struct device *dev, const struct arm_smmu_master *master,
	unsigned char __iomem *membase, uint32_t reg_base, const char *iommu_cfg)
{
	struct property *prop = NULL;
	const __be32 *cur_ptr = NULL;
	const struct device_node *np;
	uint32_t sid_reg_offset = 0;
	uint32_t val, index;
	uint32_t same_sid_flag = 0;

	if ((dev == NULL) || (master == NULL) || (membase == NULL) || (iommu_cfg == NULL)) {
		pr_err("%s: invalid paramter dev: %pK, master: %pK, membase: %pK, iommu_cfg: %pK\n",
			__func__, dev, master, membase, iommu_cfg);
		return -EINVAL;
	}

	np = dev->of_node;

	if (!of_property_read_bool(np, iommu_cfg)) {
		dev_err(dev, "get *%s* property failed\n", iommu_cfg);
		return -ENODEV;
	}

	if (0 == of_property_read_u32(np, "iommu_same_sid", &same_sid_flag)) {
		dev_info(dev, "use same sid\n");
	}

	index = 0;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	of_property_for_each_u32(np, iommu_cfg, prop, cur_ptr, sid_reg_offset) {	// parse sid_reg_offset
		if ((same_sid_flag != 1U) && ((index + 1U) > master->num_streams)) {
			dev_err(dev, "%s not match iommus\n", iommu_cfg);
			return -EINVAL;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_03
		val = readl(membase + sid_reg_offset);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		val &= (uint32_t)(~((uint32_t)HOBOT_IOMMU_SID_MASK));	// clr sid field[15:0]
		if (1U == same_sid_flag) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//val |= FIELD_PREP(HOBOT_IOMMU_SID_MASK, master->streams[0].id);	// fill sid field
			val |= (HOBOT_IOMMU_SID_MASK & master->streams[0].id);
		} else {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//val |= FIELD_PREP(HOBOT_IOMMU_SID_MASK, master->streams[index].id);	// fill sid field
			val |= (HOBOT_IOMMU_SID_MASK & master->streams[index].id);
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_03
		writel(val, membase + sid_reg_offset);
		hobot_smmu_readlcheck(master->smmu, membase + sid_reg_offset, val);
		dev_info(dev, "%s: write sid okay, set val 0x%x to reg 0x%x\n", __func__,
			 val, reg_base + sid_reg_offset);
		index++;
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(arm_smmu_parse_device_cfg);

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief Do select configure for l2sramsys
 *
 * @param[in] dev: the master device structure
 * @param[in] membase: the configure register address
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t arm_smmu_sid_select_cfg(const struct device *dev, unsigned char __iomem *membase)
{
	int32_t reg_val = -1;
	const struct device_node *np;
	const char *sel_info = NULL;

	if ((dev == NULL) || (membase == NULL)) {
		pr_err("%s: invalid paramter dev: %pK, membase: %pK\n", __func__, dev, membase);
		return -EINVAL;
	}

	np = dev->of_node;
	if (of_property_read_bool(np, "enable-sid-from-msg")) {
		reg_val = 0;
		sel_info = "enable-sid-from-msg";
	}

	if (of_property_read_bool(np, "enable-sid-from-dma")) {
		reg_val = 1;
		sel_info = "enable-sid-from-dma";
	}

	if (reg_val < 0) {
		dev_dbg(dev, "not find sid-sel cfg\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_03
	writel((uint32_t)reg_val, membase + AXMMU_ID_SEL_OFFSET);
	dev_info(dev, "smmu %s\n", sel_info);

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(arm_smmu_sid_select_cfg);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_smmu_map_indirect_reserved(struct device *dev, struct iommu_domain *domain,
			uint64_t *reserved_iova_reg, uint64_t *reserved_paddr_reg, int32_t reserved_num)
{
	int32_t i = 0, j = 0, ret = 0;
	int32_t write_prot = 0, read_prot = 0;
	uint32_t tmp_prot = 0;
	unsigned long pg_size;
	int32_t prot = 0;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	write_prot = IOMMU_WRITE;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	read_prot = IOMMU_READ;
	tmp_prot = (uint32_t)write_prot | (uint32_t)read_prot;
	prot = (int32_t)tmp_prot;

	pg_size = 1UL << __ffs(domain->pgsize_bitmap);
	for(i = 0; i < reserved_num; i++)
	{
		dma_addr_t start, end, phys_addr;
		int32_t array_index = 0;
		size_t size;

		array_index = ARRAY_CNTS * i;
		size = reserved_iova_reg[array_index + 1];
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		start = ALIGN(reserved_iova_reg[array_index], pg_size);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		end   = ALIGN(reserved_iova_reg[array_index] + size, pg_size);
		dev_info(dev, "the indirct reserved iova 0x%llx, paddr 0x%llx, reserved size 0x%lx",
			start, reserved_paddr_reg[array_index], size);

		phys_addr = iommu_iova_to_phys(domain, start);
		if (phys_addr) {
			dev_err(dev, "the iova 0x%llx had been mapped, the mapping paddr is 0x%llx\n",
				start, phys_addr);
			continue;
		}

		phys_addr = start - reserved_iova_reg[array_index] + reserved_paddr_reg[array_index];
		ret = iommu_map(domain, start, phys_addr, end - start, prot);
		if (ret != 0) {
			dev_err(dev, "the iova 0x%llx and paddr 0x%llx map failed\n", start, phys_addr);
			for (j = 0; j < i; j++) {
				dma_addr_t unmap_start, unmap_end;
				int32_t array_index_j = 0;

				array_index_j = ARRAY_CNTS * j;
				size_t unmap_size = reserved_iova_reg[array_index_j + 1];

				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				unmap_start = ALIGN(reserved_iova_reg[array_index_j], pg_size);
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				unmap_end   = ALIGN(reserved_iova_reg[array_index_j] + unmap_size, pg_size);
				(void)iommu_unmap(domain, unmap_start, unmap_end - unmap_start);
			}
			return -EFAULT;
		}
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_smmu_indirect_reserved_mapping(struct device *dev)
{
	int32_t ret = 0;
	int32_t reserved_num = 0;
	struct device_node *np;
	uint64_t *reserved_iova_reg, *reserved_paddr_reg;
	struct iommu_domain *domain;
	struct hobot_iovmm *vmm;
	struct arm_smmu_master *master;
	size_t reserved_array_num;

	if (dev == NULL) {
		pr_err("%s: invalid paramter dev: %pK\n", __func__, dev);
		return -EINVAL;
	}

	np = dev->of_node;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	master = dev_iommu_priv_get(dev);
	if (master == NULL) {
		(void)dev_err(dev, "%s: No System MMU attached for %s\n",
				__func__, dev_name(dev));
		return -EINVAL;
	}
	vmm = hobot_iommu_get_iovmm(dev);
	if ((vmm == NULL) || (vmm->domain == NULL)) {
		dev_err(dev, "%s: IOVMM/IOVMM domain not found\n", __func__);
		return -ENODEV;
	}
	domain = vmm->domain;

	if(of_property_read_u32(np, "indirect-reserved-num", &reserved_num)) {
		return 0;
	} else {
		//do nothing
		;
	}

	reserved_array_num = (size_t)ARRAY_CNTS * (size_t)reserved_num;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	reserved_iova_reg = kzalloc(reserved_array_num * sizeof(uint64_t), GFP_KERNEL);
	if (NULL == reserved_iova_reg) {
		dev_err(dev, "alloc reserved iova reg array failed\n");
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	reserved_paddr_reg = kzalloc(reserved_array_num * sizeof(uint64_t), GFP_KERNEL);
	if (NULL == reserved_paddr_reg) {
		dev_err(dev, "alloc reserved paddr reg array failed\n");
		kfree(reserved_iova_reg);
		return -ENOMEM;
	}

	if (of_property_read_u64_array(np, "indirect-reserved-iova", reserved_iova_reg, reserved_array_num)) {
		dev_err(dev, "Failed to get indirect-reserved-iova base\n");
		kfree(reserved_iova_reg);
		kfree(reserved_paddr_reg);
		return -EINVAL;
	}
	if (of_property_read_u64_array(np, "indirect-reserved-paddr", reserved_paddr_reg, reserved_array_num)) {
		dev_err(dev, "Failed to get indirect-reserved-paddr base\n");
		kfree(reserved_iova_reg);
		kfree(reserved_paddr_reg);
		return -EINVAL;
	}

	ret = hobot_smmu_map_indirect_reserved(dev, domain, reserved_iova_reg, reserved_paddr_reg, reserved_num);
	kfree(reserved_iova_reg);
	kfree(reserved_paddr_reg);
	if (ret < 0) {
		dev_err(dev, "failed to map indirect reserved iova and paddr\n");\
		return ret;
	}
	iommu_flush_iotlb_all(domain);
	master->indirect_mapping_done = 1;

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_smmu_indirect_reserved_mapping);

static int32_t hobot_smmu_set_sid_with_ioremap(struct device *dev, struct arm_smmu_master *master)
{
	uint32_t addr[ARRAY_CNTS] = {0};
	unsigned char __iomem *membase = NULL;
	int32_t ret = 0;

	/* parse device sys reg info */
	ret = of_property_read_u32_array(dev->of_node, "sid-reg-base", addr, ARRAY_CNTS);
	if (ret < 0) {	// addr[0]: reg base, addr[1]: reg len
		dev_warn(dev, "Miss sid-reg-base property\n");
		return -ENODEV;
	}

	if ((addr[0] == 0U) || (addr[1] == 0U)) {
		dev_err(dev, "invalid sid register base: 0x%x, size: 0x%x\n", addr[0], addr[1]);
		return -EINVAL;
	}

	/* do ioremap ==> rodo regmap*/
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	membase = ioremap(addr[0], addr[1]);	// addr[0]: reg base, addr[1]: reg len
	if (membase == NULL) {
		dev_err(dev, "Failed to map memory\n");
		return -ENOMEM;
	}

	ret = arm_smmu_parse_device_cfg(dev, master, membase, addr[0], "iommu-cfgs");
	iounmap(membase);
	if (ret < 0) {	// other cfg: different cfg for tx-dma and rx-dma
		dev_err(dev, "set sid by ioremap failed\n");
		return -ENODEV;
	}

	return ret;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
int32_t hobot_smmu_set_sid(struct device *dev, struct arm_smmu_master *master)
{
	int32_t ret = 0;

	if ((dev == NULL) || (master == NULL)) {
		pr_err("%s: invalid paramter dev: %pK, master: %pK\n", __func__, dev, master);
		return -EINVAL;
	}

	ret = hobot_smmu_set_sid_with_regmap(dev);
	if (ret == -ENODEV) {
		//when sid register not in sys_reg, use ioremap
		/* parse device sys reg info */
		ret = hobot_smmu_set_sid_with_ioremap(dev, master);
		if ((ret < 0) && (ret != -ENODEV)) {
			dev_err(dev, "Set sid by ioremap failed\n");
			return ret;
		}
	} else if (ret < 0) {
		dev_err(dev, "Set sid by regmap failed\n");
		return ret;
	} else {
		dev_dbg(dev, "Set sid by regmap success\n");
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_smmu_set_sid);

static int32_t arm_smmu_parse_device_cfg_ssid(const struct device *dev, const struct arm_smmu_master *master,
			unsigned char __iomem *membase, uint32_t reg_base, const char *iommu_cfg,
			uint32_t *ssid_array, uint32_t ssid_num)
{
	struct property *prop = NULL;
	const __be32 *cur_ptr = NULL;
	const struct device_node *np;
	uint32_t ssid_reg_offset = 0;
	uint32_t val, index;

	if ((dev == NULL) || (master == NULL) || (membase == NULL) || (iommu_cfg == NULL)) {
		pr_err("%s: invalid paramter dev: %pK, master: %pK, membase: %pK, iommu_cfg: %pK\n",
			__func__, dev, master, membase, iommu_cfg);
		return -EINVAL;
	}

	np = dev->of_node;

	if (!of_property_read_bool(np, iommu_cfg)) {
		dev_err(dev, "get *%s* property failed\n", iommu_cfg);
		return -ENODEV;
	}

	printk("ssid_num:%d\n", ssid_num);

	index = 0;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	of_property_for_each_u32(np, iommu_cfg, prop, cur_ptr, ssid_reg_offset) {	// parse sid_reg_offset
		if (index >= ssid_num) {
			dev_err(dev, "%s not match iommus\n", iommu_cfg);
			return -EINVAL;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_03
		val = readl(membase + ssid_reg_offset);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		val &= (uint32_t)~(HOBOT_IOMMU_SSID_MASK);	// clr sid field[15:0]
		val |= (HOBOT_IOMMU_SSID_MASK & ssid_array[index]);
		val |= HOBOT_IOMMU_SSID_EN_BIT;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_03
		writel(val, membase + ssid_reg_offset);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_03
		hobot_smmu_readlcheck(master->smmu, membase + ssid_reg_offset, val);
		dev_info(dev, "%s: write ssid okay, set val 0x%x to reg 0x%x\n", __func__,
			 val, reg_base + ssid_reg_offset);
		index++;
	}

	return 0;
}

static int32_t hobot_smmu_set_ssid_with_ioremap(struct device *dev, struct arm_smmu_master *master,
				uint32_t *ssid_array, uint32_t ssid_num)
{
	uint32_t addr[ARRAY_CNTS] = {0};
	unsigned char __iomem *membase = NULL;
	int32_t ret = 0;

	/* parse device sys reg info */
	ret = of_property_read_u32_array(dev->of_node, "ssid-reg-base", addr, ARRAY_CNTS);
	if (ret < 0) {	// addr[0]: reg base, addr[1]: reg len
		dev_warn(dev, "Miss ssid-reg-base property\n");
		return -ENODEV;
	}

	if ((addr[0] == 0U) || (addr[1] == 0U)) {
		dev_err(dev, "invalid ssid register base: 0x%x, size: 0x%x\n", addr[0], addr[1]);
		return -EINVAL;
	}

	/* do ioremap ==> rodo regmap*/
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	membase = ioremap(addr[0], addr[1]);	// addr[0]: reg base, addr[1]: reg len
	if (membase == NULL) {
		dev_err(dev, "Failed to map memory\n");
		return -ENOMEM;
	}

	ret = arm_smmu_parse_device_cfg_ssid(dev, master, membase, addr[0],
				"iommu-cfgs-ssid", ssid_array, ssid_num);
	iounmap(membase);
	if (ret < 0) {	// other cfg: different cfg for tx-dma and rx-dma
		dev_err(dev, "set ssid by ioremap failed\n");
		return -ENODEV;
	}

	return ret;
}

static int32_t hobot_smmu_set_ssid_with_regmap(struct device *dev, uint32_t *ssid_array,
				uint32_t ssid_num)
{
	int32_t ret = 0, map_count = 0, i;
	uint32_t val, index;
	struct regmap **array;
	struct property *prop = NULL;
	const __be32 *cur_ptr = NULL;
	struct arm_smmu_master *master = NULL;
	struct device_node *np = NULL;
	uint32_t ssid_reg_offset = 0;

	if (dev == NULL) {
		pr_err("%s: invalid paramter dev: %pK\n", __func__, dev);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	master = dev_iommu_priv_get(dev);
	if (master == NULL) {
		(void)dev_err(dev, "%s: No System MMU attached for %s\n",
				__func__, dev_name(dev));
		return -EINVAL;
	}

	//get regmap count
	np = dev->of_node;
	map_count = of_property_count_elems_of_size(np, "regmap-reg", (int)sizeof(uint32_t));
	if (map_count <= 0) {
		dev_info(dev, "Miss regmap-reg property\n");

		return -ENODEV;
	}

	array = (struct regmap **)kzalloc((size_t)map_count * sizeof(struct regmap *), GFP_KERNEL);
	if (array == NULL) {
		dev_err(dev, "Alloc regmap array memory failed\n");

		return -ENOMEM;
	}

	//get regmap struct
	for (i = 0; i < map_count; i++) {
		array[i] = syscon_ipc_node_to_regmap(np, (uint32_t)i);
		if (IS_ERR(array[i])) {
			//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
			dev_err(dev, "Get regmap %d failed, ret is %d", i, (int32_t)PTR_ERR(array[i]));
			kfree(array);
			return -EFAULT;
		}
	}

	index = 0;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	of_property_for_each_u32(np, "iommu-cfgs-ssid", prop, cur_ptr, ssid_reg_offset) {	// parse sid_reg_offset
		if (index >= ssid_num) {
			dev_err(dev, "ssid numbers are less than sid_reg_offset number, please check dts\n");
			kfree(array);
			return -EINVAL;
		}

		ret = regmap_read(array[0], ssid_reg_offset, &val);
		if (ret != 0) {
			dev_err(dev, "read after set failed\n");
			kfree(array);
			return -EFAULT;
		}
		val &= (uint32_t)~(HOBOT_IOMMU_SSID_MASK);	// clr sid field[15:0]
		val |= (HOBOT_IOMMU_SSID_MASK & ssid_array[index]);
		val |= HOBOT_IOMMU_SSID_EN_BIT;

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		ret = regmap_write_bits(array[0], ssid_reg_offset, (uint32_t)GENMASK(20, 0), val);
		if (ret != 0) {
			dev_err(dev, "val %u set failed, offset %u, index %d\n", val, ssid_reg_offset, index);
			kfree(array);
			return -EFAULT;
		}

		dev_info(dev, "%s: write ssid okay, val is 0x%x to reg offset 0x%x, index: %d\n", __func__,
			 val, ssid_reg_offset, index);
		index++;
	}
	kfree(array);

	return ret;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
int32_t hobot_smmu_set_ssid(struct device *dev, struct arm_smmu_master *master)
{
	int32_t ret = 0, ssid_num = 0, i;
	uint32_t same_ssid_flag = 0;
	uint32_t *ssid_array;
	struct device_node *np = NULL;

	if ((dev == NULL) || (master == NULL)) {
		pr_err("%s: invalid paramter dev: %pK, master: %pK\n", __func__, dev, master);
		return -EINVAL;
	}

	np = dev->of_node;
	if (!of_property_read_bool(np, "ssid_enable")) {
		return -ENODEV;
	}

	ssid_num = of_property_count_u32_elems(np, "iommu-cfgs-ssid");
    if (ssid_num < 0) {
        dev_err(dev, "Failed to get iommu-cfgs-ssid property count\n");
        return -EINVAL;
    }

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ssid_array = kzalloc((size_t)ssid_num * sizeof(uint32_t), GFP_KERNEL);
	if (NULL == ssid_array) {
		dev_err(dev, "alloc reserved iova reg array failed\n");
		return -ENOMEM;
	}

	if (0 == of_property_read_u32(np, "iommu_same_ssid", &same_ssid_flag)) {
		dev_info(dev, "use same ssid\n");
		ret = of_property_read_u32(dev->of_node, "iommu_ssid", &ssid_array[0]);
		if (ret < 0) {	// addr[0]: reg base, addr[1]: reg len
			dev_warn(dev, "Miss iommu_sid property\n");
			kfree(ssid_array);
			return -ENODEV;
		}
		for (i = 1; i < ssid_num; i++) {
			ssid_array[i] = ssid_array[0];
		}
	} else {
		ret = of_property_read_u32_array(dev->of_node, "iommu_ssid", ssid_array, (size_t)ssid_num);
		if (ret < 0) {	// addr[0]: reg base, addr[1]: reg len
			dev_warn(dev, "Miss iommu_sid property\n");
			kfree(ssid_array);
			return -ENODEV;
		}
	}

	ret = hobot_smmu_set_ssid_with_regmap(dev, ssid_array, (uint32_t)ssid_num);
	if (ret == -ENODEV) {
		//when ssid register not in sys_reg, use ioremap
		/* parse device sys reg info */
		ret = hobot_smmu_set_ssid_with_ioremap(dev, master, ssid_array, (uint32_t)ssid_num);
		if ((ret < 0) && (ret != -ENODEV)) {
			dev_err(dev, "Set ssid by ioremap failed\n");
			kfree(ssid_array);
			return ret;
		}
	} else if (ret < 0) {
		dev_err(dev, "Set ssid by regmap failed\n");
		kfree(ssid_array);
		return ret;
	} else {
		dev_dbg(dev, "Set ssid by regmap success\n");
	}
	kfree(ssid_array);

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_smmu_set_ssid);

static int32_t hobot_smmu_runtime_probe(struct platform_device *pdev,
					bool rpm_enable, struct arm_smmu_device *smmu)
{
	int32_t ret = 0;
	int32_t i = 0, count = 0;
	struct arm_smmu_pm_info *smmu_pm_info = NULL;
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node;

	count = of_property_count_strings(pdev->dev.of_node, "power-domain-names");
	if (count < 0) {
		dev_err(&pdev->dev, "failed to count power domains with %d\n", count);
		return count;
	}
	dev_info(&pdev->dev, "success to count power domains with %d\n", count);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	smmu_pm_info = (struct arm_smmu_pm_info *)devm_kzalloc(&pdev->dev, sizeof(struct arm_smmu_pm_info) * (size_t)count, GFP_KERNEL);
	if (smmu_pm_info == NULL) {
		dev_err(&pdev->dev, "failed to alloc power domains\n");
		return -ENOMEM;
	}

	for (i = 0; i < count; i++) {
		struct device_node *smmu_pm_device_node;
		struct device *smmu_pm_device;

		ret = of_property_read_string_index(pdev->dev.of_node, "power-domain-names", i, &smmu_pm_info[i].dev_pm_name);
		if (ret != 0) {
			dev_err(&pdev->dev, "failed to read power domain name with %d\n", ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
			goto exit;
		}

		smmu_pm_device_node = of_parse_phandle(np, "smmu-power-domains", i);
		if (smmu_pm_device_node == NULL) {
			dev_err(dev, "Failed to find smmu-power-domains node %d\n", i);
			ret = PTR_ERR(smmu_pm_device_node);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
			goto exit;
		}

		smmu_pm_device = bus_find_device_by_of_node(&platform_bus_type, smmu_pm_device_node);
		of_node_put(smmu_pm_device_node);
		if (smmu_pm_device == NULL) {
			dev_err(dev, "Failed to find smmu_pm device %d\n", i);
			ret = PTR_ERR(smmu_pm_device);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
			goto exit;
		}

		pm_runtime_use_autosuspend(smmu_pm_device);
		pm_runtime_set_autosuspend_delay(smmu_pm_device, 500);
		pm_runtime_set_active(smmu_pm_device);
		if (rpm_enable) {
			pm_runtime_enable(smmu_pm_device);
		} else {
			pm_runtime_disable(smmu_pm_device);
		}
		smmu_pm_info[i].dev_pm = smmu_pm_device;
	}
	smmu->pm_count = count;
	smmu->smmu_pm_info = smmu_pm_info;

	return ret;

exit:
	for (i--; i >= 0; i--) {
		if (rpm_enable)
			pm_runtime_disable(smmu_pm_info[i].dev_pm);
		pm_runtime_set_suspended(smmu_pm_info[i].dev_pm);
	}

	return ret;
}

int32_t hobot_iommu_save_mapping(const struct iommu_domain *domain)
{
	struct arm_smmu_domain *hobot_domain;
	struct arm_smmu_device *smmu;
	int32_t ret = 0;

	if (domain == NULL) {
		pr_err("%s: invalid paramter domain: %pK\n", __func__, domain);
		return -EINVAL;
	}
	hobot_domain = to_smmu_domain(domain);
	smmu = hobot_domain->smmu;

	if (smmu == NULL) {
		(void)pr_err("%s: Invalid smmu device NULL!\n", __func__);
		return -ENODEV;
	}

	//todo: save the smmu register data
	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_iommu_save_mapping);

int32_t hobot_iommu_restore_mapping(const struct iommu_domain *domain)
{
	struct arm_smmu_domain *hobot_domain;
	struct arm_smmu_device *smmu;
	int32_t ret = 0;

	if (domain == NULL) {
		pr_err("%s: invalid paramter domain: %pK\n", __func__, domain);
		return -EINVAL;
	}
	hobot_domain = to_smmu_domain(domain);
	smmu = hobot_domain->smmu;

	if (smmu == NULL) {
		(void)pr_err("%s: Invalid smmu device NULL!\n", __func__);
		return -ENODEV;
	}

	//todo: restore the smmu register data
	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_iommu_restore_mapping);

static int32_t hobot_smmu_clk_get(struct arm_smmu_device *smmu, int32_t *clk_num)
{
	int32_t i = 0, ret = 0, in_clk_num = 0;
	struct clk *smmu_clk;
	struct device *dev;

	dev = smmu->dev;
	for (i = 0; i < (int32_t)HOBOT_SMMU_CLK_NUM; i++) {
		smmu_clk = devm_clk_get(dev, smmu_clk_name[i]);
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		if (IS_ERR(smmu_clk)) {
			dev_warn(dev, "%s: miss clk:%s\n", __func__, smmu_clk_name[i]);
		} else {
			if (in_clk_num >= HOBOT_SMMU_CLK_MAX_NUM) {
				dev_err(dev, "smmu clk over, please check dts\n");
				ret = -EINVAL;
				return ret;
			}
			dev_info(dev, "%s: get clk:%s\n", __func__, smmu_clk_name[i]);
			smmu->smmu_clk[in_clk_num] = smmu_clk;
			in_clk_num++;
		}
	}
	*clk_num = in_clk_num;

	return ret;
}

static int32_t hobot_smmu_clk_init(struct arm_smmu_device *smmu, int32_t clk_num)
{
	int32_t ret = 0, i = 0;
	struct device *dev;

	dev = smmu->dev;
	if (clk_num > 0) {
		for (i = 0; i < clk_num; i++) {
			ret = clk_prepare_enable(smmu->smmu_clk[i]);
			if (ret < 0) {
				dev_err(dev, "clk_prepare_enable failed\n");
				for (int32_t j = 0; j < i; j++) {
					clk_disable_unprepare(smmu->smmu_clk[i]);
				}
				return ret;
			}
		}
	}

	return ret;
}

static int32_t hobot_smmu_pm_deinit(struct arm_smmu_device *smmu, bool rpm_enable)
{
	int32_t i = 0, ret = 0;

	if (smmu->pm_flag != 0U) {
		for (i = 0; i < smmu->pm_count; i++) {
			struct device *smmu_pm_device;

			smmu_pm_device = smmu->smmu_pm_info[i].dev_pm;
			if (rpm_enable)
				pm_runtime_disable(smmu_pm_device);
			pm_runtime_set_suspended(smmu_pm_device);
			(void)pm_runtime_put_sync(smmu_pm_device);
		}
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_smmu_pm_clk_init(struct platform_device *pdev, struct arm_smmu_device *smmu, bool rpm_enable)
{
	uint32_t pm_flag = 0, clk_flag = 0;
	int32_t ret = 0;
	struct device *dev;
	int32_t clk_num = 0, i = 0;

	if ((smmu == NULL) || (pdev == NULL)) {
		pr_err("%s: invalid param, pdev: %pK, smmu :%pK\n", __func__, pdev, smmu);
		return -EINVAL;
	}

	dev = smmu->dev;
	if (of_property_read_u32(dev->of_node, "pm_ctrl", &pm_flag)) {
		dev_err(dev, "missing pm_ctrl property\n");
		return -EINVAL;
	}

	if (of_property_read_u32(dev->of_node, "clk_ctrl", &clk_flag)) {
		dev_err(dev, "missing clk_ctrl property\n");
		return -EINVAL;
	}

	if (pm_flag != 0U) {
		ret = hobot_smmu_runtime_probe(pdev, rpm_enable, smmu);
		if (ret == -EPROBE_DEFER) {
			return ret;
		} else if (ret < 0) {
			dev_err(dev, "failed to init pm runtime\n");
			return ret;
		} else {
			//continue
			;
		}

		for (i = 0; i < smmu->pm_count; i++) {
			(void)pm_runtime_get_sync(smmu->smmu_pm_info[i].dev_pm);
		}
	}

	if (clk_flag != 0U) {
		ret = hobot_smmu_clk_get(smmu, &clk_num);
		if (ret < 0) {
			dev_err(dev, "get smmu clk info failed\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
			goto err_pm_free;
		}

		ret = hobot_smmu_clk_init(smmu, clk_num);
		if (ret < 0) {
			dev_err(dev, "get smmu clk info failed\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
			goto err_pm_free;
		}
	}
	smmu->pm_flag = pm_flag;
	smmu->clk_flag = clk_flag;

	return ret;

err_pm_free:
	(void)hobot_smmu_pm_deinit(smmu, rpm_enable);

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_smmu_pm_clk_init);

int32_t hobot_smmu_pm_clk_deinit(struct arm_smmu_device *smmu, bool rpm_enable)
{
	int32_t i = 0;

	if (smmu == NULL) {
		pr_err("%s: invalid param smmu :%pK\n", __func__, smmu);
		return -EINVAL;
	}

	if (smmu->clk_flag != 0U) {
		for (i = 0; i < HOBOT_SMMU_CLK_MAX_NUM; i++) {
			if (smmu->smmu_clk[i] == NULL) {
				break;
			}
			clk_disable_unprepare(smmu->smmu_clk[i]);
		}
	}

	(void)hobot_smmu_pm_deinit(smmu, rpm_enable);

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_smmu_pm_clk_deinit);

int32_t hobot_iommu_runtime_suspend(struct device *dev)
{
	int32_t i = 0;
	struct arm_smmu_device *smmu;

	if (dev == NULL) {
		dev_err(dev, "%s : invalid paramter\n", __func__);
		return -ENODEV;
	}
	dev_info(dev, "in hobot_iommu_runtime_suspend\n");

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	smmu = dev_get_drvdata(dev);
	if (smmu == NULL) {
		dev_err(dev, "Smmu device data get failed\n");
		return -EINVAL;
	}

	if (smmu->clk_flag != 0U) {
		for (i = 0; i < HOBOT_SMMU_CLK_MAX_NUM; i++) {
			if (smmu->smmu_clk[i] == NULL) {
				break;
			}
			clk_disable_unprepare(smmu->smmu_clk[i]);
		}
	}

	if (smmu->pm_flag != 0U) {
		for (i = 0; i < smmu->pm_count; i++) {
			(void)pm_runtime_put_sync(smmu->smmu_pm_info[i].dev_pm);
		}
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_iommu_runtime_suspend);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_iommu_runtime_resume(struct device *dev)
{
	struct arm_smmu_device *smmu;
	int32_t i = 0, ret = 0, j = 0;

	if (dev == NULL) {
		dev_err(dev, "%s : invalid paramter\n", __func__);
		return -ENODEV;
	}
	dev_info(dev, "hobot_iommu_runtime_resume\n");

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	smmu = dev_get_drvdata(dev);
	if (smmu == NULL) {
		dev_err(dev, "Smmu device data get failed\n");
		return -EINVAL;
	}

	if (smmu->pm_flag != 0U) {
		for (i = 0; i < smmu->pm_count; i++) {
			(void)pm_runtime_get_sync(smmu->smmu_pm_info[i].dev_pm);
		}
	}

	if (smmu->clk_flag != 0U) {
		for (i = 0; i < HOBOT_SMMU_CLK_MAX_NUM; i++) {
			if (smmu->smmu_clk[i] == NULL) {
				break;
			}
			ret = clk_prepare_enable(smmu->smmu_clk[i]);
			if (ret < 0) {
				dev_err(dev, "clk_prepare_enable failed\n");
				for (j = 0; j < i; j++) {
					clk_disable_unprepare(smmu->smmu_clk[j]);
				}
				for (j = 0; j < smmu->pm_count; j++) {
					(void)pm_runtime_put_sync(smmu->smmu_pm_info[j].dev_pm);
				}
				return ret;
			}
		}
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_iommu_runtime_resume);

int32_t hobot_iommu_suspend(struct device *dev)
{
	struct arm_smmu_device *smmu;
	int32_t i = 0;

	if (dev == NULL) {
		dev_err(dev, "%s : invalid paramter\n", __func__);
		return -ENODEV;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	smmu = dev_get_drvdata(dev);
	if (smmu == NULL) {
		dev_err(dev, "Smmu device data get failed\n");
		return -EINVAL;
	}

	if (smmu->clk_flag != 0U) {
		for (i = 0; i < HOBOT_SMMU_CLK_MAX_NUM; i++) {
			if (smmu->smmu_clk[i] == NULL) {
				break;
			}
			clk_disable_unprepare(smmu->smmu_clk[i]);
		}
	}

	if (smmu->pm_flag != 0U) {
		for (i = 0; i < smmu->pm_count; i++) {
			(void)pm_runtime_put_sync(smmu->smmu_pm_info[i].dev_pm);
		}
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_iommu_suspend);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_iommu_resume(struct device *dev)
{
	struct arm_smmu_device *smmu;
	int32_t ret = 0, i = 0, j = 0;

	if (dev == NULL) {
		dev_err(dev, "%s : invalid paramter\n", __func__);
		return -ENODEV;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	smmu = dev_get_drvdata(dev);
	if (smmu == NULL) {
		dev_err(dev, "Smmu device data get failed\n");
		return -EINVAL;
	}

	if (smmu->pm_flag != 0U) {
		for (i = 0; i < smmu->pm_count; i++) {
			(void)pm_runtime_get_sync(smmu->smmu_pm_info[i].dev_pm);
		}
	}

	if (smmu->clk_flag != 0U) {
		for (i = 0; i < HOBOT_SMMU_CLK_MAX_NUM; i++) {
			if (smmu->smmu_clk[i] == NULL) {
				break;
			}
			ret = clk_prepare_enable(smmu->smmu_clk[i]);
			if (ret < 0) {
				dev_err(dev, "clk_prepare_enable failed\n");
				for (j = 0; j < i; j++) {
					clk_disable_unprepare(smmu->smmu_clk[j]);
				}
				for (j = 0; j < smmu->pm_count; j++) {
					(void)pm_runtime_put_sync(smmu->smmu_pm_info[j].dev_pm);
				}
				return ret;
			}
		}
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_iommu_resume);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_iommu_debug_show(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct arm_smmu_device *smmu = (struct arm_smmu_device *)s->private;
	struct rb_node *n = NULL;

	seq_puts(s, "-------------------------------------------------------------------------\n");
	seq_printf(s, "%-32s: %-32s\n", "SMMU", dev_name(smmu->dev));
	seq_puts(s, "-------------------------------------------------------------------------\n");

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	mutex_lock(&smmu->streams_mutex);
	for (n = rb_first(&smmu->streams); n != NULL; n = rb_next(n)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		struct arm_smmu_stream *streams = rb_entry(n, struct arm_smmu_stream, node);

		if (streams == NULL) {
			dev_err(smmu->dev, "the streams in streams rbtree is null\n");
			break;
		}
		seq_puts(s, "-------------------------------------------------------------------------\n");
		seq_printf(s, "%-32s: %-32s, sid: %-32d\n", "Master", (streams->master != NULL) ?
			   dev_name(streams->master->dev) : "NULL", streams->id);

		if (streams->master != NULL) {
			struct arm_smmu_master *master = streams->master;
			seq_printf(s, "%-32s: %-32d\n", "Master Sid", streams->id);
			seq_printf(s, "%-32s: 0x%-32x\n", "stream num", master->num_streams);
			seq_printf(s, "%-32s: 0x%-32llx\n", "L1 CD table base", master->domain->s1_cfg.cdcfg.cdtab_dma);
			//seq_printf(s, "%-32s: 0x%-32llx\n", "L2 CD table base", master->domain->s1_cfg.cdcfg.l1_desc->l2ptr_dma);
			seq_printf(s, "%-32s: 0x%-32llx\n", "Page table base", master->domain->s1_cfg.cd.ttbr);
			seq_puts(s, "-------------------------------------------------------------------------\n");
		} else {
			dev_err(smmu->dev, "the master in streams is null\n");
			break;
		}
	}
	mutex_unlock(&smmu->streams_mutex);

	seq_puts(s, "\n-------------------------------------------------------------------------\n");
	seq_puts(s, "SMMU device information:\n\n");
	seq_printf(s, "%-32s: 0x%-32llx\n", "cmdq base addr", smmu->cmdq.q.base_dma);
	seq_printf(s, "%-32s: 0x%-32llx\n", "eventq base addr", smmu->evtq.q.base_dma);
	seq_printf(s, "%-32s: 0x%-32lx\n", "pgsize_bitmap", smmu->pgsize_bitmap);
	seq_printf(s, "%-32s: 0x%-32llx\n", "STE base addr", smmu->strtab_cfg.strtab_dma);

	seq_puts(s, "-------------------------------------------------------------------------\n");

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_iommu_debug_show);

int32_t hobot_smmu_devname_print_by_sid(struct arm_smmu_device *smmu, uint32_t dev_sid)
{
	struct rb_node *n = NULL;

	if (smmu == NULL) {
		pr_info("invalid parameter, smmu: %pK\n", smmu);
		return -EINVAL;
	}

	mutex_lock(&smmu->streams_mutex);
	n = smmu->streams.rb_node;
	while (n != NULL) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		struct arm_smmu_stream *entry = rb_entry(n, struct arm_smmu_stream, node);

		if (dev_sid < entry->id) {
			n = n->rb_left;
		} else if (dev_sid > entry->id) {
			n = n->rb_right;
		} else {
			dev_info(smmu->dev, "sid: %d, devname: %s\n", dev_sid, dev_name(entry->master->dev));
			mutex_unlock(&smmu->streams_mutex);
			return 0;
		}
	}
	dev_err(smmu->dev, "sid: %d, not in rbtree\n", dev_sid);
	mutex_unlock(&smmu->streams_mutex);
	return -EINVAL;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_smmu_devname_print_by_sid);

int32_t hobot_smmu_bypass_sid_get(struct arm_smmu_device *smmu)
{
	int32_t element_count = 0, bypass_sid_cnt = 0;

	smmu->bypass_cfg = NULL;
	smmu->bypass_sid_cnts = 0;
	element_count = of_property_count_u32_elems(smmu->dev->of_node, "bypass_sid_config");
	if (element_count < 0) {
		dev_dbg(smmu->dev, "there is no bypass sid config in dts\n");
		return 0;
	}

	bypass_sid_cnt = element_count / 2;
	smmu->bypass_cfg = devm_kzalloc(smmu->dev, sizeof(struct arm_smmu_bypass_cfg) * (size_t)bypass_sid_cnt, GFP_KERNEL);
	if (smmu->bypass_cfg == NULL) {
		dev_err(smmu->dev, "failed to alloc bypass_cfg\n");
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	if (of_property_read_u32_array(smmu->dev->of_node, "bypass_sid_config", (uint32_t *)smmu->bypass_cfg, element_count)) {
		dev_err(smmu->dev, "Failed to get bypass_sid_config info\n");
		kfree(smmu->bypass_cfg);
		smmu->bypass_cfg = NULL;
		return -ENODEV;
	}
	smmu->bypass_sid_cnts = bypass_sid_cnt;

	for (int32_t i = 0; i < smmu->bypass_sid_cnts; i++) {
		dev_info(smmu->dev, "bypass sid:%d, config:%d\n", smmu->bypass_cfg[i].sid, smmu->bypass_cfg[i].config_attr);
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_smmu_bypass_sid_get);

int32_t hobot_smmu_dma_mask_set(struct device *dev)
{
	int32_t ret = 0;
	uint32_t dma_mask_bit = 0U;

	if (!of_property_read_bool(dev->of_node, "dma_mask_set"))
		return 0;

	if (of_property_read_u32(dev->of_node, "dma_mask_set", &dma_mask_bit)) {
		dev_err(dev, "Get dma_mask_set property failed\n");
		return -ENODEV;
	}
	dev_info(dev, "dma_mask_bit:%d\n", dma_mask_bit);

	ret = dma_set_mask_and_coherent(dev, DMA_BIT_MASK(dma_mask_bit));
	if (ret != 0) {
		dev_err(dev, "Using %d bit DMA maske failed\n", dma_mask_bit);
		return ret;
	}
	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL_GPL(hobot_smmu_dma_mask_set);
