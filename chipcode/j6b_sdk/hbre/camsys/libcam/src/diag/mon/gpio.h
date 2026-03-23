//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file gpio.h
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#ifndef DIAG_MON_GPIO_H_
#define DIAG_MON_GPIO_H_

#include <stdbool.h>
#include <fcntl.h>
#include "diag/mon/mon.h"

#ifdef __cplusplus
extern "C" {
#endif

#define GPIO_EPOLL_TIMEOUT	200

void diag_gpioe_create(cam_diag_mon_s *gpioe);
void diag_gpioe_destroy(cam_diag_mon_s *gpioe);
int32_t diag_gpioe_init(cam_diag_mon_s *gpioe);
void diag_gpioe_deinit(cam_diag_mon_s *gpioe);

void diag_gpio_create(cam_diag_mon_s *gpio);
void diag_gpio_destroy(cam_diag_mon_s *gpio);
int32_t diag_gpio_init(cam_diag_mon_s *gpio);
void diag_gpio_deinit(cam_diag_mon_s *gpio);

#ifdef __cplusplus
}
#endif

#endif  // DIAG_MON_GPIO_H_
