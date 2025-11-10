/**
 * @file: hobot_vpf_manager.h
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef HOBOT_VPF_MANAGER_H
#define HOBOT_VPF_MANAGER_H

#include "vio_node_api.h"
#include "vio_chain_api.h"

/**
 * @def MAX_DEVICE
 * maximum vpf device used to register device node;
 */
#define MAXIMUM_DEVICE  128u
#define MINOR_BITS	32u
/**
 * @def MINOR_NUM
 * minor array length;
 */
#define MINOR_NUM (MAXIMUM_DEVICE / MINOR_BITS)

#define VPF_COPS_NUM COPS_NUM

/**
 * @struct hobot_vpf_dev
 * @brief Define the descriptor of vpf driver device.
 * @NO{S09E05C01}
 */
struct hobot_vpf_dev {
	/**
	 * @var hobot_vpf_dev::*vstl
	 * vio stl pointer.
	 * range:N/A; default: N/A
	 */
	struct vio_stl *vstl;
	/**
	 * @var hobot_vpf_dev::osdev
	 * os device abstraction.
	 * range:N/A; default: N/A
	 */
	struct hobot_vpf_dev_os osdev;
	struct vio_hw_resource *vresource[MODULE_NUM][MAX_HW_ID];

	unsigned long state;

	u32 minor[MINOR_NUM];	/* minor id. 128 columns. */
	struct vpf_device *vdevice[MAXIMUM_DEVICE];
	struct vio_core vcore;
	struct vpf_device vflow_dev;
	osal_atomic_t open_cnt;
	osal_mutex_t mlock;
	u32 stat_flow_id;
	u64 flowid_mask;
	struct vio_callback_ops vio_cops[MODULE_NUM][VPF_COPS_NUM];
	struct vio_callback_ops sys_cops[VPF_COPS_NUM];
};

struct hobot_vpf_dev *vpf_get_drvdata(void);
s32 vpf_get_debug_en(void);
#if defined(__linux__)
s32 hobot_vpf_manager_probe(void);
void hobot_vpf_manager_remove(void);
#endif
#endif
