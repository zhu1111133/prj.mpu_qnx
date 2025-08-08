/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __PIX_CONSISTENCY_H__
#define __PIX_CONSISTENCY_H__ /*PRQA S 0603*/
#include "isp.h"

#ifdef ISP_PIXEL_CONS
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

extern int32_t pixel_consistency_put(uint32_t hw_id, uint32_t slot_id, void const *pixel_consistency_buffer);
extern int32_t pixel_consistency_get(isp_ctx_t *p_isp_ctx, isp_pixel_consistency_time_t *pixel_consistency_time);
extern int32_t pixel_consistency_release(isp_ctx_t *p_isp_ctx, isp_stat_info_t *stat_info);
extern int32_t pixel_consistency_init(uint32_t hw_id, uint32_t slot_id);
extern int32_t pixel_consistency_deinit(uint32_t hw_id, uint32_t slot_id);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
#endif
