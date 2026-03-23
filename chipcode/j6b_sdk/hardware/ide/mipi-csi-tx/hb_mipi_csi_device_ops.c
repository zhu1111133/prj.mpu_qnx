/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifdef __linux__
#include <linux/clk.h>
#include <linux/clk-provider.h>
#endif

#include "osal.h"
#include "hb_mipi_tx_dphy_drv.h"
#include "hb_mipi_common.h"
#include "hb_mipi_csi_device.h"
#include "hb_mipi_csi_device_ops.h"
#include "hb_mipi_csi_device_debug.h"
#include "hb_ide_wrapper_drv.h"
#include "hobot_camsys_ops.h"
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#include "hobot_j6p_rst.h"
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#include "hobot_j6b_rst.h"
#endif

#ifdef  MIPI_PRINT_INFO
#undef MIPI_PRINT_INFO
#endif
#define MIPI_PRINT_INFO "MIPI CSI TX OPS"

static struct mipi_csi_dev_priv_s csi_priv[2];
#define CNT_PRINT_PERIOD                  1000

#define MIPI_CSI_DEV_VPG_HSA_TIME         (0x16U)
#define MIPI_CSI_DEV_VPG_HBP_TIME         (0x4aU)
#define MIPI_CSI_DEV_VPG_HFP_TIME         (0x94U)
#define MIPI_CSI_DEV_VPG_HLINE_TIME       (0x1000U)
#define MIPI_CSI_DEV_VPG_VSA_LINES        (0x05U)
#define MIPI_CSI_DEV_VPG_VBP_LINES        (0x24U)
#define MIPI_CSI_DEV_VPG_VFP_LINES        (0x04U)
#define MIPI_CSI_DEV_VPG_BLK_LINES        (0x10U)

#define MIPI_CSI_DEV_IPI_HSA_HBP_TIME     (0x6U)

#define DEV_DPHY_STATE(s)                 (((s) >> 6))                               /*b'00 1xxx*/
#define DEV_DPHY_STATE_STOP(l)            (0xFFU >> ((MAX_OF_TX_PHY_LANES - (l)) << 1U))  /*b'11 11 11 11 (00 1xxx)*/

#define CLKMGR_RAISE                      (0x09)
#define CSI2_RAISE                        (0x01)
#define CONTI_CLK_MODE                    (0x1)
#define NON_CONTI_CLK_MODE                (0x0)
#define IPI_MAX_FRAME                     (0xffff)

#define ENABLE                            (0x1)
#define DISABLE                           (0x0)

#define DPHY_TEST_CLK_RESETN		(0x00000000)
#define DPHY_TEST_EN_RESETN			(0x00000000)

#define EN_WRITEDATA						(0x0)
#define EN_WRITEADDR						(0x1)

#define TXDATAWIDTH_8BIT                  (0)
#define TXDATAWIDTH_16BIT                 (1)
#define TXDATAWIDTH_32BIT                 (2)

enum mipi_csi_dev_test_clk_st_e {
	CLK_LOW,
	CLK_HIGH,
	CLK_MODE_MAX,
};

#define mipi_csi_dev_set_field_val(rv, f, fv) {\
	mipitx_set_field_val((rv), (uint32_t)(fv), mipi_csi_dev_fields[(f)].field_offset, mipi_csi_dev_fields[(f)].field_length);\
}

#define mipi_csi_dev_get_field_val(v, f) \
	mipitx_get_field_val((v), mipi_csi_dev_fields[(f)].field_offset, mipi_csi_dev_fields[(f)].field_length)

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int32_t hb_reset_notify(uint32_t id, uint32_t event);
void mipi_csi_dev_dphy_dump(uint32_t id, void *regbase, uint16_t testcode_start, uint16_t testcode_end);

static int32_t mipi_csi_dev_uninit(uint32_t id, void *regbase);
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static uint32_t mipi_csi_dev_nocheck;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static uint32_t mipi_csi_dev_notimeout;
struct intr_mask_t {
	char     name[101];
	enum mipi_csi_dev_reg_name reg;
	uint32_t unmask;
};

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define _IRQ_NAME_REG(reg) #reg, reg
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define REG2NAME(REG)      #REG

static struct intr_mask_t g_intr_mask[] = {
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_INT_MASK_N_VPG), 0x00000001},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_INT_MASK_N_PHY), 0x00000007},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_INT_MASK_N_IPI), 0x0000001f},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_INT_MASK_N_IDI), 0x000003ff},
	// {_IRQ_NAME_REG(MIPI_CSI_DEV_R_INT_MASK_N_IDI_VCX), 0xffffffff},
	// {_IRQ_NAME_REG(MIPI_CSI_DEV_R_INT_MASK_N_IDI_VCX2), 0xffffffff},
	// {_IRQ_NAME_REG(MIPI_CSI_DEV_R_INT_MASK_N_MT_IPI), 0xffffffff},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_INT_MASK_N_FAP_VPG), 0x00000001},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_INT_MASK_N_FAP_IDI), 0x000003ff},
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIE
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_INT_MASK_N_FAP_IDI_VCX), 0x00000fff},
#endif
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_INT_MASK_N_FAP_IPI), 0x0000001f},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_INT_MASK_N_FAP_PHY), 0x00000007},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_IPI_AP_STATUS), 0x00000005},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_IDI_AP_STATUS), 0x00000005},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_AMBAAPBINTF_AP_STATUS), 0x00000007},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_PHY_IF_CTRL_AP_STATUS), 0x00000073},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_REG_BANK_AP_STATUS), 0x00000003},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_IPI_FIFOCTRL_AP_STATUS), 0x000001f1},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_IDI_FIFOCTRL_AP_STATUS), 0x000001f1},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_PKT_BUILDER_AP_STATUS), 0x00000031},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_ERR_HANDLER_AP_STATUS), 0x00000008},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_SYNC_AP_STATUS), 0x00000008},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_PKT_IF_AP_STATUS), 0x00000031},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_ECF_AP_STATUS), 0x00000001},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_CMU_AP_STATUS), 0x00000001},
	// {_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_MT_IPI_CONTROL_AP_STATUS), 0x000000f1},
	// {_IRQ_NAME_REG(MIPI_CSI_DEV_R_MASK_N_IPI2_AP_STATUS), 0x00000003},
	{_IRQ_NAME_REG(MIPI_CSI_DEV_R_INT_MASK_N_DIAG0), 0x000fffff},
};

static osal_spinlock_t csi_io_lock;


struct mipi_tx_lanerate_table_s {
	uint32_t lower;	/*lowe boundary of birate range*/
	uint32_t upper;	/*upper boundary of birate range*/
	uint32_t val;	/*value of field*/
};

/* Refer to Table A-4 High-Speed Transition Times */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static struct mipi_tx_lanerate_table_s val_phy_stop_wait_time_reg[] = {
	{2450,	2500, 67},
	{2400,	2450, 66},
	{2350,	2400, 66},
	{2300,	2350, 65},
	{2250,	2300, 63},
	{2200,	2250, 62},
	{2150,	2200, 61},
	{2100,	2150, 59},
	{2050,	2100, 58},
	{2000,	2050, 56},
	{1950,	2000, 56},
	{1900,	1950, 55},
	{1850,	1900, 54},
	{1800,	1850, 54},
	{1750,	1800, 53},
	{1700,	1750, 53},
	{1650,	1700, 53},
	{1600,	1650, 52},
	{1550,	1600, 52},
	{1500,	1550, 52},
	{1450,	1500, 49},
	{1400,	1450, 49},
	{1350,	1400, 47},
	{1300,	1350, 46},
	{1250,	1300, 45},
	{1200,	1250, 43},
	{1150,	1200, 42},
	{1100,	1150, 39},
	{1050,	1100, 38},
	{1000,	1050, 38},
	{950,	1000, 36},
	{900,	950,  35},
	{850,	900,  32},
	{800,	850,  32},
	{750,	800,  31},
	{700,	750,  29},
	{650,	700,  28},
	{600,	650,  27},
	{550,	600,  26},
	{500,	550,  24},
	{450,	500,  23},
	{400,	450,  21},
	{350,	400,  20},
	{325,	350,  18},
	{300,	325,  19},
	{275,	300,  18},
	{250,	275,  17},
	{235,	250,  16},
	{220,	235,  15},
	{205,	220,  13},
	{190,	205,  13},
	{180,	190,  13},
	{170,	180,  13},
	{160,	170,  13},
	{150,	160,  13},
	{140,	150,  12},
	{130,	140,  11},
	{120,	130,  11},
	{110,	120,  11},
	{100,	110,  11},
	{90,	100,  10},
	{80,	90,   10},
	{0,	80,   10},
};

static uint32_t mipi_csi_dev_read_reg(uint32_t id, void *regbase, enum mipi_csi_dev_reg_name reg)
{
	if (NULL == regbase) {
		MIPI_ERR("[P%d]regbase is NULL, cannot read reg!!\n", id);
		return 0;
	}
	if (reg >= MIPI_CSI_DEV_REG_CNT) {
		MIPI_ERR("[P%d]Unsupported reg enum: %d\n", id, reg);
		return 0;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	return mipitx_read_reg(regbase, mipi_csi_dev_regs[reg].offset);
}

static void mipi_csi_dev_write_reg(uint32_t id, void *regbase, enum mipi_csi_dev_reg_name reg, uint32_t value)
{
	if (NULL == regbase) {
		MIPI_ERR("[P%d]regbase is NULL, cannot write reg!!\n", id);
		return;
	}
	if (reg >= MIPI_CSI_DEV_REG_CNT) {
		MIPI_ERR("[P%d]Unsupported reg enum: %d\n", id, reg);
		return;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]Set register [0x%x]: 0x%x\n", id, mipi_csi_dev_regs[reg].offset, value);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	mipitx_write_reg(regbase, mipi_csi_dev_regs[reg].offset, value);
}

static uint32_t mipi_csi_dev_read_field(uint32_t id, void *regbase, enum mipi_csi_dev_field_name field)
{
	uint32_t val = 0;
	const struct mipi_reg_field_info_t *info = NULL;

	if (NULL == regbase) {
		MIPI_ERR("[P%d]regbase is NULL, cannot read field!!\n", id);
		return 0;
	}
	if (field >= MIPI_CSI_DEV_REG_FIELD_CNT) {
		MIPI_ERR("[P%d]Unsupported field enum: %d\n", id, field);
		return 0;
	}

	info = &mipi_csi_dev_fields[field];
	osal_spin_lock(&csi_io_lock);
	switch (info->access) {
		case REG_ACC_WO:
		case REG_ACC_WC:
		case REG_ACC_NONE:
		case REG_ACC_MAX:
			MIPI_ERR("[P%d]Unsupported read field\n", id);
			break;
		default:
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
			mipitx_read_field(regbase, info->reg_offset, info->field_offset, info->field_length);
			break;
	}
	osal_spin_unlock(&csi_io_lock);

	return val;
}

static void mipi_csi_dev_write_field(uint32_t id, void *regbase,
		enum mipi_csi_dev_field_name field, uint32_t field_value)
{
#ifndef DEBUG_ONLY
	uint32_t val = 0;
#endif
	const struct mipi_reg_field_info_t *info = NULL;

	if (NULL == regbase) {
		MIPI_ERR("[P%d]regbase is NULL, cannot write field!!\n", id);
		return;
	}
	if (field >= MIPI_CSI_DEV_REG_FIELD_CNT) {
		MIPI_ERR("[P%d]Unsupported field enum: %d\n", field, id);
		return;
	}

	info = &mipi_csi_dev_fields[field];
	osal_spin_lock(&csi_io_lock);
	switch (info->access) {
		case REG_ACC_RO:
		case REG_ACC_RC:
		case REG_ACC_NONE:
		case REG_ACC_MAX:
			break;
		default:
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
			MIPI_DBG("[P%d]Set register field [0x%x][%d:%d]: 0x%x\n", id,
					info->reg_offset, info->field_offset + info->field_length - 1U, info->field_offset, field_value);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
			mipitx_write_field(regbase, info->reg_offset, info->field_offset, info->field_length, field_value);
			break;
	}
	osal_spin_unlock(&csi_io_lock);
}

static void mipi_csi_dev_irq_enable(uint32_t id, void *regbase)
{
	uint32_t i;

	for (i = 0; i < sizeof(g_intr_mask) / sizeof(struct intr_mask_t); i++) {
		uint32_t temp = 0;
		temp = mipi_csi_dev_read_reg(id, regbase, g_intr_mask[i].reg);
		temp &= ~(0xffffffff);
		temp |= g_intr_mask[i].unmask;
		mipi_csi_dev_write_reg(id, regbase, g_intr_mask[i].reg, temp);
	}
}

static void mipi_csi_dev_irq_disable(uint32_t id, void *regbase)
{
	uint32_t i;

	for (i = 0; i < sizeof(g_intr_mask) / sizeof(struct intr_mask_t); i++) {
		uint32_t temp = 0;
		temp = mipi_csi_dev_read_reg(id, regbase, g_intr_mask[i].reg);
		temp &= ~(0xffffffff);
		mipi_csi_dev_write_reg(id, regbase, g_intr_mask[i].reg, temp);
	}
}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
void mipi_csi_dev_cmm_assert_ctrl(uint32_t id, uint32_t on_off)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint32_t cmm_reg[] = {RST_IDX_CMM_MIPI_TX0_LANEBYTE , RST_IDX_CMM_MIPI_TX1_LANEBYTE};
#else
	uint32_t cmm_reg[] = {RST_IDX_CMM_MIPI_TX0_LANEBYTE};
#endif

	hb_reset_notify(cmm_reg[id], on_off);
}
#endif

static uint32_t mipi_csi_dev_get_phy_stop_wait_time(uint32_t id, uint16_t mipiclk, uint16_t lanenum)
{
	uint16_t lanerate = mipiclk / lanenum;
	uint32_t phy_stop_wait_time = 0;
	uint16_t i;

	if (lanenum == 1U) {
		return 0;
	}

	for (i = 0; i < sizeof(val_phy_stop_wait_time_reg) / sizeof(struct mipi_tx_lanerate_table_s); i++) {
		if ((lanerate >= val_phy_stop_wait_time_reg[i].lower) &&
		    (lanerate <= val_phy_stop_wait_time_reg[i].upper)) {
			phy_stop_wait_time = val_phy_stop_wait_time_reg[i].val;
			return phy_stop_wait_time;
		}
	}

	MIPI_ERR("[TX%d]can't find correct phy_stop_wait_time!", id);
	return 0;
}

/**
 * @brief mipi_csi_dev_get_hline : get hline time in vpg mode
 *
 * @param [in] control : mipi dev config
 *
 * @return uint16_t hline
 */
static uint16_t mipi_csi_dev_get_hline(uint32_t id, uint32_t datatype, uint16_t linelenth, uint32_t lanenum)
{
	uint16_t hline = 0;
	linelenth = linelenth >> 3;

	switch (datatype) {
	case MIPI_CSI2_DT_YUV420_8:
	case MIPI_CSI2_DT_RAW_12:
		hline = linelenth * 12U;
		break;
	case MIPI_CSI2_DT_YUV420_10:
		hline = linelenth * 15U;
		break;
	case MIPI_CSI2_DT_YUV422_8:
	case MIPI_CSI2_DT_RAW_16:
	case MIPI_CSI2_DT_RGB565:
		hline = linelenth * 16U;
		break;
	case MIPI_CSI2_DT_RAW_8:
		hline = linelenth * 8U;
		break;
	case MIPI_CSI2_DT_RAW_10:
		hline = linelenth * 10U;
		break;
	case MIPI_CSI2_DT_RAW_14:
		hline = linelenth * 14U;
		break;
	case MIPI_CSI2_DT_YUV422_10:
	case MIPI_CSI2_DT_RAW_20:
		hline = linelenth * 20U;
		break;
	case MIPI_CSI2_DT_RGB666:
		hline = linelenth * 18U;
		break;
	case MIPI_CSI2_DT_RGB888:
		hline = linelenth * 24U;
		break;
	default:
		MIPI_ERR("[P%d]data type 0x%x not support\n", id, datatype);
		return 0;
	}
	if (linelenth == 0U)
		hline = MIPI_CSI_DEV_VPG_HLINE_TIME;
	hline = (uint16_t)(hline / lanenum);
	MIPI_INFO("[P%d]mipi dev vpg hline: %d\n", id, hline);

	return hline;
}

/**
 * @brief mipi_csi_dev_vpg_get_blk : get mipi dev blk in vpg mode
 *
 * @param [in] control : mipi dev config
 *
 * @return uint16_t blk
 */
static uint16_t mipi_csi_dev_vpg_get_blk(uint32_t id, uint16_t framelenth, uint16_t height)
{
	uint32_t blanking;
#if defined(__QNX__) || defined(HOBOT_MCU_CAMSYS)
	blanking = framelenth - MIPI_CSI_DEV_VPG_VSA_LINES -
						MIPI_CSI_DEV_VPG_VBP_LINES - MIPI_CSI_DEV_VPG_VFP_LINES - height;
#elif defined(__linux__)
	blanking = framelenth - g_csi_debug[id]->vpg_cfg.vs -
						g_csi_debug[id]->vpg_cfg.vbp - g_csi_debug[id]->vpg_cfg.vfp - height;
#endif

	if (framelenth == 0U || framelenth == height)
		blanking = MIPI_CSI_DEV_VPG_BLK_LINES;
	MIPI_INFO("[P%d]mipi dev blanking: %d\n", id, blanking);

	return (uint16_t)blanking;
}
#if 0
/**
 * @brief mipi_csi_dev_vpg_get_vfp : get mipi dev vfp in vpg mode
 *
 * @param [in] control : mipi dev config
 *
 * @return uint16_t vfp
 */
static uint16_t mipi_csi_dev_vpg_get_vfp(uint16_t framelenth, uint16_t height)
{
	uint16_t vfp = framelenth - MIPI_CSI_DEV_VPG_VSA_LINES - MIPI_CSI_DEV_VPG_VBP_LINES - height;

	if (framelenth == 0 || framelenth == height)
		vfp = MIPI_CSI_DEV_VPG_VFP_LINES;
	mipi_csi_dev_inf(id, "mipi dev vfp: %d", vfp);

	return vfp;
}
#endif
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t mipi_csi_dev_initialize_ipi(uint32_t id, void *regbase, struct mipi_csi_dev_cfg_t *config)
{
	uint32_t v_lines = config->ipi_lines != 0U ? config->ipi_lines : config->height;
	uint32_t value = 0;

	MIPI_INFO("[P%d]mipi dev init ipi ch: %d h_pixels %d v_lines %d\n", id,
					 config->channel_num, config->width, v_lines);
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define MIPI_CONFIG_IPI(i)                                                                             \
	if ((uint32_t)(i) <= config->channel_num) {                                                                    \
		/* Configure IPI frame/line number & packet header */                                          \
		mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_IPI##i##_PKT_CFG_F_IPI##i##_FRAME_NUM_MODE, 0U);    \
		mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_IPI##i##_PKT_CFG_F_IPI##i##_LINE_NUM_MODE, 0U);     \
		mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_IPI##i##_PKT_CFG_F_IPI##i##_HSYNC_PKT_EN, 0U);      \
		mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_IPI##i##_PKT_CFG_F_IPI##i##_VC, ((uint32_t)(i) - 1U));            \
		mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_IPI##i##_PKT_CFG_F_IPI##i##_DT, (uint32_t)config->datatype); \
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_IPI##i##_PKT_CFG, value);                   \
		/* Configure IPI maximum frame number */                                                       \
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_IPI##i##_MAX_FRAME_NUM, IPI_MAX_FRAME);     \
		/* Configure IPI horizontal resolution */                                                      \
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_IPI##i##_PIXELS, config->width);            \
		/* Configure IPI vertical resolution */                                                        \
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_IPI##i##_LINES, v_lines);                   \
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_IPI##i##_HSA_HBP_TIME,                      \
					   MIPI_CSI_DEV_IPI_HSA_HBP_TIME);                                                 \
	}
	/* Configure IPI frame/line number & packet header */
	mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_IPI_PKT_CFG_F_IPI_FRAME_NUM_MODE, 0U);
	mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_IPI_PKT_CFG_F_IPI_LINE_NUM_MODE, 0U);
	mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_IPI_PKT_CFG_F_IPI_HSYNC_PKT_EN, 0U);
	mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_IPI_PKT_CFG_F_IPI_VC, 0U);
	mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_IPI_PKT_CFG_F_IPI_DT, (uint32_t)config->datatype);
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_IPI_PKT_CFG, value);
	/* Configure IPI maximum frame number */
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_IPI_MAX_FRAME_NUM, IPI_MAX_FRAME);
	/* Configure IPI horizontal resolution */
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_IPI_PIXELS, config->width);
	/* Configure IPI vertical resolution */
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_IPI_LINES, v_lines);

	value = 0;
	MIPI_CONFIG_IPI(2);

	value = 0;
	MIPI_CONFIG_IPI(3);

	value = 0;
	MIPI_CONFIG_IPI(4);
#undef MIPI_CONFIG_IPI

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t mipi_csi_dev_initialize_vpg(uint32_t id, void *regbase, struct mipi_csi_dev_cfg_t *config)
{
	uint32_t  ncount = 0;
	uint32_t status = 0;
	uint32_t value = 0;
	uint32_t  vc = (config->channel_num != 0U) ? config->channel_sel[0] : 0U;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)hb_ide_wrapper_path_cfg(id, TX_IPI, RGB2YUV_OUT_DT_RGB888, 0);
#endif

	/* Disable the Video Pattern Generator */
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_VPG_CTRL_F_VPG_EN, DISABLE);
	/* Wait for VPG idle */
	if (0U == mipi_csi_dev_nocheck) {
		do {
			status = mipi_csi_dev_read_reg(id, regbase, MIPI_CSI_DEV_R_VPG_STATUS);
			if (ncount >= MAX_OF_MIPITX_CHECK) {
				MIPI_ERR("[P%d]VPG Status: 0x%x\n", id, status);
				return -1;
			}
			osal_msleep(10);
			ncount++;
		} while (status);
	}
	/* Configure the VPG mode */
	mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_VPG_MODE_CFG_F_VPG_ORIENTATION, (uint32_t)config->vpg_mode);
	mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_VPG_MODE_CFG_F_VPG_MODE, 0U);
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_MODE_CFG, value);

	value = 0;
	mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_VPG_PKT_CFG_F_VPG_LINE_NUM_MODE, 0U);
	mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_VPG_PKT_CFG_F_VPG_HSYNC_PKT_EN, (uint32_t)config->vpg_hsyncpkt_en);
	mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_VPG_PKT_CFG_F_VPG_VC, (uint32_t)vc);
	mipi_csi_dev_set_field_val(value, MIPI_CSI_DEV_R_VPG_PKT_CFG_F_VPG_DT, (uint32_t)config->datatype);
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_PKT_CFG, value);

	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_PKT_SIZE,
				   config->width);

#ifdef __linux__
	if (g_csi_debug[id] != NULL) {
		if (g_csi_debug[id]->vpg_cfg.hs == 0U) {
			g_csi_debug[id]->vpg_cfg.hs = MIPI_CSI_DEV_VPG_HSA_TIME;
		}

		if (g_csi_debug[id]->vpg_cfg.hbp == 0U) {
			g_csi_debug[id]->vpg_cfg.hbp = MIPI_CSI_DEV_VPG_HBP_TIME;
		}

		if (g_csi_debug[id]->vpg_cfg.vs == 0U) {
			g_csi_debug[id]->vpg_cfg.vs = MIPI_CSI_DEV_VPG_VSA_LINES;
		}

		if (g_csi_debug[id]->vpg_cfg.vbp == 0U) {
			g_csi_debug[id]->vpg_cfg.vbp = MIPI_CSI_DEV_VPG_VBP_LINES;
		}

		if (g_csi_debug[id]->vpg_cfg.vfp == 0U) {
			g_csi_debug[id]->vpg_cfg.vfp = MIPI_CSI_DEV_VPG_VFP_LINES;
		}
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_HSA_TIME,
				   	g_csi_debug[id]->vpg_cfg.hs);
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_HBP_TIME,
					g_csi_debug[id]->vpg_cfg.hbp);
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_HLINE_TIME,
					mipi_csi_dev_get_hline(id, config->datatype, config->linelenth, config->lanes));
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_VSA_LINES,
					g_csi_debug[id]->vpg_cfg.vs);
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_VBP_LINES,
					g_csi_debug[id]->vpg_cfg.vbp);
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_VFP_LINES,
					g_csi_debug[id]->vpg_cfg.vfp);
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_BK_LINES,
					mipi_csi_dev_vpg_get_blk(id, config->framelenth, config->height));
	}
#else

		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_HSA_TIME,
				   	MIPI_CSI_DEV_VPG_HSA_TIME);
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_HBP_TIME,
					MIPI_CSI_DEV_VPG_HBP_TIME);
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_HLINE_TIME,
					mipi_csi_dev_get_hline(id, config->datatype, config->linelenth, config->lanes));
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_VSA_LINES,
					MIPI_CSI_DEV_VPG_VSA_LINES);
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_VBP_LINES,
					MIPI_CSI_DEV_VPG_VBP_LINES);
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_VFP_LINES,
					MIPI_CSI_DEV_VPG_VFP_LINES);
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_BK_LINES,
					mipi_csi_dev_vpg_get_blk(id, config->framelenth, config->height));
#endif
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_ACT_LINES,
					config->height);
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_VPG_MAX_FRAME_NUM,
					IPI_MAX_FRAME);

	return 0;
}
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t mipi_csi_dev_wait_phy_ready(uint32_t id, void *regbase, uint32_t lanes)
{
	uint16_t ncount = 0;
	uint32_t status = 0;

	/* Wait for the PHY power-up */
	do {
		status = mipi_csi_dev_read_reg(id, regbase, MIPI_CSI_DEV_R_PHY_STATUS);
		if (status)
			MIPI_INFO("[P%d]PHY status: 0x%x\n", id, status);
		if (!(mipi_csi_dev_get_field_val(status, MIPI_CSI_DEV_R_PHY_STATUS_F_TXULPSACTIVENOT_CLK) == 1U &&
				mipi_csi_dev_get_field_val(status, MIPI_CSI_DEV_R_PHY_STATUS_F_TXSTOPSTATE_CLK) == 1U &&
				mipi_csi_dev_get_field_val(status, MIPI_CSI_DEV_R_PHY_STATUS_F_PLL_LOCK) == 1U &&
				mipi_csi_dev_get_field_val(status, MIPI_CSI_DEV_R_PHY_STATUS_F_LANE_MAX_NUM) == (MAX_OF_TX_PHY_LANES - 1U))) {
			ncount++;
			osal_msleep(10);
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
			MIPI_DBG("[P%d]PHY status: 0x%x\n", id, status);
			continue;
		}
		if ((DEV_DPHY_STATE(status) & DEV_DPHY_STATE_STOP(lanes)) ==
			DEV_DPHY_STATE_STOP(lanes)) {
			MIPI_INFO("[P%d]Lane[%d] matched, tried: %d\n", id, lanes, ncount + 1U);
			return 0;
		}
		ncount++;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		osal_msleep(10);
	} while (mipi_csi_dev_notimeout || ncount <= MAX_OF_MIPITX_CHECK);
	MIPI_ERR("[P%d]Timeout of 5s to wait PHY ready, status: 0x%x\n", id, status);

	return -1;
}

static int32_t mipi_csi_dev_start(uint32_t id, void *regbase, struct mipi_csi_dev_cfg_t *config)
{
	int32_t ret = 0;

	if (BIT(MIPI_CSI_DEV_STOP) != csi_priv[id].status && BIT(MIPI_CSI_DEV_INIT) != csi_priv[id].status) {
		MIPI_WARN("[P%d]mipi dev can't start, because status=0x%x\n", id, csi_priv[id].status);
		return -EBUSY;
	}

	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_CSI2_RESETN, CSI2_RAISE);
	if ((config->mipiclk / config->lanes) > 1500U) {
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY_CAL, 0x01);
		osal_usleep(80);
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY_CAL, 0x0);
	}

	ret = mipi_csi_dev_wait_phy_ready(id, regbase, config->lanes);
	if (0 != ret) {
		MIPI_ERR("[P%d]mipi dev phy stop state error!(ret = %d)\n", id, ret);
		return ret;
	}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	hobot_mipi_tx_dphy_pll_fusa_ctrl(id, 1U);
#endif

	if (config->mipiclk / config->lanes <= SRCAL_LANE_RATE_THR) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = hobot_mipi_tx_dphy_wait_srcal(MIPI_CSI_TX_TYPE, id);
		if (0 != ret) {
			MIPI_ERR("[P%d]mipi dev phy wait srcal failed!(ret = %d)\n", id, ret);
			return ret;
		}
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	mipi_csi_dev_cmm_assert_ctrl(id, 0);
#endif
	/* Configure the High-Speed clock */
	if (config->lpclk_mode)
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_LPCLK_CTRL, CONTI_CLK_MODE);
	/* Enalbe the Video Pattern Generator */
	if (config->vpg)
		mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_VPG_CTRL_F_VPG_EN, ENABLE);
	mipi_csi_dev_irq_enable(id, regbase);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	csi_priv[id].status = BIT(MIPI_CSI_DEV_START);

	if (csi_priv[id].fusa_ops.fusa_clear != NULL)
		csi_priv[id].fusa_ops.fusa_clear(id);
	if (csi_priv[id].fusa_ops.fusa_start != NULL) {

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
		// j6b enable all fusa when set idi_enable flag, because idi_enable register moved to cam_top
		// otherwise， only enable fusa mask other than idi path
		if (config->idi_enable == 1U)
			csi_priv[id].fusa_ops.fusa_start(id, 1U);
		else
#endif
			csi_priv[id].fusa_ops.fusa_start(id, 0U);
}

	return 0;
}

static int32_t mipi_csi_dev_connector_start(uint32_t id, void *regbase, struct mipi_csi_dev_cfg_t *config)
{
	int32_t ret = 0;
	int32_t i = 0;

	if (BIT(MIPI_CSI_DEV_STOP) != csi_priv[id].status && BIT(MIPI_CSI_DEV_INIT) != csi_priv[id].status) {
		MIPI_WARN("[P%d]mipi dev can't start, because status=0x%x\n", id, csi_priv[id].status);
		return -EBUSY;
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
#if IS_ENABLED(CONFIG_HOBOT_IDE_WRAPPER)
	//1. mask all vc, Avoid conflicts by vin data
	for (i = 0; i < (int32_t)VC_ID_MAX; i++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		hb_ide_wrapper_idi_vc_mask(id, i, 1);
	}
	// 2. change to idi, avoid ipi overflow
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = hb_ide_wrapper_path_cfg((uint32_t)id, TX_IDI, (int8_t)RGB2YUV_OUT_DT_YUV422_8BIT, 0);	//close ipi wait phy stop
	if (0 != ret) {
		MIPI_ERR("ide data path cfg failed.[%d]\n", ret);
		return ret;
	}
#endif
#endif

	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_CSI2_RESETN, CSI2_RAISE);

	ret = mipi_csi_dev_wait_phy_ready(id, regbase, config->lanes);
	if (0 != ret) {
		MIPI_ERR("[P%d]mipi dev phy stop state error!(ret = %d)\n", id, ret);
		return ret;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	hobot_mipi_tx_dphy_pll_fusa_ctrl(id, 1U);
#endif

	if (config->mipiclk / config->lanes <= SRCAL_LANE_RATE_THR) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = hobot_mipi_tx_dphy_wait_srcal(MIPI_CSI_TX_TYPE, id);
		if (0 != ret) {
			MIPI_ERR("[P%d]mipi dev phy wait srcal failed!(ret = %d)\n", id, ret);
			return ret;
		}
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
#if IS_ENABLED(CONFIG_HOBOT_IDE_WRAPPER)
	// 3. change to ipi, streamon
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = hb_ide_wrapper_path_cfg((uint32_t)id, TX_IPI, (int8_t)RGB2YUV_OUT_DT_YUV422_8BIT, 0);
	if (0 != ret) {
		MIPI_ERR("ide data path cfg failed.[%d]\n", ret);
		return ret;
	}
#endif
#endif

	/* Configure the High-Speed clock */
	if (config->lpclk_mode)
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_LPCLK_CTRL, CONTI_CLK_MODE);
	/* Enalbe the Video Pattern Generator */
	if (config->vpg)
		mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_VPG_CTRL_F_VPG_EN, ENABLE);
	mipi_csi_dev_irq_enable(id, regbase);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	csi_priv[id].status = BIT(MIPI_CSI_DEV_START);

	if (csi_priv[id].fusa_ops.fusa_clear != NULL)
		csi_priv[id].fusa_ops.fusa_clear(id);
	if (csi_priv[id].fusa_ops.fusa_start != NULL)
		csi_priv[id].fusa_ops.fusa_start(id, 0U);

	return 0;
}

static int32_t mipi_csi_dev_stop(uint32_t id, void *regbase)
{
	if (BIT(MIPI_CSI_DEV_START) != csi_priv[id].status) {
		MIPI_ERR("[P%d]mipi dev is not start\n", id);
		return 0;
	}

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	mipi_csi_dev_cmm_assert_ctrl(id, 1);
#endif

	if (csi_priv[id].fusa_ops.fusa_stop != NULL)
		csi_priv[id].fusa_ops.fusa_stop(id);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	hobot_mipi_tx_dphy_pll_fusa_ctrl(id, 0U);
#endif

	mipi_csi_dev_irq_disable(id, regbase);
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_VPG_CTRL_F_VPG_EN, DISABLE);
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_LPCLK_CTRL, NON_CONTI_CLK_MODE);
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_CSI2_RESETN, 0);

	if(csi_priv[id].cfg.idi_enable) {
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		hb_ide_wrapper_path_cfg(id, TX_IPI, RGB2YUV_OUT_DT_RGB888, 0);
		osal_msleep(5);
#endif
		hb_ide_wrppaer_reset_dpi(id);
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	csi_priv[id].status = BIT(MIPI_CSI_DEV_STOP);

	return 0;
}

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
uint8_t mipi_csi_dev_dphy_testdata_read(uint32_t id, void *regbase, uint16_t testcode)
{
	uint32_t regv = 0;

	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_CLK_RESETN);	/*set testclk to low*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1, DPHY_TEST_EN_RESETN);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTEN, EN_WRITEADDR);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0_F_PHY0_TESTCLK, (uint32_t)CLK_HIGH);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTDIN, 0x00);	/*place 0x00 in testdin*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0_F_PHY0_TESTCLK, (uint32_t)CLK_LOW);	/*set testen to low*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1, DPHY_TEST_EN_RESETN);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTDIN,
			BIT_15_8((uint32_t)testcode));	/*place 0x00 in testdin*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0_F_PHY0_TESTCLK, (uint32_t)CLK_HIGH);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0_F_PHY0_TESTCLK, (uint32_t)CLK_LOW);	/*set testen to low*/

	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTEN, EN_WRITEADDR);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0_F_PHY0_TESTCLK, (uint32_t)CLK_HIGH);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTDIN,
			BIT_7_0((uint32_t)testcode));	/*place 0x00 in testdin*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0_F_PHY0_TESTCLK, (uint32_t)CLK_LOW);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTEN, EN_WRITEDATA);	/*set testen to low*/

	regv = mipi_csi_dev_read_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTDOUT);	/*place 0x00 in testdin*/
	return (uint8_t)regv;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(mipi_csi_dev_dphy_testdata_read);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
void mipi_csi_dev_dphy_testdata(uint32_t id, void *regbase, uint16_t testcode, uint8_t testdata)
{
#ifdef DEBUG_ONLY
	mipi_csi_dev_inf(id, "dphy write 0x%04x 0x%02x", testcode, testdata);
	return;
#endif
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_CLK_RESETN);	/*set testclk to low*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1, DPHY_TEST_EN_RESETN);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTEN, EN_WRITEADDR);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0_F_PHY0_TESTCLK, (uint32_t)CLK_HIGH);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTDIN, 0x00);	/*place 0x00 in testdin*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0_F_PHY0_TESTCLK, (uint32_t)CLK_LOW);	/*set testen to low*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1, DPHY_TEST_EN_RESETN);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTDIN,
			BIT_15_8((uint32_t)testcode));	/*place 0x00 in testdin*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0_F_PHY0_TESTCLK, (uint32_t)CLK_HIGH);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0_F_PHY0_TESTCLK, (uint32_t)CLK_LOW);	/*set testen to low*/

	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTEN, EN_WRITEADDR);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0_F_PHY0_TESTCLK, (uint32_t)CLK_HIGH);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTDIN,
			BIT_7_0((uint32_t)testcode));	/*place 0x00 in testdin*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0_F_PHY0_TESTCLK, (uint32_t)CLK_LOW);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTEN, EN_WRITEDATA);	/*set testen to low*/

	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTDIN,
			BIT_7_0((uint32_t)testdata));	/*place 0x00 in testdin*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0_F_PHY0_TESTCLK, (uint32_t)CLK_HIGH);	/*set testen to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0_F_PHY0_TESTCLK, (uint32_t)CLK_LOW);	/*set testen to low*/
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(mipi_csi_dev_dphy_testdata);
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
uint8_t mipi_csi_dev_dphy_testdata_read(uint32_t id, void *regbase, uint16_t testcode)
{
	return hobot_mipi_tx_dphy_testdata_read(MIPI_CSI_TX_TYPE, id, testcode);
}

void mipi_csi_dev_dphy_testdata(uint32_t id, void *regbase, uint16_t testcode, uint8_t testdata)
{
	return hobot_mipi_tx_dphy_testdata(MIPI_CSI_TX_TYPE, id, testcode, testdata);
}

#elif defined (CONFIG_HOBOT_CHIP_J5)
uint8_t mipi_csi_dev_dphy_testdata_read(uint32_t id, void *regbase, uint16_t testcode)
{
	uint8_t regv = 0;

	/*write test code*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1, DPHY_TEST_ENABLE); /*set testen to high*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_CLK);    /*set testclk to high*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_RESETN); /*set testclk to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTDIN,
			testcode >> 8);    /*set testen to low, set test code MSBS*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_CLK);    /*set testclk to high*/

	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_RESETN); /*set testclk to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTEN, ENABLE); /*set testen to high*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_CLK);    /*set testclk to high*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTDIN,
			testcode); /*set test code LSBS*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_RESETN); /*set testclk to low*/

	regv = mipi_csi_dev_read_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTDOUT);

	return regv;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(mipi_csi_dev_dphy_testdata_read);

void mipi_csi_dev_dphy_testdata(uint32_t id, void *regbase, uint16_t testcode, uint8_t testdata)
{
#ifdef DEBUG_ONLY
	mipi_csi_dev_inf(id, "dphy write 0x%04x 0x%02x", testcode, testdata);
	return;
#endif
	/*write test code*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1, DPHY_TEST_ENABLE); /*set testen to high*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_CLK);    /*set testclk to high*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_RESETN); /*set testclk to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTDIN,
			testcode >> 8);    /*set testen to low, set test code MSBS*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_CLK);    /*set testclk to high*/

	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_RESETN); /*set testclk to low*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTEN, ENABLE); /*set testen to high*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_CLK);    /*set testclk to high*/
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1_F_PHY0_TESTDIN, testcode); /*set test code LSBS*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_RESETN); /*set testclk to low*/

	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL1, testdata);         /*set test data*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_CLK);    /*set testclk to high*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_RESETN); /*set testclk to low*/
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]dphy test code:0x%x, data: 0x%x\n", id, testcode, testdata);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL_GPL(mipi_csi_dev_dphy_testdata);
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void mipi_csi_dev_dphy_dummy_testclk(uint32_t id, void *regbase)
{
	int32_t i;

	for (i= 0; i < 10; i++) {
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_CLK_RESETN);
		mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, 0x2);
	}
	return ;
}
#endif

static int32_t mipi_csi_dev_dphy_initialize(uint32_t id, void *regbase, void *phy_regbase,
		uint16_t mipiclk, uint16_t lane, uint16_t settle)
{
	int32_t ret = 0;

	MIPI_INFO("[P%d]dphy initialize begin\n", id);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	camsys_set_tx_fun(id, 0);
	mipi_csi_dev_dphy_dummy_testclk(id, regbase);
#endif

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	/*Configure the D-PHY PLL*/
	/*Ensure that testclk and testen is set to low*/
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_CLK_RESETN);
#endif
	ret = hobot_mipi_tx_dphy_configure(MIPI_CSI_TX_TYPE, (int32_t)id, (int16_t)mipiclk, (int16_t)lane, 0);
	// mipi_csi_dev_dphy_dump(id, regbase, 0, 0x270);

	return ret;
}

static void mipi_csi_dev_dphy_reset(uint32_t id)
{
	// mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY0_TST_CTRL0, DPHY_TEST_CLEAR);
	hobot_mipi_tx_dphy_reset(MIPI_CSI_TX_TYPE, (int32_t)id);
}

static int32_t mipi_csi_dev_init(uint32_t id, void *regbase, void *phy_regbase, struct mipi_csi_dev_cfg_t *config)
{
	int32_t ret = 0;
	uint32_t phy_stop_wait_time = 0;
	int32_t i;

	if (BIT(MIPI_CSI_DEV_STOP) != csi_priv[id].status && BIT(MIPI_CSI_DEV_DEINIT) != csi_priv[id].status) {
		MIPI_ERR("[P%d]mipi dev can't init, becaus status=0x%x\n", id, csi_priv[id].status);
		return -EBUSY;
	}
	int32_t (*mipi_csi_dev_phy_initialize)(uint32_t id, void *regbase, void *phy_regbase,
			uint16_t mipiclk, uint16_t lane, uint16_t settle);
	mipi_csi_dev_phy_initialize = mipi_csi_dev_dphy_initialize;
	/* Reset up csi2 device */
	MIPI_INFO("[P%d]mipi device init begin\n", id);
	mipi_csi_dev_dphy_reset(id);
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_CSI2_RESETN, 0);
	/* Shut down and reset SNPS D-PHY */
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY_RSTZ, 0);
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_CLKMGR_CFG, 0);
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIE
	/* Select PHY mode dphy */
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY_MODE_F_PHY_MODE, 0);
	/* Configure PPI width */
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY_MODE_F_TXDATAWIDTHHS, TXDATAWIDTH_8BIT);
#endif
	/* Configure PHY_IF */
	phy_stop_wait_time = mipi_csi_dev_get_phy_stop_wait_time(id, config->mipiclk, config->lanes);
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY_IF_CFG, ((uint32_t)config->lanes - (uint32_t)1U) | (phy_stop_wait_time << 8U));

	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_CLKMGR_CFG, CLKMGR_RAISE);

	ret = mipi_csi_dev_phy_initialize(id, regbase, phy_regbase, config->mipiclk, config->lanes, config->settle);
	if (ret != 0) {
		MIPI_ERR("[P%d]mipi dev initialize error!\n", id);
		return ret;
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	if (csi_priv[id].gp_lanebyte_clk != NULL) {
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		clk_set_rate(csi_priv[id].gp_lanebyte_clk, (config->mipiclk  / config->lanes / 8UL) * 1000UL * 1000UL);
	}
#endif
	/* Power on PHY */
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY_RSTZ_F_PHY_ENABLECLK, ENABLE);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	osal_udelay(1U);
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY_RSTZ_F_PHY_SHUTDOWNZ, ENABLE);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	osal_udelay(1U);
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY_RSTZ_F_PHY_RSTZ, ENABLE);
	// mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_PHY_RSTZ_F_PHY_FORCEPLL, ENABLE);

	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_LPCLK_CTRL, NON_CONTI_CLK_MODE);
	// if(!mipi_csi_dev_cntmode)
	// 	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY_SWITCH_TIME, 0x2020);
	if (config->idi_enable) {
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		hb_ide_wrapper_path_cfg(id, TX_IDI, -1, 0);	//ide idi enable
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
		camsys_set_tx_fun(id, config->rx_select << 2U);	//config rx sel
#else
		if (config->rx_select == 4U) {
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
			camsys_set_tx_fun(id, 1U << 2U);	//config rx sel
#else
			camsys_set_tx_fun(id, 8);	//config rx sel
#endif
		} else {
			//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
			camsys_set_tx_fun(id, config->rx_select << 2U);	//config rx sel
		}
#endif


		// config vc mask
		for (i = 0; i < (int32_t)VC_ID_MAX; i++) {
			if ((config->vc_mask & BIT((uint32_t)i)) != 0U) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				hb_ide_wrapper_idi_vc_mask(id, i, 1);
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				hb_ide_wrapper_idi_frame_id_en(id, i, 0);
			} else {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				hb_ide_wrapper_idi_vc_mask(id, i, 0);
				if (config->frmid_enable) {
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
					hb_ide_wrapper_idi_frame_id_en(id, i, 1);
					if (config->frmid_val[i] != 0U) {
						//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
						hb_ide_wrapper_idi_frame_id_set(id, i, 1);
						//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
						hb_ide_wrapper_idi_frame_id_init(id, i, config->frmid_val[i]);
					} else {
						//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
						hb_ide_wrapper_idi_frame_id_set(id, i, 0);
					}
				} else {
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
					hb_ide_wrapper_idi_frame_id_en(id, i, 0);
				}
			}
		}
	} else {
		if (0U == config->vpg) {
			if (0 != mipi_csi_dev_initialize_ipi(id, regbase, config)) {
				mipi_csi_dev_uninit(id, regbase);
				MIPI_ERR("[P%d]mipi dev initialize ipi error!\n", id);
				return -1;
			}
		} else {
			if (0 != mipi_csi_dev_initialize_vpg(id, regbase, config)) {
				mipi_csi_dev_uninit(id, regbase);
				MIPI_ERR("[P%d]mipi dev initialize vpg error!\n", id);
				return -1;
			}
		}
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	csi_priv[id].status = BIT(MIPI_CSI_DEV_INIT);

	return 0;
}

static int32_t mipi_csi_dev_uninit(uint32_t id, void *regbase)
{
	/* Stop mipi device */
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_LPCLK_CTRL, NON_CONTI_CLK_MODE);
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY_RSTZ, 0);
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_CLKMGR_CFG, 0);

	/* Set mipi csi2 device reset */
	mipi_csi_dev_write_field(id, regbase, MIPI_CSI_DEV_R_VPG_CTRL_F_VPG_EN, DISABLE);
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_CSI2_RESETN, 0);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	camsys_set_tx_fun(id, 0x2);
	mipi_csi_dev_dphy_dummy_testclk(id, regbase);
#endif

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	csi_priv[id].status = BIT(MIPI_CSI_DEV_DEINIT);

	return 0;
}
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
#define RECORD_IRQ(id, base, type, reg)         \
	st_sub = mipi_csi_dev_read_reg(id, base, reg);               \
	MIPI_DBG("[P%d]%s: 0x%x\n", id, #type, st_sub);	\
	mipi_csi_dev_save_curr_irq((uint8_t)id, type, st_sub);
/**
 * @brief mipi device interrupt handler
 *
 * @return void
 */
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
 //coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void mipi_csi_dev_irq_func(uint32_t id)
{
	uint32_t st_main = 0;
	uint32_t st_sub = 0;
	void *regbase = NULL;
	struct mipi_csi_dev_priv_s *priv = &csi_priv[id];

	regbase = priv->regs;

	st_main = mipi_csi_dev_read_reg(id, regbase, MIPI_CSI_DEV_R_INT_ST_MAIN);
	if (st_main) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		MIPI_DBG("[P%d]Dev IRQ Status: 0x%x\n", id, st_main);
		mipi_csi_dev_save_curr_irq((uint8_t)id, MIPI_CSI_DEV_INT_MAIN, st_sub);
	}


	if (mipi_csi_dev_get_field_val(st_main, MIPI_CSI_DEV_R_INT_ST_MAIN_F_INT_ST_VPG)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		RECORD_IRQ(id, regbase, MIPI_CSI_DEV_INT_VPG, MIPI_CSI_DEV_R_INT_ST_VPG);
	}

	if (mipi_csi_dev_get_field_val(st_main, MIPI_CSI_DEV_R_INT_ST_MAIN_F_INT_ST_IDI)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		RECORD_IRQ(id, regbase, MIPI_CSI_DEV_INT_IDI, MIPI_CSI_DEV_R_INT_ST_IDI);
	}

	if (mipi_csi_dev_get_field_val(st_main, MIPI_CSI_DEV_R_INT_ST_MAIN_F_INT_ST_IPI)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		RECORD_IRQ(id, regbase, MIPI_CSI_DEV_INT_IPI, MIPI_CSI_DEV_R_INT_ST_IPI);
	}

	if (mipi_csi_dev_get_field_val(st_main, MIPI_CSI_DEV_R_INT_ST_MAIN_F_INT_ST_PHY)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		RECORD_IRQ(id, regbase, MIPI_CSI_DEV_INT_PHY, MIPI_CSI_DEV_R_INT_ST_PHY);
	}

	return;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
void mipi_csi_dev_reset_phy(uint32_t id, void *regbase)
{
	mipi_csi_dev_write_reg(id, regbase, MIPI_CSI_DEV_R_PHY_RSTZ, 0xF);
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
void mipi_csi_dev_dphy_dump(uint32_t id, void *regbase, uint16_t testcode_start, uint16_t testcode_end)
{
	uint32_t val;
	uint32_t cnt;
	uint16_t i, j;
	char     buf[200];
	char     buf2[100];

	MIPI_INFO("[P%d]=== dump mipi csi dev dphy %8.8x ~ %8.8x\n", id, testcode_start, testcode_end);
	for (i = testcode_start; i <= testcode_end; i += 16U) {
		cnt = 0;
		buf[0] = '\0';
		for (j = 0; j < 16U; j++) {
			val = mipi_csi_dev_dphy_testdata_read(id, regbase, i+j);
			snprintf(buf2, sizeof(buf2), "%2.2x ", val);
			strlcat(buf, buf2, sizeof(buf));
			if (val != 0U) {
				cnt += 1U;
			}
		}
		if (cnt != 0U)
			MIPI_INFO("[P%d]mipi_csi_dev_phy0 %8.8x: %s\n", id, i, buf);
	}
}

uint32_t mipi_csi_dev_get_ipi_fifo_status(int32_t port, void *regbase)
{
	uint32_t val;
	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	val = mipi_csi_dev_read_reg(port, regbase, MIPI_CSI_DEV_R_IPI_FIFO_STATUS);

	return val;
}

uint32_t mipi_csi_dev_get_idi_fifo_status(int32_t port, void *regbase)
{
	uint32_t val;
	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	val = mipi_csi_dev_read_reg(port, regbase, MIPI_CSI_DEV_R_IDI_FIFO_STATUS);

	return val;
}

struct mipi_csi_dev_priv_s* mipi_csi_get_priv_data(int32_t port)
{
	if (port < 0 || port >= MIPITX_DEV_MAX_NUM) {
		MIPI_ERR("Invalid port number.\n");
		return NULL;
	}

	return &csi_priv[port];
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(mipi_csi_get_priv_data);

#ifdef HOBOT_MCU_CAMSYS
static void mipi_csi_priv_init(int port)
{
	memset(&csi_priv[port], 0, sizeof(csi_priv[port]));
	csi_priv[port].regs = camsys_get_dev(DEV_ID_MIPI_CSI_TX0 + port)->base_reg;
	csi_priv[port].ops = mipi_csi_dev_ops;
	osal_spin_init(&csi_priv[port].hw_lock);
	osal_pr_info("csi_priv[%d].regs=0x%x\n", port, csi_priv[port].regs);

	osal_spin_init(&csi_io_lock);
}
#endif

struct mipi_csi_dev_priv_s* mipi_csi_dev_register(int32_t port,
						  struct device *dev)
{
	struct mipi_csi_dev_priv_s *priv;

	if (port < 0 || port >= MIPITX_DEV_MAX_NUM) {
		MIPI_ERR("Invalid port number.\n");
		return NULL;
	}

	osal_spin_init(&csi_io_lock);
#ifdef HOBOT_MCU_CAMSYS
	mipi_csi_priv_init(port);
#endif

	priv = &csi_priv[port];
	osal_spin_lock(&priv->hw_lock);
	if (priv->hw_status & MIPI_CSI_DEV_USED) {
		MIPI_ERR("[P%d]This mipi dev is used.\n", port);
		osal_spin_unlock(&priv->hw_lock);
		return NULL;
	}
	priv->hw_status |= MIPI_CSI_DEV_USED;
	priv->cur_dev = dev;
	osal_spin_unlock(&priv->hw_lock);

	return priv;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(mipi_csi_dev_register);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t mipi_csi_dev_fusa_register(int32_t port, struct mipi_csi_tx_fusa_ops *ops)
{
	struct mipi_csi_dev_priv_s *priv;

	if (port < 0 || port >= MIPITX_DEV_MAX_NUM) {
		MIPI_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	priv = &csi_priv[port];
	priv->fusa_ops.fusa_start = ops->fusa_start;
	priv->fusa_ops.fusa_stop = ops->fusa_stop;
	priv->fusa_ops.fusa_clear = ops->fusa_clear;

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(mipi_csi_dev_fusa_register);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t mipi_csi_dev_fusa_unregister(int32_t port)
{
	struct mipi_csi_dev_priv_s *priv;

	if (port < 0 || port >= MIPITX_DEV_MAX_NUM) {
		MIPI_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	priv = &csi_priv[port];
	priv->fusa_ops.fusa_start = NULL;
	priv->fusa_ops.fusa_stop = NULL;
	priv->fusa_ops.fusa_clear = NULL;

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(mipi_csi_dev_fusa_unregister);

int32_t mipi_csi_dev_unregister(struct mipi_csi_dev_priv_s *priv)
{
	if (IS_ERR_OR_NULL(priv)) {
		MIPI_ERR("mipi csi device priv data is NULL.\n");
		return -ENOMEM;
	}

	osal_spin_lock(&priv->hw_lock);
	priv->hw_status &= ~MIPI_CSI_DEV_USED;
	priv->cur_dev = NULL;
	osal_spin_unlock(&priv->hw_lock);
	priv = NULL;

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(mipi_csi_dev_unregister);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t mipi_csi_clock_configure(struct mipi_csi_dev_priv_s *priv, struct clk* _clk, uint64_t freq)
{
	int32_t ret = 0;
	uint64_t orig_freq;
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL(_clk)) {
		MIPI_ERR("[P%d]clk is invalid.\n", priv->port);
		return -ENOMEM;
	}

	if (freq == 0U) {
		clk_disable_unprepare(_clk);
		return ret;
	}

	orig_freq = clk_get_rate(_clk);
	if (orig_freq != freq) {
		clk_set_rate(_clk, freq);
	}

	if (!__clk_is_enabled(_clk)) {
		ret = clk_prepare_enable(_clk);
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]New clk rate = %ld\n", priv->port, clk_get_rate(_clk));

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(mipi_csi_clock_configure);

struct mipi_csi_device_ops mipi_csi_dev_ops = {
	.init = mipi_csi_dev_init,	//(uint32_t id, void *regbase, void *phy_regbase, struct mipi_csi_dev_cfg_t *config)
	.deinit = mipi_csi_dev_uninit,	//(uint32_t id, void *regbase)
	.start = mipi_csi_dev_start,	//(uint32_t id, void *regbase, struct mipi_csi_dev_cfg_t *config)
	.stop = mipi_csi_dev_stop,	//(uint32_t id, void *regbase)
	.conn_start = mipi_csi_dev_connector_start,
};
