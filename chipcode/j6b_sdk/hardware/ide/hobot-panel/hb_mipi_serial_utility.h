/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_MIPI_SERIAL_UTILITY_H
#define HB_MIPI_SERIAL_UTILITY_H
#include <linux/i2c-dev.h>
#include <linux/i2c.h>
#include "osal.h"

#define INVALID_BUS_NUM         (0xFFU)
#define INVALID_SERIAL_ADDR     (0xFFU)
#define DEFAULT_SERIAL_ADDR     (0x40U)
#define PANEL_I2C_BYTE_MAX	(100U)

struct serial_board_adapt {
	struct i2c_client *client;
	struct i2c_board_info info;
	struct dentry	*debugfs;
	char serial_name[32];
	osal_mutex_t bus_lock;
	uint32_t serial_addr;
	uint32_t bus_num;
	uint32_t serial_mode;
        uint32_t need_open;
};

int32_t board_i2c_open(struct serial_board_adapt *board, uint32_t bus_num, uint32_t serial_addr);
int32_t board_i2c_release(struct serial_board_adapt *board);
int32_t hb_mipi_serial_config(struct serial_board_adapt *board);

#endif