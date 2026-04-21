/***********************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>

#include "hb_media_error.h"
#include "media_codec_audio.h"
#include "vdi/vdi_osal.h"

#define FILE_TAG "[MCAUDIO]"

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void mc_audio_get_default_enc_params(mc_audio_codec_enc_params_t * params) {
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_audio_codec_enc_params_t));
		/* set common variables */
		params->bit_rate = AUDIO_ENC_DEFAULT_BIT_RATE;
		params->frame_size = 0;
		params->frame_buf_count = AUDIO_ENC_DEFAULT_FRAME_BUF_CNT;
		params->packet_count = AUDIO_ENC_DEFAULT_PACKET_BUF_CNT;
		params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
		params->sample_rate = MC_AV_SAMPLE_RATE_8000;
		params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
		params->channels = AUDIO_ENC_DEFAULT_CHANNEL_CNT;
		params->enc_config = NULL;
	}
}

/* code review E1: No need to return value */
void mc_audio_get_default_g711Enc_params(mc_audio_codec_enc_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_audio_codec_enc_params_t));
		/* set common variables */
		params->bit_rate = AUDIO_ENC_DEFAULT_BIT_RATE;
		params->frame_size = 0;
		params->frame_buf_count = AUDIO_ENC_DEFAULT_FRAME_BUF_CNT;
		params->packet_count = AUDIO_ENC_DEFAULT_PACKET_BUF_CNT;
		params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
		params->sample_rate = MC_AV_SAMPLE_RATE_8000;
		params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
		params->channels = AUDIO_ENC_DEFAULT_CHANNEL_CNT;
		params->enc_config = NULL;
	}
}

/* code review E1: No need to return value */
void mc_audio_get_default_g726Enc_params(mc_audio_codec_enc_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_audio_codec_enc_params_t));
		/* set common variables */
		params->bit_rate = AUDIO_ENC_DEFAULT_BIT_RATE;
		params->frame_size = 0;
		params->frame_buf_count = AUDIO_ENC_DEFAULT_FRAME_BUF_CNT;
		params->packet_count = AUDIO_ENC_DEFAULT_PACKET_BUF_CNT;
		params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
		params->sample_rate = MC_AV_SAMPLE_RATE_8000;
		params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
		params->channels = AUDIO_ENC_DEFAULT_CHANNEL_CNT;
		params->enc_config = NULL;
	}
}

/* code review E1: No need to return value */
void mc_audio_get_default_adpcmEnc_params(mc_audio_codec_enc_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_audio_codec_enc_params_t));
		/* set common variables */
		params->bit_rate = AUDIO_ENC_DEFAULT_BIT_RATE;
		params->frame_size = 0;
		params->frame_buf_count = AUDIO_ENC_DEFAULT_FRAME_BUF_CNT;
		params->packet_count = AUDIO_ENC_DEFAULT_PACKET_BUF_CNT;
		params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
		params->sample_rate = MC_AV_SAMPLE_RATE_8000;
		params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
		params->channels = AUDIO_ENC_DEFAULT_CHANNEL_CNT;
		params->enc_config = NULL;
	}
}

/* code review E1: No need to return value */
void mc_audio_get_default_flacEnc_params(mc_audio_codec_enc_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_audio_codec_enc_params_t));
		/* set common variables */
		params->bit_rate = AUDIO_ENC_DEFAULT_BIT_RATE;
		params->frame_size = 0;
		params->frame_buf_count = AUDIO_ENC_DEFAULT_FRAME_BUF_CNT;
		params->packet_count = AUDIO_ENC_DEFAULT_PACKET_BUF_CNT;
		params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
		params->sample_rate = MC_AV_SAMPLE_RATE_8000;
		params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
		params->channels = AUDIO_ENC_DEFAULT_CHANNEL_CNT;
		params->enc_config = NULL;
	}
}

/* code review E1: No need to return value */
void mc_audio_get_default_aacEnc_params(mc_audio_codec_enc_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_audio_codec_enc_params_t));
		/* set common variables */
		params->bit_rate = AUDIO_ENC_DEFAULT_BIT_RATE;
		params->frame_size = 0;
		params->frame_buf_count = AUDIO_ENC_DEFAULT_FRAME_BUF_CNT;
		params->packet_count = AUDIO_ENC_DEFAULT_PACKET_BUF_CNT;
		params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
		params->sample_rate = MC_AV_SAMPLE_RATE_8000;
		params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
		params->channels = AUDIO_ENC_DEFAULT_CHANNEL_CNT;
		params->enc_config = NULL;
	}
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void mc_audio_get_default_dec_params(mc_audio_codec_dec_params_t * params) {
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_audio_codec_dec_params_t));
		/* set common variables */
		params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
		params->packet_buf_size = AUDIO_DEC_DEFAULT_PACKET_BUF_SIZE;
		params->packet_count = AUDIO_DEC_DEFAULT_PACKET_BUF_CNT;
		params->frame_buf_count = AUDIO_DEC_DEFAULT_FRAME_BUF_CNT;
		params->frame_cache_size = AUDIO_DEC_DEFAULT_FRAME_CACHE_SIZE;
		params->dec_config = NULL;
	}
}

/* code review E1: No need to return value */
void mc_audio_get_default_g711Dec_params(mc_audio_codec_dec_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_audio_codec_dec_params_t));
		/* set common variables */
		params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
		params->packet_buf_size = AUDIO_DEC_DEFAULT_PACKET_BUF_SIZE;
		params->packet_count = AUDIO_DEC_DEFAULT_PACKET_BUF_CNT;
		params->frame_buf_count = AUDIO_DEC_DEFAULT_FRAME_BUF_CNT;
		params->frame_cache_size = AUDIO_DEC_DEFAULT_FRAME_CACHE_SIZE;
		params->dec_config = NULL;
	}
}

/* code review E1: No need to return value */
void mc_audio_get_default_g726Dec_params(mc_audio_codec_dec_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_audio_codec_dec_params_t));
		/* set common variables */
		params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
		params->packet_buf_size = AUDIO_DEC_DEFAULT_PACKET_BUF_SIZE;
		params->packet_count = AUDIO_DEC_DEFAULT_PACKET_BUF_CNT;
		params->frame_buf_count = AUDIO_DEC_DEFAULT_FRAME_BUF_CNT;
		params->frame_cache_size = AUDIO_DEC_DEFAULT_FRAME_CACHE_SIZE;
		params->dec_config = NULL;
	}
}

/* code review E1: No need to return value */
void mc_audio_get_default_adpcmDec_params(mc_audio_codec_dec_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_audio_codec_dec_params_t));
		/* set common variables */
		params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
		params->packet_buf_size = AUDIO_DEC_DEFAULT_PACKET_BUF_SIZE;
		params->packet_count = AUDIO_DEC_DEFAULT_PACKET_BUF_CNT;
		params->frame_buf_count = AUDIO_DEC_DEFAULT_FRAME_BUF_CNT;
		params->frame_cache_size = AUDIO_DEC_DEFAULT_FRAME_CACHE_SIZE;
		params->dec_config = NULL;
	}
}

/* code review E1: No need to return value */
void mc_audio_get_default_flacDec_params(mc_audio_codec_dec_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_audio_codec_dec_params_t));
		/* set common variables */
		params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
		params->packet_buf_size = AUDIO_DEC_DEFAULT_PACKET_BUF_SIZE;
		params->packet_count = AUDIO_DEC_DEFAULT_PACKET_BUF_CNT;
		params->frame_buf_count = AUDIO_DEC_DEFAULT_FRAME_BUF_CNT;
		params->frame_cache_size = AUDIO_DEC_DEFAULT_FRAME_CACHE_SIZE;
		params->dec_config = NULL;
	}
}

/* code review E1: No need to return value */
void mc_audio_get_default_aacDec_params(mc_audio_codec_dec_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_audio_codec_dec_params_t));
		/* set common variables */
		params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
		params->packet_buf_size = AUDIO_DEC_DEFAULT_PACKET_BUF_SIZE;
		params->packet_count = AUDIO_DEC_DEFAULT_PACKET_BUF_CNT;
		params->frame_buf_count = AUDIO_DEC_DEFAULT_FRAME_BUF_CNT;
		params->frame_cache_size = AUDIO_DEC_DEFAULT_FRAME_CACHE_SIZE;
		params->dec_config = NULL;
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_audio_check_g711Enc_params(const mc_audio_codec_enc_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->bit_rate <= AUDIO_ENC_MIN_BIT_RATE) ||
		(params->bit_rate > AUDIO_ENC_MAX_BIT_RATE)) {
		VLOG(ERR, "%s Invalid audio bit rate(%u) parameters. Should be (%d, %d].\n",
			FILE_TAG, params->bit_rate,
			AUDIO_ENC_MIN_BIT_RATE, AUDIO_ENC_MAX_BIT_RATE);
	} else if ((params->frame_buf_count < AUDIO_ENC_MIN_FRAME_BUF_CNT) ||
		(params->frame_buf_count > AUDIO_ENC_MAX_FRAME_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio frame buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_buf_count,
			AUDIO_ENC_MIN_FRAME_BUF_CNT, AUDIO_ENC_MAX_FRAME_BUF_CNT);
	} else if ((params->packet_count < AUDIO_ENC_MIN_PACKET_BUF_CNT) ||
		(params->packet_count > AUDIO_ENC_MAX_PACKET_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio packet buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_count,
			AUDIO_ENC_MIN_PACKET_BUF_CNT, AUDIO_ENC_MAX_PACKET_BUF_CNT);
	} else if ((params->sample_fmt > MC_AV_SAMPLE_FMT_S64P) ||
		(params->sample_fmt <= MC_AV_SAMPLE_FMT_NONE)) {
		VLOG(ERR, "%s Invalid audio sample format(%d). Should be [%d, %d].\n",
			FILE_TAG, params->sample_fmt,
			MC_AV_SAMPLE_FMT_U8, MC_AV_SAMPLE_FMT_S64P);
	} else if ((params->sample_rate < MC_AV_SAMPLE_RATE_8000) ||
		(params->sample_rate > MC_AV_SAMPLE_RATE_96000)) {
		VLOG(ERR, "%s Invalid audio sample rate(%d). Should be [%d, %d].\n",
			FILE_TAG, params->sample_rate,
			MC_AV_SAMPLE_RATE_8000, MC_AV_SAMPLE_RATE_96000);
	} else if ((params->channel_layout != MC_AV_CHANNEL_LAYOUT_MONO) &&\
		(params->channel_layout != MC_AV_CHANNEL_LAYOUT_STEREO)) {
		VLOG(ERR, "%s Invalid audio channel layout(%d). Should be %d or %d.\n",
			FILE_TAG, params->channel_layout,
			MC_AV_CHANNEL_LAYOUT_MONO, MC_AV_CHANNEL_LAYOUT_STEREO);
	} else if ((params->channels != AUDIO_ENC_DEFAULT_CHANNEL_CNT) &&
		(params->channels != AUDIO_ENC_MAX_CHANNEL_CNT)) {
		VLOG(ERR, "%s Invalid audio channel count(%d). Should be %d or %d.\n",
			FILE_TAG, params->channels,
			AUDIO_ENC_DEFAULT_CHANNEL_CNT, AUDIO_ENC_MAX_CHANNEL_CNT);
	} else if (params->enc_config == NULL) {
		VLOG(ERR, "%s Invalid encode configuration. Should not be NULL.\n",
			FILE_TAG);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_audio_check_g726Enc_params(const mc_audio_codec_enc_params_t * params)
{
	hb_s32 ret = 0;
	mc_g726_enc_config_t *g726;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (params->enc_config == NULL) {
		VLOG(ERR, "%s Invalid encode configuration. Should not be NULL.\n",
			FILE_TAG);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	g726 = params->enc_config;

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->bit_rate <= AUDIO_ENC_MIN_BIT_RATE) ||
		(params->bit_rate > AUDIO_ENC_MAX_BIT_RATE)) {
		VLOG(ERR, "%s Invalid audio bit rate(%u) parameters. Should be (%d, %d].\n",
			FILE_TAG, params->bit_rate,
			AUDIO_ENC_MIN_BIT_RATE, AUDIO_ENC_MAX_BIT_RATE);
	} else if ((params->frame_buf_count < AUDIO_ENC_MIN_FRAME_BUF_CNT) ||
		(params->frame_buf_count > AUDIO_ENC_MAX_FRAME_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio frame buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_buf_count,
			AUDIO_ENC_MIN_FRAME_BUF_CNT, AUDIO_ENC_MAX_FRAME_BUF_CNT);
	} else if ((params->packet_count < AUDIO_ENC_MIN_PACKET_BUF_CNT) ||
		(params->packet_count > AUDIO_ENC_MAX_PACKET_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio packet buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_count,
			AUDIO_ENC_MIN_PACKET_BUF_CNT, AUDIO_ENC_MAX_PACKET_BUF_CNT);
	} else if ((params->sample_fmt > MC_AV_SAMPLE_FMT_S64P) ||
		(params->sample_fmt <= MC_AV_SAMPLE_FMT_NONE)) {
		VLOG(ERR, "%s Invalid audio sample format(%d). Should be [%d, %d].\n",
			FILE_TAG, params->sample_fmt,
			MC_AV_SAMPLE_FMT_U8, MC_AV_SAMPLE_FMT_S64P);
	} else if (params->sample_rate != MC_AV_SAMPLE_RATE_8000) {
		VLOG(ERR, "%s Invalid audio sample rate(%d). Should be %d.\n",
			FILE_TAG, params->sample_rate, MC_AV_SAMPLE_RATE_8000);
	} else if (params->channel_layout != MC_AV_CHANNEL_LAYOUT_MONO) {
		VLOG(ERR, "%s Invalid audio channel layout(%d). Should be %d.\n",
			FILE_TAG, params->channel_layout, MC_AV_CHANNEL_LAYOUT_MONO);
	} else if (params->channels != AUDIO_ENC_DEFAULT_CHANNEL_CNT) {
		VLOG(ERR, "%s Invalid audio channel count(%d). Should be %d.\n",
			FILE_TAG, params->channels, AUDIO_ENC_DEFAULT_CHANNEL_CNT);
	} else if ((g726->bit_rate < MC_G726_BPS_16K) ||
		(g726->bit_rate > MC_G726_BPS_40K)) {
		VLOG(ERR, "%s Invalid audio bit rate(%d). Should be [%d, %d, %d, %d].\n",
			FILE_TAG, g726->bit_rate,
			MC_G726_BPS_16K, MC_G726_BPS_24K,
			MC_G726_BPS_32K, MC_G726_BPS_40K);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_audio_check_adpcmEnc_params(const mc_audio_codec_enc_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (ret == 0) {
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		if ((params->bit_rate <= AUDIO_ENC_MIN_BIT_RATE) ||
			(params->bit_rate > AUDIO_ENC_MAX_BIT_RATE)) {
			VLOG(ERR, "%s Invalid audio bit rate(%u) parameters. Should be (%d, %d].\n",
				FILE_TAG, params->bit_rate,
				AUDIO_ENC_MIN_BIT_RATE, AUDIO_ENC_MAX_BIT_RATE);
		} else if ((params->frame_buf_count < AUDIO_ENC_MIN_FRAME_BUF_CNT) ||
			(params->frame_buf_count > AUDIO_ENC_MAX_FRAME_BUF_CNT)) {
			VLOG(ERR, "%s Invalid audio frame buffer count(%d). Should be [%d, %d].\n",
				FILE_TAG, params->frame_buf_count,
				AUDIO_ENC_MIN_FRAME_BUF_CNT, AUDIO_ENC_MAX_FRAME_BUF_CNT);
		} else if ((params->packet_count < AUDIO_ENC_MIN_PACKET_BUF_CNT) ||
			(params->packet_count > AUDIO_ENC_MAX_PACKET_BUF_CNT)) {
			VLOG(ERR, "%s Invalid audio packet buffer count(%d). Should be [%d, %d].\n",
				FILE_TAG, params->packet_count,
				AUDIO_ENC_MIN_PACKET_BUF_CNT, AUDIO_ENC_MAX_PACKET_BUF_CNT);
		} else if ((params->sample_fmt > MC_AV_SAMPLE_FMT_S64P) ||
			(params->sample_fmt <= MC_AV_SAMPLE_FMT_NONE)) {
			VLOG(ERR, "%s Invalid audio sample format(%d). Should be [%d, %d].\n",
				FILE_TAG, params->sample_fmt,
				MC_AV_SAMPLE_FMT_U8, MC_AV_SAMPLE_FMT_S64P);
		} else if ((params->sample_rate < MC_AV_SAMPLE_RATE_8000) ||
			(params->sample_rate > MC_AV_SAMPLE_RATE_96000)) {
			VLOG(ERR, "%s Invalid audio sample rate(%d). Should be [%d, %d].\n",
				FILE_TAG, params->sample_rate,
				MC_AV_SAMPLE_RATE_8000, MC_AV_SAMPLE_RATE_96000);
		} else if ((params->channel_layout != MC_AV_CHANNEL_LAYOUT_MONO) &&
			(params->channel_layout != MC_AV_CHANNEL_LAYOUT_STEREO)) {
			VLOG(ERR, "%s Invalid audio channel layout(%d). Should be %d or %d.\n",
				FILE_TAG, params->channel_layout,
				MC_AV_CHANNEL_LAYOUT_MONO, MC_AV_CHANNEL_LAYOUT_STEREO);
		} else if ((params->channels != AUDIO_ENC_DEFAULT_CHANNEL_CNT) &&
			(params->channels != AUDIO_ENC_MAX_CHANNEL_CNT)) {
			VLOG(ERR, "%s Invalid audio channel count(%d). Should be %d or %d.\n",
				FILE_TAG, params->channels,
				AUDIO_ENC_DEFAULT_CHANNEL_CNT, AUDIO_ENC_MAX_CHANNEL_CNT);
		} else if (params->enc_config == NULL) {
			VLOG(ERR, "%s Invalid encode configuration. Should not be NULL.\n",
				FILE_TAG);
		} else {
			ret = 0;
		}
	}

	return ret;
}

// TODO add more sample rate and format
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_audio_check_flacEnc_params(const mc_audio_codec_enc_params_t * params)
{
	hb_s32 ret = 0;
	mc_flac_enc_config_t *flac;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (params->enc_config == NULL) {
		VLOG(ERR,
			"%s Invalid encode configuration. Should not be NULL.\n",
			FILE_TAG);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
	} else {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		flac = params->enc_config;
	}

	if (ret == 0) {
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		if ((params->bit_rate <= AUDIO_ENC_MIN_BIT_RATE) ||
			(params->bit_rate > AUDIO_ENC_MAX_BIT_RATE)) {
			VLOG(ERR, "%s Invalid audio bit rate(%u) parameters. Should be (%d, %d].\n",
				FILE_TAG, params->bit_rate,
				AUDIO_ENC_MIN_BIT_RATE, AUDIO_ENC_MAX_BIT_RATE);
		} else if ((params->frame_buf_count < AUDIO_ENC_MIN_FRAME_BUF_CNT) ||
			(params->frame_buf_count > AUDIO_ENC_MAX_FRAME_BUF_CNT)) {
			VLOG(ERR, "%s Invalid audio frame buffer count(%d). Should be [%d, %d].\n",
				FILE_TAG, params->frame_buf_count,
				AUDIO_ENC_MIN_FRAME_BUF_CNT, AUDIO_ENC_MAX_FRAME_BUF_CNT);
		} else if ((params->packet_count < AUDIO_ENC_MIN_PACKET_BUF_CNT) ||
			(params->packet_count > AUDIO_ENC_MAX_PACKET_BUF_CNT)) {
			VLOG(ERR, "%s Invalid audio packet buffer count(%d). Should be [%d, %d].\n",
				FILE_TAG, params->packet_count,
				AUDIO_ENC_MIN_PACKET_BUF_CNT, AUDIO_ENC_MAX_PACKET_BUF_CNT);
		} else if ((params->sample_fmt > MC_AV_SAMPLE_FMT_S64P) ||
			(params->sample_fmt <= MC_AV_SAMPLE_FMT_NONE)) {
			VLOG(ERR, "%s Invalid audio sample format(%d). Should be [%d, %d].\n",
				FILE_TAG, params->sample_fmt,
				MC_AV_SAMPLE_FMT_U8, MC_AV_SAMPLE_FMT_S64P);
		} else if ((params->sample_rate < MC_AV_SAMPLE_RATE_8000)
			|| (params->sample_rate > MC_AV_SAMPLE_RATE_96000)) {
			VLOG(ERR, "%s Invalid audio sample rate(%d). Should be [%d, %d].\n",
				FILE_TAG, params->sample_rate,
				MC_AV_SAMPLE_RATE_8000, MC_AV_SAMPLE_RATE_96000);
		} else if ((params->channel_layout != MC_AV_CHANNEL_LAYOUT_MONO) &&
			(params->channel_layout != MC_AV_CHANNEL_LAYOUT_STEREO)) {
			VLOG(ERR, "%s Invalid audio channel layout(%d). Should be %d or %d.\n",
				FILE_TAG, params->channel_layout, MC_AV_CHANNEL_LAYOUT_MONO,
				MC_AV_CHANNEL_LAYOUT_STEREO);
		} else if ((params->channels != AUDIO_ENC_DEFAULT_CHANNEL_CNT) &&
			(params->channels != AUDIO_ENC_MAX_CHANNEL_CNT)) {
			VLOG(ERR, "%s Invalid audio channel count(%d). Should be %d or %d.\n",
				FILE_TAG, params->channels,
				AUDIO_ENC_DEFAULT_CHANNEL_CNT, AUDIO_ENC_MAX_CHANNEL_CNT);
		} else if ((flac->compression_level < MIN_FLAC_COMP_LEVEL) || (flac->compression_level > MAX_FLAC_COMP_LEVEL)) {
			VLOG(ERR, "%s Invalid audio compression level(%d). Should be [%d ,%d].\n",
				FILE_TAG, flac->compression_level, MIN_FLAC_COMP_LEVEL, MAX_FLAC_COMP_LEVEL);
		} else if ((flac->profile < MC_FLAC_LPC_TYPE_DEFAULT) ||
			(flac->profile > MC_FLAC_LPC_TYPE_CHOLESKY)) {
			VLOG(ERR, "%s Invalid audio profile(%d). Should be [%d ,%d].\n",
				FILE_TAG, flac->profile,
				MC_FLAC_LPC_TYPE_DEFAULT, MC_FLAC_LPC_TYPE_CHOLESKY);
		} else {
			ret = 0;
		}
	}

	return ret;
}

// TODO add more sample rate and format
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_audio_check_aacEnc_params(const mc_audio_codec_enc_params_t * params)
{
	hb_s32 ret = 0;
	mc_aac_enc_config_t *aac;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (params->enc_config == NULL) {
		VLOG(ERR,
			"%s Invalid encode configuration. Should not be NULL.\n",
			FILE_TAG);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
	} else {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		aac = params->enc_config;
	}
	if (ret == 0) {
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		if ((params->bit_rate <= AUDIO_ENC_MIN_BIT_RATE) ||
			(params->bit_rate > AUDIO_ENC_MAX_BIT_RATE)) {
			VLOG(ERR, "%s Invalid audio bit rate(%u) parameters. Should be (%d, %d].\n",
				FILE_TAG, params->bit_rate,
				AUDIO_ENC_MIN_BIT_RATE, AUDIO_ENC_MAX_BIT_RATE);
		} else if ((params->frame_buf_count < AUDIO_ENC_MIN_FRAME_BUF_CNT) ||
			(params->frame_buf_count > AUDIO_ENC_MAX_FRAME_BUF_CNT)) {
			VLOG(ERR, "%s Invalid audio frame buffer count(%d). Should be [%d, %d].\n",
				FILE_TAG, params->frame_buf_count,
				AUDIO_ENC_MIN_FRAME_BUF_CNT, AUDIO_ENC_MAX_FRAME_BUF_CNT);
		} else if ((params->packet_count < AUDIO_ENC_MIN_PACKET_BUF_CNT) ||
			(params->packet_count > AUDIO_ENC_MAX_PACKET_BUF_CNT)) {
			VLOG(ERR, "%s Invalid audio packet buffer count(%d). Should be [%d, %d].\n",
				FILE_TAG, params->packet_count,
				AUDIO_ENC_MIN_PACKET_BUF_CNT, AUDIO_ENC_MAX_PACKET_BUF_CNT);
		} else if ((params->sample_fmt > MC_AV_SAMPLE_FMT_S64P) ||
			(params->sample_fmt <= MC_AV_SAMPLE_FMT_NONE)) {
			VLOG(ERR, "%s Invalid audio sample format(%d). Should be [%d, %d].\n",
				FILE_TAG, params->sample_fmt,
				MC_AV_SAMPLE_FMT_U8, MC_AV_SAMPLE_FMT_S64P);
		} else if ((params->sample_rate < MC_AV_SAMPLE_RATE_7350) ||
			(params->sample_rate > MC_AV_SAMPLE_RATE_96000)) {
			VLOG(ERR, "%s Invalid audio sample rate(%d). Should be [%d, %d].\n",
				FILE_TAG, params->sample_rate,
				MC_AV_SAMPLE_RATE_7350, MC_AV_SAMPLE_RATE_96000);
		} else if ((params->channel_layout != MC_AV_CHANNEL_LAYOUT_MONO) &&
			(params->channel_layout != MC_AV_CHANNEL_LAYOUT_STEREO)) {
			VLOG(ERR, "%s Invalid audio channel layout(%d). Should be %d or %d.\n",
				FILE_TAG, params->channel_layout,
				MC_AV_CHANNEL_LAYOUT_MONO, MC_AV_CHANNEL_LAYOUT_STEREO);
		} else if ((params->channels != AUDIO_ENC_DEFAULT_CHANNEL_CNT) &&
			(params->channels != AUDIO_ENC_MAX_CHANNEL_CNT)) {
			VLOG(ERR, "%s Invalid audio channel count(%d). Should be %d or %d.\n",
				FILE_TAG, params->channels,
				AUDIO_ENC_DEFAULT_CHANNEL_CNT, AUDIO_ENC_MAX_CHANNEL_CNT);
		} else if (((int32_t)aac->profile < MC_AV_PROFILE_AAC_MAIN) ||
			(aac->profile >= MC_AAC_PROFILE_TOTAL)) {
			VLOG(ERR, "%s Invalid audio profile(%d). Should be [%d, %d].\n",
				FILE_TAG, aac->profile,
				MC_AV_PROFILE_AAC_MAIN, MC_AAC_PROFILE_ELD);
		} else if ((aac->type < MC_AAC_DATA_TYPE_ADTS) ||
			(aac->type >= MC_AAC_DATA_TYPE_TOTAOL)) {
			VLOG(ERR, "%s Invalid audio type(%d). Should be [%d, %d].\n",
				FILE_TAG, aac->type,
				MC_AAC_DATA_TYPE_ADTS, MC_AAC_DATA_TYPE_LATM);
		} else {
			ret = 0;
		}
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_audio_check_defaultEnc_params(
		const mc_audio_codec_enc_params_t * params) {
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->bit_rate <= AUDIO_ENC_MIN_BIT_RATE) ||
		(params->bit_rate > AUDIO_ENC_MAX_BIT_RATE)) {
		VLOG(ERR, "%s Invalid audio bit rate(%u) parameters. Should be (%d, %d].\n",
			FILE_TAG, params->bit_rate,
			AUDIO_ENC_MIN_BIT_RATE, AUDIO_ENC_MAX_BIT_RATE);
	} else if ((params->frame_buf_count < AUDIO_ENC_MIN_FRAME_BUF_CNT) ||
		(params->frame_buf_count > AUDIO_ENC_MAX_FRAME_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio frame buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_buf_count,
			AUDIO_ENC_MIN_FRAME_BUF_CNT, AUDIO_ENC_MAX_FRAME_BUF_CNT);
	} else if ((params->packet_count < AUDIO_ENC_MIN_PACKET_BUF_CNT) ||
		(params->packet_count > AUDIO_ENC_MAX_PACKET_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio packet buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_count,
			AUDIO_ENC_MIN_PACKET_BUF_CNT, AUDIO_ENC_MAX_PACKET_BUF_CNT);
	} else if ((params->sample_fmt > MC_AV_SAMPLE_FMT_S64P) ||
		(params->sample_fmt <= MC_AV_SAMPLE_FMT_NONE)) {
		VLOG(ERR, "%s Invalid audio sample format(%d). Should be [%d, %d].\n",
			FILE_TAG, params->sample_fmt,
			MC_AV_SAMPLE_FMT_U8, MC_AV_SAMPLE_FMT_S64P);
	} else if ((params->sample_rate < MC_AV_SAMPLE_RATE_8000) ||
		(params->sample_rate > MC_AV_SAMPLE_RATE_96000)) {
		VLOG(ERR, "%s Invalid audio sample rate(%d). Should be [%d, %d].\n",
			FILE_TAG, params->sample_rate,\
			MC_AV_SAMPLE_RATE_8000, MC_AV_SAMPLE_RATE_96000);
	} else if ((params->channel_layout != MC_AV_CHANNEL_LAYOUT_MONO) &&
		(params->channel_layout != MC_AV_CHANNEL_LAYOUT_STEREO)) {
		VLOG(ERR, "%s Invalid audio channel layout(%d). Should be %d or %d.\n",
			FILE_TAG, params->channel_layout,
			MC_AV_CHANNEL_LAYOUT_MONO, MC_AV_CHANNEL_LAYOUT_STEREO);
	} else if ((params->channels != AUDIO_ENC_DEFAULT_CHANNEL_CNT) &&
		(params->channels != AUDIO_ENC_MAX_CHANNEL_CNT)) {
		VLOG(ERR, "%s Invalid audio channel count(%d). Should be %d or %d.\n",
			FILE_TAG, params->channels,
			AUDIO_ENC_DEFAULT_CHANNEL_CNT, AUDIO_ENC_MAX_CHANNEL_CNT);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_audio_check_mulawDec_params(const mc_audio_codec_dec_params_t * params)
{
	hb_s32 ret = 0;
	mc_mulaw_dec_config_t *mulaw;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (params->dec_config == NULL) {
		VLOG(ERR, "%s Invalid decode configuration. Should not be NULL.\n",
			FILE_TAG);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mulaw = params->dec_config;
	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->feed_mode <= MC_FEEDING_MODE_NONE) ||
		(params->feed_mode >= MC_FEEDING_MODE_TOTAL)) {
		VLOG(ERR, "%s Invalid audio feeding mode(%d).. Should be (%d, %d).\n",
			FILE_TAG, params->feed_mode,
			MC_FEEDING_MODE_NONE, MC_FEEDING_MODE_TOTAL);
	} else if ((params->packet_buf_size <= AUDIO_DEC_MIN_PACKET_BUF_SIZE) ||
		(params->packet_buf_size > AUDIO_DEC_MAX_PACKET_BUF_SIZE)) {
		VLOG(ERR, "%s Invalid audio packet buffer size(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_buf_size,
			AUDIO_DEC_MIN_PACKET_BUF_SIZE, AUDIO_DEC_MAX_PACKET_BUF_SIZE);
	} else if ((params->packet_count < AUDIO_DEC_MIN_PACKET_BUF_CNT) ||
		(params->packet_count > AUDIO_DEC_MAX_PACKET_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio packet buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_count,
			AUDIO_DEC_MIN_PACKET_BUF_CNT, AUDIO_DEC_MAX_PACKET_BUF_CNT);
	} else if ((params->frame_buf_count < AUDIO_DEC_MIN_FRAME_BUF_CNT) ||
		(params->frame_buf_count > AUDIO_DEC_MAX_FRAME_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio frame buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_buf_count,
			AUDIO_DEC_MIN_FRAME_BUF_CNT, AUDIO_DEC_MAX_FRAME_BUF_CNT);
	} else if ((params->frame_cache_size < AUDIO_DEC_MIN_FRAME_CACHE_SIZE) ||
		(params->frame_cache_size > AUDIO_DEC_MAX_FRAME_CACHE_SIZE)) {
		VLOG(ERR, "%s Invalid audio frame cache size(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_cache_size,
			AUDIO_DEC_MIN_FRAME_CACHE_SIZE, AUDIO_DEC_MAX_FRAME_CACHE_SIZE);
	} else if ((mulaw->channels != AUDIO_DEC_DEFAULT_CHANNEL_CNT) &&
		(mulaw->channels != AUDIO_DEC_MAX_CHANNEL_CNT)) {
		VLOG(ERR, "%s Invalid audio channel(%d). Should be [%d, %d].\n",
			FILE_TAG, mulaw->channels,
			AUDIO_DEC_DEFAULT_CHANNEL_CNT, AUDIO_DEC_MAX_CHANNEL_CNT);
	} else if ((mulaw->sample_rate < MC_AV_SAMPLE_RATE_8000) ||
		(mulaw->sample_rate > MC_AV_SAMPLE_RATE_96000)) {
		VLOG(ERR, "%s Invalid audio sample rate(%d). Should be [%d, %d].\n",
			FILE_TAG, mulaw->sample_rate,
			MC_AV_SAMPLE_RATE_8000, MC_AV_SAMPLE_RATE_96000);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_audio_check_alawDec_params(const mc_audio_codec_dec_params_t * params) {
	hb_s32 ret = 0;
	mc_alaw_dec_config_t *alaw;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (params->dec_config == NULL) {
		VLOG(ERR, "%s Invalid decode configuration. Should not be NULL.\n",
			FILE_TAG);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	alaw = params->dec_config;

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->feed_mode <= MC_FEEDING_MODE_NONE) ||
		(params->feed_mode >= MC_FEEDING_MODE_TOTAL)) {
		VLOG(ERR, "%s Invalid audio feeding mode(%d).. Should be (%d, %d).\n",
			FILE_TAG, params->feed_mode,
			MC_FEEDING_MODE_NONE, MC_FEEDING_MODE_TOTAL);
	} else if ((params->packet_buf_size <= AUDIO_DEC_MIN_PACKET_BUF_SIZE) ||
		(params->packet_buf_size > AUDIO_DEC_MAX_PACKET_BUF_SIZE)) {
		VLOG(ERR, "%s Invalid audio packet buffer size(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_buf_size,
			AUDIO_DEC_MIN_PACKET_BUF_SIZE, AUDIO_DEC_MAX_PACKET_BUF_SIZE);
	} else if ((params->packet_count < AUDIO_DEC_MIN_PACKET_BUF_CNT) ||
		(params->packet_count > AUDIO_DEC_MAX_PACKET_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio packet buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_count,
			AUDIO_DEC_MIN_PACKET_BUF_CNT, AUDIO_DEC_MAX_PACKET_BUF_CNT);
	} else if ((params->frame_buf_count < AUDIO_DEC_MIN_FRAME_BUF_CNT) ||
		(params->frame_buf_count > AUDIO_DEC_MAX_FRAME_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio frame buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_buf_count,
			AUDIO_DEC_MIN_FRAME_BUF_CNT, AUDIO_DEC_MAX_FRAME_BUF_CNT);
	} else if ((params->frame_cache_size < AUDIO_DEC_MIN_FRAME_CACHE_SIZE) ||
		(params->frame_cache_size > AUDIO_DEC_MAX_FRAME_CACHE_SIZE)) {
		VLOG(ERR, "%s Invalid audio frame cache size(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_cache_size,
			AUDIO_DEC_MIN_FRAME_CACHE_SIZE, AUDIO_DEC_MAX_FRAME_CACHE_SIZE);
	} else if ((alaw->channels != AUDIO_DEC_DEFAULT_CHANNEL_CNT) &&
		(alaw->channels != AUDIO_DEC_MAX_CHANNEL_CNT)) {
		VLOG(ERR, "%s Invalid audio channel(%d). Should be [%d, %d].\n",
			FILE_TAG, alaw->channels,
			AUDIO_DEC_DEFAULT_CHANNEL_CNT, AUDIO_DEC_MAX_CHANNEL_CNT);
	} else if ((alaw->sample_rate < MC_AV_SAMPLE_RATE_8000) ||
		(alaw->sample_rate > MC_AV_SAMPLE_RATE_96000)) {
		VLOG(ERR, "%s Invalid audio sample rate(%d). Should be [%d, %d].\n",
			FILE_TAG, alaw->sample_rate, MC_AV_SAMPLE_RATE_8000,
			MC_AV_SAMPLE_RATE_96000);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_audio_check_g726Dec_params(const mc_audio_codec_dec_params_t * params)
{
	hb_s32 ret = 0;
	mc_g726_dec_config_t *g726;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (params->dec_config == NULL) {
		VLOG(ERR, "%s Invalid decode configuration. Should not be NULL.\n",
			FILE_TAG);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	g726 = params->dec_config;

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->feed_mode <= MC_FEEDING_MODE_NONE) ||
		(params->feed_mode >= MC_FEEDING_MODE_TOTAL)) {
		VLOG(ERR, "%s Invalid audio feeding mode(%d).. Should be (%d, %d).\n",
			FILE_TAG, params->feed_mode,
			MC_FEEDING_MODE_NONE, MC_FEEDING_MODE_TOTAL);
	} else if ((params->packet_buf_size <= AUDIO_DEC_MIN_PACKET_BUF_SIZE) ||
		(params->packet_buf_size > AUDIO_DEC_MAX_PACKET_BUF_SIZE)) {
		VLOG(ERR, "%s Invalid audio packet buffer size(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_buf_size,
			AUDIO_DEC_MIN_PACKET_BUF_SIZE, AUDIO_DEC_MAX_PACKET_BUF_SIZE);
	} else if ((params->packet_count < AUDIO_DEC_MIN_PACKET_BUF_CNT) ||
		(params->packet_count > AUDIO_DEC_MAX_PACKET_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio packet buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_count,
			AUDIO_DEC_MIN_PACKET_BUF_CNT, AUDIO_DEC_MAX_PACKET_BUF_CNT);
	} else if ((params->frame_buf_count < AUDIO_DEC_MIN_FRAME_BUF_CNT) ||
		(params->frame_buf_count > AUDIO_DEC_MAX_FRAME_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio frame buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_buf_count,
			AUDIO_DEC_MIN_FRAME_BUF_CNT, AUDIO_DEC_MAX_FRAME_BUF_CNT);
	} else if ((params->frame_cache_size < AUDIO_DEC_MIN_FRAME_CACHE_SIZE) ||
		(params->frame_cache_size > AUDIO_DEC_MAX_FRAME_CACHE_SIZE)) {
		VLOG(ERR, "%s Invalid audio frame cache size(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_cache_size,
			AUDIO_DEC_MIN_FRAME_CACHE_SIZE, AUDIO_DEC_MAX_FRAME_CACHE_SIZE);
	} else if ((g726->bit_rate < MC_G726_BPS_16K) ||
		(g726->bit_rate > MC_G726_BPS_40K)) {
		VLOG(ERR, "%s Invalid audio bit rate(%d). Should be [%d, %d, %d, %d].\n",
			FILE_TAG, g726->bit_rate,
			MC_G726_BPS_16K, MC_G726_BPS_24K,
			MC_G726_BPS_32K, MC_G726_BPS_40K);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_audio_check_adpcmDec_params(const mc_audio_codec_dec_params_t * params)
{
	hb_s32 ret = 0;
	mc_adpcm_dec_config_t *adpcm;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (params->dec_config == NULL) {
		VLOG(ERR, "%s Invalid decode configuration. Should not be NULL.\n",
			FILE_TAG);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	adpcm = params->dec_config;

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->feed_mode <= MC_FEEDING_MODE_NONE) ||
		(params->feed_mode >= MC_FEEDING_MODE_TOTAL)) {
		VLOG(ERR, "%s Invalid audio feeding mode(%d).. Should be (%d, %d).\n",
			FILE_TAG, params->feed_mode,
			MC_FEEDING_MODE_NONE, MC_FEEDING_MODE_TOTAL);
	} else if ((params->packet_buf_size <= AUDIO_DEC_MIN_PACKET_BUF_SIZE) ||
		(params->packet_buf_size > AUDIO_DEC_MAX_PACKET_BUF_SIZE)) {
		VLOG(ERR, "%s Invalid audio packet buffer size(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_buf_size,
			AUDIO_DEC_MIN_PACKET_BUF_SIZE, AUDIO_DEC_MAX_PACKET_BUF_SIZE);
	} else if ((params->packet_count < AUDIO_DEC_MIN_PACKET_BUF_CNT) ||
		(params->packet_count > AUDIO_DEC_MAX_PACKET_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio packet buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_count,
			AUDIO_DEC_MIN_PACKET_BUF_CNT, AUDIO_DEC_MAX_PACKET_BUF_CNT);
	} else if ((params->frame_buf_count < AUDIO_DEC_MIN_FRAME_BUF_CNT) ||
		(params->frame_buf_count > AUDIO_DEC_MAX_FRAME_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio frame buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_buf_count,
			AUDIO_DEC_MIN_FRAME_BUF_CNT, AUDIO_DEC_MAX_FRAME_BUF_CNT);
	} else if ((params->frame_cache_size < AUDIO_DEC_MIN_FRAME_CACHE_SIZE) ||
		(params->frame_cache_size > AUDIO_DEC_MAX_FRAME_CACHE_SIZE)) {
		VLOG(ERR, "%s Invalid audio frame cache size(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_cache_size,
			AUDIO_DEC_MIN_FRAME_CACHE_SIZE, AUDIO_DEC_MAX_FRAME_CACHE_SIZE);
	} else if ((adpcm->channels != AUDIO_DEC_DEFAULT_CHANNEL_CNT) &&
		(adpcm->channels != AUDIO_DEC_MAX_CHANNEL_CNT)) {
		VLOG(ERR, "%s Invalid audio channel(%d). Should be [%d, %d].\n",
			FILE_TAG, adpcm->channels,
			AUDIO_DEC_DEFAULT_CHANNEL_CNT, AUDIO_DEC_MAX_CHANNEL_CNT);
	} else if ((adpcm->sample_rate < MC_AV_SAMPLE_RATE_8000) ||
		(adpcm->sample_rate > MC_AV_SAMPLE_RATE_96000)) {
		VLOG(ERR, "%s Invalid audio sample rate(%d). Should be [%d, %d].\n",
			FILE_TAG, adpcm->sample_rate, MC_AV_SAMPLE_RATE_8000,
			MC_AV_SAMPLE_RATE_96000);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_audio_check_flacDec_params(const mc_audio_codec_dec_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->feed_mode <= MC_FEEDING_MODE_NONE) ||
		(params->feed_mode >= MC_FEEDING_MODE_TOTAL)) {
		VLOG(ERR, "%s Invalid audio feeding mode(%d).. Should be (%d, %d).\n",
			FILE_TAG, params->feed_mode,
			MC_FEEDING_MODE_NONE, MC_FEEDING_MODE_TOTAL);
	} else if ((params->packet_buf_size <= AUDIO_DEC_MIN_PACKET_BUF_SIZE) ||
		(params->packet_buf_size > AUDIO_DEC_MAX_PACKET_BUF_SIZE)) {
		VLOG(ERR, "%s Invalid audio packet buffer size(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_buf_size,
			AUDIO_DEC_MIN_PACKET_BUF_SIZE, AUDIO_DEC_MAX_PACKET_BUF_SIZE);
	} else if ((params->packet_count < AUDIO_DEC_MIN_PACKET_BUF_CNT) ||
		(params->packet_count > AUDIO_DEC_MAX_PACKET_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio packet buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_count,
			AUDIO_DEC_MIN_PACKET_BUF_CNT, AUDIO_DEC_MAX_PACKET_BUF_CNT);
	} else if ((params->frame_buf_count < AUDIO_DEC_MIN_FRAME_BUF_CNT) ||
		(params->frame_buf_count > AUDIO_DEC_MAX_FRAME_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio frame buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_buf_count,
			AUDIO_DEC_MIN_FRAME_BUF_CNT, AUDIO_DEC_MAX_FRAME_BUF_CNT);
	} else if ((params->frame_cache_size < AUDIO_DEC_MIN_FRAME_CACHE_SIZE) ||
		(params->frame_cache_size > AUDIO_DEC_MAX_FRAME_CACHE_SIZE)) {
		VLOG(ERR, "%s Invalid audio frame cache size(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_cache_size,
			AUDIO_DEC_MIN_FRAME_CACHE_SIZE, AUDIO_DEC_MAX_FRAME_CACHE_SIZE);
	} else if (params->dec_config == NULL) {
		VLOG(ERR, "%s Invalid decode configuration. Should not be NULL.\n",
			FILE_TAG);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_audio_check_aacDec_params(const mc_audio_codec_dec_params_t * params)
{
	hb_s32 ret = 0;
	mc_aac_dec_config_t *aac;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (params->dec_config == NULL) {
		VLOG(ERR, "%s Invalid decode configuration. Should not be NULL.\n", FILE_TAG);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	aac = params->dec_config;

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->feed_mode <= MC_FEEDING_MODE_NONE) ||
		(params->feed_mode >= MC_FEEDING_MODE_TOTAL)) {
		VLOG(ERR, "%s Invalid audio feeding mode(%d). Should be (%d, %d).\n",
			FILE_TAG, params->feed_mode,
			MC_FEEDING_MODE_NONE, MC_FEEDING_MODE_TOTAL);
	} else if ((params->packet_buf_size <= AUDIO_DEC_MIN_PACKET_BUF_SIZE) ||
		(params->packet_buf_size > AUDIO_DEC_MAX_PACKET_BUF_SIZE)) {
		VLOG(ERR, "%s Invalid audio packet buffer size(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_buf_size,
			AUDIO_DEC_MIN_PACKET_BUF_SIZE, AUDIO_DEC_MAX_PACKET_BUF_SIZE);
	} else if ((params->packet_count < AUDIO_DEC_MIN_PACKET_BUF_CNT) ||
		(params->packet_count > AUDIO_DEC_MAX_PACKET_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio packet buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_count,
			AUDIO_DEC_MIN_PACKET_BUF_CNT, AUDIO_DEC_MAX_PACKET_BUF_CNT);
	} else if ((params->frame_buf_count < AUDIO_DEC_MIN_FRAME_BUF_CNT) ||
		(params->frame_buf_count > AUDIO_DEC_MAX_FRAME_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio frame buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_buf_count,
			AUDIO_DEC_MIN_FRAME_BUF_CNT, AUDIO_DEC_MAX_FRAME_BUF_CNT);
	} else if ((params->frame_cache_size < AUDIO_DEC_MIN_FRAME_CACHE_SIZE) ||
		(params->frame_cache_size > AUDIO_DEC_MAX_FRAME_CACHE_SIZE)) {
		VLOG(ERR, "%s Invalid audio frame cache size(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_cache_size,
			AUDIO_DEC_MIN_FRAME_CACHE_SIZE, AUDIO_DEC_MAX_FRAME_CACHE_SIZE);
	} else if ((aac->channels != AUDIO_DEC_DEFAULT_CHANNEL_CNT) &&
		(aac->channels != AUDIO_DEC_MAX_CHANNEL_CNT)) {
		VLOG(ERR, "%s Invalid audio channel(%d). Should be [%d, %d].\n",
			FILE_TAG, aac->channels,
			AUDIO_DEC_DEFAULT_CHANNEL_CNT, AUDIO_DEC_MAX_CHANNEL_CNT);
	} else if ((aac->sample_rate < MC_AV_SAMPLE_RATE_7350) ||
		(aac->sample_rate > MC_AV_SAMPLE_RATE_96000)) {
		VLOG(ERR, "%s Invalid audio sample rate(%d). Should be [%d, %d].\n",
			FILE_TAG, aac->sample_rate, MC_AV_SAMPLE_RATE_7350,
			MC_AV_SAMPLE_RATE_96000);
	} else if (aac->sample_fmt != MC_AV_SAMPLE_FMT_S16) {
		VLOG(ERR, "%s Invalid audio sample rate(%d). Should be %d.\n",
			FILE_TAG, aac->sample_fmt, MC_AV_SAMPLE_FMT_S16);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_audio_check_defaultDec_params(
		const mc_audio_codec_dec_params_t * params) {
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->feed_mode <= MC_FEEDING_MODE_NONE) ||
		(params->feed_mode >= MC_FEEDING_MODE_TOTAL)) {
		VLOG(ERR, "%s Invalid audio feeding mode(%d).. Should be (%d, %d).\n",
			FILE_TAG, params->feed_mode, MC_FEEDING_MODE_NONE,
			MC_FEEDING_MODE_TOTAL);
	} else if ((params->packet_buf_size <= AUDIO_DEC_MIN_PACKET_BUF_SIZE) ||
		(params->packet_buf_size > AUDIO_DEC_MAX_PACKET_BUF_SIZE)) {
		VLOG(ERR, "%s Invalid audio packet buffer size(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_buf_size,
			AUDIO_DEC_MIN_PACKET_BUF_SIZE, AUDIO_DEC_MAX_PACKET_BUF_SIZE);
	} else if ((params->packet_count < AUDIO_DEC_MIN_PACKET_BUF_CNT) ||
		(params->packet_count > AUDIO_DEC_MAX_PACKET_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio packet buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->packet_count,
			AUDIO_DEC_MIN_PACKET_BUF_CNT, AUDIO_DEC_MAX_PACKET_BUF_CNT);
	} else if ((params->frame_buf_count < AUDIO_DEC_MIN_FRAME_BUF_CNT) ||
		(params->frame_buf_count > AUDIO_DEC_MAX_FRAME_BUF_CNT)) {
		VLOG(ERR, "%s Invalid audio frame buffer count(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_buf_count,
			AUDIO_DEC_MIN_FRAME_BUF_CNT, AUDIO_DEC_MAX_FRAME_BUF_CNT);
	} else if ((params->frame_cache_size < AUDIO_DEC_MIN_FRAME_CACHE_SIZE) ||
		(params->frame_cache_size > AUDIO_DEC_MAX_FRAME_CACHE_SIZE)) {
		VLOG(ERR, "%s Invalid audio frame cache size(%d). Should be [%d, %d].\n",
			FILE_TAG, params->frame_cache_size,
			AUDIO_DEC_MIN_FRAME_CACHE_SIZE, AUDIO_DEC_MAX_FRAME_CACHE_SIZE);
	} else {
		ret = 0;
	}

	return ret;
}

