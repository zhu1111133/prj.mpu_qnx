//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef J5_VIO_ISP_ISP_H_
#define J5_VIO_ISP_ISP_H_

//#include "hb_comm_isp.h"
#include "hb_vpm_buffer_mgr.h"
#include "hbn_isp_cfg.h"
#include "hb_utils.h"

/**
 * @struct isp_entity_s
 * @brief Define the descriptor of isp entity .
 * @NO{S09E06C01U}
 */
typedef struct isp_entity_s {
	uint32_t pipeline_id; /**< pipeline id  */
	hbn_vnode_handle_t isp_vnode_fd; /**< isp vnode fd*/
	isp_cfg_t isp_cfg; /**< isp config struct*/
	buffer_mgr_t *fb_src_mgr; /**< isp input feedback buffer manager struct pointer */
	pthread_mutex_t mutex; /**< entity mutex */
	uint32_t usr_got_num; /**< user got buffer count */
} isp_entity_t;

isp_entity_t *isp_entity_create(uint32_t pipeline_id);
void isp_entity_destroy(isp_entity_t *handle); //no need return value for check
int32_t isp_entity_init(isp_entity_t *handle);
int32_t isp_entity_deinit(isp_entity_t *handle);
int32_t isp_entity_parser_config(const cJSON *root, isp_cfg_t *cfg);
int32_t isp_entity_put_buf(isp_entity_t *handle, const hb_vio_buffer_t *buf);
int32_t isp_entity_get_buf_cond(isp_entity_t *handle, VIO_DATA_TYPE_E data_type, void *data, int32_t cond_time);
int32_t isp_entity_get_buf(isp_entity_t *handle, VIO_DATA_TYPE_E data_type, void *data);
int32_t isp_process_wrapper(const isp_entity_t *handle, const hb_vio_buffer_t *buf);
int32_t isp_get_img_size(const isp_entity_t *handle, chn_img_info_t *img_info);

#endif // J5_VIO_ISP_ISP_H_
