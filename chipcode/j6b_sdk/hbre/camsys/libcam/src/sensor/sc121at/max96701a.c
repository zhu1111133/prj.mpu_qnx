/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file max96701a.c
 */

 #include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h> // For usleep

#include "hb_vin.h"
#include "sensorstd_common.h"
#include "./serial/max_serial.h" 
#include "sensor_effect_common.h"
#include "hb_i2c.h"

#include "hb_camera_error.h"
#include "cam_common.h"
#include "camera_log.h"
#include "camera_mod_sensor.h"
#include "camera_mod_deserial_data.h"
#include "hb_cam_utility.h"
#include "camera_reg.h"
#include "camera_i2c.h"
#include "max96701a.h"

// MAX96701A Default Video Mode (example: 12-bit data, HIBW, HVEN enabled)
// This is a placeholder; actual values depend on the camera and deserializer setup.
// Refer to datasheet page 64 for Input Data-Width Selection (Table 3)
// and Table 4 for PCLK range.
static uint8_t max96701a_init_setting[] = {

    // Main Control configuration
    3, MAX96701A_REG_MAIN_CONTROL,
        (0U << 7) | // SEREN[7] = 0 (Serialization Disabled)
        (1U << 6) | // CLINKEN[6] = 1 (Configuration Link Enabled)
        (0U << 5) | // PRBSEN[5] = 0 (Disable PRBS test)
        (0U << 4) | // SLEEP[4] = 0 (Disable sleep mode)
        (1U << 2) | // RSVD[3:2]=1 (Reserved, default 1)
        (1U << 1) | // REVCCEN[1] = 1 (Enable reverse control-channel receiver)
        (1U << 0),  // FWDCCEN[0] = 1 (Enable forward control-channel transmitter)

    // Delay to allow configuration changes to take effect
    0, 10,

    // --- Spread Spectrum and Range Detection ---
    3, MAX96701A_REG_SS,
        (2U << 5) | // SS[7:5]=010b (1.5% Spread setting (Default))
        (1U << 4) | // RSVD[4]=1 Reserved bit must be 1
        (3U << 2) | // PRNG[3:2]=11b (Automatically detect pixel clock range)
        (3U << 0),  // SRNG[1:0]=11b (Automatically detect serial-data range)

    // Config Register configuration
    3, MAX96701A_REG_CONFIG,
        (1U << 7) | // DBL[7] = 1 (Double-Input Mode Enable)
        (0U << 6) | // HIBW[6] = 0 (High-Bandwidth Mode Disable, selecting 24-bit mode with BWS=0)
        (0U << 5) | // BWS[5] = 0 (Bus-Width Select - 30-bit serial packet)
        (0U << 4) | // ES[4] = 0 (Edge Select - rising edge)
        (0U << 3) | // RSVD[3] (Reserved, default 0)
        (1U << 2) | // HVEN[2] = 1 (HSYNC/VSYNC Encoding Enable)
        (0U << 1) | // RSVD[1] = 0 (Reserved, default 0)
        (0U << 0),  // PXL_CRC[0] = 0 (Pixel CRC Type - 1-bit parity)

    // Delay to allow configuration changes to take effect
    0, 2,

    // --- Specific GPIO Configuration ---
    // Configure pin DIN11/GPIO2 as a General Purpose I/O (GPO)
    // Register 0x0E (gpio_en), GPIO 1: Used as Reset, GPIO 2: Used as Flash_WP
    3, MAX96701A_REG_GPIO_EN,
    (0U << 7) |  // Reserved
    (0U << 6) |  // Reserved
    (0U << 5) |  // Reserved
    (0U << 4) |  // Reserved
    (0U << 3) |  // Reserved
    (1U << 2) |  // GPIO_EN_2: Enable GPO for DIN11/GPIO2
    (1U << 1) |  // GPIO_EN_1: Enable GPO for DIN10/GPIO1
    (0U << 0),   // Reserved

    // Set the output level of DIN11/GPIO2 and DIN10/GPIO1 to LOW using bitwise operations
    // Register 0x0F (gpio_out) and do not enable GPO since GPO used as FSIN
    3, MAX96701A_REG_GPIO_OUT,
        (0U << 7) | // EN_SET_GPO
        (0U << 6) | // Reserved
        (1U << 5) | // Reserved
        (1U << 4) | // Reserved
        (1U << 3) | // Reserved
        (0U << 2) | // GPIO_OUT_2
        (0U << 1) | // GPIO_OUT_1
        (0U << 0),  // SET_GPO

    // Add crossbar configuration here if not using default mappings
    // Crossbar settings are crucial for mapping specific DIN_ lines to the serial link.
    // E.g., for DIN0-DIN11, HS, VS to serial link
    // The exact configuration depends on the sensor and desired data lanes.
    // Refer to Tables 5 and 6 in the datasheet (pages 65-66) for crossbar mappings.

    // --- Crossbar Settings for YUV422 8-bit DBL Mode ---
    // Target: Serial Bits 0-7 (XBO0-XBO7) for Word A (e.g., Y0)
    // Target: Serial Bits 8-15 (XBO8-XBO15) for Word B (e.g., U0)
    // Target: Serial Bits 16-23 (XBO16-XBO23) for Logic 0 padding (unused)
    // Target: XBOHS (HS), XBOVS (VS) for Syncs

    // --- First 8-bit Word (Word A) - Maps to Serial Bits 0-7 (XBO0-XBO7) ---
    // Maps DIN0-DIN7 (XBI0-XBI7) to XBO0-XBO7
    3, MAX96701A_REG_CROSSBAR_XBO(0), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN0),   // XBO0 <-> DIN0
    3, MAX96701A_REG_CROSSBAR_XBO(1), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN1),   // XBO1 <-> DIN1
    3, MAX96701A_REG_CROSSBAR_XBO(2), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN2),   // XBO2 <-> DIN2
    3, MAX96701A_REG_CROSSBAR_XBO(3), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN3),   // XBO3 <-> DIN3
    3, MAX96701A_REG_CROSSBAR_XBO(4), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN4),   // XBO4 <-> DIN4
    3, MAX96701A_REG_CROSSBAR_XBO(5), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN5),   // XBO5 <-> DIN5
    3, MAX96701A_REG_CROSSBAR_XBO(6), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN6),   // XBO6 <-> DIN6
    3, MAX96701A_REG_CROSSBAR_XBO(7), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN7),   // XBO7 <-> DIN7

    // --- Second 8-bit Word (Word B) - Maps to Serial Bits 8-15 (XBO8-XBO15) ---
    // Maps DIN0-DIN7 (XBI0-XBI7) to XBO8-XBO15.
    // This assumes the camera outputs the second 8-bit word (e.g., U0) on the *same physical pins* (DIN0-DIN7)
    // in the subsequent PCLK cycle.
    3, MAX96701A_REG_CROSSBAR_XBO(8), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN0),   // XBO8 <-> DIN0
    3, MAX96701A_REG_CROSSBAR_XBO(9), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN1),   // XBO9 <-> DIN1
    3, MAX96701A_REG_CROSSBAR_XBO(10), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN2),   // XBO10 <-> DIN2
    3, MAX96701A_REG_CROSSBAR_XBO(11), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN3),   // XBO11 <-> DIN3
    3, MAX96701A_REG_CROSSBAR_XBO(12), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN4),   // XBO12 <-> DIN4
    3, MAX96701A_REG_CROSSBAR_XBO(13), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN5),   // XBO13 <-> DIN5
    3, MAX96701A_REG_CROSSBAR_XBO(14), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN6),   // XBO14 <-> DIN6
    3, MAX96701A_REG_CROSSBAR_XBO(15), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN7),   // XBO15 <-> DIN7

    // --- Unused Serial Bits Padding (Logic 0) ---
    // For a 24-bit total serial packet (HIBW=0, BWS=0), DBL uses 16 bits for data.
    // The remaining Serial Bits 16-23 (XBO16-XBO23) are unused and mapped to Logic 0.
    // We use MAX96701A_XBI_LOGIC_0 (XBI30 or XBI31) for this.
    3, MAX96701A_REG_CROSSBAR_XBO(16), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_LOGIC_0), // XBO16 <-> Logic 0
    3, MAX96701A_REG_CROSSBAR_XBO(17), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_LOGIC_0), // XBO17 <-> Logic 0
    3, MAX96701A_REG_CROSSBAR_XBO(18), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_LOGIC_0), // XBO18 <-> Logic 0
    3, MAX96701A_REG_CROSSBAR_XBO(19), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_LOGIC_0), // XBO19 <-> Logic 0
    3, MAX96701A_REG_CROSSBAR_XBO(20), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_LOGIC_0), // XBO20 <-> Logic 0
    3, MAX96701A_REG_CROSSBAR_XBO(21), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_LOGIC_0), // XBO21 <-> Logic 0
    3, MAX96701A_REG_CROSSBAR_XBO(22), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_LOGIC_0), // XBO22 <-> Logic 0
    3, MAX96701A_REG_CROSSBAR_XBO(23), MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_LOGIC_0), // XBO23 <-> Logic 0

    // --- Synchronization Signals (Common to both half-words in DBL Mode) ---
    // Maps physical HS input pin (DIN12/HS) to internal HS path (XBOHS)
    3, MAX96701A_REG_CROSSBAR_HS, MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN12_HS), // XBOHS <-> DIN12/HS
    // Maps physical VS input pin (DIN13/VS) to internal VS path (XBOVS)
    3, MAX96701A_REG_CROSSBAR_VS, MAX96701A_CROSSBAR_MAP_DIRECT(MAX96701A_XBI_DIN13_VS), // XBOVS <-> DIN13/VS
    // End of crossbar configuration

    // Main Control (0x04)
    3, MAX96701A_REG_MAIN_CONTROL,
        (1U << 7) | // SEREN[7] = 1 (Serialization Enabled)
        (0U << 6) | // CLINKEN[6] = 0 (Configuration Link Disabled)
        (0U << 5) | // PRBSEN[5] = 0 (PRBS test disabled)
        (0U << 4) | // SLEEP[4] = 0 (Sleep mode disabled)
        (1U << 2) | // RSVD[3:2]=1 (Reserved, default 1)
        (1U << 1) | // REVCCEN[1] = 1 (Reverse control-channel receiver enabled)
        (1U << 0),  // FWDCCEN[0] = 1 (Forward control-channel transmitter enabled)
};

static uint8_t max96701a_clink_enable_setting[] = {
    // Enable Configuration Link
    3, MAX96701A_REG_MAIN_CONTROL,
        (0U << 7) | // SEREN[7] = 0 (Serialization Disabled)
        (1U << 6) | // CLINKEN[6] = 1 (Configuration Link Enabled)
        (0U << 5) | // PRBSEN[5] = 0 (PRBS test disabled)
        (0U << 4) | // SLEEP[4] = 0 (Sleep mode disabled)
        (1U << 2) | // RSVD[3:2]=1 (Reserved, default 1)
        (1U << 1) | // REVCCEN[1] = 1 (Reverse control-channel receiver enabled)
        (1U << 0),  // FWDCCEN[0] = 1 (Forward control-channel transmitter enabled)
};

/**
 * @brief ser setting regs to write
 * 
 * @param[in] bus: ser i2c bus number
 * @param[in] serial_addr: ser i2c addr
 * @param[in] pdata: init config array
 * @param[in] data_size: init config array size
 *
 * @return 0:Success, <0:Failure
 */
static int32_t ser_write_register(uint32_t bus, uint32_t serial_addr, uint8_t *pdata, uint32_t data_size)
{
    int32_t ret = RET_OK;
    uint16_t reg_addr, value, delay;
    int32_t i, len;

    for (i = 0; i < data_size;) {
        len = pdata[i];
        if (len == 3) { // Assumes 8-bit register address, 8-bit value (common for MAX96701A)
            reg_addr = pdata[i + 1];
            value = pdata[i + 2];
            cam_dbg("write ser %d@0x%02x: 0x%02x=0x%02x\n",
                bus, serial_addr, reg_addr, value);
            ret = camera_reg_i2c_write_retry(bus, serial_addr, REG8_VAL8, reg_addr, value);
            if (ret < 0) {
                cam_err("write ser %d@0x%02x: 0x%02x=0x%02x error %d\n",
                    bus, serial_addr, reg_addr, value, ret);
                return ret;
            }
            i = i + len + 1;
        } else if (len == 0) { // Delay
            delay = pdata[i + 1];
            usleep(delay * 1000);
            i = i + 2;
        } else {
            cam_err("Invalid command length %d in setting data\n", len);
            return -RET_ERROR;
        }
    }
    return ret;
}

/**
 * @brief max ser reg read and check
 *
 * @param[in] bus: i2c bus number
 * @param[in] addr: i2c dev addr
 * @param[in] reg: i2c reg addr to check
 * @param[in] check_mask: reg value mask to check
 * @param[in] check_val: reg value to check
 * @param[in] err_print: 0-no print, 1-print warn, 2-print err
 *
 * @return 0:Success, <0:Failure
 */
static int32_t max_read_reg_check(uint32_t bus, uint32_t addr, uint16_t reg, uint8_t check_mask, uint8_t check_val, int32_t err_print)
{
    int32_t ret = RET_OK;
    uint8_t get_val;

    // MAX96701A uses 8-bit register addresses and 8-bit values
    get_val = camera_i2c_read_reg8_data8(bus, addr, (uint8_t)reg);
    if (get_val >= 0) {
        if ((get_val & check_mask) != check_val)
            ret = -RET_ERROR;
    } else {
        ret = get_val;
    }
    if (ret < 0) {
        if (err_print > 1)
            cam_err("max ser %d@0x%02x reg 0x%02x=0x%02x & 0x%02x != 0x%02x ret %d\n",
                bus, addr, reg, get_val, check_mask, check_val, ret);
        else if (err_print > 0)
            cam_warn("max ser %d@0x%02x reg 0x%02x=0x%02x & 0x%02x != 0x%02x ret %d\n",
                bus, addr, reg, get_val, check_mask, check_val, ret);
    }

    return ret;
}

int32_t ser_check_deviceId(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;
    uint32_t bus_num = sensor_info->bus_num;
    uint32_t serial_addr = sensor_info->serial_addr;
    uint32_t port = sensor_info->port;

    if (serial_addr == MAX96701A_INVALID_DEV_ADDR) {
        cam_err("serializer%d i2c%d@0x%02x invalid addr\n",
            port, bus_num, serial_addr);
        return -RET_ERROR;
    }

    cam_info("serializer%d i2c%d@0x%02x check device ID\n",
        port, bus_num, serial_addr);

    /* Check Device ID (0x1E) */
    ret = max_read_reg_check(bus_num, serial_addr,
                                MAX96701A_REG_DEVICE_ID, 0xFF, MAX96701A_DEV_ID, 2);
    if (ret < 0) {
        cam_err("serializer%d i2c%d@0x%02x check id failed, expected 0x%02x got 0x%02x\n",
            port, bus_num, serial_addr, MAX96701A_DEV_ID, (uint8_t)camera_i2c_read_reg8_data8(bus_num, serial_addr, MAX96701A_REG_DEVICE_ID));
        return ret;
    }

    return ret;
}

int32_t ser_clink_enable(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;
    uint32_t bus_num = sensor_info->bus_num;
    uint32_t serial_addr = sensor_info->serial_addr;
    uint32_t port = sensor_info->port;

    if (serial_addr == MAX96701A_INVALID_DEV_ADDR) {
        cam_err("serializer%d i2c%d@0x%02x invalid addr\n",
            port, bus_num, serial_addr);
        return -RET_ERROR;
    }

    cam_info("serializer%d i2c%d@0x%02x enable CLINK\n",
        port, bus_num, serial_addr);

    /* Enable Configuration Link (CLINKEN=1) */
    ret = ser_write_register(bus_num, serial_addr,
        max96701a_clink_enable_setting, sizeof(max96701a_clink_enable_setting));
    if (ret < 0) {
        cam_err("serializer%d i2c%d@0x%02x CLINK enable failed\n",
            port, bus_num, serial_addr);
        return ret;
    }

    return ret;
}

int32_t des_gmsl1_mode_enable(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;
    uint32_t bus_num = sensor_info->bus_num;
    deserial_info_t *deserial_if = sensor_info->deserial_info;
    uint32_t deserial_addr = deserial_if->deserial_addr;
    uint8_t val;

    if (deserial_addr == MAX96724_INVALID_DEV_ADDR) {
        cam_err("deserial%d i2c%d@0x%02x invalid addr\n",
            bus_num, deserial_addr);
        return -RET_ERROR;
    }

    cam_info("deserial%d i2c%d@0x%02x enable GMSL1 mode \n",
        bus_num, deserial_addr);

	val = camera_i2c_read_reg16_data8(bus_num, (uint8_t)deserial_if->deserial_addr, 0x0006);
	val &= ~(1 << (4 + sensor_info->deserial_port)); // clear upper bit based on link index

	ret = camera_i2c_write_reg16_data8(bus_num, (uint8_t)deserial_if->deserial_addr, 0x0006, val);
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

    return ret;
}

int32_t des_locali2cack_reversechannel_disable(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;
    uint32_t bus_num = sensor_info->bus_num;
    deserial_info_t *deserial_if = sensor_info->deserial_info;
    uint8_t deserial_addr = deserial_if->deserial_addr;
    uint32_t port = sensor_info->port;
    uint8_t val;

    uint32_t max96724_locali2cack_reversechannel_disable_config[] = {
		0x0B0D,
		0x0C0D,
		0x0D0D,
		0x0E0D,
	};

    if (deserial_addr == MAX96724_INVALID_DEV_ADDR) {
        cam_err("deserial%d i2c%d@0x%02x invalid addr\n",
            bus_num, deserial_addr);
        return -RET_ERROR;
    }

    cam_info("deserial%d i2c%d@0x%02x disable locali2cack and reverse channel \n",
        bus_num, deserial_addr);

    val = camera_i2c_read_reg16_data8(bus_num, deserial_addr, max96724_locali2cack_reversechannel_disable_config[port]);
	val &= ~(1u << (7u)); // clear locali2cack enable bit

	ret = camera_i2c_write_reg16_data8(bus_num, deserial_addr, max96724_locali2cack_reversechannel_disable_config[port], val);
    if (ret < 0) {
        cam_err("deserial%d i2c%d@0x%02x locali2cack and reverse channel disable failed\n",
            bus_num, deserial_addr);
		return ret;
	}

    return ret;
}

int32_t des_packet_based_controlchannel_enable(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;
    uint32_t bus_num = sensor_info->bus_num;
    deserial_info_t *deserial_if = sensor_info->deserial_info;
    uint8_t deserial_addr = deserial_if->deserial_addr;
    uint32_t port = sensor_info->port;
    uint8_t val;

    uint32_t max96724_packet_based_controlchannel_enable_config[] = {
		0x0B08,
		0x0C08,
		0x0D08,
		0x0E08,
	};

    if (deserial_addr == MAX96724_INVALID_DEV_ADDR) {
        cam_err("deserial%d i2c%d@0x%02x invalid addr\n",
            bus_num, deserial_addr);
        return -RET_ERROR;
    }

    cam_info("deserial%d i2c%d@0x%02x enable packet based control channel \n",
        bus_num, deserial_addr);

    val = camera_i2c_read_reg16_data8(bus_num, deserial_addr, max96724_packet_based_controlchannel_enable_config[port]);
    val |= (1u << 2); // set packet based control channel enable bit (bit 2)

	ret = camera_i2c_write_reg16_data8(bus_num, deserial_addr, max96724_packet_based_controlchannel_enable_config[port], val);
    if (ret < 0) {
        cam_err("deserial%d i2c%d@0x%02x packet based control channel enable failed\n",
            bus_num, deserial_addr);
		return ret;
	}

    return ret;
}

/**
 * @brief ser init operation: keep stream off after done
 * 
 * @param[in] sensor_info: sensor info struct
 * 
 * @return 0:Success, ~0:Failure
 */
int32_t ser_init(sensor_info_t *sensor_info)
{
    int32_t ret = RET_ERROR;
    uint32_t bus_num = sensor_info->bus_num;
    uint32_t serial_addr = sensor_info->serial_addr;
    uint32_t port = sensor_info->port;
    uint8_t *pdata;
    uint8_t reg_val;

    if (serial_addr == MAX96701A_INVALID_DEV_ADDR) {
        cam_err("serializer%d i2c%d@0x%02x invalid addr\n",
            port, bus_num, serial_addr);
        return ret;
    }

    cam_info("serializer%d i2c%d@0x%02x init mode %d: %s\n",
        port, bus_num, serial_addr);

    /* Check Device ID (0x1E) */
    ret = max_read_reg_check(bus_num, serial_addr,
                                MAX96701A_REG_DEVICE_ID, 0xFF, MAX96701A_DEV_ID, 2);
    if (ret < 0) {
        cam_err("serializer%d i2c%d@0x%02x check id failed, expected 0x%02x got 0x%02x\n",
            port, bus_num, serial_addr, MAX96701A_DEV_ID, (uint8_t)camera_i2c_read_reg8_data8(bus_num, serial_addr, MAX96701A_REG_DEVICE_ID));
        return ret;
    }

    /* Quick init check: If PCLK is already detected, skip full initialization */
    ret = max_read_reg_check(bus_num, serial_addr,
                                MAX96701A_REG_INPUT_STATUS,
                                MAX96701A_INPUT_STATUS_PCLKDET_MASK,
                                MAX96701A_INPUT_STATUS_PCLKDET_MASK, 0);
    if (ret == RET_OK) { // PCLK detected, assume already initialized
        cam_info("serializer%d i2c%d@0x%02x PCLK detected, quick init to ignore\n",
            port, bus_num, serial_addr);
        return ret;
    } else {
        cam_info("serializer%d i2c%d@0x%02x PCLK not detected, proceeding with full init\n",
            port, bus_num, serial_addr);
    }

    /* Soft Reset */
    cam_info("serializer%d i2c%d@0x%02x performing soft reset...\n", port, bus_num, serial_addr);
    // Soft reset (0x13, bit 7 to 1)
    ret = camera_reg_i2c_write_retry(bus_num, serial_addr, REG8_VAL8, MAX96701A_REG_PD, (1U << 7));
    if (ret < 0) {
        cam_err("serializer%d i2c%d@0x%02x soft reset (set) failed\n",
            port, bus_num, serial_addr);
        return ret;
    }

    // Wait for the soft reset to complete and the SOFT_PD bit to self-clear
    // Datasheet doesn't specify a precise time, so a small delay followed by polling is good.
    // Polling loop to check if SOFT_PD bit has cleared
    int attempts = 5; // Max polling attempts
    int delay_us = 1000; // Delay between attempts in microseconds (1ms)

    for (int i = 0; i < attempts; i++) {
        usleep(delay_us); // Wait for the bit to clear
        reg_val = camera_i2c_read_reg8_data8(bus_num, serial_addr, MAX96701A_REG_PD);
        if (reg_val < 0) {
            cam_err("serializer%d i2c%d@0x%02x soft reset (read) failed after setting\n", port, bus_num, serial_addr);
            return reg_val;
        }
        if (!((reg_val >> 7) & 0x1U)) { // Check if SOFT_PD (bit 7) is 0
            cam_info("serializer%d soft reset complete (cleared after %dms)\n", port, (i + 1) * delay_us / 1000);
            break; // Soft reset successful
        }
        if (i == attempts - 1) { // If last attempt and still not cleared
            cam_err("serializer%d i2c%d@0x%02x soft reset failed to self-clear (reg 0x%02x = 0x%02x)\n",
                port, bus_num, serial_addr, MAX96701A_REG_PD, reg_val);
            return -RET_ERROR; // Indicate failure
        }
    }

    /* Write initial settings */
    cam_info("\n--- Applying MAX96701A Initialization Settings ---\n");
    ret = ser_write_register(bus_num, serial_addr,
                         max96701a_init_setting, sizeof(max96701a_init_setting));

    if (ret == 0) {
        cam_info("\n--- MAX96701A Initialization Complete Successfully ---\n");
    } else {
        cam_err("\n--- MAX96701A Initialization Failed ---\n");
        return -RET_ERROR;
    }

    return ret;
}

/** 
 * @brief ser deinit operation: restore the status befor init
 * 
 * @param[in] sensor_info: sensor module struct
 * 
 * @return 0:Success, <0:Failure
 */
int32_t ser_deinit(sensor_info_t *sensor_info)
{
    int32_t ret = RET_OK;

    if (sensor_info->serial_addr == MAX96701A_INVALID_DEV_ADDR) {
        cam_dbg("serializer%d deinit ignore\n", sensor_info->serial_addr);
        return ret;
    }

    cam_info("serializer%d deinit\n", sensor_info->port);

    // Recommended de-initialization:
    // 1. Disable serialization (SEREN=0 in MAX96701A_REG_MAIN_CONTROL)
    // 2. Put the device into sleep mode (SLEEP=1 in MAX96701A_REG_MAIN_CONTROL)
    ret = camera_reg_i2c_write_retry(sensor_info->bus_num, sensor_info->serial_addr,
                                     REG8_VAL8, MAX96701A_REG_MAIN_CONTROL, (0U << 7) | (1U << 4)); // SEREN=0, SLEEP=1
    if (ret < 0) {
        cam_err("serializer%d failed to deinit (disable/sleep)\n", sensor_info->port);
        return ret;
    }

    return ret;
}