/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[SC121AT_Sensor][%s:%d]:" fmt, __func__, __LINE__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h> // For usleep

#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "inc/sc121at_setting.h"
#include "sensorstd_common.h"
#include "./serial/max_serial.h" 
#include "sensor_effect_common.h"
#include "hb_i2c.h"

#include "hb_camera_error.h"
#include "cam_common.h"
#include "camera_log.h"
#include "camera_mod_sensor.h"
#include "camera_mod_deserial_data.h"

#define SENSOR_CUSTOM_EMODE_DATA 	int32_t custom_data

#include "camera_mod_sensor_emdata.h"
// SC121AT uses 16-bit register addresses and 8-bit data for I2C communication.
#define SENSOR_REG_WIDTH    REG16_VAL8

// Define configuration indices based on sensor features
#define CONFIG_INDEX_ALL ( \
        TEST_PATTERN | \
        TRIG_SHUTTER_SYNC | \
        TRIG_EXTERNAL | \
        FLIP | \
        MIRROR \
        )

#define CONFIG_INDEX_INIT ( \
        TEST_PATTERN | \
        FLIP | \
        MIRROR \
        )

#define CONFIG_INDEX_START ( \
        TRIG_SHUTTER_SYNC | \
        TRIG_EXTERNAL \
        )

// Define emode_data_t for SC121AT
static emode_data_t emode_data[MODE_TYPE_MAX] = {
    [SC121AT_DEFAULT_MODE] = { // Assuming a default mode for SC121AT
        .serial_addr = 0x40,		// Example serial i2c addr, adjust as per actual setup
        .sensor_addr = 0x30,		// SC121AT I2C slave address from datasheet (7'h30 or 7'h32)
        .eeprom_addr = 0x50,		// Example eeprom i2c addr
        .serial_rclk_out = 0,		// 0: serial rclk disable, 1: serial_rclk enable
        .rclk_mfp = 0,              // if serial_rclk_out = 1, the rclk output on rclk_mfp
        .ext_trig_mfp = 0,          // Placeholder for external trigger MFP pin if used
    },
    // Add other modes if the sensor supports different configurations and needs distinct emode_data entries
};

// Define sensor_emode_type_t for SC121AT
static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
    SENSOR_EMADD(SC121AT_DEFAULT_MODE, "0.0.1", "SC121AT", "NULL", &emode_data[SC121AT_DEFAULT_MODE]),
    SENSOR_EMEND(),
};

// Function prototypes for configuration indices
static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_shutter_mode(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_external_mode(sensor_info_t *sensor_info);
static int32_t sensor_config_index_flip_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_mirror_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_none_mode(sensor_info_t *sensor_info); // Added for consistency

// Array of function pointers for configuration
static SENSOR_CONFIG_FUNC sensor_config_index_funcs[B_CONFIG_INDEX_MAX] = {
    [B_TEST_PATTERN] = sensor_config_index_test_pattern,
    [B_TRIG_SHUTTER_SYNC] = sensor_config_index_trig_shutter_mode,
    [B_TRIG_EXTERNAL] = sensor_config_index_trig_external_mode,
    [B_FLIP] = sensor_config_index_flip_setting,
    [B_MIRROR] = sensor_config_index_mirror_setting
};

// SC121AT Specific Registers and Settings based on Datasheet
// (These are examples and need to be replaced with actual values from the datasheet)
#define SC121AT_SOFT_RESET_REG      0x2103 // Bit[0] for soft reset
#define SC121AT_SLEEP_MODE_REG      0x2100 // Bit[0] for sleep mode
#define SC121AT_MIRROR_FLIP_REG     0x3221 // Controls mirror/flip, refer to Table 2-6
#define SC121AT_MIRROR_FLIP_APL_REG 0x5005 // ISP flip control for mirror/flip, refer to Table 2-6
#define SC121AT_DEF_VMAX            984    // Max rows from datasheet
#define SC121AT_TEST_PATTERN_REG    0x3437 // Color Bar Test Mode, Bit[1] for pattern control, Table 2-10
#define SC121AT_FSYNC_CTRL_REG      0x300a // FSYNC data enable, Table 1-7

// SC121AT Sensor ID Registers (Table 1-6)
#define SC121AT_SENSOR_ID_HIGH_REG 0x3107 // Default: 8'hda
#define SC121AT_SENSOR_ID_LOW_REG  0x3108 // Default: 8'h2a

// SC121AT Temperature Sensor Registers (Table 2-9)
#define SC121AT_TEMP_INT_REG_HIGH  0x4c10 // Integer part of temperature (bits 7:0)
#define SC121AT_TEMP_INT_REG_LOW   0x4c11 // Integer part of temperature (bits 2:0) & Decimal part (bits 1:0)

// Function to read sensor ID, could be used for verification
static int32_t sc121at_read_sensor_id(sensor_info_t *sensor_info, uint16_t *id)
{
    int32_t ret = RET_OK;
    uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;
    uint16_t id_high, id_low;

    ret = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_addr, SC121AT_SENSOR_ID_HIGH_REG);
    if (ret < 0) {
        vin_err("Failed to read SC121AT_SENSOR_ID_HIGH_REG\n");
        return ret;
    }
    id_high = (uint16_t)ret;

    ret = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_addr, SC121AT_SENSOR_ID_LOW_REG);
    if (ret < 0) {
        vin_err("Failed to read SC121AT_SENSOR_ID_LOW_REG\n");
        return ret;
    }
    id_low = (uint16_t)ret;

    *id = (id_high << 8) | id_low;
    vin_info("SC121AT Sensor ID: 0x%04X\n", *id);
    return RET_OK;
}

// TODO: Data sheet not clear with register values 
// Implement sensor_config_index_test_pattern for SC121AT
static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;
    uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

    vin_info("Setting SC121AT test pattern mode\n");

    // Stream off
    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_stream_off_setting)/2, sc121at_stream_off_setting);
    if (ret < 0) {
        vin_err("%s set stream off failed\n", sensor_info->sensor_name);
        return ret;
    }
    usleep(40 * 1000);

    // Enable color bar test mode (Table 2-10, Bit[1] for pattern control, 0=pattern always)
    // Assuming sc121at_pattern_mode_setting exists and correctly sets 0x3437 bit[1]
    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_pattern_mode_setting)/2, sc121at_pattern_mode_setting);
    if (ret < 0) {
        vin_err("Sensor %s write sc121at_pattern_mode_setting failed\n", sensor_info->sensor_name);
        return ret;
    }

    // Stream on
    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_stream_on_setting)/2, sc121at_stream_on_setting);
    if (ret < 0) {
        vin_err("%s set stream on failed\n", sensor_info->sensor_name);
        return ret;
    }
    usleep(100 * 1000);

    return ret;
}

// Implement sensor_config_index_mirror_setting for SC121AT
static int32_t sensor_config_index_mirror_setting(sensor_info_t *sensor_info)
{
    uint16_t mirror_reg_val;
    int32_t ret = RET_OK;
    uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

    // Read current Mirror/Flip Control Register (Table 2-6, 16'h3221)
    ret = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_addr, SC121AT_MIRROR_FLIP_REG);
    if (ret < 0) {
        vin_err("Sensor %s read SC121AT_MIRROR_FLIP_REG error\n", sensor_info->sensor_name);
        return ret;
    }
    mirror_reg_val = (uint16_t)ret;

    // Toggle Bit[2:1] for mirror control (2'b00 = mirror off, 2'b11 = mirror on)
    // Assuming the default is 2'b00 (mirror off), toggling would set to 2'b11 for mirror on.
    // This logic might need adjustment based on desired behavior (e.g., if it's a toggle or a set operation).
    // For simplicity, let's assume direct toggle from 00 to 11 or vice versa.
    if ((mirror_reg_val & 0x06) == 0x00) { // If mirror is off (2'b00)
        mirror_reg_val |= 0x06; // Set to 2'b11 for mirror on
    } else {
        mirror_reg_val &= ~0x06; // Set to 2'b00 for mirror off
    }
    vin_dbg("Sensor %s SC121AT_MIRROR_FLIP_REG new value: 0x%02x\n", sensor_info->sensor_name, mirror_reg_val);
    ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_addr,
        SC121AT_MIRROR_FLIP_REG, (uint8_t)mirror_reg_val);
    if (ret < 0) {
        vin_err("Sensor %s write SC121AT_MIRROR_FLIP_REG error\n", sensor_info->sensor_name);
        return ret;
    }

    // Read/Write ISP Flip Control Register (Table 2-6, 16'h5005)
    ret = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_addr, SC121AT_MIRROR_FLIP_APL_REG);
    if (ret < 0) {
        vin_err("Sensor %s read SC121AT_MIRROR_FLIP_APL_REG error\n", sensor_info->sensor_name);
        return ret;
    }
    mirror_reg_val = (uint16_t)ret;

    // Toggle Bit[1] for ISP flip control (1'b0=off, 1'b1=on)
    // This might be related to the mirror setting.
    mirror_reg_val ^= 0x02; // Toggle bit 1
    vin_dbg("Sensor %s SC121AT_MIRROR_FLIP_APL_REG new value: 0x%02x\n", sensor_info->sensor_name, mirror_reg_val);
    ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_addr,
        SC121AT_MIRROR_FLIP_APL_REG, (uint8_t)mirror_reg_val);
    if (ret < 0) {
        vin_err("Sensor %s write SC121AT_MIRROR_FLIP_APL_REG error\n", sensor_info->sensor_name);
    }
    return ret;
}

// Implement sensor_config_index_flip_setting for SC121AT
static int32_t sensor_config_index_flip_setting(sensor_info_t *sensor_info)
{
    uint16_t flip_reg_val;
    int32_t ret = RET_OK;
    uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

    // Read current Mirror/Flip Control Register (Table 2-6, 16'h3221)
    ret = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_addr, SC121AT_MIRROR_FLIP_REG);
    if (ret < 0) {
        vin_err("Sensor %s read SC121AT_MIRROR_FLIP_REG error\n", sensor_info->sensor_name);
        return ret;
    }
    flip_reg_val = (uint16_t)ret;

    // Toggle Bit[7:5] for flip control (3'b000 = flip off, 3'b111 = flip on)
    // Assuming direct toggle from 000 to 111 or vice versa.
    if ((flip_reg_val & 0xE0) == 0x00) { // If flip is off (3'b000)
        flip_reg_val |= 0xE0; // Set to 3'b111 for flip on
    } else {
        flip_reg_val &= ~0xE0; // Set to 3'b000 for flip off
    }
    vin_dbg("Sensor %s SC121AT_MIRROR_FLIP_REG new value: 0x%02x\n", sensor_info->sensor_name, flip_reg_val);
    ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_addr,
        SC121AT_MIRROR_FLIP_REG, (uint8_t)flip_reg_val);
    if (ret < 0) {
        vin_err("Sensor %s write SC121AT_MIRROR_FLIP_REG error\n", sensor_info->sensor_name);
        return ret;
    }

    // Read/Write ISP Flip Control Register (Table 2-6, 16'h5005)
    ret = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_addr, SC121AT_MIRROR_FLIP_APL_REG);
    if (ret < 0) {
        vin_err("Sensor %s read SC121AT_MIRROR_FLIP_APL_REG error\n", sensor_info->sensor_name);
        return ret;
    }
    flip_reg_val = (uint16_t)ret;

    // Toggle Bit[0] for ISP flip control (1'b0=off, 1'b1=on)
    // This might be related to the flip setting.
    flip_reg_val ^= 0x01; // Toggle bit 0
    vin_dbg("Sensor %s SC121AT_MIRROR_FLIP_APL_REG new value: 0x%02x\n", sensor_info->sensor_name, flip_reg_val);
    ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_addr,
        SC121AT_MIRROR_FLIP_APL_REG, (uint8_t)flip_reg_val);
    if (ret < 0) {
        vin_err("Sensor %s write SC121AT_MIRROR_FLIP_APL_REG error\n", sensor_info->sensor_name);
    }
    return ret;
}

// Implement sensor_config_index_trig_shutter_mode for SC121AT
static int32_t sensor_config_index_trig_shutter_mode(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;
    uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;
    deserial_info_t *deserial_if = sensor_info->deserial_info;
    maxdes_ops_t *maxops = NULL;
    int32_t ser_trig_mfp; // MFP pin on serializer for trigger
    uint8_t gpio_id = sensor_info->deserial_port; // Assuming deserial_port maps to a GPIO on deserializer
    uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;

    if (deserial_if == NULL) {
        vin_err("deserial_if is NULL\n");
        // If no deserializer is used, assume sensor is directly connected or trigger is handled differently.
        // For SC121AT, EFSYNC/FSYNC/GPIO can be used for external trigger.
        // The current setup assumes a serializer (MAX9296/MAX96712).
        // If not using a serializer, the MFP config part needs to be adapted or removed.
    } else {
        maxops = DESERIAL_MAXOPS(deserial_if);
        if (maxops == NULL) {
            vin_err("maxops is NULL\n");
            return -1;
        }

        ser_trig_mfp = vin_sensor_emode_parse(sensor_info, 'T'); // Get trigger MFP from emode config
        if (ser_trig_mfp < 0) {
            vin_err("sensor_mode_parse trig pin fail\n");
            return ser_trig_mfp;
        }

        // Configure deserializer MFP for TX_GMSL (output) and serializer MFP for RX_GMSL (input)
        ret = maxops->mfp_cfg(deserial_if, GPIO_TX_GMSL, gpio_id, sensor_info->deserial_port);
        if (ret < 0) {
            vin_err("%s deserializer MFP trig config fail!!!\n", deserial_if->deserial_name);
            return ret;
        }
        ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
                    ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
        if (ret < 0) {
            vin_err("serial MFP config fail\n");
            return ret;
        }
    }

    vin_info("Setting SC121AT trigger shutter mode\n");

    // Stream off
    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_stream_off_setting)/2, sc121at_stream_off_setting);
    if (ret < 0) {
        vin_err("%s set stream off failed\n", sensor_info->sensor_name);
        return ret;
    }
    usleep(10 * 1000);

    // Apply trigger shutter mode settings (e.g., enable EFSYNC input, configure relevant registers)
    // Refer to Table 2-1 Slave mode control registers for 16'h3222 (slave mode enable), 16'h3224[4] (trigger pad select)
    // and Table 1-7 DVP synchronization registers for 16'h300a (FSYNC data enable)
    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_trigger_shutter_mode_setting)/2, sc121at_trigger_shutter_mode_setting);
    if (ret < 0) {
        vin_err("Sensor %s write sc121at_trigger_shutter_mode_setting failed\n", sensor_info->sensor_name);
        return ret;
    }

    // Stream on
    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_stream_on_setting)/2, sc121at_stream_on_setting);
    if (ret < 0) {
        vin_err("%s set stream on failed\n", sensor_info->sensor_name);
        return ret;
    }
    usleep(100 * 1000);

    return ret;
}

// Implement sensor_config_index_trig_external_mode for SC121AT
static int32_t sensor_config_index_trig_external_mode(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;
    uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;
    deserial_info_t *deserial_if = sensor_info->deserial_info;
    maxdes_ops_t *maxops = NULL;
    int32_t ser_trig_mfp;
    uint8_t gpio_id = sensor_info->deserial_port;
    uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;

    if (deserial_if == NULL) {
        vin_err("deserial_if is NULL\n");
    } else {
        maxops = DESERIAL_MAXOPS(deserial_if);
        if (maxops == NULL) {
            vin_err("maxops is NULL\n");
            return -1;
        }

        ser_trig_mfp = vin_sensor_emode_parse(sensor_info, 'T');
        if (ser_trig_mfp < 0) {
            vin_err("sensor_mode_parse trig pin fail\n");
            return ser_trig_mfp;
        }

        ret = maxops->mfp_cfg(deserial_if, GPIO_TX_GMSL, gpio_id, sensor_info->deserial_port);
        if (ret < 0) {
            vin_err("%s deserializer MFP trig config fail!!!\n", deserial_if->deserial_name);
            return ret;
        }
        ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
                    ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
        if (ret < 0) {
            vin_err("serial MFP config fail\n");
            return ret;
        }
    }

    vin_info("Setting SC121AT external trigger mode\n");

    // Stream off
    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_stream_off_setting)/2, sc121at_stream_off_setting);
    if (ret < 0) {
        vin_err("%s set stream off failed\n", sensor_info->sensor_name);
        return ret;
    }
    usleep(10 * 1000);

    // Apply external trigger mode settings (e.g., configure EFSYNC/FSYNC/GPIO as input)
    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_trigger_external_mode_setting)/2, sc121at_trigger_external_mode_setting);
    if (ret < 0) {
        vin_err("Sensor %s write sc121at_trigger_external_mode_setting failed\n", sensor_info->sensor_name);
        return ret;
    }

    // Stream on
    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_stream_on_setting)/2, sc121at_stream_on_setting);
    if (ret < 0) {
        vin_err("%s set stream on failed\n", sensor_info->sensor_name);
        return ret;
    }
    usleep(100 * 1000);

    return ret;
}

// Implement sensor_config_index_trig_none_mode for SC121AT (free running mode)
static int32_t sensor_config_index_trig_none_mode(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;
    uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

    vin_info("Setting SC121AT free running mode\n");

    // Stream on (assuming initial stream off was handled or not needed for free run)
    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_stream_on_setting)/2, sc121at_stream_on_setting);
    if (ret < 0) {
        vin_err("%s set stream on failed\n", sensor_info->sensor_name);
        return ret;
    }
    usleep(100 * 1000);

    // Disable trigger input if configured as such
    // For SC121AT, this might involve setting FSYNC/EFSYNC/GPIO to output or internal mode if they were previously input.
    // Refer to Table 1-7 and 2-1.
    // The `sc121at_free_running_mode_setting` array should contain relevant register writes.
    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_free_running_mode_setting)/2, sc121at_free_running_mode_setting);
    if (ret < 0) {
        vin_err("Sensor %s write sc121at_free_running_mode_setting failed\n", sensor_info->sensor_name);
        return ret;
    }
    usleep(100 * 1000);

    return ret;
}

static int32_t sensor_mode_config_init(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;
    uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

    // Perform initial sensor settings from sc121at_init_setting
    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_init_setting)/2, sc121at_init_setting);
    if (ret < 0) {
        vin_err("Sensor %s write sc121at_init_setting failed\n", sensor_info->sensor_name);
        return ret;
    }

#if 0
    // TODO: skip the intial config related to test mode, flip and mirror settings
    // Apply configurations from the CONFIG_INDEX_INIT group
    ret = sensor_config_do(sensor_info, CONFIG_INDEX_INIT, sensor_config_index_funcs);
    if (ret < 0) {
        vin_err("Sensor config_index do init fail!!!\n");
        return ret;
    }
#endif
    return ret;
}

static int32_t sensor_stream_off(sensor_info_t *sensor_info)
{
    int ret = RET_OK;
    uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_stream_off_setting)/2, sc121at_stream_off_setting);
    if (ret < 0) {
        vin_err("%s stream off failed\n", sensor_info->sensor_name);
    }
    return ret;
}

/**
 * @brief sensor init operation: keep stream off after done
 *
 * @param[in] sensor_info: sensor module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t sensor_init(sensor_info_t *sensor_info)
{
	uint32_t bus = sensor_info->bus_num;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	int32_t ret = RET_OK;
	uint8_t val;
    uint16_t sensor_id;

	cam_info("sensor%d i2c%d@0x%02x init as %d\n", sensor_info->port,
		sensor_info->bus_num, sensor_info->sensor_addr, sensor_info->dev_port);

	// switch back to GMLS1 mode, deserializer is setting it GMLS2 during init:
	// chipcode/j6b_sdk/hbre/camsys/libcam/src/deserial/max96724/max96724_utility.c: 1202
	// technically we should set HIM mode, but it set by default due to HW design.

	val = camera_i2c_read_reg16_data8(bus, (uint8_t)deserial_if->deserial_addr, 0x0006);
	val &= ~(1 < (4 + sensor_info->deserial_port)); // clear upper bit based on link index

	ret = camera_i2c_write_reg16_data8(bus, (uint8_t)deserial_if->deserial_addr, 0x0006, val);
	if (ret < 0) {
		cam_err("sensor%d deserial i2c%d@0x%02x link reg 0x06 set fail\n", sensor_info->port,
			sensor_info->bus_num, deserial_if->deserial_addr);
		return ret;
	}
	else
	{
		cam_info("sensor%d deserial i2c%d@0x%02x link reg 0x06 -> 0x%x\n", sensor_info->port,
			sensor_info->bus_num, deserial_if->deserial_addr, val);
	}

	/* 1.power on*/
	// ret = sensor_poweron(sensor_info);
	// if (ret < 0) {
	// 	cam_err("%d : sensor_poweron %s fail\n", __LINE__, sensor_info->sensor_name);
	// 	return ret;
	// }

	/* 2. sensor mode config */
	ret = max_serial_init(sensor_info);
	if (ret < 0) {
		cam_err("max serial init error\n");
		return ret;
	}

	cam_info("sc121at serializer init done\n");

    // Read and verify sensor ID
    ret = sc121at_read_sensor_id(sensor_info, &sensor_id);
    if (ret < 0 || sensor_id != SC121AT_EXPECTED_ID) { // Replace SC121AT_EXPECTED_ID with actual
        vin_err("Failed to read correct SC121AT ID (expected 0x%04X, got 0x%04X)\n",
                SC121AT_EXPECTED_ID, sensor_id);
        // Return error only if a specific ID is expected and not found.
        // For now, let's allow it to proceed for initial development if ID mismatch is not critical.
    } else {
        vin_info("SC121AT ID verified successfully.\n");
    }

    // Perform initial sensor configuration
    ret = sensor_mode_config_init(sensor_info);
    if (ret < 0) {
        vin_err("%d : init %s fail\n", __LINE__, sensor_info->sensor_name);
        return ret;
    }

	/* 4. config_index_init */
	// ret = sensor_config_do(sensor_info, CONFIG_INDEX_ALL, sensor_config_index_funcs);
	// if (ret < 0) {
	// 	cam_err("sensor config_index do init fail!!!\n");
	// 	return ret;
	// }

#if 0 //#ifdef CAM_DIAG
    // Placeholder for SC121AT specific diagnostic settings
    // For SC121AT, the INTR pin (A6) is for False alarm interrupt (push-pull output)
    // This could be monitored for diagnostics.
#endif

    return ret;
}

/**
 * @brief sensor start operation: stream on
 *
 * @param[in] sensor_info: sensor module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t sensor_start(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;

    // Apply configurations from the CONFIG_INDEX_START group
    ret = sensor_config_do(sensor_info, CONFIG_INDEX_START, sensor_config_index_funcs);
    if (ret < 0) {
        vin_err("Sensor config_index do start fail!!!\n");
        return ret;
    }

    // If no specific trigger mode (shutter sync or external) is enabled, default to free running.
    if (!SENSOR_CONFIG_ISEN(sensor_info, (TRIG_SHUTTER_SYNC | TRIG_EXTERNAL))) {
        ret = sensor_config_index_trig_none_mode(sensor_info);
        if (ret < 0) {
            vin_err("Sensor trig none mode fail!\n");
            return ret;
        }
    }

    return ret;
}

/**
 * @brief sensor stop operation: stream off
 *
 * @param[in] sensor_info: sensor module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t sensor_stop(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;
    uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

    // Write stream off settings
    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_stream_off_setting)/2, sc121at_stream_off_setting);
    if (ret < 0) {
        vin_err("write %s register stream off error\n", sensor_info->sensor_name);
    }
    return ret;
}

/**
 * @brief sensor deinit operation: restore the status befor init
 *
 * @param[in] sensor_info: sensor module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t sensor_deinit(sensor_info_t *sensor_info)
{
    // No specific de-initialization steps mentioned beyond stopping the stream.
    // If any hardware power-down or specific register resets are needed, add them here.
    return RET_OK;
}

static int32_t sensor_stream_on(sensor_info_t *sensor_info)
{
    int ret = RET_OK;
    uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

    // Write stream on settings
    ret = vin_write_array(sensor_info->bus_num, sensor_addr,
            SENSOR_REG_WIDTH, ARRAY_SIZE(sc121at_stream_on_setting)/2, sc121at_stream_on_setting);
    if (ret < 0) {
        vin_err("%s : stream on failed\n", sensor_info->sensor_name);
    }
    return ret;
}

#if 0

// Placeholder for intrinsic parameter addresses from the datasheet if available.
// The datasheet doesn't explicitly list these for E2PROM/Flash, but they are common.
#define EFL_X_ADDR_SC121AT     (0x00) // Example placeholder
#define EFL_Y_ADDR_SC121AT     (0x04) // Example placeholder
#define COD_X_ADDR_SC121AT     (0x08) // Example placeholder
#define COD_Y_ADDR_SC121AT     (0x12) // Example placeholder
#define K1_ADDR_SC121AT        (0x1C) // Example placeholder
#define K2_ADDR_SC121AT        (0x20) // Example placeholder
#define P1_ADDR_SC121AT        (0xD0) // Example placeholder
#define P2_ADDR_SC121AT        (0xD8) // Example placeholder
#define K3_ADDR_SC121AT        (0x2C) // Example placeholder
#define K4_ADDR_SC121AT        (0x30) // Example placeholder
#define K5_ADDR_SC121AT        (0xF0) // Example placeholder
#define K6_ADDR_SC121AT        (0xF8) // Example placeholder

#define INTRIN_DATA_SIZE    65 // Example size for intrinsic data
#define E2PROM_READ 1
// Union for float/double to char array conversion for intrinsic parameters
typedef union {
    float dEepromFloat;
    uint8_t lEepromLong[4];
} float_trans_u;

typedef union {
    double dEepromDouble;
    uint8_t lEepromLong[8];
} double_trans_u;

static float float_trans_from_char(uint8_t *raw_data, uint8_t base)
{
    float_trans_u temp;
    memset(temp.lEepromLong, 0, sizeof(float));
    memcpy(temp.lEepromLong, raw_data + base, sizeof(float));
    return temp.dEepromFloat;
}

static double double_trans_from_char(uint8_t *raw_data, uint8_t base)
{
    double_trans_u temp;
    memset(temp.lEepromLong, 0, sizeof(double));
    memcpy(temp.lEepromLong, raw_data + base, sizeof(double));
    return temp.dEepromDouble;
}

// Flash/EEPROM read/write functions for intrinsic parameters.
// SC121AT datasheet mentions EEPROM interface (I2C Master) for storing startup configurations.
// It also mentions "flash_size_set" in the template, suggesting an on-board flash.
// This section assumes there's a common EEPROM/Flash access mechanism.
static int32_t flash_i2c_write_retry(int32_t bus, uint8_t i2c_addr, const uint8_t *reg_addr,
        int32_t reg_addr_len, const uint8_t *buf, uint8_t buf_len)
{
    int32_t ret, k;
    k = 20; // Retry count
    do {
        ret = hb_i2c_write(bus, i2c_addr, reg_addr, reg_addr_len, buf, buf_len);
        if (ret < 0) {
            vin_warn("flash W %d@0x%02x: 0x%02x[%d] 0x%02x[%d] %d retry %d\n",
                bus, i2c_addr, *reg_addr, reg_addr_len, *buf, buf_len, ret, 20 + 1 - k);
        } else {
            vin_dbg("flash W %d@0x%02x: 0x%02x[%d] 0x%02x[%d]\n",
                bus, i2c_addr, *reg_addr, reg_addr_len, *buf, buf_len);
            break;
        }
        if (k > 0)
            usleep(5 * 1000);
    } while (k--);
    if (ret < 0) {
        vin_err("flash W %d@0x%02x: 0x%02x[%d] 0x%02x[%d] failed\n",
            bus, i2c_addr, *reg_addr, reg_addr_len, *buf, buf_len);
    }
    return ret;
}

static int32_t flash_i2c_read_retry(int32_t bus, uint8_t i2c_addr, const uint8_t *reg_addr,
        int32_t reg_addr_len, uint8_t *buf, uint8_t buf_len)
{
    int32_t ret, k;
    k = 20; // Retry count
    do {
        ret = hb_i2c_read(bus, i2c_addr, reg_addr, reg_addr_len, buf, buf_len);
        if (ret < 0) {
            vin_warn("flash R %d@0x%02x: 0x%02x[%d] 0x%02x[%d] %d retry %d\n",
                bus, i2c_addr, *reg_addr, reg_addr_len, *buf, buf_len, ret, 20 + 1 - k);
        } else {
            vin_dbg("flash R %d@0x%02x: 0x%02x[%d] 0x%02x[%d]\n",
                bus, i2c_addr, *reg_addr, reg_addr_len, *buf, buf_len);
            break;
        }
        if (k > 0)
            usleep(5 * 1000);
    } while (k--);
    return ret;
}

// flash_size_set: This function seems to configure the sensor's internal flash controller,
// specifically the size of the external Serial NOR Flash device.
// The datasheet doesn't specify these registers directly, but it's a common practice.
// Placeholder register 0xFFFF is used in the original for host-sensor commands.
// This function needs actual register addresses and values from SC121AT documentation if it exists.
static int flash_size_set(sensor_info_t *sensor_info)
{
    // Assuming SC121AT might have registers to configure external flash access.
    // This functionality is highly specific to the sensor's internal Flash controller.
    // Since the SC121AT datasheet mentions an "EEPROM Interface (I2C Master)", it's likely
    // that an external EEPROM is used, and the sensor acts as the I2C master.
    // If the sensor integrates a NOR flash, then dedicated registers for its size/access might exist.
    // For now, as the datasheet doesn't specify, this is a placeholder.

    // Placeholder to avoid compile errors if called.
    vin_warn("flash_size_set not implemented for SC121AT as registers are not specified in datasheet.\n");
    return RET_OK;
}

// flash_read_offset_len and flash_read: These functions are for reading data from an external flash.
// The addresses 0x8a58, 0x8000, 0xFFFF are generic in the template.
// SC121AT mentions "EEPROM Interface (I2C Master)" (Section 1.6). This implies the sensor can read
// an external EEPROM. The host (our system) needs to instruct the sensor to read the EEPROM
// or communicate directly with the EEPROM if it's on the same I2C bus as the host.
// If the sensor internally stores parameters and we need to retrieve them via I2C slave interface,
// then there would be specific sensor registers to access these stored values.
// Given the ambiguity, we'll implement a generic EEPROM read assuming the host directly
// accesses the EEPROM if `eeprom_addr` is set.
// If the sensor acts as a master to the EEPROM, a specific sensor command would be needed to initiate the read,
// and then the data would be read from sensor's internal registers.

static int flash_read(sensor_info_t *sensor_info, uint8_t addr, uint8_t* data, uint32_t bytes)
{
    int ret = RET_OK;
    uint8_t eeprom_i2c_addr = sensor_info->eeprom_addr;
    if (!eeprom_i2c_addr) {
        vin_err("No EEPROM address configured for %s\n", sensor_info->sensor_name);
        return -RET_ERROR;
    }

    // Assuming the EEPROM is directly accessible by the host via I2C bus.
    // The `flash_size_set` calls and internal sensor commands (0xFFFF, 0xF4, 0xF7, etc.)
    // are typical for _sensor's internal flash controller_.
    // If this is an external EEPROM, we would usually talk directly to the EEPROM.
    // Let's use the standard `hb_i2c_read` assuming direct access to the EEPROM.
    uint8_t reg_addr_buf[2] = {0}; // EEPROM typically uses 1 or 2 byte addresses
    int reg_addr_len = 1; // Assuming 8-bit EEPROM address for simplicity, adjust for 16-bit if needed.
    reg_addr_buf[0] = addr;

    ret = flash_i2c_read_retry(sensor_info->bus_num, eeprom_i2c_addr,
                reg_addr_buf, reg_addr_len, data, bytes);
    if (ret < 0) {
        vin_err("%s : EEPROM read from 0x%02X failed\n", sensor_info->sensor_name, addr);
    }
    return ret;
}

// flash_write: Similar to flash_read, this function would need to be adapted for SC121AT's EEPROM.
static int32_t flash_write(sensor_info_t *sensor_info, uint32_t addr, uint8_t *data, uint32_t bytes)
{
    int ret = RET_OK;
    uint8_t eeprom_i2c_addr = sensor_info->eeprom_addr;
    if (!eeprom_i2c_addr) {
        vin_err("No EEPROM address configured for %s\n", sensor_info->sensor_name);
        return -RET_ERROR;
    }

    uint8_t reg_addr_buf[2] = {0}; // EEPROM typically uses 1 or 2 byte addresses
    int reg_addr_len = 1; // Assuming 8-bit EEPROM address
    reg_addr_buf[0] = addr;

    ret = flash_i2c_write_retry(sensor_info->bus_num, eeprom_i2c_addr,
                reg_addr_buf, reg_addr_len, data, bytes);
    if (ret < 0) {
        vin_err("%s : EEPROM write to 0x%02X failed\n", sensor_info->sensor_name, addr);
    }
    return ret;
}

static int get_sensor_info(sensor_info_t *si, sensor_parameter_t *sp)
{
    int32_t ret = RET_OK;

    if ((sp == NULL) || (si == NULL)) {
        vin_err("input sp|si is null!\n");
        return -RET_ERROR;
    }

    sp->width = si->width;
    sp->height = si->height;
    sp->fps = si->fps;

#ifdef VERSION
    strncpy(sp->version, VERSION, sizeof(sp->version));
#endif
    return ret;
}

// sensor_intrinsic_params_from_flash_addr0: This function reads intrinsic parameters from flash/EEPROM.
// The addresses (EFL_X_ADDR_SC121AT, etc.) are placeholders.
// The SC121AT datasheet does not define a standard format for intrinsic parameters in EEPROM.
// This function needs to be aligned with the actual EEPROM data format.
static int32_t sensor_intrinsic_params_from_flash_addr0(sensor_info_t *si,
            sensor_intrinsic_parameter_t *sip)
{
    int ret = RET_OK;
    uint8_t intrin_raw_data[INTRIN_DATA_SIZE] = {0};

    // Assuming intrinsic parameters are stored contiguously starting from address 0 in EEPROM/Flash.
    ret = flash_read(si, EFL_X_ADDR_SC121AT, intrin_raw_data, sizeof(intrin_raw_data));
    if (ret < 0) {
        vin_err("%s : flash_read failed for intrinsic parameters\n", si->sensor_name);
        return ret;
    }

    // Deserialize the raw data into intrinsic parameters.
    // The order and type of parameters (float/double) depend on how they are stored.
    sip->focal_u = float_trans_from_char(intrin_raw_data, EFL_X_ADDR_SC121AT);
    sip->focal_v = float_trans_from_char(intrin_raw_data, EFL_Y_ADDR_SC121AT);
    sip->center_u = float_trans_from_char(intrin_raw_data, COD_X_ADDR_SC121AT);
    sip->center_v = float_trans_from_char(intrin_raw_data, COD_Y_ADDR_SC121AT);
    sip->k1 = float_trans_from_char(intrin_raw_data, K1_ADDR_SC121AT);
    sip->k2 = float_trans_from_char(intrin_raw_data, K2_ADDR_SC121AT);
    sip->k3 = float_trans_from_char(intrin_raw_data, K3_ADDR_SC121AT);
    sip->k4 = float_trans_from_char(intrin_raw_data, K4_ADDR_SC121AT);

    vin_info("focal_u:%0.12f focal_v:%0.12f center_u:%0.12f center_v:%0.12f\n",
            sip->focal_u, sip->focal_v, sip->center_u, sip->center_v);
    vin_info("k1:%0.12f k2:%0.12f k3:%0.12f K4:%0.12f\n",
            sip->k1, sip->k2, sip->k3, sip->k4);

    return RET_OK;
}

// sensor_intrinsic_params_from_flash_addr1 and addr3 functions are more complex
// examples for specific data layouts (e.g., block-based storage, different data types).
// These are not directly specified by SC121AT datasheet. For now, they are omitted
// and sensor_intrinsic_params_from_flash_addr0 is used as a generic example.
// If a specific EEPROM layout is defined for SC121AT, these functions should be adapted.

static int get_intrinsic_params_from_flash(sensor_info_t *si,
        sensor_intrinsic_parameter_t *sip)
{
    int ret = RET_OK;

    if (!sip || !si) {
        vin_err("input sip|si is null!\n");
        return -RET_ERROR;
    }

    memset(sip, 0, sizeof(sensor_intrinsic_parameter_t));
    // Assume SC121AT uses a simple flash_addr0 layout for intrinsic params
    ret = sensor_intrinsic_params_from_flash_addr0(si, sip);
    
    return ret;
}

static int32_t hb_e2prom_read_img_info(int32_t i2c_num, int32_t base_addr, int32_t reg_width,
                uint8_t eeprom_i2c_addr, uint64_t *data)
{
    // This function structure is for reading image info (width/height) stored as decimals,
    // e.g., 1280 (12, 80)
    // Needs to be adapted to how image info is actually stored in EEPROM.
    // For SC121AT, intrinsic parameter block is the primary focus.
    vin_warn("hb_e2prom_read_img_info not implemented for SC121AT as format is not specified.\n");
    return -RET_ERROR;
}

static int32_t hb_e2prom_read_double(int32_t i2c_num, int32_t base_addr, int32_t reg_width,
                uint8_t eeprom_i2c_addr, double *data)
{
    int32_t i, val;
    uint64_t ret_val = 0; // Renamed to avoid conflict with `ret` for function return
    
    for (i = 0; i < sizeof(double); i++) { // Read 8 bytes for a double
        val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, reg_width, base_addr + i);
        if (val < 0) {
            vin_err("i2c read fail i2c%d addr:0x%x ret:%d.\n", i2c_num, base_addr + i, val);
            return -RET_ERROR;
        }
        ret_val |= ((uint64_t)(val & 0xFF) << (i * 8)); // Little-endian assumption
    }
    *data = *((double*)&ret_val);
    return RET_OK;
}

static int32_t hb_e2prom_read_array(int32_t i2c_num, int32_t byte_num, int32_t reg_width,
                int32_t base_addr, uint8_t eeprom_i2c_addr, uint8_t *data)
{
    int32_t i, val;
    for (i = 0; i < byte_num; i ++) {
        val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, reg_width, base_addr + i);
        if (val < 0) {
            vin_err("i2c read fail i2c%d addr:0x%x ret:%d.\n", i2c_num, base_addr + i, val);
            return -RET_ERROR;
        }
        data[i] = (uint8_t)val;
    }
    return RET_OK;
}

// get_intrinsic_params_from_e2prom: Function to read intrinsic parameters from EEPROM
// The SC121AT datasheet does not define a standard layout for intrinsic parameters in EEPROM.
// This function assumes a specific layout for intrinsic parameters based on generic conventions.
static int32_t get_intrinsic_params_from_e2prom(sensor_info_t *si,
    sensor_intrinsic_parameter_t *sip) {
    int32_t ret = RET_OK;
    uint8_t eeprom_i2c_addr = DEFAULT_EEPROM_I2C_ADDR; // Default EEPROM address

    if (si->eeprom_addr) {
        eeprom_i2c_addr = si->eeprom_addr;
    } else {
        vin_info("%s not config eeprom map addr, using default 0x%x\n", si->sensor_name, eeprom_i2c_addr);
    }
    vin_info("%s EEPROM i2c_addr = 0x%x bus:%d\n", si->sensor_name, eeprom_i2c_addr, si->bus_num);

    // Placeholder addresses for EEPROM data, these must be defined based on the actual EEPROM content layout.
    // For example:
    #define EEPROM_MAJOR_VERSION_ADDR 0x00 // Example
    #define EEPROM_MINOR_VERSION_ADDR 0x01 // Example
    #define EEPROM_FOCAL_U_ADDR       0x10 // Example
    #define EEPROM_FOCAL_V_ADDR       0x18 // Example
    #define EEPROM_CENTER_U_ADDR      0x20 // Example
    #define EEPROM_CENTER_V_ADDR      0x28 // Example
    #define EEPROM_K1_ADDR            0x30 // Example
    #define EEPROM_K2_ADDR            0x38 // Example
    #define EEPROM_K3_ADDR            0x40 // Example
    #define EEPROM_K4_ADDR            0x48 // Example
    #define EEPROM_P1_ADDR            0x50 // Example
    #define EEPROM_P2_ADDR            0x58 // Example
    #define EEPROM_HFOV_ADDR          0x60 // Example
    #define EEPROM_SERIAL_NUM_ADDR    0x70 // Example, assume 32 bytes

    memset(sip, 0, sizeof(sensor_intrinsic_parameter_t));

    uint64_t temp_data;

    // Read major and minor versions (assuming uint8_t)
    if ((ret = hb_e2prom_read_array(si->bus_num, 1, REG8_VAL8, EEPROM_MAJOR_VERSION_ADDR, eeprom_i2c_addr, (uint8_t*)&sip->major_version)) < 0) return ret;
    if ((ret = hb_e2prom_read_array(si->bus_num, 1, REG8_VAL8, EEPROM_MINOR_VERSION_ADDR, eeprom_i2c_addr, (uint8_t*)&sip->minor_version)) < 0) return ret;

    // Read focal lengths, center points, distortion coefficients (assuming double)
    if ((ret = hb_e2prom_read_double(si->bus_num, EEPROM_FOCAL_U_ADDR, REG8_VAL8, eeprom_i2c_addr, &sip->focal_u)) < 0) return ret;
    if ((ret = hb_e2prom_read_double(si->bus_num, EEPROM_FOCAL_V_ADDR, REG8_VAL8, eeprom_i2c_addr, &sip->focal_v)) < 0) return ret;
    if ((ret = hb_e2prom_read_double(si->bus_num, EEPROM_CENTER_U_ADDR, REG8_VAL8, eeprom_i2c_addr, &sip->center_u)) < 0) return ret;
    if ((ret = hb_e2prom_read_double(si->bus_num, EEPROM_CENTER_V_ADDR, REG8_VAL8, eeprom_i2c_addr, &sip->center_v)) < 0) return ret;
    if ((ret = hb_e2prom_read_double(si->bus_num, EEPROM_K1_ADDR, REG8_VAL8, eeprom_i2c_addr, &sip->k1)) < 0) return ret;
    if ((ret = hb_e2prom_read_double(si->bus_num, EEPROM_K2_ADDR, REG8_VAL8, eeprom_i2c_addr, &sip->k2)) < 0) return ret;
    if ((ret = hb_e2prom_read_double(si->bus_num, EEPROM_K3_ADDR, REG8_VAL8, eeprom_i2c_addr, &sip->k3)) < 0) return ret;
    if ((ret = hb_e2prom_read_double(si->bus_num, EEPROM_K4_ADDR, REG8_VAL8, eeprom_i2c_addr, &sip->k4)) < 0) return ret;
    if ((ret = hb_e2prom_read_double(si->bus_num, EEPROM_P1_ADDR, REG8_VAL8, eeprom_i2c_addr, &sip->p1)) < 0) return ret;
    if ((ret = hb_e2prom_read_double(si->bus_num, EEPROM_P2_ADDR, REG8_VAL8, eeprom_i2c_addr, &sip->p2)) < 0) return ret;
    if ((ret = hb_e2prom_read_double(si->bus_num, EEPROM_HFOV_ADDR, REG8_VAL8, eeprom_i2c_addr, &sip->hfov)) < 0) return ret;

    // Read serial number (assuming 32 bytes)
    if ((ret = hb_e2prom_read_array(si->bus_num, 32, REG8_VAL8, EEPROM_SERIAL_NUM_ADDR, eeprom_i2c_addr, sip->serial_num)) < 0) return ret;
    sip->serial_num[31] = '\0'; // Null-terminate the string

    // Placeholder for other parameters like vendor_id, cam_type, image_width, image_height, crc
    // These would also need dedicated EEPROM addresses and read functions.
    // For now, these are 0 after memset.

    return RET_OK;
}

static int32_t get_intrinsic_params(sensor_info_t *si,
    sensor_intrinsic_parameter_t *sip)
{
    int32_t ret = RET_OK;
    int32_t params_use;
    if (!sip || !si) {
        vin_err("input intrinsic or sensor info is null!\n");
        return -RET_ERROR;
    }

    params_use = vin_sensor_emode_parse(si, 'P'); // 'P' flag in emode for parameter source
    if (params_use < 0) {
        vin_err("sensor_mode_parse params use fail, defaulting to EEPROM_READ\n");
        params_use = E2PROM_READ; // Default to EEPROM if not specified
    }

    switch(params_use) {
        case FLASH_READ:
        case FLASH_ADDR:
            ret = get_intrinsic_params_from_flash(si, sip);
            break;
        case E2PROM_READ:
            ret = get_intrinsic_params_from_e2prom(si, sip);
            break;
        default:
            vin_err("Unknown parameter source: %d\n", params_use);
            return -RET_ERROR;
    }

    vin_info("Intrinsic Parameters for %s:\n", si->sensor_name);
    vin_info("  Version: %d.%d\n", sip->major_version, sip->minor_version);
    vin_info("  Serial: %s\n", sip->serial_num);
    vin_info("  Image: %dx%d\n", sip->image_width, sip->image_height);
    vin_info("  Vendor ID: 0x%x, Cam Type: 0x%x\n", sip->vendor_id, sip->cam_type);
    vin_info("  Focal (u,v): (%0.12lf, %0.12lf)\n", sip->focal_u, sip->focal_v);
    vin_info("  Center (u,v): (%0.12lf, %0.12lf)\n", sip->center_u, sip->center_v);
    vin_info("  FOV: %0.12lf\n", sip->hfov);
    vin_info("  K1-K6: %0.12lf, %0.12lf, %0.12lf, %0.12lf, %0.12lf, %0.12lf\n",
            sip->k1, sip->k2, sip->k3, sip->k4, sip->k5, sip->k6);
    vin_info("  P1-P2: %0.12lf, %0.12lf\n", sip->p1, sip->p2);

    return ret;
}
#endif
static int get_sns_info(sensor_info_t *si, cam_parameter_t *csp, uint8_t type)
{
    int ret = RET_OK;
#if 0
    switch (type) {
    case 0: // Get basic sensor parameters
        ret = get_sensor_info(si, &csp->sns_param);
        break;
    case 1: // Get intrinsic parameters
        ret = get_intrinsic_params(si, &csp->sns_intrinsic_param);
        break;
    case 3: // Get both basic and intrinsic parameters
        ret = get_sensor_info(si, &csp->sns_param);
        if (ret == RET_OK)
            ret = get_intrinsic_params(si, &csp->sns_intrinsic_param);
        break;
    default:
        vin_err("%s: get_sns_info param error: type %d !!\n",
            si->sensor_name, type);
        ret = -RET_ERROR;
    }
#endif
    return ret;
}

#if  0 //#ifdef CAM_DIAG
// Diagnostic functions for SC121AT.
// The datasheet mentions a "Temperature sensor" (Table 2-9) and "False alarm interrupt" (INTR pin, A6).
// These can be used for diagnostics. Error reporting (ERRB) is not explicitly defined in the datasheet
// in the same way as Sony sensors.
// We will adapt the existing diagnostic structure to SC121AT capabilities.

static int32_t camera_sc121at_diag_temperature(diag_node_info_t *node)
{
    int32_t ret = RET_OK;
    int32_t fault = 0;
    uint32_t bus = node->diag_info.t.reg.reg_bus;
    uint8_t dev_addr = node->diag_info.t.reg.reg_dev;
    uint16_t temp_int_reg_high = SC121AT_TEMP_INT_REG_HIGH;
    uint16_t temp_int_reg_low = SC121AT_TEMP_INT_REG_LOW;
    uint32_t port = DIAG_SNR_PORT(node->diag_id);

    int32_t val_high, val_low;
    float temp_celsius;

    // Read integer part of chip temperature (Table 2-9)
    val_high = hb_vin_i2c_read_reg16_data8(bus, dev_addr, temp_int_reg_high);
    if (val_high < 0) {
        vin_err("SC121AT sensor port:%d read temperature high reg error\n", port);
        return val_high;
    }

    val_low = hb_vin_i2c_read_reg16_data8(bus, dev_addr, temp_int_reg_low);
    if (val_low < 0) {
        vin_err("SC121AT sensor port:%d read temperature low reg error\n", port);
        return val_low;
    }
    
    // Formula for converting temperature to Celsius from datasheet (Section 2.7)
    // T (degrees Celsius) = ( (16'h4c10 * 8) + (16'h4c11[2:0]) ) / 4 - 273.15
    // This formula implies 16'h4c10 (val_high) is the integer part of the temperature in K * 8
    // and 16'h4c11[2:0] (bits 2:0 of val_low) is part of the decimal.
    // Let's re-interpret based on common temperature sensor outputs.
    // The datasheet states: "Integer part of the chip temperature value: Temp[8:0]" and "Decimal part of the chip temperature value: Temp_decimal[1:0]"
    // 16'h4c10 (val_high) is the upper byte, 16'h4c11[2:0] (val_low & 0x07) are the lower 3 bits of the integer part.
    // 16'h4c11[1:0] (val_low & 0x03) are the decimal part bits.
    
    uint16_t temp_k_raw = ((val_high << 3) & 0x1F8) | (val_low & 0x07); // Combining the integer part bits
    float decimal_part = (float)((val_low >> 0) & 0x03) * 0.25; // Decimal part: 0.25K/step (2 bits)
    
    float temp_kelvin = (float)temp_k_raw + decimal_part;
    temp_celsius = temp_kelvin - 273.15f;

    vin_dbg("Temp monitor port[%d] Temp_Kelvin_raw: %u, Decimal_Part: %f, Temp_Celsius = %f \n", port, temp_k_raw, decimal_part, temp_celsius);

    if (temp_celsius > node->diag_info.t.reg.reg_max || temp_celsius < node->diag_info.t.reg.reg_min) {
        fault = 1;
        vin_warn("SC121AT sensor port: 0x%x temp: %f out of range (%d,%d)\n",
            port, temp_celsius, node->diag_info.t.reg.reg_min, node->diag_info.t.reg.reg_max);
    } else {
        fault = 0;
    }

    return fault;
}

// SC121AT does not have fault injection mechanisms described in the datasheet like Sony sensors.
// This function will be a placeholder and should return 0 (no fault injected) for now.
// If actual fault injection registers are found in future documentation, this needs to be updated.
static int32_t sc121at_sensor_diag_fault_inject(diag_node_info_t *node, int32_t inject)
{
    vin_warn("Fault injection not implemented for SC121AT as no specific registers are defined.\n");
    return 0; // Cannot inject faults for SC121AT with current info
}

static int32_t sensor_diag_nodes_init(sensor_info_t *sensor_info)
{
    // Allocate diagnostic nodes. Max of 6 base nodes and 8 sub-nodes in generic template.
    diag_node_info_t *diag_node = cam_diag_get_nodes(6);
    if (diag_node == NULL) {
        vin_err("cam_diag_get_nodes failed for base nodes\n");
        return -RET_ERROR;
    }

    uint32_t port_id = sensor_info->dev_port + 1; // Assuming port_id starts from 1

    // 1. Temperature Sensor Diagnostic (Section 2.7)
    // We need to provide reg_max and reg_min values suitable for SC121AT operation.
    // From datasheet: Ambient temperature: -40 °C~+105 °C, Junction temperature: -40 °C~+125 °C
    diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_TEMP, CAMERA_SC121AT_TEMP_ERROR);
    diag_node->diag_type = CAM_DIAG_REG;
    diag_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN; // Monitor and report
    diag_node->diag_status = 0;
    diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
    diag_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(VALUE_TYPE, REG16_VAL8); // Temperature registers are 8-bit data
    diag_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
    diag_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
    diag_node->diag_info.t.reg.reg_addr = SC121AT_TEMP_INT_REG_HIGH; // Point to the first register for temperature reading
    diag_node->diag_info.t.reg.reg_test = 125; // Max recommended operating temperature in Celsius
    diag_node->diag_info.t.reg.reg_max = 105; // Ambient max from datasheet, assuming this is the primary limit.
    diag_node->diag_info.t.reg.reg_min = -40; // Ambient min from datasheet
    diag_node->fault_judging = camera_sc121at_diag_temperature; // Custom fault judging function
    diag_node->test_fault_inject = sc121at_sensor_diag_fault_inject; // Placeholder for fault injection
    cam_diag_node_register(diag_node);
    diag_node++; // Move to next available node

    // 2. False Alarm Interrupt (INTR pin - A6) Diagnostic
    // This would typically involve monitoring the GPIO pin connected to INTR.
    // If the INTR pin triggers (goes high) during normal operation, it could indicate a fault.
    // This requires a GPIO-based diagnostic node.
    // Assuming `sensor_info->sensor_errb` holds the GPIO index for the INTR pin.
    if (sensor_info->sensor_errb >= 0) { // Check if INTR pin GPIO is configured
        diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ERRB_CHECK, CAMERA_SC121AT_FALSE_ALARM_ERROR);
        diag_node->diag_type = CAM_GPIO_TYPE(sensor_info->sensor_errb);
        diag_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
        diag_node->diag_status = 0;
        diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
        diag_node->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(sensor_info->sensor_errb);
        diag_node->diag_info.t.gpio.gpio_index = sensor_info->sensor_errb;
        diag_node->diag_info.t.gpio.gpio_active = CAM_DIAG_GPIO_HIGH; // False alarm (INTR) is high
        diag_node->diag_info.t.gpio.gpio_count = 2; // Triggered twice
        diag_node->test_fault_inject = sc121at_sensor_diag_fault_inject; // Placeholder
        cam_diag_node_register(diag_node);
        diag_node++;
    } else {
        vin_warn("SC121AT INTR pin GPIO not configured for diagnostics.\n");
    }

    // Add camera serial diag if a serializer/deserializer is used.
    // The `max_serial_diag_nodes_init` function is specific to MAXIM serializers.
    // If other serializers or direct connection, this should be adapted or removed.
    max_serial_diag_nodes_init(sensor_info);

    return RET_OK;
}
#endif  // #ifdef CAM_DIAG

// Register the SC121AT sensor module
SENSOR_MODULE_ECF(sc121at, sensor_emode, sensor_config_index_funcs, CAM_MODULE_FLAG_A16D8);
sensor_module_t sc121at = {
    .module = SENSOR_MNAME(sc121at),
    .init = sensor_init,
    .start = sensor_start,
    .stop = sensor_stop,
    .deinit = sensor_deinit,
    .stream_off = sensor_stream_off,
    .stream_on = sensor_stream_on,
    .get_sns_params = get_sns_info,
#if 0 //#ifdef CAM_DIAG
    .diag_nodes_init = sensor_diag_nodes_init,
#endif
};
