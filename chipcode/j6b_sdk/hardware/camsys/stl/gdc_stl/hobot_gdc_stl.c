/**
 * @file: hobot_gdc_stl.c
 * @
 * @NO{S09E03C04}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 * @Requirement ID {SYSSW-SSR-S09E03C04-00009, SYSSW-SSR-S09E03C04-00013}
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
#include "hobot_gdc_stl.h"
#include "hobot_dev_gdc.h"

/**
 * Purpose: gdc fusa register attribute
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_gdc_stl.c
 * Attention: NA
 */
static const struct vio_reg_def gdc_stl_regs[NUM_OF_GDC_STL_REG] = {
	{"GDC_MEM_INIT",            0x0200, FUSA_RW},
	{"FUSA_PWD",                0x0300, FUSA_RW},
	{"FUSA_CTRL",           	0x0304, FUSA_RW},
	{"MISSION_INT_0_MASK",      0x0308, FUSA_RW},
	{"MISSION_INT_0_SET",       0x030C, FUSA_WO},
	{"MISSION_INT_0_ST",        0x0310, FUSA_W1C},
	{"MISSION_INT_1_MASK",      0x0314, FUSA_RW},
	{"MISSION_INT_1_SET",       0x0318, FUSA_WO},
	{"MISSION_INT_1_ST",        0x031C, FUSA_W1C},
};

/**
 * Purpose: gdc fusa register bit field
 * Value: fixed bit attributes
 * Range: hobot_gdc_stl.c
 * Attention: NA
 */
static const struct vio_field_def gdc_stl_fields[NUM_OF_GDC_STL_FIELD] = {
	{(u32)FUSA_CTRL, (u32)ECC_ENCODER_PARITY_IN,  15,  9, 0},
	{(u32)FUSA_CTRL, (u32)ECC_ENCODER_BYPASS,  14,  1, 0},
	{(u32)FUSA_CTRL, (u32)SRAM_FAULT_INJECT,  12,  2, 0},
	{(u32)FUSA_CTRL, (u32)SRAM_FAULT_EN,  11,  1, 0},
	{(u32)FUSA_CTRL, (u32)PARITY_INVERT,  10,  1, 0},
	{(u32)FUSA_CTRL, (u32)PARITY_FAULT_INJECTION,  6,  3, 0},
	{(u32)FUSA_CTRL, (u32)DUAL_LOCK_EN,  2,  1, 0},
	{(u32)FUSA_CTRL, (u32)FAULT_INJECTION_EN,  1,  1, 0},
	{(u32)FUSA_CTRL, (u32)PARITY_DECODER_EN,  0,  1, 0},
	{(u32)GDC_MEM_INIT, (u32)MEM_INIT_DONE, 31, 1, 0},
	{(u32)GDC_MEM_INIT, (u32)MEM_INIT, 0,  1, 0},

};

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl get error code id by hw id
 * @param[in] hw_id: hardware id;
 * @retval error code;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u16 gdc_stl_get_ecode(struct hobot_gdc_dev *gdc, u16 index)
{
	u16 ecode;

	switch (gdc->hw_id) {
	case GDC0_HW_ID:
		ecode = GDC0_MISSION0_ERR_CODE + index;
		break;
	case GDC1_HW_ID:
		ecode = GDC1_MISSION0_ERR_CODE + index;
		break;
	default:
		ecode = GDC0_MISSION0_ERR_CODE + index;
		vio_err("%s wrong hw_id %d\n", __func__, gdc->hw_id);
		break;
	}

	return ecode;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl get module id by hw id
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
static u16 gdc_stl_get_module_id(u32 hw_id)
{
	Hobot_ModuleId module_id;

	switch (hw_id) {
	case GDC0_HW_ID:
		module_id = ModuleId_Gdc0;
		break;
	case GDC1_HW_ID:
		module_id = ModuleId_Gdc1;
		break;
	default:
		module_id = ModuleId_Gdc0;
		vio_err("%s wrong hw_id %d\n", __func__, hw_id);
		break;
	}

	return (u16)module_id;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief Get mission0 regsiter value;
 * @param[in] *base_reg: IO base address;
 * @retval mission0 regsiter value;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 gdc_stl_get_mission0_status(void __iomem *base_reg)
{
	u32 status;
	status = vio_hw_get_reg(base_reg,
			&gdc_stl_regs[MISSION_INT_0_ST]);
	status = status & MISSION_INT_MASK0;
	vio_hw_set_reg(base_reg,
			&gdc_stl_regs[MISSION_INT_0_ST], status);

	return status;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief Get mission1 regsiter value;
 * @param[in] *base_reg: IO base address;
 * @retval mission1 regsiter value;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 gdc_stl_get_mission1_status(void __iomem *base_reg)
{
	u32 status;

	status = vio_hw_get_reg(base_reg,
			&gdc_stl_regs[MISSION_INT_1_ST]);

	vio_hw_set_reg(base_reg,
			&gdc_stl_regs[MISSION_INT_1_ST], status);

	return status;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief Initialize gdc sram;
 * @param[in] *gdc: point to struct hobot_gdc_dev instance;
 * @retval None;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void gdc_fusa_sram_init(const struct hobot_gdc_dev *gdc)
{
	u32 cnt = LIMIT_CNT;
	u32 status;

	vio_hw_set_field(gdc->base_reg, &gdc_stl_regs[GDC_MEM_INIT],
		&gdc_stl_fields[MEM_INIT], 1);
	do {
		status = vio_hw_get_field(gdc->base_reg, &gdc_stl_regs[GDC_MEM_INIT],
					&gdc_stl_fields[MEM_INIT_DONE]);
		cnt--;
	} while ((status == 0u) && (cnt > 0u));
	vio_hw_set_field(gdc->base_reg, &gdc_stl_regs[GDC_MEM_INIT],
		&gdc_stl_fields[MEM_INIT], 0);

	if (cnt == 0u)
		vio_err("%s error", __func__);
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl enable/disable parity checking;
 * @param[in] *gdc: point to struct hobot_gdc_dev instance;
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
static void gdc_stl_config_parity_decoder(const struct hobot_gdc_dev *gdc, u32 enable)
{
	vio_hw_set_field(gdc->base_reg,
		&gdc_stl_regs[FUSA_CTRL], &gdc_stl_fields[PARITY_DECODER_EN], enable);
}

/**
 * @NO{S09E03C04}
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
static void gdc_stl_config_ecc_bypass(const struct hobot_gdc_dev *gdc, u32 enable)
{
	if (enable == 1u)
		vio_hw_set_field(gdc->base_reg,
			&gdc_stl_regs[FUSA_CTRL],
			&gdc_stl_fields[ECC_ENCODER_BYPASS],
			0);
	else
		vio_hw_set_field(gdc->base_reg,
			&gdc_stl_regs[FUSA_CTRL],
			&gdc_stl_fields[ECC_ENCODER_BYPASS],
			1);
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl enable/disable dual lock step checking;
 * @param[in] *gdc: point to struct hobot_gdc_dev instance;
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
static void gdc_stl_config_fusadcls_cmp(const struct hobot_gdc_dev *gdc, u32 enable)
{
	vio_hw_set_field(gdc->base_reg, &gdc_stl_regs[FUSA_CTRL],
			&gdc_stl_fields[DUAL_LOCK_EN], enable);
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl enable/disable password;
 * @param[in] *gdc: point to struct hobot_gdc_dev instance;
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
static void gdc_stl_enable_pwd(const struct hobot_gdc_dev *gdc, u32 enable)
{
	if (enable == 1u)
		vio_hw_set_reg(gdc->base_reg, &gdc_stl_regs[FUSA_PWD], PASSWD_KEY);
	else
		vio_hw_set_reg(gdc->base_reg, &gdc_stl_regs[FUSA_PWD], DEFAULT_PASSWD_KEY);
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl enable/disable irq;
 * @param[in] *gdc: point to struct hobot_gdc_dev instance;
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
static void gdc_stl_enable_irq(const struct hobot_gdc_dev *gdc, u32 enable)
{
	if (enable == 0u) {
		vio_hw_set_reg(gdc->base_reg,
			&gdc_stl_regs[MISSION_INT_1_MASK], MISSION_INT_MASK1);
		vio_hw_set_reg(gdc->base_reg,
			&gdc_stl_regs[MISSION_INT_0_MASK], MISSION_INT_MASK0);
	} else {
		vio_hw_set_reg(gdc->base_reg,
			&gdc_stl_regs[MISSION_INT_1_MASK], 0);
		vio_hw_set_reg(gdc->base_reg,
			&gdc_stl_regs[MISSION_INT_0_MASK], 0);
	}
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl clear irq status;
 * @param[in] *gdc: point to struct hobot_gdc_dev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void gdc_stl_clear_irq(const struct hobot_gdc_dev *gdc)
{
	vio_hw_set_reg(gdc->base_reg, &gdc_stl_regs[MISSION_INT_0_ST], MISSION_INT_MASK0);
	vio_hw_set_reg(gdc->base_reg, &gdc_stl_regs[MISSION_INT_1_ST], MISSION_INT_MASK1);
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl fusa error enable function;
 * @param[in] *dev: point to struct hobot_gdc_dev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void gdc_stl_enable(void *dev)
{
	struct hobot_gdc_dev *gdc;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	gdc = (struct hobot_gdc_dev *)dev;
	if (osal_atomic_inc_return(&gdc->vstl->stl_enable) == 1) {
		gdc_set_clk_enable(gdc, 1);
		gdc_fusa_sram_init(gdc);
		gdc_stl_enable_pwd(gdc, 1);
		gdc_stl_config_parity_decoder(gdc, 1);
		gdc_stl_config_ecc_bypass(gdc, 1);
		gdc_stl_config_fusadcls_cmp(gdc, 1);
		gdc_stl_clear_irq(gdc);
		gdc_stl_enable_irq(gdc, 1);
	}
	vio_info("[P%d] %s: done\n", gdc->hw_id, __func__);
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl fusa error disable function;
 * @param[in] *pym: point to struct hobot_gdc_dev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void gdc_stl_disable(void *dev)
{
	struct hobot_gdc_dev *gdc;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	gdc = (struct hobot_gdc_dev *) dev;
	if (osal_atomic_dec_return(&gdc->vstl->stl_enable) == 0) {
		gdc_stl_enable_irq(gdc, 0);
		gdc_stl_config_parity_decoder(gdc, 0);
		gdc_stl_config_ecc_bypass(gdc, 0);
		gdc_stl_config_fusadcls_cmp(gdc, 0);
		gdc_stl_clear_irq(gdc);
		gdc_stl_enable_pwd(gdc, 0);
		gdc_set_clk_enable(gdc, 0);
	}
	vio_info("[P%d] %s: done\n", gdc->hw_id, __func__);
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl parity error injection function;
 * @param[in] *gdc: point to struct hobot_gdc_dev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void gdc_parity_err_inject(struct hobot_gdc_dev *gdc)
{
	vio_hw_set_field(gdc->base_reg, &gdc_stl_regs[FUSA_CTRL],
		&gdc_stl_fields[PARITY_INVERT], 1);
	vio_hw_set_field(gdc->base_reg, &gdc_stl_regs[FUSA_CTRL],
		&gdc_stl_fields[PARITY_INVERT], 0);
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief Check mission0 status;
 * @param[in] *gdc: point to struct hobot_gdc_dev instance;
 * @retval event id
 * @param[out] *status: mission status value
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u16 gdc_mission0_err_check(struct hobot_gdc_dev *gdc, u32 *status)
{
	u16 event_id;

	*status = gdc_stl_get_mission0_status(gdc->base_reg);
	if (*status == 0u)
		event_id = (u16)EventId_IntMisinfoErr;
	else if ((*status & ((u32)1u << parity_err)) != 0u)
		event_id = (u16)EventId_ParityErr;
	else if ((*status & ((u32)1u << lockstep_err)) != 0u)
		event_id = (u16)EventId_LockstepErr;
	else
		event_id = (u16)EventId_Ecc2BitErr;

	vio_info("%s: status 0x%x\n", __func__, *status);

	return event_id;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief Check mission1 status;
 * @param[in] *gdc: point to struct hobot_gdc_dev instance;
 * @retval event id
 * @param[out] *status: mission status value
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u16 gdc_mission1_err_check(struct hobot_gdc_dev *gdc, u32 *status)
{
	u16 event_id;

	*status = gdc_stl_get_mission1_status(gdc->base_reg);
	if (*status != 0u)
		event_id = (u16)EventId_IntLatentErr;
	else
		event_id = (u16)EventId_IntMisinfoErr;

	vio_info("%s: status 0x%x\n", __func__, *status);

	return event_id;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl set drop flag;
 * @param[in] *gdc: point to struct hobot_gdc_dev instance;
 * @param[in] flag: drop flag;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void gdc_stl_set_drop_flag(struct hobot_gdc_dev *gdc, u32 flag)
{
	gdc->stl_drop_flag = flag;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl hw fault injection function;
 * @param[in] *gdc: point to struct hobot_gdc_dev instance;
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
static u16 gdc_err_status_check(struct hobot_gdc_dev *gdc, u16 fchm_err_code, u32 *status)
{
	u16 event_id = (u16)EventId_IntMisinfoErr;

	switch (fchm_err_code) {
	case GDC0_MISSION0_ERR_CODE:
	case GDC1_MISSION0_ERR_CODE:
		gdc_stl_set_drop_flag(gdc, 1u);
		event_id = gdc_mission0_err_check(gdc, status);
		break;
	case GDC0_LATENT0_ERR_CODE:
	case GDC1_LATENT0_ERR_CODE:
		gdc_stl_set_drop_flag(gdc, 1u);
		event_id = gdc_mission1_err_check(gdc, status);
		break;
	default:
		vio_err("%s: error code err :%u\n", __func__, fchm_err_code);
		break;
	}

	return event_id;
}

/**
 * @NO{S09E03C04I}
 * @ASIL{B}
 * @brief GDC stl fault handle callback function;
 * @param[in] *dev: point to struct hobot_gdc_dev instance;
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
static s32 gdc_stl_handler_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret;
	u16 event_id;
	u8 payload[MAX_PAYLOAD_SIZE];
	struct fchm_info info;
	struct hobot_gdc_dev *gdc;

	info.fchm_id = cb_info->fchm_err.fchm_id;
	info.fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	gdc = (struct hobot_gdc_dev *) dev;
	memset(payload, 0, MAX_PAYLOAD_SIZE);
	event_id = gdc_err_status_check(gdc, info.fchm_err_code, (u32 *)payload);
	ret = diag_send_event_hardware_payload(gdc_stl_get_module_id(gdc->hw_id),
		event_id, (u8)NCF_LEVEL, (u8)EventStaFail, &info, payload);
	if (ret < 0) {
		vio_err("%s: send event fail\n", __func__);
	}
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	ret = diag_send_event_hardware(gdc_stl_get_module_id(gdc->hw_id),
		event_id, (u8)NCF_LEVEL, (u8)EventStaSuccess, &info);

	return 0;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief Set mission1 register value;
 * @param[in] *dev: point to struct hobot_gdc_dev instance;
 * @param[in] bit: bit value;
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
static s32 gdc_mission_1_err_set(struct hobot_gdc_dev *gdc, u16 bit)
{
	if (bit > MISSION1_BITS) {
		vio_err("%s: wrang bits %d beyong %d\n", __func__, bit, MISSION1_BITS);
		return -EFAULT;
	}

	vio_hw_set_reg(gdc->base_reg, &gdc_stl_regs[MISSION_INT_1_SET], (u32)1u << bit);
	vio_hw_set_reg(gdc->base_reg, &gdc_stl_regs[MISSION_INT_1_SET], 0);

	return 0;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief Set mission0 register value;
 * @param[in] *dev: point to struct hobot_gdc_dev instance;
 * @param[in] bit: bit value;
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
static s32 gdc_mission_0_err_set(struct hobot_gdc_dev *gdc, u16 bit)
{
	if (bit > MISSION0_BITS) {
		vio_err("%s: wrang bits %d beyong %d\n", __func__, bit, MISSION0_BITS);
		return -EFAULT;
	}

	if (bit == MISSION0_BITS) { //parity fault injection
		gdc_parity_err_inject(gdc);
	} else {
		vio_hw_set_reg(gdc->base_reg, &gdc_stl_regs[MISSION_INT_0_SET], (u32)1u << bit);
		vio_hw_set_reg(gdc->base_reg, &gdc_stl_regs[MISSION_INT_0_SET], 0);
	}

	return 0;
}

/**
 * @NO{S09E03C04I}
 * @ASIL{B}
 * @brief GDC stl fault injection callback function;
 * @param[in] *dev: point to struct hobot_gdc_dev instance;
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
static s32 gdc_stl_inject_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret = 0;
	u16 err_source_id;
	u16 fchm_err_code;
	struct hobot_gdc_dev *gdc;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	gdc = (struct hobot_gdc_dev *) dev;
	fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	err_source_id = cb_info->err_source_id;

	gdc_stl_enable(gdc);
	switch (fchm_err_code) {
	case GDC0_LATENT0_ERR_CODE:
	case GDC1_LATENT0_ERR_CODE:
		ret = gdc_mission_1_err_set(gdc, err_source_id);
		break;
	case GDC0_MISSION0_ERR_CODE:
	case GDC1_MISSION0_ERR_CODE:
		ret = gdc_mission_0_err_set(gdc, err_source_id);
		break;
	default:
		vio_err("%s wrong fchm_err_code %d\n", __func__, fchm_err_code);
		break;
	}
#ifdef __linux__
	osal_msleep(2);
#else
	osal_msleep(50);
#endif
	gdc_stl_disable(gdc);
	vio_info("%s: gdc%d done\n", __func__, gdc->hw_id);

	return ret;
}

/**
 * @NO{S09E03C04I}
 * @ASIL{B}
 * @brief GDC stl error clear callback function for bist;
 * @param[in] *dev: point to struct hobot_gdc_dev instance;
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
static s32 gdc_stl_clear_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret = 0;
	u16 event_id;
	u32 status = 0;
	struct fchm_info info;
	struct hobot_gdc_dev *gdc;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	gdc = (struct hobot_gdc_dev *) dev;
	info.fchm_id = cb_info->fchm_err.fchm_id;
	info.fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	vio_selfcheck_complete(gdc->vstl, info.fchm_err_code);
	event_id = gdc_err_status_check(gdc, info.fchm_err_code, &status);
	if (event_id == (u16)EventId_IntMisinfoErr || event_id == (u16)EventId_IrqErr)
		ret = diag_send_event_hardware(gdc_stl_get_module_id(gdc->hw_id),
			(u16)EventId_CheckErr, (u8)NCF_LEVEL, (u8)EventStaFail, &info);

	event_id = gdc_err_status_check(gdc, info.fchm_err_code, &status);
	if (status != 0u) {
		vio_err("%s: clear irq status(0x%x) failed", __func__, status);
		return -EFAULT;
	}

	vio_info("%s: gdc%d ecode %d done\n", __func__, gdc->hw_id, info.fchm_err_code);

	return ret;
}

/**
 * @NO{S09E03C04I}
 * @ASIL{B}
 * @brief GDC stl self check callback function for bist;
 * @param[in] *dev: point to struct hobot_gdc_dev instance;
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
static s32 gdc_stl_selfcheck_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret = 0;
	u16 ecode;
	struct hobot_gdc_dev *gdc;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	gdc = (struct hobot_gdc_dev *) dev;
	vio_info("%s: gdc%d start\n", __func__, gdc->hw_id);
	gdc_stl_enable(gdc);
	ecode = gdc_stl_get_ecode(gdc, 0);
	vio_selfcheck_init(gdc->vstl, ecode);
	gdc_mission_0_err_set(gdc, 0);
	ret = vio_selfcheck_wait(gdc->vstl, ecode);
	if (ret < 0)
		vio_err("%s: ecode %d selfcheck failed\n", __func__, ecode);

	ecode = gdc_stl_get_ecode(gdc, 1);
	vio_selfcheck_init(gdc->vstl, ecode);
	gdc_mission_1_err_set(gdc, 0);
	ret = vio_selfcheck_wait(gdc->vstl, ecode);
	if (ret < 0)
		vio_err("%s: ecode %d selfcheck failed\n", __func__, ecode);

#ifdef __linux__
	osal_msleep(2);
#else
	osal_msleep(100);
#endif
	gdc_stl_disable(gdc);
	vio_info("%s: gdc%d done\n", __func__, gdc->hw_id);

	return ret;
}

#ifdef __QNX__
static s32 gdc_fusa_check_mask(void __iomem *base_reg)
{
	u32 val = 0;
	val |= vio_hw_get_reg(base_reg, &gdc_stl_regs[MISSION_INT_0_MASK]);
	val |= vio_hw_get_reg(base_reg, &gdc_stl_regs[MISSION_INT_1_MASK]);
	if (val != 0u)
			return -1;
	return 0;
}
#endif
/**
 * @NO{S09E03C04I}
 * @ASIL{B}
 * @brief GDC stl periodic check callback function;
 * @param[in] *dev: point to struct hobot_gdc_dev instance;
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
static s32 gdc_stl_periodic_check_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret = 0;
	u32 value;
	struct hobot_gdc_dev *gdc;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	gdc = (struct hobot_gdc_dev *) dev;
	osal_mutex_lock(&gdc->mlock);
	if (osal_atomic_read(&gdc->open_cnt) > 0) {
		value = vio_hw_get_reg(gdc->base_reg, &gdc_stl_regs[FUSA_PWD]);
		if (value != DEFAULT_PASSWD_KEY) {
			vio_err("%s: check error\n", __func__);
			ret = -EFAULT;
		}
#ifdef __QNX__
		if (gdc_fusa_check_mask(gdc->base_reg) != 0) {
				vio_warn("mask check faild\n");
				diag_send_event_software(gdc_stl_get_module_id(gdc->hw_id), (uint16_t)EventId_MaskRegErr , (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
				ret = -1;
		}
#endif
	}
	osal_mutex_unlock(&gdc->mlock);

	return ret;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief Intialize GDC stl callback ops;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void gdc_stl_ops_init(struct vio_stl *vstl)
{
	osal_atomic_set(&vstl->stl_enable, 0);
	vstl->stl_ops.stl_enable = gdc_stl_enable;
	vstl->stl_ops.stl_disable = gdc_stl_disable;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief Deintialize GDC stl callback ops;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void gdc_stl_ops_deinit(struct vio_stl *vstl)
{
	vstl->stl_ops.stl_enable = NULL;
	vstl->stl_ops.stl_disable = NULL;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl driver register with diagnose driver;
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
static s32 gdc_stl_register(u32 hw_id)
{
	s32 ret = 0;
	struct diag_fusa_register diag_info;
	struct hobot_gdc_dev *gdc;
	struct vio_stl *vstl;

	gdc = gdc_get_drvdata(hw_id);
	if (gdc == NULL) {
		vio_dbg("[P%d] %s: gdc is NULL\n", hw_id, __func__);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	vstl = (struct vio_stl *) osal_kzalloc(sizeof(struct vio_stl), OSAL_KMALLOC_ATOMIC);
	if (vstl == NULL) {
		vio_err("vstl is NULL");
		return -ENOMEM;
	}
	gdc_stl_ops_init(vstl);
	gdc->vstl = vstl;

	diag_info.module_id = gdc_stl_get_module_id(hw_id);
	diag_info.fusa_handler_cb = gdc_stl_handler_cb;
	diag_info.inject_cb = gdc_stl_inject_cb;
	diag_info.selfcheck_cb = gdc_stl_selfcheck_cb;
	diag_info.clear_cb = gdc_stl_clear_cb;
	diag_info.periodic_check_cb = gdc_stl_periodic_check_cb;
	diag_info.data = gdc;

	(void)diag_set_stl_location(diag_info.module_id, (s8)KERNEL_SPACE_STL);
	ret = diag_fusa_func_register(&diag_info);
	if (ret < 0) {
		vio_err("%s: diag_fusa_func_register fail, ret(%d)\n", __func__, ret);
		osal_kfree((void *)vstl);
		return -EFAULT;
	}

	vio_info("%s: hw_id %d done\n", __func__, hw_id);

	return ret;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl driver unregister with diagnose driver;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void gdc_stl_unregister(u32 hw_id)
{
	struct hobot_gdc_dev *gdc;

	gdc = gdc_get_drvdata(hw_id);
	if (gdc != NULL) {
		gdc_stl_ops_deinit(gdc->vstl);
		diag_fusa_func_unregister(gdc_stl_get_module_id(hw_id));
		osal_kfree((void *)gdc->vstl);
		gdc->vstl = NULL;
		vio_info("%s: hw_id %d done\n", __func__, hw_id);
	}
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl driver intialization function;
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
int __init hobot_gdc_stl_init(void)
{
	s32 ret = 0;
	u32 i, j;

	for (i = 0u; i < GDC_MAX_HW_ID; i++) {
		ret = gdc_stl_register(i);
		if (ret < 0) {
			for (j = 0u; j < i; j++) {
				//coverity[DEADCODE : SUPPRESS]
				gdc_stl_unregister(j);
			}
			vio_err("[P%d] %s: failed(%d)\n", i, __func__, ret);
			break;
		}
	}

	return ret;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl driver deintialization function;
 * @retval None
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
void __exit hobot_gdc_stl_exit(void)
{
	u32 i;

	for (i = 0; i < GDC_MAX_HW_ID; i++)
		gdc_stl_unregister(i);

	vio_info("%s: done\n", __func__);
}

#ifdef __linux__
module_init(hobot_gdc_stl_init);
module_exit(hobot_gdc_stl_exit);

MODULE_AUTHOR("Sun Kaikai<kaikai.sun@horizon.cc>");
MODULE_DESCRIPTION("GDC STL driver");
MODULE_LICENSE("GPL v2");
#endif
