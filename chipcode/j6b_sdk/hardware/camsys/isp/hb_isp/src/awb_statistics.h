/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __AWB_STATISTICS_H__
#define __AWB_STATISTICS_H__ /*PRQA S 0603*/
#include "isp.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

extern int32_t awb_put_stat(uint32_t hw_id, uint32_t isp_pipe, void const *awb_buffer);
extern int32_t awb_get_stat(isp_ctx_t *p_isp_ctx, isp_awb_time_statistics_t *awb_time_statistics);
extern int32_t awb_release_stat(isp_ctx_t *p_isp_ctx, isp_stat_info_t *stat_info);
extern int32_t awb_stat_buf_init(uint32_t hw_id, uint32_t isp_pipe);
extern int32_t awb_stat_buf_deinit(uint32_t hw_id, uint32_t isp_pipe);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
