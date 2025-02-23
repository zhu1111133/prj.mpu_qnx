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

#define TUNING_LUT
#define DEFAULT_SENSOR_ADDR     (0x36)
#define DEFAULT_SERIAL_ADDR_A   (0x62)
#define DEFAULT_SERIAL_ADDR     (0x40)
#define DEFAULT_DESERIAL_ADDR   (0x48)

#define VERSION_OV              "0.0.1"
#define VERSION_SUNNY           "0.0.1"
#define VERSION_HIKVISION       "0.0.1"
#define BUF_LEN                 128

#define CONFIG_INDEX_ALL ( \
		AE_DISABLE | \
		AWB_DISABLE | \
		TRIG_SHUTTER_SYNC \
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
	[HIKVISION_M24F120D12_S1R0T8E5] = {
		.serial_addr = 0x42,		// serial i2c addr
		.sensor_addr = 0x36,		// sensor i2c addr
		.eeprom_addr = 0x57,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[HIKVISION_M24F30D12_S1R0T8E5] = {
		.serial_addr = 0x42,		// serial i2c addr
		.sensor_addr = 0x36,		// sensor i2c addr
		.eeprom_addr = 0x57,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
};

static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(OMNIVISION_M24F120D12_S1R0T8E5, "0.0.1", "lib_CW-OX8DGB-AST1+065-L.so", "0.24.01.24", &emode_data[OMNIVISION_M24F120D12_S1R0T8E5]),
	SENSOR_EMADD(SUNNY_M24F120D12_S1R0T4E6, "0.0.1", "lib_CW-OX8DGB-AST1+065-L.so", "0.24.01.24", &emode_data[SUNNY_M24F120D12_S1R0T4E6]),
	SENSOR_EMADD(HIKVISION_M24F120D12_S1R0T8E5, "0.0.1", "lib_CW-OX8DGB-AST1+065-L.so", "0.24.01.24", &emode_data[HIKVISION_M24F120D12_S1R0T8E5]),
	SENSOR_EMADD(HIKVISION_M24F30D12_S1R0T8E5, "0.0.1", "lib_CW-OX8DGB-AST1+065-L.so", "0.24.01.24", &emode_data[HIKVISION_M24F30D12_S1R0T8E5]),
	SENSOR_EMEND(),
};

static int32_t sensor_config_index_ae_disable(sensor_info_t *sensor_info);
static int32_t sensor_config_index_awb_disable(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_shutter_mode(sensor_info_t *sensor_info);

static SENSOR_CONFIG_FUNC sensor_config_index_funcs[B_CONFIG_INDEX_MAX] = {
	[B_AE_DISABLE] = sensor_config_index_ae_disable,
	[B_AWB_DISABLE] = sensor_config_index_awb_disable,
	[B_TRIG_SHUTTER_SYNC] = sensor_config_index_trig_shutter_mode,
};

static sensor_info_ex_t sensor_info_exs[CAM_MAX_NUM];

static uint32_t ae_enable = HAL_AE_LINE_GAIN_CONTROL;
static uint32_t awb_enable = HAL_AWB_CCT_CONTROL;   // HAL_AWB_CCT_CONTROL;
static uint32_t ae_reg_array[CAM_MAX_NUM][BUF_LEN];
static uint32_t bak_ae_reg_array[CAM_MAX_NUM][BUF_LEN] = {0};
static uint32_t awb_reg_array[CAM_MAX_NUM][BUF_LEN];
static uint32_t bak_awb_reg_array[CAM_MAX_NUM][BUF_LEN] = {0};
static uint32_t diag_mask[CAM_MAX_NUM];
static uint32_t pre_awb_disable[CAM_MAX_NUM];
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

	switch (sensor_info->extra_mode) {
		case OMNIVISION_M24F120D12_S1R0T8E5:
			extra_mode[sensor_info->port] = OMNIVISION_M24F120D12_S1R0T8E5;
			break;
		case SUNNY_M24F120D12_S1R0T4E6:
			extra_mode[sensor_info->port] = SUNNY_M24F120D12_S1R0T4E6;
			break;
		case HIKVISION_M24F120D12_S1R0T8E5:
			extra_mode[sensor_info->port] = HIKVISION_M24F120D12_S1R0T8E5;
			break;
		case HIKVISION_M24F30D12_S1R0T8E5:
			extra_mode[sensor_info->port] = HIKVISION_M24F30D12_S1R0T8E5;
			break;
		default:
			vin_err("Don't support extra_mode %d\n", sensor_info->extra_mode);
			return -1;
	}

	ret = sensor_param_parse(sensor_info, "sensor_debug/pre_awb_disable", ISINT,
			&pre_awb_disable[sensor_info->port]);
	if (ret < 0) {
		pre_awb_disable[sensor_info->port] = 0;
	} else if (pre_awb_disable[sensor_info->port]) {
		vin_info("The pre awb is disabled");
	}
	return 0;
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
		vin_info("sensor_group_hold_disable set defaulut\n");
	}
	sensor_info_ex->diag_mask.sensor_group_hold_off = sensor_group_hold_disable;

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

static int32_t ovx8d_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t serial_addr = sensor_info->serial_addr;
	uint32_t sensor_addr = sensor_info->sensor_addr;
	uint32_t bus, deserial_addr;

	if (deserial_if == NULL) {
		vin_err("no deserial here\n");
		return -1;
	}
	bus = deserial_if->bus_num;
	deserial_addr = deserial_if->deserial_addr;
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
		if ((sensor_info->extra_mode == OMNIVISION_M24F120D12_S1R0T8E5)) {
			setting_size = sizeof(ovx8d_hdr_4exp_30fps_init_setting_r1a)/sizeof(uint32_t)/2;
			ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size,
							ovx8d_hdr_4exp_30fps_init_setting_r1a);
			if (ret < 0) {
				vin_err("ovx8d_hdr_4exp_30fps_init_setting_r1a error\n");
				return ret;
			}
		} else if ((sensor_info->extra_mode == HIKVISION_M24F120D12_S1R0T8E5) ||
				(sensor_info->extra_mode == HIKVISION_M24F30D12_S1R0T8E5)) {
			setting_size = sizeof(ovx8d_hdr_4exp_30fps_init_setting_dongfeng)/sizeof(uint32_t)/2;
			vin_warn("ovx8d_hdr_4exp_30fps_init_setting_dongfeng, size:%d\n", setting_size);
			ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size,
							ovx8d_hdr_4exp_30fps_init_setting_dongfeng);
			if (ret < 0) {
				vin_err("ovx8d_hdr_4exp_30fps_init_setting_dongfeng error\n");
				return ret;
			}
		} else {
			setting_size = sizeof(ovx8d_hdr_4exp_30fps_init_setting_r1b)/sizeof(uint32_t)/2;
			ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size,
							ovx8d_hdr_4exp_30fps_init_setting_r1b);
			if (ret < 0) {
				vin_err("ovx8d_hdr_4exp_30fps_init_setting_r1b error\n");
				return ret;
			}
		}
	} else {
		vin_err("sensor mode %d is err\n", sensor_info->sensor_mode);
		return -RET_ERROR;
	}

	if (sensor_info->fps == 30) {
		setting_size = sizeof(ovx8d_init_setting_2160p_30fps)/sizeof(uint32_t)/2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				      SENSOR_REG_WIDTH,
				      setting_size, ovx8d_init_setting_2160p_30fps);
		if (ret < 0) {
			vin_err("sensor %s write resolution=%d--fps=%d setting error\n",
				sensor_info->sensor_name, sensor_info->resolution,
				sensor_info->fps);
			return ret;
		}
	} else if (sensor_info->fps == 25) {
		setting_size = sizeof(ovx8d_init_setting_2160p_25fps)/sizeof(uint32_t)/2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				      SENSOR_REG_WIDTH,
				      setting_size, ovx8d_init_setting_2160p_25fps);
		if (ret < 0) {
			vin_err("sensor %s write resolution=%d--fps=%d setting error\n",
				sensor_info->sensor_name, sensor_info->resolution,
				sensor_info->fps);
			return ret;
		}
	} else if (sensor_info->fps == 20) {
		setting_size = sizeof(ovx8d_init_setting_2160p_20fps)/sizeof(uint32_t)/2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				      SENSOR_REG_WIDTH,
				      setting_size, ovx8d_init_setting_2160p_20fps);
		if (ret < 0) {
			vin_err("sensor %s write resolution=%d--fps=%d setting error\n",
				sensor_info->sensor_name, sensor_info->resolution,
				sensor_info->fps);
			return ret;
		}
	} else if (sensor_info->fps == 15) {
		setting_size = sizeof(ovx8d_init_setting_2160p_15fps)/sizeof(uint32_t)/2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				      SENSOR_REG_WIDTH,
				      setting_size, ovx8d_init_setting_2160p_15fps);
		if (ret < 0) {
			vin_err("sensor %s write resolution=%d--fps=%d setting error\n",
				sensor_info->sensor_name, sensor_info->resolution,
				sensor_info->fps);
			return ret;
		}
	} else if (sensor_info->fps == 12) {
		// 12.5fps
		setting_size = sizeof(ovx8d_init_setting_2160p_12_5fps)/sizeof(uint32_t)/2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				      SENSOR_REG_WIDTH,
				      setting_size, ovx8d_init_setting_2160p_12_5fps);
		if (ret < 0) {
			vin_err("sensor %s write resolution=%d--fps=%d setting error\n",
				sensor_info->sensor_name, sensor_info->resolution,
				sensor_info->fps);
			return ret;
		}
    } else {
		vin_err("sensor %s write resolution=%d--fps=%d setting not supported\n",
			sensor_info->sensor_name, sensor_info->resolution, sensor_info->fps);
		return -RET_ERROR;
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
	pll2_sclk = pll2_vco / (pll2_divsyspre * pll2_divsys);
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
	sensor_data_bayer_fill(&turning_data->sensor_data, 12, BAYER_START_B, BAYER_PATTERN_RGGB);
	if(sensor_info->sensor_mode == PWL_M) {
		sensor_data_bits_fill(&turning_data->sensor_data, 24);
	}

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

	ret = max_serial_init(sensor_info);
	if (ret < 0) {
		vin_err("max serial init fail!\n");
		return ret;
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

#ifdef CAM_DIAG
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
#endif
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

	if ((si->extra_mode == OMNIVISION_M24F120D12_S1R0T8E5)) {
		strncpy(sp->version, VERSION_OV, sizeof(VERSION_OV));
	} else if ((si->extra_mode == SUNNY_M24F120D12_S1R0T4E6)) {
		strncpy(sp->version, VERSION_SUNNY, sizeof(VERSION_SUNNY));
	} else if ((si->extra_mode == HIKVISION_M24F120D12_S1R0T8E5) ||
				(si->extra_mode == HIKVISION_M24F30D12_S1R0T8E5)) {
		strncpy(sp->version, VERSION_HIKVISION, sizeof(VERSION_HIKVISION));
	}

	sp->pclk = sensor_pll_data.sclk;
	sp->fps = sensor_pll_data.fps;
	sp->exp_num = HDR4;
	sp->lines_per_second = turning_data.sensor_data.lines_per_second;

	return ret;
}

static int32_t get_intrinsic_params(sensor_info_t *si,
	sensor_intrinsic_parameter_t *sip)
{
	return -RET_ERROR;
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
		vin_err("%s info->port [%d] ae reg array write failed!\n",
			__func__, info->port);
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
		vin_err("%s info->port [%d] awb reg array write failed!\n",
			__func__, info->port);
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
		vin_err("port [%d] write_awb_reg failed\n", info->port);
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
static int32_t set_line_reg(hal_control_info_t *info, uint16_t hcg_line,
		uint16_t vs_line, int32_t *ae_index)
{
	int32_t ret = 0;
	ae_reg_array[info->port][++(*ae_index)] = hcg_line >> 8;
	ae_reg_array[info->port][(*ae_index)+=2] = hcg_line & 0xff;
	ae_reg_array[info->port][(*ae_index)+=2] = vs_line >> 8;
	ae_reg_array[info->port][(*ae_index)+=2] = vs_line & 0xff;
	if (*ae_index > sizeof(ae_reg_array) / sizeof(uint32_t) - 1) {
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
static int32_t set_again_reg(hal_control_info_t *info, float hcg_again, float lcg_again,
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

	ae_reg_array[info->port][(*ae_index)+=2] = hcg_real_again >> 8;
	ae_reg_array[info->port][(*ae_index)+=2] = hcg_real_again & 0xff;
	ae_reg_array[info->port][(*ae_index)+=2] = lofic_real_again >> 8;
	ae_reg_array[info->port][(*ae_index)+=2] = lofic_real_again & 0xff;
	ae_reg_array[info->port][(*ae_index)+=2] = lcg_real_again >> 8;
	ae_reg_array[info->port][(*ae_index)+=2] = lcg_real_again & 0xff;
	ae_reg_array[info->port][(*ae_index)+=2] = vs_real_again >> 8;
	ae_reg_array[info->port][(*ae_index)+=2] = vs_real_again & 0xff;

	if (*ae_index > sizeof(ae_reg_array) / sizeof(uint32_t) - 1) {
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
static int32_t set_dgain_reg(hal_control_info_t *info, float hcg_dgain, float lcg_dgain,
		float lofic_dgain, float vs_dgain, int32_t *ae_index)
{
	int32_t ret = 0;
	uint16_t hcg_real_dgain, lcg_real_dgain, lofic_real_dgain, vs_real_dgain;
	hcg_real_dgain = (uint16_t)(hcg_dgain * 1024);
	lcg_real_dgain = (uint16_t)(lcg_dgain * 1024);
	lofic_real_dgain = (uint16_t)(lofic_dgain * 1024);
	vs_real_dgain = (uint16_t)(vs_dgain * 1024);

	ae_reg_array[info->port][(*ae_index)+=2] = (uint8_t)(hcg_real_dgain >> 10);
	ae_reg_array[info->port][(*ae_index)+=2] = (uint8_t)(hcg_real_dgain >> 2);
	ae_reg_array[info->port][(*ae_index)+=2] =
		(uint8_t)((hcg_real_dgain & 0x0003) << 6);
	ae_reg_array[info->port][(*ae_index)+=2] = (uint8_t)(lofic_real_dgain >> 10);
	ae_reg_array[info->port][(*ae_index)+=2] = (uint8_t)(lofic_real_dgain >> 2);
	ae_reg_array[info->port][(*ae_index)+=2] =
		(uint8_t)((lofic_real_dgain & 0x0003) << 6);
	ae_reg_array[info->port][(*ae_index)+=2] = (uint8_t)(lcg_real_dgain >> 10);
	ae_reg_array[info->port][(*ae_index)+=2] = (uint8_t)(lcg_real_dgain >> 2);
	ae_reg_array[info->port][(*ae_index)+=2] =
		(uint8_t)((lcg_real_dgain & 0x0003) << 6);
	ae_reg_array[info->port][(*ae_index)+=2] = (uint8_t)(vs_real_dgain >> 10);
	ae_reg_array[info->port][(*ae_index)+=2] = (uint8_t)(vs_real_dgain >> 2);
	ae_reg_array[info->port][(*ae_index)+=2] =
		(uint8_t)((vs_real_dgain & 0x0003) << 6);

	if (*ae_index > sizeof(ae_reg_array) / sizeof(uint32_t) - 1) {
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
	int32_t ae_index = 0;
	static int old_ex = 0;
	static int number = 0;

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

	ret = set_line_reg(info, hcg.line, vs.line, &ae_index);
	if (ret < 0) {
		vin_err("port [%d] set_line_reg fail\n", info->port);
		return ret;
	}
	ret = set_again_reg(info, hcg.again, lcg.again, lofic.again, vs.again, &ae_index);
	if (ret < 0) {
		vin_err("port [%d] set_again_reg fail\n", info->port);
		return ret;
	}
	ret = set_dgain_reg(info, hcg.dgain, lcg.dgain, lofic.dgain, vs.dgain, &ae_index);
	if (ret < 0) {
		vin_err("port [%d] set_dgain_reg fail\n", info->port);
		return ret;
	}

	ret = write_ae_reg(info);
	if (ret < 0) {
		vin_err("port [%d] write_awb_reg failed\n", info->port);
		return ret;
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

	if (deserial_if == NULL) {
		vin_err("deserial_if is NULL\n");
		return -1;
	}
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
	ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
	if (ret < 0) {
		vin_err("serial mfp config fail\n");
		return ret;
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
};
