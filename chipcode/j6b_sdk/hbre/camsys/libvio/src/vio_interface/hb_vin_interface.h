//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef J6_HB_VIN_INTERFACE_H
#define J6_HB_VIN_INTERFACE_H

#include "hb_camera_data_info.h"
#include "hb_vin_data_info.h"

int32_t hb_vin_init(uint32_t cfg_index, const char *cfg_file);

int32_t hb_vin_deinit(uint32_t cfg_index);

int32_t hb_vin_start(uint32_t port);

int32_t hb_vin_stop(uint32_t port);

int32_t hb_vin_ipi_reset(uint32_t entry_num, uint32_t ipi_index, uint32_t enable);

int32_t hb_vin_get_fps(uint32_t port, uint32_t *fps);

int32_t hb_vin_i2c_read(uint32_t port, uint32_t reg_addr);

int32_t hb_vin_i2c_write(uint32_t port, uint32_t reg_addr, uint16_t value);

int32_t hb_vin_i2c_block_read(uint32_t port, uint32_t subdev, uint32_t reg_addr, char *buffer, uint32_t size);

int32_t hb_vin_i2c_block_write(uint32_t port, uint32_t subdev, uint32_t reg_addr, char *buffer, uint32_t size);

int32_t hb_vin_dynamic_switch_fps(uint32_t port, uint32_t fps);

int32_t hb_vin_parse_embed_data(uint32_t port, char *embed_raw, struct embed_data_info_s *embed_info);

int32_t hb_vin_reset(uint32_t port);

int32_t hb_vin_get_sns_info(uint32_t port, cam_parameter_t *sp, uint8_t type);

int32_t hb_vin_set_fps_ctrl(uint32_t port, uint32_t skip_frame, uint32_t in_fps, uint32_t out_fps);

int32_t hb_vin_set_lpwm_ctrl(uint32_t port, uint32_t lpwm_chn, lpwm_dynamic_t *lpwm_dynamic_attr);

int32_t hb_vin_get_stat_info(uint32_t port, struct vio_statinfo *statinfo);

int32_t hb_vin_get_status(uint32_t port, camera_staus_t *statinfo);

int32_t hb_vin_set_event_callback(uint32_t port, void (*event_callback)(cam_event_t *fault_info));

//---------------------------------------------------------
#endif // J6_HB_VIN_INTERFACE_H
