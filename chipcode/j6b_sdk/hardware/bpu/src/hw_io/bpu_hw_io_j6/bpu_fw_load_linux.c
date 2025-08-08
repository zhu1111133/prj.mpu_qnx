/**
 * @file bpu_fw_load_linux.c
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

#include "../../bpu_core_hp.h"
#include "bpu_hw_io.h"
#include "bpu_fw_load.h"
#include "bpu_sysreg_reg.h"
#include <linux/firmware.h>

#define DIAG_ID	210

#define MIN_FW_RANGE_SIZE   (0x3000000U)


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
int32_t load_fw_to_core(bpu_core_hw_inst_t *core_inst, struct bpu_core *core,
	struct bpu_core_hp *core_hp)
{
	int32_t ret;
	uint32_t split_pos = MIN_FW_RANGE_SIZE;
	uint32_t hyp_awmmuid;
	struct bpu_core_mem *fw_mem = &core_inst->fw_mem;
	void *fw_mem_addr;
	struct device *dev = core->osdev.dev;
	const struct firmware *fw_apm;
	const struct firmware *fw_spu;

	ret = request_firmware(&fw_apm, "bpu_apm.bin", dev);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core, "Unable open bpu apm fw(%d)\n", ret);
		return ret;
	}

	ret = request_firmware(&fw_spu, "bpu_spu.bin", dev);
	if (ret < 0) {
		release_firmware(fw_apm);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core, "Unable open bpu spu fw(%d)\n", ret);
		return ret;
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

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	fw_mem_addr = osal_iomap(fw_mem->phy_addr, fw_mem->size);
	if (fw_mem_addr == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core, "map fw addr 0x%llx(0x%lx) fail\n",
						fw_mem->phy_addr, fw_mem->size);
		release_firmware(fw_spu);
		release_firmware(fw_apm);

		return -ENOMEM;
	}

	bc_rst_assert(core_hp);

	//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS] ## violation reason SYSSW_V_21.15_01
	memcpy(fw_mem_addr, fw_apm->data, fw_apm->size);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS] ## violation reason SYSSW_V_21.15_01
	memcpy(fw_mem_addr + split_pos, fw_spu->data, fw_spu->size);

	osal_iounmap(fw_mem_addr);

	release_firmware(fw_spu);
	release_firmware(fw_apm);

	setup_fw_addr(core_inst, core_hp, split_pos);

	bc_reg_init(core_hp);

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

	bc_rst_deassert(core_hp);

	return 0;
}

