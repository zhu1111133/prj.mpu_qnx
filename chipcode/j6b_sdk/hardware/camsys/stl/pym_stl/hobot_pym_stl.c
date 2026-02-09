/**
 * @file: hobot_pym_stl.c
 * @
 * @NO{S09E02C04}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 * @Requirement ID {SYSSW-SSR-S09E02C04-00015, SYSSW-SSR-S09E02C04-00017, SYSSW-SSR-S09E02C04-00019}
 */
#ifdef __linux__
#include <linux/platform_device.h>
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#include <linux/of_device.h>
#include <linux/module.h>
#include <linux/init.h>
#else
#include "hobot_diag.h"
#endif
#include "hobot_pym_stl.h"
#include "hobot_dev_pym.h"
#include "hobot_pym_ops.h"
#include "pym_hw_api.h"
#include "hobot_pym_hw_reg.h"

/**
 * Purpose: pym fusa register attribute
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_pym_stl.c
 * Attention: NA
 */
static const struct vio_reg_def pym_cmn_stl_regs[NUM_OF_PYM_CMN_STL_REG] = {
	{"FUSA_PWD",                0x0300, FUSA_RW},
	{"FUSA_CTRL",           	0x0304, FUSA_RW},
	{"LATENT_INT_0_MASK",       0x0308, FUSA_RW},
	{"LATENT_INT_0_SET",        0x030C, FUSA_WO},
	{"LATENT_INT_0_ST",         0x0310, FUSA_W1C},
	{"MISSION_INT_0_MASK",      0x0320, FUSA_RW},
	{"MISSION_INT_0_SET",       0x0324, FUSA_WO},
	{"MISSION_INT_0_ST",        0x0328, FUSA_W1C},
	{"MISSION_INT_1_MASK",      0x032C, FUSA_RW},
	{"MISSION_INT_1_SET",       0x0330, FUSA_WO},
	{"MISSION_INT_1_ST",        0x0334, FUSA_W1C},
	{"ECC_TYPE_0_MASK",      	0x0338, FUSA_RW},
	{"ECC_TYPE_0_SET",       	0x033C, FUSA_WO},
	{"ECC_TYPE_0_ST",        	0x0340, FUSA_W1C},
	{"ECC_TYPE_1_MASK",      	0x0344, FUSA_RW},
	{"ECC_TYPE_1_SET",       	0x0348, FUSA_WO},
	{"ECC_TYPE_1_ST",        	0x034C, FUSA_W1C},
};

/**
 * Purpose: pym shadow fusa register attribute
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_pym_stl.c
 * Attention: NA
 */
static const struct vio_reg_def pym_shd_stl_regs[NUM_OF_PYM_SHD_STL_REG] = {
	{"SHD_FUSA_PWD",            0x01C0, FUSA_RW},
	{"SHD_FUSA_CTRL",           0x01C4, FUSA_RW},
	{"SHD_MISSION_INT_MASK",    0x01C8, FUSA_RW},
	{"SHD_MISSION_INT_SET",     0x01CC, FUSA_RW},
	{"SHD_MISSION_INT_ST",      0x01D0, FUSA_RW},
};
/**
 * Purpose: pym fusa register bit field
 * Value: fixed bit attributes
 * Range: hobot_pym_stl.c
 * Attention: NA
 */
static const struct vio_field_def pym_stl_fields[NUM_OF_PYM_STL_FIELD] = {
	{(u32)FUSA_CTRL, (u32)DUAL_LOCK_FAULT_EN,  24,  2, 0},
	{(u32)FUSA_CTRL, (u32)TIMEOUT_FAULT_EN,  23,  1, 0},
	{(u32)FUSA_CTRL, (u32)SIZE_ERR_FAULT_EN,  22,  1, 0},
	{(u32)FUSA_CTRL, (u32)DMA_CRC_FAULT_EN,  21,  1, 0},
	{(u32)FUSA_CTRL, (u32)FRAME_OUT_CRC_FAULT_EN,  20,  1, 0},
	{(u32)FUSA_CTRL, (u32)FRAME_IN_CRC_FAULT_EN,  19,  1, 0},
	{(u32)FUSA_CTRL, (u32)DATA_IN_PARITY_FAULT_EN,  18,  1, 0},
	{(u32)FUSA_CTRL, (u32)SRAM_FAULT_EN,  17,  1, 0},
	{(u32)FUSA_CTRL, (u32)SRAM_FAULT_INJECT,  15,  2, 0},
	{(u32)FUSA_CTRL, (u32)DUAL_LOCK_EN,  14,  1, 0},
	{(u32)FUSA_CTRL, (u32)SRAM_ECC_BYPASS,  13,  1, 0},
	{(u32)FUSA_CTRL, (u32)PARITY_INVERT,  	 12,  1, 0},
	{(u32)FUSA_CTRL, (u32)PARITY_FAULT_INJECTION,	8,  4, 0},
	{(u32)FUSA_CTRL, (u32)FAULT_INJECTION_EN,  	1,  1, 0},
	{(u32)FUSA_CTRL, (u32)PARITY_DECODER_EN,  0,  1, 0},
};

/**
 * Purpose: pym0/1 injection mapping
 * Value: fixed bit attributes
 * Range: hobot_pym_stl.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static struct pym_fusa_reg_map cpe_inject_map[] = {
	{CPE_PYM_LATENT_WDMA, (u32)LATENT_INT_0_SET, (u32)LATENT_INT_0_ST, 15, 12, (u16)EventId_IntLatentErr},
	{CPE_PYM_LATENT_RDMA, (u32)LATENT_INT_0_SET, (u32)LATENT_INT_0_ST, 13, 2, (u16)EventId_IntLatentErr},
	{CPE_PYM_LATENT_LBUF, (u32)LATENT_INT_0_SET, (u32)LATENT_INT_0_ST, 8, 5, (u16)EventId_IntLatentErr},
	{CPE_PYM_LATENT_BL_LBUF, (u32)LATENT_INT_0_SET, (u32)LATENT_INT_0_ST, 0, 8, (u16)EventId_IntLatentErr},
	{CPE_PYM_MISSION_WDMA, (u32)MISSION_INT_1_SET, (u32)MISSION_INT_1_ST, 4, 12, (u16)EventId_Ecc2BitErr},
	{CPE_PYM_MISSION_RDMA, (u32)MISSION_INT_1_SET, (u32)MISSION_INT_1_ST, 2, 2, (u16)EventId_Ecc2BitErr},
	{CPE_PYM_MISSION_LBUF, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 19, 3, (u16)EventId_Ecc2BitErr},
	{CPE_PYM_MISSION_BL_LBUF, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 11, 8, (u16)EventId_Ecc2BitErr},
	{CPE_PYM_MISSION_CRC_DMA, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 27, 1, (u16)EventId_Ecc2BitErr},
	{CPE_PYM_MISSION_CRC_FRAME, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 25, 2, (u16)EventId_Ecc2BitErr},
	{CPE_PYM_MISSION_DATA_PARITY, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 23, 2, (u16)EventId_DataErr},
	{CPE_PYM_MISSION_REG_PARITY, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 22, 1, (u16)EventId_ParityErr},
	{CPE_PYM_MISSION_DUAL_LOCK, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 0, 1, (u16)EventId_LockstepErr},
	/* note: following error_code selfcheck are duplicated and can be skiped */
	{CPE_PYM_MISSION_LBUF, (u32)MISSION_INT_1_SET, (u32)MISSION_INT_1_ST, 0, 2, (u16)EventId_Ecc2BitErr},
	{CPE_PYM_MISSION_REG_PARITY, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 1, 10, (u16)EventId_ParityErr},
};

/**
 * Purpose: pym4 injection mapping
 * Value: fixed bit attributes
 * Range: hobot_pym_stl.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static struct pym_fusa_reg_map cpel_inject_map[] = {
	{CPEL_PYM_LATENT_WDMA, (u32)LATENT_INT_0_SET, (u32)LATENT_INT_0_ST, 15, 12, (u16)EventId_IntLatentErr},
	{CPEL_PYM_LATENT_RDMA, (u32)LATENT_INT_0_SET, (u32)LATENT_INT_0_ST, 13, 2, (u16)EventId_IntLatentErr},
	{CPEL_PYM_LATENT_LBUF, (u32)LATENT_INT_0_SET, (u32)LATENT_INT_0_ST, 8, 5, (u16)EventId_IntLatentErr},
	{CPEL_PYM_LATENT_BL_LBUF, (u32)LATENT_INT_0_SET, (u32)LATENT_INT_0_ST, 0, 8, (u16)EventId_IntLatentErr},
	{CPEL_PYM_MISSION_WDMA, (u32)MISSION_INT_1_SET, (u32)MISSION_INT_1_ST, 4, 12, (u16)EventId_Ecc2BitErr},
	{CPEL_PYM_MISSION_RDMA, (u32)MISSION_INT_1_SET, (u32)MISSION_INT_1_ST, 2, 2, (u16)EventId_Ecc2BitErr},
	{CPEL_PYM_MISSION_LBUF, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 19, 3, (u16)EventId_Ecc2BitErr},
	{CPEL_PYM_MISSION_BL_LBUF, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 11, 8, (u16)EventId_Ecc2BitErr},
	{CPEL_PYM_MISSION_CRC_DMA, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 27, 1, (u16)EventId_Ecc2BitErr},
	{CPEL_PYM_MISSION_CRC_FRAME, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 25, 2, (u16)EventId_Ecc2BitErr},
	{CPEL_PYM_MISSION_DATA_PARITY, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 23, 2, (u16)EventId_DataErr},
	{CPEL_PYM_MISSION_REG_PARITY, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 22, 1, (u16)EventId_ParityErr},
	{CPEL_PYM_MISSION_DUAL_LOCK, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 0, 1, (u16)EventId_LockstepErr},
	/* note: following error_code selfcheck are duplicated and can be skiped */
	{CPEL_PYM_MISSION_LBUF, (u32)MISSION_INT_1_SET, (u32)MISSION_INT_1_ST, 0, 2, (u16)EventId_Ecc2BitErr},
	{CPEL_PYM_MISSION_REG_PARITY, (u32)MISSION_INT_0_SET, (u32)MISSION_INT_0_ST, 1, 10, (u16)EventId_ParityErr},
};

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl get module id by hw id
 * @param[in] hw_id: hardware id;
 * @param[out] **inject_map: point to injection mapping;
 * @retval injection mapping size;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 pym_stl_get_inject_map(u32 hw_id, struct pym_fusa_reg_map **inject_map)
{
	u32 size;

	switch (hw_id) {
	case PYM0_HW_ID:
	case PYM1_HW_ID:
	case PYM2_HW_ID:
	case PYM3_HW_ID:
		*inject_map = cpe_inject_map;
		size = (u32)(sizeof(cpe_inject_map) / sizeof(struct pym_fusa_reg_map));
		break;
	case PYM4_HW_ID:
	case PYM5_HW_ID:
		*inject_map = cpel_inject_map;
		size = (u32)(sizeof(cpel_inject_map) / sizeof(struct pym_fusa_reg_map));
		break;
	default:
		*inject_map = cpe_inject_map;
		size = (u32)(sizeof(cpe_inject_map) / sizeof(struct pym_fusa_reg_map));
		vio_err("%s wrong hw_id %d\n", __func__, hw_id);
		break;
	}

	return size;
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl get module id by hw id
 * @param[in] hw_id: hardware id;
 * @retval module id;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u16 pym_stl_get_module_id(u32 hw_id)
{
	Hobot_ModuleId module_id;

	switch (vio_get_hw_id(hw_id)) {
	case PYM0_HW_ID:
		module_id = ModuleId_Pyramid0;
		break;
	case PYM1_HW_ID:
		module_id = ModuleId_Pyramid1;
		break;
	case PYM2_HW_ID:
		module_id = ModuleId_Pyramid2;
		break;
	case PYM3_HW_ID:
		module_id = ModuleId_Pyramid3;
		break;
	case PYM4_HW_ID:
		module_id = ModuleId_Pyramid4;
		break;
	case PYM5_HW_ID:
		module_id = ModuleId_Pyramid5;
		break;
	default:
		module_id = ModuleId_Pyramid0;
		vio_err("%s wrong hw_id %d\n", __func__, hw_id);
		break;
	}

	return (u16)module_id;
}

static u32 pym_max_shadow_num(u32 hw_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if(hw_id == 0u)
		return SHADOW_MAX_NUM_HW1;
	else
		return SHADOW_MAX_NUM_HW4;
#else
	return SHADOW_MAX_NUM;
#endif
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl enable/disable parity checking;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] enable: 0 means diable, 1 means enable;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_stl_config_parity_decoder(const struct j6_pym_dev *pym, u32 enable)
{
	u32 i;

	vio_hw_set_field(pym->base_reg,
		&pym_cmn_stl_regs[FUSA_CTRL], &pym_stl_fields[PARITY_DECODER_EN], enable);

	for (i = 0; i < pym_max_shadow_num(pym->hw_id); i++)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		vio_hw_set_reg(pym->base_reg + SHD_OFFSET(i),
				&pym_shd_stl_regs[SHD_FUSA_CTRL], enable);
}


/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl enable/disable ecc checking;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] enable: 0 means diable, 1 means enable;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_stl_config_ecc_bypass(const struct j6_pym_dev *pym, u32 enable)
{
	if (enable == 1u)
		vio_hw_set_field(pym->base_reg,
			&pym_cmn_stl_regs[FUSA_CTRL],
			&pym_stl_fields[SRAM_ECC_BYPASS],
			0);
	else
		vio_hw_set_field(pym->base_reg,
			&pym_cmn_stl_regs[FUSA_CTRL],
			&pym_stl_fields[SRAM_ECC_BYPASS],
			1);
}


/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl enable/disable dual lock step checking;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] enable: 0 means diable, 1 means enable;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_stl_config_fusadcls_cmp(const struct j6_pym_dev *pym, u32 enable)
{
	vio_hw_set_field(pym->base_reg, &pym_cmn_stl_regs[FUSA_CTRL],
			&pym_stl_fields[DUAL_LOCK_EN], enable);
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl enable/disable password;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] enable: 0 means diable, 1 means enable;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_stl_enable_pwd(const struct j6_pym_dev *pym, u32 enable)
{
	u32 i = 0;
	u32 passwd;

	if (enable == 1u)
		passwd = PASSWD_KEY;
	else
		passwd = DEFAULT_PASSWD_KEY;

	vio_hw_set_reg(pym->base_reg, &pym_cmn_stl_regs[FUSA_PWD], passwd);
	for (i = 0; i < pym_max_shadow_num(pym->hw_id); i++)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		vio_hw_set_reg(pym->base_reg + SHD_OFFSET(i),
				&pym_shd_stl_regs[SHD_FUSA_PWD], passwd);
}


/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl enable/disable irq;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] enable: 0 means diable, 1 means enable;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_stl_enable_irq(const struct j6_pym_dev *pym, u32 enable)
{
	u32 i;
	u32 mask;

	if (enable == 1u)
		mask = 0u;
	else
		mask = 0xffffffffu;

	for (i = 0; i < pym_max_shadow_num(pym->hw_id); i++)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		vio_hw_set_reg(pym->base_reg + SHD_OFFSET(i),
				&pym_shd_stl_regs[SHD_MISSION_INT_MASK], mask);

	vio_hw_set_reg(pym->base_reg,
		&pym_cmn_stl_regs[LATENT_INT_0_MASK], mask);
	vio_hw_set_reg(pym->base_reg,
		&pym_cmn_stl_regs[MISSION_INT_0_MASK], mask);
	vio_hw_set_reg(pym->base_reg,
		&pym_cmn_stl_regs[MISSION_INT_1_MASK], mask);

	if (osal_test_bit((u32)PYM_HW_RUN, &pym->state)) {
		mask |= DATA_PARITY_MASK;
		if (!osal_test_bit((u32)PYM_CRC_CHECK, &pym->state))
			mask |= CRC_IN_MASK;

		vio_hw_set_reg(pym->base_reg,
			&pym_cmn_stl_regs[MISSION_INT_0_MASK], mask);
	}
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl clear irq status;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_stl_clear_irq(const struct j6_pym_dev *pym)
{
	vio_hw_set_reg(pym->base_reg, &pym_cmn_stl_regs[LATENT_INT_0_ST], LATENT_INT_MASK0);
	vio_hw_set_reg(pym->base_reg, &pym_cmn_stl_regs[MISSION_INT_0_ST], MISSION_INT_MASK0);
	vio_hw_set_reg(pym->base_reg, &pym_cmn_stl_regs[MISSION_INT_1_ST], MISSION_INT_MASK1);
}

/**
 * @NO{S09E02C04I}
 * @ASIL{B}
 * @brief PYM stl fusa error enable function;
 * @param[in] *dev: point to struct j6_pym_dev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_stl_enable(void *dev)
{
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	pym = (struct j6_pym_dev *) dev;
	if (osal_atomic_inc_return(&pym->vstl->stl_enable) == 1) {
		pym_set_clk_enable(pym, 1);
		pym_stl_enable_pwd(pym, 1);
		pym_stl_config_parity_decoder(pym, 1);
		pym_stl_config_ecc_bypass(pym, 1);
		pym_stl_config_fusadcls_cmp(pym, 1);
		pym_stl_clear_irq(pym);
		pym_stl_enable_irq(pym, 1);
	}
	vio_info("[P%d] %s: done\n", pym->hw_id, __func__);
}

/**
 * @NO{S09E02C04I}
 * @ASIL{B}
 * @brief PYM stl fusa error disable function;
 * @param[in] *dev: point to struct j6_pym_dev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_stl_disable(void *dev)
{
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	pym = (struct j6_pym_dev *) dev;
	if (osal_atomic_dec_return(&pym->vstl->stl_enable) == 0) {
		pym_stl_config_parity_decoder(pym, 0);
		pym_stl_config_ecc_bypass(pym, 0);
		pym_stl_config_fusadcls_cmp(pym, 0);
		pym_stl_enable_irq(pym, 0);
		pym_stl_clear_irq(pym);
		pym_stl_enable_pwd(pym, 0);
		pym_set_clk_enable(pym, 0);
	}
	vio_info("[P%d] %s: done\n", pym->hw_id, __func__);
}

/**
 * @NO{S09E02C04I}
 * @ASIL{B}
 * @brief PYM stl disable one type of fusa error function;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] index: type index;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_stl_disable_type(void *dev, u32 index)
{
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	pym = (struct j6_pym_dev *) dev;
	if (index == 0u && osal_atomic_read(&pym->vstl->stl_enable) > 0) {
		vio_hw_set_reg(pym->base_reg,
				&pym_cmn_stl_regs[MISSION_INT_0_MASK], CRC_IN_MASK);
	}
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl parity error injection function;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_parity_err_inject(struct j6_pym_dev *pym)
{
	vio_hw_set_field(pym->base_reg, &pym_cmn_stl_regs[FUSA_CTRL],
		&pym_stl_fields[PARITY_INVERT], 1);
	vio_hw_set_field(pym->base_reg, &pym_cmn_stl_regs[FUSA_CTRL],
		&pym_stl_fields[PARITY_INVERT], 0);
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl hw fault injection function;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] err_code: error code;
 * @param[in] payload: store private error information;
 * @retval event id
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u16 pym_hw_err_check(struct j6_pym_dev *pym, u16 err_code, u8 *payload)
{
	u16 event_id;
	u32 i;
	u32 size;
	u32 status, tmp_status = 0;
	u32 match_flag = 0;
	struct pym_fusa_reg_map *inject_map;

	size = pym_stl_get_inject_map(pym->hw_id, &inject_map);
	for (i = 0; i < size; i++) {
		if (inject_map[i].err_code == err_code) {
			match_flag = 1;
			status = vio_hw_get_reg(pym->base_reg, &pym_cmn_stl_regs[inject_map[i].reg_status]);
			status &= (((u32)1u << inject_map[i].bit_width) - 1u) << inject_map[i].bit_start;
			vio_hw_set_reg(pym->base_reg, &pym_cmn_stl_regs[inject_map[i].reg_status], status);
			if (status != 0u)
				event_id = inject_map[i].event_id;
			tmp_status |= status;
		}
	}

	if (match_flag == 0u) {
		event_id = (u16)EventId_IrqErr;
	} else {
		if (tmp_status == 0u)
			event_id = (u16)EventId_IntMisinfoErr;
	}

	(void)memcpy(payload, (u8 *)&tmp_status, sizeof(tmp_status));
	vio_dbg("%s: tmp_status = 0x%x\n", __func__, tmp_status);

	return event_id;
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl hw fault injection function;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] err_code: error code;
 * @param[in] source_id: source id;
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
static s32 pym_hw_injection(struct j6_pym_dev *pym, u16 err_code, u16 source_id)
{
	s32 ret = 0;
	u32 i;
	u32 size;
	struct pym_fusa_reg_map *inject_map;

	if (source_id == PARITY_BIT) {
		pym_parity_err_inject(pym);
		return ret;
	}

	size = pym_stl_get_inject_map(pym->hw_id, &inject_map);
	for (i = 0; i < size; i++) {
		if (inject_map[i].err_code == err_code) {
			if (inject_map[i].bit_start <= source_id &&
				(inject_map[i].bit_start + inject_map[i].bit_width) > source_id)
				break;
		}
	}

	if (i < size) {
		vio_hw_set_reg(pym->base_reg,
			&pym_cmn_stl_regs[inject_map[i].reg_set], (u32)1u << source_id);
	} else {
		ret = -EFAULT;
		vio_err("%s wrong err_code %d, source_id %d\n", __func__, err_code, source_id);
	}

	return ret;
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl check whether drop or not;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] event_id: event id;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_stl_set_drop_flag(struct j6_pym_dev *pym, u16 event_id)
{
	if (event_id != (u16)EventId_IrqErr)
		pym->stl_drop_flag = 1u;
}

/**
 * @NO{S09E02C04I}
 * @ASIL{B}
 * @brief PYM stl fault handle callback function;
 * @param[in] *dev: point to struct j6_pym_dev instance;
 * @param[in] *cb_info: point to struct diag_cb_info instance;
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
static s32 pym_stl_handler_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret;
	u16 event_id;
	u8 payload[MAX_PAYLOAD_SIZE];
	struct fchm_info info;
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	pym = (struct j6_pym_dev *) dev;
	info.fchm_id = cb_info->fchm_err.fchm_id;
	info.fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	memset(payload, 0, MAX_PAYLOAD_SIZE);
	event_id = pym_hw_err_check(pym, info.fchm_err_code, payload);
	pym_stl_set_drop_flag(pym, event_id);
	ret = diag_send_event_hardware_payload(pym_stl_get_module_id(pym->hw_id),
		event_id, (u8)NCF_LEVEL, (u8)EventStaFail, &info, payload);
	if (ret < 0) {
		vio_err("%s: send event fail\n", __func__);
	}
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	ret = diag_send_event_hardware(pym_stl_get_module_id(pym->hw_id),
		event_id, (u8)NCF_LEVEL, (u8)EventStaSuccess, &info);

	vio_dbg("%s: err_code %d\n", __func__, info.fchm_err_code);

	return 0;
}

/**
 * @NO{S09E02C04I}
 * @ASIL{B}
 * @brief PYM stl fault injection callback function;
 * @param[in] *dev: point to struct j6_pym_dev instance;
 * @param[in] *cb_info: point to struct diag_cb_info instance;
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
static s32 pym_stl_inject_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret = 0;
	u16 err_source_id;
	u16 fchm_err_code;
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	pym = (struct j6_pym_dev *) dev;
	fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	err_source_id = cb_info->err_source_id;

	pym_stl_enable(pym);

	ret = pym_hw_injection(pym, fchm_err_code, err_source_id);
#ifdef __linux__
	osal_msleep(2);
#else
	osal_msleep(100);
#endif

	pym_stl_disable(pym);
	vio_dbg("%s: pym%d err_code %d source_id %d done\n", __func__,
		pym->hw_id, fchm_err_code, err_source_id);

	return ret;
}

/**
 * @NO{S09E02C04I}
 * @ASIL{B}
 * @brief PYM stl error clear callback function for bist;
 * @param[in] *dev: point to struct j6_pym_dev instance;
 * @param[in] *cb_info: point to struct diag_cb_info instance;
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
static s32 pym_stl_clear_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret = 0;
	u16 event_id;
	u32 status;
	struct fchm_info info;
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	pym = (struct j6_pym_dev *) dev;
	info.fchm_id = cb_info->fchm_err.fchm_id;
	info.fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	event_id = pym_hw_err_check(pym, info.fchm_err_code, (u8 *)&status);
	if (event_id == (u16)EventId_IntMisinfoErr || event_id == (u16)EventId_IrqErr)
		ret = diag_send_event_hardware(pym_stl_get_module_id(pym->hw_id),
			(u16)EventId_CheckErr, (u8)NCF_LEVEL, (u8)EventStaFail, &info);

	event_id = pym_hw_err_check(pym, info.fchm_err_code, (u8 *)&status);
	if (status != 0u) {
		vio_err("%s: clear irq status(0x%x) failed", __func__, status);
		return -EFAULT;
	}

	vio_selfcheck_complete(pym->vstl, info.fchm_err_code);
	vio_info("%s: pym%d ecode %d done\n", __func__, pym->hw_id, info.fchm_err_code);

	return ret;
}

/**
 * @NO{S09E02C04I}
 * @ASIL{B}
 * @brief PYM stl self check callback function for bist;
 * @param[in] *dev: point to struct j6_pym_dev instance;
 * @param[in] *cb_info: point to struct diag_cb_info instance;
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 pym_stl_selfcheck_cb(void *dev, struct diag_cb_info* cb_info)
{
	u32 i;
	u32 size;
	s32 ret = 0;
	struct j6_pym_dev *pym;
	struct pym_fusa_reg_map *inject_map;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	pym = (struct j6_pym_dev *) dev;
	size = pym_stl_get_inject_map(pym->hw_id, &inject_map);

	vio_info("%s: pym%d start\n", __func__, pym->hw_id);
	pym_stl_enable(pym);
	for (i = 0; i < size-2u; i++) {
		vio_selfcheck_init(pym->vstl, (u16)inject_map[i].err_code);
		vio_hw_set_reg(pym->base_reg,
			&pym_cmn_stl_regs[inject_map[i].reg_set], (u32)1u << inject_map[i].bit_start);
		ret = vio_selfcheck_wait(pym->vstl, (u16)inject_map[i].err_code);
		if (ret < 0)
			vio_err("%s: ecode %d selfcheck failed\n", __func__, inject_map[i].err_code);
	}
#ifdef __linux__
	osal_msleep(5);
#else
	osal_msleep(100);
#endif
	pym_stl_disable(pym);
	vio_info("%s: pym%d done\n", __func__, pym->hw_id);

	return ret;
}

/**
 * @NO{S09E02C04I}
 * @ASIL{B}
 * @brief PYM stl periodic check callback function;
 * @param[in] *dev: point to struct j6_pym_dev instance;
 * @param[in] *cb_info: point to struct diag_cb_info instance;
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
static s32 pym_stl_periodic_check_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret = 0;
	u32 value;
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	pym = (struct j6_pym_dev *) dev;
	osal_mutex_lock(&pym->mlock);
	if (osal_atomic_read(&pym->open_cnt) > 0) {
		value = vio_hw_get_reg(pym->base_reg, &pym_cmn_stl_regs[FUSA_PWD]);
		if (value != DEFAULT_PASSWD_KEY) {
			vio_err("%s: check error\n", __func__);
			ret = -EFAULT;
		}
	}
	osal_mutex_unlock(&pym->mlock);

	return ret;
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief Intialize stl callback ops;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_stl_ops_init(struct vio_stl *vstl)
{
	osal_atomic_set(&vstl->stl_enable, 0);
	vstl->stl_ops.stl_enable = pym_stl_enable;
	vstl->stl_ops.stl_disable = pym_stl_disable;
	vstl->stl_ops.stl_disable_with_index = pym_stl_disable_type;
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief Deintialize stl callback ops;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_stl_ops_deinit(struct vio_stl *vstl)
{
	vstl->stl_ops.stl_enable = NULL;
	vstl->stl_ops.stl_disable = NULL;
	vstl->stl_ops.stl_disable_with_index = NULL;
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl driver register with diagnose driver;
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static s32 pym_stl_register(u32 hw_id)
{
	s32 ret = 0;
	struct diag_fusa_register diag_info;
	struct j6_pym_dev *pym;
	struct vio_stl *vstl;

	pym = pym_get_drvdata(hw_id);
	if (pym == NULL) {
		vio_dbg("[P%d] %s: pym is NULL\n", hw_id, __func__);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	vstl = (struct vio_stl *) osal_kzalloc(sizeof(struct vio_stl), OSAL_KMALLOC_ATOMIC);
	if (vstl == NULL) {
		vio_err("vstl is NULL");
		return -ENOMEM;
	}
	pym_stl_ops_init(vstl);
	pym->vstl = vstl;

	diag_info.module_id = pym_stl_get_module_id(hw_id);
	diag_info.fusa_handler_cb = pym_stl_handler_cb;
	diag_info.inject_cb = pym_stl_inject_cb;
	diag_info.selfcheck_cb = pym_stl_selfcheck_cb;
	diag_info.clear_cb = pym_stl_clear_cb;
	diag_info.periodic_check_cb = pym_stl_periodic_check_cb;
	diag_info.data = pym;

	(void)diag_set_stl_location(diag_info.module_id, (s8)KERNEL_SPACE_STL);
	ret = diag_fusa_func_register(&diag_info);
	if (ret < 0) {
		vio_err("%s: diag_fusa_func_register fail, ret(%d)\n", __func__, ret);
		osal_kfree((void *)vstl);
		return -EFAULT;
	}

	vio_info("%s: pym%d done\n", __func__, hw_id);

	return ret;
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl driver unregister with diagnose driver;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_stl_unregister(u32 hw_id)
{
	struct j6_pym_dev *pym;

	pym = pym_get_drvdata(hw_id);
	if (pym != NULL) {
		pym_stl_ops_deinit(pym->vstl);
		diag_fusa_func_unregister(pym_stl_get_module_id(hw_id));
		osal_kfree((void *)pym->vstl);
		pym->vstl = NULL;
		vio_info("%s: pym%d done\n", __func__, hw_id);
	}
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl driver intialization function;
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int __init hobot_pym_stl_init(void)
{
	s32 ret = 0;
	u32 i, j;

	for (i = 0u; i < PYM_MAX_HW_ID; i++) {
		ret = pym_stl_register(i);
		if (ret < 0) {
			for (j = 0u; j < i; j++)
				pym_stl_unregister(j);
			vio_err("[P%d] %s: failed(%d)\n", i, __func__, ret);
			break;
		}
	}

	return ret;
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl driver deintialization function;
 * @retval 	None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void __exit hobot_pym_stl_exit(void)
{
	u32 i;

	for (i = 0; i < PYM_MAX_HW_ID; i++)
		pym_stl_unregister(i);

	vio_info("%s: done\n", __func__);
}
#ifdef __linux__
module_init(hobot_pym_stl_init);
module_exit(hobot_pym_stl_exit);

MODULE_AUTHOR("Sun Kaikai<kaikai.sun@horizon.cc>");
MODULE_DESCRIPTION("PYM STL driver");
MODULE_LICENSE("GPL v2");
#endif
