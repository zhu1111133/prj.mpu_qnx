/**
 * @file: hobot_dev_vin_node_os.h
 * @
 * @NO{}
 * @ASIL{B}
 * @Copyright (c) 2024 by horizon, All Rights Reserved.
 */

#ifndef HOBOT_DEV_VIN_NODE_OS_H
#define HOBOT_DEV_VIN_NODE_OS_H

#ifdef __linux__
#include <linux/cdev.h>
#include <linux/interrupt.h>
#endif

#include "osal.h"

struct hobot_vin_dev_os {
	/**
	  * @var hobot_vin_dev::*pdev
	  * pointers to platform device drivers.
	  * range:N/A; default: N/A
	  */
	struct platform_device *pdev;
};

struct vpf_device;
struct j6_vin_node_dev;

void vin_device_node_init_iommu_osdev(struct vpf_device *vps_device, struct j6_vin_node_dev *vin_node_dev);
struct class* vin_device_node_get_class(struct vpf_device *vps_device);
#endif

