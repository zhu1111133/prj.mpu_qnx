/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __BUF_INFO_CONVERT__
#define __BUF_INFO_CONVERT__

#include "vio_full_link_sample.h"
#include "hb_vpm_data_info.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HBPLAYER_TEST_CFG_PATH "/app/bin/vps/vpm/cfg/vio_tool_cfg/vio_tool_server_lite.json"

#define HBPLAYER_ISP_DATA_ENABLE 1

int pym_img_hbplayer_show(void *event, const pym_buffer_v3_t *pym_buf, PYM_LAYER_TYPE enable_layer);
int normal_img_hbplayer_show(void *event, const hb_vio_buffer_t *normal_buf);
int pym_layer_img_info_attach(const pym_buffer_v3_t *pym_buf, PYM_LAYER_TYPE enable_layer, address_info_t *info);
int get_img_info_from_pym(PYM_LAYER_TYPE pym_layer, const pym_buffer_v3_t *pym_data, hb_vio_buffer_t *data);

#ifdef __cplusplus
}
#endif

#endif
