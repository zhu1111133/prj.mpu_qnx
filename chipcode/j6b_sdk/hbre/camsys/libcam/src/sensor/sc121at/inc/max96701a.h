/*
 *    COPYRIGHT NOTICE
 *   Copyright 2019 Horizon Robotics, Inc.
 *    All rights reserved.
 */

#ifndef __MAX96701A_H__
#define __MAX96701A_H__

#ifdef __cplusplus
extern "C" {
#endif

#define MAX96701A_INVALID_DEV_ADDR	(0xFF)
#define MAX96724_INVALID_DEV_ADDR	(0xFF)
#define MAX96701A_DEFAULT_ADDR	(0x40) // Default serializer address
#define MAX96701A_DEV_ID	(0x45) // Device ID from datasheet (0x1E)

// MAX96701A Register Addresses (from datasheet)
#define MAX96701A_REG_SERADDR       (0x00)
#define MAX96701A_REG_MAIN_CONTROL  (0x04)
#define MAX96701A_REG_CONFIG        (0x07)
#define MAX96701A_REG_PD            (0x13) // Soft Power Down
#define MAX96701A_REG_INPUT_STATUS  (0x15) // PCLKDET bit
#define MAX96701A_REG_DEVICE_ID     (0x1E) // Device ID
#define MAX96701A_REG_CMLLVL_PREEMP (0x06) // CML Level and Pre-emphasis
#define MAX96701A_REG_SS            (0x02) // Spread Spectrum
#define MAX96701A_REG_SDIV          (0x03) // Sawtooth Divider
#define MAX96701A_REG_I2C_CONFIG    (0x0D) // I2C Master Bit Rate
#define MAX96701A_REG_GPIO_EN       (0x0E) // GPIO Enable
#define MAX96701A_REG_GPIO_OUT      (0x0F) // GPIO Output Level

// --- Crossbar Register Addresses (for XBO0 to XBO23) ---
// Crossbar outputs XBO0-XBO31 are mapped to registers 0x20-0x3F.
// For MAX96701A, typical usage may not reach XBO31, but 0x20-0x37 covers XBO0-XBO23 (24 bits).
#define MAX96701A_REG_CROSSBAR_XBO(n) (0x20 + (n))

// --- Dedicated Crossbar Registers for Sync Signals ---
#define MAX96701A_REG_CROSSBAR_HS   (0x3F) // Maps to XBOHS
#define MAX96701A_REG_CROSSBAR_VS   (0x40) // Maps to XBOVS

// Bit masks for MAX96701A_REG_MAIN_CONTROL (0x04)
#define MAX96701A_MAIN_CONTROL_SEREN_MASK      (0x80)
#define MAX96701A_MAIN_CONTROL_CLINKEN_MASK    (0x40)
#define MAX96701A_MAIN_CONTROL_PRBSEN_MASK     (0x20)
#define MAX96701A_MAIN_CONTROL_SLEEP_MASK      (0x10)
#define MAX96701A_MAIN_CONTROL_REVCCEN_MASK    (0x02)
#define MAX96701A_MAIN_CONTROL_FWDCCEN_MASK    (0x01)

// Bit masks for MAX96701A_REG_CONFIG (0x07)
#define MAX96701A_CONFIG_DBL_MASK               (0x80)
#define MAX96701A_CONFIG_HIBW_MASK              (0x40)
#define MAX96701A_CONFIG_BWS_MASK               (0x20)
#define MAX96701A_CONFIG_HVEN_MASK              (0x04)
#define MAX96701A_CONFIG_PXL_CRC_MASK           (0x01)

// Bit for MAX96701A_REG_INPUT_STATUS (0x15)
#define MAX96701A_INPUT_STATUS_PCLKDET_MASK    (0x01)

/**
 * @brief Constructs a crossbar register value.
 * @param xbi_source The 5-bit XBI code (MAX96701A_XBI_DIN0, MAX96701A_XBI_LOGIC_0, etc.)
 * @param invert Set to 1 to invert the selected XBI source.
 * @param force Set to 1 to force the output to 0, ignoring the XBI source.
 *              If force is 1 and invert is 1, output is forced to 1.
 * @return The 8-bit value to write to the crossbar register.
 */
#define MAX96701A_CROSSBAR_VAL(xbi_source, invert, force) \
    ((((force) & 0x01) << 6) | \
     (((invert) & 0x01) << 5) | \
     ((xbi_source) & 0x1F))

// Common usage for direct mapping without force/invert:
#define MAX96701A_CROSSBAR_MAP_DIRECT(xbi_source) \
    MAX96701A_CROSSBAR_VAL((xbi_source), 0, 0)

// Usage to force a Logic 0:
#define MAX96701A_CROSSBAR_FORCE_0 \
    MAX96701A_CROSSBAR_VAL(0, 0, 1) // Force=1, Invert=0 -> Output = 0

// Usage to force a Logic 1:
#define MAX96701A_CROSSBAR_FORCE_1 \
    MAX96701A_CROSSBAR_VAL(0, 1, 1) // Force=1, Invert=1 -> Output = 1

// MAX96701A Crossbar Input (XBI) values
// These are the input selections for the 5-bit field in each crossbar register.
// Based on Figure 20, page 67, and Pin Description, pages 17-18.
#define MAX96701A_XBI_DIN0          (0x00) // DIN0 is XBI0
#define MAX96701A_XBI_DIN1          (0x01) // DIN1 is XBI1
#define MAX96701A_XBI_DIN2          (0x02) // DIN2 is XBI2
#define MAX96701A_XBI_DIN3          (0x03) // DIN3 is XBI3
#define MAX96701A_XBI_DIN4          (0x04) // DIN4 is XBI4
#define MAX96701A_XBI_DIN5          (0x05) // DIN5 is XBI5
#define MAX96701A_XBI_DIN6          (0x06) // DIN6 is XBI6
#define MAX96701A_XBI_DIN7          (0x07) // DIN7 is XBI7
#define MAX96701A_XBI_DIN8          (0x08) // DIN8 is XBI8
#define MAX96701A_XBI_DIN9          (0x09) // DIN9 is XBI9
#define MAX96701A_XBI_DIN10_GPIO1   (0x0A) // DIN10/GPIO1 is XBI10
#define MAX96701A_XBI_DIN11_GPIO2   (0x0B) // DIN11/GPIO2 is XBI11
#define MAX96701A_XBI_DIN12_HS      (0x0C) // DIN12/HS is XBI12
#define MAX96701A_XBI_DIN13_VS      (0x0D) // DIN13/VS is XBI13

// Figure 20 shows XBI14 and XBI15 internally connected LOW.
#define MAX96701A_XBI_LOGIC_0_INT_0 (0x0E) // XBI14 - Internally connected LOW
#define MAX96701A_XBI_LOGIC_0_INT_1 (0x0F) // XBI15 - Internally connected LOW

// Figure 20 also shows XBI30 and XBI31 (values 0x1E and 0x1F) internally connected LOW in High-Input context.
// For simplicity, we'll use 0x0E or 0x0F for Logic 0 from the Low Input XBI group.
// Or, if using the High Input XBI group for DBL (when DBL=1), we use XBI30 (0x1E) or XBI31 (0x1F).
// Let's use 0x1E (XBI30) as a common Logic 0.
#define MAX96701A_XBI_LOGIC_0   (0x1E) // Common value for Logic 0 (from High Input side for DBL context)

// Function prototypes for serializer operations
int32_t ser_init(sensor_info_t *sensor_info);
int32_t ser_deinit(sensor_info_t *sensor_info);
int32_t ser_clink_enable(sensor_info_t *sensor_info);
int32_t ser_check_deviceId(sensor_info_t *sensor_info);

int32_t des_gmsl1_mode_enable(sensor_info_t *sensor_info);
int32_t des_locali2cack_reversechannel_disable(sensor_info_t *sensor_info);
int32_t des_packet_based_controlchannel_enable(sensor_info_t *sensor_info);


#ifdef __cplusplus
}
#endif
#endif