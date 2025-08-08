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

#include "bpu_core_hp.h"
#include "bpu_hw_io.h"
#include "bpu_fw_load.h"
#include "bpu_sysreg_reg.h"

#define DIAG_ID	210

#define MIN_FW_RANGE_SIZE   (0x3000000U)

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
void setup_fw_addr(bpu_core_hw_inst_t *core_inst, struct bpu_core_hp *core_hp, uint32_t split_pos)
{
	struct bpu_core_mem *fw_mem = &core_inst->fw_mem;

	/* APM Addr LO */
	bpu_core_hp_writel(core_hp, bpu_lower32(fw_mem->phy_addr), REG_BPU_SYS_REG_APM_BOOTADDR_LO);
	/* APM Addr HI */
	bpu_core_hp_writel(core_hp, bpu_upper32(fw_mem->phy_addr), REG_BPU_SYS_REG_APM_BOOTADDR_HI);
	/* SPU Addr LO */
	bpu_core_hp_writel(core_hp, bpu_lower32(fw_mem->phy_addr + split_pos), REG_BPU_SYS_REG_SPU_BOOTADDR_LO);
	/* SPU Addr HI */
	bpu_core_hp_writel(core_hp, bpu_upper32(fw_mem->phy_addr + split_pos), REG_BPU_SYS_REG_SPU_BOOTADDR_HI);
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
void bc_reg_init(struct bpu_core_hp *core_hp)
{
	/* clear dummy */
	bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_DUMMY0);
	bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_DUMMY1);
	bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_DUMMY2);
	bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_DUMMY3);
	bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_DUMMY4);
	bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_DUMMY5);

	/*
	writel(0x200000, (void *)(sys_base + REG_BPU_SYS_REG_DUMMY1));
	writel(0x4, (void *)(sys_base + REG_BPU_SYS_REG_DUMMY2));
	writel(0x100000, (void *)(sys_base + REG_BPU_SYS_REG_DUMMY3));
	*/
	bpu_core_hp_writel(core_hp, 0x42335541, 0x1FFCU);
	bpu_core_hp_writel(core_hp, 0x8, 0x1038U);
	bpu_core_hp_writel(core_hp, 0x8, 0x1014U);
	bpu_core_hp_writel(core_hp, 0x8, 0x1034U);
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
void bc_rst_assert(struct bpu_core_hp *core_hp)
{
	bpu_core_hp_writel(core_hp, 0x3, REG_BPU_SYS_REG_APM_SPU_RESETN);
	osal_mdelay(1);
	bpu_core_hp_writel(core_hp, 0x0, REG_BPU_SYS_REG_APM_SPU_RESETN);
}

/**
 * @brief bpu core reset deassert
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
void bc_rst_deassert(struct bpu_core_hp *core_hp)
{
	bpu_core_hp_writel(core_hp, 0x3, REG_BPU_SYS_REG_APM_SPU_RESETN);
	osal_mdelay(1);
	bpu_core_hp_writel(core_hp, 0x3, REG_BPU_SYS_REG_APM_SPU_CLK_ENA);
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
	struct bpu_core_mem *fw_mem = &core_inst->fw_mem;

	if ((fw_mem->phy_addr == 0u) || (fw_mem->size == 0u)) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core, "No valid memory for bpu firmware 0x%lx 0x%x\n",
						fw_mem->phy_addr, fw_mem->size);
		return -1;
	}

	if (fw_mem->size < MIN_FW_RANGE_SIZE * 2u) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core, "BPU firmware range size to small[0x%llx], need >=[0x%llx]\n",
					fw_mem->size, MIN_FW_RANGE_SIZE * 2u);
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
		bpu_pr_err("core_inst is null");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core = (struct bpu_core *)core_inst->host;
	if (core == NULL) {
		bpu_pr_err("core is null");
		return -EINVAL;
	}

	/* check core_hp and sys base */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core_hp = (struct bpu_core_hp *)core->hyper;
    if (core_hp == NULL) {
		bpu_pr_err("core_hp is null");
        return -EINVAL;
    }
	if (core_hp->base == NULL) {
		bpu_pr_err("core_hp->base is null");
		return -EINVAL;
	}

	ret = fw_mem_check(core_inst, core);
	if (ret != 0) {
		bpu_pr_err("fw_mem_check failed");
		return -ENOMEM;
	}

	/* load firmware to core */
	ret = load_fw_to_core(core_inst, core, core_hp);
	if (ret != 0) {
		bpu_pr_err("load_fw_to_core failed");
		return ret;
	}

	return 0;
}
