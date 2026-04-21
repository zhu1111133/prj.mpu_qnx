//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
 *
 * SPDX-License-Identifier: LicenseRef-HorizonRobotics-Proprietary
 */
#ifndef __GPIO_STL_H_
#define __GPIO_STL_H_

#include "diag_lib.h"

int32_t gpio_stl_init(struct user_stl_func *stl_info);
int32_t gpio_stl_handle(struct user_stl_func *stl_info);
int32_t gpio_stl_deinit(struct user_stl_func *stl_info);
int32_t gpio_stl_inject(struct user_stl_func *stl_info);
int32_t gpio_stl_selfcheck(struct user_stl_func *stl_info);
int32_t gpio_stl_clear(struct user_stl_func *stl_info);
int32_t gpio_stl_periodic_check(struct user_stl_func *stl_info);
#endif
