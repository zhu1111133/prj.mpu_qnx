/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "vio_hw_common_api.h"
#include "hobot_lpwm_hw_reg.h"

static struct vio_reg_def lpwm_regs[]={
	{"LPWM_GLB_CFG", 0x0000, RW, 0x257000},
	{"LPWM_SW_TRIG", 0x0004, WO, 0x0},
	{"LPWM_RST", 0x0008, WO, 0x0},
	{"LPWM_0_CFG0", 0x0010, RW, 0x0},
	{"LPWM_0_CFG1", 0x0014, RW, 0x108235},
	{"LPWM_0_CFG2", 0x0018, RW, 0x0},
	{"LPWM_1_CFG0", 0x001C, RW, 0x0},
	{"LPWM_1_CFG1", 0x0020, RW, 0x108235},
	{"LPWM_1_CFG2", 0x0024, RW, 0x0},
	{"LPWM_2_CFG0", 0x0028, RW, 0x0},
	{"LPWM_2_CFG1", 0x002C, RW, 0x108235},
	{"LPWM_2_CFG2", 0x0030, RW, 0x0},
	{"LPWM_3_CFG0", 0x0034, RW, 0x0},
	{"LPWM_3_CFG1", 0x0038, RW, 0x108235},
	{"LPWM_3_CFG2", 0x003C, RW, 0x0},
	{"LPWM_PPS_FAIL_CNT", 0x0040, W1C, 0x0},
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	{"LPWM_PPS_INT_STATUS", 0x0044, W1C, 0x0},
	{"LPWM_PPS_INT_MASK", 0x0048, RW, 0x1},
#endif
};

static struct vio_field_def lpwm_fields[] = {
	{(u32)LPWM_GLB_CFG, (u32)LPWMF_0_EN, 0, 1, 0x0},
	{(u32)LPWM_GLB_CFG, (u32)LPWMF_1_EN, 1, 1, 0x0},
	{(u32)LPWM_GLB_CFG, (u32)LPWMF_2_EN, 2, 1, 0x0},
	{(u32)LPWM_GLB_CFG, (u32)LPWMF_3_EN, 3, 1, 0x0},
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	{(u32)LPWM_GLB_CFG, (u32)LPWMF_INT_EN, 4, 1 , 0x0},
#endif
	{(u32)LPWM_GLB_CFG, (u32)LPWMF_MODE_SEL, 5, 1, 0x0},
	{(u32)LPWM_GLB_CFG, (u32)LPWMF_TRIGGER_SRC_SEL, 8, 4, 0x0},
	{(u32)LPWM_GLB_CFG, (u32)LPWMF_DIV_RATIO, 12, 10 , 0x257},
	{(u32)LPWM_SW_TRIG, (u32)LPWMF_SW_TEIG, 0, 1, 0x0},
	{(u32)LPWM_RST, (u32)LPWMF_RST, 0, 1, 0x0},
	{(u32)LPWM_0_CFG0, (u32)LPWMF_0_OFFSET, 0, 20, 0x0},
	{(u32)LPWM_0_CFG1, (u32)LPWMF_0_CFG1, 0, 32, 0x108235},
	{(u32)LPWM_0_CFG2, (u32)LPWMF_0_CFG2, 0, 21, 0x0},
	{(u32)LPWM_1_CFG0, (u32)LPWMF_1_OFFSET, 0, 20, 0x0},
	{(u32)LPWM_1_CFG1, (u32)LPWMF_1_CFG1, 0, 32, 0x108235},
	{(u32)LPWM_1_CFG2, (u32)LPWMF_1_CFG2, 0, 21, 0x0},
	{(u32)LPWM_2_CFG0, (u32)LPWMF_2_OFFSET, 0, 20, 0x0},
	{(u32)LPWM_2_CFG1, (u32)LPWMF_2_CFG1, 0, 32, 0x108235},
	{(u32)LPWM_2_CFG2, (u32)LPWMF_2_CFG2, 0, 21, 0x0},
	{(u32)LPWM_3_CFG0, (u32)LPWMF_3_OFFSET, 0, 20, 0x0},
	{(u32)LPWM_3_CFG1, (u32)LPWMF_3_CFG1, 0, 32, 0x108235},
	{(u32)LPWM_3_CFG2, (u32)LPWMF_3_CFG2, 0, 21, 0x0},
	{(u32)LPWM_PPS_FAIL_CNT, (u32)LPWMF_0_PPS_FAIL_CNT, 0, 8, 0x0},
	{(u32)LPWM_PPS_FAIL_CNT, (u32)LPWMF_1_PPS_FAIL_CNT, 8, 8, 0x0},
	{(u32)LPWM_PPS_FAIL_CNT, (u32)LPWMF_2_PPS_FAIL_CNT, 16, 8, 0x0},
	{(u32)LPWM_PPS_FAIL_CNT, (u32)LPWMF_3_PPS_FAIL_CNT, 24, 8, 0x0},
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	{(u32)LPWM_INT_STATUS, (u32)LPWMF_INT_STATUS, 0, 1, 0x0},
	{(u32)LPWM_INT_MASK, (u32)LPWMF_INT_MASK, 0, 1, 0x1},
#endif
};

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Enable one channel of lpwm
 * @param[in] *base_reg: The base addr of lpwm
 * @param[in] c_id: The id of lpwm channel
 * range: [0, 3];
 * @param[in] enable: Determine whether to enable/disable
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void lpwm_channel_enable_single(void __iomem *base_reg, uint32_t c_id, uint32_t enable)
{
	uint32_t offset;
	uint32_t field_offset;
	uint32_t val;

	offset = (uint32_t)LPWM_GLB_CFG;
	field_offset = (uint32_t)LPWMF_0_EN + c_id;
	val = enable > 0u ? 1u : 0u;

	vio_hw_set_field(base_reg, &lpwm_regs[offset], &lpwm_fields[field_offset], val);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Config interrupt of lpwm
 * @param[in] *base_reg: The base addr of lpwm
 * @param[in] enable: Determine whether to enable the interrupt
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void lpwm_interrupt_config(void __iomem *base_reg, uint32_t enable)
{
	uint32_t offset;
	uint32_t field_offset;
	uint32_t val;

#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	offset = (uint32_t)LPWM_GLB_CFG;
	field_offset = (uint32_t)LPWMF_INT_EN;
	val = enable > 0u ? 1u : 0u;
#else
	offset = (uint32_t)LPWM_INT_MASK;
	field_offset = (uint32_t)LPWMF_INT_MASK;
	val = enable > 0u ? 0u : 1u;
#endif

	vio_hw_set_field(base_reg, &lpwm_regs[offset], &lpwm_fields[field_offset], val);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Read interrupt state of lpwm
 * @param[in] *base_reg: The base addr of lpwm
 * @param[in] enable: Determine whether to enable the interrupt
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void lpwm_interrupt_read(void __iomem *base_reg, uint32_t *enable)
{
	uint32_t offset;
	uint32_t field_offset;
	uint32_t val;

#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	offset = (uint32_t)LPWM_GLB_CFG;
	field_offset = (uint32_t)LPWMF_INT_EN;
#else
	offset = (uint32_t)LPWM_INT_MASK;
	field_offset = (uint32_t)LPWMF_INT_MASK;
#endif
	val = vio_hw_get_field(base_reg, &lpwm_regs[offset],
			       &lpwm_fields[field_offset]);
	if (enable != NULL) {
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
		*enable = val;
#else
		*enable = (val == 0u) ? 1u : 0u;
#endif
	}
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Clear interrupt state of lpwm
 * @param[in] *base_reg: The base addr of lpwm
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void lpwm_interrupt_state_clear(void __iomem *base_reg)
{

	uint32_t offset;
	uint32_t field_offset;
	offset = (uint32_t)LPWM_INT_STATUS;
	field_offset = (uint32_t)LPWMF_INT_STATUS;
	vio_hw_set_field(base_reg, &lpwm_regs[offset], &lpwm_fields[field_offset], 1u);
}
#endif
/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Config trigger mode of lpwm
 * @param[in] *base_reg: The base addr of lpwm
 * @param[in] mode: The mode to config
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void lpwm_trigger_mode_config(void __iomem *base_reg, uint32_t mode)
{
	uint32_t offset;
	uint32_t field_offset;
	uint32_t val;

	offset = (uint32_t)LPWM_GLB_CFG;
	field_offset = (uint32_t)LPWMF_MODE_SEL;
	val = mode > 0u ? 1u : 0u;

	vio_hw_set_field(base_reg, &lpwm_regs[offset], &lpwm_fields[field_offset], val);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Config trigger source of lpwm
 * @param[in] *base_reg: The base addr of lpwm
 * @param[in] source: The source to config
 * range: [TRIGGER_AON_RTC, LPWM_TRIG_SOURCE_MAX);
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void lpwm_trigger_source_config(void __iomem *base_reg, uint32_t source)
{
	uint32_t offset;
	uint32_t field_offset;
	uint32_t val;

	offset = (uint32_t)LPWM_GLB_CFG;
	field_offset = (uint32_t)LPWMF_TRIGGER_SRC_SEL;
	val = source;

	vio_hw_set_field(base_reg, &lpwm_regs[offset], &lpwm_fields[field_offset], val);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Config offset of lpwm channel
 * @param[in] *base_reg: The base addr of lpwm
 * @param[in] c_id: The id of lpwm channel
 * range: [0, 3];
 * @param[in] offset: The offset to config
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void lpwm_offset_config_single(void __iomem *base_reg, uint32_t c_id, uint32_t ofs)
{
	uint32_t offset;
	uint32_t field_offset;
	uint32_t val;

	offset = (uint32_t)LPWM_0_CFG0 + c_id * (uint32_t)LPWM_REG_CFG_OFF;
	field_offset = (uint32_t)LPWMF_0_OFFSET + c_id * (uint32_t)LPWM_FILED_CFG_OFF;
	val = ofs & (uint32_t)LPWM_OFFSET_MAX;

	vio_hw_set_field(base_reg, &lpwm_regs[offset], &lpwm_fields[field_offset], val);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Config cfg1 of lpwm channel
 * @param[in] *base_reg: The base addr of lpwm
 * @param[in] c_id: The id of lpwm channel
 * range: [0, 3];
 * @param[in] period: The period to config
 * @param[in] duty_time: The duty_time to config
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void lpwm_cfg1_config_single(void __iomem *base_reg, uint32_t c_id, uint32_t period,
			     uint32_t duty_time)
{
	uint32_t offset;
	uint32_t field_offset;
	uint32_t val;

	offset = (uint32_t)LPWM_0_CFG1 + c_id * (uint32_t)LPWM_REG_CFG_OFF;
	field_offset = (uint32_t)LPWMF_0_CFG1 + c_id * (uint32_t)LPWM_FILED_CFG_OFF;
	val = (duty_time << (uint32_t)LPWM_DUTY_TIME_SHIFT) | (period & (uint32_t)LPWM_PERIOD_MAX);

	vio_hw_set_field(base_reg, &lpwm_regs[offset], &lpwm_fields[field_offset], val);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Config cfg2 of lpwm channel
 * @param[in] *base_reg: The base addr of lpwm
 * @param[in] c_id: The id of lpwm channel
 * range: [0, 3];
 * @param[in] adjust_step: The adjust_step to config
 * @param[in] threshold: The threshold to config
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void lpwm_cfg2_config_single(void __iomem *base_reg, uint32_t c_id,
			     uint32_t threshold, uint32_t adjust_step)
{
	uint32_t offset;
	uint32_t field_offset;
	uint32_t val;

	offset = (uint32_t)LPWM_0_CFG2 + c_id * (uint32_t)LPWM_REG_CFG_OFF;
	field_offset = (uint32_t)LPWMF_0_CFG2 + c_id * (uint32_t)LPWM_FILED_CFG_OFF;
	val = (adjust_step << (uint32_t)LPWM_ADJUST_STEP_SHIFT) | (threshold & (uint32_t)LPWM_THRESHOLD_MAX);

	vio_hw_set_field(base_reg, &lpwm_regs[offset], &lpwm_fields[field_offset], val);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Trigger lpwm by SW
 * @param[in] *base_reg: The base addr of lpwm
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void lpwm_sw_trigger(void __iomem *base_reg)
{
	uint32_t offset;
	uint32_t field_offset;
	uint32_t val;

	offset = (uint32_t)LPWM_SW_TRIG;
	field_offset = (uint32_t)LPWMF_SW_TEIG;
	val = 1;

	vio_hw_set_field(base_reg, &lpwm_regs[offset], &lpwm_fields[field_offset], val);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Reset lpwm
 * @param[in] *base_reg: The base addr of lpwm
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void lpwm_ins_reset(void __iomem *base_reg)
{
	uint32_t offset;
	uint32_t field_offset;
	uint32_t val;

	offset = (uint32_t)LPWM_RST;
	field_offset = (uint32_t)LPWMF_RST;
	val = 1u;

	vio_hw_set_field(base_reg, &lpwm_regs[offset], &lpwm_fields[field_offset], val);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Div ratio of lpwm clk
 * @param[in] *base_reg: The base addr of lpwm
 * @param[in] ratio: Div ratio config to lpwm
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8_7_02
void lpwm_div_ratio_config(void __iomem *base_reg, uint32_t ratio)
{
	uint32_t offset;
	uint32_t field_offset;
	uint32_t val;

	offset = (uint32_t)LPWM_GLB_CFG;
	field_offset = (uint32_t)LPWMF_DIV_RATIO;
	val = ratio - 1u;

	vio_hw_set_field(base_reg, &lpwm_regs[offset], &lpwm_fields[field_offset], val);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Enable lpwm channel directly
 * @param[in] *base_reg: The base addr of lpwm
 * @param[in] config: Attr config to lpwm
 * @param[in] c_id: Channel id to enable
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8_7_02
void lpwm_single_channel_config_enable(void __iomem *base_reg, uint32_t c_id,
				       struct lpwm_attr_single *config)
{
	/* config static ctrl regs */
	lpwm_cfg2_config_single(base_reg, c_id, config->threshold, config->adjust_step);
	lpwm_trigger_mode_config(base_reg, config->trigger_mode);
	lpwm_trigger_source_config(base_reg, config->trigger_source);

	/* config dynamic ctrl regs */
	lpwm_offset_config_single(base_reg, c_id, config->threshold);
	lpwm_cfg1_config_single(base_reg, c_id, config->period, config->duty_time);

	/* turn on */
	lpwm_channel_enable_single(base_reg, c_id, 1);

	/* sw trigger */
	if (config->trigger_mode == (uint32_t)0) {
		lpwm_sw_trigger(base_reg);
	}
}