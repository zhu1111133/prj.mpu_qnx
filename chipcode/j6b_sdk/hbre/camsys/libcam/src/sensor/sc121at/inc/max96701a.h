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