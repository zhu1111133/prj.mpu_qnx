/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file hb_ipcf_hal.cpp
 *
 * @NO{S17E09C01U}
 * @ASIL{B}
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <sys/ioctl.h>
#include <dirent.h>
#include <stdint.h>
#include <fcntl.h>
#include <getopt.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <osal_log_ctx.h>

#include <osal.h>
#include <of_fdt.h>
#include <regmap.h>
#include "regmap_lib.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define REGMAP_FILE "/dev/regmap" /**< regmap device file */

/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------- Function Prototypes -----------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------- Global variables  -----------------------------*/
/******************************************************************************/
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct regmap_config syscon_regmap_config = {
	.reg_bits = 32,
	.val_bits = 32,
	.reg_stride = 4,
};

/******************************************************************************/
/*---------------------------- Local variables  ------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------- Global Function -------------------------------*/
/******************************************************************************/
#if 0
int regmap_read(struct regmap *map, unsigned int reg, unsigned int *val)
{
	int32_t ret = 0;
	int fd = 0;
	struct regmap_ioc_ops ops = {0};

	if (!map) {
		regmap_err("regmap is NULL\n");
		return -EINVAL;
	}

	if (map->type == REGMAP_INIT_MMIO ||
	    map->type == REGMAP_INIT_MMIO_REG) {
		ret = regmap_read(map, reg, val);
		if (ret) {
			regmap_err("regmap_read err:%d\n", ret);
			return -EINVAL;
		}

		return ret;
	}

	fd = map->fd;
	if (fd <= 0) {
		regmap_err("fd is invalid: %d\n", fd);
		return -EINVAL;
	}

	memcpy(&ops.regmap_usr, map, sizeof(*map));
	ops.reg = reg;

	ret = ioctl(fd, REGMAP_IO_READ, &ops);
	if (ret) {
		regmap_err("ioctl read: %s\n", strerror(errno));
		close(fd);
		return ret;
	}

	*val = ops.val;

	return ret;
}

int regmap_write(struct regmap *map, unsigned int reg, unsigned int val)
{
	int32_t ret = 0;
	int fd = 0;
	struct regmap_ioc_ops ops = {0};

	if (!map) {
		regmap_err("regmap is NULL\n");
		return -EINVAL;
	}

	if (map->type == REGMAP_INIT_MMIO ||
	    map->type == REGMAP_INIT_MMIO_REG) {
		ret = regmap_write(map, reg, val);
		if (ret) {
			regmap_err("regmap_read err:%d\n", ret);
			return -EINVAL;
		}

		return ret;
	}

	fd = map->fd;
	if (fd <= 0) {
		regmap_err("fd is invalid: %d\n", fd);
		return -EINVAL;
	}

	memcpy(&ops.regmap_usr, map, sizeof(*map));
	ops.reg = reg;
	ops.val = val;

	ret = ioctl(fd, REGMAP_IO_WRITE, &ops);
	if (ret) {
		regmap_err("ioctl write: %s\n", strerror(errno));
		close(fd);
		return ret;
	}

	return ret;
}

int regmap_write_bits(struct regmap *map, unsigned int reg, unsigned int mask, unsigned int val)
{
	int32_t ret = 0;
	int fd = 0;
	struct regmap_ioc_ops ops = {0};

	if (!map) {
		regmap_err("regmap is NULL\n");
		return -EINVAL;
	}

	if (map->type == REGMAP_INIT_MMIO ||
	    map->type == REGMAP_INIT_MMIO_REG) {
		ret = regmap_write_bits(map, reg, mask, val);
		if (ret) {
			regmap_err("regmap_read err:%d\n", ret);
			return -EINVAL;
		}

		return ret;
	}

	fd = map->fd;
	if (fd <= 0) {
		regmap_err("fd is invalid: %d\n", fd);
		return -EINVAL;
	}

	memcpy(&ops.regmap_usr, map, sizeof(*map));
	ops.reg = reg;
	ops.mask = mask;
	ops.val = val;

	ret = ioctl(fd, REGMAP_IO_WRITEBITS, &ops);
	if (ret) {
		regmap_err("ioctl write bits: %s\n", strerror(errno));
		close(fd);
		return ret;
	}

	return ret;
}

int regmap_update_bits(struct regmap *map, unsigned int reg, unsigned int mask, unsigned int val)
{
	int32_t ret = 0;
	int fd = 0;
	struct regmap_ioc_ops ops = {0};

	if (!map) {
		regmap_err("regmap is NULL\n");
		return -EINVAL;
	}

	if (map->type == REGMAP_INIT_MMIO ||
	    map->type == REGMAP_INIT_MMIO_REG) {
		ret = regmap_update_bits(map, reg, mask, val);
		if (ret) {
			regmap_err("regmap_read err:%d\n", ret);
			return -EINVAL;
		}

		return ret;
	}

	fd = map->fd;
	if (fd <= 0) {
		regmap_err("fd is invalid: %d\n", fd);
		return -EINVAL;
	}

	memcpy(&ops.regmap_usr, map, sizeof(*map));
	ops.reg = reg;
	ops.mask = mask;
	ops.val = val;

	ret = ioctl(fd, REGMAP_IO_UPDATE, &ops);
	if (ret) {
		regmap_err("ioctl write: %s\n", strerror(errno));
		close(fd);
		return ret;
	}

	return ret;
}

void regmap_exit(struct regmap *map)
{
	int32_t ret = 0;
	int fd = 0;

	if (!map) {
		regmap_err("regmap is NULL\n");
		return;
	}

	if (map->type == REGMAP_INIT_MMIO ||
	    map->type == REGMAP_INIT_MMIO_REG) {
		regmap_exit(map);
		return;
	}

	fd = map->fd;
	if (fd <= 0) {
		regmap_err("fd is invalid: %d\n", fd);
		return;
	}

	ret = ioctl(fd, REGMAP_IO_RELEASE, map);
	if (ret) {
		regmap_err("ioctl init: %s\n", strerror(errno));
		close(fd);
		return;
	}

	close(fd);
	osal_free(map);
}
#endif

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief regmap init
 *
 * @param[in] init_info: regmap init information.
 *
 * @return the structure of regmap, return NULL when failure
 *
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct regmap* _regmap_init(struct regmap_ioc_init *init_info)
{
	int32_t ret = 0;
	int32_t fd = 0;
	struct regmap *regmap_new = NULL;

	if (init_info == NULL) {
		regmap_err("init_info is NULL\n");
		return NULL;
	}

	fd = open(REGMAP_FILE, O_RDWR);
	if (fd < 0) {
		regmap_err("Open device failed, %s\n", strerror(errno));
		return NULL;
	}

	ret = ioctl(fd, REGMAP_IO_INIT, init_info);
	if (ret) {
		regmap_err("ioctl init: %s\n", strerror(errno));
		close(fd);
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	regmap_new = osal_calloc(1, sizeof(struct regmap));
	if (regmap_new == NULL) {
		regmap_err("Can not alloc memory: %s\n", strerror(errno));
		close(fd);
		return NULL;
	}

	regmap_new->fd = fd;
	regmap_new->drv_map_addr = init_info->regmap_usr.drv_map_addr;
	regmap_dbg("regmap init: drv_map_addr:0x%x\n", regmap_new->drv_map_addr);

	return regmap_new;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
struct regmap *syscon_ipc_node_to_regmap(struct device_node *np, uint32_t idx)
{
	struct regmap_ioc_init init_info = {0};
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct regmap *regmap = NULL;

	if (np == NULL) {
		regmap_err("np is NULL!\n");
		return NULL;
	}

	init_info.type = REGMAP_INIT_IPC;
	init_info.dts_index = (int)idx;
	init_info.node_id = np->index;

	regmap = _regmap_init(&init_info);
	if (regmap == NULL) {
		regmap_err("regmap init error!\n");
		return NULL;
	}

	regmap->ops_type = (int)REGMAP_OPS_TYPE_IOCTL;

	return regmap;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
struct regmap *syscon_tee_node_to_regmap(struct device_node *np)
{
	struct regmap_ioc_init init_info = {0};
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct regmap *regmap = NULL;

	if (np == NULL) {
		regmap_err("np is NULL!\n");
		return NULL;
	}

	init_info.type = REGMAP_INIT_TEE;
	init_info.node_id = np->index;

	regmap = _regmap_init(&init_info);
	if (regmap == NULL) {
		regmap_err("regmap init error!\n");
		return NULL;
	}

	regmap->ops_type = (int)REGMAP_OPS_TYPE_IOCTL;

	return regmap;
}

#if 0
struct regmap *regmap_init_mmio(uint64_t regs, uint64_t size, const struct regmap_config *config)
{
	struct regmap_ioc_init init_info = {0};
	struct regmap *regmap = NULL;

	init_info.type = REGMAP_INIT_MMIO_REG;
	init_info.reg_base = regs;
	init_info.reg_size = size;
	memcpy(&init_info.regmap_conf_usr, config, sizeof(struct regmap_config));

	regmap = _regmap_init(&init_info);

	if (!regmap) {
		regmap_err("regmap init error!\n");
	}

	return regmap;
}

struct regmap *syscon_node_to_regmap(struct device_node *np)
{
	struct regmap_ioc_init init_info = {0};
	struct regmap *regmap = NULL;

	if (!np) {
		regmap_err("np is NULL!\n");
		return NULL;
	}

	init_info.type = REGMAP_INIT_MMIO;
	init_info.dts_index = idx;

	regmap = _regmap_init(&init_info);

	if (!regmap) {
		regmap_err("regmap init error!\n");
	}

	return regmap;
}
#else
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
struct regmap *syscon_node_to_regmap(struct device_node *dev_node)
{
	struct regmap_config syscon_config = syscon_regmap_config;
	struct resource res;
	uint64_t reg_addr = 0;
	uint64_t reg_size = 0;
	void *reg_base = NULL;
	struct device *dev = NULL;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct regmap *regmap = NULL;

	regmap_dbg("dev_node:%s\n", dev_node->full_name);

	if (of_address_to_resource(dev_node, 0, &res)) {
		osal_pr_err("Can not get resource, name:%s\n", dev_node->full_name);
		return NULL;
	}

	reg_addr = res.start;
	reg_size = res.end - res.start + 1UL;

	regmap_dbg("regmap mmio name:%s reg_addr:0x%lx, reg_size:0x%lx\n", 
					dev_node->name, reg_addr, reg_size);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	dev = osal_calloc(1, sizeof(*dev));
	if (dev == NULL) {
		regmap_err("No memory left!\n");
		return NULL;
	}

	reg_base = osal_iomap(reg_addr, reg_size);
	if (reg_base == NULL) {
		regmap_err("osal_iomap error!\n");
		osal_free(dev);
		return NULL;
	}

	syscon_config.max_register = (unsigned int)reg_size - 4U;
	syscon_config.name = "regmap_mmio";

	regmap = regmap_init_mmio(dev, reg_base, &syscon_config);
	if (regmap == NULL) {
		regmap_err("regmap_init_mmio error\n");
		osal_free(dev);
		return NULL;
	}

	regmap->ops_type = (int)REGMAP_OPS_TYPE_NATIVE;

	regmap_dbg("regmap addr:0x%x\n", regmap);

	return regmap;
}
#endif
