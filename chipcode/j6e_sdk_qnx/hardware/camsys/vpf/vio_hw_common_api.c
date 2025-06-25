/**
 * @file: vio_hw_common_api.c
 * @
 * @NO{S090E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "vio_hw_common_api.h"
#include "vio_config.h"
#include "hobot_vpf_manager.h"
#include "osal.h"

static u32 vio_hw_get_field_value(u32 reg_value, const struct vio_field_def *field);
static u32 vio_hw_set_field_value(u32 reg_value, const struct vio_field_def *field, u32 val);

static void vio_check_rback_error(void __iomem *base_addr, const struct vio_reg_def *reg, u32 val)
{
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	if (vpf_dev->vstl != NULL && vpf_dev->vstl->stl_ops.stl_rback != NULL)
		vpf_dev->vstl->stl_ops.stl_rback(base_addr, reg, val);
}


void vio_send_irq_missmatch_error(u32 id, u32 hw_id)
{
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	if (vpf_dev->vstl != NULL && vpf_dev->vstl->stl_ops.stl_irq_mismatch != NULL)
		vpf_dev->vstl->stl_ops.stl_irq_mismatch(id, hw_id);
}
EXPORT_SYMBOL(vio_send_irq_missmatch_error);/*PRQA S 0605,0307*/
/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief read the register value;
 * @param[in] *base_addr: io base address;
 * @param[in] *reg: point to struct vio_reg_def instance;
 * @retval register value;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
u32 vio_hw_get_reg(const void __iomem *base_addr, const struct vio_reg_def *reg)
{
	u32 reg_value;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	reg_value = readl(base_addr + reg->sfr_offset);/*PRQA S 0497*/

	vio_dbg("[GET_REG] reg:[%s][0x%04X], reg_value(R):[0x%08X]\n",
			reg->reg_name, reg->sfr_offset, reg_value);

	return reg_value;
}
EXPORT_SYMBOL(vio_hw_get_reg);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief write value to register;
 * @param[in] *base_addr: io base address;
 * @param[in] *reg: point to struct vio_reg_def instance;
 * @param[in] val: value;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void vio_hw_set_reg(void __iomem *base_addr, const struct vio_reg_def *reg, u32 val)
{
	vio_dbg("[SET_REG] reg:[%s][0x%04X], reg_value(W):[0x%08X]\n",
			reg->reg_name, reg->sfr_offset, val);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	writel(val, base_addr + reg->sfr_offset);/*PRQA S 0497*/

	vio_check_rback_error(base_addr, reg, val);
}
EXPORT_SYMBOL(vio_hw_set_reg);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief read field value of register;
 * @param[in] *base_addr: io base address;
 * @param[in] *reg: point to struct vio_reg_def instance;
 * @param[in] *field: point to struct vio_field_def instance;
 * @retval: field value of register
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
u32 vio_hw_get_field(const void __iomem *base_addr,
		const struct vio_reg_def *reg,
		const struct vio_field_def *field) 
{
	u32 reg_value;
	u32 field_value;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	reg_value = readl(base_addr + reg->sfr_offset);/*PRQA S 0497*/
	field_value = vio_hw_get_field_value(reg_value, field);

	vio_dbg("[GET_FIELD] reg:[%s][0x%04X], field:[%d~%d], reg_value(R):[0x%08X] val(R):[%d]\n",
		reg->reg_name, reg->sfr_offset, field->bit_start,
		field->bit_start + field->bit_width, reg_value, field_value);

	return field_value;
}
EXPORT_SYMBOL(vio_hw_get_field);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief write field value of register;
 * @param[in] *base_addr: io base address;
 * @param[in] *reg: point to struct vio_reg_def instance;
 * @param[in] *field: point to struct vio_field_def instance;
 * @param[in] val: field value;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void vio_hw_set_field(void __iomem *base_addr,
		const struct vio_reg_def *reg,
		const struct vio_field_def *field, u32 val) 
{
	u32 reg_value;

	/* previous value reading */ 
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	reg_value = readl(base_addr + (reg->sfr_offset));/*PRQA S 0497*/
	reg_value = vio_hw_set_field_value(reg_value, field, val);

	vio_dbg("[SET_FIELD] reg:[%s][0x%04X], field:[%d~%d], reg_value(W):[0x%08X] val(W):[%d]\n",
		reg->reg_name, reg->sfr_offset, field->bit_start,
		field->bit_start + field->bit_width, reg_value, val);

	/* store reg value */ 
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_01
	writel(reg_value, base_addr + (reg->sfr_offset));/*PRQA S 0497*/

	vio_check_rback_error(base_addr, reg, reg_value);
}
EXPORT_SYMBOL(vio_hw_set_field);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief get field value from register value;
 * @param[in] reg_value: register value;
 * @param[in] *field: point to struct vio_field_def instance;
 * @retval field value
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 vio_hw_get_field_value(u32 reg_value,
		const struct vio_field_def *field) 
{
	u32 vio_field_mask;
	u32 field_value;

	if (field->bit_width >= REG_BIT_LENGTH)
		vio_field_mask = REG_MASK;
	else
		vio_field_mask = ((u32)1u << field->bit_width) - 1u;
	field_value = (reg_value >> (field->bit_start)) & (vio_field_mask);

	return field_value;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief transfer field value to register value;
 * @param[in] reg_value: register value;
 * @param[in] *field: point to struct vio_field_def instance;
 * @param[in] val: field value;
 * @retval register value
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 vio_hw_set_field_value(u32 reg_value, const struct vio_field_def *field,
		u32 val)
{
	u32 vio_field_mask;
	u32 field_value;

	if (field->bit_width >= REG_BIT_LENGTH)
		vio_field_mask = REG_MASK;
	else
		vio_field_mask = ((u32)1u << field->bit_width) - 1u;

	/* bit clear */ 
	field_value = reg_value & ~(vio_field_mask << field->bit_start);

	/* setting value */ 
	field_value |= (val & vio_field_mask) << (field->bit_start);

	return field_value;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief print all register value;
 * @param[in] base_addr: io base address;
 * @param[in] *regs: point to struct vio_reg_def instance;
 * @param[in] total_cnt: the number of registers;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void vio_hw_dump_regs(const void __iomem *base_addr,
		const struct vio_reg_def *regs, u32 total_cnt)
{
	u32 i;
	u32 reg_value;

	for(i = 0; i < total_cnt; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
#ifdef __QNX__
		if (regs[i].sfr_offset == 0U)
			continue;
#endif
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		reg_value = readl(base_addr + regs[i].sfr_offset);/*PRQA S 0497*/
		vio_info("[DUMP] reg:[%s][0x%04X], value:[0x%08X]\n",
			regs[i].reg_name, regs[i].sfr_offset, reg_value);
	}
}
EXPORT_SYMBOL(vio_hw_dump_regs);/*PRQA S 0605,0307*/
