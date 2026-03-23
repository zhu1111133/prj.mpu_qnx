//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[ovx5b]:" fmt

#define SENSOR_ADDRESS 		(0x36)

#define X5B_AGAIN_ADDR_H 	(0x3508)
#define X5B_AGAIN_ADDR_L 	(0x3509)
#define X5B_LINE_ADDR_H 	(0x3501)
#define X5B_LINE_ADDR_L 	(0x3502)
#define X5B_DGAIN_ADDR_H 	(0x350A)
#define X5B_DGAIN_ADDR_M 	(0x350B)
#define X5B_DGAIN_ADDR_L 	(0x350C)

#define AGAIN_MIN (0)
#define AGAIN_MAX (15.5)
#define DGAIN_MIN (0)
#define DGAIN_MAX (15.5)

#define OVX5B_30FPS_VMAX 	(2128)
#define OVX5B_30FPS_HMAX 	(376)
#define ACTIVE_WIDTH 		(2592)
#define ACTIVE_HEIGHT 		(1944)

#include <stdint.h>
#include <string.h>
#include <fcntl.h>
#include "inc/ovx5b_setting.h"
#include "inc/sensorstd_common.h"
#include "../serial/max_serial.h"
#include <math.h>

#define EN_DRIVER_CONTROL 0U

typedef int32_t (*SENSOR_CONFIG_FUNC)(sensor_info_t *sensor_info);
static uint32_t ae_enable[CAM_MAX_NUM];
static uint32_t awb_enable[CAM_MAX_NUM];

#define CONFIG_INDEX_ALL ( \
	AE_DISABLE | \
	AWB_DISABLE | \
	TEST_PATTERN | \
	FLIP | \
	MIRROR | \
	TRIG_SHUTTER_SYNC \
	)

emode_data_t emode_data[MODE_TYPE_MAX] = {
	[SENSING_M24F140D10_S0T7E3R0] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x36,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[SENSING_M24F140D4_S0T7E3R0] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x36,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
};

static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(SENSING_M24F140D10_S0T7E3R0, "0.0.1", "null", "null", &emode_data[SENSING_M24F140D10_S0T7E3R0]),
	SENSOR_EMADD(SENSING_M24F140D4_S0T7E3R0, "0.0.1", "null", "null", &emode_data[SENSING_M24F140D4_S0T7E3R0]),
	SENSOR_EMEND(),
};

static int32_t sensor_config_index_ae_disable(sensor_info_t *sensor_info);
static int32_t sensor_config_index_awb_disable(sensor_info_t *sensor_info);
static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info);
static int32_t sensor_config_index_filp_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_mirror_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_shutter_mode(sensor_info_t *sensor_info);

static SENSOR_CONFIG_FUNC sensor_config_index_funcs[B_CONFIG_INDEX_MAX] = {
	[B_AE_DISABLE] = sensor_config_index_ae_disable,
	[B_AWB_DISABLE] = sensor_config_index_awb_disable,
	// [B_TEST_PATTERN] = sensor_config_index_test_pattern,
	// [B_FLIP] = sensor_config_index_filp_setting,
	// [B_MIRROR] = sensor_config_index_mirror_setting,
	[B_TRIG_SHUTTER_SYNC] = sensor_config_index_trig_shutter_mode,
};

static int32_t sensor_config_index_awb_disable(sensor_info_t *sensor_info)
{
	awb_enable[sensor_info->dev_port] = ~HAL_AWB_CCT_CONTROL;
	vin_info("awb is disabled\n");
	return 0;
}

static int32_t sensor_config_index_ae_disable(sensor_info_t *sensor_info)
{
	ae_enable[sensor_info->dev_port] = ~HAL_AE_LINE_GAIN_CONTROL;
	vin_info("ae is disabled\n");
	return 0;
}

static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info)
{
	int32_t i, ret = RET_OK;

	return ret;
}

static int32_t sensor_config_index_mirror_setting(sensor_info_t *sensor_info)
{
	/* mirror enable */
	int32_t mirror;
	int32_t ret = -1;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	return ret;
}

static int32_t sensor_config_index_filp_setting(sensor_info_t *sensor_info)
{
	/* flip enable */
	int32_t flip;
	int32_t ret = -1;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	return ret;
}

static int32_t sensor_config_index_trig_shutter_mode(sensor_info_t *sensor_info)
{
	int32_t i, ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t trig_pin_num = 0;
	int32_t setting_size = 0;
	int32_t ser_trig_mfp;
	uint8_t gpio_id;
	maxdes_ops_t *maxops = NULL;
	int32_t trigger_gpio;
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	deserial_module_t *deserial_ops_s = NULL;

	if (deserial_if == NULL) {
		vin_err("deserial_if is NULL\n");
		return -1;
	}

	deserial_ops_s = (deserial_module_t *)(deserial_if->deserial_ops);
	if (deserial_ops_s == NULL) {
	    vin_err("deserial_if is NULL\n");
		return -1;
	}

#ifdef CAMERA_FRAMEWORK_HBN
	maxops = DESERIAL_MAXOPS(deserial_if);
#else
	maxops = &(deserial_ops_s->ops.max);
#endif
	if (maxops == NULL) {
		vin_err("maxops is NULL\n");
		return -1;
	}
	for (int32_t i = 0; i < DES_LINK_NUM_MAX; i++)
		if (TRIG_PIN(deserial_if, i) >= 0)
			trig_pin_num++;

	if (trig_pin_num == 1)
		gpio_id = 1;
	else
		gpio_id = sensor_info->deserial_port;

	ser_trig_mfp = vin_sensor_emode_parse(sensor_info, 'T');
	if (ser_trig_mfp < 0) {
		vin_err("sensor_mode_parse trig pin fail\n");
		return ser_trig_mfp;
	}
	ret = maxops->mfp_cfg(deserial_if, GPIO_TX_GMSL, gpio_id, sensor_info->deserial_port);
	if (ret < 0) {
		vin_err("%s mfp trig config fail!!!\n", deserial_if->deserial_name);
		return ret;
	}

	usleep(20*1000);

	ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
	if (ret < 0) {
		vin_err("serial mfp config fail\n");
		return ret;
	}

	usleep(100*1000);
    return ret;
}

void sensor_common_data_init(sensor_info_t *sensor_info,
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
		sizeof(turning_data->sensor_name));
	turning_data->sensor_name[(sizeof(turning_data->sensor_name) - 1)] = '\0';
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
int32_t sensor_param_init(sensor_info_t *sensor_info,
			sensor_turning_data_t *turning_data)
{
	int32_t ret = RET_OK;
	float fps;

    if (30 == sensor_info->fps) {
        turning_data->sensor_data.VMAX = OVX5B_30FPS_VMAX;
        turning_data->sensor_data.HMAX = OVX5B_30FPS_HMAX;
    } else {
        vin_err("Invalid fps: %d\n", sensor_info->fps);
        return -RET_ERROR;
    }
    turning_data->sensor_data.active_width = ACTIVE_WIDTH;
    turning_data->sensor_data.active_height = ACTIVE_HEIGHT;

    if (PWL_M == sensor_info->sensor_mode) {
        turning_data->sensor_data.exposure_time_min = 1;
        turning_data->sensor_data.exposure_time_max = turning_data->sensor_data.VMAX - 30U;
        turning_data->sensor_data.exposure_time_long_max =  turning_data->sensor_data.VMAX - 30U;
        turning_data->sensor_data.lines_per_second = 63830;
    } else {
        vin_err("Invalid sensor mode: %d\n", sensor_info->sensor_mode);
        return -RET_ERROR;
    }
	turning_data->sensor_data.gain_max = 1024 * 8192;
	turning_data->sensor_data.analog_gain_max = 1024*8192;
	turning_data->sensor_data.digital_gain_max = 1024*8192;

	/* calculate lines_per_second
	hts = 376, sclk = 24mhz
	row_time = hts/sclk = 15.666667us
	lines_per_second = 1/row_time = 63829.78 */

	turning_data->sensor_data.turning_type = 6;   // gain calc
	turning_data->sensor_data.conversion = 1;
	turning_data->sensor_data.fps = sensor_info->fps;
	vin_dbg("HMAX = %d, VMAX = %d, width = %d, height = %d, lines_per_second = %d, xclk = %d, fps = %d\n",
		   turning_data->sensor_data.HMAX, turning_data->sensor_data.VMAX,
		   turning_data->sensor_data.active_width, turning_data->sensor_data.active_height,
		   turning_data->sensor_data.lines_per_second, sensor_info->sensor_clk, sensor_info->fps);

	sensor_data_bits_fill(&turning_data->sensor_data, 20);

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
	if(sizeof(turning_data->stream_ctrl.stream_on) >= sizeof(ovx5b_stream_on_setting)) {
		memcpy(stream_on, ovx5b_stream_on_setting, sizeof(ovx5b_stream_on_setting));
	} else {
		vin_err("Number of registers on stream over 10\n");
		return -RET_ERROR;
	}
	if(sizeof(turning_data->stream_ctrl.stream_on) >= sizeof(ovx5b_stream_off_setting)) {
		memcpy(stream_off, ovx5b_stream_off_setting, sizeof(ovx5b_stream_off_setting));
	} else {
		vin_err("Number of registers off stream over 10\n");
		return -RET_ERROR;
	}
	return ret;
}

/**
 * @brief sensor_pwl_data_init : sensor linear mode
 *
 * @param [in] sensor_info : sensor_info parsed from cam json
 *
 * @return ret
 */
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
    turning_data.pwl.line = IMX728_SP1;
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

    turning_data.sensor_data.data_width = 10;
    turning_data.sensor_data.bayer_pattern = BAYER_PATTERN_GRBIR_4X4;
    turning_data.sensor_data.bayer_start = 3;
    turning_data.led_info.type = 1;
    turning_data.led_info.neg_value = 0x0;
    turning_data.led_info.pos_value = 0xff;
    turning_data.led_info.reg_addr = 0x3b20;

    ret = vin_sensor_tuning_init(sensor_info, &turning_data); /* PRQA S 4513 */
    if (ret < 0) {
        vin_err("sensor_%d ioctl turning param fail %d\n",
				sensor_info->port, ret);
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

int32_t sensor_poweron(sensor_info_t *sensor_info)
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

int32_t sensor_mode_config_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0, i;

	vin_info("port:%d config sensor_mode: %d extra_mode: %d\n", sensor_info->port,
			sensor_info->sensor_mode, sensor_info->extra_mode);

	/*sensor_init*/
	if(sensor_info->extra_mode == RAW_TYPE){
		setting_size = sizeof(ovx5b_raw_init_setting) / sizeof(uint32_t)/2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->isp_addr, 2, setting_size, ovx5b_raw_init_setting);
		if(ret < 0) {
			vin_err("ovx5b_raw_init_setting %s fail\n", sensor_info->sensor_name);
			return -1;
		}
		setting_size = sizeof(ovx5b_strobe_setting) / sizeof(uint32_t)/2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
							setting_size, ovx5b_strobe_setting);
		if (ret < 0) {
			vin_err("write ovx5b_INIT_setting error\n");
			return ret;
		}

		setting_size = sizeof(ovx5b_isp_bypass_setting) / sizeof(uint32_t)/2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->isp_addr, 2,
							setting_size, ovx5b_isp_bypass_setting);
		if (ret < 0) {
			vin_err("write ovx5b_isp_bypass_setting error\n");
			return ret;
		}
	} else if (sensor_info->extra_mode == YUV422_TYPE) {
		setting_size = sizeof(ovx5b_yuv_init_setting) / sizeof(uint32_t)/2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->isp_addr, 2, setting_size, ovx5b_yuv_init_setting);
		if(ret < 0) {
			vin_err("ovx5b_yuv_init_setting %s fail\n", sensor_info->sensor_name);
			return -1;
		}
		setting_size = sizeof(ovx5b_strobe_setting) / sizeof(uint32_t)/2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
							setting_size, ovx5b_strobe_setting);
		if (ret < 0) {
			vin_err("write ovx5b_INIT_setting error\n");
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

int sensor_init(sensor_info_t *sensor_info)
{
	int ret = 0;
	int setting_size=0;

	if (sensor_info->dev_port < 0) {
		vin_err("%s dev_port must be valid\n", __func__);
		return -1;
	}
	ae_enable[sensor_info->dev_port] = HAL_AE_LINE_GAIN_CONTROL;
	awb_enable[sensor_info->dev_port] = HAL_AWB_CCT_CONTROL;

	/* 1.power on*/
	ret = sensor_poweron(sensor_info);
	if (ret < 0) {
		vin_err("%d : sensor_poweron %s fail\n", __LINE__, sensor_info->sensor_name);
		return ret;
	}

	if(sensor_info->sen_devfd <= 0) {
		char str[24] = {0};

		snprintf(str, sizeof(str), "/dev/port_%d", sensor_info->dev_port);
		if ((sensor_info->sen_devfd = open(str, O_RDWR)) < 0) {
			vin_err("port%d: %s open fail\n", sensor_info->port, str);
			return -RET_ERROR;
		}
	}
	vin_dbg("/dev/port_%d success sensor_info->sen_devfd %d\n",
			 sensor_info->dev_port, sensor_info->sen_devfd);

	/* 2. sensor mode config */
	 ret = max_serial_init(sensor_info);
	 if (ret < 0) {
		vin_err("max serial init error\n");
		return ret;
	}

	/* 3. config_index_init */
	ret = sensor_config_do(sensor_info, CONFIG_INDEX_ALL, sensor_config_index_funcs);

	/* 4. sensor mode config */
	ret = sensor_mode_config_init(sensor_info);
	if (ret < 0) {
		vin_err("%d : init %s fail\n", __LINE__, sensor_info->sensor_name);
	}

	return ret;
}

int32_t sensor_start(sensor_info_t *sensor_info)
{
	int ret = 0;
	int setting_size = 0;
  	deserial_info_t *deserial_if = (deserial_info_t *)sensor_info->deserial_info;
	setting_size = sizeof(ovx5b_stream_on_setting) / sizeof(uint32_t)/2;
	vin_info("ovx5b_stream_on_setting_size = %d\n", setting_size);
	ret = vin_write_array(sensor_info->bus_num, deserial_if->deserial_addr, 2,
						setting_size, ovx5b_stream_on_setting);
	if(ret < 0) {
		vin_err("start %s fail\n", sensor_info->sensor_name);
    	return -1;
	}

	return ret;
}

int32_t sensor_stop(sensor_info_t *sensor_info)
{
	int ret = 0;
	int setting_size = 0;					
	usleep(100*1000);  
 	deserial_info_t *deserial_if = (deserial_info_t *)sensor_info->deserial_info;
	setting_size = sizeof(ovx5b_stream_off_setting) / sizeof(uint32_t)/2;
	vin_info("ovx5b_stream_off_setting_size = %d\n", setting_size);
	ret = vin_write_array(sensor_info->bus_num, deserial_if->deserial_addr, 2,
						setting_size, ovx5b_stream_off_setting);
	if(ret < 0) {
		vin_err("stop %s fail\n", sensor_info->sensor_name);
    	return -1;
	}
	return ret;
}

int32_t sensor_deinit(sensor_info_t *sensor_info)
{
	int32_t gpio, ret = RET_OK;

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

	if (sensor_info->sen_devfd != 0) {
		close(sensor_info->sen_devfd);
		sensor_info->sen_devfd = -1;
	}

	return ret;
}

int32_t sensor_poweroff(sensor_info_t *sensor_info)
{
	int32_t gpio, ret = RET_OK;

	ret = sensor_deinit(sensor_info);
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
	int i, ret = RET_OK;
	uint16_t curse_index;
	int bus = info->bus_num;
	uint8_t sensor_addr = info->sensor_addr;
	uint16_t gval;
	uint8_t gval_l,gval_h,gval_m;
	uint16_t lval;
	uint8_t lval_l,lval_h;	
	uint16_t real_again;
	uint16_t real_dgain;

	vin_dbg("port:%d, aexp mode %d, line:%d, again:%d, dgain:%d\n",
			info->port, mode, line[0], again[0], dgain[0]);

    if (PWL_M == info->sensor_mode) {
        // curse_index = sizeof(rgbir_ovx5b_again) / sizeof(uint32_t) - 1;
        // if (again[0] > curse_index)
        //     again[0] = curse_index;
        // else
        //     curse_index = again[0];

        // gval = (uint16_t)rgbir_ovx5b_again[curse_index];
		// vin_info(" again = %d \n", gval);
		// gval_l = gval & 0xff;
		// gval_h = (gval >> 8) & 0xff;
		float f_total_gain, f_again, f_dgain;
		f_total_gain = pow(2, ((float)(again[0] + dgain[0]) / 32));
		//again
		f_again = f_total_gain;
		COMPARE_AND_ASSIGN(f_again, AGAIN_MIN, AGAIN_MAX);
		real_again = (uint16_t)(f_again * 16);
		real_again = real_again << 4;
		gval_h = real_again >> 8;
		gval_l = real_again & 0xff;
		vin_dbg("again val total %f again %f high = 0x%x val low = 0x%x\n",
				f_total_gain, f_again, gval_h, gval_l);
		ret = hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, X5B_AGAIN_ADDR_L, gval_l);
		if(ret < 0) {
			return ret;
		}
		ret = hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, X5B_AGAIN_ADDR_H, gval_h);
		if(ret < 0) {
			return ret;
		}

		// line
		lval = line[0];
		lval_l = lval & 0xff;
		lval_h = (lval >> 8) & 0xff;
		vin_dbg(" line val high = 0x%x val low = 0x%x\n", lval_h, lval_l);
		ret = hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, X5B_LINE_ADDR_L, lval_l);
		if(ret < 0) {
			return ret;
		}
		ret = hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, X5B_LINE_ADDR_H, lval_h);
		if(ret < 0) {
			return ret;
		}

		//dgain
		f_dgain = f_total_gain / f_again;
		COMPARE_AND_ASSIGN(f_dgain, DGAIN_MIN, DGAIN_MAX);
		real_dgain = (uint16_t)(f_dgain * 1024);
		gval_h = (uint8_t)(real_dgain >> 10);
		gval_m = (uint8_t)(real_dgain >> 2);
		gval_l = (uint8_t)((real_dgain & 0x0003) << 6);
		vin_dbg("dgain val total = %d, high = 0x%x med = 0x%x low = 0x%x\n",
				real_dgain, gval_h, gval_m, gval_l);
		ret = hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, X5B_DGAIN_ADDR_H, gval_h);
		if(ret < 0) {
			return ret;
		}
		ret = hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, X5B_DGAIN_ADDR_M, gval_m);
		if(ret < 0) {
			return ret;
		}
		ret = hb_vin_i2c_write_reg16_data8(info->bus_num, info->sensor_addr, X5B_DGAIN_ADDR_L, gval_l);
		if(ret < 0) {
			return ret;
		}
	} else {
		vin_err("Invid sensor mode: %d\n", info->sensor_mode);
		return -RET_ERROR;
	}

	return ret;
}

/**
 * @brief sensor_awb_cct_control : awb control
 *
 * @param [in] info : sensor info
 * @param [in] mode : mode
 * @param [in] rgain : isp rgain
 * @param [in] bgain : isp bgain
 * @param [in] grgain : isp grgain
 * @param [in] gbgain : isp gbgain
 * @param [in] color_temper : isp color temperature
 *
 * @return ret
 */
static int32_t sensor_awb_cct_control(hal_control_info_t *info, uint32_t mode, uint32_t rgain,
			uint32_t bgain, uint32_t grgain, uint32_t gbgain, uint32_t color_temper)
{
	int ret = RET_OK;
	uint16_t val = 0;
	uint16_t get_val = 0;
	int bus = info->bus_num;
	uint8_t sensor_addr = info->sensor_addr;
	vin_dbg("port:%d, 1 awb rgain: 0x%x, bgain: 0x%x, grgain: %d, gbgain: %d, color_temp: %d\n",
			info->port, rgain, bgain, grgain, gbgain, color_temper);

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
#if (!EN_DRIVER_CONTROL)
	/* enable awb_cct_control and aexp_line_gain_control */
	*enable = (HAL_AWB_CCT_CONTROL & awb_enable[port]) +
			  (HAL_AE_LINE_GAIN_CONTROL & ae_enable[port]);
	vin_info("dev_port %d enter userspace_control enable = %d\n", port, *enable);
#endif
	return 0;
}

#ifdef CAMERA_FRAMEWORK_HBN
SENSOR_MODULE_ECF(ovx5bstd, sensor_emode, sensor_config_index_funcs, CAM_MODULE_FLAG_A16D8);
sensor_module_t ovx5bstd = {
	.module = SENSOR_MNAME(ovx5bstd),
#else
sensor_module_t ovx5bstd = {
	.module = "ovx5bstd",
	.emode = sensor_emode,
#endif
	.init = sensor_init,
	.start = sensor_start,
	.stop = sensor_stop,
	.deinit = sensor_deinit,
	.aexp_line_gain_control = sensor_aexp_line_gain_control,
	.awb_cct_control = sensor_awb_cct_control,
	.power_on = sensor_poweron,
	.power_off = sensor_poweroff,
	.userspace_control = sensor_userspace_control,
};



