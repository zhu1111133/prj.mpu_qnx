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
 * @file hobot_mipi_host_os.h
 *
 * @NO{S10E03C01}
 * @ASIL{B}
 */

#ifndef __HOBOT_MIPI_HOST_OS_H__
#define __HOBOT_MIPI_HOST_OS_H__

#include "hobot_mipi_csi.h"
#include "hobot_mipi_host.h"
#include "hobot_mipi_host_ops.h"

#ifdef __linux__

#include <linux/platform_device.h>
#include <linux/interrupt.h>
#include <linux/of.h>
#include <linux/types.h>
#ifdef CONFIG_PM_SLEEP
#include <linux/suspend.h>
#endif
#ifdef CONFIG_HOBOT_MIPI_HOST_SNRCLK
#include <linux/pinctrl/consumer.h>
#endif
#elif defined(__QNX__)
#include <sys/procmgr.h>
#include <hw/sysinfo.h>
#include <drvr/hwinfo.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#include <devctl.h>

#endif
struct mipi_sub_ops_s;
struct mipi_hdev_s;

int32_t hobot_mipi_host_setup(const struct mipi_sub_ops_s **rx_ops);
void hobot_mipi_host_probe_free(struct platform_device *pdev, struct mipi_hdev_s *hdev);
void hobot_mipi_host_probe_snrclk_init(struct platform_device *pdev, struct mipi_hdev_s *hdev);
int32_t hobot_mipi_host_probe_irq_init(struct platform_device *pdev, struct mipi_hdev_s *hdev);
int32_t hobot_mipi_host_probe_iomem_init(struct platform_device *pdev, struct mipi_hdev_s *hdev);
int32_t hobot_mipi_host_probe_alloc_hdev(struct platform_device *pdev, struct mipi_hdev_s **phdev);
int32_t hobot_mipi_host_remove(struct platform_device *pdev);

#endif /* __HOBOT_MIPI_HOST_OS_H__ */
