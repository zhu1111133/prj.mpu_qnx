/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __FFMPEG_AUDIO_INTERFACE_H__
#define __FFMPEG_AUDIO_INTERFACE_H__

#include <stdio.h>
#include <pthread.h>
#include <stdint.h>
#include <malloc.h>
#include <stdbool.h>
#include "hb_media_codec.h"

#define MC_AUDIO_FLAC_ENC  "flacenc"
#define MC_AUDIO_ADPCM_ENC "adpcmenc"
#define MC_AUDIO_ALAW_ENC  "alawenc"
#define MC_AUDIO_MULAW_ENC "mulawenc"
#define MC_AUDIO_G726_ENC  "g726enc"
#define MC_AUDIO_FLAC_DEC  "flacdec"
#define MC_AUDIO_ADPCM_DEC "adpcmdec"
#define MC_AUDIO_ALAW_DEC  "alawdec"
#define MC_AUDIO_MULAW_DEC "mulawdec"
#define MC_AUDIO_G726_DEC  "g726dec"
#define MC_AUDIO_CODEC_NUM 25

#ifdef __cplusplus
extern "C" {
#endif				//__cplusplus

	int ff_register_audio_encoder(int *handle, mc_audio_encode_param_t *encoder);
	int ff_unregister_audio_encoder(int handle);
	int ff_get_audio_encoder(void *codec, media_codec_id_t codec_id);

	int ff_register_audio_decoder(int *handle, mc_audio_decode_param_t *decoder);
	int ff_unregister_audio_decoder(int handle);
	int ff_get_audio_decoder(void *codec, media_codec_id_t codec_id);
#ifdef __cplusplus
}
#endif				//__cplusplus
#endif				//__FFMPEG_AUDIO_INTERFACE_H__
