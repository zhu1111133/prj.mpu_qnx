/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef FFMPEG_AUDIO_CODEC_G711_H
#define FFMPEG_AUDIO_CODEC_G711_H

#include <stdio.h>
#include "libswresample/swresample.h"
#include "libavutil/frame.h"
#include "libavformat/avformat.h"
#include "libavcodec/avcodec.h"
#include "hb_media_codec.h"

#ifdef __cplusplus
extern "C" {
#endif				//__cplusplus

	typedef struct ff_audio_g711_encode_t {
		AVCodecContext *codecCtx;
		AVFormatContext *pFormatCtx;
		AVOutputFormat *fmt;
		AVStream *audio_st;
		const AVCodec *pCodec;
		AVFrame *frame;
		AVPacket *avpkt;
		SwrContext *swr_ctx;
		uint8_t *frame_buf;
		int32_t size;
		mc_audio_sample_format_t sample_fmt;
		int32_t tag;
		int64_t pts;
	} ff_audio_g711_encode_t;

	typedef struct ff_audio_g711_decode_t {
		AVCodecContext *codecCtx;
		AVFrame *frame;
		AVPacket *avpkt;
		SwrContext *swr_ctx;
		AVFormatContext *pFormatCtx;
	} ff_audio_g711_decode_t;

	int32_t ff_audio_alaw_open_encoder(void *ff_encoder_param,
			void **ff_encoder);
	int32_t ff_audio_mulaw_open_encoder(void *ff_encoder_param,
			void **ff_encoder);
	int32_t ff_audio_g711_encode_frm(void *ff_encoder,
			mc_audio_frame_buffer_info_t *audio_frame,
			uint8_t *outbuf, int32_t *outlen);
	int32_t ff_audio_g711_close_encoder(void *ff_encoder);

	int32_t ff_audio_alaw_open_decoder(void *ff_decoder_param,
			void **ff_decoder);
	int32_t ff_audio_mulaw_open_decoder(void *ff_decoder_param,
			void **ff_decoder);
	int32_t ff_audio_g711_decode_frm(void *ff_decoder, uint8_t *inbuf,
			int32_t inlen, mc_audio_frame_buffer_info_t *outbuf,
			int32_t *outlen);
	int32_t ff_audio_g711_close_decoder(void *ff_decoder);  //
#ifdef __cplusplus
}
#endif				// __cplusplus
#endif				// FFMPEG_AUDIO_CODEC_G711_H
