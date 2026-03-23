/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_CODEC_JPEG_ENCODER_LISTENER_H
#define HB_MEDIA_CODEC_JPEG_ENCODER_LISTENER_H

#include "hb_media_codec.h"
#include "jpuapi.h"
#include "media_codec/component/media_codec_component.h"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

	typedef struct JpgEncListenerCtx {
		/* performance */
		BOOL performance;
		PFCtx pfCtx;
		Uint32 fps;
		Uint32 pfClock;
	} JpgEncListenerCtx;

	void JpgEncoderListener(Component com,
			Uint64 event, void *data, void *context);

	BOOL JpgSetupEncListenerContext(JpgEncListenerCtx * ctx,
			mc_component_config * config);

	void JpgClearEncListenerContext(JpgEncListenerCtx * ctx);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_CODEC_JPEG_ENCODER_LISTENER_H */
