/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "ffmpeg_audio/include/g711.h"
#include "inc/hb_media_error.h"
#include "libavutil/samplefmt.h"
#include "libavutil/opt.h"
#include "common/inc/hb_mm_log.h"

#define FILE_TAG "[G711Enc]"
#define DEFAULT_G711_FRAME_SIZE 1024

/**
 * Purpose: Use this to enable software resample
 * Value:
 * Range: g711enc.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int32_t g_enable_resample = 1;

static int32_t ff_audio_encode_destroy(void *ff_encoder) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_g711_encode_t *encode = (ff_audio_g711_encode_t*)ff_encoder;

	if (ff_encoder == NULL) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (encode->codecCtx != NULL) {
		avcodec_free_context(&encode->codecCtx);
	}
	if (encode->frame != NULL) {
		av_frame_free(&encode->frame);
	}
	if (encode->swr_ctx != NULL) {
		swr_free(&encode->swr_ctx);
	}
	if (encode->avpkt != NULL) {
		av_packet_free(&encode->avpkt);
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free((void *)encode);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ff_audio_alaw_open_encoder(void *ff_encoder_param, void **ff_encoder) {
	const AVCodec *pCodec;
	int32_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mc_audio_codec_enc_params_t *alaw =
		(mc_audio_codec_enc_params_t *)ff_encoder_param;
	enum AVCodecID codec_id;
	ff_audio_g711_encode_t *encoder;

	if ((ff_encoder == NULL) || (ff_encoder_param == NULL)) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	MMLOG(INFO, "%s [%s] open\n", FILE_TAG, __func__);

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	encoder = (ff_audio_g711_encode_t *)malloc(sizeof(ff_audio_g711_encode_t));
	if (encoder == NULL){
		MMLOG(ERR, "%s [%s]: Failed to allocate mem ff_audio_g711_encode_t\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	(void)memset((void *)encoder, 0, sizeof(ff_audio_g711_encode_t));

	codec_id = AV_CODEC_ID_PCM_ALAW;
	pCodec = avcodec_find_encoder(codec_id);
	if (pCodec == NULL) {
		MMLOG(ERR, "%s Find audio codec failed\n", FILE_TAG);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	encoder->codecCtx = avcodec_alloc_context3(pCodec);
	if (encoder->codecCtx == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem AVCodecContext\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	encoder->codecCtx->codec_id = codec_id;
	encoder->codecCtx->sample_fmt = pCodec->sample_fmts[0];
	encoder->codecCtx->sample_rate = (int32_t)alaw->sample_rate;
	encoder->codecCtx->channels = alaw->channels;
	encoder->codecCtx->channel_layout = (uint64_t)alaw->channel_layout;

	encoder->sample_fmt = alaw->sample_fmt;
	encoder->pts = 0;
	encoder->tag = 0;

	ret = avcodec_open2(encoder->codecCtx, pCodec, NULL);
	if (ret < 0) {
		MMLOG(ERR, "%s [%s]: Open codec failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_CODEC_OPEN_FAIL;
	}

	encoder->frame = av_frame_alloc();
	if (encoder->frame == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem AVFrame\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	encoder->codecCtx->frame_size = DEFAULT_G711_FRAME_SIZE;
	encoder->frame->nb_samples = encoder->codecCtx->frame_size;
	encoder->frame->format = (int32_t)encoder->codecCtx->sample_fmt;
	encoder->frame->channels = encoder->codecCtx->channels;

	encoder->swr_ctx = swr_alloc();
	if (encoder->swr_ctx == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem SwrContext\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	(void)av_opt_set_int((void *)encoder->swr_ctx, "in_channel_layout",
		(int64_t)encoder->codecCtx->channel_layout, 0);
	(void)av_opt_set_int((void *)encoder->swr_ctx, "in_sample_rate",
		encoder->codecCtx->sample_rate, 0);
	(void)av_opt_set_sample_fmt((void *)encoder->swr_ctx, "in_sample_fmt",
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
		(enum AVSampleFormat)encoder->sample_fmt, 0);

	(void)av_opt_set_int((void *)encoder->swr_ctx, "out_channel_layout",
		(int64_t)encoder->codecCtx->channel_layout, 0);
	(void)av_opt_set_int((void *)encoder->swr_ctx, "out_sample_rate",
		encoder->codecCtx->sample_rate, 0);
	(void)av_opt_set_sample_fmt((void *)encoder->swr_ctx, "out_sample_fmt",
		encoder->codecCtx->sample_fmt, 0);
	ret = swr_init(encoder->swr_ctx);
	if (ret < 0) {
		MMLOG(ERR, "%s [%s]: Failed to initialize the resampling context\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_PARAMS_SET_FAILURE;
	}

	encoder->size = av_samples_get_buffer_size(NULL,
			encoder->codecCtx->channels, DEFAULT_G711_FRAME_SIZE,
			//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
			(enum AVSampleFormat)encoder->sample_fmt, 0);
	alaw->frame_size = encoder->size;
	*ff_encoder = (void *)encoder;

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ff_audio_mulaw_open_encoder(void *ff_encoder_param, void **ff_encoder) {
	const AVCodec *pCodec;
	int32_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mc_audio_codec_enc_params_t *mulaw =
		(mc_audio_codec_enc_params_t *)ff_encoder_param;
	enum AVCodecID codec_id;
	ff_audio_g711_encode_t *encoder;

	if ((ff_encoder == NULL) || (ff_encoder_param == NULL)) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	MMLOG(INFO, "%s [%s] open\n", FILE_TAG, __func__);

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	encoder = (ff_audio_g711_encode_t *)malloc(sizeof(ff_audio_g711_encode_t));
	if (encoder == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem ff_audio_g711_encode_t\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	(void)memset((void *)encoder, 0, sizeof(ff_audio_g711_encode_t));

	codec_id = AV_CODEC_ID_PCM_MULAW;
	pCodec = avcodec_find_encoder(codec_id);
	if (pCodec == NULL) {
		MMLOG(ERR, "%s [%s]: Find audio codec failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	encoder->codecCtx = avcodec_alloc_context3(pCodec);
	if (encoder->codecCtx == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem AVCodecContext\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	encoder->codecCtx->codec_id = codec_id;
	encoder->codecCtx->sample_fmt = pCodec->sample_fmts[0];
	encoder->codecCtx->sample_rate = (int32_t)mulaw->sample_rate;
	encoder->codecCtx->channels = mulaw->channels;
	encoder->codecCtx->channel_layout = (uint64_t)mulaw->channel_layout;

	encoder->sample_fmt = mulaw->sample_fmt;
	encoder->pts = 0;
	encoder->tag = 0;

	ret = avcodec_open2(encoder->codecCtx, pCodec, NULL);
	if (ret < 0) {
		MMLOG(ERR, "%s [%s]: Open codec failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_CODEC_OPEN_FAIL;
	}

	encoder->frame = av_frame_alloc();
	if (encoder->frame == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem AVFrame\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	encoder->codecCtx->frame_size = DEFAULT_G711_FRAME_SIZE;
	encoder->frame->nb_samples = encoder->codecCtx->frame_size;
	encoder->frame->format = (int32_t)encoder->codecCtx->sample_fmt;
	encoder->frame->channels = encoder->codecCtx->channels;

	encoder->swr_ctx = swr_alloc();
	if (encoder->swr_ctx == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem SwrContext\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	(void)av_opt_set_int((void *)encoder->swr_ctx, "in_channel_layout",
		(int64_t)encoder->codecCtx->channel_layout, 0);
	(void)av_opt_set_int((void *)encoder->swr_ctx, "in_sample_rate",
		encoder->codecCtx->sample_rate, 0);
	(void)av_opt_set_sample_fmt((void *)encoder->swr_ctx, "in_sample_fmt",
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
		(enum AVSampleFormat)encoder->sample_fmt, 0);

	(void)av_opt_set_int((void *)encoder->swr_ctx, "out_channel_layout",
		(int64_t)encoder->codecCtx->channel_layout, 0);
	(void)av_opt_set_int((void *)encoder->swr_ctx, "out_sample_rate",
		encoder->codecCtx->sample_rate, 0);
	(void)av_opt_set_sample_fmt((void *)encoder->swr_ctx, "out_sample_fmt",
		encoder->codecCtx->sample_fmt, 0);
	ret = swr_init(encoder->swr_ctx);
	if (ret < 0) {
		MMLOG(ERR, "%s [%s]: Failed to initialize the resampling context\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_PARAMS_SET_FAILURE;
	}

	encoder->size = av_samples_get_buffer_size(NULL,
			encoder->codecCtx->channels, DEFAULT_G711_FRAME_SIZE,
			//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
			(enum AVSampleFormat)encoder->sample_fmt, 0);
	mulaw->frame_size = encoder->size;
	*ff_encoder = (void *)encoder;

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ff_audio_g711_encode_frm(void *ff_encoder,
		mc_audio_frame_buffer_info_t *audio_frame,
		uint8_t *outbuf, int32_t *outlen) {
	int32_t ret, chn;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_g711_encode_t *encoder = (ff_audio_g711_encode_t *)ff_encoder;
	uint8_t **convert_data = NULL;
	AVFrame *pFrame;

	if ((ff_encoder == NULL) || (audio_frame == NULL) ||
		(outbuf == NULL) || (outlen == NULL)) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	encoder->avpkt = av_packet_alloc();
	if (encoder->avpkt == NULL) {
		MMLOG(ERR, "%s [%s]: Faild to allocate mem AVPacket\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	if (audio_frame->size > 0U) {
		ret = avcodec_fill_audio_frame(encoder->frame,
			encoder->codecCtx->channels,
			//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
			(enum AVSampleFormat)encoder->sample_fmt,
			(const uint8_t *)audio_frame->vir_ptr,
			(int32_t)audio_frame->size, 0);
		if (ret < 0) {
			MMLOG(ERR, "%s [%s]: size(%d)<encoder->size(%d)."
				"Fill AVFrame failed, need a frame of data.\n",
				FILE_TAG, __func__, audio_frame->size, encoder->size);
			(void)ff_audio_encode_destroy((void *)encoder);
			return HB_MEDIA_ERR_INVALID_PARAMS;
		}
	}

	if (encoder->frame != NULL) {
		encoder->frame->pts = encoder->pts;
		encoder->pts += encoder->frame->nb_samples;
	}

	if (encoder->sample_fmt != MC_AV_SAMPLE_FMT_S16) {
		if (g_enable_resample == 1) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			convert_data = (uint8_t **)calloc((uint64_t)encoder->codecCtx->channels,
				sizeof(*convert_data));
			if (convert_data == NULL) {
				MMLOG(ERR, "%s [%s]: Failed to allocate convert_data\n",
								FILE_TAG, __func__);
				(void)ff_audio_encode_destroy((void *)encoder);
				return HB_MEDIA_ERR_INSUFFICIENT_RES;
			}
			(void)av_samples_alloc(convert_data, NULL,
				encoder->codecCtx->channels, DEFAULT_G711_FRAME_SIZE,
				encoder->codecCtx->sample_fmt, 0);
			if (audio_frame->size > 0U) {
				(void)swr_convert(encoder->swr_ctx, convert_data,
					encoder->codecCtx->frame_size,
					(const uint8_t **)encoder->frame->data,
					encoder->codecCtx->frame_size);
				int32_t length = encoder->codecCtx->frame_size *
					av_get_bytes_per_sample(encoder->codecCtx->sample_fmt);
				encoder->frame->data[0] = convert_data[0];
				for (chn = 1; chn < encoder->codecCtx->channels; chn++) {
					//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
					encoder->frame->data[chn] = convert_data[chn - 1] + length;
				}
			}
		} else {
			MMLOG(ERR, "%s [%s]: Not support sample_fmt(%d)\n",
				FILE_TAG, __func__, encoder->sample_fmt);
			(void)ff_audio_encode_destroy((void *)encoder);
			return HB_MEDIA_ERR_INVALID_PARAMS;
		}
	}

	pFrame = encoder->frame;
	if (audio_frame->size <= 0U) {
		pFrame = NULL;
	}

	if (encoder->tag == 0) {
		ret = avcodec_send_frame(encoder->codecCtx, encoder->frame);
		if (pFrame == NULL) {
			encoder->tag = 1;
		}
		if (ret < 0) {
			MMLOG(ERR, "%s [%s]: Sending the frame to the encoder\n",
				FILE_TAG, __func__);
			if (encoder->sample_fmt != MC_AV_SAMPLE_FMT_S16) {
				if ((g_enable_resample == 1) && (convert_data != NULL)) {
					av_freep((void *)&convert_data[0]);
					//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
					free((void *)convert_data);
				}
			}
			(void)ff_audio_encode_destroy((void *)encoder);
			return HB_MEDIA_ERR_CODING_FAILED;
		}
	}

	ret = avcodec_receive_packet(encoder->codecCtx, encoder->avpkt);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((ret == AVERROR(EAGAIN)) || (ret == AVERROR_EOF)) { /*PRQA S ALL*/
		*outlen = 0;
		audio_frame->frame_end = (hb_bool)1;
		av_packet_free(&encoder->avpkt);
		if (encoder->sample_fmt != MC_AV_SAMPLE_FMT_S16) {
			if ((g_enable_resample == 1) && (convert_data != NULL)) {
				av_freep(&convert_data[0]);
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
				free(convert_data);
			}
		}
		return 0;
	}
	if (ret < 0) {
		MMLOG(ERR, "%s [%s]: Receive packet failed\n",
			FILE_TAG, __func__);
		if (encoder->sample_fmt != MC_AV_SAMPLE_FMT_S16) {
			if ((g_enable_resample == 1) && (convert_data != NULL)) {
				av_freep(&convert_data[0]);
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
				free(convert_data);
			}
		}
		ff_audio_encode_destroy(encoder);
		return HB_MEDIA_ERR_CODING_FAILED;
	}

	audio_frame->pts = encoder->avpkt->pts;
	if (*outlen > encoder->avpkt->size) {
		*outlen = encoder->avpkt->size;
	}
	(void)memcpy((void *)outbuf, (void *)encoder->avpkt->data, (uint64_t)(*outlen));
	av_packet_free(&(encoder->avpkt));

	if (encoder->sample_fmt != MC_AV_SAMPLE_FMT_S16) {
		if ((g_enable_resample == 1) && (convert_data != NULL)) {
				av_freep((void *)&convert_data[0]);
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
				free((void *)convert_data);
		}
	}

	return ret;
}

int32_t ff_audio_g711_close_encoder(void *ff_encoder) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_g711_encode_t *encoder = (ff_audio_g711_encode_t *)ff_encoder;

	if (ff_encoder == NULL) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	avcodec_free_context(&(encoder->codecCtx));
	(void)avcodec_close(encoder->codecCtx);
	av_frame_free(&(encoder->frame));
	swr_free(&(encoder->swr_ctx));

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free((void *)encoder);

	return 0;
}
