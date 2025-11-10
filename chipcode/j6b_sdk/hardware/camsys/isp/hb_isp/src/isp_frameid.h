/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __ISP_FRAMEID_H__
#define __ISP_FRAMEID_H__ /*PRQA S 0603*/

#include "isp.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

extern int32_t isp_put_clear_input_list(isp_ctx_t *p_isp_ctx);
extern int32_t isp_frameid_init(uint32_t hw_id, uint32_t isp_pipe);
extern int32_t isp_frameid_deinit(uint32_t hw_id, uint32_t isp_pipe);
extern void isp_fs_get_frame_id(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, struct frame_id_desc *frameid,
				const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS]);
extern int32_t isp_update_frameid_via_cimdma_buffer_done(uint32_t flow_id, isp_ctx_t *p_isp_ctx,
							 struct vio_frame *vframe, struct frame_id_desc *frame_id);
extern int32_t isp_update_frameid_via_frame_start(uint32_t hw_id, isp_ctx_t *p_isp_ctx,
						  acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr,
						  const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS]);
extern void isp_update_frameid_via_cim_frame_start(uint32_t hw_id, uint32_t isp_pipe, isp_ctx_t *p_isp_ctx,
						   struct frame_id_desc *frame_id);
extern void isp_release_frameid_on_isp_mcfe_start(uint32_t hw_id, uint32_t slot_id, isp_ctx_t *p_isp_ctx);
extern void isp_get_frameid_on_mcbe_start(uint32_t hw_id, uint32_t slot_id, isp_ctx_t *p_isp_ctx,
					  struct frame_id_desc *frameid);
extern void isp_set_frameid_to_output_frame(uint32_t hw_id, uint32_t slot_id, isp_ctx_t *p_isp_ctx,
					    struct vio_frame *vframe);
extern int32_t isp_get_stats_done_timestamps(uint32_t hw_id, uint32_t slot_id, uint64_t *timestamps, uint32_t *frameid);
extern void isp_update_frameid_via_be_end(uint32_t flow_id, uint32_t hw_id, uint32_t slot_id, isp_ctx_t *p_isp_ctx);

extern int32_t isp_get_frame_id_on_mcfe_end(isp_ctx_t *p_isp_ctx,
		acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, struct frame_id_desc *frameid, const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS]);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
