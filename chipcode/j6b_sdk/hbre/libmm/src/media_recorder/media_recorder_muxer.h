/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_RECORDER_MUXER_H
#define HB_MEDIA_RECORDER_MUXER_H

#include "media_recorder_task.h"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

	hb_s32 mr_muxer_init(MRTaskContext *task);
	hb_s32 mr_muxer_start(MRTaskContext *task);
	hb_s32 mr_muxer_release(MRTaskContext *task);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_RECORDER_MUXER_H */
