//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[ovx8dstd]:" fmt

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "hb_i2c.h"

#include "inc/ovx8dstd_setting.h"
#include "sensor_effect_common.h"
#include "inc/ov_common_setting.h"
#include "sensorstd_common.h"
#include "./serial/max_serial.h"
#ifdef RLC_SERDES_SUPPORT
#include "./serial/rlc_serial.h"
#endif

#define TUNING_LUT
#define DEFAULT_SENSOR_ADDR     (0x36)
#define DEFAULT_SERIAL_ADDR_A   (0x62)
#define DEFAULT_SERIAL_ADDR     (0x40)
#define DEFAULT_DESERIAL_ADDR   (0x48)
#define ALIGN_4(num)	(((uint32_t)(num) + 0x03U) & (0xFFFFFFFcU))
#define BYTE(n, i)     (3*n + i)

#define BUF_LEN                 128
/* #define FPS_HTS */

#define CONFIG_INDEX_ALL ( \
		AE_DISABLE | \
		AWB_DISABLE | \
		TEST_PATTERN | \
		FLIP | \
		MIRROR | \
		EMBEDDED_MODE | \
		EMBEDDED_DATA | \
		TRIG_SHUTTER_SYNC | \
		DUAL_ROI \
		)
static emode_data_t emode_data[MODE_TYPE_MAX] = {
	[OMNIVISION_M24F120D12_S1R0T8E5] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x36,		// sensor i2c addr
		.eeprom_addr = 0x54,		// eeprom i2c addr
		.serial_rclk_out = 1,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[SUNNY_M24F120D12_S1R0T4E6] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x36,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[LCE_M24F121D12_S1R0T8E6] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x36,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[BRANDY_M24F120D12_S1R0T8E5] = {
		.serial_addr = 0x42,		// serial i2c addr
		.sensor_addr = 0x36,		// sensor i2c addr
		.eeprom_addr = 0x57,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[BRANDY_M24F30D12_S1R0T8E5] = {
		.serial_addr = 0x42,		// serial i2c addr
		.sensor_addr = 0x36,		// sensor i2c addr
		.eeprom_addr = 0x57,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[OFILM_M24F120D12] = {
		.serial_addr = 0,			// no serial i2c addr
		.sensor_addr = 0x36,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[BSR1B_M25F120D12B3_S1R0T1E7] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x10,		// sensor i2c addr
		.eeprom_addr = 0,		// eeprom i2c addr
		.serial_rclk_out = 1,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[BS_M25F120D12B3_S1R0T1E7] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x10,		// sensor i2c addr
		.eeprom_addr = 0,		// eeprom i2c addr
		.serial_rclk_out = 1,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
#ifdef RLC_SERDES_SUPPORT
	[JGET_M24F120D12_K2S4R0T8E6] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x36,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 1,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[LCELOWSPEED_M24F121D12_K2S1R0T8E6] = {
		.serial_addr = 0x40,            // serial i2c addr
		.sensor_addr = 0x36,            // sensor i2c addr
		.eeprom_addr = 0x50,            // eeprom i2c addr
		.serial_rclk_out = 0,           // 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
#endif
};

static emb_pos_attr_t ovx8d_emb_pos_fcnt_mode = {
	.fcnt_pos = {
		{
				.mask = 0xff,
				.src_offset = 1,
				.dst_offset = 24
		   },
		{
				.mask = 0xff,
				.src_offset = 4,
				.dst_offset = 16
		   },
		{
				.mask = 0xff,
				.src_offset = 7,
				.dst_offset = 8
		},
		{
				.mask = 0xff,
				.src_offset = 10,
				.dst_offset = 0
		},
		{0}, {0}, {0}, {0}
	}
};

static emb_pos_attr_t ovx8d_emb_pos_fcnt_data = {
	.fcnt_pos = {
		{
				.mask = 0xff,
				.src_offset = 2,
				.dst_offset = 24
		},
		{
				.mask = 0xff,
				.src_offset = 5,
				.dst_offset = 16
		},
		{
				.mask = 0xff,
				.src_offset = 8,
				.dst_offset = 8
		},
		{
				.mask = 0xff,
				.src_offset = 11,
				.dst_offset = 0
		},
		{0}, {0}, {0}, {0}
	}
};

static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(OMNIVISION_M24F120D12_S1R0T8E5, "0.0.1", "lib_CW-OX8DGB-AST1+065-L.so", "0.24.01.24", &emode_data[OMNIVISION_M24F120D12_S1R0T8E5]),
	SENSOR_EMADD(SUNNY_M24F120D12_S1R0T4E6, "0.0.1", "lib_CW-OX8DGB-AST1+065-L.so", "0.24.01.24", &emode_data[SUNNY_M24F120D12_S1R0T4E6]),
	SENSOR_EMADD(LCE_M24F121D12_S1R0T8E6, "0.0.1", "lib_CO_OX8DGB_A120_055_M.so", "0.24.01.24", &emode_data[LCE_M24F121D12_S1R0T8E6]),
	SENSOR_EMADD(BRANDY_M24F120D12_S1R0T8E5, "0.0.1", "lib_CB_OX8DGB_A120_065_L.so", "0.25.01.17", &emode_data[BRANDY_M24F120D12_S1R0T8E5]),
	SENSOR_EMADD(BRANDY_M24F30D12_S1R0T8E5, "0.0.1", "lib_CB_OX8DGB_A030_017_L.so", "0.25.01.10", &emode_data[BRANDY_M24F30D12_S1R0T8E5]),
	SENSOR_EMADD(OFILM_M24F120D12, "0.0.1", "lib_CO_OX8DGB_A120_055_M.so", "0.24.01.24", &emode_data[OFILM_M24F120D12]),
	SENSOR_EMADD(BSR1B_M25F120D12B3_S1R0T1E7, "0.0.1", "lib_CB_OX8DGB_A120_065_L.so", "0.25.01.17", &emode_data[BSR1B_M25F120D12B3_S1R0T1E7]),
	SENSOR_EMADD(BS_M25F120D12B3_S1R0T1E7, "0.0.1", "lib_CB_OX8DGB_A120_065_L.so", "0.25.01.17", &emode_data[BS_M25F120D12B3_S1R0T1E7]),
#ifdef RLC_SERDES_SUPPORT
	SENSOR_EMADD(JGET_M24F120D12_K2S4R0T8E6, "0.0.1", "lib_CO_OX8DGB_A120_055_M.so", "0.25.01.17", &emode_data[JGET_M24F120D12_K2S4R0T8E6]),
	SENSOR_EMADD(LCELOWSPEED_M24F121D12_K2S1R0T8E6, "0.0.1", "lib_CO_OX8DGB_A120_055_M.so", "0.25.01.17", &emode_data[LCELOWSPEED_M24F121D12_K2S1R0T8E6]),
#endif
	SENSOR_EMEND(),
};

static int32_t sensor_config_index_ae_disable(sensor_info_t *sensor_info);
static int32_t sensor_config_index_awb_disable(sensor_info_t *sensor_info);
static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info);
static int32_t sensor_config_index_filp_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_mirror_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_mode(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_shutter_mode(sensor_info_t *sensor_info);
static int32_t sensor_config_index_bit_valid(sensor_info_t *sensor_info);
static int32_t sensor_config_index_odd_even_frame(sensor_info_t *sensor_info);
static int32_t sensor_config_index_embedded_data(sensor_info_t *sensor_info);

static SENSOR_CONFIG_FUNC sensor_config_index_funcs[B_CONFIG_INDEX_MAX] = {
	[B_AE_DISABLE] = sensor_config_index_ae_disable,
	[B_AWB_DISABLE] = sensor_config_index_awb_disable,
	[B_TEST_PATTERN] = sensor_config_index_test_pattern,
	[B_FLIP] = sensor_config_index_filp_setting,
	[B_MIRROR] = sensor_config_index_mirror_setting,
	[B_TRIG_STANDARD] = sensor_config_index_trig_mode,
	[B_TRIG_SHUTTER_SYNC] = sensor_config_index_trig_shutter_mode,
	[B_EMBEDDED_MODE] = sensor_config_index_embedded_data,
	[B_EMBEDDED_DATA] = sensor_config_index_embedded_data,
	[B_DUAL_ROI] = sensor_config_index_odd_even_frame,
	[B_PWL_24BIT] = sensor_config_index_bit_valid,
};

static sensor_info_ex_t sensor_info_exs[CAM_MAX_NUM];

uint32_t ae_vs_line_disable = 0;
static uint32_t ae_enable = HAL_AE_LINE_GAIN_CONTROL;
static uint32_t awb_enable = HAL_AWB_CCT_CONTROL;   // HAL_AWB_CCT_CONTROL;
static uint32_t ae_reg_array[CAM_MAX_NUM][BUF_LEN];
static uint32_t ae_odd_reg_array[CAM_MAX_NUM][BUF_LEN] = {0};
static uint32_t ae_even_reg_array[CAM_MAX_NUM][BUF_LEN] = {0};
static uint32_t bak_ae_reg_array[CAM_MAX_NUM][BUF_LEN] = {0};
static uint32_t bak_ae_odd_reg_array[CAM_MAX_NUM][BUF_LEN] = {0};
static uint32_t bak_ae_even_reg_array[CAM_MAX_NUM][BUF_LEN] = {0};
static uint32_t awb_reg_array[CAM_MAX_NUM][BUF_LEN];
static uint32_t bak_awb_reg_array[CAM_MAX_NUM][BUF_LEN] = {0};
static uint32_t diag_mask[CAM_MAX_NUM];
static uint32_t pre_awb_disable[CAM_MAX_NUM];
static uint32_t i2c_awb_optimize[CAM_MAX_NUM];
static uint32_t extra_mode[CAM_MAX_NUM];
static int32_t config_index[CAM_MAX_NUM];
static uint32_t again_tmp_buf[CAM_MAX_NUM];
static uint32_t dgain_tmp_buf[CAM_MAX_NUM];
static uint32_t line_tmp_buf[CAM_MAX_NUM];
static uint32_t rgain_tmp_buf[CAM_MAX_NUM];
static uint32_t bgain_tmp_buf[CAM_MAX_NUM];
static uint32_t grgain_tmp_buf[CAM_MAX_NUM];
static uint32_t gbgain_tmp_buf[CAM_MAX_NUM];
static int32_t ae_reg_state[CAM_MAX_NUM] = {0};
static int32_t awb_reg_state[CAM_MAX_NUM] = {0};
static sensor_turning_data_t turning_data;
static sensor_pll_data_t sensor_pll_data;
static uint16_t dcg_add_vs_line_max[CAM_MAX_NUM];

static int group_hold_start(hal_control_info_t *info);
static int group_hold_end(hal_control_info_t *info);
static int write_ae_reg(hal_control_info_t *info);
static int write_awb_reg(hal_control_info_t *info);

static int32_t cam_setting_to_crc(int32_t reg_width, int32_t setting_size, uint32_t *cam_setting, uint8_t *crc_array)
{
    int32_t i, len;
    if (reg_width == REG16_VAL16) {
        for (i = 0; i < setting_size; i++) {
            crc_array[4*i] = cam_setting[2*i] >> 8;
            crc_array[4*i+1] = cam_setting[2*i] & 0xff;
            crc_array[4*i+2] = cam_setting[2*i+1] >> 8;
            crc_array[4*i+3] = cam_setting[2*i+1] & 0xff;
        }
        len = setting_size >> 2;
    } else if (reg_width == REG16_VAL8) {
        for (i = 0; i < setting_size; i++) {
            crc_array[3*i] = cam_setting[2*i] >> 8;
            crc_array[3*i+1] = cam_setting[2*i] & 0xff;
            crc_array[3*i+2] = cam_setting[2*i+1];
        }
        len = setting_size * 3;
    } else {
        for (i = 0; i < setting_size; i++) {
            crc_array[2*i] = cam_setting[2*i];
            crc_array[2*i+1] = cam_setting[2*i+1];
        }
        len = setting_size * 2;
    }
    return len;
}

static uint16_t cam_crc16(uint16_t crc, uint8_t const *buffer, size_t len)
{
    int32_t i;
    for (; len > 0; len--) {
        crc = crc ^ (*buffer++ << 8);
        for (i = 0; i < 8; i++) {
            if (crc & 0x8000)
                crc = (crc << 1) ^ CRC16_POLY;
            else
                crc <<= 1;
        }
        crc &= 0xffff;
    }
    return(crc);
}

static int32_t sensor_config_index_bit_valid(sensor_info_t *sensor_info)
{
	return 0;
}

static int32_t sensor_config_index_ae_disable(sensor_info_t *sensor_info)
{
	ae_enable = ~HAL_AE_LINE_GAIN_CONTROL;
	return RET_OK;
}

static int32_t sensor_config_index_awb_disable(sensor_info_t *sensor_info)
{
	awb_enable = ~HAL_AWB_CCT_CONTROL;
	return RET_OK;
}

/* Enable ovx8d test pattern */
static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;

	setting_size = sizeof(ovx8d_test_pattern)/sizeof(uint32_t)/2;
	vin_info("test pattern init!\n");
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
			      setting_size, ovx8d_test_pattern);
	if (ret < 0)
		vin_err("config test pattern fail!!!\n");
	return ret;
}

/* Eable ovx8d flip */
static int32_t sensor_config_index_filp_setting(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t flip, val;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	val = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num,
					   sensor_addr, 0x4640U);
	if (val < 0) {
		vin_err("sensor %s read flip pattern setting error\n",
			sensor_info->sensor_name);
		return val;
	}
	val |= BIT(1);
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_addr,
					   0x4640U, val);
	if (ret < 0)
		vin_err("sensor %s write flip pattern setting error\n",
			sensor_info->sensor_name);

	flip = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num,
					   sensor_addr, OV_MIRROR_FLIP);
	if (flip < 0) {
		vin_err("sensor %s read flip pattern setting error\n",
			sensor_info->sensor_name);
		return flip;
	}
	flip |= BIT(2);
	vin_info("ov_mirror_flip 0x%02x\n", flip);
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_addr,
					   OV_MIRROR_FLIP, flip);
	if (ret < 0)
		vin_err("sensor %s write flip pattern setting error\n",
			sensor_info->sensor_name);
	return ret;
}

/* Eable ovx8d mirror */
static int32_t sensor_config_index_mirror_setting(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t mirror;
	int32_t setting_size = 0;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	mirror = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num,
					     sensor_addr, OV_MIRROR_FLIP);
	if (mirror < 0) {
		vin_err("sensor %s read mirror pattern setting error\n",
			sensor_info->sensor_name);
		return mirror;
	}
	mirror &= ~BIT(5);
	vin_info("ov_mirror_flip 0x%02x\n", mirror);
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_addr,
					   OV_MIRROR_FLIP, mirror);
	if (ret < 0) {
		vin_err("sensor %s write mirror pattern setting error\n",
			sensor_info->sensor_name);
		return ret;
	}

	setting_size = sizeof(ovx8d_disable_mirror_func)/sizeof(uint32_t)/2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
			      setting_size, ovx8d_disable_mirror_func);
	if (ret < 0) {
		vin_err("sensor %s write ovx8d_disable_mirror_func error\n",
			sensor_info->sensor_name);
	}
	return ret;
}

static int32_t sensor_config_index_odd_even_frame(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;

	setting_size = sizeof(ovx8d_odd_even_frame_setting)/sizeof(uint32_t)/2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
			      setting_size, ovx8d_odd_even_frame_setting);
	if (ret < 0) {
		vin_err("sensor %s write ovx8d_odd_even_frame_setting error\n",
			sensor_info->sensor_name);
	}
	return ret;
}

static int32_t sensor_adjust_exposure_point(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t vts_v, init_row_cnt, sync_row_cnt;

	vts_v = hb_vin_i2c_read_reg16_data16(sensor_info->bus_num,
		sensor_info->sensor_addr, OV_VTS);
	if (vts_v < 0) {
		vin_err("port_%d read vts error\n", sensor_info->port);
		return vts_v;
	}
	init_row_cnt = hb_vin_i2c_read_reg16_data16(sensor_info->bus_num,
		sensor_info->sensor_addr, OV_TC_R_INIT_MAIN);
	if (init_row_cnt < 0) {
		vin_err("port_%d read init_row_cnt error\n", sensor_info->port);
		return init_row_cnt;
	}

	sync_row_cnt = vts_v - init_row_cnt;
	vin_dbg("port:%d %s adjust exp point write 0x3882 val: 0x%x\n",
		sensor_info->port, sensor_info->sensor_name, sync_row_cnt);
	ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num,
		sensor_info->sensor_addr, OV_SYNC_ROW_CNT_ADJ, sync_row_cnt);
	if (ret < 0)
		vin_err("port_%d write sync_row_cnt error\n", sensor_info->port);
	return ret;
}

/* Enable ovx8d frame sync mode */
static int32_t sensor_config_index_trig_mode(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t trig_pin_num = 0;
	int32_t setting_size = 0;
	int32_t ser_trig_mfp;
	uint8_t gpio_id;
	maxdes_ops_t *maxops;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	if (deserial_if != NULL) {
		maxops = DESERIAL_MAXOPS(deserial_if);
		ser_trig_mfp = vin_sensor_emode_parse(sensor_info, 'T');
		if (ser_trig_mfp < 0) {
			vin_err("sensor_mode_parse trig pin fail\n");
			return ret;
		}
		for (int32_t i = 0; i < DES_LINK_NUM_MAX; i++)
			if (TRIG_PIN(deserial_if, i) >= 0)
				trig_pin_num++;

		if (trig_pin_num == 1)
			gpio_id = 1;
		else
			gpio_id = sensor_info->deserial_port;

		ret = maxops->mfp_cfg(deserial_if, GPIO_TX_GMSL, gpio_id, sensor_info->deserial_port);
		if (ret < 0) {
			vin_err("%s mfp trig config fail!!!\n", deserial_if->deserial_name);
			return ret;
		}
#ifdef RLC_SERDES_SUPPORT
		ret = vin_sensor_emode_parse(sensor_info, 'K');
		if (ret == 2) //Use rmesi serdes
			ret = rlc_serial_mfp_config(sensor_info->bus_num, serial_addr,
					ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
		else
#endif
			ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
					ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
		if (ret < 0) {
			vin_err("serial mfp config fail\n");
			return ret;
		}
	} else {
		   vin_dbg("deserial_if is NULL, must be direct connect\n");
	}

	setting_size = sizeof(ovx8d_trigger_arbitrary_mode_setting)/sizeof(uint16_t)/2;
	for(int32_t i = 0; i < setting_size; i++) {
		ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_addr,
						   ovx8d_trigger_arbitrary_mode_setting[i*2],
						   ovx8d_trigger_arbitrary_mode_setting[i*2 + 1]);
		if (ret < 0) {
			vin_err("%d : standard trigger %s fail\n", __LINE__,
				sensor_info->sensor_name);
			return ret;
		}
	}

	ret = sensor_adjust_exposure_point(sensor_info);
	if (ret < 0) {
		vin_err("%d : sensor_adjust_exposure_point %s err\n",
			sensor_info->port, sensor_info->sensor_name);
		return ret;
	}

	return ret;
}

/* Enable ovx8d line shutter sync mode */
static int32_t sensor_config_index_trig_shutter_mode(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t trig_pin_num = 0;
	int32_t setting_size = 0;
	int32_t ser_trig_mfp;
	uint8_t gpio_id;
	maxdes_ops_t *maxops;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	if (deserial_if != NULL) {
		maxops = DESERIAL_MAXOPS(deserial_if);
		ser_trig_mfp = vin_sensor_emode_parse(sensor_info, 'T');
		if (ser_trig_mfp < 0) {
			vin_err("sensor_mode_parse trig pin fail\n");
			return ret;
		}
		for (int32_t i = 0; i < DES_LINK_NUM_MAX; i++)
			if (TRIG_PIN(deserial_if, i) >= 0)
				trig_pin_num++;

		if (trig_pin_num == 1)
			gpio_id = 1;
		else
			gpio_id = sensor_info->deserial_port;

		ret = maxops->mfp_cfg(deserial_if, GPIO_TX_GMSL, gpio_id, sensor_info->deserial_port);
		if (ret < 0) {
			vin_err("%s mfp trig config fail!!!\n", deserial_if->deserial_name);
			return ret;
		}
#ifdef RLC_SERDES_SUPPORT
		int32_t ser_model;
		ser_model = vin_sensor_emode_parse(sensor_info, 'S');
		if ((vin_sensor_emode_parse(sensor_info, 'K') == 2) && (ser_model != MAX96717))
			ret = rlc_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
		else
#endif
			ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
					ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
		if (ret < 0) {
			vin_err("serial mfp config fail\n");
			return ret;
		}
	} else {
		   vin_dbg("deserial_if is NULL, must be direct connect\n");
	   }


	setting_size = sizeof(ovx8d_trigger_arbitrary_mode_setting)/sizeof(uint16_t)/2;
	for(int32_t i = 0; i < setting_size; i++) {
		ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_addr,
						   ovx8d_trigger_arbitrary_mode_setting[i*2],
						   ovx8d_trigger_arbitrary_mode_setting[i*2 + 1]);
		if (ret < 0) {
			vin_err("%d : standard trigger %s fail\n", __LINE__,
				sensor_info->sensor_name);
			return ret;
		}
	}

	vin_info("%s disable ae vs_line\n", sensor_info->sensor_name);
	ae_vs_line_disable = 1;

	ret = sensor_adjust_exposure_point(sensor_info);
	if (ret < 0) {
		vin_err("%d : sensor_adjust_exposure_point %s err\n",
			sensor_info->port, sensor_info->sensor_name);
		return ret;
	}

	return ret;
}

static int32_t sensor_config_index_embedded_data(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	int32_t emb_row = 0, statistics_row = 0, emb_mode = 0;

	if (SENSOR_CONFIG_ISEN(sensor_info, EMBEDDED_MODE)) {
		emb_mode = 1;  // eemb mode
	}
	ret = sensor_param_parse(sensor_info, "sensor_debug/emb_row", ISINT, &emb_row);
	if ((ret < 0) || (emb_row <= 2))  {
		vin_info("%s en 2 front emb rows !\n", __func__);
		emb_row = 2;
		x8d_emb_data_rows_setting[1] = 0x28;  // 2 front emb rows
	} else if (emb_row <=  4) {
		vin_info("%s en 2 front emb + 2 end emb rows !\n", __func__);
		emb_row = 4;
		x8d_emb_data_rows_setting[1] = 0x38;  // 2 front emb rows + 2 end emb rows
	} else if (emb_row <=  6) {
		vin_info("%s en 2 front emb + 2 statistics + 2 end emb rows !\n", __func__);
		emb_row = 4;
		statistics_row = 2;
		x8d_emb_data_rows_setting[1] = 0x38;  // 2 front emb rows + 2 end emb rows
		x8d_emb_data_rows_setting[7] = 0x57;  // 2 statistics rows
	} else {
		vin_info("%s others config, en 2 front emb + 2 statistics rows !\n", __func__);
		emb_row = 2;
		statistics_row = 2;
		x8d_emb_data_rows_setting[1] = 0x28;  // 2 front emb rows
		x8d_emb_data_rows_setting[7] = 0x57;  // 2 statistics rows
	}

	if (emb_mode == 1) {
		vin_info("%s config emb or statistics datatype 0x12 !\n", __func__);
		x8d_emb_data_rows_setting[3] = 0x12;  // 0x430D
		x8d_emb_data_rows_setting[5] = (emb_row == 4) ? 0x12 : 0x94;  // 0x430E
		x8d_emb_data_rows_setting[7] = (statistics_row == 2) ? 0x52 : 0x17;  // 0x430F
	}

	if (emb_row != 2 || statistics_row != 0) {
		x8d_emb_data_rows_setting[9] = 0xcd;
		x8d_emb_data_rows_setting[11] = 0x40;
		x8d_emb_data_rows_setting[13] = 0x03;
	}

	setting_size = sizeof(x8d_emb_data_rows_setting)/sizeof(uint32_t)/2;
	vin_info("%s emb_datatype: %s, emb_row: %d, statistics_row: %d, setting_size: %d !\n",
			__func__, emb_mode ? "0x12" : "0x2c", emb_row, statistics_row, setting_size);
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
			      setting_size, x8d_emb_data_rows_setting);
	if (ret < 0) {
		vin_err("sensor %s write x8d_emb_data_rows_setting error !\n",
			sensor_info->sensor_name);
	}
	return ret;
}

static int32_t hb_e2prom_read_data(int32_t i2c_num, int32_t byte_num, int32_t base_addr,
			    uint8_t eeprom_i2c_addr, uint64_t *data)
{
	int32_t i, val;
	uint64_t ret = 0;
	for (i = 0; i < byte_num; i ++) {
		val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, REG16_VAL8,
				base_addr + i);
		if (val < 0) {
			vin_err("i2c read fail i2c%d addr:0x%x ret:%d\n", i2c_num,
					base_addr + i, val);
			return -RET_ERROR;
		}
		val &= 0xff;
		ret <<= 8;
		ret |= val;
	}
	*data = ret;
	return RET_OK;
}

/* Sensor awb debug */
static int32_t sensor_awb_info_set(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;

	extra_mode[sensor_info->port] = sensor_info->extra_mode;

	ret = sensor_param_parse(sensor_info, "sensor_debug/pre_awb_disable", ISINT,
			&pre_awb_disable[sensor_info->port]);
	if (ret < 0) {
		pre_awb_disable[sensor_info->port] = 0;
	} else if (pre_awb_disable[sensor_info->port]) {
		vin_info("The pre awb is disabled");
	}
	return 0;
}

/* Sensor awb optimize */
static void sensor_awb_optimize_check(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;

	ret = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr, OV_AWB_COPY_MODE);
	if (ret < 0) {
		vin_warn("port [%d] i2c awb ctrl read 0x%x failed\n", sensor_info->port, OV_AWB_COPY_MODE);
	} else if ((ret & 0x02) == 0x02) {
		vin_info("port [%d] i2c awb ctrl 0x%x=0x%x optimize\n", sensor_info->port, OV_AWB_COPY_MODE, ret);
		i2c_awb_optimize[sensor_info->port] = 1;
	}
}

/* Sensor diag_mask */
static void sensor_config_debug_mask(sensor_info_t *sensor_info)
{
	int8_t sensor_group_hold_disable = 0, sccb_i2c_en = 0;
	int32_t ret;
	sensor_info_ex_t *sensor_info_ex = &sensor_info_exs[sensor_info->dev_port];

	/* Group hold config parse*/
	ret = sensor_param_parse(sensor_info, "sensor_debug/group_hold_disable", ISINT,
			&sensor_group_hold_disable);
	if (ret < 0) {
		sensor_info_ex->diag_mask.sensor_group_hold_off = 1;
	} else {
		sensor_info_ex->diag_mask.sensor_group_hold_off = sensor_group_hold_disable;
	}
	/* Sccb crc check config parse */
	ret = sensor_param_parse(sensor_info, "sensor_debug/sccb_crc", ISINT,
			&sccb_i2c_en);
	if (ret < 0) {
		sccb_i2c_en = 0;
	}
	sensor_info_ex->diag_mask.sensor_i2c_crc = sccb_i2c_en;

	if (sensor_info_ex->diag_mask.sensor_group_hold_off)
		vin_info("port [%d] sensor_group_hold is disable\n", sensor_info->port);
	if (sensor_info_ex->diag_mask.sensor_i2c_crc)
		vin_info("port [%d] sensor_i2c_crc is enable\n", sensor_info->port);
	diag_mask[sensor_info->dev_port] = sensor_info_ex->diag_mask.value;
}

static int32_t ovx8d_config_crop_feature(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK, setting_size = 0;
	uint32_t width, height, start;
	int32_t crop_offset_x = 0, crop_offset_y = 0;
	uint32_t *pdata = NULL;
	uint32_t bus = sensor_info->bus_num;
	uint32_t sensor_addr = sensor_info->sensor_addr;
	width = sensor_info->width;
	height = sensor_info->height;

	if (width == 0u || height == 0u)
		return ret;

	width = ALIGN_4(width);
	height = ALIGN_4(height);
	ret = sensor_param_parse(sensor_info, "sensor_debug/crop_offset_x", ISINT,
			&crop_offset_x);
	if (ret < 0) {
		crop_offset_x = -1;
		vin_info("no crop_offset_x prase\n");
	}

	ret = sensor_param_parse(sensor_info, "sensor_debug/crop_offset_y", ISINT,
			&crop_offset_y);
	if (ret < 0) {
		crop_offset_y = -1;
		vin_info("no crop_offset_y prase\n");
	}

	if (crop_offset_x < 0 && crop_offset_y < 0) {
		// no offset, center crop
		if (width > 3840u) {
			vin_err("under total:%d width:%d, not support x_offset:%d \n",
					3856, width, crop_offset_x);
			return -1;
		}
		if (height > 2160u) {
			vin_err("under total:%d height:%d, not support y_offset:%d \n",
					2176, height, crop_offset_y);
			return -1;
		}

		start = (3856u / 2u) - (width / 2u);
		ovx8d_crop_setting[11] = width >> 8u;  // width_h;
		ovx8d_crop_setting[13] = width & 0xffu;  // width_l;
		ovx8d_crop_setting[3] = start >> 8u;
		ovx8d_crop_setting[5] = start & 0xffu;

		start = (2176u / 2u) - (height / 2u);
		ovx8d_crop_setting[15] = height >> 8u;  // height_h;
		ovx8d_crop_setting[17] = height & 0xffu;  // height_l;
		ovx8d_crop_setting[7] = start >> 8u;
		if (sensor_info->config_index & FLIP) {
			ovx8d_crop_setting[9] = (start & 0xffu) / 2;
		} else {
			ovx8d_crop_setting[9] = start & 0xffu;
		}
	} else if (crop_offset_x > 0 && crop_offset_y > 0) {
		if (ALIGN_4(crop_offset_x) + width > 3856u - 8u) {
			// (0x3810~1) <= (0x3804~5) - (0x3800~1) + 1 - 24 - (0x3808~9)
			vin_err("under total:%d width:%d, not support x_offset:%d \n",
					3848, width, ALIGN_4(crop_offset_x));
			return -1;
		}
		if (ALIGN_4(crop_offset_y) + height > 2176u - 12u) {
			// (0x3812~3) <= (0x3806~7) - (0x3802~3) + 1 - 4 - (0x380a~b)
			vin_err("under total:%d height:%d, not support y_offset:%d \n",
					2164, height, ALIGN_4(crop_offset_y));
			return -1;
		}
		ovx8d_crop_setting[11] = width >> 8u;  //  width_h;
		ovx8d_crop_setting[13] = width & 0xffu;  //  width_l;
		ovx8d_crop_setting[3] = ALIGN_4(crop_offset_x) >> 8u;  // offset_h
		ovx8d_crop_setting[5] = ALIGN_4(crop_offset_x) & 0xffu;  //  offset_l

		ovx8d_crop_setting[15] = height >> 8u;  // height_h;
		ovx8d_crop_setting[17] = height & 0xffu;  // height_l;
		ovx8d_crop_setting[7] = ALIGN_4(crop_offset_y) >> 8u;  // offset_h
		ovx8d_crop_setting[9] = ALIGN_4(crop_offset_y) & 0xffu;  //  offset_l
	} else {
		vin_err("not support this crop offset config\n");
		return -1;
	}
	ovx8d_crop_setting[19] = width / 240u * 10u;  // vfifo Hsize0 start
	ovx8d_crop_setting[21] = width / 240u * 10u;  // vfifo Hszie1 start
	vin_dbg("config crop width_h: 0x%x, width_l: 0x%x, start_h: 0x%x, start_l: 0x%x\n",
			ovx8d_crop_setting[11], ovx8d_crop_setting[13],
			ovx8d_crop_setting[3], ovx8d_crop_setting[5]);
	vin_dbg("config crop height_h: 0x%x, height_l: 0x%x, start_h: 0x%x, start_l: 0x%x\n",
			ovx8d_crop_setting[15], ovx8d_crop_setting[17],
			ovx8d_crop_setting[7], ovx8d_crop_setting[9]);

	pdata = ovx8d_crop_setting;
	setting_size = sizeof(ovx8d_crop_setting)/sizeof(uint32_t)/2UL;
	ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("config rectangle error\n");
		return ret;
	}
	vin_info("prot:%d ovx8d image size %d x %d crop config success\n", sensor_info->port, width, height);
	return ret;
}

static int32_t ovx8d_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK, vc;
	int32_t setting_size = 0;
	uint32_t serial_addr = sensor_info->serial_addr;
	uint32_t sensor_addr = sensor_info->sensor_addr;
	uint32_t bus = sensor_info->bus_num;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t val = 0;

	ret = vin_sensor_emode_parse(sensor_info, 'R');
	if (ret == -FLAG_NOT_FIND) {
		vin_info("port:%02d reset pin not find, now set software rst\n", sensor_info->port);
		setting_size = sizeof(ovx8d_init_setting_rst)/sizeof(uint32_t)/2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
					SENSOR_REG_WIDTH,
					setting_size, ovx8d_init_setting_rst);
		if (ret < 0) {
			vin_err("senor %s write rst setting error\n", sensor_info->sensor_name);
			return ret;
		}
		usleep(10*1000);
	}
	if (sensor_info->sensor_mode == PWL_M) {
		if (sensor_info->extra_mode == OMNIVISION_M24F120D12_S1R0T8E5) {
			setting_size = sizeof(ovx8d_hdr_4exp_30fps_init_setting_r1a)/sizeof(uint32_t)/2;
			ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size,
							ovx8d_hdr_4exp_30fps_init_setting_r1a);
			if (ret < 0) {
				vin_err("ovx8d_hdr_4exp_30fps_init_setting_r1a error\n");
				return ret;
			}
		} else if ((sensor_info->extra_mode == SUNNY_M24F120D12_S1R0T4E6)) {
			setting_size = sizeof(ovx8d_hdr_4exp_30fps_init_setting_r1b)/sizeof(uint32_t)/2;
			ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size,
							ovx8d_hdr_4exp_30fps_init_setting_r1b);
			if (ret < 0) {
				vin_err("ovx8d_hdr_4exp_30fps_init_setting_r1b error\n");
				return ret;
			}
		} else if ((sensor_info->extra_mode == LCE_M24F121D12_S1R0T8E6) ||
			(sensor_info->extra_mode == BRANDY_M24F120D12_S1R0T8E5) ||
			(sensor_info->extra_mode == BRANDY_M24F30D12_S1R0T8E5)) {
			setting_size = sizeof(ovx8d_hdr_4exp_30fps_init_setting_r1d)/sizeof(uint32_t)/2;
			ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size,
							ovx8d_hdr_4exp_30fps_init_setting_r1d);
			if (ret < 0) {
				vin_err("ovx8d_hdr_4exp_30fps_init_setting_r1d error\n");
				return ret;
			}

			//disable rowid/colid output
			if (sensor_info->extra_mode == LCE_M24F121D12_S1R0T8E6)
			ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr,
				OVX8D_FORMAT_REG_11, DISABLE_RCID_OUTPUT_VALUE);
			if (ret < 0) {
				vin_err("disable rowid/colid output failed\n");
				return ret;
			}
		} else if ((sensor_info->extra_mode == OFILM_M24F120D12)) {
			setting_size = sizeof(ovx8d_hdr_4exp_30fps_init_setting_r1d_direct)/sizeof(uint32_t)/2;
			ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size,
							ovx8d_hdr_4exp_30fps_init_setting_r1d_direct);
			if (ret < 0) {
				vin_err("ovx8d_hdr_4exp_30fps_init_setting_r1d_direct error\n");
				return ret;
			}
		} else if ((sensor_info->extra_mode == BS_M25F120D12B3_S1R0T1E7)) {
			setting_size = sizeof(ovx8d_hdr_4exp_30fps_init_setting_r1d_bs_25m)/sizeof(uint32_t)/2;
			vin_info("port[%d] write ovx8d_hdr_4exp_30fps_init_setting_r1d_bs_25m setting_size = %d\n",
				sensor_info->port, setting_size);
			ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size,
							ovx8d_hdr_4exp_30fps_init_setting_r1d_bs_25m);
			if (ret < 0) {
				vin_err("ovx8d_hdr_4exp_30fps_init_setting_r1d_bs_25m error\n");
				return ret;
			}
		} else if ((sensor_info->extra_mode == BSR1B_M25F120D12B3_S1R0T1E7)) {
			setting_size = sizeof(ovx8d_hdr_4exp_30fps_init_setting_r1b_bs_25m)/sizeof(uint32_t)/2;
			vin_info("port[%d] write ovx8d_hdr_4exp_30fps_init_setting_r1b_bs_25m setting_size = %d\n",
				sensor_info->port, setting_size);
			ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size,
							ovx8d_hdr_4exp_30fps_init_setting_r1b_bs_25m);
			if (ret < 0) {
				vin_err("ovx8d_hdr_4exp_30fps_init_setting_r1b_bs_25m error\n");
				return ret;
			}
#if RLC_SERDES_SUPPORT
		} else if ((sensor_info->extra_mode == JGET_M24F120D12_K2S4R0T8E6) ||
			(sensor_info->extra_mode == LCELOWSPEED_M24F121D12_K2S1R0T8E6)) {
			setting_size = sizeof(ovx8d_hdr_4exp_20fps_632mbps_init_setting_r1d)/sizeof(uint32_t)/2;
			vin_info("port[%d] write ovx8d_hdr_4exp_20fps_632mbps_init_setting_r1d setting_size = %d\n",
				sensor_info->port, setting_size);
			ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size,
							ovx8d_hdr_4exp_20fps_632mbps_init_setting_r1d);
			if (ret < 0) {
				vin_err("ovx8d_hdr_4exp_20fps_632mbps_init_setting_r1d error\n");
				return ret;
			}
#endif
		} else {
			vin_err("sensor%d %s extra_mode %d not support\n", sensor_info->port,
				sensor_info->sensor_name, sensor_info->extra_mode);
			return -RET_ERROR;
		}
	} else {
		vin_err("sensor mode %d is err\n", sensor_info->sensor_mode);
		return -RET_ERROR;
	}

	if (deserial_if != NULL) {
		if (deserial_if->deserial_attr & DES_ATTR_TUNNEL_ENABLE) {
			vc = DES_LINK_MAP_VC(deserial_if->link_map, sensor_info->deserial_port);
			val = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr, OVX8D_MIPI_CTRL13_VC);
			if (vc != -1 && ((val & 0x3) != vc)) {
				ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr, OVX8D_MIPI_CTRL13_VC, vc);
				if (ret < 0) {
					vin_err("sensor %s write vc setting failed\n",
							sensor_info->sensor_name);
					return ret;
				}
				vin_info("sensor%d %s link%d set vc %d\n", sensor_info->port, sensor_info->sensor_name, sensor_info->deserial_port, vc);
			}
			//fix the frame number to zero for tunnel report seq fatal
			ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr,
				OVX8D_MIPI_CTRL4C, 0x1);
		}
	}

	// fps modify
	if (((sensor_info->fps >= 1) && (sensor_info->fps < 30))) {
#ifdef RLC_SERDES_SUPPORT
		if ((sensor_info->extra_mode != JGET_M24F120D12_K2S4R0T8E6) &&
			(sensor_info->extra_mode != LCELOWSPEED_M24F121D12_K2S1R0T8E6)) {
#endif
#ifdef FPS_HTS
			char init_d[3];
			uint32_t hts_v, hts_vs, hts_s, vs_fine, target_fps = sensor_info->fps;

			ret = hb_vin_i2c_read_block_reg16(sensor_info->bus_num, (uint8_t)sensor_info->sensor_addr,
					OV_HTS_DCG, init_d, 2);
			hts_v = (init_d[0] << 8) | init_d[1];
			ret = hb_vin_i2c_read_block_reg16(sensor_info->bus_num, (uint8_t)sensor_info->sensor_addr,
					OV_HTS_VS, init_d, 2);
			hts_vs = (init_d[0] << 8) | init_d[1];
			if (target_fps == 12) /* 12 as 12.5 fps */
				hts_s = ((hts_v + hts_vs) * 60 / (target_fps * 2 + 1)) - hts_v;
			else
				hts_s = ((hts_v + hts_vs) * 30 / target_fps) - hts_v;
			vs_fine = (uint32_t)((uint32_t)(981 * 16 / (hts_v + hts_s)) * 16.2);
			vin_info("sensor%d %s %dfps setting, hts vs %d to %d fine %d!\n",
					sensor_info->port, sensor_info->sensor_name, target_fps, hts_vs, hts_s, vs_fine);
			ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num, sensor_info->sensor_addr,
					OV_HTS_VS, hts_s);
			if (ret >= 0)
				ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr,
						OV_VS_EXPO_FINE, vs_fine);
#else
			char init_d[3];
			uint32_t vts_v, vts_s, target_fps = sensor_info->fps;

			ret = hb_vin_i2c_read_block_reg16(sensor_info->bus_num, (uint8_t)sensor_info->sensor_addr,
					OV_VTS, init_d, 2);
			vts_v = (init_d[0] << 8) | init_d[1];
			if (target_fps == 12) /* 12 as 12.5 fps */
				vts_s = vts_v * 60 / (target_fps * 2 + 1);
			else
				vts_s = vts_v * 30 / target_fps;
			vin_info("sensor%d %s %dfps setting, vts %d to %d!\n",
					sensor_info->port, sensor_info->sensor_name, target_fps, vts_v, vts_s);
			ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num, sensor_info->sensor_addr,
					OV_VTS, vts_s);
#endif
			if (ret < 0)
				vin_err("write register error\n");
#ifdef RLC_SERDES_SUPPORT
		}
#endif
	} else if (sensor_info->fps != 30) {
		vin_err("sensor%d %s %dfps not support\n",
			sensor_info->port, sensor_info->sensor_name, sensor_info->fps);
		return -RET_ERROR;
	}
	vin_info("port:%02d config_index = %d\n", sensor_info->port, sensor_info->config_index);

	ret = ovx8d_config_crop_feature(sensor_info);
	if (ret < 0) {
		vin_err("%s sensor special timing error\n", sensor_info->sensor_name);
		return ret;
	}

	ret = sensor_config_do(sensor_info, CONFIG_INDEX_ALL, sensor_config_index_funcs);
	if (ret < 0) {
		vin_err("sensor config_index do fail!!!\n");
		return ret;
	}

	return ret;
}
static int32_t sensor_poweron(sensor_info_t *sensor_info)
{
	int32_t gpio, ret = RET_OK;

	if(sensor_info->power_mode) {
		for(gpio = 0; gpio < sensor_info->gpio_num; gpio++) {
			if(sensor_info->gpio_pin[gpio] != -1) {
				ret = vin_power_ctrl(sensor_info->gpio_pin[gpio],
						     sensor_info->gpio_level[gpio]);
				usleep(sensor_info->power_delay *1000);
				ret |= vin_power_ctrl(sensor_info->gpio_pin[gpio],
						      1-sensor_info->gpio_level[gpio]);
				if(ret < 0) {
					vin_err("vin_power_ctrl fail\n");
					return -HB_CAM_SENSOR_POWERON_FAIL;
				}
				usleep(100*1000);
			}
		}
	}
	return ret;
}

static void sensor_common_data_init(sensor_info_t *sensor_info,
		sensor_turning_data_t *turning_data)
{
	turning_data->bus_num = sensor_info->bus_num;
	turning_data->bus_type = sensor_info->bus_type;
	turning_data->port = sensor_info->port;
	turning_data->reg_width = sensor_info->reg_width;
	turning_data->mode = sensor_info->sensor_mode;
	turning_data->sensor_addr = sensor_info->sensor_addr;
	turning_data->sensor_data.fps = sensor_info->fps;
	strncpy(turning_data->sensor_name, sensor_info->sensor_name,
		sizeof(turning_data->sensor_name) - 1);
	return;
}

static int32_t sensor_param_init(sensor_info_t *sensor_info,
			sensor_turning_data_t *turning_data)
{
	int32_t ret = RET_OK;
	uint16_t x0, y0, x1, y1, width, height;
	uint16_t vts, hts_dcg, hts_vs;
	uint16_t pll2_prediv0, pll2_mult, pll2_divsyspre;
	uint16_t pll2_vco, pll2_sclk, pll2_divsys_index, pll2_pre_div_index;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	float pll2_prediv, pll2_divsys, row_time, fps;
	float pll2_pre_div_array[] = {1, 1.5, 2, 2.5, 3, 4, 6, 8};
	float pll2_tc_divider_array[] = {1, 1.5, 2, 2.5, 3, 3.5, 4, 4.5, 5};
	int32_t bayer_pattern;
	uint32_t emb_flag;

	vts = hb_vin_i2c_read_reg16_data16(sensor_info->bus_num, sensor_addr, OV_VTS);
	turning_data->sensor_data.VMAX  = vts;
	hts_dcg = hb_vin_i2c_read_reg16_data16(bus, sensor_addr, OV_HTS_DCG);
	hts_vs = hb_vin_i2c_read_reg16_data16(bus, sensor_addr, OV_HTS_VS);
	width = hb_vin_i2c_read_reg16_data16(bus, sensor_addr, OV_X_OUTPUT);
	height = hb_vin_i2c_read_reg16_data16(bus, sensor_addr, OV_Y_OUTPUT);

	turning_data->sensor_data.HMAX = hts_dcg + hts_vs;
	turning_data->sensor_data.active_width = width;
	turning_data->sensor_data.active_height = height;
	turning_data->sensor_data.gain_max = 1024 * 8192;
	turning_data->sensor_data.analog_gain_max = 1024*8192;
	turning_data->sensor_data.digital_gain_max = 1024*8192;
	turning_data->sensor_data.exposure_time_min = DCG_LOFIC_LINE_MIN;

	pll2_prediv0 = (hb_vin_i2c_read_reg16_data8(bus, sensor_addr,
		OV_PLL2_PREDIV0) >> 7) + 1;
	pll2_pre_div_index = hb_vin_i2c_read_reg16_data8(bus, sensor_addr,
		OV_PLL2_PREDIV) & 0x7;
	if (pll2_pre_div_index >= (sizeof(pll2_pre_div_array) / sizeof(pll2_pre_div_array[0])))
		pll2_pre_div_index = 0;
	pll2_prediv = pll2_pre_div_array[pll2_pre_div_index];
	pll2_mult = hb_vin_i2c_read_reg16_data16(bus, sensor_addr,
		OV_PLL2_MULT) & 0x3FF;
	pll2_divsyspre = (hb_vin_i2c_read_reg16_data8(bus, sensor_addr,
						      OV_PLL2_DIVSYSPRE) & 0xF) + 1;
	pll2_divsys_index = hb_vin_i2c_read_reg16_data8(bus, sensor_addr, OV_PLL2_DIVSYS) & 0xF;
	if (pll2_divsys_index >= (sizeof(pll2_tc_divider_array) / sizeof(pll2_tc_divider_array[0])))
		pll2_divsys_index = 0;
	pll2_divsys = pll2_tc_divider_array[pll2_divsys_index];

	if (sensor_info->sensor_clk <= 0) {
		ret = vin_sensor_emode_parse(sensor_info, 'M');
		if (ret < 0) {
			vin_err("sensor_clk parse fail\n");
			return -1;
		}
		sensor_info->sensor_clk = ret;
	}
	pll2_vco = sensor_info->sensor_clk * pll2_mult / (pll2_prediv0 * pll2_prediv);
	vin_dbg("%d, 0x%x, 0x%x, %.2f = %d\n",
		sensor_info->sensor_clk, pll2_mult, pll2_prediv0, pll2_prediv, pll2_vco);
	pll2_sclk = pll2_vco / (pll2_divsyspre * pll2_divsys);
	vin_dbg("%d, 0x%x, %.2f = %d\n", pll2_vco, pll2_divsyspre, pll2_divsys, pll2_sclk);
	row_time = (float)(turning_data->sensor_data.HMAX) / (float)pll2_sclk;  // x8d no need *2
	turning_data->sensor_data.lines_per_second = 1000000 / row_time;
	turning_data->sensor_data.turning_type = 6;   // gain calc
	turning_data->sensor_data.conversion = 1;
	fps = (float)pll2_sclk * 1000000 / (turning_data->sensor_data.HMAX *
		turning_data->sensor_data.VMAX);  // x8d no need *2
	sensor_pll_data.fps = fps;
	sensor_pll_data.sclk = pll2_sclk;
	// line adjastment range in [1, (vts-1.25ms/row_time)]
	dcg_add_vs_line_max[sensor_info->port] = vts - 1250 / row_time;
	turning_data->sensor_data.exposure_time_max = dcg_add_vs_line_max[sensor_info->port];
	turning_data->sensor_data.exposure_time_long_max = dcg_add_vs_line_max[sensor_info->port];
	vin_dbg("HMAX = %d, VMAX = %d, width = %d, height = %d, row_time = %f, pll2_sclk = %d,"
		" lines_per_second = %d, xclk = %d, fps = %f\n",
		turning_data->sensor_data.HMAX, turning_data->sensor_data.VMAX,
		turning_data->sensor_data.active_width, turning_data->sensor_data.active_height, row_time, pll2_sclk,
		turning_data->sensor_data.lines_per_second, sensor_info->sensor_clk, fps);
	bayer_pattern = vin_sensor_emode_parse(sensor_info, 'B');
	if (bayer_pattern < 0) {
		vin_dbg("sensor_emode_parse bayer_pattern get null,use default RGGB !\n");
		bayer_pattern = BAYER_PATTERN_RGGB;
	}
	if (sensor_info->config_index & FLIP)
		sensor_data_bayer_fill(&turning_data->sensor_data, 12, BAYER_START_GR, bayer_pattern);
	else
		sensor_data_bayer_fill(&turning_data->sensor_data, 12, BAYER_START_B, bayer_pattern);
	if(sensor_info->sensor_mode == PWL_M) {
		sensor_data_bits_fill(&turning_data->sensor_data, 24);
	}

	emb_flag = (sensor_info->config_index & BIT(B_EMBEDDED_MODE)) ? 1 : 0;
	if (emb_flag == 1)
		memcpy(&(turning_data->sensor_data.emb_pos_attr) , &ovx8d_emb_pos_fcnt_mode, sizeof(emb_pos_attr_t));
	else
		memcpy(&(turning_data->sensor_data.emb_pos_attr) , &ovx8d_emb_pos_fcnt_data, sizeof(emb_pos_attr_t));
	return ret;
}
static int32_t sensor_stream_control_set(sensor_turning_data_t *turning_data)
{
	int32_t ret = RET_OK;
	uint32_t *stream_on = turning_data->stream_ctrl.stream_on;
	uint32_t *stream_off = turning_data->stream_ctrl.stream_off;

	turning_data->stream_ctrl.data_length = 2;
	if (sizeof(turning_data->stream_ctrl.stream_on) >= sizeof(ov_stream_on_setting)) {
		memcpy(stream_on, ov_stream_on_setting, sizeof(ov_stream_on_setting));
	} else {
		vin_err("Number of registers on stream over 10\n");
		return -RET_ERROR;
	}
	if (sizeof(turning_data->stream_ctrl.stream_on) >= sizeof(ov_stream_off_setting)) {
		memcpy(stream_off, ov_stream_off_setting, sizeof(ov_stream_off_setting));
	} else {
		vin_err("Number of registers on stream over 10\n");
		return -RET_ERROR;
	}
	return ret;
}

static int32_t sensor_linear_data_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	return ret;
}

static int32_t sensor_pwl_data_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint32_t open_cnt = 0;
	char str[24] = {0};
	sensor_turning_data_t turning_data;

	memset(&turning_data, 0, sizeof(sensor_turning_data_t));
	sensor_common_data_init(sensor_info, &turning_data);
	if(sensor_info->bus_type == I2C_BUS) {
		sensor_param_init(sensor_info, &turning_data);
	}

	ret = sensor_stream_control_set(&turning_data);
	if (ret < 0) {
		vin_err("sensor_stream_control_set fail %d\n", ret);
		return -RET_ERROR;
	}

	ret = vin_sensor_tuning_init(sensor_info, &turning_data); /* PRQA S 4513 */
	if (ret < 0) {
		vin_err("[%s: %d]: sensor_%d ioctl fail %d\n", __func__, __LINE__, ret, ret);
		return -RET_ERROR;
	}

	return ret;
}

static int32_t sensor_mode_config_init(sensor_info_t *sensor_info)
{
	int32_t req, ret = RET_OK;
	int32_t setting_size = 0, i;
	if (sensor_info->deserial_info != NULL) {
		deserial_info_t *deserial_if = sensor_info->deserial_info;
#ifdef RLC_SERDES_SUPPORT
		if (vin_sensor_emode_parse(sensor_info, 'K') == 2)
			ret = rlc_serial_init(sensor_info);
		else
#endif
			ret = max_serial_init(sensor_info);
		if (ret < 0) {
			vin_err("max serial init fail!\n");
			return ret;
		}
	}
	vin_info("serial_init OK\n");

	ret = ovx8d_init(sensor_info);
	if(ret < 0) {
		vin_err("ovx8d_init fail!\n");
		return ret;
	}
	vin_info("ovx8d_init OK!\n");

	if (sensor_info->sensor_mode == PWL_M) {
		ret = sensor_pwl_data_init(sensor_info);
	} else {
		ret = sensor_linear_data_init(sensor_info);
	}

	if(ret < 0) {
		vin_err("sensor_%s_data_init %s fail\n", sensor_info->sensor_name,
			(sensor_info->sensor_mode != PWL_M) ? "linear" : "pwl");
		return ret;
	}
	return ret;
}

static int32_t sensor_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0, i;
	pthread_t t1;

	ret = sensor_awb_info_set(sensor_info);
	if (ret < 0) {
		vin_err("sensor extra_mode config is invalid\n");
		return ret;
	}
	config_index[sensor_info->port] = sensor_info->config_index;
	sensor_config_debug_mask(sensor_info);

	ret = sensor_poweron(sensor_info);
	if (ret < 0) {
		vin_err("%d : sensor_poweron %s fail\n", __LINE__, sensor_info->sensor_name);
		return ret;
	}

	ret = sensor_mode_config_init(sensor_info);
	if (ret < 0) {
		vin_err("%d : init %s fail\n", __LINE__, sensor_info->sensor_name);
		return ret;
	}

	sensor_awb_optimize_check(sensor_info);

	if (sensor_info->deserial_info != NULL) {
		/* sensor errb serial -> desrial mfp map */
		ret = max_serial_errb_mfp_map(sensor_info);
		if (ret < 0) {
			if (ret == -FLAG_NOT_FIND) {
				vin_warn("port:%d sensor errb not set mfp\n", sensor_info->port);
				ret = 0;
			} else {
				vin_err("port:%d sensor errb map fail\n", sensor_info->port);
			}
		}
	}
	return ret;
}

static int32_t sensor_start(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t sensor_addr = sensor_info->sensor_addr;
	uint32_t bus = sensor_info->bus_num;

	memcpy(ae_reg_array[sensor_info->dev_port], ae_reg_array_base_x8d,
		sizeof(ae_reg_array_base_x8d));
	memcpy(ae_odd_reg_array[sensor_info->dev_port], ae_reg_array_base_x8d,
		sizeof(ae_reg_array_base_x8d));
	memcpy(ae_even_reg_array[sensor_info->dev_port], ae_reg_array_base_x8d,
		sizeof(ae_reg_array_base_x8d));
	memset(bak_ae_reg_array[sensor_info->port], 0, sizeof(ae_reg_array_base_x8d));
	memcpy(awb_reg_array[sensor_info->dev_port], awb_reg_array_base,
		sizeof(awb_reg_array_base));
	memset(bak_awb_reg_array[sensor_info->port], 0, sizeof(awb_reg_array_base));
	ae_reg_state[sensor_info->port] = 0;
	awb_reg_state[sensor_info->port] = 0;
	again_tmp_buf[sensor_info->port] = 0;
	dgain_tmp_buf[sensor_info->port] = 0;
	line_tmp_buf[sensor_info->port] = 0;
	rgain_tmp_buf[sensor_info->port] = 0;
	bgain_tmp_buf[sensor_info->port] = 0;
	grgain_tmp_buf[sensor_info->port] = 0;
	gbgain_tmp_buf[sensor_info->port] = 0;
	pdata = ovx8d_stream_on_setting;
	setting_size = sizeof(ovx8d_stream_on_setting)/sizeof(uint32_t)/2;
	vin_info("sensor_addr 0x%x begin stream on\n", sensor_addr);
	ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("write register error\n");
	return ret;
}

static int32_t sensor_stop(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t sensor_addr = sensor_info->sensor_addr;
	uint32_t bus = sensor_info->bus_num;

	pdata = ovx8d_stream_off_setting;
	setting_size = sizeof(ovx8d_stream_off_setting)/sizeof(uint32_t)/2;
	ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("write register error\n");

	return ret;
}

static int32_t sensor_deinit(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t gpio;

	if(sensor_info->power_mode) {
		for(gpio = 0; gpio < sensor_info->gpio_num; gpio++) {
			if(sensor_info->gpio_pin[gpio] != -1) {
				ret = vin_power_ctrl(sensor_info->gpio_pin[gpio],
						     sensor_info->gpio_level[gpio]);
				if(ret < 0) {
					vin_err("vin_power_ctrl fail\n");
					return -1;
				}
			}
		}
	}

	return ret;
}
static int32_t sensor_poweroff(sensor_info_t *sensor_info)
{
	int32_t gpio, ret = RET_OK;

	ret = sensor_deinit(sensor_info);
	return ret;
}

static int32_t get_sensor_info(sensor_info_t *si, sensor_parameter_t *sp)
{
	int32_t ret = RET_OK;
	const char *ver;
	if (!sp || !si) {
		vin_err("input intrinsic or sensor info is null!\n");
		return -RET_ERROR;
	}
	int32_t i2c_num = si->bus_num;
	int32_t i2c_addr = si->sensor_addr;

	sp->frame_length = turning_data.sensor_data.VMAX;
	sp->line_length = turning_data.sensor_data.HMAX;

	sp->width = turning_data.sensor_data.active_width;
	sp->height = turning_data.sensor_data.active_height;

	ver = SENSOR_EMODE_VERSION(si);
	if (ver != NULL) {
		//strncpy(sp->version, ver, sizeof(sp->version));
		snprintf(sp->version, sizeof(sp->version), "%s", ver);
	} else {
		strncpy(sp->version, "unknown", sizeof(sp->version));
	}

	sp->pclk = sensor_pll_data.sclk;
	sp->fps = sensor_pll_data.fps;
	sp->exp_num = HDR4;
	sp->lines_per_second = turning_data.sensor_data.lines_per_second;

	return ret;
}

static int32_t hb_e2prom_read_array(int32_t i2c_num, int32_t byte_num, int32_t base_addr, uint8_t eeprom_i2c_addr,
		uint8_t *data)
{
	int32_t i, val, ret = 0;
	for (i = 0; i < byte_num; i ++) {
		val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, REG16_VAL8,
				base_addr + i);
		if (val < 0) {
			vin_err("i2c read fail i2c%d addr:0x%x ret:%d.\n", i2c_num,
					base_addr + i, val);
			return -RET_ERROR;
		}
		data[i] = val;
	}
	return RET_OK;
}

static int32_t hb_e2prom_read_double(int32_t i2c_num, int32_t base_addr, uint8_t eeprom_i2c_addr, double *data)
{
	int32_t i, val, temp;
	uint64_t ret = 0;

	if (base_addr == FOV_ADDR_2) {
		temp = 3;
	} else {
		temp = 7;
	}
	for (i = temp; i >= 0; i --) {
		val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, REG16_VAL8,
				base_addr + i);
		if (val < 0) {
			vin_err("i2c read fail i2c%d addr:0x%x ret:%d.\n", i2c_num,
					base_addr + i, val);
			return -RET_ERROR;
		}
		val &= 0xff;
		ret <<= 8;
		ret |= val;
	}
	if (base_addr == FOV_ADDR_2) {
		*data = *((float*)&ret);
	} else {
		*data = *((double*)&ret);
	}
	return RET_OK;
}

static int32_t hb_e2prom_read_img_info(int32_t i2c_num, int32_t base_addr, uint8_t eeprom_i2c_addr,
                    uint64_t *data)
{
	int32_t val, ret = 0;

	val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, REG16_VAL8,
			base_addr);
	if (val < 0) {
		vin_warn("e2prom read img info i2c_num %d addr 0x%x ret %d\n",
				i2c_num, base_addr, val);
		return -RET_ERROR;
	}
	val &= 0xff;
	ret = val;

	val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, REG16_VAL8,
			base_addr + 1);
	if (val < 0) {
		vin_warn("e2prom read img info i2c_num %d addr 0x%x ret %d\n",
				i2c_num, base_addr + 1, val);
		return -RET_ERROR;
	}
	ret *= 100;
	ret += val;

	*data = ret;

	return RET_OK;
}

static int32_t get_intrinsic_params(sensor_info_t *si,
	sensor_intrinsic_parameter_t *sip)
{
	int32_t i2c_num;
	uint64_t data;
	uint8_t serial_num[40] = {0};
	int32_t ret = RET_OK;
	uint8_t e2prom_i2c_addr = DEFAULT_EEPROM_I2C_ADDR;
	if (!sip || !si) {
		vin_err("input intrinsic or sensor info is null!\n");
		return -RET_ERROR;
	}
	i2c_num = si->bus_num;
	if (si->eeprom_addr) {
		e2prom_i2c_addr = si->eeprom_addr;
	} else {
		vin_info("%s not config eeprom map addr", si->sensor_name);
		return -1;
	}
	vin_info("%s e2prom_i2c_addr = 0x%x i2c:%d\n", si->sensor_name, e2prom_i2c_addr, i2c_num);
	memset(sip, 0, sizeof(sensor_intrinsic_parameter_t));
	if ((si->extra_mode == LCE_M24F121D12_S1R0T8E6) ||
		(si->extra_mode == BRANDY_M24F120D12_S1R0T8E5) ||
		(si->extra_mode == BRANDY_M24F30D12_S1R0T8E5)) {
		if ((ret = hb_e2prom_read_img_info(i2c_num, IMG_WIDTH_ADDR_2, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->image_width = (uint16_t)data;

		if ((ret = hb_e2prom_read_img_info(i2c_num, IMG_HEIGHT_ADDR_2, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->image_height = (uint16_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, MAJOR_VERSION_ADDR_2, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->major_version = (uint8_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, MINOR_VERSION_ADDR_2, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->minor_version = (uint8_t)data;

		if ((ret = hb_e2prom_read_array(i2c_num, 32, MODULE_SERIAL_ADDR_2, e2prom_i2c_addr, sip->serial_num)) < 0)
			return ret;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, VENDOR_ID_ADDR_2, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->vendor_id = (uint8_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, CAM_TYPE_ADDR_2, e2prom_i2c_addr, &data)) < 0)
			return ret;
		if (data == 2) {
			sip->cam_type = 0;
		} else {
			sip->cam_type = (uint8_t)data;
		}

		if ((ret = hb_e2prom_read_double(i2c_num, COD_X_ADDR_2, e2prom_i2c_addr, &sip->center_u)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, COD_Y_ADDR_2, e2prom_i2c_addr, &sip->center_v)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, EFL_X_ADDR_2, e2prom_i2c_addr, &sip->focal_u)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, EFL_Y_ADDR_2, e2prom_i2c_addr, &sip->focal_v)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, FOV_ADDR_2, e2prom_i2c_addr, &sip->hfov)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K1_ADDR_2, e2prom_i2c_addr, &sip->k1)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K2_ADDR_2, e2prom_i2c_addr, &sip->k2)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, P1_ADDR_2, e2prom_i2c_addr, &sip->p1)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, P2_ADDR_2, e2prom_i2c_addr, &sip->p2)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K3_ADDR_2, e2prom_i2c_addr, &sip->k3)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K4_ADDR_2, e2prom_i2c_addr, &sip->k4)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K5_ADDR_2, e2prom_i2c_addr, &sip->k5)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K6_ADDR_2, e2prom_i2c_addr, &sip->k6)) < 0)
			return ret;
#ifdef RLC_SERDES_SUPPORT
	} else if (si->extra_mode == JGET_M24F120D12_K2S4R0T8E6) {
		if ((ret = hb_e2prom_read_img_info(i2c_num, 0xa0a9, e2prom_i2c_addr, &data)) < 0) //IMG_WIDTH_ADDR
			return ret;
		sip->image_width = (uint16_t)data;

		if ((ret = hb_e2prom_read_img_info(i2c_num, 0xa0a7, e2prom_i2c_addr, &data)) < 0) //IMG_HEIGHT_ADDR
			return ret;
		sip->image_height = (uint16_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, 0xa0ab, e2prom_i2c_addr, &data)) < 0) //MAJOR_VERSION_ADDR
			return ret;
		sip->major_version = (uint8_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, 0xa0ac, e2prom_i2c_addr, &data)) < 0) //MINOR_VERSION_ADDR
			return ret;
		sip->minor_version = (uint8_t)data;
		if ((ret = hb_e2prom_read_data(i2c_num, 1, 0xa004, e2prom_i2c_addr, &data)) < 0) //VENDOR_ID_ADDR
			return ret;
		sip->vendor_id = (uint16_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 4, 0xa01b, e2prom_i2c_addr, &data)) < 0) //MODULE_SERIAL_ADDR 4bytes
			return ret;
		sip->module_serial = (uint32_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, 0xa003, e2prom_i2c_addr, &data)) < 0) //CAM_TYPE_ADDR
			return ret;
		sip->cam_type = (uint8_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, 0xa009, e2prom_i2c_addr, &data)) < 0) //DISTORTION_FLAG_ADDR
			return ret;
		sip->distortion_flag = (uint8_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 2, 0xa0fe, e2prom_i2c_addr, &data)) < 0) //CRC32_1_ADDR
			return ret;
		sip->crc32_1 = (uint32_t)data;

		if ((ret = hb_e2prom_read_array(i2c_num, 21, 0xa00a, e2prom_i2c_addr, sip->serial_num)) < 0) //SERIAL_NUMBER_ADDR
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, 0xa02f, e2prom_i2c_addr, &sip->center_u)) < 0) //COD_X_ADDR
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, 0xa037, e2prom_i2c_addr, &sip->center_v)) < 0) //COD_Y_ADDR
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, 0xa01f, e2prom_i2c_addr, &sip->focal_u)) < 0) //EFL_X_ADDR
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, 0xa027, e2prom_i2c_addr, &sip->focal_v)) < 0) //EFL_Y_ADDR
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, 0xa0ad, e2prom_i2c_addr, &sip->hfov)) < 0) //FOV_ADDR
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, 0xa03f, e2prom_i2c_addr, &sip->k1)) < 0) //K1_ADDR
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, 0xa047, e2prom_i2c_addr, &sip->k2)) < 0) //K2_ADDR
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, 0xa05f, e2prom_i2c_addr, &sip->p1)) < 0) //P1_ADDR
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, 0xa067, e2prom_i2c_addr, &sip->p2)) < 0) //P2_ADDR
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, 0xa04f, e2prom_i2c_addr, &sip->k3)) < 0) //K3_ADDR
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, 0xa057, e2prom_i2c_addr, &sip->k4)) < 0) //K4_ADDR
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, 0xa06f, e2prom_i2c_addr, &sip->k5)) < 0) //K5_ADDR
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, 0xa077, e2prom_i2c_addr, &sip->k6)) < 0) //K6_ADDR
			return ret;

		uint32_t i,sum32 = 0;
		// 简单校验和：取32位累加和的低16位作为校验和
		for (i = 0; i <= 0xfd; i++) {
			if ((ret = hb_e2prom_read_data(i2c_num, 1, 0xa000 + i, e2prom_i2c_addr, &data)) < 0)
				return ret;
			sum32 += (uint8_t)(data & 0xff);
		}
		if ((sum32 & 0xFFFF) != sip->crc32_1) {
			vin_err("checksum err: cal=0x%x, val_16=0x%x, crc_reg=0x%x\n",
				sum32, (sum32 & 0xFFFF), sip->crc32_1);
		} else {
			vin_info("checksum pass: cal=0x%x, val_16=0x%x, crc_reg=0x%x\n",
				sum32, (sum32 & 0xFFFF), sip->crc32_1);
		}
#endif
	} else {
		if ((ret = hb_e2prom_read_img_info(i2c_num, IMG_WIDTH_ADDR, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->image_width = (uint16_t)data;

		if ((ret = hb_e2prom_read_img_info(i2c_num, IMG_HEIGHT_ADDR, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->image_height = (uint16_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, MAJOR_VERSION_ADDR, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->major_version = (uint8_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, MINOR_VERSION_ADDR, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->minor_version = (uint8_t)data;
		if ((ret = hb_e2prom_read_data(i2c_num, 2, VENDOR_ID_ADDR, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->vendor_id = (uint16_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 4, MODULE_SERIAL_ADDR, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->module_serial = (uint32_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, CAM_TYPE_ADDR, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->cam_type = (uint8_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, DISTORTION_FLAG_ADDR, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->distortion_flag = (uint8_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 4, CRC32_1_ADDR, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->crc32_1 = (uint32_t)data;

		if ((ret = hb_e2prom_read_double(i2c_num, COD_X_ADDR, e2prom_i2c_addr, &sip->center_u)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, COD_Y_ADDR, e2prom_i2c_addr, &sip->center_v)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, EFL_X_ADDR, e2prom_i2c_addr, &sip->focal_u)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, EFL_Y_ADDR, e2prom_i2c_addr, &sip->focal_v)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, FOV_ADDR, e2prom_i2c_addr, &sip->hfov)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K1_ADDR, e2prom_i2c_addr, &sip->k1)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K2_ADDR, e2prom_i2c_addr, &sip->k2)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, P1_ADDR, e2prom_i2c_addr, &sip->p1)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, P2_ADDR, e2prom_i2c_addr, &sip->p2)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K3_ADDR, e2prom_i2c_addr, &sip->k3)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K4_ADDR, e2prom_i2c_addr, &sip->k4)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K5_ADDR, e2prom_i2c_addr, &sip->k5)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K6_ADDR, e2prom_i2c_addr, &sip->k6)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_data(i2c_num, 4, SD_CRC32_GROUP1_ADDR, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->crc_group1 = (uint8_t)data;
	}

	vin_info("img_h:%d img_w:%d type:0x%x vendor:0x%x module_serial:0x%x\n",
			sip->image_height, sip->image_width, sip->cam_type, sip->vendor_id, sip->module_serial);
	vin_info("focal_u:%0.12lf focal_v:%0.12lf center_u:%0.12lf center_v:%0.12lf\n",
			sip->focal_u, sip->focal_v, sip->center_u, sip->center_v);
	vin_info("fov:%0.12lf k1:%0.12lf k2:%0.12lf p1:%0.12lf p2:%0.12lf\n",
			sip->hfov, sip->k1, sip->k2, sip->p1, sip->p2);
	vin_info("k3:%0.12lf k4:%0.12lf k5:%0.12lf k6:%0.12lf, crc_group1:%d\n",
			sip->k3, sip->k4, sip->k5, sip->k6, sip->crc_group1);

	return RET_OK;
}

static int32_t get_sns_info(sensor_info_t *si, cam_parameter_t *csp, uint8_t type)
{
	int32_t ret = RET_OK;

	switch (type) {
	case 0:
		ret = get_sensor_info(si, &csp->sns_param);
		break;
	case 1:
		ret = get_intrinsic_params(si, &csp->sns_intrinsic_param);
		break;
	case 3:
		ret = get_sensor_info(si, &csp->sns_param);
		if (ret == RET_OK)
			ret = get_intrinsic_params(si, &csp->sns_intrinsic_param);
		break;
	default:
		vin_err("ovx8d param error type:%d i2c-num:%d eeprom-addr:0x%x!!\n",
				type, si->bus_num, si->eeprom_addr);
		ret = -RET_ERROR;
	}
	return ret;
}

static int group_hold_start(hal_control_info_t *info) {
	int ret = 0, len, setting_size, crc16_ret;
	uint8_t sensor_addr = info->sensor_addr & SHIFT_8BIT;
	uint32_t bus = info->bus_num;
	uint8_t crc_array[MAX_NUM_LENGTH];
	static int crc_last_check[CAM_MAX_NUM];
	uint32_t port = info->port;

	/* clear SCCB CRC */
	if (((diag_mask_u)diag_mask[port]).sensor_i2c_crc) {
		ret = hb_vin_i2c_read_reg16_data16(bus, sensor_addr, OV_SCCB_CRC);
		if (ret < 0) {
			vin_err("%s port [%d] clear sccb crc failed\n", __func__, port);
			return ret;
		}
	}
	/* group hold start */
	setting_size = sizeof(group_hold_start_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(bus, info->sensor_addr,
		SENSOR_REG_WIDTH, setting_size, group_hold_start_setting);
	if (ret < 0) {
		vin_err("%s port [%d] group hold start failed!\n", __func__, port);
		return ret;
	}
	/* read SCCB CRC */
	if (((diag_mask_u)diag_mask[port]).sensor_i2c_crc) {
		len = cam_setting_to_crc(SENSOR_REG_WIDTH, setting_size,
			group_hold_start_setting, crc_array);
		if (len < 0) {
			vin_err("%s port [%d] cam_setting_to_crc failed\n", __func__, port);
		}
		ret = hb_vin_i2c_read_reg16_data16(bus, sensor_addr, OV_SCCB_CRC);
		if (ret < 0) {
			vin_err("%s port [%d] read sccb crc failed\n", __func__, port);
			return ret;
		}
		crc16_ret = cam_crc16(~0, crc_array, len);
		if (ret != crc16_ret) {
			vin_err("%s port [%d] crc_reg = 0x%x, crc_cal = 0x%x\n",
				__func__, port, ret, crc16_ret);
		}
		ret = (ret == crc16_ret)? 0 : (-1);
		// only call diag when state changes
		if (crc_last_check[port]!= ret) {
		        // camera_diag(SENSOR_I2C_CRC_ID, ret, port + 1);
			crc_last_check[port]= ret;
		}
	}
	return 0;
}

static int group_hold_end(hal_control_info_t *info)
{
	int ret = 0, len, setting_size, crc16_ret;
	uint8_t crc_array[MAX_NUM_LENGTH];
	static int crc_last_check[CAM_MAX_NUM];
	uint32_t port = info->port;
	uint8_t sensor_addr = info->sensor_addr & SHIFT_8BIT;
	uint32_t bus = info->bus_num;

	/* clear SCCB CRC */
	if (((diag_mask_u)diag_mask[port]).sensor_i2c_crc) {
		ret = hb_vin_i2c_read_reg16_data16(bus, sensor_addr, OV_SCCB_CRC);
		if (ret < 0) {
			vin_err("%s port [%d] clear sccb crc failed\n", __func__, port);
			return ret;
		}
	}
	/* group hold start */
	setting_size = sizeof(group_hold_end_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(bus, info->sensor_addr, SENSOR_REG_WIDTH,
			      setting_size, group_hold_end_setting);
	if (ret < 0) {
		vin_err("%s port [%d] group hold start failed!\n", __func__, port);
		return ret;
	}
	/* read SCCB CRC */
	if (((diag_mask_u)diag_mask[port]).sensor_i2c_crc) {
		len = cam_setting_to_crc(SENSOR_REG_WIDTH, setting_size,
			group_hold_end_setting, crc_array);
		if (len < 0) {
			vin_err("%s port [%d] cam_setting_to_crc failed\n", __func__, port);
		}
		ret = hb_vin_i2c_read_reg16_data16(bus, sensor_addr, OV_SCCB_CRC);
		if (ret < 0) {
			vin_err("%s port [%d] read sccb crc failed\n", __func__, port);
			return ret;
		}
		crc16_ret = cam_crc16(~0, crc_array, len);
		if (ret != crc16_ret) {
			vin_err("%s port [%d] crc_reg = 0x%x, crc_cal = 0x%x\n",
				__func__, port, ret, crc16_ret);
		}
		ret = (ret == crc16_ret)? 0 : (-1);
		// only call diag when state changes
		if (crc_last_check[port]!= ret) {
			// camera_diag(SENSOR_I2C_CRC_ID, ret, port + 1);
			crc_last_check[port]= ret;
		}
	}
	return 0;
}

/*
 * ov_write_awb_ae_block_with_valid
 * @valid_reg_array: the flag to distinguish the reg that need write, 1 means to write
 * @s_size: the number of reg, it must be less than BUF_LEN 128
 * */
static int32_t ov_write_awb_ae_block_with_valid(hal_control_info_t *info,
						uint32_t *valid_reg_array,
						uint32_t *psetting, int32_t s_size)
{
	int32_t reg_addr[BUF_LEN], dst_reg;
	int32_t begin_idx, blk_size;
	int32_t i, ret = 0, j = 0, o = 0, b = 0;
	int8_t data[BUF_LEN] = {0};

	begin_idx = 0;
	for (i = 0; i < s_size; i++) {
		if (valid_reg_array[i] == 0) {
			continue;
		}
		reg_addr[j] = psetting[i * 2] & 0xFFFF;
		data[j] = psetting[i * 2 + 1] & 0xFF;

		/* not continuous reg iic write */
		if ((j > 0) && (reg_addr[j] - reg_addr[j-1] != 1)) {
			blk_size = j - begin_idx;
			dst_reg = reg_addr[begin_idx];
			// vin_dbg("reg %x %x \n", reg_addr[j-1], reg_addr[j]);
			// vin_dbg("i %d j %d bus %d i2c_addr %x reg_addr 0x%02x blk_size %d\n",
			// 	i, j, info->bus_num, info->sensor_addr, dst_reg, blk_size);
			ret = vin_i2c_write_block(info->bus_num, REG_WIDTH_16bit, info->sensor_addr,
						  dst_reg, &data[begin_idx], blk_size);
			if (ret < 0)
				return ret;
			begin_idx += blk_size;
			o += blk_size;
			b++;
		}
		j++;
	}

	blk_size = j - begin_idx;
	if (blk_size > 0) {
		dst_reg = reg_addr[begin_idx];
		// vin_dbg("reg %x %x \n", reg_addr[j-1], reg_addr[j]);
		// vin_dbg("i %d j %d bus %d i2c_addr %x reg_addr 0x%02x blk_size %d\n",
		// 	i, j, info->bus_num, info->sensor_addr, dst_reg, blk_size);
		ret = vin_i2c_write_block(info->bus_num, REG_WIDTH_16bit,
					  info->sensor_addr, dst_reg,
					  &data[begin_idx], blk_size);
		if (ret < 0)
			return ret;
		o += blk_size;
		b++;
	}

	if (b > 0)
		vin_dbg("sensor%d write %d@%02x: %d block as %d\n", info->port,
			info->bus_num, info->sensor_addr, o, b);

	return ret;
}

static int write_ae_reg(hal_control_info_t *info)
{
	int ret = 0, len, setting_size, crc16_ret;
	uint8_t crc_array[MAX_NUM_LENGTH];
	uint32_t port = info->port;
	int32_t i;
	uint32_t valid_reg_array[BUF_LEN] = {0};

	/* clear SCCB CRC */
	if (((diag_mask_u)diag_mask[port]).sensor_i2c_crc) {
		ret = hb_vin_i2c_read_reg16_data16(info->bus_num,
						   (uint8_t)info->sensor_addr,
						   (uint16_t)OV_SCCB_CRC);
		if (ret < 0) {
			vin_err("%s info->port [%d] clear sccb crc failed\n",
				__func__, info->port);
			return ret;
		}
	}
	/* write ae reg */
	setting_size = sizeof(ae_reg_array_base_x8d) / sizeof(ae_reg_array_base_x8d[0]) / 2;
	if (ae_reg_state[info->port] == 0) {
		memset(valid_reg_array, -1, sizeof(valid_reg_array));
	} else {
		for (i = 0; i < setting_size; i++) {
			valid_reg_array[i] =
				!!(bak_ae_reg_array[info->port][2 * i + 1] - \
				ae_reg_array[info->port][2 * i + 1]);
			if (valid_reg_array[i] != 0)
				vin_dbg("sensor%d ae %d: %d - %d delta %d", info->port, i,
					bak_ae_reg_array[info->port][2 * i + 1],
					ae_reg_array[info->port][2 * i + 1], valid_reg_array[i]);
		}
	}
	ret = ov_write_awb_ae_block_with_valid(info, valid_reg_array,
					       ae_reg_array[info->port], setting_size);
	if (ret < 0) {
		vin_warn("%s info->port [%d] ae reg array write, ret%d\n",
			__func__, info->port, ret);
		return ret;
	}
	memcpy(bak_ae_reg_array[info->port], ae_reg_array[info->port],
	       sizeof(ae_reg_array[info->port]));
	ae_reg_state[info->port] = 1;
	/* read SCCB CRC */
	if (((diag_mask_u)diag_mask[port]).sensor_i2c_crc) {
		len = cam_setting_to_crc(SENSOR_REG_WIDTH, setting_size,
			ae_reg_array[info->port], crc_array);
		if (len < 0) {
			vin_err("%s info->port [%d] cam_setting_to_crc failed\n",
				__func__, info->port);
		}
		ret = hb_vin_i2c_read_reg16_data16(info->bus_num,
						   (uint8_t)info->sensor_addr, (uint16_t)OV_SCCB_CRC);
		if (ret < 0) {
			vin_err("%s info->port [%d] read sccb crc failed\n",
				__func__, info->port);
			return ret;
		}
		crc16_ret = cam_crc16(~0, crc_array, len);
		if (ret != crc16_ret) {
			vin_err("%s info->port [%d] crc_reg = 0x%x, crc_cal = 0x%x\n",
				__func__, info->port, ret, crc16_ret);
		}
		ret = (ret == crc16_ret)? 0 : (-1);
	}
	return 0;
}

static int write_ae_reg_group(hal_control_info_t *info)
{
	int ret = 0, len, setting_size, crc16_ret;
	int setting_size_group;
	uint8_t crc_array[MAX_NUM_LENGTH];
	uint32_t port = info->port;
	int32_t i;
	uint32_t valid_reg_array[BUF_LEN] = {0};

	/* write ae reg */
	setting_size = sizeof(ae_reg_array_base_x8d) / sizeof(ae_reg_array_base_x8d[0]) / 2;
	setting_size_group = sizeof(group0_hold_start_setting) / sizeof(uint32_t) / 2;

	if (ae_reg_state[info->port] == 0) {
		memset(valid_reg_array, -1, sizeof(valid_reg_array));
	} else {
		for (i = 0; i < setting_size; i++) {
			valid_reg_array[i] =
				!!((bak_ae_odd_reg_array[info->port][2 * i + 1] - \
				ae_odd_reg_array[info->port][2 * i + 1])) || 
				!!((bak_ae_even_reg_array[info->port][2 * i + 1] - \
				ae_even_reg_array[info->port][2 * i + 1]));
			if (valid_reg_array[i] != 0) {
				vin_dbg("sensor%d odd ae %d: %d - %d delta %d", info->port, i,
					bak_ae_odd_reg_array[info->port][2 * i + 1],
					ae_odd_reg_array[info->port][2 * i + 1], valid_reg_array[i]);
				vin_dbg("sensor%d even ae %d: %d - %d delta %d", info->port, i,
					bak_ae_even_reg_array[info->port][2 * i + 1],
					ae_even_reg_array[info->port][2 * i + 1], valid_reg_array[i]);
			}
		}
	}
	ae_reg_state[info->port] = 1;

	//write group0
	ret = vin_write_array(info->bus_num, info->sensor_addr, SENSOR_REG_WIDTH, setting_size_group,
			      group0_hold_start_setting);
	if (ret < 0) {
		vin_err("%s port [%d] group hold start failed!\n", __func__, port);
		return ret;
	}

	ret = ov_write_awb_ae_block_with_valid(info, valid_reg_array,
					       ae_odd_reg_array[info->port], setting_size);
	if (ret < 0) {
		vin_err("%s info->port [%d] ae odd reg array write failed!\n", __func__, info->port);
		return ret;
	}

	ret = vin_write_array(info->bus_num, info->sensor_addr, SENSOR_REG_WIDTH, setting_size_group,
			      group0_hold_end_setting);
	if (ret < 0) {
		vin_err("%s port [%d] group hold start failed!\n", __func__, port);
		return ret;
	}

	memcpy(bak_ae_odd_reg_array[info->port], ae_odd_reg_array[info->port],
	       sizeof(ae_odd_reg_array[info->port]));

	// write group1
	ret = vin_write_array(info->bus_num, info->sensor_addr, SENSOR_REG_WIDTH, setting_size_group,
			      group1_hold_start_setting);
	if (ret < 0) {
		vin_err("%s port [%d] group hold start failed!\n", __func__, port);
		return ret;
	}

	ret = ov_write_awb_ae_block_with_valid(info, valid_reg_array,
					       ae_even_reg_array[info->port], setting_size);
	if (ret < 0) {
		vin_err("%s info->port [%d] ae even reg array write failed!\n", __func__, info->port);
		return ret;
	}

	ret = vin_write_array(info->bus_num, info->sensor_addr, SENSOR_REG_WIDTH, setting_size_group,
			      group1_hold_end_setting);
	if (ret < 0) {
		vin_err("%s port [%d] group hold start failed!\n", __func__, port);
		return ret;
	}

	memcpy(bak_ae_even_reg_array[info->port], ae_even_reg_array[info->port],
	       sizeof(ae_even_reg_array[info->port]));

	return 0;
}

static int write_awb_reg(hal_control_info_t *info)
{
	int ret = 0, len, setting_size, crc16_ret;
	uint8_t crc_array[MAX_NUM_LENGTH];
	static int crc_last_check[CAM_MAX_NUM];
	uint32_t port = info->port;
	uint32_t valid_reg_array[BUF_LEN] = {0};
	int32_t i;

	/* clear SCCB CRC */
	if (((diag_mask_u)diag_mask[port]).sensor_i2c_crc) {
		ret = hb_vin_i2c_read_reg16_data16(info->bus_num, info->sensor_addr, OV_SCCB_CRC);
		if (ret < 0) {
			vin_err("%s port [%d] clear sccb crc failed\n", __func__, port);
			return ret;
		}
	}
	/* write awb reg */
	vin_dbg("ovx8d write awb reg begain\n");
	setting_size = sizeof(awb_reg_array_base) / sizeof(uint32_t) / 2;
	if (i2c_awb_optimize[info->port] != 0)
		setting_size /= 4;
	if (awb_reg_state[info->port] == 0) {
		memset(valid_reg_array, -1, sizeof(valid_reg_array));
	} else {
		for (i = 0; i < setting_size; i++) {
			valid_reg_array[i] =
				!!(awb_reg_array[info->port][i * 2 + 1] -
				bak_awb_reg_array[info->port][i * 2 + 1]);
			if (valid_reg_array[i] != 0)
				vin_dbg("sensor%d awb %d: %d - %d delta %d", info->port, i,
				awb_reg_array[info->port][i * 2 + 1],
				bak_awb_reg_array[info->port][i * 2 + 1],
				valid_reg_array[i]);
		}
	}

	ret = ov_write_awb_ae_block_with_valid(info, valid_reg_array,
					       awb_reg_array[info->port], setting_size);
	if (ret < 0) {
		vin_warn("%s info->port [%d] awb reg array write, ret %d\n",
			__func__, info->port, ret);
		return ret;
	}
	memcpy(bak_awb_reg_array[info->port], awb_reg_array[info->port],
	       sizeof(awb_reg_array[info->port]));
	awb_reg_state[info->port] = 1;
	/* read SCCB CRC */

	if (((diag_mask_u)diag_mask[port]).sensor_i2c_crc) {
		len = cam_setting_to_crc(SENSOR_REG_WIDTH, setting_size,
			awb_reg_array[port], crc_array);
		if (len < 0) {
			vin_err("%s port [%d] cam_setting_to_crc failed\n", __func__, port);
		}
		ret = hb_vin_i2c_read_reg16_data16(info->bus_num, info->sensor_addr, OV_SCCB_CRC);
		if (ret < 0) {
			vin_err("%s port [%d] read sccb crc failed\n", __func__, port);
			return ret;
		}
		crc16_ret = cam_crc16(~0, crc_array, len);
		if (ret != crc16_ret) {
			vin_err("%s port [%d] crc_reg = 0x%x, crc_cal = 0x%x\n",
				__func__, port, ret, crc16_ret);
		}
		ret = (ret == crc16_ret)? 0 : (-1);
		// only call diag when state changes
		if (crc_last_check[port]!= ret) {
		        // camera_diag(SENSOR_I2C_CRC_ID, ret, port + 1);
			crc_last_check[port]= ret;
		}
	}
	return 0;
}

/**
 * @brief set_awb_reg : calculate color temper and calculate awb
 *
 * @param [in] info : sensor info
 * @param [in] rgain : isp rgain
 * @param [in] bgain : isp bgain
 * @param [in] grgain : isp grgain
 * @param [in] gbgain : isp gbgain
 * @param [in] color_temper : isp color temperature
 *
 * @return ret
 */
static int32_t set_awb_reg(hal_control_info_t *info, uint32_t rgain, uint32_t bgain,
		uint32_t grgain, uint32_t gbgain, uint32_t color_temper)
{
	int32_t setting_size = 0, i, ret = 0;
	uint16_t awb_lpd_r_gain, awb_lpd_b_gain, awb_lpd_gr_gain;
	float rgain_ratio_lpd, bgain_ratio_lpd, rgain_ratio_spd, bgain_ratio_spd;

	if (pre_awb_disable[info->port]) {
		awb_lpd_r_gain = 1024;
		awb_lpd_b_gain = 1024;
		awb_lpd_gr_gain = 1024;
	} else {
		awb_lpd_r_gain = rgain << 2;
		awb_lpd_b_gain = bgain << 2;
		/* lpd spd ratio for grgain equal to 1, grgain = gbgain */
		awb_lpd_gr_gain = grgain << 2;
	}

	setting_size = sizeof(awb_reg_array_base) / sizeof(uint32_t);
	if (i2c_awb_optimize[info->port] != 0)
		setting_size /= 4;
	for (i = 0; i < setting_size; i++) {
		awb_reg_array[info->port][++i] = awb_lpd_b_gain >> 8;
		awb_reg_array[info->port][i+=2] = awb_lpd_b_gain & 0xff;
		awb_reg_array[info->port][i+=2] = awb_lpd_gr_gain >> 8;
		awb_reg_array[info->port][i+=2] = awb_lpd_gr_gain & 0xff;
		awb_reg_array[info->port][i+=2] = awb_lpd_gr_gain >> 8;
		awb_reg_array[info->port][i+=2] = awb_lpd_gr_gain & 0xff;
		awb_reg_array[info->port][i+=2] = awb_lpd_r_gain >> 8;
		awb_reg_array[info->port][i+=2] = awb_lpd_r_gain & 0xff;
	}

	return 0;
}

/**
 * @brief sensor_awb_cct_control : awb control
 *
 * @param [in] info : sensor info
 * @param [in] mode : mode
 * @param [in] rgain : isp rgain
 * @param [in] bgain : isp bgain
 * @param [in] grgain : unused
 * @param [in] gbgain : unused
 * @param [in] color_temper : isp color temperature
 *
 * @return ret
 */
static int32_t sensor_awb_cct_control(hal_control_info_t *info, uint32_t mode, uint32_t rgain,
		uint32_t bgain, uint32_t grgain, uint32_t gbgain, uint32_t color_temper)
{
	int ret = RET_OK;
	if((rgain == rgain_tmp_buf[info->port]) &&
		(bgain == bgain_tmp_buf[info->port]) &&
		(grgain == grgain_tmp_buf[info->port]) &&
		(gbgain == gbgain_tmp_buf[info->port]))
		return 0;
	rgain_tmp_buf[info->port] = rgain;
	bgain_tmp_buf[info->port] = bgain;
	grgain_tmp_buf[info->port] = grgain;
	gbgain_tmp_buf[info->port] = gbgain;
	vin_dbg("port %d rgain = %d, bgain = %d, grgain = %d, gbgain = %d\n",
			info->port, rgain, bgain, grgain, gbgain);
	vin_dbg(" color_temper = %d!\n", color_temper);

	set_awb_reg(info, rgain, bgain, grgain, gbgain, color_temper);
	ret = write_awb_reg(info);
	if (ret < 0) {
		vin_warn("port [%d] write_awb_reg, ret%d\n", info->port, ret);
		return ret;
	}

	return 0;
}

/**
 * @brief sensor_userspace_control : ae, awb enable or disable
 *
 * @param [in] port : port
 * @param [in] enable : set different value to enable different func
 *
 * @return ret
 */
static int32_t sensor_userspace_control(uint32_t port, uint32_t *enable)
{
	/* enable awb_cct_control and aexp_line_gain_control */
	*enable = (HAL_AWB_CCT_CONTROL & awb_enable) +
              (HAL_AE_LINE_GAIN_CONTROL & ae_enable);
	vin_info("enter userspace_control enalbe = %d\n", *enable);
	return 0;
}

/**
 * @brief set_line_reg : calculate and set line reg value
 *
 * @param [in] info : sensor info
 * @param [in] hcg_line : hcg_line value
 * @param [in] vs_line : vs_line value
 *
 * @return ret
 */
static int32_t set_line_reg(hal_control_info_t *info, uint32_t (*array)[BUF_LEN], uint16_t hcg_line,
		uint16_t vs_line, int32_t *ae_index)
{
	int32_t ret = 0;
	array[info->port][++(*ae_index)] = hcg_line >> 8;
	array[info->port][(*ae_index)+=2] = hcg_line & 0xff;
	array[info->port][(*ae_index)+=2] = vs_line >> 8;
	array[info->port][(*ae_index)+=2] = vs_line & 0xff;
	if (*ae_index > sizeof(*array) / sizeof(uint32_t) - 1) {
		vin_err("%s ae_index out of range\n", __func__);
		ret = -1;
	}
	return ret;
}

/**
 * @brief set_again_reg : calculate reg again value
 *
 * @param [in] info : sensor info
 * @param [in] hcg_again : hcg_again value
 * @param [in] lcg_again : lcg_again value
 * @param [in] lofic_again : lofic_again value
 * @param [in] vs_again : vs_again value
 *
 * @return ret
 */
static int32_t set_again_reg(hal_control_info_t *info, uint32_t (*array)[BUF_LEN],
		float hcg_again, float lcg_again,
		float lofic_again, float vs_again, int32_t *ae_index)
{
	int32_t ret = 0;
	uint16_t hcg_real_again, lcg_real_again, lofic_real_again, vs_real_again;
	hcg_real_again = (uint16_t)(hcg_again * 16);
	hcg_real_again = (hcg_real_again << 4) | ((hcg_real_again & 0xf) << 4);
	lcg_real_again = (uint16_t)(lcg_again * 16);
	lcg_real_again = (lcg_real_again << 4) | ((lcg_real_again & 0xf) << 4);
	lofic_real_again = (uint16_t)(lofic_again * 16);
	lofic_real_again = (lofic_real_again << 4) | ((lofic_real_again & 0xf) << 4);
	vs_real_again = (uint16_t)(vs_again * 16);
	vs_real_again = (vs_real_again << 4) | ((vs_real_again & 0xf) << 4);

	array[info->port][(*ae_index)+=2] = hcg_real_again >> 8;
	array[info->port][(*ae_index)+=2] = hcg_real_again & 0xff;
	array[info->port][(*ae_index)+=2] = lofic_real_again >> 8;
	array[info->port][(*ae_index)+=2] = lofic_real_again & 0xff;
	array[info->port][(*ae_index)+=2] = lcg_real_again >> 8;
	array[info->port][(*ae_index)+=2] = lcg_real_again & 0xff;
	array[info->port][(*ae_index)+=2] = vs_real_again >> 8;
	array[info->port][(*ae_index)+=2] = vs_real_again & 0xff;

	if (*ae_index > sizeof(*array) / sizeof(uint32_t) - 1) {
		vin_err("%s ae_index out of range\n", __func__);
		ret = -1;
	}
	return ret;
}

/**
 * @brief set_dgain_reg : calculate and set reg dgain value
 *
 * @param [in] info : sensor info
 * @param [in] hcg_dgain : hcg_dgain value
 * @param [in] lcg_dgain : lcg_dgain value
 * @param [in] lofic_dgain : lofic_dgain value
 * @param [in] vs_dgain : vs_dgain value
 *
 * @return ret
 */
static int32_t set_dgain_reg(hal_control_info_t *info, uint32_t (*array)[BUF_LEN],
		float hcg_dgain, float lcg_dgain,
		float lofic_dgain, float vs_dgain, int32_t *ae_index)
{
	int32_t ret = 0;
	uint16_t hcg_real_dgain, lcg_real_dgain, lofic_real_dgain, vs_real_dgain;
	hcg_real_dgain = (uint16_t)(hcg_dgain * 1024);
	lcg_real_dgain = (uint16_t)(lcg_dgain * 1024);
	lofic_real_dgain = (uint16_t)(lofic_dgain * 1024);
	vs_real_dgain = (uint16_t)(vs_dgain * 1024);

	array[info->port][(*ae_index)+=2] = (uint8_t)(hcg_real_dgain >> 10);
	array[info->port][(*ae_index)+=2] = (uint8_t)(hcg_real_dgain >> 2);
	array[info->port][(*ae_index)+=2] =
		(uint8_t)((hcg_real_dgain & 0x0003) << 6);
	array[info->port][(*ae_index)+=2] = (uint8_t)(lofic_real_dgain >> 10);
	array[info->port][(*ae_index)+=2] = (uint8_t)(lofic_real_dgain >> 2);
	array[info->port][(*ae_index)+=2] =
		(uint8_t)((lofic_real_dgain & 0x0003) << 6);
	array[info->port][(*ae_index)+=2] = (uint8_t)(lcg_real_dgain >> 10);
	array[info->port][(*ae_index)+=2] = (uint8_t)(lcg_real_dgain >> 2);
	array[info->port][(*ae_index)+=2] =
		(uint8_t)((lcg_real_dgain & 0x0003) << 6);
	array[info->port][(*ae_index)+=2] = (uint8_t)(vs_real_dgain >> 10);
	array[info->port][(*ae_index)+=2] = (uint8_t)(vs_real_dgain >> 2);
	array[info->port][(*ae_index)+=2] =
		(uint8_t)((vs_real_dgain & 0x0003) << 6);

	if (*ae_index > sizeof(*array) / sizeof(uint32_t) - 1) {
		vin_err("%s ae_index out of range\n", __func__);
		ret = -1;
	}

	return ret;
}

/**
 * @brief sensor_aexp_line_gain_control : calculate line & gain via isp param
 *
 * @param [in] info : sensor info
 * @param [in] mode : mode
 * @param [in] line : isp line
 * @param [in] line_num : isp line_num
 * @param [in] again : isp again
 * @param [in] dgain : isp dgain
 * @param [in] gain_num : isp gain_num
 *
 * @return ret
 */
static int32_t sensor_aexp_line_gain_control(hal_control_info_t *info, uint32_t mode,
		uint32_t *line, uint32_t line_num, uint32_t *again, uint32_t *dgain, uint32_t gain_num)
{
	int32_t ret = 0;
	uint32_t line_tmp = 0;
	line_gain_control_t hcg, lcg, lofic, vs;
	line_gain_control_t hcg_id1, lcg_id1, lofic_id1, vs_id1;
	int32_t ae_index = 0;
	int32_t ae_index_odd = 0;
	int32_t ae_index_even = 0;
	static int old_ex = 0;
	static int number = 0;
	uint32_t line_val = 0;
	uint16_t flag_use_odd_even_frame = config_index[info->port] & BIT(B_DUAL_ROI);

	vin_dbg(" gain mode %d, --line %d, again %d, dgain %d \n",
			mode, line[0], again[0], dgain[0]);

	if((again[0] == again_tmp_buf[info->port]) &&
			(dgain[0] == dgain_tmp_buf[info->port]) &&
			(line[0] == line_tmp_buf[info->port]))
		return 0;

	again_tmp_buf[info->port] = again[0];
	dgain_tmp_buf[info->port] = dgain[0];
	line_tmp_buf[info->port] = line[0];

	hcg.line = line[0];
	hcg.gain = pow(2, ((float)(again[0] + dgain[0]) / 32));
	vs.line = line[0] / OVX8D_LCG_VS_CHANNEL_RATIO;
	COMPARE_AND_ASSIGN(hcg.line, DCG_LOFIC_LINE_MIN,
		dcg_add_vs_line_max[info->port]);
	COMPARE_AND_ASSIGN(vs.line, VS_LINE_MIN, VS_LINE_MAX);

	/* calculate hcg gain */
	hcg.again = hcg.gain;
	COMPARE_AND_ASSIGN(hcg.again, GAIN_MIN, AGAIN_MAX);
	hcg.dgain = hcg.gain / hcg.again;
	COMPARE_AND_ASSIGN(hcg.dgain, GAIN_MIN, DGAIN_MAX);
	/* calculate lcg gain */
	lcg.again = LCG_VS_AGAIN_MIN;
	lcg.dgain = GAIN_MIN;
	/* calculate lofic gain */
	lofic.again = LOFIC_AGAIN;
	lofic.dgain = LOFIC_DGAIN;
	/* calculate vs gain */
	vs.again = LCG_VS_AGAIN_MIN;
	vs.dgain = GAIN_MIN;
	vin_dbg("port %d dcg.line %d vs.line %d hcg.again %f hcg.dgain %f"
		" lcg.again %f lcg.dgain %f lofic.again %f lofic.dgain %f"
		" vs.again %f vs.dgain %f\n", info->port, hcg.line, vs.line,
		hcg.again, hcg.dgain, lcg.again, lcg.dgain,
		lofic.again, lofic.dgain, vs.again, vs.dgain);

	if (flag_use_odd_even_frame) {
		hcg_id1.line = line[0];
		hcg_id1.gain = pow(2, ((float)(again[0] + dgain[0]) / 32));
		vs_id1.line = line_val / OVX8D_LCG_VS_CHANNEL_RATIO;
		COMPARE_AND_ASSIGN(hcg_id1.line, LINE_10MS,
				   dcg_add_vs_line_max[info->port]);
		COMPARE_AND_ASSIGN(vs_id1.line, VS_LINE_MIN, VS_LINE_MAX);
		// if(line[0] < dcg_add_vs_line_max[info->port])
		// 	hcg_id1.gain = hcg_id1.gain * line[0] / hcg_id1.line;

		/* calculate hcg gain */
		hcg_id1.again = hcg_id1.gain;
		COMPARE_AND_ASSIGN(hcg_id1.again, GAIN_MIN, AGAIN_MAX);
		hcg_id1.dgain = hcg_id1.gain / hcg_id1.again;
		COMPARE_AND_ASSIGN(hcg_id1.dgain, GAIN_MIN, DGAIN_MAX);
		/* calculate lcg gain */
		lcg_id1.again = LCG_VS_AGAIN_MIN;
		lcg_id1.dgain = GAIN_MIN;
		/* calculate lofic gain */
		lofic_id1.again = LOFIC_AGAIN;
		lofic_id1.dgain = LOFIC_DGAIN;
		/* calculate vs gain */
		vs_id1.again = LCG_VS_AGAIN_MIN;
		vs_id1.dgain = GAIN_MIN;

		ret = set_line_reg(info, ae_even_reg_array, hcg.line, vs.line, &ae_index_even);
		if (ret < 0) {
			vin_err("port [%d] set_line_reg fail\n", info->port);
			return ret;
		}
		ret = set_again_reg(info, ae_even_reg_array, hcg.again, lcg.again, lofic.again,
				    vs.again, &ae_index_even);
		if (ret < 0) {
			vin_err("port [%d] set_again_reg fail\n", info->port);
			return ret;
		}
		ret = set_dgain_reg(info, ae_even_reg_array, hcg.dgain, lcg.dgain, lofic.dgain,
				    vs.dgain, &ae_index_even);
		if (ret < 0) {
			vin_err("port [%d] set_dgain_reg fail\n", info->port);
			return ret;
		}
		ret = set_line_reg(info, ae_odd_reg_array, hcg_id1.line, vs.line, &ae_index_odd);
		if (ret < 0) {
			vin_err("port [%d] set_line_reg fail\n", info->port);
			return ret;
		}
		ret = set_again_reg(info, ae_odd_reg_array, hcg_id1.again, lcg.again, lofic.again,
				    vs.again, &ae_index_odd);
		if (ret < 0) {
			vin_err("port [%d] set_again_reg fail\n", info->port);
			return ret;
		}
		ret = set_dgain_reg(info, ae_odd_reg_array, hcg_id1.dgain, lcg.dgain, lofic.dgain,
				    vs.dgain, &ae_index_odd);
		if (ret < 0) {
			vin_err("port [%d] set_dgain_reg fail\n", info->port);
			return ret;
		}
		ret = write_ae_reg_group(info);
		if (ret < 0) {
			vin_err("port [%d] write_awb_reg failed\n", info->port);
			return ret;
		}
	} else {
		ret = set_line_reg(info, ae_reg_array, hcg.line, vs.line, &ae_index);
		if (ret < 0) {
			vin_err("port [%d] set_line_reg fail\n", info->port);
			return ret;
		}
		ret = set_again_reg(info, ae_reg_array, hcg.again, lcg.again, lofic.again,
				    vs.again, &ae_index);
		if (ret < 0) {
			vin_err("port [%d] set_again_reg fail\n", info->port);
			return ret;
		}
		ret = set_dgain_reg(info, ae_reg_array, hcg.dgain, lcg.dgain, lofic.dgain,
				    vs.dgain, &ae_index);
		if (ret < 0) {
			vin_err("port [%d] set_dgain_reg fail\n", info->port);
			return ret;
		}

		ret = write_ae_reg(info);
		if (ret < 0) {
			vin_warn("port [%d] write_awb_reg, ret%d\n", info->port, ret);
			return ret;
		}
	}
	return ret;
}

static int32_t sensor_start_control(hal_control_info_t *info)
{
	int32_t ret = RET_OK;
	uint32_t port = info->port;

	if (((diag_mask_u)diag_mask[port]).sensor_group_hold_off == 0) {
		ret = group_hold_start(info);
		if (ret < 0) {
			vin_err("port [%d] group_hold_start failed\n", port);
			return ret;
		}
	}
	return ret;
}

static int32_t sensor_end_control(hal_control_info_t *info)
{
	int32_t ret = RET_OK;
	uint32_t port = info->port;

	if (((diag_mask_u)diag_mask[port]).sensor_group_hold_off == 0) {
		ret = group_hold_end(info);
		if (ret < 0) {
			vin_err("port [%d] group_hold_end failed\n", port);
			return ret;
		}
	}
	return ret;
}

#ifdef CAM_DIAG
static int32_t camera_ov_diag_temperature(diag_node_info_t *node)
{
	int32_t ret = 0;
	int32_t fault = 0;
	uint32_t bus = node->diag_info.t.reg.reg_bus;
	uint8_t dev_addr = node->diag_info.t.reg.reg_dev;
	uint16_t reg_addr = node->diag_info.t.reg.reg_addr;
	uint32_t port = DIAG_SNR_PORT(node->diag_id);
	int32_t value = 0;
	float temp = 0.0;

	ret = hb_vin_i2c_read_reg16_data16(bus, dev_addr, reg_addr);
	if (ret < 0) {
		vin_err("ov sensor read temperature reg error\n");
		return ret;
	}
	value = (ret <= 0xC000) ? ret : (-1) * (ret - 0xC000);
	value = (value * OV_TEMP_RATIO) >> 8;
	temp = value / 1000.0;
	vin_dbg("Temp monitor port:%d temp = %f \n", port, temp);
	if (temp > node->diag_info.t.reg.reg_max ||
		temp < node->diag_info.t.reg.reg_min) {
		fault = 1;
		vin_warn("ov sensor port: %d temp: %f out of range(%d,%d)\n",
			port, temp, node->diag_info.t.reg.reg_min, node->diag_info.t.reg.reg_max);
	} else {
		fault = 0;
	}

	return fault;
}

static int32_t ov_sensor_diag_fault_inject(diag_node_info_t *node, int32_t inject)
{
	int32_t ret = 0;
	uint8_t val = 0;
	uint32_t bus = node->diag_info.t.reg.reg_bus;
	uint8_t dev_addr = node->diag_info.t.reg.reg_dev;
	uint16_t diag_type = DIAG_SUB_ID(node->diag_id);

	vin_info("bus:%d dev_addr:0x%02x diag_id:0x%x diag_type:0x%02x fault inject:%d\n",
			bus, dev_addr, node->diag_id, diag_type, inject);

	switch (diag_type) {
	case CAMERA_OV_ERRB_ERROR:
	case CAMERA_OV_COLUMN_ID_ERROR:
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, COLUMN_ROW_FAULT_REG);
		val = inject ? val & (~BIT(0)) : val | BIT(0);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, COLUMN_ROW_FAULT_REG, val);
		vin_info("column id fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, COLUMN_ROW_FAULT_REG, val);
		break;
	case CAMERA_OV_ROW_ID_ERROR:
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, COLUMN_ROW_FAULT_REG);
		val = inject ? val | BIT(1) : val & (~BIT(1));
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, COLUMN_ROW_FAULT_REG, val);
		vin_info("row id fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, COLUMN_ROW_FAULT_REG, val);
		break;
	case CAMERA_OV_ONLINE_PIXEL_ERROR:
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, ONLINE_PIXEL_ALLOW_INJECT);
		val &= (~BIT(3));
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, ONLINE_PIXEL_ALLOW_INJECT, val);
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, ONLINE_PIXEL_FAULT_REG);
		val = inject ? val | BIT(2) : val & (~BIT(2));
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, ONLINE_PIXEL_FAULT_REG, val);
		vin_info("online pixel fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, ONLINE_PIXEL_FAULT_REG, val);
		break;
	case CAMERA_OV_PLL_CLOCK_ERROR:
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, PLL_CLOCK_ALLOW_INJECT);
		val &= (~BIT(1));
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, PLL_CLOCK_ALLOW_INJECT, val);
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, PLL_CLOCK_FAULT_REG);
		val = inject ? val & (~BIT(6)) : val | BIT(6);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, PLL_CLOCK_FAULT_REG, val);
		vin_info("pll clock fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, PLL_CLOCK_FAULT_REG, val);
		break;
	case CAMERA_OV_RAM_CRC_ERROR:
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, RAM_CRC_ALLOW_INJECT);
		val &= (~BIT(3));
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, RAM_CRC_ALLOW_INJECT, val);
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, RAM_CRC_FAULT_REG);
		val = inject ? val | BIT(0) : val & (~BIT(0));
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, RAM_CRC_FAULT_REG, val);
		vin_info("ram crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, RAM_CRC_FAULT_REG, val);
		break;
	case CAMERA_OV_ROM_CRC_ERROR:
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, ROM_CRC_ALLOW_INJECT);
		val &= (~BIT(2));
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, ROM_CRC_ALLOW_INJECT, val);
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, ROM_CRC_FAULT_REG);
		val = inject ? val | BIT(0) : val & (~BIT(0));
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, ROM_CRC_FAULT_REG, val);
		vin_info("rom crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, ROM_CRC_FAULT_REG, val);
		break;
	case CAMERA_OV_FCNT_ERROR:
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, OV_FCNT_FAULT_REG);
		node->diag_info.t.reg.reg_min = node->diag_info.t.reg.reg_max ? val - 5 : val;
		val = inject ? node->diag_info.t.reg.reg_min + 5 : node->diag_info.t.reg.reg_min;
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, OV_FCNT_FAULT_REG, val);
		vin_info("fcnt fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, OV_FCNT_FAULT_REG, val);
		node->diag_info.t.reg.reg_max = inject;
		break;
	case CAMERA_OV_AVDD_ERROR:
	case CAMERA_OV_DOVDD_ERROR:
	case CAMERA_OV_DVDD_ERROR:
	case CAMERA_OV_TEMP_ERROR:
		node->diag_info.t.reg.reg_max = inject ? 0 : node->diag_info.t.reg.reg_test;
		vin_info("vol or temp fault inject:%d, reg_max:0x%04x\n",
				inject, node->diag_info.t.reg.reg_max);
		break;
	default:
		vin_err("fault inject diag type is not mismatch\n");
		return -1;
	}
	if (ret < 0) {
		vin_err("bus:%d dev_addr:0x%02x fault inject: %d fail\n",
				bus, dev_addr, inject);
		return ret;
	}

	return 0;
}

static int32_t sensor_diag_nodes_init(sensor_info_t *sensor_info)
{
	int32_t ret = 0;
	uint32_t port_id = 0;
	diag_node_info_t *diag_node = NULL;
	diag_node_info_t *sub_node = NULL;

	if (sensor_info->extra_mode != BRANDY_M24F120D12_S1R0T8E5
		&& sensor_info->extra_mode != BRANDY_M24F30D12_S1R0T8E5) {	//brandy camera do not initialize vdd diag, default vdd out of range [1.05V, 1.16V]
		diag_node = cam_diag_get_nodes(6);
	} else {
		diag_node = cam_diag_get_nodes(3);
	}

	if (sensor_info->deserial_info != NULL)
		sub_node = cam_diag_get_nodes(6);
	else
		sub_node = cam_diag_get_nodes(5);

	if (diag_node == NULL || sub_node == NULL) {
		vin_err("cam_diag_get_nodes failed\n");
		return -RET_ERROR;
	}

	vin_info("diag_nodes info port: %d, name: %s, bus: %d, addr: 0x%x, errb: %d, gpio_type: %d\n",
			sensor_info->dev_port, sensor_info->sensor_name, sensor_info->bus_num,
			sensor_info->sensor_addr, sensor_info->sensor_errb, CAM_GPIO_TYPE(sensor_info->sensor_errb));


	port_id = sensor_info->dev_port + 1;
	diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ERRB_CHECK, CAMERA_OV_ERRB_ERROR);
	diag_node->diag_type = CAM_GPIO_TYPE(sensor_info->sensor_errb);
	diag_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	diag_node->diag_status = 0;
	diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
	diag_node->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(sensor_info->sensor_errb);
	diag_node->diag_info.t.gpio.gpio_index = sensor_info->sensor_errb;

	if (sensor_info->extra_mode != OFILM_M24F120D12)
		diag_node->diag_info.t.gpio.gpio_active = CAM_DIAG_GPIO_LOW;
	else
		diag_node->diag_info.t.gpio.gpio_active = CAM_DIAG_GPIO_HIGH;

	diag_node->diag_info.t.gpio.gpio_count = 2;
	diag_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	diag_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	diag_node->test_fault_inject  = ov_sensor_diag_fault_inject;
	cam_diag_node_register(diag_node);

	if (sensor_info->extra_mode != OFILM_M24F120D12) {
		sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ROW_COLUMN_ID, CAMERA_OV_COLUMN_ID_ERROR);
		sub_node->diag_type = CAM_DIAG_REG;
		sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
		sub_node->diag_status = 0;
		sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
		sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
		sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
		sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
		sub_node->diag_info.t.reg.reg_addr = OV_FAULT_2_REG;
		sub_node->diag_info.t.reg.reg_mask = 0x01;
		sub_node->diag_info.t.reg.reg_active = 0x01;
		sub_node->test_fault_inject  = ov_sensor_diag_fault_inject;
		cam_diag_add_subnode(diag_node, sub_node);
		sub_node = sub_node + 1;
	}
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ROW_COLUMN_ID, CAMERA_OV_ROW_ID_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = OV_FAULT_2_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x02;
	sub_node->diag_info.t.reg.reg_active = 0x02;
	sub_node->test_fault_inject  = ov_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_PLL_CLOCK, CAMERA_OV_PLL_CLOCK_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = OV_FAULT_0_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x10;
	sub_node->diag_info.t.reg.reg_active = 0x10;
	sub_node->test_fault_inject  = ov_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_RAM_CRC, CAMERA_OV_RAM_CRC_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = OV_FAULT_2_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x04;
	sub_node->diag_info.t.reg.reg_active = 0x04;
	sub_node->test_fault_inject  = ov_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ROM_CRC, CAMERA_OV_ROM_CRC_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = OV_FAULT_0_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x20;
	sub_node->diag_info.t.reg.reg_active = 0x20;
	sub_node->test_fault_inject  = ov_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ONLINE_PIXEL, CAMERA_OV_ONLINE_PIXEL_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = OV_FAULT_0_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x02;
	sub_node->diag_info.t.reg.reg_active = 0x02;
	sub_node->test_fault_inject  = ov_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	if (sensor_info->extra_mode != BRANDY_M24F120D12_S1R0T8E5
		&& sensor_info->extra_mode != BRANDY_M24F30D12_S1R0T8E5) {	//brandy camera do not initialize vdd diag
		diag_node = diag_node + 1;
		diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_VOLTAGE, CAMERA_OV_AVDD_ERROR);
		diag_node->diag_type = CAM_DIAG_REG;
		diag_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
		diag_node->diag_status = 0;
		diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
		diag_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(VALUE_TYPE, REG16_VAL16);
		diag_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
		diag_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
		diag_node->diag_info.t.reg.reg_addr = OV_AVDD_VOLTAGE_REG;
		diag_node->diag_info.t.reg.reg_test = AVDD_MAX_VOL_VALUE;
		diag_node->diag_info.t.reg.reg_max = AVDD_MAX_VOL_VALUE;
		diag_node->diag_info.t.reg.reg_min = AVDD_MIN_VOL_VALUE;
		diag_node->test_fault_inject  = ov_sensor_diag_fault_inject;
		cam_diag_node_register(diag_node);

		diag_node = diag_node + 1;
		diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_VOLTAGE, CAMERA_OV_DOVDD_ERROR);
		diag_node->diag_type = CAM_DIAG_REG;
		diag_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
		diag_node->diag_status = 0;
		diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
		diag_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(VALUE_TYPE, REG16_VAL16);
		diag_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
		diag_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
		diag_node->diag_info.t.reg.reg_addr = OV_DOVDD_VOLTAGE_REG;
		diag_node->diag_info.t.reg.reg_test = DOVDD_MAX_VOL_VALUE;
		diag_node->diag_info.t.reg.reg_max = DOVDD_MAX_VOL_VALUE;
		diag_node->diag_info.t.reg.reg_min = DOVDD_MIN_VOL_VALUE;
		diag_node->test_fault_inject  = ov_sensor_diag_fault_inject;
		cam_diag_node_register(diag_node);

		diag_node = diag_node + 1;
		diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_VOLTAGE, CAMERA_OV_DVDD_ERROR);
		diag_node->diag_type = CAM_DIAG_REG;
		diag_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
		diag_node->diag_status = 0;
		diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
		diag_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(VALUE_TYPE, REG16_VAL16);
		diag_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
		diag_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
		diag_node->diag_info.t.reg.reg_addr = OV_DVDD_VOLTAGE_REG;
		diag_node->diag_info.t.reg.reg_test = DVDD_MAX_VOL_VALUE;
		diag_node->diag_info.t.reg.reg_max = DVDD_MAX_VOL_VALUE;
		diag_node->diag_info.t.reg.reg_min = DVDD_MIN_VOL_VALUE;
		diag_node->test_fault_inject  = ov_sensor_diag_fault_inject;
		cam_diag_node_register(diag_node);
	}

	diag_node = diag_node + 1;
	diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_FCNT_TEST, CAMERA_OV_FCNT_ERROR);
	diag_node->diag_type = CAM_DIAG_REG;
	diag_node->diag_flag = DIAG_MON_START;
	diag_node->diag_status = 0;
	diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
	diag_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(VALUE_TYPE, REG16_VAL16);
	diag_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	diag_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	diag_node->diag_info.t.reg.reg_addr = OV_FCNT_REG_ADDR;
	diag_node->diag_info.t.reg.reg_test = sensor_info->fps;
	diag_node->diag_info.t.reg.reg_max = 0;
	diag_node->diag_info.t.reg.reg_min = 0;
	diag_node->fault_judging = cam_fps_check;
	diag_node->test_fault_inject = ov_sensor_diag_fault_inject;
	cam_diag_node_register(diag_node);

	diag_node = diag_node + 1;
	diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_TEMP, CAMERA_OV_TEMP_ERROR);
	diag_node->diag_type = CAM_DIAG_REG;
	diag_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
	diag_node->diag_status = 0;
	diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
	diag_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(VALUE_TYPE, REG16_VAL16);
	diag_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	diag_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	diag_node->diag_info.t.reg.reg_addr = OV_AVER_TEMP_REG;
	diag_node->diag_info.t.reg.reg_test = OV_MAX_TEMP_VALUE;
	diag_node->diag_info.t.reg.reg_max = OV_MAX_TEMP_VALUE;
	diag_node->diag_info.t.reg.reg_min = OV_MIN_TEMP_VALUE;
	diag_node->fault_judging = camera_ov_diag_temperature;
	diag_node->test_fault_inject = ov_sensor_diag_fault_inject;
	cam_diag_node_register(diag_node);

	if (sensor_info->deserial_info != NULL) {
		//add camera serial diag
		max_serial_diag_nodes_init(sensor_info);
	}
	return 0;
}
#endif

static int32_t sensor_parse_embed_data(sensor_info_t *sensor_info, char* raw_data,
	struct embed_data_info_s* embed_data)
{
	int32_t i = 1;
	uint32_t emb_flag = 0;
	uint32_t exposures[MAX_COMBINE_FRAME];
	// int32_t lines_per_second = 40663;
	if (sensor_info == NULL || raw_data == NULL || embed_data == NULL) {
		vin_err("%s input para is null\n", __func__);
		return -1;
	}
	emb_flag = (sensor_info->config_index & BIT(B_EMBEDDED_MODE)) ? 1 : 0;
	i = (emb_flag == 1) ? 1 : 2;

	embed_data->port = sensor_info->port;
	embed_data->dev_port = sensor_info->dev_port;
	embed_data->frame_count = (raw_data[BYTE(0,i)] << 24) | (raw_data[BYTE(1,i)] << 16) |
		(raw_data[BYTE(2,i)] << 8) | (raw_data[BYTE(3,i)]);

	embed_data->temperature = (raw_data[BYTE(4,i)] << 8) | (raw_data[BYTE(5,i)]);
	embed_data->temperature = (embed_data->temperature <= 0xC000) ? embed_data->temperature : (-1) * (embed_data->temperature - 0xC000);
	embed_data->temperature = embed_data->temperature * 100 / 256;

	embed_data->width = (raw_data[BYTE(6,i)] << 8) | (raw_data[BYTE(7,i)]);
	embed_data->height = (raw_data[BYTE(8,i)] << 8) | (raw_data[BYTE(9,i)]);

	// AE
	exposures[0] = (raw_data[BYTE(18,i)] << 8) | (raw_data[BYTE(19,i)]);  // Exposure-HCG
	exposures[1] = (raw_data[BYTE(20,i)] << 8) | (raw_data[BYTE(21,i)]);  // Exposure-LCG
	exposures[2] = (raw_data[BYTE(22,i)] << 8) | (raw_data[BYTE(23,i)]);  // Exposure-LOFIC
	exposures[3] = (raw_data[BYTE(24,i)] << 8) | (raw_data[BYTE(25,i)]);  // Exposure-VS

#if 0
	embed_data->vts = (raw_data[BYTE(10,i)] << 8) | (raw_data[BYTE(11,i)]);  // VTS
	embed_data->hts = ((raw_data[BYTE(12,i)] << 8) | (raw_data[BYTE(13,i)]));  // HTS
	// embed_data->hts = ((raw_data[BYTE(14,i)] << 8) | (raw_data[BYTE(15,i)])) + ((raw_data[BYTE(16,i)] << 8) | (raw_data[BYTE(17,i)]));  // DCG + LOFIC + VS

	// AE
	embed_data->exposures[0] = (raw_data[BYTE(18,i)] << 8) | (raw_data[BYTE(19,i)]);  // Exposure-HCG
	embed_data->exposures[1] = (raw_data[BYTE(20,i)] << 8) | (raw_data[BYTE(21,i)]);  // Exposure-LCG
	embed_data->exposures[2] = (raw_data[BYTE(22,i)] << 8) | (raw_data[BYTE(23,i)]);  // Exposure-LOFIC
	embed_data->exposures[3] = (raw_data[BYTE(24,i)] << 8) | (raw_data[BYTE(25,i)]);  // Exposure-VS

	embed_data->again[0] = (raw_data[BYTE(26,i)] & 0x0f) << 4 | (raw_data[BYTE(27,i)] & 0x0f);   // AGain-HCG
	embed_data->again[1] = (raw_data[BYTE(28,i)] & 0x0f) << 4 | (raw_data[BYTE(29,i)] & 0x0f);   // AGain-LCG
	embed_data->again[2] = (raw_data[BYTE(30,i)] & 0x0f) << 4 | (raw_data[BYTE(31,i)] & 0x0f);   // AGain-LOFIC
	embed_data->again[3] = (raw_data[BYTE(32,i)] & 0x0f) << 4 | (raw_data[BYTE(33,i)] & 0x0f);   // AGain-VS

	embed_data->dgain[0] = (raw_data[BYTE(34,i)] & 0x0f) << 10 | raw_data[BYTE(35,i)] << 2 | (raw_data[BYTE(36,i)] & 0x03);  // DGain-HCG
	embed_data->dgain[1] = (raw_data[BYTE(37,i)] & 0x0f) << 10 | raw_data[BYTE(38,i)] << 2 | (raw_data[BYTE(39,i)] & 0x03);  // DGain-LCG
	embed_data->dgain[2] = (raw_data[BYTE(40,i)] & 0x0f) << 10 | raw_data[BYTE(41,i)] << 2 | (raw_data[BYTE(42,i)] & 0x03);  // DGain-LOFIC
	embed_data->dgain[3] = (raw_data[BYTE(43,i)] & 0x0f) << 10 | raw_data[BYTE(44,i)] << 2 | (raw_data[BYTE(45,i)] & 0x03);  // DGain-VS
	// embed_data->exposure = (embed_data->exposures[0] + embed_data->exposures[3]) * 1000000 / lines_per_second;

	// AWB
	embed_data->bgain[0] = (raw_data[BYTE(46,i)] << 8) | (raw_data[BYTE(47,i)]);  // Bgain-HCG
	embed_data->bgain[1] = (raw_data[BYTE(54,i)] << 8) | (raw_data[BYTE(55,i)]);  // BGain-LCG
	embed_data->bgain[2] = (raw_data[BYTE(62,i)] << 8) | (raw_data[BYTE(63,i)]);  // BGain-LOFIC
	embed_data->bgain[3] = (raw_data[BYTE(70,i)] << 8) | (raw_data[BYTE(71,i)]);  // BGain-VS

	embed_data->gbgain[0] = (raw_data[BYTE(48,i)] << 8) | (raw_data[BYTE(49,i)]);  // GBgain-HCG
	embed_data->gbgain[1] = (raw_data[BYTE(65,i)] << 8) | (raw_data[BYTE(57,i)]);  // GBGain-LCG
	embed_data->gbgain[2] = (raw_data[BYTE(64,i)] << 8) | (raw_data[BYTE(65,i)]);  // GBGain-LOFIC
	embed_data->gbgain[3] = (raw_data[BYTE(72,i)] << 8) | (raw_data[BYTE(73,i)]);  // GBGain-VS

	embed_data->grgain[0] = (raw_data[BYTE(50,i)] << 8) | (raw_data[BYTE(51,i)]);  // GRgain-HCG
	embed_data->grgain[1] = (raw_data[BYTE(58,i)] << 8) | (raw_data[BYTE(59,i)]);  // GRGain-LCG
	embed_data->grgain[2] = (raw_data[BYTE(66,i)] << 8) | (raw_data[BYTE(67,i)]);  // GRGain-LOFIC
	embed_data->grgain[3] = (raw_data[BYTE(74,i)] << 8) | (raw_data[BYTE(75,i)]);  // GRGain-VS

	embed_data->rgain[0] = (raw_data[BYTE(52,i)] << 8) | (raw_data[BYTE(53,i)]);  // Rgain-HCG
	embed_data->rgain[1] = (raw_data[BYTE(60,i)] << 8) | (raw_data[BYTE(61,i)]);  // RGain-LCG
	embed_data->rgain[2] = (raw_data[BYTE(68,i)] << 8) | (raw_data[BYTE(69,i)]);  // RGain-LOFIC
	embed_data->rgain[3] = (raw_data[BYTE(76,i)] << 8) | (raw_data[BYTE(77,i)]);  // RGain-VS

	// Fault
	embed_data->check_state = !!(raw_data[BYTE(82,i)] << 24 | raw_data[BYTE(83,i)] << 16 | raw_data[BYTE(84,i)] << 8 | raw_data[BYTE(85,i)]);

	embed_data->num_exp = 4;
	embed_data->num_temp = 1;

	vin_info("--------------------------------------- x8d emb data (datatype: %s) parse info ---------------------------------------\n", emb_flag ? "0x12" : "0x2c");
	vin_info("emb_info: sensor_%d, fcnt: %d, width: %d, height: %d, temperature: %d, vts: %d, hts: %d,\n",
		sensor_info->port, embed_data->frame_count, embed_data->width, embed_data->height, embed_data->temperature, embed_data->vts, embed_data->hts);
	vin_info("emb_info: AE Exposure: [  %d,   %d,  %d,   %d ], Again: [  %d,  %d,  %d,   %d ],  Dgain: [ %d, %d, %d, %d ]\n",
		embed_data->exposures[0], embed_data->exposures[1], embed_data->exposures[2], embed_data->exposures[3],
		embed_data->again[0], embed_data->again[1], embed_data->again[2], embed_data->again[3], embed_data->dgain[0], embed_data->dgain[1], embed_data->dgain[2], embed_data->dgain[3]);
	vin_info("emb_info: AWB Rgain:   [ %d, %d, %d, %d ], Bgain: [ %d, %d, %d, %d ], GRgain: [ %d, %d, %d, %d ], GBgain: [ %d, %d, %d, %d ]\n",
		embed_data->rgain[0], embed_data->rgain[1], embed_data->rgain[2], embed_data->rgain[3], embed_data->bgain[0], embed_data->bgain[1], embed_data->bgain[2], embed_data->bgain[3],
		embed_data->grgain[0], embed_data->grgain[1], embed_data->grgain[2], embed_data->grgain[3], embed_data->gbgain[0], embed_data->gbgain[1], embed_data->gbgain[2], embed_data->gbgain[3]);
#endif

	vin_info("emb_info: fnt %d AE Exposure: [  %d,   %d,  %d,   %d ] \n", embed_data->frame_count, exposures[0], exposures[1], exposures[2], exposures[3]);
	vin_info("emb_info: check_state: 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x -> %d\n", raw_data[BYTE(78,i)], raw_data[BYTE(79,i)], raw_data[BYTE(80,i)], raw_data[BYTE(81,i)],
		raw_data[BYTE(82,i)], raw_data[BYTE(83,i)], raw_data[BYTE(84,i)], raw_data[BYTE(85,i)], embed_data->check_state);

	return 0;
}

SENSOR_MODULE_ECF(ovx8dstd, sensor_emode, sensor_config_index_funcs, CAM_MODULE_FLAG_A16D8);
sensor_module_t ovx8dstd = {
	.module = SENSOR_MNAME(ovx8dstd),
	.init = sensor_init,
	.start = sensor_start,
	.stop = sensor_stop,
	.deinit = sensor_deinit,
	.get_sns_params = get_sns_info,
	.start_control = sensor_start_control,
	.end_control = sensor_end_control,
	.awb_cct_control = sensor_awb_cct_control,
	.aexp_line_gain_control = sensor_aexp_line_gain_control,
	.userspace_control = sensor_userspace_control,
	.power_on = sensor_poweron,
	.power_off = sensor_poweroff,
	.parse_embed_data = sensor_parse_embed_data,
#ifdef CAM_DIAG
	.diag_nodes_init = sensor_diag_nodes_init,
#endif
};
