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
 * @file hobot_mipi_dev_ops.h
 *
 * @NO{S10E03C01}
 * @ASIL{B}
 */

#ifndef __HOBOT_MIPI_DEV_OPS_H__
#define __HOBOT_MIPI_DEV_OPS_H__/* PRQA S 0603 */ /* header file macro */

#ifdef __linux__
#include <linux/types.h>
#endif

#include "hobot_mipi_osal.h"
#include "vio_node_api.h"

/* mipi dev user struct */
struct mipi_dev_user_s {
	osal_mutex_t      open_mutex;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],   ## violation reason SYSSW_V_5.7_01
	osal_mutex_t      mutex;
	uint32_t          open_cnt;
	uint32_t          init_cnt;
	uint32_t          start_cnt;
};

/**
 * @struct mipi_mdev_s
 * mipi csi device operation struct
 * @NO{S10E03C01}
 */
struct mipi_mdev_s {
	int32_t port;
	struct os_dev               osdev;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],   ## violation reason SYSSW_V_5.7_01
	struct mipi_dev_user_s      user;
};

/**
 * @def MDEV_COP_MODULE
 * the module id of mipi dev drivers ops to used
 */
#define MDEV_COP_MODULE		VIN_MODULE

/**
 * @def MDEV_COPT_CSI
 * the type id of mipi dev drivers ops for csi to used
 */
#define MDEV_COPT_CSI		COPS_7

/**
 * @struct mdev_csi_ops_s
 * mipi dev device for csi opration fucntions
 * @NO{S10E01C02}
 */
struct mdev_csi_ops_s {
	int32_t (*mdev_get)(int32_t port, struct mipi_mdev_s **);
	int32_t (*init)(struct mipi_mdev_s *mdev, struct mipi_dev_cfg_s *cfg);
	int32_t (*start)(struct mipi_mdev_s *mdev);
	int32_t (*stop)(struct mipi_mdev_s *mdev);
	int32_t (*deinit)(struct mipi_mdev_s *mdev);
	int32_t (*open)(struct mipi_mdev_s *mdev);
	int32_t (*close)(struct mipi_mdev_s *mdev);
	void *reserved_func[4];
	int32_t end_magic;
};

#define MDEV_CSI_OPS_END_MAGIC			(0x266d6476)
#define MDEV_CSI_OPS_CHECK(p)			(((p) != NULL) && ((p)->end_magic == MDEV_CSI_OPS_END_MAGIC))
#define MDEV_CSI_OPS_CHECK_STRICT(p)		(MDEV_CSI_OPS_CHECK(p) && ((p)->reserved_func[0] == NULL))

#endif //__HOBOT_MIPI_DEV_OPS_H__
