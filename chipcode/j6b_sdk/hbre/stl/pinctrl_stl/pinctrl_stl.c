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
#include <sys/shm.h>

#include "logging.h"
#include "diag_lib.h"
#include "pinctrl_stl.h"

#ifndef pr_fmt
#define pr_fmt(fmt) fmt
#endif

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define PINCTRL_STL_INFO(fmt, ...)                             \
	do                                                     \
	{                                                      \
		pr_info(L_INFO "" pr_fmt(fmt), ##__VA_ARGS__); \
	} while (0);

/* bit ops */
#define BIT(nr) ((uint32_t)1 << (nr))
#define GENMASK(h, l) \
	(((~0UL) << (l)) & (~0UL >> ((sizeof(unsigned long) * 8) - 1 - (h))))

#define PINCTRL_FUSA_REG_OFFSET 0x200
#define PINCTRL_FUSA_REG_SIZE 0x40

#define PINCTRL_FUSA_PWD_OFFSET 0x0
#define PINCTRL_FUSA_CTRL_OFFSET 0x4
#define PINCTRL_FUSA_MASK_OFFSET 0x10
#define PINCTRL_FUSA_SET_OFFSET 0x20
#define PINCTRL_FUSA_STA_OFFSET 0x30

#define PINCTRL_FUSA_INJECTION_ENABLE_BIT_OFFSET 1
#define PINCTRL_FUSA_DECODER_ENABLE_BIT_OFFSET 0
#define PINCTRL_FUSA_INVERT_BIT_OFFSET 12

#define PINCTRL_FUSA_PASSWD_WRITE 0x95F2D303
#define PINCTRL_FUSA_PASSWD_READ 0x0badbeef

#define PINCTRL_PERI_FCHM_ID 5
#define PINCTRL_PERI_MUX_ERROR_CODE 75
#define PINCTRL_PERI_CFG_ERROR_CODE 76

#define PINCTRL_CAM_FCHM_ID 15
#define PINCTRL_CAM_MUX_ERROR_CODE 174
#define PINCTRL_CAM_CFG_ERROR_CODE 175

#define PINCTRL_VIDEO_FCHM_ID 2
#define PINCTRL_VIDEO_MUX_ERROR_CODE 33
#define PINCTRL_VIDEO_CFG_ERROR_CODE 32

// #define PINCTRL_MCU_ERROR_CODE 32
// #define PINCTRL_MCU_ERROR_CODE 33

#define PINCTRL_DEV_NUM 6

struct pinctrl_dev
{
	uint16_t module_id;
	const char *dev_node;
	const char *size_node;
	int uio_size;
	void *access_address;
	uint8_t err_code;
	uint8_t fchm_id;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint8_t index;
	uint32_t fusa_reg_offset;
	uint32_t reg_offset;
	uint8_t enable;
};

struct pinctrl_uio_info
{
	uint32_t pinctrl_dev_num;
	struct pinctrl_dev *devs;
};

static struct pinctrl_dev pinctrl_devs[PINCTRL_DEV_NUM] = {
    {
	// 0x39ff5000
	.dev_node = "/dev/uio10",
	.size_node = "/sys/class/uio/uio10/maps/map0/size",
	.err_code = PINCTRL_PERI_MUX_ERROR_CODE,
	.fchm_id = PINCTRL_PERI_FCHM_ID,
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	.module_id = ModuleId_Pinctrl0,
	.reg_offset = 0x5000,
	.fusa_reg_offset = 0x200,
	.enable = 1,
    },
    {
	// 0x39ff6000
	.dev_node = "/dev/uio10",
	.size_node = "/sys/class/uio/uio10/maps/map0/size",
	.err_code = PINCTRL_PERI_CFG_ERROR_CODE,
	.fchm_id = PINCTRL_PERI_FCHM_ID,
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	.module_id = ModuleId_Pinctrl1,
	.reg_offset = 0x6000,
	.fusa_reg_offset = 0x100,
	.enable = 1,
    },
    {
	// 0x370f3000
	.dev_node = "/dev/uio8",
	.size_node = "/sys/class/uio/uio8/maps/map0/size",
	.err_code = PINCTRL_CAM_MUX_ERROR_CODE,
	.fchm_id = PINCTRL_CAM_FCHM_ID,
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	.module_id = ModuleId_Pinctrl2,
	.reg_offset = 0x3000,
	.fusa_reg_offset = 0x100,
	.enable = 1,
    },
    {
	// 0x370f4000
	.dev_node = "/dev/uio8",
	.size_node = "/sys/class/uio/uio8/maps/map0/size",
	.err_code = PINCTRL_CAM_CFG_ERROR_CODE,
	.fchm_id = PINCTRL_CAM_FCHM_ID,
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	.module_id = ModuleId_Pinctrl3,
	.reg_offset = 0x4000,
	.fusa_reg_offset = 0x100,
	.enable = 1,
    },
    {
	// 0x360a0000
	.dev_node = "/dev/uio11",
	.size_node = "/sys/class/uio/uio11/maps/map0/size",
	.err_code = PINCTRL_VIDEO_CFG_ERROR_CODE,
	.fchm_id = PINCTRL_VIDEO_FCHM_ID,
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	.module_id = ModuleId_Pinctrl4,
	.reg_offset = 0x0,
	.fusa_reg_offset = 0x100,
	.enable = 1,
    },
    {
	// 0x36090000
	.dev_node = "/dev/uio10",
	.size_node = "/sys/class/uio/uio10/maps/map0/size",
	.err_code = PINCTRL_VIDEO_MUX_ERROR_CODE,
	.fchm_id = PINCTRL_VIDEO_FCHM_ID,
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	.module_id = ModuleId_Pinctrl5,
	.reg_offset = 0x0,
	.fusa_reg_offset = 0x100,
	.enable = 1,
    },
};

static struct pinctrl_uio_info pinctrl_info = {
    .pinctrl_dev_num = PINCTRL_DEV_NUM,
    .devs = pinctrl_devs,
};

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
static int8_t pinctrl_module_to_ip(uint16_t module_id)
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint16_t index = 0;
	switch (module_id)
	{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	case ModuleId_Pinctrl0:
		index = 0;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	case ModuleId_Pinctrl1:
		index = 1;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	case ModuleId_Pinctrl2:
		index = 2;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	case ModuleId_Pinctrl3:
		index = 3;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	case ModuleId_Pinctrl4:
		index = 4;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	case ModuleId_Pinctrl5:
		index = 5;
		break;
	default:
		index = 0;
		break;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	return index;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
uint8_t is_pinctrl_module_id(struct user_stl_func *stl_info)
{
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	uint16_t module_id = stl_info->module_id;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	// if (module_id < ModuleId_Pinctrl0 && module_id > ModuleId_Pinctrl0 + PINCTRL_DEV_NUM - 1)
	// {
	// 	return 0;
	// }
	return 1;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
uint8_t is_pinctrl_fchm_id(struct user_stl_func *stl_info)
{
	uint16_t i = 0;
	uint16_t module_id = stl_info->module_id;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	uint16_t fchm_id = stl_info->fchm_info.fchm_id;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < PINCTRL_DEV_NUM; i++)
	{
		if (pinctrl_devs[pinctrl_module_to_ip(module_id)].fchm_id == stl_info->fchm_info.fchm_id)
		{
			break;
		}
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (i < PINCTRL_DEV_NUM)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

static uint32_t pinctrl_read_reg(uint32_t *reg)
{
	return (*(volatile uint32_t *)reg);
}

#define DWAPB_STL_READBACK_RETRY_TIMES 3

static void pinctrl_readback_check(struct pinctrl_dev *dev, uint32_t *reg, uint32_t val)
{
	int i;
	for (i = 0; i < DWAPB_STL_READBACK_RETRY_TIMES; i++)
	{
		if (val != pinctrl_read_reg(reg))
			break;
	}
	if (i == DWAPB_STL_READBACK_RETRY_TIMES)
	{

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		(void)hb_send_software_event(dev->module_id, EventId_RBackErr, NCF_LEVEL, EventStaFail);
	}
}

static void pinctrl_write_reg(struct pinctrl_dev *dev, uint32_t *reg, uint32_t val)
{
	*(volatile uint32_t *)reg = val;
	// pinctrl_readback_check(dev, reg, val);
}

static void write_passwd_unlock(struct user_stl_func *stl_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	struct pinctrl_uio_info *pindevinfo = (struct pinctrl_uio_info *)stl_info->private_data;
	uint32_t *reg = NULL;
	struct pinctrl_dev *dev;
	uint16_t module_id = stl_info->module_id;
	dev = &pinctrl_info.devs[pinctrl_module_to_ip(module_id)];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	reg = dev->access_address + dev->reg_offset + dev->fusa_reg_offset + PINCTRL_FUSA_PWD_OFFSET;
	*(volatile uint32_t *)reg = PINCTRL_FUSA_PASSWD_WRITE;
}

static void write_passwd_lock(struct user_stl_func *stl_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	struct pinctrl_uio_info *pindevinfo = (struct pinctrl_uio_info *)stl_info->private_data;
	uint32_t *reg = NULL;
	struct pinctrl_dev *dev;
	uint16_t module_id = stl_info->module_id;
	dev = &pinctrl_info.devs[pinctrl_module_to_ip(module_id)];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	reg = dev->access_address + dev->reg_offset + dev->fusa_reg_offset + PINCTRL_FUSA_PWD_OFFSET;
	*(volatile uint32_t *)reg = 0;
}

static int32_t pinctrl_check(struct user_stl_func *stl_info)
{
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (NULL == stl_info)
	{
		PINCTRL_STL_INFO("null stl_info ptr \n")
		return -1;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (!is_pinctrl_module_id(stl_info))
	{
		PINCTRL_STL_INFO("unknown module_id [%d]\n", stl_info->module_id);
		return -1;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (!is_pinctrl_fchm_id(stl_info))
	{
		PINCTRL_STL_INFO("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return -1;
	}
	return 0;
}

static void pinctrl_send_event(uint16_t module_id, uint16_t condition, struct user_stl_func *stl_info)
{
	struct fchm_err ferr;
	ferr.fchm_id = stl_info->fchm_info.fchm_id;
	ferr.fchm_err_code = stl_info->fchm_info.fchm_err_code;
	ferr.fchm_fault_sequence = stl_info->fchm_info.fchm_fault_sequence;
	if (condition)
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		hb_send_hardware_event(module_id, EventId_ParityErr, NCF_LEVEL, EventStaSuccess, &ferr);
	}
	else
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		hb_send_hardware_event(module_id, EventId_ParityErr, NCF_LEVEL, EventStaFail, &ferr);
	}
}

static int pinctrl_get_size(const char *path)
{
	int ret;
	char uio_size_buf[48] = {0};
	int size_fd = open(path, O_RDONLY);
	// PINCTRL_STL_INFO("pinctrl_get_size node: [%s] fd: [%d]  \n", path, size_fd);
	if (size_fd < 0)
	{
		perror("pinctrl_get_size open");
		return size_fd;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	ret = read(size_fd, uio_size_buf, sizeof(uio_size_buf));
	if (ret < 0)
	{
		perror("read uio_size_buf");
		close(size_fd);
		return ret;
	}
	close(size_fd);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	return strtoul(uio_size_buf, NULL, 0);
}

static void *pinctrl_mmap_address(const char *path, uint32_t size)
{
	void *access_address;
	int mem_fd = open(path, O_RDWR);
	// PINCTRL_STL_INFO("pinctrl_mmap_address node: [%s] size [%#x] fd: [%d] \n", path, size, mem_fd);
	if (mem_fd < 0)
	{
		perror("pinctrl_mmap_address open");
		return NULL;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	access_address = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, mem_fd, 0);
	// PINCTRL_STL_INFO("mmap uio dev: [%p] errno %d\n", access_address, errno);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (access_address == MAP_FAILED)
	{
		perror("pinctrl_mmap_address mmap");
		close(mem_fd);
		return NULL;
	}
	close(mem_fd);
	return access_address;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t pinctrl_stl_init(struct user_stl_func *stl_info)
{
	uint16_t module_id;
	uint32_t *reg;
	struct pinctrl_dev *dev;
	stl_info->private_data = (void *)&pinctrl_info;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	struct pinctrl_uio_info *pindevinfo = (struct pinctrl_uio_info *)stl_info->private_data;
	// if (pinctrl_check(stl_info))
	// {
	// 	return -1;
	// }
	module_id = stl_info->module_id;

	// PINCTRL_STL_INFO("pinctrl module id %d getpagesize %d\n", module_id, getpagesize());
	dev = &pinctrl_info.devs[pinctrl_module_to_ip(module_id)];

	dev->uio_size = pinctrl_get_size(dev->size_node);
	if (dev->uio_size < 0)
	{
		return dev->uio_size;
	}
	hb_stl_uio_unlock(module_id);
	PINCTRL_STL_INFO("pinctrl uio size path %s: size %#x\n", dev->size_node, dev->uio_size);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	dev->access_address = pinctrl_mmap_address(dev->dev_node, dev->uio_size);
	if (dev->access_address == NULL)
	{
		hb_stl_uio_lock(module_id);
		PINCTRL_STL_INFO("pinctrl get access_address error %s: addr %p\n", dev->dev_node, dev->access_address);
		return -1;
	}
	PINCTRL_STL_INFO("pinctrl uio addr path %s: addr %p\n", dev->dev_node, dev->access_address);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	reg = dev->access_address + dev->reg_offset + dev->fusa_reg_offset + PINCTRL_FUSA_PWD_OFFSET;
	PINCTRL_STL_INFO("pinctrl uio read fusa passwd: %x\n", pinctrl_read_reg(reg));
	hb_stl_uio_lock(module_id);
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t pinctrl_stl_deinit(struct user_stl_func *stl_info)
{
	int32_t ret;
	uint16_t module_id;
	struct pinctrl_dev *dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	struct pinctrl_uio_info *pindevinfo = (struct pinctrl_uio_info *)stl_info->private_data;
	// if (pinctrl_check(stl_info))
	// {
	// 	return -1;
	// }
	module_id = stl_info->module_id;
	dev = &pinctrl_info.devs[pinctrl_module_to_ip(module_id)];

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
int32_t pinctrl_stl_handle(struct user_stl_func *stl_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	struct pinctrl_uio_info *pindevinfo = (struct pinctrl_uio_info *)stl_info->private_data;
	uint32_t *reg = NULL;
	uint16_t module_id;
	uint32_t status;
	struct pinctrl_dev *dev;
	if (pinctrl_check(stl_info))
	{
		return -1;
	}
	module_id = stl_info->module_id;

	dev = &pinctrl_info.devs[pinctrl_module_to_ip(module_id)];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	reg = dev->access_address + dev->reg_offset + dev->fusa_reg_offset + PINCTRL_FUSA_STA_OFFSET;
	write_passwd_unlock(stl_info);
	// check status
	status = pinctrl_read_reg(reg);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	pinctrl_send_event(module_id, status, stl_info);
	// clean status
	pinctrl_write_reg(dev, reg, 0x1);
	status = pinctrl_read_reg(reg);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	reg = dev->access_address + dev->reg_offset + dev->fusa_reg_offset + PINCTRL_FUSA_CTRL_OFFSET;
	pinctrl_write_reg(dev, reg, 0x0);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	pinctrl_send_event(module_id, !status, stl_info);
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t pinctrl_stl_inject(struct user_stl_func *stl_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	struct pinctrl_uio_info *pindevinfo = (struct pinctrl_uio_info *)stl_info->private_data;
	struct pinctrl_dev *dev;
	uint16_t module_id;
	uint32_t *reg;
	uint32_t value;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	uint32_t status;

	// if (pinctrl_check(stl_info))
	// {
	// 	return -1;
	// }
	PINCTRL_STL_INFO("pinctrl_stl_inject start\n");
	module_id = stl_info->module_id;
	dev = &pinctrl_info.devs[pinctrl_module_to_ip(module_id)];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	reg = dev->access_address + dev->reg_offset + dev->fusa_reg_offset + PINCTRL_FUSA_CTRL_OFFSET;

	write_passwd_unlock(stl_info);
	// batch injection
	value = pinctrl_read_reg(reg);
	PINCTRL_STL_INFO("pinctrl_stl_inject reg %p value 0x%x value to write 0x%x \n", reg, value, value | BIT(PINCTRL_FUSA_INVERT_BIT_OFFSET) | BIT(PINCTRL_FUSA_DECODER_ENABLE_BIT_OFFSET));
	pinctrl_write_reg(dev, reg, value | BIT(PINCTRL_FUSA_INVERT_BIT_OFFSET) | BIT(PINCTRL_FUSA_DECODER_ENABLE_BIT_OFFSET));
	// pinctrl_send_event(module_id, 1, stl_info);
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t pinctrl_stl_selfcheck(struct user_stl_func *stl_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	struct pinctrl_uio_info *pindevinfo = (struct pinctrl_uio_info *)stl_info->private_data;
	struct pinctrl_dev *dev;
	uint16_t module_id;
	uint32_t *reg;
	uint32_t value;
	PINCTRL_STL_INFO("pinctrl_stl_selfcheck start\n");
	module_id = stl_info->module_id;
	dev = &pinctrl_info.devs[pinctrl_module_to_ip(module_id)];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	reg = dev->access_address + dev->reg_offset + dev->fusa_reg_offset + PINCTRL_FUSA_CTRL_OFFSET;
	write_passwd_unlock(stl_info);
	// batch injection
	value = pinctrl_read_reg(reg);
	PINCTRL_STL_INFO("pinctrl_stl_selfcheck module_id %d reg %p value 0x%x value to write 0x%x \n", module_id, reg, value, value | BIT(PINCTRL_FUSA_INVERT_BIT_OFFSET) | BIT(PINCTRL_FUSA_DECODER_ENABLE_BIT_OFFSET));
	pinctrl_write_reg(dev, reg, value | BIT(PINCTRL_FUSA_INVERT_BIT_OFFSET) | BIT(PINCTRL_FUSA_DECODER_ENABLE_BIT_OFFSET));
	// pinctrl_send_event(module_id, 1, stl_info);
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t pinctrl_stl_clear(struct user_stl_func *stl_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	struct pinctrl_uio_info *pindevinfo = (struct pinctrl_uio_info *)stl_info->private_data;
	struct pinctrl_dev *dev;
	uint16_t module_id;
	uint32_t *reg;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	uint32_t status;
	// if (pinctrl_check(stl_info))
	// {
	// 	return -1;
	// }
	module_id = stl_info->module_id;
	dev = &pinctrl_info.devs[pinctrl_module_to_ip(module_id)];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	reg = dev->access_address + dev->reg_offset + dev->fusa_reg_offset + PINCTRL_FUSA_STA_OFFSET;
	write_passwd_unlock(stl_info);
	// clean status
	pinctrl_write_reg(dev, reg, 0x1);
	write_passwd_lock(stl_info);
	return 0;
}
