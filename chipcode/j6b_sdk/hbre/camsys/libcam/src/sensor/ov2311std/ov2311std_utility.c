//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[ov2311std]:" fmt

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "inc/hb_vin.h"
#include "./hb_cam_utility.h"
#include "./hb_i2c.h"
#include "inc/ov2311std_setting.h"
#include "inc/sensorstd_common.h"
#include "../serial/max_serial.h"
#include "inc/sensor_effect_common.h"

#define STR_LEN		128
#define EN_DRIVER_CONTROL 0
#define LINE_REG_H 0x3501
#define LINE_REG_L 0x3502 //Exposure[15:8]
#define GAIN_REG_H 0x3508
#define GAIN_REG_L 0x3509
#define LED_ADDR 0x4A

#define CONFIG_INDEX_ALL ( \
		DPHY_PORTB | \
		DPHY_COPY \
		)

static uint32_t ae_enable[CAM_MAX_NUM];

static emode_data_t emode_data[MODE_TYPE_MAX] = {
	[ZH_M27D4I1_S0R0L3] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x6d,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[INVO_M24D10_S2R7L3N2] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x60,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
};

static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(ZH_M27D4I1_S0R0L3, "0.0.1", "NULL", "NULL", &emode_data[ZH_M27D4I1_S0R0L3]),
	SENSOR_EMADD(INVO_M24D10_S2R7L3N2, "0.0.1", "lib_CZ_O11NO_F054_044_L.so", "0.24.6.11", &emode_data[INVO_M24D10_S2R7L3N2]),
	SENSOR_EMEND()
};

static int32_t sensor_config_index_dphy_portb(sensor_info_t *sensor_info);
static int32_t sensor_config_index_dphy_copy(sensor_info_t *sensor_info);

static SENSOR_CONFIG_FUNC sensor_config_index_funcs[B_CONFIG_INDEX_MAX] = {
	[B_DPHY_PORTB] = sensor_config_index_dphy_portb,
	[B_DPHY_COPY] = sensor_config_index_dphy_copy,
};

static int32_t sensor_config_index_dphy_portb(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	deserial_info_t *deserial_if = sensor_info->deserial_info;

	if (deserial_if == NULL) {
		vin_err("no deserial here\n");
		return -RET_ERROR;
	}
	pdata = max96712_phy_portb_init_setting;
	setting_size = sizeof(max96712_phy_portb_init_setting)/sizeof(uint32_t)/2;
	ret = vin_write_array(deserial_if->bus_num, deserial_if->deserial_addr, REG16_VAL8,
							setting_size, pdata);
	if (ret < 0) {
		vin_err("write max96712 portb register error\n");
		return -RET_ERROR;
	}
	return ret;
}

static int32_t sensor_config_index_dphy_copy(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	deserial_info_t *deserial_if = sensor_info->deserial_info;

	if (deserial_if == NULL) {
		vin_err("no deserial here\n");
		return -RET_ERROR;
	}
	pdata = max96712_phy_cpB2A_init_setting;
	setting_size = sizeof(max96712_phy_cpB2A_init_setting)/sizeof(uint32_t)/2;
	ret = vin_write_array(deserial_if->bus_num, deserial_if->deserial_addr, REG16_VAL8,
							setting_size, pdata);
	if (ret < 0) {
		vin_err("write max96712 portb register error\n");
		return -RET_ERROR;
	}
	return ret;
}

static int32_t sensor_poweron(sensor_info_t *sensor_info)
{
	uint32_t gpio;
	int32_t ret = RET_OK;

	if(sensor_info->power_mode) {
		for(gpio = 0; gpio < sensor_info->gpio_num; gpio++) {
			if(sensor_info->gpio_pin[gpio] != -1) {
				ret = vin_power_ctrl((uint32_t)sensor_info->gpio_pin[gpio],
										sensor_info->gpio_level[gpio]);
				usleep(sensor_info->power_delay *1000);
				ret =  (int32_t)((uint32_t)ret | (uint32_t)vin_power_ctrl((uint32_t)sensor_info->gpio_pin[gpio],
										1-sensor_info->gpio_level[gpio]));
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

static int32_t sensor_ov2311_raw_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t serial_addr, poc_addr, sensor_addr, bus, deserial_addr;
	deserial_info_t *deserial_if = (deserial_info_t *)sensor_info->deserial_info;
	int32_t ser_model;

	bus = deserial_if->bus_num;
	deserial_addr = deserial_if->deserial_addr;
    poc_addr = deserial_if->poc_addr;
    serial_addr = sensor_info->serial_addr;
	sensor_addr = sensor_info->sensor_addr;
	ser_model = vin_sensor_emode_parse(sensor_info, 'S');
	if (ser_model < 0) {
		vin_err("sensor get serial mode fail\n");
		return ser_model;
	}

    if (!strcmp(deserial_if->deserial_name, "max96712")) {
		if (deserial_if->deserial_attr & BIT(0)) {
			pdata = max96712_dms_init_setting_4lane;
			setting_size = sizeof(max96712_dms_init_setting_4lane) / sizeof(uint32_t) / 2;
			ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
			if (ret < 0) {
				vin_err("write max96712 dms register error\n");
				return ret;
			}
		} else {
			pdata = ZH2311_raw_setting_reset;
			setting_size = sizeof(ZH2311_raw_setting_reset) / sizeof(uint32_t) / 2;
			ret = vin_write_array(sensor_info->bus_num, sensor_addr, REG16_VAL8, setting_size, pdata);
			if (ret < 0) {
				vin_err("write OV2311 reset register error\n");
				return ret;
			}
			usleep(1000);

			pdata = ZH2311_raw_30fps_setting;
			setting_size = sizeof(ZH2311_raw_30fps_setting) / sizeof(uint32_t) / 2;
			ret = vin_write_array(sensor_info->bus_num, sensor_addr, REG16_VAL8, setting_size, pdata);
			if (ret < 0) {
				vin_err("write OV2311 init register error\n");
				return ret;
			}
			usleep(1000);

			pdata = ZH2311_raw_30fps_led_setting;
			setting_size = sizeof(ZH2311_raw_30fps_led_setting) / sizeof(uint32_t) / 2;
			ret = vin_write_array(sensor_info->bus_num, LED_ADDR, REG8_VAL8, setting_size, pdata);
			if (ret < 0) {
				vin_err("write OV2311 led register error\n");
				return ret;
			}
			usleep(1000);
		}
	} else if (!strcmp(deserial_if->deserial_name, "max9296")) {
		if ((sensor_info->extra_mode == ZH_M27D4I1_S0R0L3) && (ser_model == MAX9295A)) {
			ret = vin_i2c_write_retry(bus, serial_addr, REG16_VAL8, SERIAL_PIPEX_ID_REG,
										(uint8_t)(sensor_info->deserial_port + 1));
			if (ret < 0) {
				vin_err("write register error\n");
				return ret;
			}
		} else {
			hb_vin_i2c_write_reg8_data8(bus, 0x28, POC_REG_ADDR, (uint8_t)0x1e);
			hb_vin_i2c_write_reg8_data8(bus, 0x28, POC_REG_ADDR, (uint8_t)0x1f);

			pdata = max96717_setting;
			setting_size = sizeof(max96717_setting) / sizeof(uint32_t) / 2;
			ret = vin_write_array(sensor_info->bus_num, sensor_info->serial_addr, REG16_VAL8, setting_size, pdata);

			pdata = max9296_setting;
			setting_size = sizeof(max9296_setting) / sizeof(uint32_t) / 2;
			ret = vin_write_array(deserial_if->bus_num, deserial_if->deserial_addr, REG16_VAL8, setting_size, pdata);

			pdata = ZH2311_raw_setting_reset;
			setting_size = sizeof(ZH2311_raw_setting_reset) / sizeof(uint32_t) / 2;
			ret = vin_write_array(sensor_info->bus_num, sensor_addr, REG16_VAL8, setting_size, pdata);
			if (ret < 0) {
				vin_err("write OV2311 init register error\n");
				return ret;
			}
			usleep(1000);

			pdata = ZH2311_raw_30fps_setting;
			setting_size = sizeof(ZH2311_raw_30fps_setting) / sizeof(uint32_t) / 2;
			ret = vin_write_array(sensor_info->bus_num, sensor_addr, REG16_VAL8, setting_size, pdata);
			if (ret < 0) {
				vin_err("write OV2311 init register error\n");
				return ret;
			}
			usleep(1000);

			pdata = ZH2311_raw_30fps_led_setting;
			setting_size = sizeof(ZH2311_raw_30fps_led_setting) / sizeof(uint32_t) / 2;
			ret = vin_write_array(sensor_info->bus_num, LED_ADDR, REG8_VAL8, setting_size, pdata);
			if (ret < 0) {
				vin_err("write OV2311 init register error\n");
				return ret;
			}
			usleep(1000);
		}
	}
	ret = sensor_config_do(sensor_info, CONFIG_INDEX_ALL, sensor_config_index_funcs);
	if (ret < 0) {
		vin_err("sensor config_index do fail!!!\n");
		return ret;
	}

	return ret;
}

static int32_t sensor_stream_on(sensor_info_t *sensor_info)
{
    int8_t ret = RET_OK;
    uint32_t *pdata = NULL, bus;
    deserial_info_t *deserial_if = (deserial_info_t *)(sensor_info->deserial_info);
    int32_t setting_size = 0, sensor_addr, deserial_addr;
    if (deserial_if == NULL) {
    		vin_err("no deserial here error\n");
    		return -HB_CAM_SERDES_CONFIG_FAIL;
    }

    bus = deserial_if->bus_num;
    deserial_addr = deserial_if->deserial_addr;

    if (!strcmp(deserial_if->deserial_name, "max9296")) {
    	pdata = max9296_stream_on_setting;
    	setting_size = sizeof(max9296_stream_on_setting) / sizeof(uint32_t) / 2;
    } else if (!strcmp(deserial_if->deserial_name, "max96712")) {
    	pdata = max96712_stream_on_setting;
    	setting_size = sizeof(max96712_stream_on_setting) / sizeof(uint32_t) / 2;
    }
    ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
    if (ret < 0) {
    	vin_err("des %s with sensor %s stream_on fail\n", deserial_if->deserial_name,
    			sensor_info->sensor_name);
    	return -HB_CAM_SERDES_STREAM_OFF_FAIL;
    }

    return ret;
}

static int32_t sensor_stream_off(sensor_info_t *sensor_info)
{
    int8_t ret = RET_OK;
    uint32_t *pdata = NULL, bus;
    deserial_info_t *deserial_if = (deserial_info_t *)(sensor_info->deserial_info);
    int32_t setting_size = 0, sensor_addr, deserial_addr;

    if (deserial_if == NULL) {
        vin_err("no deserial here error\n");
        return -HB_CAM_SERDES_CONFIG_FAIL;
    }
    bus = deserial_if->bus_num;
    deserial_addr = deserial_if->deserial_addr;

    if (!strcmp(deserial_if->deserial_name, "max9296")) {
    	pdata = max9296_stream_off_setting;
    	setting_size = sizeof(max9296_stream_off_setting) / sizeof(uint32_t) / 2;
    } else if (!strcmp(deserial_if->deserial_name, "max96712")) {
    	pdata = max96712_stream_off_setting;
    	setting_size = sizeof(max96712_stream_off_setting) / sizeof(uint32_t) / 2;
    }
    ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
    if (ret < 0) {
    	vin_err("des %s with sensor %s stream_off fail\n", deserial_if->deserial_name,
   			sensor_info->sensor_name);
    	return -HB_CAM_SERDES_STREAM_OFF_FAIL;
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

/**
 * @brief sensor_param_init : set sensor VTS, HTS, X/Y_START/END reg
 *
 * @param [in] sensor_info : sensor_info parsed from cam json
 * @param [in] turning_data : store sensor reg
 *
 * @return ret
 */
static int32_t sensor_param_init(sensor_info_t *sensor_info,
			sensor_turning_data_t *turning_data)
{
	int32_t ret = RET_OK;
	float fps;

    if (30 == sensor_info->fps) {
        turning_data->sensor_data.VMAX = 2849; //380E
        turning_data->sensor_data.HMAX = 936; //380C
    } else {
        vin_err("Invalid fps: %d\n", sensor_info->fps);
        return -RET_ERROR;
    }
    turning_data->sensor_data.active_width = 1600;
    turning_data->sensor_data.active_height = 1300;

    if (PWL_M == sensor_info->sensor_mode) {
        turning_data->sensor_data.exposure_time_min = 1;
        turning_data->sensor_data.exposure_time_max = turning_data->sensor_data.VMAX - 12U;
        turning_data->sensor_data.exposure_time_long_max =  turning_data->sensor_data.VMAX - 12U;
        turning_data->sensor_data.lines_per_second = 85470;//85470
    } else {
        vin_err("Invalid sensor mode: %d\n", sensor_info->sensor_mode);
        return -RET_ERROR;
    }
	turning_data->sensor_data.gain_max = 255 * 8192;
	turning_data->sensor_data.analog_gain_max = 255*8192;
	turning_data->sensor_data.digital_gain_max = 255*8192;

	/* calculate lines_per_second
	hts = 936, sclk = 24mhz
	row_time = hts/sclk  11.7us
	lines_per_second = 1/row_time = 10624 */

	turning_data->sensor_data.turning_type = 6;   // gain calc
	turning_data->sensor_data.conversion = 1;
	turning_data->sensor_data.fps = sensor_info->fps;
	vin_dbg("HMAX = %d, VMAX = %d, width = %d, height = %d, lines_per_second = %d, xclk = %d, fps = %d\n",
		   turning_data->sensor_data.HMAX, turning_data->sensor_data.VMAX,
		   turning_data->sensor_data.active_width, turning_data->sensor_data.active_height,
		   turning_data->sensor_data.lines_per_second, sensor_info->sensor_clk, sensor_info->fps);

	sensor_data_bayer_fill(&turning_data->sensor_data, 10, BAYER_START_R, BAYER_PATTERN_RGGB);
	sensor_data_bits_fill(&turning_data->sensor_data, 10);

	return ret;
}

/**
 * @brief sensor_stream_control_set : store stream on setting
 *
 * @param [in] turning_data : store sensor reg
 *
 * @return ret
 */
static int32_t sensor_stream_control_set(sensor_turning_data_t *turning_data)
{
	int32_t ret = RET_OK;
	uint32_t *stream_on = turning_data->stream_ctrl.stream_on;
	uint32_t *stream_off = turning_data->stream_ctrl.stream_off;

	turning_data->stream_ctrl.data_length = 2;
	if(sizeof(turning_data->stream_ctrl.stream_on) >= sizeof(max9296_stream_on_setting)) {
		memcpy(stream_on, max9296_stream_on_setting, sizeof(max9296_stream_on_setting));
	} else {
		vin_err("Number of registers on stream over 10\n");
		return -RET_ERROR;
	}
	if(sizeof(turning_data->stream_ctrl.stream_on) >= sizeof(max9296_stream_off_setting)) {
		memcpy(stream_off, max9296_stream_off_setting, sizeof(max9296_stream_off_setting));
	} else {
		vin_err("Number of registers off stream over 10\n");
		return -RET_ERROR;
	}
	return ret;
}


static int32_t sensor_pwl_data_init(sensor_info_t *sensor_info)
{
    int ret = RET_OK;
    uint32_t open_cnt = 0;
    sensor_turning_data_t turning_data;

	if (sensor_info->dev_port < 0) {
		vin_dbg("%s ignore dev_port,return ok\n", __func__);
		return RET_OK;
	}

	memset(&turning_data, 0, sizeof(sensor_turning_data_t));
    sensor_common_data_init(sensor_info, &turning_data);

    if (sensor_info->bus_type == I2C_BUS) {
		ret = sensor_param_init(sensor_info, &turning_data);
		if (ret < 0) {
			vin_err("sensor_param_init fail %d\n", ret);
			return -RET_ERROR;
		}
	}

#if EN_DRIVER_CONTROL
    turning_data.pwl.line = LINE_REG_H;
    turning_data.pwl.line_length = 4;
#endif

    ret = sensor_stream_control_set(&turning_data);
	if (ret < 0) {
		vin_err("sensor_stream_control_set fail %d\n", ret);
		return -RET_ERROR;
	}

#if EN_DRIVER_CONTROL
    turning_data.pwl.line_p.ratio = 1 << 8;
    turning_data.pwl.line_p.offset = 0;
    turning_data.pwl.line_p.max = turning_data.sensor_data.VMAX - 8U;

    turning_data.pwl.again_control_num = 1;
    turning_data.pwl.again_control[0] = FME_SENSAGAIN;
    turning_data.pwl.again_control_length[0] = 2;
    turning_data.pwl.dgain_control_num = 1;
    turning_data.pwl.dgain_control[0] = FME_SENSDGAIN;
    turning_data.pwl.dgain_control_length[0] = 2;

    turning_data.pwl.again_lut = malloc(256 * sizeof(uint32_t));
    turning_data.pwl.dgain_lut = malloc(256 * sizeof(uint32_t));

    if (turning_data.pwl.again_lut != NULL) {
        memset(turning_data.pwl.again_lut, 0xff, 256 * sizeof(uint32_t));
        memcpy(turning_data.pwl.again_lut, imx728_again_lut,
               sizeof(imx728_again_lut));
        for (open_cnt = 0; open_cnt < sizeof(imx728_again_lut) / sizeof(uint32_t);
             open_cnt++) {
			VIN_DOFFSET(&turning_data.pwl.again_lut[open_cnt], 2);
		}
    } else {
        vin_err("Invalid malloc\n");
        return -RET_ERROR;
    }

    if (turning_data.pwl.dgain_lut != NULL) {
        memset(turning_data.pwl.dgain_lut, 0xff, 256 * sizeof(uint32_t));
        memcpy(turning_data.pwl.dgain_lut, imx728_dgain_lut,
               sizeof(imx728_dgain_lut));
        for (open_cnt = 0; open_cnt < sizeof(imx728_dgain_lut) / sizeof(uint32_t);
             open_cnt++) {
			VIN_DOFFSET(&turning_data.pwl.dgain_lut[open_cnt], 2);
		}
    } else {
        vin_err("Invalid malloc\n");
        return -RET_ERROR;
    }

    /* Setting the awb gain param. */
    turning_data.sensor_awb.bgain_addr[0] = FULLMWBGAIN_B;
    turning_data.sensor_awb.bgain_length[0] = 2;
    turning_data.sensor_awb.rgain_addr[0] = FULLMWBGAIN_R;
    turning_data.sensor_awb.rgain_length[0] = 2;
    turning_data.sensor_awb.grgain_addr[0] = FULLMWBGAIN_GR;
    turning_data.sensor_awb.grgain_length[0] = 2;
    turning_data.sensor_awb.gbgain_addr[0] = FULLMWBGAIN_GB;
    turning_data.sensor_awb.gbgain_length[0] = 2;
#endif
    /* isp gain result directly write to 16 bit sensor. */
    turning_data.sensor_awb.rb_prec = 8;

	ret = vin_sensor_tuning_init(sensor_info, &turning_data);
	if (ret < 0) {
		vin_err("sensor_%d ioctl fail %d\n", sensor_info->port, ret);
#if EN_DRIVER_CONTROL
        goto err_exit;
#else
        return -RET_ERROR;
#endif
    }

#if EN_DRIVER_CONTROL
err_exit:
    if (turning_data.pwl.again_lut) {
        free(turning_data.pwl.again_lut);
        turning_data.pwl.again_lut = NULL;
    }
    if (turning_data.pwl.dgain_lut) {
        free(turning_data.pwl.dgain_lut);
        turning_data.pwl.dgain_lut = NULL;
    }
#endif
    return ret;
}

static int32_t sensor_ov2311_yuv_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t serial_addr, poc_addr, sensor_addr, bus, deserial_addr;
	deserial_info_t *deserial_if = (deserial_info_t *)sensor_info->deserial_info;
	int32_t ser_model;

	bus = deserial_if->bus_num;
	deserial_addr = deserial_if->deserial_addr;
    poc_addr = deserial_if->poc_addr;
    serial_addr = sensor_info->serial_addr;
	sensor_addr = sensor_info->sensor_addr;
	ser_model = vin_sensor_emode_parse(sensor_info, 'S');
	if (ser_model < 0) {
		vin_err("sensor get serial mode fail\n");
		return ser_model;
	}

    if (!strcmp(deserial_if->deserial_name, "max96712")) {
		if (deserial_if->deserial_attr & BIT(0)) {
			pdata = max96712_dms_init_setting_4lane;
			setting_size = sizeof(max96712_dms_init_setting_4lane) / sizeof(uint32_t) / 2;
			ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
			if (ret < 0) {
				vin_err("write max96712 dms register error\n");
				return ret;
			}
		}
	} else if (!strcmp(deserial_if->deserial_name, "max9296")) {
		if ((sensor_info->extra_mode == ZH_M27D4I1_S0R0L3) && (ser_model == MAX9295A)) {
			ret = vin_i2c_write_retry(bus, serial_addr, REG16_VAL8, SERIAL_PIPEX_ID_REG,
										(uint8_t)(sensor_info->deserial_port + 1));
			if (ret < 0) {
				vin_err("write register error\n");
				return ret;
			}
		}
	}
	ret = sensor_config_do(sensor_info, CONFIG_INDEX_ALL, sensor_config_index_funcs);
	if (ret < 0) {
		vin_err("sensor config_index do fail!!!\n");
		return ret;
	}

	return ret;
}

static int32_t sensor_init(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;
	deserial_info_t *deserial_if = (deserial_info_t *)sensor_info->deserial_info;

	ae_enable[sensor_info->dev_port] = HAL_AE_LINE_GAIN_CONTROL;

	if (deserial_if == NULL) {
		vin_err("no deserial here error\n");
		return -HB_CAM_SERDES_CONFIG_FAIL;
	}

	if (deserial_if->deserial_attr & BIT(1)) {
		vin_info("deserial init state = %d, no need to init des\n",
					deserial_if->deserial_attr);
		return RET_OK;
	}

    ret = sensor_poweron(sensor_info);
    if (ret < 0) {
      vin_err("%d : sensor_poweron %s fail\n", __LINE__, sensor_info->sensor_name);
      return ret;
    }

	ret = max_serial_init(sensor_info);
	if (ret < 0) {
		vin_err("serial init fail!\n");
		return ret;
	}

	if (sensor_info->extra_mode == 0) {
		ret = sensor_ov2311_yuv_init(sensor_info);
		if (ret < 0) {
			vin_err("2311 yuv init fail!\n");
			return ret;
		}
	} else {
		ret = sensor_ov2311_raw_init(sensor_info);
		if (ret < 0) {
			vin_err("sensor_ov2311_des_init fail\n");
			return ret;
		}
	}

	switch(sensor_info->sensor_mode) {
		case NORMAL_M:  //  normal
			/* ret = sensor_linear_data_init(sensor_info);
			if(ret < 0) {
				vin_err("sensor_linear_data_init %s fail\n", sensor_info->sensor_name);
				return ret;
			} */
			vin_info("sensor %s doesn't support linear mode\n", sensor_info->sensor_name);
			break;
		case PWL_M:
			ret = sensor_pwl_data_init(sensor_info);
			if (ret < 0) {
				vin_err("sensor_pwl_data_init %s fail\n", sensor_info->sensor_name);
				return ret;
			}
			break;
		default:
			vin_err("not support mode %d\n", sensor_info->sensor_mode);
			ret = -RET_ERROR;
			break;
	}

    return ret;
}

static int32_t sensor_start(sensor_info_t *sensor_info)
{
	int8_t ret = RET_OK;
	uint32_t *pdata = NULL, bus;
	deserial_info_t *deserial_if = (deserial_info_t *)(sensor_info->deserial_info);
	int32_t setting_size = 0, sensor_addr, deserial_addr;

	if (deserial_if == NULL) {
		vin_err("no deserial here error\n");
		return -HB_CAM_SERDES_CONFIG_FAIL;
	}

	bus = deserial_if->bus_num;
	sensor_addr = sensor_info->sensor_addr;
	deserial_addr = deserial_if->deserial_addr;

	if (!strcmp(deserial_if->deserial_name, "max96712")) {
		if (deserial_if->deserial_attr & BIT(1)) {
				pdata = max96712_j5b_dms_out_setting;
				setting_size = sizeof(max96712_j5b_dms_out_setting)/sizeof(uint32_t) / 2;
		}
		ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			vin_err("write max96712 start error\n");
			return ret;
		}
	}

	if (!strcmp(deserial_if->deserial_name, "max9296")) {
    	pdata = max9296_stream_on_setting;
    	setting_size = sizeof(max9296_stream_on_setting) / sizeof(uint32_t) / 2;
    	ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			vin_err("write max96712 start error\n");
			return ret;
		}
	}

	return ret;
}

static int32_t sensor_stop(sensor_info_t *sensor_info)
{
    int8_t ret = RET_OK;
    uint32_t *pdata = NULL;
    int32_t setting_size = 0;
	deserial_info_t *deserial_if = (deserial_info_t *)(sensor_info->deserial_info);

	if (deserial_if == NULL) {
		vin_err("no deserial here error\n");
		return -HB_CAM_SERDES_CONFIG_FAIL;
	}

	if (deserial_if->deserial_attr & BIT(0) ||
		deserial_if->deserial_attr & BIT(1)) {
        return ret;
	}
    pdata = serializer_pipex_stop;
    setting_size = sizeof(serializer_pipex_stop) / sizeof(uint32_t) / 2;
    ret = vin_write_array(sensor_info->bus_num, sensor_info->serial_addr, REG16_VAL8, setting_size, pdata);
    if (ret < 0) {
    	vin_err("sensor %s sensor stop fail\n", sensor_info->sensor_name);
    	return -HB_CAM_SERDES_STREAM_OFF_FAIL;
    }

    return ret;
}

static int32_t sensor_deinit(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint32_t gpio;

	if(sensor_info->power_mode) {
		for(gpio = 0; gpio < sensor_info->gpio_num; gpio++) {
			if(sensor_info->gpio_pin[gpio] != -1) {
				ret = vin_power_ctrl((uint32_t)sensor_info->gpio_pin[gpio],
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
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;

	ret = sensor_deinit(sensor_info);
	if (ret < 0) {
		vin_err("%s %s deinit failed\n", sensor_info->sensor_name, __func__);
	}

	return ret;
}

static int sensor_diag_nodes_init(sensor_info_t *sensor_info)
{
    int ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;

	vin_err("%s %s %s currently not supported\n", deserial_if->deserial_name, sensor_info->sensor_name, __func__);

    return ret;
}

static int32_t sensor_ae_control(hal_control_info_t *info, uint32_t mode,
		uint32_t *line, uint32_t line_num, uint32_t *again, uint32_t *dgain, uint32_t gain_num)
{
	int32_t i, ret = RET_OK;
	uint16_t curse_index;
	int bus = info->bus_num;
	uint8_t sensor_addr = info->sensor_addr;
	uint16_t gval;
	uint8_t gval_l, gval_h;
	uint16_t lval;
	uint8_t lval_l, lval_h;
	uint16_t strobe_val;
	uint8_t strobe_val_l, strobe_val_h;

	vin_dbg("port:%d, aexp mode %d, line:%d -> 0x%x, again:%d -> 0x%x, dgain:%d -> 0x%x\n",
			info->port, mode, line[0], line[0], again[0], ov2311_gain[again[0]], dgain[0], ov2311_gain[dgain[0]]);

    if (PWL_M == info->sensor_mode) {
		hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, 0X3208, 0X00);//group start

		// line
		lval = line[0];
		lval_l = lval & 0xff;
		lval_h = (lval >> 8) & 0xff;
		vin_info(" line val = 0x%x\n", lval);
		hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, LINE_REG_H, lval_h);
		hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, LINE_REG_L, lval_l);

		//GAIN
        curse_index = sizeof(ov2311_gain) / sizeof(uint32_t) - 1;
        if (again[0] > curse_index)
            again[0] = curse_index;
        else
            curse_index = again[0];

        gval = (uint16_t)ov2311_gain[curse_index];
		gval_l = gval & 0xff;
		gval_h = (gval >> 8) & 0xff;
		vin_info("index: %d gain val = 0x%x\n", curse_index, gval);
		hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, GAIN_REG_H, gval_h);
		hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, GAIN_REG_L, gval_l);

		//strobe cfg with ae
		strobe_val = 0xb21 - lval - 7;//strobe start point is VTS –Texposure –7 –Tnegative,
		strobe_val_l = strobe_val & 0xff;
		strobe_val_h = (strobe_val >> 8) & 0xff;
		vin_info(" stribe val = 0x%x\n", strobe_val);

		// STROBE CONTROL
		hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, 0X3927, lval_h);
		hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, 0X3928, lval_l);
		hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, 0X3929, strobe_val_h);
		hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, 0X392A, strobe_val_l);//3929: preopen strobe

		hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, 0X3208, 0X10);
		hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, 0X3208, 0XA0);
	} else {
		vin_err("Invid sensor mode: %d\n", info->sensor_mode);
		return -RET_ERROR;
	}

	return ret;
}

static int32_t sensor_userspace_control(uint32_t port, uint32_t *enable)
{
	/* enable awb_cct_control and aexp_line_gain_control */
	*enable = HAL_AE_LINE_GAIN_CONTROL & ae_enable[port];
	vin_info("dev_port %d enter userspace_control enable = %d\n", port, *enable);
	return 0;
}

SENSOR_MODULE_ECF(ov2311std, sensor_emode, sensor_config_index_funcs, CAM_MODULE_FLAG_A16D8);
sensor_module_t ov2311std = {
    .module = SENSOR_MNAME(ov2311std),
    .init = sensor_init,
    .start = sensor_start,
    .stop = sensor_stop,
    .deinit = sensor_deinit,
	.power_on = sensor_poweron,
	.power_off = sensor_poweroff,
	.stream_off = sensor_stream_off,
	.stream_on = sensor_stream_on,
	.aexp_line_gain_control = sensor_ae_control,
	.userspace_control = sensor_userspace_control,
	// .diag_nodes_init = sensor_diag_nodes_init,
};
