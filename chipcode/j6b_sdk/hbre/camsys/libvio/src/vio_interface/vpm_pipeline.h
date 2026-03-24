//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef J6_VIO_PIPELINE_H
#define J6_VIO_PIPELINE_H

#include "pym/pym.h"
#include "ynr/ynr.h"
#include "isp/isp.h"
#include "gdc/j6_gdc.h"
#include "vin/vin.h"
#include "utils/hb_utils.h"
#include "hbn_vpf_interface.h"
#include "vpf_inter_interface.h"
#include "vpf_cfg_parse.h"

/**
 * @struct vio_pipeline_json_s
 * @brief Define the descriptor of vio pipeline json
 * @NO{S09E06C01U}
 */
typedef struct vio_pipeline_json_s {
	cJSON *root; /**< json root */
	cJSON *pipeline[HB_VIO_PIPELINE_MAX]; /**< pipeline node */
} vio_pipeline_json_t;

/**
 * @struct pipeline_entity_json_s
 * @brief Define the descriptor of pipeline entity json node
 * @NO{S09E06C01U}
 */
typedef struct pipeline_entity_json_s {
	cJSON *bind; /**< bind relation node */
	cJSON *vin; /**< vin node */
	cJSON *isp; /**< isp node */
	cJSON *ynr; /**< ynr node */
	cJSON *pym; /**< pym node */
	cJSON *gdc; /**< gdc node */
} pipeline_entity_json_t;

/**
 * @struct pipeline_bind_s
 * @brief Define the descriptor of pipeline bind relation
 * @NO{S09E06C01U}
 */
typedef struct pipeline_bind_s {
	char src[HW_MAX_VNODE_NAME]; /**< source vnode */
	uint32_t src_out_chn; /**< source output channel */
	char dst[HW_MAX_VNODE_NAME]; /**< destination vnode */
	uint32_t dst_input_chn; /**< destination input channel */
} pipeline_bind_t;

/**
 * @enum pipeline_state_s
 * pipeline state  @NO{S09E06C01U}
 */
typedef enum pipeline_state_s {
	PIPELINE_STATE_CREATE = 0,
	PIPELINE_STATE_INIT,
	PIPELINE_STATE_PAUSE,
	PIPELINE_STATE_START,
	PIPELINE_STATE_STOP,
	PIPELINE_STATE_DEINIT,
	PIPELINE_STATE_INVALID,
} pipeline_state_e;

/**
 * @struct hb_vio_pipeline_s
 * @brief Define the struct of hb vio pipeline
 * @NO{S09E06C01U}
 */
typedef struct hb_vio_pipeline_s {
	uint32_t pipeline_id; /**< pipeline id */
	vin_entity_t *vin_entity; /**< pointer to vin entity struct */
	isp_entity_t *isp_entity; /**< pointer to isp entity struct */
	pym_entity_t *pym_entity; /**< pointer to pym entity struct */
	gdc_entity_t *gdc_entity; /**< pointer to gdc entity struct */
	ynr_entity_t *ynr_entity; /**< pointer to ynr entity struct */
	uint32_t enabled_msg_type; /**< enabled message type */
	pipeline_state_e pipe_state; /**< pipe state */
	pthread_mutex_t pipeline_lock; /**< pipeline lock control */
	hbn_vflow_handle_t vflow_fd; /**< vflow handle */
	pipeline_bind_t bind_ctrl[HBN_PIPELINE_BIND_MAX]; /**< pipeline bind control */
} hb_vio_pipeline_t;

extern hb_vio_pipeline_t *g_pipeline[HB_VIO_PIPELINE_MAX];

hb_vio_pipeline_t *vio_pipeline_create(uint32_t pipeline_id);
void vio_pipeline_destroy(hb_vio_pipeline_t *pipeline); //no need return value for check
int32_t vio_pipeline_init(hb_vio_pipeline_t *pipeline, const vflow_pipeline_json_t *vflow_pipeline_json);
int32_t vio_pipeline_deinit(const hb_vio_pipeline_t *pipeline);
int32_t vio_pipeline_start(const hb_vio_pipeline_t *pipeline);
int32_t vio_pipeline_stop(const hb_vio_pipeline_t *pipeline);
int32_t vio_pipeline_resume(const hb_vio_pipeline_t *pipeline);
int32_t vio_pipeline_pause(const hb_vio_pipeline_t *pipeline);
//int32_t vio_pipeline_setcb(const hb_vio_pipeline_t * pipeline,
//VIO_CALLBACK_TYPE_E type, data_cb cb);
int32_t vio_pipeline_get_data(const hb_vio_pipeline_t *vioPipeline, VIO_DATA_TYPE_E data_type, void *data);
int32_t vio_pipeline_get_data_cond(const hb_vio_pipeline_t *vioPipeline, VIO_DATA_TYPE_E data_type, void *data,
				   int32_t cond_time);
int32_t vio_pipeline_data_free(const hb_vio_pipeline_t *pipeline, const VIO_DATA_TYPE_E data_type,
			       const void *img_info);

int32_t vio_pipeline_pym_process(const hb_vio_pipeline_t *pipeline, const hb_vio_buffer_t *src_img_info);

//int32_t vio_pipeline_set_info(VIO_INFO_TYPE_E type,
//  hb_vio_pipeline_t * pipeline, const void *info);
int32_t vio_pipeline_get_info(VIO_INFO_TYPE_E type, hb_vio_pipeline_t *pipe_handle, void *info);

int32_t vio_pipeline_set_gdc_cfgbin(const hb_vio_pipeline_t *pipeline, const char *cfg_buf, uint64_t cfg_size);
int32_t vio_pipeline_gdc_process(const hb_vio_pipeline_t *pipeline, const gdc_config_t *user_gdc_cfg,
				 const hb_vio_buffer_t *src_img_info, hb_vio_buffer_t *dst_img_info, int32_t rotate,
				 int32_t adv_user);
int32_t vio_pipeline_run_raw(const hb_vio_pipeline_t *pipeline, const hb_vio_buffer_t *feedback_src, int32_t timeout);
int32_t vio_pipeline_gdc_buf_info_get(uint32_t pipeline_id, vcs_gdc_info_t *gdc_buf_info);
int32_t vio_pipeline_pym_buf_info_get(uint32_t pipeline_id, vcs_pym_info_t *pym_info);

#endif //J6_VIO_PIPELINE_H
