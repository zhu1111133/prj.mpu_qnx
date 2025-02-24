/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __FFMPEG_AUDIO_CODEC_FLAC_H__
#define __FFMPEG_AUDIO_CODEC_FLAC_H__

#include <stdio.h>
#include "libswresample/swresample.h"
#include "libavutil/frame.h"
#include "libavformat/avformat.h"
#include "libavcodec/avcodec.h"
#include "hb_media_codec.h"

#ifdef __cplusplus
extern "C" {
#endif				//__cplusplus

	typedef struct ff_audio_flac_encode_t {
		AVCodecContext *codecCtx;
		AVFormatContext *pFormatCtx;
		AVOutputFormat *fmt;
		AVStream *audio_st;
		AVCodec *pCodec;
		AVFrame *frame;
		AVPacket *avpkt;
		SwrContext *swr_ctx;
		uint8_t *frame_buf;
		int size;
		mc_audio_sample_format_t sample_fmt;
		int64_t pts;
		int tag;
	} ff_audio_flac_encode_t;

	typedef struct ff_audio_flac_decode_t {
		AVCodecContext *pCodecCtx;
		AVFrame *pFrame;
		AVPacket avpkt;
		SwrContext *swr_ctx;
		AVFormatContext *pFormatCtx;
	} ff_audio_flac_decode_t;

	int ff_audio_flac_open_encoder(void *ff_encoder_param,
			void **ff_encoder);
	int ff_audio_flac_encode_frm(void *ff_encoder,
			mc_audio_frame_buffer_info_t *audio_frame,
			uint8_t *outbuf, int *outlen);
	int ff_audio_flac_close_encoder(void *ff_encoder);

	int ff_audio_flac_open_decoder(void *ff_decoder_param,
			void **ff_decoder);
	int ff_audio_flac_decode_frm(void *ff_decoder, uint8_t *inbuf,
			int inlen, mc_audio_frame_buffer_info_t *outbuf,
			int *outlen);
	int ff_audio_flac_get_frm_info(void *ff_decoder, void *ff_info);
	int ff_audio_flac_close_decoder(void *ff_decoder);
#ifdef __cplusplus
}
#endif				//__cplusplus
#endif				//__FFMPEG_AUDIO_CODEC_FLAC_H__
