//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics.
 * All rights reserved.
 ***************************************************************************/

#ifndef UTILITY_DESERIAL_POC_DIAG_H_
#define UTILITY_DESERIAL_POC_DIAG_H_

#include <stdbool.h>

#include "./utility/hb_cam_utility.h"

#if defined CAMERA_FRAMEWORK_HBN && defined CAM_DIAG

#define POC_MAX_NUM       4u
#define POC_CHANNEL_NUM   4u

#define REG_MASK_ADDR     0x00
#define REG_CONFIG_ADDR   0x01
#define REG_ID_ADDR       0x02
#define REG_STAT1_ADDR    0x03
#define REG_STAT2_L_ADDR  0x04
#define REG_STAT2_H_ADDR  0x05
#define REG_ADC1_ADDR     0x06
#define REG_ADC2_ADDR     0x07
#define REG_ADC3_ADDR     0x08
#define REG_ADC4_ADDR     0x09

#define MPQ_REG_GLOBAL_STATE_REPORT 0x05
#define MPQ_REG_CHN_STATE_REPORT_I  0x06
#define MPQ_REG_CHN_STATE_REPORT_II 0x07

typedef struct {
    bool enabled;
    int32_t rx;
    int32_t poc_id;
    int32_t poc_int_gpio;
    int32_t bus_num;
    int32_t dev_addr;
    int32_t port_mask;
    int32_t pchn_mask[POC_CHANNEL_NUM];
} poc_diag_info_t;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Init POC diag module
 *
 * @param board_info Board info parsed by `hb_vin_init()`
 * @return POC diag init state. 0 on success or negative error code
 */
/* int32_t poc_diag_init(board_info_t *board_info); */
int32_t max_poc_diag_init(deserial_info_t *deserial_info);

int32_t mpq_poc_diag_init(deserial_info_t *deserial_info);

#ifdef __cplusplus
}
#endif

#endif // CAMERA_FRAMEWORK_HBN && CAM_DIAG

#endif  // UTILITY_DESERIAL_POC_DIAG_H_
