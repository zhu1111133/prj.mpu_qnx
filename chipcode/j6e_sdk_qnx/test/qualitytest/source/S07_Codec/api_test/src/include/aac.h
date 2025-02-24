/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef TEST_SRC_INCLUDE_AAC_H_
#define TEST_SRC_INCLUDE_AAC_H_

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif
#include "libswresample/swresample.h"
#include "libavutil/frame.h"
#include "libavformat/avformat.h"
#include "libavcodec/avcodec.h"
#ifdef __cplusplus
}
#endif

#include "hb_media_codec.h"

#ifdef __cplusplus
extern "C" {
#endif				//__cplusplus

	typedef struct ff_audio_aac_encode_t {
		AVCodecContext *codecCtx;
		AVFormatContext *pFormatCtx;
		AVStream *audio_st;
		AVCodec *pCodec;
		AVFrame *frame;
		AVPacket *avpkt;
		SwrContext *swr_ctx;
		uint8_t *frame_buf;
		int size;
		mc_audio_sample_format_t sample_fmt;
		int tag;
		int64_t pts;
	} ff_audio_aac_encode_t;

	typedef struct ff_audio_aac_decode_t {
		AVCodecContext *codecCtx;
		AVFrame *frame;
		AVPacket *avpkt;
		SwrContext *swr_ctx;
		AVFormatContext *pFormatCtx;
		mc_audio_sample_format_t output_fmt;
		mc_audio_sample_rate_t output_rate;
		hb_u32 output_channels;
	} ff_audio_aac_decode_t;

	int ff_audio_aac_open_encoder(void *ff_encoder_param,
			void **ff_encoder);
	int ff_audio_aac_encode_frm(void *ff_encoder,
			mc_audio_frame_buffer_info_t *audio_frame,
			uint8_t *outbuf, int *outlen);
	int ff_audio_aac_close_encoder(void *ff_encoder);

	int ff_audio_aac_open_decoder(void *ff_decoder_param,
			void **ff_decoder);
	int ff_audio_aac_decode_frm(void *ff_decoder, uint8_t *inbuf,
			int inlen, mc_audio_frame_buffer_info_t *outbuf,
			int *outlen);
	int ff_audio_aac_get_frm_info(void *ff_decoder, void *ff_info);
	int ff_audio_aac_close_decoder(void *ff_decoder);
#ifdef __cplusplus
}
#endif				//__cplusplus
#endif				//TEST_SRC_INCLUDE_AAC_H_
