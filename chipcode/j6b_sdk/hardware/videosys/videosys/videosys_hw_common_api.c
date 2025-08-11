/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt)    "hobot_videosys_common: " fmt

#include "osal.h"
#include "videosys_hw_common_api.h"
#ifdef __linux__
#include <linux/io.h>
#else
#include "linux_compat/io.h"
#endif
#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
#include "hobot_videosys_stl.h"
#endif
#if 0
#define DEBUG_HW_SFR
#endif

#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
#define VIDEOSYS_FUSA_RBACK_TIMES 3

int32_t videosys_stl_report_event(uint32_t module_id, uint32_t event_id,
				uint32_t event_prio, uint32_t err_code)
{
	struct diag_event event = {0,};

	event.module_id = (uint16_t)module_id;
	event.event_id = (uint16_t)event_id;
	event.event_prio = (uint8_t)event_prio;
	event.event_sta = 1u;
	event.fchm_err_code = (uint16_t)err_code;
	if (diagnose_send_event(&event) != 0) {
		return -1;
	}

	return 0;
}

void videosys_fusa_rback_compare(uint32_t value, void __iomem *addr, enum videosys_regdata_type attr)
{
	uint32_t rd_val;
	int32_t i, ret = 0;

	if (attr != RW) {
		return;
	}

	for (i = 0; i < VIDEOSYS_FUSA_RBACK_TIMES; i++) {
		rd_val = readl(addr);
		if (rd_val == value) {
			break;
		}

		writel(value, addr);
	}

	if (i > 0) {
		(void)osal_pr_err("%s:videosys write failure, read val=0x%x, expected val=0x%x, times=%d!\n",
			__func__, rd_val, value, i);
		if (i >= VIDEOSYS_FUSA_RBACK_TIMES) {
			ret = videosys_stl_report_event((uint32_t)ModuleDiag_videosys,
				(uint32_t)EventIdRBackErr,
				(uint32_t)DiagMsgLevel3,
				(uint32_t)FUSA_SW_ERR_CODE);
		} else {
			ret = videosys_stl_report_event((uint32_t)ModuleDiag_videosys,
				(uint32_t)EventIdRBackErr,
				(uint32_t)DiagMsgLevel2,
				(uint32_t)FUSA_SW_ERR_CODE);
		}

		if (ret != 0) {
			(void)osal_pr_err("%s: %d failed to send videosys diagnose event\n",
				__func__, __LINE__);
		}
	}
}
#endif

#if defined(CONFIG_HOBOT_FUSA_DIAG)
void videosys_send_diag_error_event(u16 id,
			u8 sub_id, u8 pri_data, u16 line_num)
{
	s32 ret;
	struct diag_event event;

	memset(&event, 0, sizeof(event));
	event.module_id = (uint16_t)ModuleDiag_videosys;
	event.event_prio = (u8)DiagMsgLevel1;
	event.event_sta = (u8)DiagEventStaFail;
	event.event_id = id;
	event.fchm_err_code = FUSA_SW_ERR_CODE;
	event.env_len = FUSA_ENV_LEN;
	event.payload[0] = sub_id;
	event.payload[1] = pri_data;
	event.payload[2] = (uint8_t)(line_num & MASK_8BIT);
	event.payload[3] = (uint8_t)(line_num >> BIT_8);
	ret = diagnose_send_event(&event);
	if (ret != 0)
		osal_pr_err("%s fail %d\n", __func__, ret);
}
#else
void videosys_send_diag_error_event(u16 id,
			u8 sub_id, u8 pri_data, u16 line_num)
{
	/* NULL */
}
#endif

static uint32_t videosys_hw_get_field_value(uint32_t reg_value,
		const struct videosys_field_def *field)
{
	uint32_t mask_value, field_value, bit_wid, value0, value1;
	bit_wid = (uint32_t)field->bit_width;
	value0 = 0U;
	value1 = 1U;
	if (bit_wid >= BIT_WIDTH_32) {
		mask_value = (~value0);
	} else {
		mask_value = (value1 << bit_wid) - 1U;
	}

	field_value = (reg_value >> (field->bit_start)) & (mask_value);

	return field_value;
}

/* code review E1: write register no necessary return */
static uint32_t videosys_hw_set_field_value(uint32_t reg_value,
			const struct videosys_field_def *field,
			uint32_t val)
{
	uint32_t mask_value, field_value, bit_wid, value0, value1;
	bit_wid = (uint32_t)field->bit_width;
	value0 = 0U;
	value1 = 1U;

	if (bit_wid >= BIT_WIDTH_32) {
		mask_value = (~value0);
	} else {
		mask_value = (value1 << bit_wid) - 1U;
	}

	/* bit clear */
	field_value = reg_value & (~(mask_value << field->bit_start));

	/* setting value */
	field_value |= (val & mask_value) << (field->bit_start);

	return field_value;
}

static inline uint32_t videosys_hw_getreg(const void __iomem *addr)
{
	return readl(addr);
}

/* code review E1: write register no necessary return */
static inline void videosys_hw_setreg(uint32_t value, void __iomem *addr)
{
	writel(value, addr);
}

/* code review E1: write register no necessary return */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void videosys_hw_set_reg(void __iomem *base_addr, const struct videosys_reg_def *reg,
		uint32_t val)
{

#ifdef DEBUG_HW_SFR
	osal_pr_info("[SET_REG] reg:[%s][0x%04X], reg_value(W):[0x%08X]\n",
			reg->reg_name, reg->sfr_offset, val);
#endif
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	videosys_hw_setreg(val, base_addr + reg->sfr_offset);/*PRQA S 0497*/ /*Void Calculation*/

#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
	videosys_fusa_rback_compare(val, base_addr + reg->sfr_offset, reg->attr);/*PRQA S 0497*/ /*Void Calculation*/
#endif
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t videosys_hw_get_field(const void __iomem *base_addr,
		const struct videosys_reg_def *reg,
		const struct videosys_field_def *field)
{
	uint32_t reg_value, field_value;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	reg_value = videosys_hw_getreg(base_addr + reg->sfr_offset);/*PRQA S 0497*/ /*Void Calculation*/

	field_value = videosys_hw_get_field_value(reg_value, field);

#ifdef DEBUG_HW_SFR
	osal_pr_info("[GET_FIELD] reg:[%s][0x%04X], field:[0x%08X] reg_value(R):[0x%08X] val(R):[%d]\n",
		reg->reg_name, reg->sfr_offset, field->reg, reg_value, field_value);
#endif
	return field_value;
}

/* code review E1: write register no necessary return */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void videosys_hw_set_field(void __iomem *base_addr,
		const struct videosys_reg_def *reg,
		const struct videosys_field_def *field, uint32_t val)
{
	uint32_t reg_value;

	/* precvus value reading */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	reg_value = videosys_hw_getreg(base_addr + (reg->sfr_offset));/*PRQA S 0497*/ /*Void Calculation*/

	reg_value = videosys_hw_set_field_value(reg_value, field, val);

#ifdef DEBUG_HW_SFR
	osal_pr_info("[SET_FIELD] reg:[%s][0x%04X], field:[0x%08X] reg_value(W):[0x%08X] val(W):[%d]\n",
		reg->reg_name, reg->sfr_offset, field->reg, reg_value, val);
#endif /*  */
	/* store reg value */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	videosys_hw_setreg(reg_value, base_addr + (reg->sfr_offset));/*PRQA S 0497*/ /*Void Calculation*/

#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
	videosys_fusa_rback_compare(reg_value, base_addr + reg->sfr_offset, reg->attr);/*PRQA S 0497*/ /*Void Calculation*/
#endif
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t videosys_hw_reg_read(const void __iomem *addr, int32_t offset)
{
#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
	uint32_t val1, val2, val3;

	val1 = videosys_hw_getreg(addr + offset);/*PRQA S 0497*/ /*Void Calculation*/
	val2 = videosys_hw_getreg(addr + offset);/*PRQA S 0497*/ /*Void Calculation*/

	if (val1 == val2) {
		return val1;
	}

	val3 = videosys_hw_getreg(addr + offset);/*PRQA S 0497*/ /*Void Calculation*/
	if (val1 == val3) {
		return val1;
	}

	if (val2 == val3) {
		return val2;
	}

	(void)osal_pr_err("%s:%d: videosys_hw Fusa safe reg[0x%x] read failed!!\n",
		__func__, __LINE__, offset);

	return val1;
#else
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return videosys_hw_getreg(addr + offset);
#endif
}

/* code review E1: write register no necessary return */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void videosys_hw_reg_write(void __iomem *addr, int32_t offset, uint32_t value)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	videosys_hw_setreg(value, addr + offset);/*PRQA S 0497*/ /*Void Calculation*/

#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)

	if((offset >= PASSWORD) || (offset == PARITY_FAULT_INJECT_REGISTER_OFFSET)) {
		return;
	}

	videosys_fusa_rback_compare(value, addr + offset, RW);/*PRQA S 0497*/ /*Void Calculation*/
#endif
}

/* code review E1: dump register no necessary return */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void videosys_hw_dump_regs(const void __iomem *base_addr,
		const struct videosys_reg_def *regs, uint32_t total_cnt)
{
	uint32_t i;
	uint32_t reg_value;

	for(i = 0; i < total_cnt; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		reg_value = videosys_hw_getreg(base_addr + regs[i].sfr_offset);/*PRQA S 0497*/ /*Void Calculation*/
		(void)osal_pr_info("[DUMP] reg:[%s][0x%04X], value:[0x%08X]\n",
			regs[i].reg_name, regs[i].sfr_offset, reg_value);
	}
}
