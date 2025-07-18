/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_RECORDER_VIDEO_ENCODER_H
#define HB_MEDIA_RECORDER_VIDEO_ENCODER_H

#include "media_recorder_task.h"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

	hb_s32 mr_video_encoder_init(MRTaskContext *task);
	hb_s32 mr_video_encoder_start(MRTaskContext *task);
	hb_s32 mr_video_encoder_release(MRTaskContext *task);
	hb_s32 mr_free_vio_data(MRTaskContext *task, hb_vio_buffer_t *data);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_RECORDER_VIDEO_ENCODER_H */
