/**
 * @file: vio_node_api_os.h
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

#ifndef VIO_NODE_API_OS_H
#define VIO_NODE_API_OS_H

#ifdef __linux__
#include <linux/cdev.h>
#include <linux/delay.h>
#include <linux/sched.h>
#include <linux/reset.h>
#include <linux/clk.h>
#include <linux/clk-provider.h>
#include <linux/pm_runtime.h>
#include <linux/pm_domain.h>
#include <linux/platform_device.h>
#include <uapi/linux/sched/types.h>
#endif

#ifdef __QNX__
#include <stdint.h>
#include <stdbool.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include "qnx_cdev.h"
#endif

#define MAX_RESET_NUM 8

struct vio_reset {
	const char *name;
	void *rstc;   //struct reset_control
};

struct vio_hw_resource {
	struct device *dev;
	struct clk_bulk_data *clocks;

	s32 nclocks;
	struct vio_reset vreset[MAX_RESET_NUM];
	s32 nresets;
};


struct vpf_device_os {
	struct device dev;
#if defined(__linux__)
	struct cdev *vpf_cdev;
	struct module *owner;
#elif defined(__QNX__)
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct qnx_cdev cdev;
#endif
	u32 minor;
};

struct hobot_vpf_dev_os {
#if defined(__linux__)
	struct class *vpfclass;
	struct cdev vpf_cdev;
	struct device *dev;
#elif defined(__QNX__)
	struct qnx_cdev vpf_cdev;
#endif
	dev_t devno;
	/* debug sys */
	struct dentry *debug_root;
	struct dentry *debug_file_fmgr_stats;
	struct dentry *debug_file_vio_stats;
	struct dentry *debug_file_fps;
};

s32 vio_hw_resource_get_os(struct vio_hw_resource *vresource);
s32 vio_hw_resource_put_os(struct vio_hw_resource *vresource);
u64 vio_hw_get_clk_gate_os(u32 module_id, u32 hw_id, const char *name);
s32 vio_reset_control_os(u32 module_id, u32 hw_id, const char *name);

#endif
