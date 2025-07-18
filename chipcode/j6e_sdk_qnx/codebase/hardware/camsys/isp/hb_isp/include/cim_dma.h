/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __CIM_DMA_H__
#define __CIM_DMA_H__ /*PRQA S 0603*/

#include "acamera_aframe.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/*only cim_dma used, but logic pipeline_id range is [0, 31]*/
#define CIM_DMA_MAX_NUM ISP_SOC_SLOTS_MAX

#define FRAME_DATA_NUM_FRAME_CUR 6
#define FRAME_DATA_NUM_FRAME_MAX 8

typedef struct _remote_frame_t {
	uint32_t max_frames;
	uint32_t num_frames;
	aframe_t *frame[FRAME_DATA_NUM_FRAME_MAX];
} remote_frame_t;

typedef struct _remote_sensor_frame_data_t {
	remote_frame_t frames;
	int32_t cim_dma_channel;
} remote_sensor_frame_data_t;

typedef int32_t (*cim_dma_init_buffer_callback_func_t)(int32_t cim_dma_channel, remote_frame_t *frame);
typedef int32_t (*swap_cim_dma_isp_buffer_callback_func_t)(int32_t cim_dma_channel, aframe_t **filled_frame,
							   aframe_t *empty_frame);

typedef struct _cim_dma_callbacks_t {
	bool enable;
	int32_t cim_dma_channel;
	cim_dma_init_buffer_callback_func_t cim_dma_init_buffer;
	swap_cim_dma_isp_buffer_callback_func_t swap_cim_dma_isp_buffer;
} cim_dma_callbacks_t;

typedef struct isp_input_callback_s {
	int32_t (*isp_input_callback_isp_pipeline_id_get_attach)(uint32_t pipeline_id, uint32_t *p_hw_id,
								 uint32_t *p_ctx_id, uint32_t *p_isp_pipe);

	int32_t (*isp_input_callback_from_user_to_cim_dma_inter)(uint32_t pipeline_id, aframe_t **aframe);
	int32_t (*isp_input_callback_from_cim_dma_to_busy_inter)(uint32_t pipeline_id, aframe_t *aframe);
	int32_t (*input_frame_from_cim_dma_to_user_back_inter)(uint32_t pipeline_id, aframe_t *aframe);
	int32_t (*isp_get_current_pipeline_id_inter)(uint32_t *pipeline_id, struct frame_id_desc *frameid);
	int32_t (*isp_get_scoreboard_crc_mismatch)(uint32_t pipeline_id);
	int32_t (*isp_set_ipi_lost_fe_state_inter)(uint32_t pipeline_id);
} isp_input_callback_t;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
