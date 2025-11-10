/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __AE5B_STATISTICS_H__
#define __AE5B_STATISTICS_H__
#include "isp.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

extern int32_t ae5bin_put_free_node(isp_ctx_t *p_isp_ctx, isp_stat_node_t *isp_stat_node);
extern isp_stat_node_t *ae5bin_get_busy_node(isp_ctx_t *p_isp_ctx);
extern int32_t ae5bin_put_user_node(isp_ctx_t *p_isp_ctx, isp_stat_node_t *isp_stat_node);
int32_t ae5bin_put_stat(uint32_t hw_id, uint32_t slot_id, void const *ae5bin_buffer);
extern int32_t ae5bin_stat_buf_init(uint32_t hw_id, uint32_t slot_id);
extern int32_t ae5bin_stat_buf_deinit(uint32_t hw_id, uint32_t slot_id);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
