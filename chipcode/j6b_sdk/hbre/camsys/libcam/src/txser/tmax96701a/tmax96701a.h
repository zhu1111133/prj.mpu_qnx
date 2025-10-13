/*
 *    COPYRIGHT NOTICE
 *   Copyright 2019 Horizon Robotics, Inc.
 *    All rights reserved.
 */

#ifndef __TMAX96701A_H__
#define __TMAX96701A_H__

#ifdef __cplusplus
extern "C" {
#endif

// Define modes specific to the MAX96701A serializer
enum MODE_TYPE_MAX96701A {
    MAX96701A_NOP,
    MAX96701A_DEFAULT_VIDEO, // A common default video configuration
    // Add more specific serializer modes if needed, e.g., for different resolutions/bus widths
    MODE_TYPE_MAX96701A_NUM,
};

typedef struct emode_data_s {
    const char *setting_name;
    uint32_t setting_size;
    uint8_t *setting_regs;
} emode_data_t;

#define EMDATA_ADD(n, s) {n, sizeof(s), s}
#define MAX_BIT_NUM	8

// Attributes for serializer configuration 
#define MAX96701A_ATTR_BIT_IS_ENABLE(ti, b)	((ti->txser_attr & (0x1U << (b))) != 0U)
#define MAX96701A_ATTR_RESET_DISABLE(ti)	    MAX96701A_ATTR_BIT_IS_ENABLE(ti, 0U)
#define MAX96701A_ATTR_CHECKID_ENABLE(ti)	    MAX96701A_ATTR_BIT_IS_ENABLE(ti, 1U)
#define MAX96701A_ATTR_GMSL_CHANGE(ti)		    MAX96701A_ATTR_BIT_IS_ENABLE(ti, 3U)
#define MAX96701A_ATTR_QUICK_INIT_ENABLE(ti)	MAX96701A_ATTR_BIT_IS_ENABLE(ti, 5U)
#define MAX96701A_ATTR_HIBW_ENABLE(ti)		    MAX96701A_ATTR_BIT_IS_ENABLE(ti, 6U) // High Bandwidth Mode
#define MAX96701A_ATTR_DBL_MODE_ENABLE(ti)	    MAX96701A_ATTR_BIT_IS_ENABLE(ti, 7U) // Double Input Mode
#define MAX96701A_ATTR_SPREAD_SPECTRUM_ENABLE(ti) MAX96701A_ATTR_BIT_IS_ENABLE(ti, 8U)
#define MAX96701A_ATTR_I2C_CONFIG_ENABLE(ti)   MAX96701A_ATTR_BIT_IS_ENABLE(ti, 9U) // Custom I2C Config
#define MAX96701A_ATTR_PRBS_ENABLE(ti)          MAX96701A_ATTR_BIT_IS_ENABLE(ti, 10U)
#define MAX96701A_ATTR_HVEN_ENABLE(ti)          MAX96701A_ATTR_BIT_IS_ENABLE(ti, 11U)

#define MAX96701A_ATTR_INIT_ADDR(ti)		    ((ti->txser_attr >> 24) & 0x7F)

#define INVALID_DEV_ADDR	(0xFF)
#define MAX96701A_DEFAULT_ADDR	(0x40) // Default serializer address
#define MA
X96701A_DEV_ID	(0x45) // Device ID from datasheet (0x1E)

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


// Diagnostic Sub-IDs
enum max96701a_subid_diag {
    MAX96701A_PCLK_DETECTION = 0,
    MAX96701A_LINK_LOCK      = 1, // Lock status (often from deserializer, but can be inferred)
    // Add other relevant diagnostic points for serializer if needed
};

// Diagnostic DUMP Registers (selected from datasheet for common status checks)
#define MAX96701A_DUMP_REGS { \
    MAX96701A_REG_SERADDR, \
    MAX96701A_REG_MAIN_CONTROL, \
    MAX96701A_REG_CONFIG, \
    MAX96701A_REG_CMLLVL_PREEMP, \
    MAX96701A_REG_SS, \
    MAX96701A_REG_SDIV, \
    MAX96701A_REG_I2C_CONFIG, \
    MAX96701A_REG_PD, \
    MAX96701A_REG_INPUT_STATUS, \
    MAX96701A_REG_DEVICE_ID, \
    0x16, /* max_rt_err */ \
}

#ifdef __cplusplus
}
#endif
#endif