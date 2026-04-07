//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file mon.h
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#ifndef DIAG_MON_MON_H_
#define DIAG_MON_MON_H_

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/time.h>
#include "cam_diag.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MON_TH_NAME_LEN		15U
#define MON_SYSFS_GPIO_DIR	"/sys/class/gpio"
#define MON_GPIO_TH		"cam_gpio"
#define MON_GPIO_SUB_TH		"cam_gpio_sub"
#define MON_EGPIO_SUB_TH	"cam_egpio_sub"
#define MON_EGPIO_TH		"cam_egpio"
#define MON_I2C_TH		"cam_i2c"

#define MON_GPIO_MAX		128U
#ifdef RLC_SERDES_SUPPORT
#define MON_WAIT_TIME_US	1500U*1000U
#else
#define MON_WAIT_TIME_US	2500U*1000U
#endif
#define REG_ADDR_LEN(type) ((type) == REG8_VAL8 ? 8 : 16)
#define REG_DATA_LEN(type) ((type) == REG16_VAL16 ? 2 : 1)
#define DIAG_REG_ADDR_LEN(type) ((DIAG_REGLEN(type)) == REG8_VAL8 ? 8 : 16)
#define DIAG_REG_DATA_LEN(type) ((DIAG_REGLEN(type)) == REG16_VAL16 ? 2 : 1)

uint32_t mon_node_is_invalid(diag_node_info_t *dnode, uint32_t init, uint32_t start);
int32_t mon_node_fault_judging(diag_node_info_t *node);
void mon_report_status_changed(cam_report_s *report, diag_node_info_t *dnode, int32_t status);
void mon_handle_diag_sub_list(cam_report_s *report, diag_node_info_t *sub_list, uint32_t init, uint32_t start,
                                int32_t cflag);
int32_t mon_gpio_soft_filter(int cur_gpio, diag_node_info_t *tmp);
void *mon_sub_list_thread(void *mon);
void mon_pre_read_dnode(diag_node_info_t *dnode);
void mon_pre_read_gpio_sublist(struct cam_diag_mon *mon_gpio);

int32_t mon_open_gpio_file(int32_t gpio_id, int32_t gpio_type);
void mon_close_gpio_file(uint32_t gpio_id, int32_t gpio_fd);

#ifdef __cplusplus
}
#endif
#endif  // DIAG_MON_MON_H_
