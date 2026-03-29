/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <libavcodec/avcodec.h>
#include "ffmpeg_audio/include/ffmpeg_audio_interface.h"
#include "ffmpeg_audio/include/g711.h"
#include "ffmpeg_audio/include/g726.h"
#include "ffmpeg_audio/include/adpcm.h"
#include "ffmpeg_audio/include/flac.h"
#include "hb_media_error.h"
#include "common/inc/hb_mm_log.h"

#define FILE_TAG "[FfmpegAudio]"
#define INTERNAL_CODEC_NUM 5

/**
 * Purpose: Gobal encoding list
 * Value:
 * Range: ffmpeg_audio_interface.c
 * Attention: NA
 */
static struct ff_encode_list_t
{
	int32_t enc_count;
	int32_t enc_max;
	bool is_initinal;
	bool init_external;
	mc_audio_encode_param_t** coder_enc;
} g_ff_encode_list;

/**
 * Purpose: Mutex for gobal encoding list
 * Value:
 * Range: ffmpeg_audio_interface.c
 * Attention: NA
 */
static pthread_mutex_t g_enc_mutex = PTHREAD_MUTEX_INITIALIZER; /* PRQA S 3004 */

/**
 * Purpose: Gobal decoding list
 * Value:
 * Range: ffmpeg_audio_interface.c
 * Attention: NA
 */
static struct ff_decode_list_t
{
	int32_t dec_count;
	int32_t dec_max;
	bool is_initinal;
	bool init_external;
	mc_audio_decode_param_t** coder_dec;
} g_ff_decode_list;

/**
 * Purpose: Mutex for gobal decoding list
 * Value:
 * Range: ffmpeg_audio_interface.c
 * Attention: NA
 */
static pthread_mutex_t g_dec_mutex = PTHREAD_MUTEX_INITIALIZER; /* PRQA S 3004 */

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t encoder_init(media_codec_id_t audio_type, char *name,
		mc_audio_encode_param_t *codec) {
	int32_t i, idx = 0;
	mc_audio_encode_param_t *p_encoder;

	if (g_ff_encode_list.coder_enc == NULL) {
		g_ff_encode_list.coder_enc =
			//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			(mc_audio_encode_param_t**)malloc(MC_AUDIO_CODEC_NUM*sizeof(void*));
		if (g_ff_encode_list.coder_enc == NULL) {
			MMLOG(ERR, "%s [%s] Fail to allocate codec list.\n", FILE_TAG, __func__);
			return HB_MEDIA_ERR_INSUFFICIENT_RES;
		}
		memset(g_ff_encode_list.coder_enc, 0x00, MC_AUDIO_CODEC_NUM*sizeof(void*));
		g_ff_encode_list.enc_max = (int32_t)MC_AUDIO_CODEC_NUM;
	}

	for (i = 0; i < g_ff_encode_list.enc_max; i++)
	{
		if (g_ff_encode_list.coder_enc[i] != NULL) {
			if (g_ff_encode_list.coder_enc[i]->ff_type == codec->ff_type) {
				MMLOG(INFO, "%s [%s] codec %s has been registered.\n",
					FILE_TAG, __func__, codec->ff_codec_name);
				return 0;
			}
		} else {
			idx = i;
			break;
		}
	}
	if (i == g_ff_encode_list.enc_max) {
		MMLOG(INFO, "%s [%s] No available space to init codec.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	p_encoder = malloc(sizeof(mc_audio_encode_param_t));
	if (p_encoder == NULL) {
		MMLOG(ERR, "%s [%s] Fail to allocate encode parameters.\n", FILE_TAG, __func__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	//set parameter
	(void)snprintf(p_encoder->ff_codec_name, sizeof(p_encoder->ff_codec_name),
		codec->ff_codec_name);
	p_encoder->ff_type = codec->ff_type;
	p_encoder->ff_audio_close_encoder = codec->ff_audio_close_encoder;
	p_encoder->ff_audio_encode_frame = codec->ff_audio_encode_frame;
	p_encoder->ff_audio_open_encoder = codec->ff_audio_open_encoder;

	g_ff_encode_list.coder_enc[idx] = p_encoder;
	g_ff_encode_list.enc_count++;

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t register_encoder() {
	int32_t ret = 0;
	mc_audio_encode_param_t flac = {0, };
	mc_audio_encode_param_t adpcm = {0, };
	mc_audio_encode_param_t alaw = {0, };
	mc_audio_encode_param_t mulaw = {0, };
	mc_audio_encode_param_t g726 = {0, };
	enum AVCodecID flac_id = AV_CODEC_ID_FLAC;
	enum AVCodecID adpcm_id = AV_CODEC_ID_ADPCM_IMA_WAV;
	enum AVCodecID g711_id = AV_CODEC_ID_PCM_ALAW;
	enum AVCodecID mulaw_id = AV_CODEC_ID_PCM_MULAW;
	enum AVCodecID g726_id = AV_CODEC_ID_ADPCM_G726LE;

	flac.ff_type = MEDIA_CODEC_ID_FLAC;
	if (avcodec_find_encoder(flac_id) == NULL) {
		MMLOG(ERR, "%s [%s] Not support codec(%d)\n",
			FILE_TAG, __func__, flac.ff_type);
		ret = HB_MEDIA_ERR_CODEC_NOT_FOUND;
	} else {
		(void)snprintf(flac.ff_codec_name, sizeof(flac.ff_codec_name), MC_AUDIO_FLAC_ENC);
		flac.ff_audio_close_encoder = ff_audio_flac_close_encoder;
		flac.ff_audio_encode_frame = ff_audio_flac_encode_frm;
		flac.ff_audio_open_encoder = ff_audio_flac_open_encoder;
		encoder_init(flac.ff_type, flac.ff_codec_name, &flac);
	}

	adpcm.ff_type = MEDIA_CODEC_ID_ADPCM;
	if (avcodec_find_encoder(adpcm_id) == NULL) {
		MMLOG(ERR, "%s [%s] Not support codec(%d)\n", FILE_TAG, __func__, adpcm.ff_type);
		ret = HB_MEDIA_ERR_CODEC_NOT_FOUND;
	} else {
		(void)snprintf(adpcm.ff_codec_name, sizeof(adpcm.ff_codec_name),
			MC_AUDIO_ADPCM_ENC);
		adpcm.ff_audio_close_encoder = ff_audio_adpcm_close_encoder;
		adpcm.ff_audio_encode_frame = ff_audio_adpcm_encode_frm;
		adpcm.ff_audio_open_encoder = ff_audio_adpcm_open_encoder;
		encoder_init(adpcm.ff_type, adpcm.ff_codec_name, &adpcm);
	}

	alaw.ff_type = MEDIA_CODEC_ID_PCM_ALAW;
	if (avcodec_find_encoder(g711_id) == NULL) {
		MMLOG(ERR, "%s [%s] Not support codec(%d)\n", FILE_TAG, __func__, alaw.ff_type);
		ret = HB_MEDIA_ERR_CODEC_NOT_FOUND;
	} else {
		(void)snprintf(alaw.ff_codec_name, sizeof(alaw.ff_codec_name), MC_AUDIO_ALAW_ENC);
		alaw.ff_audio_close_encoder = ff_audio_g711_close_encoder;
		alaw.ff_audio_encode_frame = ff_audio_g711_encode_frm;
		alaw.ff_audio_open_encoder = ff_audio_alaw_open_encoder;
		encoder_init(alaw.ff_type, alaw.ff_codec_name, &alaw);
	}

	mulaw.ff_type = MEDIA_CODEC_ID_PCM_MULAW;
	if (avcodec_find_encoder(mulaw_id) == NULL) {
		MMLOG(ERR, "%s [%s] Not support codec(%d)\n", FILE_TAG, __func__, mulaw.ff_type);
		ret = HB_MEDIA_ERR_CODEC_NOT_FOUND;
	} else {
		(void)snprintf(mulaw.ff_codec_name, sizeof(mulaw.ff_codec_name),
			MC_AUDIO_MULAW_ENC);
		mulaw.ff_audio_close_encoder = ff_audio_g711_close_encoder;
		mulaw.ff_audio_encode_frame = ff_audio_g711_encode_frm;
		mulaw.ff_audio_open_encoder = ff_audio_mulaw_open_encoder;
		encoder_init(mulaw.ff_type, mulaw.ff_codec_name, &mulaw);
	}

	g726.ff_type = MEDIA_CODEC_ID_ADPCM_G726;
	if (avcodec_find_encoder(g726_id) == NULL) {
		MMLOG(ERR, "%s [%s] Not support codec(%d)\n", FILE_TAG, __func__, g726.ff_type);
		ret = HB_MEDIA_ERR_CODEC_NOT_FOUND;
	} else {
		(void)snprintf(g726.ff_codec_name, sizeof(g726.ff_codec_name), MC_AUDIO_G726_ENC);
		g726.ff_audio_close_encoder = ff_audio_g726_close_encoder;
		g726.ff_audio_encode_frame = ff_audio_g726_encode_frm;
		g726.ff_audio_open_encoder = ff_audio_g726_open_encoder;
		encoder_init(g726.ff_type, g726.ff_codec_name, &g726);
	}

	g_ff_encode_list.is_initinal = true;

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ff_register_audio_encoder(int32_t *handle, mc_audio_encode_param_t *encoder)
{
	int32_t i, idx = 0;
	mc_audio_encode_param_t *p_encoder;

	if ((handle == NULL) || (encoder == NULL)) {
		MMLOG(ERR, "%s [%s] Invalid parameter\n", FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	pthread_mutex_lock(&g_enc_mutex);
	if (g_ff_encode_list.is_initinal == false) {
		if (register_encoder() < 0) {
			pthread_mutex_unlock(&g_enc_mutex);
			MMLOG(ERR, "%s [%s] register internal codec failed!\n",
				FILE_TAG, __func__);
			return HB_MEDIA_ERR_CODEC_NOT_FOUND;
		}
	}

	for (i = 0; i < INTERNAL_CODEC_NUM; i++) {
		if (g_ff_encode_list.coder_enc[i] != NULL) {
			if (g_ff_encode_list.coder_enc[i]->ff_type == encoder->ff_type) {
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
				free(g_ff_encode_list.coder_enc[i]);
				g_ff_encode_list.coder_enc[i] = NULL;
			}
		}
	}

	for (i = INTERNAL_CODEC_NUM; i < g_ff_encode_list.enc_max; i++) {
		if (g_ff_encode_list.coder_enc[i] != NULL) {
			if (g_ff_encode_list.coder_enc[i]->ff_type == encoder->ff_type) {
				MMLOG(INFO, "%s [%s] codec [%s] has been registered\n",
					FILE_TAG, __func__, encoder->ff_codec_name);
				*handle = i;
				pthread_mutex_unlock(&g_enc_mutex);
				return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
			}
		} else {
			idx = i;
			break;
		}
	}

	if (i == g_ff_encode_list.enc_max) {
		MMLOG(INFO, "%s [%s] No available space to register codec [%s].\n",
			FILE_TAG, __func__, encoder->ff_codec_name);
		pthread_mutex_unlock(&g_enc_mutex);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	p_encoder = malloc(sizeof(mc_audio_encode_param_t));
	if (p_encoder == NULL) {
		pthread_mutex_unlock(&g_enc_mutex);
		MMLOG(ERR, "%s [%s] Fail to allocate encode parameters.\n", FILE_TAG, __func__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	//set parameter
	(void)snprintf(p_encoder->ff_codec_name, sizeof(p_encoder->ff_codec_name),
		encoder->ff_codec_name);
	p_encoder->ff_type = encoder->ff_type;
	p_encoder->ff_audio_close_encoder = encoder->ff_audio_close_encoder;
	p_encoder->ff_audio_encode_frame = encoder->ff_audio_encode_frame;
	p_encoder->ff_audio_open_encoder = encoder->ff_audio_open_encoder;

	g_ff_encode_list.coder_enc[idx] = p_encoder;
	g_ff_encode_list.enc_count++;
	g_ff_encode_list.init_external = true;
	*handle = i;

	MMLOG(INFO, "%s [%s] register success!!!\n", FILE_TAG,
		encoder->ff_codec_name);
	pthread_mutex_unlock(&g_enc_mutex);

	return 0;
}

static int32_t find_encoder(void *codec , media_codec_id_t codec_id)
{
	int32_t i;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mc_audio_encode_param_t *enc = (mc_audio_encode_param_t *)codec;
	mc_audio_encode_param_t *encoder;

	for(i = 0; i < g_ff_encode_list.enc_count; i++) {
		encoder = g_ff_encode_list.coder_enc[i];
		if (encoder != NULL) {
			if (encoder->ff_type == codec_id) {
				(void)snprintf(enc->ff_codec_name, sizeof(enc->ff_codec_name),
					encoder->ff_codec_name);
				enc->ff_type = encoder->ff_type;
				enc->ff_audio_close_encoder = encoder->ff_audio_close_encoder;
				enc->ff_audio_encode_frame = encoder->ff_audio_encode_frame;
				enc->ff_audio_open_encoder = encoder->ff_audio_open_encoder;
				return 0;
			}
		}
	}

	return HB_MEDIA_ERR_CODEC_NOT_FOUND;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ff_get_audio_encoder(void *codec, media_codec_id_t codec_id)
{
	int32_t i = 0;

	if (codec == NULL) {
		MMLOG(ERR, "%s [%s] Invalid NULL parameter\n", FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	pthread_mutex_lock(&g_enc_mutex);
	if ((g_ff_encode_list.is_initinal == false) &&
		(g_ff_encode_list.init_external == false)) {
		if (register_encoder() < 0) {
			pthread_mutex_unlock(&g_enc_mutex);
			MMLOG(ERR, "%s [%s] register internal codec failed!\n", FILE_TAG, __func__);
			return HB_MEDIA_ERR_CODEC_NOT_FOUND;
		}
	}

	if (find_encoder(codec, codec_id) == 0) {
		MMLOG(INFO, "%s [%s] find codec(%d) successed\n",
			FILE_TAG, __func__, codec_id);
	} else {
		pthread_mutex_unlock(&g_enc_mutex);
		MMLOG(ERR, "%s [%s] Could not find %d codec\n", FILE_TAG, __func__, codec_id);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	if (g_ff_encode_list.init_external == false) {
		for (i = 0; i < INTERNAL_CODEC_NUM; i++) {
			if (g_ff_encode_list.coder_enc[i] != NULL) {
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
				free(g_ff_encode_list.coder_enc[i]);
				g_ff_encode_list.coder_enc[i] = NULL;
			}
			g_ff_encode_list.enc_count--;
			g_ff_encode_list.is_initinal = false;
		}

		if (g_ff_encode_list.enc_count == 0) {
			if (g_ff_encode_list.coder_enc != NULL) {
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
				free(g_ff_encode_list.coder_enc);
				g_ff_encode_list.coder_enc = NULL;
			}
		}
	}
	pthread_mutex_unlock(&g_enc_mutex);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ff_unregister_audio_encoder(int32_t handle) {
	int32_t i = 0;

	if ((handle < INTERNAL_CODEC_NUM) || (handle >= (int32_t)MC_AUDIO_CODEC_NUM)) {
		MMLOG(ERR, "%s [%s] Invalid parameter\n", FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	pthread_mutex_lock(&g_enc_mutex);
	if (g_ff_encode_list.init_external == false) {
		MMLOG(ERR, "%s [%s] no external codec has been registered!\n",
			FILE_TAG, __func__);
		pthread_mutex_unlock(&g_enc_mutex);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	if (g_ff_encode_list.coder_enc[handle] == NULL) {
		pthread_mutex_unlock(&g_enc_mutex);
		MMLOG(ERR, "%s [%s] Non-exist codec.\n", FILE_TAG, __func__);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(g_ff_encode_list.coder_enc[handle]);
	g_ff_encode_list.coder_enc[handle] = NULL;
	g_ff_encode_list.enc_count--;

	for (i = 0; i < INTERNAL_CODEC_NUM; i++) {
		if (g_ff_encode_list.coder_enc[i] != NULL) {
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
			free(g_ff_encode_list.coder_enc[i]);
			g_ff_encode_list.coder_enc[i] = NULL;
		}
		g_ff_encode_list.enc_count--;
		g_ff_encode_list.is_initinal = false;
	}

	if (g_ff_encode_list.enc_count == 0) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(g_ff_encode_list.coder_enc);
		g_ff_encode_list.coder_enc = NULL;
		g_ff_encode_list.init_external = false;
	}
	pthread_mutex_unlock(&g_enc_mutex);

	return 0;
}

//decode
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t decoder_init(media_codec_id_t audio_type, char *name,
		mc_audio_decode_param_t *codec) {
	int32_t i, idx = 0;
	mc_audio_decode_param_t *p_decoder;

	if (g_ff_decode_list.dec_count == 0) {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		g_ff_decode_list.coder_dec =
			(mc_audio_decode_param_t**)malloc(MC_AUDIO_CODEC_NUM*sizeof(void*));
		if (g_ff_decode_list.coder_dec == NULL) {
			MMLOG(ERR, "%s [%s] Fail to allocate codec list.\n", FILE_TAG, __func__);
			return HB_MEDIA_ERR_INSUFFICIENT_RES;
		}
		memset(g_ff_decode_list.coder_dec, 0x00, MC_AUDIO_CODEC_NUM*sizeof(void*));
		g_ff_decode_list.dec_max = (int32_t)MC_AUDIO_CODEC_NUM;
	}

	for (i = 0; i < g_ff_decode_list.dec_max; i++)
	{
		if (g_ff_decode_list.coder_dec[i] != NULL) {
			if (g_ff_decode_list.coder_dec[i]->ff_type == codec->ff_type) {
				MMLOG(INFO, "%s [%s] codec %s has been registered.\n", FILE_TAG, __func__,
					codec->ff_codec_name);
				return 0;
			}
		} else {
			idx = i;
			break;
		}
	}
	if (i == g_ff_decode_list.dec_max) {
		MMLOG(INFO, "%s [%s] No available space to init codec.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	p_decoder = malloc(sizeof(mc_audio_decode_param_t));
	if (p_decoder == NULL) {
		MMLOG(ERR, "%s [%s] Fail to allocate decode parameters.\n", FILE_TAG, __func__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	//set parameter
	(void)snprintf(p_decoder->ff_codec_name, sizeof(p_decoder->ff_codec_name),
		codec->ff_codec_name);
	p_decoder->ff_type = codec->ff_type;
	p_decoder->ff_audio_close_decoder = codec->ff_audio_close_decoder;
	p_decoder->ff_audio_decode_frame = codec->ff_audio_decode_frame;
	p_decoder->ff_audio_open_decoder = codec->ff_audio_open_decoder;

	g_ff_decode_list.coder_dec[idx] = p_decoder;
	g_ff_decode_list.dec_count++;

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t register_decoder() {
	int32_t ret = 0;
	mc_audio_decode_param_t flac = {0, };
	mc_audio_decode_param_t adpcm = {0, };
	mc_audio_decode_param_t alaw = {0, };
	mc_audio_decode_param_t mulaw = {0, };
	mc_audio_decode_param_t g726 = {0, };
	enum AVCodecID flac_id = AV_CODEC_ID_FLAC;
	enum AVCodecID adpcm_id = AV_CODEC_ID_ADPCM_IMA_WAV;
	enum AVCodecID alaw_id = AV_CODEC_ID_PCM_ALAW;
	enum AVCodecID mulaw_id = AV_CODEC_ID_PCM_MULAW;
	enum AVCodecID g726_id = AV_CODEC_ID_ADPCM_G726LE;

	flac.ff_type = MEDIA_CODEC_ID_FLAC;
	if (avcodec_find_decoder(flac_id) == NULL) {
		MMLOG(ERR, "%s [%s] Not support codec(%d)\n", FILE_TAG, __func__, flac.ff_type);
		ret = HB_MEDIA_ERR_CODEC_NOT_FOUND;
	} else {
		(void)snprintf(flac.ff_codec_name, sizeof(flac.ff_codec_name),
			MC_AUDIO_FLAC_DEC);
		flac.ff_audio_close_decoder = ff_audio_flac_close_decoder;
		flac.ff_audio_decode_frame = ff_audio_flac_decode_frm;
		flac.ff_audio_open_decoder = ff_audio_flac_open_decoder;
		decoder_init(flac.ff_type, flac.ff_codec_name, &flac);
	}

	adpcm.ff_type = MEDIA_CODEC_ID_ADPCM;
	if (avcodec_find_decoder(adpcm_id) == NULL) {
		MMLOG(ERR, "%s [%s] Not support codec(%d)\n", FILE_TAG, __func__, adpcm.ff_type);
		ret = HB_MEDIA_ERR_CODEC_NOT_FOUND;
	} else {
		(void)snprintf(adpcm.ff_codec_name, sizeof(adpcm.ff_codec_name),
				MC_AUDIO_ADPCM_DEC);
		adpcm.ff_audio_close_decoder = ff_audio_adpcm_close_decoder;
		adpcm.ff_audio_decode_frame = ff_audio_adpcm_decode_frm;
		adpcm.ff_audio_open_decoder = ff_audio_adpcm_open_decoder;
		decoder_init(adpcm.ff_type, adpcm.ff_codec_name, &adpcm);
	}

	alaw.ff_type = MEDIA_CODEC_ID_PCM_ALAW;
	if (avcodec_find_decoder(alaw_id) == NULL) {
		MMLOG(ERR, "%s [%s] Not support codec(%d)\n", FILE_TAG, __func__, alaw.ff_type);
		ret = HB_MEDIA_ERR_CODEC_NOT_FOUND;
	} else {
		(void)snprintf(alaw.ff_codec_name, sizeof(alaw.ff_codec_name),
				MC_AUDIO_ALAW_DEC);
		alaw.ff_audio_close_decoder = ff_audio_g711_close_decoder;
		alaw.ff_audio_decode_frame = ff_audio_g711_decode_frm;
		alaw.ff_audio_open_decoder = ff_audio_alaw_open_decoder;
		decoder_init(alaw.ff_type, alaw.ff_codec_name, &alaw);
	}

	mulaw.ff_type = MEDIA_CODEC_ID_PCM_MULAW;
	if (avcodec_find_decoder(mulaw_id) == NULL) {
		MMLOG(ERR, "%s [%s] Not support codec(%d)\n", FILE_TAG, __func__, mulaw.ff_type);
		ret = HB_MEDIA_ERR_CODEC_NOT_FOUND;
	} else {
		(void)snprintf(mulaw.ff_codec_name, sizeof(mulaw.ff_codec_name),
			MC_AUDIO_MULAW_DEC);
		mulaw.ff_audio_close_decoder = ff_audio_g711_close_decoder;
		mulaw.ff_audio_decode_frame = ff_audio_g711_decode_frm;
		mulaw.ff_audio_open_decoder = ff_audio_mulaw_open_decoder;
		decoder_init(mulaw.ff_type, mulaw.ff_codec_name, &mulaw);
	}

	g726.ff_type = MEDIA_CODEC_ID_ADPCM_G726;
	if (avcodec_find_decoder(g726_id) == NULL) {
		MMLOG(ERR, "%s [%s] Not support codec(%d)\n", FILE_TAG, __func__, g726.ff_type);
		ret = HB_MEDIA_ERR_CODEC_NOT_FOUND;
	} else {
		(void)snprintf(g726.ff_codec_name, sizeof(g726.ff_codec_name),
			MC_AUDIO_G726_DEC);
		g726.ff_audio_close_decoder = ff_audio_g726_close_decoder;
		g726.ff_audio_decode_frame = ff_audio_g726_decode_frm;
		g726.ff_audio_open_decoder = ff_audio_g726_open_decoder;
		decoder_init(g726.ff_type, g726.ff_codec_name, &g726);
	}

	g_ff_decode_list.is_initinal = true;

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ff_register_audio_decoder(int32_t *handle, mc_audio_decode_param_t *decoder)
{
	int32_t i, idx = 0;
	mc_audio_decode_param_t *p_decoder;

	if ((handle == NULL) || (decoder == NULL)) {
		MMLOG(ERR, "%s [%s] Invalid parameter\n", FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	pthread_mutex_lock(&g_dec_mutex);
	if (g_ff_decode_list.is_initinal == false) {
		if (register_decoder() < 0) {
			pthread_mutex_unlock(&g_dec_mutex);
			MMLOG(ERR, "%s [%s] register internal decoder failed!\n",
				FILE_TAG, __func__);
			return HB_MEDIA_ERR_CODEC_NOT_FOUND;
		}
	}

	for (i = 0; i <  INTERNAL_CODEC_NUM; i++) {
		if (g_ff_decode_list.coder_dec[i] != NULL) {
			if (g_ff_decode_list.coder_dec[i]->ff_type == decoder->ff_type) {
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
				free(g_ff_decode_list.coder_dec[i]);
				g_ff_decode_list.coder_dec[i] = NULL;
			}
		}
	}

	for (i = INTERNAL_CODEC_NUM; i < g_ff_decode_list.dec_max; i++) {
		if (g_ff_decode_list.coder_dec[i] != NULL) {
			if (g_ff_decode_list.coder_dec[i]->ff_type == decoder->ff_type) {
				MMLOG(INFO, "%s [%s] codec [%s] has been registered.\n",
					FILE_TAG, __func__, decoder->ff_codec_name);
				*handle = i;
				pthread_mutex_unlock(&g_dec_mutex);
				return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
			}
		} else {
			idx = i;
			break;
		}
	}

	if (i == g_ff_decode_list.dec_max) {
		MMLOG(INFO, "%s [%s] No available space to register codec [%s].\n",
			FILE_TAG, __func__, decoder->ff_codec_name);
		pthread_mutex_unlock(&g_dec_mutex);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	p_decoder = malloc(sizeof(mc_audio_decode_param_t));
	if (p_decoder == NULL) {
		pthread_mutex_unlock(&g_dec_mutex);
		MMLOG(ERR, "%s [%s] Fail to allocate decode parameters.\n", FILE_TAG, __func__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	//set parameter
	(void)snprintf(p_decoder->ff_codec_name, sizeof(p_decoder->ff_codec_name),
		decoder->ff_codec_name);
	p_decoder->ff_type = decoder->ff_type;
	p_decoder->ff_audio_close_decoder = decoder->ff_audio_close_decoder;
	p_decoder->ff_audio_decode_frame = decoder->ff_audio_decode_frame;
	p_decoder->ff_audio_open_decoder = decoder->ff_audio_open_decoder;

	g_ff_decode_list.coder_dec[idx] = p_decoder;
	g_ff_decode_list.dec_count++;
	g_ff_decode_list.init_external = true;
	*handle = i;

	MMLOG(INFO, "%s [%s] register success!!!\n", FILE_TAG,
		decoder->ff_codec_name);

	pthread_mutex_unlock(&g_dec_mutex);

	return 0;
}

static int32_t find_decoder(void *codec, media_codec_id_t codec_id)
{
	int32_t i;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mc_audio_decode_param_t *dec = (mc_audio_decode_param_t *)codec;
	mc_audio_decode_param_t *decoder;

	for(i = 0; i < g_ff_decode_list.dec_count; i++) {
		decoder = g_ff_decode_list.coder_dec[i];
		if (decoder != NULL) {
			if (decoder->ff_type == codec_id) {
				(void)snprintf(dec->ff_codec_name, sizeof(dec->ff_codec_name),
					decoder->ff_codec_name);
				dec->ff_type = decoder->ff_type;
				dec->ff_audio_close_decoder = decoder->ff_audio_close_decoder;
				dec->ff_audio_decode_frame = decoder->ff_audio_decode_frame;
				dec->ff_audio_open_decoder = decoder->ff_audio_open_decoder; 

				return 0;
			}
		}
	}

	return HB_MEDIA_ERR_CODEC_NOT_FOUND;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ff_get_audio_decoder(void *codec, media_codec_id_t codec_id)
{
	int32_t i = 0;

	if (codec == NULL) {
		MMLOG(ERR, "%s [%s] Invalid NULL parameter\n", FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	pthread_mutex_lock(&g_dec_mutex);
	if ((g_ff_decode_list.is_initinal == false) &&
		(g_ff_decode_list.init_external == false)) {
		if (register_decoder() < 0) {
			pthread_mutex_unlock(&g_dec_mutex);
			MMLOG(ERR, "%s [%s] register internal decoder failed!\n", FILE_TAG, __func__);
			return HB_MEDIA_ERR_INVALID_PARAMS;
		}
	}
	if (find_decoder(codec, codec_id) == 0) {
		MMLOG(INFO, "%s [%s] find codec(%d) successed\n", FILE_TAG, __func__, codec_id);
	} else {
		MMLOG(ERR, "%s [%s]  Could not find codec(%d)\n", FILE_TAG, __func__, codec_id);
		pthread_mutex_unlock(&g_dec_mutex);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	if (g_ff_decode_list.init_external == false) {
		for (i = 0; i < INTERNAL_CODEC_NUM; i++) {
			if (g_ff_decode_list.coder_dec[i] != NULL) {
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
				free(g_ff_decode_list.coder_dec[i]);
				g_ff_decode_list.coder_dec[i] = NULL;
			}
			g_ff_decode_list.dec_count--;
			g_ff_decode_list.is_initinal = false;
		}

		if (g_ff_decode_list.dec_count == 0) {
			if (g_ff_decode_list.coder_dec != NULL) {
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
				free(g_ff_decode_list.coder_dec);
				g_ff_decode_list.coder_dec = NULL;
			}
		}
	}

	pthread_mutex_unlock(&g_dec_mutex);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ff_unregister_audio_decoder(int32_t handle) {
	int32_t i = 0;

	if ((handle < INTERNAL_CODEC_NUM) || (handle >= (int32_t)MC_AUDIO_CODEC_NUM)) {
		MMLOG(ERR, "%s [%s] Invalid parameter\n", FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	pthread_mutex_lock(&g_dec_mutex);
	if (g_ff_decode_list.init_external == false) {
		MMLOG(ERR, "%s [%s] no external codec has been registered.\n",
			FILE_TAG, __func__);
		pthread_mutex_unlock(&g_dec_mutex);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	if (g_ff_decode_list.coder_dec[handle] == NULL) {
		pthread_mutex_unlock(&g_dec_mutex);
		MMLOG(ERR, "%s [%s] Non-exist codec.\n", FILE_TAG, __func__);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(g_ff_decode_list.coder_dec[handle]);
	g_ff_decode_list.coder_dec[handle] = NULL;
	g_ff_decode_list.dec_count--;

	for (i = 0; i < INTERNAL_CODEC_NUM; i++) {
		if (g_ff_decode_list.coder_dec[i] != NULL) {
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
			free(g_ff_decode_list.coder_dec[i]);
			g_ff_decode_list.coder_dec[i] = NULL;
		}
		g_ff_decode_list.dec_count--;
		g_ff_decode_list.is_initinal = false;
	}

	if (g_ff_decode_list.dec_count == 0) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(g_ff_decode_list.coder_dec);
		g_ff_decode_list.coder_dec = NULL;
		g_ff_decode_list.init_external = false;
	}
	pthread_mutex_unlock(&g_dec_mutex);

	return 0;
}
