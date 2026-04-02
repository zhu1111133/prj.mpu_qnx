//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 ***************************************************************************/

#ifndef _VIO_CODEC_VNODE_H_
#define _VIO_CODEC_VNODE_H_

#include "vpf_inter_interface.h"
#include "hbn_vpf_interface.h"
#include "vpf_cfg_parse.h"

int32_t codec_vnode_open(vnode_entity_t *vnode);
int32_t codec_vnode_close(vnode_entity_t *vnode);
int32_t codec_vnode_get_channel_idx(
    hbn_vnode_handle_t vnode_fd, int32_t encoder, int32_t *channel_idx);
hbn_vnode_handle_t codec_vnode_cfg_init(void *root);
#endif // _VIO_CODEC_VNODE_H_
