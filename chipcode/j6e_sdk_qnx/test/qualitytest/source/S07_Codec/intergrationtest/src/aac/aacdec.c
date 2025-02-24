/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "include/aac.h"
#include "hb_media_error.h"
#ifdef __cplusplus
extern "C" {
#endif
#include "libavutil/samplefmt.h"
#include "libavutil/opt.h"
#ifdef __cplusplus
}
#endif

int ff_audio_aac_open_decoder(void *ff_decoder_param, void **ff_decoder) {
	int ret = -1;
	AVCodec *pCodec = NULL;
	mc_audio_codec_dec_params_t *aac =
		(mc_audio_codec_dec_params_t *)ff_decoder_param;

	ff_audio_aac_decode_t *decoder = NULL;
	decoder = (ff_audio_aac_decode_t *)malloc(sizeof(ff_audio_aac_decode_t));
	if (decoder == NULL) {
		printf("malloc failed\n");
		free(decoder);
		ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
		return ret;
	}
	memset(decoder, 0, sizeof(ff_audio_aac_decode_t));

	if (!aac->dec_config) {
		printf("Invalid paramers.\n");
		free(decoder);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	mc_aac_dec_config_t *config = (mc_aac_dec_config_t *)aac->dec_config;
        if (config->sample_rate < MC_AV_SAMPLE_RATE_7350 ||
		config->sample_rate > MC_AV_SAMPLE_RATE_96000) {
		printf("Invalid resample audio rate(%d). Should be [%d, %d]\n",
			config->sample_rate, MC_AV_SAMPLE_RATE_7350,
			MC_AV_SAMPLE_RATE_96000);
		free(decoder);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	decoder->output_rate = config->sample_rate;
	if (config->sample_fmt < MC_AV_SAMPLE_FMT_U8 ||
		config->sample_fmt > MC_AV_SAMPLE_FMT_S16) {
		printf("Invalid resample audio format(%d). Should be %d or %d\n",
			config->sample_fmt, MC_AV_SAMPLE_FMT_U8,
			MC_AV_SAMPLE_FMT_S16);
		free(decoder);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	decoder->output_fmt = config->sample_fmt;
	if (config->channels > 2) {
		printf("Invalid resample audio channels(%d).\n",
			config->channels);
		free(decoder);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	decoder->output_channels = config->channels;

	//find decode
	enum AVCodecID codec_id = AV_CODEC_ID_AAC;
	pCodec = avcodec_find_decoder(codec_id);
	//pCodec = avcodec_find_decoder_by_name("libfdk_aac");
	if (pCodec == NULL) {
		printf("Find codec failed\n");
		free(decoder);
		ret = HB_MEDIA_ERR_CODEC_NOT_FOUND;
		return ret;
	}

	decoder->codecCtx = avcodec_alloc_context3(pCodec);
	if (!decoder->codecCtx) {
		printf("error allocate for avcodec\n");
		avcodec_free_context(&(decoder->codecCtx));
		free(decoder);
		ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
		return ret;
	}
	//open decode
	if (avcodec_open2(decoder->codecCtx, pCodec, NULL) < 0) {
		printf("Open codec failed\n");
		avcodec_free_context(&(decoder->codecCtx));
		free(decoder);
		ret = HB_MEDIA_ERR_CODEC_OPEN_FAIL;
		return ret;
	}
	decoder->swr_ctx = swr_alloc();
	if (decoder->swr_ctx == NULL) {
		printf("error allocate for swr\n");
		swr_free(&(decoder->swr_ctx));
		avcodec_free_context(&(decoder->codecCtx));
		free(decoder);
		ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
		return ret;
	}

	if (!(decoder->frame = av_frame_alloc())) {
		printf("error allocate for frame\n");
		av_frame_free(&(decoder->frame));
		swr_free(&(decoder->swr_ctx));
		avcodec_free_context(&(decoder->codecCtx));
		free(decoder);
		ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
		return ret;
	}

	decoder->codecCtx->frame_size = 1024;
	aac->internal_frame_size = decoder->codecCtx->frame_size;

	*ff_decoder = (void *)decoder;

	return 0;
}

int ff_audio_aac_decode_frm(void *ff_decoder, uint8_t *inbuf, int inlen,
		mc_audio_frame_buffer_info_t *outbuf, int *outlen) {
	int ret = -1;
	int max_dst_nb_samples = 0;
	uint8_t **dst_data = NULL;
	int dst_linesize = 0;
	int dst_nb_samples = 0;
	int dst_bufsize = 0;
	ff_audio_aac_decode_t *decoder = (ff_audio_aac_decode_t *)ff_decoder;

	if (!decoder) {
		av_frame_free(&(decoder->frame));
		swr_free(&(decoder->swr_ctx));
		avcodec_free_context(&(decoder->codecCtx));

		ret = HB_MEDIA_ERR_INVALID_INSTANCE;
		return ret;
	}

	decoder->avpkt = av_packet_alloc();
	av_packet_unref(decoder->avpkt);
	if (NULL == decoder->avpkt) {
		av_packet_unref(decoder->avpkt);
		av_frame_free(&(decoder->frame));
		swr_free(&(decoder->swr_ctx));
		avcodec_free_context(&(decoder->codecCtx));

		ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
		return ret;
	}

	if (!inbuf) {
		printf("invalid inbuf data\n");

		av_packet_unref(decoder->avpkt);
		av_frame_free(&(decoder->frame));
		swr_free(&(decoder->swr_ctx));
		avcodec_free_context(&(decoder->codecCtx));

		ret = HB_MEDIA_ERR_INVALID_BUFFER;
		return ret;
	} else if (inlen == 0) {
		printf("invalid input data len\n");

		av_packet_unref(decoder->avpkt);
		av_frame_free(&(decoder->frame));
		swr_free(&(decoder->swr_ctx));
		avcodec_free_context(&(decoder->codecCtx));

		ret = HB_MEDIA_ERR_INVALID_BUFFER;
		return ret;
	} else {
		decoder->avpkt->size = inlen;
		decoder->avpkt->data = inbuf;
	}

	ret = avcodec_send_packet(decoder->codecCtx, decoder->avpkt);
	if (ret < 0) {
		printf("%s error\n", __func__);
		av_packet_unref(decoder->avpkt);
		swr_free(&(decoder->swr_ctx));
		avcodec_free_context(&(decoder->codecCtx));
		av_frame_free(&(decoder->frame));
		ret = HB_MEDIA_ERR_CODING_FAILED;
		return ret;
	}

	ret = avcodec_receive_frame(decoder->codecCtx, decoder->frame);
	if (ret < 0) {
		printf("%s error\n", __func__);
		av_packet_unref(decoder->avpkt);
		swr_free(&(decoder->swr_ctx));
		avcodec_free_context(&(decoder->codecCtx));
		av_frame_free(&(decoder->frame));
		ret = HB_MEDIA_ERR_CODING_FAILED;
		return ret;
	}

	//output codec paramater
	enum AVSampleFormat out_sample_fmt = AV_SAMPLE_FMT_U8;
	switch (decoder->output_fmt) {
	case MC_AV_SAMPLE_FMT_U8:
		out_sample_fmt = AV_SAMPLE_FMT_U8;
		break;
	case MC_AV_SAMPLE_FMT_S16:
		out_sample_fmt = AV_SAMPLE_FMT_S16;
		break;
	default :
		printf("Unsupport resample audio format(%d).\n",
			decoder->output_fmt);
		break;
	}
	int out_sample_rate = decoder->codecCtx->sample_rate;
	int out_channels = decoder->codecCtx->channels;
	if (!decoder->output_channels || !decoder->output_rate) {
		out_channels = decoder->codecCtx->channels;
		out_sample_rate = decoder->codecCtx->sample_rate;
	} else if (decoder->codecCtx->sample_rate != decoder->output_rate ||
		decoder->codecCtx->channels != (int)decoder->output_channels) {
		out_sample_rate = decoder->output_rate;
		out_channels = decoder->output_channels;
	}
	//set options
	av_opt_set_int(decoder->swr_ctx, "in_channel_layout",
		decoder->codecCtx->channel_layout, 0);
	av_opt_set_int(decoder->swr_ctx, "in_sample_rate",
		decoder->codecCtx->sample_rate, 0);
	av_opt_set_sample_fmt(decoder->swr_ctx, "in_sample_fmt",
		decoder->codecCtx->sample_fmt, 0);

	av_opt_set_int(decoder->swr_ctx, "out_channel_layout",
		av_get_default_channel_layout(out_channels), 0);
	av_opt_set_int(decoder->swr_ctx, "out_sample_rate",
		out_sample_rate, 0);
	av_opt_set_sample_fmt(decoder->swr_ctx, "out_sample_fmt",
		out_sample_fmt, 0);

	ret = swr_init(decoder->swr_ctx);
	if (ret < 0) {
		printf("Failed to initialize the resampling context.\n");
		av_packet_unref(decoder->avpkt);
		swr_free(&(decoder->swr_ctx));
		avcodec_free_context(&(decoder->codecCtx));
		av_frame_free(&(decoder->frame));
		return -1;
	}

	dst_nb_samples = max_dst_nb_samples = av_rescale_rnd(
		decoder->frame->nb_samples, out_sample_rate,
		decoder->codecCtx->sample_rate,
		AV_ROUND_UP);
	ret = av_samples_alloc_array_and_samples(&dst_data,
		&dst_linesize, out_channels, dst_nb_samples, out_sample_fmt, 0);
	if (ret < 0) {
		printf("dst_data allocate failed.\n");
		av_packet_unref(decoder->avpkt);
		swr_free(&(decoder->swr_ctx));
		avcodec_free_context(&(decoder->codecCtx));
		av_frame_free(&(decoder->frame));
		if (dst_data)
			av_freep(&dst_data[0]);
		av_freep(&dst_data);
		return -1;
	}

	dst_nb_samples = av_rescale_rnd(swr_get_delay(decoder->swr_ctx,
		decoder->codecCtx->sample_rate) + decoder->frame->nb_samples,
		out_sample_rate, decoder->codecCtx->sample_rate, AV_ROUND_UP);
	if (dst_nb_samples > max_dst_nb_samples) {
		av_freep(&dst_data[0]);
		ret = av_samples_alloc(dst_data, &dst_linesize,
			out_channels, dst_nb_samples, out_sample_fmt, 1);
		if (ret < 0) {
			av_packet_unref(decoder->avpkt);
			swr_free(&(decoder->swr_ctx));
			avcodec_free_context(&(decoder->codecCtx));
			av_frame_free(&(decoder->frame));
			if (dst_data)
				av_freep(&dst_data[0]);
			av_freep(&dst_data);
			return -1;
		}
		max_dst_nb_samples = dst_nb_samples;
	}
	ret = swr_convert(decoder->swr_ctx, dst_data, dst_nb_samples,
			(const uint8_t **)decoder->frame->data,
			decoder->frame->nb_samples);
	if (ret < 0) {
		printf("convert error\n");
		av_packet_unref(decoder->avpkt);
		swr_free(&(decoder->swr_ctx));
		avcodec_free_context(&(decoder->codecCtx));
		av_frame_free(&(decoder->frame));
		if (dst_data)
			av_freep(&dst_data[0]);
		av_freep(&dst_data);
		return -1;
	}
	dst_bufsize = av_samples_get_buffer_size(&dst_linesize,
		out_channels, ret, out_sample_fmt, 1);
	if (dst_bufsize < 0) {
		printf("Could not get sample buffer size(%d).\n", dst_bufsize);
		av_packet_unref(decoder->avpkt);
		swr_free(&(decoder->swr_ctx));
		avcodec_free_context(&(decoder->codecCtx));
		av_frame_free(&(decoder->frame));
		if (dst_data)
			av_freep(&dst_data[0]);
		av_freep(&dst_data);
		return -1;
	}

	memcpy(outbuf->vir_ptr, dst_data[0], dst_bufsize);
	outbuf->sample_rate = (mc_audio_sample_rate_t)out_sample_rate;
	outbuf->sample_fmt = (mc_audio_sample_format_t)out_sample_fmt;
	switch (out_channels) {
	case 1:
		outbuf->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
		break;
	case 2:
		outbuf->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
		break;
	default:
		printf("invalid channel(%d).\n", out_channels);
		break;
	}
	*outlen = dst_bufsize;

	av_freep(&dst_data[0]);
	av_freep(&dst_data);
	av_packet_free(&decoder->avpkt);
	return 0;
}

int ff_audio_aac_close_decoder(void *ff_decoder) {
	ff_audio_aac_decode_t *decoder = (ff_audio_aac_decode_t *)ff_decoder;

	if (!decoder) {
		av_frame_free(&(decoder->frame));
		swr_free(&(decoder->swr_ctx));
		avcodec_free_context(&(decoder->codecCtx));

		return HB_MEDIA_ERR_INVALID_INSTANCE;
	}

	swr_free(&(decoder->swr_ctx));
	avcodec_free_context(&(decoder->codecCtx));
	avcodec_close(decoder->codecCtx);
	if (decoder->frame)
		av_frame_free(&(decoder->frame));

	free(decoder);
	return 0;
}
