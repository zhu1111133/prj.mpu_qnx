/**
 * @file bpu_fw_load.c
 *
 * @NO{S04E02C03U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#define pr_fmt(fmt) "bpu-core: hw-io: " fmt
#ifdef __linux__
#include <linux/types.h>
#include <linux/delay.h>
#include <linux/firmware.h>
#endif
#include "../../bpu_core_hp.h"
#include "bpu_hw_io.h"
#include "bpu_sysreg_reg.h"


#define DIAG_ID	210

#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define MIN_FW_RANGE_SIZE   (0x3000000U)
#else
#define MIN_FW_RANGE_SIZE   (0x2A00000U)
#endif

#ifdef __QNX__
static int32_t load_file_to_addr(const char *filep, void *addr)
{
	int fd;
	char buffer[1024];
	ssize_t read_bytes, file_size = 0;
	struct stat f_stat;

	if (stat(filep, &f_stat) != 0) {
		bpu_pr_err("%s stat error! %s\n", filep, strerror(errno));
		return -1;
	}

	fd = open(filep, O_RDONLY);
	if (fd < 0) {
		bpu_pr_err("Failed to open firmware file.\n");
		return -1;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	char *ddr_write_ptr = (char *)addr;
	while ((read_bytes = read(fd, buffer, sizeof(buffer))) > 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		memcpy(ddr_write_ptr, buffer, read_bytes);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		ddr_write_ptr += read_bytes;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		file_size += read_bytes;
	}
	if (file_size == f_stat.st_size) {
		osal_pr_info("firmware %s read ok!\n", filep);
	}
	if (read_bytes < 0 || file_size < 0 ) {
		bpu_pr_err("Failed to read firmware file.\n");
		close(fd);
		return -1;
	}

	close(fd);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	return (int32_t)file_size;
}
#endif

/**
 * @brief setup bpu firmware load addr
 *
 * @param[in] core_inst: bpu core instance struct pointer
 * @param[in] core_hp: bpu core struct pointer
 * @param[in] split_pos: address split position
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef __linux__
static void setup_fw_addr(bpu_core_hw_inst_t *core_inst, struct bpu_core_hp *core_hp, uint32_t split_pos)
#else
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void setup_fw_addr(bpu_core_hw_inst_t *core_inst, struct bpu_core_hp *core_hp, uint32_t split_pos)
#endif
{

	struct bpu_core_mem *fw_mem = &core_inst->fw_mem;
	uint64_t fw_load_start;

#ifdef __linux__
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	if ((core_hp->dev->iommu != NULL) && (((struct bpu_core *)(core_inst->host))->use_iommu == 0u)) {
		if ((fw_mem->phy_addr >> 36u) > 0u) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
			bpu_dev_err((struct bpu_core *)(core_inst->host), "BPU HP disable iommu, but bpu can't support >36bit phy addr[0x%llx]\n", fw_mem->phy_addr);
		}
		if (fw_mem->os_iova_addr != fw_mem->phy_addr) {
			osal_pr_info("BPU HP Disable iommu, need build bpu fw start range[0x%llx, 0x%lx]\n", fw_mem->phy_addr, fw_mem->size);
		}
		fw_load_start = fw_mem->phy_addr;
	} else {
		fw_load_start = fw_mem->os_iova_addr;
	}
#else
	fw_load_start = fw_mem->phy_addr;
#endif

	/* APM Addr LO */
	bpu_core_hp_writel(core_hp, bpu_lower32(fw_load_start), REG_BPU_SYS_REG_APM_BOOTADDR_LO);
	/* APM Addr HI */
	bpu_core_hp_writel(core_hp, bpu_upper32(fw_load_start), REG_BPU_SYS_REG_APM_BOOTADDR_HI);
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	/* SPU Addr LO */
	bpu_core_hp_writel(core_hp, bpu_lower32(fw_load_start + split_pos), REG_BPU_SYS_REG_SPU_BOOTADDR_LO);
	/* SPU Addr HI */
	bpu_core_hp_writel(core_hp, bpu_upper32(fw_load_start + split_pos), REG_BPU_SYS_REG_SPU_BOOTADDR_HI);
#endif
}

/**
 * @brief bpu core reg init
 *
 * @param[in] core_hp: bpu core hyper struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bc_reg_init(struct bpu_core_hp *core_hp)
{
	uint32_t tmp_val;

	/* clear dummy */
	bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_DUMMY0);
	bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_DUMMY1);
	bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_DUMMY2);
	bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_DUMMY3);
	bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_DUMMY4);
	bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_DUMMY5);

	/* top noc reset */
	if ((core_hp->arch_magic >> 16u) != 0x3047u) {
		tmp_val = 0x80u;
	} else {
		tmp_val = 0x8u;
	}
	bpu_core_hp_writel(core_hp, 0x42335541, 0x1FFCU);
	bpu_core_hp_writel(core_hp, tmp_val, 0x1038U);
	bpu_core_hp_writel(core_hp, tmp_val, 0x1014U);
	bpu_core_hp_writel(core_hp, tmp_val, 0x1034U);

	bpu_core_hp_writel(core_hp, 0x42335541, REG_BPU_SYS_REG_PASSWORD);
	bpu_core_hp_writel(core_hp, 0x3f, REG_BPU_SYS_REG_FUSA_CTRL);
	bpu_core_hp_writel(core_hp, 0x1f, REG_BPU_SYS_REG_APM_SPU_FUSA_CTRL);
	bpu_core_hp_writel(core_hp, 0, REG_BPU_SYS_REG_PASSWORD);

	/* extra bpu log, default off */
	// bpu_core_hp_writel(core_hp, 0x9C000000, REG_BPU_SYS_REG_DUMMY1);
	// bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_DUMMY2);
	// bpu_core_hp_writel(core_hp, 0x100000, REG_BPU_SYS_REG_DUMMY3);
}

/**
 * @brief bpu core reset assert
 *
 * @param[in] core_hp: bpu core hyper struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bc_rst_assert(struct bpu_core_hp *core_hp)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	bpu_core_hp_writel(core_hp, 0x42335541, REG_BPU_CTRL_PASSWORD);
	bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_CLK0_EN_UNSET);
	bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_CLK1_EN_UNSET);
	bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_RST0_EN_UNSET);
	bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_RST1_EN_UNSET);
	bpu_core_hp_writel(core_hp, 0, REG_BPU_CTRL_PASSWORD);
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	bpu_core_hp_writel(core_hp, 0x42335541, REG_BPU_CTRL_PASSWORD);
	bpu_core_hp_writel(core_hp, 0x1FFFFFFF, REG_BPU_CTRL_CLK0_EN_UNSET);
	bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_CLK1_EN_UNSET);
	bpu_core_hp_writel(core_hp, 0x1FFFFFFF, REG_BPU_CTRL_RST0_EN_UNSET);
	bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_RST1_EN_UNSET);
	bpu_core_hp_writel(core_hp, 0, REG_BPU_CTRL_PASSWORD);
#endif

	bpu_core_hp_writel(core_hp, APM_SPU_RESETN_UNSET, REG_BPU_SYS_REG_APM_SPU_RESETN);
	osal_mdelay(1);
	bpu_core_hp_writel(core_hp, APM_SPU_RESETN_SET, REG_BPU_SYS_REG_APM_SPU_RESETN);
}

/**
 * @brief bpu core reset deassert
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] core_hp: bpu core hyper struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bc_rst_deassert(struct bpu_core *core, struct bpu_core_hp *core_hp)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	bpu_core_hp_writel(core_hp, 0x42335541, REG_BPU_CTRL_PASSWORD);
	bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_RST0_EN_SET);
	bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_RST1_EN_SET);
	bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_CLK0_EN_SET);
	bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_CLK1_EN_SET);
	bpu_core_hp_writel(core_hp, 0, REG_BPU_CTRL_PASSWORD);
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	bpu_core_hp_writel(core_hp, 0x42335541, REG_BPU_CTRL_PASSWORD);
	bpu_core_hp_writel(core_hp, 0x1FFFFFFF, REG_BPU_CTRL_RST0_EN_SET);
	bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_RST1_EN_SET);
	bpu_core_hp_writel(core_hp, 0x1FFFFFFF, REG_BPU_CTRL_CLK0_EN_SET);
	bpu_core_hp_writel(core_hp, 0xFFFFFFFF, REG_BPU_CTRL_CLK1_EN_SET);
	bpu_core_hp_writel(core_hp, 0, REG_BPU_CTRL_PASSWORD);
#endif

#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	osal_mdelay(1);
	if (core->host->extra_ops != NULL) {
		if (core->host->extra_ops->addition != NULL) {
			core->host->extra_ops->addition(core->stl_dev, 0u);
		}
	}
#endif

	bpu_core_hp_writel(core_hp, APM_SPU_RESETN_UNSET, REG_BPU_SYS_REG_APM_SPU_RESETN);
	osal_mdelay(1);
	bpu_core_hp_writel(core_hp, APM_SPU_CLK_ENA_SET, REG_BPU_SYS_REG_APM_SPU_CLK_ENA);
}
/**
 * @brief load bpu firmware to core
 *
 * @param[in] core_inst: bpu core instance struct pointer
 * @param[in] core: bpu core struct pointer
 * @param[in] core_hp: bpu core hyper struct pointer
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
static int32_t load_fw_to_core(bpu_core_hw_inst_t *core_inst, struct bpu_core *core,
	struct bpu_core_hp *core_hp)
{
	uint32_t split_pos = MIN_FW_RANGE_SIZE;
	struct bpu_core_mem *fw_mem = &core_inst->fw_mem;
	void *fw_mem_addr;
#ifdef __QNX__
	int32_t apm_size;
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	int32_t spu_size;
	uint32_t hyp_awmmuid;
	int32_t ret;
#endif
#else
	uint32_t hyp_awmmuid;
	int32_t ret;
	struct device *dev = core->dev;
	const struct firmware *fw_apm;
	const struct firmware *fw_spu;
	char fw_apm_name[32] = {0};
	char fw_spu_name[32] = {0};

	ret = request_firmware(&fw_apm, "bpu_apm.bin", dev);
	if (ret < 0) {
		snprintf(fw_apm_name, 32, "bpu_apm%u.bin", core_hp->bc_id);
		ret = request_firmware(&fw_apm, fw_apm_name, dev);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
			bpu_dev_err(core, "Unable open bpu apm fw(%d)\n", ret);
			return ret;
		}
	}

	ret = request_firmware(&fw_spu, "bpu_spu.bin", dev);
	if (ret < 0) {
		snprintf(fw_spu_name, 32, "bpu_spu%u.bin", core_hp->bc_id);
		ret = request_firmware(&fw_spu, fw_spu_name, dev);
		if (ret < 0) {
			release_firmware(fw_apm);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
			bpu_dev_err(core, "Unable open bpu spu fw(%d)\n", ret);
			return ret;
		}
	}

	if ((fw_apm->size > MIN_FW_RANGE_SIZE) || (fw_spu->size > MIN_FW_RANGE_SIZE)) {
		if (fw_apm->size / MIN_FW_RANGE_SIZE > 0u) {
			split_pos = MIN_FW_RANGE_SIZE * ((uint32_t)fw_apm->size / MIN_FW_RANGE_SIZE);
		}

		if (split_pos + fw_spu->size > fw_mem->size) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
			bpu_dev_err(core, "BPU firmware range size to small[0x%llx], need >=[0x%llx]\n",
						fw_mem->size, split_pos + fw_spu->size);
			release_firmware(fw_spu);
			release_firmware(fw_apm);

			return -ENOMEM;
		}
	}
#endif
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	fw_mem_addr = osal_iomap(fw_mem->phy_addr, fw_mem->size);
	if (fw_mem_addr == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core, "map fw addr 0x%llx(0x%lx) fail\n",
						fw_mem->phy_addr, fw_mem->size);
#ifdef __linux__
		release_firmware(fw_spu);
		release_firmware(fw_apm);
#endif
		return -ENOMEM;
	}
	memset_io(fw_mem_addr, 0, fw_mem->size);
	bc_rst_assert(core_hp);

#ifdef __linux__
	//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS] ## violation reason SYSSW_V_21.15_01
	memcpy(fw_mem_addr, fw_apm->data, fw_apm->size);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS] ## violation reason SYSSW_V_21.15_01
	memcpy(fw_mem_addr + split_pos, fw_spu->data, fw_spu->size);
#else
	apm_size = load_file_to_addr("/system/lib/firmware/bpu_apm.bin", fw_mem_addr);
	if (apm_size < 0) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core, "Unable open bpu apm fw(%d)\n", apm_size);
		return apm_size;
	}
	if ((uint32_t)apm_size > MIN_FW_RANGE_SIZE) {
		if ((uint32_t)apm_size / MIN_FW_RANGE_SIZE > 0u) {
			split_pos = MIN_FW_RANGE_SIZE * ((uint32_t)apm_size / MIN_FW_RANGE_SIZE);
		}
	}
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
	spu_size = load_file_to_addr("/system/lib/firmware/bpu_spu.bin", fw_mem_addr + split_pos);
	if (spu_size < 0) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core, "Unable open bpu spu fw(%d)\n", spu_size);
		return spu_size;
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if ((size_t)((int32_t)split_pos + spu_size) > fw_mem->size) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core, "BPU firmware range size to small[0x%llx], need >=[0x%llx]\n",
					fw_mem->size, split_pos + (uint32_t)spu_size);
		return -ENOMEM;
	}
#endif
#endif

	osal_iounmap(fw_mem_addr);

#ifdef __linux__
	release_firmware(fw_spu);
	release_firmware(fw_apm);
#endif
	setup_fw_addr(core_inst, core_hp, split_pos);

	bc_reg_init(core_hp);

#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	ret = bpu_core_hp_config_smmu_sid(core);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core, "BPU firmware Config HP sid failed(%d)\n", ret);
		return ret;
	}

	hyp_awmmuid = bpu_core_hp_readl(core_hp, REG_BPU_SYS_REG_HYP_AWMMUID);
	bpu_core_hp_writel(core_hp, 0x42335541, 0xFFCU);
	bpu_core_hp_writel(core_hp, hyp_awmmuid, 0x220u);
	bpu_core_hp_writel(core_hp, hyp_awmmuid, 0x224u);
	bpu_core_hp_writel(core_hp, hyp_awmmuid, 0x228u);
	bpu_core_hp_writel(core_hp, hyp_awmmuid, 0x22Cu);
	bpu_core_hp_writel(core_hp, 0x0, 0xFFCU);
#endif

	bc_rst_deassert(core, core_hp);

	return 0;
}

/**
 * @brief check bpu firmware memory
 *
 * @param[in] core_inst: bpu core instance struct pointer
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
static int32_t fw_mem_check(bpu_core_hw_inst_t *core_inst, struct bpu_core *core)
{
	size_t required_size;
	struct bpu_core_mem *fw_mem = &core_inst->fw_mem;

	if ((fw_mem->phy_addr == 0u) || (fw_mem->size == 0u)) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core, "No valid memory for bpu firmware 0x%lx 0x%lx\n",
						fw_mem->phy_addr, fw_mem->size);
		return -1;
	}

#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	required_size = MIN_FW_RANGE_SIZE * 2U;
#else
	required_size = MIN_FW_RANGE_SIZE;
#endif

	if (fw_mem->size < required_size) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core, "BPU firmware range size to small[0x%llx], need >=[0x%llx]\n",
					fw_mem->size, required_size);
		return -1;
	}

	return 0;
}

/**
 * @brief start to load firmware
 *
 * @param[in] core_inst: bpu core instance struct pointer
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
int32_t bpu_load_fw(bpu_core_hw_inst_t *core_inst)
{
	int32_t ret;
	struct bpu_core *core;
	struct bpu_core_hp *core_hp;

	if (core_inst == NULL) {
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core = (struct bpu_core *)core_inst->host;
	if (core == NULL) {
		return -EINVAL;
	}

	/* check core_hp and sys base */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;
	if (core_hp == NULL) {
		return -EINVAL;
	}
	if (core_hp->base == NULL) {
		return -EINVAL;
	}

	ret = fw_mem_check(core_inst, core);
	if (ret != 0) {
		return -ENOMEM;
	}

	/* load firmware to core */
	ret = load_fw_to_core(core_inst, core, core_hp);
	if (ret != 0) {
		return ret;
	}

	return 0;
}
