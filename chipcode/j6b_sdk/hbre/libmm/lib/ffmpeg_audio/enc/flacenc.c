/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "ffmpeg_audio/include/flac.h"
#include "inc/hb_media_error.h"
#include "libavutil/samplefmt.h"
#include "libavutil/opt.h"
#include "common/inc/hb_mm_log.h"

#define FILE_TAG "[FlacEnc]"

/**
 * Purpose: Use this to enable software resample
 * Value:
 * Range: flacenc.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int32_t g_enable_resample = 1;

static int32_t ff_audio_encode_destroy(void *ff_encoder) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_flac_encode_t *encode = (ff_audio_flac_encode_t*)ff_encoder;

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
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02free((void *)encode);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ff_audio_flac_open_encoder(void *ff_encoder_param, void **ff_encoder) {
	int32_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mc_audio_codec_enc_params_t *flac = (mc_audio_codec_enc_params_t *)ff_encoder_param;
	mc_flac_enc_config_t *flac_config;
	ff_audio_flac_encode_t *encoder;

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	encoder = (ff_audio_flac_encode_t *)malloc(sizeof(ff_audio_flac_encode_t));
	if (encoder == NULL){
		MMLOG(ERR, "%s [%s]: Failed to allocate mem ff_audio_flac_encode_t\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	(void)memset((void *)encoder, 0, sizeof(ff_audio_flac_encode_t));

	encoder->pCodec = avcodec_find_encoder(AV_CODEC_ID_FLAC);
	if (encoder->pCodec == NULL) {
		MMLOG(ERR, "%s [%s]: Find audio codec failed\n",
			FILE_TAG, __func__);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free((void *)encoder);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	encoder->codecCtx = avcodec_alloc_context3(encoder->pCodec);
	if (encoder->codecCtx == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem AVCodecContext\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	encoder->codecCtx->codec_id = AV_CODEC_ID_FLAC;
	switch (flac->sample_fmt) {
		case MC_AV_SAMPLE_FMT_S16:
		case MC_AV_SAMPLE_FMT_S32:
			//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
			encoder->codecCtx->sample_fmt = (enum AVSampleFormat)flac->sample_fmt;
			break;
		default:
			encoder->codecCtx->sample_fmt = encoder->pCodec->sample_fmts[0];
			break;
	}
	encoder->codecCtx->sample_rate = (int32_t)flac->sample_rate;
	encoder->codecCtx->channels = flac->channels;
	encoder->codecCtx->channel_layout = (uint64_t)flac->channel_layout;
	if (flac->enc_config == NULL) {
		MMLOG(ERR, "%s [%s]: Invalid encode configuration\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	flac_config = (mc_flac_enc_config_t *)flac->enc_config;
	encoder->codecCtx->compression_level = flac_config->compression_level;

	encoder->sample_fmt = flac->sample_fmt;
	encoder->tag = 0;
	encoder->pts = 0;

	ret = avcodec_open2(encoder->codecCtx, encoder->pCodec, NULL);
	if (ret < 0) {
		MMLOG(ERR, "%s [%s]: Open codec failed\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_CODEC_OPEN_FAIL;
	}

	encoder->codecCtx->bit_rate = (int64_t)flac->bit_rate;
	encoder->frame = av_frame_alloc();
	if (encoder->frame == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem AVFrame\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	encoder->frame->nb_samples = encoder->codecCtx->frame_size;
	encoder->frame->format = (int32_t)encoder->codecCtx->sample_fmt;
	encoder->frame->channel_layout = encoder->codecCtx->channel_layout;

	encoder->size = av_samples_get_buffer_size(NULL,
		encoder->codecCtx->channels,
		encoder->codecCtx->frame_size,
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
		(enum AVSampleFormat)encoder->sample_fmt, 0);
	flac->frame_size = encoder->size;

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

	*ff_encoder = (void *)encoder;

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ff_audio_flac_encode_frm(void *ff_encoder,
		mc_audio_frame_buffer_info_t *audio_frame,
		uint8_t *outbuf, int32_t *outlen) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_flac_encode_t *encoder = (ff_audio_flac_encode_t *)ff_encoder;
	uint8_t **convert_data = NULL;
	int32_t ret, chn;
	AVFrame *pFrame;

	if ((ff_encoder == NULL) || (audio_frame == NULL) ||
		(outbuf == NULL) || (outlen == NULL)) {
		MMLOG(ERR, "%s [%s]: Invalid NULL parameters.\n",
			FILE_TAG, __func__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	encoder->avpkt = av_packet_alloc();
	if (encoder->avpkt == NULL) {
		MMLOG(ERR, "%s [%s]: Failed to allocate mem AVPacket\n",
			FILE_TAG, __func__);
		(void)ff_audio_encode_destroy((void *)encoder);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	if (encoder->frame != NULL) {
		encoder->frame->pts = encoder->pts;
		encoder->pts += encoder->frame->nb_samples;
	}

	if (audio_frame->size > 0U) {
		ret = avcodec_fill_audio_frame(encoder->frame,
				encoder->codecCtx->channels,
				//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
				(enum AVSampleFormat)encoder->sample_fmt,
				(const uint8_t*)audio_frame->vir_ptr,
				(int32_t)audio_frame->size, 0);
		if (ret < 0) {
			MMLOG(ERR, "%s [%s]: size(%d)<encoder->size(%d)."
				"Fill AVFrame failed, need a frame of data.\n",
				FILE_TAG, __func__, audio_frame->size, encoder->size);
			(void)ff_audio_encode_destroy((void *)encoder);
			return HB_MEDIA_ERR_INVALID_PARAMS;
		}
	}

	if ((encoder->sample_fmt != MC_AV_SAMPLE_FMT_S16) &&
		(encoder->sample_fmt != MC_AV_SAMPLE_FMT_S32)) {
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
				encoder->codecCtx->channels, encoder->codecCtx->frame_size,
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
		ret = avcodec_send_frame(encoder->codecCtx, pFrame);
		if (pFrame == NULL) {
			encoder->tag = 1;
		}
		if (ret < 0) {
			if ((encoder->sample_fmt != MC_AV_SAMPLE_FMT_S16) &&
				(encoder->sample_fmt != MC_AV_SAMPLE_FMT_S32)) {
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
	if (encoder->avpkt->size == 0) {
		audio_frame->frame_end = (hb_bool)1;
		*outlen = 0;
		av_packet_free(&encoder->avpkt);
		if ((encoder->sample_fmt != MC_AV_SAMPLE_FMT_S16) &&
				(encoder->sample_fmt != MC_AV_SAMPLE_FMT_S32)) {
			if ((g_enable_resample == 1) && (convert_data != NULL)) {
				av_freep((void *)&convert_data[0]);
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
				free((void *)convert_data);
			}
		}
		return 0;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((ret == AVERROR(EAGAIN)) || (ret == AVERROR_EOF)) { /*PRQA S ALL*/
		*outlen = 0;
		av_packet_free(&encoder->avpkt);
		if ((encoder->sample_fmt != MC_AV_SAMPLE_FMT_S16) &&
				(encoder->sample_fmt != MC_AV_SAMPLE_FMT_S32)) {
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
		if ((encoder->sample_fmt != MC_AV_SAMPLE_FMT_S16) &&
				(encoder->sample_fmt != MC_AV_SAMPLE_FMT_S32)) {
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

	if ((encoder->sample_fmt != MC_AV_SAMPLE_FMT_S16) &&
		(encoder->sample_fmt != MC_AV_SAMPLE_FMT_S32)) {
		if ((g_enable_resample == 1) && (convert_data != NULL)) {
			av_freep(&convert_data[0]);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
			free(convert_data);
		}
	}

	return ret;
}

int32_t ff_audio_flac_close_encoder(void *ff_encoder) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ff_audio_flac_encode_t *encoder = (ff_audio_flac_encode_t *)ff_encoder;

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
