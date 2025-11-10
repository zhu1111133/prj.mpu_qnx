/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_RECORDER_AUDIO_ENCODER_H
#define HB_MEDIA_RECORDER_AUDIO_ENCODER_H

#include "media_recorder_task.h"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

#define PCM_GET_ERR "pcm_get_error"
#define PCM_IS_READY "pcm_is_ready"
#define PCM_OPEN "pcm_open"
#define PCM_FORMAT_TO_BITS "pcm_format_to_bits"
#define PCM_GET_BUFFER_SIZE "pcm_get_buffer_size"
#define PCM_READI "pcm_readi"
#define PCM_CLOSE "pcm_close"

	hb_s32 mr_audio_encoder_init(MRTaskContext *task);
	hb_s32 mr_audio_encoder_start(MRTaskContext *task);
	hb_s32 mr_audio_encoder_release(MRTaskContext *task);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_RECORDER_AUDIO_ENCODER_H */
