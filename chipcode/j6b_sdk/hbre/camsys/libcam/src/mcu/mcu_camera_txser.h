//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef __MCU_CAMERA_TXSER_H__
#define __MCU_CAMERA_TXSER_H__

#include "camera_mod_txser_data.h"
#include "hb_camera_data_config.h"
#include "camsys_common_dev.h"

#define BIT(nr)                ((1u) << (nr))

int32_t camera_txser_ops_bind(txser_info_t *txs_if);

int32_t camera_txser_config_parse(txser_config_t *cfg, vcon_attr_t *vcon, txser_info_t *txs_if);

int32_t camera_txser_init(txser_info_t *txs_if);

int32_t camera_txser_deinit(txser_info_t *txs_if);

#endif // __MCU_CAMERA_TXSER_H__
