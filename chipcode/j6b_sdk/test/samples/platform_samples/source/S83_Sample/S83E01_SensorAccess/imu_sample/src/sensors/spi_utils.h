/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#ifndef IMU_SRC_SENSORS_SPI_UTILS_H_
#define IMU_SRC_SENSORS_SPI_UTILS_H_

#include "../common.h"
#include <hw/io-spi.h>

#define SPI_MODE_0      (SPI_MODE_CPOL_0|SPI_MODE_CPHA_0)
#define SPI_MODE_1      (SPI_MODE_CPOL_0|SPI_MODE_CPHA_1)
#define SPI_MODE_2      (SPI_MODE_CPOL_1|SPI_MODE_CPHA_0)
#define SPI_MODE_3      (SPI_MODE_CPOL_1|SPI_MODE_CPHA_1)

/**
 * @brief config for spi bus device
 * 
 */
struct spi_cfg {
    uint32_t spi_mode;  // modes like SPI_MODE_0 ..
    uint8_t spi_bits;   // 8bits / 16bits ...
    uint32_t spi_speed; // spi clock
};

bool spi_setup(struct spi_cfg *cfg, int fd);

#endif  // IMU_SRC_SENSORS_SPI_UTILS_H_
