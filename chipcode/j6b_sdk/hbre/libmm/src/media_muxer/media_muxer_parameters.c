/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "ffmpeg_media_muxer/ffmpeg_media_muxer.h"
#include "hb_media_error.h"
#include "media_muxer_parameters.h"
#include "media_codec/component/media_codec_video.h"
#include "media_codec/component/media_codec_audio.h"
#include "vdi/vdi_osal.h"

#define FILE_TAG "[MXPARAMS]"

hb_s32 mx_check_muxer_context(const media_muxer_context_t * ctx)
{
	hb_s32 ret = 0;

	if (ctx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL ctx!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (ctx->output_file_name == NULL) {
		VLOG(ERR, "%s Invalid output file name(NULL). Should not be NULL.\n",
			FILE_TAG);
	} else if ((ctx->output_format < MEDIA_MUXER_OUTPUT_FORMAT_DEFAULT) ||
		(ctx->output_format >= MEDIA_MUXER_OUTPUT_FORMAT_TOTAL)) {
		VLOG(ERR, "%s Invalid output format(%d). Should be [%d, %d).\n",
			FILE_TAG, ctx->output_format,
			MEDIA_MUXER_OUTPUT_FORMAT_DEFAULT,
			MEDIA_MUXER_OUTPUT_FORMAT_TOTAL);
	} else {
		ret = 0;
	}

	return ret;
}

hb_s32 mx_check_static_muxer_context(
		const media_muxer_context_t * ctx, hb_string output_file_name,
		mx_output_format_t ouput_format)
{
	hb_s32 ret = 0;

	if (ctx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL ctx!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (ctx->output_file_name != output_file_name) {
		VLOG(ERR, "%s Invalid output file name. It's changed from %s to %s.\n",
			FILE_TAG, output_file_name, ctx->output_file_name);
	} else if (ctx->output_format != ouput_format) {
		VLOG(ERR, "%s Invalid output format. It's changed from %d to %d.\n",
			FILE_TAG, ouput_format, ctx->output_format);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 mx_check_stream_params(const mx_stream_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	switch (params->codec_id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		if (params->numerator <= 0) {
			VLOG(ERR, "%s Invalid numerator. Should be larger than 0.\n",
				FILE_TAG);
		} else if (params->denominator <= 0) {
			VLOG(ERR, "%s Invalid denominator. Should be larger than 0.\n",
				FILE_TAG);
		} else if (params->video_params.bit_rate > RC_H264_MAX_BIT_RATE) {
			VLOG(ERR, "%s Invalid h264 bit rate(%u) parameters. Should be [%d, %d].\n",
				FILE_TAG, params->video_params.bit_rate,
				RC_H264_MIN_BIT_RATE,
				RC_H264_MAX_BIT_RATE);
		} else if ((params->video_params.frame_rate < RC_MIN_FRAME_RATE) ||
			(params->video_params.frame_rate > RC_MAX_FRAME_RATE)) {
			VLOG(ERR, "%s Invalid h264 frame rate(%u) parameters. Should be [%d, %d].\n",
				FILE_TAG, params->video_params.frame_rate,
				RC_MIN_FRAME_RATE, RC_MAX_FRAME_RATE);
		} else if ((params->video_params.pix_fmt != MC_PIXEL_FORMAT_YUV420P) &&
			(params->video_params.pix_fmt != MC_PIXEL_FORMAT_NV12) &&
			(params->video_params.pix_fmt != MC_PIXEL_FORMAT_NV21)) {
			VLOG(ERR, "%s Invalid h264 pixel format(%d). Should be [%d, %d].\n",
				FILE_TAG, params->video_params.pix_fmt,
				MC_PIXEL_FORMAT_YUV420P,
				MC_PIXEL_FORMAT_NV21);
		} else if ((params->video_params.width < H264_MIN_ENC_PIX_WIDTH) ||
			(params->video_params.width > H264_MAX_ENC_PIX_WIDTH) ||
			((params->video_params.width % H264_PIX_SIZE_ALIGN) != 0)) {
			VLOG(ERR, "%s Invalid h264 width(%d). Should be [%d, %d] and align with %d.\n",
				FILE_TAG, params->video_params.width,
				H264_MIN_ENC_PIX_WIDTH,
				H264_MAX_ENC_PIX_WIDTH,
				H264_PIX_SIZE_ALIGN);
		} else if ((params->video_params.height < H264_MIN_ENC_PIX_HEIGHT) ||
			(params->video_params.height > H264_MAX_ENC_PIX_HEIGHT) ||
			((params->video_params.height % H264_PIX_SIZE_ALIGN) != 0)) {
			VLOG(ERR, "%s Invalid h264 height(%d). Should be [%d, %d] and align with %d.\n",
				FILE_TAG, params->video_params.height,
				H264_MIN_ENC_PIX_HEIGHT,
				H264_MAX_ENC_PIX_HEIGHT,
				H264_PIX_SIZE_ALIGN);
		} else if ((hb_u32)params->video_params.intra_period > RC_MAX_INTRA_PERIOD) {
			VLOG(ERR, "%s Invalid h264 intra period(%u) parameters. Should be [%d, %d].\n",
				FILE_TAG, params->video_params.intra_period,
				RC_MIN_INTRA_PERIOD, RC_MAX_INTRA_PERIOD);
		} else {
			ret = 0;
		}
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		if (params->numerator <= 0) {
			VLOG(ERR, "%s Invalid numerator. Should be larger than 0.\n",
				FILE_TAG);
		} else if (params->denominator <= 0) {
			VLOG(ERR, "%s Invalid denominator. Should be larger than 0.\n",
				FILE_TAG);
		} else if (params->video_params.bit_rate > RC_H265_MAX_BIT_RATE) {
			VLOG(ERR, "%s Invalid h265 bit rate(%u) parameters. Should be [%d, %d].\n",
				FILE_TAG, params->video_params.bit_rate,
				RC_H265_MIN_BIT_RATE,
				RC_H265_MAX_BIT_RATE);
		} else if ((params->video_params.frame_rate < RC_MIN_FRAME_RATE) ||
			(params->video_params.frame_rate > RC_MAX_FRAME_RATE)) {
			VLOG(ERR, "%s Invalid h265 frame rate(%u) parameters. Should be [%d, %d].\n",
				FILE_TAG, params->video_params.frame_rate,
				RC_MIN_FRAME_RATE, RC_MAX_FRAME_RATE);
		} else if ((params->video_params.pix_fmt != MC_PIXEL_FORMAT_YUV420P) &&
			(params->video_params.pix_fmt != MC_PIXEL_FORMAT_NV12) &&
			(params->video_params.pix_fmt != MC_PIXEL_FORMAT_NV21)) {
			VLOG(ERR, "%s Invalid h265 pixel format(%d). Should be [%d, %d].\n",
				FILE_TAG, params->video_params.pix_fmt,
				MC_PIXEL_FORMAT_YUV420P,
				MC_PIXEL_FORMAT_NV21);
		} else if ((params->video_params.width < H265_MIN_ENC_PIX_WIDTH) ||
			(params->video_params.width > H265_MAX_ENC_PIX_WIDTH) ||
			((params->video_params.width % H265_PIX_SIZE_ALIGN) != 0)) {
			VLOG(ERR, "%s Invalid h265 width(%d). Should be [%d, %d] and align with %d.\n",
				FILE_TAG, params->video_params.width,
				H265_MIN_ENC_PIX_WIDTH,
				H265_MAX_ENC_PIX_WIDTH,
				H265_PIX_SIZE_ALIGN);
		} else if ((params->video_params.height < H265_MIN_ENC_PIX_HEIGHT) ||
			(params->video_params.height > H265_MAX_ENC_PIX_HEIGHT) ||
			((params->video_params.height % H265_PIX_SIZE_ALIGN) != 0)) {
			VLOG(ERR, "%s Invalid h265 height(%d). Should be [%d, %d] and align with %d.\n",
				FILE_TAG, params->video_params.height,
				H265_MIN_ENC_PIX_HEIGHT,
				H265_MAX_ENC_PIX_HEIGHT,
				H265_PIX_SIZE_ALIGN);
		} else if ((hb_u32)params->video_params.intra_period > RC_MAX_INTRA_PERIOD) {
			VLOG(ERR, "%s Invalid h265 intra period(%u) parameters. Should be [%d, %d].\n",
				FILE_TAG, params->video_params.intra_period,
				RC_MIN_INTRA_PERIOD, RC_MAX_INTRA_PERIOD);
		} else {
			ret = 0;
		}
		break;
	case MEDIA_CODEC_ID_AAC:
		if (params->numerator <= 0) {
			VLOG(ERR, "%s Invalid numerator. Should be larger than 0.\n",
				FILE_TAG);
		} else if (params->denominator <= 0) {
			VLOG(ERR, "%s Invalid denominator. Should be larger than 0.\n",
				FILE_TAG);
		} else if (((uint64_t)params->audio_params.bit_rate <= AUDIO_ENC_MIN_BIT_RATE) ||
			((uint64_t)params->audio_params.bit_rate > AUDIO_ENC_MAX_BIT_RATE)) {
			VLOG(ERR, "%s Invalid audio bit rate(%lld) parameters. Should be (%d, %d].\n",
				FILE_TAG, params->audio_params.bit_rate, AUDIO_ENC_MIN_BIT_RATE,
				AUDIO_ENC_MAX_BIT_RATE);
		} else if ((params->audio_params.sample_fmt > MC_AV_SAMPLE_FMT_S64P) ||
			(params->audio_params.sample_fmt <= MC_AV_SAMPLE_FMT_NONE)) {
			VLOG(ERR, "%s Invalid audio sample format(%d). Should be [%d, %d].\n",
				FILE_TAG, params->audio_params.sample_fmt, MC_AV_SAMPLE_FMT_U8,
				MC_AV_SAMPLE_FMT_S64P);
		} else if ((params->audio_params.sample_rate < MC_AV_SAMPLE_RATE_7350) ||
			(params->audio_params.sample_rate > MC_AV_SAMPLE_RATE_96000)) {
			VLOG(ERR, "%s Invalid audio sample rate(%d). Should be [%d, %d].\n",
				FILE_TAG, params->audio_params.sample_rate, MC_AV_SAMPLE_RATE_7350,
				MC_AV_SAMPLE_RATE_96000);
		} else if ((params->audio_params.channel_layout != MC_AV_CHANNEL_LAYOUT_MONO) &&
			(params->audio_params.channel_layout != MC_AV_CHANNEL_LAYOUT_STEREO)) {
			VLOG(ERR, "%s Invalid audio channel layout(%d). Should be %d or %d.\n",
				FILE_TAG, params->audio_params.channel_layout, MC_AV_CHANNEL_LAYOUT_MONO,
				MC_AV_CHANNEL_LAYOUT_STEREO);
		} else if ((params->audio_params.channels != AUDIO_ENC_DEFAULT_CHANNEL_CNT) &&
			(params->audio_params.channels != AUDIO_ENC_MAX_CHANNEL_CNT)) {
			VLOG(ERR, "%s Invalid audio channel count(%d). Should be %d or %d.\n",
				FILE_TAG, params->audio_params.channels, AUDIO_ENC_DEFAULT_CHANNEL_CNT,
				AUDIO_ENC_MAX_CHANNEL_CNT);
		} else {
			ret = 0;
		}
		break;
	case MEDIA_CODEC_ID_FLAC:
		if (params->numerator <= 0) {
			VLOG(ERR, "%s Invalid numerator. Should be larger than 0.\n",
				FILE_TAG);
		} else if (params->denominator <= 0) {
			VLOG(ERR, "%s Invalid denominator. Should be larger than 0.\n",
				FILE_TAG);
		} else if (((uint64_t)params->audio_params.bit_rate <= AUDIO_ENC_MIN_BIT_RATE) ||
			((uint64_t)params->audio_params.bit_rate > AUDIO_ENC_MAX_BIT_RATE)) {
			VLOG(ERR, "%s Invalid audio bit rate(%lld) parameters. Should be (%d, %d].\n",
				FILE_TAG, params->audio_params.bit_rate, AUDIO_ENC_MIN_BIT_RATE,
				AUDIO_ENC_MAX_BIT_RATE);
		} else if ((params->audio_params.sample_fmt > MC_AV_SAMPLE_FMT_S64P) ||
			(params->audio_params.sample_fmt <= MC_AV_SAMPLE_FMT_NONE)) {
			VLOG(ERR, "%s Invalid audio sample format(%d). Should be [%d, %d].\n",
				FILE_TAG, params->audio_params.sample_fmt, MC_AV_SAMPLE_FMT_U8,
				MC_AV_SAMPLE_FMT_S64P);
		} else if ((params->audio_params.sample_rate < MC_AV_SAMPLE_RATE_8000) ||
			(params->audio_params.sample_rate > MC_AV_SAMPLE_RATE_96000)) {
			VLOG(ERR, "%s Invalid audio sample rate(%d). Should be [%d, %d].\n",
				FILE_TAG, params->audio_params.sample_rate, MC_AV_SAMPLE_RATE_8000,
				MC_AV_SAMPLE_RATE_96000);
		} else if ((params->audio_params.channel_layout != MC_AV_CHANNEL_LAYOUT_MONO) &&
			(params->audio_params.channel_layout != MC_AV_CHANNEL_LAYOUT_STEREO)) {
			VLOG(ERR, "%s Invalid audio channel layout(%d). Should be %d or %d.\n",
				FILE_TAG, params->audio_params.channel_layout, MC_AV_CHANNEL_LAYOUT_MONO,
				MC_AV_CHANNEL_LAYOUT_STEREO);
		} else if ((params->audio_params.channels != AUDIO_ENC_DEFAULT_CHANNEL_CNT) &&
			(params->audio_params.channels != AUDIO_ENC_MAX_CHANNEL_CNT)) {
			VLOG(ERR, "%s Invalid audio channel count(%d). Should be %d or %d.\n",
				FILE_TAG, params->audio_params.channels, AUDIO_ENC_DEFAULT_CHANNEL_CNT,
				AUDIO_ENC_MAX_CHANNEL_CNT);
		} else {
			ret = 0;
		}
		break;
	case MEDIA_CODEC_ID_MOV_TEXT:
		ret = 0;
		break;
	default:
		VLOG(ERR, "%s Invalid codec id(%d). Should be %d, %d, %d, %d or %d.\n",
			FILE_TAG, params->codec_id, MEDIA_CODEC_ID_H264,
			MEDIA_CODEC_ID_H265, MEDIA_CODEC_ID_AAC,
			MEDIA_CODEC_ID_FLAC, MEDIA_CODEC_ID_MOV_TEXT);
		break;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 mx_check_muxer_stream_buffer(const mx_stream_t * buf)
{
	hb_s32 ret = 0;

	if (buf == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL buf!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((buf->is_audio != (hb_s32)FF_MEDIA_MUXER_STREAM_TYPE_VIDEO) &&
		(buf->is_audio != (hb_s32)FF_MEDIA_MUXER_STREAM_TYPE_AUDIO) &&
		(buf->is_audio != (hb_s32)FF_MEDIA_MUXER_STREAM_TYPE_SUBTITLE)) {
		VLOG(ERR, "%s Invalid is_audio flag(%d). Should be %d or %d or %d.\n",
			FILE_TAG, buf->is_audio, FF_MEDIA_MUXER_STREAM_TYPE_VIDEO,
			FF_MEDIA_MUXER_STREAM_TYPE_AUDIO,
			FF_MEDIA_MUXER_STREAM_TYPE_SUBTITLE);
	} else if (buf->vir_ptr == NULL) {
		VLOG(ERR, "%s Invalid buffer virtual address(NULL). Should not be NULL.\n",
			FILE_TAG);
	} else if (buf->size == 0U) {
		VLOG(ERR, "%s Invalid buffer size (0). Should not be 0.\n",
			FILE_TAG);
	} else if ((buf->is_key_frame != TRUE) &&
		(buf->is_key_frame != FALSE)) {
		VLOG(ERR, "%s Invalid is_key_frame flag(%d). Should be %d or %d.\n",
			FILE_TAG, buf->is_key_frame, FALSE, TRUE);
	} else if ((buf->is_audio == (hb_s32)FF_MEDIA_MUXER_STREAM_TYPE_SUBTITLE) &&
		(buf->size > MAX_MEDIA_MUXER_SUBTITLE_SIZE)) {
		VLOG(ERR, "%s Invalid buffer size (%u). Should be [%u, %u].\n",
			FILE_TAG, buf->size, 0, MAX_MEDIA_MUXER_SUBTITLE_SIZE);
	} else {
		ret = 0;
	}

	return ret;
}
