/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_MUXER_INTERNAL_H
#define HB_MEDIA_MUXER_INTERNAL_H

#include "hb_media_muxer.h"

#define COMPARE_PTS_VIDEO_AUDIO     0
#define COMPARE_PTS_VIDEO_STANDARD  1
#define COMPARE_PTS_AUDIO_STANDARD  2
#define COMPARE_PTS_SUBTITLE_STANDARD  3
#define COMPARE_PTS_SUBTITLE_AUDIO_STANDARD  4
#define COMPARE_PTS_SUBTITLE_VIDEO_STANDARD  5

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

	hb_s32 hb_mm_mx_compare_ts(media_muxer_context_t * context,
					hb_s64 ts, hb_s64 ts2, hb_s32 solution);
	hb_s64 hb_mm_mx_get_file_size(media_muxer_context_t * context);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_MUXER_INTERNAL_H */
