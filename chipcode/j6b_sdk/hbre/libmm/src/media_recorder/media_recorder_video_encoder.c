/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#if defined(__linux__)
#include <sys/prctl.h>
#endif
#include "hb_media_error.h"
#include "hb_media_codec.h"
#include "media_recorder_video_encoder.h"

#define FILE_TAG "[MRVENC]"
#define THREAD_SCHED_TIME 2
#define YUV_COMP_NUM 3
#define BUF_PRO_TIMEOUT 30
#define MAX_AVA_PYM_US_LAYER_IDX 29
#define MAX_PYM_LAYER_IDX 23
#define PYM_LAYER_SPLIT_NUM 4

#ifdef TEST_RECORDER_VIDEO
FILE *filep = NULL;
char inputFileName[256] = "/app/testcase/S07_Codec/testsuite/res/video/input_640x480_yuv420p.yuv";
#endif
#define FILE_TAG "[MRVENC]"

#define DS_TYPE_OFFSET (2)
#define GS_TYPE_OFFSET (8)
#define BL_TYPE_OFFSET (13)

typedef enum PYM_LAYER_TYPE_S {
	PYM_SRC_DATA = 0,
	PYM_US_DATA,
	PYM_DS0_DATA,//2
	PYM_DS1_DATA,
	PYM_DS2_DATA,
	PYM_DS3_DATA,
	PYM_DS4_DATA,
	PYM_DS5_DATA,//7
	PYM_GS0_DATA,//8
	PYM_GS1_DATA,
	PYM_GS2_DATA,
	PYM_GS3_DATA,
	PYM_GS4_DATA,
	PYM_BL0_DATA,//13
	PYM_BL1_DATA,
	PYM_BL2_DATA,
	PYM_BL3_DATA,
	PYM_BL4_DATA,//17
	PYM_INVAILD_DATA
} PYM_LAYER_TYPE;

typedef enum PYM_LAYER_TYPE_V3_S {
	PYM_DS0_DATA_V3 = 0,
	PYM_DS1_DATA_V3,
	PYM_DS2_DATA_V3,
	PYM_DS3_DATA_V3,
	PYM_DS4_DATA_V3,
	PYM_DS5_DATA_V3, // 5
	PYM_INVAILD_DATA_V3
} PYM_LAYER_TYPE_V3;

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 mr_video_encoder_init(MRTaskContext *task)
{
	hb_s32 ret;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (task->video_valid == FALSE) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL video_valid.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	task->cam_buf = (MRCameraBuffer *)osal_malloc(
		task->vcodec_ctx.video_enc_params.frame_buf_count
		*sizeof(MRCameraBuffer));
	if (task->cam_buf == NULL) {
		VLOG(ERR, "%s%02d Fail to allocate camera buffer!\n", FILE_TAG, task->instIdx);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	(void)osal_memset((void *)task->cam_buf, 0x00,
		task->vcodec_ctx.video_enc_params.frame_buf_count
		*sizeof(MRCameraBuffer));

	ret = hb_mm_mc_initialize(&task->vcodec_ctx);
	if (ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to initialize media codec(ret=%d).\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__, ret);
		osal_free(task->cam_buf);
		return ret;
	}

	ret = hb_mm_mc_configure(&task->vcodec_ctx);
	if (ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to configure media codec(ret=%d).\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__, ret);
		osal_free(task->cam_buf);
		(void)hb_mm_mc_release(&task->vcodec_ctx);
		return ret;
	}

#ifdef TEST_RECORDER_VIDEO
	filep = fopen(inputFileName, "rb");
	if (!filep) {
		VLOG(ERR, "%s Fail to open %s!\n", FILE_TAG, inputFileName);
		osal_free(task->cam_buf);
		(void)hb_mm_mc_release(&task->vcodec_ctx);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
#endif

	return ret;
}

#ifndef TEST_RECORDER_VIDEO
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static hb_s32 mr_read_vio_data(MRTaskContext *task, hb_vio_buffer_t *data)
{
	hb_s32 vio_ret = 0;

	if (task->channel_port_id == (int32_t)HB_VIO_PYM_DATA) {
		pym_buffer_t pym_data;
		vio_ret = (*task->hb_vio_get_data)(task->pipeline, task->channel_port_id,
					&pym_data);
		data->img_info = pym_data.pym_img_info;
		if (task->layer_idx <= MAX_PYM_LAYER_IDX) {
			if (task->layer_idx % PYM_LAYER_SPLIT_NUM == 0) {
				//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_01
				data->img_addr = pym_data.pym[task->layer_idx / PYM_LAYER_SPLIT_NUM];
			} else {
				//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS], ## violation reason SYSSW_V_18.1_01
				//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_01
				data->img_addr =
					pym_data.pym_roi[task->layer_idx/PYM_LAYER_SPLIT_NUM][task->layer_idx%PYM_LAYER_SPLIT_NUM - 1];
			}
		} else if (task->layer_idx <= MAX_AVA_PYM_US_LAYER_IDX) {
			data->img_addr = pym_data.us[task->layer_idx % (MAX_PYM_LAYER_IDX + 1)];
		} else {
			vio_ret = -1;
		}
	} else if (task->channel_port_id == (int32_t)HB_VIO_PYM_DATA_V2) {
		pym_buffer_v2_t pym_data2;
		vio_ret = (*task->hb_vio_get_data)(task->pipeline, task->channel_port_id,
			&pym_data2);

		data->img_info = pym_data2.pym_img_info;

		switch (task->layer_idx) {
			case (int32_t)PYM_SRC_DATA:
				data->img_addr = pym_data2.src_out;
				break;
			case (int32_t)PYM_US_DATA:
				data->img_addr = pym_data2.us_roi;
				break;
			case (int32_t)PYM_DS0_DATA:
			case (int32_t)PYM_DS1_DATA:
			case (int32_t)PYM_DS2_DATA:
			case (int32_t)PYM_DS3_DATA:
			case (int32_t)PYM_DS4_DATA:
			case (int32_t)PYM_DS5_DATA:
				data->img_addr = pym_data2.ds_roi[task->layer_idx - DS_TYPE_OFFSET];
				break;
			case (int32_t)PYM_GS0_DATA:
			case (int32_t)PYM_GS1_DATA:
			case (int32_t)PYM_GS2_DATA:
			case (int32_t)PYM_GS3_DATA:
			case (int32_t)PYM_GS4_DATA:
				data->img_addr = pym_data2.gs[task->layer_idx - GS_TYPE_OFFSET];
				break;
			case (int32_t)PYM_BL0_DATA:
			case (int32_t)PYM_BL1_DATA:
			case (int32_t)PYM_BL2_DATA:
			case (int32_t)PYM_BL3_DATA:
			case (int32_t)PYM_BL4_DATA:
				data->img_addr = pym_data2.bl[task->layer_idx - BL_TYPE_OFFSET];
				break;
			default:
				VLOG(ERR, "%s%02d Unsupported pym layer type %d.\n", FILE_TAG, task->instIdx, task->layer_idx);
				vio_ret = -1;
				break;
		}
	} else if (task->channel_port_id == (int32_t)HB_VIO_PYM_DATA_V3) {
		pym_buffer_v3_t pym_data3;

		vio_ret = (*task->hb_vio_get_data)(task->pipeline, task->channel_port_id, &pym_data3);
		data->img_info = pym_data3.pym_img_info;
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_01
		data->img_addr = pym_data3.ds_out[task->layer_idx];
	} else {
		vio_ret = (*task->hb_vio_get_data)(task->pipeline, task->channel_port_id,
					data);
	}

	return vio_ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 mr_free_vio_data(MRTaskContext *task, hb_vio_buffer_t *data)
{
	hb_s32 vio_ret = 0;

	if (task->channel_port_id == (int32_t)HB_VIO_PYM_DATA) {
		pym_buffer_t tmp_buf;
		osal_memset(&tmp_buf, 0x00, sizeof(tmp_buf));
		tmp_buf.pym_img_info = data->img_info;
		vio_ret = (*task->hb_vio_free_pymbuf)(task->pipeline,
			HB_VIO_PYM_DATA, &tmp_buf);
	} else if (task->channel_port_id == (int32_t)HB_VIO_PYM_DATA_V2) {
		pym_buffer_v2_t tmp2_buf;
		osal_memset(&tmp2_buf, 0x00, sizeof(tmp2_buf));
		tmp2_buf.pym_img_info = data->img_info;
		vio_ret = (*task->hb_vio_free_pymbuf)(task->pipeline,
			HB_VIO_PYM_DATA_V2, &tmp2_buf);
	} else if (task->channel_port_id == (int32_t)HB_VIO_PYM_DATA_V3) {
		pym_buffer_v3_t tmp3_buf;
		osal_memset(&tmp3_buf, 0x00, sizeof(tmp3_buf));
		tmp3_buf.pym_img_info = data->img_info;
		vio_ret = (*task->hb_vio_free_pymbuf)(task->pipeline,
			HB_VIO_PYM_DATA_V3, &tmp3_buf);
	} else {
		vio_ret = (*task->hb_vio_free_ipubuf)(task->pipeline, data);
	}

	return vio_ret;
}
#endif

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static hb_s32 mr_read_video_frame(MRTaskContext *task)
{
	hb_s32 ret = 0;
#ifndef TEST_RECORDER_VIDEO
	Int32 vio_ret = 0;
	Int32 i;
	hb_vio_buffer_t data;
#endif
	media_codec_buffer_t inputBuffer;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

#ifndef TEST_RECORDER_VIDEO
	if ((task->hb_vio_get_data == NULL) || (task->hb_vio_free_ipubuf == NULL) ||
		(task->hb_vio_free_pymbuf == NULL)) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid task hb_vio_get_data %p or hb_vio_free_ipubuf %p or "
			"hb_vio_free_pymbuf %p.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__,
			task->hb_vio_get_data, task->hb_vio_free_ipubuf, task->hb_vio_free_pymbuf);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
#endif

	memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
	ret = hb_mm_mc_dequeue_input_buffer(&task->vcodec_ctx, &inputBuffer, 100);
	if (ret == 0) {
#ifdef TEST_RECORDER_VIDEO
		ret = fread(inputBuffer.vframe_buf.vir_ptr[0], 1,
			inputBuffer.vframe_buf.size, filep);
		if (ret == 0) {
			VLOG(INFO, "%s%02d There is no more input data!\n", FILE_TAG, task->instIdx);
			inputBuffer.vframe_buf.frame_end = TRUE;
			task->video_thread_finished = TRUE;
		}
#else
		// Free the encoded camera source buffer(here works only muxer block.)
		pthread_mutex_lock(&task->cam_buf_lock);
		for (i=0; i < (int32_t)task->vcodec_ctx.video_enc_params.frame_buf_count; i++) {
			if (task->cam_buf[i].valid &&
				task->cam_buf[i].src_idx == inputBuffer.vframe_buf.src_idx) {
				mr_free_vio_data(task, &task->cam_buf[i].buf);
				task->cam_buf[i].valid = FALSE;
				task->cam_buf[i].src_idx = -1;
				task->cam_buf[i].released = TRUE;
				break;
			}
		}
		(void)pthread_mutex_unlock(&task->cam_buf_lock);

		// Get camera source buffer
		vio_ret = mr_read_vio_data(task, &data);
		if (vio_ret < 0) {
			VLOG(ERR, "%s%02d Fail to get vio data.\n", FILE_TAG, task->instIdx);
			(void)hb_mm_mc_queue_input_buffer(&task->vcodec_ctx, &inputBuffer, -1);
			return 0; // TODO(lei.zhu) check the return value.
		}

		// data.img_info.size[0] = data.img_addr.stride_size*data.img_addr.height;
		// data.img_info.size[1] = data.img_addr.stride_size*data.img_addr.height/2;
		if (task->vcodec_ctx.video_enc_params.external_frame_buf == FALSE) {
			for (i=0; i < (int32_t)data.img_info.planeCount; i++) {
				memcpy((void *)inputBuffer.vframe_buf.vir_ptr[i], (void *)data.img_addr.addr[i],
					data.img_info.size[i]);
			}
			mr_free_vio_data(task, &data);
		} else {
			pthread_mutex_lock(&task->cam_buf_lock);
			for (i=0; i < YUV_COMP_NUM; i++) {
				inputBuffer.vframe_buf.vir_ptr[i] = (hb_u8 *)data.img_addr.addr[i];
				inputBuffer.vframe_buf.phy_ptr[i] = data.img_addr.paddr[i];
				inputBuffer.vframe_buf.fd[i] = data.img_info.fd[i];
			}
			inputBuffer.vframe_buf.size = 0;
			for (i=0; i < (int32_t)data.img_info.planeCount; i++) {
				inputBuffer.vframe_buf.size += data.img_info.size[i];
			}
			inputBuffer.vframe_buf.size = (uint32_t)data.img_addr.stride_size * (uint32_t)data.img_addr.height * 3U / 2U;
			// store the input camera buffer info
			for (i=0; i < (int32_t)task->vcodec_ctx.video_enc_params.frame_buf_count; i++) {
				if (task->cam_buf[i].valid == FALSE) {
					task->cam_buf[i].buf = data;
					task->cam_buf[i].src_idx = inputBuffer.vframe_buf.src_idx;
					task->cam_buf[i].valid = TRUE;
					break;
				}
			}
			(void)pthread_mutex_unlock(&task->cam_buf_lock);
		}
#endif
		if (task->stopping != FALSE) {
			VLOG(INFO, "%s%02d Stopping video stream!\n", FILE_TAG, task->instIdx);
			inputBuffer.vframe_buf.frame_end = TRUE;
			task->video_thread_finished = TRUE;
		}
		ret = hb_mm_mc_queue_input_buffer(&task->vcodec_ctx, &inputBuffer, -1);
		if (ret != 0) {
			mr_free_vio_data(task, &data);
			VLOG(WARN, "%s%02d Fail to queue video input frame buffer: %d.\n",
				FILE_TAG, task->instIdx, ret);
		}
	} else if (ret == HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	} else {
		VLOG(ERR, "%s%02d Fail to dequeue video input frame buffer: %d.\n",
			FILE_TAG, task->instIdx, ret);
	}

	return ret;
}

static void *mr_video_encoder_thread(void *arg)
{
	hb_s32 ret = 0;
	char tname[16] = {0};
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MRTaskContext *ctx = (MRTaskContext *)arg;

	if (ctx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return NULL;
	}
	(void)snprintf(tname, sizeof(tname), "mr_video_cap-%d", ctx->instIdx);
#if defined(__linux__)
	prctl(PR_SET_NAME, tname);
#else
	pthread_setname_np(0, tname);
#endif
	VLOG(TRACE, "%s%02d Enter %s\n", FILE_TAG, ctx->instIdx, __FUNCTION__);

	while ((ret == 0) && (ctx->video_thread_finished == FALSE) &&
		(ctx->finished == FALSE) &&
		(ctx->video_valid == TRUE)) {
		ret = mr_read_video_frame(ctx);
		if ((ret != 0) && (ctx->stopping == FALSE)) {
			VLOG(ERR, "%s%02d Fail to encode video frame:%d.\n", FILE_TAG, ctx->instIdx, ret);
			(void)MRTaskCallUserCBLocked(ctx, (hb_s32)MR_EVENT_ERROR,
				(hb_s32)MR_ERROR_VIDEO_CODEC, 0);
			break;
		}
		osal_msleep(THREAD_SCHED_TIME);	// To yield schedule
	}

	VLOG(INFO, "%s%02d Exit %s(ret=%d, stopping=%d, video finished=%d, "
		"finished=%d)!\n",
		FILE_TAG, ctx->instIdx, __FUNCTION__, ret, ctx->stopping,
		ctx->video_thread_finished, ctx->finished);

	return NULL;
}

hb_s32 mr_video_encoder_start(MRTaskContext *task)
{
	hb_s32 ret, thread_ret;
	mc_av_codec_startup_params_t startup_params;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (task->video_valid == FALSE) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL video_valid.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	startup_params.video_enc_startup_params.receive_frame_number = 0;
	ret = hb_mm_mc_start(&task->vcodec_ctx, &startup_params);
	if (ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to start media codec(ret=%d).\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__, ret);
		return ret;
	}
	thread_ret = pthread_create(&task->video_encoder_thread, NULL,
			mr_video_encoder_thread, (void *)task);
	if (thread_ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to pthread_create ret(%d)\n", FILE_TAG, task->instIdx,
			__FUNCTION__, __LINE__, thread_ret);
		ret = HB_MEDIA_ERR_UNKNOWN;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 mr_video_encoder_release(MRTaskContext *task)
{
	hb_s32 ret = 0, k;
	void *status;
	media_codec_state_t codec_state = MEDIA_CODEC_STATE_UNINITIALIZED;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (task->video_valid == FALSE) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL video_valid.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (task->video_encoder_thread != (pthread_t)0) {
		ret = pthread_join(task->video_encoder_thread, &status);
		if (ret == 0) {
			task->video_thread_finished = FALSE;
			task->video_encoder_thread = 0;
		} else {
			VLOG(ERR, "%s%02d <%s:%d> Fail to pthread_join ret(%d)\n", FILE_TAG, task->instIdx,
				__FUNCTION__, __LINE__, ret);
		}
	}

	ret = hb_mm_mc_get_state(&task->vcodec_ctx, &codec_state);
	if ((ret == 0) && (codec_state != MEDIA_CODEC_STATE_UNINITIALIZED)) {
		(void)hb_mm_mc_stop(&task->vcodec_ctx);
		ret = hb_mm_mc_release(&task->vcodec_ctx);
	}
#ifdef TEST_RECORDER_VIDEO
	if (filep) {
		(void)fclose(filep);
		filep = NULL;
	}
#endif

	if ((task->video_valid != FALSE) && (task->cam_buf != NULL)) {
		(void)pthread_mutex_lock(&task->cam_buf_lock);
		for (k = 0; k < (int32_t)task->vcodec_ctx.video_enc_params.frame_buf_count; k++) {
			if (task->cam_buf[k].valid != FALSE) {
#ifndef TEST_RECORDER_VIDEO
				mr_free_vio_data(task, &task->cam_buf[k].buf);
#endif
				task->cam_buf[k].valid = FALSE;
				task->cam_buf[k].src_idx = -1;
			}
		}
		(void)pthread_mutex_unlock(&task->cam_buf_lock);
	}

	return ret;
}
