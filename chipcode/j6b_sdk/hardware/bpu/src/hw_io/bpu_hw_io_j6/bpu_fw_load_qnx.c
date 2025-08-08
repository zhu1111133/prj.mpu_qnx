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

#include "bpu_core_hp.h"
#include "bpu_hw_io.h"
#include "bpu_fw_load.h"
#include "bpu_sysreg_reg.h"

#define DIAG_ID	210

#define MIN_FW_RANGE_SIZE   (0x3000000U)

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
	int32_t apm_size, spu_size;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	fw_mem_addr = osal_iomap(fw_mem->phy_addr, fw_mem->size);
	if (fw_mem_addr == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_pr_err("map fw addr 0x%llx(0x%lx) fail\n",
						fw_mem->phy_addr, fw_mem->size);

		return -ENOMEM;
	}
	bc_rst_assert(core_hp);

	apm_size = load_file_to_addr("/usr/lib/firmware/bpu_apm.bin", fw_mem_addr);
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
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
	spu_size = load_file_to_addr("/usr/lib/firmware/bpu_spu.bin", fw_mem_addr + split_pos);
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

	osal_iounmap(fw_mem_addr);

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

