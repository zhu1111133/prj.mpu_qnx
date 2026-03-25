/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include "hb_media_error.h"
#include "media_codec/component/media_codec_video.h"
#include "media_codec/component/media_codec_jpeg.h"

#define FILE_TAG "[MCJPEG]"

/**
 * Purpose: JPU debug path
 * Value:
 * Range: media_codec_jpeg.c
 * Attention: NA
 */
#ifdef CONFIG_HOBOT_CODEC_PAC
static const char g_jpu_debug_path[MAX_FILE_PATH] =
	"/sys/module/hobot_ep_dev/parameters/jpu_debug_info";
#else
static const char g_jpu_debug_path[MAX_FILE_PATH] =
	"/sys/module/hobot_jpu/parameters/jpu_debug_info";
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
media_codec_id_t mc_video_get_jpeg_base_type(media_codec_id_t codec_id)
{
	media_codec_id_t ret = codec_id;
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if ((codec_id == MEDIA_CODEC_ID_JPEG_HW1) ||
			(codec_id == MEDIA_CODEC_ID_JPEG_HW2)) {
		ret = MEDIA_CODEC_ID_JPEG;
	} else if ((codec_id == MEDIA_CODEC_ID_MJPEG_HW1) ||
			(codec_id == MEDIA_CODEC_ID_MJPEG_HW2)) {
		ret = MEDIA_CODEC_ID_MJPEG;
	}
	return ret;
}
#endif

/* code review E1: No need to return value */
void mc_video_get_default_mjpeg_fixqp_params(mc_mjpeg_fix_qp_params_t * params)
{
	if (params != NULL) {
		params->frame_rate = RC_DEFAULT_FRAME_RATE;
		params->quality_factor = RC_DEFAULT_MJPEG_QUALITY_FACTOR;
	}
}

static inline hb_u32 get_max_restart_interval(hb_s32 width, hb_s32 height)
{
	return (uint32_t)((((uint32_t)width + 15U) >> 4U) * (((uint32_t)height + 15U) >> 4U) * 2U);
}

Int32 mc_video_check_mjpeg_fixqp_params(const mc_mjpeg_fix_qp_params_t * params)
{
	hb_s32 ret;

	if (params == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->frame_rate < RC_MIN_FRAME_RATE) ||
		(params->frame_rate > RC_MAX_FRAME_RATE)) {
		JLOG(ERR, "%s Invalid mjpeg frame rate(%u) parameters. Should be [%u, %u].\n",
			FILE_TAG, params->frame_rate,
			RC_MIN_FRAME_RATE, RC_MAX_FRAME_RATE);
	} else if (params->quality_factor > RC_MAX_MJPEG_QUALITY_FACTOR) {
		JLOG(ERR, "%s Invalid mjpeg quality factor(%u) parameters. Should be [%u, %u].\n",
			FILE_TAG, params->quality_factor,
			RC_MIN_MJPEG_QUALITY_FACTOR, RC_MAX_MJPEG_QUALITY_FACTOR);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_mjpegenc_params(const mc_video_codec_enc_params_t * params)
{
	hb_s32 ret;
	hb_u32 expected_rst;

	if (params == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	expected_rst = get_max_restart_interval(params->width, params->height);
	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	// check width and height
	if ((params->width < JPEG_MIN_ENC_PIX_WIDTH) ||
		(params->width > JPEG_MAX_ENC_PIX_WIDTH)) {
		JLOG(ERR, "%s Invalid mjpeg width(%d). Should be [%d, %d].\n",
			FILE_TAG, params->width,
			JPEG_MIN_ENC_PIX_WIDTH, JPEG_MAX_ENC_PIX_WIDTH);
	} else if ((params->height < JPEG_MIN_ENC_PIX_HEIGHT) ||
		(params->height > JPEG_MAX_ENC_PIX_HEIGHT)) {
		JLOG(ERR, "%s Invalid mjpeg height(%d). Should be [%d, %d].\n",
			FILE_TAG, params->height,
			JPEG_MIN_ENC_PIX_HEIGHT, JPEG_MAX_ENC_PIX_HEIGHT);
#ifdef X3
	} else if ((params->pix_fmt <= MC_PIXEL_FORMAT_NONE) ||
		(params->pix_fmt >= MC_PIXEL_FORMAT_YUV444) &&
		(params->pix_fmt != MC_PIXEL_FORMAT_YUV400)) {
		JLOG(ERR, "%s Invalid mjpeg pixel format(%d). Should be [%d, %d] or %d.\n",
			FILE_TAG, params->pix_fmt, MC_PIXEL_FORMAT_YUV420P,
			MC_PIXEL_FORMAT_VYUY422, MC_PIXEL_FORMAT_YUV400);
#else
	} else if ((params->pix_fmt <= MC_PIXEL_FORMAT_NONE) ||
		(params->pix_fmt >= MC_PIXEL_FORMAT_TOTAL)) {
		JLOG(ERR, "%s Invalid jpeg pixel format(%d). Should be [%d, %d]\n",
			FILE_TAG, params->pix_fmt,
			MC_PIXEL_FORMAT_YUV420P, MC_PIXEL_FORMAT_YUV400);
#endif
	} else if ((params->bitstream_buf_count < MIN_ENC_BITSTREAM_BUF_CNT) ||
		(params->bitstream_buf_count > MAX_ENC_BITSTREAM_BUF_CNT)) {
		JLOG(ERR, "%s Invalid mjpeg bitstream buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->bitstream_buf_count,
			MIN_ENC_BITSTREAM_BUF_CNT, MAX_ENC_BITSTREAM_BUF_CNT);
	} else if (((params->bitstream_buf_size < (uint32_t)JPG_MIN_BS_SIZE) &&
		(params->bitstream_buf_size != 0U))||
		(params->bitstream_buf_size > (uint32_t)JPG_MAX_BS_SIZE) ||
		(params->bitstream_buf_size % JPG_BS_SIZE_ALIGNMENT != 0U)) {
		JLOG(ERR, "%s Invalid mjpeg bitstream buffer size(%u). Should be "
			"[%u, %u] and aligned with %d.\n",
			FILE_TAG, params->bitstream_buf_size,
			JPG_MIN_BS_SIZE, JPG_MAX_BS_SIZE, JPG_BS_SIZE_ALIGNMENT);
	} else if ((params->frame_buf_count < MIN_ENC_FRAME_BUF_CNT) ||
		(params->frame_buf_count > MAX_ENC_FRAME_BUF_CNT)) {
		JLOG(ERR, "%s Invalid mjpeg frame buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->frame_buf_count,
			MIN_ENC_FRAME_BUF_CNT, MAX_ENC_FRAME_BUF_CNT);
	} else if ((params->external_frame_buf != TRUE) &&
		(params->external_frame_buf != FALSE)) {
		JLOG(ERR, "%s Invalid mjpeg external framebuffer flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->external_frame_buf, FALSE, TRUE);
	} else if (params->rc_params.mode != MC_AV_RC_MODE_MJPEGFIXQP) {
		JLOG(ERR, "%s Invalid mjpeg rate control mode.\n", FILE_TAG);
	} else if (mc_video_check_rate_control_params(&(params->rc_params), params->width,
		params->height, PRODUCT_ID_NONE) != 0) {
		JLOG(ERR, "%s Invalid mjpeg rate control parameters.\n", FILE_TAG);
	} else if ((params->rot_degree < MC_CCW_0) ||
		(params->rot_degree > MC_CCW_270)) {
		JLOG(ERR, "%s Invalid mjpeg rotation degree(%d). Should be [%d, %d].\n",
			FILE_TAG, params->rot_degree,
			MC_CCW_0, MC_CCW_270);
	} else if ((params->mir_direction < MC_DIRECTION_NONE) ||
		(params->mir_direction > MC_HOR_VER)) {
		JLOG(ERR, "%s Invalid mjpeg mirror direction(%d). Should be [%d, %d].\n",
			FILE_TAG, params->mir_direction,
			MC_DIRECTION_NONE, MC_HOR_VER);
	} else if ((params->frame_cropping_flag != 1U) &&
		(params->frame_cropping_flag != 0U)) {
		JLOG(ERR, "%s Invalid mjpeg frame cropping flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->frame_cropping_flag,
			FALSE, TRUE);
	} else if ((params->frame_cropping_flag != 0U) &&
		((params->crop_rect.width <= 0U) || (params->crop_rect.height <= 0U) ||
		(params->crop_rect.x_pos + params->crop_rect.width > (uint32_t)params->width) ||
		(params->crop_rect.y_pos + params->crop_rect.height > (uint32_t)params->height) ||
		(params->crop_rect.x_pos % JPEG_CROP_START_POINT_ALIGNMENT != 0U) ||
		(params->crop_rect.y_pos % JPEG_CROP_START_POINT_ALIGNMENT != 0U))) {
		JLOG(ERR, "%s Invalid mjpeg crop info(%d, %d, %d, %d). "
			"Should be in (%d, %d, %d, %d), x and y should be aligned with %d.\n",
			FILE_TAG, params->crop_rect.x_pos, params->crop_rect.y_pos,
			params->crop_rect.width, params->crop_rect.height,
			0, 0, params->width, params->height,
			JPEG_CROP_START_POINT_ALIGNMENT);
	} else if ((params->enable_user_pts != TRUE) &&
		(params->enable_user_pts != FALSE)) {
		JLOG(ERR, "%s Invalid mjpeg enable_user_pts flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->enable_user_pts,
			FALSE, TRUE);
	} else if (params->mjpeg_enc_config.restart_interval > expected_rst) {
		JLOG(ERR, "%s Invalid mjpeg restart interval(%u). Should be [%u, %u].\n",
			FILE_TAG, params->mjpeg_enc_config.restart_interval,
			0, expected_rst);
	} else if ((params->mjpeg_enc_config.huff_table_valid != TRUE) &&
		(params->mjpeg_enc_config.huff_table_valid != FALSE)) {
		JLOG(ERR, "%s Invalid mjpeg huffman table valid flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->mjpeg_enc_config.huff_table_valid,
			FALSE, TRUE);
	} else if ((params->mjpeg_enc_config.extended_sequential != TRUE) &&
		(params->mjpeg_enc_config.extended_sequential != FALSE)) {
		JLOG(ERR, "%s Invalid mjpeg extended sequential flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->mjpeg_enc_config.extended_sequential,
			FALSE, FALSE);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_jpegenc_params(const mc_video_codec_enc_params_t * params)
{
	hb_s32 ret = 0;
	hb_u32 expected_rst;

	if (params == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	expected_rst = get_max_restart_interval(params->width, params->height);
	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	// check width and height
	if ((params->width < JPEG_MIN_ENC_PIX_WIDTH) ||
		(params->width > JPEG_MAX_ENC_PIX_WIDTH)) {
		JLOG(ERR, "%s Invalid jpeg width(%d). Should be [%d, %d].\n",
			FILE_TAG, params->width,
			JPEG_MIN_ENC_PIX_WIDTH, JPEG_MAX_ENC_PIX_WIDTH);
	} else if ((params->height < JPEG_MIN_ENC_PIX_HEIGHT) ||
		(params->height > JPEG_MAX_ENC_PIX_HEIGHT)) {
		JLOG(ERR, "%s Invalid jpeg height(%d). Should be [%d, %d].\n",
			FILE_TAG, params->height,
			JPEG_MIN_ENC_PIX_HEIGHT, JPEG_MAX_ENC_PIX_HEIGHT);
#ifdef X3
	} else if ((params->pix_fmt <= MC_PIXEL_FORMAT_NONE) ||
		((params->pix_fmt >= MC_PIXEL_FORMAT_YUV444) &&
		(params->pix_fmt != MC_PIXEL_FORMAT_YUV400))) {
		JLOG(ERR, "%s Invalid jpeg pixel format(%d). Should be [%d, %d] or %d.\n",
			FILE_TAG, params->pix_fmt, MC_PIXEL_FORMAT_YUV420P,
			MC_PIXEL_FORMAT_VYUY422, MC_PIXEL_FORMAT_YUV400);
#else
	} else if ((params->pix_fmt <= MC_PIXEL_FORMAT_NONE) ||
		(params->pix_fmt >= MC_PIXEL_FORMAT_TOTAL)) {
		JLOG(ERR, "%s Invalid jpeg pixel format(%d). Should be [%d, %d]\n",
			FILE_TAG, params->pix_fmt,
			MC_PIXEL_FORMAT_YUV420P, MC_PIXEL_FORMAT_YUV400);
#endif
	} else if ((params->bitstream_buf_count < MIN_ENC_BITSTREAM_BUF_CNT) ||
		(params->bitstream_buf_count > MAX_ENC_BITSTREAM_BUF_CNT)) {
		JLOG(ERR, "%s Invalid jpeg bitstream buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->bitstream_buf_count,
			MIN_ENC_BITSTREAM_BUF_CNT, MAX_ENC_BITSTREAM_BUF_CNT);
	} else if (((params->bitstream_buf_size < JPG_MIN_BS_SIZE) && 
		(params->bitstream_buf_size != 0U)) ||
		(params->bitstream_buf_size > (uint32_t)JPG_MAX_BS_SIZE) ||
		(params->bitstream_buf_size % JPG_BS_SIZE_ALIGNMENT != 0U)) {
		JLOG(ERR, "%s Invalid jpeg bitstream buffer size(%u). Should be "
			"[%u, %u] and aligned with %d.\n",
			FILE_TAG, params->bitstream_buf_size,
			JPG_MIN_BS_SIZE, JPG_MAX_BS_SIZE, JPG_BS_SIZE_ALIGNMENT);
	} else if ((params->frame_buf_count < MIN_ENC_FRAME_BUF_CNT) ||
		(params->frame_buf_count > MAX_ENC_FRAME_BUF_CNT)) {
		JLOG(ERR, "%s Invalid jpeg frame buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->frame_buf_count,
			MIN_ENC_FRAME_BUF_CNT, MAX_ENC_FRAME_BUF_CNT);
	} else if ((params->external_frame_buf != TRUE) &&
		(params->external_frame_buf != FALSE)) {
		JLOG(ERR, "%s Invalid jpeg external framebuffer flag(%du). Should be %u or %u.\n",
			FILE_TAG, params->external_frame_buf, FALSE, TRUE);
	} else if ((params->rot_degree < MC_CCW_0) || (params->rot_degree > MC_CCW_270)) {
		JLOG(ERR, "%s Invalid jpeg rotation degree(%d). Should be [%d, %d].\n",
			FILE_TAG, params->rot_degree,
			MC_CCW_0, MC_CCW_270);
	} else if ((params->mir_direction < MC_DIRECTION_NONE) ||
		(params->mir_direction > MC_HOR_VER)) {
		JLOG(ERR, "%s Invalid jpeg mirror direction(%d). Should be [%d, %d].\n",
			FILE_TAG, params->mir_direction,
			MC_DIRECTION_NONE, MC_HOR_VER);
	} else if ((params->frame_cropping_flag != 1U) &&
		(params->frame_cropping_flag != 0U)) {
		JLOG(ERR, "%s Invalid jpeg frame cropping flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->frame_cropping_flag,
			FALSE, TRUE);
	} else if ((params->frame_cropping_flag != 0U) &&
		((params->crop_rect.width <= 0U) || (params->crop_rect.height <= 0U) ||
		(params->crop_rect.x_pos + params->crop_rect.width > (uint32_t)params->width) ||
		(params->crop_rect.y_pos + params->crop_rect.height > (uint32_t)params->height) ||
		(params->crop_rect.x_pos % JPEG_CROP_START_POINT_ALIGNMENT != 0U) ||
		(params->crop_rect.y_pos % JPEG_CROP_START_POINT_ALIGNMENT != 0U))) {
		JLOG(ERR, "%s Invalid mjpeg crop info(%d, %d, %d, %d). "
			"Should be in (%d, %d, %d, %d), x and y should be aligned with %d.\n",
			FILE_TAG, params->crop_rect.x_pos, params->crop_rect.y_pos,
			params->crop_rect.width, params->crop_rect.height,
			0, 0, params->width, params->height,
			JPEG_CROP_START_POINT_ALIGNMENT);
	} else if ((params->enable_user_pts != TRUE) &&
		(params->enable_user_pts != FALSE)) {
		JLOG(ERR, "%s Invalid jpeg enable_user_pts flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->enable_user_pts,
			FALSE, TRUE);
	} else if (params->jpeg_enc_config.restart_interval > expected_rst) {
		JLOG(ERR, "%s Invalid jpeg restart interval(%u). Should be [%u, %u].\n",
			FILE_TAG, params->jpeg_enc_config.restart_interval,
			0, expected_rst);
	} else if (params->jpeg_enc_config.quality_factor > RC_MAX_MJPEG_QUALITY_FACTOR) {
		JLOG(ERR, "%s Invalid jpeg quality factor(%u). Should be [%u, %u].\n",
			FILE_TAG, params->jpeg_enc_config.quality_factor,
			RC_MIN_MJPEG_QUALITY_FACTOR, RC_MAX_MJPEG_QUALITY_FACTOR);
	} else if ((params->jpeg_enc_config.huff_table_valid != TRUE) &&
		(params->jpeg_enc_config.huff_table_valid != FALSE)) {
		JLOG(ERR, "%s Invalid jpeg huffman table valid flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->jpeg_enc_config.huff_table_valid,
			FALSE, TRUE);
	} else if ((params->jpeg_enc_config.extended_sequential != TRUE) &&
		(params->jpeg_enc_config.extended_sequential != FALSE)) {
		JLOG(ERR, "%s Invalid jpeg extended sequential flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->jpeg_enc_config.extended_sequential,
			FALSE, FALSE);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_mjpegdec_params(const mc_video_codec_dec_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	// check width and height
	if (params->feed_mode != MC_FEEDING_MODE_FRAME_SIZE) {
		JLOG(ERR, "%s Invalid feeding mode(%d). Should be %d.\n",
			FILE_TAG, params->feed_mode, MC_FEEDING_MODE_FRAME_SIZE);
	} else if ((params->pix_fmt < MC_PIXEL_FORMAT_NONE) ||
		(params->pix_fmt > MC_PIXEL_FORMAT_YUV440P)) {
		JLOG(ERR, "%s Invalid pixel format(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pix_fmt,
			MC_PIXEL_FORMAT_NONE, MC_PIXEL_FORMAT_YUV440P);
	} else if ((params->bitstream_buf_size < MIN_DEC_BITSTREAM_BUF_SIZE) ||
		(params->bitstream_buf_size > MAX_DEC_BITSTREAM_BUF_SIZE) ||
		(params->bitstream_buf_size % JPEG_DEC_BITSTREAM_ALIGN != 0U)) {
		JLOG(ERR, "%s Invalid bitstream buffer size(%u). Should be [%u, %u] "
			"and align with %d.\n",
			FILE_TAG, params->bitstream_buf_size, MIN_DEC_BITSTREAM_BUF_SIZE,
			MAX_DEC_BITSTREAM_BUF_SIZE, JPEG_DEC_BITSTREAM_ALIGN);
	} else if ((params->bitstream_buf_count < MIN_DEC_BITSTREAM_BUF_CNT) ||
		(params->bitstream_buf_count > MAX_DEC_BITSTREAM_BUF_CNT)) {
		JLOG(ERR, "%s Invalid bitstream buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->bitstream_buf_count,
			MIN_DEC_BITSTREAM_BUF_CNT, MAX_DEC_BITSTREAM_BUF_CNT);
	} else if ((params->frame_buf_count < MIN_DEC_FRAME_BUF_CNT) ||
		(params->frame_buf_count > MAX_DEC_FRAME_BUF_CNT)) {
		JLOG(ERR, "%s Invalid frame buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->frame_buf_count,
			MIN_DEC_FRAME_BUF_CNT, MAX_DEC_FRAME_BUF_CNT);
	} else if ((params->mjpeg_dec_config.rot_degree < MC_CCW_0) ||
		(params->mjpeg_dec_config.rot_degree > MC_CCW_270)) {
		JLOG(ERR, "%s Invalid mjpeg rotation degree(%d). Should be [%d, %d].\n",
			FILE_TAG, params->mjpeg_dec_config.rot_degree,
			MC_CCW_0, MC_CCW_270);
	} else if ((params->mjpeg_dec_config.mir_direction < MC_DIRECTION_NONE) ||
		(params->mjpeg_dec_config.mir_direction > MC_HOR_VER)) {
		JLOG(ERR, "%s Invalid mjpeg mirror direction(%d). Should be [%d, %d].\n",
			FILE_TAG, params->mjpeg_dec_config.mir_direction,
			MC_DIRECTION_NONE, MC_HOR_VER);
	} else if ((params->mjpeg_dec_config.frame_crop_enable != TRUE) &&
		(params->mjpeg_dec_config.frame_crop_enable != FALSE)) {
		JLOG(ERR, "%s Invalid frame cropping flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->jpeg_dec_config.frame_crop_enable,
			FALSE, TRUE);
	} else if ((params->mjpeg_dec_config.frame_crop_enable) &&
		((params->mjpeg_dec_config.crop_rect.width <= 0U) ||
		(params->mjpeg_dec_config.crop_rect.height <= 0U) ||
		(params->mjpeg_dec_config.crop_rect.x_pos % JPEG_CROP_START_POINT_ALIGNMENT != 0U) ||
		(params->mjpeg_dec_config.crop_rect.y_pos % JPEG_CROP_START_POINT_ALIGNMENT != 0U))) {
		JLOG(ERR, "%s Invalid mjpeg crop info(%d, %d, %d, %d). "
			"Should be in (%d, %d, ?, ?), x and y should be aligned with %d.\n",
			FILE_TAG, params->mjpeg_dec_config.crop_rect.x_pos,
			params->mjpeg_dec_config.crop_rect.y_pos,
			params->mjpeg_dec_config.crop_rect.width,
			params->mjpeg_dec_config.crop_rect.height,
			0, 0, JPEG_CROP_START_POINT_ALIGNMENT);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_jpegdec_params(const mc_video_codec_dec_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	// check width and height
	if (params->feed_mode != MC_FEEDING_MODE_FRAME_SIZE) {
		JLOG(ERR, "%s Invalid feeding mode(%d). Should be %d.\n",
			FILE_TAG, params->feed_mode,
			MC_FEEDING_MODE_FRAME_SIZE);
	} else if ((params->pix_fmt < MC_PIXEL_FORMAT_NONE) ||
		(params->pix_fmt > MC_PIXEL_FORMAT_YUV440P)) {
		JLOG(ERR, "%s Invalid pixel format(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pix_fmt,
			MC_PIXEL_FORMAT_NONE, MC_PIXEL_FORMAT_YUV440P);
	} else if ((params->bitstream_buf_size < MIN_DEC_BITSTREAM_BUF_SIZE) ||
		(params->bitstream_buf_size > MAX_DEC_BITSTREAM_BUF_SIZE) ||
		(params->bitstream_buf_size % JPEG_DEC_BITSTREAM_ALIGN != 0U)) {
		JLOG(ERR, "%s Invalid bitstream buffer size(%u). Should be [%u, %u] "
			"and align with %d.\n",
			FILE_TAG, params->bitstream_buf_size, MIN_DEC_BITSTREAM_BUF_SIZE,
			MAX_DEC_BITSTREAM_BUF_SIZE, JPEG_DEC_BITSTREAM_ALIGN);
	} else if ((params->bitstream_buf_count < MIN_DEC_BITSTREAM_BUF_CNT) ||
		(params->bitstream_buf_count > MAX_DEC_BITSTREAM_BUF_CNT)) {
		JLOG(ERR, "%s Invalid bitstream buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->bitstream_buf_count,
			MIN_DEC_BITSTREAM_BUF_CNT, MAX_DEC_BITSTREAM_BUF_CNT);
	} else if ((params->frame_buf_count < MIN_DEC_FRAME_BUF_CNT) ||
		(params->frame_buf_count > MAX_DEC_FRAME_BUF_CNT)) {
		JLOG(ERR, "%s Invalid frame buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->frame_buf_count,
			MIN_DEC_FRAME_BUF_CNT, MAX_DEC_FRAME_BUF_CNT);
	} else if ((params->jpeg_dec_config.rot_degree < MC_CCW_0) ||
		(params->jpeg_dec_config.rot_degree > MC_CCW_270)) {
		JLOG(ERR, "%s Invalid jpeg rotation degree(%d). Should be [%d, %d].\n",
			FILE_TAG, params->jpeg_dec_config.rot_degree,
			MC_CCW_0, MC_CCW_270);
	} else if ((params->jpeg_dec_config.mir_direction < MC_DIRECTION_NONE) ||
		(params->jpeg_dec_config.mir_direction > MC_HOR_VER)) {
		JLOG(ERR, "%s Invalid jpeg mirror direction(%d). Should be [%d, %d].\n",
			FILE_TAG, params->jpeg_dec_config.mir_direction,
			MC_DIRECTION_NONE, MC_HOR_VER);
	} else if ((params->jpeg_dec_config.frame_crop_enable != TRUE) &&
		(params->jpeg_dec_config.frame_crop_enable != FALSE)) {
		JLOG(ERR, "%s Invalid frame cropping flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->jpeg_dec_config.frame_crop_enable,
			FALSE, TRUE);
	} else if ((params->jpeg_dec_config.frame_crop_enable) &&
		((params->jpeg_dec_config.crop_rect.width <= 0U) ||
		(params->jpeg_dec_config.crop_rect.height <= 0U) ||
		(params->jpeg_dec_config.crop_rect.x_pos % JPEG_CROP_START_POINT_ALIGNMENT != 0U) ||
		(params->jpeg_dec_config.crop_rect.y_pos % JPEG_CROP_START_POINT_ALIGNMENT != 0U))) {
		JLOG(ERR, "%s Invalid jpeg crop info(%d, %d, %d, %d). "
			"Should be in (%d, %d, ?, ?), x and y should be aligned with %d.\n",
			FILE_TAG, params->jpeg_dec_config.crop_rect.x_pos,
			params->jpeg_dec_config.crop_rect.y_pos,
			params->jpeg_dec_config.crop_rect.width,
			params->jpeg_dec_config.crop_rect.height,
			0, 0, JPEG_CROP_START_POINT_ALIGNMENT);
	} else {
		ret = 0;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_mjpegenc_params(mc_video_codec_enc_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_video_codec_enc_params_t));
		/* set common variables */
		params->width = 0;
		params->height = 0;
		params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
		params->frame_buf_count = MIN_ENC_FRAME_BUF_CNT;
		params->external_frame_buf = FALSE;
		params->bitstream_buf_count = DEFAULT_ENC_BITSTREAM_BUF_CNT;
		params->bitstream_buf_size = JPG_DEFAULT_BS_SIZE;
		params->rot_degree = MC_CCW_0;
		params->mir_direction = MC_DIRECTION_NONE;
		params->frame_cropping_flag = 0;

		/* set MJPEG rate control parameters */
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		mc_video_get_default_mjpeg_fixqp_params(&params->rc_params.mjpeg_fixqp_params);

		/* set MJPEG encoding configuration */
		params->mjpeg_enc_config.restart_interval = 0;
	}
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_jpegenc_params(mc_video_codec_enc_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_video_codec_enc_params_t));
		/* set common variables */
		params->width = 0;
		params->height = 0;
		params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
		params->frame_buf_count = MIN_ENC_FRAME_BUF_CNT;
		params->external_frame_buf = FALSE;
		params->bitstream_buf_count = DEFAULT_ENC_BITSTREAM_BUF_CNT;
		params->bitstream_buf_size = JPG_DEFAULT_BS_SIZE;
		params->rot_degree = MC_CCW_0;
		params->mir_direction = MC_DIRECTION_NONE;
		params->frame_cropping_flag = 0;

		/* set JPEG encoding configuration */
		params->jpeg_enc_config.restart_interval = 0;
		params->jpeg_enc_config.quality_factor = RC_DEFAULT_MJPEG_QUALITY_FACTOR;
	}
}

/* code review E1: No need to return value */
void mc_video_get_default_mjpegdec_params(
		mc_video_codec_dec_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_video_codec_dec_params_t));
		/* set common variables */
		params->feed_mode = MC_FEEDING_MODE_NONE;
		params->bitstream_buf_size = DEFAULT_DEC_BITSTREAM_BUF_SIZE;
		params->bitstream_buf_count = DEFAULT_DEC_BITSTREAM_BUF_CNT;
		params->frame_buf_count = DEFAULT_DEC_FRAME_BUF_CNT;
		params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;

		/* set mjpeg decoding configuration */
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	}
}

/* code review E1: No need to return value */
void mc_video_get_default_jpegdec_params(
		mc_video_codec_dec_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_video_codec_dec_params_t));
		/* set common variables */
		params->feed_mode = MC_FEEDING_MODE_NONE;
		params->bitstream_buf_size = DEFAULT_DEC_BITSTREAM_BUF_SIZE;
		params->bitstream_buf_count = DEFAULT_DEC_BITSTREAM_BUF_CNT;
		params->frame_buf_count = DEFAULT_DEC_FRAME_BUF_CNT;
		params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;

		/* set jpeg decoding configuration */
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}
}

/* code review E1: No need to return value */
static void get_align_parameter(JpgFrameFormat subsample,
			hb_u32 *widthAlign, hb_u32 *heightAlign,
			mc_rotate_degree_t rotation)
{
	switch (subsample) {
	case JPG_FORMAT_420:
		*widthAlign = 16;
		*heightAlign = 8;
		break;
	case JPG_FORMAT_422:
		*widthAlign = 16;
		*heightAlign = 8;
		break;
	case JPG_FORMAT_440:
		*widthAlign = 8;
		if ((rotation == MC_CCW_90) || (rotation == MC_CCW_270)) {
			*heightAlign = 16;
		} else {
			*heightAlign = 8;
		}
		break;
	case JPG_FORMAT_444:
	case JPG_FORMAT_400:
		*widthAlign = 8;
		*heightAlign = 8;
		break;
	default:
		*widthAlign = 8;
		*heightAlign = 8;
		JLOG(ERR, "%s Unsupported picture format(%d).\n", FILE_TAG, subsample);
		break;
	}

	return;
}

// Must be called after mc_video_setup_jpgenc_openParams
static Int32 check_jpeg_enc_config(hb_u32 width, hb_u32 height,
			JpgFrameFormat sourceSubsample, mc_rotate_degree_t rotation,
			hb_bool crop_en, mc_av_codec_rect_t crop_rect)
{
	hb_s32 ret = 0;
	JpgFrameFormat subsample = JPG_FORMAT_420;
	hb_u32 picHeight = 0, picWidth = 0;
	hb_u32 widthAlign = 0, heightAlign = 0;

	subsample = sourceSubsample;
	picHeight = height;
	picWidth = width;
	get_align_parameter(subsample, &widthAlign, &heightAlign, rotation);

	if ((rotation == MC_CCW_90) || (rotation == MC_CCW_270)) {
		hb_u32 rotWidthAlign = 0, rotHeightAlign = 0;
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
		if (subsample == JPG_FORMAT_422) {
			subsample = JPG_FORMAT_440;
		} else if (subsample == JPG_FORMAT_440) {
			subsample = JPG_FORMAT_422;
		}
		if (crop_en) {
			picHeight = crop_rect.height;
			picWidth = crop_rect.width;
		}
		get_align_parameter(subsample, &rotWidthAlign, &rotHeightAlign, rotation);
		widthAlign = widthAlign > rotWidthAlign ? widthAlign : rotWidthAlign;
		heightAlign = heightAlign > rotHeightAlign ? heightAlign : rotHeightAlign;
	}

	if (((widthAlign != 0U) && (picWidth % widthAlign != 0U)) ||
		((heightAlign != 0U) && (picHeight % heightAlign != 0U))) {
		JLOG(ERR, "%s Unsupported picture width(%d) or height(%d) "
			"with rotation %d. "
			"Should be aligned with %d(width) or %d(height).\n",
			FILE_TAG, picWidth, picHeight, rotation, widthAlign, heightAlign);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void get_chroma_format(mc_pixel_format_t pix_fmt,
				JpgCbCrInterLeave *chromaInterleave, JpgFrameFormat *sourceSubsample,
				PackedFormat *packedFormat)
{
	*chromaInterleave = ((pix_fmt == MC_PIXEL_FORMAT_NONE) ||
		(pix_fmt == MC_PIXEL_FORMAT_YUV400) ||
		(pix_fmt == MC_PIXEL_FORMAT_YUV420P) ||
		(pix_fmt == MC_PIXEL_FORMAT_YUV422P) ||
		(pix_fmt == MC_PIXEL_FORMAT_YUV440P) ||
		(pix_fmt == MC_PIXEL_FORMAT_YUV444P) ||
		(pix_fmt == MC_PIXEL_FORMAT_YUYV422) ||
		(pix_fmt == MC_PIXEL_FORMAT_YVYU422) ||
		(pix_fmt == MC_PIXEL_FORMAT_UYVY422) ||
		(pix_fmt == MC_PIXEL_FORMAT_VYUY422) ||
		(pix_fmt == MC_PIXEL_FORMAT_YUV444)) ? JPG_CBCR_SEPARATED :
		(((pix_fmt == MC_PIXEL_FORMAT_NV12) ||
		(pix_fmt == MC_PIXEL_FORMAT_NV16) ||
		(pix_fmt == MC_PIXEL_FORMAT_NV24)) ?
		JPG_CBCR_INTERLEAVE : JPG_CRCB_INTERLEAVE);

	*sourceSubsample =
		((pix_fmt == MC_PIXEL_FORMAT_YUV420P) ||
		(pix_fmt == MC_PIXEL_FORMAT_NV12) ||
		(pix_fmt == MC_PIXEL_FORMAT_NV21)) ? JPG_FORMAT_420 :
		((pix_fmt == MC_PIXEL_FORMAT_YUV422P) ||
		(pix_fmt == MC_PIXEL_FORMAT_NV16) ||
		(pix_fmt == MC_PIXEL_FORMAT_NV61) ||
		(pix_fmt == MC_PIXEL_FORMAT_YUYV422) ||
		(pix_fmt == MC_PIXEL_FORMAT_UYVY422) ||
		(pix_fmt == MC_PIXEL_FORMAT_YVYU422) ||
		(pix_fmt == MC_PIXEL_FORMAT_VYUY422)) ? JPG_FORMAT_422 :
		(pix_fmt == MC_PIXEL_FORMAT_YUV400) ? JPG_FORMAT_400 :
		(pix_fmt == MC_PIXEL_FORMAT_YUV440P) ? JPG_FORMAT_440 :
		((pix_fmt == MC_PIXEL_FORMAT_YUV444P) ||
		(pix_fmt == MC_PIXEL_FORMAT_YUV444) ||
		(pix_fmt == MC_PIXEL_FORMAT_NV24) ||
		(pix_fmt == MC_PIXEL_FORMAT_NV42)) ? JPG_FORMAT_444 : JPG_FORMAT_MAX;

	if (pix_fmt == MC_PIXEL_FORMAT_YUYV422) {
		*packedFormat = PACKED_JPG_FORMAT_422_YUYV;
	} else if (pix_fmt == MC_PIXEL_FORMAT_UYVY422) {
		*packedFormat = PACKED_JPG_FORMAT_422_UYVY;
	} else if (pix_fmt == MC_PIXEL_FORMAT_YVYU422) {
		*packedFormat = PACKED_JPG_FORMAT_422_YVYU;
	} else if (pix_fmt == MC_PIXEL_FORMAT_VYUY422) {
		*packedFormat = PACKED_JPG_FORMAT_422_VYUY;
	} else if (pix_fmt == MC_PIXEL_FORMAT_YUV444) {
		*packedFormat = PACKED_JPG_FORMAT_444;
	} else {
		*packedFormat = PACKED_JPG_FORMAT_NONE;
	}

}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_get_internal_format(JpgEncConfig * inputEncConfig,
		mc_video_codec_enc_params_t *enc_params)
{
	hb_s32 ret = 0;

	if ((inputEncConfig == NULL) || (enc_params == NULL)) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

#ifdef X3
	char *buf = inputEncConfig->chip_id_str;
	char p;
	if (buf != NULL) {
		if (strlen(buf) - 3 < HW_VERSION_BIT_FIELD) {
			p = HW_VERSION_ECO_A;
		} else {
			p = *(buf + strlen(buf) - 2 - HW_VERSION_BIT_FIELD);
		}
		if ((p >= MIN_HW_VERSION_ECO) && (p <= MAX_HW_VERSION_ECO)) {
			inputEncConfig->jpg_hw_version = p - MIN_HW_VERSION_ECO
				+ HW_VERSION_ECO_A;
		} else if ((p >= MIN_HW_VERSION_ECO_LOWER) && (p <= MAX_HW_VERSION_ECO_LOWER)) {
			inputEncConfig->jpg_hw_version  = p - MIN_HW_VERSION_ECO_LOWER
				+ HW_VERSION_ECO_A;
		} else {
			inputEncConfig->jpg_hw_version = HW_VERSION_ECO_A;
		}
	} else {
		inputEncConfig->jpg_hw_version = HW_VERSION_ECO_A;
	}
	JLOG(INFO, "%s JPEG HW Version %x\n", FILE_TAG, inputEncConfig->jpg_hw_version);
	if (inputEncConfig->jpg_hw_version >= HW_VERSION_ECO_B) {
		inputEncConfig->enable_convert = FALSE;
	} else {
		inputEncConfig->enable_convert = TRUE;
	}
#else
	inputEncConfig->enable_convert = FALSE;
#endif

	if (inputEncConfig->enable_convert != FALSE) {
		if (enc_params->pix_fmt == MC_PIXEL_FORMAT_NV12) {
			inputEncConfig->convert_format = MC_PIXEL_FORMAT_YUYV422;
		} else if (enc_params->pix_fmt == MC_PIXEL_FORMAT_NV21) {
			inputEncConfig->convert_format = MC_PIXEL_FORMAT_YVYU422;
		} else if (enc_params->pix_fmt == MC_PIXEL_FORMAT_YUV420P) {
			inputEncConfig->convert_format = MC_PIXEL_FORMAT_YUYV422;
		} else if (enc_params->pix_fmt == MC_PIXEL_FORMAT_YUV422P) {
			inputEncConfig->convert_format = MC_PIXEL_FORMAT_YUYV422;
		} else if (enc_params->pix_fmt == MC_PIXEL_FORMAT_NV16) {
			inputEncConfig->convert_format = MC_PIXEL_FORMAT_YUYV422;
		} else if (enc_params->pix_fmt == MC_PIXEL_FORMAT_NV61) {
			inputEncConfig->convert_format = MC_PIXEL_FORMAT_YUYV422;
		} else {
			inputEncConfig->convert_format = enc_params->pix_fmt;
		}
	} else {
		inputEncConfig->convert_format = enc_params->pix_fmt;
	}

	get_chroma_format(inputEncConfig->convert_format,
		&inputEncConfig->chromaInterleave,
		&inputEncConfig->sourceSubsample,
		&inputEncConfig->packedFormat);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Int32 mc_video_setup_jpgenc_openParams(media_codec_context_t * ctx,
		JpgEncOpenParam * params, JpgEncConfig * config)
{
	hb_s32 ret = 0;
	Int32 fd = 0, len = 0, debug_level = 0;
	char buf[MAX_FILE_PATH];
	char *endptr;

	if ((ctx == NULL) || (config == NULL) || (params == NULL)) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_memset(params, 0x00, sizeof(JpgEncOpenParam));
	if (strlen(config->cfgFileName) != 0U) {
		if (GetJpgEncOpenParam(params, config) == FALSE) {
			JLOG(ERR, "%s [ERROR] Fail to parse CFG file(GetEncOpenParam).\n",
				FILE_TAG);
			return HB_MEDIA_ERR_INVALID_PARAMS;
		}
	} else {
		if (GetJpgEncOpenParamDefault(params, config) == 0) {
			JLOG(ERR, "%s [ERROR] Fail to parse CFG file(GetEncOpenParamDefault).\n",
				FILE_TAG);
			return HB_MEDIA_ERR_INVALID_PARAMS;
		}
	}

	if (config->encQualityPercentage > 0U) {
		GetJpgEncQualityFactor(params, config->encQualityPercentage);
	}

	if (((config->bsSize % JPG_BS_SIZE_ALIGNMENT) != 0U) ||
		(config->bsSize < JPG_MIN_BS_SIZE)) {
		JLOG(ERR, "%s Invalid size of bitstream buffer %d\n",
			FILE_TAG, config->bsSize);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	params->streamEndian = config->StreamEndian;
	params->frameEndian = config->FrameEndian;
	//params->bitstreamBuffer       = vbStream.phys_addr;
	//params->bitstreamBufferSize   = vbStream.size;
	params->sourceBufCount = ctx->video_enc_params.frame_buf_count;
	params->streamBufCount = ctx->video_enc_params.bitstream_buf_count;
	params->streamBufSize = config->bsSize;
	if (mc_video_get_jpeg_base_type(ctx->codec_id) == MEDIA_CODEC_ID_JPEG) {
		params->restartInterval =
			ctx->video_enc_params.jpeg_enc_config.restart_interval;
	} else {
		params->restartInterval =
			ctx->video_enc_params.mjpeg_enc_config.restart_interval;
	}
	params->enablePTS = !ctx->video_enc_params.enable_user_pts;
	params->rotation = config->rotation;
	params->mirror = (uint32_t)config->mirror;
	params->packedFormat = config->packedFormat;
	if (params->packedFormat) {
		if ((params->packedFormat == PACKED_JPG_FORMAT_444) &&
			(params->sourceFormat != JPG_FORMAT_444)) {
			JLOG(ERR, "%s Invalid operation mode : In case of using packed mode."
				"sourceFormat must be FORMAT_444\n",
				FILE_TAG);
			ret = HB_MEDIA_ERR_INVALID_PARAMS;
			return ret;
		}
	}
	if (ctx->video_enc_params.frame_cropping_flag) {
		params->crop_en = TRUE;
		params->crop_x = ctx->video_enc_params.crop_rect.x_pos;
		params->crop_y = ctx->video_enc_params.crop_rect.y_pos;
		params->crop_w = ctx->video_enc_params.crop_rect.width;
		params->crop_h = ctx->video_enc_params.crop_rect.height;
	}

	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if ((mc_video_get_jpeg_base_type(ctx->codec_id) == MEDIA_CODEC_ID_JPEG) &&
		(ctx->video_enc_params.jpeg_enc_config.huff_table_valid)) {
		memcpy(params->huffBits[DC_TABLE_INDEX0],
			ctx->video_enc_params.jpeg_enc_config.huff_luma_dc_bits, 16);
		memcpy(params->huffVal[DC_TABLE_INDEX0],
			ctx->video_enc_params.jpeg_enc_config.huff_luma_dc_val, 16);
		memcpy(params->huffBits[AC_TABLE_INDEX0],
			ctx->video_enc_params.jpeg_enc_config.huff_luma_ac_bits, 16);
		memcpy(params->huffVal[AC_TABLE_INDEX0],
			ctx->video_enc_params.jpeg_enc_config.huff_luma_ac_val, 256);
		memcpy(params->huffBits[DC_TABLE_INDEX1],
			ctx->video_enc_params.jpeg_enc_config.huff_chroma_dc_bits, 16);
		memcpy(params->huffVal[DC_TABLE_INDEX1],
			ctx->video_enc_params.jpeg_enc_config.huff_chroma_dc_val, 16);
		memcpy(params->huffBits[AC_TABLE_INDEX1],
			ctx->video_enc_params.jpeg_enc_config.huff_chroma_ac_bits, 16);
		memcpy(params->huffVal[AC_TABLE_INDEX1],
			ctx->video_enc_params.jpeg_enc_config.huff_chroma_ac_val, 256);
	} else if ((mc_video_get_jpeg_base_type(ctx->codec_id) == MEDIA_CODEC_ID_MJPEG) &&
		(ctx->video_enc_params.mjpeg_enc_config.huff_table_valid)) {
		memcpy(params->huffBits[DC_TABLE_INDEX0],
			ctx->video_enc_params.mjpeg_enc_config.huff_luma_dc_bits, 16);
		memcpy(params->huffVal[DC_TABLE_INDEX0],
			ctx->video_enc_params.mjpeg_enc_config.huff_luma_dc_val, 16);
		memcpy(params->huffBits[AC_TABLE_INDEX0],
			ctx->video_enc_params.mjpeg_enc_config.huff_luma_ac_bits, 16);
		memcpy(params->huffVal[AC_TABLE_INDEX0],
			ctx->video_enc_params.mjpeg_enc_config.huff_luma_ac_val, 256);
		memcpy(params->huffBits[DC_TABLE_INDEX1],
			ctx->video_enc_params.mjpeg_enc_config.huff_chroma_dc_bits, 16);
		memcpy(params->huffVal[DC_TABLE_INDEX1],
			ctx->video_enc_params.mjpeg_enc_config.huff_chroma_dc_val, 16);
		memcpy(params->huffBits[AC_TABLE_INDEX1],
			ctx->video_enc_params.mjpeg_enc_config.huff_chroma_ac_bits, 16);
		memcpy(params->huffVal[AC_TABLE_INDEX1],
			ctx->video_enc_params.mjpeg_enc_config.huff_chroma_ac_val, 256);
	}

	if (mc_video_get_jpeg_base_type(ctx->codec_id) == MEDIA_CODEC_ID_JPEG) {
		if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_JPEG) {
			config->paramChanged = TRUE;
		} else {
			config->jpeg_params.quality_factor = config->encQualityPercentage;
			config->jpeg_params.restart_interval = params->restartInterval;
			for (int i = 0; i < 64; i++) {
				if (config->extendedSequential) {
					config->jpeg_params.luma_quant_es_table[i] =
						params->qMatTab[DC_TABLE_INDEX0][InvScanTable[i]] & (uint16_t)0xffff;
					config->jpeg_params.chroma_quant_es_table[i] =
						params->qMatTab[AC_TABLE_INDEX0][InvScanTable[i]] & (uint16_t)0xffff;
				} else {
					config->jpeg_params.luma_quant_table[i] = (uint8_t)
						params->qMatTab[DC_TABLE_INDEX0][InvScanTable[i]] & (uint8_t)0xff;
					config->jpeg_params.chroma_quant_table[i] = (uint8_t)
						params->qMatTab[AC_TABLE_INDEX0][InvScanTable[i]] & (uint8_t)0xff;
				}
			}
			config->jpeg_params.crop_en = params->crop_en;
			config->jpeg_params.crop_rect.x_pos = params->crop_x;
			config->jpeg_params.crop_rect.y_pos = params->crop_y;
			config->jpeg_params.crop_rect.width = params->crop_w;
			config->jpeg_params.crop_rect.height = params->crop_h;
		}
		ret = check_jpeg_enc_config(config->picWidth, config->picHeight,
			config->sourceSubsample, ctx->video_enc_params.rot_degree,
			config->jpeg_params.crop_en,
			config->jpeg_params.crop_rect);
	} else {
		if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_MJPEG) {
			config->paramChanged = TRUE;
		} else {
			config->mjpeg_params.restart_interval = params->restartInterval;
			for (int i = 0; i < 64; i++) {
				if (config->extendedSequential) {
					config->mjpeg_params.luma_quant_es_table[i] =
						params->qMatTab[DC_TABLE_INDEX0][InvScanTable[i]] & (uint16_t)0xffff;
					config->mjpeg_params.chroma_quant_es_table[i] =
						params->qMatTab[AC_TABLE_INDEX0][InvScanTable[i]] & (uint16_t)0xffff;
				} else {
					config->mjpeg_params.luma_quant_table[i] = (uint8_t)
						(params->qMatTab[DC_TABLE_INDEX0][InvScanTable[i]] & (uint8_t)0xff);
					config->mjpeg_params.chroma_quant_table[i] = (uint8_t)
						(params->qMatTab[AC_TABLE_INDEX0][InvScanTable[i]] & (uint8_t)0xff);
				}
			}
		}
		ret = check_jpeg_enc_config(config->picWidth, config->picHeight,
			config->sourceSubsample, ctx->video_enc_params.rot_degree,
			(ctx->video_enc_params.frame_cropping_flag != 0U),
			ctx->video_enc_params.crop_rect);
	}

	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_SLICE) {
		config->sliceHeight =
			config->slice_params.mjpeg_slice.mjpeg_slice_height;
	}
#if defined(J5) || defined(J6)
	if (config->sliceHeight != 0U) {
		config->sliceInterruptEnable = 1;
	}
#endif
	params->intrEnableBit = ((1U << (uint32_t)INT_JPU_DONE) |
		(1U << (uint32_t)INT_JPU_ERROR) | (1U << (uint32_t)INT_JPU_BIT_BUF_FULL));
	if (config->sliceInterruptEnable) {
		params->intrEnableBit |= (1U << (uint32_t)INT_JPU_SLICE_DONE);
	}

	config->debug = params->debug = FALSE;
	osal_memset(buf, 0x00, sizeof(buf));
	fd = open(g_jpu_debug_path, (int32_t)((uint32_t)O_RDONLY | (uint32_t)O_CLOEXEC));
	if (fd >= 0) {
		len = (int32_t)read(fd, buf, sizeof(buf));
		if (len > 0) {
			errno = 0;
			//coverity[cert_str32_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str32_01
			debug_level = (int32_t)strtol(buf, &endptr, 10);
			if (errno != 0) {
				VLOG(ERR, "%s [ERROR] String is not an invalid integer.\n", FILE_TAG);
			}
			params->debug = (debug_level > 0)? TRUE : FALSE;
			config->debug = params->debug;
		}
		close(fd);
	} else {
		JLOG(ERR, "%s <%s:%d> Fail to open %s.\n",
			FILE_TAG, __FUNCTION__, __LINE__, g_jpu_debug_path);
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_setup_jpgenc_params(media_codec_context_t * ctx,
		JpgEncOpenParam * params, JpgEncConfig * inputEncConfig)
{
	hb_s32 ret = 0;
	mc_video_codec_enc_params_t *enc_params;

	if ((ctx == NULL) || (params == NULL) || (inputEncConfig == NULL)) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if((mc_video_get_jpeg_base_type(ctx->codec_id) != MEDIA_CODEC_ID_MJPEG) &&
		(mc_video_get_jpeg_base_type(ctx->codec_id) != MEDIA_CODEC_ID_JPEG)) {
		JLOG(ERR, "%s <%s:%d> Invalid codec id %d.\n", FILE_TAG, __FUNCTION__, __LINE__, ctx->codec_id);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	enc_params = &(ctx->video_enc_params);

	if ((uint32_t)inputEncConfig->configure_params_flag & (uint32_t)ENC_CONFIG_RATE_CONTROL) {
	} else {
		// make sure to copy the rc parameters
		inputEncConfig->rc_params = enc_params->rc_params;
	}
	ret = mc_video_get_internal_format(inputEncConfig, enc_params);
	if (ret) {
		return ret;
	}
	inputEncConfig->codec_ctx = *ctx;
	inputEncConfig->externel_buffer = enc_params->external_frame_buf;
	inputEncConfig->picWidth = (uint32_t)enc_params->width;
	inputEncConfig->picHeight = (uint32_t)enc_params->height;
	inputEncConfig->rotation = (uint32_t)enc_params->rot_degree * 90U;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	inputEncConfig->mirror = enc_params->mir_direction;
	inputEncConfig->FrameEndian = (uint32_t)JDI_LITTLE_ENDIAN;
	inputEncConfig->StreamEndian = (uint32_t)JDI_LITTLE_ENDIAN;
	if (mc_video_get_jpeg_base_type(ctx->codec_id) == MEDIA_CODEC_ID_JPEG) {
		inputEncConfig->encQualityPercentage =
			enc_params->jpeg_enc_config.quality_factor;
		inputEncConfig->extendedSequential =
			enc_params->jpeg_enc_config.extended_sequential;
	} else {
		inputEncConfig->encQualityPercentage =
			enc_params->rc_params.mjpeg_fixqp_params.quality_factor;
		inputEncConfig->extendedSequential =
			enc_params->mjpeg_enc_config.extended_sequential;
	}
	inputEncConfig->pix_fmt = enc_params->pix_fmt;
	inputEncConfig->id = ctx->codec_id;
	inputEncConfig->bsSize = enc_params->bitstream_buf_size;
	if (inputEncConfig->bsSize == 0U) {
		inputEncConfig->bsSize = VPU_ALIGN4096(
			(uint32_t)GetFrameBufSize((int32_t)inputEncConfig->sourceSubsample,
			enc_params->width, enc_params->height) *
			(inputEncConfig->extendedSequential ? 2U : 1U) + 4096U);
		JLOG(INFO, "%s Using default stream buffer size %d.\n", FILE_TAG,
			inputEncConfig->bsSize);
		inputEncConfig->codec_ctx.video_enc_params.bitstream_buf_size =
			inputEncConfig->bsSize;
	}

	ret = mc_video_setup_jpgenc_openParams(ctx, params, inputEncConfig);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Int32 mc_video_setup_jpgdec_openParams(media_codec_context_t * ctx,
		JpgDecOpenParam * params, JpgDecConfig * config)
{
	hb_s32 ret = 0;
	int32_t fd = 0, len = 0, debug_level = 0;
	char buf[MAX_FILE_PATH];
	char *endptr;

	if ((ctx == NULL) || (params == NULL) || (config == NULL)) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	/* CHECK PARAMETERS */
	if (((config->iHorScaleMode != 0U) || (config->iVerScaleMode != 0U)) &&
		(config->roiEnable != 0U)) {
		JLOG(ERR, "%s Invalid operation mode : ROI cannot work with the scaler\n",
			FILE_TAG);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	// to be confirmed
	/*if(config->packedFormat && config->roiEnable) {
		JLOG(ERR, "%s Invalid operation mode : ROI cannot work with the packed "
			"format conversion\n", FILE_TAG);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}*/
	if ((config->roiEnable != 0U) && ((config->rotation != 0U) ||
		(config->mirror != JPG_MIRDIR_NONE))) {
		JLOG(ERR, "%s Invalid operation mode : ROI cannot work with "
			"the rotation or mirror.\n", FILE_TAG);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_memset(params, 0, sizeof(JpgDecOpenParam));
	params->streamEndian = config->StreamEndian;
	params->frameEndian = config->FrameEndian;
	//params->bitstreamBuffer       = vbStream.phys_addr;
	//params->bitstreamBufferSize   = vbStream.size;
	//set virtual address mapped of physical address
	//params->pBitStream            = (BYTE *)vbStream.virt_addr;
	params->chromaInterleave = config->cbcrInterleave;
	params->packedFormat = config->packedFormat;
	params->roiEnable = config->roiEnable > 0U ? TRUE : FALSE;
	params->roiOffsetX = config->roiOffsetX;
	params->roiOffsetY = config->roiOffsetY;
	params->roiWidth = config->roiWidth;
	params->roiHeight = config->roiHeight;
	params->rotation = config->rotation;
	params->mirror = config->mirror;
	params->pixelJustification = config->pixelJustification;
	params->outputFormat = config->subsample;
	params->hangDetectEnable = 1;
	params->hangDetectSelfInitEnable = 1;
	params->intrEnableBit = ((1U << (uint32_t)INT_JPU_DONE) |
		(1U << (uint32_t)INT_JPU_ERROR) | (1U << (uint32_t)INT_JPU_BIT_BUF_EMPTY));

	config->debug = params->debug = FALSE;
	osal_memset(buf, 0x00, sizeof(buf));
	fd = open(g_jpu_debug_path, (int32_t)((uint32_t)O_RDONLY | (uint32_t)O_CLOEXEC));
	if (fd >= 0) {
		len = (int32_t)read(fd, buf, sizeof(buf));
		if (len > 0) {
			errno = 0;
			//coverity[cert_str32_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str32_01
			debug_level = (int32_t)strtol(buf, &endptr, 10);
			if (errno != 0) {
				VLOG(ERR, "%s [ERROR] String is not an invalid integer.\n", FILE_TAG);
			}
			params->debug = (debug_level > 0)? TRUE : FALSE;
			config->debug = params->debug;
		}
		close(fd);
	} else {
		JLOG(ERR, "%s <%s:%d> Fail to open %s.\n",
			FILE_TAG, __FUNCTION__, __LINE__, g_jpu_debug_path);
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_setup_jpgdec_params(media_codec_context_t * ctx,
		JpgDecOpenParam * params, JpgDecConfig * inputDecConfig)
{
	hb_s32 ret = 0;
	mc_video_codec_dec_params_t *dec_params;

	if ((ctx == NULL) || (params == NULL) || (inputDecConfig == NULL)) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if((mc_video_get_jpeg_base_type(ctx->codec_id) != MEDIA_CODEC_ID_MJPEG) &&
		(mc_video_get_jpeg_base_type(ctx->codec_id) != MEDIA_CODEC_ID_JPEG)) {
		JLOG(ERR, "%s <%s:%d> Invalid codec id %d.\n", FILE_TAG, __FUNCTION__, __LINE__, ctx->codec_id);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	dec_params = &(ctx->video_dec_params);

	inputDecConfig->codec_ctx = *ctx;
	inputDecConfig->bsSize = dec_params->bitstream_buf_size;
	inputDecConfig->streamBufCount = dec_params->bitstream_buf_count;
	inputDecConfig->externalBitstreamBuffer =
		dec_params->external_bitstream_buf;
	inputDecConfig->frameBufCount = dec_params->frame_buf_count;
	inputDecConfig->StreamEndian = (uint32_t)JDI_LITTLE_ENDIAN;
	inputDecConfig->FrameEndian = (uint32_t)JDI_LITTLE_ENDIAN;

	get_chroma_format(dec_params->pix_fmt,
		&inputDecConfig->cbcrInterleave,
		&inputDecConfig->subsample,
		&inputDecConfig->packedFormat);

	if (mc_video_get_jpeg_base_type(ctx->codec_id) == MEDIA_CODEC_ID_JPEG) {
		inputDecConfig->rotation =
			(uint32_t)dec_params->mjpeg_dec_config.rot_degree * 90U;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		inputDecConfig->mirror =
			dec_params->mjpeg_dec_config.mir_direction;
		inputDecConfig->roiEnable =
			dec_params->mjpeg_dec_config.frame_crop_enable ? 1U : 0U;
		inputDecConfig->roiOffsetX =
			dec_params->mjpeg_dec_config.crop_rect.x_pos;
		inputDecConfig->roiOffsetY =
			dec_params->mjpeg_dec_config.crop_rect.y_pos;
		inputDecConfig->roiWidth =
			dec_params->mjpeg_dec_config.crop_rect.width;
		inputDecConfig->roiHeight =
			dec_params->mjpeg_dec_config.crop_rect.height;
	} else {
		inputDecConfig->rotation =
			(uint32_t)dec_params->jpeg_dec_config.rot_degree * 90U;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		inputDecConfig->mirror =
			dec_params->jpeg_dec_config.mir_direction;
		inputDecConfig->roiEnable =
			dec_params->jpeg_dec_config.frame_crop_enable ? 1U : 0U;
		inputDecConfig->roiOffsetX =
			dec_params->jpeg_dec_config.crop_rect.x_pos;
		inputDecConfig->roiOffsetY =
			dec_params->jpeg_dec_config.crop_rect.y_pos;
		inputDecConfig->roiWidth =
			dec_params->jpeg_dec_config.crop_rect.width;
		inputDecConfig->roiHeight =
			dec_params->jpeg_dec_config.crop_rect.height;
	}
	inputDecConfig->pix_fmt = dec_params->pix_fmt;
	inputDecConfig->id = ctx->codec_id;
	if (dec_params->feed_mode == MC_FEEDING_MODE_FRAME_SIZE) {
		inputDecConfig->feedingMode = FEEDING_METHOD_FRAME_SIZE;
	} else {
		inputDecConfig->feedingMode = FEEDING_METHOD_FIXED_SIZE;
	}
	ret = mc_video_setup_jpgdec_openParams(ctx, params, inputDecConfig);

	return ret;
}

Int32 mc_video_check_mjpeg_params(const mc_mjpeg_enc_params_t * params,
		Int32 width, Int32 height)
{
	hb_s32 ret = 0;
	hb_u32 expected_rst;

	if (params == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if((width <= 0) || (height <= 0)) {
		JLOG(ERR, "%s <%s:%d> Invalid width(%d) or height(%d).\n",
			FILE_TAG, __FUNCTION__, __LINE__, width, height);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	expected_rst = get_max_restart_interval(width, height);

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (params->restart_interval > expected_rst) {
		JLOG(ERR, "%s Invalid mjpeg restart interval(%u). Should be [%u, %u].\n",
			FILE_TAG, params->restart_interval,
			0, expected_rst);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 mc_video_check_mjpeg_slice_params(
		const mc_video_slice_params_t * params,
		media_codec_id_t id, Int32 width, Int32 height)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	switch (id) {
	case MEDIA_CODEC_ID_MJPEG:
	case MEDIA_CODEC_ID_JPEG:
		if (params->mjpeg_slice.mjpeg_slice_height > (uint32_t)height) {
			JLOG(ERR, "%s Invalid mjpeg/jpeg slice height(%d). Should be [%d, %d].\n",
				FILE_TAG, params->mjpeg_slice.mjpeg_slice_height,
				0, height);
		} else {
			ret = 0;
		}
		break;
	default:
		JLOG(ERR, "%s [ERROR] Invadlid codec id.\n", FILE_TAG);
		break;
	}

	return ret;
}

void mc_video_get_default_mjpeg_params(mc_mjpeg_enc_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_mjpeg_enc_params_t));
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_jpeg_params(const mc_jpeg_enc_params_t * params,
		Int32 width, Int32 height,
		JpgFrameFormat sourceSubsample, mc_rotate_degree_t rotation)
{
	hb_s32 ret = 0;
	hb_u32 expected_rst;

	if (params == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if((width <= 0) || (height <= 0)) {
		JLOG(ERR, "%s <%s:%d> Invalid width(%d) or height(%d).\n",
			FILE_TAG, __FUNCTION__, __LINE__, width, height);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	expected_rst = get_max_restart_interval(width, height);
	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (params->quality_factor > JPEG_QUALITY_FACTOR_MAX_VALUE) {
		JLOG(ERR, "%s Invalid jpeg quality factor(%u). Should be [%d, %d].\n",
			FILE_TAG, params->quality_factor,
			JPEG_QUALITY_FACTOR_MIN_VALUE, JPEG_QUALITY_FACTOR_MAX_VALUE);
	} else if (params->restart_interval > expected_rst) {
		JLOG(ERR, "%s Invalid jpeg restart interval(%u). Should be [%u, %u].\n",
			FILE_TAG, params->restart_interval,
			0, expected_rst);
	} else if ((params->crop_en != TRUE) &&
		(params->crop_en != FALSE)) {
		JLOG(ERR, "%s Invalid jpeg frame cropping flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->crop_en,
			FALSE, TRUE);
	} else if ((params->crop_en) &&
			((params->crop_rect.width <= 0U) || (params->crop_rect.height <= 0U) ||
			(params->crop_rect.x_pos + params->crop_rect.width > (uint32_t)width) ||
			(params->crop_rect.y_pos + params->crop_rect.height > (uint32_t)height) ||
			(params->crop_rect.x_pos % JPEG_CROP_START_POINT_ALIGNMENT != 0U) ||
			(params->crop_rect.y_pos % JPEG_CROP_START_POINT_ALIGNMENT != 0U))) {
			JLOG(ERR, "%s Invalid jpeg crop info(%d, %d, %d, %d). "
				"Should be in (%d, %d, %d, %d), x and y should be aligned with %d.\n",
				FILE_TAG, params->crop_rect.x_pos, params->crop_rect.y_pos,
				params->crop_rect.width, params->crop_rect.height,
				0, 0, width, height, JPEG_CROP_START_POINT_ALIGNMENT);
	} else {
		ret = check_jpeg_enc_config((uint32_t)width, (uint32_t)height,
			sourceSubsample, rotation, params->crop_en, params->crop_rect);
	}

	return ret;
}

/* code review E1: No need to return value */
void mc_video_get_default_jpeg_params(mc_jpeg_enc_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_jpeg_enc_params_t));
		params->quality_factor = JPEG_QUALITY_FACTOR_DEFAULT_VALUE;
	}
}
