//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2022 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef UTILITY_SERIAL_RLC_SERIAL_H_
#define UTILITY_SERIAL_RLC_SERIAL_H_

#include "./hb_cam_utility.h"
#include "./max_serial.h"

#define RLC_SER_I2C_MAP_REG     ((uint16_t)0x3800)
#define RLC_SENSOR_I2C_SRC_REG	((uint16_t)0x1400)
#define RLC_SENSOR_I2C_DST_REG	((uint16_t)0x1408)
#define RLC_EEPROM_I2C_SRC_REG	((uint16_t)0x1401)
#define RLC_EEPROM_I2C_DST_REG	((uint16_t)0x1409)

#define SERIAL_RSEMI_RESET_REG    (0x0000)
#define SERIAL_RSENI_RESET_VALUE  (0x01)

#define RLC_GPIO_INPUT_MODE		(0x07)
#define RLC_GPIO_SET_GPIO_MODE	(0x00)
#define RLC_GPIO_OUT_HIGH		((uint8_t)BIT(5))

/*
 * rlc_serial_mfp_config() - set serial gpio
 * @gpio_num: the gpio num to need be configured
 * @gpio_mode: bit[0]-output en, bit[1]-tx to gmsl en, bit[2]-rx from gmsl en, bit[4] output value
 * @gpio_id: if gpio_mode bit[1] or bit[2] is height level, need set gpio_id
 */
int32_t rlc_serial_mfp_config(uint32_t bus, uint8_t slave_addr,
		uint8_t gpio_num, uint8_t gpio_mode, uint8_t gpio_id);


int32_t rlc_serial_init(sensor_info_t *sensor_info);
int32_t rlc_serial_errb_mfp_map(sensor_info_t *sensor_info);
int32_t rlc_serial_local_control_config(sensor_info_t *sensor_info, uint8_t enable);

#ifdef CAM_DIAG
int32_t rlc_serial_diag_nodes_init(sensor_info_t *sensor_info);
#endif
#endif    // UTILITY_SERIAL_MAX_SERIAL_H_
