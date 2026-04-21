/**************************************************************************
 *			COPYRIGHT NOTICE
 *		Copyright 2019 Horizon Robotics, Inc.
 *			All rights reserved.
 **************************************************************************/
#ifndef HB_MEDIA_CODEC_AUDIO_H
#define HB_MEDIA_CODEC_AUDIO_H

#include "hb_media_codec.h"
#include "vputypes.h"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
// Encode
#define AUDIO_ENC_MAX_BIT_RATE               320000U
#define AUDIO_ENC_MIN_BIT_RATE               0U
#define AUDIO_ENC_DEFAULT_BIT_RATE           16000
#define AUDIO_ENC_MIN_FRAME_BUF_CNT          1
#define AUDIO_ENC_MAX_FRAME_BUF_CNT          200
#define AUDIO_ENC_DEFAULT_FRAME_BUF_CNT      5
#define AUDIO_ENC_MIN_PACKET_BUF_CNT         1
#define AUDIO_ENC_MAX_PACKET_BUF_CNT         200
#define AUDIO_ENC_DEFAULT_PACKET_BUF_CNT     5
#define AUDIO_ENC_DEFAULT_CHANNEL_CNT        1
#define AUDIO_ENC_MAX_CHANNEL_CNT            2

// Decode
#define AUDIO_DEC_MIN_PACKET_BUF_SIZE        0
#define AUDIO_DEC_MAX_PACKET_BUF_SIZE        (1024*1024)
#define AUDIO_DEC_DEFAULT_PACKET_BUF_SIZE    20480
#define AUDIO_DEC_MIN_FRAME_BUF_CNT          1
#define AUDIO_DEC_MAX_FRAME_BUF_CNT          200
#define AUDIO_DEC_MIN_FRAME_CACHE_SIZE       1
#define AUDIO_DEC_MAX_FRAME_CACHE_SIZE       200
#define AUDIO_DEC_DEFAULT_FRAME_BUF_CNT      5
#define AUDIO_DEC_DEFAULT_FRAME_CACHE_SIZE   5
#define AUDIO_DEC_MIN_PACKET_BUF_CNT         1
#define AUDIO_DEC_MAX_PACKET_BUF_CNT         200
#define AUDIO_DEC_DEFAULT_PACKET_BUF_CNT     5
#define AUDIO_DEC_DEFAULT_CHANNEL_CNT        1U
#define AUDIO_DEC_MAX_CHANNEL_CNT            2U
#define AUDIO_DEC_MAX_BIT_RATE               320000
#define AUDIO_DEC_MIN_BIT_RATE               0

#define MIN_FLAC_COMP_LEVEL 0
#define MAX_FLAC_COMP_LEVEL 12
void mc_audio_get_default_g711Enc_params(mc_audio_codec_enc_params_t * params);
void mc_audio_get_default_g726Enc_params(mc_audio_codec_enc_params_t * params);
void mc_audio_get_default_adpcmEnc_params(mc_audio_codec_enc_params_t * params);
void mc_audio_get_default_flacEnc_params(mc_audio_codec_enc_params_t * params);
void mc_audio_get_default_aacEnc_params(mc_audio_codec_enc_params_t * params);
void mc_audio_get_default_g711Dec_params(mc_audio_codec_dec_params_t * params);
void mc_audio_get_default_g726Dec_params(mc_audio_codec_dec_params_t * params);
void mc_audio_get_default_adpcmDec_params(mc_audio_codec_dec_params_t * params);
void mc_audio_get_default_flacDec_params(mc_audio_codec_dec_params_t * params);
void mc_audio_get_default_aacDec_params(mc_audio_codec_dec_params_t * params);
void mc_audio_get_default_enc_params(mc_audio_codec_enc_params_t * params);
void mc_audio_get_default_dec_params(mc_audio_codec_dec_params_t * params);
Int32 mc_audio_check_g711Enc_params(const mc_audio_codec_enc_params_t * params);
Int32 mc_audio_check_g726Enc_params(const mc_audio_codec_enc_params_t * params);
Int32 mc_audio_check_adpcmEnc_params(const mc_audio_codec_enc_params_t * params);
Int32 mc_audio_check_flacEnc_params(const mc_audio_codec_enc_params_t * params);
Int32 mc_audio_check_aacEnc_params(const mc_audio_codec_enc_params_t * params);
Int32 mc_audio_check_mulawDec_params(const mc_audio_codec_dec_params_t * params);
Int32 mc_audio_check_alawDec_params(const mc_audio_codec_dec_params_t * params);
Int32 mc_audio_check_g726Dec_params(const mc_audio_codec_dec_params_t * params);
Int32 mc_audio_check_adpcmDec_params(const mc_audio_codec_dec_params_t * params);
Int32 mc_audio_check_flacDec_params(const mc_audio_codec_dec_params_t * params);
Int32 mc_audio_check_aacDec_params(const mc_audio_codec_dec_params_t * params);
Int32 mc_audio_check_defaultDec_params(const mc_audio_codec_dec_params_t * params);
Int32 mc_audio_check_defaultEnc_params(const mc_audio_codec_enc_params_t * params);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_CODEC_AUDIO_H */
