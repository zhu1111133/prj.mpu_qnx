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
	{MIPI_RX_R_CORE_DIG_DLANE_0_RW_HS_RX_3_F_HS_RX_3_FJUMP_DESKEW_REG, ARRAY_INFO(val_hs_rx_3_fjump_deskew_reg)},
	{MIPI_RX_R_CORE_DIG_DLANE_1_RW_HS_RX_3_F_HS_RX_3_FJUMP_DESKEW_REG, ARRAY_INFO(val_hs_rx_3_fjump_deskew_reg)},
	{MIPI_RX_R_CORE_DIG_DLANE_2_RW_HS_RX_3_F_HS_RX_3_FJUMP_DESKEW_REG, ARRAY_INFO(val_hs_rx_3_fjump_deskew_reg)},
	{MIPI_RX_R_CORE_DIG_DLANE_3_RW_HS_RX_3_F_HS_RX_3_FJUMP_DESKEW_REG, ARRAY_INFO(val_hs_rx_3_fjump_deskew_reg)},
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
#ifndef CONFIG_ARCH_HOBOT_PLAT_FPGA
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
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_9_F_OA_LANE0_HSRX_GMODE, cal_hsrx_cphy_gmode},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_9_F_OA_LANE1_HSRX_GMODE, cal_hsrx_cphy_gmode},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_9_F_OA_LANE2_HSRX_GMODE, cal_hsrx_cphy_gmode},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_7_F_OA_LANE0_HSRX_CPHY_CDR_FBK_CAP_PROG,
		cal_hsrx_cphy_cdr_fbk_cap_prog},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_7_F_OA_LANE1_HSRX_CPHY_CDR_FBK_CAP_PROG,
		cal_hsrx_cphy_cdr_fbk_cap_prog},
	{MIPI_RX_R_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_7_F_OA_LANE2_HSRX_CPHY_CDR_FBK_CAP_PROG,
		cal_hsrx_cphy_cdr_fbk_cap_prog},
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
