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
#include "media_recorder_muxer.h"
#include "media_muxer/media_muxer_internal.h"
#include "media_recorder_video_encoder.h"

#define FILE_TAG "[MRMUXER]"
#define SECOND_TO_MS 1000
#define BUF_PRO_TIMEOUT 100
#define THREAD_SCHED_TIME 2

/**
 * Purpose: this table gives more information about formats
 * Value:
 * Range: media_recorder_muxer.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const int32_t sample_fmt_size[MC_AV_SAMPLE_FMT_TOTAL] = {
	1, 2, 4, 4, 8, 1, 2, 4, 4, 8, 8, 8};

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 mr_muxer_init(MRTaskContext *task)
{
	hb_s32 ret;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	(void)hb_mm_mx_get_default_context(&task->mx_ctx);
	task->mx_ctx.output_file_name = task->mr_ctx.output_file_name;
	ret = hb_mm_mx_initialize(&task->mx_ctx);
	if (ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to initialize media muxer(ret=%d).\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	if (task->video_valid != FALSE) {
		ret = hb_mm_mx_add_stream(&task->mx_ctx, &task->video_st);
		if (ret != 0) {
			VLOG(ERR, "%s%02d <%s:%d> Fail to add muxer stream(ret=%d).\n",
				FILE_TAG, task->instIdx, __FUNCTION__, __LINE__, ret);
			(void)hb_mm_mx_stop(&task->mx_ctx);
			return ret;
		}
	}
	if (task->audio_valid != FALSE) {
		ret = hb_mm_mx_add_stream(&task->mx_ctx, &task->audio_st);
		if (ret != 0) {
			VLOG(ERR, "%s%02d <%s:%d> Fail to add muxer stream(ret=%d).\n",
				FILE_TAG, task->instIdx, __FUNCTION__, __LINE__, ret);
			(void)hb_mm_mx_stop(&task->mx_ctx);
			return ret;
		}
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static hb_s32 mr_write_video_stream(MRTaskContext *task)
{
	hb_s32 ret = 0, ret2 = 0;
	mx_stream_t mxStream;
	media_codec_buffer_t *codec_buf;
	media_codec_output_buffer_info_t video_info;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if ((task->hb_vio_free_ipubuf == NULL) || (task->hb_vio_free_pymbuf == NULL)) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid task hb_vio_free_ipubuf %p or hb_vio_free_pymbuf %p.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__, task->hb_vio_free_ipubuf, task->hb_vio_free_pymbuf);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	codec_buf = &task->video_buf.buf;
	(void)memset((void *)&video_info, 0x00, sizeof(media_codec_output_buffer_info_t));

	/* check if we want to generate more frames */
	if (task->mr_ctx.max_file_duration > 0) {
		if ((int32_t)hb_mm_mx_compare_ts(&task->mx_ctx, task->video_buf.next_pts * SECOND_TO_MS,
			task->mr_ctx.max_file_duration, COMPARE_PTS_VIDEO_STANDARD) >= 0) {
			VLOG(INFO, "%s%02d Got enough file duration(%d) for video.\n", FILE_TAG, task->instIdx,
				task->mr_ctx.max_file_duration);
			task->finished = TRUE;
			(void)MRTaskCallUserCBLocked(task, (hb_s32)MR_EVENT_INFO,
				(hb_s32)MR_INFO_MAX_DURATION_REACHED, task->mr_ctx.max_file_duration);
			return ret;
		}
	}

	ret = hb_mm_mc_dequeue_output_buffer(&task->vcodec_ctx,
			codec_buf, &video_info, BUF_PRO_TIMEOUT);
	if (ret == 0) {
		hb_s64 fileSize;
		if (task->vcodec_ctx.video_enc_params.external_frame_buf != FALSE) {
			pthread_mutex_lock(&task->cam_buf_lock);
			for (uint32_t k=0; k < task->vcodec_ctx.video_enc_params.frame_buf_count; k++) {
				if (task->cam_buf[k].valid == TRUE &&
					task->cam_buf[k].src_idx == codec_buf->vstream_buf.src_idx) {
					if (task->cam_buf[k].released == TRUE) {
						task->cam_buf[k].released = FALSE; // means it's a new buffer
					} else {
						mr_free_vio_data(task, &task->cam_buf[k].buf);
						task->cam_buf[k].valid = FALSE;
						task->cam_buf[k].src_idx = -1;
					}
					break;
				}
			}
			(void)pthread_mutex_unlock(&task->cam_buf_lock);
		}

		(void)osal_memset((void *)&mxStream, 0x00, sizeof(mx_stream_t));
		mxStream.is_audio = 0;
		mxStream.vir_ptr = codec_buf->vstream_buf.vir_ptr;
		mxStream.phy_ptr = codec_buf->vstream_buf.phy_ptr;
		mxStream.size = codec_buf->vstream_buf.size;
		mxStream.pts = codec_buf->vstream_buf.pts;
		mxStream.is_key_frame = (video_info.video_stream_info.nalu_type
			== (int32_t)MC_H264_NALU_TYPE_I);
		fileSize = hb_mm_mx_get_file_size(&task->mx_ctx);
		if ((task->mr_ctx.max_file_size <= 0)
			|| ((fileSize + (int32_t)mxStream.size) <= task->mr_ctx.max_file_size)) {
			if (codec_buf->vstream_buf.stream_end &&
				codec_buf->vstream_buf.size == 0U) {
				ret = 0;
			} else {
				ret = hb_mm_mx_write_stream(&task->mx_ctx, &mxStream);
				if (ret) {
					VLOG(WARN, "%s%02d Fail to write video output stream: %d.\n",
						FILE_TAG, task->instIdx, ret);
				}
			}

			if (codec_buf->vstream_buf.stream_end != FALSE) {
				task->finished = TRUE;
			}
		} else {
			task->finished = TRUE;
		}
		ret2 = hb_mm_mc_queue_output_buffer(&task->vcodec_ctx,
				codec_buf, -1);
		if (ret2 != 0) {
			VLOG(WARN, "%s%02d Fail to queue video output stream: %d.\n",
				FILE_TAG, task->instIdx, ret2);
		}
		task->video_buf.next_pts = (int64_t)mxStream.pts + task->video_pts_interval;
		if (task->finished == TRUE) {
			(void)MRTaskCallUserCBLocked(task, (hb_s32)MR_EVENT_INFO,
				(hb_s32)MR_INFO_MAX_FILESIZE_REACHED, (hb_s32)fileSize);
		}
	} else if (ret == HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	} else {
		VLOG(ERR, "%s%02d Fail to dequeue video output stream: %d.\n", FILE_TAG, task->instIdx, ret);
	}

	return (ret != 0) ? ret : ret2;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static hb_s32 mr_write_audio_stream(MRTaskContext *task)
{
	hb_s32 ret = 0, ret2 = 0;
	media_codec_buffer_t *codec_buf;
	media_codec_output_buffer_info_t audio_info;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	codec_buf = &task->audio_buf.buf;
	(void)osal_memset((void *)&audio_info, 0x00, sizeof(media_codec_output_buffer_info_t));

	/* check if we want to generate more frames */
	if (task->mr_ctx.max_file_duration > 0) {
		if ((int32_t)hb_mm_mx_compare_ts(&task->mx_ctx, task->audio_buf.next_pts * SECOND_TO_MS,
			task->mr_ctx.max_file_duration, COMPARE_PTS_AUDIO_STANDARD) >= 0) {
			VLOG(INFO, "%s%02d Got enough file duration(%d) for audio.\n", FILE_TAG, task->instIdx,
				task->mr_ctx.max_file_duration);
			task->finished = TRUE;
			(void)MRTaskCallUserCBLocked(task, (hb_s32)MR_EVENT_INFO,
				(hb_s32)MR_INFO_MAX_DURATION_REACHED, task->mr_ctx.max_file_duration);
			return ret;
		}
	}
	ret = hb_mm_mc_dequeue_output_buffer(&task->acodec_ctx,
			codec_buf, &audio_info, BUF_PRO_TIMEOUT);
	if (ret == 0) {
		mx_stream_t mxStream;
		hb_s64 fileSize;
		(void)osal_memset((void *)&mxStream, 0x00, sizeof(mx_stream_t));
		mxStream.is_audio = 1;
		mxStream.vir_ptr = codec_buf->astream_buf.vir_ptr;
		mxStream.phy_ptr = codec_buf->astream_buf.phy_ptr;
		mxStream.size = codec_buf->astream_buf.size;
		mxStream.pts = (uint64_t)codec_buf->astream_buf.pts;
		fileSize = hb_mm_mx_get_file_size(&task->mx_ctx);
		if ((task->mr_ctx.max_file_size <= 0)
			|| ((fileSize + (int32_t)mxStream.size) <= task->mr_ctx.max_file_size)) {
			if(mxStream.size != 0U) {
				ret = hb_mm_mx_write_stream(&task->mx_ctx, &mxStream);
				if (ret != 0) {
					VLOG(WARN, "%s%02d Fail to write audio output stream: %d.\n",
						FILE_TAG, task->instIdx, ret);
				}
			} else {
				VLOG(WARN, "%s%02d Got invalid stream size(0).\n", FILE_TAG, task->instIdx);
			}
			if (codec_buf->astream_buf.stream_end != FALSE) {
				task->finished = TRUE;
			}
		} else {
			task->finished = TRUE;
		}

		ret2 = hb_mm_mc_queue_output_buffer(&task->acodec_ctx,
				codec_buf, -1);
		if (ret2 != 0) {
			VLOG(WARN, "%s%02d Fail to queue audio output stream: %d.\n",
				FILE_TAG, task->instIdx, ret2);
		}
		if ((int32_t)task->acodec_ctx.audio_enc_params.sample_fmt >= 0) {
			task->audio_buf.next_pts +=
				(hb_s64)task->acodec_ctx.audio_enc_params.frame_size
				/sample_fmt_size[task->acodec_ctx.audio_enc_params.sample_fmt];
		}
		if (task->finished == TRUE) {
			(void)MRTaskCallUserCBLocked(task, (hb_s32)MR_EVENT_INFO,
				(hb_s32)MR_INFO_MAX_FILESIZE_REACHED, (hb_s32)fileSize);
		}
	} else if (ret == HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	} else {
		VLOG(ERR, "%s%02d Fail to dequeue audio output stream: %d.\n", FILE_TAG, task->instIdx, ret);
	}

	return (ret != 0) ? ret : ret2;
}

static hb_s32 mr_write_stream(MRTaskContext *task)
{
	hb_s32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((task->video_valid == TRUE) && ((task->audio_valid != TRUE) ||
		((int32_t)hb_mm_mx_compare_ts(&task->mx_ctx, task->video_buf.next_pts,
				task->audio_buf.next_pts, COMPARE_PTS_VIDEO_AUDIO) <= 0))) {
		ret = mr_write_video_stream(task);
	} else if (task->audio_valid) {
		ret = mr_write_audio_stream(task);
	} else {
		VLOG(ERR, "%s%02d Nothing to write stream.\n", FILE_TAG, task->instIdx);
	}

	return ret;
}

static void *mr_muxing_thread(void *arg)
{
	hb_s32 ret;
	char tname[16] = {0};
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MRTaskContext *ctx = (MRTaskContext *)arg;

	if (ctx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return NULL;
	}
	(void)snprintf(tname, sizeof(tname), "mr_muxing-%d", ctx->instIdx);
#if defined(__linux__)
	prctl(PR_SET_NAME, tname);
#else
	pthread_setname_np(0, tname);
#endif
	VLOG(TRACE, "%s%02d Enter %s\n", FILE_TAG, ctx->instIdx, __FUNCTION__);

	// TODO(lei.zhu) move this to mr_muxer_start
	ret = hb_mm_mx_start(&ctx->mx_ctx);
	while ((ret == 0) && (ctx->stopping == FALSE) && (ctx->finished == FALSE) &&
		((ctx->video_valid == TRUE) || (ctx->audio_valid == TRUE))) {
		ret = mr_write_stream(ctx);
		if ((ret != 0) && (ctx->stopping == FALSE)) {
			VLOG(ERR, "%s%02d Fail to write stream:%d.\n", FILE_TAG, ctx->instIdx, ret);
			(void)MRTaskCallUserCBLocked(ctx, (hb_s32)MR_EVENT_ERROR,
				(hb_s32)MR_ERROR_MEDIA_MUXER, 0);
			break;
		}
		osal_msleep(THREAD_SCHED_TIME);	// To yield schedule
	}

	VLOG(INFO, "%s%02d Exit %s(ret=%d, stopping=%d, finished=%d)!\n",
		FILE_TAG, ctx->instIdx, __FUNCTION__, ret, ctx->stopping, ctx->finished);
	if (ctx->video_valid == TRUE) {
		ctx->video_buf.next_pts = 0;
	}
	if (ctx->audio_valid == TRUE) {
		ctx->audio_buf.next_pts = 0;
	}

	return NULL;
}

hb_s32 mr_muxer_start(MRTaskContext *task)
{
	hb_s32 ret = 0, thread_ret;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	thread_ret =
		pthread_create(&task->mux_thread, NULL, mr_muxing_thread, (void *)task);

	if (thread_ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to pthread_create ret(%d)\n", FILE_TAG, task->instIdx,
			__FUNCTION__, __LINE__, thread_ret);
		ret = HB_MEDIA_ERR_UNKNOWN;
	}

	return ret;
}

hb_s32 mr_muxer_release(MRTaskContext *task)
{
	hb_s32 ret;
	void *status;
	media_muxer_state_t muxer_state = MEDIA_MUXER_STATE_UNINITIALIZED;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (task->mux_thread != (pthread_t)0) {
		ret = pthread_join(task->mux_thread, &status);
		if (ret == 0) {
			task->mux_thread = 0;
		} else {
			VLOG(ERR, "%s%02d <%s:%d> Fail to pthread_join ret(%d)\n", FILE_TAG, task->instIdx,
				__FUNCTION__, __LINE__, ret);
		}
	}
	ret = hb_mm_mx_get_state(&task->mx_ctx, &muxer_state);
	if ((ret == 0) && (muxer_state != MEDIA_MUXER_STATE_UNINITIALIZED)) {
		ret = hb_mm_mx_stop(&task->mx_ctx);
	}

	return ret;
}
