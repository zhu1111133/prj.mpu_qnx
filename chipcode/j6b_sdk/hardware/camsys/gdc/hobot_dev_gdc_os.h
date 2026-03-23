/**
 * @file: hobot_dev_gdc.h
 * @
 * @NO{S09E03C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#ifndef HOBOT_GDC_DEV_OS_H
#define HOBOT_GDC_DEV_OS_H

#ifdef __linux__
#include <linux/cdev.h>
#include <linux/delay.h>
#include <linux/slab.h>
#include <linux/platform_device.h>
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
#endif


#include "osal.h"

struct hobot_gdc_dev_os {
	/**
	  * @var hobot_gdc_dev_os::*pdev
	  * pointers to platform device drivers.
	  * range:N/A; default: N/A
	  */
	struct platform_device *pdev;
};

struct hobot_gdc_dev;
struct vpf_device;

void gdc_init_vps_osdev(struct vpf_device *vpf, struct hobot_gdc_dev *gdc);
int gdc_get_rst_en(void);
int gdc_get_default_color(void);

#endif
