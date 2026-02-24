/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#include "hb_ide_wrapper_hardware.h"
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
#include "hobot_j6p_rst.h"
#endif
// #define DEBUG_ONLY 0

#define DPI2IPI_DEFAULT_VAL 0x18U
#define IDE_MIPI_TX0_DPI_GATED 0xEFFF
#define IDE_MIPI_TX1_DPI_GATED 0xFBFF
#define IDE_CLK_BYPASS_ALL 0xFFFF

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern int32_t hb_reset_notify(uint32_t id, uint32_t event);
static osal_raw_spinlock_t ide_hw_lock;	//lock for ide hw access
static void *g_reg_base = NULL;	//ide reg base, used by ide driver or ide stl

struct rgb2yuv_out_2_dpi2ipi_input_dt_t {
	enum rgb2yuv_output_dt_e	rgb2yuv_dt;
	enum dpi2ipi_input_dt_e		dpi2ipi_dt;
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static struct rgb2yuv_out_2_dpi2ipi_input_dt_t dt_map[] = {
	{RGB2YUV_OUT_DT_RGB888,			DPI2IPI_DT_RGB888},
	{RGB2YUV_OUT_DT_RGB666_CONFIG1,	DPI2IPI_DT_RGB666_CONFIG1},
	{RGB2YUV_OUT_DT_RGB666_CONFIG2,	DPI2IPI_DT_RGB666_CONFIG2},
	{RGB2YUV_OUT_DT_RGB565_CONFIG1,	DPI2IPI_DT_RGB565_CONFIG1},
	{RGB2YUV_OUT_DT_RGB565_CONFIG2,	DPI2IPI_DT_RGB565_CONFIG2},
	{RGB2YUV_OUT_DT_RGB565_CONFIG3,	DPI2IPI_DT_RGB565_CONFIG3},
	{RGB2YUV_OUT_DT_YUV422_8BIT,	DPI2IPI_DT_YUV422_8BIT},
};

struct ide_mipi_tx_idi_fields_t {
	uint32_t					tx_id;
	uint32_t					vc;
	enum ide_field_name		field;
};
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IDE_MIPI_TX_FRM_ID_SET_FIELD(id, vc) {\
	id, vc, IDE_R_MIPI_TX##id##_FRM_ID_VC##vc##_F_REG_MIPI_TX##id##_IDI_VC##vc##_FRAME_ID_SET \
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct ide_mipi_tx_idi_fields_t frame_id_set_fields[] = {
	IDE_MIPI_TX_FRM_ID_SET_FIELD(0, 0),
	IDE_MIPI_TX_FRM_ID_SET_FIELD(0, 1),
	IDE_MIPI_TX_FRM_ID_SET_FIELD(0, 2),
	IDE_MIPI_TX_FRM_ID_SET_FIELD(0, 3),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	IDE_MIPI_TX_FRM_ID_SET_FIELD(1, 0),
	IDE_MIPI_TX_FRM_ID_SET_FIELD(1, 1),
	IDE_MIPI_TX_FRM_ID_SET_FIELD(1, 2),
	IDE_MIPI_TX_FRM_ID_SET_FIELD(1, 3),
#endif
};
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IDE_MIPI_TX_FRM_ID_EN_FIELD(id, vc) {\
	id, vc, IDE_R_MIPI_TX##id##_FRM_ID_VC##vc##_F_REG_MIPI_TX##id##_IDI_VC##vc##_FRAME_ID_EN \
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct ide_mipi_tx_idi_fields_t frame_id_en_fields[] = {
	IDE_MIPI_TX_FRM_ID_EN_FIELD(0, 0),
	IDE_MIPI_TX_FRM_ID_EN_FIELD(0, 1),
	IDE_MIPI_TX_FRM_ID_EN_FIELD(0, 2),
	IDE_MIPI_TX_FRM_ID_EN_FIELD(0, 3),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	IDE_MIPI_TX_FRM_ID_EN_FIELD(1, 0),
	IDE_MIPI_TX_FRM_ID_EN_FIELD(1, 1),
	IDE_MIPI_TX_FRM_ID_EN_FIELD(1, 2),
	IDE_MIPI_TX_FRM_ID_EN_FIELD(1, 3),
#endif
};
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IDE_MIPI_TX_FRM_ID_INIT_FIELD(id, vc) {\
	id, vc, IDE_R_MIPI_TX##id##_FRM_ID_VC##vc##_F_REG_MIPI_TX##id##_IDI_VC##vc##_FRAME_ID_INIT \
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct ide_mipi_tx_idi_fields_t frame_id_init_fields[] = {
	IDE_MIPI_TX_FRM_ID_INIT_FIELD(0, 0),
	IDE_MIPI_TX_FRM_ID_INIT_FIELD(0, 1),
	IDE_MIPI_TX_FRM_ID_INIT_FIELD(0, 2),
	IDE_MIPI_TX_FRM_ID_INIT_FIELD(0, 3),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	IDE_MIPI_TX_FRM_ID_INIT_FIELD(1, 0),
	IDE_MIPI_TX_FRM_ID_INIT_FIELD(1, 1),
	IDE_MIPI_TX_FRM_ID_INIT_FIELD(1, 2),
	IDE_MIPI_TX_FRM_ID_INIT_FIELD(1, 3),
#endif
};
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IDE_MIPI_TX_VC_MASK_FIELD(id, vc) {\
	id, vc, IDE_R_MIPI_TX##id##_IDI_VC_MASK_F_REG_MIPI_TX##id##_IDI_VC##vc##_MASK \
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct ide_mipi_tx_idi_fields_t vc_mask_fields[] = {
	IDE_MIPI_TX_VC_MASK_FIELD(0, 0),
	IDE_MIPI_TX_VC_MASK_FIELD(0, 1),
	IDE_MIPI_TX_VC_MASK_FIELD(0, 2),
	IDE_MIPI_TX_VC_MASK_FIELD(0, 3),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	IDE_MIPI_TX_VC_MASK_FIELD(1, 0),
	IDE_MIPI_TX_VC_MASK_FIELD(1, 1),
	IDE_MIPI_TX_VC_MASK_FIELD(1, 2),
	IDE_MIPI_TX_VC_MASK_FIELD(1, 3),
#endif
};

void ide_set_ioreg_addr(void *p_base)
{
	osal_raw_spin_init(&ide_hw_lock);

	g_reg_base = p_base;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void* ide_get_ioreg_addr(void)	//user get iomem should be protected by ide_hw_lock
{
	return g_reg_base;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(ide_get_ioreg_addr);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
osal_raw_spinlock_t* ide_get_hw_lock(void)
{
	return &ide_hw_lock;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(ide_get_hw_lock);

static uint32_t ide_read_field(enum ide_field_name f)
{
	uint32_t *ptr_reg;
	uint32_t val = 0;
	uint64_t flags;
	const struct ide_reg_field_info_t *info = &ide_fields[f];

	osal_raw_spin_lock_irqsave(&ide_hw_lock, &flags);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	ptr_reg = (uint32_t *)(g_reg_base + info->reg);
	val = readl(ptr_reg);
	val = ide_get_field_val(val, f);

	osal_raw_spin_unlock_irqrestore(&ide_hw_lock, &flags);

	return val;
}

static void ide_write_field(enum ide_field_name f, uint32_t v)
{
	const struct ide_reg_field_info_t *info = &ide_fields[f];
	uint32_t *ptr_reg;
	uint32_t val = 0;
	uint64_t flags;

	osal_raw_spin_lock_irqsave(&ide_hw_lock, &flags);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	ptr_reg = (uint32_t *)(g_reg_base + info->reg);
	val = readl(ptr_reg);
	switch (info->attr) {
	case ATTR_RO:
	case ATTR_RC:
		break;
	default:
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		val = (val & ~(ide_field_mask(f))) |
		      ((v << info->offset) & (uint32_t)ide_field_mask(f));
		writel(val, ptr_reg);
	}

	osal_raw_spin_unlock_irqrestore(&ide_hw_lock, &flags);
}

static void ide_write_reg(enum ide_reg_name r, uint32_t v)
{
	const struct ide_reg_info_t *info = &ide_regs[r];
	uint32_t *ptr_reg;
	uint64_t flags;

	osal_raw_spin_lock_irqsave(&ide_hw_lock, &flags);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	ptr_reg = (uint32_t *)(g_reg_base + info->offset);
	writel(v, ptr_reg);

	osal_raw_spin_unlock_irqrestore(&ide_hw_lock, &flags);
}

__attribute__((unused)) static uint32_t ide_read_reg(enum ide_reg_name r)
{
	uint32_t val = 0;
	const struct ide_reg_info_t *info = &ide_regs[r];
	uint32_t *ptr_reg;
	uint64_t flags;

	osal_raw_spin_lock_irqsave(&ide_hw_lock, &flags);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	ptr_reg = (uint32_t *)(g_reg_base + info->offset);
	val = readl(ptr_reg);

	osal_raw_spin_unlock_irqrestore(&ide_hw_lock, &flags);

	return val;
}

static enum ide_field_name ide_get_mipi_tx_idi_field(const struct ide_mipi_tx_idi_fields_t *array,
		uint32_t arr_size, uint32_t id , uint32_t vc)
{
	uint32_t i = 0;

	if (array == NULL || arr_size == 0U) {
		ide_err("Invalid array!");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return -EINVAL;
	}

	for (i = 0; i < arr_size; i++) {
		if ((array[i].tx_id == id) && (array[i].vc == vc))
			break;
	}

	if (i == arr_size) {
		ide_err("Invalid id:%d, vc:%d\n", id, vc);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return array[i].field;
}

int32_t ide_mipi_tx_idi_frame_id_set(uint32_t id, uint32_t vc, uint32_t set)
{
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	enum ide_field_name frame_id_set_field =
		ide_get_mipi_tx_idi_field(frame_id_set_fields, (uint32_t)ARRAY_SIZE(frame_id_set_fields), id, vc);

	if ((int32_t)frame_id_set_field < 0) {
		ide_err("Cannot find frame id set field for id:%d, vc:%d", id, vc);
		return -EINVAL;
	}
	ide_write_field(frame_id_set_field, set);

	return 0;
}

int32_t ide_mipi_tx_idi_frame_id_en(uint32_t id, uint32_t vc, uint32_t en)
{
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	enum ide_field_name frame_id_en_field =
		ide_get_mipi_tx_idi_field(frame_id_en_fields, ARRAY_SIZE(frame_id_en_fields), id, vc);

	if ((int32_t)frame_id_en_field < 0) {
		ide_err("Cannot find frame id en field for id:%d, vc:%d", id, vc);
		return -EINVAL;
	}
	ide_write_field(frame_id_en_field, en);

	return 0;
}

int32_t ide_mipi_tx_idi_frame_id_init(uint32_t id, uint32_t vc, uint16_t init_frame_id)
{
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	enum ide_field_name frame_id_init_field =
		ide_get_mipi_tx_idi_field(frame_id_init_fields, ARRAY_SIZE(frame_id_init_fields), id, vc);

	if ((int32_t)frame_id_init_field < 0) {
		ide_err("Cannot find frame id init field for id:%d, vc:%d", id, vc);
		return -EINVAL;
	}
	ide_write_field(frame_id_init_field, init_frame_id);

	return 0;
}

int32_t ide_mipi_tx_idi_vc_mask(uint32_t id, uint32_t vc, bool mask)
{
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	enum ide_field_name vc_mask_field =
		ide_get_mipi_tx_idi_field(vc_mask_fields, ARRAY_SIZE(vc_mask_fields), id, vc);

	if ((int32_t)vc_mask_field < 0) {
		ide_err("Cannot find vc mask field for id:%d, vc:%d", id, vc);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ide_write_field(vc_mask_field, mask);

	return 0;
}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
int32_t ide_mipi_tx_dsi_dpicolorm(uint32_t id, bool reduced_colorm)
{
	enum ide_field_name reduced_colorm_field = (uint32_t)IDE_R_MIPI_TX0_DSI_F_REG_MIPI_TX0_DSI_DPICOLORM + id *
		((uint32_t)IDE_R_MIPI_TX1_DSI_F_REG_MIPI_TX1_DSI_DPICOLORM - (uint32_t)IDE_R_MIPI_TX0_DSI_F_REG_MIPI_TX0_DSI_DPICOLORM);

	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		ide_err("id(%d) is not in valid range(0~%d)!", id, (uint32_t)TX_WRAP_ID_MAX - 1U);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ide_write_field(reduced_colorm_field, reduced_colorm);

	return 0;
}

int32_t ide_mipi_tx_dsi_dpishutdn(uint32_t id, bool shutdn)
{
	enum ide_field_name shutdn_field = (uint32_t)IDE_R_MIPI_TX0_DSI_F_REG_MIPI_TX0_DSI_DPICOLORM + id *
		((uint32_t)IDE_R_MIPI_TX1_DSI_F_REG_MIPI_TX1_DSI_DPISHUTDN - (uint32_t)IDE_R_MIPI_TX0_DSI_F_REG_MIPI_TX0_DSI_DPISHUTDN);

	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		ide_err("id(%d) is not in valid range(0~%d)!", id, (uint32_t)TX_WRAP_ID_MAX - 1U);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ide_write_field(shutdn_field, shutdn);

	return 0;
}

int32_t ide_mipi_tx_dsi_dpiupdatecfg(uint32_t id, bool updatecfg)
{
	enum ide_field_name updatecfg_field = (uint32_t)IDE_R_MIPI_TX0_DSI_F_REG_MIPI_TX0_DSI_DPIUPDATECFG + id *
		((uint32_t)IDE_R_MIPI_TX1_DSI_F_REG_MIPI_TX1_DSI_DPIUPDATECFG - (uint32_t)IDE_R_MIPI_TX0_DSI_F_REG_MIPI_TX0_DSI_DPIUPDATECFG);

	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		ide_err("id(%d) is not in valid range(0~%d)!", id, (uint32_t)TX_WRAP_ID_MAX - 1U);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ide_write_field(updatecfg_field, updatecfg);

	return 0;
}

int32_t ide_mipi_tx_dsi_hw_tear_request(uint32_t id, bool activate_hw_te)
{
	enum ide_field_name hw_te_field = (uint32_t)IDE_R_MIPI_TX0_DSI_F_REG_MIPI_TX0_DSI_TEAR_REQUEST + id *
		((uint32_t)IDE_R_MIPI_TX1_DSI_F_REG_MIPI_TX1_DSI_TEAR_REQUEST - (uint32_t)IDE_R_MIPI_TX0_DSI_F_REG_MIPI_TX0_DSI_TEAR_REQUEST);

	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		ide_err("id(%d) is not in valid range(0~%d)!", id, (uint32_t)TX_WRAP_ID_MAX - 1U);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ide_write_field(hw_te_field, activate_hw_te);

	return 0;
}

int32_t ide_mipi_tx_dsi_edpite(uint32_t id, uint32_t *te_indication)
{
	enum ide_field_name edpite_field = (uint32_t)IDE_R_MIPI_TX0_DSI_F_REG_MIPI_TX0_DSI_EDPITE + id *
		((uint32_t)IDE_R_MIPI_TX1_DSI_F_REG_MIPI_TX1_DSI_EDPITE - (uint32_t)IDE_R_MIPI_TX0_DSI_F_REG_MIPI_TX0_DSI_EDPITE);

	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		ide_err("id(%d) is not in valid range(0~%d)!", id, (uint32_t)TX_WRAP_ID_MAX - 1U);
		return -EINVAL;
	}

	*te_indication = ide_read_field(edpite_field);

	return 0;
}

__attribute__((unused)) static int32_t ide_reset(void)
{
	int32_t ret = 0;

	ide_info("%s start", __func__);
#ifndef DEBUG_ONLY
	// ret = camsys_reset_modules(6, CAMSYS_R_IDE_SOFT_RST_F_IDE_DPI0_SOFT_RST,
	// 			   CAMSYS_R_IDE_SOFT_RST_F_IDE_DPI1_SOFT_RST,
	// 			   CAMSYS_R_IDE_SOFT_RST_F_IDE_MIPI_TX0_DPI2IPI_SOFT_RST,
	// 			   CAMSYS_R_IDE_SOFT_RST_F_IDE_MIPI_TX1_DPI2IPI_SOFT_RST,
	// 			   CAMSYS_R_IDE_SOFT_RST_F_IDE_IDI0_SOFT_RST,
	// 			   CAMSYS_R_IDE_SOFT_RST_F_IDE_IDI1_SOFT_RST);
#endif
	ide_info("%s end", __func__);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t ide_rgb2yuv_cfg(uint32_t id, enum rgb2yuv_output_dt_e rgb2yuv_dt, bool rgb2yuv_input_is_yuv, uint32_t *rgb2yuv_val)
{
	uint32_t val = 0;
	enum ide_field_name rgb2yuv_en_field = (uint32_t)IDE_R_MIPI_TX0_DPI2IPI_F_REG_MIPI_TX0_RGB2YUV_EN + id *
		((uint32_t)IDE_R_MIPI_TX1_DPI2IPI_F_REG_MIPI_TX1_RGB2YUV_EN - (uint32_t)IDE_R_MIPI_TX0_DPI2IPI_F_REG_MIPI_TX0_RGB2YUV_EN);
	enum ide_field_name yuv2ycbcr_en_field = (uint32_t)IDE_R_MIPI_TX0_DPI2IPI_F_REG_MIPI_TX0_YUV2YCBCR_EN + id *
		((uint32_t)IDE_R_MIPI_TX1_DPI2IPI_F_REG_MIPI_TX1_YUV2YCBCR_EN - (uint32_t)IDE_R_MIPI_TX0_DPI2IPI_F_REG_MIPI_TX0_YUV2YCBCR_EN);
	enum ide_field_name bypass_field = (uint32_t)IDE_R_MIPI_TX0_DPI2IPI_F_REG_MIPI_TX0_RGB_BYPASS + id *
		((uint32_t)IDE_R_MIPI_TX1_DPI2IPI_F_REG_MIPI_TX1_RGB_BYPASS - (uint32_t)IDE_R_MIPI_TX0_DPI2IPI_F_REG_MIPI_TX0_RGB_BYPASS);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	uint32_t yuv422_en_field = id ? IDE_R_MIPI_TX_REG_YUV422_EN_F_MIPI_TX1_YUV422_EN :
					IDE_R_MIPI_TX_REG_YUV422_EN_F_MIPI_TX0_YUV422_EN;
#endif
	if ((int32_t)rgb2yuv_dt == -1)
		return 0;
	switch (rgb2yuv_dt) {
	case RGB2YUV_OUT_DT_YUV422_8BIT:
		ide_set_field_val(val, (uint32_t)bypass_field, (uint32_t)IDE_DISABLE);
		if (rgb2yuv_input_is_yuv) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
			ide_err("yuv is not allowed for rgb2yuv");
			return -1;
#else
			//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
			ide_set_field_val(val, (uint32_t)rgb2yuv_en_field, (uint32_t)IDE_DISABLE);
#endif
		} else {
			ide_set_field_val(val, (uint32_t)rgb2yuv_en_field, (uint32_t)IDE_ENABLE);
		}
		ide_set_field_val(val, (uint32_t)yuv2ycbcr_en_field, (uint32_t)IDE_DISABLE);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		ide_write_field(yuv422_en_field, (uint32_t)IDE_ENABLE);
#endif
		break;
	case RGB2YUV_OUT_DT_YCC422_16BIT:
		ide_set_field_val(val, (uint32_t)bypass_field, (uint32_t)IDE_DISABLE);
		if (rgb2yuv_input_is_yuv) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
			ide_err("yuv is not allowed for rgb2yuv");
			return -1;
#else
			//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
			ide_set_field_val(val, (uint32_t)rgb2yuv_en_field, (uint32_t)IDE_DISABLE);
#endif
		} else {
			ide_set_field_val(val, (uint32_t)rgb2yuv_en_field, (uint32_t)IDE_ENABLE);
		}
		ide_set_field_val(val, (uint32_t)yuv2ycbcr_en_field, (uint32_t)IDE_ENABLE);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		ide_write_field(yuv422_en_field, (uint32_t)IDE_ENABLE);
#endif
		break;
	case RGB2YUV_OUT_DT_RGB101010:
	case RGB2YUV_OUT_DT_RGB888:
	case RGB2YUV_OUT_DT_RGB666_CONFIG1:
	case RGB2YUV_OUT_DT_RGB666_CONFIG2:
	case RGB2YUV_OUT_DT_RGB565_CONFIG1:
	case RGB2YUV_OUT_DT_RGB565_CONFIG2:
	case RGB2YUV_OUT_DT_RGB565_CONFIG3:
		if (rgb2yuv_input_is_yuv) {
			ide_err("yuv is not allowed for rgb2yuv bypass!!");
		} else {
			ide_set_field_val(val, (uint32_t)bypass_field, (uint32_t)IDE_ENABLE);
		}
		ide_set_field_val(val, (uint32_t)rgb2yuv_en_field, (uint32_t)IDE_DISABLE);
		ide_set_field_val(val, (uint32_t)yuv2ycbcr_en_field, (uint32_t)IDE_DISABLE);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		ide_write_field(yuv422_en_field, (uint32_t)IDE_DISABLE);
#endif
		break;
	default:
		ide_err("rgb2yuv cannot output datatype: %d!", rgb2yuv_dt);
		return -EINVAL;
	}
	*rgb2yuv_val = val;
	return 0;
}

static int32_t ide_dpi2ipi_cfg(uint32_t id, int8_t rgb2yuv_dt, uint32_t *dpi2ipi_val)
{
	uint32_t val = 0;
	uint32_t i = 0;
	enum ide_field_name dpi2ipi_sel_field = (uint32_t)IDE_R_MIPI_TX0_DPI2IPI_F_REG_MIPI_TX0_DPI2IPI_SEL + id *
		((uint32_t)IDE_R_MIPI_TX1_DPI2IPI_F_REG_MIPI_TX1_DPI2IPI_SEL -
		 (uint32_t)IDE_R_MIPI_TX0_DPI2IPI_F_REG_MIPI_TX0_DPI2IPI_SEL);
	enum ide_field_name input_dt_field = (uint32_t)IDE_R_MIPI_TX0_DPI2IPI_F_REG_MIPI_TX0_DPI2IPI_DATA_TYPE + id *
		((uint32_t)IDE_R_MIPI_TX1_DPI2IPI_F_REG_MIPI_TX1_DPI2IPI_DATA_TYPE -
		 (uint32_t)IDE_R_MIPI_TX0_DPI2IPI_F_REG_MIPI_TX0_DPI2IPI_DATA_TYPE);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < ARRAY_SIZE(dt_map); i++) {
		if ((int8_t)dt_map[i].rgb2yuv_dt == rgb2yuv_dt)
			break;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (i >= ARRAY_SIZE(dt_map)) {
		ide_err("Cannot support input dt: 0x%x", rgb2yuv_dt);
		return -EINVAL;
	}
	ide_set_field_val(val, (uint32_t)input_dt_field, (uint32_t)dt_map[i].dpi2ipi_dt);
	ide_set_field_val(val, (uint32_t)dpi2ipi_sel_field, (uint32_t)SEL_IPI);

	*dpi2ipi_val = val;

	return 0;
}

int32_t ide_dpi2ipi_wrapper_cfg(uint32_t id, enum ide_tx_intf_e intf, int8_t rgb2yuv_dt, uint32_t src_yuv)
{
	int32_t ret = 0;
	uint32_t dpi2ipi_val = 0;
	uint32_t rgb2yuv_val = 0;
	enum ide_field_name dpi2ipi_sel_field = (uint32_t)IDE_R_MIPI_TX0_DPI2IPI_F_REG_MIPI_TX0_DPI2IPI_SEL + id *
		((uint32_t)IDE_R_MIPI_TX1_DPI2IPI_F_REG_MIPI_TX1_DPI2IPI_SEL -
		 (uint32_t)IDE_R_MIPI_TX0_DPI2IPI_F_REG_MIPI_TX0_DPI2IPI_SEL);
	enum ide_reg_name dpi2ipi_wrapper_reg = (uint32_t)IDE_R_MIPI_TX0_DPI2IPI + id * ((uint32_t)IDE_R_MIPI_TX1_DPI2IPI - (uint32_t)IDE_R_MIPI_TX0_DPI2IPI);
	uint32_t tx_dpi_gated[TX_WRAP_ID_MAX] = {IDE_MIPI_TX0_DPI_GATED, IDE_MIPI_TX1_DPI_GATED};
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	uint32_t tx_dpi_rst_id[TX_WRAP_ID_MAX] = {RST_IDX_IDE_IDU0, RST_IDX_IDE_IDU1};
#endif

	/* Get RGB2YUV configuration value*/
	if (rgb2yuv_dt != -1) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = ide_rgb2yuv_cfg(id, rgb2yuv_dt, src_yuv, &rgb2yuv_val);
		if (ret < 0) {
			ide_err("set rgb2yuv output to %d failed!", rgb2yuv_dt);
			return ret;
		}
	}

	/* Get DPI2IPI configuraion value*/
	switch (intf) {
	case TX_IDI:
		ide_set_field_val(dpi2ipi_val, (uint32_t)dpi2ipi_sel_field, (uint32_t)SEL_IDI);
		break;
	case TX_IPI:
		ret = ide_dpi2ipi_cfg(id, rgb2yuv_dt, &dpi2ipi_val);
		if (ret < 0) {
			ide_err("dpi2ipi cfg failed!");
			return ret;
		}
		break;
	case TX_DPI:
	default:
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		osal_pr_debug("default dpi output\n");
		break;
	}
	/* Set DPI2IPI Wrapper register*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	hb_reset_notify(tx_dpi_rst_id[id], 1);
#endif
	ide_write_reg(IDE_R_CLOCK_GATED_EN, tx_dpi_gated[id]);
	ide_write_reg(dpi2ipi_wrapper_reg, DPI2IPI_DEFAULT_VAL);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ide_write_reg(dpi2ipi_wrapper_reg, rgb2yuv_val | dpi2ipi_val);
	ide_write_reg(IDE_R_CLOCK_GATED_EN, IDE_CLK_BYPASS_ALL);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	hb_reset_notify(tx_dpi_rst_id[id], 0);
#endif

	return ret;
}
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
int ide_dpi2idi_cfg(uint8_t id, uint32_t width, uint32_t height, uint8_t vc_idx)
{
	uint32_t dpi2idi_size = 0;
	ide_write_field(IDE_R_CLOCK_GATED_EN_F_CGM_CLK_IDI0_EN, 1);
	ide_set_field_val(dpi2idi_size, IDE_R_MIPI_TX_DPI2IDI_SIZE_F_REG_DPI2IDI_IMAGE_WIDTH, width);
	ide_set_field_val(dpi2idi_size, IDE_R_MIPI_TX_DPI2IDI_SIZE_F_REG_DPI2IDI_IMAGE_HEIGHT, height);
	ide_write_reg(IDE_R_MIPI_TX_DPI2IDI_SIZE, dpi2idi_size);

	ide_write_reg(IDE_R_MIPI_TX_DPI2IDI_VC, vc_idx);

	return 0;
}
#endif

#if IS_ENABLED(CONFIG_HOBOT_IDE_STL)
void ide_fusa_enable(void)
{
	ide_write_reg(IDE_R_PASSWORD, IDE_PASSWORD);
	ide_write_reg(IDE_R_FUSA_CTRL0, 0x0);
	ide_write_reg(IDE_R_FUSA_CTRL1, 0x0);
}

void ide_fusa_disable(void)
{
	ide_write_reg(IDE_R_PASSWORD, 0);
	ide_write_reg(IDE_R_FUSA_CTRL0, 0xFFC000);
	ide_write_reg(IDE_R_FUSA_CTRL1, 0xFFC000);
}
#endif
