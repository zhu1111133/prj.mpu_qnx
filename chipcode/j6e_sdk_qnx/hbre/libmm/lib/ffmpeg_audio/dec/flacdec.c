/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "ffmpeg_audio/include/flac.h"
#include "ffmpeg_audio/include/ffmpeg_audio_interface.h"
#include "hb_media_error.h"
#include "common/inc/hb_mm_log.h"

#define FILE_TAG "[FlacDec]"
#define DEFAULT_FLAC_FRAME_SIZE 576

static int32_t ff_audio_destroy(void *ff_decoder) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_flac_decode_t *decode = (ff_audio_flac_decode_t*)ff_decoder;

	if (ff_decoder == NULL) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (decode->pCodecCtx != NULL) {
		avcodec_free_context(&(decode->pCodecCtx));
	}
	if (decode->pFrame != NULL) {
		av_frame_free(&decode->pFrame);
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
int32_t ff_audio_flac_open_decoder(void *ff_decoder_param, void **ff_decoder) {
	const AVCodec *pCodec;
	enum AVCodecID codec_id = AV_CODEC_ID_FLAC;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mc_audio_codec_dec_params_t *flac = (mc_audio_codec_dec_params_t *)ff_decoder_param;
	ff_audio_flac_decode_t *decoder;

	if ((ff_decoder_param == NULL) || (ff_decoder == NULL)) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	decoder = (ff_audio_flac_decode_t *)malloc(sizeof(ff_audio_flac_decode_t));
	if (decoder == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem ff_audio_flac_decode_t\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	(void)memset((void *)decoder, 0, sizeof(ff_audio_flac_decode_t));

	//find decode
	pCodec = avcodec_find_decoder(codec_id);
	if (pCodec == NULL) {
		MMLOG(ERR, "%s [%s]: Find codec failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	decoder->pCodecCtx = avcodec_alloc_context3(pCodec);
	if (decoder->pCodecCtx == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem AVCodecContext\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	//open decode
	if (avcodec_open2(decoder->pCodecCtx, pCodec, NULL) < 0) {
		MMLOG(ERR, "%s [%s]: Open codec failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_CODEC_OPEN_FAIL;
	}
	decoder->swr_ctx = swr_alloc();
	if (decoder->swr_ctx == NULL) {
		MMLOG(ERR, "%s [%s]: error allocate for swr\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	decoder->pFrame = av_frame_alloc();
	if (decoder->pFrame == NULL) {
		MMLOG(ERR, "%s [%s]: error allocate for frame\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	decoder->pCodecCtx->frame_size = DEFAULT_FLAC_FRAME_SIZE;
	flac->internal_frame_size = decoder->pCodecCtx->frame_size;

	*ff_decoder = (void *)decoder;

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ff_audio_flac_decode_frm(void *ff_decoder, uint8_t *inbuf, int32_t inlen,
		mc_audio_frame_buffer_info_t *outbuf, int32_t *outlen) {
	int32_t ret;
	uint8_t *out_buffer;
	int32_t out_linesize, data_size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_flac_decode_t *decoder = (ff_audio_flac_decode_t *)ff_decoder;

	if ((ff_decoder == NULL) || (inbuf == NULL) || (inlen <= 0) ||
		(outbuf == NULL) || (outlen == NULL)) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters or length.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_INSTANCE;
	}

	av_init_packet(&(decoder->avpkt));
	/* Set the packet data and size */
	decoder->avpkt.size = inlen;
	decoder->avpkt.data = inbuf;

	ret = avcodec_send_packet(decoder->pCodecCtx, &(decoder->avpkt));
	av_packet_unref(&(decoder->avpkt));
	if (ret < 0) {
		MMLOG(ERR, "%s [%s]: Send packet failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_CODING_FAILED;
	}

	ret = avcodec_receive_frame(decoder->pCodecCtx, decoder->pFrame);
	if (ret < 0) {
		MMLOG(ERR, "%s [%s]: Receive frame failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_CODING_FAILED;
	}

	decoder->swr_ctx = swr_alloc_set_opts(
		decoder->swr_ctx,
		av_get_default_channel_layout(decoder->pCodecCtx->channels),
		decoder->pCodecCtx->sample_fmt,
		decoder->pCodecCtx->sample_rate,
		av_get_default_channel_layout(decoder->pCodecCtx->channels),
		decoder->pCodecCtx->sample_fmt,
		decoder->pCodecCtx->sample_rate,
		0, NULL);
	(void)swr_init(decoder->swr_ctx);

	data_size = av_samples_get_buffer_size(&out_linesize,
			decoder->pCodecCtx->channels,
			decoder->pFrame->nb_samples,
			decoder->pCodecCtx->sample_fmt, 1);

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	out_buffer = (uint8_t *)malloc((size_t)data_size);
	if (out_buffer == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allcate mem out_buffer\n",
			FILE_TAG, __func__);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	(void)swr_convert(decoder->swr_ctx, &out_buffer, decoder->pFrame->nb_samples,
			(const uint8_t **)decoder->pFrame->data,
			decoder->pFrame->nb_samples);

	if (outbuf->size < (uint32_t)data_size) {
		(void)memcpy((void *)outbuf->vir_ptr, (void *)out_buffer, outbuf->size);
		*outlen = (int32_t)outbuf->size;
		MMLOG(ERR, "%s [%s]: outbuf->size(%d)is not enough,"
			"greater than or equal to %d\n",
			FILE_TAG, __func__, outbuf->size, data_size);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free((void *)out_buffer);
		(void)ff_audio_destroy((void *)decoder);
		return HB_MEDIA_ERR_OUTPUT_BUF_FULL;
	}

	(void)memcpy((void *)outbuf->vir_ptr, (void *)out_buffer, (size_t)data_size);
	if (decoder->pCodecCtx->channels == DEFAULT_MONO_CHANNEL_CNT) {
		outbuf->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	} else if (decoder->pCodecCtx->channels == DEFAULT_STEREO_CHANNEL_CNT) {
		outbuf->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	} else {
		MMLOG(INFO, "%s [%s]: Using mono layout\n",
			FILE_TAG, __func__);
		outbuf->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	}
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	outbuf->sample_fmt = (mc_audio_sample_format_t)decoder->pCodecCtx->sample_fmt;
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	outbuf->sample_rate = (mc_audio_sample_rate_t)decoder->pCodecCtx->sample_rate;
	*outlen = data_size;
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free((void *)out_buffer);
	av_packet_unref(&(decoder->avpkt));

	return 0;
}

int32_t ff_audio_flac_close_decoder(void *ff_decoder) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_flac_decode_t *decoder = (ff_audio_flac_decode_t *)ff_decoder;

	if (ff_decoder == NULL) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_INSTANCE;
	}
	swr_free(&(decoder->swr_ctx));
	avcodec_free_context(&(decoder->pCodecCtx));
	(void)avcodec_close(decoder->pCodecCtx);
	if (decoder->pFrame != NULL) {
		av_frame_free(&(decoder->pFrame));
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free((void *)decoder);

	return 0;
}
