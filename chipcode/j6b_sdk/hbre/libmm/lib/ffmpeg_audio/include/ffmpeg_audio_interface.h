/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef FFMPEG_AUDIO_INTERFACE_H
#define FFMPEG_AUDIO_INTERFACE_H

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
#define MC_AUDIO_CODEC_NUM 25U
#define LIB_FF_MEDIA_PATH "libffmedia.so.1"
#define MC_AUDIO_REGISTER_ENCODER "ff_register_audio_encoder"
#define MC_AUDIO_UNREGISTER_ENCODER "ff_unregister_audio_encoder"
#define MC_AUDIO_REGISTER_DECODER "ff_register_audio_decoder"
#define MC_AUDIO_UNREGISTER_DECODER "ff_unregister_audio_decoder"


#define DEFAULT_MONO_CHANNEL_CNT 1
#define DEFAULT_STEREO_CHANNEL_CNT 2

#ifdef __cplusplus
extern "C" {
#endif				//__cplusplus

	extern int32_t ff_register_audio_encoder(int32_t *handle, mc_audio_encode_param_t *encoder);
	extern int32_t ff_unregister_audio_encoder(int32_t handle);
	extern int32_t ff_get_audio_encoder(void *codec, media_codec_id_t codec_id);

	extern int32_t ff_register_audio_decoder(int32_t *handle, mc_audio_decode_param_t *decoder);
	extern int32_t ff_unregister_audio_decoder(int32_t handle);
	extern int32_t ff_get_audio_decoder(void *codec, media_codec_id_t codec_id);

	typedef struct _ff_media_audio_func {
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_s32 (*ff_get_audio_encoder)(void *codec,
				media_codec_id_t codec_id);
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_s32 (*ff_get_audio_decoder)(void *codec,
				media_codec_id_t codec_id);
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_s32 (*ff_register_audio_encoder)(int32_t *handle,
				mc_audio_encode_param_t *encoder);
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_s32 (*ff_unregister_audio_encoder)(int32_t handle);
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_s32 (*ff_register_audio_decoder)(int32_t *handle,
				mc_audio_decode_param_t *decoder);
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_s32 (*ff_unregister_audio_decoder)(int32_t handle);
	} ff_media_audio_func_t;

#ifdef __cplusplus
}
#endif				// __cplusplus
#endif				// FFMPEG_AUDIO_INTERFACE_H
