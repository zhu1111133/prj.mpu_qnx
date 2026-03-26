/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/



#include "osal.h"
#include "hb_idu_common.h"
#ifdef CONFIG_HOBOT_CHIP_J6X
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#include "hb_idu_reg_j6b.h"
#else
#include "hb_idu_reg_j6x.h"
#endif
#elif CONFIG_HOBOT_CHIP_J5
#include "hb_idu_reg_j5.h"
#endif
#include "hb_idu_hardware.h"
#ifdef __linux__
#include "hb_idu_debug.h"
#elif defined(__QNX__)
#include "hb_idu_debug.h"
#endif

#ifdef  IDU_PRINT_INFO
#undef IDU_PRINT_INFO
#endif
#define IDU_PRINT_INFO "IDU_HARDWARE"

#ifdef  IDU_PRINT_INFO
#undef IDU_PRINT_INFO
#endif
#define IDU_PRINT_INFO "IDU_HARDWARE"

#define MASK(offset, length) ((uint32_t)((BIT((length)) - 1U) << (offset)))
#define SET_FIELD_VALUE(regvalue, offset, length, value) ((uint32_t)((value) << (offset)) & (MASK((offset), (length)))) | \
							 ((regvalue) & (~MASK((offset), (length))))
#define GET_FIELD_VALUE(regvalue, offset, length) ((uint32_t)(((regvalue) & (MASK((offset), (length)))) >> (offset)))
#define IDU_SET_FIELD(field, value, regvalue) (SET_FIELD_VALUE((regvalue), idu_fields[(field)].field_offset, \
							       idu_fields[(field)].field_length, (value)))
#define IDU_GET_FIELD(field, regvalue) (GET_FIELD_VALUE((regvalue), idu_fields[(field)].field_offset, idu_fields[(field)].field_length))

#define IDU_GEN_GAMMA(v1, v2, v3, v4) \
	((uint32_t)(v4) << 24 | (uint32_t)(v3) << 16 | (uint32_t)(v2) << 8 | (uint32_t)(v1))
#define IDU_PALETTE_DEFAULT_UV 0x8080u
#define IDU_PALETTE_DEFAULT_Y_OFFSET 16u

/* Global virtual register base address relating to idu index */
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
static volatile uint8_t *g_reg_base[IDU_DEV_NUM] = {NULL};
#else
static volatile uint8_t *g_reg_base[IDU_DEV_NUM] = {NULL, NULL};
#endif
#ifdef __linux__
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8_9_01
static DEFINE_RAW_SPINLOCK(idu_reg_lock);
#endif

struct idu_addr_cfg {
	bool changed;

	uint32_t format;
	uint32_t img_width;

	uint32_t roi_x;
	uint32_t roi_y;
	uint32_t roi_width;
	uint32_t roi_height;
	uint32_t src_width;
	uint32_t src_height;

	bool flip_en;

	uint32_t roi_offset[MAX_PLANAR];
	uint32_t last_line_offset[MAX_PLANAR];
};

/* Global channel info related to buffer address calculation */
static struct idu_addr_cfg g_idu_addr_cfg[IDU_DEV_NUM][IDU_CHANNEL_NUM];

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief set the register base virtual address for the global variable g_reg_base mapped from physical address specified in dts file..
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] p_base: virtual base address ioremapped while probe idu device
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
void idu_set_ioreg_addr(uint32_t idu_index, volatile void *p_base)
{
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	IDU_DBG("[P%d]set reg base addr: %pK\n", idu_index, p_base);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11_8_02
	g_reg_base[idu_index] = (uint8_t *)p_base;
}

__attribute__((unused)) static const char *get_idu_reg_strname(uint32_t reg)
{
	const char *ret = "UNKNOWN";
	if (reg < sizeof(idu_regs)/sizeof(idu_regs[0])) {
#ifdef CONFIG_HOBOT_CHIP_J6X
		ret = idu_regs[reg].name;
#else
		ret = idu_regs[reg].reg_name;
#endif
	}
	return ret;
}

static uint32_t idu_read_reg(uint32_t idu_index, enum idu_reg_name reg)
{
	uint32_t regval = 0;

	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("Invalid idu index: %d.", idu_index);
		return 0;
	}
	if ((uint32_t)reg >= (uint32_t)IDU_REG_CNT) {
		IDU_ERR("[P%d]Invalid idu reg enumeration: %d.", idu_index, reg);
		return 0;
	}
	if (NULL == g_reg_base[idu_index]) {
		IDU_ERR("[P%d]Golbal reg base address is NULL.", idu_index);
		return 0;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	regval = readl(g_reg_base[idu_index] + idu_regs[reg].offset);

	return regval;
}

static void idu_write_reg(uint32_t idu_index, enum idu_reg_name reg, uint32_t data)
{
	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("Invalid idu index: %d.", idu_index);
		return;
	}
	if ((uint32_t)reg >= (uint32_t)IDU_REG_CNT) {
		IDU_ERR("[P%d]Invalid idu reg enumeration: %d.", idu_index, reg);
		return;
	}
	if (NULL == g_reg_base[idu_index]) {
		IDU_ERR("[P%d]Golbal reg base address is NULL.", idu_index);
		return;
	}

	if (g_idu_debug[idu_index]->trace_log) {
		IDU_ERR("[P%d]wirte [0x%x] value[%x]", idu_index, idu_regs[reg].offset, data);
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	writel(data, g_reg_base[idu_index] + idu_regs[reg].offset);
}

__attribute__((unused)) static uint32_t idu_read_field(uint32_t idu_index, uint32_t field)
{
	uint32_t value = 0, field_value = 0;

	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("Invalid idu index: %d.", idu_index);
		return 0;
	}
	if (field >= (uint32_t)IDU_REG_FIELD_CNT) {
		IDU_ERR("[P%d]Invalid idu field enumeration: %d.", idu_index, field);
		return 0;
	}
	if (NULL == g_reg_base[idu_index]) {
		IDU_ERR("[P%d]Golbal reg base address is NULL.", idu_index);
		return 0;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	value = readl(g_reg_base[idu_index] + idu_fields[field].reg_offset);
	field_value = IDU_GET_FIELD(field, value);

	return field_value;
}

__attribute__((unused)) static void idu_write_field(uint32_t idu_index, uint32_t field, uint32_t value)
{
	uint32_t reg_value = 0;

	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("Invalid idu index: %d.", idu_index);
		return;
	}
	if (field >= (uint32_t)IDU_REG_FIELD_CNT) {
		IDU_ERR("[%d]Invalid idu field enumeration: %d.", idu_index, field);
		return;
	}
	if (NULL == g_reg_base[idu_index]) {
		IDU_ERR("[P%d]Golbal reg base address is NULL.", idu_index);
		return;
	}
#ifdef __linux__
	raw_spin_lock(&idu_reg_lock);
#endif
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	reg_value = readl(g_reg_base[idu_index] + idu_fields[field].reg_offset);
	reg_value = IDU_SET_FIELD(field, value, reg_value);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	writel(reg_value, g_reg_base[idu_index] + idu_fields[field].reg_offset);

#ifdef __linux__
	raw_spin_unlock(&idu_reg_lock);
#endif

	return;
}

static void idu_calc_rgb_addr(uint32_t idu_index, uint32_t channel_id, uint32_t *offset, uint32_t *last_line_offset)
{
	uint32_t start_x = g_idu_addr_cfg[idu_index][channel_id].roi_x;
	uint32_t start_y = g_idu_addr_cfg[idu_index][channel_id].roi_y;
	uint32_t roi_height = g_idu_addr_cfg[idu_index][channel_id].roi_height;
	uint32_t img_width = g_idu_addr_cfg[idu_index][channel_id].img_width;
	enum idu_format_rgb_e rgb_format;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	rgb_format = g_idu_addr_cfg[idu_index][channel_id].format;

	switch (rgb_format) {
		case FORMAT_8BPP:
			offset[Y_PLANAR] = img_width * start_y + start_x;
			last_line_offset[Y_PLANAR] = img_width * (start_y + roi_height - 1U) + start_x;
			break;
		case FORMAT_RGB565:
			offset[Y_PLANAR] = (img_width * start_y + start_x) * 2U;
			last_line_offset[Y_PLANAR] = (img_width * (start_y + roi_height - 1U) + start_x) * 2U;
			break;
		case FORMAT_RGB888P:
			offset[Y_PLANAR] = (img_width * start_y + start_x) * 3U;
			last_line_offset[Y_PLANAR] = (img_width * (start_y + roi_height - 1U) + start_x) * 3U;
			break;
		case FORMAT_RGB888UP:
		case FORMAT_ARGB8888:
		case FORMAT_RGBA8888:
			offset[Y_PLANAR] = (img_width * start_y + start_x) * 4U;
			last_line_offset[Y_PLANAR] = (img_width * (start_y + roi_height - 1U) + start_x) * 4U;
			break;
		default:
			IDU_ERR("[P%d][L%d] unsupport rgb format: %d.", idu_index, channel_id, rgb_format);
			break;
	}
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_04
static void idu_calc_yuv_addr(uint32_t idu_index, uint32_t channel_id, uint32_t *offset, uint32_t *last_line_offset)
{
	uint32_t start_x = g_idu_addr_cfg[idu_index][channel_id].roi_x;
	uint32_t start_y = g_idu_addr_cfg[idu_index][channel_id].roi_y;
	uint32_t roi_height = g_idu_addr_cfg[idu_index][channel_id].roi_height;
	uint32_t img_width = g_idu_addr_cfg[idu_index][channel_id].img_width;
	enum idu_format_yuv_e yuv_format;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	yuv_format = g_idu_addr_cfg[idu_index][channel_id].format;
	switch (yuv_format) {
		case FORMAT_YUV422_UYVY:
		case FORMAT_YUV422_VYUY:
		case FORMAT_YUV422_YUYV:
		case FORMAT_YUV422_YVYU:
			offset[Y_PLANAR] = (img_width * start_y + start_x) * 2U;
			last_line_offset[Y_PLANAR] = (img_width * (start_y + roi_height - 1U) + start_x) * 2U;
			break;
		case FORMAT_YUV422SP_UV:
		case FORMAT_YUV422SP_VU:
			offset[Y_PLANAR] = img_width * start_y + start_x;
			offset[U_PLANAR] = img_width * start_y + start_x;
			last_line_offset[Y_PLANAR] = img_width * (start_y + roi_height - 1U) + start_x;
			last_line_offset[U_PLANAR] = img_width * (start_y + roi_height - 1U) + start_x;
			break;
		case FORMAT_YUV422P_UV:
		case FORMAT_YUV422P_VU:
			offset[Y_PLANAR] = img_width * start_y + start_x;
			offset[U_PLANAR] = (img_width * start_y + start_x) / 2U;
			offset[V_PLANAR] = (img_width * start_y + start_x) / 2U;
			last_line_offset[Y_PLANAR] = img_width * (start_y + roi_height - 1U) + start_x;
			last_line_offset[U_PLANAR] = (img_width * (start_y + roi_height - 1U) + start_x) / 2U;
			last_line_offset[V_PLANAR] = (img_width * (start_y + roi_height - 1U) + start_x) / 2U;
			break;
		case FORMAT_YUV420SP_UV:
		case FORMAT_YUV420SP_VU:
			offset[Y_PLANAR] = img_width * start_y + start_x;
			offset[U_PLANAR] = img_width * start_y / 2U + start_x;
			last_line_offset[Y_PLANAR] = img_width * (start_y + roi_height - 1U) + start_x;
			last_line_offset[U_PLANAR] = img_width * (start_y / 2U + roi_height / 2U - 1U) + start_x;
			break;
		case FORMAT_YUV420P_UV:
		case FORMAT_YUV420P_VU:
			offset[Y_PLANAR] = img_width * start_y + start_x;
			offset[U_PLANAR] = (img_width * start_y / 2U + start_x) / 2U;
			offset[V_PLANAR] = (img_width * start_y / 2U + start_x) / 2U;
			last_line_offset[Y_PLANAR] = img_width * (start_y + roi_height - 1U) + start_x;
			last_line_offset[U_PLANAR] = (img_width * (start_y / 2U + roi_height / 2U - 1U) + start_x) / 2U;
			last_line_offset[V_PLANAR] = (img_width * (start_y / 2U + roi_height / 2U - 1U) + start_x) / 2U;
			break;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		case FORMAT_YUV422SP_UV_10_8_8:
		case FORMAT_YUV422SP_VU_10_8_8:
		case FORMAT_YUV422SP_UV_12_8_8:
		case FORMAT_YUV422SP_VU_12_8_8:
			offset[Y_PLANAR] = (img_width * start_y + start_x) * 2;
			offset[U_PLANAR] = img_width * start_y + start_x;
			last_line_offset[Y_PLANAR] = (img_width * (start_y + roi_height - 1) + start_x) * 2;
			last_line_offset[U_PLANAR] = img_width * (start_y + roi_height - 1) + start_x;
			break;
		case FORMAT_YUV420SP_UV_10_8_8:
		case FORMAT_YUV420SP_VU_10_8_8:
		case FORMAT_YUV420SP_UV_12_8_8:
		case FORMAT_YUV420SP_VU_12_8_8:
			offset[Y_PLANAR] = (img_width * start_y + start_x) * 2;
			offset[U_PLANAR] = img_width * start_y / 2 + start_x;
			last_line_offset[Y_PLANAR] = (img_width * (start_y + roi_height - 1) + start_x) * 2;
			last_line_offset[U_PLANAR] = img_width * (start_y / 2 + roi_height / 2 - 1) + start_x;
			break;
#endif
		default:
			IDU_ERR("[P%d][L%d] unsupport yuv format: %d.", idu_index, channel_id, yuv_format);
			break;
	}
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void idu_calc_addr(uint32_t idu_index, uint32_t channel_id)
{
	uint32_t offset[MAX_PLANAR] = {0};
	uint32_t last_line_offset[MAX_PLANAR] = {0};
	uint32_t i = 0;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	if (channel_id == (uint32_t)IDU_CHANNEL3 || channel_id == (uint32_t)IDU_CHANNEL4) {
		idu_calc_rgb_addr(idu_index, channel_id, offset, last_line_offset);
	} else {
		idu_calc_yuv_addr(idu_index, channel_id, offset, last_line_offset);
	}
#else
	idu_calc_yuv_addr(idu_index, channel_id, offset, last_line_offset);
#endif
	for (i = 0; i < (uint32_t)MAX_PLANAR; i++) {
		g_idu_addr_cfg[idu_index][channel_id].roi_offset[i] = offset[i];
		g_idu_addr_cfg[idu_index][channel_id].last_line_offset[i] = last_line_offset[i];
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	IDU_DBG("[P%d][L%d] roi address offset: [Y %u][U %u][V %u]", idu_index, channel_id, offset[Y_PLANAR],
		offset[U_PLANAR], offset[V_PLANAR]);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	IDU_DBG("[P%d][L%d] last line address offset: [Y %u][U %u][V %u]", idu_index, channel_id,
		last_line_offset[Y_PLANAR], last_line_offset[U_PLANAR], last_line_offset[V_PLANAR]);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	g_idu_addr_cfg[idu_index][channel_id].changed = false;
}
#ifdef __QNX__
 //coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_config_default_palette(uint32_t idu_index, uint32_t channel_id)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
#ifdef CONFIG_HOBOT_CHIP_J6X
	enum idu_reg_name target_reg = 0;
#endif
	uint32_t reg_value = 0;
	uint32_t i = 0;

	target_reg = (channel_id == (uint32_t)IDU_CHANNEL3) ? IDU_R_PALETTE_WR_RD3 : IDU_R_PALETTE_WR_RD4;
	for (i = 0; i < PALETTE_SRAM_SIZE; i++) {
		reg_value = IDU_SET_FIELD(IDU_R_PALETTE_WR_RD3_F_PALETTE_INDEX_WR_RD3, i, (uint32_t)0U);
		reg_value = IDU_SET_FIELD(IDU_R_PALETTE_WR_RD3_F_PALETTE_DATA_WR_RD3,
			i << IDU_PALETTE_DEFAULT_Y_OFFSET | IDU_PALETTE_DEFAULT_UV, reg_value);
		idu_write_reg(idu_index, target_reg, reg_value);
	}
#endif
	return 0;
}
#endif

static int32_t idu_hw_config_palette(uint32_t idu_index, uint32_t channel_id, uint32_t *palette_value,
				     uint32_t palette_size)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
#ifdef CONFIG_HOBOT_CHIP_J6X
	enum idu_reg_name target_reg = 0;
#endif
	uint32_t reg_value = 0;
	uint32_t i = 0;

	if (palette_size != PALETTE_SRAM_SIZE) {
		IDU_ERR("[P%d][L%d] palette size %d not match with hardware.", idu_index, channel_id,
			palette_size);
		return -EINVAL;
	}

#ifdef CONFIG_HOBOT_CHIP_J6X
	target_reg = (channel_id == (uint32_t)IDU_CHANNEL3) ? IDU_R_PALETTE_WR_RD3 : IDU_R_PALETTE_WR_RD4;
	for (i = 0; i < palette_size; i++) {
		reg_value = IDU_SET_FIELD(IDU_R_PALETTE_WR_RD3_F_PALETTE_INDEX_WR_RD3, i, (uint32_t)0U);
		if (g_idu_debug[idu_index]->user_palette) {
			reg_value = IDU_SET_FIELD(IDU_R_PALETTE_WR_RD3_F_PALETTE_DATA_WR_RD3, palette_value[i], reg_value);
		} else {
			reg_value = IDU_SET_FIELD(IDU_R_PALETTE_WR_RD3_F_PALETTE_DATA_WR_RD3,
				i << IDU_PALETTE_DEFAULT_Y_OFFSET | IDU_PALETTE_DEFAULT_UV, reg_value);
		}
			idu_write_reg(idu_index, target_reg, reg_value);
	}
#elif CONFIG_HOBOT_CHIP_J5
	for (i = 0; i < palette_size; i++) {
		reg_value = IDU_SET_FIELD(IDU_R_PALETTE_F_PALETTE_INDEX, i, 0);
		reg_value = IDU_SET_FIELD(IDU_R_PALETTE_F_PALETTE_DATA, i << 16 | 0x8080, reg_value);
		idu_write_reg(idu_index, IDU_R_PALETTE, reg_value);
	}
#endif
#endif

	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief obtain the version of the IDU hardware. The default value is 0x18.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[out] rev_num: pointer of revision number
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or the rev_num pointer is NULL.
 * @retval "0": succeed to get revision of idu through rev_num pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_get_revison(uint32_t idu_index, uint32_t *rev_num)
{
	if (idu_index >= IDU_DEV_NUM || NULL == rev_num) {
		IDU_ERR("[P%d]Invalid arguments!", idu_index);
		return -EINVAL;
	}
	*rev_num = idu_read_reg(idu_index, IDU_R_DE_REVISION);

	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure brightness/contrast/hue/saturation sub-block function in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] bchs: pointer of idu_bchs_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or the bchs structure pointer is NULL.
 * @retval "0": succeed to configure hardware bchs function according to bchs structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t idu_hw_config_bchs(uint32_t idu_index, struct idu_bchs_cfg *bchs)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint32_t pp_con1_value = 0, pp_con2_value = 0;

	if (idu_index >= IDU_DEV_NUM || NULL == bchs) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
	if (bchs->dirty) {
		pp_con1_value = idu_read_reg(idu_index, IDU_R_PP_CON_1);
		pp_con2_value = idu_read_reg(idu_index, IDU_R_PP_CON_2);

		/* Set brightness configuration */
		pp_con1_value = IDU_SET_FIELD(IDU_R_PP_CON_1_F_BRIGHT_EN, (uint32_t)bchs->bright_en, pp_con1_value);
		if(0U != bchs->bright_en)
			pp_con2_value = IDU_SET_FIELD(IDU_R_PP_CON_2_F_OFF_BRIGHT, (uint32_t)bchs->off_bright, pp_con2_value);

		/* Set contrast configuration */
		pp_con1_value = IDU_SET_FIELD(IDU_R_PP_CON_1_F_CON_EN, (uint32_t)bchs->contrast_en, pp_con1_value);
		if (0U != bchs->contrast_en) {
			pp_con1_value = IDU_SET_FIELD(IDU_R_PP_CON_1_F_CONTRAST, (uint32_t)bchs->contrast_val, pp_con1_value);
			pp_con2_value = IDU_SET_FIELD(IDU_R_PP_CON_2_F_OFF_CONTRAST, (uint32_t)bchs->off_contrast, pp_con2_value);
		}

		/* Set hue configuration */
		pp_con1_value = IDU_SET_FIELD(IDU_R_PP_CON_1_F_HUE_EN, (uint32_t)bchs->hue_en, pp_con1_value);
		if (bchs->hue_en) {
			pp_con1_value = IDU_SET_FIELD(IDU_R_PP_CON_1_F_THETA_SIGN, (uint32_t)bchs->theta_sign, pp_con1_value);
			pp_con2_value = IDU_SET_FIELD(IDU_R_PP_CON_2_F_THETA_ABS, (uint32_t)bchs->theta_abs, pp_con2_value);
		}

		/* Set saturation configuration */
		pp_con1_value = IDU_SET_FIELD(IDU_R_PP_CON_1_F_SAT_EN, (uint32_t)bchs->saturation_en, pp_con1_value);
		if(bchs->saturation_en)
			pp_con2_value = IDU_SET_FIELD(IDU_R_PP_CON_2_F_SATURATION, (uint32_t)bchs->saturation_val, pp_con2_value);

		idu_write_reg(idu_index, IDU_R_PP_CON_1, pp_con1_value);
		idu_write_reg(idu_index, IDU_R_PP_CON_2, pp_con2_value);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		bchs->dirty = false;
	}
#endif
	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure dither sub-block function in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] dither: pointer of idu_dither_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or the dither structure pointer is NULL.
 * @retval "0": succeed to configure hardware dither function according to dither structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_config_dither(uint32_t idu_index, struct idu_dither_cfg *dither)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM || NULL == dither) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
	if (dither->dirty) {
		value = idu_read_reg(idu_index, IDU_R_PP_CON_1);
		value = IDU_SET_FIELD(IDU_R_PP_CON_1_F_DITHERING_EN, (uint32_t)dither->enable, value);
		if (dither->enable)
			value = IDU_SET_FIELD(IDU_R_PP_CON_1_F_DITHERING_FLAG, (uint32_t)dither->dither_flag, value);
		idu_write_reg(idu_index, IDU_R_PP_CON_1, value);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		dither->dirty = false;
	}
#endif
	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure gamma sub-block function in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] gamma: pointer of idu_gamma_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or the gamma structure pointer is NULL.
 * @retval "0": succeed to configure hardware gamma function according to gamma structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_hw_config_gamma(uint32_t idu_index, struct idu_gamma_cfg *gamma)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM || NULL == gamma) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	if (gamma->dirty) {
		value = idu_read_reg(idu_index, IDU_R_PP_CON_1);
		value = IDU_SET_FIELD(IDU_R_PP_CON_1_F_GAMMA_ENABLE, (uint32_t)gamma->enable, value);
		idu_write_reg(idu_index, IDU_R_PP_CON_1, value);

		if (gamma->enable) {
			idu_write_reg(idu_index, IDU_R_GAMMA_X1_X4_R, gamma->gamma_val[SEG_X1_X4][CH_R]);
			idu_write_reg(idu_index, IDU_R_GAMMA_X5_X8_R, gamma->gamma_val[SEG_X5_X8][CH_R]);
			idu_write_reg(idu_index, IDU_R_GAMMA_X9_X12_R, gamma->gamma_val[SEG_X9_X12][CH_R]);
			idu_write_reg(idu_index, IDU_R_GAMMA_X13_X15_R, gamma->gamma_val[SEG_X13_X15][CH_R]);


			idu_write_reg(idu_index, IDU_R_GAMMA_X1_X4_G, gamma->gamma_val[SEG_X1_X4][CH_G]);
			idu_write_reg(idu_index, IDU_R_GAMMA_X5_X8_G, gamma->gamma_val[SEG_X5_X8][CH_G]);
			idu_write_reg(idu_index, IDU_R_GAMMA_X9_X12_G, gamma->gamma_val[SEG_X9_X12][CH_G]);
			idu_write_reg(idu_index, IDU_R_GAMMA_X13_X15_G, gamma->gamma_val[SEG_X13_X15][CH_G]);

			idu_write_reg(idu_index, IDU_R_GAMMA_X1_X4_B, gamma->gamma_val[SEG_X1_X4][CH_B]);
			idu_write_reg(idu_index, IDU_R_GAMMA_X5_X8_B, gamma->gamma_val[SEG_X5_X8][CH_B]);
			idu_write_reg(idu_index, IDU_R_GAMMA_X9_X12_B, gamma->gamma_val[SEG_X9_X12][CH_B]);
			idu_write_reg(idu_index, IDU_R_GAMMA_X13_X15_B, gamma->gamma_val[SEG_X13_X15][CH_B]);

			idu_write_reg(idu_index, IDU_R_GAMMA_Y1_Y3_R, gamma->gamma_val[SEG_Y1_Y4][CH_R]);
			idu_write_reg(idu_index, IDU_R_GAMMA_Y4_Y7_R, gamma->gamma_val[SEG_Y5_Y8][CH_R]);
			idu_write_reg(idu_index, IDU_R_GAMMA_Y8_Y11_R, gamma->gamma_val[SEG_Y9_Y12][CH_R]);
			idu_write_reg(idu_index, IDU_R_GAMMA_Y12_Y15_R, gamma->gamma_val[SEG_Y13_Y15][CH_R]);

			idu_write_reg(idu_index, IDU_R_GAMMA_Y1_Y3_G, gamma->gamma_val[SEG_Y1_Y4][CH_G]);
			idu_write_reg(idu_index, IDU_R_GAMMA_Y4_Y7_G, gamma->gamma_val[SEG_Y5_Y8][CH_G]);
			idu_write_reg(idu_index, IDU_R_GAMMA_Y8_Y11_G, gamma->gamma_val[SEG_Y9_Y12][CH_G]);
			idu_write_reg(idu_index, IDU_R_GAMMA_Y12_Y15_G, gamma->gamma_val[SEG_Y13_Y15][CH_G]);

			idu_write_reg(idu_index, IDU_R_GAMMA_Y1_Y3_B, gamma->gamma_val[SEG_Y1_Y4][CH_B]);
			idu_write_reg(idu_index, IDU_R_GAMMA_Y4_Y7_B, gamma->gamma_val[SEG_Y5_Y8][CH_B]);
			idu_write_reg(idu_index, IDU_R_GAMMA_Y8_Y11_B, gamma->gamma_val[SEG_Y9_Y12][CH_B]);
			idu_write_reg(idu_index, IDU_R_GAMMA_Y12_Y15_B, gamma->gamma_val[SEG_Y13_Y15][CH_B]);

			idu_write_reg(idu_index, IDU_R_GAMMA_Y16_RGB, gamma->gamma_y16);
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		gamma->dirty = false;
	}
#endif
	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure keycolor low/high value of specified channel in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] channel_id: channel index to be configured
 * @param[in] keycolor: pointer of idu_keycolor_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index and channel id passed in is out of range or the keycolor structure pointer is NULL.
 * @retval "0": succeed to configure hardware keycolor value of specified channel according to keycolor structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_hw_config_keycolor(uint32_t idu_index, uint32_t channel_id, struct idu_keycolor_cfg *keycolor)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)

	if (idu_index >= IDU_DEV_NUM || channel_id >= (uint32_t)IDU_CHANNEL_NUM || NULL == keycolor) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
	if (keycolor->dirty) {
#ifdef CONFIG_HOBOT_CHIP_J6X
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		idu_write_reg(idu_index, (uint32_t)IDU_R_KEY_COLOR_LOW_RD1 - channel_id * 2U, keycolor->low);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		idu_write_reg(idu_index, (uint32_t)IDU_R_KEY_COLOR_HIGH_RD1 - channel_id * 2U, keycolor->high);
#elif CONFIG_HOBOT_CHIP_J5
		idu_write_reg(idu_index, IDU_R_KEY_COLOR_RD1 - channel_id, keycolor->keycolor);
#endif
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		keycolor->dirty = false;
	}
#endif
	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure alpha blending related parameters of specified channel in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] channel_id: channel index to be configured
 * @param[in] cfg: pointer of idu_alpha_blending_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index and channel id passed in is out of range or the cfg structure pointer is NULL.
 * @retval "0": succeed to configure hardware alpha blending related parameters of specified channel according to cfg structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t idu_hw_config_alpha_blend(uint32_t idu_index, uint32_t channel_id, struct idu_alpha_blending_cfg *cfg)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint32_t value = 0;
	uint32_t alpha_value = 0;
	enum idu_field_name target_field = 0;

	if (idu_index >= (uint32_t)IDU_DEV_NUM || channel_id >= (uint32_t)IDU_CHANNEL_NUM || NULL == cfg) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
	if (cfg->dirty) {
#ifdef CONFIG_HOBOT_CHIP_J6X
		value = idu_read_reg(idu_index, IDU_R_OVERLAY_PRI);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_field = (uint32_t)IDU_R_OVERLAY_PRI_F_LAYER_PRIORITY1 - (uint32_t)cfg->priority;
		value = IDU_SET_FIELD(target_field, channel_id, value);
		idu_write_reg(idu_index, IDU_R_OVERLAY_PRI, value);

		value = idu_read_reg(idu_index, IDU_R_OVERLAY_MODE);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_field = (uint32_t)IDU_R_OVERLAY_MODE_F_EN_OVERLAY_PRI1 - (uint32_t)cfg->priority;
		value = IDU_SET_FIELD(target_field, (uint32_t)cfg->ov_en, value);
		if (cfg->ov_en) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			target_field = (uint32_t)IDU_R_OVERLAY_MODE_F_OV_MODE_PRI1 - (uint32_t)cfg->priority;
			value = IDU_SET_FIELD(target_field, (uint32_t)cfg->ov_mode, value);
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_field = (uint32_t)IDU_R_OVERLAY_MODE_F_EN_ALPHA_PRI1 - (uint32_t)cfg->priority;
		value = IDU_SET_FIELD(target_field, (uint32_t)cfg->alpha_en, value);
		if (cfg->alpha_en) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			target_field = (uint32_t)IDU_R_OVERLAY_MODE_F_ALPHA_SELECT_PRI1 - (uint32_t)cfg->priority;
			value = IDU_SET_FIELD(target_field, (uint32_t)cfg->alpha_sel, value);

			if (channel_id < (uint32_t)IDU_CHANNEL5) {
				alpha_value = idu_read_reg(idu_index, IDU_R_ALPHA_VALUE0);
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
				target_field = (uint32_t)IDU_R_ALPHA_VALUE0_F_ALPHA_RD1 - channel_id;
				alpha_value = IDU_SET_FIELD(target_field, cfg->global_alpha, alpha_value);
				idu_write_reg(idu_index, IDU_R_ALPHA_VALUE0, alpha_value);
			} else {
				alpha_value = idu_read_reg(idu_index, IDU_R_ALPHA_VALUE1);
				if ((uint32_t)IDU_CHANNEL5 == channel_id)
					target_field = IDU_R_ALPHA_VALUE1_F_ALPHA_RD5;
				else
					target_field = IDU_R_ALPHA_VALUE1_F_ALPHA_RD6;
				alpha_value = IDU_SET_FIELD(target_field, cfg->global_alpha, alpha_value);
				idu_write_reg(idu_index, IDU_R_ALPHA_VALUE1, alpha_value);
			}
		}
		idu_write_reg(idu_index, IDU_R_OVERLAY_MODE, value);
#elif CONFIG_HOBOT_CHIP_J5
		value = idu_read_reg(idu_index, IDU_R_OVERLAY_OPT);
		target_field = IDU_R_OVERLAY_OPT_F_LAYER_PRIORITY_1 - cfg->priority;
		value = IDU_SET_FIELD(target_field, channel_id, value);
		idu_write_reg(idu_index, IDU_R_OVERLAY_OPT, value);

		value = idu_read_reg(idu_index, IDU_R_OVERLAY_OPT);
		target_field = IDU_R_OVERLAY_OPT_F_OV_MODE_PRI1 - cfg->priority;
		value = IDU_SET_FIELD(target_field, cfg->ov_en, value);
		if (cfg->ov_en) {
			target_field = IDU_R_OVERLAY_OPT_F_OV_MODE_PRI1 - cfg->priority;
			value = IDU_SET_FIELD(target_field, cfg->ov_mode, value);
		}

		target_field = IDU_R_OVERLAY_OPT_F_EN_ALPHA_PRI1 - cfg->priority;
		value = IDU_SET_FIELD(target_field, cfg->alpha_en, value);
		if (cfg->alpha_en) {
			target_field = IDU_R_OVERLAY_OPT_F_ALPHA_SELECT_PRI1 - cfg->priority;
			value = IDU_SET_FIELD(target_field, cfg->alpha_sel, value);

			alpha_value = idu_read_reg(idu_index, IDU_R_ALPHA_VALUE);
			target_field = IDU_R_ALPHA_VALUE_F_ALPHA_RD1 - channel_id;
			alpha_value = IDU_SET_FIELD(target_field, cfg->global_alpha, alpha_value);
			idu_write_reg(idu_index, IDU_R_ALPHA_VALUE, alpha_value);
		}
		idu_write_reg(idu_index, IDU_R_OVERLAY_OPT, value);
#endif
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cfg->dirty = false;
	}
#endif
	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure display position of specified channel in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] channel_id: channel index to be configured
 * @param[in] pos: pointer of idu_position_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index and channel id passed in is out of range or the pos structure pointer is NULL.
 * @retval "0": succeed to configure hardware display position of specified channel according to pos structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_hw_config_position(uint32_t idu_index, uint32_t channel_id, struct idu_position_cfg *pos)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	enum idu_reg_name target_reg = 0;
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM || channel_id >= (uint32_t)IDU_CHANNEL_NUM || NULL == pos) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
	if (pos->dirty) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_reg = (uint32_t)IDU_R_DISPLAY_POSTION_RD1 - channel_id;
		value = idu_read_reg(idu_index, target_reg);
		value = IDU_SET_FIELD(IDU_R_DISPLAY_POSTION_RD1_F_LAYER_LEFT_X_RD1, pos->xposition, value);
		value = IDU_SET_FIELD(IDU_R_DISPLAY_POSTION_RD1_F_LAYER_TOP_Y_RD1, pos->yposition, value);
		idu_write_reg(idu_index, target_reg, value);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		pos->dirty = false;
	}
#endif
	return 0;
}

#ifdef CONFIG_HOBOT_CHIP_J6X
/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure upscaling sub-block function of specified channel in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] channel_id: channel index to be configured
 * @param[in] scaling: pointer of idu_scaling_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index and channel id passed in is out of range or the scaling structure pointer is NULL.
 * @retval "0": succeed to configure hardware scaling function of specified channel according to scaling structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t idu_hw_config_scaling(uint32_t idu_index, enum idu_input_channel channel_id, struct idu_scaling_cfg *scaling)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint32_t offset = 0;
	enum idu_field_name target_field = 0;
	enum idu_reg_name target_reg = 0;
	uint32_t config = 0, value = 0;

	if (idu_index >= IDU_DEV_NUM || (uint32_t)channel_id >= (uint32_t)IDU_CHANNEL_NUM || NULL == scaling) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
	if ((uint32_t)channel_id == (uint32_t)IDU_CHANNEL3 || (uint32_t)channel_id == (uint32_t)IDU_CHANNEL4) {
		IDU_ERR("[P%d][L%d]don't support scaling.", idu_index, (uint32_t)channel_id + 1U);
		return -EINVAL;
	}
	if (scaling->dirty) {
		if ((uint32_t)channel_id == (uint32_t)IDU_CHANNEL1 || (uint32_t)channel_id == (uint32_t)IDU_CHANNEL2)
			offset = (uint32_t)channel_id;
		else
			offset = (uint32_t)channel_id - 2U;
		config = idu_read_reg(idu_index, IDU_R_UP_SCALING_CON);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_field = (uint32_t)IDU_R_UP_SCALING_CON_F_UP_SCALING_EN_RD1 - offset;
		config = IDU_SET_FIELD(target_field, (uint32_t)scaling->enable, config);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_field = (uint32_t)IDU_R_UP_SCALING_CON_F_ALGORITHM_SELECT_RD1 - offset;
		config = IDU_SET_FIELD(target_field, (uint32_t)scaling->algorithm, config);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_reg = (uint32_t)IDU_R_STEP_UP_RD1 - offset;
		value = idu_read_reg(idu_index, target_reg);
		value = IDU_SET_FIELD(IDU_R_STEP_UP_RD1_F_STEP_X_RD1, scaling->step_x, value);
		value = IDU_SET_FIELD(IDU_R_STEP_UP_RD1_F_STEP_Y_RD1, scaling->step_y, value);
		idu_write_reg(idu_index, target_reg, value);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_reg = (uint32_t)IDU_R_TGT_SIZE_UP_RD1 - offset;
		value = idu_read_reg(idu_index, target_reg);
		value = IDU_SET_FIELD(IDU_R_TGT_SIZE_UP_RD1_F_TGT_WIDTH_RD1, scaling->dst_width, value);
		value = IDU_SET_FIELD(IDU_R_TGT_SIZE_UP_RD1_F_TGT_HEIGHT_RD1, scaling->dst_height, value);
		idu_write_reg(idu_index, target_reg, value);

		idu_write_reg(idu_index, IDU_R_UP_SCALING_CON, config);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		scaling->dirty = false;
	}
#endif
	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure upscaling sub-block function of specified channel in IDU hardware, stepx/y and algo will be auto set in this function.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] channel_id: channel index to be configured
 * @param[in] scaling: pointer of idu_scaling_ex_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index and channel id passed in is out of range or the scaling structure pointer is NULL.
 * @retval "0": succeed to configure hardware scaling function of specified channel according to scaling structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t idu_hw_config_scaling_ex(uint32_t idu_index, uint32_t channel_id, struct idu_scaling_ex_cfg *scaling)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint32_t offset = 0;
	enum idu_field_name target_field = 0;
	enum idu_reg_name target_reg = 0;
	uint32_t config = 0, value = 0;
	uint32_t step_x = 0, step_y = 0;
	enum idu_scale_algoritm_e algo = ALGO_BILINEAR;
	uint32_t src_width = g_idu_addr_cfg[idu_index][channel_id].roi_width;
	uint32_t src_height = g_idu_addr_cfg[idu_index][channel_id].roi_height;

	if (idu_index >= IDU_DEV_NUM || channel_id >= (uint32_t)IDU_CHANNEL_NUM || NULL == scaling) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	if (channel_id == (uint32_t)IDU_CHANNEL1 || channel_id == (uint32_t)IDU_CHANNEL2)
		offset = channel_id;
	else
		offset = channel_id - 2U;

	if (scaling->dirty) {
		if (scaling->enable == 0u) {
			scaling->dst_width = src_width;
			scaling->dst_height = src_height;
		}

		if (scaling->dst_width < src_width || scaling->dst_height < src_height) {
			IDU_ERR("[P%d][L%d] scaling dst size out of range.", idu_index, channel_id + 1U);
			return -EINVAL;
		}
		/* calculate step_x and step_y */
		step_x = 4096U * (src_width - 1U) / (scaling->dst_width - 1U);
		step_y = 4096U * (src_height - 1U) / (scaling->dst_height - 1U);
		/* recommend algo. */
		if (src_width > 1440U || src_height == scaling->dst_height)
			algo = ALGO_BILINEAR;
		else if (scaling->dst_width / src_width > 2U || scaling->dst_height / src_height > 2U)
			algo = ALGO_DDT;
		else
			algo = ALGO_BILINEAR;

		config = idu_read_reg(idu_index, IDU_R_UP_SCALING_CON);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_field = (uint32_t)IDU_R_UP_SCALING_CON_F_UP_SCALING_EN_RD1 - offset;
		config = IDU_SET_FIELD(target_field, (uint32_t)scaling->enable, config);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_field = (uint32_t)IDU_R_UP_SCALING_CON_F_ALGORITHM_SELECT_RD1 - offset;
		config = IDU_SET_FIELD(target_field, (uint32_t)algo, config);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_reg = (uint32_t)IDU_R_STEP_UP_RD1 - offset;
		value = idu_read_reg(idu_index, target_reg);
		value = IDU_SET_FIELD(IDU_R_STEP_UP_RD1_F_STEP_X_RD1, step_x, value);
		value = IDU_SET_FIELD(IDU_R_STEP_UP_RD1_F_STEP_Y_RD1, step_y, value);
		idu_write_reg(idu_index, target_reg, value);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_reg = (uint32_t)IDU_R_TGT_SIZE_UP_RD1 - offset;
		value = idu_read_reg(idu_index, target_reg);
		value = IDU_SET_FIELD(IDU_R_TGT_SIZE_UP_RD1_F_TGT_WIDTH_RD1, scaling->dst_width, value);
		value = IDU_SET_FIELD(IDU_R_TGT_SIZE_UP_RD1_F_TGT_HEIGHT_RD1, scaling->dst_height, value);
		idu_write_reg(idu_index, target_reg, value);

		idu_write_reg(idu_index, IDU_R_UP_SCALING_CON, config);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		scaling->dirty = false;
	}
#endif
	return 0;
}
#elif CONFIG_HOBOT_CHIP_J5
/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure upscaling sub-block function of specified channel in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] channel_id: channel index to be configured
 * @param[in] scaling: pointer of idu_scaling_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index and channel id passed in is out of range or the scaling structure pointer is NULL.
 * @retval "0": succeed to configure hardware scaling function of specified channel according to scaling structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_hw_config_scaling(uint32_t idu_index, struct idu_scaling_cfg *scaling)
{
	uint32_t config = 0, value = 0;

	if (idu_index >= IDU_DEV_NUM || NULL == scaling) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	if (scaling->dirty) {
		config = idu_read_reg(idu_index, IDU_R_PP_CON_1);
		config = IDU_SET_FIELD(IDU_R_PP_CON_1_F_UP_SCALING_EN, scaling->enable, config);

		if (scaling->enable) {
			config = IDU_SET_FIELD(IDU_R_PP_CON_1_F_ALGORITHM_SELECT, scaling->algorithm, config);
			idu_write_reg(idu_index, IDU_R_PP_CON_1, config);


			value = idu_read_reg(idu_index, IDU_R_STEP_UP);
			value = IDU_SET_FIELD(IDU_R_STEP_UP_F_STEP_X, scaling->step_x, value);
			value = IDU_SET_FIELD(IDU_R_STEP_UP_F_STEP_Y, scaling->step_y, value);
			idu_write_reg(idu_index, IDU_R_STEP_UP, value);

			value = idu_read_reg(idu_index, IDU_R_SRC_SIZE_UP);
			value = IDU_SET_FIELD(IDU_R_SRC_SIZE_UP_F_SRC_WIDTH, scaling->src_width, value);
			value = IDU_SET_FIELD(IDU_R_SRC_SIZE_UP_F_SRC_HEIGHT, scaling->src_height, value);
			idu_write_reg(idu_index, IDU_R_SRC_SIZE_UP, value);

			value = idu_read_reg(idu_index, IDU_R_TGT_SIZE_UP);
			value = IDU_SET_FIELD(IDU_R_TGT_SIZE_UP_F_TGT_WIDTH, scaling->dst_width, value);
			value = IDU_SET_FIELD(IDU_R_TGT_SIZE_UP_F_TGT_HEIGHT, scaling->dst_height, value);
			idu_write_reg(idu_index, IDU_R_TGT_SIZE_UP, value);
		}
		idu_write_reg(idu_index, IDU_R_PP_CON_1, config);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		scaling->dirty = false;
	}

	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure upscaling sub-block function of specified channel in IDU hardware, stepx/y and algo will be auto set in this function.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] channel_id: channel index to be configured
 * @param[in] scaling: pointer of idu_scaling_ex_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index and channel id passed in is out of range or the scaling structure pointer is NULL.
 * @retval "0": succeed to configure hardware scaling function of specified channel according to scaling structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_hw_config_scaling_ex(uint32_t idu_index, struct idu_scaling_ex_cfg *scaling)
{
	uint32_t config = 0, value = 0;
	uint32_t step_x = 0, step_y = 0;
	enum idu_scale_algoritm_e algo = ALGO_BILINEAR;

	if (idu_index >= IDU_DEV_NUM || NULL == scaling) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	if (scaling->dirty) {
		if (scaling->dst_width < scaling->src_width || scaling->dst_height < scaling->src_height) {
			IDU_ERR("[P%d] scaling dst size out of range.", idu_index);
			return -EINVAL;
		}

		/* calculate step_x and step_y */
		step_x = 4096 * (scaling->src_width - 1) / (scaling->dst_width - 1);
		step_y = 4096 * (scaling->src_height - 1) / (scaling->dst_height - 1);
		/* recomend algo. */
		if (scaling->src_width > 960 || scaling->src_height == scaling->dst_height)
			algo = ALGO_BILINEAR;
		else if (scaling->dst_width / scaling->src_width > 2 || scaling->dst_height / scaling->src_height > 2)
			algo = ALGO_DDT;
		else
			algo = ALGO_BILINEAR;

		config = idu_read_reg(idu_index, IDU_R_PP_CON_1);
		config = IDU_SET_FIELD(IDU_R_PP_CON_1_F_UP_SCALING_EN, scaling->enable, config);

		if (scaling->enable) {
			config = IDU_SET_FIELD(IDU_R_PP_CON_1_F_ALGORITHM_SELECT, algo, config);

			value = idu_read_reg(idu_index, IDU_R_STEP_UP);
			value = IDU_SET_FIELD(IDU_R_STEP_UP_F_STEP_X, step_x, value);
			value = IDU_SET_FIELD(IDU_R_STEP_UP_F_STEP_Y, step_y, value);
			idu_write_reg(idu_index, IDU_R_STEP_UP, value);

			value = idu_read_reg(idu_index, IDU_R_SRC_SIZE_UP);
			value = IDU_SET_FIELD(IDU_R_SRC_SIZE_UP_F_SRC_WIDTH, scaling->dst_width, value);
			value = IDU_SET_FIELD(IDU_R_SRC_SIZE_UP_F_SRC_HEIGHT, scaling->dst_height, value);
			idu_write_reg(idu_index, IDU_R_SRC_SIZE_UP, value);
		}
		idu_write_reg(idu_index, IDU_R_PP_CON_1, config);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		scaling->dirty = false;
	}

	return 0;
}
#endif

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure roi sub-block function of specified channel in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] channel_id: channel index to be configured
 * @param[in] roi: pointer of idu_roi_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index and channel id passed in is out of range or the roi structure pointer is NULL.
 * @retval "0": succeed to configure hardware roi function of specified channel according to roi structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_hw_config_roi(uint32_t idu_index, uint32_t channel_id, struct idu_roi_cfg *roi)
{
	enum idu_reg_name target_reg = 0;
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM || channel_id >= (uint32_t)IDU_CHANNEL_NUM || NULL == roi) {
		IDU_ERR("[P%d][L%d] invalid arguments!", idu_index, channel_id);
		return -EINVAL;
	}
	if (roi->dirty) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_reg = (uint32_t)IDU_R_CROPPED_WINDOW_RD1 - channel_id;
		value = idu_read_reg(idu_index, target_reg);
		value = IDU_SET_FIELD(IDU_R_CROPPED_WINDOW_RD1_F_WINDOW_WIDTH_RD1, roi->width, value);
		value = IDU_SET_FIELD(IDU_R_CROPPED_WINDOW_RD1_F_WINDOW_HEIGHT_RD1, roi->height, value);
		idu_write_reg(idu_index, target_reg, value);

		g_idu_addr_cfg[idu_index][channel_id].roi_x = roi->x;
		g_idu_addr_cfg[idu_index][channel_id].roi_y = roi->y;
		g_idu_addr_cfg[idu_index][channel_id].roi_width = roi->width;
		g_idu_addr_cfg[idu_index][channel_id].roi_height = roi->height;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		g_idu_addr_cfg[idu_index][channel_id].changed = true;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		roi->dirty = false;
	}

	return 0;
}

int32_t idu_hw_config_channel_enable(uint32_t idu_index, uint32_t channel_id, uint32_t enable)
{
	enum idu_field_name target_field = 0;
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM || channel_id >= (uint32_t)IDU_CHANNEL_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

#ifdef CONFIG_HOBOT_CHIP_J6X
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	target_field = (uint32_t)IDU_R_OVERLAY_PRI_F_EN_RD_CHANNEL1 - channel_id;
	value = idu_read_reg(idu_index, IDU_R_OVERLAY_PRI);
	value = IDU_SET_FIELD(target_field, enable, value);
	idu_write_reg(idu_index, IDU_R_OVERLAY_PRI, value);
#elif CONFIG_HOBOT_CHIP_J5
	target_field = IDU_R_OVERLAY_OPT_F_EN_RD_CHANNEL1 - channel_id;
	value = idu_read_reg(idu_index, IDU_R_OVERLAY_OPT);
	value = IDU_SET_FIELD(target_field, enable, value);
	idu_write_reg(idu_index, IDU_R_OVERLAY_OPT, value);
#endif

	return 0;
}

int32_t idu_hw_config_mirror_enable(uint32_t idu_index, uint32_t channel_id, uint32_t enable)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	enum idu_field_name target_field = 0;
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM || channel_id >= (uint32_t)IDU_CHANNEL_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

#ifdef CONFIG_HOBOT_CHIP_J6X
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	target_field = (uint32_t)IDU_R_MIRROR_EN_F_MIRROR_ENABLE_LAYER1 - channel_id;
	value = idu_read_reg(idu_index, IDU_R_MIRROR_EN);
	value = IDU_SET_FIELD(target_field, (uint32_t)enable, value);
	idu_write_reg(idu_index, IDU_R_MIRROR_EN, value);
#endif
#endif
	return 0;
}

int32_t idu_hw_config_flip_enable(uint32_t idu_index, uint32_t channel_id, uint32_t enable)
{
	enum idu_field_name target_field = 0;
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM || channel_id >= (uint32_t)IDU_CHANNEL_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

#ifdef CONFIG_HOBOT_CHIP_J6X
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	target_field = (uint32_t)IDU_R_FLIP_EN_F_FLIP_ENABLE_LAYER1 - channel_id;
	value = idu_read_reg(idu_index, IDU_R_FLIP_EN);
	value = IDU_SET_FIELD(target_field, (uint32_t)enable, value);
	idu_write_reg(idu_index, IDU_R_FLIP_EN, value);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	g_idu_addr_cfg[idu_index][channel_id].flip_en = enable;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	g_idu_addr_cfg[idu_index][channel_id].changed = true;
#endif

	return 0;
}

static int32_t idu_hw_config_bt(uint32_t idu_index, uint32_t enable)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	value = idu_read_reg(idu_index, IDU_R_FORMAT_ORGANIZATION);
	value = IDU_SET_FIELD(IDU_R_FORMAT_ORGANIZATION_F_BT601_709_SEL, enable,
			value);
	idu_write_reg(idu_index, IDU_R_FORMAT_ORGANIZATION, value);
#endif
	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure basic parameters such as image width, height, format and others of specified channel in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] channel_id: channel index to be configured
 * @param[in] base: pointer of idu_channel_base_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index and channel id passed in is out of range or the base structure pointer is NULL.
 * @retval "0": succeed to configure hardware base function of specified channel according to base structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t idu_hw_config_base(uint32_t idu_index, uint32_t channel_id, struct idu_channel_base_cfg *base)
{
	enum idu_field_name target_field = 0;
	enum idu_reg_name target_reg = 0;
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM || channel_id >= (uint32_t)IDU_CHANNEL_NUM || NULL == base) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
	if (base->dirty) {
#ifdef CONFIG_HOBOT_CHIP_J6X
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_reg = (uint32_t)IDU_R_IMAGE_WIDTH_FBUF_RD1 - channel_id;
		idu_write_reg(idu_index, target_reg, base->img_width);
		g_idu_addr_cfg[idu_index][channel_id].img_width = base->img_width;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_reg = (uint32_t)IDU_R_THRESHOLD_RD2_1 - channel_id / 2U;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_field = (uint32_t)IDU_R_THRESHOLD_RD2_1_F_THRESHOLD_RD1 - channel_id % 2U;
		value = idu_read_reg(idu_index, target_reg);
		value = IDU_SET_FIELD(target_field, base->threshold, value);
		idu_write_reg(idu_index, target_reg, value);

		value = idu_read_reg(idu_index, IDU_R_FORMAT_ORGANIZATION);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_field = (uint32_t)IDU_R_FORMAT_ORGANIZATION_F_IMAGE_FORMAT_ORG_RD1 - channel_id;
		value = IDU_SET_FIELD(target_field, base->format, value);
		g_idu_addr_cfg[idu_index][channel_id].format = base->format;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		if (channel_id == (uint32_t)IDU_CHANNEL3 || channel_id == (uint32_t)IDU_CHANNEL4) {
			if (base->format == (uint32_t)FORMAT_ARGB8888 || base->format == (uint32_t)FORMAT_RGBA8888) {
				if (channel_id == (uint32_t)IDU_CHANNEL3)
					value = IDU_SET_FIELD(IDU_R_FORMAT_ORGANIZATION_F_ENDIAN_SEL_RD3,
								base->endian_sel, value);
				else
					value = IDU_SET_FIELD(IDU_R_FORMAT_ORGANIZATION_F_ENDIAN_SEL_RD4,
								base->endian_sel, value);
			}

			if (base->format == (uint32_t)FORMAT_RGB565) {
				if (channel_id == (uint32_t)IDU_CHANNEL3)
					value = IDU_SET_FIELD(IDU_R_FORMAT_ORGANIZATION_F_RGB565_CONVERT_SEL_RD3,
								base->rgb565_convert_sel, value);
				else
					value = IDU_SET_FIELD(IDU_R_FORMAT_ORGANIZATION_F_RGB565_CONVERT_SEL_RD4,
								base->rgb565_convert_sel, value);
			}

			if (base->format == (uint32_t)FORMAT_8BPP) {
#ifdef __linux__
				idu_hw_config_palette(idu_index, channel_id, base->palette, PALETTE_SRAM_SIZE);
#elif __QNX__
				idu_hw_config_default_palette(idu_index, channel_id);
#endif
			}

		}
#endif
		idu_write_reg(idu_index, IDU_R_FORMAT_ORGANIZATION, value);

#elif CONFIG_HOBOT_CHIP_J5

		if (base->enable) {
			target_reg = IDU_R_IMAGE_WIDTH_FBUF_RD1 - channel_id;
			idu_write_reg(idu_index, target_reg, base->img_width);
			g_idu_addr_cfg[idu_index][channel_id].img_width = base->img_width;

			target_reg = IDU_R_THRESHOLD_RD2_1 - channel_id / 2;// 0 1 2 3 -> 0 0 1 1
			target_field = IDU_R_THRESHOLD_RD2_1_F_THRESHOLD_RD1 - channel_id % 2;// 0 1 2 3 -> 0 1 0 1
			value = idu_read_reg(idu_index, target_reg);
			value = IDU_SET_FIELD(target_field, base->threshold, value);
			idu_write_reg(idu_index, target_reg, value);

			value = idu_read_reg(idu_index, IDU_R_FORMAT_ORGANIZATION);
			target_field = IDU_R_FORMAT_ORGANIZATION_F_IMAGE_FORMAT_ORG_RD1 - channel_id;
			value = IDU_SET_FIELD(target_field, base->format, value);
			g_idu_addr_cfg[idu_index][channel_id].format = base->format;

			if (channel_id == IDU_CHANNEL3 || channel_id == IDU_CHANNEL4) {
				if (base->format == FORMAT_ARGB8888 || base->format == FORMAT_RGBA8888)
					value = IDU_SET_FIELD(IDU_R_FORMAT_ORGANIZATION_F_ENDIAL_SEL,
							      base->endian_sel, value);

				if (base->format == FORMAT_RGB565)
					value = IDU_SET_FIELD(IDU_R_FORMAT_ORGANIZATION_F_RGB565_CONVERT_SEL,
							      base->rgb565_convert_sel, value);

				value = IDU_SET_FIELD(IDU_R_FORMAT_ORGANIZATION_F_BT601_709_SEL, base->bt601_709_sel,
						      value);

				if (base->format == FORMAT_8BPP) {
#ifdef __linux__
					idu_hw_config_palette(idu_index, channel_id, base->palette, PALETTE_SRAM_SIZE);
#elif __QNX__
					idu_hw_config_default_palette(idu_index, channel_id);
#endif
				}
			}
			idu_write_reg(idu_index, IDU_R_FORMAT_ORGANIZATION, value);
		}
#endif
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		base->dirty = false;
	}

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t idu_hw_reset_rd_config(uint32_t idu_index, uint32_t channel_id)
{
	uint32_t target_field = 0;
	enum idu_reg_name target_reg = 0;
	uint32_t value = 0;
	uint32_t offset = 0;

	if (idu_index >= IDU_DEV_NUM || channel_id >= (uint32_t)IDU_CHANNEL_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);

		return -EINVAL;
	}
#ifdef  CONFIG_HOBOT_CHIP_J5
	target_field = IDU_R_OVERLAY_OPT_F_EN_RD_CHANNEL1 - channel_id;
	value = idu_read_reg(idu_index, IDU_R_OVERLAY_OPT);
	value = IDU_SET_FIELD(target_field, 0, value);
	idu_write_reg(idu_index, IDU_R_OVERLAY_OPT, value);
#endif
	value = IDU_SET_FIELD((uint32_t)IDU_R_CROPPED_WINDOW_RD1_F_WINDOW_WIDTH_RD1 - channel_id * 2U, (uint32_t)0U, (uint32_t)0U);
	value = IDU_SET_FIELD((uint32_t)IDU_R_CROPPED_WINDOW_RD1_F_WINDOW_HEIGHT_RD1 - channel_id * 2U, (uint32_t)0U, value);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	idu_write_reg(idu_index, ((uint32_t)IDU_R_CROPPED_WINDOW_RD1 - channel_id), value);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	target_reg = (uint32_t)IDU_R_IMAGE_WIDTH_FBUF_RD1 - channel_id;
	idu_write_reg(idu_index, target_reg, 0);
	(void)idu_reset_addr_config(idu_index);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	// disable upscale
	value = idu_read_reg(idu_index, IDU_R_UP_SCALING_CON);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	target_field = (uint32_t)IDU_R_UP_SCALING_CON_F_UP_SCALING_EN_RD1 - offset;
	value = IDU_SET_FIELD(target_field, (uint32_t)0, value);
	idu_write_reg(idu_index, IDU_R_UP_SCALING_CON, value);
#endif

	(void)idu_hw_config_channel_enable(idu_index, channel_id, 0);
	(void)idu_hw_config_flip_enable(idu_index, channel_id, 0);
	(void)idu_hw_config_mirror_enable(idu_index, channel_id, 0);

	return 0;
}
/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure specified channel read DMA address in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] channel_id: channel index to be configured
 * @param[in] address: pointer of address array, contains max 3 planar address.
 *
 * @retval "-EINVAL": the idu_index and channel id passed in is out of range or the address pointer is NULL.
 * @retval "0": succeed to configure start address of specified channel.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t idu_hw_config_rd_address(uint32_t idu_index, enum idu_input_channel channel_id, uint32_t *address)
{
	uint32_t i = 0;
	int32_t ret = 0;
	uint32_t roi_addr[MAX_PLANAR] = {0};
#ifdef CONFIG_HOBOT_CHIP_J6X
	uint32_t last_addr[MAX_PLANAR] = {0};
#endif
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	enum idu_reg_name idu_rd_addr0_reg[IDU_CHANNEL_NUM] = {IDU_R_FBUF_ADDR_RD1_Y, IDU_R_FBUF_ADDR_RD2_Y,
							 IDU_R_FBUF_ADDR_RD3, IDU_R_FBUF_ADDR_RD4,
							 IDU_R_FBUF_ADDR_RD5_Y, IDU_R_FBUF_ADDR_RD6_Y};
	enum idu_reg_name idu_rd_addr1_reg[IDU_CHANNEL_NUM] = {IDU_R_FBUF_ADDR_RD1_U, IDU_R_FBUF_ADDR_RD2_U,
							 IDU_REG_CNT, IDU_REG_CNT,
							 IDU_R_FBUF_ADDR_RD5_U, IDU_R_FBUF_ADDR_RD6_U};
	enum idu_reg_name idu_rd_addr2_reg[IDU_CHANNEL_NUM] = {IDU_R_FBUF_ADDR_RD1_V, IDU_R_FBUF_ADDR_RD2_V,
							 IDU_REG_CNT, IDU_REG_CNT,
							 IDU_R_FBUF_ADDR_RD5_V, IDU_R_FBUF_ADDR_RD6_V};
	enum idu_reg_name idu_rd_lastaddr0_reg[IDU_CHANNEL_NUM] = {IDU_R_FBUF_LAST_ADDR_RD1_Y, IDU_R_FBUF_LAST_ADDR_RD2_Y,
							 IDU_R_FBUF_LAST_ADDR_RD3, IDU_R_FBUF_LAST_ADDR_RD4,
							 IDU_R_FBUF_LAST_ADDR_RD5_Y, IDU_R_FBUF_LAST_ADDR_RD6_Y};
	enum idu_reg_name idu_rd_lastaddr1_reg[IDU_CHANNEL_NUM] = {IDU_R_FBUF_LAST_ADDR_RD1_U, IDU_R_FBUF_LAST_ADDR_RD2_U,
							 IDU_REG_CNT, IDU_REG_CNT,
							 IDU_R_FBUF_LAST_ADDR_RD5_U, IDU_R_FBUF_LAST_ADDR_RD6_U};
	enum idu_reg_name idu_rd_lastaddr2_reg[IDU_CHANNEL_NUM] = {IDU_R_FBUF_LAST_ADDR_RD1_V, IDU_R_FBUF_LAST_ADDR_RD2_V,
							 IDU_REG_CNT, IDU_REG_CNT,
							 IDU_R_FBUF_LAST_ADDR_RD5_V, IDU_R_FBUF_LAST_ADDR_RD6_V};
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	enum idu_reg_name idu_rd_addr0_reg[IDU_CHANNEL_NUM] = {IDU_R_FBUF_ADDR_RD1_Y};
	enum idu_reg_name idu_rd_addr1_reg[IDU_CHANNEL_NUM] = {IDU_R_FBUF_ADDR_RD1_U};
	enum idu_reg_name idu_rd_lastaddr0_reg[IDU_CHANNEL_NUM] = {IDU_R_FBUF_LAST_ADDR_RD1_Y};
	enum idu_reg_name idu_rd_lastaddr1_reg[IDU_CHANNEL_NUM] = {IDU_R_FBUF_LAST_ADDR_RD1_U};
#endif
	if (idu_index >= IDU_DEV_NUM || (uint32_t)channel_id >= (uint32_t)IDU_CHANNEL_NUM || NULL == address) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
	if (g_idu_addr_cfg[idu_index][channel_id].changed)
		idu_calc_addr(idu_index, (uint32_t)channel_id);

	for (i = 0; i < (uint32_t)MAX_PLANAR; i++) {
		roi_addr[i] = address[i] + g_idu_addr_cfg[idu_index][channel_id].roi_offset[i];
#ifdef CONFIG_HOBOT_CHIP_J6X
		last_addr[i] = address[i] + g_idu_addr_cfg[idu_index][channel_id].last_line_offset[i];
#endif
	}

	idu_write_reg(idu_index, idu_rd_addr0_reg[channel_id], roi_addr[Y_PLANAR]);
#ifdef CONFIG_HOBOT_CHIP_J6X
	idu_write_reg(idu_index, idu_rd_lastaddr0_reg[channel_id], last_addr[Y_PLANAR]);
#endif

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	if (channel_id != IDU_CHANNEL3 && channel_id != IDU_CHANNEL4) {
		if (roi_addr[U_PLANAR])
			idu_write_reg(idu_index, idu_rd_addr1_reg[channel_id], roi_addr[U_PLANAR]);
		if (roi_addr[V_PLANAR])
			idu_write_reg(idu_index, idu_rd_addr2_reg[channel_id], roi_addr[V_PLANAR]);
#ifdef CONFIG_HOBOT_CHIP_J6X
		if (last_addr[U_PLANAR])
			idu_write_reg(idu_index, idu_rd_lastaddr1_reg[channel_id], last_addr[U_PLANAR]);
		if (last_addr[V_PLANAR])
			idu_write_reg(idu_index, idu_rd_lastaddr2_reg[channel_id], last_addr[V_PLANAR]);
#endif
	}
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	if (roi_addr[U_PLANAR])
			idu_write_reg(idu_index, idu_rd_addr1_reg[channel_id], roi_addr[U_PLANAR]);
	if (last_addr[U_PLANAR])
			idu_write_reg(idu_index, idu_rd_lastaddr1_reg[channel_id], last_addr[U_PLANAR]);
#endif


	return ret;
}

#ifdef CONFIG_HOBOT_CHIP_J6X
static int32_t idu_hw_calc_wdma_bytenum(enum idu_format_capture_e format, uint32_t width, uint32_t height,
					uint32_t *wdma0_bytenum, uint32_t *wdma1_bytenum)
{
	switch (format) {
	case CAPTURE_FORMAT_YUV422_UYVY:
	case CAPTURE_FORMAT_YUV422_VYUY:
	case CAPTURE_FORMAT_YUV422_YUYV:
	case CAPTURE_FORMAT_YUV422_YVYU:
		*wdma0_bytenum = width * height * 2U;
		*wdma1_bytenum = 0U;
		break;
	case CAPTURE_FORMAT_YUV420SP_UV:
	case CAPTURE_FORMAT_YUV420SP_VU:
		*wdma0_bytenum = width * height;
		*wdma1_bytenum = width * height / 2U;
		break;
	case CAPTURE_FORMAT_RGB888:
		*wdma0_bytenum = width * height * 4U;
		*wdma1_bytenum = 0U;
		break;
	default:
		IDU_ERR("Unsupport capture format %d.", format);
		return -EINVAL;
	}

	return 0;
}
#endif

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure write DMA address in capture path in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] channel_id: channel index to be configured
 * @param[in] address: pointer of address array, contains max 2 planar address.
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or the address pointer is NULL.
 * @retval "0": succeed to configure start address in capture path.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_hw_config_wr_address(uint32_t idu_index, uint32_t *address)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)

	if (idu_index >= IDU_DEV_NUM || NULL == address) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	/* Set capture writeback DDR address. */
	idu_write_reg(idu_index, IDU_R_CURRENT_CBUF_ADDR_WR_Y, address[Y_PLANAR]);
	if (address[U_PLANAR])
		idu_write_reg(idu_index, IDU_R_CURRENT_CBUF_ADDR_WR_UV, address[U_PLANAR]);
#endif
	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure capture path sub-block function in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] capture: pointer of idu_capture_base_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or the capture structure pointer is NULL.
 * @retval "0": succeed to configure hardware capture function according to capture structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t idu_hw_config_capture(uint32_t idu_index, struct idu_capture_base_cfg *capture)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint32_t value = 0;
#ifdef CONFIG_HOBOT_CHIP_J6X
	uint32_t wdma0_bytenum = 0, wdma1_bytenum = 0;
#endif
	if (idu_index >= IDU_DEV_NUM || NULL == capture) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	if (capture->dirty) {
#ifdef CONFIG_HOBOT_CHIP_J6X
		value = idu_read_reg(idu_index, IDU_R_DE_CONTROL);
		value = IDU_SET_FIELD(IDU_R_DE_CONTROL_F_CAPTURE_EN, (uint32_t)capture->enable, value);
		idu_write_reg(idu_index, IDU_R_DE_CONTROL, value);
#elif CONFIG_HOBOT_CHIP_J5
		value = idu_read_reg(idu_index, IDU_R_DE_CONTROL_WO);
		value = IDU_SET_FIELD(IDU_R_DE_CONTROL_WO_F_CAPTURE_EN, capture->enable, value);
		idu_write_reg(idu_index, IDU_R_DE_CONTROL_WO, value);
#endif
		if (capture->enable) {
#ifdef CONFIG_HOBOT_CHIP_J6X
			/* Set capture source and format, only support RGB if output RGB format to panel. */
			value = idu_read_reg(idu_index, IDU_R_CAPTURE_CON);
			value = IDU_SET_FIELD(IDU_R_CAPTURE_CON_F_SOURCE_SEL, (uint32_t)capture->source, value);
			value = IDU_SET_FIELD(IDU_R_CAPTURE_CON_F_OUTPUT_FORMAT, capture->format, value);
			idu_write_reg(idu_index, IDU_R_CAPTURE_CON, value);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			idu_hw_calc_wdma_bytenum(capture->format, capture->width, capture->height,
						 &wdma0_bytenum, &wdma1_bytenum);
			idu_write_reg(idu_index, IDU_R_DMA0_TX_BYTENUM, wdma0_bytenum);
			idu_write_reg(idu_index, IDU_R_DMA1_TX_BYTENUM, wdma1_bytenum);
#endif
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		capture->dirty = false;
	}
#endif
	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure background and VPG sub-block function in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] bg: pointer of idu_bg_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or the capture structure pointer is NULL.
 * @retval "0": succeed to configure hardware background and VPG function according to bg structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_hw_config_background(uint32_t idu_index, struct idu_bg_cfg *bg)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)

	if (idu_index >= IDU_DEV_NUM || NULL == bg) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	if (bg->dirty) {
#ifdef CONFIG_HOBOT_CHIP_J6X
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		idu_write_reg(idu_index, IDU_R_BG_MODE, bg->mode);
		if (BG_PURE_COLOR == bg->mode)
			idu_write_reg(idu_index, IDU_R_BG_COLOR, bg->color);
#elif CONFIG_HOBOT_CHIP_J5
		idu_write_reg(idu_index, IDU_R_BG_COLOR, bg->color);
#endif
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		bg->dirty = false;
	}
#endif
	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure output resolution and timing parameters in IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] output: pointer of idu_output_cfg structure, containing related function configuration information.
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or the output structure pointer is NULL.
 * @retval "0": succeed to configure hardware output resolution and timing parameters according to output structure pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t idu_hw_config_output(uint32_t idu_index, struct idu_output_cfg *output)
{
	uint32_t value = 0;
	if (idu_index >= IDU_DEV_NUM || NULL == output) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	if (output->dirty) {
#ifdef CONFIG_HOBOT_CHIP_J6X
		/* Set output mode one-shot or continuous mode. */
		value = idu_read_reg(idu_index, IDU_R_DE_REFRESH_EN);
		value = IDU_SET_FIELD(IDU_R_DE_REFRESH_EN_F_ONE_SHOT_EN, (uint32_t)output->one_shot_en, value);
		idu_write_reg(idu_index, IDU_R_DE_REFRESH_EN, value);
#endif
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		/* Set DPI interface format. */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		if (output->format == DPI_YUV) {
			idu_write_reg(idu_index, IDU_R_PP_CONVERT_CTRL, 0);
		} else {
			idu_write_reg(idu_index, IDU_R_PP_CONVERT_CTRL, 1);
			value = idu_read_reg(idu_index, IDU_R_CAPTURE_CON);
			value = IDU_SET_FIELD(IDU_R_CAPTURE_CON_F_DPI_FORMAT, (uint32_t)output->format, value);
			idu_write_reg(idu_index, IDU_R_CAPTURE_CON, value);
		}
#else
		value = idu_read_reg(idu_index, IDU_R_CAPTURE_CON);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
		value = IDU_SET_FIELD(IDU_R_CAPTURE_CON_F_DPI_FORMAT, (uint32_t)output->format, value);
#elif CONFIG_HOBOT_CHIP_J5
		value = IDU_SET_FIELD(IDU_R_CAPTURE_CON_F_OUTPUT_FORMAT, output->format, value);
#endif
		idu_write_reg(idu_index, IDU_R_CAPTURE_CON, value);
#endif

		/* Set panel display size. */
		value = IDU_SET_FIELD(IDU_R_PANEL_SIZE_F_PANEL_WIDTH, output->width, 0U);
		value = IDU_SET_FIELD(IDU_R_PANEL_SIZE_F_PANEL_HEIGHT, output->height, value);
		idu_write_reg(idu_index, IDU_R_PANEL_SIZE, value);
#endif

#ifdef CONFIG_HOBOT_CHIP_J6X
		/* Set hsync control timing sequence, note that hbp contains hsw. */
		idu_write_reg(idu_index, IDU_R_PARAMETER_HTIM_HBP, output->hbp + output->hsw);
		idu_write_reg(idu_index, IDU_R_PARAMETER_HTIM_HFP, output->hfp);
		idu_write_reg(idu_index, IDU_R_PARAMETER_HTIM_HSW, output->hsw);

		/* Set vsync control timing sequence, note that vbp contains vsw. */
		idu_write_reg(idu_index, IDU_R_PARAMETER_VTIM_VBP, output->vbp + output->vsw);
		idu_write_reg(idu_index, IDU_R_PARAMETER_VTIM_VFP, output->vfp);
		idu_write_reg(idu_index, IDU_R_PARAMETER_VTIM_VSW, output->vsw);
#elif CONFIG_HOBOT_CHIP_J5
		/*Set panel color type*/
		value = IDU_SET_FIELD(IDU_R_REFRESH_CFG_F_PANEL_COLOR_TYPE, output->format, 0);
		idu_write_reg(idu_index, IDU_R_REFRESH_CFG, value);

		/* Set hsync control timing sequence, note that hbp contains hsw. */
		value = idu_read_reg(idu_index, IDU_R_PARAMETER_HTIM_FIELD1);
		value = IDU_SET_FIELD(IDU_R_PARAMETER_HTIM_FIELD1_F_DPI_HBP_FIELD, (output->hbp + output->hsw), value);
		value = IDU_SET_FIELD(IDU_R_PARAMETER_HTIM_FIELD1_F_DPI_HFP_FIELD, output->hfp, value);
		value = IDU_SET_FIELD(IDU_R_PARAMETER_HTIM_FIELD1_F_DPI_HSW_FIELD, output->hsw, value);
		idu_write_reg(idu_index, IDU_R_PARAMETER_HTIM_FIELD1, value);


		/* Set vsync control timing sequence, note that vbp contains vsw. */
		value = idu_read_reg(idu_index, IDU_R_PARAMETER_VTIM_FIELD1);
		value = IDU_SET_FIELD(IDU_R_PARAMETER_VTIM_FIELD1_F_DPI_VBP_FIELD, (output->vbp + output->vsw), value);
		value = IDU_SET_FIELD(IDU_R_PARAMETER_VTIM_FIELD1_F_DPI_VFP_FIELD, output->vfp, value);
		value = IDU_SET_FIELD(IDU_R_PARAMETER_VTIM_FIELD1_F_DPI_VSW_FIELD, output->vsw, value);
		idu_write_reg(idu_index, IDU_R_PARAMETER_VTIM_FIELD1, value);

		value = idu_read_reg(idu_index, IDU_R_PARAMETER_VTIM_FIELD2);
		value = IDU_SET_FIELD(IDU_R_PARAMETER_VTIM_FIELD2_F_DPI_VBP_FIELD2, (output->vbp + output->vsw), value);
		value = IDU_SET_FIELD(IDU_R_PARAMETER_VTIM_FIELD2_F_DPI_VFP_FIELD2, output->vfp, value);
		value = IDU_SET_FIELD(IDU_R_PARAMETER_VTIM_FIELD2_F_DPI_VSW_FIELD2, output->vsw, value);
		idu_write_reg(idu_index, IDU_R_PARAMETER_VTIM_FIELD2, value);
#endif
		idu_hw_config_bt(idu_index, output->bt601_709_sel);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		output->dirty = false;
	}

	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief trigger idu hardware to update configuration in shadow registers.
 *
 * @param[in] idu_index: idu index on J6 SoC
 *
 * @retval "-EINVAL": the idu_index passed in is out of range.
 * @retval "0": succeed to update configuration in shadow registers.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_hw_update(uint32_t idu_index)
{
	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	idu_write_reg(idu_index, IDU_R_UPDATE, 1);

	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief enable idu hardware to start DMA read and refresh panel or disable idu hardware to stop.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] enable: bool attribute to enable or disable hardware
 *
 * @retval "-EINVAL": the idu_index passed in is out of range.
 * @retval "0": succeed to enable or disable idu hardware.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_hw_enable_refresh(uint32_t idu_index, uint32_t enable)
{
	uint32_t reg_val = 0;
	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
	reg_val = idu_read_reg(idu_index, IDU_R_DE_REFRESH_EN);
	reg_val = IDU_SET_FIELD(IDU_R_DE_REFRESH_EN_F_DPI_TV_START, (uint32_t)enable, reg_val);
	idu_write_reg(idu_index, IDU_R_DE_REFRESH_EN, reg_val);

	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure idu write DMA burst length and read DMA burst length.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] enable: bool attribute to enable or disable hardware
 *
 * @retval "-EINVAL": the idu_index passed in is out of range.
 * @retval "0": succeed to configure idu write DMA burst length and read DMA burst length.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_config_burst(uint32_t idu_index, uint32_t wr_len, uint32_t rd_len)
{
	uint32_t value = 0;
	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	value = IDU_SET_FIELD(IDU_R_BURST_LEN_F_BURST_LEN_WR, wr_len, 0U);
#endif
	value = IDU_SET_FIELD(IDU_R_BURST_LEN_F_BURST_LEN_RD, rd_len, value);
	idu_write_reg(idu_index, IDU_R_BURST_LEN, value);

	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure read DMA max outstanding num of specified channel in idu hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] channel_id: channel index to be configured
 * @param[in] maxosnum: pointer of max outstanding num array, contains max 3 planar address.
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or maxosnum pointer is NULL.
 * @retval "0": succeed to configure read DMA max outstanding num of specified channel.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t idu_hw_config_rd_maxosnum(uint32_t idu_index, enum idu_input_channel channel_id, uint32_t *maxosnum)
{
	uint32_t value = 0;
	enum idu_reg_name target_reg = 0;

	if (idu_index >= IDU_DEV_NUM || NULL == maxosnum) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

#ifdef CONFIG_HOBOT_CHIP_J6X
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP || defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	if (channel_id < IDU_CHANNEL5)
		target_reg = IDU_R_DE_MAXOSNUM_RD_REG0;
	else
		target_reg = IDU_R_DE_MAXOSNUM_RD_REG1;
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	target_reg = IDU_R_DE_MAXOSNUM_RD_REG0;
#endif

	value = idu_read_reg(idu_index, target_reg);
	switch (channel_id) {
	case IDU_CHANNEL1:
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	case IDU_CHANNEL5:
#endif
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_REG0_F_MAXOSNUM_DMA0_RD1, maxosnum[Y_PLANAR], value);
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_REG0_F_MAXOSNUM_DMA1_RD1, maxosnum[U_PLANAR], value);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_REG0_F_MAXOSNUM_DMA2_RD1, maxosnum[V_PLANAR], value);
#endif
		break;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	case IDU_CHANNEL2:
	case IDU_CHANNEL6:
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_REG0_F_MAXOSNUM_DMA0_RD2, maxosnum[Y_PLANAR], value);
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_REG0_F_MAXOSNUM_DMA1_RD2, maxosnum[U_PLANAR], value);
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_REG0_F_MAXOSNUM_DMA2_RD2, maxosnum[V_PLANAR], value);
		break;
	case IDU_CHANNEL3:
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_REG0_F_MAXOSNUM_RD3, maxosnum[Y_PLANAR], value);
		break;
	case IDU_CHANNEL4:
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_REG0_F_MAXOSNUM_RD4, maxosnum[Y_PLANAR], value);
		break;
#endif
	default:
		IDU_ERR("[P%d] err channel id = %d set maxosnum", idu_index, channel_id);
		return -EINVAL;
	}
	idu_write_reg(idu_index, target_reg, value);
#elif CONFIG_HOBOT_CHIP_J5
	value = idu_read_reg(idu_index, IDU_R_DE_MAXOSNUM_RD);
	switch (channel_id) {
	case IDU_CHANNEL1:
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_F_MAXOSNUM_DMA0_RD1, maxosnum[Y_PLANAR], value);
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_F_MAXOSNUM_DMA1_RD1, maxosnum[U_PLANAR], value);
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_F_MAXOSNUM_DMA2_RD1, maxosnum[V_PLANAR], value);
		break;
	case IDU_CHANNEL2:
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_F_MAXOSNUM_DMA0_RD2, maxosnum[Y_PLANAR], value);
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_F_MAXOSNUM_DMA1_RD2, maxosnum[U_PLANAR], value);
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_F_MAXOSNUM_DMA2_RD2, maxosnum[V_PLANAR], value);
		break;
	case IDU_CHANNEL3:
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_F_MAXOSNUM_RD3, maxosnum[Y_PLANAR], value);
		break;
	case IDU_CHANNEL4:
		value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_RD_F_MAXOSNUM_RD4, maxosnum[Y_PLANAR], value);
		break;
	default:
		IDU_ERR("[P%d] err channel id = %d set maxosnum", idu_index, channel_id);
		return -EINVAL;
	}
	idu_write_reg(idu_index, target_reg, value);
#endif

	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief configure write DMA max outstanding num of specified channel in idu hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] channel_id: channel index to be configured
 * @param[in] maxosnum: pointer of max outstanding num array, contains max 2 planar address.
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or maxosnum pointer is NULL.
 * @retval "0": succeed to configure write DMA max outstanding num of specified channel.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_config_wr_maxosnum(uint32_t idu_index, uint32_t *maxosnum)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)

	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM || NULL == maxosnum) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_WR_F_MAXOSNUM_DMA0_WR, maxosnum[Y_PLANAR], 0U);
	value = IDU_SET_FIELD(IDU_R_DE_MAXOSNUM_WR_F_MAXOSNUM_DMA1_WR, maxosnum[U_PLANAR], value);
	idu_write_reg(idu_index, IDU_R_DE_MAXOSNUM_WR, value);
#endif
	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief obtain the irq status of the IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[out] irq_status: pointer of irq status
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or the irq_status pointer is NULL.
 * @retval "0": succeed to get irq status of idu through irq_status pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_hw_get_irq_status(uint32_t idu_index, uint32_t *irq_status)
{
	if (idu_index >= IDU_DEV_NUM || NULL == irq_status) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

#ifdef CONFIG_HOBOT_CHIP_J6X
	*irq_status = idu_read_reg(idu_index, IDU_R_IDU_INT_STATUS_0);
#elif CONFIG_HOBOT_CHIP_J5
	*irq_status = idu_read_reg(idu_index, IDU_R_DE_SRCPNDREG);
#endif

	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief clear the irq status of specified bits of the IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] irq_status: specified bits of irq status to be cleared
 *
 * @retval "-EINVAL": the idu_index passed in is out of range.
 * @retval "0": succeed to clear specified irq status.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_hw_clear_irq_status(uint32_t idu_index, uint32_t irq_status)
{
	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
#ifdef CONFIG_HOBOT_CHIP_J6X
	idu_write_reg(idu_index, IDU_R_IDU_INT_STATUS_0, irq_status);
#elif CONFIG_HOBOT_CHIP_J5
	idu_write_reg(idu_index, IDU_R_DE_SRCPNDREG, irq_status);
#endif

	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief enable or disable the irq acknowledge of specified bits of the IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[in] enable: bool flag to enable or disable irq acknowledge
 * @param[in] mask: specified bits of irq status to be enable or disable
 *
 * @retval "-EINVAL": the idu_index passed in is out of range.
 * @retval "0": succeed to enable or disable the irq acknowledge of specified bits.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_hw_enable_irq(uint32_t idu_index, bool enable, uint32_t mask)
{
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
#ifdef CONFIG_HOBOT_CHIP_J6X
	value = idu_read_reg(idu_index, IDU_R_IDU_INT_CTRL_0);
	if (enable)
		idu_write_reg(idu_index, IDU_R_IDU_INT_CTRL_0, value | mask);
	else
		idu_write_reg(idu_index, IDU_R_IDU_INT_CTRL_0, value & (~mask));
#elif CONFIG_HOBOT_CHIP_J5
	value = idu_read_reg(idu_index, IDU_R_DE_INTMASK);
	if (enable) {
		idu_write_reg(idu_index, IDU_R_DE_UNMASK, value | mask);
	} else {
		idu_write_reg(idu_index, IDU_R_DE_SETMASK, value | mask);
	}
#endif

	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief reset logic on capture path in idu hardware and generate a false "WR_FIFO_FULL" irq status.
 *
 * @param[in] idu_index: idu index on J6 SoC
 *
 * @retval "-EINVAL": the idu_index passed in is out of range.
 * @retval "0": succeed to reset logic on capture path.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_wr_rst(uint32_t idu_index)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	value = IDU_SET_FIELD(IDU_R_DE_SW_RST_F_WR_RST, (uint32_t)1U, (uint32_t)0x1U);
	idu_write_reg(idu_index, IDU_R_DE_SW_RST, value);

	value = IDU_SET_FIELD(IDU_R_DE_SW_RST_F_WR_RST, (uint32_t)0U, (uint32_t)0x1U);
	idu_write_reg(idu_index, IDU_R_DE_SW_RST, value);
#endif
	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief reset logic on read path in idu hardware and generate a false "FBUF_FRAME_END" irq status.
 *
 * @param[in] idu_index: idu index on J6 SoC
 *
 * @retval "-EINVAL": the idu_index passed in is out of range.
 * @retval "0": succeed to reset logic on read path.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_rd_rst(uint32_t idu_index)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
#ifdef CONFIG_HOBOT_CHIP_J6X
	value = IDU_SET_FIELD(IDU_R_DE_SW_RST_F_RD_RSTN, (uint32_t)0U, (uint32_t)0x1U);
	idu_write_reg(idu_index, IDU_R_DE_SW_RST, value);

	value = IDU_SET_FIELD(IDU_R_DE_SW_RST_F_RD_RSTN, (uint32_t)1U, (uint32_t)0x1U);
	idu_write_reg(idu_index, IDU_R_DE_SW_RST, value);
#elif CONFIG_HOBOT_CHIP_J5
	value = IDU_SET_FIELD(IDU_R_DE_SW_RST_F_RD_RST, 0, 0x1);
	idu_write_reg(idu_index, IDU_R_DE_SW_RST, value);
#endif
#endif
	return 0;
}

#ifdef CONFIG_HOBOT_CHIP_J5
/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief query irq status0 of the IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[out] status0: pointer of status0
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or the status0 pointer is NULL.
 * @retval "0": succeed to get status0 of idu through status0 pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_hw_query_status(uint32_t idu_index, uint32_t *status0)
{
	if (idu_index >= IDU_DEV_NUM || NULL == status0) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	*status0 = idu_read_reg(idu_index, IDU_R_DE_SRCPNDREG);

	return 0;
}
#endif

#ifdef CONFIG_HOBOT_CHIP_J6X
/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief query irq status0 of the IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[out] status0: pointer of status0
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or the status0 pointer is NULL.
 * @retval "0": succeed to get status0 of idu through status0 pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_query_status0(uint32_t idu_index, uint32_t *status0)
{
	if (idu_index >= IDU_DEV_NUM || NULL == status0) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	*status0 = idu_read_reg(idu_index, IDU_R_DE_STATUS0);

	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief query irq status1 of the IDU hardware.
 *
 * @param[in] idu_index: idu index on J6 SoC
 * @param[out] status1: pointer of status1
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or the status1 pointer is NULL.
 * @retval "0": succeed to get status1 of idu through status1 pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_query_status1(uint32_t idu_index, uint32_t *status)
{
	if (idu_index >= IDU_DEV_NUM || NULL == status) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	*status = idu_read_reg(idu_index, IDU_R_DE_STATUS1);

	return 0;
}
#endif

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief reset global configuration, while reset idu hardware,to clear global setting before next config.
 *
 * @param[in] idu_index: idu index on J6 SoC
 *
 * @retval "-EINVAL": the idu_index passed in is out of range or the status1 pointer is NULL.
 * @retval "0": succeed to get status1 of idu through status1 pointer.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_reset_addr_config(uint32_t idu_index)
{
	uint32_t i = 0;

	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
	for (i = 0; i < (uint32_t)IDU_CHANNEL_NUM; i++)
		memset(&g_idu_addr_cfg[idu_index][i], 0, sizeof(g_idu_addr_cfg[idu_index][i]));

	return 0;
}

int32_t idu_dump_reg(uint32_t idu_index)
{
	uint32_t i = 0;
	uint32_t value = 0;

	for (i = 0; i < (uint32_t)IDU_REG_CNT; i++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		value = idu_read_reg(idu_index, i);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		IDU_INFO("[P%d][Offset 0x%04x][0x%08x]", idu_index, idu_regs[i].offset, value);
	}

	return 0;
}

#ifdef CONFIG_HOBOT_CHIP_J5
int32_t idu_hw_config_output_sel(uint32_t idu_index, uint32_t enable)
{
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	value = idu_read_reg(idu_index, IDU_R_DE_OUTPUT_SEL);
	if (enable) {
		idu_write_reg(idu_index, IDU_R_DE_OUTPUT_SEL, value | IAR_OUTPUT_SEL);
	} else {
		idu_write_reg(idu_index, IDU_R_DE_OUTPUT_SEL, value & ~(IAR_OUTPUT_SEL));
	}

	return 0;
}
#endif

#ifdef CONFIG_HOBOT_CHIP_J6X
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_get_writeback_crc(uint32_t idu_index, uint32_t *crc)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)

	if (idu_index >= IDU_DEV_NUM || NULL == crc) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	*crc = idu_read_reg(idu_index, IDU_R_WRITE_BACK_CRC);
#endif
	return 0;
}
#if 0
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_get_dpi_crc(uint32_t idu_index, uint32_t *crc)
{
	if (idu_index >= IDU_DEV_NUM || NULL == crc) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	*crc = idu_read_reg(idu_index, IDU_R_DPI_OUT_CRC);

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_get_sram_crc_indicate(uint32_t idu_index, uint32_t *indicate)
{
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM || NULL == indicate) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
	value = idu_read_reg(idu_index, IDU_R_MNR_CONTROL);
	*indicate = IDU_GET_FIELD(IDU_R_MNR_CONTROL_F_SRAM_FRAME_COMPARE_INDICATE, value);

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_get_wrback_crc_indicate(uint32_t idu_index, uint32_t *indicate)
{
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM || NULL == indicate) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	value = idu_read_reg(idu_index, IDU_R_MNR_CONTROL);
	*indicate = IDU_GET_FIELD(IDU_R_MNR_CONTROL_F_WRBACK_FRAME_COMPARE_INDICATE, value);

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_get_rdma_crc_indicate(uint32_t idu_index, uint32_t *indicate)
{
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM || NULL == indicate) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	value = idu_read_reg(idu_index, IDU_R_MNR_CONTROL);
	*indicate = IDU_GET_FIELD(IDU_R_MNR_CONTROL_F_DMA_FRAME_COMPARE_INDICATE, value);

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_get_upscale_timeout_indicate(uint32_t idu_index, uint32_t *indicate)
{
	uint32_t value = 0;

	if (idu_index >= IDU_DEV_NUM || NULL == indicate) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}

	value = idu_read_reg(idu_index, IDU_R_MNR_CONTROL);
	*indicate = IDU_GET_FIELD(IDU_R_MNR_CONTROL_F_UPSCALE_TIME_OUT_INDICATE, value);

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_hw_reset_reg(uint32_t idu_index)
{
	uint32_t i = 0;

	if (idu_index >= IDU_DEV_NUM) {
		IDU_ERR("[P%d] invalid arguments!", idu_index);
		return -EINVAL;
	}
	idu_reset_addr_config(idu_index);
	for (i = 0; i < (uint32_t)IDU_REG_FIELD_CNT; i++) {
		if (idu_fields[i].access == ACC_RW) {
			idu_write_field(idu_index, i, idu_fields[i].reset_val);
		}
	}

	return 0;
}
#endif
#endif
