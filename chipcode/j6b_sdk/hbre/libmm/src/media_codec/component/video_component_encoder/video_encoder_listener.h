/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_CODEC_VIDEO_ENCODER_LISTENER_H
#define HB_MEDIA_CODEC_VIDEO_ENCODER_LISTENER_H

#include "hb_media_codec.h"
#include "media_codec/component/media_codec_component.h"
#include "misc/bw_monitor.h"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

	typedef struct VideoEncListenerCtx {
		Uint32 coreIdx;
		Comparator es;
		BOOL match;
		BOOL matchOtherInfo;
		EndianMode streamEndian;
		Uint32 reconWidth;
		Uint32 reconHeight;

		/* performance & bandwidth */
		BOOL performance;
		Uint32 bandwidth;
		PFCtx pfCtx;
		BWCtx *bwCtx;
		Uint32 fps;
		Uint32 pfClock;
		char cfgFileName[MAX_FILE_PATH];
		BOOL headerEncDone[MAX_NUM_VPU_INSTANCE];
		BOOL ringBufferEnable;
		BOOL ringBufferWrapEnable;
	} VideoEncListenerCtx;

	void VideoEncoderListener(Component com,
			Uint64 event, void *data, void *context);

	BOOL VideoSetupEncListenerCtx(VideoEncListenerCtx * ctx,
			mc_component_config * config);

	void VideoClearEncListenerCtx(VideoEncListenerCtx * ctx);

	void HandleEncHandlingIntEvent(
			Component					com,
			CNMComListenerHandlingInt*	param,
			VideoEncListenerCtx* 		ctx);
	void HandleEncFullEvent(Component com,
			CNMComListenerEncFull* param,
			VideoEncListenerCtx* ctx);
	void HandleEncGetOutputEvent(Component com,
			CNMComListenerEncDone * param,
			VideoEncListenerCtx * ctx);
	void HandleEncCompleteSeqEvent(Component com,
			CNMComListenerEncCompleteSeq * param,
			VideoEncListenerCtx * ctx);
	void HandleEncGetEncCloseEvent(Component com,
			CNMComListenerEncClose* param,
			VideoEncListenerCtx* ctx);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_CODEC_VIDEO_ENCODER_LISTENER_H */
