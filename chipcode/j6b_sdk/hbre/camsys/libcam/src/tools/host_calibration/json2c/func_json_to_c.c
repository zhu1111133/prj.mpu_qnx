//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <getopt.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>
#include <signal.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <stdarg.h>
#include <errno.h>
#include <stdint.h>
#include <stddef.h>
#include <ctype.h>
#include "cJSON.h"

char *dynamic_file;
char *static_file;
char *libname;
char *output_file;
uint8_t version[4];
uint32_t input_file_num = 0;
static char d_file[200];
static char s_file[200];
static char file[200];

struct calibration_check_s {
	uint32_t id;
	char *name;
	uint32_t width;
	uint32_t rows;
	uint32_t cols;
};

// calibration param check
// uint8_t 1, uint16_t 2, uint32_t 4;
static const struct calibration_check_s calibration_check_lut[] = {
	{0x00, "CALIBRATION_LIGHT_SRC", 2, 0, 0, },
	{0x01, "CALIBRATION_RG_POS", 2, 1, 15, },
	{0x02, "CALIBRATION_BG_POS", 2, 1, 15, },
	{0x03, "CALIBRATION_MESH_RGBG_WEIGHT", 2, 15, 15, },
	{0x04, "CALIBRATION_MESH_LS_WEIGHT", 2, 15, 15, },
	{0x05, "CALIBRATION_MESH_COLOR_TEMPERATURE", 2, 15, 15, },
	{0x06, "CALIBRATION_WB_STRENGTH", 2, 1, 3, },
	{0x07, "CALIBRATION_SKY_LUX_TH", 4, 1, 1, },
	{0x08, "CALIBRATION_CT_RG_POS_CALC", 2, 1, 0, },
	{0x09, "CALIBRATION_CT_BG_POS_CALC", 2, 1, 0, },
	{0x0a, "CALIBRATION_COLOR_TEMP", 2, 1, 0, },
	{0x0b, "CALIBRATION_CT65POS", 2, 1, 1, },
	{0x0c, "CALIBRATION_CT40POS", 2, 1, 1, },
	{0x0d, "CALIBRATION_CT30POS", 2, 1, 1, },
	{0x0e, "CALIBRATION_EVTOLUX_EV_LUT", 4, 1, 6, },
	{0x0f, "CALIBRATION_EVTOLUX_LUX_LUT", 4, 1, 6, },
	{0x10, "CALIBRATION_BLACK_LEVEL_R", 2, 0, 0, },
	{0x11, "CALIBRATION_BLACK_LEVEL_GR", 2, 0, 0, },
	{0x12, "CALIBRATION_BLACK_LEVEL_GB", 2, 0, 0, },
	{0x13, "CALIBRATION_BLACK_LEVEL_B", 2, 0, 0, },
	{0x14, "CALIBRATION_STATIC_WB", 2, 1, 4, },
	{0x15, "CALIBRATION_MT_ABSOLUTE_LS_A_CCM", 2, 0, 0, },
	{0x16, "CALIBRATION_MT_ABSOLUTE_LS_D40_CCM", 2, 0, 0, },
	{0x17, "CALIBRATION_MT_ABSOLUTE_LS_D50_CCM", 2, 0, 0, },
	{0x18, "CALIBRATION_SHADING_LS_A_R", 1, 0, 0, },
	{0x19, "CALIBRATION_SHADING_LS_A_G", 1, 0, 0, },
	{0x1a, "CALIBRATION_SHADING_LS_A_B", 1, 0, 0, },
	{0x1b, "CALIBRATION_SHADING_LS_TL84_R", 1, 0, 0, },
	{0x1c, "CALIBRATION_SHADING_LS_TL84_G", 1, 0, 0, },
	{0x1d, "CALIBRATION_SHADING_LS_TL84_B", 1, 0, 0, },
	{0x1e, "CALIBRATION_SHADING_LS_D65_R", 1, 0, 0, },
	{0x1f, "CALIBRATION_SHADING_LS_D65_G", 1, 0, 0, },
	{0x20, "CALIBRATION_SHADING_LS_D65_B", 1, 0, 0, },
	{0x21, "CALIBRATION_AWB_WARMING_LS_A", 2, 0, 0, },
	{0x22, "CALIBRATION_AWB_WARMING_LS_D50", 2, 0, 0, },
	{0x23, "CALIBRATION_AWB_WARMING_LS_D75", 2, 0, 0, },
	{0x24, "CALIBRATION_NOISE_PROFILE", 1, 0, 0, },
	{0x25, "CALIBRATION_DEMOSAIC", 1, 0, 0, },
	{0x26, "CALIBRATION_GAMMA", 4, 0, 0, },
	{0x27, "CALIBRATION_IRIDIX_ASYMMETRY", 4, 0, 0, },
	{0x28, "CALIBRATION_AWB_SCENE_PRESETS", 2, 0, 0, },
	{0x29, "CALIBRATION_WDR_NP_LUT", 1, 0, 0, },
	{0x2a, "CALIBRATION_CA_FILTER_MEM", 4, 0, 0, },
	{0x2b, "CALIBRATION_CA_CORRECTION", 2, 0, 0, },
	{0x2c, "CALIBRATION_CA_CORRECTION_MEM", 2, 0, 0, },
	{0x2d, "CALIBRATION_SHADING_RADIAL_R", 4, 1, 33, },
	{0x2e, "CALIBRATION_SHADING_RADIAL_G", 4, 1, 33, },
	{0x2f, "CALIBRATION_SHADING_RADIAL_B", 4, 1, 33, },
	{0x30, "CALIBRATION_SHADING_RADIAL_CENTRE_AND_MULT", 4, 0, 0, },
	{0x31, "CALIBRATION_GAMMA_FE", 4, 0, 0, },
	{0x32, "CALIBRATION_AWB_WARMING_CCT", 2, 0, 0, },
	{0x33, "CALIBRATION_AWB_MIXED_LIGHT_PARAMETERS", 4, 0, 0, },
	{0x34, "CALIBRATION_RGB_SCALER_V_FILTER", 4, 0, 0, },
	{0x35, "CALIBRATION_RGB_SCALER_H_FILTER", 4, 0, 0, },
	{0x36, "CALIBRATION_RAW_SCALER", 4, 0, 0, },
	{0x37, "CALIBRATION_STITCHING_LM_MED_NOISE_INTENSITY", 2, 0, 0, },
	{0x38, "CALIBRATION_EXPOSURE_RATIO_ADJUSTMENT", 2, 0, 0, },
	{0x39, "CALIBRATION_SINTER_STRENGTH_MC_CONTRAST", 2, 0, 0, },
	{0x3a, "CALIBRATION_SINTER_STRENGTH_MC_CONTRAST_WRS", 2, 0, 0, },
	{0x3b, "CALIBRATION_SINTER_PARAMS", 4, 0, 0, },
	{0x3c, "CALIBRATION_SINTER_RADIAL_LUT", 1, 0, 0, },
	{0x3d, "CALIBRATION_SINTER_RADIAL_PARAMS", 2, 1, 4, },
	{0x3e, "CALIBRATION_AWB_BG_MAX_GAIN", 2, 1, 2, },
	{0x3f, "CALIBRATION_IRIDIX8_STRENGTH_DK_ENH_CONTROL", 4, 1, 15, },
	{0x40, "CALIBRATION_IRIDIX8_EXTENDED_CONTROL", 4, 1, 15, },
	{0x41, "CALIBRATION_CMOS_CONTROL", 4, 1, 20, },
	{0x42, "CALIBRATION_DP_SLOPE", 2, 0, 0, },
	{0x43, "CALIBRATION_DP_THRESHOLD", 2, 0, 0, },
	{0x44, "CALIBRATION_STITCHING_LM_MOV_MULT", 2, 0, 0, },
	{0x45, "CALIBRATION_STITCHING_LM_NP", 2, 0, 0, },
	{0x46, "CALIBRATION_STITCHING_MS_MOV_MULT", 2, 0, 0, },
	{0x47, "CALIBRATION_STITCHING_MS_NP", 2, 0, 0, },
	{0x48, "CALIBRATION_STITCHING_SVS_MOV_MULT", 2, 0, 0, },
	{0x49, "CALIBRATION_STITCHING_SVS_NP", 2, 0, 0, },
	{0x4a, "CALIBRATION_EVTOLUX_PROBABILITY_ENABLE", 1, 0, 0, },
	{0x4b, "CALIBRATION_AWB_AVG_COEF", 1, 0, 0, },
	{0x4c, "CALIBRATION_IRIDIX_AVG_COEF", 1, 0, 0, },
	{0x4d, "CALIBRATION_IRIDIX_STRENGTH_MAXIMUM", 1, 0, 0, },
	{0x4e, "CALIBRATION_IRIDIX_MIN_MAX_STR", 2, 0, 0, },
	{0x4f, "CALIBRATION_IRIDIX_EV_LIM_FULL_STR", 4, 0, 0, },
	{0x50, "CALIBRATION_IRIDIX_EV_LIM_NO_STR", 4, 0, 0, },
	{0x51, "CALIBRATION_AE_CORRECTION", 1, 0, 0, },
	{0x52, "CALIBRATION_AE_EXPOSURE_CORRECTION", 4, 0, 0, },
	{0x53, "CALIBRATION_SINTER_STRENGTH", 2, 0, 0, },
	{0x54, "CALIBRATION_SINTER_STRENGTH_WRS", 2, 0, 0, },
	{0x55, "CALIBRATION_SINTER_STRENGTH1", 2, 0, 0, },
	{0x56, "CALIBRATION_SINTER_STRENGTH1_WRS", 2, 0, 0, },
	{0x57, "CALIBRATION_SINTER_STRENGTH4", 2, 0, 0, },
	{0x58, "CALIBRATION_SINTER_STRENGTH4_WRS", 2, 0, 0, },
	{0x59, "CALIBRATION_SINTER_THRESH1", 2, 0, 0, },
	{0x5a, "CALIBRATION_SINTER_THRESH1_WRS", 2, 0, 0, },
	{0x5b, "CALIBRATION_SINTER_THRESH4", 2, 0, 0, },
	{0x5c, "CALIBRATION_SINTER_THRESH4_WRS", 2, 0, 0, },
	{0x5d, "CALIBRATION_SHARP_ALT_D", 2, 0, 0, },
	{0x5e, "CALIBRATION_SHARP_ALT_D_WRS", 2, 0, 0, },
	{0x5f, "CALIBRATION_SHARP_ALT_UD", 2, 0, 0, },
	{0x60, "CALIBRATION_SHARP_ALT_UD_WRS", 2, 0, 0, },
	{0x61, "CALIBRATION_SHARP_ALT_DU", 2, 0, 0, },
	{0x62, "CALIBRATION_SHARP_ALT_DU_WRS", 2, 0, 0, },
	{0x63, "CALIBRATION_DEMOSAIC_UU_SLOPE", 2, 0, 0, },
	{0x64, "CALIBRATION_DEMOSAIC_UU_SLOPE_WRS", 2, 0, 0, },
	{0x65, "CALIBRATION_MESH_SHADING_STRENGTH", 2, 0, 0, },
	{0x66, "CALIBRATION_SATURATION_STRENGTH", 2, 0, 0, },
	{0x67, "CALIBRATION_CCM_ONE_GAIN_THRESHOLD", 2, 0, 0, },
	{0x68, "CALIBRATION_AE_ZONE_WGHT_HOR", 2, 0, 0, },
	{0x69, "CALIBRATION_AE_ZONE_WGHT_VER", 2, 0, 0, },
	{0x6a, "CALIBRATION_AWB_ZONE_WGHT_HOR", 2, 0, 0, },
	{0x6b, "CALIBRATION_AWB_ZONE_WGHT_VER", 2, 0, 0, },
	{0x6c, "CALIBRATION_FS_MC_OFF", 2, 0, 0, },
	{0x6d, "CALIBRATION_CMOS_EXP_PARTITION", 4, 0, 0, },
	{0x6e, "CALIBRATION_DEFECT_PIXEL", 4, 0, 0, },
	{0x6f, "CALIBRATION_GAMMA_BE0", 4, 0, 0, },
	{0x70, "CALIBRATION_GAMMA_BE1", 4, 0, 0, },
	{0x71, "CALIBRATION_DECOMPANDER_CONTROL", 1, 1, 8, },
	{0x72, "CALIBRATION_INPUT_FORMATTER", 2, 1, 17, },
	{0x73, "CALIBRATION_NEQ_LUT", 4, 0, 0, },
	{0x74, "CALIBRATION_SINTER_INTCONFIG", 2, 0, 0, },
	{0x75, "CALIBRATION_SINTER_INTCONFIG_WRS", 2, 0, 0, },
	{0x76, "CALIBRATION_RGB2RGB_HS_CONVERSION", 2, 0, 0, },
	{0x77, "CALIBRATION_RGB2RGB_HS_CONVERSION_B", 2, 0, 0, },
	{0x78, "CALIBRATION_RGB2RGB_S2_CONVERSION", 2, 0, 0, },
	{0x79, "CALIBRATION_RGB2RGB_S2_CONVERSION_B", 2, 0, 0, },
	{0x7a, "CALIBRATION_AE_CONTROL_HDR_TARGET", 2, 0, 0, },
	{0x7b, "CALIBRATION_AE_CONTROL", 4, 1, 9, },
	{0x7c, "CALIBRATION_COLOR_MATRIX_YUV_PRESETS", 2, 0, 0, },
	{0x7d, "CALIBRATION_COLOR_MATRIX_B_YUV_PRESETS", 2, 0, 0, },
	{0x7e, "CALIBRATION_COLOR_MATRIX_LUV_PRESETS", 2, 0, 0, },
	{0x7f, "CALIBRATION_COLOR_MATRIX_B_LUV_PRESETS", 2, 0, 0, },
	{0x80, "CALIBRATION_IRIDIX_GTM_LUT_X", 4, 0, 0, },
	{0x81, "CALIBRATION_IRIDIX_GTM_LUT_Y", 4, 0, 0, },
	{0x82, "CALIBRATION_DEMOSAIC_CONFIG", 2, 1, 28, },
	{0x83, "CALIBRATION_GAMMA_BLACK_LEVELS", 4, 0, 0, },
	{0x84, "CALIBRATION_RAW_FRONTEND_CONFIG", 2, 1, 8, },
	{0x85, "CALIBRATION_NOISE_PROFILE_CONFIG", 2, 1, 8, },
	{0x86, "CALIBRATION_WDR_STITCH_CONFIG", 4, 0, 0, },
	{0x87, "CALIBRATION_STATISTICS_CONFIG", 4, 1, 2, },
	{0x88, "CALIBRATION_CUSTOM_SETTINGS", 4, 0, 0, },
	{0x89, "CALIBRATION_PF_RADIAL_LUT", 1, 1, 33, },
	{0x8a, "CALIBRATION_PF_RADIAL_PARAMS", 2, 1, 39, },
	{0x8b, "CALIBRATION_CNR_UV_DELTA_SLOPE", 2, 0, 0, },
	{0x8c, "CALIBRATION_CNR_CONFIG", 4, 1, 13, },
	{0x8d, "CALIBRATION_NOISE_LEVEL_R_LUT", 4, 0, 0, },
	{0x8e, "CALIBRATION_NOISE_LEVEL_B_LUT", 4, 0, 0, },
	{0x8f, "CALIBRATION_AUTO_LEVEL_CONTROL", 4, 1, 7, },
	{0x90, "CALIBRATION_GAMMA_EV1", 4, 0, 0, },
	{0x91, "CALIBRATION_GAMMA_EV2", 4, 0, 0, },
	{0x92, "CALIBRATION_GAMMA_THRESHOLD", 4, 1, 4, },
	{0x93, "CALIBRATION_IRIDIX_ASYMMETRY_EV1", 4, 0, 0, },
	{0x94, "CALIBRATION_IRIDIX_ASYMMETRY_EV2", 4, 0, 0, },
	{0x95, "CALIBRATION_IRIDIX_THRESHOLD", 4, 1, 4, },
	{0x96, "CALIBRATION_OUTPUT_YUV_Y_LUT", 4, 0, 0, },
	{0x97, "CALIBRATION_OUTPUT_YUV_UV_LUT", 4, 0, 0, },
	{0x98, "CALIBRATION_IRIDIX_WHITE_LEVEL", 4, 0, 0, },
	{0x99, "CALIBRATION_IRIDIX_BRIGHT_PR", 2, 0, 0, },
	{0x9a, "CALIBRATION_IRIDIX_SVARIANCE", 2, 0, 0, },
	{0x9b, "CALIBRATION_GRASS_REMOVE_PARAM", 4, 0, 0, },
	{0x9c, "CALIBRATION_REMOVE_POINTS_RG", 4, 0, 0, },
	{0x9d, "CALIBRATION_REMOVE_POINTS_BG", 4, 0, 0, },
	{0x9e, "CALIBRATION_REMOVE_GROUP_PARAM", 4, 0, 0, },
	{0x9f, "CALIBRATION_MESH_SHADING_CFG", 4, 1, 3, },
	{0xa0, "CALIBRATION_SHADING_TEMPER_THRESHOLD", 4, 1, 4, },
	{0xa1, "CALIBRATION_CCM_TEMPER_THRESHOLD", 4, 1, 2, },
	{0xa2, "CALIBRATION_TUNING_CHANGE_PARAM", 4, 1, 4, },
	{0xa3, "CALIBRATION_MODULE_BYPASS_PARAM", 4, 1, 19, },
	{0xa4, "CALIBRATION_VERSION_INFO", 1, 1, 4, },
	{0xa5, "CALIBRATION_ALGO_AWB_SKIP_PARAM", 4, 1, 3, },
	{0xa6, "CALIBRATION_ALGO_AE_SKIP_PARAM", 4, 1, 3, },
	{0xa7, "CALIBRATION_MT_ABSOLUTE_DARK_LS_A_CCM", 2, 0, 0, },
	{0xa8, "CALIBRATION_MT_ABSOLUTE_DARK_LS_D40_CCM", 2, 0, 0, },
	{0xa9, "CALIBRATION_MT_ABSOLUTE_DARK_LS_D50_CCM", 2, 0, 0, },
	{0xaa, "CALIBRATION_COMBINE_CTRL", 4, 0, 10, },
	{0xab, "CALIBRATION_IRREMOVE_RATIO_PARAM", 4, 0, 0, },
	{0xac, "CALIBRATION_LIGHT_SRC_A", 2, 0, 0, },
	{0xad, "CALIBRATION_LIGHT_SRC_TL84", 2, 0, 0, },
	{0xae, "CALIBRATION_LIGHT_SRC_D50", 2, 0, 0, },
	{0xaf, "CALIBRATION_RG_POS_A", 2, 0, 0, },
	{0xb0, "CALIBRATION_RG_POS_TL84", 2, 0, 0, },
	{0xb1, "CALIBRATION_RG_POS_D50", 2, 0, 0, },
	{0xb2, "CALIBRATION_BG_POS_A", 2, 0, 0, },
	{0xb3, "CALIBRATION_BG_POS_TL84", 2, 0, 0, },
	{0xb4, "CALIBRATION_BG_POS_D50", 2, 0, 0, },
	{0xb5, "CALIBRATION_MESH_RGBG_WEIGHT_A", 2, 0, 0, },
	{0xb6, "CALIBRATION_MESH_RGBG_WEIGHT_TL84", 2, 0, 0, },
	{0xb7, "CALIBRATION_MESH_RGBG_WEIGHT_D50", 2, 0, 0, },
	{0xb8, "CALIBRATION_MESH_COLOR_TEMPERATURE_A", 2, 0, 0, },
	{0xb9, "CALIBRATION_MESH_COLOR_TEMPERATURE_TL84", 2, 0, 0, },
	{0xba, "CALIBRATION_MESH_COLOR_TEMPERATURE_D50", 2, 0, 0, },
	{0xbb, "CALIBRATION_CT_RG_POS_CALC_A", 2, 0, 0, },
	{0xbc, "CALIBRATION_CT_RG_POS_CALC_TL84", 2, 0, 0, },
	{0xbd, "CALIBRATION_CT_RG_POS_CALC_D50", 2, 0, 0, },
	{0xbe, "CALIBRATION_CT_BG_POS_CALC_A", 2, 0, 0, },
	{0xbf, "CALIBRATION_CT_BG_POS_CALC_TL84", 2, 0, 0, },
	{0xc0, "CALIBRATION_CT_BG_POS_CALC_D50", 2, 0, 0, },
	{0xc1, "CALIBRATION_COLOR_TEMP_A", 2, 0, 0, },
	{0xc2, "CALIBRATION_COLOR_TEMP_TL84", 2, 0, 0, },
	{0xc3, "CALIBRATION_COLOR_TEMP_D50", 2, 0, 0, },
	{0xc4, "CALIBRATION_STATIC_WB_A", 2, 0, 0, },
	{0xc5, "CALIBRATION_STATIC_WB_TL84", 2, 0, 0, },
	{0xc6, "CALIBRATION_STATIC_WB_D50", 2, 0, 0, },
	{0xc7, "CALIBRATION_CNR_UV_DELTA_OFFSET", 2, 0, 0, },
	{0xc8, "CALIBRATION_IRIDIX_IVARIANCE", 4, 0, 0, },
	{0xc0, "CALIBRATION_IRIDIX_LUMA_SLOPE", 4, 0, 0, },
	{0xca, "CALIBRATION_IRIDIX_LUMA_TH", 4, 0, 0, },
	{0xcb, "CALIBRATION_AE_CONTROL_UPDATE", 4, 1, 22, },
	{0xcc, "CALIBRATION_DEMOSAIC_AC_SLOPE", 2, 0, 0, },
	{0xcd, "CALIBRATION_IRIDIX_GTM_ENABLE", 4, 0, 0, },
	{0xce, "CALIBRATION_IRIDIX_GTM_LUT_Y_EV1", 4, 1, 33, },
	{0xcf, "CALIBRATION_IRIDIX_GTM_LUT_Y_EV2", 4, 1, 33, },
	{0xd0, "CALIBRATION_IRIDIX_GTM_THRESHOLD", 4, 1, 3, },
	{0xd1, "CALIBRATION_GAMMA_EV3", 4, 0, 0, },
	{301, "CALIBRATION_CIM_DEC_CONFIG", 4, 1, 4, },
	{302, "CALIBRATION_CIM_DEC_LUT_IN", 4, 0, 0, },
	{303, "CALIBRATION_CIM_DEC_LUT_OUT", 4, 0, 0, },
	{304, "CALIBRATION_CIM_DEC_SLOPE", 4, 0, 0, },
	{305, "CALIBRATION_CIM_CPD_CONFIG", 4, 1, 4, },
	{306, "CALIBRATION_CIM_CPD_LUT_IN", 4, 0, 0, },
	{307, "CALIBRATION_CIM_CPD_LUT_OUT", 4, 0, 0, },
	{308, "CALIBRATION_CIM_CPD_SLOPE", 4, 0, 0, },
	{309, "CALIBRATION_CIM_RGBIR_CONFIG_LUT", 4, 1, 4, },
	{310, "CALIBRATION_CIM_RGBIR_IRREMOVE_LUT", 4, 1, 13, },
	{311, "CALIBRATION_CIM_RGBIR_BLENDING_LUT", 4, 1, 4, },
	{312, "CALIBRATION_CIM_BLC_CONFIG_LUT", 4, 1, 2, },
	{313, "CALIBRATION_CIM_BLC_R_LUT", 4, 0, 0, },
	{314, "CALIBRATION_CIM_BLC_GR_LUT", 4, 0, 0, },
	{315, "CALIBRATION_CIM_BLC_GB_LUT", 4, 0, 0, },
	{316, "CALIBRATION_CIM_BLC_B_LUT", 4, 0, 0, },
	{317, "CALIBRATION_CIM_BLC_IR_LUT", 4, 0, 0, },
	{318, "CALIBRATION_CIM_DPC_CONFIG_LUT", 4, 1, 12, },
	{319, "CALIBRATION_CIM_DPC_RANGE_THRESHOLD_LUT", 4, 1, 6, },
	{320, "CALIBRATION_CIM_DPC_DIFF_THRESHOLD_LUT", 4, 1, 6, },
	{321, "CALIBRATION_CIM_RGBIR_IRREMOVE_LUT_A", 4, 1, 13, },
	{322, "CALIBRATION_CIM_RGBIR_IRREMOVE_LUT_TL84", 4, 1, 13, },
	{323, "CALIBRATION_CIM_RGBIR_IRREMOVE_LUT_D50", 4, 1, 13, },
	{324, "CALIBRATION_CIM_RGBIR_BLENDING_LUT_A", 4, 1, 4, },
	{325, "CALIBRATION_CIM_RGBIR_BLENDING_LUT_TL84", 4, 1, 4, },
	{326, "CALIBRATION_CIM_RGBIR_BLENDING_LUT_D50", 4, 1, 4, },
	{327, "CALIBRATION_CIM_RGBIR_SHIFT", 4, 1, 2, },
	{401, "CALIBRATION_YNR_CONFIG", 4, 1, 2, },
	{402, "CALIBRATION_YNR_2DNR_Y_MATCH_DISTANCE_THRESHOLD", 4, 0, 0, },
	{403, "CALIBRATION_YNR_2DNR_UV_MATCH_DISTANCE_THRESHOLD", 4, 0, 0, },
	{404, "CALIBRATION_YNR_2DNR_Y_SIGMA_GAIN", 4, 0, 0, },
	{405, "CALIBRATION_YNR_2DNR_Y_SIGMA_LUT", 4, 0, 0, },
	{406, "CALIBRATION_YNR_2DNR_UV_SIGMA_GAIN", 4, 0, 0, },
	{407, "CALIBRATION_YNR_2DNR_UV_SIGMA_LUT", 4, 0, 0, },
	{408, "CALIBRATION_YNR_3DNR_PIX_BLK_CTRL", 4, 1, 6, },
	{409, "CALIBRATION_YNR_3DNR_BLK_UV_CTRL", 4, 1, 6, },
	{410, "CALIBRATION_YNR_3DNR_MD_MODE_CTRL", 4, 0, 0, },
	{411, "CALIBRATION_YNR_3DNR_MD_PIX_STRENGTH_CTRL", 4, 0, 0, },
	{412, "CALIBRATION_YNR_3DNR_MD_BLK_STRENGTH_CTRL", 4, 0, 0, },
	{413, "CALIBRATION_YNR_3DNR_BLK_BLEND_WT_CTRL", 4, 0, 0, },
	{414, "CALIBRATION_YNR_3DNR_TNR_MR_THRD_L_CTRL", 4, 0, 0, },
	{415, "CALIBRATION_YNR_3DNR_TNR_MR_THRD_H_CTRL", 4, 0, 0, },
	{416, "CALIBRATION_YNR_3DNR_MOTION_MAP_GAIN", 4, 0, 0, },
	{417, "CALIBRATION_YNR_3DNR_MOTION_MAP_IN_LUT", 4, 0, 0, },
	{418, "CALIBRATION_YNR_3DNR_MOTION_MAP_OUT_LUT", 4, 0, 0, },
	{419, "CALIBRATION_YNR_3DNR_FRAME_DEVIATION_LUT", 4, 0, 0, },
	{499, "", 4, 0, 0, },
};

#define MAX_CHANGE_LIST 11
static char *change_lut_to_s16[MAX_CHANGE_LIST] = {
	"CALIBRATION_DEMOSAIC_NP_OFFSET",
	"CALIBRATION_SHARPEN_FR",
	"CALIBRATION_SHARP_ALT_D",
	"CALIBRATION_SHARP_ALT_DU",
	"CALIBRATION_SHARP_ALT_UD",
	"CALIBRATION_CNR_UV_DELTA12_SLOPE",
	"CALIBRATION_SINTER_STRENGTH",
	"CALIBRATION_SINTER_STRENGTH1",
	"CALIBRATION_SINTER_THRESH1",
	"CALIBRATION_SINTER_THRESH4",
	"CALIBRATION_TEMPER_STRENGTH",
};

char VERSION_NAME[] = "calibration_version_info";
static int update_calibration_version(char *name)
{
	char *p1 = &VERSION_NAME[0];
	char *p0 = name;

	while ((*p0 != '\0') && (*p1 != '\0')) {
		if (*p0 != *p1) {
			break;
		}
		p0++;
		p1++;
	}
	if ((*p0 == '\0') && (*p1 == '\0')) {
		return 1;
	}

	return 0;
}

static int check_lut_inlist(char *name)
{
	int ret = 0;
	uint32_t i = 0;

	char *p0 = name;
	char *p1 = NULL;
	while(i < MAX_CHANGE_LIST) {
		p0 = name;
		p1 = change_lut_to_s16[i];
		while ((*p0 != '\0') && (*p1 != '\0')) {
			if (*p0 != *p1) {
				ret = 0;
				break;
			}
			p0++;
			p1++;
		}
		if ((*p0 == '\0') && (*p1 == '\0')) {
			return 1;
			break;
		}
		i++;
	};

	return ret;
}

static int find_lut_index(const char *name, uint32_t *index)
{
	int ret = 0;
	uint32_t i = 0;

	const char *p0 = name;
	char *p1 = NULL;
	uint32_t calibration_max_list = sizeof(calibration_check_lut) / sizeof(struct calibration_check_s) - 1;
	// printf("max_list num is %d\n", calibration_max_list);
	// full index
	while(i < calibration_max_list) {
		p0 = name;
		p1 = calibration_check_lut[i].name;
		while ((*p0 != '\0') && (*p1 != '\0')) {
			if (*p0 != *p1) {
				ret = 0;
				break;
			}
			p0++;
			p1++;
		}
		if ((*p0 == '\0') && (*p1 == '\0')) {
			*index = i;
			return 1;
		}
		i++;
	};

	// remove CALIBRATION_
	i = 0;
	while(i < calibration_max_list) {
		p0 = name;
		p1 = calibration_check_lut[i].name;
		p1 = p1 + sizeof("CALIBRATION_") - 1;
		while ((*p0 != '\0') && (*p1 != '\0')) {
			if (*p0 != *p1) {
				ret = 0;
				break;
			}
			p0++;
			p1++;
		}
		if ((*p0 == '\0') && (*p1 == '\0')) {
			*index = i;
			return 2;
		}
		i++;
	};

	// add data width is 4
	// ret = 0;

	return ret;
}

void calib_check_func(char *name, uint32_t width, uint32_t rows, uint32_t cols)
{
	uint32_t lut_index = 0;
	uint32_t idx = find_lut_index(name, &lut_index);

	if (idx == 0) {
		return;
	}

	if (idx == 2) {
		printf("!!!waring: calibration[%d-%s] is not match with list %s!\n", lut_index, name, calibration_check_lut[lut_index].name);
	}

	if (idx == 0) {
		printf("!!!error: calibration[%s] width is %d, is not in the check list!\n", name, width);
	} else {
		if ((width != 1) && (width != 2) && (width != 4)) {
			printf("!!!error: calibration[%d-%s] width is %d, should be 1:(uint8_t) or 2:(uint16_t) or 4:(uint32_t)!\n", lut_index, name, width);
		}

		if ((calibration_check_lut[lut_index].width != 0) && (width != calibration_check_lut[lut_index].width)) {
			printf("!!!error: calibration[%d-%s] width should be %d, but now is %d!\n", lut_index, name, calibration_check_lut[lut_index].width, width);
		}

		if ((calibration_check_lut[lut_index].rows != 0) && (rows != calibration_check_lut[lut_index].rows)) {
			printf("!!!error: calibration[%d-%s] rows should be %d, but now is %d!\n", lut_index, name, calibration_check_lut[lut_index].rows, rows);
		}

		if ((calibration_check_lut[lut_index].cols != 0) && (cols < calibration_check_lut[lut_index].cols)) {
			printf("!!!error: calibration[%d-%s] cols should be max than %d, but now is %d!\n", lut_index, name, calibration_check_lut[lut_index].cols, cols);
		}
	}
}

static inline char *mstrlwr(char *str)
{
	if (str == NULL) {
		return NULL;
	}
	char *p = str;
	while(*p != '\0') {
		if ((*p) >= 'A' && (*p) <= 'Z') {
			*p = (*p) + 0x20;
		}
		p++;
	}

	return str;
}

int create_calib_file(cJSON *root, FILE *fp_c, uint32_t multi_id)
{
	cJSON *node, *sub_array;
	uint32_t array_size = 0;
	uint32_t array_index = 0;
	cJSON *task_array = NULL;
	uint32_t task_size = 0;
	cJSON *tasklist;
	uint32_t width;
	uint32_t rows;
	uint32_t cols;
	uint32_t count;
	char *name;
	char *tempdata = NULL;
	int change_flag = 0;
	uint32_t odd = 0;
	uint32_t even = 0;
	long int temp = 0;

	if (root == NULL) {
                printf("<%s: %d>root is NULL\n", __func__, __LINE__);
                return -1;
        }

	node = cJSON_GetObjectItem(root, "target");
        if (node == NULL) {
                printf("<%s: %d> node is NULL\n", __func__, __LINE__);
		return -1;
        }

	task_array = cJSON_GetObjectItem(root,"luts");
	task_size = cJSON_GetArraySize(task_array);
	tasklist = task_array->child;
	while (tasklist != NULL) {
		node = cJSON_GetObjectItem(tasklist, "name");
		if (node != NULL) {
			name = node->valuestring;
			//printf("name  %s\n", name);
		} else {
			goto next_list;
		}

		node = cJSON_GetObjectItem(tasklist, "width");
		if (node != NULL) {
			width = node->valueint;
			tempdata = NULL;
			if (width == 0) {
				tempdata = node->valuestring;
				width = atoi(tempdata);
			}
			// printf("width is %d\n", width);
		} else {
			width = 0;
			goto next_list;
		}

		node = cJSON_GetObjectItem(tasklist, "rows");
		if (node != NULL) {
			rows = node->valueint;
			tempdata = NULL;
			if (rows == 0) {
				tempdata = node->valuestring;
				rows = atoi(tempdata);
			}
			// printf("rows is %d\n", rows);
		} else {
			rows = 0;
			goto next_list;
		}

		node = cJSON_GetObjectItem(tasklist, "cols");
		if (node != NULL) {
			cols = node->valueint;
			tempdata = NULL;
			if (cols == 0) {
				tempdata = node->valuestring;
				cols = atoi(tempdata);
			}
			// printf("cols is %d\n", cols);
		} else {
			cols = 0;
			goto next_list;
		}

		// check width is right or not
		calib_check_func(name, width, rows, cols);

		if (check_lut_inlist(name)) {
			change_flag = 1;
			if (cols > 2)
				fprintf(fp_c, "\n\n // %s _c [%d] (%dx%d %d bytes)\n",
						name, multi_id,rows, 16, width);
			else
				fprintf(fp_c, "\n\n // %s _c[%d] (%dx%d %d bytes)\n",
						name, multi_id, 16, cols, width);
		} else {
			change_flag = 0;
			fprintf(fp_c, "\n\n // %s _c[%d] (%dx%d %d bytes)\n",
					name, multi_id, rows, cols, width);
		}

		//fprintf(fp_c, "\n\n // %s (%dx%d %d bytes)\n", name, rows, cols, width);
		name = mstrlwr(name);
		// printf("name is %s \n", name);
		if (width == 1) {
			if (rows == 1) {
				fprintf(fp_c, "static uint8_t _%s_c%d[]\n", name, multi_id);
			} else {
				fprintf(fp_c, "static uint8_t _%s_c%d[][%d]\n", name, multi_id, cols);
			}
		} else if (width == 2) {
			if (rows == 1) {
				fprintf(fp_c, "static uint16_t _%s_c%d[]\n", name, multi_id);
			} else {
				fprintf(fp_c, "static uint16_t _%s_c%d[][%d]\n", name, multi_id, cols);
			}
		} else if (width == 4) {
			if (rows == 1) {
				fprintf(fp_c, "static uint32_t _%s_c%d[]\n", name, multi_id);
			} else {
				fprintf(fp_c, "static uint32_t _%s_c%d[][%d]\n", name, multi_id, cols);
			}
		}

		sub_array = cJSON_GetObjectItem(tasklist, "value");
		if (sub_array != NULL) {
			array_size = cJSON_GetArraySize(sub_array);
			if (rows * cols !=  array_size) {
				printf("!!!error: calibration %s length is err, should be %d, but now is %d!\n", name, rows * cols, array_size);
			}
			count = 0;

			fprintf(fp_c, "= { \n");
			for (array_index = 0; array_index < array_size; array_index++) {
				count++;
				node = cJSON_GetArrayItem(sub_array, array_index);
				if (node == NULL) {
					continue;
				}
				temp =  node->valueint;
				fprintf(fp_c, " %ld", temp);
				fprintf(fp_c, ", ");
				if (count % 2 == 0) {
					odd = temp;
				} else {
					even = temp;
				}

				// update version
				if (update_calibration_version(name)) {
					if (array_index < 4) {
						version[array_index] = (uint8_t)temp;
					}
				}
			}
			if (change_flag) {
				for (array_index = count; array_index < 32; array_index++) {
					count++;
					if (count % 2 == 0) {
						fprintf(fp_c, " %d", odd);
					} else {
						fprintf(fp_c, " %d", even);
					}
					fprintf(fp_c, ", ");
				}
			}
			fprintf(fp_c, "\n};\n");
		}
next_list:
		tasklist = tasklist->next;
	}

	return 0;
}

int create_calib_lut(cJSON *root, FILE *fp_c, uint32_t multi_id)
{
	cJSON *node;
	uint32_t array_size = 0;
	cJSON *task_array = NULL;
	uint32_t task_size = 0;
	cJSON *tasklist;
	char *tempdata = NULL;
	uint32_t width;
	uint32_t rows;
	uint32_t cols;
	uint32_t count;
	char *name;

	if (root == NULL) {
                printf("<%s: %d>root is NULL\n", __func__, __LINE__);
                return -1;
        }

	node = cJSON_GetObjectItem(root, "target");
        if (node == NULL) {
                printf("<%s: %d> node is NULL\n", __func__, __LINE__);
		return -1;
        }

	fprintf(fp_c, "\n\n");
	task_array = cJSON_GetObjectItem(root,"luts");
	task_size = cJSON_GetArraySize(task_array);
	tasklist = task_array->child;
	while (tasklist != NULL) {
		node = cJSON_GetObjectItem(tasklist, "name");
		if (node != NULL) {
			name = node->valuestring;
		} else {
			goto next_list;
		}

		node = cJSON_GetObjectItem(tasklist, "width");
		if (node != NULL) {
			width = node->valueint;
			tempdata = NULL;
			if (width == 0) {
				tempdata = node->valuestring;
				width = atoi(tempdata);
			}
			// printf("width is %d\n", width);
		} else {
			width = 0;
			goto next_list;
		}

		node = cJSON_GetObjectItem(tasklist, "rows");
		if (node != NULL) {
			rows = node->valueint;
			tempdata = NULL;
			if (rows == 0) {
				tempdata = node->valuestring;
				rows = atoi(tempdata);
			}
			// printf("rows is %d\n", rows);
		} else {
			rows = 0;
			goto next_list;
		}

		node = cJSON_GetObjectItem(tasklist, "cols");
		if (node != NULL) {
			cols = node->valueint;
			tempdata = NULL;
			if (cols == 0) {
				tempdata = node->valuestring;
				cols = atoi(tempdata);
			}
			// printf("cols is %d\n", cols);
		} else {
			cols = 0;
			goto next_list;
		}

		name = mstrlwr(name);
		if (rows > 1) {
			if (cols > 2) {
				fprintf(fp_c, "static LookupTable %s_c%d = {.ptr =_%s_c%d, .rows = sizeof(_%s_c%d)/sizeof(_%s_c%d[0]), .cols = %d, .width = sizeof(_%s_c%d[0][0])};\n",
					name, multi_id, name, multi_id, name, multi_id, name, multi_id, cols, name, multi_id);
			} else {
				fprintf(fp_c, "static LookupTable %s_c%d = {.ptr =_%s_c%d, .rows = sizeof(_%s_c%d)/sizeof(_%s_c%d[0]), .cols = 2, .width = sizeof(_%s_c%d[0][0])};\n",
					name, multi_id, name, multi_id, name, multi_id, name, multi_id, name, multi_id);
			}
		} else {
			fprintf(fp_c, "static LookupTable %s_c%d = {.ptr =_%s_c%d, .rows = 1, .cols = sizeof(_%s_c%d)/sizeof(_%s_c%d[0]), .width = sizeof(_%s_c%d[0])};\n",
					name, multi_id, name, multi_id, name, multi_id, name, multi_id, name, multi_id);
		}
next_list:
		tasklist = tasklist->next;
	}

	return 0;
}

int create_calib_func(cJSON *root, FILE *fp_c, uint32_t multi_id)
{
	cJSON *node;
	cJSON *task_array = NULL;
	uint32_t task_size = 0;
	cJSON *tasklist;
	uint32_t width = 0;
	uint32_t rows = 0;
	uint32_t cols = 0;
	uint32_t count = 0;
	char *name;
	char *target;

	if (root == NULL) {
                printf("<%s: %d>root is NULL\n", __func__, __LINE__);
                return -1;
        }

	node = cJSON_GetObjectItem(root, "target");
        if (node != NULL) {
		target = node->valuestring;
                //printf("<%s: %d> node is %s\n", __func__, __LINE__, target);
        } else {
		return -1;
	}

	fprintf(fp_c, "\n\n");
	if (strstr(target, "static")) {
		fprintf(fp_c, "static uint32_t get_static_calibrations_c%d( ACameraCalibrations * c) {\n", multi_id);
	} else {
		fprintf(fp_c, "static uint32_t get_dynamic_calibrations_c%d(ACameraCalibrations * c) {\n", multi_id);
	}
	fprintf(fp_c, "        uint32_t result = 0;\n");
	fprintf(fp_c, "        if(c != 0) {\n");

	task_array = cJSON_GetObjectItem(root,"luts");
	task_size = cJSON_GetArraySize(task_array);
	tasklist = task_array->child;
	while (tasklist != NULL) {
		node = cJSON_GetObjectItem(tasklist, "name");
		if (node != NULL) {
			name = node->valuestring;
		} else {
			goto next_list;
		}

		node = cJSON_GetObjectItem(tasklist, "width");
		if (node != NULL) {
			width = node->valueint;
		} else {
			width = 0;
			goto next_list;
		}

		node = cJSON_GetObjectItem(tasklist, "rows");
		if (node != NULL) {
			rows = node->valueint;
		} else {
			rows = 0;
			goto next_list;
		}

		node = cJSON_GetObjectItem(tasklist, "cols");
		if (node != NULL) {
			cols = node->valueint;
		} else {
			cols = 0;
			goto next_list;
		}

		fprintf(fp_c, "               c->calibrations[%d][%s] = ", multi_id, name);
		name = mstrlwr(name);
		fprintf(fp_c, "&%s_c%d;\n", name, multi_id);

next_list:
		tasklist = tasklist->next;
	}
	fprintf(fp_c, "        } else {\n");
	fprintf(fp_c, "               result = -1;\n");
	fprintf(fp_c, "        }\n");
	fprintf(fp_c, "        return result;\n");
	fprintf(fp_c, "}\n");

	return 0;
}

int open_calib_json(const char *file_path, FILE *fp_c, uint32_t mode, uint32_t multi_id)
{
        int size = 0, ret = 0, len = 0;
        char *file_buff = NULL;
        cJSON *root = NULL;

        if (file_path == NULL) {
                printf("<%s: %d>file_path is null\n", __func__, __LINE__);
                ret = -1;
                goto err;
        }

        FILE *fp = fopen(file_path, "r");
        if (fp == NULL) {
                printf("<%s: %d>fopen failed\n", __func__, __LINE__);
                ret = -1;
                goto err;
        }

        fseek(fp, 0, SEEK_END);
        size = ftell(fp);
        fseek(fp, 0, SEEK_SET);

        file_buff = malloc(size + 1);
        if (file_buff == NULL) {
                printf("<%s: %d>malloc failed\n", __func__, __LINE__);
                ret = -1;
                goto err;
        }
	memset(file_buff, 0, size + 1);

        len = fread(file_buff, 1, size, fp);
        if (len != size) {
                printf("<%s: %d>fread failed len = %d\n", __func__, __LINE__, len);
                ret = -1;
                goto err;
        }

        root = cJSON_Parse(file_buff);
        if (root == NULL) {
                printf("<%s: %d>root failed\n", __FUNCTION__, __LINE__);
                ret = -1;
                goto err;
        }

	if (mode == 1) { // param
		create_calib_file(root, fp_c, multi_id);
	} else if (mode == 2) { // lut
		create_calib_lut(root, fp_c, multi_id);
	} else if (mode == 3) { // calibration
		create_calib_func(root, fp_c, multi_id);
	}
err:
        if (root != NULL)
                cJSON_Delete(root);
        if (file_buff != NULL)
                free(file_buff);
        if (fp != NULL)
                fclose(fp);

        return ret;
}

void add_head(FILE *fp_c)
{
	fprintf(fp_c, "#include <unistd.h>\n");
	fprintf(fp_c, "#include <stdlib.h>\n");
	fprintf(fp_c, "#include <stdint.h>\n");
	fprintf(fp_c, "#include <string.h>\n");
	fprintf(fp_c, "#include <stdarg.h>\n");
	fprintf(fp_c, "#include <errno.h>\n");
	fprintf(fp_c, "#include \"acamera_calib_mgr_settings.h\" \n\n");

	fprintf(fp_c, "typedef struct camera_ko_version_s {\n"
			"	uint32_t major;\n"
			"	uint32_t minor;\n}"
			"camera_ko_version_t;\n\n");

	fprintf(fp_c, "typedef struct camera_module_s {\n"
			"	char name[100];\n"
			"	uint32_t magic;\n"
			"	uint32_t version;\n"
			"	uint16_t module_type;\n"
			"	uint16_t module_size;\n"
			"	uint16_t info_size;\n"
			"	uint16_t data_size;\n"
			"	uint32_t flags;\n"
			"	camera_ko_version_t ko_version;\n"
			"	uint32_t reserved[14];\n"
			"	const char *so_version;\n"
			"	const void *so_data[4];\n"
			"} camera_module_t;\n\n");

	fprintf(fp_c, "typedef struct calib_module_s {\n"
			"	const camera_module_t *module_st;\n"
			"	uint32_t (*get_calib_dynamic)(ACameraCalibrations *c);\n"
			"	uint32_t (*get_calib_static)(ACameraCalibrations *c);\n"
			"   uint32_t (*get_calib_num)(uint32_t *num);\n"
			"} calib_module_t;\n\n");
}

static char temp_buf[100];
void add_end(FILE *fp_c, uint32_t num)
{
	uint32_t i = 0;
	fprintf(fp_c, "\n\nstatic uint32_t get_dynamic_calibrations(ACameraCalibrations * c) {\n");
	fprintf(fp_c, "	int32_t result = 0;\n");
	for(i = 0; i < num; i++) {
		fprintf(fp_c, "	result |= get_dynamic_calibrations_c%d(c);\n", i);
	}
	fprintf(fp_c, "	return result;\n");
	fprintf(fp_c, "}\n");
	fprintf(fp_c, "\n\nstatic uint32_t get_static_calibrations(ACameraCalibrations * c) {\n");
	fprintf(fp_c, "	int32_t result = 0;\n");
	for(i = 0; i < num; i++) {
		fprintf(fp_c, "	result |= get_static_calibrations_c%d(c);\n", i);
	}
	fprintf(fp_c, "	return result;\n");
	fprintf(fp_c, "}\n");
	fprintf(fp_c,"\n\nstatic uint32_t get_calibrations_num(uint32_t *num) {\n");
	fprintf(fp_c, "	*num = %d;\n", num);
	fprintf(fp_c, "	return 0;\n");
	fprintf(fp_c, "}\n");
	memset(temp_buf, 0, sizeof(temp_buf));
	snprintf(temp_buf, sizeof(temp_buf), "lib_%s_v%d.%d.%d.%d", libname,
			version[0], version[1], version[2], version[3]);

	fprintf(fp_c, "\n \n");
	fprintf(fp_c, "#define CAM_MODULE_MAGIC_CODE   (0x4863616D)\n");
	fprintf(fp_c, "#define CAM_MODULE_VERSION  ((1 << 16)| (0 << 8) | (0 << 0))\n");
	fprintf(fp_c, "const static char lib_name_version[] = \"%s\";\n", temp_buf);
	fprintf(fp_c,
			"const static camera_module_t cammod_calibration_static = {\n"
			"	.name = \"%s\",\n"
			"	.magic = CAM_MODULE_MAGIC_CODE,\n"
			"	.version = CAM_MODULE_VERSION,\n"
			"	.module_type = 2,\n"
			"	.module_size = sizeof(%s),\n"
			"	.info_size = 4,\n"
			"	.data_size = 1,\n"
			"	.flags = 0,\n"
			"	.ko_version = { (%s), (%s) },\n"
			"	.so_version = \"%d.%d.%d.%d\",\n"
			"	.so_data = {\n"
			"		(const void *)(lib_name_version),\n"
			"		(const void *)(0),\n"
			"		(const void *)(0),\n"
			"		(const void *)(0),\n"
			"	},\n"
			"	.reserved = {0}\n"
			"};\n", libname, "calib_module_t", "ISP_KO_MAJOR_VERSION", "ISP_KO_MINOR_VERSION",
			version[0], version[1], version[2], version[3]);

	fprintf(fp_c, "\n \n");
	fprintf(fp_c, "calib_module_t cammod_calibration = {\n");
	fprintf(fp_c, "        .module_st = &cammod_calibration_static,\n");
	fprintf(fp_c, "        .get_calib_dynamic = get_dynamic_calibrations,\n");
	fprintf(fp_c, "        .get_calib_static = get_static_calibrations,\n");
	fprintf(fp_c, "        .get_calib_num = get_calibrations_num,\n");
	fprintf(fp_c, "};\n");
}

void print_usage(const char *prog)
{
        printf("Usage: %s \n", prog);
        puts("  -d --dynamic       dynamic json\n"
             "  -s --static        static json\n"
             "  -n --name          name\n"
             "  -o --output        output file\n"
             "  -v --version        print j2cf version\n");
        exit(1);
}

int32_t parse_opts(int argc, char *argv[])
{
       int32_t ret = 0;

        while (1) {
                static const char short_options[] =
                "d:s:n:o:v:";
                static const struct option long_options[] = {
                        {"dynamic_file", 1, 0, 'd'},
                        {"static_file", 1, 0, 's'},
                        {"libname", 1, 0, 'n'},
                        {"output_file", 1, 0, 'o'},
                        {"version", 0, 0, 'v'},
                        {NULL, 0, 0, 0},
                };

                int cmd_ret;

                cmd_ret =
                    getopt_long(argc, argv, short_options, long_options, NULL);

                if (cmd_ret == -1) {
                        break;
		}

                switch (cmd_ret) {
                case 'd':
                        dynamic_file = optarg;
                        printf("dynamic file = %s\n", dynamic_file);
                        break;
                case 's':
                        static_file = optarg;
                        printf("static file = %s\n", static_file);
                        break;
                case 'n':
                        libname = optarg;
                        printf("libname = %s\n", libname);
                        break;
                case 'o':
                        output_file = optarg;
                        printf("output_file = %s\n", output_file);
                        break;
                case 'v':
                        printf("version : %s\n", "J6X.2025.04.24");
                        ret = 1;
                        break;
                default:
                        print_usage(argv[0]);
                        break;
                }
        }

        return ret;
}

int check_file(const char *file_path1, const char *file_path2)
{
	int ret = 0;

	if (file_path1 == NULL || file_path2 == NULL) {
		printf("file is not null\n");
		return -1;
	}

    FILE *fp1 = fopen(file_path1, "r");
    if (fp1 == NULL) {
		printf("%s is not exist\n", file_path1);
		ret = -1;
		goto err;
	}
    fclose(fp1);

	FILE *fp2 = fopen(file_path2, "r");
    if (fp2 == NULL) {
		printf("%s is not exist\n", file_path2);
		ret = -1;
		goto err;
	}
	fclose(fp2);
err:
	return ret;
}

static int32_t multi_calib_generate(const char *dynamic_file, const char*static_file, FILE *fp_c, uint32_t multi_id)
{
	if (check_file(dynamic_file, static_file)) {
		return -1;
	}
	// mode 1
	open_calib_json(dynamic_file, fp_c, 1, multi_id);
	open_calib_json(static_file, fp_c, 1, multi_id);
	// mode 2
	open_calib_json(dynamic_file, fp_c, 2, multi_id);
	open_calib_json(static_file, fp_c, 2, multi_id);
	// mode 3
	open_calib_json(dynamic_file, fp_c, 3, multi_id);
	open_calib_json(static_file, fp_c, 3, multi_id);
	return 0;
}

static uint32_t check_calib_file_num(const char *file)
{
	uint32_t file_num = 0;

	// check dynamic
	memset(d_file, 0, sizeof(d_file));
	memset(s_file, 0, sizeof(s_file));
	snprintf(d_file, 200, "%s_dynamic.json", libname);
	snprintf(s_file, 200, "%s_static.json", libname);
	if (check_file(d_file, s_file)) {
		file_num = 1;
	}

	return file_num;
}

int32_t main(int argc, char *argv[])
{
	int32_t ret = 0;
	int32_t success = -1;
	FILE *fp;
	uint32_t i = 0;

	ret = parse_opts(argc, argv);
	if (0 != ret)
		return ret;

	if (argc < 1) {
		printf("%s--%d, param is err!", __func__, __LINE__);
		return -1;
	}

	if (output_file == NULL) {
		snprintf(file, 200, "%s_calibration.c", libname);
		output_file = file;
	}
	input_file_num = check_calib_file_num(libname);

	fp = fopen(output_file, "w+");
	add_head(fp);
	if (input_file_num == 0) {
		memset(d_file, 0, sizeof(d_file));
		memset(s_file, 0, sizeof(s_file));
		snprintf(d_file, 200, "%s_dynamic.json", libname);
		snprintf(s_file, 200, "%s_static.json", libname);
		ret = multi_calib_generate(d_file, s_file, fp, 0);
		i = 1;
	} else {
		for(i = 0; i < 4; i++) {
			memset(d_file, 0, sizeof(d_file));
			memset(s_file, 0, sizeof(s_file));
			snprintf(d_file, 200, "%s_calib%d_dynamic.json", libname, i);
			snprintf(s_file, 200, "%s_calib%d_static.json", libname, i);
			ret = multi_calib_generate(d_file, s_file, fp, i);
			if (ret) {
				break;
			}
		}
	}

	add_end(fp, i);
	fclose(fp);
	if (i > 0) {
		success = 0;
	}
	return success;
}
