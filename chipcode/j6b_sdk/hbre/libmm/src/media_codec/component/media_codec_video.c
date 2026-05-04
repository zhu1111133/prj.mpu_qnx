/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include "inc/hb_media_error.h"
#include "media_codec/component/media_codec_audio.h"
#include "media_codec/component/media_codec_jpeg.h"
#include "media_codec/component/media_codec_video.h"
#include "media_codec/component/media_codec_task.h"

#define FILE_TAG "[MCVIDEO]"
#define DEFAULT_PRODUCT_ID PRODUCT_ID_521

#ifdef J5
#define DEFAULT_USERDATA_H265 0x1FF0
#else
#define DEFAULT_USERDATA_H265 0xFFFF
#endif

/**
 * Purpose: VPU debug path
 * Value:
 * Range: media_codec_video.c
 * Attention: NA
 */
#ifdef CONFIG_HOBOT_CODEC_PAC
static const char g_vpu_debug_path[MAX_FILE_PATH] =
	"/sys/module/hobot_ep_dev/parameters/vpu_debug_info";
#else
//TODO::
static const char g_vpu_debug_path[MAX_FILE_PATH] =
	"/sys/module/hobot_vpu/parameters/vpu_debug_info";
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
media_codec_id_t mc_video_get_h26x_base_type(media_codec_id_t codec_id)
{
	media_codec_id_t ret = codec_id;
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if ((codec_id == MEDIA_CODEC_ID_H264_HW1) ||
			(codec_id == MEDIA_CODEC_ID_H264_HW2)) {
		ret = MEDIA_CODEC_ID_H264;
	} else if ((codec_id == MEDIA_CODEC_ID_H265_HW1) ||
			(codec_id == MEDIA_CODEC_ID_H265_HW2)) {
		ret = MEDIA_CODEC_ID_H265;
	}
	return ret;
}

static int32_t mc_video_get_core_idx(media_codec_id_t codec_id)
{
	int32_t coreIdx = DEFAULT_CORE_IDX;
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if ((codec_id == MEDIA_CODEC_ID_H264_HW1) ||
			(codec_id == MEDIA_CODEC_ID_H265_HW1)) {
		coreIdx = 1;
	} else if ((codec_id == MEDIA_CODEC_ID_H264_HW2) ||
			(codec_id == MEDIA_CODEC_ID_H265_HW2)) {
		coreIdx = 2;
	}
	return coreIdx;
}
#else
#define mc_video_get_core_idx(codec_id)		(DEFAULT_CORE_IDX)
#endif

//PRQA S 0662 ++
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_h264_cbr_params(const mc_h264_cbr_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (params->intra_period > RC_MAX_INTRA_PERIOD) {
		VLOG(ERR, "%s Invalid h264 intra period(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_period,
			RC_MIN_INTRA_PERIOD, RC_MAX_INTRA_PERIOD);
	} else if (params->intra_qp > RC_MAX_INTRA_QP) {
		VLOG(ERR, "%s Invalid h264 intra QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_qp,
			RC_MIN_INTRA_QP, RC_MAX_INTRA_QP);
	} else if (params->bit_rate > RC_H264_MAX_BIT_RATE) {
		VLOG(ERR, "%s Invalid h264 bit rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->bit_rate,
			RC_H264_MIN_BIT_RATE, RC_H264_MAX_BIT_RATE);
	} else if ((params->frame_rate < RC_MIN_FRAME_RATE) ||
		(params->frame_rate > RC_MAX_FRAME_RATE)) {
		VLOG(ERR, "%s Invalid h264 frame rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->frame_rate,
			RC_MIN_FRAME_RATE, RC_MAX_FRAME_RATE);
	} else if ((params->bit_rate * DEFAULT_KB_SIZE) < params->frame_rate) {
		VLOG(ERR, "%s Invalid h264 bit rate(%u) and frame rate(%u). Should be bit_rate*1024 >= frame_rate\n",
			FILE_TAG, params->bit_rate, params->frame_rate);
	} else if (params->initial_rc_qp > RC_MAX_INITIAL_QP) {
		VLOG(ERR, "%s Invalid h264 rc initial QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->initial_rc_qp,
			RC_MIN_INITIAL_QP, RC_MAX_INITIAL_QP);
	} else if ((params->vbv_buffer_size < RC_MIN_VBV_BUF_SIZE) ||
		(params->vbv_buffer_size > RC_MAX_VBV_BUF_SIZE)) {
		VLOG(ERR, "%s Invalid h264 vbv buffer size(%d) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->vbv_buffer_size,
			RC_MIN_VBV_BUF_SIZE, RC_MAX_VBV_BUF_SIZE);
	} else if ((params->mb_level_rc_enalbe != 1U) &&
		(params->mb_level_rc_enalbe != 0U)) {
		VLOG(ERR, "%s Invalid h264 MB level RC enable(%u) parameters. Should be %u or %u.\n",
			FILE_TAG, params->mb_level_rc_enalbe, FALSE, TRUE);
	} else if (params->min_qp_I > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 min I QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->min_qp_I, RC_MIN_QP, RC_MAX_QP);
	} else if (params->min_qp_P > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 min P QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->min_qp_P, RC_MIN_QP, RC_MAX_QP);
	} else if (params->min_qp_B > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 min B QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->min_qp_B, RC_MIN_QP, RC_MAX_QP);
	} else if (params->max_qp_I > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 max I QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_qp_I, RC_MIN_QP, RC_MAX_QP);
	} else if (params->max_qp_P > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 max P QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_qp_P, RC_MIN_QP, RC_MAX_QP);
	} else if (params->max_qp_B > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 max B QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_qp_B, RC_MIN_QP, RC_MAX_QP);
	} else if ((params->max_qp_I < params->min_qp_I)) {
		VLOG(ERR, "%s Invalid h264 QP parameters. Should be max_qp_I(%d) >= min_qp_I(%d).\n",
			FILE_TAG, params->max_qp_I, params->min_qp_I);
	} else if ((params->max_qp_P < params->min_qp_P)) {
		VLOG(ERR, "%s Invalid h264 QP parameters. Should be max_qp_P(%d) >= min_qp_P(%d).\n",
			FILE_TAG, params->max_qp_P, params->min_qp_P);
	} else if ((params->max_qp_B < params->min_qp_B)) {
		VLOG(ERR, "%s Invalid h264 QP parameters. Should be max_qp_B(%d) >= min_qp_B(%d).\n",
			FILE_TAG, params->max_qp_B, params->min_qp_B);
	} else if ((params->hvs_qp_enable != 1U) &&
		(params->hvs_qp_enable != 0U)) {
		VLOG(ERR, "%s Invalid h264 hvs QP enable(%u) parameters. Should be %u or %u.\n",
			FILE_TAG, params->hvs_qp_enable, FALSE, TRUE);
	} else if ((params->hvs_qp_scale < RC_MIN_HVS_QP_SCALE) ||
		(params->hvs_qp_scale > RC_MAX_HVS_QP_SCALE)) {
		VLOG(ERR, "%s Invalid h264 hvs QP scale(%d) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->hvs_qp_scale,
			RC_MIN_HVS_QP_SCALE, RC_MAX_HVS_QP_SCALE);
	} else if (params->max_delta_qp > RC_MAX_DELTA_QP) {
		VLOG(ERR, "%s Invalid h264 max delta QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_delta_qp,
			RC_MIN_DELTA_QP, RC_MAX_DELTA_QP);
	} else if ((params->qp_map_enable != TRUE) &&
		(params->qp_map_enable != FALSE)) {
		VLOG(ERR, "%s Invalid h264 QP map enable(%u) parameters. Should be %u or %u.\n",
			FILE_TAG, params->qp_map_enable, FALSE, TRUE);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 mc_video_check_h264_vbr_params(const mc_h264_vbr_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (params->intra_period > RC_MAX_INTRA_PERIOD) {
		VLOG(ERR, "%s Invalid h264 intra period(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_period,
			RC_MIN_INTRA_PERIOD, RC_MAX_INTRA_PERIOD);
	} else if (params->intra_qp > RC_MAX_INTRA_QP) {
		VLOG(ERR, "%s Invalid h264 intra QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_qp,
			RC_MIN_INTRA_QP, RC_MAX_INTRA_QP);
	} else if ((params->frame_rate < RC_MIN_FRAME_RATE) ||
		(params->frame_rate > RC_MAX_FRAME_RATE)) {
		VLOG(ERR, "%s Invalid h264 frame rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->frame_rate,
			RC_MIN_FRAME_RATE, RC_MAX_FRAME_RATE);
	} else if ((params->qp_map_enable != TRUE) && (params->qp_map_enable != FALSE)) {
		VLOG(ERR, "%s Invalid h264 QP map enable(%u) parameters. Should be %u or %u.\n",
			FILE_TAG, params->qp_map_enable, FALSE, TRUE);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_h264_avbr_params(const mc_h264_avbr_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (params->intra_period > RC_MAX_INTRA_PERIOD) {
		VLOG(ERR, "%s Invalid h264 intra period(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_period,
			RC_MIN_INTRA_PERIOD, RC_MAX_INTRA_PERIOD);
	} else if (params->intra_qp > RC_MAX_INTRA_QP) {
		VLOG(ERR, "%s Invalid h264 intra QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_qp,
			RC_MIN_INTRA_QP, RC_MAX_INTRA_QP);
	} else if (params->bit_rate > RC_H264_MAX_BIT_RATE) {
		VLOG(ERR, "%s Invalid h264 bit rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->bit_rate,
			RC_H264_MIN_BIT_RATE, RC_H264_MAX_BIT_RATE);
	} else if ((params->frame_rate < RC_MIN_FRAME_RATE) ||
		(params->frame_rate > RC_MAX_FRAME_RATE)) {
		VLOG(ERR, "%s Invalid h264 frame rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->frame_rate,
			RC_MIN_FRAME_RATE, RC_MAX_FRAME_RATE);
	} else if ((params->bit_rate * DEFAULT_KB_SIZE) < params->frame_rate) {
		VLOG(ERR, "%s Invalid h264 bit rate(%u) and frame rate(%u). Should be bit_rate*1024 >= frame_rate\n",
			FILE_TAG, params->bit_rate, params->frame_rate);
	} else if (params->initial_rc_qp > RC_MAX_INITIAL_QP) {
		VLOG(ERR, "%s Invalid h264 rc initial QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->initial_rc_qp,
			RC_MIN_INITIAL_QP, RC_MAX_INITIAL_QP);
	} else if ((params->vbv_buffer_size < RC_MIN_VBV_BUF_SIZE) ||
		(params->vbv_buffer_size > RC_MAX_VBV_BUF_SIZE)) {
		VLOG(ERR, "%s Invalid h264 vbv buffer size(%d) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->vbv_buffer_size,
			RC_MIN_VBV_BUF_SIZE, RC_MAX_VBV_BUF_SIZE);
	} else if ((params->mb_level_rc_enalbe != 1U) &&
		(params->mb_level_rc_enalbe != 0U)) {
		VLOG(ERR, "%s Invalid h264 MB level RC enable(%u) parameters. Should be %u or %u.\n",
		FILE_TAG, params->mb_level_rc_enalbe, FALSE, TRUE);
	} else if (params->min_qp_I > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 min I QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->min_qp_I, RC_MIN_QP, RC_MAX_QP);
	} else if (params->min_qp_P > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 min P QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->min_qp_P, RC_MIN_QP, RC_MAX_QP);
	} else if (params->min_qp_B > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 min B QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->min_qp_B, RC_MIN_QP, RC_MAX_QP);
	} else if (params->max_qp_I > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 max I QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_qp_I, RC_MIN_QP, RC_MAX_QP);
	} else if (params->max_qp_P > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 max P QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_qp_P, RC_MIN_QP, RC_MAX_QP);
	} else if (params->max_qp_B > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 max B QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_qp_B, RC_MIN_QP, RC_MAX_QP);
	} else if ((params->max_qp_I < params->min_qp_I)) {
		VLOG(ERR, "%s Invalid h264 QP parameters. Should be max_qp_I(%d) >= min_qp_I(%d).\n",
			FILE_TAG, params->max_qp_I, params->min_qp_I);
	} else if ((params->max_qp_P < params->min_qp_P)) {
		VLOG(ERR, "%s Invalid h264 QP parameters. Should be max_qp_P(%d) >= min_qp_P(%d).\n",
			FILE_TAG, params->max_qp_P, params->min_qp_P);
	} else if ((params->max_qp_B < params->min_qp_B)) {
		VLOG(ERR, "%s Invalid h264 QP parameters. Should be max_qp_B(%d) >= min_qp_B(%d).\n",
			FILE_TAG, params->max_qp_B, params->min_qp_B);
	} else if ((params->hvs_qp_enable != 1U) &&
		(params->hvs_qp_enable != 0U)) {
		VLOG(ERR, "%s Invalid h264 hvs QP enable(%u) parameters. Should be %u or %u.\n",
			FILE_TAG, params->hvs_qp_enable, FALSE, TRUE);
	} else if ((params->hvs_qp_scale < RC_MIN_HVS_QP_SCALE) ||
		(params->hvs_qp_scale > RC_MAX_HVS_QP_SCALE)) {
		VLOG(ERR, "%s Invalid h264 hvs QP scale(%d) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->hvs_qp_scale,
			RC_MIN_HVS_QP_SCALE, RC_MAX_HVS_QP_SCALE);
	} else if (params->max_delta_qp > RC_MAX_DELTA_QP) {
		VLOG(ERR, "%s Invalid h264 max delta QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_delta_qp,
			RC_MIN_DELTA_QP, RC_MAX_DELTA_QP);
	} else if ((params->qp_map_enable != TRUE) && (params->qp_map_enable != FALSE)) {
		VLOG(ERR, "%s Invalid h264 QP map enable(%u) parameters. Should be %u or %u.\n",
			FILE_TAG, params->qp_map_enable, FALSE, TRUE);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 mc_video_check_h264_fixqp_params(const mc_h264_fix_qp_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (params->intra_period > RC_MAX_INTRA_PERIOD) {
		VLOG(ERR, "%s Invalid h264 intra period(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_period,
			RC_MIN_INTRA_PERIOD, RC_MAX_INTRA_PERIOD);
	} else if ((params->frame_rate < RC_MIN_FRAME_RATE) ||
		(params->frame_rate > RC_MAX_FRAME_RATE)) {
		VLOG(ERR, "%s Invalid h264 frame rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->frame_rate,
			RC_MIN_FRAME_RATE, RC_MAX_FRAME_RATE);
	} else if (params->force_qp_I > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 force I QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->force_qp_I, RC_MIN_QP, RC_MAX_QP);
	} else if (params->force_qp_P > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 force P QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->force_qp_P, RC_MIN_QP, RC_MAX_QP);
	} else if (params->force_qp_B > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h264 force B QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->force_qp_B, RC_MIN_QP, RC_MAX_QP);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_h264_qpmap_params(
		const mc_h264_qp_map_params_t * params,
		hb_s32 width, hb_s32 height)
{
	hb_s32 ret = 0;
	hb_u32 array_count, i;
	hb_u32 min_val, max_val;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	array_count =
		(VPU_ALIGN16((hb_u32)width) >> ALIGN_16_BIT_SHIFT)*(VPU_ALIGN16((hb_u32)height) >> ALIGN_16_BIT_SHIFT);

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (params->intra_period > RC_MAX_INTRA_PERIOD) {
		VLOG(ERR, "%s Invalid h264 intra period(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_period,
			RC_MIN_INTRA_PERIOD, RC_MAX_INTRA_PERIOD);
	} else if ((params->frame_rate < RC_MIN_FRAME_RATE) ||
		(params->frame_rate > RC_MAX_FRAME_RATE)) {
		VLOG(ERR, "%s Invalid h264 frame rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->frame_rate,
			RC_MIN_FRAME_RATE, RC_MAX_FRAME_RATE);
	} else if ((params->qp_map_array == NULL)) {
		VLOG(ERR, "%s Invalid h264 QP map array parameters. Should not be NULL.\n",
			FILE_TAG);
	} else if ((params->qp_map_array_count < RC_MIN_QP_MAP_ARRAY_COUNT) ||
		(params->qp_map_array_count > MC_VIDEO_MAX_MB_NUM) ||
		(params->qp_map_array_count != array_count)) {
		VLOG(ERR, "%s Invalid h264 QP map array count(%u) parameters. Should be %d.\n",
			FILE_TAG, params->qp_map_array_count, array_count);
	} else {
		min_val = ROI_CTU_MIN_QP;
		max_val = ROI_CTU_MAX_QP;
		for (i = 0; i < params->qp_map_array_count; i++) {
			if ((params->qp_map_array[i] > max_val) ||
				(params->qp_map_array[i] < min_val)) {
				VLOG(ERR, "%s Invalid roi value(%d=%d). Should be [%u, %u].\n",
					FILE_TAG, i, params->qp_map_array[i], min_val, max_val);
				break;
			}
		}
		if (i == params->qp_map_array_count) {
			ret = 0;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_h265_cbr_params(const mc_h265_cbr_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (params->intra_period > RC_MAX_INTRA_PERIOD) {
		VLOG(ERR, "%s Invalid h265 intra period(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_period,
			RC_MIN_INTRA_PERIOD, RC_MAX_INTRA_PERIOD);
	} else if (params->intra_qp > RC_MAX_INTRA_QP) {
		VLOG(ERR, "%s Invalid h265 intra QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_qp,
			RC_MIN_INTRA_QP, RC_MAX_INTRA_QP);
	} else if (params->bit_rate > RC_H265_MAX_BIT_RATE) {
		VLOG(ERR, "%s Invalid h265 bit rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->bit_rate,
			RC_H265_MIN_BIT_RATE, RC_H265_MAX_BIT_RATE);
	} else if ((params->frame_rate < RC_MIN_FRAME_RATE) ||
		(params->frame_rate > RC_MAX_FRAME_RATE)) {
		VLOG(ERR, "%s Invalid h265 frame rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->frame_rate,
			RC_MIN_FRAME_RATE, RC_MAX_FRAME_RATE);
	} else if ((params->bit_rate * DEFAULT_KB_SIZE) < params->frame_rate) {
		VLOG(ERR, "%s Invalid h265 bit rate(%u) and frame rate(%u). Should be bit_rate*1024 >= frame_rate\n",
			FILE_TAG, params->bit_rate, params->frame_rate);
	} else if (params->initial_rc_qp > RC_MAX_INITIAL_QP) {
		VLOG(ERR, "%s Invalid h265 rc initial QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->initial_rc_qp,
			RC_MIN_INITIAL_QP, RC_MAX_INITIAL_QP);
	} else if ((params->vbv_buffer_size < RC_MIN_VBV_BUF_SIZE) ||
		(params->vbv_buffer_size > RC_MAX_VBV_BUF_SIZE)) {
		VLOG(ERR, "%s Invalid h265 vbv buffer size(%d) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->vbv_buffer_size,
			RC_MIN_VBV_BUF_SIZE, RC_MAX_VBV_BUF_SIZE);
	} else if ((params->ctu_level_rc_enalbe != 1U) &&
		(params->ctu_level_rc_enalbe != 0U)) {
		VLOG(ERR, "%s Invalid h265 CTU level RC enable(%u) parameters. Should be %u or %u.\n",
			FILE_TAG, params->ctu_level_rc_enalbe, FALSE, TRUE);
	} else if (params->min_qp_I > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 min I QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->min_qp_I, RC_MIN_QP, RC_MAX_QP);
	} else if (params->min_qp_P > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 min P QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->min_qp_P, RC_MIN_QP, RC_MAX_QP);
	} else if (params->min_qp_B > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 min B QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->min_qp_B, RC_MIN_QP, RC_MAX_QP);
	} else if (params->max_qp_I > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 max I QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_qp_I, RC_MIN_QP, RC_MAX_QP);
	} else if (params->max_qp_P > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 max P QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_qp_P, RC_MIN_QP, RC_MAX_QP);
	} else if (params->max_qp_B > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 max B QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_qp_B, RC_MIN_QP, RC_MAX_QP);
	} else if ((params->max_qp_I < params->min_qp_I)) {
		VLOG(ERR, "%s Invalid h265 QP parameters. Should be max_qp_I(%d) >= min_qp_I(%d).\n",
			FILE_TAG, params->max_qp_I, params->min_qp_I);
	} else if ((params->max_qp_P < params->min_qp_P)) {
		VLOG(ERR, "%s Invalid h265 QP parameters. Should be max_qp_P(%d) >= min_qp_P(%d).\n",
			FILE_TAG, params->max_qp_P, params->min_qp_P);
	} else if ((params->max_qp_B < params->min_qp_B)) {
		VLOG(ERR, "%s Invalid h265 QP parameters. Should be max_qp_B(%d) >= min_qp_B(%d).\n",
			FILE_TAG, params->max_qp_B, params->min_qp_B);
	} else if ((params->hvs_qp_enable != 1U) &&
		(params->hvs_qp_enable != 0U)) {
		VLOG(ERR, "%s Invalid h265 hvs QP enable(%u) parameters. Should be %u or %u.\n",
			FILE_TAG, params->hvs_qp_enable, FALSE, TRUE);
	} else if ((params->hvs_qp_scale < RC_MIN_HVS_QP_SCALE) ||
		(params->hvs_qp_scale > RC_MAX_HVS_QP_SCALE)) {
		VLOG(ERR, "%s Invalid h265 hvs QP scale(%d) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->hvs_qp_scale,
			RC_MIN_HVS_QP_SCALE, RC_MAX_HVS_QP_SCALE);
	} else if (params->max_delta_qp > RC_MAX_DELTA_QP) {
		VLOG(ERR, "%s Invalid h265 max delta QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_delta_qp,
			RC_MIN_DELTA_QP, RC_MAX_DELTA_QP);
	} else if ((params->qp_map_enable != TRUE) && (params->qp_map_enable != FALSE)) {
		VLOG(ERR, "%s Invalid h265 QP map enable(%u) parameters. Should be %u or %u.\n",
			FILE_TAG, params->qp_map_enable, FALSE, TRUE);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 mc_video_check_h265_vbr_params(const mc_h265_vbr_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (params->intra_period > RC_MAX_INTRA_PERIOD) {
		VLOG(ERR, "%s Invalid h265 intra period(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_period,
			RC_MIN_INTRA_PERIOD, RC_MAX_INTRA_PERIOD);
	} else if (params->intra_qp > RC_MAX_INTRA_QP) {
		VLOG(ERR, "%s Invalid h265 intra QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_qp,
			RC_MIN_INTRA_QP, RC_MAX_INTRA_QP);
	} else if ((params->frame_rate < RC_MIN_FRAME_RATE) ||
		(params->frame_rate > RC_MAX_FRAME_RATE)) {
		VLOG(ERR, "%s Invalid h265 frame rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->frame_rate,
			RC_MIN_FRAME_RATE, RC_MAX_FRAME_RATE);
	} else if ((params->qp_map_enable != TRUE) && (params->qp_map_enable != FALSE)) {
		VLOG(ERR, "%s Invalid h265 QP map enable(%u) parameters. Should be %u or %u.\n",
			FILE_TAG, params->qp_map_enable, FALSE, TRUE);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_h265_avbr_params(const mc_h265_avbr_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (params->intra_period > RC_MAX_INTRA_PERIOD) {
		VLOG(ERR, "%s Invalid h265 intra period(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_period,
			RC_MIN_INTRA_PERIOD, RC_MAX_INTRA_PERIOD);
	} else if (params->intra_qp > RC_MAX_INTRA_QP) {
		VLOG(ERR, "%s Invalid h265 intra QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_qp,
			RC_MIN_INTRA_QP, RC_MAX_INTRA_QP);
	} else if (params->bit_rate > RC_H265_MAX_BIT_RATE) {
		VLOG(ERR, "%s Invalid h265 bit rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->bit_rate,
			RC_H265_MIN_BIT_RATE, RC_H265_MAX_BIT_RATE);
	} else if ((params->frame_rate < RC_MIN_FRAME_RATE) ||
		(params->frame_rate > RC_MAX_FRAME_RATE)) {
		VLOG(ERR, "%s Invalid h265 frame rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->frame_rate,
			RC_MIN_FRAME_RATE, RC_MAX_FRAME_RATE);
	} else if ((params->bit_rate * DEFAULT_KB_SIZE) < params->frame_rate) {
		VLOG(ERR, "%s Invalid h265 bit rate(%u) and frame rate(%u). Should be bit_rate*1024 >= frame_rate\n",
			FILE_TAG, params->bit_rate, params->frame_rate);
	} else if (params->initial_rc_qp > RC_MAX_INITIAL_QP) {
		VLOG(ERR,
			"%s Invalid h265 rc initial QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->initial_rc_qp,
			RC_MIN_INITIAL_QP, RC_MAX_INITIAL_QP);
	} else if ((params->vbv_buffer_size < RC_MIN_VBV_BUF_SIZE) ||
		(params->vbv_buffer_size > RC_MAX_VBV_BUF_SIZE)) {
		VLOG(ERR, "%s Invalid h265 vbv buffer size(%d) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->vbv_buffer_size,
			RC_MIN_VBV_BUF_SIZE, RC_MAX_VBV_BUF_SIZE);
	} else if ((params->ctu_level_rc_enalbe != 1U) &&
		(params->ctu_level_rc_enalbe != 0U)) {
		VLOG(ERR, "%s Invalid h265 CTU level RC enable(%u) parameters. Should be %u or %u.\n",
			FILE_TAG, params->ctu_level_rc_enalbe, FALSE, TRUE);
	} else if (params->min_qp_I > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 min I QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->min_qp_I, RC_MIN_QP, RC_MAX_QP);
	} else if (params->min_qp_P > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 min P QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->min_qp_P, RC_MIN_QP, RC_MAX_QP);
	} else if (params->min_qp_B > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 min B QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->min_qp_B, RC_MIN_QP, RC_MAX_QP);
	} else if (params->max_qp_I > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 max I QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_qp_I, RC_MIN_QP, RC_MAX_QP);
	} else if (params->max_qp_P > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 max P QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_qp_P, RC_MIN_QP, RC_MAX_QP);
	} else if (params->max_qp_B > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 max B QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_qp_B, RC_MIN_QP, RC_MAX_QP);
	} else if ((params->max_qp_I < params->min_qp_I)) {
		VLOG(ERR, "%s Invalid h265 QP parameters. Should be max_qp_I(%d) >= min_qp_I(%d).\n",
			FILE_TAG, params->max_qp_I, params->min_qp_I);
	} else if ((params->max_qp_P < params->min_qp_P)) {
		VLOG(ERR, "%s Invalid h265 QP parameters. Should be max_qp_P(%d) >= min_qp_P(%d).\n",
			FILE_TAG, params->max_qp_P, params->min_qp_P);
	} else if ((params->max_qp_B < params->min_qp_B)) {
		VLOG(ERR, "%s Invalid h265 QP parameters. Should be max_qp_B(%d) >= min_qp_B(%d).\n",
			FILE_TAG, params->max_qp_B, params->min_qp_B);
	} else if ((params->hvs_qp_enable != 1U) &&
		(params->hvs_qp_enable != 0U)) {
		VLOG(ERR, "%s Invalid h265 hvs QP enable(%u) parameters. Should be %u or %u.\n",
			FILE_TAG, params->hvs_qp_enable, FALSE, TRUE);
	} else if ((params->hvs_qp_scale < RC_MIN_HVS_QP_SCALE) ||
		(params->hvs_qp_scale > RC_MAX_HVS_QP_SCALE)) {
		VLOG(ERR, "%s Invalid h265 hvs QP scale(%d) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->hvs_qp_scale,
			RC_MIN_HVS_QP_SCALE, RC_MAX_HVS_QP_SCALE);
	} else if (params->max_delta_qp > RC_MAX_DELTA_QP) {
		VLOG(ERR, "%s Invalid h265 max delta QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->max_delta_qp,
			RC_MIN_DELTA_QP, RC_MAX_DELTA_QP);
	} else if ((params->qp_map_enable != TRUE) && (params->qp_map_enable != FALSE)) {
		VLOG(ERR, "%s Invalid h265 QP map enable(%u) parameters. Should be %u or %u.\n",
			FILE_TAG, params->qp_map_enable, FALSE, TRUE);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 mc_video_check_h265_fixqp_params(const mc_h265_fix_qp_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (params->intra_period > RC_MAX_INTRA_PERIOD) {
		VLOG(ERR, "%s Invalid h265 intra period(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_period,
			RC_MIN_INTRA_PERIOD, RC_MAX_INTRA_PERIOD);
	} else if ((params->frame_rate < RC_MIN_FRAME_RATE) ||
		(params->frame_rate > RC_MAX_FRAME_RATE)) {
		VLOG(ERR, "%s Invalid h265 frame rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->frame_rate,
			RC_MIN_FRAME_RATE, RC_MAX_FRAME_RATE);
	} else if (params->force_qp_I > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 force I QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->force_qp_I, RC_MIN_QP, RC_MAX_QP);
	} else if (params->force_qp_P > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 force P QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->force_qp_P, RC_MIN_QP, RC_MAX_QP);
	} else if (params->force_qp_B > RC_MAX_QP) {
		VLOG(ERR, "%s Invalid h265 force B QP(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->force_qp_B, RC_MIN_QP, RC_MAX_QP);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_h265_qpmap_params(
		const mc_h265_qp_map_params_t * params, hb_s32 width, hb_s32 height,
		ProductId product_id)
{
	hb_s32 ret = 0;
	hb_u32 array_count, i;
	hb_u32 min_val, max_val;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (product_id == PRODUCT_ID_420) {
		array_count =
			(VPU_ALIGN64((hb_u32)width) >> ALIGN_64_BIT_SHIFT)*(VPU_ALIGN64((hb_u32)height) >> ALIGN_64_BIT_SHIFT);
	} else {
		array_count =
			(VPU_ALIGN64((hb_u32)width) >> ALIGN_32_BIT_SHIFT)*(VPU_ALIGN64((hb_u32)height) >> ALIGN_32_BIT_SHIFT);
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (params->intra_period > RC_MAX_INTRA_PERIOD) {
		VLOG(ERR, "%s Invalid h265 intra period(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_period,
			RC_MIN_INTRA_PERIOD, RC_MAX_INTRA_PERIOD);
	} else if ((params->frame_rate < RC_MIN_FRAME_RATE) ||
		(params->frame_rate > RC_MAX_FRAME_RATE)) {
		VLOG(ERR, "%s Invalid h265 frame rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->frame_rate,
			RC_MIN_FRAME_RATE, RC_MAX_FRAME_RATE);
	} else if (params->qp_map_array == NULL) {
		VLOG(ERR, "%s Invalid h265 QP map array parameters. Should not be NULL.\n",
			FILE_TAG);
	} else if ((params->qp_map_array_count < RC_MIN_QP_MAP_ARRAY_COUNT) ||
		(params->qp_map_array_count > MC_VIDEO_MAX_SUB_CTU_NUM) ||
		(params->qp_map_array_count != array_count)) {
		VLOG(ERR, "%s Invalid h265 QP map array count(%u) parameters. Should be %d.\n",
			FILE_TAG, params->qp_map_array_count, array_count);
	} else {
		min_val = ROI_CTU_MIN_QP;
		max_val = ROI_CTU_MAX_QP;
		for (i = 0; i < params->qp_map_array_count; i++) {
			if (params->qp_map_array[i] > max_val ||
				params->qp_map_array[i] < min_val) {
				VLOG(ERR, "%s Invalid roi value(%d=%d). Should be [%u, %u].\n",
					FILE_TAG, i, params->qp_map_array[i], min_val, max_val);
				break;
			}
		}
		if (i == params->qp_map_array_count) {
			ret = 0;
		}
	}

	return ret;
}

Int32 mc_video_check_transrate_params(const hb_u32 * params,
		ProductId product_id)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (product_id != PRODUCT_ID_420) {
		VLOG(ERR, "%s Unsupported transrate for current product.\n", FILE_TAG);
		ret = HB_MEDIA_ERR_UNSUPPORTED_FEATURE;
	} else if (*params > RC_TRANS_MAX_BIT_RATE) {
		VLOG(ERR, "%s Invalid transrate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, *params,
			RC_TRANS_MIN_BIT_RATE, RC_TRANS_MAX_BIT_RATE);
	} else {
		ret = 0;
	}

	return ret;
}

Int32 mc_video_check_rate_control_params(const mc_rate_control_params_t * params,
		hb_s32 width, hb_s32 height, ProductId product_id)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	switch (params->mode) {
	case MC_AV_RC_MODE_H264CBR:
		ret = mc_video_check_h264_cbr_params(&(params->h264_cbr_params));
		break;
	case MC_AV_RC_MODE_H264VBR:
		ret = mc_video_check_h264_vbr_params(&(params->h264_vbr_params));
		break;
	case MC_AV_RC_MODE_H264AVBR:
		ret = mc_video_check_h264_avbr_params(&(params->h264_avbr_params));
		break;
	case MC_AV_RC_MODE_H264FIXQP:
		ret = mc_video_check_h264_fixqp_params(&(params->h264_fixqp_params));
		break;
	case MC_AV_RC_MODE_H264QPMAP:
		ret = mc_video_check_h264_qpmap_params(&(params->h264_qpmap_params), width, height);
		break;
	case MC_AV_RC_MODE_H265CBR:
		ret = mc_video_check_h265_cbr_params(&(params->h265_cbr_params));
		break;
	case MC_AV_RC_MODE_H265VBR:
		ret = mc_video_check_h265_vbr_params(&(params->h265_vbr_params));
		break;
	case MC_AV_RC_MODE_H265AVBR:
		ret = mc_video_check_h265_avbr_params(&(params->h265_avbr_params));
		break;
	case MC_AV_RC_MODE_H265FIXQP:
		ret = mc_video_check_h265_fixqp_params(&(params->h265_fixqp_params));
		break;
	case MC_AV_RC_MODE_H265QPMAP:
		ret = mc_video_check_h265_qpmap_params(&params->h265_qpmap_params,
				width, height, product_id);
		break;
	case MC_AV_RC_MODE_MJPEGFIXQP:
		ret = mc_video_check_mjpeg_fixqp_params(&(params->mjpeg_fixqp_params));
		break;
	default:
		VLOG(ERR, "%s <%s:%d> Invalid rate control mode(%d). Should be (%d, %d).\n",
			FILE_TAG, __FUNCTION__, __LINE__, params->mode,
			MC_AV_RC_MODE_NONE, MC_AV_RC_MODE_TOTAL);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_rate_control_undymaic_params(
		const mc_rate_control_params_t *params,
		const mc_rate_control_params_t *prevParams)
{
	hb_s32 ret = 0;

	if ((params == NULL) || (prevParams == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid params %p or prevParams %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, params, prevParams);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	switch (params->mode) {
	case MC_AV_RC_MODE_H264CBR: {
		const mc_h264_cbr_params_t *cbr = &params->h264_cbr_params;
		const mc_h264_cbr_params_t *prevCbr = &prevParams->h264_cbr_params;
		if ((cbr->initial_rc_qp != prevCbr->initial_rc_qp) ||
			(cbr->mb_level_rc_enalbe != prevCbr->mb_level_rc_enalbe)) {
			VLOG(ERR, "%s It's not allowed to change"
				" initial_rc_qp(%d => %d), mb_level_rc_enalbe(%d => %d)!\n",
				FILE_TAG,
				prevCbr->initial_rc_qp, cbr->initial_rc_qp,
				prevCbr->mb_level_rc_enalbe, cbr->mb_level_rc_enalbe);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
		break;
	}
	case MC_AV_RC_MODE_H264VBR: {
		break;
	}
	case MC_AV_RC_MODE_H264AVBR: {
		const mc_h264_avbr_params_t *avbr = &params->h264_avbr_params;
		const mc_h264_avbr_params_t *prevAvbr = &prevParams->h264_avbr_params;
		if ((avbr->initial_rc_qp != prevAvbr->initial_rc_qp) ||
			(avbr->mb_level_rc_enalbe != prevAvbr->mb_level_rc_enalbe)) {
			VLOG(ERR, "%s It's not allowed to change"
				" initial_rc_qp(%d => %d), mb_level_rc_enalbe(%d => %d)!\n",
				FILE_TAG,
				prevAvbr->initial_rc_qp, avbr->initial_rc_qp,
				prevAvbr->mb_level_rc_enalbe, avbr->mb_level_rc_enalbe);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
		break;
	}
	case MC_AV_RC_MODE_H264FIXQP: {
		break;
	}
	case MC_AV_RC_MODE_H264QPMAP: {
		break;
	}
	case MC_AV_RC_MODE_H265CBR: {
		const mc_h265_cbr_params_t *cbr = &params->h265_cbr_params;
		const mc_h265_cbr_params_t *prevCbr = &prevParams->h265_cbr_params;
		if ((cbr->initial_rc_qp != prevCbr->initial_rc_qp) ||
			(cbr->ctu_level_rc_enalbe != prevCbr->ctu_level_rc_enalbe)) {
			VLOG(ERR, "%s It's not allowed to change"
				" initial_rc_qp(%d => %d), ctu_level_rc_enalbe(%d => %d)!\n",
				FILE_TAG,
				prevCbr->initial_rc_qp, cbr->initial_rc_qp,
				prevCbr->ctu_level_rc_enalbe, cbr->ctu_level_rc_enalbe);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
		break;
	}
	case MC_AV_RC_MODE_H265VBR: {
		break;
	}
	case MC_AV_RC_MODE_H265AVBR: {
		const mc_h265_avbr_params_t *avbr = &params->h265_avbr_params;
		const mc_h265_avbr_params_t *prevAvbr = &prevParams->h265_avbr_params;
		if ((avbr->initial_rc_qp != prevAvbr->initial_rc_qp) ||
			(avbr->ctu_level_rc_enalbe != prevAvbr->ctu_level_rc_enalbe)) {
			VLOG(ERR, "%s It's not allowed to change"
				" initial_rc_qp(%d => %d), ctu_level_rc_enalbe(%d => %d)!\n",
				FILE_TAG,
				prevAvbr->initial_rc_qp, avbr->initial_rc_qp,
				prevAvbr->ctu_level_rc_enalbe, avbr->ctu_level_rc_enalbe);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
		break;
	}
	case MC_AV_RC_MODE_H265FIXQP: {
		break;
	}
	case MC_AV_RC_MODE_H265QPMAP: {
		break;
	}
	case MC_AV_RC_MODE_MJPEGFIXQP: {
		break;
	}
	default:
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_h264_cbr_params(mc_h264_cbr_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_AVC) == 0) {
			ret = FALSE;
		}
		params->intra_period = (ret == FALSE) ? RC_DEFAULT_INTRA_PERIOD :
			(hb_u32)pCfg.waveCfg.intraPeriod;
		params->intra_qp = (ret == FALSE) ? RC_DEFAULT_INTRA_QP :
			(hb_u32)pCfg.waveCfg.intraQP;
		params->bit_rate = (ret == FALSE) ? RC_DEFAULT_BIT_RATE :
			((hb_u32)pCfg.RcBitRate/DEFAULT_KB_SIZE);
		params->frame_rate = (ret == FALSE) ? RC_DEFAULT_FRAME_RATE :
			(hb_u32)pCfg.waveCfg.frameRate;
		params->initial_rc_qp = (ret == FALSE) ? RC_DEFAULT_INITIAL_QP :
			pCfg.waveCfg.initialRcQp;
		params->vbv_buffer_size = (ret == FALSE) ? RC_DEFAULT_CBR_VBV_BUF_SIZE :
			pCfg.VbvBufferSize;
		params->mb_level_rc_enalbe = (ret == FALSE) ? 0U :
			(uint32_t)pCfg.waveCfg.mbLevelRc;
		params->min_qp_I = (ret == FALSE) ? RC_DEFAULT_MIN_I_QP :
			(uint32_t)pCfg.waveCfg.minQpI;
		params->max_qp_I = (ret == FALSE) ? RC_DEFAULT_MAX_I_QP :
			(uint32_t)pCfg.waveCfg.maxQpI;
		params->min_qp_P = (ret == FALSE) ? RC_DEFAULT_MIN_P_QP :
			(uint32_t)pCfg.waveCfg.minQpP;
		params->max_qp_P = (ret == FALSE) ? RC_DEFAULT_MAX_P_QP :
			(uint32_t)pCfg.waveCfg.maxQpP;
		params->min_qp_B = (ret == FALSE) ? RC_DEFAULT_MIN_B_QP :
			(uint32_t)pCfg.waveCfg.minQpB;
		params->max_qp_B = (ret == FALSE) ? RC_DEFAULT_MAX_B_QP :
			(uint32_t)pCfg.waveCfg.maxQpB;
		params->hvs_qp_enable = (ret == FALSE) ? 1U :
			(uint32_t)pCfg.waveCfg.hvsQPEnable;
		params->hvs_qp_scale = (ret == FALSE) ? RC_DEFAULT_HVS_QP_SCALE :
			pCfg.waveCfg.hvsQpScale;
		params->max_delta_qp = (ret == FALSE) ? RC_DEFAULT_MAX_DELTA_QP :
			(uint32_t)pCfg.waveCfg.maxDeltaQp;
		params->qp_map_enable = FALSE;
	}
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_h264_vbr_params(mc_h264_vbr_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_AVC) == 0) {
			ret = FALSE;
		}
		params->intra_period = (ret == FALSE) ? RC_DEFAULT_INTRA_PERIOD :
			(uint32_t)pCfg.waveCfg.intraPeriod;
		params->frame_rate = (ret == FALSE) ? RC_DEFAULT_FRAME_RATE :
			(uint32_t)pCfg.waveCfg.frameRate;
		params->intra_qp =(ret == FALSE) ?  RC_DEFAULT_INTRA_QP :
			(uint32_t)pCfg.waveCfg.intraQP;
		params->qp_map_enable = FALSE;
	}
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_h264_avbr_params(mc_h264_avbr_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_AVC) == 0) {
			ret = FALSE;
		}
		params->intra_period = (ret == FALSE) ? RC_DEFAULT_INTRA_PERIOD :
			(uint32_t)pCfg.waveCfg.intraPeriod;
		params->intra_qp = (ret == FALSE) ? RC_DEFAULT_INTRA_QP :
			(uint32_t)pCfg.waveCfg.intraQP;
		params->bit_rate = (ret == FALSE) ? RC_DEFAULT_BIT_RATE :
			((uint32_t)pCfg.RcBitRate/DEFAULT_KB_SIZE);
		params->frame_rate = (ret == FALSE) ? RC_DEFAULT_FRAME_RATE :
			(uint32_t)pCfg.waveCfg.frameRate;
		params->initial_rc_qp = (ret == FALSE) ? RC_DEFAULT_INITIAL_QP :
			pCfg.waveCfg.initialRcQp;
		params->vbv_buffer_size = (ret == FALSE) ? RC_DEFAULT_AVBR_VBV_BUF_SIZE :
			pCfg.VbvBufferSize;
		params->mb_level_rc_enalbe = (ret == FALSE) ? 0U :
			(uint32_t)pCfg.waveCfg.mbLevelRc;
		params->min_qp_I = (ret == FALSE) ? RC_DEFAULT_MIN_I_QP :
			(uint32_t)pCfg.waveCfg.minQpI;
		params->max_qp_I = (ret == FALSE) ? RC_DEFAULT_MAX_I_QP :
			(uint32_t)pCfg.waveCfg.maxQpI;
		params->min_qp_P = (ret == FALSE) ? RC_DEFAULT_MIN_P_QP :
			(uint32_t)pCfg.waveCfg.minQpP;
		params->max_qp_P = (ret == FALSE) ? RC_DEFAULT_MAX_P_QP :
			(uint32_t)pCfg.waveCfg.maxQpP;
		params->min_qp_B = (ret == FALSE) ? RC_DEFAULT_MIN_B_QP :
			(uint32_t)pCfg.waveCfg.minQpB;
		params->max_qp_B = (ret == FALSE) ? RC_DEFAULT_MAX_B_QP :
			(uint32_t)pCfg.waveCfg.maxQpB;
		params->hvs_qp_enable = (ret == FALSE) ? 1U :
			(uint32_t)pCfg.waveCfg.hvsQPEnable;
		params->hvs_qp_scale = (ret == FALSE) ? RC_DEFAULT_HVS_QP_SCALE :
			pCfg.waveCfg.hvsQpScale;
		params->max_delta_qp = (ret == FALSE) ? RC_DEFAULT_MAX_DELTA_QP :
			(uint32_t)pCfg.waveCfg.maxDeltaQp;
		params->qp_map_enable = FALSE;
	}
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_h264_qpmap_params(mc_h264_qp_map_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_AVC) == 0) {
			ret = FALSE;
		}
		params->intra_period = (ret == FALSE) ? RC_DEFAULT_INTRA_PERIOD :
			(uint32_t)pCfg.waveCfg.intraPeriod;
		params->frame_rate = (ret == FALSE) ? RC_DEFAULT_FRAME_RATE :
			(uint32_t)pCfg.waveCfg.frameRate;
		params->qp_map_array = NULL;
		params->qp_map_array_count = RC_DEFAULT_QP_MAP_ARRAY_COUNT;
	}
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_h264_fixqp_params(mc_h264_fix_qp_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_AVC) == 0) {
			ret = FALSE;
		}
		params->intra_period = (ret == FALSE) ? RC_DEFAULT_INTRA_PERIOD :
			(uint32_t)pCfg.waveCfg.intraPeriod;
		params->frame_rate = (ret == FALSE) ? RC_DEFAULT_FRAME_RATE :
			(uint32_t)pCfg.waveCfg.frameRate;
		params->force_qp_I = RC_DEFAULT_FORCE_I_QP;
		params->force_qp_P = RC_DEFAULT_FORCE_P_QP;
		params->force_qp_B = RC_DEFAULT_FORCE_B_QP;
	}
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_h265_cbr_params(mc_h265_cbr_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		params->intra_period = (ret == FALSE) ? RC_DEFAULT_INTRA_PERIOD :
			(uint32_t)pCfg.waveCfg.intraPeriod;
		params->intra_qp = (ret == FALSE) ? RC_DEFAULT_INTRA_QP :
			(uint32_t)pCfg.waveCfg.intraQP;
		params->bit_rate = (ret == FALSE) ? RC_DEFAULT_BIT_RATE:
			((uint32_t)pCfg.RcBitRate/DEFAULT_KB_SIZE);
		params->frame_rate = (ret == FALSE) ? RC_DEFAULT_FRAME_RATE :
			(uint32_t)pCfg.waveCfg.frameRate;
		params->initial_rc_qp = (ret == FALSE) ? RC_DEFAULT_INITIAL_QP :
			pCfg.waveCfg.initialRcQp;
		params->vbv_buffer_size = (ret == FALSE) ? RC_DEFAULT_CBR_VBV_BUF_SIZE :
			pCfg.VbvBufferSize;
		params->ctu_level_rc_enalbe = (ret == FALSE) ? 0U :
			(uint32_t)pCfg.waveCfg.cuLevelRCEnable;
		params->min_qp_I = (ret == FALSE) ? RC_DEFAULT_MIN_I_QP :
			(uint32_t)pCfg.waveCfg.minQpI;
		params->max_qp_I = (ret == FALSE) ? RC_DEFAULT_MAX_I_QP :
			(uint32_t)pCfg.waveCfg.maxQpI;
		params->min_qp_P = (ret == FALSE) ? RC_DEFAULT_MIN_P_QP :
			(uint32_t)pCfg.waveCfg.minQpP;
		params->max_qp_P = (ret == FALSE) ? RC_DEFAULT_MAX_P_QP :
			(uint32_t)pCfg.waveCfg.maxQpP;
		params->min_qp_B = (ret == FALSE) ? RC_DEFAULT_MIN_B_QP :
			(uint32_t)pCfg.waveCfg.minQpB;
		params->max_qp_B = (ret == FALSE) ? RC_DEFAULT_MAX_B_QP :
			(uint32_t)pCfg.waveCfg.maxQpB;
		params->hvs_qp_enable = (ret == FALSE) ? 1U :
			(uint32_t)pCfg.waveCfg.hvsQPEnable;
		params->hvs_qp_scale = (ret == FALSE) ? RC_DEFAULT_HVS_QP_SCALE :
			pCfg.waveCfg.hvsQpScale;
		params->max_delta_qp = (ret == FALSE) ? RC_DEFAULT_MAX_DELTA_QP :
			(uint32_t)pCfg.waveCfg.maxDeltaQp;
		params->qp_map_enable = FALSE;
	}
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_h265_vbr_params(mc_h265_vbr_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		params->intra_period = (ret == FALSE) ? RC_DEFAULT_INTRA_PERIOD :
			(uint32_t)pCfg.waveCfg.intraPeriod;
		params->frame_rate = (ret == FALSE) ? RC_DEFAULT_FRAME_RATE :
			(uint32_t)pCfg.waveCfg.frameRate;
		params->intra_qp = (ret == FALSE) ? RC_DEFAULT_INTRA_QP :
			(uint32_t)pCfg.waveCfg.intraQP;
		params->qp_map_enable = FALSE;
	}
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_h265_avbr_params(mc_h265_avbr_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		params->intra_period = (ret == FALSE) ? RC_DEFAULT_INTRA_PERIOD :
			(uint32_t)pCfg.waveCfg.intraPeriod;
		params->intra_qp = (ret == FALSE) ? RC_DEFAULT_INTRA_QP :
			(uint32_t)pCfg.waveCfg.intraQP;
		params->bit_rate = (ret == FALSE) ? RC_DEFAULT_BIT_RATE:
			((uint32_t)pCfg.RcBitRate/DEFAULT_KB_SIZE);
		params->frame_rate = (ret == FALSE) ? RC_DEFAULT_FRAME_RATE :
			(uint32_t)pCfg.waveCfg.frameRate;
		params->initial_rc_qp = (ret == FALSE) ? RC_DEFAULT_INITIAL_QP :
			pCfg.waveCfg.initialRcQp;
		params->vbv_buffer_size = (ret == FALSE) ? RC_DEFAULT_AVBR_VBV_BUF_SIZE :
			pCfg.VbvBufferSize;
		params->ctu_level_rc_enalbe = (ret == FALSE) ? 0U :
			(uint32_t)pCfg.waveCfg.cuLevelRCEnable;
		params->min_qp_I = (ret == FALSE) ? RC_DEFAULT_MIN_I_QP :
			(uint32_t)pCfg.waveCfg.minQpI;
		params->max_qp_I = (ret == FALSE) ? RC_DEFAULT_MAX_I_QP :
			(uint32_t)pCfg.waveCfg.maxQpI;
		params->min_qp_P = (ret == FALSE) ? RC_DEFAULT_MIN_P_QP :
			(uint32_t)pCfg.waveCfg.minQpP;
		params->max_qp_P = (ret == FALSE) ? RC_DEFAULT_MAX_P_QP :
			(uint32_t)pCfg.waveCfg.maxQpP;
		params->min_qp_B = (ret == FALSE) ? RC_DEFAULT_MIN_B_QP :
			(uint32_t)pCfg.waveCfg.minQpB;
		params->max_qp_B = (ret == FALSE) ? RC_DEFAULT_MAX_B_QP :
			(uint32_t)pCfg.waveCfg.maxQpB;
		params->hvs_qp_enable = (ret == FALSE) ? 1U :
			(uint32_t)pCfg.waveCfg.hvsQPEnable;
		params->hvs_qp_scale = (ret == FALSE) ? RC_DEFAULT_HVS_QP_SCALE :
			pCfg.waveCfg.hvsQpScale;
		params->max_delta_qp = (ret == FALSE) ? RC_DEFAULT_MAX_DELTA_QP :
			(uint32_t)pCfg.waveCfg.maxDeltaQp;
		params->qp_map_enable = FALSE;
	}
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_h265_qpmap_params(mc_h265_qp_map_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		params->intra_period = (ret == FALSE) ? RC_DEFAULT_INTRA_PERIOD :
			(uint32_t)pCfg.waveCfg.intraPeriod;
		params->frame_rate = (ret == FALSE) ? RC_DEFAULT_FRAME_RATE :
			(uint32_t)pCfg.waveCfg.frameRate;
		params->qp_map_array = NULL;
		params->qp_map_array_count = RC_DEFAULT_QP_MAP_ARRAY_COUNT;
	}
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_h265_fixqp_params(mc_h265_fix_qp_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		params->intra_period = (ret == FALSE) ? RC_DEFAULT_INTRA_PERIOD :
			(uint32_t)pCfg.waveCfg.intraPeriod;
		params->frame_rate = (ret == FALSE) ? RC_DEFAULT_FRAME_RATE :
			(uint32_t)pCfg.waveCfg.frameRate;
		params->force_qp_I = RC_DEFAULT_FORCE_I_QP;
		params->force_qp_P = RC_DEFAULT_FORCE_P_QP;
		params->force_qp_B = RC_DEFAULT_FORCE_B_QP;
	}
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_transrate_params(hb_u32 * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		*params = (ret == FALSE) ? RC_TRANS_DEFAULT_BIT_RATE :
				(uint32_t)pCfg.waveCfg.transRate;
	}
}

Int32 mc_video_get_default_rate_control_params(
		mc_rate_control_params_t * params)
{
	Int32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	switch (params->mode) {
	case MC_AV_RC_MODE_H264CBR:
		mc_video_get_default_h264_cbr_params(&(params->h264_cbr_params));
		break;
	case MC_AV_RC_MODE_H264VBR:
		mc_video_get_default_h264_vbr_params(&(params->h264_vbr_params));
		break;
	case MC_AV_RC_MODE_H264AVBR:
		mc_video_get_default_h264_avbr_params(&(params->h264_avbr_params));
		break;
	case MC_AV_RC_MODE_H264FIXQP:
		mc_video_get_default_h264_fixqp_params(&(params->h264_fixqp_params));
		break;
	case MC_AV_RC_MODE_H264QPMAP:
		mc_video_get_default_h264_qpmap_params(&(params->h264_qpmap_params));
		break;
	case MC_AV_RC_MODE_H265CBR:
		mc_video_get_default_h265_cbr_params(&(params->h265_cbr_params));
		break;
	case MC_AV_RC_MODE_H265VBR:
		mc_video_get_default_h265_vbr_params(&(params->h265_vbr_params));
		break;
	case MC_AV_RC_MODE_H265AVBR:
		mc_video_get_default_h265_avbr_params(&(params->h265_avbr_params));
		break;
	case MC_AV_RC_MODE_H265FIXQP:
		mc_video_get_default_h265_fixqp_params(&(params->h265_fixqp_params));
		break;
	case MC_AV_RC_MODE_H265QPMAP:
		mc_video_get_default_h265_qpmap_params(&(params->h265_qpmap_params));
		break;
	case MC_AV_RC_MODE_MJPEGFIXQP:
		mc_video_get_default_mjpeg_fixqp_params(&(params->mjpeg_fixqp_params));
		break;
	default:
		VLOG(ERR, "%s <%s:%d> Fail to get rate control parameters.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void mc_video_set_dynamic_h264_cbr_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		const mc_h264_cbr_params_t * params)
{
	mc_h264_cbr_params_t *preParams;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return;
	}

	preParams = &encConfig->rc_params.h264_cbr_params;
	if ((preParams->intra_period != params->intra_period) ||
		(preParams->intra_qp != params->intra_qp)) {
		dynamicParams->avcIdrPeriod = (int32_t)params->intra_period;
		dynamicParams->intraPeriod = (int32_t)params->intra_period;
		dynamicParams->intraQP = (int32_t)params->intra_qp;
		dynamicParams->forcedIdrHeaderEnable = (int32_t)encConfig->force_idr_header;
		dynamicParams->idrEnable = encConfig->enable_idr;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_INTRA_PARAM;
		preParams->intra_period = params->intra_period;
		preParams->intra_qp = params->intra_qp;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->bit_rate != params->bit_rate) {
		dynamicParams->bitRate = (int32_t)params->bit_rate * DEFAULT_KB_BITRATE;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_RC_TARGET_RATE;
		preParams->bit_rate = params->bit_rate;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->frame_rate != params->frame_rate) {
		dynamicParams->frameRate = (int32_t)params->frame_rate;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_RC_FRAME_RATE;
		preParams->frame_rate = params->frame_rate;
		encConfig->dynamicParamChanged = TRUE;
	}

	if ((preParams->hvs_qp_enable != params->hvs_qp_enable) ||
		(preParams->hvs_qp_scale != params->hvs_qp_scale) ||
		(preParams->vbv_buffer_size != params->vbv_buffer_size)) {
		dynamicParams->vbvBufferSize = params->vbv_buffer_size;
		dynamicParams->hvsQPEnable = (int32_t)params->hvs_qp_enable;
		dynamicParams->hvsQpScale = params->hvs_qp_scale;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_RC;
		preParams->vbv_buffer_size = params->vbv_buffer_size;
		preParams->hvs_qp_enable = params->hvs_qp_enable;
		preParams->hvs_qp_scale = params->hvs_qp_scale;
		encConfig->dynamicParamChanged = TRUE;
	}

	if ((preParams->min_qp_I != params->min_qp_I) ||
		(preParams->max_qp_I != params->max_qp_I) ||
		(preParams->max_delta_qp != params->max_delta_qp)) {
		dynamicParams->minQpI = (int32_t)params->min_qp_I;
		dynamicParams->maxQpI = (int32_t)params->max_qp_I;
		dynamicParams->hvsMaxDeltaQp = (int32_t)params->max_delta_qp;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_RC_MIN_MAX_QP;
		preParams->min_qp_I = params->min_qp_I;
		preParams->max_qp_I = params->max_qp_I;
		preParams->max_delta_qp = params->max_delta_qp;
		encConfig->dynamicParamChanged = TRUE;
	}

	if ((preParams->min_qp_P != params->min_qp_P) ||
		(preParams->max_qp_P != params->max_qp_P) ||
		(preParams->min_qp_B != params->min_qp_B) ||
		(preParams->max_qp_B != params->max_qp_B)) {
		dynamicParams->minQpP = (int32_t)params->min_qp_P;
		dynamicParams->maxQpP = (int32_t)params->max_qp_P;
		dynamicParams->minQpB = (int32_t)params->min_qp_B;
		dynamicParams->maxQpB = (int32_t)params->max_qp_B;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_RC_INTER_MIN_MAX_QP;
		preParams->min_qp_P = params->min_qp_P;
		preParams->max_qp_P = params->max_qp_P;
		preParams->min_qp_B = params->min_qp_B;
		preParams->max_qp_B = params->max_qp_B;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->qp_map_enable != params->qp_map_enable) {
		preParams->qp_map_enable = params->qp_map_enable;
		encConfig->paramChanged = TRUE;
	}
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void mc_video_set_dynamic_h264_vbr_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		mc_h264_vbr_params_t * params)
{
	mc_h264_vbr_params_t *preParams;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return;
	}

	preParams = &encConfig->rc_params.h264_vbr_params;
	if ((preParams->intra_period != params->intra_period) ||
		(preParams->intra_qp != params->intra_qp)) {
		dynamicParams->avcIdrPeriod = (int32_t)params->intra_period;
		dynamicParams->intraPeriod = (int32_t)params->intra_period;
		dynamicParams->intraQP = (int32_t)params->intra_qp;
		dynamicParams->forcedIdrHeaderEnable = (int32_t)encConfig->force_idr_header;
		dynamicParams->idrEnable = encConfig->enable_idr;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_INTRA_PARAM;
		preParams->intra_period = params->intra_period;
		preParams->intra_qp = params->intra_qp;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->frame_rate != params->frame_rate) {
		dynamicParams->frameRate = (int32_t)params->frame_rate;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_RC_FRAME_RATE;
		preParams->frame_rate = params->frame_rate;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->qp_map_enable != params->qp_map_enable) {
		preParams->qp_map_enable = params->qp_map_enable;
		encConfig->paramChanged = TRUE;
	}
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void mc_video_set_dynamic_h264_avbr_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		mc_h264_avbr_params_t * params)
{
	mc_h264_avbr_params_t *preParams;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return;
	}

	preParams = &encConfig->rc_params.h264_avbr_params;
	if ((preParams->intra_period != params->intra_period) ||
		(preParams->intra_qp != params->intra_qp)) {
		dynamicParams->avcIdrPeriod = (int32_t)params->intra_period;
		dynamicParams->intraPeriod = (int32_t)params->intra_period;
		dynamicParams->intraQP = (int32_t)params->intra_qp;
		dynamicParams->forcedIdrHeaderEnable = (int32_t)encConfig->force_idr_header;
		dynamicParams->idrEnable = encConfig->enable_idr;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_INTRA_PARAM;
		preParams->intra_period = params->intra_period;
		preParams->intra_qp = params->intra_qp;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->bit_rate != params->bit_rate) {
		dynamicParams->bitRate = (int32_t)params->bit_rate * DEFAULT_KB_BITRATE;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_RC_TARGET_RATE;
		preParams->bit_rate = params->bit_rate;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->frame_rate != params->frame_rate) {
		dynamicParams->frameRate = (int32_t)params->frame_rate;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_RC_FRAME_RATE;
		preParams->frame_rate = params->frame_rate;
		encConfig->dynamicParamChanged = TRUE;
	}

	if ((preParams->hvs_qp_enable != params->hvs_qp_enable) ||
		(preParams->hvs_qp_scale != params->hvs_qp_scale) ||
		(preParams->vbv_buffer_size != params->vbv_buffer_size)) {
		dynamicParams->vbvBufferSize = params->vbv_buffer_size;
		dynamicParams->hvsQPEnable = (int32_t)params->hvs_qp_enable;
		dynamicParams->hvsQpScale = params->hvs_qp_scale;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_RC;
		preParams->vbv_buffer_size = params->vbv_buffer_size;
		preParams->hvs_qp_enable = params->hvs_qp_enable;
		preParams->hvs_qp_scale = params->hvs_qp_scale;
		encConfig->dynamicParamChanged = TRUE;
	}

	if ((preParams->min_qp_I != params->min_qp_I) ||
		(preParams->max_qp_I != params->max_qp_I) ||
		(preParams->max_delta_qp != params->max_delta_qp)) {
		dynamicParams->minQpI = (int32_t)params->min_qp_I;
		dynamicParams->maxQpI = (int32_t)params->max_qp_I;
		dynamicParams->hvsMaxDeltaQp = (int32_t)params->max_delta_qp;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_RC_MIN_MAX_QP;
		preParams->min_qp_I = params->min_qp_I;
		preParams->max_qp_I = params->max_qp_I;
		preParams->max_delta_qp = params->max_delta_qp;
		encConfig->dynamicParamChanged = TRUE;
	}

	if ((preParams->min_qp_P != params->min_qp_P) ||
		(preParams->max_qp_P != params->max_qp_P) ||
		(preParams->min_qp_B != params->min_qp_B) ||
		(preParams->max_qp_B != params->max_qp_B)) {
		dynamicParams->minQpP = (int32_t)params->min_qp_P;
		dynamicParams->maxQpP = (int32_t)params->max_qp_P;
		dynamicParams->minQpB = (int32_t)params->min_qp_B;
		dynamicParams->maxQpB = (int32_t)params->max_qp_B;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_RC_INTER_MIN_MAX_QP;
		preParams->min_qp_P = params->min_qp_P;
		preParams->max_qp_P = params->max_qp_P;
		preParams->min_qp_B = params->min_qp_B;
		preParams->max_qp_B = params->max_qp_B;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->qp_map_enable != params->qp_map_enable) {
		preParams->qp_map_enable = params->qp_map_enable;
		encConfig->paramChanged = TRUE;
	}
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void mc_video_set_dynamic_h264_qpmap_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		mc_h264_qp_map_params_t * params)
{
	mc_h264_qp_map_params_t *preParams;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return;
	}

	preParams = &encConfig->rc_params.h264_qpmap_params;
	if (preParams->intra_period != params->intra_period) {
		dynamicParams->avcIdrPeriod = (int32_t)params->intra_period;
		dynamicParams->intraPeriod = (int32_t)params->intra_period;
		dynamicParams->intraQP = 0;
		dynamicParams->forcedIdrHeaderEnable = (int32_t)encConfig->force_idr_header;
		dynamicParams->idrEnable = encConfig->enable_idr;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_INTRA_PARAM;
		preParams->intra_period = params->intra_period;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->frame_rate != params->frame_rate) {
		dynamicParams->frameRate = (int32_t)params->frame_rate;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_RC_FRAME_RATE;
		preParams->frame_rate = params->frame_rate;
		encConfig->dynamicParamChanged = TRUE;
	}

	preParams->qp_map_array = params->qp_map_array;
	preParams->qp_map_array_count = params->qp_map_array_count;
	encConfig->paramChanged = TRUE;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void mc_video_set_dynamic_h264_fixqp_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		mc_h264_fix_qp_params_t * params)
{
	mc_h264_fix_qp_params_t *preParams;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return;
	}

	preParams = &encConfig->rc_params.h264_fixqp_params;
	if (preParams->intra_period != params->intra_period) {
		dynamicParams->avcIdrPeriod = (int32_t)params->intra_period;
		dynamicParams->intraPeriod = (int32_t)params->intra_period;
		dynamicParams->intraQP = 0;
		dynamicParams->forcedIdrHeaderEnable = (int32_t)encConfig->force_idr_header;
		dynamicParams->idrEnable = encConfig->enable_idr;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_INTRA_PARAM;
		preParams->intra_period = params->intra_period;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->frame_rate != params->frame_rate) {
		dynamicParams->frameRate = (int32_t)params->frame_rate;
		dynamicParams->enable_option |= (uint32_t)ENC_SET_CHANGE_PARAM_RC_FRAME_RATE;
		preParams->frame_rate = params->frame_rate;
		encConfig->dynamicParamChanged = TRUE;
	}

	if ((preParams->force_qp_I != params->force_qp_I) ||
		(preParams->force_qp_P != params->force_qp_P) ||
		(preParams->force_qp_B != params->force_qp_B)) {
		preParams->force_qp_I = params->force_qp_I;
		preParams->force_qp_P = params->force_qp_P;
		preParams->force_qp_B = params->force_qp_B;
		encConfig->paramChanged = TRUE;
	}
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void mc_video_set_dynamic_h265_cbr_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		mc_h265_cbr_params_t * params)
{
	mc_h265_cbr_params_t *preParams;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return;
	}

	preParams = &encConfig->rc_params.h265_cbr_params;
	if ((preParams->intra_period != params->intra_period) ||
		(preParams->intra_qp != params->intra_qp)) {
		dynamicParams->intraPeriod = (int32_t)params->intra_period;
		dynamicParams->intraQP = (int32_t)params->intra_qp;
		dynamicParams->forcedIdrHeaderEnable = (int32_t)encConfig->force_idr_header;
		dynamicParams->idrEnable = encConfig->enable_idr;
		if (encConfig->productId == PRODUCT_ID_420) {
			// TODO, in fact, the decodingRefreshType is changable for 420
			dynamicParams->decodingRefreshType =
				encConfig->codec_ctx.video_enc_params.gop_params.decoding_refresh_type;
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_INTRA_PARAM_CHANGE;
		} else {
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_INTRA_PARAM;
		}
		preParams->intra_period = params->intra_period;
		preParams->intra_qp = params->intra_qp;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->bit_rate != params->bit_rate) {
		dynamicParams->bitRate = (int32_t)params->bit_rate * DEFAULT_KB_BITRATE;
		if (encConfig->productId == PRODUCT_ID_420) {
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_RC_TARGET_RATE_CHANGE;
		} else {
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_RC_TARGET_RATE;
		}
		preParams->bit_rate = params->bit_rate;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->frame_rate != params->frame_rate) {
		dynamicParams->frameRate = (int32_t)params->frame_rate;
		if (encConfig->productId == PRODUCT_ID_420) {
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_FRAME_RATE_CHANGE;
		} else {
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_RC_FRAME_RATE;
		}
		preParams->frame_rate = params->frame_rate;
		encConfig->dynamicParamChanged = TRUE;
	}

	if ((preParams->hvs_qp_enable != params->hvs_qp_enable) ||
		(preParams->hvs_qp_scale != params->hvs_qp_scale) ||
		(preParams->vbv_buffer_size != params->vbv_buffer_size)) {
		dynamicParams->hvsQPEnable = (int32_t)params->hvs_qp_enable;
		dynamicParams->hvsQpScale = params->hvs_qp_scale;
		if (encConfig->productId == PRODUCT_ID_420) {
			dynamicParams->rcEnable = 1;
			dynamicParams->cuLevelRCEnable = (int32_t)preParams->ctu_level_rc_enalbe;
			// TODO(lei.zhu) fix this
			dynamicParams->hvsQpScaleEnable =
				((params->hvs_qp_enable > 0U) && (params->hvs_qp_scale > 0)) ? 1 : 0;
			dynamicParams->bitAllocMode = 0;
			dynamicParams->initBufLevelx8 = 1;
			dynamicParams->initialDelay = params->vbv_buffer_size;
			dynamicParams->initialRcQp = preParams->initial_rc_qp;
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_RC_PARAM_CHANGE;
		} else {
			dynamicParams->vbvBufferSize = params->vbv_buffer_size;
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_RC;
		}
		preParams->vbv_buffer_size = params->vbv_buffer_size;
		preParams->hvs_qp_enable = params->hvs_qp_enable;
		preParams->hvs_qp_scale = params->hvs_qp_scale;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (encConfig->productId == PRODUCT_ID_420) {
		if ((preParams->min_qp_I != params->min_qp_I) ||
			(preParams->max_qp_I != params->max_qp_I)) {
			dynamicParams->intraMinQp = (int32_t)params->min_qp_I;
			dynamicParams->intraMaxQp = (int32_t)params->max_qp_I;
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_RC_INTRA_MIN_MAX_QP_CHANGE;
			encConfig->dynamicParamChanged = TRUE;
		}
		// wave420 doesn't support B frame
		if ((preParams->min_qp_P != params->min_qp_P) ||
			(preParams->max_qp_P != params->max_qp_P) ||
			(preParams->max_delta_qp != params->max_delta_qp)) {
			dynamicParams->minQp = (int32_t)params->min_qp_P;
			dynamicParams->maxQp = (int32_t)params->max_qp_P;
			// TODO(lei.zhu) fix this
			dynamicParams->maxDeltaQp = (int32_t)params->max_delta_qp;
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_RC_MIN_MAX_QP_CHANGE;
			encConfig->dynamicParamChanged = TRUE;
		}
	} else {
		if ((preParams->min_qp_I != params->min_qp_I) ||
			(preParams->max_qp_I != params->max_qp_I) ||
			(preParams->max_delta_qp != params->max_delta_qp)) {
			dynamicParams->minQpI = (int32_t)params->min_qp_I;
			dynamicParams->maxQpI = (int32_t)params->max_qp_I;
			dynamicParams->hvsMaxDeltaQp = (int32_t)params->max_delta_qp;
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_RC_MIN_MAX_QP;
			encConfig->dynamicParamChanged = TRUE;
		}
		if ((preParams->min_qp_P != params->min_qp_P) ||
			(preParams->max_qp_P != params->max_qp_P) ||
			(preParams->min_qp_B != params->min_qp_B) ||
			(preParams->max_qp_B != params->max_qp_B)) {
			dynamicParams->minQpP = (int32_t)params->min_qp_P;
			dynamicParams->maxQpP = (int32_t)params->max_qp_P;
			dynamicParams->minQpB = (int32_t)params->min_qp_B;
			dynamicParams->maxQpB = (int32_t)params->max_qp_B;
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_RC_INTER_MIN_MAX_QP;
			encConfig->dynamicParamChanged = TRUE;
		}
	}

	preParams->min_qp_I = params->min_qp_I;
	preParams->max_qp_I = params->max_qp_I;
	preParams->min_qp_P = params->min_qp_P;
	preParams->max_qp_P = params->max_qp_P;
	preParams->min_qp_B = params->min_qp_B;
	preParams->max_qp_B = params->max_qp_B;
	preParams->max_delta_qp = params->max_delta_qp;

	if (preParams->qp_map_enable != params->qp_map_enable) {
		preParams->qp_map_enable = params->qp_map_enable;
		encConfig->paramChanged = TRUE;
	}
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void mc_video_set_dynamic_h265_vbr_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		mc_h265_vbr_params_t * params)
{
	mc_h265_vbr_params_t *preParams;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return;
	}

	preParams = &encConfig->rc_params.h265_vbr_params;
	if ((preParams->intra_period != params->intra_period) ||
		(preParams->intra_qp != params->intra_qp)) {
		dynamicParams->intraPeriod = (int32_t)params->intra_period;
		dynamicParams->intraQP = (int32_t)params->intra_qp;
		dynamicParams->forcedIdrHeaderEnable = (int32_t)encConfig->force_idr_header;
		dynamicParams->idrEnable = encConfig->enable_idr;
		if (encConfig->productId == PRODUCT_ID_420) {
			// TODO, in fact, the decodingRefreshType is changable for 420
			dynamicParams->decodingRefreshType =
				encConfig->codec_ctx.video_enc_params.gop_params.decoding_refresh_type;
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_INTRA_PARAM_CHANGE;
		} else {
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_INTRA_PARAM;
		}
		preParams->intra_period = params->intra_period;
		preParams->intra_qp = params->intra_qp;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->frame_rate != params->frame_rate) {
		dynamicParams->frameRate = (int32_t)params->frame_rate;
		if (encConfig->productId == PRODUCT_ID_420) {
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_FRAME_RATE_CHANGE;
		} else {
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_RC_FRAME_RATE;
		}
		preParams->frame_rate = params->frame_rate;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->qp_map_enable != params->qp_map_enable) {
		preParams->qp_map_enable = params->qp_map_enable;
		encConfig->paramChanged = TRUE;
	}
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void mc_video_set_dynamic_h265_avbr_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		mc_h265_avbr_params_t * params)
{
	mc_h265_avbr_params_t *preParams;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return;
	}

	preParams = &encConfig->rc_params.h265_avbr_params;
	if ((preParams->intra_period != params->intra_period) ||
		(preParams->intra_qp != params->intra_qp)) {
		dynamicParams->intraPeriod = (int32_t)params->intra_period;
		dynamicParams->intraQP = (int32_t)params->intra_qp;
		dynamicParams->forcedIdrHeaderEnable = (int32_t)encConfig->force_idr_header;
		dynamicParams->idrEnable = encConfig->enable_idr;
		if (encConfig->productId == PRODUCT_ID_420) {
			// TODO, in fact, the decodingRefreshType is changable for 420
			dynamicParams->decodingRefreshType =
				encConfig->codec_ctx.video_enc_params.gop_params.decoding_refresh_type;
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_INTRA_PARAM_CHANGE;
		} else {
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_INTRA_PARAM;
		}
		preParams->intra_period = params->intra_period;
		preParams->intra_qp = params->intra_qp;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->bit_rate != params->bit_rate) {
		dynamicParams->bitRate = (int32_t)params->bit_rate * DEFAULT_KB_BITRATE;
		if (encConfig->productId == PRODUCT_ID_420) {
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_RC_TARGET_RATE_CHANGE;
		} else {
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_RC_TARGET_RATE;
		}
		preParams->bit_rate = params->bit_rate;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->frame_rate != params->frame_rate) {
		dynamicParams->frameRate = (int32_t)params->frame_rate;
		if (encConfig->productId == PRODUCT_ID_420) {
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_FRAME_RATE_CHANGE;
		} else {
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_RC_FRAME_RATE;
		}
		preParams->frame_rate = params->frame_rate;
		encConfig->dynamicParamChanged = TRUE;
	}

	if ((preParams->hvs_qp_enable != params->hvs_qp_enable) ||
		(preParams->hvs_qp_scale != params->hvs_qp_scale) ||
		(preParams->vbv_buffer_size != params->vbv_buffer_size)) {
		dynamicParams->hvsQPEnable = (int32_t)params->hvs_qp_enable;
		dynamicParams->hvsQpScale = params->hvs_qp_scale;
		if (encConfig->productId == PRODUCT_ID_420) {
			dynamicParams->rcEnable = 1;
			dynamicParams->cuLevelRCEnable = (int32_t)preParams->ctu_level_rc_enalbe;
			// TODO(lei.zhu) fix this
			dynamicParams->hvsQpScaleEnable =
				((params->hvs_qp_enable > 0U) && (params->hvs_qp_scale > 0)) ? 1 : 0;
			dynamicParams->bitAllocMode = 0;
			dynamicParams->initBufLevelx8 = 1;
			dynamicParams->initialDelay = params->vbv_buffer_size;
			dynamicParams->initialRcQp = encConfig->rc_params.h265_avbr_params.initial_rc_qp;
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_RC_PARAM_CHANGE;
		} else {
			dynamicParams->vbvBufferSize = params->vbv_buffer_size;
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_RC;
		}
		preParams->vbv_buffer_size = params->vbv_buffer_size;
		preParams->hvs_qp_enable = params->hvs_qp_enable;
		preParams->hvs_qp_scale = params->hvs_qp_scale;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (encConfig->productId == PRODUCT_ID_420) {
		if ((preParams->min_qp_I != params->min_qp_I) ||
			(preParams->max_qp_I != params->max_qp_I)) {
			dynamicParams->intraMinQp = (int32_t)params->min_qp_I;
			dynamicParams->intraMaxQp = (int32_t)params->max_qp_I;
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_RC_INTRA_MIN_MAX_QP_CHANGE;
			encConfig->dynamicParamChanged = TRUE;
		}
		// wave420 doesn't support B frame
		if ((preParams->min_qp_P != params->min_qp_P) ||
			(preParams->max_qp_P != params->max_qp_P) ||
			(preParams->max_delta_qp != params->max_delta_qp)) {
			dynamicParams->minQp = (int32_t)params->min_qp_P;
			dynamicParams->maxQp = (int32_t)params->max_qp_P;
			// TODO(lei.zhu) fix this
			dynamicParams->maxDeltaQp = (int32_t)params->max_delta_qp;
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_RC_MIN_MAX_QP_CHANGE;
			encConfig->dynamicParamChanged = TRUE;
		}
	} else {
		if ((preParams->min_qp_I != params->min_qp_I) ||
			(preParams->max_qp_I != params->max_qp_I) ||
			(preParams->max_delta_qp != params->max_delta_qp)) {
			dynamicParams->minQpI = (int32_t)params->min_qp_I;
			dynamicParams->maxQpI = (int32_t)params->max_qp_I;
			dynamicParams->hvsMaxDeltaQp = (int32_t)params->max_delta_qp;
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_RC_MIN_MAX_QP;
			encConfig->dynamicParamChanged = TRUE;
		}
		if ((preParams->min_qp_P != params->min_qp_P) ||
			(preParams->max_qp_P != params->max_qp_P)) {
			dynamicParams->minQpP = (int32_t)params->min_qp_P;
			dynamicParams->maxQpP = (int32_t)params->max_qp_P;
			dynamicParams->minQpB = (int32_t)params->min_qp_B;
			dynamicParams->maxQpB = (int32_t)params->max_qp_B;
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_RC_INTER_MIN_MAX_QP;
			encConfig->dynamicParamChanged = TRUE;
		}
	}

	preParams->min_qp_I = params->min_qp_I;
	preParams->max_qp_I = params->max_qp_I;
	preParams->min_qp_P = params->min_qp_P;
	preParams->max_qp_P = params->max_qp_P;
	preParams->min_qp_B = params->min_qp_B;
	preParams->max_qp_B = params->max_qp_B;
	preParams->max_delta_qp = params->max_delta_qp;

	if (preParams->qp_map_enable != params->qp_map_enable) {
		encConfig->rc_params.h265_avbr_params.qp_map_enable = params->qp_map_enable;
		encConfig->paramChanged = TRUE;
	}
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void mc_video_set_dynamic_h265_qpmap_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		mc_h265_qp_map_params_t * params)
{
	mc_h265_qp_map_params_t *preParams;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return;
	}

	preParams = &encConfig->rc_params.h265_qpmap_params;
	if (preParams->intra_period != params->intra_period) {
		dynamicParams->intraPeriod = (int32_t)params->intra_period;
		dynamicParams->intraQP = 0;
		dynamicParams->forcedIdrHeaderEnable = (int32_t)encConfig->force_idr_header;
		dynamicParams->idrEnable = encConfig->enable_idr;
		if (encConfig->productId == PRODUCT_ID_420) {
			// TODO, in fact, the decodingRefreshType is changable for 420
			dynamicParams->decodingRefreshType =
				encConfig->codec_ctx.video_enc_params.gop_params.decoding_refresh_type;
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_INTRA_PARAM_CHANGE;
		} else {
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_INTRA_PARAM;
		}
		preParams->intra_period = params->intra_period;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->frame_rate != params->frame_rate) {
		dynamicParams->frameRate = (int32_t)params->frame_rate;
		if (encConfig->productId == PRODUCT_ID_420) {
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_FRAME_RATE_CHANGE;
		} else {
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_RC_FRAME_RATE;
		}
		preParams->frame_rate = params->frame_rate;
		encConfig->dynamicParamChanged = TRUE;
	}

	preParams->qp_map_array = params->qp_map_array;
	preParams->qp_map_array_count = params->qp_map_array_count;
	encConfig->paramChanged = TRUE;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void mc_video_set_dynamic_h265_fixqp_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		mc_h265_fix_qp_params_t * params)
{
	mc_h265_fix_qp_params_t *preParams;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return;
	}

	preParams = &encConfig->rc_params.h265_fixqp_params;
	if (preParams->intra_period != params->intra_period) {
		dynamicParams->intraPeriod = (int32_t)params->intra_period;
		dynamicParams->intraQP = 0;
		dynamicParams->forcedIdrHeaderEnable = (int32_t)encConfig->force_idr_header;
		dynamicParams->idrEnable = encConfig->enable_idr;
		if (encConfig->productId == PRODUCT_ID_420) {
			// TODO, in fact, the decodingRefreshType is changable for 420
			dynamicParams->decodingRefreshType =
				encConfig->codec_ctx.video_enc_params.gop_params.decoding_refresh_type;
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_INTRA_PARAM_CHANGE;
		} else {
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_INTRA_PARAM;
		}
		preParams->intra_period = params->intra_period;
		encConfig->dynamicParamChanged = TRUE;
	}

	if (preParams->frame_rate != params->frame_rate) {
		dynamicParams->frameRate = (int32_t)params->frame_rate;
		if (encConfig->productId == PRODUCT_ID_420) {
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_FRAME_RATE_CHANGE;
		} else {
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_RC_FRAME_RATE;
		}
		preParams->frame_rate = params->frame_rate;
		encConfig->dynamicParamChanged = TRUE;
	}

	if ((preParams->force_qp_I != params->force_qp_I) ||
		(preParams->force_qp_P != params->force_qp_P) ||
		(preParams->force_qp_B != params->force_qp_B)) {
		preParams->force_qp_I = params->force_qp_I;
		preParams->force_qp_P = params->force_qp_P;
		preParams->force_qp_B = params->force_qp_B;
		encConfig->paramChanged = TRUE;
	}
}

/* code review E1: No need to return value */
void mc_video_set_dynamic_transrate_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		hb_u32 * params)
{
	hb_u32 bit_rate = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return;
	}

	if (encConfig->trans_rate != *params) {
		dynamicParams->transRate = (int32_t)(*params) * DEFAULT_KB_BITRATE;
		if (encConfig->productId == PRODUCT_ID_420) {
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (uint32_t) ENC_RC_TRANS_RATE_CHANGE;
		}
		encConfig->trans_rate = *params;
		switch (encConfig->rc_params.mode) {
		case MC_AV_RC_MODE_H264CBR:
			bit_rate = encConfig->rc_params.h264_cbr_params.bit_rate * DEFAULT_U_KB_BITRATE;
			break;
		case MC_AV_RC_MODE_H264AVBR:
			bit_rate = encConfig->rc_params.h264_avbr_params.bit_rate * DEFAULT_U_KB_BITRATE;
			break;
		case MC_AV_RC_MODE_H264VBR:
		case MC_AV_RC_MODE_H264FIXQP:
		case MC_AV_RC_MODE_H264QPMAP:
			bit_rate = 0;
			break;
		case MC_AV_RC_MODE_H265CBR:
			bit_rate = encConfig->rc_params.h265_cbr_params.bit_rate * DEFAULT_U_KB_BITRATE;
			break;
		case MC_AV_RC_MODE_H265AVBR:
			bit_rate = encConfig->rc_params.h265_avbr_params.bit_rate * DEFAULT_U_KB_BITRATE;
			break;
		case MC_AV_RC_MODE_H265VBR:
		case MC_AV_RC_MODE_H265FIXQP:
		case MC_AV_RC_MODE_H265QPMAP:
			bit_rate = 0;
			break;
		default:
			VLOG(ERR, "%s <%s:%d> Fail to get rate control parameters.\n",
				FILE_TAG, __FUNCTION__, __LINE__);
			break;
		}
		if ((dynamicParams->transRate < (int32_t)bit_rate) &&
			(dynamicParams->transRate != 0)) {
			dynamicParams->transRate = 0;
		}
		encConfig->dynamicParamChanged = TRUE;
	}
}

// users should get mutex lock to do the setting
Int32 mc_video_set_dynamic_rate_control_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		mc_rate_control_params_t * params)
{
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	switch (params->mode) {
	case MC_AV_RC_MODE_H264CBR:
		mc_video_set_dynamic_h264_cbr_params(dynamicParams,
			encConfig, &params->h264_cbr_params);
		break;
	case MC_AV_RC_MODE_H264VBR:
		mc_video_set_dynamic_h264_vbr_params(dynamicParams,
			encConfig, &params->h264_vbr_params);
		break;
	case MC_AV_RC_MODE_H264AVBR:
		mc_video_set_dynamic_h264_avbr_params(dynamicParams,
			encConfig, &params->h264_avbr_params);
		break;
	case MC_AV_RC_MODE_H264FIXQP:
		mc_video_set_dynamic_h264_fixqp_params(dynamicParams,
			encConfig, &params->h264_fixqp_params);
		break;
	case MC_AV_RC_MODE_H264QPMAP:
		mc_video_set_dynamic_h264_qpmap_params(dynamicParams,
			encConfig, &params->h264_qpmap_params);
		break;
	case MC_AV_RC_MODE_H265CBR:
		mc_video_set_dynamic_h265_cbr_params(dynamicParams,
			encConfig, &params->h265_cbr_params);
		break;
	case MC_AV_RC_MODE_H265VBR:
		mc_video_set_dynamic_h265_vbr_params(dynamicParams,
			encConfig, &params->h265_vbr_params);
		break;
	case MC_AV_RC_MODE_H265AVBR:
		mc_video_set_dynamic_h265_avbr_params(dynamicParams,
			encConfig, &params->h265_avbr_params);
		break;
	case MC_AV_RC_MODE_H265FIXQP:
		mc_video_set_dynamic_h265_fixqp_params(dynamicParams,
			encConfig, &params->h265_fixqp_params);
		break;
	case MC_AV_RC_MODE_H265QPMAP:
		mc_video_set_dynamic_h265_qpmap_params(dynamicParams,
			encConfig, &params->h265_qpmap_params);
		break;
	case MC_AV_RC_MODE_MJPEGFIXQP:
		// TODO
		break;
	default:
		VLOG(ERR, "%s <%s:%d> Fail to get rate control parameters.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Int32 check_custom_gop_pic_param_valid(const mc_video_gop_params_t *params)
{
	Int32 ret = 0;
	const mc_video_custom_gop_pic_params_t *gopPicParam;

	CustomGopPicParam new_gop[MAX_GOP_NUM * 2 + 1];
	Int32 curr_poc, i, ei, gi, gop_size;
	Int32 enc_tid[MAX_GOP_NUM * 2 + 1];

	gop_size = params->custom_gop_size;

	new_gop[0].pocOffset = 0;
	new_gop[0].temporalId = 0;
	new_gop[0].picType = (int32_t)PIC_TYPE_I;
	new_gop[0].useMultiRefP = 0;
	enc_tid[0] = 0;

	for (i = 0; i < gop_size * 2; i++) {
		ei = i % gop_size;
		gi = i / gop_size;
		gopPicParam = &params->custom_gop_pic_param[ei];

		curr_poc = gi * gop_size + gopPicParam->poc_offset;
		new_gop[i + 1].pocOffset = curr_poc;
		new_gop[i + 1].temporalId = (int32_t)gopPicParam->temporal_id;
		new_gop[i + 1].picType = (int32_t)gopPicParam->pic_type;
		new_gop[i + 1].refPocL0 = gopPicParam->ref_pocL0 + gi * gop_size;
		new_gop[i + 1].refPocL1 = gopPicParam->ref_pocL1 + gi * gop_size;
		new_gop[i + 1].useMultiRefP = gopPicParam->num_ref_picL0;
		enc_tid[i + 1] = -1;
	}

	for (i = 0; i < gop_size; i++) {
		gopPicParam = &params->custom_gop_pic_param[i];

		if (gopPicParam->poc_offset <= 0) {
			VLOG(ERR, "%s CFG FAIL : the POC of the %d-th picture must be greater then -1\n",
				FILE_TAG, i + 1);
			ret = HB_MEDIA_ERR_INVALID_PARAMS;
		}
		if (gopPicParam->poc_offset > gop_size) {
			VLOG(ERR, "%s CFG FAIL : the POC of the %d-th picture must be less then GopSize + 1\n",
				FILE_TAG, i + 1);
			ret = HB_MEDIA_ERR_INVALID_PARAMS;
		}
	}

	for (ei = 1; ei < gop_size * 2 + 1; ei++) {
		CustomGopPicParam *cur_pic = &new_gop[ei];
		if (ei <= gop_size) {
			enc_tid[cur_pic->pocOffset] = cur_pic->temporalId;
			continue;
		}

		if (new_gop[ei].picType != (int32_t)PIC_TYPE_I) {
			Int32 ref_poc = cur_pic->refPocL0;
			if (enc_tid[ref_poc] < 0) { // reference picture is not encoded yet
				VLOG(ERR, "%s CFG FAIL : the 1st reference picture cannot be used as the reference of the picture (POC %d) in encoding order\n",
					FILE_TAG, cur_pic->pocOffset - gop_size);
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
			if (enc_tid[ref_poc] > cur_pic->temporalId) {
				VLOG(ERR, "%s CFG FAIL : the temporal_id of the picture (POC %d) is wrong\n",
					FILE_TAG, cur_pic->pocOffset - gop_size);
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
			if (ref_poc >= cur_pic->pocOffset) {
				VLOG(ERR, "%s CFG FAIL : the POC of the 1st reference picture of %d-th picture is wrong\n",
					FILE_TAG, cur_pic->pocOffset - gop_size);
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
		}
		if (new_gop[ei].picType != (int32_t)PIC_TYPE_P) {
			Int32 ref_poc = cur_pic->refPocL1;
			if (enc_tid[ref_poc] < 0) { // reference picture is not encoded yet
				VLOG(ERR, "%s CFG FAIL : the 2nd reference picture cannot be used as the reference of "
					"the picture (POC %d) in encoding order\n",
					FILE_TAG, cur_pic->pocOffset - gop_size);
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
			if (enc_tid[ref_poc] > cur_pic->temporalId) {
				VLOG(ERR, "%s CFG FAIL : the temporal_id of %d-th picture is wrong\n",
					FILE_TAG, cur_pic->pocOffset - gop_size);
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
			if ((new_gop[ei].picType == (int32_t)PIC_TYPE_P) &&
				(new_gop[ei].useMultiRefP > 0)) {
				if (ref_poc >= cur_pic->pocOffset) {
					VLOG(ERR, "%s CFG FAIL : the POC of the 2nd reference picture of %d-th picture is wrong\n",
						FILE_TAG, cur_pic->pocOffset - gop_size);
					ret = HB_MEDIA_ERR_INVALID_PARAMS;
				}
			} else { // HOST_PIC_TYPE_B
				if (ref_poc == cur_pic->pocOffset) {
					VLOG(ERR, "%s CFG FAIL : the POC of the 2nd reference picture of %d-th picture is wrong\n",
						FILE_TAG, cur_pic->pocOffset - gop_size);
					ret = HB_MEDIA_ERR_INVALID_PARAMS;
				}
			}
		}
		curr_poc = cur_pic->pocOffset;
		enc_tid[curr_poc] = cur_pic->temporalId;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_custom_gop_params(const mc_video_gop_params_t * params,
		hb_s32 product_id)
{
	hb_s32 ret = 0;
	int32_t num;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->custom_gop_size < GOP_MIN_CUSTOM_SIZE) ||
		(params->custom_gop_size > GOP_MAX_CUSTOM_SIZE)) {
		VLOG(ERR, "%s Invalid custom gop size(%u). Should be [%u, %u]\n",
			FILE_TAG, params->custom_gop_size,
			GOP_MIN_CUSTOM_SIZE, GOP_MAX_CUSTOM_SIZE);
	} else {
		for (num = 0; num < params->custom_gop_size; num++) {
			if ((params->custom_gop_pic_param[num].pic_type != GOP_PIC_TYPE_I) &&
				(params->custom_gop_pic_param[num].pic_type != GOP_PIC_TYPE_P) &&
				(params->custom_gop_pic_param[num].pic_type != GOP_PIC_TYPE_B)) {
				VLOG(ERR, "%s Invalid custom gop picture type(%u). Should be [%u, %u].\n",
					FILE_TAG, params->custom_gop_pic_param[num].pic_type,
					GOP_PIC_TYPE_I, GOP_PIC_TYPE_B);
				break;
			} else if ((product_id == (int32_t)PRODUCT_ID_420) &&
				(params->custom_gop_pic_param[num].pic_type == GOP_PIC_TYPE_B)) {
				VLOG(ERR, "%s Invalid custom gop picture type(%u). Should be [%u, %u].\n",
					FILE_TAG, params->custom_gop_pic_param[num].pic_type,
					GOP_PIC_TYPE_I, GOP_PIC_TYPE_P);
				break;
			} else if ((params->custom_gop_pic_param[num].poc_offset < GOP_MIN_POC_OFFSET) ||
				(params->custom_gop_pic_param[num].poc_offset > params->custom_gop_size)) {
				VLOG(ERR, "%s Invalid custom gop poc offset(%d). Should be [%d, %d].\n",
					FILE_TAG, params->custom_gop_pic_param[num].poc_offset,
					GOP_MIN_POC_OFFSET, params->custom_gop_size);
				break;
			} else if (params->custom_gop_pic_param[num].pic_qp > GOP_MAX_PIC_QP) {
				VLOG(ERR, "%s Invalid custom gop picture qp(%u). Should be [%u, %u].\n",
					FILE_TAG, params->custom_gop_pic_param[num].pic_qp,
					GOP_MIN_PIC_QP, GOP_MAX_PIC_QP);
				break;
			} else if ((product_id == (int32_t)PRODUCT_ID_420) &&
				((params->custom_gop_pic_param[num].num_ref_picL0 != GOP_MIN_REF_L0_NUM))) {
				VLOG(ERR, "%s Invalid custom gop reference L0 number(%d). Should be %d.\n",
					FILE_TAG, params->custom_gop_pic_param[num].num_ref_picL0,
					GOP_MIN_REF_L0_NUM);
				break;
			} else if (((params->custom_gop_pic_param[num].num_ref_picL0 < GOP_MIN_REF_L0_NUM) ||
				(params->custom_gop_pic_param[num].num_ref_picL0 > GOP_MAX_REF_L0_NUM))) {
				VLOG(ERR, "%s Invalid custom gop reference L0 number(%d). Should be [%d, %d].\n",
					FILE_TAG, params->custom_gop_pic_param[num].num_ref_picL0,
					GOP_MIN_REF_L0_NUM, GOP_MAX_REF_L0_NUM);
				break;
			} else if ((params->custom_gop_pic_param[num].ref_pocL0 < (-params->custom_gop_size)) ||
				(params->custom_gop_pic_param[num].ref_pocL0 > params->custom_gop_size)) {
				VLOG(ERR, "%s Invalid custom gop reference L0 POC(%d). Should be [%d, %d].\n",
					FILE_TAG, params->custom_gop_pic_param[num].ref_pocL0,
					-params->custom_gop_size, params->custom_gop_size);
				break;
			} else if ((params->custom_gop_pic_param[num].ref_pocL1 < (-params->custom_gop_size)) ||
				(params->custom_gop_pic_param[num].ref_pocL1 > params->custom_gop_size)) {
				VLOG(ERR, "%s Invalid custom gop reference L1 POC(%d). Should be [%d, %d].\n",
					FILE_TAG, params->custom_gop_pic_param[num].ref_pocL1,
					-params->custom_gop_size, params->custom_gop_size);
				break;
			} else if (params->custom_gop_pic_param[num].temporal_id > GOP_MAX_TEMPORAL_ID) {
				VLOG(ERR, "%s Invalid custom gop temporal id(%u). Should be [%u, %u].\n",
					FILE_TAG, params->custom_gop_pic_param[num].temporal_id,
					GOP_MIN_TEMPORAL_ID, GOP_MAX_TEMPORAL_ID);
				break;
			} else {
				VLOG(TRACE, "%s Custom gop picture param[%d] check pass.\n",
					FILE_TAG, num);
			}
		}
		if (num == params->custom_gop_size) {
			ret = 0;
		}
		if (ret == 0) {
			ret = check_custom_gop_pic_param_valid(params);
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_gop_params(const mc_video_gop_params_t * params,
		hb_s32 product_id)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	// check width and height
	if ((params->decoding_refresh_type != GOP_DECODING_REFRESH_TYPE_NON_IRAP) &&
		(params->decoding_refresh_type != GOP_DECODING_REFRESH_TYPE_CRA) &&
		(params->decoding_refresh_type != GOP_DECODING_REFRESH_TYPE_IDR)) {
		VLOG(ERR, "%s Invalid decoding refresh type(%d). Should be [%d, %d].\n",
			FILE_TAG, params->decoding_refresh_type,
			GOP_DECODING_REFRESH_TYPE_NON_IRAP, GOP_DECODING_REFRESH_TYPE_IDR);
	} else if ((product_id == (int32_t)PRODUCT_ID_420) &&
		(params->gop_preset_idx != GOP_MIN_PRESET_IDX) &&
		(params->gop_preset_idx != GOP_420_PRESET_IDX1) &&
		(params->gop_preset_idx != GOP_420_PRESET_IDX2) &&
		(params->gop_preset_idx != GOP_420_PRESET_IDX6)) {
		VLOG(ERR, "%s Invalid GOP preset index(%u). Should be %u, %u or %u.\n",
			FILE_TAG, params->gop_preset_idx, GOP_420_PRESET_IDX1,
			GOP_420_PRESET_IDX2, GOP_420_PRESET_IDX6);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	} else if ((params->gop_preset_idx != GOP_420_PRESET_IDX1) &&
		(params->gop_preset_idx != GOP_420_PRESET_IDX9)) {
		VLOG(ERR, "%s Invalid GOP preset index(%u). Should be %u or %u.\n",
			FILE_TAG, params->gop_preset_idx, GOP_420_PRESET_IDX1, GOP_420_PRESET_IDX9);
#else
	} else if (params->gop_preset_idx > GOP_MAX_PRESET_IDX) {
		VLOG(ERR, "%s Invalid GOP preset index(%u). Should be [%u, %u].\n",
			FILE_TAG, params->gop_preset_idx,
			GOP_MIN_PRESET_IDX, GOP_MAX_PRESET_IDX);
	} else if ((params->gop_preset_idx == GOP_MIN_PRESET_IDX) &&
		((params->custom_gop_size < GOP_MIN_CUSTOM_SIZE) ||
		(params->custom_gop_size > GOP_MAX_CUSTOM_SIZE))) {
		VLOG(ERR, "%s Invalid GOP custom size(%u). Should be [%u, %u]\n",
			FILE_TAG, params->custom_gop_size,
			GOP_MIN_CUSTOM_SIZE, GOP_MAX_CUSTOM_SIZE);
#endif
	} else if (params->gop_preset_idx != GOP_MIN_PRESET_IDX) {
		ret = 0;
	} else {
		ret = mc_video_check_custom_gop_params(params, product_id);
	}

	return ret;
}



#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static mc_pixel_10bit_format_t mc_video_enc_get_p10_pixfmt(mc_pixel_format_t pix_fmt)
{
	mc_pixel_10bit_format_t p10_ret = FORMAT_P10_NONE;
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if ((pix_fmt == MC_PIXEL_FORMAT_NV12_Y10C8) ||
			(pix_fmt == MC_PIXEL_FORMAT_NV21_Y10C8)) {
		p10_ret = FORMAT_P10_16BIT_MSB;
	} else if ((pix_fmt == MC_PIXEL_FORMAT_NV12_Y10C8_LSB) ||
			(pix_fmt == MC_PIXEL_FORMAT_NV21_Y10C8_LSB)) {
		p10_ret = FORMAT_P10_16BIT_LSB;
	}
	return p10_ret;
}

static bool mc_video_enc_pixfmt_unsupport(mc_pixel_format_t pix_fmt)
{
	if ((pix_fmt >= MC_PIXEL_FORMAT_YUV420P) && (pix_fmt <= MC_PIXEL_FORMAT_VYUY422))
		return false;
	else if ((pix_fmt >= MC_PIXEL_FORMAT_NV12_Y10C8) && (pix_fmt <= MC_PIXEL_FORMAT_NV21_Y10C8_LSB))
		return false;
	else
		return true;
}
static bool mc_video_dec_pixfmt_unsupport(mc_pixel_format_t pix_fmt)
{
	if ((pix_fmt >= MC_PIXEL_FORMAT_YUV420P) && (pix_fmt <= MC_PIXEL_FORMAT_NV21))
		return false;
	else if ((pix_fmt >= MC_PIXEL_FORMAT_NV12_Y10C8) && (pix_fmt <= MC_PIXEL_FORMAT_NV21_Y10C8_LSB))
		return false;
	else
		return true;
}
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_h264enc_params(const mc_video_codec_enc_params_t * params,
		hb_s32 product_id)
{
	hb_s32 ret = 0;
	hb_s32 max_crop_height, max_enc_height;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (product_id == (int32_t)PRODUCT_ID_420) {
		max_crop_height = H2645_WAVE420_MAX_CROP_HEIGHT;
		max_enc_height = H264_WAVE420_MAX_ENC_PIX_HEIGHT;
	} if (product_id == (int32_t)PRODUCT_ID_521) {
		max_crop_height = H2645_WAVE521_MAX_CROP_HEIGHT;
		max_enc_height = H264_WAVE521_MAX_ENC_PIX_HEIGHT;
	} else {
		max_crop_height = (int32_t)H2645_MAX_CROP_HEIGHT;
		max_enc_height = H264_MAX_ENC_PIX_HEIGHT;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	// check width and height
	if ((params->width < H264_MIN_ENC_PIX_WIDTH) ||
		(params->width > H264_MAX_ENC_PIX_WIDTH) ||
		(params->width % H264_PIX_SIZE_ALIGN != 0)) {
		VLOG(ERR, "%s Invalid h264 width(%d). Should be [%d, %d] and align with %d.\n",
			FILE_TAG, params->width,
			H264_MIN_ENC_PIX_WIDTH, H264_MAX_ENC_PIX_WIDTH, H264_PIX_SIZE_ALIGN);
	} else if ((params->height < H264_MIN_ENC_PIX_HEIGHT) ||
		(params->height > max_enc_height) ||
		(params->height % H264_PIX_SIZE_ALIGN != 0)) {
		VLOG(ERR, "%s Invalid h264 height(%d). Should be [%d, %d] and align with %d.\n",
			FILE_TAG, params->height,
			H264_MIN_ENC_PIX_HEIGHT, max_enc_height, H264_PIX_SIZE_ALIGN);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	} else if (mc_video_enc_pixfmt_unsupport(params->pix_fmt)) {
		VLOG(ERR, "%s Invalid h264 pixel format(%d). Should be [%d, %d] or [%d, %d].\n",
			FILE_TAG, params->pix_fmt,
			MC_PIXEL_FORMAT_YUV420P, MC_PIXEL_FORMAT_VYUY422,
			MC_PIXEL_FORMAT_NV12_Y10C8, MC_PIXEL_FORMAT_NV21_Y10C8_LSB);
#else
	} else if ((params->pix_fmt < MC_PIXEL_FORMAT_YUV420P || params->pix_fmt > MC_PIXEL_FORMAT_VYUY422)) {
		VLOG(ERR, "%s Invalid h264 pixel format(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pix_fmt,
			MC_PIXEL_FORMAT_YUV420P, MC_PIXEL_FORMAT_VYUY422);
#endif
	} else if ((params->bitstream_buf_count < MIN_ENC_BITSTREAM_BUF_CNT) ||
		(params->bitstream_buf_count > MAX_ENC_BITSTREAM_BUF_CNT)) {
		VLOG(ERR, "%s Invalid h264 bitstream buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->bitstream_buf_count,
			MIN_ENC_BITSTREAM_BUF_CNT, MAX_ENC_BITSTREAM_BUF_CNT);
	} else if (((params->bitstream_buf_size < MIN_ENC_BITSTREAM_BUF_SIZE) &&
		(params->bitstream_buf_size != 0U)) ||
		(params->bitstream_buf_size > MAX_ENC_BITSTREAM_BUF_SIZE) ||
		(params->bitstream_buf_size % ENC_BITSTREAM_BUF_ALIGN != 0U)) {
		VLOG(ERR, "%s Invalid h264 bitstream buffer size(%u). Should be "
			"[%u, %u] and aligned with %d.\n",
			FILE_TAG, params->bitstream_buf_size,
			MIN_ENC_BITSTREAM_BUF_SIZE, MAX_ENC_BITSTREAM_BUF_SIZE, ENC_BITSTREAM_BUF_ALIGN);
	} else if ((params->frame_buf_count < MIN_ENC_FRAME_BUF_CNT) ||
		(params->frame_buf_count > MAX_H2645_ENC_FRAME_BUF_CNT)) {
		VLOG(ERR, "%s Invalid h264 frame buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->frame_buf_count,
			MIN_ENC_FRAME_BUF_CNT, MAX_H2645_ENC_FRAME_BUF_CNT);
	} else if ((params->external_frame_buf != TRUE) &&
		(params->external_frame_buf != FALSE)) {
		VLOG(ERR, "%s Invalid h264 external framebuffer flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->external_frame_buf, FALSE, TRUE);
	} else if ((params->rc_params.mode < MC_AV_RC_MODE_H264CBR) ||
		(params->rc_params.mode > MC_AV_RC_MODE_H264QPMAP)) {
		VLOG(ERR, "%s Invalid h264 rate control mode %d. Should be [%d, %d].\n",
			FILE_TAG, params->rc_params.mode,
			MC_AV_RC_MODE_H264CBR, MC_AV_RC_MODE_H264QPMAP);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	} else if (mc_video_check_rate_control_params(&(params->rc_params),
		params->width, params->height, ((uint32_t)product_id)) != 0) {
	} else if (mc_video_check_gop_params(&(params->gop_params), product_id) != 0) {
		VLOG(ERR, "%s Invalid h264 gop parameters.\n", FILE_TAG);
	} else if ((params->h264_enc_config.h264_profile < MC_H264_PROFILE_UNSPECIFIED) ||
		(params->h264_enc_config.h264_profile > MC_H264_PROFILE_HIGH10)) {
		VLOG(ERR, "%s Invalid h264 profile(%d). Should be [%d, %d].\n",
			FILE_TAG, params->h264_enc_config.h264_profile,
			MC_H264_PROFILE_UNSPECIFIED, MC_H264_PROFILE_HIGH10);
	} else if ((params->h264_enc_config.h264_level < MC_H264_LEVEL_UNSPECIFIED) ||
		(params->h264_enc_config.h264_level > MC_H264_LEVEL5_2)) {
		VLOG(ERR, "%s Invalid h264 level(%d). Should be [%d, %d].\n",
			FILE_TAG, params->h264_enc_config.h264_level,
			MC_H264_LEVEL_UNSPECIFIED, MC_H264_LEVEL5_2);
	} else if ((params->h264_enc_config.extended_sequential < FORMAT_P10_NONE) &&
		(params->h264_enc_config.extended_sequential > FORMAT_P10_16BIT_LSB)) {
		VLOG(ERR, "%s Invalid h264 extended_sequential(%d). Should be FORMAT_P10_NONE or FORMAT_P10_16BIT_LSB.\n",
			FILE_TAG, params->h264_enc_config.extended_sequential);
	} else if ((params->rot_degree < MC_CCW_0) || (params->rot_degree > MC_CCW_270)) {
		VLOG(ERR, "%s Invalid h264 rotation degree(%d). Should be [%d, %d].\n",
			FILE_TAG, params->rot_degree, MC_CCW_0, MC_CCW_270);
	} else if ((params->mir_direction < MC_DIRECTION_NONE) ||
		(params->mir_direction > MC_HOR_VER)) {
		VLOG(ERR, "%s Invalid h264 mirror direction(%d). Should be [%d, %d].\n",
			FILE_TAG, params->mir_direction,
			MC_DIRECTION_NONE, MC_HOR_VER);
	} else if ((params->frame_cropping_flag != 1U) &&
		(params->frame_cropping_flag != 0U)) {
		VLOG(ERR, "%s Invalid h264 frame cropping flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->frame_cropping_flag,
			FALSE, TRUE);
	} else if ((params->frame_cropping_flag == 1U) &&
		((params->crop_rect.x_pos > H2645_MAX_CROP_WIDTH) ||
		(params->crop_rect.y_pos > (hb_u32)max_crop_height) ||
		(params->crop_rect.width > H2645_MAX_CROP_WIDTH) ||
		(params->crop_rect.height > (hb_u32)max_crop_height) ||
		(params->crop_rect.x_pos % H2645_CROP_ALIGN != 0U) ||
		(params->crop_rect.y_pos % H2645_CROP_ALIGN != 0U) ||
		(params->crop_rect.width % H2645_CROP_ALIGN != 0U) ||
		(params->crop_rect.height % H2645_CROP_ALIGN != 0U))) {
		VLOG(ERR, "%s Invalid h264 frame cropping size(%u %u %u %u). "
			"Width should be [%d, %d], Height should be [%d, %d], "
			"And should be aligned with %d.\n",
			FILE_TAG, params->crop_rect.x_pos, params->crop_rect.y_pos,
			params->crop_rect.width, params->crop_rect.height,
			H2645_MIN_CROP_WIDTH, H2645_MAX_CROP_WIDTH,
			H2645_MIN_CROP_HEIGHT, max_crop_height,
			H2645_CROP_ALIGN);
	} else if ((params->enable_user_pts != TRUE) &&
		(params->enable_user_pts != FALSE)) {
		VLOG(ERR, "%s Invalid h264 enable_user_pts flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->enable_user_pts,
			FALSE, TRUE);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_h265enc_params(const mc_video_codec_enc_params_t * params,
		hb_s32 product_id)
{
	hb_s32 ret = 0;
	hb_s32 max_crop_height, max_enc_height;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (product_id == (int32_t)PRODUCT_ID_420) {
		max_crop_height = H2645_WAVE420_MAX_CROP_HEIGHT;
		max_enc_height = H265_WAVE420_MAX_ENC_PIX_HEIGHT;
	} if (product_id == (int32_t)PRODUCT_ID_521) {
		max_crop_height = H2645_WAVE521_MAX_CROP_HEIGHT;
		max_enc_height = H265_WAVE521_MAX_ENC_PIX_HEIGHT;
	} else {
		max_crop_height = (int32_t)H2645_MAX_CROP_HEIGHT;
		max_enc_height = H265_MAX_ENC_PIX_HEIGHT;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	// check width and height
	if ((params->width < H265_MIN_ENC_PIX_WIDTH) ||
		(params->width > H265_MAX_ENC_PIX_WIDTH) ||
		(params->width % H265_PIX_SIZE_ALIGN != 0)) {
		VLOG(ERR, "%s Invalid h265 width(%d). Should be [%d, %d] and align with %d.\n",
			FILE_TAG, params->width,
			H265_MIN_ENC_PIX_WIDTH, H265_MAX_ENC_PIX_WIDTH, H265_PIX_SIZE_ALIGN);
	} else if ((params->height < H265_MIN_ENC_PIX_HEIGHT) ||
		(params->height > max_enc_height) ||
		(params->height % H265_PIX_SIZE_ALIGN != 0)) {
		VLOG(ERR, "%s Invalid h265 height(%d). Should be [%d, %d] and align with %d.\n",
			FILE_TAG, params->height, H265_MIN_ENC_PIX_HEIGHT,
			max_enc_height, H265_PIX_SIZE_ALIGN);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	} else if (mc_video_enc_pixfmt_unsupport(params->pix_fmt)) {
		VLOG(ERR, "%s Invalid h265 pixel format(%d). Should be [%d, %d] or [%d, %d].\n",
			FILE_TAG, params->pix_fmt,
			MC_PIXEL_FORMAT_YUV420P, MC_PIXEL_FORMAT_VYUY422,
			MC_PIXEL_FORMAT_NV12_Y10C8, MC_PIXEL_FORMAT_NV21_Y10C8_LSB);
#else
	} else if ((params->pix_fmt < MC_PIXEL_FORMAT_YUV420P) ||
		(params->pix_fmt > MC_PIXEL_FORMAT_VYUY422) ) {
		VLOG(ERR, "%s Invalid h265 pixel format(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pix_fmt,
			MC_PIXEL_FORMAT_YUV420P, MC_PIXEL_FORMAT_VYUY422);
#endif
	} else if ((params->bitstream_buf_count < MIN_ENC_BITSTREAM_BUF_CNT) ||
		(params->bitstream_buf_count > MAX_ENC_BITSTREAM_BUF_CNT)) {
		VLOG(ERR, "%s Invalid h265 bitstream buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->bitstream_buf_count,
			MIN_ENC_BITSTREAM_BUF_CNT, MAX_ENC_BITSTREAM_BUF_CNT);
	} else if (((params->bitstream_buf_size < MIN_ENC_BITSTREAM_BUF_SIZE) &&
		(params->bitstream_buf_size != 0U)) ||
		(params->bitstream_buf_size > MAX_ENC_BITSTREAM_BUF_SIZE) ||
		(params->bitstream_buf_size % ENC_BITSTREAM_BUF_ALIGN != 0U)) {
		VLOG(ERR, "%s Invalid h265 bitstream buffer size(%u). Should be "
			"[%u, %u] and aligned with %d.\n",
			FILE_TAG, params->bitstream_buf_size,
			MIN_ENC_BITSTREAM_BUF_SIZE, MAX_ENC_BITSTREAM_BUF_SIZE,
			ENC_BITSTREAM_BUF_ALIGN);
	} else if ((params->frame_buf_count < MIN_ENC_FRAME_BUF_CNT) ||
		(params->frame_buf_count > MAX_H2645_ENC_FRAME_BUF_CNT)) {
		VLOG(ERR, "%s Invalid h265 frame buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->frame_buf_count,
			MIN_ENC_FRAME_BUF_CNT, MAX_H2645_ENC_FRAME_BUF_CNT);
	} else if ((params->external_frame_buf != TRUE) &&
		(params->external_frame_buf != FALSE)) {
		VLOG(ERR, "%s Invalid h265 external framebuffer flag(%d). Should be %u or %u.\n",
			FILE_TAG, params->external_frame_buf, FALSE, TRUE);
	} else if ((params->rc_params.mode < MC_AV_RC_MODE_H265CBR) ||
		(params->rc_params.mode > MC_AV_RC_MODE_H265QPMAP)) {
		VLOG(ERR, "%s Invalid h265 rate control mode %d. Should be [%d, %d]\n",
			FILE_TAG, params->rc_params.mode,
			MC_AV_RC_MODE_H265CBR, MC_AV_RC_MODE_H265QPMAP);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	} else if (mc_video_check_rate_control_params(&(params->rc_params),
		params->width, params->height, product_id) != 0) {
	} else if (mc_video_check_gop_params(&(params->gop_params), product_id) != 0) {
		VLOG(ERR, "%s Invalid h265 gop parameters.\n", FILE_TAG);
	} else if ((params->h265_enc_config.main_still_picture_profile_enable != TRUE) &&
		(params->h265_enc_config.main_still_picture_profile_enable != FALSE)) {
		VLOG(ERR, "%s Invalid h265 main_still_picture_profile_enable flag(%d). "
			"Should be %u or %u.\n",
			FILE_TAG, params->h265_enc_config.main_still_picture_profile_enable,
			FALSE, TRUE);
	} else if ((params->h265_enc_config.h265_level < MC_H265_LEVEL_UNSPECIFIED) ||
		(params->h265_enc_config.h265_level > MC_H265_LEVEL5_1)) {
		VLOG(ERR, "%s Invalid h265 level(%d). Should be [%d, %d].\n",
			FILE_TAG, params->h265_enc_config.h265_level,
			MC_H265_LEVEL_UNSPECIFIED, MC_H265_LEVEL5_1);
	} else if ((params->h265_enc_config.h265_tier != 1) &&
		(params->h265_enc_config.h265_tier != 0)) {
		VLOG(ERR, "%s Invalid h265 tier flag(%d). Should be %u or %u.\n",
			FILE_TAG, params->h265_enc_config.h265_tier,
			FALSE, TRUE);
	} else if ((params->h265_enc_config.h265_tier != 0) &&
		(params->h265_enc_config.h265_level < MC_H265_LEVEL4)) {
		VLOG(ERR, "%s Invalid h265 tier flag(%d) and level(%d)\n",
			FILE_TAG, params->h265_enc_config.h265_tier,
			params->h265_enc_config.h265_level);
	} else if ((params->h265_enc_config.extended_sequential < FORMAT_P10_NONE) &&
		(params->h265_enc_config.extended_sequential > FORMAT_P10_16BIT_LSB)) {
		VLOG(ERR, "%s Invalid h265 extended_sequential(%d). Should be FORMAT_P10_NONE or FORMAT_P10_16BIT_LSB.\n",
			FILE_TAG, params->h265_enc_config.extended_sequential);
	} else if ((params->rot_degree < MC_CCW_0) ||
		(params->rot_degree > MC_CCW_270)) {
		VLOG(ERR, "%s Invalid h265 rotation degree(%d). Should be [%d, %d].\n",
			FILE_TAG, params->rot_degree, MC_CCW_0, MC_CCW_270);
	} else if ((params->mir_direction < MC_DIRECTION_NONE) ||
		(params->mir_direction > MC_HOR_VER)) {
		VLOG(ERR, "%s Invalid h265 mirror direction(%d). Should be [%d, %d].\n",
			FILE_TAG, params->mir_direction,
			MC_DIRECTION_NONE, MC_HOR_VER);
	} else if ((params->frame_cropping_flag != 1U) &&
		(params->frame_cropping_flag != 0U)) {
		VLOG(ERR, "%s Invalid h265 frame cropping flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->frame_cropping_flag,
			FALSE, TRUE);
	} else if ((params->frame_cropping_flag == 1U) &&
		((params->crop_rect.x_pos > H2645_MAX_CROP_WIDTH) ||
		(params->crop_rect.y_pos > (uint32_t)max_crop_height) ||
		(params->crop_rect.width > H2645_MAX_CROP_WIDTH) ||
		(params->crop_rect.height > (uint32_t)max_crop_height) ||
		(params->crop_rect.x_pos % H2645_CROP_ALIGN != 0U) ||
		(params->crop_rect.y_pos % H2645_CROP_ALIGN != 0U) ||
		(params->crop_rect.width % H2645_CROP_ALIGN != 0U) ||
		(params->crop_rect.height % H2645_CROP_ALIGN != 0U))) {
		VLOG(ERR, "%s Invalid h265 frame cropping size(%u %u %u %u). "
			"Width should be [%d, %d], Height should be [%d, %d], "
			"And should be aligned with %d.\n",
			FILE_TAG, params->crop_rect.x_pos, params->crop_rect.y_pos,
			params->crop_rect.width, params->crop_rect.height,
			H2645_MIN_CROP_WIDTH, H2645_MAX_CROP_WIDTH,
			H2645_MIN_CROP_HEIGHT, max_crop_height,
			H2645_CROP_ALIGN);
	} else if ((params->enable_user_pts != TRUE) &&
		(params->enable_user_pts != FALSE)) {
		VLOG(ERR, "%s Invalid h265 enable_user_pts flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->enable_user_pts,
			FALSE, TRUE);
	} else if ((params->h265_enc_config.transform_skip_enabled_flag != 1U) &&
		(params->h265_enc_config.transform_skip_enabled_flag != 0U)) {
		VLOG(ERR, "%s Invalid h265 transform_skip_enabled_flag flag(%u). "
			"Should be %u or %u.\n",
			FILE_TAG, params->h265_enc_config.transform_skip_enabled_flag,
			FALSE, TRUE);
	} else if ((params->h265_enc_config.lossless_mode != 1U) &&
		(params->h265_enc_config.lossless_mode != 0U)) {
		VLOG(ERR, "%s Invalid h265 lossless mode(%u). Should be %u or %u.\n",
			FILE_TAG, params->h265_enc_config.lossless_mode,
			FALSE, TRUE);
	} else if ((params->h265_enc_config.tmvp_enable != 1U) &&
		(params->h265_enc_config.tmvp_enable != 0U)) {
		VLOG(ERR, "%s Invalid h265 tmvp enable(%u). Should be %u or %u.\n",
			FILE_TAG, params->h265_enc_config.tmvp_enable,
			FALSE, TRUE);
	} else if ((params->h265_enc_config.wpp_enable != 1U) &&
		(params->h265_enc_config.wpp_enable != 0U)) {
		VLOG(ERR, "%s Invalid h265 wpp enable(%u). Should be %u or %u.\n",
			FILE_TAG, params->h265_enc_config.wpp_enable,
			FALSE, TRUE);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_h264dec_params(const mc_video_codec_dec_params_t * params,
		hb_s32 product_id)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	// check width and height
	if ((params->feed_mode <= MC_FEEDING_MODE_NONE) ||
		(params->feed_mode >= MC_FEEDING_MODE_TOTAL)) {
		VLOG(ERR, "%s Invalid feeding mode(%d). Should be [%d, %d].\n",
			FILE_TAG, params->feed_mode,
			MC_FEEDING_MODE_STREAM_SIZE, MC_FEEDING_MODE_FRAME_SIZE);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	} else if (mc_video_dec_pixfmt_unsupport(params->pix_fmt)) {
		VLOG(ERR, "%s Invalid pixel format(%d). Should be [%d, %d] or [%d, %d].\n",
			FILE_TAG, params->pix_fmt,
			MC_PIXEL_FORMAT_YUV420P, MC_PIXEL_FORMAT_NV21,
			MC_PIXEL_FORMAT_NV12_Y10C8, MC_PIXEL_FORMAT_NV21_Y10C8_LSB);
#else
	} else if ((params->pix_fmt < MC_PIXEL_FORMAT_YUV420P) ||
		(params->pix_fmt > MC_PIXEL_FORMAT_NV21)) {
		VLOG(ERR, "%s Invalid pixel format(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pix_fmt,
			MC_PIXEL_FORMAT_YUV420P, MC_PIXEL_FORMAT_NV21);
#endif
	} else if ((params->bitstream_buf_size < MIN_DEC_BITSTREAM_BUF_SIZE) ||
		(params->bitstream_buf_size > MAX_DEC_BITSTREAM_BUF_SIZE)) {
		VLOG(ERR, "%s Invalid bitstream buffer size(%u). Should be [%u, %u].\n",
			FILE_TAG, params->bitstream_buf_size,
			MIN_DEC_BITSTREAM_BUF_SIZE, MAX_DEC_BITSTREAM_BUF_SIZE);
	} else if ((params->bitstream_buf_count < MIN_DEC_BITSTREAM_BUF_CNT) ||
		(params->bitstream_buf_count > MAX_DEC_BITSTREAM_BUF_CNT)) {
		VLOG(ERR, "%s Invalid bitstream buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->bitstream_buf_count,
			MIN_DEC_BITSTREAM_BUF_CNT, MAX_DEC_BITSTREAM_BUF_CNT);
	} else if ((params->external_bitstream_buf != TRUE) &&
		(params->external_bitstream_buf != FALSE)) {
		VLOG(ERR, "%s Invalid h264 external bitstream buffer flag(%u). "
			"Should be %u or %u.\n",
			FILE_TAG, params->external_bitstream_buf, FALSE, TRUE);
	} else if ((params->frame_buf_count < MIN_DEC_FRAME_BUF_CNT) ||
		(params->frame_buf_count > MAX_DEC_FRAME_BUF_CNT)) {
		VLOG(ERR, "%s Invalid frame buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->frame_buf_count,
			MIN_DEC_FRAME_BUF_CNT, MAX_DEC_FRAME_BUF_CNT);
	} else if ((params->h264_dec_config.reorder_enable != TRUE) &&
		(params->h264_dec_config.reorder_enable != FALSE)) {
		VLOG(ERR, "%s Invalid recorder enable(%u). Should be %u or %u.\n",
			FILE_TAG, params->h264_dec_config.reorder_enable, FALSE, TRUE);
	} else if ((params->h264_dec_config.skip_mode != H264_DEC_SKIP_MODE_NORMAL) &&
		(params->h264_dec_config.skip_mode != H264_DEC_SKIP_MODE_THUMB) &&
		(params->h264_dec_config.skip_mode != H264_DEC_SKIP_MODE_NON_IRAP) &&
		(params->h264_dec_config.skip_mode != H264_DEC_SKIP_MODE_NON_REF)) {
		VLOG(ERR, "%s Invalid skip mode.(%u). Should be [%u, %u].\n",
			FILE_TAG, params->h264_dec_config.skip_mode,
			H264_DEC_SKIP_MODE_NORMAL, H264_DEC_SKIP_MODE_THUMB);
	} else if ((params->h264_dec_config.bandwidth_Opt != TRUE) &&
		(params->h264_dec_config.bandwidth_Opt != FALSE)) {
		VLOG(ERR, "%s Invalid bandwidth optimization(%u). Should be %u or %u.\n",
			FILE_TAG, params->h264_dec_config.bandwidth_Opt, FALSE, TRUE);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_h265dec_params(const mc_video_codec_dec_params_t * params,
		hb_s32 product_id)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	// check width and height
	if ((params->feed_mode <= MC_FEEDING_MODE_NONE) ||
		(params->feed_mode >= MC_FEEDING_MODE_TOTAL)) {
		VLOG(ERR, "%s Invalid feeding mode(%d). Should be [%d, %d].\n",
			FILE_TAG, params->feed_mode,
			MC_FEEDING_MODE_STREAM_SIZE, MC_FEEDING_MODE_FRAME_SIZE);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	} else if (mc_video_dec_pixfmt_unsupport(params->pix_fmt)) {
		VLOG(ERR, "%s Invalid pixel format(%d). Should be [%d, %d] or [%d, %d].\n",
			FILE_TAG, params->pix_fmt,
			MC_PIXEL_FORMAT_YUV420P, MC_PIXEL_FORMAT_NV21,
			MC_PIXEL_FORMAT_NV12_Y10C8, MC_PIXEL_FORMAT_NV21_Y10C8_LSB);
#else
	} else if ((params->pix_fmt <  MC_PIXEL_FORMAT_YUV420P) ||
		(params->pix_fmt > MC_PIXEL_FORMAT_NV21)) {
		VLOG(ERR, "%s Invalid pixel format(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pix_fmt,
			MC_PIXEL_FORMAT_YUV420P, MC_PIXEL_FORMAT_NV21);
#endif
	} else if ((params->bitstream_buf_size < MIN_DEC_BITSTREAM_BUF_SIZE) ||
		(params->bitstream_buf_size > MAX_DEC_BITSTREAM_BUF_SIZE)) {
		VLOG(ERR, "%s Invalid bitstream buffer size(%u). Should be [%u, %u].\n",
			FILE_TAG, params->bitstream_buf_size,
			MIN_DEC_BITSTREAM_BUF_SIZE, MAX_DEC_BITSTREAM_BUF_SIZE);
	} else if ((params->bitstream_buf_count < MIN_DEC_BITSTREAM_BUF_CNT) ||
		(params->bitstream_buf_count > MAX_DEC_BITSTREAM_BUF_CNT)) {
		VLOG(ERR, "%s Invalid bitstream buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->bitstream_buf_count,
			MIN_DEC_BITSTREAM_BUF_CNT, MAX_DEC_BITSTREAM_BUF_CNT);
	} else if (product_id == (int32_t)PRODUCT_ID_420 &&
		((params->bitstream_buf_count < MIN_WAVE420_DEC_BITSTREAM_BUF_CNT) ||
		(params->bitstream_buf_count > MAX_DEC_BITSTREAM_BUF_CNT))) {
		VLOG(ERR, "%s Invalid bitstream buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->bitstream_buf_count,
			MIN_WAVE420_DEC_BITSTREAM_BUF_CNT, MAX_DEC_BITSTREAM_BUF_CNT);
	} else if ((params->external_bitstream_buf != TRUE) &&
		(params->external_bitstream_buf != FALSE)) {
		VLOG(ERR, "%s Invalid h265 external bitstream buffer flag(%u). "
			"Should be %u or %u.\n",
			FILE_TAG, params->external_bitstream_buf, FALSE, TRUE);
	} else if ((params->frame_buf_count < MIN_DEC_FRAME_BUF_CNT) ||
		(params->frame_buf_count > MAX_DEC_FRAME_BUF_CNT)) {
		VLOG(ERR, "%s Invalid frame buffer count(%u). Should be [%u, %u].\n",
			FILE_TAG, params->frame_buf_count,
			MIN_DEC_FRAME_BUF_CNT, MAX_DEC_FRAME_BUF_CNT);
	} else if ((params->h265_dec_config.reorder_enable != TRUE) &&
		(params->h265_dec_config.reorder_enable != FALSE)) {
		VLOG(ERR, "%s Invalid recorder enable(%u). Should be %u or %u.\n",
			FILE_TAG, params->h265_dec_config.reorder_enable, FALSE, TRUE);
	} else if ((params->h265_dec_config.skip_mode != H265_DEC_SKIP_MODE_NORMAL) &&
		(params->h265_dec_config.skip_mode != H265_DEC_SKIP_MODE_THUMB) &&
		(params->h265_dec_config.skip_mode != H265_DEC_SKIP_MODE_NON_IRAP) &&
		(params->h265_dec_config.skip_mode != H265_DEC_SKIP_MODE_NON_REF)) {
		VLOG(ERR, "%s Invalid skip mode.(%u). Should be [%u, %u].\n",
			FILE_TAG, params->h265_dec_config.skip_mode,
			H265_DEC_SKIP_MODE_NORMAL, H265_DEC_SKIP_MODE_THUMB);
	} else if ((product_id == (int32_t)PRODUCT_ID_420) &&
		(params->h265_dec_config.skip_mode == H265_DEC_SKIP_MODE_THUMB)) {
		VLOG(ERR, "%s Unsupported skip mode(%d) for current product.\n",
			FILE_TAG, params->h265_dec_config.skip_mode);
		ret = HB_MEDIA_ERR_UNSUPPORTED_FEATURE;
	} else if ((params->h265_dec_config.cra_as_bla != TRUE) &&
		(params->h265_dec_config.cra_as_bla != FALSE)) {
		VLOG(ERR, "%s Invalid CRA as BLA(%u). Should be %u or %u.\n",
			FILE_TAG, params->h265_dec_config.cra_as_bla, FALSE, TRUE);
	} else if ((params->h265_dec_config.bandwidth_Opt != TRUE) &&
		(params->h265_dec_config.bandwidth_Opt != FALSE)) {
		VLOG(ERR, "%s Invalid bandwidth optimization(%u). Should be %u or %u.\n",
			FILE_TAG, params->h265_dec_config.bandwidth_Opt, FALSE, TRUE);
	} else if ((params->h265_dec_config.dec_temporal_id_mode != H265_DEC_TEMPORAL_ID_MODE0) &&
		(params->h265_dec_config.dec_temporal_id_mode != H265_DEC_TEMPORAL_ID_MODE1)) {
		VLOG(ERR, "%s Invalid temporal id mode(%u). Should be [%u, %u].\n",
			FILE_TAG, params->h265_dec_config.dec_temporal_id_mode,
			H265_DEC_TEMPORAL_ID_MODE0, H265_DEC_TEMPORAL_ID_MODE1);
	} else if ((product_id == (int32_t)PRODUCT_ID_420) &&
		(params->h265_dec_config.dec_temporal_id_mode != H265_DEC_TEMPORAL_ID_MODE0)) {
		VLOG(ERR, "%s Unsupported temporal id mode(%d) for current product.\n",
			FILE_TAG, params->h265_dec_config.dec_temporal_id_mode);
		ret = HB_MEDIA_ERR_UNSUPPORTED_FEATURE;
	} else if (params->h265_dec_config.target_dec_temporal_id_plus1 > H265_MAX_DEC_TARGET_TEMPORAL_ID_PLUS1) {
		VLOG(ERR, "%s Invalid temporal id(%u). Should be [%u, %u].\n",
			FILE_TAG, params->h265_dec_config.target_dec_temporal_id_plus1,
			H265_MIN_DEC_TARGET_TEMPORAL_ID_PLUS1,
			H265_MAX_DEC_TARGET_TEMPORAL_ID_PLUS1);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_mc_context_init_validity(hb_s32 product_id, media_codec_id_t id, BOOL encoder)
{
	if ((encoder != TRUE) && (encoder != FALSE)) {
		VLOG(ERR, "%s Invalid encoder flag(%u). Should be %u or %u.\n",
			FILE_TAG, encoder, FALSE, TRUE);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (mc_video_get_h26x_base_type(id) == MEDIA_CODEC_ID_H264) {
		if (product_id == (int32_t)PRODUCT_ID_NONE) {
			product_id = VPU_GetProductId(mc_video_get_core_idx(id));
		}

		if (product_id == (int32_t)PRODUCT_ID_420) {
			VLOG(ERR, "%s Unsupported h264 for current product.\n", FILE_TAG);
			return HB_MEDIA_ERR_INVALID_PARAMS;
		}
	}

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_mc_context_validity(const media_codec_context_t * ctx,
		hb_s32 product_id, hb_s32 chip_id)
{
	hb_s32 ret = 0;

	if (ctx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL ctx!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((ctx->encoder != TRUE) && (ctx->encoder != FALSE)) {
		VLOG(ERR, "%s Invalid encoder flag(%u). Should be %u or %u.\n",
			FILE_TAG, ctx->encoder, FALSE, TRUE);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (product_id == (int32_t)PRODUCT_ID_NONE) {
		product_id = VPU_GetProductId(mc_video_get_core_idx(ctx->codec_id));
	}
	if ((chip_id == (int32_t)CHIP_ID_X3E) && (ctx->encoder) &&
		(mc_video_get_h26x_base_type(ctx->codec_id) == MEDIA_CODEC_ID_H264 ||
		 mc_video_get_h26x_base_type(ctx->codec_id) == MEDIA_CODEC_ID_H265)) {
		if ((ctx->video_enc_params.width * ctx->video_enc_params.height >
			MAX_X3E_H2645_RESOLUTION) ||
			(ctx->video_enc_params.width > MAX_X3E_H2645_WIDTH) ||
			(ctx->video_enc_params.height > MAX_X3E_H2645_HEIGHT_ROT)) {
			VLOG(ERR, "%s Invalid width(%d) and height(%d). MAX resolution is %d(%d*%d).\n",
				FILE_TAG, ctx->video_enc_params.width,
				ctx->video_enc_params.height, MAX_X3E_H2645_RESOLUTION,
				MAX_X3E_H2645_WIDTH, MAX_X3E_H2645_HEIGHT);
			return HB_MEDIA_ERR_INVALID_PARAMS;
		}
	}

	switch (ctx->codec_id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		if (product_id == (int32_t)PRODUCT_ID_420) {
			VLOG(ERR, "%s Unsupported h264 for current product.\n", FILE_TAG);
			ret = HB_MEDIA_ERR_UNSUPPORTED_FEATURE;
			break;
		}
		if (ctx->encoder) {
			ret = mc_video_check_h264enc_params(&(ctx->video_enc_params),
					product_id);
		} else {
			ret = mc_video_check_h264dec_params(&(ctx->video_dec_params),
					product_id);
		}
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		if (ctx->encoder) {
			ret = mc_video_check_h265enc_params(&(ctx->video_enc_params),
					product_id);
		} else {
			ret = mc_video_check_h265dec_params(&(ctx->video_dec_params),
					product_id);
		}
		break;
	case MEDIA_CODEC_ID_MJPEG:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_MJPEG_HW1:
	case MEDIA_CODEC_ID_MJPEG_HW2:
#endif
		if (ctx->encoder) {
			ret = mc_video_check_mjpegenc_params(&(ctx->video_enc_params));
		} else {
			ret = mc_video_check_mjpegdec_params(&(ctx->video_dec_params));
		}
		break;
	case MEDIA_CODEC_ID_JPEG:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_JPEG_HW1:
	case MEDIA_CODEC_ID_JPEG_HW2:
#endif
		if (ctx->encoder) {
			ret = mc_video_check_jpegenc_params(&(ctx->video_enc_params));
		} else {
			ret = mc_video_check_jpegdec_params(&(ctx->video_dec_params));
		}
		break;
	case MEDIA_CODEC_ID_AAC:
		if (ctx->encoder) {
			ret = mc_audio_check_aacEnc_params(&(ctx->audio_enc_params));
		} else {
			ret = mc_audio_check_aacDec_params(&(ctx->audio_dec_params));
		}
		break;
	case MEDIA_CODEC_ID_FLAC:
		if (ctx->encoder) {
			ret = mc_audio_check_flacEnc_params(&(ctx->audio_enc_params));
		} else {
			ret = mc_audio_check_flacDec_params(&(ctx->audio_dec_params));
		}
		break;
	case MEDIA_CODEC_ID_PCM_MULAW:
		if (ctx->encoder) {
			ret = mc_audio_check_g711Enc_params(&(ctx->audio_enc_params));
		} else {
			ret = mc_audio_check_mulawDec_params(&(ctx->audio_dec_params));
		}
		break;
	case MEDIA_CODEC_ID_PCM_ALAW:
		if (ctx->encoder) {
			ret = mc_audio_check_g711Enc_params(&(ctx->audio_enc_params));
		} else {
			ret = mc_audio_check_alawDec_params(&(ctx->audio_dec_params));
		}
		break;
	case MEDIA_CODEC_ID_ADPCM_G726:
		if (ctx->encoder) {
			ret = mc_audio_check_g726Enc_params(&(ctx->audio_enc_params));
		} else {
			ret = mc_audio_check_g726Dec_params(&(ctx->audio_dec_params));
		}
		break;
	case MEDIA_CODEC_ID_ADPCM:
		if (ctx->encoder) {
			ret = mc_audio_check_adpcmEnc_params(&(ctx->audio_enc_params));
		} else {
			ret = mc_audio_check_adpcmDec_params(&(ctx->audio_dec_params));
		}
		break;
	case MEDIA_CODEC_ID_MP3:
	case MEDIA_CODEC_ID_MP2:
	case MEDIA_CODEC_ID_TAK:
	case MEDIA_CODEC_ID_AC3:
	case MEDIA_CODEC_ID_WMA:
	case MEDIA_CODEC_ID_AMR:
	case MEDIA_CODEC_ID_APE:
	case MEDIA_CODEC_ID_G729:
	case MEDIA_CODEC_ID_G723:
	case MEDIA_CODEC_ID_G722:
	case MEDIA_CODEC_ID_IAC:
	case MEDIA_CODEC_ID_RALF:
	case MEDIA_CODEC_ID_QDMC:
	case MEDIA_CODEC_ID_DTS:
	case MEDIA_CODEC_ID_GSM:
	case MEDIA_CODEC_ID_TTA:
	case MEDIA_CODEC_ID_QCELP:
	case MEDIA_CODEC_ID_MLP:
	case MEDIA_CODEC_ID_ATRAC1:
	case MEDIA_CODEC_ID_IMC:
	case MEDIA_CODEC_ID_EAC:
	case MEDIA_CODEC_ID_MP1:
	case MEDIA_CODEC_ID_SIPR:
	case MEDIA_CODEC_ID_OPUS:
	case MEDIA_CODEC_ID_CELT:
		if (ctx->encoder) {
			ret = mc_audio_check_defaultEnc_params(&(ctx->audio_enc_params));
		} else {
			ret = mc_audio_check_defaultDec_params(&(ctx->audio_dec_params));
		}
		break;
	default:
		VLOG(ERR, "%s Invalid codec id(%d). Should be [%d, %d].\n",
			FILE_TAG, ctx->codec_id,
			MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_CELT);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_h264enc_params(mc_video_codec_enc_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		osal_memset(params, 0x00, (int32_t)sizeof(mc_video_codec_enc_params_t));
		/* set common variables */
		params->width = DEFAULT_PIXEL_WIDTH;
		params->height = DEFAULT_PIXEL_HEIGHT;
		params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
		params->frame_buf_count = MIN_ENC_FRAME_BUF_CNT;
		params->external_frame_buf = FALSE;
		params->bitstream_buf_count = DEFAULT_ENC_BITSTREAM_BUF_CNT;
		params->bitstream_buf_size = DEFAULT_ENC_BITSTREAM_BUF_SIZE;
		params->rot_degree = MC_CCW_0;
		params->mir_direction = MC_DIRECTION_NONE;
		params->frame_cropping_flag = (ret == FALSE) ? 0U : 1U;
		if (params->frame_cropping_flag != 0U) {
			params->crop_rect.x_pos = (uint32_t)pCfg.waveCfg.confWinLeft;
			params->crop_rect.y_pos = (uint32_t)pCfg.waveCfg.confWinTop;
			params->crop_rect.width = (uint32_t)pCfg.waveCfg.confWinRight -
				(uint32_t)pCfg.waveCfg.confWinLeft;
			params->crop_rect.height = (uint32_t)pCfg.waveCfg.confWinBot -
				(uint32_t)pCfg.waveCfg.confWinTop;
		}
		params->enable_user_pts = FALSE;

		/* set h264 rate control parameters */
		params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
		mc_video_get_default_h264_cbr_params(
			&(params->rc_params.h264_cbr_params));

		/*set the gop parameters */
		params->gop_params.decoding_refresh_type = (ret == FALSE) ?
			GOP_DECODING_REFRESH_TYPE_IDR : pCfg.waveCfg.decodingRefreshType;

		params->gop_params.gop_preset_idx = (ret == FALSE) ?
			GOP_DEFAULT_PRESET_IDX : (uint32_t)pCfg.waveCfg.gopPresetIdx;

		/* set h264 encoding configuration */
		if (ret == FALSE) {
			params->h264_enc_config.h264_profile = MC_H264_PROFILE_UNSPECIFIED;
		} else {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			params->h264_enc_config.h264_profile = pCfg.Profile;
		}
		if (ret == FALSE) {
			params->h264_enc_config.h264_level = MC_H264_LEVEL_UNSPECIFIED;
		} else {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			params->h264_enc_config.h264_level = pCfg.level;
		}
	}
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_h265enc_params(mc_video_codec_enc_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		osal_memset(params, 0x00, (int32_t)sizeof(mc_video_codec_enc_params_t));
		/* set common variables */
		params->width = DEFAULT_PIXEL_WIDTH;
		params->height = DEFAULT_PIXEL_HEIGHT;
		params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
		params->frame_buf_count = MIN_ENC_FRAME_BUF_CNT;
		params->external_frame_buf = FALSE;
		params->bitstream_buf_count = DEFAULT_ENC_BITSTREAM_BUF_CNT;
		params->bitstream_buf_size = DEFAULT_ENC_BITSTREAM_BUF_SIZE;
		params->rot_degree = MC_CCW_0;
		params->mir_direction = MC_DIRECTION_NONE;
		params->frame_cropping_flag = (ret == FALSE) ? 0U : 1U;
		if (params->frame_cropping_flag != 0U) {
			params->crop_rect.x_pos = (uint32_t)pCfg.waveCfg.confWinLeft;
			params->crop_rect.y_pos = (uint32_t)pCfg.waveCfg.confWinTop;
			params->crop_rect.width = (uint32_t)pCfg.waveCfg.confWinRight -
				(uint32_t)pCfg.waveCfg.confWinLeft;
			params->crop_rect.height = (uint32_t)pCfg.waveCfg.confWinBot -
				(uint32_t)pCfg.waveCfg.confWinTop;
		}
		params->enable_user_pts = FALSE;

		/* set h265 rate control parameters */
		params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
		mc_video_get_default_h265_cbr_params(&(params->rc_params.h265_cbr_params));

		/*set the gop parameters */
		params->gop_params.decoding_refresh_type = (ret == FALSE) ?
			GOP_DECODING_REFRESH_TYPE_IDR : pCfg.waveCfg.decodingRefreshType;
		params->gop_params.gop_preset_idx = (ret == FALSE) ?
			GOP_DEFAULT_PRESET_IDX : (uint32_t)pCfg.waveCfg.gopPresetIdx;

		/* set h265 encoding configuration */
		params->h265_enc_config.main_still_picture_profile_enable =
			(ret == FALSE) ? FALSE : (pCfg.waveCfg.enStillPicture != 0U);
		if (ret == FALSE) {
			params->h265_enc_config.h265_level = MC_H265_LEVEL_UNSPECIFIED;
		} else {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			params->h265_enc_config.h265_level = pCfg.level;
		}
		params->h265_enc_config.h265_tier =
			(ret == FALSE) ? 0 : pCfg.tier;
		params->h265_enc_config.transform_skip_enabled_flag =
			(ret == FALSE) ? 1U : (uint32_t)pCfg.waveCfg.skipIntraTrans;
		params->h265_enc_config.lossless_mode =
			(ret == FALSE) ? 0U : (uint32_t)pCfg.waveCfg.losslessEnable;
		params->h265_enc_config.tmvp_enable =
			(ret == FALSE) ? 1U : (uint32_t)pCfg.waveCfg.tmvpEnable;
		params->h265_enc_config.wpp_enable =
			(ret == FALSE) ? 0U : (uint32_t)pCfg.waveCfg.wppenable;
	}
}

/* code review E1: No need to return value */
void mc_video_get_default_h264dec_params(mc_video_codec_dec_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, (int32_t)sizeof(mc_video_codec_dec_params_t));
		/* set common variables */
		params->feed_mode = MC_FEEDING_MODE_NONE;
		params->bitstream_buf_size = DEFAULT_DEC_BITSTREAM_BUF_SIZE;
		params->bitstream_buf_count = DEFAULT_DEC_BITSTREAM_BUF_CNT;
		params->external_bitstream_buf = FALSE;
		params->frame_buf_count = DEFAULT_DEC_FRAME_BUF_CNT;
		params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;

		/* set h264 decoding configuration */
		params->h264_dec_config.reorder_enable = TRUE;
		params->h264_dec_config.bandwidth_Opt = TRUE;
	}
}

/* code review E1: No need to return value */
void mc_video_get_default_h265dec_params(mc_video_codec_dec_params_t * params)
{
	if (params != NULL) {
		osal_memset(params, 0x00, (int32_t)sizeof(mc_video_codec_dec_params_t));
		/* set common variables */
		params->feed_mode = MC_FEEDING_MODE_NONE;
		params->bitstream_buf_size = DEFAULT_DEC_BITSTREAM_BUF_SIZE;
		params->bitstream_buf_count = DEFAULT_DEC_BITSTREAM_BUF_CNT;
		params->frame_buf_count = DEFAULT_DEC_FRAME_BUF_CNT;
		params->external_bitstream_buf = FALSE;
		params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;

		/* set h265 decoding configuration */
		params->h265_dec_config.reorder_enable = TRUE;
		params->h265_dec_config.bandwidth_Opt = TRUE;
		params->h265_dec_config.dec_temporal_id_mode = H265_DEC_TEMPORAL_ID_MODE0;
	}
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_print_videoEnc_params(EncOpenParam * params,
		VideoEncConfig * inputEncConfig)
{
	if ((params != NULL) && (inputEncConfig != NULL)) {
		VLOG(ERR,
			"%s Encode configuration [ stdMode=%d, picWidth=%d, picHeight=%d,\n"
			"kbps=%d, rotAngle=%d, mirDir=%d, ringBufferEnable=%d, outNum=%d,\n"
			"coreIdx=%d, mapType=%d, lineBufIntEn=%d, subFrameSyncEn=%d, subFrameSyncMode=%d,\n"
			"picQpY=%d, cbcrInterleave=%d, nv21=%d, needSourceConvert=%d,\n"
			"packedFormat=%d, srcFormat=%d, bitdepth=%d, secondaryAXI=%d, stream_endian=%d,\n"
			"frame_endian=%d, source_endian=%d, compareType=%d, yuv_mode=%d, loopCount=%d,\n"
			"performance=%d, bandwidth=%d, fps=%d, pfClock=%d, roi_enable=%d,\n"
			"encAUD=%d, encEOS=%d, encEOB=%d, useAsLongtermPeriod=%d,\n"
			"refLongtermPeriod=%d ]\n", FILE_TAG, inputEncConfig->stdMode,
			inputEncConfig->picWidth, inputEncConfig->picHeight,
			inputEncConfig->kbps, inputEncConfig->rotAngle,
			inputEncConfig->mirDir, inputEncConfig->ringBufferEnable,
			inputEncConfig->outNum, inputEncConfig->coreIdx,
			inputEncConfig->mapType, inputEncConfig->lineBufIntEn,
			inputEncConfig->subFrameSyncEn,
			inputEncConfig->subFrameSyncMode, inputEncConfig->picQpY,
			inputEncConfig->cbcrInterleave, inputEncConfig->nv21,
			inputEncConfig->needSourceConvert,
			inputEncConfig->packedFormat, inputEncConfig->srcFormat,
			inputEncConfig->bitdepth, inputEncConfig->secondaryAXI,
			inputEncConfig->stream_endian,
			inputEncConfig->frame_endian,
			inputEncConfig->source_endian, inputEncConfig->compareType,
			inputEncConfig->yuv_mode, inputEncConfig->loopCount,
			inputEncConfig->performance, inputEncConfig->bandwidth,
			inputEncConfig->fps, inputEncConfig->pfClock,
			inputEncConfig->roi_enable, inputEncConfig->encAUD,
			inputEncConfig->encEOS, inputEncConfig->encEOB,
			inputEncConfig->useAsLongtermPeriod,
			inputEncConfig->refLongtermPeriod);

		VLOG(ERR,
			"%s Encode open parameters [ bitstreamBuffer=0x%llx, bitstreamBufferSize=%d,\n"
			"bitstreamFormat=%d, ringBufferEnable=%d, picWidth=%d, picHeight=%d,\n"
			"linear2TiledEnable=%d, linear2TiledMode=%d, frameRateInfo=%d,\n"
			"vbvBufferSize=%d, gopSize=%d ]\n", FILE_TAG,
			params->bitstreamBuffer, params->bitstreamBufferSize,
			params->bitstreamFormat, params->ringBufferEnable,
			params->picWidth, params->picHeight,
			params->linear2TiledEnable, params->linear2TiledMode,
			params->frameRateInfo, params->vbvBufferSize,
			params->gopSize);
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Int32 mc_video_setup_videoenc_openParams(media_codec_context_t * ctx,
		EncOpenParam * params, VideoEncConfig * config)
{
	hb_s32 ret = 0;
	int32_t fd = 0, len = 0;
	uint32_t tmp = 0;
	char buf[MAX_FILE_PATH];
	char *endptr;
	int32_t i;
	EncWaveParam *waveParam;
	mc_rate_control_params_t *rate_ctl;
	int32_t extended_sequential = 0, debug_level = 0;

	if ((ctx == NULL) || (params == NULL) || (config == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid ctx %p or params %p or config %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, ctx, params, config);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_memset(params, 0, (int32_t)sizeof(EncOpenParam));
	params->bitstreamFormat = config->stdMode;
	params->coreIdx = (uint32_t)config->coreIdx;
	params->debug = FALSE;

	osal_memset(buf, 0x00, sizeof(buf));
	fd = open(g_vpu_debug_path, (int32_t)((uint32_t)O_RDONLY | (uint32_t)O_CLOEXEC));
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
		}
		close(fd);
	} else {
		VLOG(ERR, "%s <%s:%d> Fail to open %s.\n", FILE_TAG,
			__FUNCTION__, __LINE__, g_vpu_debug_path);
	}

	(void)snprintf(config->cfgFileName, sizeof(config->cfgFileName), DEFAULT_CFG_FILE_NAME);
	if (strlen(config->cfgFileName) != 0U) {
		if (GetEncOpenParam(params, config, NULL) == 0) {
			(void)snprintf(config->cfgFileName, sizeof(config->cfgFileName), "");
			if (GetEncOpenParamDefault(params, config) == 0) {
				VLOG(ERR, "%s [ERROR] Fail to parse CFG file "
					"(GetEncOpenParamDefault)\n", FILE_TAG);
				return HB_MEDIA_ERR_INVALID_PARAMS;
			}
		} else {
			if (params->bitstreamFormat == STD_HEVC) {
				params->encodeVuiRbsp = 1;
				config->vui_params.h265_vui.video_signal_type_present_flag = 1;
				config->vui_params.h265_vui.video_format = 0;
				config->vui_params.h265_vui.video_full_range_flag = 1;
			}
			if (params->bitstreamFormat == STD_AVC) {
				params->encodeVuiRbsp = 1;
				config->vui_params.h264_vui.video_signal_type_present_flag = 1;
				config->vui_params.h264_vui.video_format = 0;
				config->vui_params.h264_vui.video_full_range_flag = 1;
				config->vui_params.h264_vui.vui_timing_info_present_flag = 1;
				config->vui_params.h264_vui.vui_num_units_in_tick = 1000;
				config->vui_params.h264_vui.vui_time_scale =
				(uint32_t)params->frameRateInfo * 1000U *2U;
				config->vui_params.h264_vui.vui_fixed_frame_rate_flag = 0;
				config->vui_timing.h264_timing.vui_time_scale =
					(uint32_t)params->frameRateInfo * 1000U *2U;
				config->vui_timing.h264_timing.vui_num_units_in_tick = 1000;
			}
		}
	}
	params->picWidth = config->picWidth;
	params->picHeight = config->picHeight;
	params->sourceBufCount = (int32_t)ctx->video_enc_params.frame_buf_count;
	params->streamBufCount = (int32_t)ctx->video_enc_params.bitstream_buf_count;

	params->streamBufSize = (int32_t)ctx->video_enc_params.bitstream_buf_size;
	if (params->streamBufSize == 0) {
		if (config->srcFormat == FORMAT_420) {
			params->streamBufSize = config->picHeight * config->picWidth * 3/2;
		} else {
			params->streamBufSize = config->picHeight * config->picWidth * 2;
		}
		VLOG(INFO, "%s Using default stream buffer size %d.\n", FILE_TAG,
			params->streamBufSize);
		config->codec_ctx.video_enc_params.bitstream_buf_size =
			(uint32_t)params->streamBufSize;
	}

	if (config->optYuvPath[0] != '\0') {
		strcpy(config->yuvFileName, config->optYuvPath);
	}

	if (config->packedFormat >= (int32_t)PACKED_YUYV) {
		int32_t p10bits = 0;
		FrameBufferFormat packedFormat;
		if ((config->srcFormat == FORMAT_420_P10_16BIT_MSB) ||
			(config->srcFormat == FORMAT_420_P10_16BIT_LSB)) {
			p10bits = 16;
		}
		if ((config->srcFormat == FORMAT_420_P10_32BIT_MSB) ||
			(config->srcFormat == FORMAT_420_P10_32BIT_LSB)) {
			p10bits = 32;
		}

		packedFormat = GetPackedFormat(params->srcBitDepth,
						config->packedFormat, p10bits, 1);
		if (packedFormat == FORMAT_ERR) {
			VLOG(ERR, "%s [ERROR] Fail to GetPackedFormat\n", FILE_TAG);
			return HB_MEDIA_ERR_INVALID_PARAMS;
		}
		params->srcFormat = packedFormat;
		params->nv21 = 0;
		params->cbcrInterleave = 0;
	} else {
		params->srcFormat = config->srcFormat;
		params->nv21 = config->nv21;
	}
	params->enablePTS = ctx->video_enc_params.enable_user_pts == FALSE ? TRUE : FALSE;
	params->packedFormat = config->packedFormat;
	params->cbcrInterleave = config->cbcrInterleave;
	params->frameEndian = config->frame_endian;
	params->streamEndian = (int32_t)config->stream_endian;
	params->sourceEndian = config->source_endian;
	params->lineBufIntEn = config->lineBufIntEn;
	params->cbcrOrder = (int32_t)CBCR_ORDER_NORMAL;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	params->lowLightEnhance = config->low_light_enhance;
#endif
	waveParam = &params->EncStdParam.waveParam;
	//useRecommendEncParam;cuSizeMode;weightPredEnable;coefClearDisable;rdoSkip
	waveParam->cuSizeMode = 0x07;

	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_ENCODE_MODE) {
		waveParam->useRecommendEncParam = config->encode_mode;
	}

	if (mc_video_get_h26x_base_type(ctx->codec_id) == MEDIA_CODEC_ID_H264) {
		extended_sequential = (int32_t)ctx->video_enc_params.h264_enc_config.extended_sequential;
	} else if (mc_video_get_h26x_base_type(ctx->codec_id) == MEDIA_CODEC_ID_H265) {
		extended_sequential = (int32_t)ctx->video_enc_params.h265_enc_config.extended_sequential;
	} else {
		VLOG(ERR, "%s [ERROR] Invalid codec_id.\n", FILE_TAG);
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (ctx->video_enc_params.pix_fmt >= MC_PIXEL_FORMAT_NV12_Y10C8 &&
		ctx->video_enc_params.pix_fmt <= MC_PIXEL_FORMAT_NV21_Y10C8_LSB) {
		extended_sequential = (int32_t)mc_video_enc_get_p10_pixfmt(ctx->video_enc_params.pix_fmt);
	}
#endif
	if (extended_sequential > (int32_t)FORMAT_P10_NONE) {
		waveParam->internalBitDepth = 10;
		params->outputFormat = FORMAT_420_P10_16BIT_MSB;
		if (params->bitstreamFormat == STD_HEVC) {
			waveParam->profile = HEVC_PROFILE_MAIN10;
		}
	}

	// cropping
	if (ctx->video_enc_params.frame_cropping_flag == 1U) {
		int32_t bottom, right;
		waveParam->confWinTop = (int32_t)ctx->video_enc_params.crop_rect.y_pos;
		waveParam->confWinLeft = (int32_t)ctx->video_enc_params.crop_rect.x_pos;
		bottom = (config->picHeight
			- (int32_t)ctx->video_enc_params.crop_rect.height
			- (int32_t)ctx->video_enc_params.crop_rect.y_pos);
		if (bottom < 0) {
			bottom = 0;
		}
		waveParam->confWinBot = bottom;
		right = (config->picWidth
			- (int32_t)ctx->video_enc_params.crop_rect.width
			- (int32_t)ctx->video_enc_params.crop_rect.x_pos);
		if (right < 0) {
			right = 0;
		}
		waveParam->confWinRight = right;
	}

	// h264_enc_config and h265_enc_config
	if (params->bitstreamFormat == STD_HEVC) {
		if (ctx->video_enc_params.h265_enc_config.main_still_picture_profile_enable) {
			if (waveParam->internalBitDepth > 8) {
				waveParam->profile = HEVC_PROFILE_MAIN10_STILLPICTURE;
			} else {
				waveParam->profile = HEVC_PROFILE_STILLPICTURE;
			}
			waveParam->enStillPicture = 1;
		}
		waveParam->level = (int32_t)ctx->video_enc_params.h265_enc_config.h265_level;
		waveParam->tier = ctx->video_enc_params.h265_enc_config.h265_tier;
		waveParam->skipIntraTrans =
			(int32_t) ctx->video_enc_params.h265_enc_config.transform_skip_enabled_flag;
		waveParam->losslessEnable =
			(int32_t)ctx->video_enc_params.h265_enc_config.lossless_mode;
		waveParam->tmvpEnable =
			(int32_t)ctx->video_enc_params.h265_enc_config.tmvp_enable;
		waveParam->wppEnable =
			(int32_t)ctx->video_enc_params.h265_enc_config.wpp_enable;
	} 
	if (params->bitstreamFormat == STD_AVC) {
		waveParam->profile =
			(int32_t)ctx->video_enc_params.h264_enc_config.h264_profile;
		waveParam->level =
			(int32_t)ctx->video_enc_params.h264_enc_config.h264_level;
	}

	// GOP
	waveParam->gopPresetIdx =
		(int32_t)ctx->video_enc_params.gop_params.gop_preset_idx;
	waveParam->decodingRefreshType =
		ctx->video_enc_params.gop_params.decoding_refresh_type;
	if (waveParam->gopPresetIdx == 0) {
		waveParam->gopParam.customGopSize =
			ctx->video_enc_params.gop_params.custom_gop_size;
		for (i = 0; i < waveParam->gopParam.customGopSize; i++) {
			waveParam->gopParam.picParam[i].picType =
				(int32_t)ctx->video_enc_params.gop_params.custom_gop_pic_param[i].pic_type;
			waveParam->gopParam.picParam[i].pocOffset =
				ctx->video_enc_params.gop_params.custom_gop_pic_param[i].poc_offset;
			waveParam->gopParam.picParam[i].picQp =
				(int32_t)ctx->video_enc_params.gop_params.custom_gop_pic_param[i].pic_qp;
			waveParam->gopParam.picParam[i].refPocL0 =
				ctx->video_enc_params.gop_params.custom_gop_pic_param[i].ref_pocL0;
			waveParam->gopParam.picParam[i].refPocL1 =
				ctx->video_enc_params.gop_params.custom_gop_pic_param[i].ref_pocL1;
			waveParam->gopParam.picParam[i].temporalId =
				(int32_t)ctx->video_enc_params.gop_params.custom_gop_pic_param[i].temporal_id;
			waveParam->gopParam.picParam[i].useMultiRefP =
				ctx->video_enc_params.gop_params.custom_gop_pic_param[i].num_ref_picL0;
		}
	}

	// longterm reference
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_LONGTERM_REF) {
		params->EncStdParam.waveParam.useLongTerm =
			(config->ref_mode.use_longterm > 0U) ? 1U : 0U;
		if (params->EncStdParam.waveParam.useLongTerm == 1U) {
			config->useAsLongtermPeriod =
				(int32_t)config->ref_mode.longterm_pic_period;
			config->refLongtermPeriod =
				(int32_t)config->ref_mode.longterm_pic_using_period;
		} else {
			config->useAsLongtermPeriod = 0;
			config->refLongtermPeriod = 0;
		}
	} else {
		config->ref_mode.use_longterm = params->EncStdParam.waveParam.useLongTerm;
		config->ref_mode.longterm_pic_period = (uint32_t)config->useAsLongtermPeriod;
		config->ref_mode.longterm_pic_using_period = (uint32_t)config->refLongtermPeriod;
	}

	// Intra refresh
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_INTRA_REFRESH) {
		if (params->bitstreamFormat == STD_AVC) {
			waveParam->intraMbRefreshMode =
				config->intra_refr.intra_refresh_mode;
			waveParam->intraMbRefreshArg =
				(int32_t)config->intra_refr.intra_refresh_arg;
		} else {
			waveParam->intraRefreshMode =
				config->intra_refr.intra_refresh_mode;
			waveParam->intraRefreshArg =
				(int32_t)config->intra_refr.intra_refresh_arg;
		}
	} else {
		if (params->bitstreamFormat == STD_AVC) {
			waveParam->intraRefreshMode = 0;
			waveParam->intraRefreshArg = 0;
			config->intra_refr.intra_refresh_mode = waveParam->intraMbRefreshMode;
			config->intra_refr.intra_refresh_arg = (uint32_t)waveParam->intraMbRefreshArg;
		} else {
			waveParam->intraMbRefreshMode = 0;
			waveParam->intraMbRefreshArg = 0;
			config->intra_refr.intra_refresh_mode = waveParam->intraRefreshMode;
			config->intra_refr.intra_refresh_arg = (uint32_t)waveParam->intraRefreshArg;
		}
	}

	// rate control
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_RATE_CONTROL) {
		rate_ctl = &config->rc_params;
	} else {
		rate_ctl = &ctx->video_enc_params.rc_params;
	}
	switch (rate_ctl->mode) {
	case MC_AV_RC_MODE_H264CBR:
		waveParam->intraQP = (int32_t)rate_ctl->h264_cbr_params.intra_qp;
		waveParam->avcIdrPeriod =
			(int32_t)rate_ctl->h264_cbr_params.intra_period;
		waveParam->intraPeriod = waveParam->avcIdrPeriod;
		waveParam->mbLevelRcEnable =
			(int32_t)rate_ctl->h264_cbr_params.mb_level_rc_enalbe;
		waveParam->hvsQPEnable =
			(rate_ctl->h264_cbr_params.hvs_qp_enable > 0U) ? 1 : 0;
		if (waveParam->hvsQPEnable) {
			waveParam->hvsQpScale = rate_ctl->h264_cbr_params.hvs_qp_scale;
		}
		waveParam->hvsMaxDeltaQp =
			(int32_t)rate_ctl->h264_cbr_params.max_delta_qp;
		waveParam->initialRcQp =
			(int32_t)rate_ctl->h264_cbr_params.initial_rc_qp;
		waveParam->minQpI = (int32_t)rate_ctl->h264_cbr_params.min_qp_I;
		waveParam->maxQpI = (int32_t)rate_ctl->h264_cbr_params.max_qp_I;
		waveParam->minQpP = (int32_t)rate_ctl->h264_cbr_params.min_qp_P;
		waveParam->maxQpP = (int32_t)rate_ctl->h264_cbr_params.max_qp_P;
		waveParam->minQpB = (int32_t)rate_ctl->h264_cbr_params.min_qp_B;
		waveParam->maxQpB = (int32_t)rate_ctl->h264_cbr_params.max_qp_B;
		params->vbvBufferSize =
			rate_ctl->h264_cbr_params.vbv_buffer_size;
		params->initialDelay = params->vbvBufferSize;
		params->frameRateInfo =
			(int32_t)rate_ctl->h264_cbr_params.frame_rate;
		config->fps = (uint32_t)params->frameRateInfo;
		break;
	case MC_AV_RC_MODE_H264VBR:
		waveParam->intraQP = (int32_t)rate_ctl->h264_vbr_params.intra_qp;
		waveParam->avcIdrPeriod =
			(int32_t)rate_ctl->h264_vbr_params.intra_period;
		waveParam->intraPeriod = waveParam->avcIdrPeriod;
		params->frameRateInfo =
			(int32_t)rate_ctl->h264_vbr_params.frame_rate;
		config->fps = (uint32_t)params->frameRateInfo;
		break;
	case MC_AV_RC_MODE_H264AVBR:
		waveParam->intraQP =
			(int32_t)rate_ctl->h264_avbr_params.intra_qp;
		waveParam->avcIdrPeriod =
			(int32_t)rate_ctl->h264_avbr_params.intra_period;
		waveParam->intraPeriod = waveParam->avcIdrPeriod;
		waveParam->mbLevelRcEnable =
			(int32_t)rate_ctl->h264_avbr_params.mb_level_rc_enalbe;
		waveParam->hvsQPEnable =
			(rate_ctl->h264_avbr_params.hvs_qp_enable > 0U) ? 1 : 0;
		if (waveParam->hvsQPEnable) {
			waveParam->hvsQpScale = rate_ctl->h264_avbr_params.hvs_qp_scale;
		}
		waveParam->hvsMaxDeltaQp =
			(int32_t)rate_ctl->h264_avbr_params.max_delta_qp;
		waveParam->initialRcQp =
			(int32_t)rate_ctl->h264_avbr_params.initial_rc_qp;
		waveParam->minQpI = (int32_t)rate_ctl->h264_avbr_params.min_qp_I;
		waveParam->maxQpI = (int32_t)rate_ctl->h264_avbr_params.max_qp_I;
		waveParam->minQpP = (int32_t)rate_ctl->h264_avbr_params.min_qp_P;
		waveParam->maxQpP = (int32_t)rate_ctl->h264_avbr_params.max_qp_P;
		waveParam->minQpB = (int32_t)rate_ctl->h264_avbr_params.min_qp_B;
		waveParam->maxQpB = (int32_t)rate_ctl->h264_avbr_params.max_qp_B;
		params->vbvBufferSize =
			rate_ctl->h264_avbr_params.vbv_buffer_size;
		params->initialDelay = params->vbvBufferSize;
		params->frameRateInfo =
			(int32_t)rate_ctl->h264_avbr_params.frame_rate;
		config->fps = (uint32_t)params->frameRateInfo;
		break;
	case MC_AV_RC_MODE_H264FIXQP:
		waveParam->avcIdrPeriod =
			(int32_t)rate_ctl->h264_fixqp_params.intra_period;
		waveParam->intraPeriod = waveParam->avcIdrPeriod;
		params->frameRateInfo =
			(int32_t)rate_ctl->h264_fixqp_params.frame_rate;
		config->fps = (uint32_t)params->frameRateInfo;
		break;
	case MC_AV_RC_MODE_H264QPMAP:
		waveParam->avcIdrPeriod =
			(int32_t)rate_ctl->h264_qpmap_params.intra_period;
		waveParam->intraPeriod = waveParam->avcIdrPeriod;
		params->frameRateInfo =
			(int32_t)rate_ctl->h264_qpmap_params.frame_rate;
		config->fps = (uint32_t)params->frameRateInfo;
		waveParam->roiEnable = 1;
		break;
	case MC_AV_RC_MODE_H265CBR:
		waveParam->intraQP = (int32_t)rate_ctl->h265_cbr_params.intra_qp;
		waveParam->intraPeriod =(int32_t)
			rate_ctl->h265_cbr_params.intra_period;
		waveParam->cuLevelRCEnable =(int32_t)
			rate_ctl->h265_cbr_params.ctu_level_rc_enalbe;
		waveParam->hvsQPEnable =
			(rate_ctl->h265_cbr_params.hvs_qp_enable > 0U) ? 1 : 0;
		if (waveParam->hvsQPEnable) {
			waveParam->hvsQpScale = rate_ctl->h265_cbr_params.hvs_qp_scale;
		}
		waveParam->hvsMaxDeltaQp =(int32_t)
			rate_ctl->h265_cbr_params.max_delta_qp;
		waveParam->initialRcQp =(int32_t)
			rate_ctl->h265_cbr_params.initial_rc_qp;
		waveParam->minQpI = (int32_t)rate_ctl->h265_cbr_params.min_qp_I;
		waveParam->maxQpI = (int32_t)rate_ctl->h265_cbr_params.max_qp_I;
		waveParam->minQpP = (int32_t)rate_ctl->h265_cbr_params.min_qp_P;
		waveParam->maxQpP = (int32_t)rate_ctl->h265_cbr_params.max_qp_P;
		waveParam->minQpB = (int32_t)rate_ctl->h265_cbr_params.min_qp_B;
		waveParam->maxQpB = (int32_t)rate_ctl->h265_cbr_params.max_qp_B;
		if (config->productId == PRODUCT_ID_420) {
			waveParam->hvsQpScaleEnable =
				((waveParam->hvsQPEnable > 0) && (waveParam->hvsQpScale > 0)) ? 1 : 0;
			waveParam->intraMinQp = (uint32_t)waveParam->minQpI;
			waveParam->intraMaxQp = (uint32_t)waveParam->maxQpI;
			// Wave420 only have P frame
			waveParam->minQp = waveParam->minQpP;
			waveParam->maxQp = waveParam->maxQpP;
		}
		params->vbvBufferSize =
			rate_ctl->h265_cbr_params.vbv_buffer_size;
		params->initialDelay = params->vbvBufferSize;
		params->frameRateInfo =
			(int32_t)rate_ctl->h265_cbr_params.frame_rate;
		config->fps = (uint32_t)params->frameRateInfo;
		break;
	case MC_AV_RC_MODE_H265VBR:
		waveParam->intraQP = (int32_t)rate_ctl->h265_vbr_params.intra_qp;
		waveParam->intraPeriod =
			(int32_t)rate_ctl->h265_vbr_params.intra_period;
		params->frameRateInfo =
			(int32_t)rate_ctl->h265_vbr_params.frame_rate;
		config->fps = (uint32_t)params->frameRateInfo;
		break;
	case MC_AV_RC_MODE_H265AVBR:
		waveParam->intraQP =
			(int32_t)rate_ctl->h265_avbr_params.intra_qp;
		waveParam->intraPeriod =
			(int32_t)rate_ctl->h265_avbr_params.intra_period;
		waveParam->cuLevelRCEnable =
			(int32_t)rate_ctl->h265_avbr_params.ctu_level_rc_enalbe;
		waveParam->hvsQPEnable =
			(rate_ctl->h265_avbr_params.hvs_qp_enable > 0U) ? 1 : 0;
		if (waveParam->hvsQPEnable) {
			waveParam->hvsQpScale = rate_ctl->h265_avbr_params.hvs_qp_scale;
		}
		waveParam->hvsMaxDeltaQp =
			(int32_t)rate_ctl->h265_avbr_params.max_delta_qp;
		waveParam->initialRcQp =
			(int32_t)rate_ctl->h265_avbr_params.initial_rc_qp;
		waveParam->minQpI = (int32_t)rate_ctl->h265_avbr_params.min_qp_I;
		waveParam->maxQpI = (int32_t)rate_ctl->h265_avbr_params.max_qp_I;
		waveParam->minQpP = (int32_t)rate_ctl->h265_avbr_params.min_qp_P;
		waveParam->maxQpP = (int32_t)rate_ctl->h265_avbr_params.max_qp_P;
		waveParam->minQpB = (int32_t)rate_ctl->h265_avbr_params.min_qp_B;
		waveParam->maxQpB = (int32_t)rate_ctl->h265_avbr_params.max_qp_B;
		if (config->productId == PRODUCT_ID_420) {
			waveParam->hvsQpScaleEnable =
				((waveParam->hvsQPEnable > 0) && (waveParam->hvsQpScale > 0)) ? 1 : 0;
			waveParam->intraMinQp = (uint32_t)waveParam->minQpI;
			waveParam->intraMaxQp = (uint32_t)waveParam->maxQpI;
			// Wave420 only have P frame
			waveParam->minQp = waveParam->minQpP;
			waveParam->maxQp = waveParam->maxQpP;
		}
		params->vbvBufferSize =
			rate_ctl->h265_avbr_params.vbv_buffer_size;
		params->initialDelay = params->vbvBufferSize;
		params->frameRateInfo =
			(int32_t)rate_ctl->h265_avbr_params.frame_rate;
		config->fps = (uint32_t)params->frameRateInfo;
		break;
	case MC_AV_RC_MODE_H265FIXQP:
		waveParam->intraPeriod =
			(int32_t)rate_ctl->h265_fixqp_params.intra_period;
		params->frameRateInfo =
			(int32_t)rate_ctl->h265_fixqp_params.frame_rate;
		config->fps = (uint32_t)params->frameRateInfo;
		break;
	case MC_AV_RC_MODE_H265QPMAP:
		waveParam->intraPeriod =
			(int32_t)rate_ctl->h265_qpmap_params.intra_period;
		params->frameRateInfo =
			(int32_t)rate_ctl->h265_qpmap_params.frame_rate;
		config->fps = (uint32_t)params->frameRateInfo;
		waveParam->roiEnable = 1;
		break;
	case MC_AV_RC_MODE_MJPEGFIXQP:
		// TODO 
		break;
	default:
		VLOG(ERR, "%s [ERROR] Invalid rate control mode.\n", FILE_TAG);
		break;
	}

	// here we force the intraPeroid to 1 to make it produce right header
	if ((ctx->video_enc_params.h265_enc_config.main_still_picture_profile_enable) &&
		(config->productId == PRODUCT_ID_420)) {
		waveParam->intraPeriod = 1;
	}

	// deblk filter
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_DEBLK_FILTER) {
		if (params->bitstreamFormat == STD_AVC) {
			waveParam->disableDeblk =
				(config->deblk_filter.h264_deblk.disable_deblocking_filter_idc ==
				DEBLK_FILTER_DISABLE_IDC1) ? 1 : 0;
			waveParam->betaOffsetDiv2 =
				config->deblk_filter.h264_deblk.slice_beta_offset_div2;
			waveParam->tcOffsetDiv2 =
				config->deblk_filter.h264_deblk.slice_alpha_c0_offset_div2;
			waveParam->lfCrossSliceBoundaryEnable =
				(config->deblk_filter.h264_deblk.disable_deblocking_filter_idc ==
				DEBLK_FILTER_DISABLE_IDC1) ? 1 : 0;
		}
		if (params->bitstreamFormat == STD_HEVC) {
			waveParam->disableDeblk =
				(int32_t)config->deblk_filter.h265_deblk.slice_deblocking_filter_disabled_flag;
			waveParam->betaOffsetDiv2 =
				config->deblk_filter.h265_deblk.slice_beta_offset_div2;
			waveParam->tcOffsetDiv2 =
				config->deblk_filter.h265_deblk.slice_tc_offset_div2;
			waveParam->lfCrossSliceBoundaryEnable =
				(config->deblk_filter.h265_deblk.slice_loop_filter_across_slices_enabled_flag
				> 0U) ? 1 : 0;
		}
	} else {
		if (params->bitstreamFormat == STD_AVC) {
			config->deblk_filter.h264_deblk.disable_deblocking_filter_idc =
				(uint32_t)waveParam->disableDeblk;
			config->deblk_filter.h264_deblk.slice_beta_offset_div2 =
				waveParam->betaOffsetDiv2;
			config->deblk_filter.h264_deblk.slice_alpha_c0_offset_div2 =
				waveParam->tcOffsetDiv2;
			config->deblk_filter.h264_deblk.disable_deblocking_filter_idc =
				(uint32_t)waveParam->lfCrossSliceBoundaryEnable;
		}
		if (params->bitstreamFormat == STD_HEVC) {
			config->deblk_filter.h265_deblk.slice_deblocking_filter_disabled_flag =
				(uint32_t)waveParam->disableDeblk;
			config->deblk_filter.h265_deblk.slice_beta_offset_div2 =
				waveParam->betaOffsetDiv2;
			config->deblk_filter.h265_deblk.slice_tc_offset_div2 =
				waveParam->tcOffsetDiv2;
			config->deblk_filter.h265_deblk.slice_loop_filter_across_slices_enabled_flag =
				(uint32_t)waveParam->lfCrossSliceBoundaryEnable;
		}
	}

	// SAO
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_SAO) {
		if (params->bitstreamFormat == STD_HEVC) {
			waveParam->saoEnable =
				(config->sao_params.sample_adaptive_offset_enabled_flag > 0U) ?
				1 : 0;
		}
	} else {
		config->sao_params.sample_adaptive_offset_enabled_flag = (uint32_t)waveParam->saoEnable;
	}

	// Entropy
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_ENTROPY) {
		if (params->bitstreamFormat == STD_AVC) {
			waveParam->entropyCodingMode =
			    (int32_t)config->entropy_params.entropy_coding_mode;
		}
	} else {
		config->entropy_params.entropy_coding_mode = (uint32_t)waveParam->entropyCodingMode;
	}

	// VUI
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_VUI) {
		params->vuiRbspDataSize 	= 0;
		params->encodeHrdRbspInVPS	= 0;
		params->hrdRbspDataSize 	= 0;
	} else {
		if (params->encodeVuiRbsp != 0U) {
			if (params->bitstreamFormat == STD_HEVC) {
				config->vui_params.h265_vui.video_signal_type_present_flag = 1;
				config->vui_params.h265_vui.video_format = 0;
				config->vui_params.h265_vui.video_full_range_flag = 1;
				config->vui_params.h265_vui.vui_timing_info_present_flag = 1;
				config->vui_params.h265_vui.vui_num_units_in_tick = 1000;
				config->vui_params.h265_vui.vui_time_scale = (uint32_t)params->frameRateInfo * 1000U;
			} else if (params->bitstreamFormat == STD_AVC) {
				config->vui_params.h264_vui.video_signal_type_present_flag = 1;
				config->vui_params.h264_vui.video_format = 0;
				config->vui_params.h264_vui.video_full_range_flag = 1;
				config->vui_params.h264_vui.vui_timing_info_present_flag = 1;
				config->vui_params.h264_vui.vui_num_units_in_tick = 1000;
				config->vui_params.h264_vui.vui_time_scale =
					(uint32_t)params->frameRateInfo * 1000U *2U;
				config->vui_params.h264_vui.vui_fixed_frame_rate_flag = 0;
			} else {
				VLOG(ERR, "%s [ERROR] Invalid bitstreamFormat.\n", FILE_TAG);
			}
		}
	}

	// timescale
	if (waveParam->timeScale == 0U) {
		if (params->bitstreamFormat == STD_AVC) {
			waveParam->timeScale =
				config->fps * waveParam->numUnitsInTick * 2U;
		} else if (params->bitstreamFormat == STD_HEVC) {
			waveParam->timeScale =
				config->fps * waveParam->numUnitsInTick;
		} else {
			VLOG(ERR, "%s [ERROR] Invalid bitstreamFormat.\n", FILE_TAG);
		}
	}

	// VUI timing
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_VUI_TIMING) {
		if (params->bitstreamFormat == STD_AVC) {
			waveParam->timeScale =
				config->vui_timing.h264_timing.vui_time_scale;
			waveParam->numUnitsInTick =
				config->vui_timing.h264_timing.vui_num_units_in_tick;
			config->vui_params.h264_vui.vui_num_units_in_tick =
				config->vui_timing.h264_timing.vui_num_units_in_tick;
			config->vui_params.h264_vui.vui_time_scale =
				config->vui_timing.h264_timing.vui_time_scale;
			config->vui_params.h264_vui.vui_fixed_frame_rate_flag = (uint8_t)
				(config->vui_timing.h264_timing.fixed_frame_rate_flag & 0xffU);
		}
		if (params->bitstreamFormat == STD_HEVC) {
			waveParam->timeScale =
				config->vui_timing.h265_timing.vui_time_scale;
			waveParam->numUnitsInTick =
				config->vui_timing.h265_timing.vui_num_units_in_tick;
			waveParam->numTicksPocDiffOne =
				(uint32_t)config->vui_timing.h265_timing.vui_num_ticks_poc_diff_one_minus1;
			config->vui_params.h265_vui.vui_num_units_in_tick =
				config->vui_timing.h265_timing.vui_num_units_in_tick;
			config->vui_params.h265_vui.vui_time_scale =
				config->vui_timing.h265_timing.vui_time_scale;
			config->vui_params.h265_vui.vui_num_ticks_poc_diff_one_minus1 = (uint32_t)
				config->vui_timing.h265_timing.vui_num_ticks_poc_diff_one_minus1;
		}
	} else {
		if (params->bitstreamFormat == STD_AVC) {
			config->vui_timing.h264_timing.vui_time_scale =
				waveParam->timeScale;
			config->vui_timing.h264_timing.vui_num_units_in_tick =
				waveParam->numUnitsInTick;
		}
		if (params->bitstreamFormat == STD_HEVC) {
			config->vui_timing.h265_timing.vui_time_scale =
				waveParam->timeScale;
			config->vui_timing.h265_timing.vui_num_units_in_tick =
				waveParam->numUnitsInTick;
			config->vui_timing.h265_timing.vui_num_ticks_poc_diff_one_minus1 =
				(int32_t)waveParam->numTicksPocDiffOne;
		}
	}

	// slice
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_SLICE) {
		if (params->bitstreamFormat == STD_AVC) {
			waveParam->avcSliceMode =
				config->slice_params.h264_slice.h264_slice_mode;
			waveParam->avcSliceArg =
				config->slice_params.h264_slice.h264_slice_arg;
		}
		if (params->bitstreamFormat == STD_HEVC) {
			waveParam->independSliceMode =
				config->slice_params.h265_slice.h265_independent_slice_mode;
			waveParam->independSliceModeArg =
				config->slice_params.h265_slice.h265_independent_slice_arg;
			waveParam->dependSliceMode =
				config->slice_params.h265_slice.h265_dependent_slice_mode;
			waveParam->dependSliceModeArg =
				config->slice_params.h265_slice.h265_dependent_slice_arg;
		}
	} else {
		if (params->bitstreamFormat == STD_AVC) {
			config->slice_params.h264_slice.h264_slice_mode =
				waveParam->avcSliceMode;
			config->slice_params.h264_slice.h264_slice_arg =
				waveParam->avcSliceArg;
		}
		if (params->bitstreamFormat == STD_HEVC) {
			config->slice_params.h265_slice.h265_independent_slice_mode =
				waveParam->independSliceMode;
			config->slice_params.h265_slice.h265_independent_slice_arg =
				waveParam->independSliceModeArg;
			config->slice_params.h265_slice.h265_dependent_slice_mode =
				waveParam->dependSliceMode;
			config->slice_params.h265_slice.h265_dependent_slice_arg =
				waveParam->dependSliceModeArg;
		}
	}
	if ((config->productId == PRODUCT_ID_420) && (params->bitstreamFormat == STD_HEVC)) {
		if (waveParam->independSliceMode > SLICE_H265_INDEPEND_CTU_MODE) {
			waveParam->independSliceMode -= SLICE_H265_INDEPEND_CTU_MODE;
			params->sliceIntEnable = 1;
		}
		if (waveParam->dependSliceMode > SLICE_H265_DEPENDENT_BYTE_MODE) {
			waveParam->dependSliceMode -= SLICE_H265_DEPENDENT_BYTE_MODE;
			params->sliceIntEnable = 1;
		}
	}

	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_REQUEST_IDR) {
		// do nothing
	}
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_SKIP_PIC) {
		// do nothing
	}

	// 3dnr
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_3DNR) {
		waveParam->nrYEnable = config->noise_rd.nr_y_enable;
		waveParam->nrCbEnable = config->noise_rd.nr_cb_enable;
		waveParam->nrCrEnable = config->noise_rd.nr_cr_enable;
		waveParam->nrNoiseEstEnable = config->noise_rd.nr_est_enable;
		waveParam->nrIntraWeightY = config->noise_rd.nr_intra_weightY;
		waveParam->nrIntraWeightCb = config->noise_rd.nr_intra_weightCb;
		waveParam->nrIntraWeightCr = config->noise_rd.nr_intra_weightCr;
		waveParam->nrInterWeightY = config->noise_rd.nr_inter_weightY;
		waveParam->nrInterWeightCb = config->noise_rd.nr_inter_weightCb;
		waveParam->nrInterWeightCr = config->noise_rd.nr_inter_weightCr;
		waveParam->nrNoiseSigmaY = config->noise_rd.nr_noise_sigmaY;
		waveParam->nrNoiseSigmaCb = config->noise_rd.nr_noise_sigmaCb;
		waveParam->nrNoiseSigmaCr = config->noise_rd.nr_noise_sigmaCr;
	}

	// Smart bg
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_SMART_BG) {
		waveParam->bgDetectEnable =
			(config->smart_bg.bg_detect_enable > 0U) ? 1U : 0U;
		if (config->smart_bg.bg_detect_enable > 0U) {
			waveParam->bgThrDiff =
				(uint32_t)config->smart_bg.bg_threshold_diff;
			waveParam->bgThrMeanDiff =
				(uint32_t)config->smart_bg.bg_threshold_mean_diff;
			waveParam->bgDeltaQp =
				config->smart_bg.bg_delta_qp;
			waveParam->bgLambdaQp =
				(uint32_t)config->smart_bg.bg_lambda_qp;
			if (params->bitstreamFormat == STD_AVC) {
				waveParam->s2fmeDisable = (config->smart_bg.s2fme_disable > 0U) ? 1 : 0;
			}
		}
	}

	// monochroma
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_MONOCHROMA) {
		waveParam->monochromeEnable =
			(config->monochroma.monochroma_enable > 0U) ? 1U : 0U;
	}

	// Predunit
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_PRED_UNIT) {
		if (params->bitstreamFormat == STD_AVC) {
			waveParam->constIntraPredFlag =
				(int32_t)config->pred_unit.h264_intra_pred.constrained_intra_pred_flag;
		}
		if (params->bitstreamFormat == STD_HEVC) {
			waveParam->intraNxNEnable =
				(int32_t)config->pred_unit.h265_pred_unit.intra_nxn_enable;
			waveParam->constIntraPredFlag =
				(int32_t)config->pred_unit.h265_pred_unit.constrained_intra_pred_flag;
			waveParam->strongIntraSmoothEnable =
				(config->pred_unit.h265_pred_unit.strong_intra_smoothing_enabled_flag >
				0U) ? 1U : 0U;
			waveParam->maxNumMerge =
				(int32_t)config->pred_unit.h265_pred_unit.max_num_merge;
		}
	} else {
		if (params->bitstreamFormat == STD_AVC) {
			config->pred_unit.h264_intra_pred.constrained_intra_pred_flag =
				(uint32_t)waveParam->constIntraPredFlag;
		}
		if (params->bitstreamFormat == STD_HEVC) {
			config->pred_unit.h265_pred_unit.intra_nxn_enable =
				(uint32_t)waveParam->intraNxNEnable;
			config->pred_unit.h265_pred_unit.constrained_intra_pred_flag =
				(uint32_t)waveParam->constIntraPredFlag;
			config->pred_unit.h265_pred_unit.strong_intra_smoothing_enabled_flag =
				waveParam->strongIntraSmoothEnable;
			config->pred_unit.h265_pred_unit.max_num_merge =
				(uint32_t)waveParam->maxNumMerge;
		}
	}

	// Transform
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_TRANSFORM) {
		if (params->bitstreamFormat == STD_AVC) {
			waveParam->transform8x8Enable =
				(config->transform_params.h264_transform.transform_8x8_enable > 0U) ? 1 : 0;
			waveParam->chromaCbQpOffset =
				config->transform_params.h264_transform.chroma_cb_qp_offset;
			waveParam->chromaCrQpOffset =
				config->transform_params.h264_transform.chroma_cr_qp_offset;
			waveParam->scalingListEnable =
				(int32_t)(config->transform_params.h264_transform.user_scaling_list_enable);
		}
		if (params->bitstreamFormat == STD_HEVC) {
			waveParam->chromaCbQpOffset =
				config->transform_params.h265_transform.chroma_cb_qp_offset;
			waveParam->chromaCrQpOffset =
				config->transform_params.h265_transform.chroma_cr_qp_offset;
			waveParam->scalingListEnable =(int32_t)
				(config->transform_params.h265_transform.user_scaling_list_enable);
		}
	} else {
		if (params->bitstreamFormat == STD_AVC) {
			config->transform_params.h264_transform.transform_8x8_enable =
				(uint32_t)waveParam->transform8x8Enable;
			config->transform_params.h264_transform.chroma_cb_qp_offset =
				waveParam->chromaCbQpOffset;
			config->transform_params.h264_transform.chroma_cr_qp_offset =
				waveParam->chromaCrQpOffset;
			config->transform_params.h264_transform.user_scaling_list_enable =
				(uint32_t)waveParam->scalingListEnable;
		}
		if (params->bitstreamFormat == STD_HEVC) {
			config->transform_params.h265_transform.chroma_cb_qp_offset =
				waveParam->chromaCbQpOffset;
			config->transform_params.h265_transform.chroma_cr_qp_offset =
				waveParam->chromaCrQpOffset;
			config->transform_params.h265_transform.user_scaling_list_enable =
				(uint32_t)waveParam->scalingListEnable;
		}
	}

	// ROI
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_ROI) {
		if (config->productId == PRODUCT_ID_420) {
			waveParam->ctuOptParam.ctuQpEnable =
				(config->roi_params.roi_enable > 0U) ? 1 : 0;
		} else {
			waveParam->roiEnable =
				(config->roi_params.roi_enable > 0U) ? 1 : 0;
		}
	} else {
		if (config->productId == PRODUCT_ID_420) {
			config->roi_params.roi_enable =
				(uint32_t)waveParam->ctuOptParam.ctuQpEnable;
		}
	}

	// Average QP
	if (((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_ROI_AVG_QP) == 0U) {
		config->roi_avg_qp = config->internal_roi_avg_qp;
	}

	// ROI ex
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_ROI_EX) {
		if (config->roi_mode == ROI_CTU_ROI_MODE) {
			waveParam->ctuOptParam.roiEnable = 1;
		} else if (config->roi_mode == ROI_CTU_ROI_QP_MODE) {
			waveParam->ctuOptParam.ctuQpEnable = 1;
		} else {
			waveParam->ctuOptParam.roiEnable = 0;
			waveParam->ctuOptParam.ctuQpEnable = 0;
		}
	}

	// Mode decision
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_MODE_DECISION) {
		waveParam->customMDEnable =
			config->mode_decision.mode_decision_enable;
		waveParam->pu04DeltaRate =
			config->mode_decision.pu04_delta_rate;
		waveParam->pu08DeltaRate =
			config->mode_decision.pu08_delta_rate;
		waveParam->pu16DeltaRate =
			config->mode_decision.pu16_delta_rate;
		waveParam->pu32DeltaRate =
			config->mode_decision.pu32_delta_rate;
		waveParam->pu04IntraPlanarDeltaRate =
			config->mode_decision.pu04_intra_planar_delta_rate;
		waveParam->pu04IntraDcDeltaRate =
			config->mode_decision.pu04_intra_dc_delta_rate;
		waveParam->pu04IntraAngleDeltaRate =
			config->mode_decision.pu04_intra_angle_delta_rate;
		waveParam->pu08IntraPlanarDeltaRate =
			config->mode_decision.pu08_intra_planar_delta_rate;
		waveParam->pu08IntraDcDeltaRate =
			config->mode_decision.pu08_intra_dc_delta_rate;
		waveParam->pu08IntraAngleDeltaRate =
			config->mode_decision.pu08_intra_angle_delta_rate;
		waveParam->pu16IntraPlanarDeltaRate =
			config->mode_decision.pu16_intra_planar_delta_rate;
		waveParam->pu16IntraDcDeltaRate =
			config->mode_decision.pu16_intra_dc_delta_rate;
		waveParam->pu16IntraAngleDeltaRate =
			config->mode_decision.pu16_intra_angle_delta_rate;
		waveParam->pu32IntraPlanarDeltaRate =
			config->mode_decision.pu32_intra_planar_delta_rate;
		waveParam->pu32IntraDcDeltaRate =
			config->mode_decision.pu32_intra_dc_delta_rate;
		waveParam->pu32IntraAngleDeltaRate =
			config->mode_decision.pu32_intra_angle_delta_rate;
		waveParam->cu08IntraDeltaRate =
			config->mode_decision.cu08_intra_delta_rate;
		waveParam->cu08InterDeltaRate =
			config->mode_decision.cu08_inter_delta_rate;
		waveParam->cu08MergeDeltaRate =
			config->mode_decision.cu08_merge_delta_rate;
		waveParam->cu16IntraDeltaRate =
			config->mode_decision.cu16_intra_delta_rate;
		waveParam->cu16InterDeltaRate =
			config->mode_decision.cu16_inter_delta_rate;
		waveParam->cu16MergeDeltaRate =
			config->mode_decision.cu16_merge_delta_rate;
		waveParam->cu32IntraDeltaRate =
			config->mode_decision.cu32_intra_delta_rate;
		waveParam->cu32InterDeltaRate =
			config->mode_decision.cu32_inter_delta_rate;
		waveParam->cu32MergeDeltaRate =
			config->mode_decision.cu32_merge_delta_rate;
	}

	// IDR header
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_REQUEST_IDR_HEADER) {
		waveParam->forcedIdrHeaderEnable = (int32_t)config->force_idr_header;
	} else {
		config->force_idr_header =(uint32_t)waveParam->forcedIdrHeaderEnable;
	}

	// IDR
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_ENABLE_IDR) {
		waveParam->idrEnable = config->enable_idr;
	} else {
		config->enable_idr = waveParam->idrEnable;
	}

	//Explicit header
	if (((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_ENABLE_EXP_HEADER) == 0U) {
		config->explicit_header = EXPLICIT_HEADER_DEFAULT_STATUS;
	}

	// Transrate
	if (((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_TRANS_BITRATE) == 0U) {
		config->trans_rate = RC_TRANS_DEFAULT_BIT_RATE;
	}
	waveParam->transRate = (int32_t)config->trans_rate * DEFAULT_KB_BITRATE;
	if (waveParam->transRate < params->bitRate) {
		waveParam->transRate = 0;
	}

	// If we didn't initialize the roi mode, we should do it here.
	if (config->roi_mode == ROI_CTU_DISABE_MODE) {
		mc_video_get_roi_mode(rate_ctl, &config->roi_mode,
			config->productId);
		if (config->roi_mode == ROI_CTU_ROI_MODE) {
			waveParam->ctuOptParam.roiEnable = 1;
		} else if (config->roi_mode == ROI_CTU_ROI_QP_MODE) {
			waveParam->roiEnable = 1;
			waveParam->ctuOptParam.ctuQpEnable = 1;
		} else {
			waveParam->ctuOptParam.roiEnable = 0;
			waveParam->ctuOptParam.ctuQpEnable = 0;
			waveParam->roiEnable = 0;
		}
	}
	tmp = ~((uint32_t)ENC_CONFIG_TOTAL);
	tmp &= (uint32_t)config->configure_params_flag;
	config->configure_params_flag = (int32_t)tmp;

	if (PRODUCT_ID_W_SERIES((int32_t)config->productId)) {
#ifdef SUPPORT_SOURCE_RELEASE_INTERRUPT
		params->srcReleaseIntEnable = config->srcReleaseIntEnable;
#endif
		params->ringBufferEnable = config->ringBufferEnable;
		params->ringBufferWrapEnable = config->ringBufferWrapEnable;
		if (config->ringBufferEnable != 0) {
			params->streamBufCount = 1;
			params->lineBufIntEn = 0;
		}
	}
	(void)snprintf(config->cfgFileName, sizeof(config->cfgFileName), USER_CFG_FILE_NAME);
	if (strlen(config->cfgFileName) != 0U) {
		if (GetEncOpenParam(params, config, NULL) == 0) {
			(void)snprintf(config->cfgFileName, sizeof(config->cfgFileName), "");
		} else {
			if (params->bitstreamFormat == STD_HEVC) {
				params->encodeVuiRbsp = 1;
				config->vui_params.h265_vui.video_signal_type_present_flag = 1;
				config->vui_params.h265_vui.video_format = 0;
				config->vui_params.h265_vui.video_full_range_flag = 1;
			}
			if (params->bitstreamFormat == STD_AVC) {
				params->encodeVuiRbsp = 1;
				config->vui_params.h264_vui.video_signal_type_present_flag = 1;
				config->vui_params.h264_vui.video_format = 0;
				config->vui_params.h264_vui.video_full_range_flag = 1;
			}
		}
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_setup_videoenc_params(media_codec_context_t * ctx,
		EncOpenParam * params, VideoEncConfig * config)
{
	hb_s32 ret = 0;
	mc_video_codec_enc_params_t *enc_params;
	mc_rate_control_params_t *rate_ctl;
	hb_s32 extended_sequential = (hb_s32)FORMAT_P10_NONE;

	if ((ctx == NULL) || (params == NULL) || (config == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid ctx %p or params %p or config %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, ctx, params, config);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((mc_video_get_h26x_base_type(ctx->codec_id) != MEDIA_CODEC_ID_H264) &&
		(mc_video_get_h26x_base_type(ctx->codec_id) != MEDIA_CODEC_ID_H265)) {
		VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
			FILE_TAG, __FUNCTION__, __LINE__, ctx->codec_id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	enc_params = &(ctx->video_enc_params);
	config->codec_ctx = *ctx;
	config->stdMode = (mc_video_get_h26x_base_type(ctx->codec_id) == MEDIA_CODEC_ID_H264) ? STD_AVC : STD_HEVC;
	config->picWidth = enc_params->width;
	config->picHeight = enc_params->height;

	/* rate control information */
	if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_RATE_CONTROL) {
		rate_ctl = &config->rc_params;
	} else {
		rate_ctl = &enc_params->rc_params;
		// make sure to copy the rc parameters
		config->rc_params = enc_params->rc_params;
	}
	if (((rate_ctl->mode == MC_AV_RC_MODE_H264QPMAP) ||
		(rate_ctl->mode == MC_AV_RC_MODE_H265QPMAP)) &&
		(config->roi_params.roi_enable == 1U)) {
		VLOG(ERR, "%s QPMap mode can't work with ROI mode.\n", FILE_TAG);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	switch (rate_ctl->mode) {
	case MC_AV_RC_MODE_H264CBR:
		config->kbps = (int32_t)rate_ctl->h264_cbr_params.bit_rate;
		break;
	case MC_AV_RC_MODE_H264AVBR:
		config->kbps = (int32_t)rate_ctl->h264_avbr_params.bit_rate;
		break;
	case MC_AV_RC_MODE_H265CBR:
		config->kbps = (int32_t)rate_ctl->h265_cbr_params.bit_rate;
		break;
	case MC_AV_RC_MODE_H265AVBR:
		config->kbps = (int32_t)rate_ctl->h265_avbr_params.bit_rate;
		break;
	case MC_AV_RC_MODE_H264VBR:
	case MC_AV_RC_MODE_H264FIXQP:
	case MC_AV_RC_MODE_H264QPMAP:
	case MC_AV_RC_MODE_H265VBR:
	case MC_AV_RC_MODE_H265FIXQP:
	case MC_AV_RC_MODE_H265QPMAP:
		config->kbps = 0;
		break;
	default:
		VLOG(ERR, "%s [ERROR] Invalid rate control mode.\n", FILE_TAG);
		break;
	}

	if (enc_params->rot_degree == MC_CCW_0) {
		config->rotAngle = 0;
	} else if (enc_params->rot_degree == MC_CCW_90) {
		config->rotAngle = 90;
	} else if (enc_params->rot_degree == MC_CCW_180) {
		config->rotAngle = 180;
	} else if (enc_params->rot_degree == MC_CCW_270) {
		config->rotAngle = 270;
	} else {
		config->rotAngle = 0;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	config->mirDir = enc_params->mir_direction;
	config->frame_endian = (int32_t)VPU_FRAME_ENDIAN;
	config->stream_endian = VPU_STREAM_ENDIAN;
	config->source_endian = (int32_t)VPU_SOURCE_ENDIAN;
	config->mapType = LINEAR_FRAME_MAP;
	config->lineBufIntEn = 1;
#ifdef SUPPORT_SOURCE_RELEASE_INTERRUPT
	config->srcReleaseIntEnable = FALSE;
#endif
	config->subFrameSyncEn = 0;
	config->subFrameSyncMode = (int32_t)REGISTER_BASE_SUB_FRAME_SYNC;
	config->ringBufferEnable = 0;
	config->ringBufferWrapEnable = 0;

	//inputEncConfig->bitstreamFileName = "";
	//inputEncConfig->optYuvPath = "";
	//inputEncConfig->ref_stream_path = "";
	//inputEncConfig->cfgFileName = "";
	config->loopCount = 0;

	config->cbcrInterleave = ((enc_params->pix_fmt == MC_PIXEL_FORMAT_NV12) ||
		(enc_params->pix_fmt == MC_PIXEL_FORMAT_NV21) ||
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		(enc_params->pix_fmt == MC_PIXEL_FORMAT_NV12_Y10C8) ||
		(enc_params->pix_fmt == MC_PIXEL_FORMAT_NV21_Y10C8) ||
		(enc_params->pix_fmt == MC_PIXEL_FORMAT_NV12_Y10C8_LSB) ||
		(enc_params->pix_fmt == MC_PIXEL_FORMAT_NV21_Y10C8_LSB) ||
#endif
		(enc_params->pix_fmt == MC_PIXEL_FORMAT_NV16) ||
		(enc_params->pix_fmt == MC_PIXEL_FORMAT_NV61)) ?
		1 : 0;
	config->nv21 = ((enc_params->pix_fmt == MC_PIXEL_FORMAT_NV21) ||
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		(enc_params->pix_fmt == MC_PIXEL_FORMAT_NV21_Y10C8) ||
		(enc_params->pix_fmt == MC_PIXEL_FORMAT_NV21_Y10C8_LSB) ||
#endif
		(enc_params->pix_fmt == MC_PIXEL_FORMAT_NV61)) ?
		1 : 0;
	if (enc_params->pix_fmt == MC_PIXEL_FORMAT_YUYV422) {
		config->packedFormat = (int32_t)PACKED_YUYV;
	} else if (enc_params->pix_fmt == MC_PIXEL_FORMAT_YVYU422) {
		config->packedFormat = (int32_t)PACKED_YVYU;
	} else if (enc_params->pix_fmt == MC_PIXEL_FORMAT_UYVY422) {
		config->packedFormat = (int32_t)PACKED_UYVY;
	} else if (enc_params->pix_fmt == MC_PIXEL_FORMAT_VYUY422) {
		config->packedFormat = (int32_t)PACKED_VYUY;
	} else {
		config->packedFormat = (int32_t)NOT_PACKED;
	}

	// FORMAT_422
	if (enc_params->pix_fmt == MC_PIXEL_FORMAT_YUV422P ||
		enc_params->pix_fmt == MC_PIXEL_FORMAT_NV16 ||
		enc_params->pix_fmt == MC_PIXEL_FORMAT_NV61) {
		config->srcFormat = FORMAT_422;
	} else {
		config->srcFormat = FORMAT_420;
	}

	if (mc_video_get_h26x_base_type(ctx->codec_id) == MEDIA_CODEC_ID_H264) {
		extended_sequential = (int32_t)enc_params->h264_enc_config.extended_sequential;
	} else if (mc_video_get_h26x_base_type(ctx->codec_id) == MEDIA_CODEC_ID_H265) {
		extended_sequential = (int32_t)enc_params->h265_enc_config.extended_sequential;
	} else {
		VLOG(ERR, "%s [ERROR] Invalid codec_id.\n", FILE_TAG);
	}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (enc_params->pix_fmt >= MC_PIXEL_FORMAT_NV12_Y10C8 &&
		enc_params->pix_fmt <= MC_PIXEL_FORMAT_NV21_Y10C8_LSB) {
		config->low_light_enhance = TRUE;
		/* Notes: WAVE521CLA will configure VDI_128BIT_LE_BYTE_SWAP as the endian order of the source buffer when encoding in 10-bit.
			However, the chroma pixels in 1088 are 8-bit and byte swap is also performed on the chroma part,
			resulting in the reverse parsing of CB and CR. So here is a workaround, inverting nv21. */
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		config->nv21 ^= 1;
		extended_sequential = (int32_t)mc_video_enc_get_p10_pixfmt(enc_params->pix_fmt);
	}
#endif

	if (extended_sequential > (int32_t)FORMAT_P10_NONE) {
		if (config->packedFormat == (int32_t)PACKED_YUYV) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			config->srcFormat = ((int32_t)FORMAT_YUYV + (int32_t)extended_sequential);
		} else if (config->packedFormat == (int32_t)PACKED_YVYU) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			config->srcFormat = ((int32_t)FORMAT_YVYU + (int32_t)extended_sequential);
		} else if (config->packedFormat == (int32_t)PACKED_UYVY) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			config->srcFormat = ((int32_t)FORMAT_UYVY + (int32_t)extended_sequential);
		} else if (config->packedFormat == (int32_t)PACKED_VYUY) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			config->srcFormat = ((int32_t)FORMAT_VYUY + (int32_t)extended_sequential);
		} else if (config->srcFormat == FORMAT_422) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			config->srcFormat = ((int32_t)FORMAT_422_P10_16BIT_MSB + (int32_t)extended_sequential - 1);
		} else if (config->srcFormat == FORMAT_420) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			config->srcFormat = ((int32_t)FORMAT_420_P10_16BIT_MSB + (int32_t)extended_sequential - 1);
		} else {
			VLOG(ERR, "%s [ERROR] Invalid packedFormat or srcFormat.\n", FILE_TAG);
		}

		if ((extended_sequential ==  (int32_t)FORMAT_P10_16BIT_LSB)
			|| (extended_sequential == (int32_t)FORMAT_P10_16BIT_MSB)
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
			|| (enc_params->pix_fmt >= MC_PIXEL_FORMAT_NV12_Y10C8 &&
		enc_params->pix_fmt <= MC_PIXEL_FORMAT_NV21_Y10C8_LSB)
#endif
		) {
			config->source_endian = (int32_t)VDI_128BIT_LE_BYTE_SWAP;
		}
	}

	config->secondaryAXI = 0;
	config->encAUD = 0;
	config->encEOB = 0;
	config->encEOS = 0;
	config->outNum = -1;
	config->coreIdx = mc_video_get_core_idx(ctx->codec_id);
	config->pix_fmt = enc_params->pix_fmt;
	config->external_framebuffer = enc_params->external_frame_buf;
	config->id = ctx->codec_id;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	config->productId = VPU_GetProductId((int32_t)config->coreIdx);
	ret = mc_video_setup_videoenc_openParams(ctx, params, config);
	// mc_video_print_videoEnc_params(params, inputEncConfig);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Int32 mc_video_setup_videoDec_openParams(media_codec_context_t * ctx,
		DecOpenParam * params, VideoDecConfig * config)
{
	hb_s32 ret = 0;
	int32_t fd = 0, len = 0, debug_level = 0;
	char buf[MAX_FILE_PATH];
	char *endptr;

	if ((ctx == NULL) || (params == NULL) || (config == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid ctx %p or params %p or config %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, ctx, params, config);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_memset(params, 0, sizeof(DecOpenParam));
	params->bitstreamFormat = config->bitFormat;
	params->coreIdx = (uint32_t)config->coreIdx;
	params->bitstreamMode = config->bitstreamMode;
	params->wtlEnable = config->enableWTL ? 1 : 0;
	params->wtlMode = (int32_t)config->wtlMode;
	params->cbcrInterleave = config->cbcrInterleave ? 1 : 0;
	params->nv21 = config->nv21 ? 1 : 0;
	params->streamEndian = config->streamEndian;
	params->frameEndian = config->frameEndian;
	params->enableNonRefFbcWrite = !config->wave.bwOptimization;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	params->lowLightEnhance = config->low_light_enhance;
#endif
	params->debug = FALSE;
	osal_memset(buf, 0x00, sizeof(buf));
	fd = open(g_vpu_debug_path, (int32_t)((uint32_t)O_RDONLY | (uint32_t)O_CLOEXEC));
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
		}
		close(fd);
	} else {
		VLOG(ERR, "%s <%s:%d> Fail to open %s.\n", FILE_TAG,
			__FUNCTION__, __LINE__, g_vpu_debug_path);
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_setup_videodec_params(media_codec_context_t * ctx,
		DecOpenParam * params, VideoDecConfig * config)
{
	hb_s32 ret = 0;

	if ((ctx == NULL) || (params == NULL) || (config == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid ctx %p or params %p or config %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, ctx, params, config);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((mc_video_get_h26x_base_type(ctx->codec_id) != MEDIA_CODEC_ID_H264) &&
		(mc_video_get_h26x_base_type(ctx->codec_id) != MEDIA_CODEC_ID_H265)) {
		VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
			FILE_TAG, __FUNCTION__, __LINE__, ctx->codec_id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//osal_memset(inputDecConfig, 0, sizeof(VideoDecConfig));
	mc_video_codec_dec_params_t *dec_params = &(ctx->video_dec_params);

	config->codec_ctx = *ctx;
	config->frameBufCount = ctx->video_dec_params.frame_buf_count;
	config->streamBufCount = ctx->video_dec_params.bitstream_buf_count;
	config->bsSize = ctx->video_dec_params.bitstream_buf_size;
	config->externalBitstreamBuffer =
		ctx->video_dec_params.external_bitstream_buf;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	config->feedingMode = dec_params->feed_mode;
	if (dec_params->feed_mode == MC_FEEDING_MODE_STREAM_SIZE) {
		config->bitstreamMode = BS_MODE_INTERRUPT;
	} else {
		config->bitstreamMode = BS_MODE_PIC_END;
	}
	config->streamEndian = VPU_STREAM_ENDIAN;
	config->frameEndian = VPU_FRAME_ENDIAN;
	config->cbcrInterleave = ((dec_params->pix_fmt == MC_PIXEL_FORMAT_NV12) ||
#ifdef	CONFIG_ARCH_HOBOT_SOC_SIGIB
		(dec_params->pix_fmt == MC_PIXEL_FORMAT_NV12_Y10C8) ||
		(dec_params->pix_fmt == MC_PIXEL_FORMAT_NV21_Y10C8) ||
		(dec_params->pix_fmt == MC_PIXEL_FORMAT_NV12_Y10C8_LSB) ||
		(dec_params->pix_fmt == MC_PIXEL_FORMAT_NV21_Y10C8_LSB) ||
#endif
		(dec_params->pix_fmt == MC_PIXEL_FORMAT_NV21)) ?
		TRUE : FALSE;
	config->nv21 = ((dec_params->pix_fmt == MC_PIXEL_FORMAT_NV21)
#ifdef	CONFIG_ARCH_HOBOT_SOC_SIGIB
		|| (dec_params->pix_fmt == MC_PIXEL_FORMAT_NV21_Y10C8)
		|| (dec_params->pix_fmt == MC_PIXEL_FORMAT_NV21_Y10C8_LSB)
#endif
		) ? TRUE : FALSE;
	config->bitFormat = (mc_video_get_h26x_base_type(ctx->codec_id) == MEDIA_CODEC_ID_H264) ? STD_AVC : STD_HEVC;
	config->renderType = RENDER_DEVICE_NULL;
	config->mapType = COMPRESSED_FRAME_MAP;
	config->enableWTL = TRUE;
	config->wtlMode = FF_FRAME;
	config->wtlFormat = FORMAT_420;	//!<< 8 bit YUV
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if ((dec_params->pix_fmt == MC_PIXEL_FORMAT_NV12_Y10C8) ||
		(dec_params->pix_fmt == MC_PIXEL_FORMAT_NV21_Y10C8) ||
		(dec_params->pix_fmt == MC_PIXEL_FORMAT_NV12_Y10C8_LSB) ||
		(dec_params->pix_fmt == MC_PIXEL_FORMAT_NV21_Y10C8_LSB)) {
		config->low_light_enhance = TRUE;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		config->nv21 ^= 1;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		config->wtlFormat = (dec_params->pix_fmt == MC_PIXEL_FORMAT_NV12_Y10C8 || dec_params->pix_fmt == MC_PIXEL_FORMAT_NV21_Y10C8)?
				FORMAT_420_P10_16BIT_MSB:FORMAT_420_P10_16BIT_LSB;
	}
#endif

	// TRUE: non-ref pictures are not stored at reference picture buffer
	// for saving bandwidth.
	if (mc_video_get_h26x_base_type(ctx->codec_id) == MEDIA_CODEC_ID_H264) {
		config->wave.bwOptimization = (dec_params->h264_dec_config.bandwidth_Opt) ? TRUE : FALSE;
		config->reorder = (dec_params->h264_dec_config.reorder_enable) ? 1 : 0;
		if ((uint32_t)dec_params->h264_dec_config.skip_mode == H264_DEC_SKIP_MODE_THUMB) {
			config->thumbnailMode = TRUE;
			config->skipMode = 0;
		} else {
			config->thumbnailMode = FALSE;
			config->skipMode = (int32_t)dec_params->h264_dec_config.skip_mode;
		}
	} else {
		config->wave.bwOptimization = (dec_params->h265_dec_config.bandwidth_Opt) ? TRUE : FALSE;
		config->reorder = (dec_params->h265_dec_config.reorder_enable) ? 1 : 0;
		if (dec_params->h265_dec_config.skip_mode == H265_DEC_SKIP_MODE_THUMB) {
			config->thumbnailMode = TRUE;
			config->skipMode = 0;
		} else {
			config->thumbnailMode = FALSE;
			config->skipMode = (int32_t)dec_params->h265_dec_config.skip_mode;
		}
		config->wave.craAsBla = (dec_params->h265_dec_config.cra_as_bla) ? TRUE : FALSE;
		config->tempIdSelectMode = (int32_t)dec_params->h265_dec_config.dec_temporal_id_mode;
		if ((uint32_t)config->tempIdSelectMode == H265_DEC_TEMPORAL_ID_MODE0)
			config->targetSubLayerId = (int32_t)dec_params->h265_dec_config.target_dec_temporal_id_plus1;
		else
			config->relTargetLayerId = (int32_t)dec_params->h265_dec_config.target_dec_temporal_id_plus1;
	}
	config->wave.numVCores = 1;
	config->fps = RC_DEFAULT_FRAME_RATE;
	config->coreIdx = mc_video_get_core_idx(ctx->codec_id);
	config->loopCount = 0;
	config->enableUserData = DEFAULT_USERDATA_H265;
	config->pix_fmt = dec_params->pix_fmt;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	config->productId = VPU_GetProductId(config->coreIdx);

	ret = mc_video_setup_videoDec_openParams(ctx, params, config);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void __attribute__((unused)) mc_video_print_videodec_params
		(DecOpenParam * params, VideoDecConfig * inputDecConfig)
{
	if ((params != NULL) && (inputDecConfig != NULL)) {
		VLOG(ERR,
			"%s Decode configuration [ forceOutNum=%d, bitFormat=%d, reorder=%d,\n"
			"mapType=%d, bitstreamMode=%d, enableWTL=%d, wtlMode=%d, wtlFormat=%d,\n"
			"coreIdx=%d, enableCrop=%d, cbcrInterleave=%d, nv21=%d, streamEndian=%d,\n"
			"frameEndian=%d, secondaryAXI=%d, compareType=%d, thumbnailMode=%d,\n"
			"skipMode=%d, frameBufCount=%d, streamBufCount=%d, bsSize=%ld, streamEndFlag=%d,\n"
			"numVCores=%d, bwOptimization=%d, craAsBla=%d, pfClock=%d, performance=%d,\n"
			"bandwidth=%d, fps=%d, enableUserData=%d, feedingMode=%d, feedingSize=%d,\n"
			"loopCount=%d, errorInject=%d, tempIdSelectMode=%d, targetSubLayerId=%d,\n"
			"relTargetLayerId=%d, pix_fmt=%d ]\n", FILE_TAG,
			inputDecConfig->forceOutNum, inputDecConfig->bitFormat,
			inputDecConfig->reorder, inputDecConfig->mapType,
			inputDecConfig->bitstreamMode, inputDecConfig->enableWTL,
			inputDecConfig->wtlMode, inputDecConfig->wtlFormat,
			inputDecConfig->coreIdx, inputDecConfig->enableCrop,
			inputDecConfig->cbcrInterleave, inputDecConfig->nv21,
			inputDecConfig->streamEndian, inputDecConfig->frameEndian,
			inputDecConfig->secondaryAXI, inputDecConfig->compareType,
			inputDecConfig->thumbnailMode, inputDecConfig->skipMode,
			inputDecConfig->frameBufCount,
			inputDecConfig->streamBufCount, inputDecConfig->bsSize,
			inputDecConfig->streamEndFlag,
			inputDecConfig->wave.numVCores,
			inputDecConfig->wave.bwOptimization,
			inputDecConfig->wave.craAsBla, inputDecConfig->pfClock,
			inputDecConfig->performance, inputDecConfig->bandwidth,
			inputDecConfig->fps, inputDecConfig->enableUserData,
			inputDecConfig->feedingMode, inputDecConfig->feedingSize,
			inputDecConfig->loopCount, inputDecConfig->errorInject,
			inputDecConfig->tempIdSelectMode,
			inputDecConfig->targetSubLayerId,
			inputDecConfig->relTargetLayerId, inputDecConfig->pix_fmt);

		VLOG(ERR,
			"%s Decode open parameters [ bitstreamBuffer=0x%llx, bitstreamBufferSize=%d,\n"
			"bitstreamFormat=%d, bitstreamMode=%d, enableNonRefFbcWrite=%d, wtlMode=%d,\n"
			"wtlEnable=%d, cbcrInterleave=%d, nv21=%d,\n"
			"cbcrOrder=%d, frameEndian=%d, streamEndian=%d,\n"
			"bitstreamMode=%d, coreIdx=%d, tempIdSelectMode=%d ]\n",
			FILE_TAG, params->bitstreamBuffer, params->bitstreamBufferSize,
			params->bitstreamFormat, params->bitstreamMode,
			params->enableNonRefFbcWrite, params->wtlMode, params->wtlEnable,
			params->cbcrInterleave, params->nv21, params->cbcrOrder,
			params->frameEndian, params->streamEndian,
			params->bitstreamMode, params->coreIdx,
			params->tempIdSelectMode);
	}
}

Int32 mc_video_check_longtermRef_params(const mc_video_longterm_ref_mode_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->use_longterm != 1U) && (params->use_longterm != 0U)) {
		VLOG(ERR, "%s Invalid use longterm flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->use_longterm, FALSE, TRUE);
	} else if (params->use_longterm == 0U) {
		ret = 0;
	} else if ((params->longterm_pic_period > (uint32_t)LONGTERM_PIC_MAX_PERIOD)) {
		VLOG(ERR, "%s Invalid longterm picture period(%u). Should be [%u, %u].\n",
			FILE_TAG, params->longterm_pic_period, 0,
			LONGTERM_PIC_MAX_PERIOD);
	} else if ((params->longterm_pic_using_period > (uint32_t)LONGTERM_PIC_MAX_USING_PERIOD)) {
		VLOG(ERR, "%s Invalid longterm picture using period(%u). Should be [%u, %u].\n",
			FILE_TAG, params->longterm_pic_using_period, 0,
			LONGTERM_PIC_MAX_USING_PERIOD);
	} else {
		ret = 0;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_longtermRef_params(mc_video_longterm_ref_mode_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		osal_memset(params, 0x00, (int32_t)sizeof(mc_video_longterm_ref_mode_t));
		params->use_longterm = (ret == FALSE) ? 0U :
			((pCfg.waveCfg.useAsLongtermPeriod > 0U &&
			pCfg.waveCfg.refLongtermPeriod > 0U) ?
			1U : 0U);
		params->longterm_pic_period = (ret == FALSE) ? 0U :
			pCfg.waveCfg.useAsLongtermPeriod;
		params->longterm_pic_using_period = (ret == FALSE) ? 0U :
			pCfg.waveCfg.refLongtermPeriod;
	}
}

Int32 mc_video_set_dynamic_longtermRef_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		mc_video_longterm_ref_mode_t * params)
{
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (encConfig->ref_mode.use_longterm != params->use_longterm) {
		VLOG(ERR, "%s <%s:%d> unchangable parameters use_longterm %d=>%d\n",
			FILE_TAG, __FUNCTION__, __LINE__, encConfig->ref_mode.use_longterm,
			params->use_longterm);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if ((encConfig->ref_mode.longterm_pic_period != params->longterm_pic_period) ||
		(encConfig->ref_mode.longterm_pic_using_period != params->longterm_pic_using_period)) {
		if (encConfig->debugLevel >= DEBUG_LEVEL1) {
			VLOG(INFO, "%s%02d Change LongtermRef Information: "
				"longterm_pic_period=%d, longterm_pic_using_period=%d;\n",
				FILE_TAG, encConfig->codec_ctx.instance_index,
				params->longterm_pic_period, params->longterm_pic_using_period);
		}
		encConfig->ref_mode = *params;
		encConfig->paramChanged = TRUE;
	}

	return ret;
}

Int32 mc_video_check_intraRefresh_params(const mc_video_intra_refresh_params_t *
					 params, media_codec_id_t id, ProductId product_id)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->intra_refresh_mode != INTRA_REFRESH_MODE_OFF) &&
		(params->intra_refresh_mode != INTRA_REFRESH_ROW_MODE) &&
		(params->intra_refresh_mode != INTRA_REFRESH_COLUMN_MODE) &&
		(params->intra_refresh_mode != INTRA_REFRESH_STEP_MODE) &&
		(params->intra_refresh_mode != INTRA_REFRESH_ADAPTIVE_MODE)) {
		VLOG(ERR, "%s Invalid intra refresh mode(%d). Should be [%d, %d].\n",
			FILE_TAG, params->intra_refresh_mode,
			INTRA_REFRESH_MODE_OFF, INTRA_REFRESH_ADAPTIVE_MODE);
	} else if ((params->intra_refresh_mode == INTRA_REFRESH_ADAPTIVE_MODE) &&
		(mc_video_get_h26x_base_type(id) == MEDIA_CODEC_ID_H264)) {
		VLOG(ERR, "%s H264 doesn't support adaptive intra refresh mode.", FILE_TAG);
	} else if ((params->intra_refresh_mode == INTRA_REFRESH_ADAPTIVE_MODE) &&
		(product_id == PRODUCT_ID_420)) {
		VLOG(ERR, "%s H265 doesn't support adaptive intra refresh mode for this platform.\n", FILE_TAG);
	} else if ((params->intra_refresh_mode != INTRA_REFRESH_MODE_OFF) &&
		((params->intra_refresh_arg > (uint32_t)INTRA_REFRESH_MAX_ARG) ||
		(params->intra_refresh_arg <= 0U))) {
		VLOG(ERR, "%s Invalid intra refresh argument(%u). Should be (%u, %u].\n",
			FILE_TAG, params->intra_refresh_arg, 0, INTRA_REFRESH_MAX_ARG);
	} else {
		ret = 0;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_intraRefresh_params(mc_video_intra_refresh_params_t *
		params, media_codec_id_t id)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		osal_memset(params, 0x00, (int32_t)sizeof(mc_video_intra_refresh_params_t));
		switch (id) {
		case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H264_HW1:
		case MEDIA_CODEC_ID_H264_HW2:
#endif
			params->intra_refresh_mode = (ret == FALSE) ?
				INTRA_REFRESH_MODE_OFF : pCfg.waveCfg.intraMbRefreshMode;
			params->intra_refresh_arg = (ret == FALSE) ?
				0U : (uint32_t)pCfg.waveCfg.intraMbRefreshArg;
			break;
		case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H265_HW1:
		case MEDIA_CODEC_ID_H265_HW2:
#endif
			params->intra_refresh_mode = (ret == FALSE) ?
				INTRA_REFRESH_MODE_OFF : pCfg.waveCfg.intraRefreshMode;
			params->intra_refresh_arg = (ret == FALSE) ?
				0U : (uint32_t)pCfg.waveCfg.intraRefreshArg;
			break;
		default:
			VLOG(ERR, "%s [ERROR] Invalid media codec id.\n", FILE_TAG);
			break;
		}
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_deblkFilter_params(const mc_video_deblk_filter_params_t * params,
		media_codec_id_t id)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	switch (id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		if ((params->h264_deblk.disable_deblocking_filter_idc != DEBLK_FILTER_DISABLE_IDC0) &&
			(params->h264_deblk.disable_deblocking_filter_idc != DEBLK_FILTER_DISABLE_IDC1) &&
			(params->h264_deblk.disable_deblocking_filter_idc != DEBLK_FILTER_DISABLE_IDC2)) {
			VLOG(ERR, "%s Invalid h264 disable_deblocking_filter_idc parameter(%u). Should be [%u, %u].\n",
				FILE_TAG, params->h264_deblk.disable_deblocking_filter_idc,
				DEBLK_FILTER_DISABLE_IDC0, DEBLK_FILTER_DISABLE_IDC2);
		} else if ((params->h264_deblk.slice_alpha_c0_offset_div2 < DEBLK_FILTER_MIN_DIV) ||
			(params->h264_deblk.slice_alpha_c0_offset_div2 > DEBLK_FILTER_MAX_DIV)) {
			VLOG(ERR, "%s Invalid h264 slice_alpha_c0_offset_div2 parameter(%d). Should be [%d, %d].\n",
				FILE_TAG, params->h264_deblk.slice_alpha_c0_offset_div2,
				DEBLK_FILTER_MIN_DIV, DEBLK_FILTER_MAX_DIV);
		} else if ((params->h264_deblk.slice_beta_offset_div2 < DEBLK_FILTER_MIN_DIV) ||
			(params->h264_deblk.slice_beta_offset_div2 > DEBLK_FILTER_MAX_DIV)) {
			VLOG(ERR, "%s Invalid h264 slice_beta_offset_div2 parameter(%d). Should be [%d, %d].\n",
				FILE_TAG, params->h264_deblk.slice_beta_offset_div2,
				DEBLK_FILTER_MIN_DIV, DEBLK_FILTER_MAX_DIV);
		} else {
			ret = 0;
		}
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		if ((params->h265_deblk.slice_deblocking_filter_disabled_flag != DEBLK_FILTER_DISABLE_IDC0) &&
			(params->h265_deblk.slice_deblocking_filter_disabled_flag != DEBLK_FILTER_DISABLE_IDC1)) {
			VLOG(ERR, "%s Invalid h265 slice_deblocking_filter_disabled_flag parameter(%u). Should be [%u, %u].\n",
				FILE_TAG, params->h265_deblk.slice_deblocking_filter_disabled_flag,
				DEBLK_FILTER_DISABLE_IDC0, DEBLK_FILTER_DISABLE_IDC1);
		} else if ((params->h265_deblk.slice_beta_offset_div2 < DEBLK_FILTER_MIN_DIV) ||
			(params->h265_deblk.slice_beta_offset_div2 > DEBLK_FILTER_MAX_DIV)) {
			VLOG(ERR, "%s Invalid h265 slice_beta_offset_div2 parameter(%d). Should be [%d, %d].\n",
				FILE_TAG, params->h265_deblk.slice_beta_offset_div2,
				DEBLK_FILTER_MIN_DIV, DEBLK_FILTER_MAX_DIV);
		} else if ((params->h265_deblk.slice_tc_offset_div2 < DEBLK_FILTER_MIN_DIV) ||
			(params->h265_deblk.slice_tc_offset_div2 > DEBLK_FILTER_MAX_DIV)) {
			VLOG(ERR, "%s Invalid h265 slice_tc_offset_div2 parameter(%d). Should be [%d, %d].\n",
				FILE_TAG, params->h265_deblk.slice_tc_offset_div2,
				DEBLK_FILTER_MIN_DIV, DEBLK_FILTER_MAX_DIV);
		} else if ((params->h265_deblk.slice_loop_filter_across_slices_enabled_flag != 1U) &&
			(params->h265_deblk.slice_loop_filter_across_slices_enabled_flag != 0U)) {
			VLOG(ERR, "%s Invalid h265 slice loop filter across slice "
				"enable flag(%u). Should be %u or %u.\n",
				FILE_TAG, params->h265_deblk.slice_loop_filter_across_slices_enabled_flag,
				FALSE, TRUE);
		} else {
			ret = 0;
		}
		break;
	default:
		VLOG(ERR, "%s [ERROR] Invalid media codec id.\n", FILE_TAG);
		break;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_deblkFilter_params(mc_video_deblk_filter_params_t *params,
		media_codec_id_t id)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		osal_memset(params, 0x00, (int32_t)sizeof(mc_video_deblk_filter_params_t));
		switch (id) {
		case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H264_HW1:
		case MEDIA_CODEC_ID_H264_HW2:
#endif
			params->h264_deblk.disable_deblocking_filter_idc =
				(ret == FALSE) ? DEBLK_FILTER_DISABLE_IDC0 :
				(uint32_t)pCfg.waveCfg.disableDeblk;
			params->h264_deblk.slice_alpha_c0_offset_div2 =
				(ret == FALSE) ? 0 :
				pCfg.waveCfg.tcOffsetDiv2;
			params->h264_deblk.slice_beta_offset_div2 =
				(ret == FALSE) ? 0 :
				pCfg.waveCfg.betaOffsetDiv2;
			break;
		case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H265_HW1:
		case MEDIA_CODEC_ID_H265_HW2:
#endif
			params->h265_deblk.slice_deblocking_filter_disabled_flag =
				(ret == FALSE) ? DEBLK_FILTER_DISABLE_IDC0 :
				(uint32_t)pCfg.waveCfg.disableDeblk;
			params->h265_deblk.slice_beta_offset_div2 =
				(ret == FALSE) ? 0 :
				pCfg.waveCfg.betaOffsetDiv2;
			params->h265_deblk.slice_tc_offset_div2 =
				(ret == FALSE) ? 0 :
				pCfg.waveCfg.tcOffsetDiv2;
			params->h265_deblk.slice_loop_filter_across_slices_enabled_flag =
				(ret == FALSE) ? 1U :
				(uint32_t)pCfg.waveCfg.lfCrossSliceBoundaryEnable;
			break;
		default:
			VLOG(ERR, "%s [ERROR] Invalid media codec id.\n", FILE_TAG);
			break;
		}
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_set_dynamic_deblkFilter_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		mc_video_deblk_filter_params_t *params)
{
	mc_h264_deblk_filter_params_t *h264_deblk;
	mc_h265_deblk_filter_params_t *h265_deblk;
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	switch (encConfig->id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		h264_deblk = &encConfig->deblk_filter.h264_deblk;
		if ((h264_deblk->disable_deblocking_filter_idc != params->h264_deblk.disable_deblocking_filter_idc) ||
			(h264_deblk->slice_alpha_c0_offset_div2 != params->h264_deblk.slice_alpha_c0_offset_div2) ||
			(h264_deblk->slice_beta_offset_div2 != params->h264_deblk.slice_beta_offset_div2)) {
			dynamicParams->disableDeblk =
				(params->h264_deblk.disable_deblocking_filter_idc ==
				DEBLK_FILTER_DISABLE_IDC1) ? 1 : 0;
			dynamicParams->betaOffsetDiv2 = params->h264_deblk.slice_beta_offset_div2;
			dynamicParams->tcOffsetDiv2 = params->h264_deblk.slice_alpha_c0_offset_div2;
			dynamicParams->lfCrossSliceBoundaryEnable =
				(params->h264_deblk.disable_deblocking_filter_idc ==
				DEBLK_FILTER_DISABLE_IDC1) ? 1 : 0;
			dynamicParams->constIntraPredFlag = (int32_t)
				encConfig->pred_unit.h264_intra_pred.constrained_intra_pred_flag;
			dynamicParams->weightPredEnable = 0;	// TODO update this
			dynamicParams->chromaCbQpOffset =
				encConfig->transform_params.h264_transform.chroma_cb_qp_offset;
			dynamicParams->chromaCrQpOffset =
				encConfig->transform_params.h264_transform.chroma_cr_qp_offset;
			dynamicParams->transform8x8Enable = (int32_t)
				encConfig->transform_params.h264_transform.transform_8x8_enable;
			dynamicParams->entropyCodingMode = (int32_t)
				encConfig->entropy_params.entropy_coding_mode;
			dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_PPS;
			encConfig->deblk_filter.h264_deblk = params->h264_deblk;
			encConfig->dynamicParamChanged = TRUE;
		}
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		h265_deblk = &encConfig->deblk_filter.h265_deblk;
		if ((h265_deblk->slice_deblocking_filter_disabled_flag !=
			params->h265_deblk.slice_deblocking_filter_disabled_flag) ||
			(h265_deblk->slice_tc_offset_div2 != params->h265_deblk.slice_tc_offset_div2) ||
			(h265_deblk->slice_beta_offset_div2 != params->h265_deblk.slice_beta_offset_div2) ||
			(h265_deblk->slice_loop_filter_across_slices_enabled_flag !=
			params->h265_deblk.slice_loop_filter_across_slices_enabled_flag)) {
			dynamicParams->disableDeblk = (int32_t)
				params->h265_deblk.slice_deblocking_filter_disabled_flag;
			dynamicParams->betaOffsetDiv2 =
				params->h265_deblk.slice_beta_offset_div2;
			dynamicParams->tcOffsetDiv2 =
				params->h265_deblk.slice_tc_offset_div2;
			dynamicParams->lfCrossSliceBoundaryEnable = (int32_t)
				params->h265_deblk.slice_loop_filter_across_slices_enabled_flag;
			if (encConfig->productId == PRODUCT_ID_420) {
				dynamicParams->useRecommendEncParam = encConfig->encode_mode;
				dynamicParams->scalingListEnable = (int32_t)
					encConfig->transform_params.h265_transform.user_scaling_list_enable;
				dynamicParams->tmvpEnable = (int32_t)
					encConfig->codec_ctx.video_enc_params.h265_enc_config.tmvp_enable;
				dynamicParams->wppEnable = (int32_t)
					encConfig->codec_ctx.video_enc_params.h265_enc_config.wpp_enable;
				dynamicParams->maxNumMerge = (int32_t)
					encConfig->pred_unit.h265_pred_unit.max_num_merge;
				// TODO(lei.zhu) Fix the dynamic*
				dynamicParams->dynamicMerge8x8Enable = 1;
				dynamicParams->dynamicMerge16x16Enable = 1;
				dynamicParams->dynamicMerge32x32Enable = 1;
				dynamicParams->skipIntraTrans = (int32_t)
					encConfig->codec_ctx.video_enc_params.h265_enc_config.transform_skip_enabled_flag;
				dynamicParams->saoEnable = (int32_t)
					encConfig->sao_params.sample_adaptive_offset_enabled_flag;
				// TODO(lei.zhu) Fix the intraInInterSliceEnable
				dynamicParams->intraInInterSliceEnable = 1;
				dynamicParams->intraNxNEnable = (int32_t)
					encConfig->pred_unit.h265_pred_unit.intra_nxn_enable;
				dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
				dynamicParams->enable_option |= (uint32_t) ENC_PARAM_CHANGE;
			} else {
				dynamicParams->constIntraPredFlag =(int32_t)
					encConfig->pred_unit.h265_pred_unit.constrained_intra_pred_flag;
				// TODO(lei.zhu) update this
				dynamicParams->weightPredEnable = 0;
				dynamicParams->chromaCbQpOffset =
					encConfig->transform_params.h265_transform.chroma_cb_qp_offset;
				dynamicParams->chromaCrQpOffset =
					encConfig->transform_params.h265_transform.chroma_cr_qp_offset;
				dynamicParams->enable_option |= (uint32_t) ENC_SET_CHANGE_PARAM_PPS;
			}
			encConfig->deblk_filter.h265_deblk = params->h265_deblk;
			encConfig->dynamicParamChanged = TRUE;
		}
		break;
	default:
		VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
			FILE_TAG, __FUNCTION__, __LINE__, encConfig->id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

Int32 mc_video_check_sao_params(const mc_h265_sao_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->sample_adaptive_offset_enabled_flag != 0U) &&
		(params->sample_adaptive_offset_enabled_flag != 1U)) {
		VLOG(ERR, "%s Invalid sample adaptive offset enable flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->sample_adaptive_offset_enabled_flag,
			FALSE, TRUE);
	} else {
		ret = 0;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_sao_params(mc_h265_sao_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		osal_memset(params, 0x00, (int32_t)sizeof(mc_h265_sao_params_t));
		params->sample_adaptive_offset_enabled_flag = (ret == FALSE) ?
			0U : (uint32_t)pCfg.waveCfg.saoEnable;
	}
}

Int32 mc_video_check_entropy_params(const mc_h264_entropy_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->entropy_coding_mode != ENTROPY_CODING_MODE_CAVLC) &&
		(params->entropy_coding_mode != ENTROPY_CODING_MODE_CABAC)) {
		VLOG(ERR, "%s Invalid h264 entropy coding mode(%u). Should be [%u, %u].\n",
			FILE_TAG, params->entropy_coding_mode,
			ENTROPY_CODING_MODE_CAVLC, ENTROPY_CODING_MODE_CABAC);
	} else {
		ret = 0;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_entropy_params(mc_h264_entropy_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_AVC) == 0) {
			ret = FALSE;
		}
		osal_memset(params, 0x00, (int32_t)sizeof(mc_h264_entropy_params_t));
		params->entropy_coding_mode = (ret == FALSE) ?
			ENTROPY_CODING_MODE_CABAC :
			(uint32_t)pCfg.waveCfg.entropyCodingMode;
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_set_dynamic_entropy_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		const mc_h264_entropy_params_t * params)
{
	mc_h264_entropy_params_t *preParams;
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}


	preParams = &encConfig->entropy_params;
	if (preParams->entropy_coding_mode != params->entropy_coding_mode) {
		dynamicParams->entropyCodingMode = (int32_t)params->entropy_coding_mode;
		dynamicParams->disableDeblk =
			(encConfig->deblk_filter.h264_deblk.disable_deblocking_filter_idc ==
			DEBLK_FILTER_DISABLE_IDC1) ? 1 : 0;
		dynamicParams->betaOffsetDiv2 =
			encConfig->deblk_filter.h264_deblk.slice_beta_offset_div2;
		dynamicParams->tcOffsetDiv2 =
			encConfig->deblk_filter.h264_deblk.slice_alpha_c0_offset_div2;
		dynamicParams->constIntraPredFlag = (int32_t)
			encConfig->pred_unit.h264_intra_pred.constrained_intra_pred_flag;
		dynamicParams->lfCrossSliceBoundaryEnable =
			(encConfig->deblk_filter.h264_deblk.disable_deblocking_filter_idc ==
			DEBLK_FILTER_DISABLE_IDC1) ? 1 : 0;
		dynamicParams->weightPredEnable = 0;	// TODO update this
		dynamicParams->chromaCbQpOffset =
			encConfig->transform_params.h264_transform.chroma_cb_qp_offset;
		dynamicParams->chromaCrQpOffset =
			encConfig->transform_params.h264_transform.chroma_cr_qp_offset;
		dynamicParams->transform8x8Enable = (int32_t)
			encConfig->transform_params.h264_transform.transform_8x8_enable;
		dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_PPS;
		encConfig->entropy_params = *params;
		encConfig->dynamicParamChanged = TRUE;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_VUITiming_params(const mc_video_vui_timing_params_t * params,
		media_codec_id_t id)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	switch (id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		if (params->h264_timing.vui_num_units_in_tick > (uint32_t)VUI_TIMING_MAX_TICK) {
			VLOG(ERR, "%s Invalid h264 vui_num_units_in_tick parameter(%u). Should be [%u, %u].\n",
				FILE_TAG, params->h264_timing.vui_num_units_in_tick,
				0, VUI_TIMING_MAX_TICK);
		} else if (params->h264_timing.vui_time_scale > (uint32_t)VUI_TIMING_MAX_TIME_SCALE) {
			VLOG(ERR, "%s Invalid h264 vui_time_scale parameter(%u). Should be [%u, %u].\n",
				FILE_TAG, params->h264_timing.vui_time_scale,
				0, VUI_TIMING_MAX_TIME_SCALE);
		} else if ((params->h264_timing.fixed_frame_rate_flag != 1U) &&
			(params->h264_timing.fixed_frame_rate_flag != 0U)) {
			VLOG(ERR, "%s Invalid h264 fixed_frame_rate_flag flag(%u). Should be %u or %u.\n",
				FILE_TAG, params->h264_timing.fixed_frame_rate_flag, FALSE, TRUE);
		} else {
			ret = 0;
		}
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		if (params->h265_timing.vui_num_units_in_tick > (uint32_t)VUI_TIMING_MAX_TICK) {
			VLOG(ERR, "%s Invalid h265 vui_num_units_in_tick parameter(%u). Should be [%u, %u].\n",
				FILE_TAG, params->h265_timing.vui_num_units_in_tick,
				0, VUI_TIMING_MAX_TICK);
		} else if (params->h265_timing.vui_time_scale > (uint32_t)VUI_TIMING_MAX_TIME_SCALE) {
			VLOG(ERR, "%s Invalid h265 vui_time_scale parameter(%u). Should be [%u, %u].\n",
				FILE_TAG, params->h265_timing.vui_time_scale,
				0, VUI_TIMING_MAX_TIME_SCALE);
		} else if (params->h265_timing.vui_num_ticks_poc_diff_one_minus1 > VUI_TIMING_MAX_TICKS_POC ||
			params->h265_timing.vui_num_ticks_poc_diff_one_minus1 < (int32_t)VUI_TIMING_MIN_TICKS_POC) {
			VLOG(ERR, "%s Invalid h265 vui_num_ticks_poc_diff_one_minus1 parameter(%d). Should be [%d, %d].\n",
				FILE_TAG, params->h265_timing.vui_num_ticks_poc_diff_one_minus1,
				VUI_TIMING_MIN_TICKS_POC, VUI_TIMING_MAX_TICKS_POC);
		} else {
			ret = 0;
		}
		break;
	default:
		VLOG(ERR, "%s [ERROR] Invalid media codec id.\n", FILE_TAG);
		break;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_VUITiming_params(mc_video_vui_timing_params_t * params,
		media_codec_id_t id, Uint32 frameRate)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		(void)osal_memset((void *)params, 0x00, sizeof(mc_video_vui_timing_params_t));
		switch (id) {
		case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H264_HW1:
		case MEDIA_CODEC_ID_H264_HW2:
#endif
			params->h264_timing.vui_num_units_in_tick =
				(ret == FALSE) ? VUI_TIMING_DEFAULT_TICK :
				pCfg.waveCfg.numUnitsInTick;
			params->h264_timing.vui_time_scale =
				(ret == FALSE) ? (frameRate * VUI_TIMING_DEFAULT_TICK) :
				pCfg.waveCfg.timeScale;
			params->h264_timing.fixed_frame_rate_flag = 1;
			break;
		case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H265_HW1:
		case MEDIA_CODEC_ID_H265_HW2:
#endif
			params->h265_timing.vui_num_units_in_tick =
				(ret == FALSE) ? VUI_TIMING_DEFAULT_TICK :
				pCfg.waveCfg.numUnitsInTick;
			params->h265_timing.vui_time_scale =
				(ret == FALSE) ? (frameRate * VUI_TIMING_DEFAULT_TICK) :
				pCfg.waveCfg.timeScale;
			params->h265_timing.vui_num_ticks_poc_diff_one_minus1 =
				(ret == FALSE) ? 0 :
				(int32_t)pCfg.waveCfg.numTicksPocDiffOne;
			break;
		default:
			VLOG(ERR, "%s [ERROR] Invalid media codec id.\n", FILE_TAG);
			break;
		}
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_VUI_params(const mc_video_vui_params_t * params,
		media_codec_id_t id)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	switch (id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		if (((int32_t)params->h264_vui.aspect_ratio_info_present_flag != 1) &&
			((int32_t)params->h264_vui.aspect_ratio_info_present_flag != 0)) {
			VLOG(ERR, "%s Invalid h264 aspect_ratio_info_present_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h264_vui.aspect_ratio_info_present_flag,
				FALSE, TRUE);
		} else if (params->h264_vui.aspect_ratio_idc > VUI_MAX_ASPECT_RATION_IDC) {
			VLOG(ERR, "%s Invalid h264 aspect_ratio_idc (%u). Should be [%u, %u].\n",
				FILE_TAG, params->h264_vui.aspect_ratio_idc,
				VUI_MIN_ASPECT_RATION_IDC, VUI_MAX_ASPECT_RATION_IDC);
		} else if ((params->h264_vui.sar_width > VUI_MAX_SAR_WIDTH) ||
			(params->h264_vui.sar_width < VUI_MIN_SAR_WIDTH)) {
			VLOG(ERR, "%s Invalid h264 sar_width (%u). Should be [%u, %u].\n",
				FILE_TAG, params->h264_vui.sar_width,
				VUI_MIN_SAR_WIDTH, VUI_MAX_SAR_WIDTH);
		} else if ((params->h264_vui.sar_height > VUI_MAX_SAR_HEIGHT) ||
			(params->h264_vui.sar_height < VUI_MIN_SAR_HEIGHT)) {
			VLOG(ERR, "%s Invalid h264 sar_width (%u). Should be [%u, %u].\n",
				FILE_TAG, params->h264_vui.sar_height,
				VUI_MIN_SAR_HEIGHT, VUI_MAX_SAR_HEIGHT);
		} else if ((params->h264_vui.overscan_info_present_flag != 1U) &&
			(params->h264_vui.overscan_info_present_flag != 0U)) {
			VLOG(ERR, "%s Invalid h264 overscan_info_present_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h264_vui.overscan_info_present_flag,
				FALSE, TRUE);
		} else if ((params->h264_vui.overscan_appropriate_flag != 1U) &&
			(params->h264_vui.overscan_appropriate_flag != 0U)) {
			VLOG(ERR, "%s Invalid h264 overscan_appropriate_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h264_vui.overscan_appropriate_flag,
				FALSE, TRUE);
		} else if ((params->h264_vui.video_signal_type_present_flag != 1U) &&
			(params->h264_vui.video_signal_type_present_flag != 0U)) {
			VLOG(ERR, "%s Invalid h264 video_signal_type_present_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h264_vui.video_signal_type_present_flag,
				FALSE, TRUE);
		} else if (params->h264_vui.video_format > VUI_H264_MAX_VIDEO_FORMAT) {
			VLOG(ERR, "%s Invalid h264 video_format (%u). Should be [%u, %u].\n",
				FILE_TAG, params->h264_vui.video_format,
				VUI_H264_MIN_VIDEO_FORMAT, VUI_H264_MAX_VIDEO_FORMAT);
		} else if ((params->h264_vui.video_full_range_flag != 1U) &&
			(params->h264_vui.video_full_range_flag != 0U)) {
			VLOG(ERR, "%s Invalid h264 video_full_range_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h264_vui.video_full_range_flag,
				FALSE, TRUE);
		} else if ((params->h264_vui.colour_description_present_flag != 1U) &&
			(params->h264_vui.colour_description_present_flag != 0U)) {
			VLOG(ERR, "%s Invalid h264 colour_description_present_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h264_vui.colour_description_present_flag,
				FALSE, TRUE);
		} else if (params->h264_vui.colour_primaries > VUI_MAX_COLOUR_PRI) {
			VLOG(ERR, "%s Invalid h264 colour_primaries (%u). Should be [%u, %u].\n",
				FILE_TAG, params->h264_vui.video_format,
				VUI_MIN_COLOUR_PRI, VUI_MAX_COLOUR_PRI);
		} else if (params->h264_vui.transfer_characteristics > VUI_MAX_TRANS_CHAR) {
			VLOG(ERR, "%s Invalid h264 transfer_characteristics (%u). Should be [%u, %u].\n",
				FILE_TAG, params->h264_vui.transfer_characteristics,
				VUI_MIN_TRANS_CHAR, VUI_MAX_TRANS_CHAR);
		} else if (params->h264_vui.matrix_coefficients > VUI_MAX_MATRIX_COE) {
			VLOG(ERR, "%s Invalid h264 matrix_coefficients (%u). Should be [%u, %u].\n",
				FILE_TAG, params->h264_vui.matrix_coefficients,
				VUI_MIN_MATRIX_COE, VUI_MAX_MATRIX_COE);
		} else if ((params->h264_vui.vui_timing_info_present_flag != 1U) &&
			(params->h264_vui.vui_timing_info_present_flag != 0U)) {
			VLOG(ERR, "%s Invalid h264 vui_timing_info_present_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h264_vui.vui_timing_info_present_flag,
				FALSE, TRUE);
		} else if (params->h264_vui.vui_num_units_in_tick > (uint32_t)VUI_TIMING_MAX_TICK) {
			VLOG(ERR, "%s Invalid h264 vui_num_units_in_tick(%u). Should be [%u, %u].\n",
				FILE_TAG, params->h264_vui.vui_num_units_in_tick,
				0, VUI_TIMING_MAX_TICK);
		} else if (params->h264_vui.vui_time_scale > (uint32_t)VUI_TIMING_MAX_TIME_SCALE) {
			VLOG(ERR, "%s Invalid h264 vui_time_scale(%u). Should be [%u, %u].\n",
				FILE_TAG, params->h264_vui.vui_time_scale,
				0, VUI_TIMING_MAX_TIME_SCALE);
		} else if ((params->h264_vui.vui_fixed_frame_rate_flag != 1U) &&
			(params->h264_vui.vui_fixed_frame_rate_flag != 0U)) {
			VLOG(ERR, "%s Invalid h264 vui_fixed_frame_rate_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h264_vui.vui_fixed_frame_rate_flag,
				FALSE, TRUE);
		} else if ((params->h264_vui.bitstream_restriction_flag != 1U) &&
			(params->h264_vui.bitstream_restriction_flag != 0U)) {
			VLOG(ERR, "%s Invalid h264 bitstream_restriction_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h264_vui.bitstream_restriction_flag,
				FALSE, TRUE);
		} else {
			ret = 0;
		}
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		if ((params->h265_vui.aspect_ratio_info_present_flag != 1U) &&
			(params->h265_vui.aspect_ratio_info_present_flag != 0U)) {
			VLOG(ERR, "%s Invalid h265 aspect_ratio_info_present_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h265_vui.aspect_ratio_info_present_flag,
				FALSE, TRUE);
		} else if (params->h265_vui.aspect_ratio_idc > VUI_MAX_ASPECT_RATION_IDC) {
			VLOG(ERR, "%s Invalid h265 aspect_ratio_idc (%u). Should be [%u, %u].\n",
				FILE_TAG, params->h265_vui.aspect_ratio_idc,
				VUI_MIN_ASPECT_RATION_IDC, VUI_MAX_ASPECT_RATION_IDC);
		} else if ((params->h265_vui.sar_width > VUI_MAX_SAR_WIDTH) ||
			(params->h265_vui.sar_width < VUI_MIN_SAR_WIDTH)) {
			VLOG(ERR, "%s Invalid h265 sar_width (%u). Should be [%u, %u].\n",
				FILE_TAG, params->h265_vui.sar_width,
				VUI_MIN_SAR_WIDTH, VUI_MAX_SAR_WIDTH);
		} else if ((params->h265_vui.sar_height > VUI_MAX_SAR_HEIGHT) ||
			(params->h265_vui.sar_height < VUI_MIN_SAR_HEIGHT)) {
			VLOG(ERR, "%s Invalid h265 sar_width (%u). Should be [%u, %u].\n",
				FILE_TAG, params->h265_vui.sar_height,
				VUI_MIN_SAR_HEIGHT, VUI_MAX_SAR_HEIGHT);
		} else if ((params->h265_vui.overscan_info_present_flag != 1U) &&
			(params->h265_vui.overscan_info_present_flag != 0U)) {
			VLOG(ERR, "%s Invalid h265 overscan_info_present_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h265_vui.overscan_info_present_flag,
				FALSE, TRUE);
		} else if ((params->h265_vui.overscan_appropriate_flag != 1U) &&
			(params->h265_vui.overscan_appropriate_flag != 0U)) {
			VLOG(ERR, "%s Invalid h265 overscan_appropriate_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h265_vui.overscan_appropriate_flag,
				FALSE, TRUE);
		} else if ((params->h265_vui.video_signal_type_present_flag != 1U) &&
			(params->h265_vui.video_signal_type_present_flag != 0U)) {
			VLOG(ERR, "%s Invalid h265 video_signal_type_present_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h265_vui.video_signal_type_present_flag,
				FALSE, TRUE);
		} else if (params->h265_vui.video_format > VUI_H265_MAX_VIDEO_FORMAT) {
			VLOG(ERR, "%s Invalid h265 video_format (%u). Should be [%u, %u].\n",
				FILE_TAG, params->h265_vui.video_format,
				VUI_H265_MIN_VIDEO_FORMAT, VUI_H265_MAX_VIDEO_FORMAT);
		} else if ((params->h265_vui.video_full_range_flag != 1U) &&
			(params->h265_vui.video_full_range_flag != 0U)) {
			VLOG(ERR, "%s Invalid h265 video_full_range_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h265_vui.video_full_range_flag,
				FALSE, TRUE);
		} else if ((params->h265_vui.colour_description_present_flag != 1U) &&
			(params->h265_vui.colour_description_present_flag != 0U)) {
			VLOG(ERR, "%s Invalid h265 colour_description_present_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h265_vui.colour_description_present_flag,
				FALSE, TRUE);
		} else if (params->h265_vui.colour_primaries > VUI_MAX_COLOUR_PRI) {
			VLOG(ERR, "%s Invalid h265 colour_primaries (%u). Should be [%u, %u].\n",
				FILE_TAG, params->h265_vui.video_format,
				VUI_MIN_COLOUR_PRI, VUI_MAX_COLOUR_PRI);
		} else if (params->h265_vui.transfer_characteristics > VUI_MAX_TRANS_CHAR) {
			VLOG(ERR, "%s Invalid h265 transfer_characteristics (%u). Should be [%u, %u].\n",
				FILE_TAG, params->h265_vui.transfer_characteristics,
				VUI_MIN_TRANS_CHAR, VUI_MAX_TRANS_CHAR);
		} else if (params->h265_vui.matrix_coefficients > VUI_MAX_MATRIX_COE) {
			VLOG(ERR, "%s Invalid h265 matrix_coefficients (%u). Should be [%u, %u].\n",
				FILE_TAG, params->h265_vui.matrix_coefficients,
				VUI_MIN_MATRIX_COE, VUI_MAX_MATRIX_COE);
		} else if ((params->h265_vui.vui_timing_info_present_flag != 1U) &&
			(params->h265_vui.vui_timing_info_present_flag != 0U)) {
			VLOG(ERR, "%s Invalid h265 vui_timing_info_present_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h265_vui.vui_timing_info_present_flag,
				FALSE, TRUE);
		} else if (params->h265_vui.vui_num_units_in_tick > (uint32_t)VUI_TIMING_MAX_TICK) {
			VLOG(ERR, "%s Invalid h265 vui_num_units_in_tick(%u). Should be [%u, %u].\n",
				FILE_TAG, params->h265_vui.vui_num_units_in_tick,
				0, VUI_TIMING_MAX_TICK);
		} else if (params->h265_vui.vui_time_scale > (uint32_t)VUI_TIMING_MAX_TIME_SCALE) {
			VLOG(ERR, "%s Invalid h265 vui_time_scale(%u). Should be [%u, %u].\n",
				FILE_TAG, params->h265_vui.vui_time_scale,
				0, VUI_TIMING_MAX_TIME_SCALE);
		} else if ((params->h265_vui.vui_poc_proportional_to_timing_flag != 1U) &&
			(params->h265_vui.vui_poc_proportional_to_timing_flag != 0U)) {
			VLOG(ERR, "%s Invalid h265 vui_poc_proportional_to_timing_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h265_vui.vui_poc_proportional_to_timing_flag,
				FALSE, TRUE);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		} else if ((int32_t)params->h265_vui.vui_num_ticks_poc_diff_one_minus1 >
			VUI_TIMING_MAX_TICKS_POC || (int32_t)params->h265_vui.vui_num_ticks_poc_diff_one_minus1 <
			(int32_t)VUI_TIMING_MIN_TICKS_POC) {
			VLOG(ERR, "%s Invalid h265 vui_num_ticks_poc_diff_one_minus1 "
				"parameter(%d). Should be [%d, %d].\n",
				FILE_TAG, params->h265_vui.vui_num_ticks_poc_diff_one_minus1,
				VUI_TIMING_MIN_TICKS_POC, VUI_TIMING_MAX_TICKS_POC);
		} else if ((params->h265_vui.bitstream_restriction_flag != 1U) &&
			(params->h265_vui.bitstream_restriction_flag != 0U)) {
			VLOG(ERR, "%s Invalid h265 bitstream_restriction_flag flag(%u)."
				" Should be %u or %u.\n",
				FILE_TAG, params->h265_vui.bitstream_restriction_flag,
				FALSE, TRUE);
		} else {
			ret = 0;
		}
		break;
	default:
		VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
			FILE_TAG, __FUNCTION__, __LINE__, id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
		break;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_VUI_params(mc_video_vui_params_t *params,
		media_codec_id_t id, Uint32 frameRate)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		(void)osal_memset((void *)params, 0x00, sizeof(mc_video_vui_params_t));
		switch (id) {
		case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H264_HW1:
		case MEDIA_CODEC_ID_H264_HW2:
#endif
			params->h264_vui.aspect_ratio_idc = (ret == FALSE) ?
				VUI_DEFAULT_ASPECT_RATION_IDC :
				(uint8_t)pCfg.waveCfg.vuiParam.vuiAspectRatioIdc;
			params->h264_vui.sar_width = (ret == FALSE) ?
				VUI_DEFAULT_SAR_WIDTH :
				(uint16_t)pCfg.waveCfg.vuiParam.vuiSarWidth;
			params->h264_vui.sar_height = (ret == FALSE) ?
				VUI_DEFAULT_SAR_HEIGHT :
				(uint16_t)pCfg.waveCfg.vuiParam.vuiSarHeight;
			params->h264_vui.vui_num_units_in_tick = (ret == FALSE) ?
				VUI_TIMING_DEFAULT_TICK :
				pCfg.waveCfg.numUnitsInTick;
			params->h264_vui.vui_time_scale = (ret == FALSE) ? frameRate * 2U *
				VUI_TIMING_DEFAULT_TICK :
				pCfg.waveCfg.timeScale;
			params->h264_vui.vui_fixed_frame_rate_flag = 1;
			break;
		case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H265_HW1:
		case MEDIA_CODEC_ID_H265_HW2:
#endif
			params->h265_vui.aspect_ratio_idc = (ret == FALSE) ?
				VUI_DEFAULT_ASPECT_RATION_IDC :
				(uint8_t)pCfg.waveCfg.vuiParam.vuiAspectRatioIdc;
			params->h265_vui.sar_width = (ret == FALSE) ?
				VUI_DEFAULT_SAR_WIDTH :
				(uint16_t)pCfg.waveCfg.vuiParam.vuiSarWidth;
			params->h265_vui.sar_height = (ret == FALSE) ?
				VUI_DEFAULT_SAR_HEIGHT :
				(uint16_t)pCfg.waveCfg.vuiParam.vuiSarHeight;
			params->h265_vui.vui_num_units_in_tick = (ret == FALSE) ?
				VUI_TIMING_DEFAULT_TICK :
				pCfg.waveCfg.numUnitsInTick;
			params->h265_vui.vui_time_scale = (ret == FALSE) ?
				(frameRate * VUI_TIMING_DEFAULT_TICK) :
				pCfg.waveCfg.timeScale;
			params->h265_vui.vui_num_ticks_poc_diff_one_minus1 =
				(ret == FALSE) ?
				VUI_TIMING_MIN_TICKS_POC :
				pCfg.waveCfg.numTicksPocDiffOne;
			break;
		default:
			VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
				FILE_TAG, __FUNCTION__, __LINE__, id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
			break;
		}
	}
}

Int32 mc_video_set_dynamic_vui_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		const mc_video_vui_params_t * params)
{
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	dynamicParams->hrdRbspDataSize = 0;
	dynamicParams->encodeHrdRbspInVPS = 0;
	dynamicParams->encodeVuiRbsp = 1;
	dynamicParams->hrdRbspDataAddr = 0;
	dynamicParams->vuiRbspDataSize = 0; // update this in encoder
	dynamicParams->vuiRbspDataAddr = 0; // update this in encoder
	dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_VUI_HRD_PARAM;
	encConfig->vui_params = *params;
	encConfig->dynamicParamChanged = TRUE;
	if (encConfig->debugLevel >= DEBUG_LEVEL1) {
		VLOG(INFO, "%s%02d Change vui Information: \n", FILE_TAG, encConfig->codec_ctx.instance_index);
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_slice_params(const mc_video_slice_params_t * params,
		media_codec_id_t id, int32_t width, int32_t height)
{
	hb_s32 ret = 0, product_id = 0, mb_num = 0, min_slice_arg = 0;
	hb_s32 h265_indep_slice_mode, h265_dep_slice_mode;
	uint32_t tmp = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	h265_indep_slice_mode = params->h265_slice.h265_independent_slice_mode;
	h265_dep_slice_mode = params->h265_slice.h265_dependent_slice_mode;
	product_id = VPU_GetProductId(mc_video_get_core_idx(id));

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	switch (id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		if ((params->h264_slice.h264_slice_mode != SLICE_H264_MODE_OFF) &&
			(params->h264_slice.h264_slice_mode != SLICE_H264_MB_MODE)) {
			VLOG(ERR, "%s Invalid h264 slice mode(%d). Should be [%d, %d].\n",
				FILE_TAG, params->h264_slice.h264_slice_mode,
				SLICE_H264_MODE_OFF, SLICE_H264_MB_MODE);
		} else if (params->h264_slice.h264_slice_mode == SLICE_H264_MB_MODE) {
			tmp = ((uint32_t)width >> 4) * ((uint32_t)height >> 4);
			mb_num = (int32_t)tmp;
			if (mb_num % SLICE_H264_MAX_SLICE_NUM != 0) {
				min_slice_arg = mb_num / SLICE_H264_MAX_SLICE_NUM + 1;
			} else {
				min_slice_arg = mb_num / SLICE_H264_MAX_SLICE_NUM;
			}
			if (params->h264_slice.h264_slice_arg < SLICE_H264_MIN_ARG ||
				params->h264_slice.h264_slice_arg < min_slice_arg) {
				VLOG(ERR, "%s Invalid h264 slice parameter(%d). Should be [%d, %d].\n",
					FILE_TAG, params->h264_slice.h264_slice_arg, min_slice_arg > SLICE_H264_MIN_ARG ?
					min_slice_arg : SLICE_H264_MIN_ARG, SLICE_H264_MAX_ARG);
			} else {
				ret = 0;
			}
		} else {
			ret = 0;
		}
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		if ((product_id == (int32_t)PRODUCT_ID_420) && (h265_indep_slice_mode > SLICE_H265_INDEPEND_CTU_MODE)) {
			h265_indep_slice_mode -= SLICE_H265_INDEPEND_CTU_MODE;
		}
		if ((product_id == (int32_t)PRODUCT_ID_420) && (h265_dep_slice_mode > SLICE_H265_DEPENDENT_BYTE_MODE)) {
			h265_dep_slice_mode -= SLICE_H265_DEPENDENT_BYTE_MODE;
		}
		if ((h265_indep_slice_mode != SLICE_H265_INDEPENDENT_MODE_OFF) &&
			(h265_indep_slice_mode != SLICE_H265_INDEPEND_CTU_MODE)) {
			VLOG(ERR, "%s Invalid h265 independent slice mode(%d). Should be [%d, %d].\n",
				FILE_TAG, h265_indep_slice_mode, SLICE_H265_INDEPENDENT_MODE_OFF,
				(product_id == (int32_t)PRODUCT_ID_420 ?
				SLICE_H265_INDEPEND_CTU_MODE_WITH_INT: SLICE_H265_INDEPEND_CTU_MODE));
		} else if ((h265_indep_slice_mode != SLICE_H265_INDEPENDENT_MODE_OFF) &&
				((params->h265_slice.h265_independent_slice_arg <= SLICE_H265_INDEPENDENT_MIN_ARG) ||
				(params->h265_slice.h265_independent_slice_arg > SLICE_H265_INDEPENDENT_MAX_ARG))) {
			VLOG(ERR, "%s Invalid h265 independent slice parameter(%d). Should "
				"be (%d, %d].\n",
				FILE_TAG, params->h265_slice.h265_independent_slice_arg,
				SLICE_H265_INDEPENDENT_MIN_ARG, SLICE_H265_INDEPENDENT_MAX_ARG);
		} else if ((params->h265_slice.h265_independent_slice_arg < SLICE_H265_INDEPENDENT_MIN_ARG) ||
			(params->h265_slice.h265_independent_slice_arg > SLICE_H265_INDEPENDENT_MAX_ARG)) {
			VLOG(ERR, "%s Invalid h265 independent slice parameter(%d). Should "
				"be [%d, %d].\n",
				FILE_TAG, params->h265_slice.h265_independent_slice_arg,
				SLICE_H265_INDEPENDENT_MIN_ARG, SLICE_H265_INDEPENDENT_MAX_ARG);
		} else if ((h265_dep_slice_mode != SLICE_H265_DEPENDENT_MODE_OFF) &&
			(h265_dep_slice_mode != SLICE_H265_DEPENDENT_CTU_MODE) &&
			(h265_dep_slice_mode != SLICE_H265_DEPENDENT_BYTE_MODE)) {
			VLOG(ERR, "%s Invalid h265 dependent slice mode(%d). Should be [%d, %d].\n",
				FILE_TAG, h265_dep_slice_mode, SLICE_H265_DEPENDENT_MODE_OFF,
				(product_id == (int32_t)PRODUCT_ID_420 ?
					SLICE_H265_DEPENDENT_BYTE_MODE_WITH_INT : SLICE_H265_DEPENDENT_BYTE_MODE));
		} else if ((h265_dep_slice_mode != SLICE_H265_DEPENDENT_MODE_OFF) &&
				((params->h265_slice.h265_dependent_slice_arg < SLICE_H265_DEPENDENT_MIN_ARG) ||
				(params->h265_slice.h265_dependent_slice_arg > SLICE_H265_DEPENDENT_MAX_ARG))) {
			VLOG(ERR, "%s Invalid h265 dependent slice parameter(%d). Should be "
				"(%d, %d].\n",
				FILE_TAG, params->h265_slice.h265_dependent_slice_arg,
				SLICE_H265_DEPENDENT_MIN_ARG, SLICE_H265_DEPENDENT_MAX_ARG);
		} else if ((params->h265_slice.h265_dependent_slice_arg < SLICE_H265_DEPENDENT_MIN_ARG) ||
			(params->h265_slice.h265_dependent_slice_arg > SLICE_H265_DEPENDENT_MAX_ARG)) {
			VLOG(ERR, "%s Invalid h265 dependent slice parameter(%d). Should be "
				"[%d, %d].\n",
				FILE_TAG, params->h265_slice.h265_dependent_slice_arg,
				SLICE_H265_DEPENDENT_MIN_ARG, SLICE_H265_DEPENDENT_MAX_ARG);
		} else {
			ret = 0;
		}
		break;
	default:
		VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
			FILE_TAG, __FUNCTION__, __LINE__, id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_slice_params(mc_video_slice_params_t * params,
		media_codec_id_t id)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		(void)osal_memset((void *)params, 0x00, sizeof(mc_video_slice_params_t));
		switch (id) {
		case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H264_HW1:
		case MEDIA_CODEC_ID_H264_HW2:
#endif
			params->h264_slice.h264_slice_arg = (ret == FALSE) ? 0 :
				pCfg.waveCfg.avcSliceArg;
			params->h264_slice.h264_slice_mode = (ret == FALSE) ? 0 :
				pCfg.waveCfg.avcSliceMode;
			break;
		case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H265_HW1:
		case MEDIA_CODEC_ID_H265_HW2:
#endif
			params->h265_slice.h265_dependent_slice_arg = (ret == FALSE) ? 0 :
				pCfg.waveCfg.dependSliceModeArg;
			params->h265_slice.h265_dependent_slice_mode = (ret == FALSE) ? 0 :
				pCfg.waveCfg.dependSliceMode;
			params->h265_slice.h265_independent_slice_arg= (ret == FALSE) ? 0 :
				pCfg.waveCfg.independSliceModeArg;
			params->h265_slice.h265_independent_slice_mode = (ret == FALSE) ? 0 :
				pCfg.waveCfg.independSliceMode;
			break;
		case MEDIA_CODEC_ID_MJPEG:
		case MEDIA_CODEC_ID_JPEG:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_MJPEG_HW1:
		case MEDIA_CODEC_ID_MJPEG_HW2:
		case MEDIA_CODEC_ID_JPEG_HW1:
		case MEDIA_CODEC_ID_JPEG_HW2:
#endif
			params->mjpeg_slice.mjpeg_slice_height = 0;
			break;
		default:
			VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
				FILE_TAG, __FUNCTION__, __LINE__, id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
			break;
		}
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_set_dynamic_slice_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		const mc_video_slice_params_t * params)
{
	mc_h264_slice_params_t *h264_slice;
	mc_h265_slice_params_t *h265_slice;
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	switch (encConfig->id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		h264_slice = &encConfig->slice_params.h264_slice;
		if ((h264_slice->h264_slice_mode != params->h264_slice.h264_slice_mode) ||
			(h264_slice->h264_slice_arg != params->h264_slice.h264_slice_arg)) {
			dynamicParams->avcSliceMode = params->h264_slice.h264_slice_mode;
			dynamicParams->avcSliceArg = params->h264_slice.h264_slice_arg;
			dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_INDEPEND_SLICE;
			encConfig->slice_params.h264_slice = params->h264_slice;
			encConfig->dynamicParamChanged = TRUE;
		}
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		h265_slice = &encConfig->slice_params.h265_slice;
		if ((h265_slice->h265_independent_slice_mode != params->h265_slice.h265_independent_slice_mode) ||
			(h265_slice->h265_independent_slice_arg != params->h265_slice.h265_independent_slice_arg)) {
			dynamicParams->independSliceMode =
				params->h265_slice.h265_independent_slice_mode;
			if (encConfig->productId == PRODUCT_ID_420 &&
				dynamicParams->independSliceMode > SLICE_H265_INDEPEND_CTU_MODE) {
				dynamicParams->independSliceMode -= SLICE_H265_INDEPEND_CTU_MODE;
			}
			dynamicParams->independSliceModeArg =
				params->h265_slice.h265_independent_slice_arg;
			if (encConfig->productId == PRODUCT_ID_420) {
				dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
				dynamicParams->enable_option |= (Uint32)ENC_INDEPENDENT_SLICE_CHANGE;
			} else {
				dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_INDEPEND_SLICE;
			}
			encConfig->dynamicParamChanged = TRUE;
		}

		if ((h265_slice->h265_dependent_slice_mode != params->h265_slice.h265_dependent_slice_mode) ||
			(h265_slice->h265_dependent_slice_arg != params->h265_slice.h265_dependent_slice_arg)) {
			dynamicParams->dependSliceMode =
				params->h265_slice.h265_dependent_slice_mode;
			if (encConfig->productId == PRODUCT_ID_420 &&
				dynamicParams->dependSliceMode > SLICE_H265_DEPENDENT_BYTE_MODE) {
				dynamicParams->dependSliceMode -= SLICE_H265_DEPENDENT_BYTE_MODE;
			}
			dynamicParams->dependSliceModeArg =
				params->h265_slice.h265_dependent_slice_arg;
			if (encConfig->productId == PRODUCT_ID_420) {
				dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
				dynamicParams->enable_option |= (Uint32)ENC_DEPENDENT_SLICE_CHANGE;
			} else {
				dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_DEPEND_SLICE;
			}

			encConfig->slice_params.h265_slice = params->h265_slice;
			encConfig->dynamicParamChanged = TRUE;
		}
		break;
	default:
		VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
			FILE_TAG, __FUNCTION__, __LINE__, encConfig->id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

Int32 mc_video_check_userdata_params(const mc_external_user_data_info_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (params->virt_addr == NULL) {
		VLOG(ERR, "%s User data pointer should not be NULL.\n", FILE_TAG);
	} else if (params->size > USER_DATA_MAX_LENGTH) {
		VLOG(ERR, "%s Invalid user data length(%u) Should be [%u, %u].\n",
			FILE_TAG, params->size, USER_DATA_MIN_LENGTH, USER_DATA_MAX_LENGTH);
	} else {
		ret = 0;
	}

	return ret;
}

Int32 mc_video_set_dynamic_userdata_params(
		EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		const mc_external_user_data_info_t * params)
{
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (encConfig->debugLevel >= DEBUG_LEVEL1) {
		VLOG(INFO, "%s%02d Change userdata Information: \n", FILE_TAG, encConfig->codec_ctx.instance_index);
	}
	// The other part is done in the setSeiNALData()
	encConfig->paramChanged = TRUE;

	return ret;
}


Int32 mc_video_check_forcePicType_params(const mc_video_force_pic_type_t * params,
		media_codec_id_t id)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	switch (id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		if (params->force_pic_type_enable == 0U) {
			ret = 0;
		} else if (params->force_pic_type > FORCE_PIC_TYPE_IDR) {
			VLOG(ERR, "%s Invalid h264 force picture type(%d). Should be [%d, %d].\n",
				FILE_TAG, params->force_pic_type,
				FORCE_PIC_TYPE_I, FORCE_PIC_TYPE_IDR);
		} else {
			ret = 0;
		}
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		if (params->force_pic_type_enable == 0U) {
			ret = 0;
		} else if (params->force_pic_type > FORCE_PIC_TYPE_CRA) {
			VLOG(ERR, "%s Invalid h265 force picture type(%d). Should be [%d, %d].\n",
				FILE_TAG, params->force_pic_type,
				FORCE_PIC_TYPE_I, FORCE_PIC_TYPE_CRA);
		} else {
			ret = 0;
		}
		break;
	default:
		VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
			FILE_TAG, __FUNCTION__, __LINE__, id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void mc_video_get_default_forcePicType_params(
		mc_video_force_pic_type_t *params, media_codec_id_t id)
{
	if (params != NULL) {
		osal_memset(params, 0x00, sizeof(mc_video_force_pic_type_t));
		switch (id) {
		case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H264_HW1:
		case MEDIA_CODEC_ID_H264_HW2:
#endif
		case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H265_HW1:
		case MEDIA_CODEC_ID_H265_HW2:
#endif
		default:
			VLOG(ERR, "%s [ERROR] Invalid media codec id.\n", FILE_TAG);
			break;
		}
	}
}

Int32 mc_video_set_dynamic_forcePicType_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		const mc_video_force_pic_type_t *params)
{
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	encConfig->force_pic_type = *params;
	encConfig->paramChanged = TRUE;
	if (encConfig->debugLevel >= DEBUG_LEVEL1) {
		VLOG(INFO, "%s%02d Change forcePicType Information: "
			"force_pic_type_enable=%u, force_pic_type=%u.\n",
			FILE_TAG, encConfig->codec_ctx.instance_index,
			encConfig->force_pic_type.force_pic_type_enable,
			encConfig->force_pic_type.force_pic_type);
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_set_dynamic_enableIdr_params(
		EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		int32_t enable)
{
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	switch (encConfig->rc_params.mode) {
	case MC_AV_RC_MODE_H264CBR:
		dynamicParams->avcIdrPeriod = (int32_t)
			encConfig->rc_params.h264_cbr_params.intra_period;
		dynamicParams->intraPeriod = dynamicParams->avcIdrPeriod;
		dynamicParams->intraQP = (int32_t)
			encConfig->rc_params.h264_cbr_params.intra_qp;
		break;
	case MC_AV_RC_MODE_H264VBR:
		dynamicParams->avcIdrPeriod = (int32_t)
			encConfig->rc_params.h264_vbr_params.intra_period;
		dynamicParams->intraPeriod = dynamicParams->avcIdrPeriod;
		dynamicParams->intraQP = (int32_t)
			encConfig->rc_params.h264_vbr_params.intra_qp;
		break;
	case MC_AV_RC_MODE_H264AVBR:
		dynamicParams->avcIdrPeriod = (int32_t)
			encConfig->rc_params.h264_avbr_params.intra_period;
		dynamicParams->intraPeriod = dynamicParams->avcIdrPeriod;
		dynamicParams->intraQP = (int32_t)
			encConfig->rc_params.h264_avbr_params.intra_qp;
		break;
	case MC_AV_RC_MODE_H264FIXQP:
		dynamicParams->avcIdrPeriod = (int32_t)
			encConfig->rc_params.h264_fixqp_params.intra_period;
		dynamicParams->intraPeriod = dynamicParams->avcIdrPeriod;
		dynamicParams->intraQP = 0;
		break;
	case MC_AV_RC_MODE_H264QPMAP:
		dynamicParams->avcIdrPeriod = (int32_t)
			encConfig->rc_params.h264_qpmap_params.intra_period;
		dynamicParams->intraPeriod = dynamicParams->avcIdrPeriod;
		dynamicParams->intraQP = 0;
		break;
	case MC_AV_RC_MODE_H265CBR:
		dynamicParams->intraPeriod = (int32_t)
			encConfig->rc_params.h265_cbr_params.intra_period;
		dynamicParams->intraQP = (int32_t)
			encConfig->rc_params.h265_cbr_params.intra_qp;
		break;
	case MC_AV_RC_MODE_H265VBR:
		dynamicParams->intraPeriod = (int32_t)
			encConfig->rc_params.h265_vbr_params.intra_period;
		dynamicParams->intraQP = (int32_t)
			encConfig->rc_params.h265_vbr_params.intra_qp;
		break;
	case MC_AV_RC_MODE_H265AVBR:
		dynamicParams->intraPeriod = (int32_t)
			encConfig->rc_params.h265_avbr_params.intra_period;
		dynamicParams->intraQP = (int32_t)
			encConfig->rc_params.h265_avbr_params.intra_qp;
		break;
	case MC_AV_RC_MODE_H265FIXQP:
		dynamicParams->intraPeriod = (int32_t)
			encConfig->rc_params.h265_fixqp_params.intra_period;
		dynamicParams->intraQP = 0;
		break;
	case MC_AV_RC_MODE_H265QPMAP:
		dynamicParams->intraPeriod = (int32_t)
			encConfig->rc_params.h265_qpmap_params.intra_period;
		dynamicParams->intraQP = 0;
		break;
	default:
		VLOG(ERR, "%s Invalid codec rc mode(%d). Should be [%d, %d].\n",
			FILE_TAG, encConfig->rc_params.mode, MC_AV_RC_MODE_H264CBR, MC_AV_RC_MODE_H265QPMAP);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	if (ret == 0) {
		if (encConfig->enable_idr != enable) {
			dynamicParams->forcedIdrHeaderEnable = (int32_t)encConfig->force_idr_header;
			dynamicParams->idrEnable = enable;
			if (encConfig->productId == PRODUCT_ID_420) {
				dynamicParams->decodingRefreshType =
					encConfig->codec_ctx.video_enc_params.gop_params.decoding_refresh_type;
				dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
				dynamicParams->enable_option |= (Uint32)ENC_INTRA_PARAM_CHANGE;
			} else {
				dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_INTRA_PARAM;
			}
			encConfig->enable_idr = enable;
			encConfig->dynamicParamChanged = TRUE;
		}
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_forceIdrHeader_params(uint32_t force_header)
{
	hb_s32 ret = 0;

	if ((force_header != FORCE_IDR_HEADER_0) &&
		(force_header != FORCE_IDR_HEADER_1) &&
		(force_header != FORCE_IDR_HEADER_2)) {
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_set_dynamic_forceIdrHeader_params(
		EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		const hb_u32 *params)
{
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	switch (encConfig->rc_params.mode) {
	case MC_AV_RC_MODE_H264CBR:
		dynamicParams->avcIdrPeriod = (int32_t)
			encConfig->rc_params.h264_cbr_params.intra_period;
		dynamicParams->intraPeriod = dynamicParams->avcIdrPeriod;
		dynamicParams->intraQP = (int32_t)
			encConfig->rc_params.h264_cbr_params.intra_qp;
		break;
	case MC_AV_RC_MODE_H264VBR:
		dynamicParams->avcIdrPeriod = (int32_t)
			encConfig->rc_params.h264_vbr_params.intra_period;
		dynamicParams->intraPeriod = dynamicParams->avcIdrPeriod;
		dynamicParams->intraQP = (int32_t)
			encConfig->rc_params.h264_vbr_params.intra_qp;
		break;
	case MC_AV_RC_MODE_H264AVBR:
		dynamicParams->avcIdrPeriod = (int32_t)
			encConfig->rc_params.h264_avbr_params.intra_period;
		dynamicParams->intraPeriod = dynamicParams->avcIdrPeriod;
		dynamicParams->intraQP = (int32_t)
			encConfig->rc_params.h264_avbr_params.intra_qp;
		break;
	case MC_AV_RC_MODE_H264FIXQP:
		dynamicParams->avcIdrPeriod = (int32_t)
			encConfig->rc_params.h264_fixqp_params.intra_period;
		dynamicParams->intraPeriod = dynamicParams->avcIdrPeriod;
		dynamicParams->intraQP = 0;
		break;
	case MC_AV_RC_MODE_H264QPMAP:
		dynamicParams->avcIdrPeriod = (int32_t)
			encConfig->rc_params.h264_qpmap_params.intra_period;
		dynamicParams->intraPeriod = dynamicParams->avcIdrPeriod;
		dynamicParams->intraQP = 0;
		break;
	case MC_AV_RC_MODE_H265CBR:
		dynamicParams->intraPeriod = (int32_t)
			encConfig->rc_params.h265_cbr_params.intra_period;
		dynamicParams->intraQP = (int32_t)
			encConfig->rc_params.h265_cbr_params.intra_qp;
		break;
	case MC_AV_RC_MODE_H265VBR:
		dynamicParams->intraPeriod = (int32_t)
			encConfig->rc_params.h265_vbr_params.intra_period;
		dynamicParams->intraQP = (int32_t)
			encConfig->rc_params.h265_vbr_params.intra_qp;
		break;
	case MC_AV_RC_MODE_H265AVBR:
		dynamicParams->intraPeriod = (int32_t)
			encConfig->rc_params.h265_avbr_params.intra_period;
		dynamicParams->intraQP = (int32_t)
			encConfig->rc_params.h265_avbr_params.intra_qp;
		break;
	case MC_AV_RC_MODE_H265FIXQP:
		dynamicParams->intraPeriod = (int32_t)
			encConfig->rc_params.h265_fixqp_params.intra_period;
		dynamicParams->intraQP = 0;
		break;
	case MC_AV_RC_MODE_H265QPMAP:
		dynamicParams->intraPeriod = (int32_t)
			encConfig->rc_params.h265_qpmap_params.intra_period;
		dynamicParams->intraQP = 0;
		break;
	default:
		VLOG(ERR, "%s Invalid codec rc mode(%d). Should be [%d, %d].\n",
			FILE_TAG, encConfig->rc_params.mode, MC_AV_RC_MODE_H264CBR, MC_AV_RC_MODE_H265QPMAP);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	if (ret == 0) {
		if (encConfig->force_idr_header != *params) {
			dynamicParams->forcedIdrHeaderEnable = (int32_t)*params;
			dynamicParams->idrEnable = encConfig->enable_idr;

			if (encConfig->productId == PRODUCT_ID_420) {
				dynamicParams->decodingRefreshType =
					encConfig->codec_ctx.video_enc_params.gop_params.decoding_refresh_type;
				dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
				dynamicParams->enable_option |= (Uint32)ENC_INTRA_PARAM_CHANGE;
			} else {
				dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_INTRA_PARAM;
			}
			encConfig->force_idr_header = *params;
			encConfig->dynamicParamChanged = TRUE;
		}
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_3dnr_params(const mc_video_3dnr_enc_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->nr_y_enable != 1U) &&
		(params->nr_y_enable != 0U)) {
		VLOG(ERR, "%s Invalid nr y enable flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->nr_y_enable, FALSE, TRUE);
	} else if ((params->nr_cb_enable != 1U) &&
		(params->nr_cb_enable != 0U)) {
		VLOG(ERR, "%s Invalid nr cb enable flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->nr_cb_enable, FALSE, TRUE);
	} else if ((params->nr_cr_enable != 1U) &&
		(params->nr_cr_enable != 0U)) {
		VLOG(ERR, "%s Invalid nr cr enable flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->nr_cr_enable, FALSE, TRUE);
	} else if ((params->nr_est_enable != 1U) &&
		(params->nr_est_enable != 0U)) {
		VLOG(ERR, "%s Invalid nr estimation enable flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->nr_est_enable, FALSE, TRUE);
	} else if (params->nr_intra_weightY > NR_MAX_INTRA_WEIGHT) {
		VLOG(ERR, "%s Invalid nr intra weight y (%u). Should be [%u, %u].\n",
			FILE_TAG, params->nr_intra_weightY,
			NR_MIN_INTRA_WEIGHT, NR_MAX_INTRA_WEIGHT);
	} else if (params->nr_intra_weightCb > NR_MAX_INTRA_WEIGHT) {
		VLOG(ERR, "%s Invalid nr intra weight cb (%u). Should be [%u, %u].\n",
			FILE_TAG, params->nr_intra_weightCb,
			NR_MIN_INTRA_WEIGHT, NR_MAX_INTRA_WEIGHT);
	} else if (params->nr_intra_weightCr > NR_MAX_INTRA_WEIGHT) {
		VLOG(ERR, "%s Invalid nr intra weight cr (%u). Should be [%u, %u].\n",
			FILE_TAG, params->nr_intra_weightCr,
			NR_MIN_INTRA_WEIGHT, NR_MAX_INTRA_WEIGHT);
	} else if (params->nr_inter_weightY > NR_MAX_INTER_WEIGHT) {
		VLOG(ERR, "%s Invalid nr inter weight y (%u). Should be [%u, %u].\n",
			FILE_TAG, params->nr_inter_weightY,
			NR_MIN_INTER_WEIGHT, NR_MAX_INTER_WEIGHT);
	} else if (params->nr_inter_weightCb > NR_MAX_INTER_WEIGHT) {
		VLOG(ERR, "%s Invalid nr inter weight cb (%u). Should be [%u, %u].\n",
			FILE_TAG, params->nr_inter_weightCb,
			NR_MIN_INTER_WEIGHT, NR_MAX_INTER_WEIGHT);
	} else if (params->nr_inter_weightCr > NR_MAX_INTER_WEIGHT) {
		VLOG(ERR, "%s Invalid nr inter weight cr (%u). Should be [%u, %u].\n",
			FILE_TAG, params->nr_inter_weightCr,
			NR_MIN_INTER_WEIGHT, NR_MAX_INTER_WEIGHT);
	} else if (params->nr_noise_sigmaY > NR_MAX_SIGMA) {
		VLOG(ERR, "%s Invalid nr noise sigma y (%u). Should be [%u, %u].\n",
			FILE_TAG, params->nr_noise_sigmaY,
			NR_MIN_SIGMA, NR_MAX_SIGMA);
	} else if (params->nr_noise_sigmaCb > NR_MAX_SIGMA) {
		VLOG(ERR, "%s Invalid nr noise sigma cb (%u). Should be [%u, %u].\n",
			FILE_TAG, params->nr_noise_sigmaCb,
			NR_MIN_SIGMA, NR_MAX_SIGMA);
	} else if (params->nr_noise_sigmaCr > NR_MAX_SIGMA) {
		VLOG(ERR, "%s Invalid nr noise sigma cr (%u). Should be [%u, %u].\n",
			FILE_TAG, params->nr_noise_sigmaCr,
			NR_MIN_SIGMA, NR_MAX_SIGMA);
	} else {
		ret = 0;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_3dnr_params(mc_video_3dnr_enc_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		(void)osal_memset((void *)params, 0x00,
				sizeof(mc_video_3dnr_enc_params_t));
		params->nr_y_enable = (ret == FALSE) ? 0U :
			pCfg.waveCfg.nrYEnable;
		params->nr_cb_enable = (ret == FALSE) ? 0U :
			pCfg.waveCfg.nrCbEnable;
		params->nr_cr_enable = (ret == FALSE) ? 0U :
			pCfg.waveCfg.nrCrEnable;
		params->nr_est_enable = (ret == FALSE) ? 1U :
			pCfg.waveCfg.nrNoiseEstEnable;
		params->nr_intra_weightY = (ret == FALSE) ? NR_DEFAULT_INTRA_WEIGHT :
			pCfg.waveCfg.nrIntraWeightY;
		params->nr_intra_weightCb = (ret == FALSE) ? NR_DEFAULT_INTRA_WEIGHT :
			pCfg.waveCfg.nrIntraWeightCb;
		params->nr_intra_weightCr = (ret == FALSE) ? NR_DEFAULT_INTRA_WEIGHT :
			pCfg.waveCfg.nrIntraWeightCr;
		params->nr_inter_weightY = (ret == FALSE) ? NR_DEFAULT_INTER_WEIGHT :
			pCfg.waveCfg.nrInterWeightY;
		params->nr_inter_weightCb = (ret == FALSE) ? NR_DEFAULT_INTER_WEIGHT :
			pCfg.waveCfg.nrInterWeightCb;
		params->nr_inter_weightCr = (ret == FALSE) ? NR_DEFAULT_INTER_WEIGHT :
			pCfg.waveCfg.nrInterWeightCr;
		params->nr_noise_sigmaY = (ret == FALSE) ? NR_DEFAULT_SIGMA :
			pCfg.waveCfg.nrNoiseSigmaY;
		params->nr_noise_sigmaCb = (ret == FALSE) ? NR_DEFAULT_SIGMA :
			pCfg.waveCfg.nrNoiseSigmaCb;
		params->nr_noise_sigmaCr = (ret == FALSE) ? NR_DEFAULT_SIGMA :
			pCfg.waveCfg.nrNoiseSigmaCr;
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_set_dynamic_3dnr_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		const mc_video_3dnr_enc_params_t *params)
{
	mc_video_3dnr_enc_params_t *preParams;
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	preParams = &encConfig->noise_rd;
	if ((preParams->nr_y_enable != params->nr_y_enable) ||
		(preParams->nr_cb_enable != params->nr_cb_enable) ||
		(preParams->nr_cr_enable != params->nr_cr_enable) ||
		(preParams->nr_est_enable != params->nr_est_enable) ||
		(preParams->nr_intra_weightY != params->nr_intra_weightY) ||
		(preParams->nr_intra_weightCb != params->nr_intra_weightCb) ||
		(preParams->nr_intra_weightCr != params->nr_intra_weightCr) ||
		(preParams->nr_intra_weightY != params->nr_intra_weightY) ||
		(preParams->nr_intra_weightCb != params->nr_intra_weightCb) ||
		(preParams->nr_intra_weightCr != params->nr_intra_weightCr) ||
		(preParams->nr_noise_sigmaY != params->nr_noise_sigmaY) ||
		(preParams->nr_noise_sigmaCb != params->nr_noise_sigmaCb) ||
		(preParams->nr_noise_sigmaCr != params->nr_noise_sigmaCr)) {
		dynamicParams->nrYEnable = params->nr_y_enable;
		dynamicParams->nrCbEnable = params->nr_cb_enable;
		dynamicParams->nrCrEnable = params->nr_cr_enable;
		dynamicParams->nrNoiseEstEnable = params->nr_est_enable;
		dynamicParams->nrIntraWeightY = params->nr_intra_weightY;
		dynamicParams->nrIntraWeightCb = params->nr_intra_weightCb;
		dynamicParams->nrIntraWeightCr = params->nr_intra_weightCr;
		dynamicParams->nrInterWeightY = params->nr_intra_weightY;
		dynamicParams->nrInterWeightCb = params->nr_intra_weightCb;
		dynamicParams->nrInterWeightCr = params->nr_intra_weightCr;
		dynamicParams->nrNoiseSigmaY = params->nr_noise_sigmaY;
		dynamicParams->nrNoiseSigmaCb = params->nr_noise_sigmaCb;
		dynamicParams->nrNoiseSigmaCr = params->nr_noise_sigmaCr;
		if (encConfig->productId == PRODUCT_ID_420) {
			dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
			dynamicParams->enable_option |= (Uint32)ENC_NR_PARAM_CHANGE;
			dynamicParams->enable_option |= (Uint32)ENC_NR_WEIGHT_CHANGE;
		} else {
			dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_NR;
		}
		encConfig->noise_rd = *params;
		encConfig->dynamicParamChanged = TRUE;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_smartBG_params(const mc_video_smart_bg_enc_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->bg_detect_enable != 1U) &&
		(params->bg_detect_enable != 0U)) {
		VLOG(ERR, "%s Invalid bg detect enable flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->bg_detect_enable, FALSE, TRUE);
	} else if (params->bg_detect_enable == 0U) {
		ret = 0;
	} else if ((params->bg_threshold_diff < BG_THRESHOLD_MIN_DIFF) ||
		(params->bg_threshold_diff > BG_THRESHOLD_MAX_DIFF)) {
		VLOG(ERR, "%s Invalid smart bg threshold difference(%d). Should be [%d, %d].\n",
			FILE_TAG, params->bg_threshold_diff,
			BG_THRESHOLD_MIN_DIFF, BG_THRESHOLD_MAX_DIFF);
	} else if ((params->bg_threshold_mean_diff < BG_THRESHOLD_MIN_DIFF) ||
		(params->bg_threshold_mean_diff > BG_THRESHOLD_MAX_DIFF)) {
		VLOG(ERR, "%s Invalid smart bg threshold mean difference(%d). Should be [%d, %d].\n",
			FILE_TAG, params->bg_threshold_mean_diff,
			BG_THRESHOLD_MIN_DIFF, BG_THRESHOLD_MAX_DIFF);
	} else if ((params->bg_lambda_qp < BG_LAMBDA_MIN_QP) ||
		(params->bg_lambda_qp > BG_LAMBDA_MAX_QP)) {
		VLOG(ERR, "%s Invalid smart bg lambda QP(%d). Should be [%d, %d].\n",
			FILE_TAG, params->bg_lambda_qp,
			BG_LAMBDA_MIN_QP, BG_LAMBDA_MAX_QP);
	} else if ((params->bg_delta_qp < BG_DELTA_MIN_QP) ||
		(params->bg_delta_qp > BG_DELTA_MAX_QP)) {
		VLOG(ERR, "%s Invalid smart bg delta QP(%d). Should be [%d, %d].\n",
			FILE_TAG, params->bg_delta_qp,
			BG_DELTA_MIN_QP, BG_DELTA_MAX_QP);
	} else if ((params->s2fme_disable != 1U) &&
		(params->s2fme_disable != 0U)) {
		VLOG(ERR, "%s Invalid s2fme disable flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->s2fme_disable, FALSE, TRUE);
	} else {
		ret = 0;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_smartBG_params(mc_video_smart_bg_enc_params_t * params)
{
	hb_bool ret = TRUE;
	if (params != NULL) {
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		(void)osal_memset((void *)params, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
		params->bg_detect_enable = (ret == FALSE) ? 0U : pCfg.waveCfg.bgDetectEnable;
		params->bg_delta_qp = (ret == FALSE) ? 3 : pCfg.waveCfg.bgDeltaQp;
		params->bg_lambda_qp = (ret == FALSE) ? 32 : (int32_t)pCfg.waveCfg.bgLambdaQp;
		params->bg_threshold_diff = (ret == FALSE) ? 8 : (int32_t)pCfg.waveCfg.bgThrDiff;
		params->bg_threshold_mean_diff = (ret == FALSE) ? 1 : (int32_t)pCfg.waveCfg.bgThrMeanDiff;
		params->s2fme_disable = (ret == FALSE) ? 0U : (uint32_t)pCfg.waveCfg.s2fmeDisable;
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_set_dynamic_smartBG_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		const mc_video_smart_bg_enc_params_t *params)
{
	mc_video_smart_bg_enc_params_t *preParams;
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (encConfig->smart_bg.bg_detect_enable != params->bg_detect_enable) {
		VLOG(ERR, "%s <%s:%d> unchangable parameters bg_detect_enable %d=>%d\n",
			FILE_TAG, __FUNCTION__, __LINE__, encConfig->smart_bg.bg_detect_enable,
			params->bg_detect_enable);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	preParams = &encConfig->smart_bg;
	if ((preParams->bg_threshold_diff != params->bg_threshold_diff) ||
		(preParams->bg_threshold_mean_diff != params->bg_threshold_mean_diff) ||
		(preParams->bg_lambda_qp != params->bg_lambda_qp) ||
		(preParams->bg_delta_qp != params->bg_delta_qp) ||
		(preParams->s2fme_disable != params->s2fme_disable)) {
		dynamicParams->bgThrDiff = (uint32_t)params->bg_threshold_diff;
		dynamicParams->bgThrMeanDiff = (uint32_t)params->bg_threshold_mean_diff;
		dynamicParams->bgLambdaQp = (uint32_t)params->bg_lambda_qp;
		dynamicParams->bgDeltaQp = params->bg_delta_qp;
		dynamicParams->s2fmeDisable = (int32_t)params->s2fme_disable;
		dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_CUSTOM_MD;
		encConfig->smart_bg.bg_threshold_diff = params->bg_threshold_diff;
		encConfig->smart_bg.bg_threshold_mean_diff = params->bg_threshold_mean_diff;
		encConfig->smart_bg.bg_lambda_qp = params->bg_lambda_qp;
		encConfig->smart_bg.bg_delta_qp = params->bg_delta_qp;
		encConfig->smart_bg.s2fme_disable = params->s2fme_disable;
		encConfig->dynamicParamChanged = TRUE;
	}

	return ret;
}

Int32 mc_video_check_monochroma_params(const mc_video_monochroma_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->monochroma_enable != 1U) &&
		(params->monochroma_enable != 0U)) {
		VLOG(ERR, "%s Invalid monochroma enable flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->monochroma_enable, FALSE, TRUE);
	} else {
		ret = 0;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_monochroma_params(mc_video_monochroma_params_t * params)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_AVC) == 0) {
			ret = FALSE;
		}
		(void)osal_memset((void *)params, 0x00, sizeof(mc_video_monochroma_params_t));
		params->monochroma_enable = (ret == FALSE) ? 0U :
			pCfg.waveCfg.monochromeEnable;
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_predUnit_params(const mc_video_pred_unit_params_t * params,
		media_codec_id_t id)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	switch (id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		if ((params->h264_intra_pred.constrained_intra_pred_flag != 1U) &&
			(params->h264_intra_pred.constrained_intra_pred_flag != 0U)) {
			VLOG(ERR, "%s Invalid h264 constrained intra perdict flag(%u). Should be %u or %u.\n",
				FILE_TAG, params->h264_intra_pred.constrained_intra_pred_flag, FALSE, TRUE);
		} else {
			ret = 0;
		}
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		if ((params->h265_pred_unit.intra_nxn_enable != 1U) &&
			(params->h265_pred_unit.intra_nxn_enable != 0U)) {
			VLOG(ERR, "%s Invalid h265 intra_nxn_enable flag(%u). Should be %u or %u.\n",
				FILE_TAG, params->h265_pred_unit.intra_nxn_enable,
				FALSE, TRUE);
		} else if ((params->h265_pred_unit.constrained_intra_pred_flag != 1U) &&
			(params->h265_pred_unit.constrained_intra_pred_flag != 0U)) {
			VLOG(ERR, "%s Invalid h265 constrained intra perdict flag(%u). Should be %u or %u.\n",
				FILE_TAG, params->h265_pred_unit.constrained_intra_pred_flag, FALSE, TRUE);
		} else if ((params->h265_pred_unit.strong_intra_smoothing_enabled_flag != 1U) &&
			(params->h265_pred_unit.strong_intra_smoothing_enabled_flag != 0U)) {
			VLOG(ERR, "%s Invalid h265 strong_intra_smoothing_enabled_flag flag(%u). Should be %u or %u.\n",
				FILE_TAG, params->h265_pred_unit.strong_intra_smoothing_enabled_flag,
				FALSE, TRUE);
		} else if (params->h265_pred_unit.max_num_merge > PRED_UNIT_MAX_NUM_MERGE) {
			VLOG(ERR, "%s Invalid h265 max number merger(%u). Should be [%u, %u].\n",
				FILE_TAG, params->h265_pred_unit.max_num_merge,
				0, PRED_UNIT_MAX_NUM_MERGE);
		} else {
			ret = 0;
		}
		break;
	default:
		VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
			FILE_TAG, __FUNCTION__, __LINE__, id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_predUnit_params(mc_video_pred_unit_params_t * params,
		media_codec_id_t id)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		(void)osal_memset((void *)params, 0x00, sizeof(mc_video_pred_unit_params_t));
		switch (id) {
		case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H264_HW1:
		case MEDIA_CODEC_ID_H264_HW2:
#endif
			params->h264_intra_pred.constrained_intra_pred_flag =
				(ret == FALSE) ? 0U :
				(uint32_t)pCfg.waveCfg.constIntraPredFlag;
			break;
		case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H265_HW1:
		case MEDIA_CODEC_ID_H265_HW2:
#endif
			params->h265_pred_unit.intra_nxn_enable =
				(ret == FALSE) ? 1U :
				(uint32_t)pCfg.waveCfg.intraNxNEnable;
			params->h265_pred_unit.constrained_intra_pred_flag =
				(ret == FALSE) ? 0U :
				(uint32_t)pCfg.waveCfg.constIntraPredFlag;
			params->h265_pred_unit.strong_intra_smoothing_enabled_flag =
				(ret == FALSE) ? 0U :
				pCfg.waveCfg.strongIntraSmoothEnable;
			// TODO confirm this
			params->h265_pred_unit.max_num_merge =
				(ret == FALSE) ? 0U :
				(uint32_t)pCfg.waveCfg.maxNumMerge;
			break;
		default:
			VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
				FILE_TAG, __FUNCTION__, __LINE__, id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
			break;
		}
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_set_dynamic_predUnit_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		const mc_video_pred_unit_params_t * params)
{
	mc_h264_intra_pred_params_t *h264_intra_pred;
	mc_h265_pred_unit_params_t *h265_pred_unit;
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	switch (encConfig->id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		h264_intra_pred = &encConfig->pred_unit.h264_intra_pred;
		if (h264_intra_pred->constrained_intra_pred_flag != params->h264_intra_pred.constrained_intra_pred_flag) {
			dynamicParams->constIntraPredFlag = (int32_t)
				params->h264_intra_pred.constrained_intra_pred_flag;
			dynamicParams->weightPredEnable = 0;	// TODO update this
			dynamicParams->disableDeblk =
				(encConfig->deblk_filter.h264_deblk.disable_deblocking_filter_idc ==
				DEBLK_FILTER_DISABLE_IDC1) ? 1 : 0;
			dynamicParams->betaOffsetDiv2 =
				encConfig->deblk_filter.h264_deblk.slice_beta_offset_div2;
			dynamicParams->tcOffsetDiv2 =
				encConfig->deblk_filter.h264_deblk.slice_alpha_c0_offset_div2;
			dynamicParams->lfCrossSliceBoundaryEnable =
				(encConfig->deblk_filter.h264_deblk.disable_deblocking_filter_idc ==
				DEBLK_FILTER_DISABLE_IDC1) ? 1 : 0;
			dynamicParams->chromaCbQpOffset =
				encConfig->transform_params.h264_transform.chroma_cb_qp_offset;
			dynamicParams->chromaCrQpOffset =
				encConfig->transform_params.h264_transform.chroma_cr_qp_offset;
			dynamicParams->transform8x8Enable =(int32_t)
				encConfig->transform_params.h264_transform.transform_8x8_enable;
			dynamicParams->entropyCodingMode =(int32_t)
				encConfig->entropy_params.entropy_coding_mode;
			dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_PPS;
			encConfig->dynamicParamChanged = TRUE;
			encConfig->pred_unit.h264_intra_pred = params->h264_intra_pred;
		}
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		h265_pred_unit = &encConfig->pred_unit.h265_pred_unit;
		if (h265_pred_unit->constrained_intra_pred_flag !=
			params->h265_pred_unit.constrained_intra_pred_flag) {
			dynamicParams->constIntraPredFlag = (int32_t)
				params->h265_pred_unit.constrained_intra_pred_flag;
			if (encConfig->productId == PRODUCT_ID_420) {
				dynamicParams->losslessEnable = (int32_t)
					encConfig->codec_ctx.video_enc_params.h265_enc_config.lossless_mode;
				dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
				dynamicParams->enable_option |= (Uint32)ENC_PIC_PARAM_CHANGE;
			} else {
				// TODO(lei.zhu) update this
				dynamicParams->weightPredEnable = 0;
				dynamicParams->disableDeblk =
					(int32_t)encConfig->deblk_filter.h265_deblk.slice_deblocking_filter_disabled_flag;
				dynamicParams->betaOffsetDiv2 =
					encConfig->deblk_filter.h265_deblk.slice_beta_offset_div2;
				dynamicParams->tcOffsetDiv2 =
					encConfig->deblk_filter.h265_deblk.slice_tc_offset_div2;
				dynamicParams->lfCrossSliceBoundaryEnable =
					(int32_t)encConfig->deblk_filter.h265_deblk.slice_loop_filter_across_slices_enabled_flag;
				dynamicParams->chromaCbQpOffset =
					encConfig->transform_params.h265_transform.chroma_cb_qp_offset;
				dynamicParams->chromaCrQpOffset =
					encConfig->transform_params.h265_transform.chroma_cr_qp_offset;
				dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_PPS;
			}
			h265_pred_unit->constrained_intra_pred_flag =
				params->h265_pred_unit.constrained_intra_pred_flag;
			encConfig->dynamicParamChanged = TRUE;
		}

		if ((h265_pred_unit->intra_nxn_enable != params->h265_pred_unit.intra_nxn_enable) ||
			(h265_pred_unit->max_num_merge != params->h265_pred_unit.max_num_merge)) {
			dynamicParams->intraNxNEnable = (int32_t)params->h265_pred_unit.intra_nxn_enable;
			dynamicParams->maxNumMerge = (int32_t)params->h265_pred_unit.max_num_merge;
			if (encConfig->productId == PRODUCT_ID_420) {
				dynamicParams->useRecommendEncParam = encConfig->encode_mode;
				dynamicParams->scalingListEnable = (int32_t)
					encConfig->transform_params.h265_transform.user_scaling_list_enable;
				dynamicParams->tmvpEnable = (int32_t)
					encConfig->codec_ctx.video_enc_params.h265_enc_config.tmvp_enable;
				dynamicParams->wppEnable = (int32_t)
					encConfig->codec_ctx.video_enc_params.h265_enc_config.wpp_enable;
				// TODO(lei.zhu) Fix the dynamic*
				dynamicParams->dynamicMerge8x8Enable = 1;
				dynamicParams->dynamicMerge16x16Enable = 1;
				dynamicParams->dynamicMerge32x32Enable = 1;
				dynamicParams->betaOffsetDiv2 =
					encConfig->deblk_filter.h265_deblk.slice_beta_offset_div2;
				dynamicParams->tcOffsetDiv2 =
					encConfig->deblk_filter.h265_deblk.slice_tc_offset_div2;
				dynamicParams->lfCrossSliceBoundaryEnable = (int32_t)
					encConfig->deblk_filter.h265_deblk.slice_loop_filter_across_slices_enabled_flag;
				dynamicParams->skipIntraTrans = (int32_t)
					encConfig->codec_ctx.video_enc_params.h265_enc_config.transform_skip_enabled_flag;
				dynamicParams->saoEnable = (int32_t)
					encConfig->sao_params.sample_adaptive_offset_enabled_flag;
				// TODO(lei.zhu) Fix the intraInInterSliceEnable
				dynamicParams->intraInInterSliceEnable = 1;
				dynamicParams->changeParaMode = (int32_t)OPT_COMMON;
				dynamicParams->enable_option |= (Uint32)ENC_PARAM_CHANGE;
			} else {
				// TODO(lei.zhu) update this
				dynamicParams->coefClearDisable = 0;
				// TODO(lei.zhu) update this
				dynamicParams->customLambdaEnable = 0;
				// TODO(lei.zhu) update this
				dynamicParams->rdoSkip = 0;
				dynamicParams->lambdaScalingEnable = 1;
				dynamicParams->customMDEnable = (int32_t)
					encConfig->mode_decision.mode_decision_enable;
				dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_RDO;
			}
			encConfig->dynamicParamChanged = TRUE;
			h265_pred_unit->intra_nxn_enable =
				params->h265_pred_unit.intra_nxn_enable;
			h265_pred_unit->max_num_merge =
				params->h265_pred_unit.max_num_merge;
				encConfig->dynamicParamChanged = TRUE;
		}
		break;
	default:
		VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
			FILE_TAG, __FUNCTION__, __LINE__, encConfig->id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_transform_params(const mc_video_transform_params_t * params,
		media_codec_id_t id, hb_s32 product_id)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	switch (id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		if ((params->h264_transform.transform_8x8_enable != 1U) &&
			(params->h264_transform.transform_8x8_enable != 0U)) {
			VLOG(ERR, "%s Invalid h264 transform_8x8_enable flag(%u). Should be %u or %u.\n",
				FILE_TAG, params->h264_transform.transform_8x8_enable, FALSE, TRUE);
		} else if ((params->h264_transform.chroma_cb_qp_offset < TRANS_CHROMA_MIN_QP_OFFSET) ||
			(params->h264_transform.chroma_cb_qp_offset > TRANS_CHROMA_MAX_QP_OFFSET)) {
			VLOG(ERR, "%s Invalid h264 transform chroma cb qp offset(%d). Should be [%d, %d].\n",
				FILE_TAG, params->h264_transform.chroma_cb_qp_offset,
				TRANS_CHROMA_MIN_QP_OFFSET, TRANS_CHROMA_MAX_QP_OFFSET);
		} else if ((params->h264_transform.chroma_cr_qp_offset < TRANS_CHROMA_MIN_QP_OFFSET) ||
			(params->h264_transform.chroma_cr_qp_offset > TRANS_CHROMA_MAX_QP_OFFSET)) {
			VLOG(ERR, "%s Invalid h264 transform chroma cr qp offset(%d). Should be [%d, %d].\n",
				FILE_TAG, params->h264_transform.chroma_cr_qp_offset,
				TRANS_CHROMA_MIN_QP_OFFSET, TRANS_CHROMA_MAX_QP_OFFSET);
		} else if ((params->h264_transform.user_scaling_list_enable != TRANS_SCALING_LIST_MODE_OFF) &&
			(params->h264_transform.user_scaling_list_enable != TRANS_SCALING_LIST_MODE_USER)) {
			VLOG(ERR, "%s Invalid h264 user_scaling_list_enable flag(%u). "
				"Should be [%u, %u].\n",
				FILE_TAG, params->h264_transform.user_scaling_list_enable,
				TRANS_SCALING_LIST_MODE_OFF, TRANS_SCALING_LIST_MODE_USER);
			// TODO check the scaling list value?
		} else {
			ret = 0;
		}
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		if ((product_id == (int32_t)PRODUCT_ID_420) &&
			((params->h265_transform.chroma_cb_qp_offset != TRANS_CHROMA_CB_DEFAULT_QP_OFFSET) ||
			(params->h265_transform.chroma_cr_qp_offset != TRANS_CHROMA_CR_DEFAULT_QP_OFFSET))) {
			VLOG(ERR, "%s Invalid chroma_cb_qp_offset(%d) or chroma_cr_qp_offset(%d). "
				"Should be %d or %d.\n",
				FILE_TAG, params->h265_transform.chroma_cb_qp_offset,
				params->h265_transform.chroma_cr_qp_offset,
				TRANS_CHROMA_CB_DEFAULT_QP_OFFSET, TRANS_CHROMA_CR_DEFAULT_QP_OFFSET);
		} else if ((params->h265_transform.chroma_cb_qp_offset < TRANS_CHROMA_MIN_QP_OFFSET) ||
			(params->h265_transform.chroma_cb_qp_offset > TRANS_CHROMA_MAX_QP_OFFSET)) {
			VLOG(ERR, "%s Invalid h265 transform chroma cb qp offset(%d). Should be [%d, %d].\n",
				FILE_TAG, params->h265_transform.chroma_cb_qp_offset,
				TRANS_CHROMA_MIN_QP_OFFSET, TRANS_CHROMA_MAX_QP_OFFSET);
		} else if ((params->h265_transform.chroma_cr_qp_offset < TRANS_CHROMA_MIN_QP_OFFSET) ||
			(params->h265_transform.chroma_cr_qp_offset > TRANS_CHROMA_MAX_QP_OFFSET)) {
			VLOG(ERR, "%s Invalid h265 transform chroma cr qp offset(%d). Should be [%d, %d].\n",
				FILE_TAG, params->h265_transform.chroma_cr_qp_offset,
				TRANS_CHROMA_MIN_QP_OFFSET, TRANS_CHROMA_MAX_QP_OFFSET);
		} else if ((params->h265_transform.user_scaling_list_enable != TRANS_SCALING_LIST_MODE_OFF) &&
			(params->h265_transform.user_scaling_list_enable != TRANS_SCALING_LIST_MODE_USER)) {
			VLOG(ERR, "%s Invalid h265 user_scaling_list_enable flag(%u). "
				"Should be [%u, %u].\n",
				FILE_TAG, params->h265_transform.user_scaling_list_enable,
				TRANS_SCALING_LIST_MODE_OFF, TRANS_SCALING_LIST_MODE_USER);
			// TODO check the scaling list value?
		} else {
			ret = 0;
		}
		break;
	default:
		VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
			FILE_TAG, __FUNCTION__, __LINE__, id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_transform_params(mc_video_transform_params_t * params,
		media_codec_id_t id)
{
	if (params != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		(void)osal_memset((void *)params, 0x00, sizeof(mc_video_transform_params_t));
		switch (id) {
		case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H264_HW1:
		case MEDIA_CODEC_ID_H264_HW2:
#endif
			params->h264_transform.transform_8x8_enable =
				(ret == FALSE) ? 0U : (uint32_t)pCfg.waveCfg.transform8x8;
			params->h264_transform.chroma_cb_qp_offset =
				(ret == FALSE) ? TRANS_CHROMA_CB_DEFAULT_QP_OFFSET :
				pCfg.waveCfg.chromaCbQpOffset;
			params->h264_transform.chroma_cr_qp_offset =
				(ret == FALSE) ? TRANS_CHROMA_CR_DEFAULT_QP_OFFSET :
				pCfg.waveCfg.chromaCrQpOffset;
			params->h264_transform.user_scaling_list_enable = 0;
			break;
		case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case MEDIA_CODEC_ID_H265_HW1:
		case MEDIA_CODEC_ID_H265_HW2:
#endif
			params->h265_transform.chroma_cb_qp_offset =
				(ret == FALSE) ? TRANS_CHROMA_CB_DEFAULT_QP_OFFSET :
				pCfg.waveCfg.chromaCbQpOffset;
			params->h265_transform.chroma_cr_qp_offset =
				(ret == FALSE) ? TRANS_CHROMA_CR_DEFAULT_QP_OFFSET :
				pCfg.waveCfg.chromaCrQpOffset;
			params->h265_transform.user_scaling_list_enable = 0;
			break;
		default:
			VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
				FILE_TAG, __FUNCTION__, __LINE__, id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
			break;
		}
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_set_dynamic_transform_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		mc_video_transform_params_t *params)
{
	mc_h264_transform_params_t *h264_transform;
	mc_h265_transform_params_t *h265_transform;
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	switch (encConfig->id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		h264_transform = &params->h264_transform;
		if ((h264_transform->chroma_cb_qp_offset != encConfig->transform_params.h264_transform.chroma_cb_qp_offset) ||
			(h264_transform->chroma_cr_qp_offset != encConfig->transform_params.h264_transform.chroma_cr_qp_offset) ||
			(h264_transform->transform_8x8_enable != encConfig->transform_params.h264_transform.transform_8x8_enable)) {
			dynamicParams->chromaCbQpOffset =
				params->h264_transform.chroma_cb_qp_offset;
			dynamicParams->chromaCrQpOffset =
				params->h264_transform.chroma_cr_qp_offset;
			dynamicParams->transform8x8Enable =
				(int32_t)params->h264_transform.transform_8x8_enable;
			dynamicParams->constIntraPredFlag =
				(int32_t)encConfig->pred_unit.h265_pred_unit.constrained_intra_pred_flag;
			dynamicParams->weightPredEnable = 0;	// TODO update this
			dynamicParams->disableDeblk =
				(encConfig->deblk_filter.h264_deblk.disable_deblocking_filter_idc ==
				DEBLK_FILTER_DISABLE_IDC1) ? 1 : 0;
			dynamicParams->betaOffsetDiv2 =
				encConfig->deblk_filter.h264_deblk.slice_beta_offset_div2;
			dynamicParams->tcOffsetDiv2 =
				encConfig->deblk_filter.h264_deblk.slice_alpha_c0_offset_div2;
			dynamicParams->lfCrossSliceBoundaryEnable =
				(encConfig->deblk_filter.h264_deblk.disable_deblocking_filter_idc ==
				DEBLK_FILTER_DISABLE_IDC1) ? 1 : 0;
			dynamicParams->entropyCodingMode =
				(int32_t)encConfig->entropy_params.entropy_coding_mode;
			dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_PPS;
			encConfig->transform_params.h264_transform.chroma_cb_qp_offset =
				dynamicParams->chromaCbQpOffset;
			encConfig->transform_params.h264_transform.chroma_cr_qp_offset =
				dynamicParams->chromaCrQpOffset;
			encConfig->transform_params.h264_transform.transform_8x8_enable =
				(uint32_t)dynamicParams->transform8x8Enable;
			encConfig->dynamicParamChanged = TRUE;
		}
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		h265_transform = &params->h265_transform;
		if ((h265_transform->chroma_cb_qp_offset != encConfig->transform_params.h265_transform.chroma_cb_qp_offset) ||
			(h265_transform->chroma_cr_qp_offset != encConfig->transform_params.h265_transform.chroma_cr_qp_offset)) {
			if (encConfig->productId != PRODUCT_ID_420) {
				dynamicParams->chromaCbQpOffset =
					params->h265_transform.chroma_cb_qp_offset;
				dynamicParams->chromaCrQpOffset =
					params->h265_transform.chroma_cr_qp_offset;
				dynamicParams->constIntraPredFlag =
					(int32_t)encConfig->pred_unit.h265_pred_unit.constrained_intra_pred_flag;
				// TODO(lei.zhu) update this
				dynamicParams->weightPredEnable = 0;
				dynamicParams->disableDeblk =
					(int32_t)encConfig->deblk_filter.h265_deblk.slice_deblocking_filter_disabled_flag;
				dynamicParams->betaOffsetDiv2 =
					encConfig->deblk_filter.h265_deblk.slice_beta_offset_div2;
				dynamicParams->tcOffsetDiv2 =
					encConfig->deblk_filter.h265_deblk.slice_tc_offset_div2;
				dynamicParams->lfCrossSliceBoundaryEnable =
					(int32_t)encConfig->deblk_filter.h265_deblk.slice_loop_filter_across_slices_enabled_flag;
				dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_PPS;

				encConfig->transform_params.h265_transform.chroma_cb_qp_offset =
					dynamicParams->chromaCbQpOffset;
				encConfig->transform_params.h265_transform.chroma_cr_qp_offset =
					dynamicParams->chromaCrQpOffset;
				encConfig->dynamicParamChanged = TRUE;
			}
		}
		break;
	default:
		VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
			FILE_TAG, __FUNCTION__, __LINE__, encConfig->id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

// User should make the rc params valid
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_get_roi_mode(const mc_rate_control_params_t *
					 params, hb_u32 *roi_mode, ProductId product_id)
{
	hb_s32 ret = 0;

	if ((params == NULL) || (roi_mode == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid params %p or roi_mode %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, params, roi_mode);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	*roi_mode = ROI_CTU_DISABE_MODE;
	switch (params->mode) {
	case MC_AV_RC_MODE_H264CBR:
		if (params->h264_cbr_params.qp_map_enable != FALSE) {
			*roi_mode = ROI_CTU_ROI_QP_MODE;
		}
		break;
	case MC_AV_RC_MODE_H264VBR:
		if (params->h264_vbr_params.qp_map_enable != FALSE) {
			*roi_mode = ROI_CTU_ROI_QP_MODE;
		}
		break;
	case MC_AV_RC_MODE_H264AVBR:
		if (params->h264_avbr_params.qp_map_enable != FALSE) {
			*roi_mode = ROI_CTU_ROI_QP_MODE;
		}
		break;
	case MC_AV_RC_MODE_H264FIXQP:
		break;
	case MC_AV_RC_MODE_H264QPMAP:
		*roi_mode = ROI_CTU_ROI_QP_MODE;
		break;
	case MC_AV_RC_MODE_H265CBR:
		if (params->h265_cbr_params.qp_map_enable != FALSE) {
			if (product_id == PRODUCT_ID_420) {
				*roi_mode = ROI_CTU_ROI_MODE;
			} else {
				*roi_mode = ROI_CTU_ROI_QP_MODE;
			}
		}
		break;
	case MC_AV_RC_MODE_H265VBR:
		if (params->h265_vbr_params.qp_map_enable) {
			*roi_mode = ROI_CTU_ROI_QP_MODE;
		}
		break;
	case MC_AV_RC_MODE_H265AVBR:
		if (params->h265_avbr_params.qp_map_enable != FALSE) {
			if (product_id == PRODUCT_ID_420) {
				*roi_mode = ROI_CTU_ROI_MODE;
			} else {
				*roi_mode = ROI_CTU_ROI_QP_MODE;
			}
		}
		break;
	case MC_AV_RC_MODE_H265FIXQP:
		break;
	case MC_AV_RC_MODE_H265QPMAP:
		*roi_mode = ROI_CTU_ROI_QP_MODE;
		break;
	default:
		VLOG(ERR, "%s <%s:%d> Invalid rate control mode(%d). Should be (%d, %d).\n",
			FILE_TAG, __FUNCTION__, __LINE__, params->mode,
			MC_AV_RC_MODE_NONE, MC_AV_RC_MODE_TOTAL);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_roi_params(const mc_video_roi_params_t * params,
		media_codec_id_t id, hb_s32 width, hb_s32 height)
{
	hb_s32 ret = 0;
	hb_u32 array_count, i;
	hb_s32 product_id;
	hb_u8 max_val, min_val;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	product_id = VPU_GetProductId(mc_video_get_core_idx(id));
	switch (id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		array_count =
			(VPU_ALIGN16((hb_u32)width) >> ALIGN_16_BIT_SHIFT)*(VPU_ALIGN16((hb_u32)height) >> ALIGN_16_BIT_SHIFT);
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		if (product_id == (int32_t)PRODUCT_ID_420) {
			array_count =
				(VPU_ALIGN64((hb_u32)width) >> ALIGN_64_BIT_SHIFT)*(VPU_ALIGN64((hb_u32)height) >> ALIGN_64_BIT_SHIFT);
		} else {
			array_count =
				(VPU_ALIGN64((hb_u32)width) >> ALIGN_32_BIT_SHIFT)*(VPU_ALIGN64((hb_u32)height) >> ALIGN_32_BIT_SHIFT);
		}
		break;
	default:
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	if (ret == 0) {
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		if ((params->roi_enable != 1U) &&
			(params->roi_enable != 0U)) {
			VLOG(ERR, "%s Invalid roi_enable flag(%u). Should be %u or %u.\n",
				FILE_TAG, params->roi_enable, FALSE, TRUE);
		} else if (params->roi_enable == 0U) {
			ret = 0;
		} else if (params->roi_map_array == NULL) {
			VLOG(ERR, "%s Invalid roi map array(%p). Should not be NULL.\n",
				FILE_TAG, params->roi_map_array);
		} else if ((params->roi_map_array_count == 0U) ||
			(array_count != params->roi_map_array_count)) {
			VLOG(ERR, "%s Invalid roi map array count(%d). Should be %u.\n",
				FILE_TAG, params->roi_map_array_count, array_count);
		} else {
			min_val = ROI_CTU_MIN_QP;
			max_val = ROI_CTU_MAX_QP;
			for (i = 0; i < params->roi_map_array_count; i++) {
				if ((params->roi_map_array[i] > max_val) ||
					(params->roi_map_array[i] < min_val)) {
					VLOG(ERR, "%s Invalid roi value(%d=%d). Should be [%u, %u].\n",
						FILE_TAG, i, params->roi_map_array[i],
						min_val,  max_val);
					break;
				}
			}
			if (i == params->roi_map_array_count) {
				ret = 0;
			}
		}
	}

	return ret;
}

/* code review E1: No need to return value */
void mc_video_get_default_roi_params(mc_video_roi_params_t * params)
{
	if (params != NULL) {
		(void)osal_memset((void *)params, 0x00, sizeof(mc_video_roi_params_t));
		params->roi_enable = 0;
	}
}

Int32 mc_video_set_dynamic_roi_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		const mc_video_roi_params_t * params)
{
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	encConfig->roi_params = *params;
	encConfig->paramChanged = TRUE;
	if (encConfig->debugLevel >= DEBUG_LEVEL1) {
		VLOG(INFO, "%s%02d Change roi Information: \n", FILE_TAG, encConfig->codec_ctx.instance_index);
	}

	return ret;
}

Int32 mc_video_check_roi_avgQP_params(const hb_u32 * params,
		ProductId product_id)
{
	hb_s32 ret = 0;
	hb_u32 min_val, max_val;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	min_val = GOP_MIN_PIC_QP;
	max_val = GOP_MAX_PIC_QP;
	if ((*params < min_val) || (*params > max_val)) {
		VLOG(ERR, "%s Invalid custom roi avg qp/level(%u). Should be [%u, %u].\n",
			FILE_TAG, *params, min_val, max_val);
	} else {
		ret = 0;
	}

	return ret;
}

/* code review E1: No need to return value */
void mc_video_get_default_roi_avgQP_params(hb_u32 * params)
{
	if (params != NULL) {
		*params = ROI_DEFAULT_AVG_QP;
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_set_dynamic_roi_avgQP_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		const hb_u32 * params)
{
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (encConfig->roi_avg_qp != *params) {
		encConfig->roi_avg_qp = *params;
		encConfig->paramChanged = TRUE;
		if (encConfig->debugLevel >= DEBUG_LEVEL1) {
			VLOG(INFO, "%s%02d Change roi average qp Information: roi_avg_qp=%d\n",
				FILE_TAG, encConfig->codec_ctx.instance_index,
				encConfig->roi_avg_qp);
		}
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_roi_params_ex(const mc_video_roi_params_ex_t * params,
		media_codec_id_t id, hb_s32 width, hb_s32 height)
{
	hb_s32 ret = 0;
	hb_u32 max_ctu_width, max_ctu_height;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	switch (id) {
	case MEDIA_CODEC_ID_H264:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
#endif
		max_ctu_width = VPU_ALIGN16((hb_u32)width) >> ALIGN_16_BIT_SHIFT;
		max_ctu_height = VPU_ALIGN16((hb_u32)height) >> ALIGN_16_BIT_SHIFT;
		break;
	case MEDIA_CODEC_ID_H265:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
#endif
		max_ctu_width = VPU_ALIGN64((hb_u32)width) >> ALIGN_64_BIT_SHIFT;
		max_ctu_height = VPU_ALIGN64((hb_u32)height) >> ALIGN_64_BIT_SHIFT;
		break;
	default:
		VLOG(ERR, "%s <%s:%d> Invalid codec id %d. Should be [%d, %d]!\n",
			FILE_TAG, __FUNCTION__, __LINE__, id, MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	if (ret != 0) {
		return ret;
	}
	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->roi_mode != ROI_CTU_DISABE_MODE) &&
		(params->roi_mode != ROI_CTU_ROI_MODE) &&
		(params->roi_mode != ROI_CTU_ROI_QP_MODE)) {
		VLOG(ERR, "%s Invalid roi_mode(%u). Should be [%u, %u].\n",
			FILE_TAG, params->roi_mode, ROI_CTU_DISABE_MODE, ROI_CTU_ROI_QP_MODE);
	} else if (params->roi_idx >= MAX_ROI_NUMBER) {
		VLOG(ERR, "%s Invalid roi_idx(%u). Should be [%u, %u).\n",
			FILE_TAG, params->roi_idx, 0, MAX_ROI_NUMBER);
	} else if ((params->roi_enable != 1U) &&
		(params->roi_enable != 0U)) {
		VLOG(ERR, "%s Invalid roi_enable(%u). Should be %u or %u.\n",
			FILE_TAG, params->roi_enable, FALSE, TRUE);
	} else if ((params->roi_mode == ROI_CTU_ROI_MODE) &&
		(params->roi_val > ROI_CTU_MAX_IMPORTANT_LEVEL)) {
		VLOG(ERR, "%s Invalid roi_val(%u). Should be [%u, %u].\n",
			FILE_TAG, params->roi_val,
			ROI_CTU_MIN_IMPORTANT_LEVEL, ROI_CTU_MAX_IMPORTANT_LEVEL);
	} else if ((params->roi_mode == ROI_CTU_ROI_QP_MODE) &&
		(params->roi_val > ROI_CTU_MAX_QP)) {
		VLOG(ERR, "%s Invalid roi_val(%u). Should be [%u, %u].\n",
			FILE_TAG, params->roi_val,
			ROI_CTU_MIN_QP, ROI_CTU_MAX_QP);
	} else if ((params->roi_mode == ROI_CTU_ROI_MODE) &&
		(params->roi_delta_qp > ROI_CTU_MAX_DELTA_QP)) {
		VLOG(ERR, "%s Invalid roi_delta_qp(%u). Should be [%u, %u].\n",
			FILE_TAG, params->roi_delta_qp,
			ROI_CTU_MIN_DELTA_QP, ROI_CTU_MAX_DELTA_QP);
	} else if ((params->roi_mode != ROI_CTU_DISABE_MODE) &&
		((params->crop_rect.x_pos > max_ctu_width) ||
		(params->crop_rect.y_pos > max_ctu_height) ||
		(params->crop_rect.width <= 0U) ||
		(params->crop_rect.height <= 0U) ||
		((params->crop_rect.x_pos + params->crop_rect.width) > max_ctu_width) ||
		((params->crop_rect.y_pos + params->crop_rect.height) > max_ctu_height))) {
		VLOG(ERR, "%s Invalid roi crop_rect(%u, %u, %u, %u). "
			"Should be [%u, %u, %u, %u].\n",
			FILE_TAG, params->crop_rect.x_pos, params->crop_rect.y_pos,
			params->crop_rect.width, params->crop_rect.height,
			0, 0, max_ctu_width, max_ctu_height);
	} else if ((params->roi_mode != ROI_CTU_DISABE_MODE) &&
			(params->roi_mode != ROI_CTU_ROI_MODE) &&
			(params->roi_mode != ROI_CTU_ROI_QP_MODE)) {
			VLOG(ERR, "%s Invalid roi_mode(%u). Should be [%u, %u].\n",
				FILE_TAG, params->roi_mode, ROI_CTU_DISABE_MODE, ROI_CTU_ROI_QP_MODE);
	} else {
		ret = 0;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
void mc_video_get_default_roi_params_ex(hb_u32 roi_idx,
		mc_video_roi_params_ex_t * params)
{
	if (params != NULL) {
		(void)osal_memset((void *)params, 0x00, sizeof(mc_video_roi_params_ex_t));
		params->roi_idx = roi_idx;
		params->roi_delta_qp = ROI_CTU_DEFAULT_DELTA_QP;
	}
}

//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
Int32 mc_video_set_dynamic_roi_params_ex(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		const mc_video_roi_params_ex_t * params)
{
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	encConfig->roi_params_ex[params->roi_idx] = *params;
	encConfig->paramChanged = TRUE;
	if (encConfig->debugLevel >= DEBUG_LEVEL1) {
		VLOG(INFO, "%s%02d Change roi ex Information: \n", FILE_TAG, encConfig->codec_ctx.instance_index);
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_check_modeDecision_params(const mc_video_mode_decision_params_t * params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->mode_decision_enable != 1U) &&
		(params->mode_decision_enable != 0U)) {
		VLOG(ERR, "%s Invalid mode decision enable flag(%u). Should be %u or %u.\n",
			FILE_TAG, params->mode_decision_enable, FALSE, TRUE);
	} else if (params->mode_decision_enable == 0U) {
		ret = 0;
	} else if ((params->pu04_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu04_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu04_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu04_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu08_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu08_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu08_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu08_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu16_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu16_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu16_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu16_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu32_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu32_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu32_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu32_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu04_intra_planar_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu04_intra_planar_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu04_intra_planar_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu04_intra_planar_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu04_intra_dc_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu04_intra_dc_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu04_intra_dc_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu04_intra_dc_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu04_intra_angle_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu04_intra_angle_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu04_intra_dc_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu04_intra_angle_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu08_intra_planar_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu08_intra_planar_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu08_intra_planar_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu08_intra_planar_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu08_intra_dc_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu08_intra_dc_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu08_intra_dc_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu08_intra_dc_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu08_intra_angle_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu08_intra_angle_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu08_intra_angle_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu08_intra_angle_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu16_intra_planar_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu16_intra_planar_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu16_intra_planar_delta_rate parameters%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu16_intra_planar_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu16_intra_dc_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu16_intra_dc_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu16_intra_dc_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu16_intra_dc_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu16_intra_angle_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu16_intra_angle_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu16_intra_angle_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu16_intra_angle_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu32_intra_planar_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu32_intra_planar_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu32_intra_planar_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu32_intra_planar_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu32_intra_dc_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu32_intra_dc_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu32_intra_dc_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu32_intra_dc_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->pu32_intra_angle_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->pu32_intra_angle_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid pu32_intra_angle_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->pu32_intra_angle_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->cu08_intra_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->cu08_intra_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid cu08_intra_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->cu08_intra_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->cu08_inter_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->cu08_inter_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid cu08_inter_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->cu08_inter_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->cu08_merge_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->cu08_merge_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid cu08_merge_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->cu08_merge_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->cu16_intra_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->cu16_intra_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid cu16_intra_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->cu16_intra_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->cu16_inter_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->cu16_inter_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid cu16_inter_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->cu16_inter_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE,  MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->cu16_merge_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->cu16_merge_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid cu16_merge_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->cu16_merge_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->cu32_intra_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->cu32_intra_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid cu32_intra_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->cu32_intra_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->cu32_inter_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->cu32_inter_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid cu32_inter_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->cu32_inter_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else if ((params->cu32_merge_delta_rate < MODE_DECISION_MIN_DELTA_RATE) ||
		(params->cu32_merge_delta_rate > MODE_DECISION_MAX_DELTA_RATE)) {
		VLOG(ERR, "%s Invalid cu32_merge_delta_rate parameters(%d). Should be [%d, %d].\n",
			FILE_TAG, params->cu32_merge_delta_rate,
			MODE_DECISION_MIN_DELTA_RATE, MODE_DECISION_MAX_DELTA_RATE);
	} else {
		ret = 0;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_modeDecision_params(mc_video_mode_decision_params_t * params)
{
	if (params != NULL) {
		ENC_CFG pCfg = {0, };
		(void)parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC);
		(void)osal_memset((void *)params, 0x00, sizeof(mc_video_mode_decision_params_t));
		params->mode_decision_enable = pCfg.waveCfg.customMDEnable;
		params->pu04_delta_rate = pCfg.waveCfg.pu04DeltaRate;
		params->pu08_delta_rate = pCfg.waveCfg.pu08DeltaRate;
		params->pu16_delta_rate = pCfg.waveCfg.pu16DeltaRate;
		params->pu32_delta_rate = pCfg.waveCfg.pu32DeltaRate;
		params->pu04_intra_planar_delta_rate =
			pCfg.waveCfg.pu04IntraPlanarDeltaRate;
		params->pu04_intra_dc_delta_rate =
			pCfg.waveCfg.pu04IntraDcDeltaRate;
		params->pu04_intra_angle_delta_rate =
			pCfg.waveCfg.pu04IntraAngleDeltaRate;
		params->pu08_intra_planar_delta_rate =
			pCfg.waveCfg.pu08IntraPlanarDeltaRate;
		params->pu08_intra_dc_delta_rate =
			pCfg.waveCfg.pu08IntraDcDeltaRate;
		params->pu08_intra_angle_delta_rate =
			pCfg.waveCfg.pu08IntraAngleDeltaRate;
		params->pu16_intra_planar_delta_rate =
			pCfg.waveCfg.pu16IntraPlanarDeltaRate;
		params->pu16_intra_dc_delta_rate =
			pCfg.waveCfg.pu16IntraDcDeltaRate;
		params->pu16_intra_angle_delta_rate =
			pCfg.waveCfg.pu16IntraAngleDeltaRate;
		params->pu32_intra_planar_delta_rate =
			pCfg.waveCfg.pu32IntraPlanarDeltaRate;
		params->pu32_intra_dc_delta_rate =
			pCfg.waveCfg.pu32IntraDcDeltaRate;
		params->pu32_intra_angle_delta_rate =
			pCfg.waveCfg.pu32IntraAngleDeltaRate;
		params->cu08_intra_delta_rate =
			pCfg.waveCfg.cu08IntraDeltaRate;
		params->cu08_inter_delta_rate =
			pCfg.waveCfg.cu08InterDeltaRate;
		params->cu08_merge_delta_rate =
			pCfg.waveCfg.cu08MergeDeltaRate;
		params->cu16_intra_delta_rate =
			pCfg.waveCfg.cu16IntraDeltaRate;
		params->cu16_inter_delta_rate =
			pCfg.waveCfg.cu16InterDeltaRate;
		params->cu16_merge_delta_rate =
			pCfg.waveCfg.cu16MergeDeltaRate;
		params->cu32_intra_delta_rate =
			pCfg.waveCfg.cu32IntraDeltaRate;
		params->cu32_inter_delta_rate =
			pCfg.waveCfg.cu32InterDeltaRate;
		params->cu32_merge_delta_rate =
			pCfg.waveCfg.cu32MergeDeltaRate;
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 mc_video_set_dynamic_modeDecision_params(EncChangeParam * dynamicParams,
		VideoEncConfig * encConfig,
		const mc_video_mode_decision_params_t *params)
{
	hb_s32 ret = 0;

	if ((dynamicParams == NULL) || (params == NULL) || (encConfig == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid dynamicParams %p or params %p or encConfig %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, dynamicParams, params, encConfig);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	dynamicParams->customMDEnable = (int32_t) params->mode_decision_enable;
	dynamicParams->intraNxNEnable = (int32_t)
		encConfig->pred_unit.h265_pred_unit.intra_nxn_enable;
	dynamicParams->maxNumMerge = (int32_t)
		encConfig->pred_unit.h265_pred_unit.max_num_merge;
	// TODO(lei.zhu) update this
	dynamicParams->coefClearDisable = 0;
	// TODO(lei.zhu) update this
	dynamicParams->customLambdaEnable = 0;
	// TODO(lei.zhu) update this
	dynamicParams->rdoSkip = 0;
	dynamicParams->lambdaScalingEnable = 1;
	dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_RDO;

	if (params->mode_decision_enable != 0U) {
		dynamicParams->pu04DeltaRate = params->pu04_delta_rate;
		dynamicParams->pu08DeltaRate = params->pu08_delta_rate;
		dynamicParams->pu16DeltaRate = params->pu16_delta_rate;
		dynamicParams->pu32DeltaRate = params->pu32_delta_rate;
		dynamicParams->pu04IntraPlanarDeltaRate =
			params->pu04_intra_planar_delta_rate;
		dynamicParams->pu04IntraDcDeltaRate =
			params->pu04_intra_dc_delta_rate;
		dynamicParams->pu04IntraAngleDeltaRate =
			params->pu04_intra_angle_delta_rate;
		dynamicParams->pu08IntraPlanarDeltaRate =
			params->pu08_intra_planar_delta_rate;
		dynamicParams->pu08IntraDcDeltaRate =
			params->pu08_intra_dc_delta_rate;
		dynamicParams->pu08IntraAngleDeltaRate =
			params->pu08_intra_angle_delta_rate;
		dynamicParams->pu16IntraPlanarDeltaRate =
			params->pu16_intra_planar_delta_rate;
		dynamicParams->pu16IntraDcDeltaRate =
			params->pu16_intra_dc_delta_rate;
		dynamicParams->pu16IntraAngleDeltaRate =
			params->pu16_intra_angle_delta_rate;
		dynamicParams->pu32IntraPlanarDeltaRate =
			params->pu32_intra_planar_delta_rate;
		dynamicParams->pu32IntraDcDeltaRate =
			params->pu32_intra_dc_delta_rate;
		dynamicParams->pu32IntraAngleDeltaRate =
			params->pu32_intra_angle_delta_rate;
		dynamicParams->cu08IntraDeltaRate =
			params->cu08_intra_delta_rate;
		dynamicParams->cu08InterDeltaRate =
			params->cu08_inter_delta_rate;
		dynamicParams->cu08MergeDeltaRate =
			params->cu08_merge_delta_rate;
		dynamicParams->cu16IntraDeltaRate =
			params->cu16_intra_delta_rate;
		dynamicParams->cu16InterDeltaRate =
			params->cu16_inter_delta_rate;
		dynamicParams->cu16MergeDeltaRate =
			params->cu16_merge_delta_rate;
		dynamicParams->cu32IntraDeltaRate =
			params->cu32_intra_delta_rate;
		dynamicParams->cu32InterDeltaRate =
			params->cu32_inter_delta_rate;
		dynamicParams->cu32MergeDeltaRate =
			params->cu32_merge_delta_rate;
		dynamicParams->enable_option |= (Uint32)ENC_SET_CHANGE_PARAM_CUSTOM_MD;
		encConfig->mode_decision = *params;
	} else {
		encConfig->mode_decision.mode_decision_enable =
			params->mode_decision_enable;
	}
	encConfig->paramChanged = TRUE;

	return ret;
}

Int32 mc_video_check_encodeMode_params(hb_s32 mode)
{
	hb_s32 ret = 0;

	if ((mode != RECOMMENEDED_ENC_MODE_0) &&
		(mode != RECOMMENEDED_ENC_MODE_1) &&
		(mode != RECOMMENEDED_ENC_MODE_2) &&
		(mode != RECOMMENEDED_ENC_MODE_3)) {
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mc_video_get_default_encodeMode_params(hb_s32 *mode)
{
	if (mode != NULL) {
		hb_bool ret = TRUE;
		ENC_CFG pCfg = {0, };
		if (parseWaveEncCfgFile(DEFAULT_PRODUCT_ID, &pCfg,
			DEFAULT_CFG_FILE_NAME, (int32_t)STD_HEVC) == 0) {
			ret = FALSE;
		}
		*mode = (ret == FALSE) ? RECOMMENEDED_ENC_MODE_0 :
			pCfg.waveCfg.useRecommendEncParam;
	}
}

/* code review E1: No need to return value */
static void __attribute__((unused)) mc_video_get_default_userData_params(
		mc_user_data_buffer_t * params)
{
	if (params != NULL) {
		(void)osal_memset((void *)params, 0x00, sizeof(mc_user_data_buffer_t));
	}
}

/* code review E1: No need to return value */
void mc_video_get_default_explicitHeader_params(hb_s32 *status)
{
	if (status != NULL) {
		*status = EXPLICIT_HEADER_DEFAULT_STATUS;
	}
}

hb_u32 mc_video_get_enc_frame_rate(media_codec_context_t * context)
{
	hb_u32 frameRate = 0;
	mc_rate_control_params_t *rc_params;

	if (context != NULL) {
		rc_params = &(context->video_enc_params.rc_params);
		switch (rc_params->mode) {
		case MC_AV_RC_MODE_H264CBR:
			frameRate = rc_params->h264_cbr_params.frame_rate;
			break;
		case MC_AV_RC_MODE_H264VBR:
			frameRate = rc_params->h264_vbr_params.frame_rate;
			break;
		case MC_AV_RC_MODE_H264AVBR:
			frameRate = rc_params->h264_avbr_params.frame_rate;
			break;
		case MC_AV_RC_MODE_H264FIXQP:
			frameRate = rc_params->h264_fixqp_params.frame_rate;
			break;
		case MC_AV_RC_MODE_H264QPMAP:
			frameRate = rc_params->h264_qpmap_params.frame_rate;
			break;
		case MC_AV_RC_MODE_H265CBR:
			frameRate = rc_params->h265_cbr_params.frame_rate;
			break;
		case MC_AV_RC_MODE_H265VBR:
			frameRate = rc_params->h265_vbr_params.frame_rate;
			break;
		case MC_AV_RC_MODE_H265AVBR:
			frameRate = rc_params->h265_avbr_params.frame_rate;
			break;
		case MC_AV_RC_MODE_H265FIXQP:
			frameRate = rc_params->h265_fixqp_params.frame_rate;
			break;
		case MC_AV_RC_MODE_H265QPMAP:
			frameRate = rc_params->h265_qpmap_params.frame_rate;
			break;
		case MC_AV_RC_MODE_MJPEGFIXQP:
			frameRate = rc_params->mjpeg_fixqp_params.frame_rate;
			break;
		default:
			VLOG(ERR, "%s%02d Fail to get frame rate.\n", FILE_TAG, context->instance_index);
			break;
		}
	}

	return frameRate;
}

//PRQA S 0662 --
