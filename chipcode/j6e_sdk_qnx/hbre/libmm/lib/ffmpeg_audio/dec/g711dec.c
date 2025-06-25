/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "ffmpeg_audio/include/g711.h"
#include "ffmpeg_audio/include/ffmpeg_audio_interface.h"
#include "hb_media_error.h"
#include "common/inc/hb_mm_log.h"

#define FILE_TAG "[G711Dec]"
#define DEFAULT_G711_FRAME_SIZE 1024

static int32_t ff_audio_destroy(void *ff_decoder) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_g711_decode_t *decode = (ff_audio_g711_decode_t*)ff_decoder;

	if (ff_decoder == NULL) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (decode->codecCtx != NULL) {
		avcodec_free_context(&decode->codecCtx);
	}
	if (decode->frame != NULL) {
		av_frame_free(&decode->frame);
	}
	if (decode->swr_ctx != NULL) {
		swr_free(&decode->swr_ctx);
	}
	if (decode->avpkt != NULL) {
		av_packet_unref(decode->avpkt);
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free((void *)decode);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ff_audio_alaw_open_decoder(void *ff_decoder_param, void **ff_decoder) {
	const AVCodec *pCodec;
	enum AVCodecID codec_id = AV_CODEC_ID_PCM_ALAW;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mc_audio_codec_dec_params_t *alaw = (mc_audio_codec_dec_params_t *)ff_decoder_param;
	mc_alaw_dec_config_t *config;
	ff_audio_g711_decode_t *decoder;
	MMLOG(INFO, "%s open\n", __func__);

	if ((ff_decoder_param == NULL) || (ff_decoder == NULL)) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	MMLOG(INFO, "%s [%s] open\n", FILE_TAG, __func__);

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	decoder = (ff_audio_g711_decode_t *)malloc(sizeof(ff_audio_g711_decode_t));
	if (decoder == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem ff_audio_g711_decode_t\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	(void)memset((void *)decoder, 0, sizeof(ff_audio_g711_decode_t));

	pCodec = avcodec_find_decoder(codec_id);
	if (pCodec == NULL) {
		MMLOG(ERR, "%s [%s]: Find codec failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	decoder->codecCtx = avcodec_alloc_context3(pCodec);
	if (decoder->codecCtx == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem AVCodecContext\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	if (alaw->dec_config == NULL) {
		MMLOG(ERR, "%s [%s]: Audio specific attribute NULL\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	config = (mc_alaw_dec_config_t *)alaw->dec_config;
	decoder->codecCtx->sample_rate = (int32_t)config->sample_rate;
	decoder->codecCtx->channels = (int32_t)config->channels;

	if (avcodec_open2(decoder->codecCtx, pCodec, NULL) < 0) {
		MMLOG(ERR, "%s [%s]: Open codec failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_CODEC_OPEN_FAIL;
	}

	decoder->frame = av_frame_alloc();
	if (NULL == decoder->frame) {
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	decoder->swr_ctx = swr_alloc();
	if (NULL == decoder->swr_ctx) {
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	decoder->codecCtx->frame_size = DEFAULT_G711_FRAME_SIZE;
	int32_t size = av_samples_get_buffer_size(NULL,
			decoder->codecCtx->channels,
			decoder->codecCtx->frame_size,
			decoder->codecCtx->sample_fmt, 1);
	alaw->internal_frame_size = size;

	*ff_decoder = (void *)decoder;

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ff_audio_mulaw_open_decoder(void *ff_decoder_param, void **ff_decoder) {
	const AVCodec *pCodec;
	enum AVCodecID codec_id = AV_CODEC_ID_PCM_MULAW;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mc_audio_codec_dec_params_t *mulaw = (mc_audio_codec_dec_params_t *)ff_decoder_param;
	ff_audio_g711_decode_t *decoder;
	int32_t size;

	if ((ff_decoder_param == NULL) || (ff_decoder == NULL)) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	MMLOG(INFO, "%s [%s] open\n", FILE_TAG, __func__);

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	decoder = (ff_audio_g711_decode_t *)malloc(sizeof(ff_audio_g711_decode_t));
	if (decoder == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem ff_audio_g711_decode_t\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	(void)memset((void *)decoder, 0, sizeof(ff_audio_g711_decode_t));

	pCodec = avcodec_find_decoder(codec_id);
	if (pCodec == NULL) {
		MMLOG(ERR, "%s [%s]: Find audio codec failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	decoder->codecCtx = avcodec_alloc_context3(pCodec);
	if (decoder->codecCtx == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem AVCodecContext\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	if (mulaw->dec_config == NULL) {
		MMLOG(ERR, "%s [%s]: Audio specific attribute NULL\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mc_mulaw_dec_config_t *config = (mc_mulaw_dec_config_t *)mulaw->dec_config;
	decoder->codecCtx->sample_rate = (int32_t)config->sample_rate;
	decoder->codecCtx->channels = (int32_t)config->channels;

	if (avcodec_open2(decoder->codecCtx, pCodec, NULL) < 0) {
		MMLOG(ERR, "%s [%s]: open codec failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_CODEC_OPEN_FAIL;
	}

	decoder->frame = av_frame_alloc();
	if (NULL == decoder->frame) {
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	decoder->swr_ctx = swr_alloc();
	if (NULL == decoder->swr_ctx) {
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	decoder->codecCtx->frame_size = DEFAULT_G711_FRAME_SIZE;
	size = av_samples_get_buffer_size(NULL,
			decoder->codecCtx->channels,
			decoder->codecCtx->frame_size,
			decoder->codecCtx->sample_fmt, 1);
	mulaw->internal_frame_size = size;

	*ff_decoder = (void *)decoder;

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ff_audio_g711_decode_frm(void *ff_decoder, uint8_t *inbuf, int32_t inlen,
		mc_audio_frame_buffer_info_t *outbuf, int32_t *outlen) {
	int32_t ret;
	uint8_t *out_buffer;
	int32_t data_size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_g711_decode_t *decoder = (ff_audio_g711_decode_t *)ff_decoder;

	if ((ff_decoder == NULL) || (inbuf == NULL) || (inlen <= 0) ||
		(outbuf == NULL) || (outlen == NULL)) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters or length.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_INSTANCE;
	}

	decoder->avpkt = av_packet_alloc();
	if (NULL == decoder->avpkt) {
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	decoder->avpkt->size = inlen;
	decoder->avpkt->data = inbuf;

	decoder->swr_ctx = swr_alloc_set_opts(
				decoder->swr_ctx,
				av_get_default_channel_layout(decoder->codecCtx->channels),
				decoder->codecCtx->sample_fmt,
				decoder->codecCtx->sample_rate,
				av_get_default_channel_layout(decoder->codecCtx->channels),
				decoder->codecCtx->sample_fmt,
				decoder->codecCtx->sample_rate,
				0, NULL);

	(void)swr_init(decoder->swr_ctx);

	ret = avcodec_send_packet(decoder->codecCtx, decoder->avpkt);
	av_packet_unref(decoder->avpkt);
	if (ret < 0) {
		MMLOG(ERR, "%s [%s]: Send packet failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_CODING_FAILED;
	}

	ret = avcodec_receive_frame(decoder->codecCtx, decoder->frame);
	if (ret < 0) {
		MMLOG(ERR, "%s [%s]: Receive frame failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_CODING_FAILED;
	}

	data_size = av_samples_get_buffer_size(NULL,
			decoder->codecCtx->channels,
			decoder->frame->nb_samples,
			decoder->codecCtx->sample_fmt, 1);

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	out_buffer = (uint8_t *)malloc((size_t)data_size);
	if (out_buffer == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem out_buffer\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	(void)swr_convert(decoder->swr_ctx, &out_buffer, decoder->frame->nb_samples,
			(const uint8_t **)decoder->frame->data,
			decoder->frame->nb_samples);

	(void)memcpy((void *)outbuf->vir_ptr, (void *)out_buffer, (size_t)data_size);
	if (decoder->codecCtx->channels == DEFAULT_MONO_CHANNEL_CNT) {
		outbuf->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	} else if (decoder->codecCtx->channels == DEFAULT_STEREO_CHANNEL_CNT) {
		outbuf->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	} else {
		MMLOG(INFO, "%s [%s]: Using mono layout\n",
			FILE_TAG, __func__);
		outbuf->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	}
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	outbuf->sample_fmt = (mc_audio_sample_format_t)decoder->codecCtx->sample_fmt;
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	outbuf->sample_rate = (mc_audio_sample_rate_t)decoder->codecCtx->sample_rate;
	*outlen = data_size;

	av_packet_free(&(decoder->avpkt));
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free((void *)out_buffer);

	return 0;
}

int32_t ff_audio_g711_close_decoder(void *ff_decoder) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_g711_decode_t *decoder = (ff_audio_g711_decode_t *)ff_decoder;

	if (ff_decoder == NULL) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_INSTANCE;
	}
	swr_free(&(decoder->swr_ctx));
	avcodec_free_context(&(decoder->codecCtx));
	(void)avcodec_close(decoder->codecCtx);
	if (decoder->frame != NULL) {
		av_frame_free(&(decoder->frame));
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free((void *)decoder);

	return 0;
}
