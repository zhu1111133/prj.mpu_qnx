//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef VPS_PYM_EX_H_
#define VPS_PYM_EX_H_

#include "pym_cfg.h"

#define PYM_WORKING_CLK 650000000  // 650MHZ

int32_t pym_userbuff_to_src_image(hbn_vnode_image_t *dst_img, void *src_viry, void *src_viruv);
int32_t pym_userbuff_to_dst_image(hbn_vnode_image_group_t *dst_img, uint8_t ds_roi_en,
			void *ds_viry[HB_PYM_MAX_DS_NUM], void *ds_viruv[HB_PYM_MAX_DS_NUM]);
int32_t pym_buffer_addr_check(void *inputBufferY, void *inputBufferUv, pym_cfg_t *pym_cfg,
			void *outputBufferY[HB_PYM_MAX_DS_NUM], void *outputBufferUv[HB_PYM_MAX_DS_NUM]);
int32_t pym_init_process(hbn_vnode_handle_t handle, pym_cfg_t *pym_cfg);
int32_t pym_buffer_process(hbn_vnode_handle_t handle, void *inputBuffery, void *inputBufferuv, pym_cfg_t *pym_cfg,
							void *outputBuffery[HB_PYM_MAX_DS_NUM], void *outputBufferuv[HB_PYM_MAX_DS_NUM]);

int32_t pym_init_attr(pym_cfg_t *pym_cfg, pymAttr *pymAttr);

void pym_print_attr(pym_cfg_t *pym_cfg);

#endif //VPS_PYM_EX_H_
