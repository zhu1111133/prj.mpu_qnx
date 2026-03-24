//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef J6_VIO_YNR_H_
#define J6_VIO_YNR_H_
#include "hb_vpm_buffer_mgr.h"
#include "hb_utils.h"
#include "hbn_ynr_cfg.h"

/**
 * @struct ynr_entity_s
 * @brief Define the descriptor of ynr entity .
 * @NO{S09E06C01U}
 */
typedef struct ynr_entity_s {
	uint32_t pipeline_id; /**< pipeline id  */
	hbn_vnode_handle_t ynr_vnode_fd; /**< ynr vnode fd*/
	ynr_info_t ynr_cfg;
} ynr_entity_t;

int32_t ynr_entity_init(ynr_entity_t *handle);
int32_t ynr_entity_deinit(ynr_entity_t *handle);
ynr_entity_t *ynr_entity_create(uint32_t pipeline_id);
void ynr_entity_destroy(ynr_entity_t *handle); //no need return value for check

#endif //J6_VIO_YNR_H_
