/**
 * @file: hobot_dev_vin_node_os.c
 * @brief       vin node driver
 * @details     provide device driver os related functions
 * @date        2024-8-28
 * @version     v0.0.1
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S09E03C01}
 * @ASIL{B}
 */
#include "hobot_dev_vin_node.h"

void vin_device_node_init_iommu_osdev(struct vpf_device *vps_device, struct j6_vin_node_dev *vin_node_dev)
{
  vps_device->iommu_dev = &vin_node_dev->cim_dev->osdev.pdev->dev;
}

struct class* vin_device_node_get_class(struct vpf_device *vps_device)
{
#ifdef __linux__
    return vps_device->osdev.dev.class;
#endif
#ifdef __QNX__
    return NULL;
#endif
}