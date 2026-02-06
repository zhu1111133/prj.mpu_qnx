/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifdef __linux__
#include <linux/printk.h>
#include <linux/reset.h>
#include <linux/stddef.h>
#include <linux/types.h>
#include <drm/drm_print.h>
#endif

#include "osal.h"
#include "hb_mipi_tx_dphy_debug.h"
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
#include "hb_mipi_csi_device_reg.h"
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
#include "hb_mipi_csi_device_reg_v4_j6b.h"
#include "hobot_camsys_ops.h"
#endif
#include "hb_mipi_tx_dphy_reg.h"
#include "hb_mipi_tx_dphy_ops.h"
#include "hb_mipi_common.h"

#define MIPI_DPHY_SLEWRATE_CAL_TIMEOUT	(50U)
#define MIPICLK_FREQ_MHZ_2_MBPS		(2U)

#ifdef CONFIG_HOBOT_CHIP_J5
#define OSC_FREQ_DEFAULT_1P4		(460U)
#define OSC_FREQ_DEFAULT_1P3		(438U)
#define TXOUT_FREQ_GAIN_DEFAULT		(5U)
#define TXOUT_FREQ_GAIN_PERCENT		(100U)
#define TXOUT_FREQ_FORCE_MIN_MHZ	(40U)
#define TXOUT_FREQ_SLEWRATE_MBPS	(1500U)
#define TXOUT_FREQ_CHGPUMP_MBPS		(2300U)
#define RXPHY_MERGE_LANE_MIN		(2U)
#define RXPHY_VREFCD_LPRX_DEFFAULT	(1U)
#define RXPHY_V400_PROG_DEFFAULT	(4U)
#define RXPHY_DESKEW_DEFFAULT		(0U)

#define TX_PLL_ANALOG_PROG_CTL   (0x1)
#define TX_PLL_GMP_DIG_LOCK      (0x1)
#define TX_PLL_PRO_CHG_PUMP_CTLD (0x0D)
#define TX_PLL_PRO_CHG_PUMP_CTLE (0x0E)
#define TX_PLL_INT_CHG_PUMP_CTL  (0x0)
#define TX_PLL_PHASE_ERR_TH1     (0x3)
#define TX_PLL_LOCK_FILT_TH2     (0x2D)
#define TX_PLL_UNLOCK_FILT_TH3   (0x3)
#define TX_SLEWRATE_FSM_OVR_EN   (0x2)
#define TX_SLEWRATE_DDL_CFG_SEL  (0x0)
#define TX_BANDGA_CNTRL_VAL      (0x7C)
#define TX_PLL_CPBIAS            (0x10)
#define TX_PLL_INT_CTL           (0x4)
#define TX_PLL_PROP_CNTRL        (0x0C)
#define TX_PLL_RST_TIME_L        (0xFF)
#define TX_PLL_GEAR_SHIFT_L      (0x6)
#define TX_PLL_GEAR_SHIFT_H      (0x1)
#define TX_PLL_CLKDIV_CLK_LMT    (450U)
#define TX_PLL_CLKDIV_CLK_EN     (0x10)
#define TX_PLL_FORCE_LOCK        (0x4)
#define TX_TESETCODE_08_DATA     (0x3)
#define TX_HSTXTHSZERO_DATALANES (0x11)
#define TX_PLL_TH_DELAY          (0xaa)
#define TX_PLL_CPBIAS_CNTRL0     (0x10)
#define TX_PLL_CPBIAS_CNTRL1     (0xaa)

#define TX_PLL_N_BASE            (1U)
#define TX_PLL_M_BASE            (2U)
#define TX_PLL_VCO_DIV_MASK      (0x3U)
#define TX_PLL_VCO_DIV_OFFS      (4)
#define TX_SLEW_RATE_CAL         (0x5E)
#define TX_SLEW_RATE_CTL         (0x11)

#define TX_REFSCLK_DEFAULT       (24U)
#define TX_PLL_INPUT_DIV_MIN     (1U)
#define TX_PLL_INPUT_DIV_MAX     (16U)
#define TX_PLL_FB_MULTI_MIN      (64U)
#define TX_PLL_FB_MULTI_MAX      (625U)
#define TX_PLL_INPUT_FEQ_MIN     (2U)
#define TX_PLL_INPUT_FEQ_MAX     (8U)

#define TX_SLEW_RATE_CAL         (0x5E)
#define TX_SLEW_RATE_CTL         (0x11)
#define TX_PLL_DIV_DFL           (0x82U)
#define TX_PLL_DIV_N_OFFS        (3)
static inline uint8_t TX_PLL_DIV(uint8_t n) {
	return (uint8_t)(TX_PLL_DIV_DFL | ((n) << TX_PLL_DIV_N_OFFS));
}
#define TX_PLL_MULTI_H_MASK      (0x3U)
#define TX_PLL_MULTI_H_OFFS      (8)
#define TX_PLL_MULTI_L_MASK      (0xFFU)
#define TX_PLL_MULTI_L_OFFS      (0)
static inline uint8_t TX_PLL_MULTI_H(uint16_t m) {
	return (uint8_t)(((m) >> TX_PLL_MULTI_H_OFFS) & TX_PLL_MULTI_H_MASK);
}
static inline uint8_t TX_PLL_MULTI_L(uint16_t m) {
	return (uint8_t)(((m) >> TX_PLL_MULTI_L_OFFS) & TX_PLL_MULTI_L_MASK);
}

#define TX_PLL_ANALOG_PROG_CTL   (0x1)
#define TX_PLL_GMP_DIG_LOCK      (0x1)
#define TX_PLL_PRO_CHG_PUMP_CTLD (0x0D)
#define TX_PLL_PRO_CHG_PUMP_CTLE (0x0E)
#define TX_PLL_INT_CHG_PUMP_CTL  (0x0)
#define TX_PLL_PHASE_ERR_TH1     (0x3)
#define TX_PLL_LOCK_FILT_TH2     (0x2D)
#define TX_PLL_UNLOCK_FILT_TH3   (0x3)
#define TX_SLEWRATE_FSM_OVR_EN   (0x2)
#define TX_SLEWRATE_DDL_CFG_SEL  (0x0)
#define TX_BANDGA_CNTRL_VAL      (0x7C)
#define RX_HS_SETTLE_DFT         (0x80U)
#define RX_HS_SETTLE_MASK        (0x7FU)
static inline uint8_t TX_HS_ZERO(uint16_t settle) {
	return (uint8_t)(RX_HS_SETTLE_DFT | ((settle) & RX_HS_SETTLE_MASK));
}

#define TX_PLL_VCO_DFL           (0x81U)
#define TX_PLL_VCO_MASK          (0x3FU)
#define TX_PLL_VCO_OFFS          (1)
static inline uint8_t TX_PLL_VCO(uint16_t v) {
	return (uint8_t)(TX_PLL_VCO_DFL | (((v) & TX_PLL_VCO_MASK) << TX_PLL_VCO_OFFS));
}
static inline uint16_t TX_PLL_VCO_DIV(uint32_t vco) {
	return (uint16_t)(((vco) >> TX_PLL_VCO_DIV_OFFS) & TX_PLL_VCO_DIV_MASK);
}
#endif

/* mipi dphy pll range table */
struct pll_range_table_s {
	uint16_t     low;
	uint16_t     high;
	uint32_t     value;
};

struct dphy_transition_table_t {
	uint32_t freq;
	uint32_t clk_lp2hs;
	uint32_t clk_hs2lp;
	uint32_t data_lp2hs;
	uint32_t data_hs2lp;
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct dphy_transition_table_t dphy_transitions[] =
{
	{80,   21,  17,  15,  10},
	{90,   23,  17,  16,  10},
	{100,  22,  17,  16,  10},
	{110,  25,  18,  17,  11},
	{120,  26,  20,  18,  11},
	{130,  27,  19,  19,  11},
	{140,  27,  19,  19,  11},
	{150,  28,  20,  20,  12},
	{160,  30,  21,  22,  13},
	{170,  30,  21,  23,  13},
	{180,  31,  21,  23,  13},
	{190,  32,  22,  24,  13},
	{205,  35,  22,  25,  13},
	{220,  37,  26,  27,  15},
	{235,  38,  28,  27,  16},
	{250,  41,  29,  30,  17},
	{275,  43,  29,  32,  18},
	{300,  45,  32,  35,  19},
	{325,  48,  33,  36,  18},
	{350,  51,  35,  40,  20},
	{400,  59,  37,  44,  21},
	{450,  65,  40,  49,  23},
	{500,  71,  41,  54,  24},
	{550,  77,  44,  57,  26},
	{600,  82,  46,  64,  27},
	{650,  87,  48,  67,  28},
	{700,  94,  52,  71,  29},
	{750,  99,  52,  75,  31},
	{800,  105, 55,  82,  32},
	{850,  110, 58,  85,  32},
	{900,  115, 58,  88,  35},
	{950,  120, 62,  93,  36},
	{1000, 128, 63,  99,  38},
	{1050, 132, 65,  102, 38},
	{1100, 138, 67,  106, 39},
	{1150, 146, 69,  112, 42},
	{1200, 151, 71,  117, 43},
	{1250, 153, 74,  120, 45},
	{1300, 160, 73,  124, 46},
	{1350, 165, 76,  130, 47},
	{1400, 172, 78,  134, 49},
	{1450, 177, 80,  138, 49},
	{1500, 183, 81,  143, 52},
	{1550, 191, 84,  147, 52},
	{1600, 194, 85,  152, 52},
	{1650, 201, 86,  155, 53},
	{1700, 208, 88,  161, 53},
	{1750, 212, 89,  165, 53},
	{1800, 220, 90,  171, 54},
	{1850, 223, 92,  175, 54},
	{1900, 231, 91,  180, 55},
	{1950, 236, 95,  185, 56},
	{2000, 243, 97,  190, 56},
	{2050, 248, 99,  194, 58},
	{2100, 252, 100, 199, 59},
	{2150, 259, 102, 204, 61},
	{2200, 266, 105, 210, 62},
	{2250, 269, 109, 213, 63},
	{2300, 272, 109, 217, 65},
	{2350, 281, 112, 225, 66},
	{2400, 283, 115, 226, 66},
	{2450, 282, 115, 226, 67},
	{2500, 281, 118, 227, 67},
};

#ifdef CONFIG_HOBOT_CHIP_J5
struct pll_sel_table_s {
	uint16_t     osc_freq;
	uint16_t     osc_freq_1p4;
	uint16_t     freq;
	uint32_t     value;
};

static const struct pll_sel_table_s g_pll_sel_table[] = {
	{438, 460, 80, 0x00},
	{438, 460, 90, 0x10},
	{438, 460, 100, 0x20},
	{438, 460, 110, 0x30},
	{438, 460, 120, 0x01},
	{438, 460, 130, 0x11},
	{438, 460, 140, 0x21},
	{438, 460, 150, 0x31},
	{438, 460, 160, 0x02},
	{438, 460, 170, 0x12},
	{438, 460, 180, 0x22},
	{438, 460, 190, 0x32},
	{438, 460, 205, 0x03},
	{438, 460, 220, 0x13},
	{438, 460, 235, 0x23},
	{438, 460, 250, 0x33},
	{438, 460, 270, 0x04},
	{438, 460, 290, 0x14},
	{438, 460, 310, 0x25},
	{438, 460, 330, 0x35},
	{438, 460, 375, 0x05},
	{438, 460, 425, 0x16},
	{438, 460, 475, 0x26},
	{438, 460, 525, 0x37},
	{438, 460, 575, 0x07},
	{438, 460, 630, 0x18},
	{438, 460, 680, 0x28},
	{438, 460, 720, 0x39},
	{438, 460, 780, 0x09},
	{438, 460, 820, 0x19},
	{438, 460, 880, 0x29},
	{438, 460, 920, 0x3A},
	{438, 460, 980, 0x0A},
	{438, 460, 1020, 0x1A},
	{438, 460, 1100, 0x2A},
	{438, 460, 1150, 0x3B},
	{438, 460, 1200, 0x0B},
	{438, 460, 1250, 0x1B},
	{438, 460, 1300, 0x2B},
	{438, 460, 1350, 0x3C},
	{438, 460, 1400, 0x0C},
	{438, 460, 1450, 0x1C},
	{438, 460, 1500, 0x2C},
	{271, 285, 1550, 0x3D},
	{280, 295, 1600, 0x0D},
	{289, 304, 1650, 0x1D},
	{298, 313, 1700, 0x2E},
	{306, 322, 1750, 0x3E},
	{315, 331, 1800, 0x0E},
	{324, 341, 1850, 0x1E},
	{333, 350, 1900, 0x2F},
	{341, 359, 1950, 0x3F},
	{350, 368, 2000, 0x0F},
	{359, 377, 2050, 0x40},
	{368, 387, 2100, 0x41},
	{376, 396, 2150, 0x42},
	{385, 405, 2200, 0x43},
	{394, 414, 2250, 0x44},
	{403, 423, 2300, 0x45},
	{411, 432, 2350, 0x46},
	{420, 442, 2400, 0x47},
	{429, 451, 2450, 0x48},
	{438, 460, 2500, 0x49},
	{438, 460, 2501, 0x49},
};

static const struct pll_range_table_s g_vco_range_table[] = {
	{1150, 1250, 0x01},
	{1100, 1152, 0x01},
	{630,  1149, 0x03},
	{420,  660,  0x09},
	{320,  440,  0x0F},
	{210,  330,  0x19},
	{160,  220,  0x1F},
	{105,  165,  0x29},
	{80,   110,  0x2F},
	{53,   83,   0x39},
	{40,   55,   0x3F},
};
#else

struct dphy_param_t {
	uint16_t reg;		/*test code addr */
	uint8_t val;		/*test code data */
};

struct dphy_fixed_param_t {
	uint32_t bitrate;
	struct 	 dphy_param_t *tbl;
	uint32_t tbl_num;
};

struct pll_sel_table_s {
	uint16_t	 low;
	uint16_t	 def;
	uint16_t	 high;
	uint32_t	 value;
};
#define DELTA_MAX		(0xffffffff)
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct pll_sel_table_s g_pll_sel_table[] = {
	{80,   80,   97,   0x00},
	{80,   90,   107,  0x10},
	{83,   100,  118,  0x20},
	{92,   110,  128,  0x30},
	{102,  120,  139,  0x01},
	{111,  130,  149,  0x11},
	{121,  140,  160,  0x21},
	{130,  150,  170,  0x31},
	{140,  160,  181,  0x02},
	{149,  170,  191,  0x12},
	{159,  180,  202,  0x22},
	{168,  190,  212,  0x32},
	{182,  205,  228,  0x03},
	{197,  220,  244,  0x13},
	{211,  235,  260,  0x23},
	{225,  250,  275,  0x33},
	{249,  275,  301,  0x04},
	{273,  300,  328,  0x14},
	{296,  325,  354,  0x25},
	{320,  350,  380,  0x35},
	{368,  400,  433,  0x05},
	{415,  450,  485,  0x16},
	{463,  500,  538,  0x26},
	{510,  550,  590,  0x37},
	{558,  600,  643,  0x07},
	{605,  650,  695,  0x18},
	{653,  700,  748,  0x28},
	{700,  750,  800,  0x39},
	{748,  800,  853,  0x09},
	{795,  850,  905,  0x19},
	{843,  900,  958,  0x29},
	{890,  950,  1010, 0x3A},
	{938,  1000, 1063, 0x0A},
	{985,  1050, 1115, 0x1A},
	{1033, 1100, 1168, 0x2A},
	{1080, 1150, 1220, 0x3B},
	{1128, 1200, 1273, 0x0B},
	{1175, 1250, 1325, 0x1B},
	{1223, 1300, 1378, 0x2B},
	{1270, 1350, 1430, 0x3C},
	{1318, 1400, 1483, 0x0C},
	{1365, 1450, 1535, 0x1C},
	{1413, 1500, 1588, 0x2C},
	{1460, 1550, 1640, 0x3D},
	{1508, 1600, 1693, 0x0D},
	{1555, 1650, 1745, 0x1D},
	{1603, 1700, 1798, 0x2E},
	{1650, 1750, 1850, 0x3E},
	{1698, 1800, 1903, 0x0E},
	{1745, 1850, 1955, 0x1E},
	{1793, 1900, 2008, 0x2F},
	{1840, 1950, 2060, 0x3F},
	{1888, 2000, 2113, 0x0F},
	{1935, 2050, 2165, 0x40},
	{1983, 2100, 2218, 0x41},
	{2030, 2150, 2270, 0x42},
	{2078, 2200, 2323, 0x43},
	{2125, 2250, 2375, 0x44},
	{2173, 2300, 2428, 0x45},
	{2220, 2350, 2480, 0x46},
	{2268, 2400, 2500, 0x47},
	{2315, 2450, 2500, 0x48},
	{2363, 2500, 2500, 0x49},
};

static struct dphy_param_t tx_dphy_500mbps_param[] = {
	{0x17b, 0xb1}, /*[6:1] vco_cntrl[5:0] 011000*/
	{0x178, 0xE0}, /*[6:3] n 1100, N=n+1=13*/
	{0x179, 0xA0}, /*[7:0] m[7:0]*/
	{0x17a, 0x0F}, /*[3:0] m[11:8], M=m=4000*/
	{0x001, 0x20}, /*[5:5] hsfreq_ovr_en=1*/
	{0x002, 0x26}, /*[6:0] hsfreq=0x26*/
	{0x1ac, 0x10}, /*[4:4] clkdiv_clk_en=1*/
	{0x209, 0x0f}, /*[3:0] term_cal_en 1*/
	{0x26b, 0x04}, /*[2:2] srcal_en=1*/
	{0x272, 0x00}, /*[5:4] sr_sel_val=0, [0:0] sr_range=0*/
};

static struct dphy_param_t tx_dphy_800mbps_param[] = {
	{0x17b, 0x01}, /*[6:1] vco_cntrl[5:0] 000000*/
	{0x178, 0xE0}, /*[6:3] n 1100, N=n+1=13*/
	{0x179, 0x80}, /*[7:0] m[7:0]*/
	{0x17a, 0x0C}, /*[3:0] m[11:8], M=m=3200*/
	{0x001, 0x20}, /*[5:5] hsfreq_ovr_en=1*/
	{0x002, 0x09}, /*[6:0] hsfreq=0x9*/
	{0x1ac, 0x10}, /*[4:4] clkdiv_clk_en=1*/
	{0x209, 0x0f}, /*[3:0] term_cal_en 1*/
	{0x26b, 0x04}, /*[2:2] srcal_en=1*/
	{0x272, 0x00}, /*[5:4] sr_sel_val=0, [0:0] sr_range=0*/
};

static struct dphy_param_t tx_dphy_1000mbps_param[] = {
	{0x17b, 0xa1}, /*[6:1] vco_cntrl[5:0] 010000*/
	{0x178, 0xE0}, /*[6:3] n 1100, N=n+1=13*/
	{0x179, 0xA0}, /*[7:0] m[7:0]*/
	{0x17a, 0x0F}, /*[3:0] m[11:8], M=m=4000*/
	{0x001, 0x20}, /*[5:5] hsfreq_ovr_en=1*/
	{0x002, 0x0A}, /*[6:0] hsfreq=0xA*/
	{0x1ac, 0x10}, /*[4:4] clkdiv_clk_en=1*/
	{0x209, 0x0f}, /*[3:0] term_cal_en 1*/
	{0x26b, 0x04}, /*[2:2] srcal_en=1*/
	{0x272, 0x00}, /*[5:4] sr_sel_val=0, [0:0] sr_range=0*/
};

static struct dphy_param_t tx_dphy_1500mbps_param[] = {
	{0x17b, 0x01}, /*[6:1] vco_cntrl[5:0] 000000*/
	{0x178, 0xE0}, /*[6:3] n 1100, N=n+1=13*/
	{0x179, 0xB8}, /*[7:0] m[7:0]*/
	{0x17a, 0x0B}, /*[3:0] m[11:8], M=m=3000*/
	{0x001, 0x20}, /*[5:5] hsfreq_ovr_en=1*/
	{0x002, 0x2C}, /*[6:0] hsfreq=0x2C*/
	{0x1ac, 0x10}, /*[4:4] clkdiv_clk_en=1*/
	{0x209, 0x0f}, /*[3:0] term_cal_en 1*/
	{0x26b, 0x04}, /*[2:2] srcal_en=1*/
	{0x272, 0x00}, /*[5:4] sr_sel_val=0, [0:0] sr_range=0*/
};

static struct dphy_param_t tx_dphy_2000mbps_param[] = {
	{0x17b, 0x91}, /*[6:1] vco_cntrl[5:0] 001000*/
	{0x178, 0xE0}, /*[6:3] n 1100, N=n+1=13*/
	{0x179, 0xA0}, /*[7:0] m[7:0]*/
	{0x17a, 0x0F}, /*[3:0] m[11:8], M=m=4000*/
	{0x001, 0x20}, /*[5:5] hsfreq_ovr_en=1*/
	{0x002, 0x0F}, /*[6:0] hsfreq=0x0F*/
	{0x1ac, 0x10}, /*[4:4] clkdiv_clk_en=1*/
	{0x209, 0x0f}, /*[3:0] term_cal_en 1*/
	{0x26b, 0x04}, /*[2:2] srcal_en=1*/
	{0x272, 0x00}, /*[5:4] sr_sel_val=0, [0:0] sr_range=0*/
};

static struct dphy_param_t tx_dphy_2500mbps_param[] = {
	{0x17b, 0x01}, /*[6:1] vco_cntrl[5:0] 000000*/
	{0x178, 0xE0}, /*[6:3] n 1100, N=n+1=13*/
	{0x179, 0xC4}, /*[7:0] m[7:0]*/
	{0x17a, 0x09}, /*[3:0] m[11:8], M=m=2500*/
	{0x001, 0x20}, /*[5:5] hsfreq_ovr_en=1*/
	{0x002, 0x49}, /*[6:0] hsfreq=0x49*/
	{0x1ac, 0x10}, /*[4:4] clkdiv_clk_en=1*/
	{0x209, 0x0f}, /*[3:0] term_cal_en 1*/
	{0x26b, 0x04}, /*[2:2] srcal_en=1*/
	{0x272, 0x00}  /*[5:4] sr_sel_val=0, [0:0] sr_range=0*/
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static struct dphy_fixed_param_t tx_dphy_fixed_param[] = {
	{500,	ARRAY_INFO(tx_dphy_500mbps_param)},
	{800,	ARRAY_INFO(tx_dphy_800mbps_param)},
	{1000,	ARRAY_INFO(tx_dphy_1000mbps_param)},
	{1500,	ARRAY_INFO(tx_dphy_1500mbps_param)},
	{2000,	ARRAY_INFO(tx_dphy_2000mbps_param)},
	{2500,	ARRAY_INFO(tx_dphy_2500mbps_param)},
};

/* Refer to Table4-6 Charge-pump Programmability*/
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct pll_range_table_s g_vco_range_table[] = {
	{1706, 2250, 0x00},
	{1414, 1794, 0x00},
	{1170, 1486, 0x03},
	{975,  1230, 0x07},
	{853,  1025, 0x08},
	{707,  897,  0x08},
	{585,  743,  0x0B},
	{488,  615,  0x0F},
	{427,  513,  0x10},
	{353,  484,  0x10},
	{293,  372,  0x13},
	{244,  308,  0x17},
	{213,  256,  0x18},
	{177,  224,  0x18},
	{146,  186,  0x1B},
	{122,  154,  0x1F},
	{107,  125,  0x20},
	{88,   112,  0x20},
	{73,   93,   0x23},
	{61,   77,   0x27},
	{53,   64,   0x28},
	{44,   56,   0x28},
	{40,   46,   0x2B},
};

#endif

#define PLL_SEL_TABLE_SIZE ((int32_t)(sizeof(g_pll_sel_table)/sizeof(g_pll_sel_table[0])))
#define VCO_RANGE_TABLE_SIZE	((int32_t)(sizeof(g_vco_range_table)/sizeof(g_vco_range_table[0])))

static int32_t mipi_tx_dphy_set_freqrange(void *ctrl_data, void __iomem *phy_base, int32_t region, int32_t value);

#ifdef CONFIG_HOBOT_CHIP_J5
static int32_t mipi_tx_pll_div_mn(uint16_t refsclk, uint16_t fvco, uint16_t *m, uint16_t *n)
{
	uint16_t n_tmp = TX_PLL_INPUT_DIV_MAX;
	uint16_t m_tmp;

	if ((m == NULL) || (n == NULL)) {
		return -1;
	}
	while (n_tmp >= TX_PLL_INPUT_DIV_MIN) {
		if ((refsclk / n_tmp) < TX_PLL_INPUT_FEQ_MIN) {
			n_tmp--;
			continue;
		}
		m_tmp = fvco * n_tmp / refsclk;
		if ((m_tmp >= TX_PLL_FB_MULTI_MIN) &&
			(m_tmp < TX_PLL_FB_MULTI_MAX)) {
			m_tmp++;
			break;
		}
		n_tmp--;
	}
	if (n_tmp < TX_PLL_INPUT_DIV_MIN) {
		return -1;
	}

	*m = m_tmp;
	*n = n_tmp;
	return 0;
}

static uint32_t mipi_tx_vco_range(struct hobot_mipi_tx_dphy_state *ctrl, uint16_t outclk, uint16_t *outmax)
{
	struct device *dev = ctrl->ctrl_dev;
	int32_t  index;

	for (index = 0; index < VCO_RANGE_TABLE_SIZE; index++) {
		if ((outclk >= g_vco_range_table[index].low) &&
			(outclk <= g_vco_range_table[index].high)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			MIPI_INFO("outclk: %d, selected: %d-%d, range: %d",
				outclk, g_vco_range_table[index].low,
				g_vco_range_table[index].high,
				g_vco_range_table[index].value);
			*outmax = g_vco_range_table[index].high;
			return g_vco_range_table[index].value;
		}
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	MIPI_INFO("out clock %d not supported", outclk);
	return 0;
}

static uint16_t mipi_tx_pll_div(struct hobot_mipi_tx_dphy_state *ctrl, uint16_t refsclk, uint16_t laneclk, uint8_t *n, uint16_t *m, uint16_t *vco)
{
	struct device *dev =  ctrl->ctrl_dev;
	uint32_t vco_tmp;
	uint16_t n_tmp = TX_PLL_INPUT_DIV_MAX;
	uint16_t m_tmp;
	uint16_t fout;
	uint16_t fvco;
	uint16_t fout_max = 0;
	uint16_t vco_div;
	uint16_t outclk;
	uint16_t laneclk_s = laneclk;
	uint32_t s_txout_freq_autolarge_enbale = 0;
	int32_t ret;

	if ((refsclk == 0U) || (laneclk_s == 0U) || (n == NULL) || (m == NULL)) {
		DRM_DEV_ERROR(dev, "pll input error!!!");
		return 0U;
	}

	// if (phy != NULL) {
	// 	ptx = (struct mipi_dphy_tx_param_s *)(phy->sub.param);
	// }
	// if ((ptx != NULL) && (ptx->txout_param_valid != 0U)) {
	// 	s_txout_freq_autolarge_enbale = ptx->txout_freq_autolarge_enbale;
	// } else {
	// 	s_txout_freq_autolarge_enbale = txout_freq_autolarge_enbale;
	// }

	fout = laneclk_s / MIPICLK_FREQ_MHZ_2_MBPS; /* data rate(Gbps) = PLL Fout(GHz)*2 */
	vco_tmp = mipi_tx_vco_range(ctrl, fout, &fout_max);
	if (vco_tmp == 0U) {
		DRM_DEV_ERROR(dev, "pll output clk error!!! laneclk: %d", laneclk_s);
		return 0U;
	}
	if (s_txout_freq_autolarge_enbale != 0U) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		DRM_DEV_DEBUG_DRIVER( dev, "txout freq autolarge to %dMHz", fout_max);
		fout = fout_max;
		laneclk_s = fout * MIPICLK_FREQ_MHZ_2_MBPS;
	}
	vco_div = TX_PLL_VCO_DIV(vco_tmp);
	fvco = fout << vco_div;
	if ((TX_PLL_INPUT_FEQ_MIN > (refsclk / TX_PLL_INPUT_DIV_MIN)) ||
		(TX_PLL_INPUT_FEQ_MAX < (refsclk / TX_PLL_INPUT_DIV_MAX))) {
		DRM_DEV_ERROR( dev, "pll parameter error!!! refsclk: %d, laneclk: %d", refsclk, laneclk_s);
		return 0U;
	}
	ret = mipi_tx_pll_div_mn(refsclk, fvco, &m_tmp, &n_tmp);
	if (ret != 0) {
		DRM_DEV_ERROR( dev, "pll output clk error!!! fvco: %d, refsclk: %d",
			fvco, refsclk);
		return 0U;
	}
	*vco = (uint16_t)vco_tmp;
	*n = (uint8_t)(n_tmp - TX_PLL_N_BASE);
	*m = m_tmp - TX_PLL_M_BASE;
	fvco = (refsclk * (*m + TX_PLL_M_BASE)) / ((uint16_t)(*n) + TX_PLL_N_BASE);
	fout = fvco >> vco_div;
	outclk = fout * MIPICLK_FREQ_MHZ_2_MBPS;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	MIPI_INFO("pll div refsclk: %d, laneclk: %dMbps, n: %d, m: %d",
			 refsclk, laneclk_s, *n, *m);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	MIPI_INFO("pll vco: %d, outclk: %dMbps(%dMHz)",
			 *vco, outclk, fout);
	return outclk;
}

/* get clk range from table by mipiclk */
static int32_t mipi_dphy_clk_range(struct hobot_mipi_tx_dphy_state *ctrl, uint16_t mipiclk, uint16_t *osc_freq)
{
	struct device *dev = ctrl->ctrl_dev;
	// struct mipi_dphy_param_s *param = &g_pdev.dphy.param;
	int32_t  index;
	uint16_t osc_freq_v;
	int32_t is_1p4 = 0;

	for (index = 0; index < (PLL_SEL_TABLE_SIZE - 1); index++) {
		if ((mipiclk >= g_pll_sel_table[index].freq) &&
			(mipiclk < g_pll_sel_table[index + 1].freq)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			MIPI_INFO("pll div mipiclk: %d, clk: %d-%d, range: 0x%x",
			 mipiclk, g_pll_sel_table[index].freq,
			 g_pll_sel_table[index + 1].freq,
			 g_pll_sel_table[index].value);
			if (osc_freq != NULL) {
				if (MIPI_TX_VERSION_GE(ctrl->ctrl_base, MIPI_IP_VERSION_1P4) != 0) {
					is_1p4 = 1;
				}

				if (is_1p4 != 0) {
					osc_freq_v = g_pll_sel_table[index].osc_freq_1p4;
				} else {
					osc_freq_v = g_pll_sel_table[index].osc_freq;
				}
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				MIPI_INFO("pll osc_freq: %d", osc_freq_v);
				*osc_freq = osc_freq_v;
			}
			ctrl->pll_sel = (const void *)&g_pll_sel_table[index];

			return (int32_t)(g_pll_sel_table[index].value);
		}
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	MIPI_INFO("mipi clock %d not supported", mipiclk);
	return 0;
}

static int32_t mipi_csi_tx_dphy_set_freqrange(int32_t port, void __iomem *phy_base, int32_t region, int32_t value)
{
	int32_t ret = 0;
	uint32_t reg, val = 0U;
	if (phy_base == NULL) {
		return -1;
	}

	if (port < MIPI_TX_DPHY_MAX_NUM) {
		uint32_t reg_dev_ctrl0[MIPI_TX_DPHY_MAX_NUM] = {
			REG_J5SYS_MIPI_DEV0_CTRL0,
			REG_J5SYS_MIPI_DEV1_CTRL0,
		};
		uint32_t reg_dev_ctrl3[MIPI_TX_DPHY_MAX_NUM] = {
			REG_J5SYS_MIPI_DEV0_CTRL3,
			REG_J5SYS_MIPI_DEV1_CTRL3,
		};
		reg = reg_dev_ctrl3[port];
		val = mipi_tx_getreg(phy_base, reg);
		val &= ~TX_DP_VMASK(J5SYS_MIPI_DEV_SEL_CLR_MASK, J5SYS_MIPI_DEV_SEL_CLR_OFFS);
		val |= TX_DP_V2REG(1, J5SYS_MIPI_DEV_SEL_CLR_MASK, J5SYS_MIPI_DEV_SEL_CLR_OFFS);
		val &= ~TX_DP_VMASK(J5SYS_MIPI_DEV_SHADOW_CTL_MASK, J5SYS_MIPI_DEV_SHADOW_CTL_OFFS);
		val |= TX_DP_V2REG(1, J5SYS_MIPI_DEV_SHADOW_CTL_MASK, J5SYS_MIPI_DEV_SHADOW_CTL_OFFS);
		mipi_tx_putreg(phy_base, reg, val);

		reg = reg_dev_ctrl0[port];
		val = mipi_tx_getreg(phy_base, reg);
		switch (region) {
		case MIPI_TX_CFGCLKFREQRANGE:
			val &= ~TX_DP_VMASK(J5SYS_MIPI_DEVN_CFGCLK_FRANGE_MASK, J5SYS_MIPI_DEVN_CFGCLK_FRANGE_OFFS);
			val |= TX_DP_V2REG(value, J5SYS_MIPI_DEVN_CFGCLK_FRANGE_MASK, J5SYS_MIPI_DEVN_CFGCLK_FRANGE_OFFS);
			break;
		case MIPI_TX_HSFREQRANGE:
			val &= ~TX_DP_VMASK(J5SYS_MIPI_DEVN_HS_FRANGE_MASK, J5SYS_MIPI_DEVN_HS_FRANGE_OFFS);
			val |= TX_DP_V2REG(value, J5SYS_MIPI_DEVN_HS_FRANGE_MASK, J5SYS_MIPI_DEVN_HS_FRANGE_OFFS);
			break;
		default:
			ret = -1;
			break;
		}
		mipi_tx_putreg(phy_base, reg, val);
	} else {
		ret = -1;
	}

	osal_pr_info("set mipidev%d freq region %d range %d, regv 0x%x, %d",
			port, region, value, val, ret);
	return ret;
}

static int32_t mipi_csi_tx_dphy_get_freqrange(int32_t port, void __iomem *phy_base, int32_t region)
{
	uint32_t reg, val;
	int32_t ret;

	if (phy_base == NULL) {
		return -1;
	}

	if (port < MIPI_TX_DPHY_MAX_NUM) {
		uint32_t reg_dev_ctrl[MIPI_TX_DPHY_MAX_NUM] = {
			REG_J5SYS_MIPI_DEV0_CTRL0,
			REG_J5SYS_MIPI_DEV1_CTRL0,
		};
		reg = reg_dev_ctrl[port];
		// spin_lock_irqsave(&dphy->lock, flags); /* PRQA S 2996 */ /* spin_lock_irqsave macro */
		val = mipi_tx_getreg(phy_base, reg);
		// spin_unlock_irqrestore(&dphy->lock, flags); /* PRQA S 2996 */ /* spin_unlock_irqrestore macro */
		switch (region) {
			case MIPI_TX_CFGCLKFREQRANGE:
				ret = TX_DP_REG2V(val, J5SYS_MIPI_DEVN_CFGCLK_FRANGE_MASK, J5SYS_MIPI_DEVN_CFGCLK_FRANGE_OFFS);
				break;
			case MIPI_TX_HSFREQRANGE:
				ret = TX_DP_REG2V(val, J5SYS_MIPI_DEVN_HS_FRANGE_MASK, J5SYS_MIPI_DEVN_HS_FRANGE_OFFS);
				break;
			default:
				ret = -1;
				break;
		}
	} else {
		ret = -1;
	}

	return ret;
}

static int32_t mipi_dev_dphy_initialize_automode(struct hobot_mipi_tx_dphy_state *ctrl, void __iomem *phy_base,
			uint16_t setclk, uint16_t lane)
{
	struct device *dev = ctrl->ctrl_dev;
	uint16_t outclk;
	int32_t port = ctrl->ctrl_port;
	void *base = ctrl->ctrl_base;
	set_test_code mipi_dev_dphy_testdata = ctrl->set_cb;

	outclk = (uint16_t)(setclk / lane);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	MIPI_INFO("freq automode outclk: %dMbps(%dMHz)",
			outclk, outclk / MIPICLK_FREQ_MHZ_2_MBPS);

	/*Configure the D-PHY frequency range*/
	(void)mipi_csi_tx_dphy_set_freqrange(ctrl->ctrl_port, phy_base, MIPI_TX_HSFREQRANGE, mipi_dphy_clk_range(ctrl, setclk / lane, NULL));
	if ((setclk / lane) >= TXOUT_FREQ_SLEWRATE_MBPS) {
		mipi_dev_dphy_testdata(port, base, REGS_TX_SLEWRATE_FSM_OVR, TX_SLEWRATE_FSM_OVR_EN);
		mipi_dev_dphy_testdata(port, base, REGS_TX_SLEWRATE_DDL_CFG, TX_SLEWRATE_DDL_CFG_SEL);
		mipi_dev_dphy_testdata(port, base, REGS_TX_PLL_ANALOG_PROG, TX_PLL_ANALOG_PROG_CTL);
	}
	/* fix for 2Gbps */
	mipi_dev_dphy_testdata(port, base, REGS_TX_PLL_CPBIAS_CNTRL, TX_PLL_CPBIAS_CNTRL0);
	mipi_dev_dphy_testdata(port, base, REGS_TX_PLL_GMP_DIG, TX_PLL_GMP_DIG_LOCK);
	mipi_dev_dphy_testdata(port, base, REGS_TX_PLL_INT_CHG_PUMP, TX_PLL_INT_CHG_PUMP_CTL);
	if ((setclk / lane) >= TXOUT_FREQ_CHGPUMP_MBPS) {
		mipi_dev_dphy_testdata(port, base, REGS_TX_PLL_PRO_CHG_PUMP, TX_PLL_PRO_CHG_PUMP_CTLE);
	} else {
		mipi_dev_dphy_testdata(port, base, REGS_TX_PLL_PRO_CHG_PUMP, TX_PLL_PRO_CHG_PUMP_CTLD);
	}
	mipi_dev_dphy_testdata(port, base, REGS_TX_PLL_PHASE_ERR, TX_PLL_PHASE_ERR_TH1);
	mipi_dev_dphy_testdata(port, base, REGS_TX_PLL_LOCK_FILT, TX_PLL_LOCK_FILT_TH2);
	mipi_dev_dphy_testdata(port, base, REGS_TX_PLL_UNLOCK_FILT, TX_PLL_UNLOCK_FILT_TH3);
	mipi_dev_dphy_testdata(port, base, REGS_TX_BANDGA_CNTRL, TX_BANDGA_CNTRL_VAL);

	return 0;
}

__attribute__((unused)) static int32_t mipi_dev_dphy_initialize_calmode(struct hobot_mipi_tx_dphy_state *ctrl, void __iomem *phy_base,
			uint16_t setclk, uint16_t lane, uint16_t settle)
{
	uint16_t outclk;
	uint8_t n = 0U;
	uint16_t m = 0U;
	uint16_t vco = 0U;
	int32_t port = ctrl->ctrl_port;
	void __iomem *ctrl_base = ctrl->ctrl_base;
	set_test_code mipi_dev_dphy_testdata = ctrl->set_cb;
	outclk = mipi_tx_pll_div(ctrl, TX_REFSCLK_DEFAULT, (setclk / lane), &n, &m, &vco);
	if (outclk == 0U) {
		return -1;
	}

	/*Configure the D-PHY frequency range*/
	(void)mipi_csi_tx_dphy_set_freqrange(ctrl->ctrl_port, phy_base,
						MIPI_TX_HSFREQRANGE, mipi_dphy_clk_range(ctrl, setclk / lane, NULL));

	mipi_dev_dphy_testdata(port, ctrl_base, REGS_TX_SLEW_5, TX_SLEW_RATE_CAL);
	mipi_dev_dphy_testdata(port, ctrl_base, REGS_TX_SLEW_7, TX_SLEW_RATE_CTL);
	mipi_dev_dphy_testdata(port, ctrl_base, REGS_TX_PLL_27, TX_PLL_DIV(n));
	mipi_dev_dphy_testdata(port, ctrl_base, REGS_TX_PLL_28, TX_PLL_MULTI_L(m));
	mipi_dev_dphy_testdata(port, ctrl_base, REGS_TX_PLL_29, TX_PLL_MULTI_H(m));
	mipi_dev_dphy_testdata(port, ctrl_base, REGS_TX_PLL_30, TX_PLL_VCO(vco));
	mipi_dev_dphy_testdata(port, ctrl_base, REGS_TX_SYSTIMERS_23, TX_HS_ZERO(settle));
	mipi_dev_dphy_testdata(port, ctrl_base, REGS_TX_PLL_1,  TX_PLL_CPBIAS);
	mipi_dev_dphy_testdata(port, ctrl_base, REGS_TX_PLL_4,  TX_PLL_INT_CTL);
	mipi_dev_dphy_testdata(port, ctrl_base, REGS_TX_PLL_17, TX_PLL_PROP_CNTRL);
	mipi_dev_dphy_testdata(port, ctrl_base, REGS_TX_PLL_19, TX_PLL_RST_TIME_L);
	mipi_dev_dphy_testdata(port, ctrl_base, REGS_TX_PLL_2,  TX_PLL_GEAR_SHIFT_L);
	mipi_dev_dphy_testdata(port, ctrl_base, REGS_TX_PLL_3,  TX_PLL_GEAR_SHIFT_H);
	if (outclk < TX_PLL_CLKDIV_CLK_LMT) {
		mipi_dev_dphy_testdata(port, ctrl_base, REGS_TX_CB_2, TX_PLL_CLKDIV_CLK_EN);
	}

	return 0;
}

static int32_t mipi_csi_tx_dphy_initialize(struct hobot_mipi_tx_dphy_state *ctrl,
					 struct hobot_mipi_tx_dphy_cfg *cfg,  void __iomem *phy_base)
{
	struct device *dev = ctrl->ctrl_dev;
	uint16_t setclk, lane, settle;
	int32_t ret;

	lane = cfg->lanemode;
	settle = cfg->settle;
	setclk = cfg->mipiclk;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	MIPI_INFO("device dphy initialize dphy begin:\n");
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	MIPI_INFO("\tlane:%d\n", lane);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	MIPI_INFO("\tsetclk:%d\n", setclk);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	MIPI_INFO("\tsettle:%d\n", settle);
	/*Configure the D-PHY PLL*/
	mipi_tx_putreg(ctrl->ctrl_base, mipi_csi_dev_regs[MIPI_CSI_DEV_R_PHY0_TST_CTRL0].offset, DPHY_TEST_RESETN);
	/*Ensure that testclk and testen is set to low*/
	ret = mipi_dev_dphy_initialize_automode(ctrl, phy_base, setclk, lane);
	if (ret != 0) {
		return ret;
	}

	/* record host */

	ctrl->mipiclk = setclk;
	ctrl->lanemode= lane;
	ctrl->settle = settle;
	ctrl->init_cnt ++;

	return 0;
}
#else
static void mipi_tx_phy_wrap_write_field(void *reg_base, enum mipi_phy_wrap_field_name field, uint32_t field_value)
{
	uint32_t val = 0;
	const struct mipi_reg_field_info_t	*info = NULL;

	if (reg_base == NULL) {
		MIPI_ERR("reg_base is NULL!!");
		return;
	}
	if (field >= MIPI_PHY_WRAP_REG_FIELD_CNT) {
		MIPI_ERR("Unsupported field enum: %d", field);
		return;
	}

	info = &mipi_tx_phy_wrap_fields[field];
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("Set register[0x%pK] field [0x%x][%d:%d]: 0x%x\n", reg_base,
			info->reg_offset, info->field_offset + info->field_length - 1U, info->field_offset, field_value);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	mipitx_write_field(reg_base, info->reg_offset, info->field_offset, info->field_length, field_value);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS],  ## violation reason SYSSW_V_8.4_01
uint32_t mipi_tx_phy_wrap_read_field(void *reg_base, enum mipi_phy_wrap_field_name field)
{
	uint32_t	val = 0;
	const struct mipi_reg_field_info_t *info = NULL;

	if (reg_base == NULL) {
		MIPI_ERR("reg_base is NULL!!");
		return 0;
	}
	if (field >= MIPI_PHY_WRAP_REG_FIELD_CNT) {
		MIPI_ERR("Unsupported field enum: %d", field);
		return 0;
	}

	info = &mipi_tx_phy_wrap_fields[field];
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	mipitx_read_field(reg_base, info->reg_offset, info->field_offset, info->field_length);

	return val;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS],  ## violation reason SYSSW_V_8.4_01
void mipi_tx_phy_wrap_write_reg(void *reg_base, enum mipi_phy_wrap_reg_name reg, uint32_t value)
{
	if (reg_base == NULL) {
		MIPI_ERR("reg_base is NULL!!");
		return;
	}
	if (reg >= MIPI_PHY_WRAP_REG_CNT) {
		MIPI_ERR("Unsupported reg enum: %d", reg);
		return;
	}

	MIPI_DBG("Set register base[0x%pK] offset[0x%x] val[0x%x]", reg_base,
		mipi_tx_phy_wrap_regs[reg].offset, value);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	mipitx_write_reg(reg_base, mipi_tx_phy_wrap_regs[reg].offset, value);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS],  ## violation reason SYSSW_V_8.4_01
uint32_t mipi_tx_phy_wrap_read_reg(void *reg_base, enum mipi_phy_wrap_reg_name reg)
{
	uint32_t val = 0;

	if (reg_base == NULL) {
		MIPI_ERR("reg_base is NULL!!");
		return 0;
	}
	if (reg >= MIPI_PHY_WRAP_REG_CNT) {
		MIPI_ERR("Unsupported reg enum: %d", reg);
		return 0;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	val = mipitx_read_reg(reg_base, mipi_tx_phy_wrap_regs[reg].offset);

	return val;
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
uint8_t mipi_tx_dphy_testdata_read(void *regbase, uint16_t testcode)
{
	uint32_t      regv = 0;

	mipi_tx_phy_wrap_write_reg(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0,
				DPHY_TEST_CLK_RESETN); /*set testclk to low*/
	mipi_tx_phy_wrap_write_reg(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1,
				DPHY_TEST_EN_RESETN); /*set testen to low*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1_F_REG_MIPI_TX0_TESTEN,
				  EN_WRITEADDR); /*set testen to high*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0_F_REG_MIPI_TX0_TESTCLK,
				  TEST_CLK_HIGH); /*set testclk to high*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1_F_REG_MIPI_TX0_TESTIN,
				  0x00); /*place 0x00 in testdin*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0_F_REG_MIPI_TX0_TESTCLK,
				  TEST_CLK_LOW); /*set testclk to low*/
	mipi_tx_phy_wrap_write_reg(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1,
				DPHY_TEST_EN_RESETN); /*set testen to low*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1_F_REG_MIPI_TX0_TESTIN,
				  BIT_15_8(testcode)); /*place testcode 4-bit MSBs in testdin*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0_F_REG_MIPI_TX0_TESTCLK,
				  TEST_CLK_HIGH); /*set testclk to high*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0_F_REG_MIPI_TX0_TESTCLK,
				  TEST_CLK_LOW); /*set testclk to low*/

	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1_F_REG_MIPI_TX0_TESTEN,
				  EN_WRITEADDR); /*set testen to high*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0_F_REG_MIPI_TX0_TESTCLK,
				  TEST_CLK_HIGH); /*set testclk to high*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1_F_REG_MIPI_TX0_TESTIN,
				  BIT_7_0(testcode)); /*place testcode 8-bit LSBs in testdin*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0_F_REG_MIPI_TX0_TESTCLK,
				  TEST_CLK_LOW); /*set testclk to low*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1_F_REG_MIPI_TX0_TESTEN,
				  EN_WRITEDATA); /*set testen to low*/

	regv = mipi_tx_phy_wrap_read_field(regbase,
					MIPI_PHY_WRAP_R_TX0_TEST_CTRL1_F_REG_MIPI_TX0_TESTOUT); /*read testout*/
	return regv;
}

void mipi_tx_dphy_testdata(void *regbase, uint16_t testcode, uint8_t testdata)
{

	mipi_tx_phy_wrap_write_reg(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0,
				DPHY_TEST_CLK_RESETN); /*set testclk to low*/
	mipi_tx_phy_wrap_write_reg(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1,
				DPHY_TEST_EN_RESETN); /*set testen to low*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1_F_REG_MIPI_TX0_TESTEN,
				  EN_WRITEADDR); /*set testen to high*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0_F_REG_MIPI_TX0_TESTCLK,
				  TEST_CLK_HIGH); /*set testclk to high*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1_F_REG_MIPI_TX0_TESTIN,
				  0x00); /*place 0x00 in testdin*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0_F_REG_MIPI_TX0_TESTCLK,
				  TEST_CLK_LOW); /*set testclk to low*/
	mipi_tx_phy_wrap_write_reg(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1,
				DPHY_TEST_EN_RESETN); /*set testen to low*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1_F_REG_MIPI_TX0_TESTIN,
				  BIT_15_8(testcode)); /*place testcode 4-bit MSBs in testdin*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0_F_REG_MIPI_TX0_TESTCLK,
				  TEST_CLK_HIGH); /*set testclk to high*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0_F_REG_MIPI_TX0_TESTCLK,
				  TEST_CLK_LOW); /*set testclk to low*/

	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1_F_REG_MIPI_TX0_TESTEN,
				  EN_WRITEADDR); /*set testen to high*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0_F_REG_MIPI_TX0_TESTCLK,
				  TEST_CLK_HIGH); /*set testclk to high*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1_F_REG_MIPI_TX0_TESTIN,
				  BIT_7_0(testcode)); /*place testcode 8-bit LSBs in testdin*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0_F_REG_MIPI_TX0_TESTCLK,
				  TEST_CLK_LOW); /*set testclk to low*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1_F_REG_MIPI_TX0_TESTEN,
				  EN_WRITEDATA); /*set testen to low*/

	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1_F_REG_MIPI_TX0_TESTIN,
				  BIT_7_0(testdata)); /*place testdata in testdin*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0_F_REG_MIPI_TX0_TESTCLK,
				  TEST_CLK_HIGH); /*set testclk to high*/
	mipi_tx_phy_wrap_write_field(regbase, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0_F_REG_MIPI_TX0_TESTCLK,
				  TEST_CLK_LOW); /*set testclk to low*/
	MIPI_DBG("dphy write 0x%04x 0x%02x", testcode, testdata);
}
#endif

//#define MIPI_PHY_WRAP_R_TX0_FREQRANGE 0x110
//#define MIPI_PHY_WRAP_R_TX1_FREQRANGE 0x114
static void mipi_tx_dphy_set_freqrange_ops(uint8_t id, void *phy_wrap_virt_base, uint8_t mod, uint16_t rng)
{
	const uint32_t cfgclk_fields[] = {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		MIPI_PHY_WRAP_R_TX0_FREQRANGE_F_REG_MIPI_TX0_CFGCLKFREQRANGE,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		MIPI_PHY_WRAP_R_TX1_FREQRANGE_F_REG_MIPI_TX1_CFGCLKFREQRANGE
#endif
	};

	const uint32_t hsfreq_fields[] = {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		MIPI_PHY_WRAP_R_TX0_FREQRANGE_F_REG_MIPI_TX0_HSFREQRANGE,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		MIPI_PHY_WRAP_R_TX1_FREQRANGE_F_REG_MIPI_TX1_HSFREQRANGE
#endif
	};

#ifdef DEBUG_ONLY
	MIPI_DBG("dphy%d clk module %d set 0x%x", id, mod, range);
	return;
#endif

	switch (mod) {
	case MIPI_TX_CFGCLKFREQRANGE:
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, cfgclk_fields[id], rng);
		break;
	case MIPI_TX_HSFREQRANGE:
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, hsfreq_fields[id], rng);
		break;
	default:
		MIPI_WARN("dphy mipi module %d not supported", mod);
		break;
	}
}

static int32_t mipi_tx_dphy_get_freqrange_ops(int32_t port, void __iomem *phy_base, int32_t region)
{
#ifdef DEBUG_ONLY
	return 0;
#endif

	return 0;
}
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static void mipi_tx_vco_div(uint16_t laneclk, uint16_t *vco_div)
{
	if (laneclk > 2000u && laneclk <= 2500u) {
		*vco_div = 0;
	} else if (laneclk > 1000u && laneclk <= 2000u) {
		*vco_div = 1;
	} else if (laneclk > 500u && laneclk <= 1000u) {
		*vco_div = 2;
	} else if (laneclk > 250u && laneclk <= 500u) {
		*vco_div = 3;
	} else if (laneclk > 125u && laneclk <= 250u) {
		*vco_div = 4;
	} else if (laneclk >= 80u && laneclk <= 125u) {
		*vco_div = 5;
	} else {
		MIPI_ERR("can not to set a valid vco_div with laneclk:%d", laneclk);
	}
}

static uint32_t mipi_tx_vco_range(uint8_t id, uint16_t laneclk, uint16_t *vco_div, uint16_t *outmax)
{
	uint8_t  index = 0;
	uint16_t outclk = laneclk >> 1;

	mipi_tx_vco_div(laneclk, vco_div);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (index = 0; index < ARRAY_SIZE(g_vco_range_table); index++) {
		if (outclk >= g_vco_range_table[index].low && outclk <= g_vco_range_table[index].high
				&& GET_BIT_5_3(g_vco_range_table[index].value) == *vco_div) {
			MIPI_INFO("dphy outclk: %d, selected: %d-%d, range: 0x%x",
						outclk, g_vco_range_table[index].low,
						g_vco_range_table[index].high,
						g_vco_range_table[index].value);
			*outmax = g_vco_range_table[index].high;
			return g_vco_range_table[index].value;
		}
	}
	MIPI_INFO("dphy out clock %d not supported", outclk);
	return 0;
}
#define MIN_OUTPUT_FREQ				(40u)
#define MAX_OUTPUT_FREQ				(1250u)
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t mipi_tx_pll_div(uint8_t id, uint16_t refsclk, uint16_t laneclk, uint8_t *n, uint16_t *m, uint16_t *vco)
{
	int32_t vco_tmp = 0;
	uint16_t n_tmp = TX_PLL_INPUT_DIV_MIN;
	uint16_t m_tmp = TX_PLL_FB_MULTI_MIN;
	uint16_t fout = 0;
	uint16_t fvco = 0;
	uint16_t fout_max = 0;
	uint16_t vco_div = 0;
	uint16_t outclk = 0;
	uint16_t p = 0;
	if ((0u == refsclk) || (0u == laneclk) || NULL == n || NULL == m) {
		MIPI_ERR("dphy pll input error!!!");
		return 0;
	}
	fout = laneclk >> 1; /* data rate(Gbps) = PLL Fout(GHz)*2 */
	if (fout < MIN_OUTPUT_FREQ || fout > MAX_OUTPUT_FREQ) {
		MIPI_ERR("fout(%d) is not in valid output range(%d, %d)!!", fout, MIN_OUTPUT_FREQ, MAX_OUTPUT_FREQ);
		return 0;
	}
	vco_tmp = (int32_t)mipi_tx_vco_range(id, laneclk, &vco_div, &fout_max);
	if (vco_tmp == 0) {
		MIPI_ERR("dphy pll output clk error!!! laneclk: %d", laneclk);
		return 0;
	}

	p = ((uint16_t)1u << (vco_div + (uint16_t)1u)); /*P = 2^(vco[5:3]+1)*/
	fvco = fout * p; /*Fout = Fvco * 1 / P, Fvco = Fout * P*/
	n_tmp = TX_PLL_INPUT_DIV_DEF;
	if (n_tmp < TX_PLL_INPUT_DIV_MIN || n_tmp > TX_PLL_INPUT_DIV_MAX ||
		refsclk / n_tmp < TX_PLL_INPUT_FEQ_MIN || refsclk / n_tmp > TX_PLL_INPUT_FEQ_MAX) {
		MIPI_ERR("dphy pll parameter error!!! refsclk: %d, N:%d, laneclk: %d", refsclk, n_tmp, laneclk);
		return 0;
	}
	/*Fvco = m_tmp / n_tmp * (1/2) * refsclk */
	while ((uint16_t)(refsclk * m_tmp/ 2u / n_tmp) <= fvco) {
		m_tmp++;
	}
	m_tmp -= 1u;
	MIPI_INFO("dphy fvco=%d,m_tmp=%d,n_tmp=%d,laneclk=%d", fvco, m_tmp, n_tmp, laneclk);
	*vco = (uint16_t)vco_tmp;
	*n = (uint8_t)(n_tmp - 1u);
	*m = m_tmp;
	fvco = (uint16_t)((refsclk * (*m)) / 2u / (*n + 1u));
	if (fvco < TX_PLL_FVCO_MIN || fvco > TX_PLL_FVCO_MAX) {
		MIPI_ERR("invalid fvco(%d) for range(%d, %d)", fvco, TX_PLL_FVCO_MIN, TX_PLL_FVCO_MAX);
		return 0;
	}
	/*Fout = Fvco * 1 / P */
	fout = fvco / p;
	outclk = fout << 1;
	MIPI_INFO("dphy pll div refsclk: %d, laneclk: %dMbps, n: %d, m: %d",
				refsclk, laneclk, *n, *m);
	MIPI_INFO("dphy pll vco: %d, outclk: %dMbps(%dMHz)", *vco, outclk, fout);
	return (int32_t)outclk;
}


static uint32_t mipi_tx_dphy_clk_range(uint8_t id, uint32_t mipiclk)
{
	uint8_t	 index = 0;
	int32_t delta = (int32_t)DELTA_MAX;
	int32_t target = 0;
	for (index = 0; index < sizeof(g_pll_sel_table) / sizeof(struct pll_sel_table_s); index++) {
		if (mipiclk >= g_pll_sel_table[index].low && mipiclk <= g_pll_sel_table[index].high) {
			if (g_pll_sel_table[index].def >= mipiclk && (g_pll_sel_table[index].def - mipiclk) < (uint32_t)delta) {
				delta = ((int32_t)g_pll_sel_table[index].def - (int32_t)mipiclk);
				target = (int32_t)g_pll_sel_table[index].value;
			} else if (g_pll_sel_table[index].def < mipiclk && (mipiclk - g_pll_sel_table[index].def) < (uint32_t)delta) {
				delta = ((int32_t)mipiclk - (int32_t)g_pll_sel_table[index].def);
				target = (int32_t)g_pll_sel_table[index].value;
			} else {
				//
			}
			MIPI_INFO("dphy pll div mipiclk: %d, selected clk: %d - %d, range value: %d, default: %d; target:%d",
						mipiclk, g_pll_sel_table[index].low, g_pll_sel_table[index].high,
						g_pll_sel_table[index].value, g_pll_sel_table[index].def, target);
		} else if (delta != (int32_t)DELTA_MAX) {
			break;
		} else {
			//
		}
		if (delta == 0)
			break;
	}
	if ((delta == (int32_t)DELTA_MAX) || ((int32_t)index == PLL_SEL_TABLE_SIZE)) {
		MIPI_WARN("txdphy mipi clock %d not supported", mipiclk);
	} else {
		MIPI_INFO("txdphy finally pll div mipiclk: %d, selected clk: %d - %d, range value: %d, default: %d",
					mipiclk, g_pll_sel_table[index].low, g_pll_sel_table[index].high,
					target, g_pll_sel_table[index].def);
	}
	return (uint32_t)target;
}

static int32_t mipi_tx_dphy_wait_srcal_done(void *ctrl_data)
{
	uint32_t val = 0;
	uint8_t  ncount = 0;
	set_test_code set_cb = NULL;
	get_test_code get_cb = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_mipi_tx_dphy_state *ctrl = (struct hobot_mipi_tx_dphy_state *)ctrl_data;

	if (ctrl == NULL) {
		MIPI_ERR("Mipi tx state is NULL\n");
		return -EINVAL;
	}

	set_cb = ctrl->set_cb;
	get_cb = ctrl->get_cb;

	do {
		val = get_cb(ctrl->ctrl_port, ctrl->ctrl_base, REGS_TX_RD_SLEW_0);
		if (val & BIT(0)) {
			MIPI_INFO("[P%d]slewrate calibration done", ctrl->ctrl_port);
			set_cb(ctrl->ctrl_port, ctrl->ctrl_base, REGS_TX_PLL_17, TX_PLL_PROP_CNTRL);
			return 0;
		} else {
			MIPI_WARN("[P%d]slewrate calibration failed val=%x, retry %d", ctrl->ctrl_port, val, ncount);
		}
		ncount++;
		osal_msleep(MIPI_DPHY_SLEWRATE_CAL_TIMEOUT);
	} while (ncount <= MAX_OF_MIPITX_CHECK);
	MIPI_ERR("Timeout of 2.5s to wait slewrate calibration done");

	return -ETIME;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t mipi_tx_dphy_initialize_ops(struct hobot_mipi_tx_dphy_state *ctrl,
					 struct hobot_mipi_tx_dphy_cfg *cfg,  void __iomem *phy_wrap_virt_base)
{
	uint8_t	   i = 0;
	uint8_t	   n = 0;
	uint16_t   m = 0;
	uint16_t   vco = 0;
	uint16_t   outclk = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	uint32_t	   en = 0;
	uint32_t   sr_range = 0;
	uint32_t   sr_osc_freq_target = 0;
	static struct dphy_param_t *tbl = NULL;
	uint32_t tbl_num = 0;
	uint32_t val = 0;
	uint32_t bitrate = ((uint32_t)cfg->mipiclk / (uint32_t)cfg->lanemode);
	set_test_code set_cb = NULL;
	get_test_code get_cb = NULL;
	uint32_t id = 0;
	struct mipi_dphy_debug_pri_s *dphy_debug = g_dphy_debug;
	uint32_t tx_fixed_lane_rate = dphy_debug->param.tx_fixed_lane_rate;
	uint32_t tx_shadow_control = dphy_debug->param.tx_shadow_control;
	uint32_t dsi_tx_shadow_control = dphy_debug->param.dsi_tx_shadow_control;
	uint32_t clkprepare = dphy_debug->param.clkprepare;
	uint32_t clkzero = dphy_debug->param.clkzero;
	uint32_t dataprepare = dphy_debug->param.dataprepare;
	uint32_t datazero = dphy_debug->param.datazero;

	void __iomem *regbase = ctrl->ctrl_base;

	const uint32_t vco_cntrl_fields[] = {
		(uint32_t)MIPI_PHY_WRAP_R_TX0_SECOND_CNTRL_F_REG_MIPI_TX0_VCO_CNTRL,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		(uint32_t)MIPI_PHY_WRAP_R_TX1_SECOND_CNTRL_F_REG_MIPI_TX1_VCO_CNTRL
#endif
	};
	const uint32_t cpbias_cntrl_fields[] = {
		(uint32_t)MIPI_PHY_WRAP_R_TX0_FIRST_CNTRL_OBS_F_REG_MIPI_TX0_CPBIAS_CNTRL_OBS,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		(uint32_t)MIPI_PHY_WRAP_R_TX1_FIRST_CNTRL_OBS_F_REG_MIPI_TX1_CPBIAS_CNTRL_OBS
#endif
	};
	const uint32_t gmp_cntrl_fields[] = {
		(uint32_t)MIPI_PHY_WRAP_R_TX0_FIRST_CNTRL_OBS_F_REG_MIPI_TX0_GMP_CNTRL_OBS,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		(uint32_t)MIPI_PHY_WRAP_R_TX1_FIRST_CNTRL_OBS_F_REG_MIPI_TX1_GMP_CNTRL_OBS
#endif
	};
	const uint32_t int_cntrl_fields[] = {
		(uint32_t)MIPI_PHY_WRAP_R_TX0_FIRST_CNTRL_OBS_F_REG_MIPI_TX0_INT_CNTRL_OBS,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		(uint32_t)MIPI_PHY_WRAP_R_TX1_FIRST_CNTRL_OBS_F_REG_MIPI_TX1_INT_CNTRL_OBS
#endif
	};
	const uint32_t prop_cntrl_fields[] = {
		(uint32_t)MIPI_PHY_WRAP_R_TX0_SECOND_CNTRL_F_REG_MIPI_TX0_PROP_CNTRL,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		(uint32_t)MIPI_PHY_WRAP_R_TX1_SECOND_CNTRL_F_REG_MIPI_TX1_PROP_CNTRL
#endif
	};
	const uint32_t pll_m_fields[] = {
		(uint32_t)MIPI_PHY_WRAP_R_TX0_PARAM_F_REG_MIPI_TX0_M,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		(uint32_t)MIPI_PHY_WRAP_R_TX1_PARAM_F_REG_MIPI_TX1_M
#endif
	};
	const uint32_t pll_n_fields[] = {
		(uint32_t)MIPI_PHY_WRAP_R_TX0_PARAM_F_REG_MIPI_TX0_N,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		(uint32_t)MIPI_PHY_WRAP_R_TX1_PARAM_F_REG_MIPI_TX1_N
#endif
	};
	const uint32_t shadow_contrl_fields[] = {
		(uint32_t)MIPI_PHY_WRAP_R_TX0_INPUT_MISC_F_REG_MIPI_TX0_PLL_SHADOW_CONTROL,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		(uint32_t)MIPI_PHY_WRAP_R_TX1_INPUT_MISC_F_REG_MIPI_TX1_PLL_SHADOW_CONTROL
#endif
	};
	const uint32_t shadow_clear_fields[] = {
		(uint32_t)MIPI_PHY_WRAP_R_TX0_INPUT_MISC_F_REG_MIPI_TX0_SHADOW_CLEAR,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		(uint32_t)MIPI_PHY_WRAP_R_TX1_INPUT_MISC_F_REG_MIPI_TX1_SHADOW_CLEAR
#endif
	};
	const uint32_t updatepll_fields[] = {
		(uint32_t)MIPI_PHY_WRAP_R_TX0_INPUT_MISC_F_REG_MIPI_TX0_UPDATE_PLL,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		(uint32_t)MIPI_PHY_WRAP_R_TX1_INPUT_MISC_F_REG_MIPI_TX1_UPDATE_PLL
#endif
	};
	const uint32_t clksel_fields[] = {
		(uint32_t)MIPI_PHY_WRAP_R_TX0_INPUT_MISC_F_REG_MIPI_TX0_CLKSEL,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		(uint32_t)MIPI_PHY_WRAP_R_TX1_INPUT_MISC_F_REG_MIPI_TX1_CLKSEL
#endif
	};
	if (NULL == ctrl->set_cb || NULL == ctrl->get_cb) {
		osal_pr_err("cb is NULL!");
		return -EINVAL;
	}
	set_cb = ctrl->set_cb;
	get_cb = ctrl->get_cb;
	id = (uint32_t)ctrl->ctrl_port;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (id >= MAX_MIPI_TX) {
		osal_pr_err("dphy index %d out of range\n", id);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	outclk = (uint16_t)mipi_tx_pll_div(ctrl->ctrl_port, TX_REFSCLK_DEFAULT, (uint16_t)bitrate, &n, &m, &vco);
	if (0u == outclk) {
		MIPI_ERR("dphy pll control error!");
		return -EINVAL;
	}

	if (tx_fixed_lane_rate) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, shadow_contrl_fields[id], 1);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, clksel_fields[id], 1);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, shadow_clear_fields[id], 0);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		for (i = 0; i < ARRAY_SIZE(tx_dphy_fixed_param); i++) {
			if (tx_dphy_fixed_param[i].bitrate == tx_fixed_lane_rate) {
				MIPI_INFO("found tbl for fixed lane rate:%d\n", tx_fixed_lane_rate);
				tbl = tx_dphy_fixed_param[i].tbl;
				tbl_num = tx_dphy_fixed_param[i].tbl_num;
				break;
			}
		}
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (i >= ARRAY_SIZE(tx_dphy_fixed_param)) {
			MIPI_ERR("cannot find tbl for fixed lane rate:%d\n", tx_fixed_lane_rate);
			return -EINVAL;
		}

		mipi_tx_dphy_set_freqrange(ctrl, phy_wrap_virt_base, MIPI_TX_CFGCLKFREQRANGE, CFGCLK_DEFAULT);
		if (id == 0u) {
			mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, MIPI_PHY_WRAP_R_TX0_INPUT_MISC_F_REG_MIPI_TX0_WAKEUPPLL, 1);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		} else {
			mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, MIPI_PHY_WRAP_R_TX1_INPUT_MISC_F_REG_MIPI_TX1_WAKEUPPLL, 1);
#endif
		}
		for (i = 0; i < tbl_num; i++) {
			set_cb(id, regbase, tbl[i].reg, tbl[i].val);
		}
		return 0;
	}

	/* W/A for slewrate calibration on startup sequence*/
	if (outclk <= SRCAL_LANE_RATE_THR) {
		set_cb(id, regbase, REGS_TX_PLL_17, TX_PLL_PWON_CNTRL);
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	 else {
		set_cb(id, regbase, REGS_TX_PLL_17, 0);
	}
#endif
	mipi_tx_dphy_set_freqrange(ctrl, phy_wrap_virt_base, MIPI_TX_CFGCLKFREQRANGE, CFGCLK_DEFAULT);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	mipi_tx_dphy_set_freqrange(ctrl, phy_wrap_virt_base, MIPI_TX_HSFREQRANGE, mipi_tx_dphy_clk_range(id, outclk));

	if (id == 0u) {
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, MIPI_PHY_WRAP_R_TX0_INPUT_MISC_F_REG_MIPI_TX0_WAKEUPPLL, 1);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	} else {
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, MIPI_PHY_WRAP_R_TX1_INPUT_MISC_F_REG_MIPI_TX1_WAKEUPPLL, 1);
#endif
	}
	/* Slew Rate*/
	if (outclk <= SRCAL_LANE_RATE_THR) {
		if (outclk > SRCAL_LANE_RATE_RANGE_1000) {
			sr_range = 0;
			sr_osc_freq_target = 920;
		} else {
			sr_range = 1;
			sr_osc_freq_target = 657;
		}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		set_cb(id, regbase, REGS_TX_SLEW_0, TX_SLEW0_DEFAULT_VAL);
#endif
		set_cb(id, regbase, REGS_TX_SLEW_5, OSC_FREQ_TARGET_7_0(sr_osc_freq_target));
		set_cb(id, regbase, REGS_TX_SLEW_6, OSC_FREQ_TARGET_11_8(sr_osc_freq_target));
		set_cb(id, regbase, REGS_TX_SLEW_7, TX_SR_SEL_ON(1u) | sr_range);
		/* Lanes that are disabled should not run slew-rate calibration. Set below registers*/
		for (i = 0; i < MAX_OF_TX_PHY_LANES - cfg->lanemode; i++) {
			set_cb(id, regbase, REGS_TX_LANEX_SLEWRATE_0((int16_t)i), TX_LANE_SR_BYPASS);
		}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		for (; i < MAX_OF_TX_PHY_LANES; i++) {
			set_cb(id, regbase, REGS_TX_LANEX_SLEWRATE_0((int16_t)i), 0);
		}
#endif
	} else {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		set_cb(id, regbase, REGS_TX_SLEW_5, OSC_FREQ_TARGET_7_0(SR_FREQ_DEFAULT));
		set_cb(id, regbase, REGS_TX_SLEW_6, OSC_FREQ_TARGET_11_8(SR_FREQ_DEFAULT));
#endif
		for (i = 0; i < MAX_OF_TX_PHY_LANES; i++) {
			set_cb(id, regbase, REGS_TX_LANEX_SLEWRATE_0((int16_t)i), TX_LANE_SR_BYPASS);
		}
		set_cb(id, regbase, REGS_TX_SLEW_0, TX_SRCAL_BYPASS);
		set_cb(id, regbase, REGS_TX_SLEW_7, TX_SR_SEL_ON(0u));
	}
	set_cb(id, regbase, REGS_TX_CB_3, TX_PLL_CB_VREF_MPLL_REG_SEL);

	/* PLL operation*/
	if ((0u != tx_shadow_control) || (0u != dsi_tx_shadow_control)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, shadow_contrl_fields[id], 0);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, clksel_fields[id], 1);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, shadow_clear_fields[id], 1);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		osal_udelay(5u);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, shadow_clear_fields[id], 0);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, shadow_contrl_fields[id], 1);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, clksel_fields[id], 1);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, shadow_clear_fields[id], 0);
	}

	/* PLL Divider & Charge-pump Programmability*/
	if ((0u != tx_shadow_control) || (0u != dsi_tx_shadow_control)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, pll_m_fields[id], m);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, pll_n_fields[id], n);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, vco_cntrl_fields[id], vco);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, cpbias_cntrl_fields[id], TX_PLL_CPBIAS_CNTRL);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, gmp_cntrl_fields[id], TX_PLL_GMP_CNTRL);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, int_cntrl_fields[id], TX_PLL_INT_CNTRL);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, prop_cntrl_fields[id], TX_PLL_PROP_CNTRL);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, updatepll_fields[id], 1);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		osal_udelay(5u);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_tx_phy_wrap_write_field(phy_wrap_virt_base, updatepll_fields[id], 0);
	} else {
		set_cb(id, regbase, REGS_TX_PLL_27, TX_PLL_N((uint64_t)n));
		set_cb(id, regbase, REGS_TX_PLL_28, TX_PLL_M_7_0(m));
		set_cb(id, regbase, REGS_TX_PLL_29, TX_PLL_M_11_8(m));
		set_cb(id, regbase, REGS_TX_PLL_30, TX_PLL_VCO_CNTRL((uint64_t)vco));
		set_cb(id, regbase, REGS_TX_PLL_1, TX_PLL_CPBIAS_CNTRL);
		set_cb(id, regbase, REGS_TX_PLL_5, TX_PLL_INT_GMP_CNTRL);
		val = get_cb(id, regbase, REGS_TX_PLL_17);
		set_cb(id, regbase, REGS_TX_PLL_17, val | TX_PLL_PROP_CNTRL);
	}

	/* PLL Lock Configuration*/
	set_cb(id, regbase, REGS_TX_PLL_22, TX_PLL_PHASE_ERR_TH1_7_0);
	set_cb(id, regbase, REGS_TX_PLL_23, TX_PLL_PHASE_ERR_TH1_9_8);
	set_cb(id, regbase, REGS_TX_PLL_24, TX_PLL_LOCK_FILT_TH2);
	set_cb(id, regbase, REGS_TX_PLL_25, TX_PLL_UNLOCK_FILT_TH3);
	set_cb(id, regbase, REGS_TX_PLL_9, TX_PLL_LOCK_SEL_RW);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	en = (outclk < CB_LANE_RATE_THR) ? 1 : 0;
	set_cb(id, regbase, REGS_TX_CB_2, TX_CB_CNTRL(en));

	/* High-Speed Transition Times*/
	if (clkprepare)
		set_cb(id, regbase, REGS_TX_CLKTHSPREP, TX_PREP_TIMING(clkprepare));
	if (clkzero)
		set_cb(id, regbase, REGS_TX_CLKTHSZERO, TX_ZERO_TIMING(clkzero));
	if (dataprepare)
		set_cb(id, regbase, REGS_TX_DATATHSPREP, TX_PREP_TIMING(dataprepare));
	if (datazero)
		set_cb(id, regbase, REGS_TX_DATATHSZERO, TX_ZERO_TIMING(datazero));
	MIPI_INFO("dphy clk-prepare %d clk-zero %d",
				get_cb(id, regbase, REGS_TX_CLKTHSPREP),
				get_cb(id, regbase, REGS_TX_CLKTHSZERO));
	MIPI_INFO("dphy hs-prepare %d hs-zero %d",
				get_cb(id, regbase, REGS_TX_DATATHSPREP),
				get_cb(id, regbase, REGS_TX_DATATHSZERO));

	return 0;
}
#endif

static int32_t mipi_check_ctrl_data_vailed(struct hobot_mipi_tx_dphy_state *state)
{
	if (0U == state->reged) {
		return -ENODEV;
	}

	if (NULL == state->ctrl_dev || NULL == state->ctrl_base) {
		return -EFAULT;
	}

	if (NULL == state->set_cb || NULL == state->get_cb) {
		return -ENOEXEC;
	}

	return 0;
}

static int32_t mipi_csi_tx_dphy_reset(struct hobot_mipi_tx_dphy_state *ctrl)
{
	int32_t ret = 0;

	/* record host */
	if (ctrl != NULL) {
		mipi_tx_putreg(ctrl->ctrl_base, mipi_csi_dev_regs[MIPI_CSI_DEV_R_PHY0_TST_CTRL0].offset, DPHY_TEST_CLEAR);
		ctrl->reset_cnt ++;
	}

	return  ret;
}

static int32_t mipi_dsi_dphy_reset(struct hobot_mipi_tx_dphy_state *ctrl)
{
	return  0;
}


static int32_t mipi_tx_dphy_initialize(void *ctrl_data, struct hobot_mipi_tx_dphy_cfg *cfg, void __iomem *phy_base)
{
	int32_t ret = 0;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	int32_t i;
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_mipi_tx_dphy_state *ctrl = (struct hobot_mipi_tx_dphy_state *)ctrl_data;

	ret = mipi_check_ctrl_data_vailed(ctrl);
	if (ret != 0) {
		return ret;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	camsys_mutex_lock();
	for (i= 0; i < 10; i++) {
		mipi_tx_phy_wrap_write_reg(phy_base, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0, DPHY_TEST_RESETN);
		mipi_tx_phy_wrap_write_reg(phy_base, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0, 0x2);
	}
	mipi_tx_phy_wrap_write_reg(phy_base, MIPI_PHY_WRAP_R_TX0_TEST_CTRL1, DPHY_TEST_RESETN);
	mipi_tx_phy_wrap_write_reg(phy_base, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0, DPHY_TEST_CLEAR);
	mipi_tx_phy_wrap_write_reg(phy_base, MIPI_PHY_WRAP_R_TX0_TEST_CTRL0, DPHY_TEST_RESETN);
#endif

	ret = mipi_tx_dphy_initialize_ops(ctrl, cfg, phy_base);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	camsys_mutex_unlock();
#endif

	return ret;
}

static int32_t mipi_tx_dphy_reset(void *ctrl_data)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_mipi_tx_dphy_state *ctrl = (struct hobot_mipi_tx_dphy_state *)ctrl_data;

	ret = mipi_check_ctrl_data_vailed(ctrl);
	if (ret != 0) {
		return  ret;
	}
	if (ctrl->ctrl_type == MIPI_CSI_TX_TYPE) {
		ret = mipi_csi_tx_dphy_reset(ctrl);
	} else if (ctrl->ctrl_type == MIPI_DSI_TYPE) {
		ret = mipi_dsi_dphy_reset(ctrl);
	} else {
		ret = -1;
	}

	return ret;
}



static int32_t mipi_tx_dphy_set_freqrange(void *ctrl_data, void __iomem *phy_base, int32_t region, int32_t value)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_mipi_tx_dphy_state *ctrl = (struct hobot_mipi_tx_dphy_state *)ctrl_data;

	ret = mipi_check_ctrl_data_vailed(ctrl);
	if (ret != 0) {
		return  ret;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_tx_dphy_set_freqrange_ops(ctrl->ctrl_port, phy_base, region,value);

	return ret;
}



static int32_t mipi_tx_dphy_get_freqrange(void *ctrl_data, void __iomem *phy_base,int32_t region)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_mipi_tx_dphy_state *ctrl = (struct hobot_mipi_tx_dphy_state *)ctrl_data;

	ret = mipi_check_ctrl_data_vailed(ctrl);
	if (ret != 0) {
		return  ret;
	}

	ret = mipi_tx_dphy_get_freqrange_ops(ctrl->ctrl_port, phy_base, region);

	return ret;
}

static int32_t mipi_tx_dphy_set_lanemode(int32_t type, int32_t port, int32_t lanemode)
{
	if ((((type == MIPI_CSI_TX_TYPE) && (port < MIPI_TX_DPHY_MAX_NUM)) ||
		 ((type == MIPI_DSI_TYPE) && (port < MIPI_TX_DPHY_MAX_NUM))) &&
		(lanemode == 0)) {
		return 0;
	}
	return -1;
}

static int32_t mipi_tx_dphy_get_lanemode(int32_t type, int32_t port)
{
	if ((((type == MIPI_CSI_TX_TYPE) && (port < MIPI_TX_DPHY_MAX_NUM)) ||
		((type == MIPI_DSI_TYPE) && (port < MIPI_TX_DPHY_MAX_NUM)))) {
		return 0;
	}
	return -1;
}

struct hobot_mipi_tx_dphy_hw_ops mipi_tx_dphy_hw_ops = {
	.init = mipi_tx_dphy_initialize,
	.reset = mipi_tx_dphy_reset,
	.set_freqrange = mipi_tx_dphy_set_freqrange,
	.get_freqrange = mipi_tx_dphy_get_freqrange,
	.set_lanemode = mipi_tx_dphy_set_lanemode,
	.get_lanemode = mipi_tx_dphy_get_lanemode,
	.wait_srcal = mipi_tx_dphy_wait_srcal_done,
};

int32_t mipi_tx_dphy_get_transition_times(uint8_t id, void *regbase, uint32_t lane_rate,
		struct mipi_tx_dphy_transitions_t *times)
{
	uint32_t i = 0;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t max_item = (uint32_t)ARRAY_SIZE(dphy_transitions);
	for (i = 0; i < max_item; i++) {
		if (lane_rate <= dphy_transitions[i].freq)
			break;
	}
	if (i == max_item) {
		MIPI_ERR("can't find transition times for lane rate: %d!!!", lane_rate);
		return -EINVAL;
	}
	times->phy_clklp2hs_time = dphy_transitions[i].clk_lp2hs;
	times->phy_clkhs2lp_time = dphy_transitions[i].clk_hs2lp;
	times->phy_lp2hs_time = dphy_transitions[i].data_lp2hs;
	times->phy_hs2lp_time = dphy_transitions[i].data_hs2lp;
	return 0;
}
