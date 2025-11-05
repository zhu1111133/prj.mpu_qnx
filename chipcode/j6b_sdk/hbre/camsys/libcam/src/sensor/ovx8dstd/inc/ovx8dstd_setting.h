/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef UTILITY_SENSOR_INC_OVX8DSTD_SETTING_H_
#define UTILITY_SENSOR_INC_OVX8DSTD_SETTING_H_

#define OVX8D_LCG_VS_CHANNEL_RATIO	270

#define VS_LINE_MAX             3
#define VS_LINE_MIN             0
#define DCG_LOFIC_LINE_MIN      1       //  DCG, LOFIC = 1, VS expo = 0
#define LCG_VS_AGAIN_MIN        1.375
#define LOFIC_AGAIN             1
#define LOFIC_DGAIN             1.625
#define GAIN_MIN                1
#define AGAIN_MAX               15.5
#define DGAIN_MAX               15.999

#define SENSOR_I2C_CRC_ID	0xC007
#define CRC16_POLY		0x8005
#define DEFAULT_EEPROM_I2C_ADDR	(0x50)
#define LINE_10MS (364)

#define OVX8D_MIPI_CTRL13_VC    (0x4813)

// for backwards compatibility keep the old numbering
enum MODE_TYPE {
	FCHR1D_M24F30D12_S1R0T8E5 = 8,  // viper_imager_omnivision_ox08d init setting
	MODE_TYPE_MAX = 9,
	MODE_TYPE_NUM = 10,
};

enum EXP_NUM {
	HDR3 = 3,
	HDR4
};

typedef union diag_mask {
	uint32_t value;
	struct {
		uint32_t sensor_group_hold_off:1;
		uint32_t sensor_temperature:1;
		uint32_t sensor_test_pattern:1;
		uint32_t sensor_system_check:1;
		uint32_t serdes_lock:1;
		uint32_t sensor_fcnt_test:1;
		uint32_t sensor_i2c_crc:1;
		uint32_t sensor_poc_check:1;
		uint32_t reserved:24;
	};
} diag_mask_u;

typedef struct sensor_info_ex_s {
	diag_mask_u diag_mask;
}sensor_info_ex_t;


enum SPECIAL_TIMING {
	OVX8D_TIMING_DEFAULT,
	OVX8D_TIMING_ONE,
};

uint32_t ovx8d_crop_setting[] = {
	// default 3840 * 2160
	0x0100, 0x00,  // stream off

	0x3810, 0x00,  // x addr start high
	0x3811, 0x00,  // x addr start low
	0x3812, 0x00,  // y addr start high
	0x3813, 0x04,  // y addr start low

	0x3808, 0x0f,  // x output size high
	0x3809, 0x00,  // x output size low
	0x380a, 0x08,  // y output size high
	0x380b, 0x70,  // y output size low

	0x4610, 0xa0,  // vfifo Hsize0 start (0x3808~9) / 240 * 10
	0x4612, 0xa0,  // vfifo Hsize1 start (0x3808~9) / 240 * 10
};

uint32_t ovx8d_test_pattern[] = {
	0x5240, 0x01,
	0x5440, 0x01,
	0x5640, 0x01,
	0x5840, 0x01,
	0x5004, 0x01,
	0x5005, 0x01,
	0x5006, 0x01,
	0x5007, 0x01,
};

uint32_t ovx8d_disable_mirror_func[] = {
	0x4640, 0x40,
	0x420e, 0x63,
	0x420f, 0x77,
	0x4210, 0xce,
	0x4211, 0xed,
	0x507a, 0x28,
	0x507b, 0x40
};

uint32_t ovx8d_stream_on_setting[] = {
	0x0100, 0x01,
};

uint32_t ovx8d_stream_off_setting[] = {
	0x0100, 0x00,
};

uint32_t ovx8d_init_setting_rst[] = {
	0x0100, 0x00,
	0x0107, 0x01,
};

static uint32_t ovx8d_odd_even_frame_setting[] = {
#if 0
	0x3208, 0x00,
	0x4813, 0x00,  // 设置B帧使用VC0输出
	0x3501, 0x00,
	0x3502, 0x44,  // Expo_B = 2ms
	0x3208, 0x10,
	0x3208, 0x01,
	0x4813, 0x01,  // 设置A帧使用VC1输出
	0x3501, 0x01,
	0x3502, 0x77,  // // Expo_A = 11ms
	0x3208, 0x11,
	0x320c, 0x01,
	0x320d, 0x01,
	0x3217, 0x30,
#else
    0x3208, 0x00,  // group 0 hold start
    0x4813, 0x00,  // set B frame as VC0
    0x3501, 0x00,
    0x3502, 0x52,  // Expo_B = 2ms
    0x35c1, 0x00,
    0x35c2, 0x00,
    0x3208, 0x10,  // group 0 hold end
    0x3208, 0x01,  // group 1 hold start
    0x4813, 0x00,  // set A frame as VC1
    0x3501, 0x01,  // Expo_A = 11ms
    0x3502, 0xc6,
    0x35c1, 0x00,
    0x35c2, 0x03,
    0x3208, 0x11,  // group 1 hold end
    0x320C, 0x01,  // Bit[7:0]: 1, stay 1 frames in group 0
    0x320D, 0x01,  // Bit[7:0]: 1, stay 1 frames in group 1
    0x320E, 0x00,  // Bit[7:0]: 0, don't stay in group 2
    0x320F, 0x00,  // Bit[7:0]: 0, don't stay in group 3
    0x3210, 0x00,  // Bit[7:0]: 0, don't stay in group 6
    0x3211, 0x00,  // Bit[7:0]: 0, don't stay in group 7
    0x3212, 0x00,  // Bit[7:0]: 0, don't stay in group 8
    0x3213, 0x00,  // Bit[7:0]: 0, don't stay in group 9
    0x3217, 0x70,  // Bit[5]: repeat switch enable, [4] context switch enable
#endif
};

static uint16_t ovx8d_trigger_arbitrary_mode_setting[] = {
    // ; to receive fsin
#if 1
    0x3015, 0x0A, //0x08,
    0x3009, 0x02,
    0x3822, 0x34, // 0x14,  // ; [5] fix_cnt_en
    0x3823, 0x50,  // ; [6] enable to receive external vsync pulse; [4] enable to set row counter initial value manually
    0x383e, 0x81,
    0x3881, 0x34,  // ; [2] enable ext_vsync for vts_adj; [1:0] vts_adj_threshold = 0
    0x3882, 0x05,  // ; sync_row_cnt_adj = VTS-tc_r_init_man =0x46e-0x8=0x466
    0x3883, 0x33,
    0x3826, 0x00,  // ; tc_r_init_man <= VTS-DCG_exp-1
    0x3827, 0x29,
    0x388e, 0x01,  // ; set sync_cs_adj = hts_long/2
    0x388f, 0x00,
    0x3892, 0x44,  // ; [2] enable cs adjustment
    0x381a, 0x00,
    0x381b, 0x01,
    0x3836, 0x00,
    0x3837, 0x0a,
#else
    0x3015, 0x0A,
    0x3009, 0x02,
    0x3822, 0x24,  // ; [5] fix_cnt_en
    0x3823, 0x50,  // ; [6] enable to receive external vsync pulse; [4] enable to set row counter initial value manually
    0x383e, 0x81,
    0x3881, 0x34,  // ; [2] enable ext_vsync for vts_adj; [1:0] vts_adj_threshold = 0
    0x3882, 0x04,  // ; sync_row_cnt_adj = VTS-tc_r_init_man =0x46e-0x8=0x466
    0x3883, 0x66,
    0x388e, 0x03,  // ; set sync_cs_adj = hts_long/2
    0x388f, 0x04,
    0x3892, 0x44,  // ; [2] enable cs adjustment
    0x3826, 0x00,  // ; tc_r_init_man <= VTS-DCG_exp-1
    0x3827, 0x08,
    0x3836, 0x00,
    0x3837, 0x02,
#endif
};

uint32_t ae_reg_array_base_x8d[] = {
	0x3501, 0x01,  // AEC_HCG_EXPO
	0x3502, 0xc8,
	0x35c1, 0x00,  // AEC_VS_EXPO
	0x35c2, 0x01,

	0x3508, 0x01,  // AEC_HCG_REAL_GAIN
	0x3509, 0x00,
	0x3548, 0x04,  // AEC_LOFIC_REAL_GAIN
	0x3549, 0x40,
	0x3588, 0x01,  // AEC_LCG_REAL_GAIN
	0x3589, 0x00,
	0x35C8, 0x01,  // AEC_VS_REAL_GAIN
	0x35C9, 0x00,

	0x350A, 0x01,  // AEC_HCG_DIGITAL_GAIN
	0x350B, 0x00,
	0x350C, 0x00,
	0x354A, 0x01,  // AEC_LOFIC_DIGITAL_GAIN
	0x354B, 0x00,
	0x354C, 0x00,
	0x358A, 0x01,  // AEC_LCG_DIGITAL_GAIN
	0x358B, 0x00,
	0x358C, 0x00,
	0x35CA, 0x01,  // AEC_VS_DIGITAL_GAIN
	0x35CB, 0x00,
	0x35CC, 0x00,
};

uint32_t group0_hold_start_setting[] = {
	0x3208, 0x00,  // group hold start
};

uint32_t group0_hold_end_setting[] = {
	0x3208, 0x10,  // group hold end
};


uint32_t group1_hold_start_setting[] = {
	0x3208, 0x01,  // group hold start
};

uint32_t group1_hold_end_setting[] = {
	0x3208, 0x11,  // group hold end
};


#endif  // UTILITY_SENSOR_INC_OVX8DSTD_SETTING_H_
