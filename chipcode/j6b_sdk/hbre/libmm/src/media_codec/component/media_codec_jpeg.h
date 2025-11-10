/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __MEDIA_CODEC_JPEG_H__
#define __MEDIA_CODEC_JPEG_H__

#include "inc/hb_media_codec.h"
#include "utils/main_helper.h"

// JPEG parameters restriction
#define JPEG_MIN_ENC_PIX_WIDTH              32
#define JPEG_MAX_ENC_PIX_WIDTH              8192
#define JPEG_MIN_ENC_PIX_HEIGHT             32
#define JPEG_MAX_ENC_PIX_HEIGHT             8192
#define JPEG_MIN_DEC_PIX_WIDTH              32
#define JPEG_MAX_DEC_PIX_WIDTH              8192
#define JPEG_MIN_DEC_PIX_HEIGHT             32
#define JPEG_MAX_DEC_PIX_HEIGHT             8192

#define JPG_BS_SIZE_ALIGNMENT           4096U
#define JPG_MIN_BS_SIZE                 8192U
#define JPG_DEFAULT_BS_SIZE             (10*1024*1024)
#define JPG_MAX_BS_SIZE                 INT_MAX

// MJPEG parameters
#define MJPEG_CHROMA_MIN_QUANT              0
#define MJPEG_CHROMA_MAX_QUANT              255

// JPEG parameters
#define JPEG_CHROMA_MIN_QUANT               0
#define JPEG_CHROMA_MAX_QUANT               255
#define JPEG_QUALITY_FACTOR_MIN_VALUE       0
#define JPEG_QUALITY_FACTOR_MAX_VALUE       100U
#define JPEG_QUALITY_FACTOR_DEFAULT_VALUE   50

// MJPEG rate control parameters restriction
#define RC_MIN_MJPEG_QUALITY_FACTOR         0
#define RC_DEFAULT_MJPEG_QUALITY_FACTOR     50
#define RC_MAX_MJPEG_QUALITY_FACTOR         100U

#define JPEG_ROTATION_HEIGHT_ALIGNMENT      16
#define JPEG_CROP_START_POINT_ALIGNMENT     8U

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	media_codec_id_t mc_video_get_jpeg_base_type(media_codec_id_t codec_id);
#else
	#define mc_video_get_jpeg_base_type(codec_id)	(codec_id)
#endif
	void mc_video_get_default_mjpeg_fixqp_params(
			mc_mjpeg_fix_qp_params_t * params);
	Int32 mc_video_check_mjpeg_fixqp_params(
			const mc_mjpeg_fix_qp_params_t * params);
	Int32 mc_video_check_mjpegenc_params(
			const mc_video_codec_enc_params_t * params);
	Int32 mc_video_check_mjpeg_slice_params(
			const mc_video_slice_params_t * params,
			media_codec_id_t id, Int32 width, Int32 height);
	Int32 mc_video_check_jpegenc_params(
			const mc_video_codec_enc_params_t * params);
	Int32 mc_video_check_mjpegdec_params(
			const mc_video_codec_dec_params_t * params);
	Int32 mc_video_check_jpegdec_params(
			const mc_video_codec_dec_params_t * params);
	void mc_video_get_default_mjpegenc_params(
			mc_video_codec_enc_params_t * params);
	void mc_video_get_default_jpegenc_params(
			mc_video_codec_enc_params_t * params);
	void mc_video_get_default_mjpegdec_params(
			mc_video_codec_dec_params_t * params);
	void mc_video_get_default_jpegdec_params(
			mc_video_codec_dec_params_t * params);
	Int32 mc_video_get_internal_format(JpgEncConfig * inputEncConfig,
			mc_video_codec_enc_params_t *enc_params);
	Int32 mc_video_setup_jpgenc_params(
			media_codec_context_t * ctx,
			JpgEncOpenParam * params,
			JpgEncConfig * inputEncConfig);
	Int32 mc_video_setup_jpgdec_params(
			media_codec_context_t * ctx,
			JpgDecOpenParam * params,
			JpgDecConfig * inputDecConfig);
	Int32 mc_video_check_mjpeg_params(
			const mc_mjpeg_enc_params_t * params,
			Int32 width, Int32 height);
	void mc_video_get_default_mjpeg_params(
			mc_mjpeg_enc_params_t * params);
	Int32 mc_video_check_jpeg_params(
			const mc_jpeg_enc_params_t * params,
			Int32 width, Int32 height,
			JpgFrameFormat sourceSubsample,
			mc_rotate_degree_t rotation);
	void mc_video_get_default_jpeg_params(
			mc_jpeg_enc_params_t * params);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* __MEDIA_CODEC_JPEG_H__ */
