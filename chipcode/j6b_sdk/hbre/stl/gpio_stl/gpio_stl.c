/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include <stdio.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <errno.h>
#include <log.h>
#include <sys/time.h>
#ifdef __linux__
#include <sys/shm.h>
#endif
#include "logging.h"
#include "diag_lib.h"
#include "gpio_stl.h"

#ifndef pr_fmt
#define pr_fmt(fmt) fmt
#endif

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define GPIO_STL_INFO(fmt, ...)                                \
	do                                                     \
	{                                                      \
		pr_info(L_INFO "" pr_fmt(fmt), ##__VA_ARGS__); \
	} while (0);

/* bit ops */
#define BIT(nr) ((unsigned int)1 << (nr))
#define GENMASK(h, l) \
	(((~0UL) << (l)) & (~0UL >> ((sizeof(unsigned long) * 8) - 1 - (h))))

#define GPIO_SWPORTA_DR 0x00
#define GPIO_SWPORTA_DDR 0x04

#define GPIO_EXT_PORTA 0x50

#define GPIO_VER_ID_CODE_REG (0x6cU)
#define GPIO_VER_ID_CODE_HIGH (0x3231U)

#define GPIO_FCHM_ID 0

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define GPIO_DEV_NUM (3U)
#else
#define GPIO_DEV_NUM (4U)
#endif

#define GPIO_DEV_MAX_LINE 32

typedef enum
{
	GPIO_LOW,
	GPIO_HIGH,
} gpio_value;

struct gpio_polling_line
{
	uint8_t dev_offset;
	uint8_t pin_offset;
	gpio_value watch_value;
};

struct gpio_dev
{
	const char *dev_node;
	const char *size_node;
	int uio_size;
	void *access_address;
	uint32_t gpio_polling_num;
	struct gpio_polling_line lines[GPIO_DEV_MAX_LINE];
	uint32_t reg_offset;
};

struct gpio_uio_info
{
	uint32_t gpio_dev_num;
	struct gpio_dev *devs;
};

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static struct gpio_dev gpio_devs[GPIO_DEV_NUM] = {
    {
	//0x2500A000 uio_peri_gpio0
	.dev_node = "/dev/uio6",
	.size_node = "/sys/class/uio/uio6/maps/map0/size",
	.reg_offset = 0,
    },
    {
	//0x2500B000 uio_peri_gpio1
	.dev_node = "/dev/uio7",
	.size_node = "/sys/class/uio/uio7/maps/map0/size",
	.reg_offset = 0,
    },
    {
	//0x24063000 uio_cam_gpio0
	.dev_node = "/dev/uio8",
	.size_node = "/sys/class/uio/uio8/maps/map0/size",
	.reg_offset = 0x5000,
    },
};
#else
static struct gpio_dev gpio_devs[GPIO_DEV_NUM] = {
    {
	//0x394f0000
	.dev_node = "/dev/uio6",
	.size_node = "/sys/class/uio/uio6/maps/map0/size",
	.reg_offset = 0,
    },
    {
	//0x39500000
	.dev_node = "/dev/uio7",
	.size_node = "/sys/class/uio/uio7/maps/map0/size",
	.reg_offset = 0,
    },
    {
	//0x370f5000
	.dev_node = "/dev/uio8",
	.size_node = "/sys/class/uio/uio8/maps/map0/size",
	.reg_offset = 0x5000,
    },
    {
	//0x360b0000
	.dev_node = "/dev/uio9",
	.size_node = "/sys/class/uio/uio9/maps/map0/size",
	.reg_offset = 0,
    },
};
#endif

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct gpio_uio_info gpio_info = {
    .gpio_dev_num = GPIO_DEV_NUM,
    .devs = gpio_devs,
};

static uint8_t is_gpio_module(uint16_t module_id)
{
	if (module_id < (uint16_t)ModuleId_Gpio0 && module_id > (uint16_t)ModuleId_Gpio0 + GPIO_DEV_NUM - 1U)
	{
		GPIO_STL_INFO("error module id %d\n", module_id);
		return 0;
	}
	return 1;
}

static int8_t gpio_module_to_ip(uint16_t module_id)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	return is_gpio_module(module_id) > 0 ? module_id - (uint16_t)ModuleId_Gpio0 : -1;
}

static unsigned int gpio_read_reg(unsigned int *reg)
{
	return (*(volatile unsigned int *)reg);
}

#if 0
static void gpio_write_reg(unsigned int *reg, unsigned int val)
{
	*(volatile unsigned int *)reg = val;
}
#endif

static int32_t gpio_check(struct user_stl_func *stl_info)
{
	if (NULL == stl_info)
	{
		GPIO_STL_INFO("null stl_info ptr \n")
		return -1;
	}
	if (0U == is_gpio_module(stl_info->module_id))
	{
		GPIO_STL_INFO("unknown module_id [%d]\n", stl_info->module_id);
		return -1;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (stl_info->fchm_info.fchm_id != GPIO_FCHM_ID)
	{
		GPIO_STL_INFO("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return -1;
	}
	return 0;
}

#ifndef __QNX__
static int gpio_get_size(const char *path)
{
	ssize_t ret;
	char uio_size_buf[48] = {0};
	int size_fd = open(path, O_RDONLY);
	if (size_fd < 0)
	{
		perror("gpio_get_size open");
		return size_fd;
	}
	ret = read(size_fd, uio_size_buf, sizeof(uio_size_buf));
	if (ret < 0)
	{
		perror("read uio_size_buf");
		close(size_fd);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		return ret;
	}
	close(size_fd);
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	return (int)strtoul(uio_size_buf, NULL, 0);
}

static void *gpio_mmap_address(const char *path, uint32_t size)
{
	void *access_address;
	int mem_fd = open(path, O_RDWR);
	// GPIO_STL_INFO("gpio_mmap_address uio dev: [%s] size [%#x] fd: [%d] \n", path, size, mem_fd);
	if (mem_fd < 0)
	{
		perror("gpio_mmap_address open");
		return NULL;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	access_address = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, mem_fd, 0);
	if (access_address == MAP_FAILED)
	{
		perror("gpio_mmap_address mmap");
		close(mem_fd);
		return NULL;
	}
	close(mem_fd);
	return access_address;
}
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t gpio_stl_init(struct user_stl_func *stl_info)
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int8_t index;
	uint16_t module_id;
	struct gpio_dev *dev;
	stl_info->private_data = (void *)&gpio_info;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct gpio_uio_info *gpiodevinfo = (struct gpio_uio_info *)stl_info->private_data;
	if (gpio_check(stl_info))
	{
		return -1;
	}
	module_id = stl_info->module_id;
	GPIO_STL_INFO("gpio module id %d load\n", module_id);
	index = gpio_module_to_ip(module_id);
	if (index < 0)
	{
		GPIO_STL_INFO("error module id %d\n", module_id);
		return -1;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	dev = gpiodevinfo->devs + index;

#ifndef __QNX__
	dev->uio_size = gpio_get_size(dev->size_node);
	if (dev->uio_size < 0)
	{
		return dev->uio_size;
	}
	hb_stl_uio_unlock(module_id);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	dev->access_address = gpio_mmap_address(dev->dev_node, dev->uio_size);
	if (dev->access_address == NULL)
	{
		hb_stl_uio_lock(module_id);
		return -1;
	}
#else
	dev->access_address = stl_info->access_addr;
	dev->uio_size = stl_info->access_size;
#endif
	hb_stl_uio_lock(module_id);
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t gpio_stl_deinit(struct user_stl_func *stl_info)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int8_t index;
	uint16_t module_id;
	struct gpio_dev *dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct gpio_uio_info *gpiodevinfo = (struct gpio_uio_info *)stl_info->private_data;
	if (gpio_check(stl_info))
	{
		return -1;
	}
	module_id = stl_info->module_id;
	index = gpio_module_to_ip(module_id);
	if (index < 0)
	{
		GPIO_STL_INFO("error module id %d\n", module_id);
		return -1;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	dev = gpiodevinfo->devs + index;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	ret = munmap(dev->access_address, dev->uio_size);
	if (ret < 0)
	{
		perror("open");
		return -1;
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t gpio_stl_handle(struct user_stl_func *stl_info)
{
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t gpio_stl_inject(struct user_stl_func *stl_info)
{
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t gpio_stl_selfcheck(struct user_stl_func *stl_info)
{
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t gpio_stl_clear(struct user_stl_func *stl_info)
{
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t gpio_stl_periodic_check(struct user_stl_func *stl_info)
{
	uint32_t *reg = NULL;
	uint16_t module_id;
	gpio_value value;
	struct gpio_dev *dev;
	struct gpio_polling_line *line;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct gpio_uio_info *gpiodevinfo = (struct gpio_uio_info *)stl_info->private_data;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int8_t index, i;

	if (gpio_check(stl_info))
	{
		return -3;
	}
	module_id = stl_info->module_id;
	//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
	// GPIO_STL_INFO("gpio_stl_periodic_check polling mod %d\n", module_id);
	index = gpio_module_to_ip(module_id);
	if (index < 0)
	{
		GPIO_STL_INFO("error module id %d\n", module_id);
		return -2;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	dev = gpiodevinfo->devs + index;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	reg = dev->access_address + dev->reg_offset + GPIO_VER_ID_CODE_REG;
	if (gpio_read_reg(reg) >> 16 != GPIO_VER_ID_CODE_HIGH)
	{
		return -1;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0, line = dev->lines; i < dev->gpio_polling_num; i++, line++)
	{
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		reg = dev->access_address + dev->reg_offset +GPIO_EXT_PORTA;
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
		value = (gpio_value)((gpio_read_reg(reg) >> line->pin_offset) & 0x1U);
		if (value != line->watch_value)
		{
			return -1;
		}
	}
	return 0;
}
