//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef J5_VIO_PYM_PYM_H_
#define J5_VIO_PYM_PYM_H_

#include "hb_mem_mgr.h"
#include "hbn_pym_cfg.h"
#include "hb_vpm_buffer_mgr.h"
#include "hb_utils.h"

#define PYM_NV_INPUT_PLANE 2u /**< pym input plane count  @NO{S09E06C01U} */

/**
 * @struct vcs_pym_info_s
 * @brief Define the descriptor of vio service pym information
 * @NO{S09E06C01U}
 */
typedef struct vcs_pym_info_s {
	int32_t pym_mode; /**< pym mode */
	int32_t buf_num; /**< pym output buffer number */
	int32_t fb_buf_num; /**< pym feedback buffer number */
	uint32_t planecount; /**< pym plane count */
	int32_t pym_ds_en; /**< pym ds layer enable flag */
	hb_mem_graphic_buf_t pym_ds_out[HB_VIO_PYM_BUFF_MAX_NUM][HB_VIO_PYM_DS_LAYER]; /**< pym ds layer paddr */
	hb_mem_graphic_buf_t fb_pym_paddr[HB_VIO_PYM_FB_BUFF_MAX_NUM]; /**< pym feedback base paddr */
} vcs_pym_info_t;

/**
 * @struct pym_entity_s
 * @brief Define the descriptor of pym entity
 * @NO{S09E06C01U}
 */
typedef struct pym_entity_s {
	uint32_t pipeline_id; /**< pipeline id */
	uint32_t hw_id; /**< pym hw id */
	hbn_vnode_handle_t pym_vnode_fd; /**< pym vnode fd */
	pym_cfg_t pym_cfg; /**< pym config struct */
	buffer_mgr_t *fb_src_mgr; /**< pym input buffer manager */
	pthread_mutex_t mutex; /**< pym entity mutex */
	uint32_t pipe_state; /**< pipe state */
	uint32_t usr_got_num; /**< user got buffer count */
} pym_entity_t;

pym_entity_t *pym_entity_create(uint32_t pipeline_id);
void pym_entity_destroy(pym_entity_t *pym_handle); //no need return value for check
int32_t pym_entity_init(pym_entity_t *handle);
int32_t pym_entity_deinit(pym_entity_t *handle);
int32_t pym_entity_get_buf(pym_entity_t *handle, VIO_DATA_TYPE_E data_type, void *data);
int32_t pym_entity_get_buf_cond(pym_entity_t *handle, VIO_DATA_TYPE_E data_type, void *data, int32_t cond_time);

int32_t pym_entity_put_buf(pym_entity_t *handle, VIO_DATA_TYPE_E data_type, const void *data);
int32_t pym_process_wrapper(const pym_entity_t *handle, const hb_vio_buffer_t *src_buf);
int32_t pym_get_img_size(const pym_entity_t *pym_handle, chn_img_info_t *pym_img_info);
int32_t pym_buf_info_attach(const pym_entity_t *pym_handle, vcs_pym_info_t *pym_buf_info);
int32_t pym_entity_parser_config(const void *root, pym_cfg_t *p_ctrl);

#endif //J5_VIO_PYM_PYM_H_
