/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

/**
 * @file hobot_mipi_dev.h
 *
 * @NO{S10E03C01}
 * @ASIL{B}
 */

#ifndef __HOBOT_MIPI_DEBUG_H__
#define __HOBOT_MIPI_DEBUG_H__
#define MIPI_CSI_DBG_IOC_MAX	(32)
#define MIPI_CSI_DBG_INT_MAX	(32)
typedef struct mipi_csidbg_call_s {
	uint32_t count_all;
	uint32_t error_all;
	uint32_t count;
	uint32_t error_id;
	uint32_t dmin_ns;
	uint32_t dmax_ns;
	uint64_t in_ns;
	uint64_t out_ns;
} mipi_csidbg_call_t;

typedef struct mipi_csidbg_dev_s {
	struct mipi_csidbg_call_s open;
	struct mipi_csidbg_call_s close;
	struct mipi_csidbg_call_s ioctl[MIPI_CSI_DBG_IOC_MAX];
	struct mipi_csidbg_call_s intcb[MIPI_CSI_DBG_INT_MAX];
	int32_t open_cnt;
	const char **calls_name;
} mipi_csidbg_dev_t;

typedef struct mipi_csidbg_s {
	struct mipi_csidbg_dev_s *rxs;
	struct mipi_csidbg_dev_s *txs;
	struct mipi_csidbg_dev_s *phy;
	uint32_t rx_num;
	uint32_t rx_mask;
	uint32_t tx_num;
	uint32_t tx_mask;
	struct class *csi_class;
	struct class *p_class;
	int32_t class_cnt;
} mipi_csidbg_t;
/**
 * @struct mipi_dpdev_s
 * mipi phy debug struct for char device
 * @NO{S10E03C01}
 */
typedef struct mipi_dpdev_s {
	struct os_dev      osdev;
	struct class      *p_class;
	const struct mipi_phy_ops_s *ops;
	const struct mipi_phy_dbg_ops_s *dops;
} mipi_dpdev_t;

/**
 * @struct mipi_dhdev_s
 * mipi host debug struct for char device
 * @NO{S10E03C01}
 */
typedef struct mipi_dhdev_s {
	uint32_t            port;
	struct os_dev      osdev;
	struct class      *p_class;
	const struct mipi_sub_ops_s *ops;
	const struct mipi_dbg_ops_s *dops;
} mipi_dhdev_t;
#endif /* __HOBOT_MIPI_DEBUG_H__ */
