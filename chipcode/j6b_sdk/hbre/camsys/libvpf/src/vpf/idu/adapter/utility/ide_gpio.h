//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef IDE_GPIO_H
#define IDE_GPIO_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

int32_t ide_gpio_export(uint32_t gpio);
int32_t ide_gpio_unexport(uint32_t gpio);
int32_t ide_gpio_set_dir(uint32_t gpio, uint32_t out_flag);
int32_t ide_gpio_set_value(uint32_t gpio, uint32_t value);
int32_t ide_gpio_get_value(uint32_t gpio, uint32_t *value);
int32_t ide_gpio_set_edge(uint32_t gpio, char *edge);

#ifdef __cplusplus
}
#endif

#endif
