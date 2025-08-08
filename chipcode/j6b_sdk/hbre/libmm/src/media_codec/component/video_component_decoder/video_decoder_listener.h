/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_CODEC_VIDEO_DECODER_LISTENER_H
#define HB_MEDIA_CODEC_VIDEO_DECODER_LISTENER_H

#include "media_codec/component/media_codec_component.h"
#include "misc/bw_monitor.h"
#include "hb_media_codec.h"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

	typedef struct VideoDecListenerCtx {
		Component renderer;
		Comparator comparator;
		Int32 lastSeqNo;
		DecGetFramebufInfo fbInfo;
		Uint32 compareType;
		BOOL match;
		Uint32 notDecodedCount;

		/* performance & bandwidth */
		BOOL performance;
		Uint32 bandwidth;
		PFCtx pfCtx;
		BWCtx *bwCtx;
		Uint32 fps;
		Uint32 pfClock;
		char inputPath[MAX_FILE_PATH];
		Uint32 numVCores;
		CodStd bitFormat;
		Int32 productId;
	} VideoDecListenerCtx;

	void VideoDecoderListener(Component com, Uint64 event, void *data,
			void *context);
	BOOL VideoSetupDecListenerCtx(VideoDecListenerCtx * ctx,
			mc_component_config * config,
			Component renderer);
	void VideoClearDecListenerCtx(VideoDecListenerCtx * ctx);
	void HandleDecCompleteSeqEvent(Component com,
			CNMComListenerDecCompleteSeq* param, VideoDecListenerCtx* ctx);
	void HandleDecRegisterFbEvent(Component com,
			CNMComListenerDecRegisterFb* param, VideoDecListenerCtx* ctx);
	void HandleDecGetOutputEvent(Component com,
			CNMComListenerDecDone* param, VideoDecListenerCtx* ctx);
	void HandleDecCloseEvent(Component com,
			CNMComListenerDecClose* param, VideoDecListenerCtx* ctx);
	void HandleDecInterruptEvent(Component com,
			CNMComListenerDecInt* param, VideoDecListenerCtx* ctx);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_CODEC_VIDEO_DECODER_LISTENER_H */
