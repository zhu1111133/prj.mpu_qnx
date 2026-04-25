/***************************************************************************
 * COPYRIGHT NOTICE
 * Copyright 2019 Horizon Robotics, Inc.
 * All rights reserved.
 ***************************************************************************/
#ifndef UTILITY_SENSOR_INC_SC361ATSTD_SETTING_H_
#define UTILITY_SENSOR_INC_SC361ATSTD_SETTING_H_

#define SC361AT_VMAX_OFFSET 0x8a70
#define SC361AT_VMAX 0x8a74
#define SC361AT_DEF_VMAX 0x06d6
#define SC361AT_REVERSE 0x8a68
#define SC361AT_REVERSE_APL 0xbefe

#define SENSOR_CUSTOM_EMODE_DATA \
	uint8_t ext_trig_mfp



#define  IMG_WIDTH_H_JG    0x30A7
#define  IMG_WIDTH_L_JG    0x30A8
#define  IMG_HEIGHT_H_JG   0x30A9
#define  IMG_HEIGHT_L_JG   0x30AA

#define  COD_X_ADDR_JG     0x302f
#define  COD_Y_ADDR_JG     0x3037
#define  EFL_X_ADDR_JG     0x301f
#define  EFL_Y_ADDR_JG     0x3027
#define  FOV_ADDR_JG       0x30AD
#define  P1_ADDR_JG        0x305F
#define  P2_ADDR_JG        0x3067
#define  K1_ADDR_JG        0x303f
#define  K2_ADDR_JG        0x3047
#define  K3_ADDR_JG        0x304f
#define  K4_ADDR_JG        0x3057
#define  K5_ADDR_JG        0x306f
#define  K6_ADDR_JG        0x3077
#define MODULE_SERIAL_JG   0x300A
#define VENDOR_ID_ADDR_JG  0x3004
#define YEAR_ADDR_JG       0x3000 
#define MONTH_ADDR_JG      0x3001
#define DAY_ADDR_JG        0x3002

enum MODE_TYPE
{
	JGET_M24F217D4P0A2_S5R0T8E5,
	BLDCA_M27F217D4P0A2_S2R0T8E5,
	MODE_TYPE_MAX,
	MODE_TYPE_NUM,
};

// Sensor Diag Param begin
enum sony_subid {
	CAMERA_OV_ERRB_ERROR = 0,
	CAMERA_OV_AVDD_ERROR,
	CAMERA_OV_DOVDD_ERROR,
	CAMERA_OV_DVDD_ERROR,
	CAMERA_OV_FCNT_ERROR,
	CAMERA_OV_TEMP_ERROR,
	CAMERA_OV_COLUMN_ID_ERROR,
	CAMERA_OV_ROW_ID_ERROR,
	CAMERA_OV_PLL_CLOCK_ERROR,
	CAMERA_OV_RAM_CRC_ERROR,
	CAMERA_OV_ROM_CRC_ERROR,
	CAMERA_OV_ONLINE_PIXEL_ERROR,
};

static uint32_t sc361at_stream_on_setting[] = {
	0x301A, 0xf0,
};

static uint32_t sc361at_stream_off_setting[] = {
	0x301A, 0xf8,
};

#endif // UTILITY_SENSOR_INC_SC361ATSTD_SETTING_H_
