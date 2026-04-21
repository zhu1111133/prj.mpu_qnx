//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/

#include "hbn_vpf_interface.h"
#include <string.h>
#include <fcntl.h>
#include <pthread.h>

#include "isp_vnode.h"
#include "vpf_log.h"
#include "acamera_calib_mgr_settings.h"
#include "hb_isp_internal_data.h"
#include "hbn_api_isp.h"
#include "hb_isp_internal.h"

static uint32_t g_isp_ion_opened = 0;
static int32_t m_isp_ionClient = -1;
static pthread_mutex_t isp_hbmems_lock = PTHREAD_MUTEX_INITIALIZER;
#define AE5BIN_REGISTER_16MULTIPLE (16u)
#define SHIFT_OFFSET_7 (7u)
#define SHIFT_OFFSET_15 (15u)

/**
* Purpose: store LIB_VERSION value
* Value: fixed string value
* Range: hbn_api_isp.c
* Attention: NA
*/
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static const char LIB_VERSION[] = "hobot_j6x_isp_bsp_v0.1.01";

osal_static isp_stat_fd_t g_isp_stat_fd[ISP_IP_MAX][ISP_IP_SENSOR_SLOTS] = {0};

#if 0
/**
* Purpose: store LIB_INFO value
* Value: fixed string value
* Range: hbn_api_isp.c
* Attention: NA
*/
const char LIB_INFO[] = "libisp version: 0.2.2 (2021-07-12 16:40)";
#endif
/**
* Purpose: store crc16_table value
* Value: fixed string value
* Range: hbn_api_isp.c
* Attention: NA
*/
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static const uint16_t  crc16_table[256] = {
	0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241, 0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1,
	0xC481, 0x0440, 0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40, 0x0A00, 0xCAC1, 0xCB81, 0x0B40,
	0xC901, 0x09C0, 0x0880, 0xC841, 0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40, 0x1E00, 0xDEC1,
	0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41, 0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641,
	0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040, 0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1,
	0xF281, 0x3240, 0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441, 0x3C00, 0xFCC1, 0xFD81, 0x3D40,
	0xFF01, 0x3FC0, 0x3E80, 0xFE41, 0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840, 0x2800, 0xE8C1,
	0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41, 0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40,
	0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640, 0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0,
	0x2080, 0xE041, 0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240, 0x6600, 0xA6C1, 0xA781, 0x6740,
	0xA501, 0x65C0, 0x6480, 0xA441, 0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41, 0xAA01, 0x6AC0,
	0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840, 0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41,
	0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40, 0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1,
	0xB681, 0x7640, 0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041, 0x5000, 0x90C1, 0x9181, 0x5140,
	0x9301, 0x53C0, 0x5280, 0x9241, 0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440, 0x9C01, 0x5CC0,
	0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40, 0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841,
	0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40, 0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0,
	0x4C80, 0x8C41, 0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641, 0x8201, 0x42C0, 0x4380, 0x8341,
	0x4100, 0x81C1, 0x8081, 0x4040
};

/**
* Purpose: store calibration_name value
* Value: fixed string value
* Range: hbn_api_isp.c
* Attention: NA
*/
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static const struct calibration_data_s calibration_value[] = {
	{0x00, "CALIBRATION_LIGHT_SRC"},
	{0x01, "CALIBRATION_RG_POS"},
	{0x02, "CALIBRATION_BG_POS"},
	{0x03, "CALIBRATION_MESH_RGBG_WEIGHT"},
	{0x04, "CALIBRATION_MESH_LS_WEIGHT"},
	{0x05, "CALIBRATION_MESH_COLOR_TEMPERATURE"},
	{0x06, "CALIBRATION_WB_STRENGTH"},
	{0x07, "CALIBRATION_SKY_LUX_TH"},
	{0x08, "CALIBRATION_CT_RG_POS_CALC"},
	{0x09, "CALIBRATION_CT_BG_POS_CALC"},
	{0x0a, "CALIBRATION_COLOR_TEMP"},
	{0x0b, "CALIBRATION_CT65POS"},
	{0x0c, "CALIBRATION_CT40POS"},
	{0x0d, "CALIBRATION_CT30POS"},
	{0x0e, "CALIBRATION_EVTOLUX_EV_LUT"},
	{0x0f, "CALIBRATION_EVTOLUX_LUX_LUT"},
	{0x10, "CALIBRATION_BLACK_LEVEL_R"},
	{0x11, "CALIBRATION_BLACK_LEVEL_GR"},
	{0x12, "CALIBRATION_BLACK_LEVEL_GB"},
	{0x13, "CALIBRATION_BLACK_LEVEL_B"},
	{0x14, "CALIBRATION_STATIC_WB"},
	{0x15, "CALIBRATION_MT_ABSOLUTE_LS_A_CCM"},
	{0x16, "CALIBRATION_MT_ABSOLUTE_LS_D40_CCM"},
	{0x17, "CALIBRATION_MT_ABSOLUTE_LS_D50_CCM"},
	{0x18, "CALIBRATION_SHADING_LS_A_R"},
	{0x19, "CALIBRATION_SHADING_LS_A_G"},
	{0x1a, "CALIBRATION_SHADING_LS_A_B"},
	{0x1b, "CALIBRATION_SHADING_LS_TL84_R"},
	{0x1c, "CALIBRATION_SHADING_LS_TL84_G"},
	{0x1d, "CALIBRATION_SHADING_LS_TL84_B"},
	{0x1e, "CALIBRATION_SHADING_LS_D65_R"},
	{0x1f, "CALIBRATION_SHADING_LS_D65_G"},
	{0x20, "CALIBRATION_SHADING_LS_D65_B"},
	{0x21, "CALIBRATION_AWB_WARMING_LS_A"},
	{0x22, "CALIBRATION_AWB_WARMING_LS_D50"},
	{0x23, "CALIBRATION_AWB_WARMING_LS_D75"},
	{0x24, "CALIBRATION_NOISE_PROFILE"},
	{0x25, "CALIBRATION_DEMOSAIC"},
	{0x26, "CALIBRATION_GAMMA"},
	{0x27, "CALIBRATION_IRIDIX_ASYMMETRY"},
	{0x28, "CALIBRATION_AWB_SCENE_PRESETS"},
	{0x29, "CALIBRATION_WDR_NP_LUT"},
	{0x2a, "CALIBRATION_CA_FILTER_MEM"},
	{0x2b, "CALIBRATION_CA_CORRECTION"},
	{0x2c, "CALIBRATION_CA_CORRECTION_MEM"},
	{0x2d, "CALIBRATION_SHADING_RADIAL_R"},
	{0x2e, "CALIBRATION_SHADING_RADIAL_G"},
	{0x2f, "CALIBRATION_SHADING_RADIAL_B"},
	{0x30, "CALIBRATION_SHADING_RADIAL_CENTRE_AND_MULT"},
	{0x31, "CALIBRATION_GAMMA_FE"},
	{0x32, "CALIBRATION_AWB_WARMING_CCT"},
	{0x33, "CALIBRATION_AWB_MIXED_LIGHT_PARAMETERS"},
	{0x34, "CALIBRATION_RGB_SCALER_V_FILTER"},
	{0x35, "CALIBRATION_RGB_SCALER_H_FILTER"},
	{0x36, "CALIBRATION_RAW_SCALER"},
	{0x37, "CALIBRATION_STITCHING_LM_MED_NOISE_INTENSITY"},
	{0x38, "CALIBRATION_EXPOSURE_RATIO_ADJUSTMENT"},
	{0x39, "CALIBRATION_SINTER_STRENGTH_MC_CONTRAST"},
	{0x3a, "CALIBRATION_SINTER_STRENGTH_MC_CONTRAST_WRS"},
	{0x3b, "CALIBRATION_SINTER_PARAMS"},
	{0x3c, "CALIBRATION_SINTER_RADIAL_LUT"},
	{0x3d, "CALIBRATION_SINTER_RADIAL_PARAMS"},
	{0x3e, "CALIBRATION_AWB_BG_MAX_GAIN"},
	{0x3f, "CALIBRATION_IRIDIX8_STRENGTH_DK_ENH_CONTROL"},
	{0x40, "CALIBRATION_IRIDIX8_EXTENDED_CONTROL"},
	{0x41, "CALIBRATION_CMOS_CONTROL"},
	{0x42, "CALIBRATION_DP_SLOPE"},
	{0x43, "CALIBRATION_DP_THRESHOLD"},
	{0x44, "CALIBRATION_STITCHING_LM_MOV_MULT"},
	{0x45, "CALIBRATION_STITCHING_LM_NP"},
	{0x46, "CALIBRATION_STITCHING_MS_MOV_MULT"},
	{0x47, "CALIBRATION_STITCHING_MS_NP"},
	{0x48, "CALIBRATION_STITCHING_SVS_MOV_MULT"},
	{0x49, "CALIBRATION_STITCHING_SVS_NP"},
	{0x4a, "CALIBRATION_EVTOLUX_PROBABILITY_ENABLE"},
	{0x4b, "CALIBRATION_AWB_AVG_COEF"},
	{0x4c, "CALIBRATION_IRIDIX_AVG_COEF"},
	{0x4d, "CALIBRATION_IRIDIX_STRENGTH_MAXIMUM"},
	{0x4e, "CALIBRATION_IRIDIX_MIN_MAX_STR"},
	{0x4f, "CALIBRATION_IRIDIX_EV_LIM_FULL_STR"},
	{0x50, "CALIBRATION_IRIDIX_EV_LIM_NO_STR"},
	{0x51, "CALIBRATION_AE_CORRECTION"},
	{0x52, "CALIBRATION_AE_EXPOSURE_CORRECTION"},
	{0x53, "CALIBRATION_SINTER_STRENGTH"},
	{0x54, "CALIBRATION_SINTER_STRENGTH_WRS"},
	{0x55, "CALIBRATION_SINTER_STRENGTH1"},
	{0x56, "CALIBRATION_SINTER_STRENGTH1_WRS"},
	{0x57, "CALIBRATION_SINTER_STRENGTH4"},
	{0x58, "CALIBRATION_SINTER_STRENGTH4_WRS"},
	{0x59, "CALIBRATION_SINTER_THRESH1"},
	{0x5a, "CALIBRATION_SINTER_THRESH1_WRS"},
	{0x5b, "CALIBRATION_SINTER_THRESH4"},
	{0x5c, "CALIBRATION_SINTER_THRESH4_WRS"},
	{0x5d, "CALIBRATION_SHARP_ALT_D"},
	{0x5e, "CALIBRATION_SHARP_ALT_D_WRS"},
	{0x5f, "CALIBRATION_SHARP_ALT_UD"},
	{0x60, "CALIBRATION_SHARP_ALT_UD_WRS"},
	{0x61, "CALIBRATION_SHARP_ALT_DU"},
	{0x62, "CALIBRATION_SHARP_ALT_DU_WRS"},
	{0x63, "CALIBRATION_DEMOSAIC_UU_SLOPE"},
	{0x64, "CALIBRATION_DEMOSAIC_UU_SLOPE_WRS"},
	{0x65, "CALIBRATION_MESH_SHADING_STRENGTH"},
	{0x66, "CALIBRATION_SATURATION_STRENGTH"},
	{0x67, "CALIBRATION_CCM_ONE_GAIN_THRESHOLD"},
	{0x68, "CALIBRATION_AE_ZONE_WGHT_HOR"},
	{0x69, "CALIBRATION_AE_ZONE_WGHT_VER"},
	{0x6a, "CALIBRATION_AWB_ZONE_WGHT_HOR"},
	{0x6b, "CALIBRATION_AWB_ZONE_WGHT_VER"},
	{0x6c, "CALIBRATION_FS_MC_OFF"},
	{0x6d, "CALIBRATION_CMOS_EXP_PARTITION"},
	{0x6e, "CALIBRATION_DEFECT_PIXEL"},
	{0x6f, "CALIBRATION_GAMMA_BE0"},
	{0x70, "CALIBRATION_GAMMA_BE1"},
	{0x71, "CALIBRATION_DECOMPANDER_CONTROL"},
	{0x72, "CALIBRATION_INPUT_FORMATTER"},
	{0x73, "CALIBRATION_NEQ_LUT"},
	{0x74, "CALIBRATION_SINTER_INTCONFIG"},
	{0x75, "CALIBRATION_SINTER_INTCONFIG_WRS"},
	{0x76, "CALIBRATION_RGB2RGB_HS_CONVERSION"},
	{0x77, "CALIBRATION_RGB2RGB_HS_CONVERSION_B"},
	{0x78, "CALIBRATION_RGB2RGB_S2_CONVERSION"},
	{0x79, "CALIBRATION_RGB2RGB_S2_CONVERSION_B"},
	{0x7a, "CALIBRATION_AE_CONTROL_HDR_TARGET"},
	{0x7b, "CALIBRATION_AE_CONTROL"},
	{0x7c, "CALIBRATION_COLOR_MATRIX_YUV_PRESETS"},
	{0x7d, "CALIBRATION_COLOR_MATRIX_B_YUV_PRESETS"},
	{0x7e, "CALIBRATION_COLOR_MATRIX_LUV_PRESETS" },
	{0x7f, "CALIBRATION_COLOR_MATRIX_B_LUV_PRESETS"},
	{0x80, "CALIBRATION_IRIDIX_GTM_LUT_X"},
	{0x81, "CALIBRATION_IRIDIX_GTM_LUT_Y"},
	{0x82, "CALIBRATION_DEMOSAIC_CONFIG"},
	{0x83, "CALIBRATION_GAMMA_BLACK_LEVELS"},
	{0x84, "CALIBRATION_RAW_FRONTEND_CONFIG"},
	{0x85, "CALIBRATION_NOISE_PROFILE_CONFIG"},
	{0x86, "CALIBRATION_WDR_STITCH_CONFIG"},
	{0x87, "CALIBRATION_STATISTICS_CONFIG"},
	{0x88, "CALIBRATION_CUSTOM_SETTINGS"},
	{0x89, "CALIBRATION_PF_RADIAL_LUT"},
	{0x8a, "CALIBRATION_PF_RADIAL_PARAMS"},
	{0x8b, "CALIBRATION_CNR_UV_DELTA_SLOPE"},
	{0x8c, "CALIBRATION_CNR_CONFIG"},
	{0x8d, "CALIBRATION_NOISE_LEVEL_R_LUT"},
	{0x8e, "CALIBRATION_NOISE_LEVEL_B_LUT"},
	{0x8f, "CALIBRATION_AUTO_LEVEL_CONTROL"},
	{0x90, "CALIBRATION_GAMMA_EV1"},
	{0x91, "CALIBRATION_GAMMA_EV2"},
	{0x92, "CALIBRATION_GAMMA_THRESHOLD"},
	{0x93, "CALIBRATION_IRIDIX_ASYMMETRY_EV1"},
	{0x94, "CALIBRATION_IRIDIX_ASYMMETRY_EV2"},
	{0x95, "CALIBRATION_IRIDIX_THRESHOLD"},
	{0x96, "CALIBRATION_OUTPUT_YUV_Y_LUT"},
	{0x97, "CALIBRATION_OUTPUT_YUV_UV_LUT"},
	{0x98, "CALIBRATION_IRIDIX_WHITE_LEVEL"},
	{0x99, "CALIBRATION_IRIDIX_BRIGHT_PR"},
	{0x9a, "CALIBRATION_IRIDIX_SVARIANCE"},
	{0x9b, "CALIBRATION_GRASS_REMOVE_PARAM"},
	{0x9c, "CALIBRATION_REMOVE_POINTS_RG"},
	{0x9d, "CALIBRATION_REMOVE_POINTS_BG"},
	{0x9e, "CALIBRATION_REMOVE_GROUP_PARAM" },
	{0x9f, "CALIBRATION_MESH_SHADING_CFG"},
	{0xa0, "CALIBRATION_SHADING_TEMPER_THRESHOLD"},
	{0xa1, "CALIBRATION_CCM_TEMPER_THRESHOLD"},
	{0xa2, "CALIBRATION_TUNING_CHANGE_PARAM"},
	{0xa3, "CALIBRATION_MODULE_BYPASS_PARAM"},
	{0xa4, "CALIBRATION_VERSION_INFO"},
	{0xa5, "CALIBRATION_ALGO_AWB_SKIP_PARAM"},
	{0xa6, "CALIBRATION_ALGO_AE_SKIP_PARAM"},
	{0xa7, "CALIBRATION_MT_ABSOLUTE_DARK_LS_A_CCM"},
	{0xa8, "CALIBRATION_MT_ABSOLUTE_DARK_LS_D40_CCM"},
	{0xa9, "CALIBRATION_MT_ABSOLUTE_DARK_LS_D50_CCM"},
	{0xaa, "CALIBRATION_COMBINE_CTRL"},
	{0xab, "CALIBRATION_IR_REMOVE_RATIO_PARAM"},
	{0xac, "CALIBRATION_LIGHT_SRC_H_TEMPER"},
	{0xad, "CALIBRATION_LIGHT_SRC_M_TEMPER"},
	{0xae, "CALIBRATION_LIGHT_SRC_L_TEMPER"},
	{0xaf, "CALIBRATION_RG_POS_H_TEMPER"},
	{0xb0, "CALIBRATION_RG_POS_M_TEMPER"},
	{0xb1, "CALIBRATION_RG_POS_L_TEMPER"},
	{0xb2, "CALIBRATION_BG_POS_H_TEMPER"},
	{0xb3, "CALIBRATION_BG_POS_M_TEMPER"},
	{0xb4, "CALIBRATION_BG_POS_L_TEMPER"},
	{0xb5, "CALIBRATION_MESH_RGBG_WEIGHT_H_TEMPER"},
	{0xb6, "CALIBRATION_MESH_RGBG_WEIGHT_M_TEMPER"},
	{0xb7, "CALIBRATION_MESH_RGBG_WEIGHT_L_TEMPER"},
	{0xb8, "CALIBRATION_MESH_COLOR_TEMPERATURE_H_TEMPER"},
	{0xb9, "CALIBRATION_MESH_COLOR_TEMPERATURE_M_TEMPER"},
	{0xba, "CALIBRATION_MESH_COLOR_TEMPERATURE_L_TEMPER"},
	{0xbb, "CALIBRATION_CT_RG_POS_CALC_H_TEMPER"},
	{0xbc, "CALIBRATION_CT_RG_POS_CALC_M_TEMPER"},
	{0xbd, "CALIBRATION_CT_RG_POS_CALC_L_TEMPER"},
	{0xbe, "CALIBRATION_CT_BG_POS_CALC_H_TEMPER"},
	{0xbf, "CALIBRATION_CT_BG_POS_CALC_M_TEMPER"},
	{0xc0, "CALIBRATION_CT_BG_POS_CALC_L_TEMPER"},
	{0xc1, "CALIBRATION_COLOR_TEMP_H_TEMPER"},
	{0xc2, "CALIBRATION_COLOR_TEMP_M_TEMPER"},
	{0xc3, "CALIBRATION_COLOR_TEMP_L_TEMPER"},
	{0xc4, "CALIBRATION_STATIC_WB_H_TEMPER"},
	{0xc5, "CALIBRATION_STATIC_WB_M_TEMPER"},
	{0xc6, "CALIBRATION_STATIC_WB_L_TEMPER"},
	{0xc7, "CALIBRATION_CNR_UV_DELTA_OFFSET"},
	{0xc8, "CALIBRATION_IRIDIX_IVARIANCE"},
	{0xc0, "CALIBRATION_IRIDIX_LUMA_SLOPE"},
	{0xca, "CALIBRATION_IRIDIX_LUMA_TH"},
	{0xcb, "CALIBRATION_AE_CONTROL_UPDATE"},
	{0xcc, "CALIBRATION_IRIDIX_COLLECTION_CORRECTION"}, // 0xcd-0x12c reserved for isp
	{301, "CALIBRATION_CIM_DEC_CONFIG"},
	{302, "CALIBRATION_CIM_DEC_LUT_IN"},
	{303, "CALIBRATION_CIM_DEC_LUT_OUT"},
	{304, "CALIBRATION_CIM_DEC_SLOPE"},
	{305, "CALIBRATION_CIM_CPD_CONFIG"},
	{306, "CALIBRATION_CIM_CPD_LUT_IN"},
	{307, "CALIBRATION_CIM_CPD_LUT_OUT"},
	{308, "CALIBRATION_CIM_CPD_SLOPE"},
	{309, "CALIBRATION_CIM_RGBIR_CONFIG_LUT"},
	{310, "CALIBRATION_CIM_RGBIR_IRREMOVE_LUT"},
	{311, "CALIBRATION_CIM_RGBIR_BLENDING_LUT"},
	{312, "CALIBRATION_CIM_BLC_CONFIG_LUT"},
	{313, "CALIBRATION_CIM_BLC_R_LUT"},
	{314, "CALIBRATION_CIM_BLC_GR_LUT"},
	{315, "CALIBRATION_CIM_BLC_GB_LUT"},
	{316, "CALIBRATION_CIM_BLC_B_LUT"},
	{317, "CALIBRATION_CIM_BLC_IR_LUT"},
	{318, "CALIBRATION_CIM_DPC_CONFIG_LUT"},
	{319, "CALIBRATION_CIM_DPC_RANGE_THRESHOLD_LUT"},
	{320, "CALIBRATION_CIM_DPC_DIFF_THRESHOLD_LUT"},
	{321, "CALIBRATION_CIM_RGBIR_IRREMOVE_LUT_H_TEMPER"},
	{322, "CALIBRATION_CIM_RGBIR_IRREMOVE_LUT_M_TEMPER"},
	{323, "CALIBRATION_CIM_RGBIR_IRREMOVE_LUT_L_TEMPER"},
	{324, "CALIBRATION_CIM_RGBIR_BLENDING_LUT_H_TEMPER"},
	{325, "CALIBRATION_CIM_RGBIR_BLENDING_LUT_M_TEMPER"},
	{326, "CALIBRATION_CIM_RGBIR_BLENDING_LUT_L_TEMPER"},
	{401, "CALIBRATION_YNR_CONFIG"},
	{402, "CALIBRATION_YNR_2DNR_Y_MATCH_DISTANCE_THRESHOLD"},
	{403, "CALIBRATION_YNR_2DNR_UV_MATCH_DISTANCE_THRESHOLD"},
	{404, "CALIBRATION_YNR_2DNR_Y_SIGMA_GAIN"},
	{405, "CALIBRATION_YNR_2DNR_Y_SIGMA_LUT"},
	{406, "CALIBRATION_YNR_2DNR_UV_SIGMA_GAIN"},
	{407, "CALIBRATION_YNR_2DNR_UV_SIGMA_LUT"},
	{409, "CALIBRATION_YNR_3DNR_BLK_UV_CTRL"},
	{410, "CALIBRATION_YNR_3DNR_MD_MODE_CTRL"},
	{411, "CALIBRATION_YNR_3DNR_MD_PIX_STRENGTH_CTRL"},
	{412, "CALIBRATION_YNR_3DNR_MD_BLK_STRENGTH_CTRL"},
	{413, "CALIBRATION_YNR_3DNR_BLK_BLEND_WT_CTRL"},
	{414, "CALIBRATION_YNR_3DNR_TNR_MR_THRD_L_CTRL"},
	{415, "CALIBRATION_YNR_3DNR_TNR_MR_THRD_H_CTRL"},
	{416, "CALIBRATION_YNR_3DNR_MOTION_MAP_GAIN"},
	{417, "CALIBRATION_YNR_3DNR_MOTION_MAP_IN_LUT"},
	{418, "CALIBRATION_YNR_3DNR_MOTION_MAP_OUT_LUT"},
	{419, "CALIBRATION_YNR_3DNR_FRAME_DEVIATION_LUT"},
};

/**
* Purpose: store hist_thresh_info value
* Value: fixed string value
* Range: hbn_api_isp.c
* Attention: NA
*/
static isp_reg_t hist_thresh_info[] = {
	{ 0x0EC80, 0 }, // hist_thresh_01
	{ 0x0EC84, 0 }, // hist_thresh_12
	{ 0x0EC88, 0 }, // hist_thresh_34
	{ 0x0EC8C, 0 }, // hist_thresh_45
};

/**
* Purpose: store zone_info value
* Value: fixed string value
* Range: hbn_api_isp.c
* Attention: NA
*/
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static isp_reg_t zone_info[] = {
	{ 0x0EC90, 0 }, // ae_5bin_zone
	// {0x1b720, 0},		// af_zone
	{ 0x0ECC0, 0 }, // awb_zone
};

/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief crc16 byte check
 *
 * @param[in] const uint8_t data: one byte data
 * @param[out] uint16_t crc: crc16 result
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read crc16_table
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint16_t crc16_byte(uint16_t crc, const uint8_t data)
{
	const uint16_t shirt_8 = 8;
	const uint8_t max_data = 0xff;
	return (crc >> shirt_8) ^ crc16_table[(crc ^ data) & max_data];
}

/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief crc16 check
 *
 * @param[in] uint8_t const *buffer: buffer data point
 * @param[in] size_t len: data len
 * @param[out] uint16_t crc: crc16 result
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint16_t crc16(uint16_t crc, uint8_t const *buffer, size_t len)
{
	while (len--)
		crc = crc16_byte(crc, *buffer++);
	return crc;
}

/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief check point address valid
 *
 * @param[in] const void *ptr：ptr address
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_check_pointer(const void *ptr)
{
	if ((void *)HB_NULL == ptr) {
		vpf_err("Null Pointer!\n");
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	return HB_SUCCESS;
}

/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief hbmem init
 *
 * @param[in] NONE
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read
 * static pthread_mutex_t isp_hbmems_lock = PTHREAD_MUTEX_INITIALIZER;
 * static uint32_t g_isp_ion_opened = 0;
 * static int32_t m_isp_ionClient = -1;
 * @data_updated
 * static pthread_mutex_t isp_hbmems_lock = PTHREAD_MUTEX_INITIALIZER;
 * static uint32_t g_isp_ion_opened = 0;
 * static int32_t m_isp_ionClient = -1;
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_hb_mem_init(void)
{
	uint32_t v_major, V_minor, v_patch;

	(void)pthread_mutex_lock(&isp_hbmems_lock);
	if (g_isp_ion_opened == 0u) {
		m_isp_ionClient = hb_mem_module_open();
		if (m_isp_ionClient < 0) {
			vpf_err("hb_mem_module_open failed ret %d\n", m_isp_ionClient);
			m_isp_ionClient = -1;
			g_isp_ion_opened = 0;
			(void)pthread_mutex_unlock(&isp_hbmems_lock);
			return -HBN_STATUS_ISP_MEM_INIT_FAIL;
		}
		hb_mem_get_version(&v_major, &V_minor, &v_patch);
		vpf_dbg("hb_mem_module_open success version: %u.%u.%u\n", v_major, V_minor, v_patch);
		g_isp_ion_opened = 1;

	} else {
		g_isp_ion_opened++;
		vpf_dbg("skip hb mem open count %d.\n", g_isp_ion_opened);
	}
	(void)pthread_mutex_unlock(&isp_hbmems_lock);
	return 0;
}

/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief hbmem deinit
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read
 * static pthread_mutex_t isp_hbmems_lock = PTHREAD_MUTEX_INITIALIZER;
 * static uint32_t g_isp_ion_opened = 0;
 * static int32_t m_isp_ionClient = -1;
 * @data_updated
 * static pthread_mutex_t isp_hbmems_lock = PTHREAD_MUTEX_INITIALIZER;
 * static uint32_t g_isp_ion_opened = 0;
 * static int32_t m_isp_ionClient = -1;
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void isp_hb_mem_deinit(void)
{
	int32_t ret;

	(void)pthread_mutex_lock(&isp_hbmems_lock);
	if (g_isp_ion_opened > 0u) {
		g_isp_ion_opened--;
		vpf_dbg("Try release hb mem open count %d.\n", g_isp_ion_opened);
	}

	if ((g_isp_ion_opened == 0u) && (m_isp_ionClient == 0)) {
		ret = hb_mem_module_close();
		if (ret < 0) {
			vpf_dbg("hb_mem_module_close failed ret %d\n", ret);
		} else {
			vpf_dbg("isp release hb mem done.\n");
		}
		m_isp_ionClient = -1;
		g_isp_ion_opened = 0;

	}
	(void)pthread_mutex_unlock(&isp_hbmems_lock);

	return;
}

/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief inport hb mem to get the niffer virtual address
 *
 * @param[in] hb_mem_common_buf_t* hb_mem: hbmem phy address info
 * @param[out] hb_mem_common_buf_t* hb_mem_need: hbmem virtual adderss info
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_hb_mem_import(hb_mem_common_buf_t *hb_mem, hb_mem_common_buf_t *hb_mem_need)
{
	int32_t ret = 0;
	ret = isp_hb_mem_init();
	if (ret < 0) {
		return -HBN_STATUS_ISP_MEM_INIT_FAIL;
	}
	ret = hb_mem_import_com_buf(hb_mem, hb_mem_need);
	if (ret < 0) {
		isp_hb_mem_deinit();
		vpf_err("import_com_buf phys_addr %lx failed ret%d", hb_mem->phys_addr, ret);
		return -HBN_STATUS_ISP_MEM_IMPORT_FAIL;
	}
	if ((HB_VOID *)HB_NULL == hb_mem_need->virt_addr) {
		isp_hb_mem_deinit();
		vpf_err("import failed, virt_addr is null !\n");
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}
	return HB_SUCCESS;
}

/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief free hbmem addrss
 *
 * @param[in] uint64_t virt_addr: hbmem virtual address
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_hb_mem_free(uint64_t virt_addr)
{
	int32_t ret = 0;
	ret = hb_mem_free_buf_with_vaddr(virt_addr);
	if (ret < 0) {
		vpf_err("isp free hbmem failed");
		ret = -HBN_STATUS_ISP_MEM_FREE_FAIL;
	}
	isp_hb_mem_deinit();
	return ret;
}

/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief get isp stat fd
 *
 * @param[in] vnode_entity_t *vnode: vnode
 * @param[out] None
 *
 * @retval isp_stat_fd_t : g_isp_stat_fd
 * @retval null: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static isp_stat_fd_t *get_isp_stat_fd(vnode_entity_t *vnode)
{
	if (vnode == NULL) {
		vpf_err("get_isp_stat_fd vnode is NULL.\n");
		return NULL;
	}
	return &g_isp_stat_fd[vnode->hw_id][vnode->ctx_id];
}

/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief clear isp stat fd
 *
 * @param[in] vnode_entity_t *vnode: vnode
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t clear_isp_stat_fd(vnode_entity_t *vnode)
{
	int32_t ret = HB_SUCCESS;
	isp_ae_time_statistics_t *ae_stat_fd;
	isp_ae5bin_time_statistics_t *ae5bin_stat_fd;
	isp_awb_time_statistics_t *awb_stat_fd;

	ae_stat_fd = &g_isp_stat_fd[vnode->hw_id][(uint32_t)vnode->ctx_id].ae_stat_fd;
	ae5bin_stat_fd = &g_isp_stat_fd[vnode->hw_id][(uint32_t)vnode->ctx_id].ae5bin_stat_fd;
	awb_stat_fd = &g_isp_stat_fd[vnode->hw_id][(uint32_t)vnode->ctx_id].awb_stat_fd;

	// ae_stat_fd
	if (ae_stat_fd->ion_share_id) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ret = isp_hb_mem_free((uint64_t)ae_stat_fd->stat_info.virt_addr);
		if (ret < 0) {
			vpf_err("[hw%d][ctx_id%d] ae_stat_fd share_id %d, addr %p free failed\n",
				vnode->hw_id, vnode->ctx_id, ae_stat_fd->ion_share_id,
				ae_stat_fd->stat_info.virt_addr);
			ret = HB_FAILURE;
		}
		vpf_dbg("[hw%d][ctx_id%d] ae_stat_fd share_id %d, phy 0x%lx virt %p\n",
			vnode->hw_id, vnode->ctx_id, ae_stat_fd->ion_share_id,
			ae_stat_fd->stat_info.phy_addr, ae_stat_fd->stat_info.virt_addr);
	}
	memset(ae_stat_fd, 0, sizeof(*ae_stat_fd));

	// ae5bin_stat_fd
	if (ae5bin_stat_fd->ion_share_id) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ret = isp_hb_mem_free((uint64_t)ae5bin_stat_fd->stat_info.virt_addr);
		if (ret < 0) {
			vpf_err("[hw%d][ctx_id%d] ae5bin_stat_fd share_id %d, addr %p free failed\n",
				vnode->hw_id, vnode->ctx_id, ae5bin_stat_fd->ion_share_id,
				ae5bin_stat_fd->stat_info.virt_addr);
			ret = HB_FAILURE;
		}
		vpf_dbg("[hw%d][ctx_id%d] ae5bin_stat_fd share_id %d, phy 0x%lx virt %p\n",
			vnode->hw_id, vnode->ctx_id, ae5bin_stat_fd->ion_share_id,
			ae5bin_stat_fd->stat_info.phy_addr, ae5bin_stat_fd->stat_info.virt_addr);
	}
	memset(ae5bin_stat_fd, 0, sizeof(*ae5bin_stat_fd));

	// awb_stat_fd
	if (awb_stat_fd->ion_share_id) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ret = isp_hb_mem_free((uint64_t)awb_stat_fd->stat_info.virt_addr);
		if (ret < 0) {
			vpf_err("[hw%d][ctx_id%d] awb_stat_fd share_id %d, addr %p free failed\n",
				vnode->hw_id, vnode->ctx_id, awb_stat_fd->ion_share_id,
				awb_stat_fd->stat_info.virt_addr);
			ret = HB_FAILURE;
		}
		vpf_dbg("[hw%d][ctx_id%d] awb_stat_fd share_id %d, phy 0x%lx virt %p\n",
			vnode->hw_id, vnode->ctx_id, awb_stat_fd->ion_share_id,
			awb_stat_fd->stat_info.phy_addr, awb_stat_fd->stat_info.virt_addr);
	}
	memset(awb_stat_fd, 0, sizeof(*awb_stat_fd));

	return ret;
}


/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief check ptx point address valid
 *
 * @param[in] const isp_context_t *ptx: pctx data address
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t inter_set_context_check_pointer(const isp_context_t *ptx)
{
	int32_t ret;

	ret = isp_check_pointer((const HB_VOID *)ptx);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)ptx->ptr);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	return ret;
}

/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief mem copy the src ctx data to dst ctx address
 *
 * @param[in] isp_context_info_t *p_isp_context_info: dst isp ctx info address
 * @param[out] const isp_context_t *ptx: isp src ctx address
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t filled_isp_context_hbmem(isp_context_info_t *p_isp_context_info, isp_context_t *ptx)
{
	int32_t ret;
	void *virt_addr;
	hb_mem_common_buf_t hb_mem = { 0 };
	hb_mem_common_buf_t hb_mem_need = { 0 };

	ret = isp_check_pointer((const HB_VOID *)p_isp_context_info);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	if (0u == p_isp_context_info->isp_base) {
		vpf_err("isp_base = 0x%lx, is null!\n", p_isp_context_info->isp_base);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	ret = isp_check_pointer((const HB_VOID *)ptx->ptr);
	if (HB_SUCCESS != ret) {
		vpf_err("ptx is null\n");
		return ret;
	}

	hb_mem.share_id = p_isp_context_info->ion_share_id;
	hb_mem.phys_addr = p_isp_context_info->isp_base;
	hb_mem.size = (uint64_t)p_isp_context_info->offset;
	hb_mem.flags = (int64_t)((uint32_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint32_t)HB_MEM_USAGE_CPU_WRITE_OFTEN);
	//isp_err("isp_pipe:%d, share_id:%d, phy:%lx, size:%d\n", isp_pipe,  hb_mem.share_id, hb_mem.phys_addr, hb_mem.size);
	ret = isp_hb_mem_import(&hb_mem, &hb_mem_need);
	if (ret < 0) {
		vpf_err("import_com_buf 0 phys_addr %lx failed ret%d", hb_mem.phys_addr, ret);
		return ret;
	}
	virt_addr = hb_mem_need.virt_addr;

	ptx->frame_id = p_isp_context_info->isp_context.frame_id;
	ptx->timestamp = p_isp_context_info->isp_context.timestamp;
	(HB_VOID) memcpy((HB_VOID *)ptx->ptr, (HB_VOID *)virt_addr, LEN_ADDR_ISP);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ptx->crc16 = crc16(0xffff, ptx->ptr, LEN_ADDR_ISP);
	ptx->len = LEN_ADDR_ISP;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	(void)isp_hb_mem_free((uint64_t)virt_addr);
	return HB_SUCCESS;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get current isp,2a, calibration version; 获取当前系统的ISP版本，ISP算法版本和较准参数版本
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[out] char* isp_ver: isp version; isp系统软件版本
 * @param[out] char* algo_ver: isp 2a version; 2a算法版本
 * @param[out] char* calib_ver: isp calibration version; tuning参数的版本号，尺寸必须大于100byte
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_get_version(hbn_vnode_handle_t vnode_fd, char *isp_ver, char *algo_ver, char *calib_ver)
{
	int32_t ret = 0;
	int32_t ret1 = 0;
	int32_t fd;
	int32_t size;
	char version[100];
	char *t_char_version = NULL;
	char *t_char_algo = NULL;
	vnode_entity_t *vnode;
	vpf_ext_ctrl_t ext_data;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("%s vnode is null\n", __func__);
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	if (vnode->vflow != NULL)
		vpf_dbg("[hw%d][flow%d]hb_isp_get_version.", vnode->hw_id, vnode->vflow->flow_id);
	else
		vpf_dbg("[hw%d][ctx%d]hb_isp_get_version.", vnode->hw_id, vnode->ctx_id);

	if ((NULL == isp_ver) || (NULL ==algo_ver) || (NULL == calib_ver)) {
		vpf_err("Input version ptr is null.");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
	} else {
		t_char_version = strncpy(isp_ver, LIB_VERSION, sizeof(LIB_VERSION) > 100u ? 100u : sizeof(LIB_VERSION));

		fd = open("/sys/class/vps/isp0_src/v3a", O_RDONLY);
		if (fd < 0) {
			if (vnode->vflow != NULL)
				vpf_err("[hw%d][flow%d]Open v3a failed", vnode->hw_id, vnode->vflow->flow_id);
			else
				vpf_err("[hw%d][ctx%d]Open v3a failed", vnode->hw_id, vnode->ctx_id);
			return -HBN_STATUS_ISP_SYSFS_OPEN_FAIL;
		}
		size = (int32_t)read(fd, version, sizeof(version));
		if (size > 1) {
			t_char_algo = strncpy(algo_ver, version, (uint64_t)((uint64_t)size - 1u));
		} else {
			if (vnode->vflow != NULL)
				vpf_err("[hw%d][flow%d]Get v3a size = %d\n", vnode->hw_id, vnode->vflow->flow_id, size);
			else
				vpf_err("[hw%d][ctx_id%d]Get v3a size = %d\n", vnode->hw_id, vnode->ctx_id, size);
			ret1 = -HBN_STATUS_ISP_SYSFS_OPEN_FAIL;
		}
		if (vnode->vflow != NULL)
			vpf_dbg("[hw%d][flow%d]t_char_version = %px, t_char_algo %px.", vnode->hw_id, vnode->vflow->flow_id,
				t_char_version, t_char_algo);
		else
			vpf_dbg("[hw%d][ctx_id%d]t_char_version = %px, t_char_algo %px.", vnode->hw_id, vnode->ctx_id,
				t_char_version, t_char_algo);

		ext_data.id = (uint32_t)supply_id_get_calib_ver;
		ext_data.arg = calib_ver;
#ifdef __QNX__
		ext_data.data_size = 100;
#endif

		ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
		if (ret < 0) {
			ret = -HBN_STATUS_ISP_GET_CONTROL_FAIL;
			if (vnode->vflow != NULL)
				vpf_err("[hw%d][flow%d]hbn_vnode_get_ctrl fail.\n", vnode->hw_id, vnode->vflow->flow_id);
			else
				vpf_err("[hw%d][ctx_id%d]hbn_vnode_get_ctrl fail.\n", vnode->hw_id, vnode->ctx_id);
			close(fd);
			return ret;
		}

		if (vnode->vflow != NULL)
			vpf_dbg("[hw%d][flow%d]hb_isp_get_version calib_ver = %px.", vnode->hw_id, vnode->vflow->flow_id,
				calib_ver);
		else
			vpf_dbg("[hw%d][ctx_id%d]hb_isp_get_version calib_ver = %px.", vnode->hw_id, vnode->ctx_id,
				calib_ver);
		ret = close(fd);
	}
	return ((ret1 == 0) ? ret : ret1);
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief set 2a manual on/off; 设置算法manual模式的是否状态
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] isp_algo_type_e algo_type: algo type,ae or awb; 设置手动控制算法的类型：range:[0,1], default：0
 * @param[in] HB_BOOL bRun: bRun bool value; bRun算法运行与否：range：[0, 1]，default：0
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_isp_set_algo(hbn_vnode_handle_t vnode_fd, isp_algo_type_e algo_type, opt_mode_e opt_mode)
{
	int32_t ret;

	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;
	isp_aglo_info_t algo_info = { 0 };

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null, vnode = %px \n", vnode);
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	algo_info.algo_type = algo_type;
	algo_info.opt_mode = opt_mode;

	ext_data.id = (uint32_t)supply_id_set_algo;
	ext_data.arg = &algo_info;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_aglo_info_t);
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (HB_SUCCESS != ret) {
		ret = -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get 2a manual on/off status; 获取算法manual模式的是否状态
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[out] isp_algo_type_e algo_type: algo type,ae or awb; 设置手动控制算法的类型：range:[0,1], default：0
 * @param[out] HB_BOOL bRun: bRun bool value; bRun算法运行与否：range：[0, 1]，default：0
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_isp_get_algo(hbn_vnode_handle_t vnode_fd, isp_algo_type_e algo_type, opt_mode_e *opt_mode)
{
	int32_t ret;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;
	isp_aglo_info_t algo_info = { 0 };

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	algo_info.algo_type = algo_type;

	ext_data.id = (uint32_t)supply_id_get_algo;
	ext_data.arg = &algo_info;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_aglo_info_t);
#endif

	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret < 0) {
		ret = -HBN_STATUS_ISP_GET_CONTROL_FAIL;
		return ret;
	}
	*opt_mode = algo_info.opt_mode;

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief control isp modual bypass or not; 提供设置ISP子模块bypass与否的接口
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] isp_module_ctrl_u *mod_ctrl: isp mod ctrl; 设置ISP内部模块运行与否状态
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_isp_set_module_control(hbn_vnode_handle_t vnode_fd, isp_module_ctrl_u *mod_ctrl)
{
	int32_t ret;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)mod_ctrl);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ext_data.id = (uint32_t)supply_id_set_module_control;
	ext_data.arg = mod_ctrl;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_module_ctrl_u);
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (HB_SUCCESS != ret) {
		ret = -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get isp modual bypass status; 获取设置ISP子模块bypass与否状态的接口
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[out] isp_module_ctrl_u *mod_ctrl: isp mod ctrl; 获取设置ISP内部模块运行与否状态
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_isp_get_module_control(hbn_vnode_handle_t vnode_fd, isp_module_ctrl_u *mod_ctrl)
{
	int32_t ret;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)mod_ctrl);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ext_data.id = (uint32_t)supply_id_get_module_control;
	ext_data.arg = mod_ctrl;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_module_ctrl_u);
#endif
	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret < 0) {
		ret = -HBN_STATUS_ISP_GET_CONTROL_FAIL;
		return ret;
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get ae statistics; 获取当前通路的ae统计数据
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] int32_t time_out: timeout value; 接口超时时间; range：[0, 2147483647], default:3000
 * @param[out] isp_statistics_t *ae_statistics: ae statistics; ae统计数据
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
int32_t hbn_isp_get_ae_statistics(hbn_vnode_handle_t vnode_fd, isp_statistics_t *ae_statistics, int32_t time_out)
{
	int32_t ret;
	isp_ae_time_statistics_t ae_time_statistics;
	isp_ae_time_statistics_t *ae_stat_fd;
	hb_mem_common_buf_t hb_mem = { 0 };
	hb_mem_common_buf_t hb_mem_need = { 0 };
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;
	isp_stat_fd_t *p_stat_fd;
	isp_attr_t isp_attr = {0};
	uint32_t buf_num = 0u;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)ae_statistics);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	p_stat_fd = get_isp_stat_fd(vnode);
	if (p_stat_fd == NULL) {
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ae_time_statistics.time_out = time_out;
	ext_data.id = (uint32_t)supply_id_get_ae_statistics;
	ext_data.arg = &ae_time_statistics;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_ae_time_statistics_t);
#endif

	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret != HB_SUCCESS) {
		ret = -HBN_STATUS_ISP_GET_CONTROL_FAIL;
		vpf_err("[hw%d][ctx_id%d]isp get ae stat failed!\n", vnode->hw_id, vnode->ctx_id);
		return ret;
	}

	if ((ae_time_statistics.stat_info.phy_addr != 0ul) &&
	    (ae_time_statistics.stat_info.virt_addr != NULL)) {
		ae_statistics->buf_idx = ae_time_statistics.stat_info.buf_idx;
		ae_stat_fd = &p_stat_fd->ae_stat_fd;
		if (ae_stat_fd->ion_share_id != ae_time_statistics.ion_share_id) {
			if (ae_stat_fd->ion_share_id != 0) {
				vpf_warn("[hw%d][ctx_id%d] Unexpected (old:%d new:%d)\n", vnode->hw_id, vnode->ctx_id,
						ae_stat_fd->ion_share_id, ae_time_statistics.ion_share_id);

				//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
				ret = isp_hb_mem_free((uint64_t)ae_stat_fd->stat_info.virt_addr);
				if (ret < 0) {
					hbn_isp_release_ae_statistics(vnode_fd, ae_statistics);
					vpf_err("[hw%d][ctx_id%d] ae buf%d share_id %d, addr %p free failed\n",
							vnode->hw_id, vnode->ctx_id, ae_statistics->buf_idx,
							ae_stat_fd->ion_share_id, ae_stat_fd->stat_info.virt_addr);
					return ret;
				}
				memset(ae_stat_fd, 0, sizeof(*ae_stat_fd));
			}
			ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
			if (ret != 0) {
				hbn_isp_release_ae_statistics(vnode_fd, ae_statistics);
				vpf_err("[hw%d][ctx_id%d] ae get attr failed\n", vnode->hw_id, vnode->ctx_id);
				return ret;
			}

			buf_num = isp_attr.isp_sw_ctrl.ae_stat_buf_en >> 16u;
			hb_mem.share_id = ae_time_statistics.ion_share_id;
			hb_mem.phys_addr = ae_time_statistics.stat_info.phy_addr - ae_statistics->buf_idx * (uint64_t)HISTOGRAM_BUFFER_SIZE_BYTES;
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			hb_mem.size = (uint64_t)((uint32_t)HISTOGRAM_BUFFER_SIZE_BYTES * buf_num);
			hb_mem.flags = (int64_t)((uint32_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint32_t)HB_MEM_USAGE_CPU_WRITE_OFTEN);
			ret = isp_hb_mem_import(&hb_mem, &hb_mem_need);
			if (ret < 0) {
				if (vnode->vflow != NULL)
					vpf_err("[hw%d][flow%d]import_com_buf phys_addr %lx failed ret%d", vnode->hw_id,
						vnode->vflow->flow_id, hb_mem.phys_addr, ret);
				else
					vpf_err("[hw%d][ctx_id%d]import_com_buf phys_addr %lx failed ret%d", vnode->hw_id,
						vnode->ctx_id, hb_mem.phys_addr, ret);
				hbn_isp_release_ae_statistics(vnode_fd, ae_statistics);
				return ret;
			}
			ae_stat_fd->ion_share_id = hb_mem_need.share_id;
			ae_stat_fd->stat_info.virt_addr = hb_mem_need.virt_addr;
			ae_stat_fd->stat_info.phy_addr = hb_mem_need.phys_addr;
		}

		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		vpf_dbg("[hw%d][ctx_id%d] %s buf%d:%d share_id %d, phy 0x%lx virt %p\n",
			vnode->hw_id, vnode->ctx_id, hb_mem.flags ? "Import" : "Find", buf_num, ae_statistics->buf_idx,
			ae_stat_fd->ion_share_id, ae_stat_fd->stat_info.phy_addr, ae_stat_fd->stat_info.virt_addr);
	} else {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]get_ae_statistics:the address is error!\n", vnode->hw_id, vnode->vflow->flow_id);
		else
			vpf_err("[hw%d][ctx_id%d]get_ae_statistics:the address is error!\n", vnode->hw_id, vnode->ctx_id);

		return HB_FAILURE;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ae_statistics->data = ae_stat_fd->stat_info.virt_addr + ae_statistics->buf_idx * HISTOGRAM_BUFFER_SIZE_BYTES;
	ae_statistics->len = (uint32_t)HISTOGRAM_BUFFER_SIZE_BYTES;
	ae_statistics->frame_id = ae_time_statistics.stat_info.frame_id;
	ae_statistics->timestamp = ae_time_statistics.stat_info.timestamp;

	if (vnode->vflow != NULL)
		vpf_dbg("[hw%d][flow%d]ae_statistics->data = %p, ae_statistics->len = %d!\n", vnode->hw_id, vnode->vflow->flow_id,
			ae_statistics->data, ae_statistics->len);
	else
		vpf_dbg("[hw%d][ctx_id%d]ae_statistics->data = %p, ae_statistics->len = %d!\n", vnode->hw_id, vnode->ctx_id,
			ae_statistics->data, ae_statistics->len);

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief relese ae statistics; 释放已获取的当前通路的ae统计数据
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] isp_statistics_t *ae_statistics: ae statistics; ae统计数据
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_release_ae_statistics(hbn_vnode_handle_t vnode_fd, isp_statistics_t *ae_statistics)
{
	int32_t ret;
	isp_ae_time_statistics_t ae_time_statistics;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)ae_statistics);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ae_time_statistics.stat_info.buf_idx = ae_statistics->buf_idx;
	ext_data.id = (uint32_t)supply_id_release_ae_statistics;
	ext_data.arg = &ae_time_statistics;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_ae_time_statistics_t);
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (HB_SUCCESS != ret) {
		ret = -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get awb statistics; 获取当前通路的awb统计数据
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] int32_t time_out: timeout value; 接口超时时间; range：[0, 2147483647], default:3000
 * @param[out] isp_statistics_t *awb_statistics: awb statistics; awb统计数据
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
int32_t hbn_isp_get_awb_statistics(hbn_vnode_handle_t vnode_fd, isp_statistics_t *awb_statistics, int32_t time_out)
{
	int32_t ret;
	isp_awb_time_statistics_t awb_time_statistics;
	isp_awb_time_statistics_t *awb_stat_fd;
	hb_mem_common_buf_t hb_mem = { 0 };
	hb_mem_common_buf_t hb_mem_need = { 0 };
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;
	uint32_t path_info;
	isp_stat_fd_t *p_stat_fd;
	isp_attr_t isp_attr = {0};
	uint32_t buf_num = 0u;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("%s vnode is null, vnode_fd = %ld\n", __func__, vnode_fd);
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	if (vnode->vflow != NULL)
		path_info = vnode->vflow->flow_id;
	else
		path_info = (uint32_t)vnode->ctx_id;

	ret = isp_check_pointer((const HB_VOID *)awb_statistics);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	p_stat_fd = get_isp_stat_fd(vnode);
	if (p_stat_fd == NULL) {
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}
	awb_time_statistics.time_out = time_out;

	ext_data.id = (uint32_t)supply_id_get_awb_statistics;
	ext_data.arg = &awb_time_statistics;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_awb_time_statistics_t);
#endif

	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret != HB_SUCCESS) {
		vpf_err("[hw%d][ctx_id%d]isp get awb stat failed\n", vnode->hw_id, vnode->ctx_id);
		ret = -HBN_STATUS_ISP_GET_CONTROL_FAIL;
		return ret;
	}

	if ((awb_time_statistics.stat_info.phy_addr != 0uL) &&
	    (awb_time_statistics.stat_info.virt_addr != NULL)) {
		awb_statistics->buf_idx = awb_time_statistics.stat_info.buf_idx;
		awb_stat_fd = &p_stat_fd->awb_stat_fd;
		if (awb_stat_fd->ion_share_id != awb_time_statistics.ion_share_id) {
			if (awb_stat_fd->ion_share_id != 0) {
				vpf_warn("[hw%d][ctx_id%d] Unexpected (old:%d new:%d)\n", vnode->hw_id, vnode->ctx_id,
						awb_stat_fd->ion_share_id, awb_time_statistics.ion_share_id);

				//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
				ret = isp_hb_mem_free((uint64_t)awb_stat_fd->stat_info.virt_addr);
				if (ret < 0) {
					hbn_isp_release_awb_statistics(vnode_fd, awb_statistics);
					vpf_err("[hw%d][ctx_id%d] awb buf%d share_id %d, addr %p free failed\n",
							vnode->hw_id, vnode->ctx_id, awb_statistics->buf_idx,
							awb_stat_fd->ion_share_id, awb_stat_fd->stat_info.virt_addr);
					return ret;
				}
				memset(awb_stat_fd, 0, sizeof(*awb_stat_fd));
			}
			ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
			if (ret != 0) {
				hbn_isp_release_awb_statistics(vnode_fd, awb_statistics);
				vpf_err("[hw%d][ctx_id%d] awb get attr failed\n", vnode->hw_id, vnode->ctx_id);
				return ret;
			}

			buf_num = isp_attr.isp_sw_ctrl.awb_stat_buf_en >> 16u;
			hb_mem.share_id = awb_time_statistics.ion_share_id;
			hb_mem.phys_addr = awb_time_statistics.stat_info.phy_addr - awb_statistics->buf_idx * (uint64_t)AWB_BUFFER_SIZE_BYTES;
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			hb_mem.size = (uint64_t)((uint32_t)AWB_BUFFER_SIZE_BYTES * buf_num);
			hb_mem.flags = (int64_t)((uint32_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint32_t)HB_MEM_USAGE_CPU_WRITE_OFTEN);
			ret = isp_hb_mem_import(&hb_mem, &hb_mem_need);
			if (ret < 0) {
				vpf_err("[hw%d][path_info%d]import_com_buf phys_addr %lx failed ret%d", vnode->hw_id,
					path_info, hb_mem.phys_addr, ret);
				hbn_isp_release_awb_statistics(vnode_fd, awb_statistics);
				return ret;
			}
			awb_stat_fd->ion_share_id = hb_mem_need.share_id;
			awb_stat_fd->stat_info.virt_addr = hb_mem_need.virt_addr;
			awb_stat_fd->stat_info.phy_addr = hb_mem_need.phys_addr;
		}

		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		vpf_dbg("[hw%d][ctx_id%d] %s buf%d:%d share_id %d, phy 0x%lx virt %p\n",
			vnode->hw_id, vnode->ctx_id, hb_mem.flags ? "Import" : "Find", buf_num, awb_statistics->buf_idx,
			awb_stat_fd->ion_share_id, awb_stat_fd->stat_info.phy_addr, awb_stat_fd->stat_info.virt_addr);
	} else {
		vpf_err("[hw%d][path_info%d]get_awb_statistics:the address is error!\n", vnode->hw_id,
			path_info);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	awb_statistics->data = awb_stat_fd->stat_info.virt_addr + awb_statistics->buf_idx * (uint32_t)AWB_BUFFER_SIZE_BYTES;
	awb_statistics->len = (uint32_t)AWB_BUFFER_SIZE_BYTES;
	awb_statistics->frame_id =awb_time_statistics.stat_info.frame_id;
	awb_statistics->timestamp = awb_time_statistics.stat_info.timestamp;
	vpf_dbg("[hw%d][path_info%d]awb_statistics:frame_id = %d,bufindex = %d!\n", vnode->hw_id, path_info,
		awb_statistics->frame_id, awb_statistics->buf_idx);

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief release awb statistics; 释放已获取的当前通路的awb统计数据
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[out] isp_statistics_t *awb_statistics: awb statistics; awb统计数据
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_release_awb_statistics(hbn_vnode_handle_t vnode_fd, isp_statistics_t *awb_statistics)
{
	int32_t ret;
	isp_awb_time_statistics_t awb_time_statistics;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)awb_statistics);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	awb_time_statistics.stat_info.buf_idx = awb_statistics->buf_idx;
	ext_data.id = (uint32_t)supply_id_release_awb_statistics;
	ext_data.arg = &awb_time_statistics;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_awb_time_statistics_t);
#endif

	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (HB_SUCCESS != ret) {
		ret = -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief set isp command with api and value; 动态设置ISP cmd的对应的参数
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] isp_cmd_api_t *cmd_api: isp cmd api and data vale; 对应isp提供的cmd的id值和对应的参数
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_isp_command(hbn_vnode_handle_t vnode_fd, isp_cmd_api_t *cmd_api)
{
	int32_t ret;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)cmd_api);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ext_data.id = (uint32_t)supply_id_command;
	ext_data.arg = cmd_api;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_cmd_api_t);
	ext_data.need_return = 1;
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (HB_SUCCESS != ret) {
		ret = -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief set isp context value; 动态设置isp ctx数据
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] const isp_context_t *ptx: store context data point; isp ctx数据对应的地址，需外部提前申请好
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_set_context(hbn_vnode_handle_t vnode_fd, const isp_context_t *ptx)
{
	int32_t ret;
	isp_context_info_t isp_context_info;
	void *virt_addr;
	uint16_t crc16_calc = 0;
	hb_mem_common_buf_t hb_mem = { 0 };
	hb_mem_common_buf_t hb_mem_need = { 0 };
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = inter_set_context_check_pointer(ptx);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	crc16_calc = crc16(0xffff, ptx->ptr, LEN_ADDR_ISP);
	if (crc16_calc != ptx->crc16) {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]the ptx->crc16 = %d is not match crc16_calc = %d!\n", vnode->hw_id,
				vnode->vflow->flow_id, ptx->crc16, crc16_calc);
		else
			vpf_err("[hw%d][ctx_id%d]the ptx->crc16 = %d is not match crc16_calc = %d!\n", vnode->hw_id,
				vnode->ctx_id, ptx->crc16, crc16_calc);

		return -HBN_STATUS_ERR_UNKNOW;
	}

	ext_data.id = (uint32_t)supply_id_get_cdma_base;
	ext_data.arg = &isp_context_info;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_context_info_t);
#endif

	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret != HB_SUCCESS) {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]isp get context nocache failed!\n", vnode->hw_id, vnode->vflow->flow_id);
		else
			vpf_err("[hw%d][ctx_id%d]isp get context nocache failed!\n", vnode->hw_id, vnode->ctx_id);
		ret = -HBN_STATUS_ISP_GET_CONTROL_FAIL;
		return ret;
	}

	if (0u == isp_context_info.isp_base) {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]isp_base = 0x%lx, is null!\n", vnode->hw_id, vnode->vflow->flow_id,
			isp_context_info.isp_base);
		else
			vpf_err("[hw%d][ctx_id%d]isp_base = 0x%lx, is null!\n", vnode->hw_id, vnode->ctx_id,
			isp_context_info.isp_base);

		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	hb_mem.share_id = isp_context_info.ion_share_id;
	hb_mem.phys_addr = isp_context_info.isp_base;
	hb_mem.size = (uint64_t)LEN_ADDR_ISP;
	hb_mem.flags = (int64_t)((uint32_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint32_t)HB_MEM_USAGE_CPU_WRITE_OFTEN);
	ret = isp_hb_mem_import(&hb_mem, &hb_mem_need);
	if (ret < 0) {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]import_com_buf phys_addr %lx failed ret%d", vnode->hw_id, vnode->vflow->flow_id,
			hb_mem.phys_addr, ret);
		else
			vpf_err("[hw%d][ctx_id%d]import_com_buf phys_addr %lx failed ret%d", vnode->hw_id, vnode->ctx_id,
			hb_mem.phys_addr, ret);
		return ret;
	}
	virt_addr = hb_mem_need.virt_addr;

	(HB_VOID) memcpy((HB_VOID *)virt_addr, ptx->ptr, ptx->len);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	(void)isp_hb_mem_free((uint64_t)virt_addr);

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get isp context value; 动态获取isp ctx数据
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[out] const isp_context_t *ptx: store context data point; isp ctx数据对应的地址，需外部提前申请好
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_isp_get_context(hbn_vnode_handle_t vnode_fd, isp_context_t *ptx)
{
	int32_t ret;
	isp_context_info_t isp_context_info;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)ptx);
	if (HB_SUCCESS != ret) {
		vpf_err("ptx is null\n");
		return ret;
	}

	isp_context_info.isp_context.frame_id = ptx->frame_id;

	ext_data.id = (uint32_t)supply_id_get_context;
	ext_data.arg = &isp_context_info;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_context_info_t);
#endif
	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret != HB_SUCCESS) {
		ret = -HBN_STATUS_ISP_GET_CONTROL_FAIL;
		return ret;
	}

	ret = filled_isp_context_hbmem(&isp_context_info, ptx);
	if (ret != HB_SUCCESS) {
		vpf_dbg("[hw%d]filled_isp_context, is error !\n", vnode->hw_id);
		return ret;
	}

	ext_data.id = (uint32_t)supply_id_free_context;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_context_info_t);
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (HB_SUCCESS != ret) {
		ret = -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}
	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief set isp ae info value; 设置isp ae相关参数
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] ae_info_t *ae_info:ae info value; ae info参数
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_isp_set_ae_info(hbn_vnode_handle_t vnode_fd, ae_info_t *ae_info)
{
	int32_t ret;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)ae_info);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ext_data.id = (uint32_t)supply_id_set_exposure;
	ext_data.arg = ae_info;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(ae_info_t);
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (HB_SUCCESS != ret) {
		ret = -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get isp ae info value; 获取isp ae相关参数
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[out] ae_info_t *ae_info:ae info value; ae info参数
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_isp_get_ae_info(hbn_vnode_handle_t vnode_fd, ae_info_t *ae_info)
{
	int32_t ret;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)ae_info);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ext_data.id = (uint32_t)supply_id_get_exposure;
	ext_data.arg = ae_info;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(ae_info_t);
#endif

	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret != HB_SUCCESS) {
		ret = -HBN_STATUS_ISP_GET_CONTROL_FAIL;
		return ret;
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief set isp awb info value; 设置isp awb相关参数
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] awb_info_t *awb_info: awb info value; awb参数
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_isp_set_awb_info(hbn_vnode_handle_t vnode_fd, awb_info_t *awb_info)
{
	int32_t ret;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)awb_info);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ext_data.id = (uint32_t)supply_id_set_wb;
	ext_data.arg = awb_info;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(awb_info_t);
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (HB_SUCCESS != ret) {
		ret = -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get isp awb info value; 获取isp awb相关参数
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[out] awb_info_t *awb_info: awb info value; awb参数
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_isp_get_awb_info(hbn_vnode_handle_t vnode_fd, awb_info_t *awb_info)
{
	int32_t ret;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)awb_info);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ext_data.id = (uint32_t)supply_id_get_wb;
	ext_data.arg = awb_info;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(awb_info_t);
#endif

	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret != HB_SUCCESS) {
		ret = -HBN_STATUS_ISP_GET_CONTROL_FAIL;
		return ret;
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get ae 5bin statustics value; 获取ae 5bin统计数据
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[out] isp_ae5bin_stats_t *isp_ae5bin_stats: ae 5bin statistics value; ae5bin统计数据
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
int32_t hbn_isp_get_ae5bin_statistics(hbn_vnode_handle_t vnode_fd, isp_statistics_t *isp_ae5bin_stats, int32_t time_out)
{
	int32_t ret;
	isp_ae5bin_time_statistics_t ae5bin_time_statistics;
	isp_ae5bin_time_statistics_t *ae5bin_stat_fd;
	hb_mem_common_buf_t hb_mem = { 0 };
	hb_mem_common_buf_t hb_mem_need = { 0 };
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;
	isp_stat_fd_t *p_stat_fd;
	isp_attr_t isp_attr = {0};
	uint32_t buf_num = 0u;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)isp_ae5bin_stats);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	p_stat_fd = get_isp_stat_fd(vnode);
	if (p_stat_fd == NULL) {
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ae5bin_time_statistics.time_out = time_out;
	ext_data.id = (uint32_t)supply_id_get_ae5bin_statistics;
	ext_data.arg = &ae5bin_time_statistics;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_ae5bin_time_statistics_t);
#endif
	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret != HB_SUCCESS) {
		ret = -HBN_STATUS_ISP_GET_CONTROL_FAIL;
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]isp get ae5bin info failed!\n", vnode->hw_id, vnode->vflow->flow_id);
		else
			vpf_err("[hw%d][ctx_id%d]isp get ae5bin info failed!\n", vnode->hw_id, vnode->ctx_id);
		return ret;
	}

	if ((ae5bin_time_statistics.stat_info.phy_addr != 0ul) &&
	    (ae5bin_time_statistics.stat_info.virt_addr != NULL)) {
		isp_ae5bin_stats->buf_idx = ae5bin_time_statistics.stat_info.buf_idx;
		ae5bin_stat_fd = &p_stat_fd->ae5bin_stat_fd;
		if (ae5bin_stat_fd->ion_share_id != ae5bin_time_statistics.ion_share_id) {
			if (ae5bin_stat_fd->ion_share_id != 0) {
				vpf_warn("[hw%d][ctx_id%d] Unexpected (old:%d new:%d)\n", vnode->hw_id, vnode->ctx_id,
						ae5bin_stat_fd->ion_share_id, ae5bin_time_statistics.ion_share_id);

				//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
				ret = isp_hb_mem_free((uint64_t)ae5bin_stat_fd->stat_info.virt_addr);
				if (ret < 0) {
					hbn_isp_release_ae5bin_statistics(vnode_fd, isp_ae5bin_stats);
					vpf_err("[hw%d][ctx_id%d] ae5bin buf%d share_id %d, addr %p free failed\n",
							vnode->hw_id, vnode->ctx_id, isp_ae5bin_stats->buf_idx,
							ae5bin_stat_fd->ion_share_id, ae5bin_stat_fd->stat_info.virt_addr);
					return ret;
				}
				memset(ae5bin_stat_fd, 0, sizeof(*ae5bin_stat_fd));
			}
			ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
			if (ret != 0) {
				hbn_isp_release_ae5bin_statistics(vnode_fd, isp_ae5bin_stats);
				vpf_err("[hw%d][ctx_id%d] ae5bin get attr failed\n", vnode->hw_id, vnode->ctx_id);
				return ret;
			}

			buf_num = isp_attr.isp_sw_ctrl.ae5bin_stat_buf_en >> 16u;
			hb_mem.share_id = ae5bin_time_statistics.ion_share_id;
			hb_mem.phys_addr = ae5bin_time_statistics.stat_info.phy_addr - isp_ae5bin_stats->buf_idx * (uint64_t)ISP_AE_5BIN_LEN;
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			hb_mem.size = (uint64_t)((uint32_t)ISP_AE_5BIN_LEN * buf_num);
			hb_mem.flags = (int64_t)((uint32_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint32_t)HB_MEM_USAGE_CPU_WRITE_OFTEN);
			ret = isp_hb_mem_import(&hb_mem, &hb_mem_need);
			if (ret < 0) {
				if (vnode->vflow != NULL)
					vpf_err("[hw%d][flow%d]import_com_buf phys_addr %lx failed ret%d", vnode->hw_id,
						vnode->vflow->flow_id, hb_mem.phys_addr, ret);
				else
					vpf_err("[hw%d][ctx_id%d]import_com_buf phys_addr %lx failed ret%d", vnode->hw_id,
						vnode->ctx_id, hb_mem.phys_addr, ret);
				hbn_isp_release_ae5bin_statistics(vnode_fd, isp_ae5bin_stats);
				return ret;
			}
			ae5bin_stat_fd->ion_share_id = hb_mem_need.share_id;
			ae5bin_stat_fd->stat_info.virt_addr = hb_mem_need.virt_addr;
			ae5bin_stat_fd->stat_info.phy_addr = hb_mem_need.phys_addr;
		}

		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		vpf_dbg("[hw%d][ctx_id%d] %s buf%d:%d share_id %d, phy 0x%lx virt %p\n",
			vnode->hw_id, vnode->ctx_id, hb_mem.flags ? "Import" : "Find", buf_num, isp_ae5bin_stats->buf_idx,
			ae5bin_stat_fd->ion_share_id, ae5bin_stat_fd->stat_info.phy_addr, ae5bin_stat_fd->stat_info.virt_addr);
	} else {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]get_ae5bin stats:the address is error!\n", vnode->hw_id, vnode->vflow->flow_id);
		else
			vpf_err("[hw%d][ctx_id%d]get_ae5bin stats:the address is error!\n", vnode->hw_id, vnode->ctx_id);
		return HB_FAILURE;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	isp_ae5bin_stats->data = ae5bin_stat_fd->stat_info.virt_addr + isp_ae5bin_stats->buf_idx * ISP_AE_5BIN_LEN;
	isp_ae5bin_stats->len = (uint32_t)ISP_AE_5BIN_LEN;
	isp_ae5bin_stats->frame_id = ae5bin_time_statistics.stat_info.frame_id;
	isp_ae5bin_stats->timestamp = ae5bin_time_statistics.stat_info.timestamp;

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief relese ae statistics; 释放已获取的当前通路的ae统计数据
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] isp_statistics_t *ae_statistics: ae statistics; ae统计数据
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_release_ae5bin_statistics(hbn_vnode_handle_t vnode_fd, isp_statistics_t *isp_ae5bin_stats)
{
	int32_t ret;
	isp_ae5bin_time_statistics_t ae5bin_time_statistics;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)isp_ae5bin_stats);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ae5bin_time_statistics.stat_info.buf_idx = isp_ae5bin_stats->buf_idx;
	ext_data.id = (uint32_t)supply_id_release_ae5bin_statistics;
	ext_data.arg = &ae5bin_time_statistics;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_ae5bin_time_statistics_t);
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (HB_SUCCESS != ret) {
		ret = -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}

	return ret;
}


/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get isp 2a info value; 获取isp 2a相关参数信息
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] int32_t time_out: timeout value; 接口超时时间; range：[0, 2147483647], default:3000
 * @param[out] isp_info_t *isp_info: isp 2a info; isp 2a统计数据信息
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_get_2a_info(hbn_vnode_handle_t vnode_fd, isp_info_t *isp_info, int time_out)
{
	int32_t ret;
	isp_statistics_t ae_statistics = {0};
	isp_statistics_t awb_statistics = {0};
	isp_statistics_t hbn_isp_ae5bin = {0};
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)isp_info);
	if (HB_SUCCESS != ret) {
		vpf_err("vnode isp_info is null\n");
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)isp_info->isp_context.ptr);
	if (HB_SUCCESS != ret) {
		vpf_err("vnode isp_info context ptr is null\n");
		return ret;
	}


	ret = isp_check_pointer((const HB_VOID *)isp_info->ae_ptr);
	if (HB_SUCCESS != ret) {
		vpf_err("vnode isp_info ae_ptr ptr is null\n");
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)isp_info->awb_ptr);
	if (HB_SUCCESS != ret) {
		vpf_err("vnode isp_info awb_ptr ptr is null\n");
		return ret;
	}

	ret = isp_check_pointer((const HB_VOID *)isp_info->ae_5bin_ptr);
	if (HB_SUCCESS != ret) {
		vpf_err("vnode isp_info ae_5bin_ptr ptr is null\n");
		return ret;
	}

	ret = hbn_isp_get_context(vnode_fd, &(isp_info->isp_context));
	if (HB_SUCCESS != ret) {
		return HB_FAILURE;
	}

	isp_info->frame_id = isp_info->isp_context.frame_id;
	isp_info->timestamp = isp_info->isp_context.timestamp;

	ret = hbn_isp_get_ae_info(vnode_fd, &(isp_info->ae_info));
	if (HB_SUCCESS != ret) {
		return HB_FAILURE;
	}

	ret = hbn_isp_get_awb_info(vnode_fd, &(isp_info->awb_info));
	if (HB_SUCCESS != ret) {
		return HB_FAILURE;
	}

	ret = hbn_isp_get_ae_statistics(vnode_fd, &ae_statistics, time_out);
	if (HB_SUCCESS != ret) {
		return HB_FAILURE;
	}
	memcpy(isp_info->ae_ptr, ae_statistics.data, ae_statistics.len);

	ret = hbn_isp_release_ae_statistics(vnode_fd, &ae_statistics);
	if (HB_SUCCESS != ret) {
		return HB_FAILURE;
	}

	ret = hbn_isp_get_awb_statistics(vnode_fd, &awb_statistics, time_out);
	if (HB_SUCCESS != ret) {
		return HB_FAILURE;
	}

	memcpy(isp_info->awb_ptr, awb_statistics.data, awb_statistics.len);

	ret = hbn_isp_release_awb_statistics(vnode_fd, &awb_statistics);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_get_ae5bin_statistics(vnode_fd, &hbn_isp_ae5bin, time_out);
	if (ret != HB_SUCCESS) {
		if (vnode->vflow != NULL)
			vpf_err("[flow%d]isp get ae5bin statistics failed!\n", vnode->vflow->flow_id);
		else
			vpf_err("[ctx_id%d]isp get ae5bin statistics failed!\n", vnode->ctx_id);
		return ret;
	}

	memcpy(isp_info->ae_5bin_ptr, hbn_isp_ae5bin.data, hbn_isp_ae5bin.len);

	ret = hbn_isp_release_ae5bin_statistics(vnode_fd, &hbn_isp_ae5bin);
	if (ret != HB_SUCCESS) {
		if (vnode->vflow != NULL)
			vpf_err("[flow%d]isp get ae5bin statistics failed!\n", vnode->vflow->flow_id);
		else
			vpf_err("[ctx_id%d]isp get ae5bin statistics failed!\n", vnode->ctx_id);
		return ret;
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief set histgram thresh info; 设置histgram区间门限信息
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] isp_hist_thresh_info_t *isp_hist_thresh_info: isp hist thresh info; isp hist分区门限参数：range: [0, 255], default: 0
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read hist_thresh_info
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_set_hist_thresh_info(hbn_vnode_handle_t vnode_fd, isp_hist_thresh_info_t *isp_hist_thresh_info)
{
	int ret = 0;
	isp_reg_t reg;
	uint16_t plist[4] = { 0 };
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;
	uint32_t path_info;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("%s vnode is null\n", __func__);
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	if (vnode->vflow != NULL)
		path_info = vnode->vflow->flow_id;
	else
		path_info = (uint32_t)vnode->ctx_id;

	if ( NULL==isp_hist_thresh_info) {
		vpf_err("[hw%d][path_info%d]isp_hist_thresh_info is null.\n", vnode->hw_id, path_info);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}
	plist[0] = isp_hist_thresh_info->hist_01 / AE5BIN_REGISTER_16MULTIPLE;
	plist[1] = isp_hist_thresh_info->hist_12 / AE5BIN_REGISTER_16MULTIPLE;
	plist[2] = isp_hist_thresh_info->hist_34 / AE5BIN_REGISTER_16MULTIPLE;
	plist[3] = isp_hist_thresh_info->hist_45 / AE5BIN_REGISTER_16MULTIPLE;

	if ( (0u== plist[0]) || (plist[0] >= plist[1]) || (plist[1] >= plist[2]) || (plist[2] >= plist[3]) ||
	    (plist[3] >= 256u)) {
		vpf_err("[hw%d][path_info%d]invalid isp_hist[0~3]:(%d,%d,%d,%d), must be isp_hist[n]/16 < isp_hist[n+1]/16.\n",
			vnode->hw_id, path_info, isp_hist_thresh_info->hist_01, isp_hist_thresh_info->hist_12,
			isp_hist_thresh_info->hist_34, isp_hist_thresh_info->hist_45);
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

	memcpy(&reg, &hist_thresh_info[0], sizeof(isp_reg_t));
	reg.value = plist[0];

	ext_data.id = (uint32_t)supply_id_write_reg;
	ext_data.arg = &reg;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_reg_t);
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (ret != 0) {
		vpf_err("[hw%d][path_info%d]isp thresh01 write reg fail %d.\n", vnode->hw_id, path_info, ret);
		return -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}

	memcpy(&reg, &hist_thresh_info[1], sizeof(isp_reg_t));
	reg.value = plist[1];

	ext_data.id = (uint32_t)supply_id_write_reg;
	ext_data.arg = &reg;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_reg_t);
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (ret != 0) {
		vpf_err("[hw%d][path_info%d]isp thresh12 write reg fail %d.\n", vnode->hw_id, path_info, ret);
		return -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}

	memcpy(&reg, &hist_thresh_info[2], sizeof(isp_reg_t));
	reg.value = plist[2];

	ext_data.id = (uint32_t)supply_id_write_reg;
	ext_data.arg = &reg;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_reg_t);
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (ret != 0) {
		vpf_err("[hw%d][path_info%d]isp thresh34 write reg fail %d.\n", vnode->hw_id, path_info, ret);
		return -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}

	memcpy(&reg, &hist_thresh_info[3], sizeof(isp_reg_t));
	reg.value = plist[3];

	ext_data.id = (uint32_t)supply_id_write_reg;
	ext_data.arg = &reg;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_reg_t);
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (ret != 0) {
		vpf_err("[hw%d][path_info%d]isp thresh45 write reg fail %d.\n", vnode->hw_id, path_info, ret);
		return -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get histgram thresh info; 获取histgram区间门限信息
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[out] isp_hist_thresh_info_t *isp_hist_thresh_info: isp hist thresh info; isp hist分区门限参数：range: [0, 255], default: 0
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read hist_thresh_info
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_get_hist_thresh_info(hbn_vnode_handle_t vnode_fd, isp_hist_thresh_info_t *isp_hist_thresh_info)
{
	int ret = 0;
	isp_reg_t reg;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;
	uint32_t flow_id;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("%s vnode is null\n", __func__);
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	if (vnode->vflow != NULL)
		flow_id = vnode->vflow->flow_id;
	else
		flow_id = (uint32_t)vnode->ctx_id;
	if (NULL == isp_hist_thresh_info) {
		vpf_err("[hw%d][flow%d]isp_hist_thresh_info is null.\n", vnode->hw_id, flow_id);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	memcpy(&reg, &hist_thresh_info[0], sizeof(isp_reg_t));

	ext_data.id = (uint32_t)supply_id_read_reg;
	ext_data.arg = &reg;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_reg_t);
#endif
	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret != HB_SUCCESS) {
		vpf_err("[hw%d][flow%d]isp thresh01 read reg fail %d.\n", vnode->hw_id, flow_id, ret);
		return -HBN_STATUS_ISP_GET_CONTROL_FAIL;
	}
	isp_hist_thresh_info->hist_01 = (uint16_t)((reg.value * AE5BIN_REGISTER_16MULTIPLE) & 0xfffu);

	memcpy(&reg, &hist_thresh_info[1], sizeof(isp_reg_t));

	ext_data.id = (uint32_t)supply_id_read_reg;
	ext_data.arg = &reg;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_reg_t);
#endif
	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret != HB_SUCCESS) {
		vpf_err("[hw%d][flow%d]isp thresh12 read reg fail %d.\n", vnode->hw_id, flow_id, ret);
		return -HBN_STATUS_ISP_GET_CONTROL_FAIL;
	}
	isp_hist_thresh_info->hist_12 = (uint16_t)((reg.value * AE5BIN_REGISTER_16MULTIPLE) & 0xfffu);

	memcpy(&reg, &hist_thresh_info[2], sizeof(isp_reg_t));

	ext_data.id = (uint32_t)supply_id_read_reg;
	ext_data.arg = &reg;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_reg_t);
#endif
	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret != HB_SUCCESS) {
		vpf_err("[hw%d][flow%d]isp thresh34 read reg fail %d.\n", vnode->hw_id, flow_id, ret);
		return -HBN_STATUS_ISP_GET_CONTROL_FAIL;
	}
	isp_hist_thresh_info->hist_34 = (uint16_t)((reg.value * AE5BIN_REGISTER_16MULTIPLE) & 0xfffu);

	memcpy(&reg, &hist_thresh_info[3], sizeof(isp_reg_t));

	ext_data.id = (uint32_t)supply_id_read_reg;
	ext_data.arg = &reg;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_reg_t);
#endif
	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret != HB_SUCCESS) {
		vpf_err("[hw%d][flow%d]isp thresh45 read reg fail %d.\n", vnode->hw_id, flow_id, ret);
		return -HBN_STATUS_ISP_GET_CONTROL_FAIL;
	}
	isp_hist_thresh_info->hist_45 = (uint16_t)((reg.value * AE5BIN_REGISTER_16MULTIPLE) & 0xfffu);

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get zone info value; 获取ae zone区域信息
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] isp_info_type_e type: isp zone type; isp统计信息的类型
 * @param[out] isp_zone_info_t *zoneinfo:isp zone inof; isp 统计区域范围信息: range: [0, 15], default: 0
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_get_zone_info(hbn_vnode_handle_t vnode_fd, isp_info_type_e type, isp_zone_info_t *zoneinfo)
{
	int ret = 0;
	isp_reg_t reg;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("%s vnode HBN_STATUS_ISP_INVALID_NULL_PTRnull\n", __func__);
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	if ( NULL == zoneinfo) {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]zoneinfo is null.\n", vnode->hw_id, vnode->vflow->flow_id);
		else
			vpf_err("[hw%d][ctx_id%d]zoneinfo is null.\n", vnode->hw_id, vnode->ctx_id);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	switch (type) {
	case ISP_AE_5BIN:
		memcpy(&reg, &zone_info[0], sizeof(isp_reg_t));
		break;
	case ISP_AWB:
		memcpy(&reg, &zone_info[1], sizeof(isp_reg_t));
		break;
	default:
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]type is invalid.", vnode->hw_id, vnode->vflow->flow_id);
		else
			vpf_err("[hw%d][ctx_id%d]type is invalid.", vnode->hw_id, vnode->ctx_id);
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

	ext_data.id = (uint32_t)supply_id_read_reg;
	ext_data.arg = &reg;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_reg_t);
#endif
	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret == HB_SUCCESS) {
		zoneinfo->h = (uint8_t)(reg.value & 0xffu); // 1111 0000 1111 & 0xff
		zoneinfo->v = (uint8_t)((reg.value >> 8) & 0xffu);
	}

	return ret;
}

//this is for control
/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief set calibration param;设置calibration 参数
 *
 * @param[in] const char *name: lut table name ; calibration lut table name参数
 * @param[out] uint32_t *id, id value ; calibration的id
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hbn_isp_calibration_to_id(const char *name, uint32_t *id)
{
	int32_t ret = -1;
	uint32_t i = 0;

	// get calibration lut id from calibration_name
	for (i = 0u; i < (uint32_t)(sizeof(calibration_value) / sizeof(struct calibration_data_s)); i++) {
		if (strcmp(name, calibration_value[i].name) == 0) {
			*id = calibration_value[i].id;
			ret = 0;
			break;
		}
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief set calibration param;设置calibration 参数
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] const char *name: lut table name ; calibration lut table name参数
 * @param[in] uint32_t param_type: param type ; 参数类型
 * @param[in] uint32_t param_size: param size ; 参数大小
 * @param[in] void *ptr: ptr data ; calibration lut数据指针
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_set_calibration_param(hbn_vnode_handle_t vnode_fd, const char *name, uint32_t param_type,
				      uint32_t param_size, void *ptr)
{
	int32_t ret;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;
	uint32_t id = 0;
#ifdef __linux__
	isp_calib_lut_t calib_api;
#elif defined(__QNX__)
	uint32_t data_width = 0;
	uint32_t data_len = 0;
	isp_calib_lut_t *calib_api;
#endif

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("%s vnode is null\n", __func__);
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	if ((ptr == NULL) || (name == NULL)) {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]Null Pointer!\n", vnode->hw_id, vnode->vflow->flow_id);
		else
			vpf_err("[hw%d][ctx_id%d]Null Pointer!\n", vnode->hw_id, vnode->ctx_id);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	ret = hbn_isp_calibration_to_id(name, &id);
	if (ret != HB_SUCCESS) {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]The calibration is not support!\n", vnode->hw_id, vnode->vflow->flow_id);
		else
			vpf_err("[hw%d][ctx_id%d]The calibration is not support!\n", vnode->hw_id, vnode->ctx_id);
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}
#ifdef __linux__
	calib_api.id = id;
	calib_api.dir = ISP_CMD_DIR_SET;
	// calibration lut data width is 1 byte(uint8_t)
	if (param_type == 1u) {
		calib_api.width = ISP_LUT_CHAR;
		calib_api.len = param_size;
		// calibration lut data width is 2 byte(uint16_t)
	} else if (param_type == 2u) {
		calib_api.width = ISP_LUT_SHORT;
		calib_api.len = param_size * 2u;
		// calibration lut data width is 4 byte(uint32_t)
	} else if (param_type == 4u) {
		calib_api.width = ISP_LUT_INT;
		calib_api.len = param_size * 4u;
	} else {
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

	calib_api.size = param_size;
	calib_api.ptr = ptr;

	ext_data.id = (uint32_t)supply_id_calibration_param;
	ext_data.arg = &calib_api;
#elif defined(__QNX__)
	// calibration lut data width is 1 byte(uint8_t)
	if (param_type == 1u) {
		data_width = (uint32_t)ISP_LUT_CHAR;
		data_len = param_size;
		// calibration lut data width is 2 byte(uint16_t)
	} else if (param_type == 2u) {
		data_width = (uint32_t)ISP_LUT_SHORT;
		data_len = param_size * 2u;;
		// calibration lut data width is 4 byte(uint32_t)
	} else if (param_type == 4u) {
		data_width = (uint32_t)ISP_LUT_INT;
		data_len = param_size * 4u;
	} else {
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	calib_api = malloc(sizeof(isp_calib_lut_t) + data_len);
	if (calib_api == NULL) {
		vpf_err("[hw%d][ctx_id%d]The set_calibration calib_api malloc buffer error!\n", vnode->hw_id, vnode->ctx_id);
		return -HBN_STATUS_NOMEM;
	}
	calib_api->id = id;
	calib_api->ptr = ptr;

	calib_api->dir = ISP_CMD_DIR_SET;
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	calib_api->width = (isp_calib_lut_type_e)data_width;
	calib_api->len = data_len;
	calib_api->size = param_size;

	memcpy((void*)calib_api->data, (void*)ptr, data_len);
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	ext_data.data_size = (int32_t)sizeof(isp_calib_lut_t) + (int32_t)data_len;

	ext_data.id = (uint32_t)supply_id_calibration_param;
	ext_data.arg = calib_api;
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (HB_SUCCESS != ret) {
		ret = -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}
#ifdef __QNX__
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(calib_api);
#endif
	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get calibration param; 获取calibration 参数
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] const char *name: lut table name ; calibration lut table name参数
 * @param[in] uint32_t param_type: param type ; 参数类型
 * @param[in] uint32_t param_size: param size ; 参数大小
 * @param[out] void *ptr: ptr data ; calibration lut数据指针
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_get_calibration_param(hbn_vnode_handle_t vnode_fd, const char *name, uint32_t param_type,
				      uint32_t param_size, void *ptr)
{
	int32_t ret;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;
	uint32_t id = 0;
#ifdef __linux__
	isp_calib_lut_t calib_api;
#elif defined(__QNX__)
	uint32_t data_width = 0;
	uint32_t data_len = 0;
	isp_calib_lut_t *calib_api;
#endif
	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("%s vnode is null\n", __func__);
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	if ((ptr == NULL) || (name == NULL)) {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]Null Pointer!\n", vnode->hw_id, vnode->vflow->flow_id);
		else
			vpf_err("[hw%d][ctx_id%d]Null Pointer!\n", vnode->hw_id, vnode->ctx_id);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	ret = hbn_isp_calibration_to_id(name, &id);
	if (ret != HB_SUCCESS) {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]The calibration is not support!\n", vnode->hw_id, vnode->vflow->flow_id);
		else
			vpf_err("[hw%d][ctx_id%d]The calibration is not support!\n", vnode->hw_id, vnode->ctx_id);
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}
#ifdef __linux__
	calib_api.id = id;
	calib_api.dir = ISP_CMD_DIR_GET;
	// calibration lut data width is 1 byte(uint8_t)
	if (param_type == 1u) {
		calib_api.width = ISP_LUT_CHAR;
		calib_api.len = param_size;
		// calibration lut data width is 2 byte(uint16_t)
	} else if (param_type == 2u) {
		calib_api.width = ISP_LUT_SHORT;
		calib_api.len = param_size * 2u;
		// calibration lut data width is 4 byte(uint32_t)
	} else if (param_type == 4u) {
		calib_api.width = ISP_LUT_INT;
		calib_api.len = param_size * 4u;
	} else {
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

	calib_api.size = param_size;
	calib_api.ptr = ptr;

	ext_data.id = (uint32_t)supply_id_calibration_param;
	ext_data.arg = &calib_api;
#elif defined(__QNX__)
	// calibration lut data width is 1 byte(uint8_t)
	if (param_type == 1u) {
		data_width = (uint32_t)ISP_LUT_CHAR;
		data_len = param_size;
		// calibration lut data width is 2 byte(uint16_t)
	} else if (param_type == 2u) {
		data_width = (uint32_t)ISP_LUT_SHORT;
		data_len = param_size * 2u;;
		// calibration lut data width is 4 byte(uint32_t)
	} else if (param_type == 4u) {
		data_width = (uint32_t)ISP_LUT_INT;
		data_len = param_size * 4u;
	} else {
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	calib_api = malloc(sizeof(isp_calib_lut_t) + data_len);
	if (calib_api == NULL) {
		vpf_err("[hw%d][ctx_id%d]The get_calibration calib_api malloc buffer error!\n", vnode->hw_id, vnode->ctx_id);
		return -HBN_STATUS_NOMEM;
	}
	calib_api->id = id;
	calib_api->ptr = ptr;

	calib_api->dir = ISP_CMD_DIR_GET;
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	calib_api->width = (isp_calib_lut_type_e)data_width;
	calib_api->len = data_len;
	calib_api->size = param_size;

	ext_data.id = (uint32_t)supply_id_calibration_param;
	ext_data.arg = calib_api;
	ext_data.data_size = (int32_t)sizeof(isp_calib_lut_t) + (int32_t)data_len;
	ext_data.need_return = 1;
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (HB_SUCCESS != ret) {
		ret = -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}
#ifdef __QNX__
	memcpy((void*)ptr, (void*)calib_api->data, data_len);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(calib_api);
#endif

	return ret;
}

/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief command info vale change; command info 参数转换关系
 *
 * @param[in] uint32_t section: api section(not used) ; api section(目前没有实际使用)
 * @param[in] uint32_t command: command value ; command参数
 * @param[in] uint32_t *min: min value ; 最小值
 * @param[in] uint32_t *max: max value ; 最大值
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hbn_isp_cmd_info(uint32_t section, uint32_t command, uint32_t *min, uint32_t *max)
{
	int32_t ret = -1;
	uint32_t i = 0;

	// get api cmd param min & max from cmd_info
	for (i = 0; i < cmd_size; i++) {
		if (cmd_info[i].c_id == command) {
			// api cmd param min
			*min = cmd_info[i].c_min;
			// api cmd param max
			*max = cmd_info[i].c_max;
			ret = 0;
		}
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief set command param; 设置ISP command 参数
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] uint32_t section: api section(not used) ; api section(目前没有实际使用)
 * @param[in] uint32_t command: command value ; command参数
 * @param[in] uint32_t param_size: param size ; 参数大小
 * @param[in] uint32_t data: data数值 ; command对应得参数数值
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_isp_set_command_param(hbn_vnode_handle_t vnode_fd, uint32_t section, uint32_t command, uint32_t data)
{
	int32_t ret = 0;
	uint32_t min_data = 0;
	uint32_t max_data = 0;
	isp_cmd_api_t cmd_api;
	vnode_entity_t *vnode;
	uint32_t path_info;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("svnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	if (vnode->vflow != NULL)
		path_info = vnode->vflow->flow_id;
	else
		path_info = (uint32_t)vnode->ctx_id;

	// check data is right or no
	ret = hbn_isp_cmd_info(section, command, &min_data, &max_data);
	if (ret != HB_SUCCESS) {
		vpf_err("[hw%d]The cmd(%d) is not support!\n", vnode->hw_id, command);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	// check input data is legal or not
	if ((data > max_data) || (data < min_data)) {
		vpf_err("[hw%d][path_info%d]The param is err!\n", vnode->hw_id, path_info);
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	cmd_api.cmd_type = (isp_cmd_type_e)section;
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	cmd_api.cmd = (isp_cmd_e)command;
	cmd_api.set_value = data;
	cmd_api.dir = ISP_CMD_DIR_SET;
	cmd_api.ret_value = 0;

	ret = hbn_isp_command(vnode_fd, &cmd_api);

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get calibration param; 获取calibration 参数
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] uint32_t section: api section(not used) ; api section(目前没有实际使用)
 * @param[in] uint32_t command: command value ; command参数
 * @param[in] uint32_t param_size: param size ; 参数大小
 * @param[out] void *ptr: ptr data ; calibration lut数据指针
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_get_command_param(hbn_vnode_handle_t vnode_fd, uint32_t section, uint32_t command, uint32_t *data)
{
	int32_t ret = 0;
	uint32_t min_data = 0;
	uint32_t max_data = 0;
	isp_cmd_api_t cmd_api;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	if (data == NULL) {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]Null Pointer!\n", vnode->hw_id, vnode->vflow->flow_id);
		else
			vpf_err("[hw%d][ctx_id%d]Null Pointer!\n", vnode->hw_id, vnode->ctx_id);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	// check data is right or no
	ret = hbn_isp_cmd_info(section, command, &min_data, &max_data);
	if (ret != HB_SUCCESS) {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]The cmd is not support!\n", vnode->hw_id, vnode->vflow->flow_id);
		else
			vpf_err("[hw%d][ctx_id%d]The cmd is not support!\n", vnode->hw_id, vnode->ctx_id);
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	cmd_api.cmd_type = (isp_cmd_type_e)section;
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	cmd_api.cmd = (isp_cmd_e)command;
	cmd_api.set_value = *data;
	cmd_api.dir = ISP_CMD_DIR_GET;
	cmd_api.ret_value = 0;

	ret = hbn_isp_command(vnode_fd, &cmd_api);
	if (ret == 0) {
		*data = cmd_api.ret_value;
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get calibration param; 获取calibration 参数
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] uint32_t section: api section(not used) ; api section(目前没有实际使用)
 * @param[in] uint32_t command: command value ; command参数
 * @param[out] void *max: ptr max ; command max 数据指针
 * @param[out] void *min: ptr min ; command min 数据指针
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_isp_get_command_range(hbn_vnode_handle_t vnode_fd, uint32_t section, uint32_t command, uint32_t *max, uint32_t *min)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	if (max == NULL || min == NULL) {
		vpf_err("[hw%d]value is Null Pointer!\n", vnode->hw_id);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	// check data is right or no
	ret = hbn_isp_cmd_info(section, command, min, max);
	if (ret != HB_SUCCESS) {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d]The cmd(%d) is not support!\n", vnode->hw_id, command);
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

	return ret;
}

/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief get hardware param change to addr value; hardware参数转换程对应得地址，大小尺寸和bits信息
 *
 * @param[in] const char *name: hardware param name ; hardware参数得标识
 * @param[in] uint32_t *addr: addr value ; 地址信息
 * @param[in] uint32_t *len: len value ; len大小
 * @param[in] uint8_t *s: start value ; start大小
 * @param[in] uint8_t *e: end value ; end大小
 * @param[in] uint8_t *bits: bits value ; bits信息
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hbn_isp_hardware_to_addr(const char *name, uint32_t *addr, uint32_t *len, uint8_t *s, uint8_t *e,
					uint8_t *bits)
{
	int32_t ret = -1;
	uint32_t i = 0;

	// get hardware reg info from hardware_name
	for (i = 0u; i < hardware_size; i++) {
		if (strcmp(name, hardware_info[i].h_name) == 0) {
			// hardware reg addr
			*addr = hardware_info[i].h_addr;
			// hardware reg len(lut more than 1)
			*len = hardware_info[i].h_len;
			// hardware reg start
			*s = (uint8_t)hardware_info[i].h_start;
			// hardware reg end
			*e = (uint8_t)hardware_info[i].h_end;
			// hardware reg width(8, 16, 32)
			*bits = (uint8_t)hardware_info[i].h_bits;
			ret = 0;
			break;
		}
	}

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get hardware param; hardware 参数
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] const char *name: hardware param name ; hardware参数得标识
 * @param[in] uint32_t param_size: param size ; 参数大小
 * @param[out] void *ptr: ptr data ; calibration lut数据指针
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_get_hardware_param(hbn_vnode_handle_t vnode_fd, const char *name, uint32_t param_size, uint32_t *ptr)
{
	int32_t ret = 0;
	uint32_t addr = 0;
	uint32_t len = 0;
	uint8_t s = 0;
	uint8_t e = 0;
	uint8_t bits = 0;
	isp_reg_mask_t *rg_m;
#ifdef __linux__
	isp_lut_reg_t isp_lut_reg;
#elif defined(__QNX__)
	isp_lut_reg_t *isp_lut_reg;
#endif
	uint32_t i = 0;
	void *rg_ptr = NULL;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;
	uint32_t path_info;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	if (vnode->vflow != NULL)
		path_info = vnode->vflow->flow_id;
	else
		path_info = (uint32_t)vnode->ctx_id;

	// check input param
	if ((ptr == NULL) || (name == NULL)) {
		vpf_err("[hw%d][path_info%d]Null Pointer!\n", vnode->hw_id, path_info);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	ret = hbn_isp_hardware_to_addr(name, &addr, &len, &s, &e, &bits);
	if (ret != HB_SUCCESS) {
		vpf_err("[hw%d][path_info%d]The hardware is not support!\n", vnode->hw_id, path_info);
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

	// check data
	if (param_size != len) {
		vpf_err("[hw%d][path_info%d]The hardware param is err!\n", vnode->hw_id, path_info);
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

#ifdef __linux__
	// get addr data
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	rg_ptr = malloc(len * sizeof(isp_reg_mask_t));
#elif defined(__QNX__)
	// get addr data
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	isp_lut_reg = malloc(sizeof(isp_lut_reg_t) + len * sizeof(isp_reg_mask_t));
	if (isp_lut_reg == NULL) {
		vpf_err("[hw%d][path_info%d]malloc mem failed!\n", vnode->hw_id, path_info);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}
	rg_ptr = isp_lut_reg->data;
#endif
	/*PRQA S 5118, 2707*/ /*allocate space*/
	if (rg_ptr == NULL) {
		vpf_err("[hw%d][path_info%d]malloc mem failed!\n", vnode->hw_id, path_info);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

#ifdef __linux__
	isp_lut_reg.ptr = rg_ptr;
	isp_lut_reg.dir = ISP_CMD_DIR_GET;
	isp_lut_reg.elem = len;
#elif defined(__QNX__)
	isp_lut_reg->ptr = rg_ptr;
	isp_lut_reg->dir = ISP_CMD_DIR_GET;
	isp_lut_reg->elem = len;
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	rg_m = rg_ptr;
	// fill hardware info
	for (i = 0; i < len; i++) {
		// reg width is 8
		if (bits == (uint8_t)8) {
			rg_m[i].addr = addr + 4u * (i / 4u);
			rg_m[i].s = (uint8_t)(8u * (i % 4u));
			rg_m[i].e = (uint8_t)(SHIFT_OFFSET_7 + 8u * (i % 4u));
			// reg width is 16
		} else if (bits == (uint8_t)16) {
			rg_m[i].addr = addr + 4u * (i / 2u);
			rg_m[i].s = (uint8_t)(16u * (i % 2u));
			rg_m[i].e = (uint8_t)(SHIFT_OFFSET_15 + 16u * (i % 2u));
			// reg width is 32
		} else {
			rg_m[i].addr = addr + i * 4u;
			rg_m[i].s = s;
			rg_m[i].e = e;
		}
	}

	ext_data.id = (uint32_t)supply_id_lut_reg_wr;
#ifdef __linux__
	ext_data.arg = &isp_lut_reg;
#elif defined(__QNX__)
	ext_data.arg = isp_lut_reg;
	ext_data.data_size = (int32_t)sizeof(isp_lut_reg_t) + (int32_t)len * (int32_t)sizeof(isp_reg_mask_t);
	ext_data.need_return = 1;
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);

	if (ret == HB_SUCCESS) {
		for (i = 0; i < len; i++) {
			ptr[i] = rg_m[i].value;
		}
	}

	//release mem, calloc in this func
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
#ifdef __linux__
	free(rg_ptr); /*PRQA S 5118*/ /*free space*/
#elif defined(__QNX__)
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(isp_lut_reg); /*PRQA S 5118*/ /*free space*/
#endif

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief set hardware param; 设置hardware 参数
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] const char *name: hardware param name ; hardware参数得标识
 * @param[in] uint32_t param_size: param size ; 参数大小
 * @param[in] void *ptr: ptr data ; calibration lut数据指针
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_set_hardware_param(hbn_vnode_handle_t vnode_fd, const char *name, uint32_t param_size, uint32_t *ptr)
{
	int32_t ret = 0;
	uint32_t addr = 0;
	uint32_t len = 0;
	uint8_t s = 0;
	uint8_t e = 0;
	uint8_t bits = 0;
	isp_reg_mask_t *rg_m;
#ifdef __linux__
	isp_lut_reg_t isp_lut_reg;
#elif defined(__QNX__)
	isp_lut_reg_t *isp_lut_reg;
#endif
	uint32_t i = 0;
	void *rg_ptr = NULL;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;
	uint32_t path_info;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		return ret;
	}

	if ((ptr == NULL) || (name == NULL)) {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d][flow%d]Null Pointer!\n", vnode->hw_id, vnode->vflow->flow_id);
		else
			vpf_err("[hw%d][ctx_id%d]Null Pointer!\n", vnode->hw_id, vnode->ctx_id);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	if (vnode->vflow != NULL)
		path_info = vnode->vflow->flow_id;
	else
		path_info = (uint32_t)vnode->ctx_id;

	ret = hbn_isp_hardware_to_addr(name, &addr, &len, &s, &e, &bits);
	if (ret != HB_SUCCESS) {
		vpf_err("[hw%d][path_info%d]The hardware is not support!\n", vnode->hw_id, path_info);
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

	// check data
	if (param_size != len) {
		vpf_err("[hw%d][path_info%d]The hardware param is err!\n", vnode->hw_id, path_info);
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

	if ((len == 1u) && (ptr[0] > (((uint64_t)1 << ((uint32_t)e + 1u - (uint32_t)s)) - 1u))) {
		vpf_err("[hw%d][path_info%d]The hardware param is out of range!\n", vnode->hw_id, path_info);
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

#ifdef __linux__
	// calloc mem to set addr data
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	rg_ptr = malloc(len * sizeof(isp_reg_mask_t));
#elif defined(__QNX__)
	// calloc mem to set addr data
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	isp_lut_reg = malloc(sizeof(isp_lut_reg_t) + len * sizeof(isp_reg_mask_t));
	if (isp_lut_reg == NULL) {
		vpf_err("[hw%d][path_info%d]malloc mem failed!\n", vnode->hw_id, path_info);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}
	rg_ptr = isp_lut_reg->data;
#endif

	/*PRQA S 5118, 2707*/ /*allocate space*/
	if (rg_ptr == NULL) {
		vpf_err("[hw%d][path_info%d]malloc mem failed!\n", vnode->hw_id, path_info);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

#ifdef __linux__
	isp_lut_reg.ptr = rg_ptr;
	isp_lut_reg.dir = ISP_CMD_DIR_SET;
	isp_lut_reg.elem = len;
#elif defined(__QNX__)
	isp_lut_reg->ptr = rg_ptr;
	isp_lut_reg->dir = ISP_CMD_DIR_SET;
	isp_lut_reg->elem = len;
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	rg_m = rg_ptr;
	// fill hardware info
	for (i = 0; i < len; i++) {
		// reg width is 8
		if (bits == (uint8_t)8) {
			rg_m[i].addr = addr + 4u * (i / 4u);
			rg_m[i].s = (uint8_t)(8u * (i % 4u));
			rg_m[i].e = (uint8_t)(SHIFT_OFFSET_7 + 8u * (i % 4u));
			// reg width is 16
		} else if (bits == (uint8_t)16) {
			rg_m[i].addr = addr + 4u * (i / 2u);
			rg_m[i].s = (uint8_t)(16u * (i % 2u));
			rg_m[i].e = (uint8_t)(SHIFT_OFFSET_15 + 16u * (i % 2u));
			// reg width is 32
		} else {
			rg_m[i].addr = addr + i * 4u;
			rg_m[i].s = s;
			rg_m[i].e = e;
		}
		rg_m[i].value = ptr[i];
	}

	ext_data.id = (uint32_t)supply_id_lut_reg_wr;
#ifdef __linux__
	ext_data.arg = &isp_lut_reg;
#elif defined(__QNX__)
	ext_data.arg = isp_lut_reg;
	ext_data.data_size = (int32_t)sizeof(isp_lut_reg_t) + (int32_t)len * (int32_t)sizeof(isp_reg_mask_t);
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (HB_SUCCESS != ret) {
		ret = -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}

	//release mem, calloc in this func
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
#ifdef __linux__
	free(rg_ptr); /*PRQA S 5118*/ /*free space*/
#elif defined(__QNX__)
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(isp_lut_reg); /*PRQA S 5118*/ /*free space*/
#endif
	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get hardware range; 获取hardware 参数范围
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] const char *name：param name ; 参数名称；range：无，default：无
 * @param[out] void *max: ptr max ; command max 数据指针
 * @param[out] void *min: ptr min ; command min 数据指针
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_isp_get_hardware_range(hbn_vnode_handle_t vnode_fd, const char *name, uint32_t *max, uint32_t *min)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;
	uint32_t addr = 0;
	uint32_t len = 0;
	uint8_t s = 0;
	uint8_t e = 0;
	uint8_t bits = 0;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	if (max == NULL || min == NULL) {
		if (vnode->vflow != NULL)
			vpf_err("[hw%d]max/min value Null Pointer!\n", vnode->hw_id);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	// get register param throught register name
	ret = hbn_isp_hardware_to_addr(name, &addr, &len, &s, &e, &bits);
	if (ret != HB_SUCCESS) {
		vpf_err("The hardware is not support!\n");
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}

	// minumum
	*min = 0;
	// maximun: 2^(reg_end - reg_start + 1) - 1
	*max = (uint32_t)((uint64_t)1 << ((uint32_t)e + 1u - (uint32_t)s)) - 1u;

	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief get hardware range; 获取hardware 参数范围
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] int32_t time_out: timeout value; 接口超时时间; range：[0, 2147483647], default:3000
 * @param[out] isp_statistics_t *pixel_consistency: ae pixel_consistency; pixel_consistency统计数据
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_get_pixel_consistency(hbn_vnode_handle_t vnode_fd, isp_statistics_t *pixel_consistency,
					      int32_t time_out)
{
	int32_t ret;
	isp_pixel_consistency_time_t pixel_consistency_time;
	void *virt_addr;
	hb_mem_common_buf_t hb_mem = { 0 };
	hb_mem_common_buf_t hb_mem_need = { 0 };
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;
	uint32_t path_info;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	if (vnode->vflow != NULL)
		path_info = vnode->vflow->flow_id;
	else
		path_info = (uint32_t)vnode->ctx_id;

	ret = isp_check_pointer((const HB_VOID *)pixel_consistency);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	pixel_consistency_time.time_out = time_out;
	ext_data.id = (uint32_t)supply_id_get_pixel_consistency;
	ext_data.arg = &pixel_consistency_time;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_pixel_consistency_time_t);
#endif
	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_data);
	if (ret != HB_SUCCESS) {
		return -HBN_STATUS_ISP_GET_CONTROL_FAIL;
	}

	if ((pixel_consistency_time.stat_info.phy_addr != 0ul) &&
	    (pixel_consistency_time.stat_info.virt_addr != NULL)) {
		hb_mem.share_id = pixel_consistency_time.ion_share_id;
		hb_mem.phys_addr = pixel_consistency_time.stat_info.phy_addr;
		hb_mem.size = (uint64_t)CONSISTENCY_SIZE_BYTES;
		hb_mem.flags = (int64_t)((uint32_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint32_t)HB_MEM_USAGE_CPU_WRITE_OFTEN);
		ret = isp_hb_mem_import(&hb_mem, &hb_mem_need);
		if (ret < 0) {
			vpf_err("[hw%d][path_info%d]import_com_buf phys_addr %lx failed ret%d", vnode->hw_id,
				path_info, hb_mem.phys_addr, ret);
			return ret;
		}
		virt_addr = hb_mem_need.virt_addr;
	} else {
		vpf_err("[hw%d][path_info%d]get_pixel_consistency:the address is error!\n", vnode->hw_id, path_info);
		return HB_FAILURE;
	}

	pixel_consistency->data = (void *)virt_addr; /*PRQA S 2916*/
	pixel_consistency->len = (uint32_t)CONSISTENCY_SIZE_BYTES;
	pixel_consistency->frame_id = pixel_consistency_time.stat_info.frame_id;
	pixel_consistency->buf_idx = pixel_consistency_time.stat_info.buf_idx;
	pixel_consistency->timestamp = pixel_consistency_time.stat_info.timestamp;

	vpf_dbg("[hw%d][path_info%d]pixel_consistency:frame_id = %d, buf_idx= %d!\n", vnode->hw_id, path_info,
		pixel_consistency->frame_id, pixel_consistency->buf_idx);
	return ret;
}

/**
 * @NO{S08E06C02I}
 * @ASIL{B}
 * @brief relese ae statistics; 释放已获取的当前通路的ae统计数据
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd; vnode设备节点fd值: range: [0, 2147483647], default: 0
 * @param[in] isp_statistics_t *pixel_consistency: ae pixel_consistency; pixel_consistency统计数据
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hbn_isp_release_pixel_consistency(hbn_vnode_handle_t vnode_fd, isp_statistics_t *pixel_consistency)
{
	int32_t ret;
	isp_pixel_consistency_time_t pixel_consistency_time;
	vpf_ext_ctrl_t ext_data;
	vnode_entity_t *vnode;
	uint32_t path_info;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("vnode is null\n");
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	if (vnode->vflow != NULL)
		path_info = vnode->vflow->flow_id;
	else
		path_info = (uint32_t)vnode->ctx_id;

	ret = isp_check_pointer((const HB_VOID *)pixel_consistency);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	if ((void *)HB_NULL != pixel_consistency->data && 0u != pixel_consistency->len) {
		if ((uint32_t)CONSISTENCY_SIZE_BYTES != pixel_consistency->len) {
			vpf_warn("[hw%d][path_info%d]pixel_consistency->data = %p, pixel_consistency->len = %d, is error!\n",
				vnode->hw_id, path_info, pixel_consistency->data, pixel_consistency->len);
			pixel_consistency->len = (uint32_t)CONSISTENCY_SIZE_BYTES;
		}

		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		ret = isp_hb_mem_free((uint64_t)pixel_consistency->data);
		if (ret < 0) {
			vpf_err("[hw%d][path_info%d]ae_statistics->data = %p, unmap failed!\n", vnode->hw_id,
				path_info, pixel_consistency->data);
			return ret;
		}
	} else {
		vpf_err("[hw%d][path_info%d]pixel_consistency->data = %p, pixel_consistency->len = %d, is error!\n",
			vnode->hw_id, path_info, pixel_consistency->data, pixel_consistency->len);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}

	pixel_consistency_time.stat_info.buf_idx = pixel_consistency->buf_idx;
	ext_data.id = (uint32_t)supply_id_release_pixel_consistency;
	ext_data.arg = &pixel_consistency_time;
#ifdef __QNX__
	ext_data.data_size = (int32_t)sizeof(isp_pixel_consistency_time_t);
#endif
	ret = hbn_vnode_set_ctrl(vnode_fd, &ext_data);
	if (HB_SUCCESS != ret) {
		ret = -HBN_STATUS_ISP_SET_CONTROL_FAIL;
	}

	return ret;
}
