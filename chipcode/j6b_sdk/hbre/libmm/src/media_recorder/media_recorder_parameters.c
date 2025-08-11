/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <dlfcn.h>
#include "hb_media_error.h"
#include "media_recorder_parameters.h"
#include "media_codec/component/media_codec_video.h"
#include "media_codec/component/media_codec_audio.h"
#include "media_codec/component/media_codec_task.h"
#include "vdi_osal.h"
#include "hb_mem_mgr.h"

#define FILE_TAG "[MRPARAMS]"
#define FAKE_WIDTH 1920
#define FAKE_HEIGHT 1080
#define DEFAULT_BITSTREAM_BUF_CNT 5
#define DEFAULT_REFRESH_TYPE 2
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define DEFAULT_GOP_PRE_IDX 9
#else
#define DEFAULT_GOP_PRE_IDX 2
#endif
#define DEFAULT_VIDEO_NUMERATOR 1
#define DEFAULT_VIDEO_DENOMINATOR 90000
#define DEFAULT_FLAC_COMP_LEVEL 5
#ifdef TEST_RECORDER_VIDEO
#define TEST_WIDTH 640
#define TEST_HEIGHT 480
#endif

hb_s32 mr_check_recorder_context(const media_recorder_context_t *context)
{
	hb_s32 ret = 0;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL ctx!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if (context->output_file_name == NULL) {
		VLOG(ERR, "%s Invalid output file name(NULL). Should not be NULL.\n",
			FILE_TAG);
	} else if ((context->output_format < MEDIA_MUXER_OUTPUT_FORMAT_DEFAULT) ||
		(context->output_format >= MEDIA_MUXER_OUTPUT_FORMAT_TOTAL)) {
		VLOG(ERR, "%s Invalid output format(%d). Should be [%d, %d).\n",
			FILE_TAG, context->output_format,
			MEDIA_MUXER_OUTPUT_FORMAT_DEFAULT,
			MEDIA_MUXER_OUTPUT_FORMAT_TOTAL);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 mr_check_recorder_video_source(const mr_video_encoder_params_t *params)
{
	hb_s32 ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->mr_video_source < MR_VIDEO_SOURCE_DEFAULT) ||
		(params->mr_video_source >= MR_VIDEO_SOURCE_TOTAL)) {
		VLOG(ERR, "%s Invalid recorder video source(%d) parameters. Should be [%d, %d).\n",
			FILE_TAG, params->mr_video_source,
			MR_VIDEO_SOURCE_DEFAULT,
			MR_VIDEO_SOURCE_TOTAL);
	} else if ((MCTaskGetCodecTypeBase(params->codec_id) != MEDIA_CODEC_ID_H264) &&
		(MCTaskGetCodecTypeBase(params->codec_id) != MEDIA_CODEC_ID_H265)) {
		VLOG(ERR, "%s Invalid recorder video codec id(%d) parameters. Should be %d or %d.\n",
			FILE_TAG, params->codec_id,
			MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
	} else if ((params->rot_degree < MC_CCW_0) ||
		(params->rot_degree > MC_CCW_270)) {
		VLOG(ERR, "%s Invalid recorder rotation degree(%d). Should be [%d, %d].\n",
			FILE_TAG, params->rot_degree, MC_CCW_0, MC_CCW_270);
	} else if ((params->mir_direction < MC_DIRECTION_NONE) ||
		(params->mir_direction > MC_HOR_VER)) {
		VLOG(ERR, "%s Invalid recorder mirror direction(%d). Should be [%d, %d].\n",
			FILE_TAG, params->mir_direction,
			MC_DIRECTION_NONE, MC_HOR_VER);
	} else if ((params->frame_rate <= RC_MIN_FRAME_RATE) ||
		(params->frame_rate > RC_MAX_FRAME_RATE)) {
		VLOG(ERR, "%s Invalid recorder frame rate(%u) parameters. Should be "
			"(%d, %d].\n",
			FILE_TAG, params->frame_rate, RC_MIN_FRAME_RATE,
			RC_MAX_FRAME_RATE);
	} else if (params->bit_rate > RC_H264_MAX_BIT_RATE) {
		VLOG(ERR, "%s Invalid recorder bit rate(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->bit_rate,
			RC_H264_MIN_BIT_RATE, RC_H264_MAX_BIT_RATE);
	} else if ((hb_u32)params->intra_period > RC_MAX_INTRA_PERIOD) {
		VLOG(ERR, "%s Invalid recorder intra period(%u) parameters. Should be [%d, %d].\n",
			FILE_TAG, params->intra_period,
			RC_MIN_INTRA_PERIOD, RC_MAX_INTRA_PERIOD);
	} else {
		ret = 0;
	}

	return ret;
}

hb_s32 mr_check_recorder_video_source_ex(const mr_video_encoder_params_ex_t *params)
{
	hb_s32 ret = 0;
	media_codec_context_t ctx;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	ctx.codec_id = params->codec_id;
	ctx.encoder = TRUE;
	ctx.instance_index = 0;
	ctx.video_enc_params = params->video_enc_params;
	if ((params->mr_video_source < MR_VIDEO_SOURCE_DEFAULT) ||
		(params->mr_video_source >= MR_VIDEO_SOURCE_TOTAL)) {
		VLOG(ERR, "%s Invalid recorder video source(%d) parameters. Should be [%d, %d).\n",
			FILE_TAG, params->mr_video_source,
			MR_VIDEO_SOURCE_DEFAULT,
			MR_VIDEO_SOURCE_TOTAL);
	} else if ((MCTaskGetCodecTypeBase(params->codec_id) != MEDIA_CODEC_ID_H264) &&
		(MCTaskGetCodecTypeBase(params->codec_id) != MEDIA_CODEC_ID_H265)) {
		VLOG(ERR, "%s Invalid recorder video codec id(%d) parameters. Should be %d or %d.\n",
			FILE_TAG, params->codec_id,
			MEDIA_CODEC_ID_H264, MEDIA_CODEC_ID_H265);
	} else if (mc_video_check_mc_context_validity(&ctx, (int32_t)PRODUCT_ID_NONE, (int32_t)CHIP_ID_NONE) != 0) {
		VLOG(ERR, "%s Invalid recorder parameters.\n", FILE_TAG);
	} else {
		ret = 0;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 mr_check_recorder_context_unchangable_params(MRTaskContext *task, media_recorder_context_t *context)
{
	hb_s32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL ctx!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (context == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL context!\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (context->output_file_name == NULL) {
		VLOG(ERR, "%s%02d Recorder output_file_name has been changed, expect file name is %s, but now is NULL.\n",
				FILE_TAG, task->instIdx, task->mr_ctx.output_file_name);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	if (task->instIdx != context->instance_index) {
		VLOG(ERR, "%s%02d Recorder instance index has been changed, expect instance is %d, but now is %d.\n",
			FILE_TAG, task->instIdx, task->instIdx, context->instance_index);
	} else if (strcmp(task->mr_ctx.output_file_name, context->output_file_name) != 0) {
		VLOG(ERR, "%s%02d Recorder output_file_name has been changed, expect file name is %s, but now is %s.\n",
			FILE_TAG, task->instIdx, task->mr_ctx.output_file_name, context->output_file_name);
	} else if (task->mr_ctx.output_format != context->output_format) {
		VLOG(ERR, "%s%02d Recorder output_format has been changed, expect format is %d, but now is %d.\n",
			FILE_TAG, task->instIdx, task->mr_ctx.output_format, context->output_format);
	} else if (task->mr_ctx.max_file_duration != context->max_file_duration) {
		VLOG(ERR, "%s%02d Recorder max_file_duration has been changed, expect max duration is %d, but now is %d.\n",
			FILE_TAG, task->instIdx, task->mr_ctx.max_file_duration, context->max_file_duration);
	} else if (task->mr_ctx.max_file_size != context->max_file_size) {
		VLOG(ERR, "%s%02d Recorder max_file_size has been changed, expect size is %d, but now is %d.\n",
			FILE_TAG, task->instIdx, task->mr_ctx.max_file_size, context->max_file_size);
	} else {
		ret = 0;
	}

	return ret;
}

/* code review E1: No need to return value */
void mr_get_default_video_source(mr_video_encoder_params_t *params)
{
	if (params != NULL) {
		params->mr_video_source = MR_VIDEO_SOURCE_CAMERA;
		params->codec_id = MEDIA_CODEC_ID_H265;
		params->rot_degree = MC_CCW_0;
		params->mir_direction = MC_DIRECTION_NONE;
		params->frame_rate = MR_DEFAULT_FRAME_RATE;
		params->bit_rate = RC_DEFAULT_BIT_RATE;
		params->intra_period = (int32_t)RC_DEFAULT_INTRA_PERIOD;
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 mr_get_default_video_source_ex(mr_video_encoder_params_ex_t *params)
{
	hb_s32 ret = 0;
	media_codec_context_t ctx = {0, };
	mc_video_rate_control_mode_t mode = MC_AV_RC_MODE_NONE;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	mode = params->video_enc_params.rc_params.mode;
	params->mr_video_source = MR_VIDEO_SOURCE_CAMERA;
	ctx.codec_id = params->codec_id;
	ctx.encoder = TRUE;
	ret = hb_mm_mc_get_default_context(ctx.codec_id, ctx.encoder, &ctx);
	if (ret == 0) {
		ctx.video_enc_params.rc_params.mode = mode;
		ret = hb_mm_mc_get_rate_control_config(&ctx, &ctx.video_enc_params.rc_params);
		params->video_enc_params = ctx.video_enc_params;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static hb_s32 mr_setup_vio_handles(MRTaskContext *task)
{
	hb_s32 ret = 0;
	char *media_recorder_error;

	if (task->vio_handle == NULL) {
		task->vio_handle = dlopen(LIB_VIO_PATH, RTLD_LAZY);
		if (task->vio_handle == NULL) {
			VLOG(ERR, "%s Fail to dlopen %s error %s!\n", FILE_TAG, LIB_VIO_PATH,
				dlerror());
			ret = HB_MEDIA_ERR_INVALID_PARAMS;
			return ret;
		}
	}

#ifdef __QNX__
	dlerror();	/* clear old error for safe. */
#endif
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	task->hb_vio_get_data = (int (*)(unsigned int, enum VIO_DATA_TYPE_S, void *))
		dlsym(task->vio_handle, HB_VIO_GET_DATA);
	media_recorder_error = dlerror();
	if (media_recorder_error != NULL) {
		VLOG(ERR, "%s Fail to dlsym %s %s!\n", FILE_TAG, HB_VIO_GET_DATA, media_recorder_error);
		(void)dlclose(task->vio_handle);
		task->vio_handle = NULL;
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	task->hb_vio_free_ipubuf = (int (*)(unsigned int, struct hb_vio_buffer_s *))
		dlsym(task->vio_handle, HB_VIO_FREE_IPUBUF);
	media_recorder_error = dlerror();
	if (media_recorder_error != NULL) {
		VLOG(ERR, "%s Fail to dlsym %s %s!\n", FILE_TAG, HB_VIO_FREE_IPUBUF, media_recorder_error);
		(void)dlclose(task->vio_handle);
		task->vio_handle = NULL;
		task->hb_vio_get_data = NULL;
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	task->hb_vio_free_pymbuf = (int (*)(unsigned int, enum VIO_DATA_TYPE_S, void *))
		dlsym(task->vio_handle, HB_VIO_FREE_PYMBUF);
	media_recorder_error = dlerror();
	if (media_recorder_error != NULL) {
		VLOG(ERR, "%s Fail to dlsym %s %s!\n", FILE_TAG, HB_VIO_FREE_PYMBUF, media_recorder_error);
		(void)dlclose(task->vio_handle);
		task->vio_handle = NULL;
		task->hb_vio_get_data = NULL;
		task->hb_vio_free_ipubuf = NULL;
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	task->hb_vio_get_param = (int (*)(unsigned int, enum VIO_INFO_TYPE_S, void *))
		dlsym(task->vio_handle, HB_VIO_GET_PARAM);
	media_recorder_error = dlerror();
	if (media_recorder_error != NULL) {
		VLOG(ERR, "%s Fail to dlsym %s %s!\n", FILE_TAG, HB_VIO_GET_PARAM, media_recorder_error);
		(void)dlclose(task->vio_handle);
		task->vio_handle = NULL;
		task->hb_vio_get_data = NULL;
		task->hb_vio_free_ipubuf = NULL;
		task->hb_vio_free_pymbuf = NULL;
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	return ret;
}

#ifndef TEST_RECORDER_VIDEO
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static hb_s32 mr_get_vio_img_info(const MRTaskContext *task, chn_img_info_t *info)
{
	hb_s32 ret;
	VIO_INFO_TYPE_E info_type;
	switch (task->channel_port_id) {
	case (int32_t)HB_VIO_IPU_DS0_DATA:
		info_type = HB_VIO_IPU_DS0_IMG_INFO;
		break;
	case (int32_t)HB_VIO_IPU_DS1_DATA:
		info_type = HB_VIO_IPU_DS1_IMG_INFO;
		break;
	case (int32_t)HB_VIO_IPU_DS2_DATA:
		info_type = HB_VIO_IPU_DS2_IMG_INFO;
		break;
	case (int32_t)HB_VIO_IPU_DS3_DATA:
		info_type = HB_VIO_IPU_DS3_IMG_INFO;
		break;
	case (int32_t)HB_VIO_IPU_DS4_DATA:
		info_type = HB_VIO_IPU_DS4_IMG_INFO;
		break;
	case (int32_t)HB_VIO_IPU_US_DATA:
		info_type = HB_VIO_IPU_US_IMG_INFO;
		break;
	case (int32_t)HB_VIO_PYM_DATA:
		info_type = HB_VIO_PYM_IMG_INFO;
		break;
	case (int32_t)HB_VIO_PYM_DATA_V2:
		info_type = HB_VIO_PYM_V2_IMG_INFO;
		break;
	case (int32_t)HB_VIO_PYM_DATA_V3:
		info_type = HB_VIO_PYM_V3_IMG_INFO;
		break;
	default:
		info_type = HB_VIO_INFO_MAX;
		break;
	}
	if ((info_type == HB_VIO_INFO_MAX) ||
		(((task->channel_port_id == (int32_t)HB_VIO_PYM_DATA) ||
		(task->channel_port_id == (int32_t)HB_VIO_PYM_DATA_V2) ||
		(task->channel_port_id == (int32_t)HB_VIO_PYM_DATA_V3)) &&
		((task->layer_idx < 0) || (task->layer_idx >= (int32_t)HB_VIO_PYM_MAX_LAYER)))) {
		VLOG(ERR, "%s%02d Invalid camera information(%d-%d) %d-%d.\n",
			FILE_TAG, task->instIdx, task->channel_port_id, task->layer_idx,
			task->channel_port_id == (int32_t)HB_VIO_PYM_DATA_V3 ? (int32_t)HB_VIO_PYM_DATA_V3 : (int32_t)HB_VIO_PYM_DATA_V2,
			HB_VIO_PYM_MAX_LAYER);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (task->hb_vio_get_param != NULL) {
		if ((task->channel_port_id == (int32_t)HB_VIO_PYM_DATA) ||
			(task->channel_port_id == (int32_t)HB_VIO_PYM_DATA_V2) ||
			(task->channel_port_id == (int32_t)HB_VIO_PYM_DATA_V3)) {
			chn_img_info_t pym_info[HB_VIO_PYM_MAX_LAYER];
			osal_memset(pym_info, 0x00, sizeof(pym_info));
			ret = (*task->hb_vio_get_param)(task->pipeline, info_type, &pym_info);
			*info = pym_info[task->layer_idx];
		} else {
			ret = (*task->hb_vio_get_param)((uint32_t)task->pipeline, info_type, (void *)info);
		}
	}
	if ((task->hb_vio_get_param == NULL) || (ret != 0)) {
		VLOG(ERR, "%s%02d Fail to get camera information.\n", FILE_TAG, task->instIdx);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	return ret;
}
#endif

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 mr_get_video_info(mc_video_codec_enc_params_t *enc_params,
		MRTaskContext *task)
{
	hb_s32 ret = 0;
#ifndef TEST_RECORDER_VIDEO
	chn_img_info_t info = {0, };
#endif

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL ctx!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (enc_params == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL enc_params.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (task->vio_handle == NULL) {
		ret = mr_setup_vio_handles(task);
		if (ret != 0) {
			return ret;
		}
	}

#ifdef TEST_RECORDER_VIDEO
	enc_params->width = TEST_WIDTH;
	enc_params->height = TEST_HEIGHT;
	enc_params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	enc_params->external_frame_buf = FALSE;
#else
	osal_memset(&info, 0x00, sizeof(chn_img_info_t));

	ret = mr_get_vio_img_info(task, &info);
	if (ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to get vio image info(ret=%d).\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	if ((info.buf_count <= 0U) || ((uint64_t)info.format != (uint64_t)MEM_PIX_FMT_NV12)) {
		VLOG(ERR, "%s%02d Invalid VIO buffer count(%d) or format(%d).\n", FILE_TAG, task->instIdx,
			info.buf_count, info.format);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	enc_params->width = (int32_t)info.width;
	enc_params->height = (int32_t)info.height;
	// TODO(lei.zhu) fix this
	enc_params->pix_fmt = ((uint64_t)info.format == (uint64_t)MEM_PIX_FMT_NV12)
							? MC_PIXEL_FORMAT_NV12 : MC_PIXEL_FORMAT_YUV420P;
	enc_params->external_frame_buf = TRUE;
	enc_params->frame_buf_count = info.buf_count;
	enc_params->bitstream_buf_count = info.buf_count;
#endif

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static hb_s32 mr_set_inter_video_params(MRTaskContext *task,
				const mr_video_encoder_params_ex_t *params)
{
	hb_s32 ret = 0;
	const mc_rate_control_params_t *rc_params = &params->video_enc_params.rc_params;

	task->video_params.mr_video_source = params->mr_video_source;
	task->video_params.codec_id = params->codec_id;
	task->video_params.rot_degree = params->video_enc_params.rot_degree;
	task->video_params.mir_direction = params->video_enc_params.mir_direction;

	switch (rc_params->mode) {
	case MC_AV_RC_MODE_H264CBR:
		task->video_params.bit_rate = rc_params->h264_cbr_params.bit_rate;
		task->video_params.frame_rate = rc_params->h264_cbr_params.frame_rate;
		task->video_params.intra_period =
			(hb_s32)rc_params->h264_cbr_params.intra_period;
		break;
	case MC_AV_RC_MODE_H264VBR:
		task->video_params.frame_rate = rc_params->h264_vbr_params.frame_rate;
		task->video_params.intra_period =
			(hb_s32)rc_params->h264_vbr_params.intra_period;
		break;
	case MC_AV_RC_MODE_H264AVBR:
		task->video_params.bit_rate = rc_params->h264_avbr_params.bit_rate;
		task->video_params.frame_rate = rc_params->h264_avbr_params.frame_rate;
		task->video_params.intra_period =
			(hb_s32)rc_params->h264_avbr_params.intra_period;
		break;
	case MC_AV_RC_MODE_H264FIXQP:
		task->video_params.frame_rate = rc_params->h264_fixqp_params.frame_rate;
		task->video_params.intra_period =
			(hb_s32)rc_params->h264_fixqp_params.intra_period;
		break;
	case MC_AV_RC_MODE_H264QPMAP:
		task->video_params.frame_rate = rc_params->h264_qpmap_params.frame_rate;
		task->video_params.intra_period =
			(hb_s32)rc_params->h264_qpmap_params.intra_period;
		break;
	case MC_AV_RC_MODE_H265CBR:
		task->video_params.bit_rate = rc_params->h265_cbr_params.bit_rate;
		task->video_params.frame_rate = rc_params->h265_cbr_params.frame_rate;
		task->video_params.intra_period =
			(hb_s32)rc_params->h265_cbr_params.intra_period;
		break;
	case MC_AV_RC_MODE_H265VBR:
		task->video_params.frame_rate = rc_params->h265_vbr_params.frame_rate;
		task->video_params.intra_period =
			(hb_s32)rc_params->h265_vbr_params.intra_period;
		break;
	case MC_AV_RC_MODE_H265AVBR:
		task->video_params.bit_rate = rc_params->h265_avbr_params.bit_rate;
		task->video_params.frame_rate = rc_params->h265_avbr_params.frame_rate;
		task->video_params.intra_period =
			(hb_s32)rc_params->h265_avbr_params.intra_period;
		break;
	case MC_AV_RC_MODE_H265FIXQP:
		task->video_params.frame_rate = rc_params->h265_fixqp_params.frame_rate;
		task->video_params.intra_period =
			(hb_s32)rc_params->h265_fixqp_params.intra_period;
		break;
	case MC_AV_RC_MODE_H265QPMAP:
		task->video_params.frame_rate = rc_params->h265_qpmap_params.frame_rate;
		task->video_params.intra_period =
			(hb_s32)rc_params->h265_qpmap_params.intra_period;
		break;
	default:
		VLOG(ERR, "%s Invalid rate control mode(%d). Should be (%d, %d).\n",
			FILE_TAG, rc_params->mode, MC_AV_RC_MODE_NONE,
			MC_AV_RC_MODE_MJPEGFIXQP);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
hb_s32 mr_setup_video_recorder_context(const mr_video_encoder_params_t *params,
		MRTaskContext *task)
{
	hb_s32 ret = 0;
	hb_s32 frame_rate = 0;
	mc_video_codec_enc_params_t *enc_params;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL ctx!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL params.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	enc_params = &task->vcodec_ctx.video_enc_params;
	osal_memset(enc_params, 0x00, sizeof(*enc_params));

	ret = mr_get_video_info(enc_params, task);

	if (ret == 0) {
		task->vcodec_ctx.codec_id = params->codec_id;
		task->vcodec_ctx.encoder = TRUE;
		if (MCTaskGetCodecTypeBase(task->vcodec_ctx.codec_id) == MEDIA_CODEC_ID_H264) {
			if (params->bit_rate != 0U) {
				enc_params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
			} else {
				enc_params->rc_params.mode = MC_AV_RC_MODE_H264VBR;
			}
			ret = hb_mm_mc_get_rate_control_config(&task->vcodec_ctx, &enc_params->rc_params);
			if (ret == 0) {
				if (params->bit_rate != 0U) {
					enc_params->rc_params.h264_cbr_params.bit_rate =
						params->bit_rate;
					enc_params->rc_params.h264_cbr_params.frame_rate =
						params->frame_rate;
					enc_params->rc_params.h264_cbr_params.intra_period =
						(hb_u32)params->intra_period;
				} else {
					enc_params->rc_params.h264_vbr_params.frame_rate =
						params->frame_rate;
					enc_params->rc_params.h264_vbr_params.intra_period =
						(hb_u32)params->intra_period;
				}
				enc_params->gop_params.decoding_refresh_type = DEFAULT_REFRESH_TYPE;
				enc_params->gop_params.gop_preset_idx = DEFAULT_GOP_PRE_IDX;
				enc_params->rot_degree = params->rot_degree;
				enc_params->mir_direction = params->mir_direction;
				enc_params->frame_cropping_flag = 0U;
				frame_rate = (int32_t)params->frame_rate;
			}
		} else { // MEDIA_CODEC_ID_H265
			if (params->bit_rate != 0U) {
				enc_params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
			} else {
				enc_params->rc_params.mode = MC_AV_RC_MODE_H265VBR;
			}
			ret = hb_mm_mc_get_rate_control_config(&task->vcodec_ctx, &enc_params->rc_params);
			if (ret == 0) {
				if (params->bit_rate != 0U) {
					enc_params->rc_params.h265_cbr_params.bit_rate = params->bit_rate;
					enc_params->rc_params.h265_cbr_params.frame_rate =
						params->frame_rate;
					enc_params->rc_params.h265_cbr_params.intra_period =
						(hb_u32)params->intra_period;
				} else {
					enc_params->rc_params.h265_vbr_params.frame_rate =
						params->frame_rate;
					enc_params->rc_params.h265_vbr_params.intra_period =
						(hb_u32)params->intra_period;
				}
				enc_params->gop_params.decoding_refresh_type = DEFAULT_REFRESH_TYPE;
				enc_params->gop_params.gop_preset_idx = DEFAULT_GOP_PRE_IDX;
				enc_params->rot_degree = params->rot_degree;
				enc_params->mir_direction = params->mir_direction;
				enc_params->frame_cropping_flag = 0U;
				frame_rate = (int32_t)params->frame_rate;
			}
		}

		if (ret == 0) {
			task->video_st.codec_id = params->codec_id;
			task->video_st.numerator = DEFAULT_VIDEO_NUMERATOR;
			task->video_st.denominator = DEFAULT_VIDEO_DENOMINATOR;
			task->video_st.video_params.bit_rate = params->bit_rate;
			task->video_st.video_params.frame_rate = (uint32_t)frame_rate;
			task->video_st.video_params.intra_period = params->intra_period;
			task->video_st.video_params.width = enc_params->width;
			task->video_st.video_params.height = enc_params->height;
			task->video_st.video_params.pix_fmt = enc_params->pix_fmt;
			if ((task->video_st.numerator != 0) && (frame_rate != 0)) {
				task->video_pts_interval = task->video_st.denominator/
					(task->video_st.numerator * (hb_s32)frame_rate);
			} else {
				task->video_pts_interval = 0;
			}
		} else {
			VLOG(ERR, "%s%02d Fail to setup video encoder context.\n", FILE_TAG, task->instIdx);
		}
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
hb_s32 mr_setup_video_recorder_context_ex(const mr_video_encoder_params_ex_t *params,
		MRTaskContext *task)
{
	hb_s32 ret = 0;
	hb_s32 frame_rate = 0;
	mc_video_codec_enc_params_t *enc_params;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL ctx!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL params.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	enc_params = &task->vcodec_ctx.video_enc_params;
	*enc_params = params->video_enc_params;

	ret = mr_get_video_info(enc_params, task);

	if (ret == 0) {
		task->vcodec_ctx.codec_id = params->codec_id;
		task->vcodec_ctx.encoder = TRUE;
		ret = mr_set_inter_video_params(task, params);
		if (ret == 0) {
			frame_rate = (int32_t)task->video_params.frame_rate;
			task->video_st.codec_id = params->codec_id;
			task->video_st.numerator = DEFAULT_VIDEO_NUMERATOR;
			task->video_st.denominator = DEFAULT_VIDEO_DENOMINATOR;
			task->video_st.video_params.bit_rate = task->video_params.bit_rate;
			task->video_st.video_params.frame_rate = (uint32_t)frame_rate;
			task->video_st.video_params.intra_period = task->video_params.intra_period;
			task->video_st.video_params.width = enc_params->width;
			task->video_st.video_params.height = enc_params->height;
			task->video_st.video_params.pix_fmt = enc_params->pix_fmt;
			if ((task->video_st.numerator != 0) && (frame_rate != 0)) {
				task->video_pts_interval = task->video_st.denominator/
					(task->video_st.numerator * (hb_s32)frame_rate);
			} else {
				task->video_pts_interval = 0;
			}
		} else {
			VLOG(ERR, "%s%02d Fail to setup video encoder context.\n", FILE_TAG, task->instIdx);
		}
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 mr_check_recorder_audio_source(const mr_audio_encoder_params_t *params)
{
	int32_t ret = 0;

	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((params->mr_audio_source < MR_AUDIO_SOURCE_DEFAULT) ||
		(params->mr_audio_source >= MR_AUDIO_SOURCE_TOTAL)) {
		VLOG(ERR, "%s Invalid recorder audio source(%d) parameters. Should be [%d, %d).\n",
			FILE_TAG, params->mr_audio_source,
			MR_AUDIO_SOURCE_DEFAULT,
			MR_AUDIO_SOURCE_TOTAL);
	} else if ((params->codec_id != MEDIA_CODEC_ID_AAC) &&
		(params->codec_id != MEDIA_CODEC_ID_FLAC)) {
		VLOG(ERR, "%s Invalid recorder audio codec id(%d) parameters. Should be %d or %d.\n",
			FILE_TAG, params->codec_id, MEDIA_CODEC_ID_AAC, MEDIA_CODEC_ID_FLAC);
	} else if (params->codec_id == MEDIA_CODEC_ID_AAC) {
		mc_audio_codec_enc_params_t aac_params;
		mc_aac_enc_config_t aac_config = {0};

		aac_params.bit_rate = (hb_u32)params->bit_rate;
		aac_params.frame_buf_count = AUDIO_ENC_DEFAULT_FRAME_BUF_CNT;
		aac_params.packet_count = AUDIO_ENC_DEFAULT_PACKET_BUF_CNT;
		aac_params.sample_fmt = params->sample_fmt;
		aac_params.sample_rate = params->sample_rate;
		aac_params.channel_layout = params->channel_layout;
		aac_params.channels = params->channels;
		aac_params.enc_config = (void *)&aac_config;
		ret = mc_audio_check_aacEnc_params(&aac_params);
	} else if (params->codec_id == MEDIA_CODEC_ID_FLAC) {
		mc_audio_codec_enc_params_t flac_params;
		mc_flac_enc_config_t flac_config = {0};

		flac_params.bit_rate = (hb_u32)params->bit_rate;
		flac_params.frame_buf_count = AUDIO_ENC_DEFAULT_FRAME_BUF_CNT;
		flac_params.packet_count = AUDIO_ENC_DEFAULT_PACKET_BUF_CNT;
		flac_params.sample_fmt = params->sample_fmt;
		flac_params.sample_rate = params->sample_rate;
		flac_params.channel_layout = params->channel_layout;
		flac_params.channels = params->channels;
		flac_params.enc_config = (void *)&flac_config;
		ret = mc_audio_check_flacEnc_params(&flac_params);
	} else {
		ret = 0;
	}

	return ret;
}

/* code review E1: No need to return value */
void mr_get_default_audio_source(mr_audio_encoder_params_t *params)
{
	if (params != NULL) {
		params->mr_audio_source = MR_AUDIO_SOURCE_MIC;
		params->codec_id = MEDIA_CODEC_ID_AAC;
		params->bit_rate = AUDIO_ENC_DEFAULT_BIT_RATE;
		params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
		params->sample_rate = MC_AV_SAMPLE_RATE_8000;
		params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
		params->channels = AUDIO_ENC_DEFAULT_CHANNEL_CNT;
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 mr_setup_audio_recorder_context(const mr_audio_encoder_params_t *params,
		MRTaskContext *task)
{
	hb_s32 ret = 0;
	mc_audio_codec_enc_params_t *enc_params;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL ctx!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL params.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	task->acodec_ctx.codec_id = params->codec_id;
	task->acodec_ctx.encoder = TRUE;
	enc_params = &task->acodec_ctx.audio_enc_params;
	enc_params->bit_rate = (hb_u32)params->bit_rate;
	enc_params->frame_buf_count = AUDIO_ENC_DEFAULT_FRAME_BUF_CNT;
	enc_params->packet_count = AUDIO_ENC_DEFAULT_PACKET_BUF_CNT;
	enc_params->sample_fmt = params->sample_fmt;
	enc_params->sample_rate = params->sample_rate;
	enc_params->channel_layout = params->channel_layout;
	enc_params->channels = params->channels;
	if (task->acodec_ctx.codec_id == MEDIA_CODEC_ID_AAC) {
		task->aac_config.profile = MC_AAC_PROFILE_MAIN;
		task->aac_config.type = MC_AAC_DATA_TYPE_ADTS;
		enc_params->enc_config = (void *)&task->aac_config;
	} else if (task->acodec_ctx.codec_id == MEDIA_CODEC_ID_FLAC) {
		task->flac_config.profile = MC_FLAC_LPC_TYPE_DEFAULT;
		task->flac_config.compression_level = DEFAULT_FLAC_COMP_LEVEL;
		enc_params->enc_config = (void *)&task->flac_config;
	} else {
		VLOG(ERR, "%s%02d <%s:%d> Invalid codec id %d.",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__, task->acodec_ctx.codec_id);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	task->audio_st.codec_id = params->codec_id;
	task->audio_st.numerator = 1;
	task->audio_st.denominator = (hb_s32)enc_params->sample_rate;
	task->audio_st.audio_params.bit_rate = (hb_s64)enc_params->bit_rate;
	task->audio_st.audio_params.sample_fmt = enc_params->sample_fmt;
	task->audio_st.audio_params.sample_rate = enc_params->sample_rate;
	task->audio_st.audio_params.channel_layout = enc_params->channel_layout;
	task->audio_st.audio_params.channels = enc_params->channels;

	return ret;
}

hb_s32 mr_check_recorder_config_validity(const MRTaskContext *task)
{
	hb_s32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = HB_MEDIA_ERR_INVALID_PARAMS;
	if ((task->video_valid == FALSE) && (task->audio_valid == FALSE)) {
		VLOG(ERR, "%s Invalid recorder configuration(video and "
		"audio source are empty).\n", FILE_TAG);
	/*} else if (!params->userCallback || !params->userdata) {
		VLOG(ERR, "%s Invalid user callback(%p) or userdata(%p).\n",
			FILE_TAG, params->userCallback, params->userdata);*/
	} else if ((task->video_valid != FALSE) && (task->video_pts_interval == 0)) {
		VLOG(ERR, "%s Invalid video pts interval.\n", FILE_TAG);
	} else {
		ret = 0;
	}

	return ret;
}

