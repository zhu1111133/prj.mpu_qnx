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
 * @file hobot_vin_vcon_os.h
 *
 * @NO{}
 * @ASIL{B}
 */

#ifndef __HOBOT_VIN_VCON_OS_H__
#define __HOBOT_VIN_VCON_OS_H__

#include "osal.h"

typedef struct vin_vcon_os_dev {
#if defined __linux__
	dev_t                  devno;
	struct platform_device *pdev;
#elif defined __QNX__
	dev_t                  devno;
	struct platform_device *pdev;
#endif
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} os_dev_t;


struct vcon_device_s;

void vcon_device_get_devnum(struct vcon_device_s *vcon, uint32_t index);
uint32_t hobot_vin_vcon_of_read_array(struct vcon_device_s *vcon, const char *name,
		int32_t *pvals, uint32_t num, int32_t dft, uint32_t valid);

extern int32_t vcon_sub_dummy_return(void);
extern int32_t* vcon_attr_show_return(void);

#endif // __HOBOT_VIN_VCON_OS_H__
