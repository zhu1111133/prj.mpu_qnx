/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_RECORDER_PARAMS_H
#define HB_MEDIA_RECORDER_PARAMS_H

#include "hb_media_recorder.h"
#include "media_recorder_task.h"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
	#define DEF_RECORDER_FRAME_BUF_CNT 5
	#define DEF_RECORDER_STREAM_BUF_CNT 5
	#define MR_DEFAULT_FRAME_RATE               30
	#define HB_VIO_GET_DATA "hb_vio_get_data"
	#define HB_VIO_FREE_IPUBUF "hb_vio_free_ipubuf"
	#define HB_VIO_FREE_PYMBUF "hb_vio_free_pymbuf"
	#define HB_VIO_GET_PARAM "hb_vio_get_param"

	hb_s32 mr_check_recorder_context(const media_recorder_context_t *
			context);
	hb_s32 mr_check_recorder_video_source(const mr_video_encoder_params_t *params);
	hb_s32 mr_check_recorder_video_source_ex(const mr_video_encoder_params_ex_t *params);
	void mr_get_default_video_source(mr_video_encoder_params_t *params);
	hb_s32 mr_get_default_video_source_ex(mr_video_encoder_params_ex_t *params);
	hb_s32 mr_check_recorder_context_unchangable_params(MRTaskContext *task,
			media_recorder_context_t *context);
	hb_s32 mr_get_video_info(mc_video_codec_enc_params_t *enc_params,
			MRTaskContext *task);
	hb_s32 mr_setup_video_recorder_context(const mr_video_encoder_params_t *params,
			MRTaskContext *task);
	hb_s32 mr_setup_video_recorder_context_ex(const mr_video_encoder_params_ex_t *params,
			MRTaskContext *task);
	hb_s32 mr_check_recorder_audio_source(const mr_audio_encoder_params_t *params);
	void mr_get_default_audio_source(mr_audio_encoder_params_t *params);
	hb_s32 mr_setup_audio_recorder_context(const mr_audio_encoder_params_t *params,
			MRTaskContext *task);
	hb_s32 mr_check_recorder_config_validity(const MRTaskContext *task);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_RECORDER_PARAMS_H */
