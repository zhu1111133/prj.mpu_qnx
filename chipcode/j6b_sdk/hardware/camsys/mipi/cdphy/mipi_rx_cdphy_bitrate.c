/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include "mipi_rx_cdphy.h"

/*designer ask to remove it*/
#define EN_SETTING_OA_LANE_N_HSRX_HS_CLK_DIV	1	/*enable setting of OA_LANE_N_HSRX_HS_CLK_DIV*/
#define EN_SETTING_OA_LANE_N_HSRX_DPHY_DDL		1	/*enable setting of OA_LANE_N_HSRX_DPHY_DDL*/

/* module params of cdphy lp0_itiminrx config set */
/* cdphy_lp0_itiminrx_set: CORE_DIG_CLANE_0[/1/2]_RW_LP_0.LP_0_ITMINRX_REG
 * [31..16]: cdphy index enable mask
 * [15..12]: lane3; [11..8]: lane2; [7..4]: lane1; [3..0]: lane0;
 * eg: cdphy0 set PHY0 LP0 ITIMINRX CBA=3: 0x10333;
 *     cdphy0+1 set PHY0+1 C=4 B=3 A=2: 0x30432;
 * default as CPHY_LP0_ITIMINRX_FILTER_WIDTH_DEFAULT if not set.
 */
uint32_t cdphy_lp0_itiminrx_set;

/*bitrate parameter config table, make relation of birate parameter table and phy register*/
struct brate_cfg_table_t {
	enum mipi_rx_cdphy_field_name	field;		/*register field name*/
	struct brate_table_t			*br_tbl;	/*point to brate_table_t*/
	uint32_t						br_tbl_num;	/*num of brate_table_t*/
};

struct brate_cfg_func_table_t {
	enum mipi_rx_cdphy_field_name	field;		                /*register field name*/
	uint32_t                        (*func)(uint32_t);	/*point to the val cal func*/
};

/*================================DPHY bitrate parameter================================*/
/*Refer to Table 11-1 Static Register Access*/
static inline uint32_t cal_dphy_oa_lane_n_hsrx_gmode(uint32_t bitrate)
{
	return bitrate <= (uint32_t)2500 ? (uint32_t)0 : (uint32_t)10;
}

static inline uint32_t cal_dphy_ddl_cal_addr(uint32_t bitrate)
{
	return bitrate <= (uint32_t)1500 ? (uint32_t)104 : (uint32_t)40;
}
/*
 * Refer to A.1.1 counter_ref - Formula to be Programmed in DDLCAL_COUNTER_REF
 * TIMEBASE(ns) = 5000
 * DIV = 16
 * T_DDL(UI) = 2
 * T_DDL(ns) = T_DDL(UI) * 1000 / bitrate = 2000 / bitrate
 * DDLCAL_COUNTER_REF = (TIMEBASE / (2 * DIV * T_DDL(ns))
 * = (5000 / (2 * 16 * 2000 / bitrate) = 5 * bitrate / 64
 */
static inline uint32_t cal_ddlcal_counter_ref(uint32_t bitrate)
{
	return (bitrate <= (uint32_t)1500 ? (uint32_t)VAL_NA : ROUND_UP((uint32_t)5 * bitrate, (uint32_t)64));
}

/* Refer to Table A-2 DDL and Deskew Algorithm Settings*/
static struct brate_table_t __maybe_unused val_oa_lane_n_hsrx_cdphy_sel_fast[] = {
	{4500,	4500, 1},
	{4000,	4499, 1},
	{3600,	3999, 1},
	{3230,	3599, 1},
	{3000,	3229, 0},
	{2700,	2999, 0},
	{2455,	2699, 0},
	{2250,	2454, 0},
	{2077,	2249, 0},
	{1929,	2076, 0},
	{1800,	1928, 0},
	{1688,	1799, 0},
	{1588,	1687, 0},
	{1501,	1587, 0},
	{0,	1500, VAL_NA}, /*ignore this lower or equal to 1500*/
};

/* Refer to Table A-2 DDL and Deskew Algorithm Settings*/
static struct brate_table_t __maybe_unused val_ddlcal_max_phase[] = {
	{4500,	4500, 63},
	{4000,	4499, 71},
	{3600,	3999, 79},
	{3230,	3599, 87},
	{3000,	3229, 71},
	{2700,	2999, 79},
	{2455,	2699, 87},
	{2250,	2454, 95},
	{2077,	2249, 103},
	{1929,	2076, 111},
	{1800,	1928, 119},
	{1688,	1799, 127},
	{1588,	1687, 135},
	{1501,	1587, 143},
	{0,	1500, VAL_NA}, /*ignore this lower or equal to 1500*/
};

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)
static struct brate_table_t __maybe_unused val_maximum_phase_bound_reg[] = {
	{4500,	4500, 71},
	{4000,	4499, 103},
	{3600,	3999, 103},
	{3230,	3599, 103},
	{3000,	3229, 103},
	{2700,	2999, 103},
	{2455,	2699, 103},
	{2250,	2454, 103},
	{2077,	2249, 135},
	{1929,	2076, 135},
	{1800,	1928, 135},
	{1688,	1799, 135},
	{1588,	1687, 167},
	{1501,	1587, 167},
	{0,	1500, VAL_NA}, /*ignore this lower or equal to 1500*/
};

/* Refer to Table A-2 DDL and Deskew Algorithm Settings*/
static struct brate_table_t __maybe_unused val_ddlcal_dll_fbk[] = {
	{4500,	4500, 7},
	{4000,	4499, 7},
	{3600,	3999, 9},
	{3230,	3599, 9},
	{3000,	3229, 7},
	{2700,	2999, 9},
	{2455,	2699, 9},
	{2250,	2454, 11},
	{2077,	2249, 11},
	{1929,	2076, 13},
	{1800,	1928, 13},
	{1688,	1799, 15},
	{1588,	1687, 15},
	{1501,	1587, 17},
	{0,	1500, VAL_NA}, /*ignore this lower or equal to 1500*/
};

/* Refer to Table A-2 DDL and Deskew Algorithm Settings*/
static struct brate_table_t __maybe_unused val_ddlcal_ddl_coarse_bank[] = {
	{4500,	4500, 0},
	{4000,	4499, 1},
	{3600,	3999, 1},
	{3230,	3599, 1},
	{3000,	3229, 1},
	{2700,	2999, 1},
	{2455,	2699, 1},
	{2250,	2454, 1},
	{2077,	2249, 2},
	{1929,	2076, 2},
	{1800,	1928, 2},
	{1688,	1799, 2},
	{1588,	1687, 3},
	{1501,	1587, 3},
	{0,	1500, VAL_NA}, /*ignore this lower or equal to 1500*/
};
#else
/* Refer to Table A-2 DDL and Deskew Algorithm Settings*/
static struct brate_table_t __maybe_unused val_ddlcal_dll_fbk[] = {
	{4500,	4500, 7},
	{4000,	4499, 8},
	{3600,	3999, 9},
	{3230,	3599, 10},
	{3000,	3229, 8},
	{2700,	2999, 9},
	{2455,	2699, 10},
	{2250,	2454, 11},
	{2077,	2249, 12},
	{1929,	2076, 13},
	{1800,	1928, 14},
	{1688,	1799, 15},
	{1588,	1687, 16},
	{1501,	1587, 17},
	{0,	1500, VAL_NA}, /*ignore this lower or equal to 1500*/
};

/* Refer to Table A-2 DDL and Deskew Algorithm Settings*/
static struct brate_table_t __maybe_unused val_ddlcal_ddl_coarse_bank[] = {
	{4500,	4500, 0},
	{4000,	4499, 1},
	{3600,	3999, 1},
	{3230,	3599, 1},
	{3000,	3229, 0},
	{2700,	2999, 1},
	{2455,	2699, 1},
	{2250,	2454, 1},
	{2077,	2249, 1},
	{1929,	2076, 2},
	{1800,	1928, 2},
	{1688,	1799, 2},
	{1588,	1687, 2},
	{1501,	1587, 3},
	{0,	1500, VAL_NA}, /*ignore this lower or equal to 1500*/
};
#endif

/* Refer to Table A-2 DDL and Deskew Algorithm Settings*/
static struct brate_table_t __maybe_unused val_hs_rx_2_window_size_deskew_reg[] = {
	{4500,	4500, 4},
	{4000,	4499, 5},
	{3600,	3999, 5},
	{3230,	3599, 6},
	{3000,	3229, 5},
	{2700,	2999, 5},
	{2455,	2699, 6},
	{2250,	2454, 6},
	{2077,	2249, 7},
	{1929,	2076, 7},
	{1800,	1928, 8},
	{1688,	1799, 8},
	{1588,	1687, 9},
	{1501,	1587, 9},
	{0,	1500, VAL_NA}, /*ignore this lower or equal to 1500*/
};

/* Refer to Table A-2 DDL and Deskew Algorithm Settings*/
static struct brate_table_t __maybe_unused val_hs_rx_6_min_eye_opening_deskew_reg[] = {
	{4500,	4500, 13},
	{4000,	4499, 15},
	{3600,	3999, 16},
	{3230,	3599, 18},
	{3000,	3229, 15},
	{2700,	2999, 16},
	{2455,	2699, 18},
	{2250,	2454, 19},
	{2077,	2249, 21},
	{1929,	2076, 23},
	{1800,	1928, 24},
	{1688,	1799, 26},
	{1588,	1687, 27},
	{1501,	1587, 29},
	{0,	1500, VAL_NA}, /*ignore this lower or equal to 1500*/
};

/* Refer to Table A-7 OA_LANE2_HSRX_HS_CLK_DIV Values Based on DPHY Bitrates*/
static struct brate_table_t __maybe_unused val_oa_lane_n_hsrx_hs_clk_div[] = {
	{80,    160, 1},
	{161,   320, 2},
	{321,   640, 3},
	{641,  1280, 4},
	{1280, 2560, 5},
	{2561, 4500, 6},
};

/*
 * Refer to A.1.2 i_thssettle - Value to be Programmed in Field HS_RX_0_THSSETTLE_REG - DPHY Ths-settle Timer Counter
 * Target(ns) = 112.5 + 5UI
 * TDCO(ns) = 5
 * i_tminrx = 4
 * TLPRX is uncertainty, guess it's 6; TLPRX is cancelled in 7.08a, reserve it according to Table A-3
 * Target = TLPRX + (i_tminrx + 3) * TDCO + 2 * TDCO + (i_thsettle + 1) * TDCO
 * Target = TLPRX + 7 * 5 + 2 * 5 + (i_thsettle + 1) * 5
 * Target = TLPRX + i_thsettle * 5 + 50
 * i_thsettle = (Target - 50 - TLPRX) / 5
 * = (56.5 + 5000 / bitrate) / 5
 * = (565 + 50000 / bitrate) / 50
*/
static inline uint32_t cal_hs_rx_0_thssettle_reg(uint32_t bitrate)
{
	return ROUND_UP((uint32_t)565 + (uint32_t)50000 / bitrate, (uint32_t)50);
}

/*No use*/
static inline uint32_t convert_i_thssettle_to_time(uint32_t i_thsettle)
{
	return ((uint32_t)6 + i_thsettle * (uint32_t)5 + (uint32_t)50);
}

/* Refer to Table 11-1 Set to 1'b1 for data rates under 1.5 Gbps.*/
static inline uint32_t cal_oa_lane_n_hsrx_dphy_ddl_bypass_en_ovr_val(uint32_t bitrate)
{
	return (bitrate <= (uint32_t)1500 ? (uint32_t)1 : (uint32_t)0);
}

/* Refer to Table 11-1 Set to 1'b1 for data rates under 1.5 Gbps.*/
static inline uint32_t cal_oa_lane_n_hsrx_dphy_ddl_bypass_en_ovr_en(uint32_t bitrate)
{
	return (bitrate <= (uint32_t)1500 ? (uint32_t)1 : (uint32_t)0);
}

/* Refer to Table 11-1 Set to 1'b0 for data rates under 1.5 Gbps.*/
static inline uint32_t cal_oa_lane_n_hsrx_dphy_dll_en_ovr_val(uint32_t bitrate)
{
	return (bitrate <= (uint32_t)1500 ? (uint32_t)0 : (uint32_t)1);
}

/* Refer to Table 11-1 Set to 1'b1 for data rates under 1.5 Gbps.*/
static inline uint32_t cal_oa_lane_n_hsrx_dphy_dll_en_ovr_en(uint32_t bitrate)
{
	return (bitrate <= (uint32_t)1500 ? (uint32_t)1 : (uint32_t)0);
}

/* Refer to Table 11-1 Set to 1'b0 for data rates below or equal to 1.5 Gbps,Set to 1'b1 for data rates above 1.5 Gbps*/
static inline uint32_t cal_cfg_1_deskew_supported_reg(uint32_t bitrate)
{
	return (bitrate <= (uint32_t)1500 ? (uint32_t)0 : (uint32_t)1);
}

/* Refer to Table 11-1 Set to 1'b1 for data rates below or equal to 1.5 Gbps,Set to 1'b0 for data rates above 1.5 Gbps*/
static inline uint32_t cal_cfg_1_sot_detection_reg(uint32_t bitrate)
{
	return (bitrate <= (uint32_t)1500 ? (uint32_t)1 : (uint32_t)0);
}

/* Refer to Table 11-1 Set to 1'b1 for data rates below or equal to 2.5 Gbps,Set to 1'b0 for data rates above 2.5 Gbps*/
static inline uint32_t cal_hs_rx_2_ignore_alterncal_reg(uint32_t bitrate)
{
	return (bitrate <= (uint32_t)2500 ? (uint32_t)1 : (uint32_t)0);
}

/*================================CPHY bitrate parameter================================*/
/*
 * TIMEBASE(ns) = 1000
 * DIV = 32
 * T_DDL(UI) = 0.5
 * T_DDL(ns) = T_DDL(UI) * 1000 / bitrate
 * I_COARSE_TARGET = TIMEBASE / (DIV * T_DDL) - 1 = 1000 / (32 * 500 / bitrate) - 1
 * = bitrate / 16 - 1
 * Below 900 Msps, always use the same value.
 */
static inline uint32_t cal_i_coarse_target(uint32_t bitrate)
{
	return (bitrate <= (uint32_t)900 ? (uint32_t)56 : ROUND_UP(bitrate, (uint32_t)16) - (uint32_t)1);
}
/*
 * Refer to A.1.5 Formula to be Programmed in DESERIALIZER_EN_DELAY_DEASS_THRESH
 * DESERIALIZER_DIV_EN_DELAY_DEASS = 1,  Refer to Table 11-1 Static Register Access
 * T_DCO(ns) = 5
 * T_RXWORDCLKHZ(UI) = 1000 / bitrate
 * T_RXWORDCLKHZ(ns) = 7 * T_RXWORDCLKHZ(UI) = 7000 / bitrate
 * DESERIALIZER_EN_DELAY_DEASS = DESERIALIZER_DIV_EN_DELAY_DEASS + (6 * T_RXWORDCLKHZ(ns)) / T_DCO
 * = 1 + (6 * 7000 / bitrate) / 5
 * = 1 + (8400 / bitrate)
*/
static inline uint32_t cal_deserializer_en_delay_deass(uint32_t bitrate)
{
	return ((uint32_t)1 + ROUND_UP((uint32_t)8400, bitrate));
}
/*
 * Refer to A.1.4 Formula to be Programmed in POST_RECEIVED_RESET_THRESH / POST_DET_DELAY_THRESH
 * T_DCO(ns) = 5
 * T_RXWORDCLKHZ(UI) = 1000 / bitrate
 * T_RXWORDCLKHZ(ns) = 7 * T_RXWORDCLKHZ(UI) = 7000 / bitrate
 * POST_RECEIVED_RESET_THRESH > ((2 * TDCO) / T_WORDCLK) - 1
 * POST_RECEIVED_RESET_THRESH > bitrate / 700 - 1
*/
static inline uint32_t cal_post_received_reset_thresh(uint32_t bitrate)
{
	return MAX(ROUND_UP(bitrate, (uint32_t)700) - (uint32_t)1, (uint32_t)1);
}


/*
 * Refer to A.1.4 Formula to be Programmed in POST_RECEIVED_RESET_THRESH / POST_DET_DELAY_THRESH
 * T_3_post(UI) = 224
 * T_DCO(ns) = 5
 * T(UI) = 1000 / bitrate
 * POST_DET_DELAY_THRESH = ( (T_3_post(UI) - 63) * T(UI) / T_DCO(ns) - 7
 * = (161 * 1000 / bitrate) / 5 - 7
 * = (32200 / bitrate) - 7
 */
static inline uint32_t cal_post_det_delay_thresh(uint32_t bitrate)
{
	return MAX((uint32_t)(32200u / bitrate) - (uint32_t)7, (uint32_t)1);
}

/*
 * User config for CORE_DIG_CLANE_0_RW_LP_0.LP_0_ITMINRX_REG
 */
static inline uint32_t cal_lp0_itiminrx_filter_width_l0(uint32_t id)
{
	if ((cdphy_lp0_itiminrx_set & (0x10000u << id)) == 0u)
		return CPHY_LP0_ITIMINRX_FILTER_WIDTH_DEFAULT;
	else
		return ((cdphy_lp0_itiminrx_set >> 0u) & 0xfu);
}
/*
 * User config for CORE_DIG_CLANE_1_RW_LP_0.LP_0_ITMINRX_REG
 */
static inline uint32_t cal_lp0_itiminrx_filter_width_l1(uint32_t id)
{
	if ((cdphy_lp0_itiminrx_set & (0x10000u << id)) == 0u)
		return CPHY_LP0_ITIMINRX_FILTER_WIDTH_DEFAULT;
	else
		return ((cdphy_lp0_itiminrx_set >> 4u) & 0xfu);
}
/*
 * User config for CORE_DIG_CLANE_2_RW_LP_0.LP_0_ITMINRX_REG
 */
static inline uint32_t cal_lp0_itiminrx_filter_width_l2(uint32_t id)
{
	if ((cdphy_lp0_itiminrx_set & (0x10000u << id)) == 0u)
		return CPHY_LP0_ITIMINRX_FILTER_WIDTH_DEFAULT;
	else
		return ((cdphy_lp0_itiminrx_set >> 8u) & 0xfu);
}

/* Refer to Table 11-2, 11-3, 11-4*/
static inline uint32_t cal_hsrx_dphy_equalizer(uint32_t bitrate)
{
	return (bitrate <= (uint32_t)1500 ? (uint32_t)0 : (uint32_t)4);
}

/* Refer to Table 11-2, 11-3, 11-4*/
static inline uint32_t cal_hsrx_dphy_gmode(uint32_t bitrate)
{
	return (bitrate <= (uint32_t)2500 ? (uint32_t)0 : (uint32_t)2);
}

/* Refer to Table 11-2, 11-3, 11-4*/
static inline uint32_t cal_hsrx_dphy_dll_cp_prog(uint32_t bitrate)
{
	return (bitrate <= (uint32_t)1500 ? (uint32_t)0 : (uint32_t)3);
}

/* Refer to Table 11-1 Set to 1'b1 for rates over 900 Gsps.1'b0 otherwise*/
static inline uint32_t cal_hs_cdr_feedback_enabled(uint32_t bitrate)
{
	return (bitrate > (uint32_t)900 ? (uint32_t)1 : (uint32_t)0);
}

/* Refer to Table 11-5, 11-6*/
static inline uint32_t cal_hsrx_cphy_equalizer(uint32_t bitrate)
{
	return (uint32_t)4;
}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
/* Refer to Table 11-5, 11-6*/
static inline uint32_t cal_hsrx_cphy_gmode(uint32_t bitrate)
{
	return (bitrate <= (uint32_t)1500 ? (uint32_t)0 : (uint32_t)2);
}

/* Refer to Table 11-5, 11-6*/
/* 0.92 Gsps > f: 0 */
/* 1.03 Gsps > f > 0.92 Gsps: 1 */
/* 1.17 Gsps > f > 1.03 Gsps: 2 */
/* 1.35 Gsps > f > 1.17 Gsps: 3 */
/* 1.59 Gsps > f > 1.35 Gsps: 4 */
/* 1.95 Gsps > f > 1.59 Gsps: 5 */
/* 2.5 Gsps > f > 1.95 Gsps: 6 */
/* f > 2.5 Gsps: 7 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static inline uint32_t cal_hsrx_cphy_cdr_fbk_cap_prog(uint32_t bitrate)
{
	uint32_t val = 0;
	if (bitrate < (uint32_t)920) {
		val = 0;
	} else if (bitrate < (uint32_t)1030) {
		val = 1;
	} else if (bitrate < (uint32_t)1170) {
		val = 2;
	} else if (bitrate < (uint32_t)1350) {
		val = 3;
	} else if (bitrate < (uint32_t)1590) {
		val = 4;
	} else if (bitrate < (uint32_t)1950) {
		val = 5;
	} else if (bitrate < (uint32_t)2500) {
		val = 6;
	} else {
		val = 7;
	}
	return val;
}
#else
/* Refer to Table 11-5, 11-6*/
static inline uint32_t cal_hsrx_cphy_gmode(uint32_t bitrate)
{
	return (bitrate <= (uint32_t)2500 ? (uint32_t)0 : (uint32_t)2);
}

/* Refer to Table 11-5, 11-6*/
/* 0.92 Gsps > f: 0 */
/* 1.03 Gsps > f > 0.92 Gsps: 1 */
/* 1.17 Gsps > f > 1.03 Gsps: 2 */
/* 1.35 Gsps > f > 1.17 Gsps: 3 */
/* 1.59 Gsps > f > 1.35 Gsps: 4 */
/* 1.95 Gsps > f > 1.59 Gsps: 5 */
/* 2.5 Gsps > f > 1.95 Gsps: 6 */
/* f > 2.5 Gsps: 7 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static inline uint32_t cal_hsrx_cphy_cdr_fbk_cap_prog(uint32_t bitrate)
{
	uint32_t val = 0;
	if (bitrate <= (uint32_t)920) {
		val = 0;
	} else if (bitrate <= (uint32_t)1030) {
		val = 1;
	} else if (bitrate <= (uint32_t)1170) {
		val = 2;
	} else if (bitrate <= (uint32_t)1350) {
		val = 3;
	} else if (bitrate <= (uint32_t)1590) {
		val = 4;
	} else if (bitrate <= (uint32_t)1950) {
		val = 5;
	} else if (bitrate <= (uint32_t)2500) {
		val = 6;
	} else {
		val = 7;
	}
	return val;
}
#endif

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct brate_cfg_table_t dphy_brate_tbl[] = {
	{MIPI_RX_R_PPI_RW_DDLCAL_CFG_1_F_DDLCAL_MAX_PHASE, ARRAY_INFO(val_ddlcal_max_phase)},
	{MIPI_RX_R_PPI_RW_DDLCAL_CFG_5_F_DDLCAL_DLL_FBK, ARRAY_INFO(val_ddlcal_dll_fbk)},
	{MIPI_RX_R_PPI_RW_DDLCAL_CFG_5_F_DDLCAL_DDL_COARSE_BANK, ARRAY_INFO(val_ddlcal_ddl_coarse_bank)},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_8_F_OA_LANE0_HSRX_CDPHY_SEL_FAST,
		ARRAY_INFO(val_oa_lane_n_hsrx_cdphy_sel_fast)},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_8_F_OA_LANE1_HSRX_CDPHY_SEL_FAST,
		ARRAY_INFO(val_oa_lane_n_hsrx_cdphy_sel_fast)},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_8_F_OA_LANE2_HSRX_CDPHY_SEL_FAST,
		ARRAY_INFO(val_oa_lane_n_hsrx_cdphy_sel_fast)},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_8_F_OA_LANE3_HSRX_CDPHY_SEL_FAST,
		ARRAY_INFO(val_oa_lane_n_hsrx_cdphy_sel_fast)},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_8_F_OA_LANE4_HSRX_CDPHY_SEL_FAST,
		ARRAY_INFO(val_oa_lane_n_hsrx_cdphy_sel_fast)},
	{MIPI_RX_R_CORE_DIG_DLANE_0_RW_HS_RX_2_F_HS_RX_2_WINDOW_SIZE_DESKEW_REG, ARRAY_INFO(val_hs_rx_2_window_size_deskew_reg)},
	{MIPI_RX_R_CORE_DIG_DLANE_1_RW_HS_RX_2_F_HS_RX_2_WINDOW_SIZE_DESKEW_REG, ARRAY_INFO(val_hs_rx_2_window_size_deskew_reg)},
	{MIPI_RX_R_CORE_DIG_DLANE_2_RW_HS_RX_2_F_HS_RX_2_WINDOW_SIZE_DESKEW_REG, ARRAY_INFO(val_hs_rx_2_window_size_deskew_reg)},
	{MIPI_RX_R_CORE_DIG_DLANE_3_RW_HS_RX_2_F_HS_RX_2_WINDOW_SIZE_DESKEW_REG, ARRAY_INFO(val_hs_rx_2_window_size_deskew_reg)},
	{MIPI_RX_R_CORE_DIG_DLANE_0_RW_HS_RX_6_F_HS_RX_6_MIN_EYE_OPENING_DESKEW_REG,
		ARRAY_INFO(val_hs_rx_6_min_eye_opening_deskew_reg)},
	{MIPI_RX_R_CORE_DIG_DLANE_1_RW_HS_RX_6_F_HS_RX_6_MIN_EYE_OPENING_DESKEW_REG,
		ARRAY_INFO(val_hs_rx_6_min_eye_opening_deskew_reg)},
	{MIPI_RX_R_CORE_DIG_DLANE_2_RW_HS_RX_6_F_HS_RX_6_MIN_EYE_OPENING_DESKEW_REG,
		ARRAY_INFO(val_hs_rx_6_min_eye_opening_deskew_reg)},
	{MIPI_RX_R_CORE_DIG_DLANE_3_RW_HS_RX_6_F_HS_RX_6_MIN_EYE_OPENING_DESKEW_REG,
		ARRAY_INFO(val_hs_rx_6_min_eye_opening_deskew_reg)},
#if EN_SETTING_OA_LANE_N_HSRX_HS_CLK_DIV
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_9_F_OA_LANE2_HSRX_HS_CLK_DIV,
		ARRAY_INFO(val_oa_lane_n_hsrx_hs_clk_div)},
#endif
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)
	{MIPI_RX_R_CORE_DIG_DLANE_0_RW_HS_RX_9_F_HS_RX_9_PHASE_BOUND_REG, ARRAY_INFO(val_maximum_phase_bound_reg)},
	{MIPI_RX_R_CORE_DIG_DLANE_1_RW_HS_RX_9_F_HS_RX_9_PHASE_BOUND_REG, ARRAY_INFO(val_maximum_phase_bound_reg)},
	{MIPI_RX_R_CORE_DIG_DLANE_2_RW_HS_RX_9_F_HS_RX_9_PHASE_BOUND_REG, ARRAY_INFO(val_maximum_phase_bound_reg)},
	{MIPI_RX_R_CORE_DIG_DLANE_3_RW_HS_RX_9_F_HS_RX_9_PHASE_BOUND_REG, ARRAY_INFO(val_maximum_phase_bound_reg)},
#else
	{MIPI_RX_R_CORE_DIG_DLANE_0_RW_HS_RX_9_F_HS_RX_9_PHASE_BOUND_REG, ARRAY_INFO(val_ddlcal_max_phase)},
	{MIPI_RX_R_CORE_DIG_DLANE_1_RW_HS_RX_9_F_HS_RX_9_PHASE_BOUND_REG, ARRAY_INFO(val_ddlcal_max_phase)},
	{MIPI_RX_R_CORE_DIG_DLANE_2_RW_HS_RX_9_F_HS_RX_9_PHASE_BOUND_REG, ARRAY_INFO(val_ddlcal_max_phase)},
	{MIPI_RX_R_CORE_DIG_DLANE_3_RW_HS_RX_9_F_HS_RX_9_PHASE_BOUND_REG, ARRAY_INFO(val_ddlcal_max_phase)},

#endif
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct brate_cfg_func_table_t dphy_brate_func_tbl[] = {
	{MIPI_RX_R_PPI_STARTUP_RW_COMMON_DPHY_7_F_DPHY_DDL_CAL_ADDR, cal_dphy_ddl_cal_addr},
	{MIPI_RX_R_PPI_RW_DDLCAL_CFG_3_F_DDLCAL_COUNTER_REF, cal_ddlcal_counter_ref},
	{MIPI_RX_R_CORE_DIG_DLANE_0_RW_HS_RX_0_F_HS_RX_0_THSSETTLE_REG, cal_hs_rx_0_thssettle_reg},
	{MIPI_RX_R_CORE_DIG_DLANE_1_RW_HS_RX_0_F_HS_RX_0_THSSETTLE_REG, cal_hs_rx_0_thssettle_reg},
	{MIPI_RX_R_CORE_DIG_DLANE_2_RW_HS_RX_0_F_HS_RX_0_THSSETTLE_REG, cal_hs_rx_0_thssettle_reg},
	{MIPI_RX_R_CORE_DIG_DLANE_3_RW_HS_RX_0_F_HS_RX_0_THSSETTLE_REG, cal_hs_rx_0_thssettle_reg},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_12_F_OA_LANE0_HSRX_DPHY_DDL_BYPASS_EN_OVR_VAL,
		cal_oa_lane_n_hsrx_dphy_ddl_bypass_en_ovr_val},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_12_F_OA_LANE1_HSRX_DPHY_DDL_BYPASS_EN_OVR_VAL,
		cal_oa_lane_n_hsrx_dphy_ddl_bypass_en_ovr_val},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_12_F_OA_LANE2_HSRX_DPHY_DDL_BYPASS_EN_OVR_VAL,
		cal_oa_lane_n_hsrx_dphy_ddl_bypass_en_ovr_val},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_12_F_OA_LANE3_HSRX_DPHY_DDL_BYPASS_EN_OVR_VAL,
		cal_oa_lane_n_hsrx_dphy_ddl_bypass_en_ovr_val},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_12_F_OA_LANE4_HSRX_DPHY_DDL_BYPASS_EN_OVR_VAL,
		cal_oa_lane_n_hsrx_dphy_ddl_bypass_en_ovr_val},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_13_F_OA_LANE0_HSRX_DPHY_DDL_BYPASS_EN_OVR_EN,
		cal_oa_lane_n_hsrx_dphy_ddl_bypass_en_ovr_en},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_13_F_OA_LANE1_HSRX_DPHY_DDL_BYPASS_EN_OVR_EN,
		cal_oa_lane_n_hsrx_dphy_ddl_bypass_en_ovr_en},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_13_F_OA_LANE2_HSRX_DPHY_DDL_BYPASS_EN_OVR_EN,
		cal_oa_lane_n_hsrx_dphy_ddl_bypass_en_ovr_en},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_13_F_OA_LANE3_HSRX_DPHY_DDL_BYPASS_EN_OVR_EN,
		cal_oa_lane_n_hsrx_dphy_ddl_bypass_en_ovr_en},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_13_F_OA_LANE4_HSRX_DPHY_DDL_BYPASS_EN_OVR_EN,
		cal_oa_lane_n_hsrx_dphy_ddl_bypass_en_ovr_en},
#ifndef CONFIG_ARCH_HOBOT_PLAT_FPGA
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_12_F_OA_LANE0_HSRX_DPHY_DLL_EN_OVR_VAL,
		cal_oa_lane_n_hsrx_dphy_dll_en_ovr_val},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_12_F_OA_LANE1_HSRX_DPHY_DLL_EN_OVR_VAL,
		cal_oa_lane_n_hsrx_dphy_dll_en_ovr_val},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_12_F_OA_LANE2_HSRX_DPHY_DLL_EN_OVR_VAL,
		cal_oa_lane_n_hsrx_dphy_dll_en_ovr_val},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_12_F_OA_LANE3_HSRX_DPHY_DLL_EN_OVR_VAL,
		cal_oa_lane_n_hsrx_dphy_dll_en_ovr_val},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_12_F_OA_LANE4_HSRX_DPHY_DLL_EN_OVR_VAL,
		cal_oa_lane_n_hsrx_dphy_dll_en_ovr_val},
#if EN_SETTING_OA_LANE_N_HSRX_DPHY_DDL
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_13_F_OA_LANE0_HSRX_DPHY_DLL_EN_OVR_EN,
		cal_oa_lane_n_hsrx_dphy_dll_en_ovr_en},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_13_F_OA_LANE1_HSRX_DPHY_DLL_EN_OVR_EN,
		cal_oa_lane_n_hsrx_dphy_dll_en_ovr_en},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_13_F_OA_LANE2_HSRX_DPHY_DLL_EN_OVR_EN,
		cal_oa_lane_n_hsrx_dphy_dll_en_ovr_en},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_13_F_OA_LANE3_HSRX_DPHY_DLL_EN_OVR_EN,
		cal_oa_lane_n_hsrx_dphy_dll_en_ovr_en},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_13_F_OA_LANE4_HSRX_DPHY_DLL_EN_OVR_EN,
		cal_oa_lane_n_hsrx_dphy_dll_en_ovr_en},
#endif
#endif
	{MIPI_RX_R_CORE_DIG_DLANE_0_RW_CFG_1_F_CFG_1_DESKEW_SUPPORTED_REG, cal_cfg_1_deskew_supported_reg},
	{MIPI_RX_R_CORE_DIG_DLANE_1_RW_CFG_1_F_CFG_1_DESKEW_SUPPORTED_REG, cal_cfg_1_deskew_supported_reg},
	{MIPI_RX_R_CORE_DIG_DLANE_2_RW_CFG_1_F_CFG_1_DESKEW_SUPPORTED_REG, cal_cfg_1_deskew_supported_reg},
	{MIPI_RX_R_CORE_DIG_DLANE_3_RW_CFG_1_F_CFG_1_DESKEW_SUPPORTED_REG, cal_cfg_1_deskew_supported_reg},
	{MIPI_RX_R_CORE_DIG_DLANE_0_RW_CFG_1_F_CFG_1_SOT_DETECTION_REG, cal_cfg_1_sot_detection_reg},
	{MIPI_RX_R_CORE_DIG_DLANE_1_RW_CFG_1_F_CFG_1_SOT_DETECTION_REG, cal_cfg_1_sot_detection_reg},
	{MIPI_RX_R_CORE_DIG_DLANE_2_RW_CFG_1_F_CFG_1_SOT_DETECTION_REG, cal_cfg_1_sot_detection_reg},
	{MIPI_RX_R_CORE_DIG_DLANE_3_RW_CFG_1_F_CFG_1_SOT_DETECTION_REG, cal_cfg_1_sot_detection_reg},
#ifndef CONFIG_ARCH_HOBOT_PLAT_FPGA
	{MIPI_RX_R_CORE_DIG_DLANE_0_RW_HS_RX_2_F_HS_RX_2_IGNORE_ALTERNCAL_REG, cal_hs_rx_2_ignore_alterncal_reg},
	{MIPI_RX_R_CORE_DIG_DLANE_1_RW_HS_RX_2_F_HS_RX_2_IGNORE_ALTERNCAL_REG, cal_hs_rx_2_ignore_alterncal_reg},
	{MIPI_RX_R_CORE_DIG_DLANE_2_RW_HS_RX_2_F_HS_RX_2_IGNORE_ALTERNCAL_REG, cal_hs_rx_2_ignore_alterncal_reg},
	{MIPI_RX_R_CORE_DIG_DLANE_3_RW_HS_RX_2_F_HS_RX_2_IGNORE_ALTERNCAL_REG, cal_hs_rx_2_ignore_alterncal_reg},
#endif
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct brate_cfg_func_table_t cphy_brate_func_tbl[] = {
	{MIPI_RX_R_CORE_DIG_CLANE_0_RW_HS_RX_0_F_HS_RX_0_HS_CDR_FEEDBACK_ENABLED_REG, cal_hs_cdr_feedback_enabled},
	{MIPI_RX_R_CORE_DIG_CLANE_1_RW_HS_RX_0_F_HS_RX_0_HS_CDR_FEEDBACK_ENABLED_REG, cal_hs_cdr_feedback_enabled},
	{MIPI_RX_R_CORE_DIG_CLANE_2_RW_HS_RX_0_F_HS_RX_0_HS_CDR_FEEDBACK_ENABLED_REG, cal_hs_cdr_feedback_enabled},
	{MIPI_RX_R_CORE_DIG_CLANE_0_RW_HS_RX_2_F_HS_RX_2_HS_CDR_COARSE_TARGET_REG, cal_i_coarse_target},
	{MIPI_RX_R_CORE_DIG_CLANE_1_RW_HS_RX_2_F_HS_RX_2_HS_CDR_COARSE_TARGET_REG, cal_i_coarse_target},
	{MIPI_RX_R_CORE_DIG_CLANE_2_RW_HS_RX_2_F_HS_RX_2_HS_CDR_COARSE_TARGET_REG, cal_i_coarse_target},
	{MIPI_RX_R_CORE_DIG_RW_TRIO0_2_F_DESERIALIZER_EN_DELAY_DEASS_THRESH, cal_deserializer_en_delay_deass},
	{MIPI_RX_R_CORE_DIG_RW_TRIO1_2_F_DESERIALIZER_EN_DELAY_DEASS_THRESH, cal_deserializer_en_delay_deass},
	{MIPI_RX_R_CORE_DIG_RW_TRIO2_2_F_DESERIALIZER_EN_DELAY_DEASS_THRESH, cal_deserializer_en_delay_deass},
	{MIPI_RX_R_CORE_DIG_RW_TRIO0_0_F_POST_RECEIVED_RESET_THRESH, cal_post_received_reset_thresh},
	{MIPI_RX_R_CORE_DIG_RW_TRIO1_0_F_POST_RECEIVED_RESET_THRESH, cal_post_received_reset_thresh},
	{MIPI_RX_R_CORE_DIG_RW_TRIO2_0_F_POST_RECEIVED_RESET_THRESH, cal_post_received_reset_thresh},
	{MIPI_RX_R_CORE_DIG_RW_TRIO0_1_F_POST_DET_DELAY_THRESH, cal_post_det_delay_thresh},
	{MIPI_RX_R_CORE_DIG_RW_TRIO1_1_F_POST_DET_DELAY_THRESH, cal_post_det_delay_thresh},
	{MIPI_RX_R_CORE_DIG_RW_TRIO2_1_F_POST_DET_DELAY_THRESH, cal_post_det_delay_thresh},
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct brate_cfg_func_table_t cphy_lp0_itiminrx_func_tbl[] = {
	{MIPI_RX_R_CORE_DIG_CLANE_0_RW_LP_0_F_LP_0_ITMINRX_REG, cal_lp0_itiminrx_filter_width_l0},
	{MIPI_RX_R_CORE_DIG_CLANE_1_RW_LP_0_F_LP_0_ITMINRX_REG, cal_lp0_itiminrx_filter_width_l1},
	{MIPI_RX_R_CORE_DIG_CLANE_2_RW_LP_0_F_LP_0_ITMINRX_REG, cal_lp0_itiminrx_filter_width_l2},
};

#ifndef CONFIG_ARCH_HOBOT_PLAT_FPGA
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct brate_cfg_func_table_t dphy_hs_receiver_registers[] = {
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_9_F_OA_LANE0_HSRX_EQUALIZER, cal_hsrx_dphy_equalizer},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_9_F_OA_LANE1_HSRX_EQUALIZER, cal_hsrx_dphy_equalizer},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_9_F_OA_LANE2_HSRX_EQUALIZER, cal_hsrx_dphy_equalizer},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_9_F_OA_LANE3_HSRX_EQUALIZER, cal_hsrx_dphy_equalizer},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_9_F_OA_LANE4_HSRX_EQUALIZER, cal_hsrx_dphy_equalizer},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_9_F_OA_LANE0_HSRX_GMODE, cal_hsrx_dphy_gmode},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_9_F_OA_LANE1_HSRX_GMODE, cal_hsrx_dphy_gmode},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_9_F_OA_LANE2_HSRX_GMODE, cal_hsrx_dphy_gmode},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_9_F_OA_LANE3_HSRX_GMODE, cal_hsrx_dphy_gmode},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_9_F_OA_LANE4_HSRX_GMODE, cal_hsrx_dphy_gmode},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_15_F_OA_LANE0_HSRX_DPHY_DLL_CP_PROG, cal_hsrx_dphy_dll_cp_prog},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_15_F_OA_LANE1_HSRX_DPHY_DLL_CP_PROG, cal_hsrx_dphy_dll_cp_prog},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_15_F_OA_LANE2_HSRX_DPHY_DLL_CP_PROG, cal_hsrx_dphy_dll_cp_prog},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_15_F_OA_LANE3_HSRX_DPHY_DLL_CP_PROG, cal_hsrx_dphy_dll_cp_prog},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_15_F_OA_LANE4_HSRX_DPHY_DLL_CP_PROG, cal_hsrx_dphy_dll_cp_prog},
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct brate_cfg_func_table_t cphy_hs_receiver_registers[] = {
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_9_F_OA_LANE0_HSRX_EQUALIZER, cal_hsrx_cphy_equalizer},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_9_F_OA_LANE1_HSRX_EQUALIZER, cal_hsrx_cphy_equalizer},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_9_F_OA_LANE2_HSRX_EQUALIZER, cal_hsrx_cphy_equalizer},
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_9_F_OA_LANE3_HSRX_EQUALIZER, cal_hsrx_cphy_equalizer},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_9_F_OA_LANE4_HSRX_EQUALIZER, cal_hsrx_cphy_equalizer},
#endif
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_9_F_OA_LANE0_HSRX_GMODE, cal_hsrx_cphy_gmode},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_9_F_OA_LANE1_HSRX_GMODE, cal_hsrx_cphy_gmode},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_9_F_OA_LANE2_HSRX_GMODE, cal_hsrx_cphy_gmode},
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_9_F_OA_LANE3_HSRX_GMODE, cal_hsrx_cphy_gmode},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_9_F_OA_LANE4_HSRX_GMODE, cal_hsrx_cphy_gmode},
#endif
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_7_F_OA_LANE0_HSRX_CPHY_CDR_FBK_CAP_PROG,
		cal_hsrx_cphy_cdr_fbk_cap_prog},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_7_F_OA_LANE1_HSRX_CPHY_CDR_FBK_CAP_PROG,
		cal_hsrx_cphy_cdr_fbk_cap_prog},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_7_F_OA_LANE2_HSRX_CPHY_CDR_FBK_CAP_PROG,
		cal_hsrx_cphy_cdr_fbk_cap_prog},
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_7_F_OA_LANE3_HSRX_CPHY_CDR_FBK_CAP_PROG,
	 cal_hsrx_cphy_cdr_fbk_cap_prog},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_7_F_OA_LANE4_HSRX_CPHY_CDR_FBK_CAP_PROG,
	 cal_hsrx_cphy_cdr_fbk_cap_prog},
#endif
};
#endif

/**
 * @brief mipi_cdphy_find_val_of_bitrate find field value according to bitrate
 * @param tbl bitrate parameter
 * @param regbase The virtual address of base register address
 * @param tbl_zie size of tbl
 * @param bitrate target bitrate per lane/trio
 * @return [-1] fail, [other positive value] field value
 */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t mipi_cdphy_find_val_of_bitrate(uint8_t id, struct brate_table_t *tbl,
		uint32_t tbl_size, uint32_t bitrate)
{
	uint32_t i = 0;
	//mipi_rx_cdphy_inf(id, "%s, find bitrate %d\n", __func__, bitrate);
	for (i = 0; i < tbl_size; i++) {
		//mipi_rx_cdphy_inf(id, "%s %d: low %d, up %d, val %d\n", __func__, i, tbl[i].lower, tbl[i].upper, tbl[i].val);
		if ((bitrate >= tbl[i].lower) && (bitrate <= tbl[i].upper)) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			return tbl[i].val;
		}
	}
	mipi_rx_cdphy_err(id, "ERROR: %s can not found value of bitrate %x\n", __func__, bitrate);
	return -1;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mipi_rx_cdphy_update_field_table(uint8_t id, void *phy_regbase, struct cdphy_param_t *tbl, uint32_t tbl_size,
		enum mipi_rx_cdphy_field_name field, const uint32_t field_val)
{
	uint32_t i;
	if (phy_regbase == NULL || tbl == NULL)
		return -EINVAL;

	for (i = 0; i < tbl_size; i++) {
		if (tbl[i].reg == (uint32_t)field) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_rx_cdphy_dbg(id, "update %s from %d to %d", mipi_rx_cdphy_fields[field].name, tbl[i].val, field_val);
			tbl[i].val = field_val;
			return 0;
		}
	}

	//new entry
	mipi_rx_cdphy_dbg(id, "new entry");
	mipi_rx_cdphy_write_field(id, phy_regbase, field, field_val);

	return 0;
}

/**
 * @brief mipi_rx_cdphy_update_reg_table
 * @param id mipi rx id
 * @param phy_regbase The virtual address of phy base register address
 * @param tbl The register table of default cdphy parameter.
 * @param tbl_zie size of tbl
 * @param field The enum of field name
 * @param field_val The value of field
 */
#ifdef CONFIG_ARCH_HOBOT_PLAT_FPGA
static int32_t mipi_rx_cdphy_update_reg_table(uint8_t id, void *phy_regbase, struct cdphy_param_t *tbl, uint32_t tbl_size,
		enum mipi_rx_cdphy_field_name field, const uint32_t field_val)
{
	uint32_t i;
	if (phy_regbase == NULL || tbl == NULL)
		return -EINVAL;

	for (i = 0; i < tbl_size; i++) {
		if (mipi_rx_cdphy_regs[tbl[i].reg].offset == mipi_rx_cdphy_fields[field].reg) {
			mipi_rx_cdphy_set_field_val(tbl[i].val, field, field_val);
			return 0;
		}
	}

	//new entry
	mipi_rx_cdphy_write_field(id, phy_regbase, field, field_val);

	return 0;
}
#endif

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mipi_rx_cdphy_update_bitrate_setting(uint8_t id, uint32_t is_cphy, void *phy_regbase, struct cdphy_param_t *tbl,
	uint32_t tbl_size, uint32_t bitrate)
{
	uint32_t i;
	struct brate_cfg_table_t *cfg = NULL;
	uint32_t field_val = 0;
	int32_t retval = 0;

	if (is_cphy) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		for (i = 0; i < ARRAY_SIZE(cphy_brate_func_tbl); i++) {
			field_val = cphy_brate_func_tbl[i].func(bitrate);
#ifdef CONFIG_ARCH_HOBOT_PLAT_FPGA
			mipi_rx_cdphy_update_reg_table(id, phy_regbase, tbl, tbl_size, cphy_brate_func_tbl[i].field, field_val);
#else
			mipi_rx_cdphy_update_field_table(id, phy_regbase, tbl, tbl_size, cphy_brate_func_tbl[i].field, field_val);
#endif
		}
		if ((cdphy_lp0_itiminrx_set & (0x10000u << id)) != 0u) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			for (i = 0; i < ARRAY_SIZE(cphy_lp0_itiminrx_func_tbl); i++) {
				field_val = cphy_lp0_itiminrx_func_tbl[i].func(id);
#ifdef CONFIG_ARCH_HOBOT_PLAT_FPGA
				mipi_rx_cdphy_update_reg_table(id, phy_regbase, tbl, tbl_size, cphy_lp0_itiminrx_func_tbl[i].field, field_val);
#else
				mipi_rx_cdphy_update_field_table(id, phy_regbase, tbl, tbl_size, cphy_lp0_itiminrx_func_tbl[i].field, field_val);
#endif
			}
		}
	} else {
		cfg = dphy_brate_tbl;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		for (i = 0; i < ARRAY_SIZE(dphy_brate_func_tbl); i++) {
			field_val = dphy_brate_func_tbl[i].func(bitrate);
#ifdef CONFIG_ARCH_HOBOT_PLAT_FPGA
			mipi_rx_cdphy_update_reg_table(id, phy_regbase, tbl, tbl_size, dphy_brate_func_tbl[i].field, field_val);
#else
			mipi_rx_cdphy_update_field_table(id, phy_regbase, tbl, tbl_size, dphy_brate_func_tbl[i].field, field_val);
#endif
		}
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		for (i = 0; i < ARRAY_SIZE(dphy_brate_tbl); i++) {
			retval = mipi_cdphy_find_val_of_bitrate(id, cfg[i].br_tbl, cfg[i].br_tbl_num, bitrate);
			if (retval < 0) {
				mipi_rx_cdphy_err(id, "find val of bitrate %d failed", retval);
				return -1;
			} else {
				field_val = (uint32_t)retval;
			}
#ifdef CONFIG_ARCH_HOBOT_PLAT_FPGA
			mipi_rx_cdphy_update_reg_table(id, phy_regbase, tbl, tbl_size, cfg[i].field, field_val);
#else
			mipi_rx_cdphy_update_field_table(id, phy_regbase, tbl, tbl_size, cfg[i].field, field_val);
#endif
		}
	}

	return 0;
}

#ifndef CONFIG_ARCH_HOBOT_PLAT_FPGA
int32_t mipi_rx_cdphy_set_hs_receivers(uint8_t id, uint32_t is_cphy, void *phy_regbase, uint32_t bitrate)
{
	uint32_t i;
	uint32_t field_val = 0;

	if (is_cphy) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		for (i = 0; i < ARRAY_SIZE(cphy_hs_receiver_registers); i++) {
			field_val = cphy_hs_receiver_registers[i].func(bitrate);
			mipi_rx_cdphy_write_field(id, phy_regbase, cphy_hs_receiver_registers[i].field, field_val);
		}
	} else {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		for (i = 0; i < ARRAY_SIZE(dphy_hs_receiver_registers); i++) {
			field_val = dphy_hs_receiver_registers[i].func(bitrate);
			mipi_rx_cdphy_write_field(id, phy_regbase, dphy_hs_receiver_registers[i].field, field_val);
		}
	}

	return 0;
}
#endif
