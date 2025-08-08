/**
 * @file: chip_module_interface.h
 * @
 * @NO{S09E05C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#ifndef _VIO_CHIP_MODULE_H_
#define _VIO_CHIP_MODULE_H_

#include "hbn_vpf_interface.h"
#include "vpf_inter_data_info.h"

extern uint32_t vpf_get_support_list(hb_vnode_type **list);
extern uint32_t vpf_get_module_list(vnode_module_t **module_list);
extern int32_t vnode_type_cov_module_id(hb_vnode_type vnode_type);
extern vnode_module_t *vnode_find_module(hb_vnode_type vnode_type);
extern hobot_status codec_vnode_get_channel_idx_jx(hbn_vnode_handle_t vnode_fd,
    int32_t encoder, int32_t *channel_idx);

#endif