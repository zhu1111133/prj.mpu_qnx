/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_CODEC_JPEG_DECODER_LISTENER_H
#define HB_MEDIA_CODEC_JPEG_DECODER_LISTENER_H

#include "hb_media_codec.h"
#include "jpuapi.h"
#include "media_codec/component/media_codec_component.h"
#include "misc/bw_monitor.h"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

	typedef struct JpgDecListenerCtx {
		/* performance & bandwidth */
		BOOL performance;
		PFCtx pfCtx;
		Uint32 fps;
		Uint32 pfClock;
	} JpgDecListenerCtx;

	void JpgDecoderListener(Component com,
			Uint64 event, void *data, void *context);

	BOOL JpgSetupDecListenerContext(JpgDecListenerCtx * ctx,
			mc_component_config * config,
			media_codec_callback_t * callback);

	void JpgClearDecListenerContext(JpgDecListenerCtx * ctx);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_CODEC_JPEG_DECODER_LISTENER_H */
