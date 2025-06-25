#ifndef _GPIO_I2C_H
#define _GPIO_I2C_H

#include <stdio.h>
#include <fcntl.h>
#include <devctl.h>
#include <sys/types.h>
#include <stdint.h>
#include <stddef.h>
#include <hw/i2c.h>
#include "errno.h"
#include "osal.h"

struct i2c_dev {
    int32_t bus;
    int32_t fd;
    osal_mutex_t mutex;
    uint32_t slave_addr;
};

int gpio_i2c_init(struct i2c_dev *dev);
int gpio_i2c_write(struct i2c_dev *dev, uint offset, const uint8_t *buffer,
		 uint32_t len);
int gpio_i2c_read(struct i2c_dev *dev, uint offset, uint8_t *buffer, uint32_t len);
void gpio_i2c_release(struct i2c_dev *dev);

#endif
