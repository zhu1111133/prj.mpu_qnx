/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include "./spi_utils.h"

/**
 * @brief config spi device (mode, speed ...)
 *
 * @param cfg - set then read back configs to check
 * 
 * @param fd - opened device file
 * @return true - success
 * @return false - fail
 */
bool spi_setup(struct spi_cfg *cfg, int fd)
{
    spi_cfg_t spi_cfg;
    int ret = 0;

    /* spi mode / bits per word / max speed hz */
    spi_cfg.mode = cfg->spi_mode | cfg->spi_bits;
    spi_cfg.clock_rate = cfg->spi_speed;

    ret = devctl(fd, DCMD_SPI_SET_CONFIG, &spi_cfg, sizeof(spi_cfg), NULL);
    if (ret) {
        pr_err("spi setup failed\n");
        return false;
    }

    pr_info("spi mode: 0x%x\n", cfg->spi_mode);
    pr_info("spi bits per word: %u\n", cfg->spi_bits);
    pr_info("spi max speed: %u Hz (%u kHz)\n", cfg->spi_speed, cfg->spi_speed/1000);
    pr_info("spi setup success\n");

    return true;
}
