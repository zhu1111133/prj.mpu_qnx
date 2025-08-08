/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "ffmpeg_audio/include/adpcm.h"
#include "ffmpeg_audio/include/ffmpeg_audio_interface.h"
#include "hb_media_error.h"
#include "common/inc/hb_mm_log.h"

#define FILE_TAG "[AdpcmDec]"
#define DEFAULT_BITS_PER_CODED_SAMPLE 4
#define DEFAULT_BUF_SIZE 1024
#define IMA_BLOCK_SIZE 4
#define CHANNEL_MULTIPLY 4
#define IMA_BLOCK_SAMPLES 8

static int32_t ff_audio_destroy(void *ff_decoder) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_adpcm_decode_t *decode = (ff_audio_adpcm_decode_t*)ff_decoder;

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
	av_packet_unref(&decode->avpkt);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(decode);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ff_audio_adpcm_open_decoder(void *ff_decoder_param, void **ff_decoder) {
	enum AVCodecID codec_id = AV_CODEC_ID_ADPCM_IMA_WAV;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mc_audio_codec_dec_params_t *adpcm = (mc_audio_codec_dec_params_t *)ff_decoder_param;
	mc_adpcm_dec_config_t *config;
	ff_audio_adpcm_decode_t *decoder;

	if ((ff_decoder_param == NULL) || (ff_decoder == NULL)) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	decoder = (ff_audio_adpcm_decode_t *)malloc(sizeof(ff_audio_adpcm_decode_t));
	if (decoder == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem ff_audio_adpcm_decode_t\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	(void)memset((void *)decoder, 0, sizeof(ff_audio_adpcm_decode_t));

	decoder->pCodec = avcodec_find_decoder(codec_id);
	if (decoder->pCodec == NULL) {
		MMLOG(ERR, "%s [%s]: Codec not found\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	decoder->codecCtx = avcodec_alloc_context3(decoder->pCodec);
	if (NULL == decoder->codecCtx) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem AVCodecContext\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	decoder->codecCtx->bits_per_coded_sample = DEFAULT_BITS_PER_CODED_SAMPLE;
	if (adpcm->dec_config == NULL) {
		MMLOG(ERR, "%s [%s]: Audio specific attribute NULL\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	config = (mc_adpcm_dec_config_t *)adpcm->dec_config;
	decoder->codecCtx->channels = (int32_t)config->channels;
	decoder->codecCtx->sample_rate = (int32_t)config->sample_rate;

	if (avcodec_open2(decoder->codecCtx, decoder->pCodec, NULL) < 0) {
		MMLOG(ERR, "%s [%s]: Could not open codec\n",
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

	decoder->codecCtx->frame_size = ((DEFAULT_BUF_SIZE - (CHANNEL_MULTIPLY*decoder->codecCtx->channels)) *
		IMA_BLOCK_SAMPLES/(IMA_BLOCK_SIZE * decoder->codecCtx->channels)) + 1;
	int32_t size = av_samples_get_buffer_size(NULL, decoder->codecCtx->channels,
			decoder->codecCtx->frame_size,
			decoder->codecCtx->sample_fmt, 1);
	adpcm->internal_frame_size = size;

	*ff_decoder = (void *)decoder;

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ff_audio_adpcm_decode_frm(void *ff_decoder, uint8_t *inbuf, int32_t inlen,
		mc_audio_frame_buffer_info_t *outbuf, int32_t *outlen) {
	int32_t ret;
	int32_t size;
	uint8_t *out_buffer;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_adpcm_decode_t *decoder = (ff_audio_adpcm_decode_t *)ff_decoder;
	enum AVSampleFormat dst_sample_fmt = AV_SAMPLE_FMT_S16;

	if ((ff_decoder == NULL) || (inbuf == NULL) || (inlen <= 0) ||
		(outbuf == NULL) || (outlen == NULL)) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters or length.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_INSTANCE;
	}

	av_init_packet(&decoder->avpkt);
	decoder->avpkt.size = inlen;
	decoder->avpkt.data = inbuf;

	decoder->swr_ctx = swr_alloc_set_opts(decoder->swr_ctx,
		av_get_default_channel_layout(decoder->codecCtx->channels),
		dst_sample_fmt,
		decoder->codecCtx->sample_rate,
		av_get_default_channel_layout(decoder->codecCtx->channels),
		decoder->codecCtx->sample_fmt,
		decoder->codecCtx->sample_rate,
		0, NULL);
	(void)swr_init(decoder->swr_ctx);

	ret = avcodec_send_packet(decoder->codecCtx, &(decoder->avpkt));
	if (ret < 0) {
		MMLOG(ERR, "%s [%s]: Send packet failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		ret = HB_MEDIA_ERR_CODING_FAILED;
		return ret;
	}

	ret = avcodec_receive_frame(decoder->codecCtx, decoder->frame);
	if (ret < 0) {
		MMLOG(ERR, "%s [%s]: Receive frame failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		ret = HB_MEDIA_ERR_CODING_FAILED;
		return ret;
	}

	size = av_samples_get_buffer_size(NULL, decoder->codecCtx->channels,
			decoder->frame->nb_samples,
			decoder->codecCtx->sample_fmt, 1);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	out_buffer = (uint8_t *)av_malloc((size_t)size);
	if (out_buffer == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem out_buffer\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
		return ret;
	}

	(void)swr_convert(decoder->swr_ctx, &out_buffer, decoder->frame->nb_samples,
			(const uint8_t **)decoder->frame->data,
			decoder->frame->nb_samples);

	(void)memcpy((void *)outbuf->vir_ptr, (void *)out_buffer, (size_t)size);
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
	outbuf->sample_fmt = (mc_audio_sample_format_t)dst_sample_fmt;
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	outbuf->sample_rate = (mc_audio_sample_rate_t)decoder->codecCtx->sample_rate;
	*outlen = size;

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free((void *)out_buffer);
	av_packet_unref(&decoder->avpkt);

	return 0;
}

int32_t ff_audio_adpcm_close_decoder(void *ff_decoder) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_adpcm_decode_t *decoder = (ff_audio_adpcm_decode_t *)ff_decoder;

	if (ff_decoder == NULL) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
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
