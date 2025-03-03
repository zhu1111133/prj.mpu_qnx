// Copyright 2022, Inc.
// All rights reserved.

#include "multi_media_process.h"
#include "common_utils.h"
#include "buf_info_convert.h"
#include "iar_draw.h"
#include "bpu_process.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "dp_worker.h"

#ifdef ENABLE_DISPLAY
#include "idu_interface.h"
#endif

#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
tool_event_t *multi_media_event;
#endif

#define vio_test_pr_fmt(fmt) "[VIO TEST UTIL CODEC]:[%s][%d]" fmt, __func__, __LINE__

#define SET_BYTE(_p, _b) *_p++ = (unsigned char)_b;

#define SET_BUFFER(_p, _buf, _len) \
	memcpy(_p, _buf, _len);    \
	(_p) += (_len);

char mGlobalCodecName[MAX_CODEC_NUM][MAX_FILE_PATH] = {
	"h265", "h264", "flac", "aac", "adpcm", "g726", "alaw", "mulaw", "mjpeg", "jpeg",
};

#define ENABLE_WRITE_FILE
//#define ENABLE_FILE_DECODE_WRITE_FILE

extern char G_OUTPUT_PREFIX[];

int stopRecorder(MediaRecorderTestContext *mr_ctx)
{
	if (!mr_ctx || !mr_ctx->recorderCtx) {
		vio_gtest_dbg("%s Invalid parameters.\n", TAG);
		return -1;
	}

	//hb_mm_mr_stop(mr_ctx->recorderCtx);

	//hb_mm_mr_release(mr_ctx->recorderCtx);
	return 0;
}

static void media_recorder_event_listener(hb_s32 event_type, int event, int message, void *user)
{
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)user;
	if (!ctx || !ctx->recorderCtx) {
		vio_gtest_dbg("%s Invalid user data.\n", TAG);
		return;
	}

	vio_gtest_dbg("%s Received event %d(type=%d) and message %d.\n", TAG, event, event_type, message);
	if (event == MR_ERROR_GENERAL || event == MR_ERROR_AUDIO_CODEC || event == MR_ERROR_VIDEO_CODEC ||
	    event == MR_ERROR_MEDIA_MUXER) {
		ctx->error = 1;
		ctx->terminate = 1;
		vio_gtest_dbg("%s Try to stop the process due to error.\n", TAG);
	} else if (event == MR_INFO_MAX_DURATION_REACHED || event == MR_INFO_MAX_FILESIZE_REACHED) {
		ctx->terminate = 1;
		vio_gtest_dbg("%s Try to stop the process.\n", TAG);
	}
}

int startRecorder(MediaRecorderTestContext *mr_ctx)
{
	#if  0
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "_smoke.mp4";
	int mr_ret = 0;
	// Setup recorder context
	mr_video_encoder_params_t video_enc;
	media_recorder_context_t *recorderCtx = NULL;

	if (!mr_ctx || !mr_ctx->recorderCtx) {
		vio_gtest_dbg("%s Invalid parameters.\n", TAG);
		return -1;
	}
	recorderCtx = mr_ctx->recorderCtx;
	memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));
	snprintf(outputFileName, MAX_FILE_PATH * 4, "%s%s_%d%s", mr_ctx->video_output_prefix,
		 mGlobalCodecName[mr_ctx->testCodec], mr_ctx->pipeline, outputSuffix);

	recorderCtx->output_file_name = outputFileName;
	recorderCtx->output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
	recorderCtx->max_file_duration = mr_ctx->duration;
	recorderCtx->max_file_size = 0;

	mr_ret = hb_mm_mr_initialize(recorderCtx);
	if (mr_ret) {
		vio_gtest_dbg("%s Failed to initialize media recorder.\n", TAG);
		return -1;
	}

	mr_ret = hb_mm_mr_set_listener(recorderCtx, media_recorder_event_listener, mr_ctx);
	if (mr_ret) {
		hb_mm_mr_release(recorderCtx);
		vio_gtest_dbg("%s Failed to set media recorder listener.\n", TAG);
		return -1;
	}

	mr_ret = hb_mm_mr_set_camera_pym(recorderCtx, mr_ctx->pipeline, mr_ctx->channel_id, mr_ctx->pym_layer_id);
	if (mr_ret) {
		hb_mm_mr_release(recorderCtx);
		vio_gtest_dbg("%s Failed to set camera.\n", TAG);
		return -1;
	}

	mr_ret = hb_mm_mr_get_mr_video_source(recorderCtx, &video_enc);
	if (mr_ret) {
		hb_mm_mr_release(recorderCtx);
		vio_gtest_dbg("%s Failed to get video source.\n", TAG);
		return -1;
	}
	switch (mr_ctx->testCameraRotate) {
	case 0:
		video_enc.rot_degree = MC_CCW_0;
		break;
	case 90:
		video_enc.rot_degree = MC_CCW_90;
		break;
	case 180:
		video_enc.rot_degree = MC_CCW_180;
		break;
	case 270:
		video_enc.rot_degree = MC_CCW_270;
		break;
	default:
		video_enc.rot_degree = MC_CCW_0;
		break;
	}

	video_enc.frame_rate = mr_ctx->fps;
	video_enc.bit_rate = 5000; //kbps
	if (mr_ctx->testCodec == TEST_CODEC_ID_H265) {
		video_enc.codec_id = MEDIA_CODEC_ID_H265;
	} else if (mr_ctx->testCodec == TEST_CODEC_ID_H264) {
		video_enc.codec_id = MEDIA_CODEC_ID_H264;
	} else {
		vio_gtest_dbg("%s Invalid codec id(%d). Should be [%d, %d]. Using %d to do "
			      "encoding\n",
			      TAG, mr_ctx->testCodec, TEST_CODEC_ID_H265, TEST_CODEC_ID_H264, TEST_CODEC_ID_H265);
		mr_ctx->testCodec = TEST_CODEC_ID_H265;
		video_enc.codec_id = MEDIA_CODEC_ID_H265;
	}
	video_enc.intra_period = 30;
	video_enc.mir_direction = MC_DIRECTION_NONE;
	video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
	mr_ret = hb_mm_mr_set_mr_video_source(recorderCtx, &video_enc);
	if (mr_ret) {
		hb_mm_mr_release(recorderCtx);
		vio_gtest_dbg("%s Failed to set media recorder video source.\n", TAG);
		return -1;
	}

	mr_ret = hb_mm_mr_configure(recorderCtx);
	if (mr_ret) {
		hb_mm_mr_release(recorderCtx);
		vio_gtest_dbg("%s Failed to configure media recorder.\n", TAG);
		return -1;
	}

	mr_ret = hb_mm_mr_prepare(recorderCtx);
	if (mr_ret) {
		hb_mm_mr_release(recorderCtx);
		vio_gtest_dbg("%s Failed to prepare media recorder.\n", TAG);
		return -1;
	}

	mr_ret = hb_mm_mr_start(recorderCtx);
	if (mr_ret) {
		hb_mm_mr_release(recorderCtx);
		vio_gtest_dbg("%s Failed to start media recorder.\n", TAG);
		return -1;
	}

	vio_gtest_dbg("%s Success to start media recorder.\n", TAG);
	#endif
	return 0;
}

static int get_vio_img_from_post(VIO_DATA_TYPE_E chn_type, PYM_LAYER_TYPE pym_layer, buf_trans_controler *buf_ctl,
				 hb_vio_buffer_t *data)
{
	if (buf_ctl == NULL || data == NULL || chn_type != HB_VIO_PYM_DATA_V3 || pym_layer >= PYM_INVAILD_DATA ||
	    pym_layer < PYM_DS0_DATA) {
		vio_gtest_dbg("%s invaild param set. pym_layer %d chn_type %d\n", TAG, pym_layer, chn_type);
		return -1;
	}

	if (chn_type != buf_ctl->data_type) {
		vio_gtest_dbg("%s invaild buf_ctl type %d != chn_type %d\n", TAG, buf_ctl->data_type, chn_type);
		return -1;
	}

	int ret = 0;
	queue_node_t *buf_node = NULL;
	pym_buffer_v3_t *pym_data;

	struct timeval time_now;
	struct timeval time_update;

	int64_t time_start_ms;
	int64_t time_update_ms;
	int64_t timeout = 50000; //5s

	gettimeofday(&time_now, NULL);
	time_start_ms = time_now.tv_sec * 1000 + time_now.tv_usec / 1000;
	gettimeofday(&time_update, NULL);
	time_update_ms = time_update.tv_sec * 1000 + time_update.tv_usec / 1000;

	while ((time_update_ms - time_start_ms < timeout)) {
		if (buf_node == NULL) {
			buf_ctl_en_lock(buf_ctl);
			buf_node = (queue_node_t *)pop_queue(buf_ctl, READY);
			if (buf_node != NULL) {
				buf_ctl->queued_count[PROCESS]++; //JUST FOR COUNT
			}
			buf_ctl_un_lock(buf_ctl);
		} else {
			break;
		}
		usleep(TEST_SLEEP_TIME);
		gettimeofday(&time_update, NULL);
		time_update_ms = time_update.tv_sec * 1000 + time_update.tv_usec / 1000;
	}

	if (buf_node != NULL) {
		pym_data = &(buf_node->pym_buf_v3);
		ret = get_img_info_from_pym(pym_layer, pym_data, data);

		if (ret < 0) {
			buf_ctl_en_lock(buf_ctl);
			push_queue(buf_ctl, &(buf_node->node), READY);
			buf_ctl_un_lock(buf_ctl);
			vio_gtest_dbg("get_img_info_from_pym failed in post get.s put back ready data.\n");
			return -1;
		}

		pym_data = &buf_node->pym_buf_v3;
		data->img_addr.addr[2] = (char *)buf_node; //force keep the buf ctl node info for return
		//vio_gtest_dbg("========= PRIVATE buf_node %p check inner ==============\n", buf_node);
	} else {
		vio_gtest_dbg("GET pym ready buf failed in time %lu\n", timeout);
		ret = -1;
	}
	return ret;
}

static int free_vio_img_to_post(uint32_t pipeline, buf_trans_controler *buf_ctl, hb_vio_buffer_t *data)
{
	if (data == NULL || buf_ctl == NULL) {
		vio_gtest_dbg("free_vio_img_to_post == > invaild param set\n");
		return -1;
	}
	if (data->img_info.data_type != HB_VIO_PYM_DATA_V3) {
		vio_gtest_dbg("invaild data type set\n");
		return -1;
	}
	pym_buffer_v3_t *pym_buf = NULL;
	queue_node_t *buf_node = (queue_node_t *)data->img_addr.addr[2];
	if (buf_node == NULL) {
		vio_gtest_dbg("invaild buf info for buf ctl free\n");
		return -1;
	}

	buf_ctl_en_lock(buf_ctl);

	push_queue(buf_ctl, &(buf_node->node), DONE);
	pym_buf = &buf_node->pym_buf_v3;
	buf_ctl->queued_count[PROCESS]--;

	vio_gtest_dbg("PYM READY trans to DONE(process done) "
		      "pipe(%u) frame(%d) buf_idx(%d) done(FREE_Q %d READY_Q %d PROCESS %d DONE_Q %d).\n",
		      pipeline, pym_buf->pym_img_info.frame_id, pym_buf->pym_img_info.buf_index,
		      buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY], buf_ctl->queued_count[PROCESS],
		      buf_ctl->queued_count[DONE]);

	while (!vio_test_list_empty(&buf_ctl->buf_queue[DONE])) {
		queue_node_t *buf_node = (queue_node_t *)pop_queue(buf_ctl, DONE);
		if (buf_node != NULL) {
			pym_buf = &buf_node->pym_buf_v3;
			hb_vio_free_pymbuf(pipeline, pym_buf->pym_img_info.data_type, pym_buf);
			push_queue(buf_ctl, &(buf_node->node), FREE);

			vio_gtest_dbg(
				"PYM DONE trans to FREE "
				"Put pipe(%u)data type(%d)(%s)frame(%d) buf_idx(%d) done(FREE_Q %d READY_Q %d PROCESS %d DONE_Q %d).\n",
				pipeline, pym_buf->pym_img_info.data_type, buf_name[pym_buf->pym_img_info.data_type],
				pym_buf->pym_img_info.frame_id, pym_buf->pym_img_info.buf_index,
				buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
				buf_ctl->queued_count[PROCESS], buf_ctl->queued_count[DONE]);
		}
	}
	buf_ctl_un_lock(buf_ctl);
	return 0;
}

static int get_vio_img_from_pym(uint32_t pipeline, VIO_DATA_TYPE_E chn_type, PYM_LAYER_TYPE pym_layer,
				hb_vio_buffer_t *data)
{
	int vio_ret = -1;
	if (data == NULL || pym_layer >= PYM_INVAILD_DATA || pym_layer < PYM_DS0_DATA ||
	    chn_type != HB_VIO_PYM_DATA_V3) {
		vio_gtest_dbg("invaild param set. pym_layer%d， chn_type%d", pym_layer, chn_type);
		return -1;
	}

	pym_buffer_v3_t pym_data;
	if (chn_type == HB_VIO_PYM_DATA_V3) {
		vio_gtest_dbg("hb_vio_get_data in CODEC start.\n");
		vio_ret = hb_vio_get_data(pipeline, chn_type, &pym_data);
		if (vio_ret < 0) {
			return -1;
		}
		vio_gtest_dbg("hb_vio_get_data in CODEC done.\n");

		vio_ret = get_img_info_from_pym(pym_layer, &pym_data, data);
		if (vio_ret < 0) {
			vio_gtest_dbg("get_img_info_from_pym layer %d failed.\n", (int)pym_layer);
			vio_ret = -1;
		}
	} else {
		vio_gtest_dbg("not support buf type%d.\n", (int)chn_type);
		vio_ret = -1;
	}
	return vio_ret;
}

static int free_vio_img_to_pym(uint32_t pipeline, hb_vio_buffer_t *data)
{
	int ret = -1;

	if (data == NULL) {
		vio_gtest_dbg("free_vio_img_to_pym== > invaild param set\n");
		return -1;
	}
	if (data->img_info.data_type != HB_VIO_PYM_DATA_V3) {
		vio_gtest_dbg("invaild data type set\n");
		return -1;
	}
	pym_buffer_v3_t tmp_buf;
	memset(&tmp_buf, 0x00, sizeof(pym_buffer_v3_t));
	tmp_buf.pym_img_info = data->img_info;
	ret = hb_vio_free_pymbuf(pipeline, HB_VIO_PYM_DATA_V3, &tmp_buf);
	if (ret < 0) {
		vio_gtest_dbg("hb_vio_free_pymbuf failed\n");
	}
	return ret;
}

static int get_pym_layer_info(uint32_t pipeline, PYM_LAYER_TYPE pym_layer, chn_img_info_t *info)
{
	int ret = -1;
	VIO_INFO_TYPE_E info_type = HB_VIO_PYM_V3_IMG_INFO;

	if (pipeline >= HB_VIO_PIPELINE_MAX || info == NULL || pym_layer < 0 || pym_layer >= HB_VIO_PYM_MAX_LAYER) {
		vio_gtest_dbg("Invalid pym_layer information.\n");
		return -1;
	}

	chn_img_info_t pym_info[HB_VIO_PYM_MAX_LAYER];
	memset(pym_info, 0x00, sizeof(pym_info));
	ret = hb_vio_get_param(pipeline, info_type, &pym_info);
	if (ret < 0) {
		vio_gtest_dbg("hb_vio_get_param failed\n");
		return ret;
	}
	vio_gtest_dbg("pym layer(%d)info.buf count %d size = %d x %d\n", (int)pym_layer, pym_info[pym_layer].buf_count,
		      pym_info[pym_layer].width, pym_info[pym_layer].height);
	memcpy(info, &pym_info[pym_layer], sizeof(chn_img_info_t));
	return ret;
}

static int send_video_data_to_hbplayer(const MediaRecorderTestContext *context,
				       const media_codec_output_buffer_info_t *info,
				       const media_codec_buffer_t *streamBuffer)
{
	if (context == NULL || info == NULL || streamBuffer == NULL) {
		vio_gtest_dbg("invaild codec param\n");
		return -1;
	}
	media_codec_context_t *enc_context = context->encCtx;
	if (enc_context == NULL) {
		vio_gtest_dbg("invaild enc_context param\n");
		return -1;
	}
#ifdef ENABLE_HBPLAYER
	uint32_t pipe_id = context->pipeline;

	pic_info_t hbplayer_info;
	memset(&hbplayer_info, 0, sizeof(pic_info_t));

	char *plane_addr = NULL;

	hbplayer_info.type = VIDEO_DATA;
	hbplayer_info.format = YUVNV12;
	hbplayer_info.format = H265;

	hbplayer_info.width = enc_context->video_enc_params.width;
	hbplayer_info.height = enc_context->video_enc_params.height;
	hbplayer_info.stride = enc_context->video_enc_params.width;

	hbplayer_info.frame_id = info->video_stream_info.frame_index;
	hbplayer_info.chn_id = 0;
	hbplayer_info.code_type = 1;

	plane_addr = streamBuffer->vstream_buf.vir_ptr;

	if (streamBuffer->vstream_buf.size == 0 || plane_addr == NULL) {
		vio_gtest_dbg("Pipe(%u)invaild codec frame %d addr %p size %u w x h = %d x %d stride %d\n", pipe_id,
			      hbplayer_info.frame_id, plane_addr, streamBuffer->vstream_buf.size, hbplayer_info.width,
			      hbplayer_info.height, hbplayer_info.stride);
		return -1;
	}
	hb_tool_send_video_pic(multi_media_event, &hbplayer_info, (void *)plane_addr, streamBuffer->vstream_buf.size);
	vio_gtest_info("Pipe(%u)codec frame %d addr %p size %u w x h = %d x %d stride %d, send hbplayer sucess\n",
		       pipe_id, hbplayer_info.frame_id, plane_addr, streamBuffer->vstream_buf.size, hbplayer_info.width,
		       hbplayer_info.height, hbplayer_info.stride);
#endif
	return 0;
}

static int read_capture_frame(MediaRecorderTestContext *ctx)
{
	int ret = 0;
	int vio_ret = 0;
	uint32_t j, k = 0;
	media_codec_context_t *vcodec_ctx;
	if (!ctx || !ctx->capEncCtx) {
		vio_gtest_dbg("%s Failed to read video frame.\n", TAG);
		return -1;
	}
	vcodec_ctx = ctx->capEncCtx;

	hb_vio_buffer_t data;
	buf_trans_controler *vpm_buf_ctl = NULL;
	if (ctx->vpm_context != NULL) {
		vpm_buf_ctl = ctx->vpm_context->buf_ctl[HB_VIO_PYM_DATA_V3];
	}
	if (ctx->use_post_buf == 1) {
		vio_ret = get_vio_img_from_post((VIO_DATA_TYPE_E)ctx->cap_channel_id,
						(PYM_LAYER_TYPE)ctx->cap_pym_layer_id, vpm_buf_ctl, &data);
	} else {
		vio_ret = get_vio_img_from_pym(ctx->pipeline, (VIO_DATA_TYPE_E)ctx->cap_channel_id,
					       (PYM_LAYER_TYPE)ctx->cap_pym_layer_id, &data);
	}

	if (vio_ret < 0) {
		vio_gtest_dbg("%s Failed to get vio data.\n", TAG);
		return -1;
	}
	media_codec_buffer_t inputBuffer;
	memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
	ret = hb_mm_mc_dequeue_input_buffer(vcodec_ctx, &inputBuffer, 30);
	if (!ret) {
		// Free the encoded camera source buffer
		pthread_mutex_lock(&ctx->cap_cam_buf_lock);
		for (k = 0; k < vcodec_ctx->video_enc_params.frame_buf_count; k++) {
			if (ctx->capCamBuf[k].valid && ctx->capCamBuf[k].src_idx == inputBuffer.vframe_buf.src_idx) {
				//hb_vio_free_ipubuf(ctx->pipeline, &ctx->capCamBuf[k].buf);
				if (ctx->use_post_buf == 1) {
					free_vio_img_to_post(ctx->cap_pipeline, vpm_buf_ctl, &(ctx->capCamBuf[k].buf));
				} else {
					free_vio_img_to_pym(ctx->cap_pipeline, &(ctx->capCamBuf[k].buf));
				}
				ctx->capCamBuf[k].valid = 0;
				ctx->capCamBuf[k].src_idx = -1;
				break;
			}
		}
		for (j = 0; j < 3; j++) {
			inputBuffer.vframe_buf.vir_ptr[j] = (hb_u8 *)data.img_addr.addr[j];
			inputBuffer.vframe_buf.phy_ptr[j] = data.img_addr.paddr[j];
			inputBuffer.vframe_buf.fd[j] = data.img_info.fd[j];
		}
		inputBuffer.vframe_buf.size = 0;
		for (j = 0; j < data.img_info.planeCount; j++) {
			inputBuffer.vframe_buf.size += data.img_info.size[j];
		}
		// store the input camera buffer info
		for (k = 0; k < vcodec_ctx->video_enc_params.frame_buf_count; k++) {
			if (!ctx->capCamBuf[k].valid) {
				ctx->capCamBuf[k].buf = data;
				ctx->capCamBuf[k].src_idx = inputBuffer.vframe_buf.src_idx;
				ctx->capCamBuf[k].valid = 1;
				break;
			}
		}
		pthread_mutex_unlock(&ctx->cap_cam_buf_lock);
		if (ctx->terminate) {
			vio_gtest_dbg("%s There is no more input data!\n", TAG);
			inputBuffer.vframe_buf.frame_end = 1;
			ctx->cap_encoder_thread_finished = 1;
		}
		ret = hb_mm_mc_queue_input_buffer(vcodec_ctx, &inputBuffer, -1);
		if (ret) {
			//hb_vio_free_ipubuf(ctx->cap_pipeline, &data);
			if (ctx->use_post_buf == 1) {
				free_vio_img_to_post(ctx->cap_pipeline, vpm_buf_ctl, &data);
			} else {
				free_vio_img_to_pym(ctx->cap_pipeline, &data);
			}
			vio_gtest_dbg("%s Failed to queue video input frame buffer: %d.\n", TAG, ret);
		}
	} else if (ctx->terminate) {
		//hb_vio_free_ipubuf(ctx->cap_pipeline, &data);
		if (ctx->use_post_buf == 1) {
			free_vio_img_to_post(ctx->cap_pipeline, vpm_buf_ctl, &data);
		} else {
			free_vio_img_to_pym(ctx->cap_pipeline, &data);
		}
		ret = 0;
		ctx->cap_encoder_thread_finished = 1;
	} else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		//hb_vio_free_ipubuf(ctx->cap_pipeline, &data);
		if (ctx->use_post_buf == 1) {
			free_vio_img_to_post(ctx->cap_pipeline, vpm_buf_ctl, &data);
		} else {
			free_vio_img_to_pym(ctx->cap_pipeline, &data);
		}
		ret = 0;
	} else {
		//hb_vio_free_ipubuf(ctx->cap_pipeline, &data);
		if (ctx->use_post_buf == 1) {
			free_vio_img_to_post(ctx->cap_pipeline, vpm_buf_ctl, &data);
		} else {
			free_vio_img_to_pym(ctx->cap_pipeline, &data);
		}
		vio_gtest_dbg("%s Failed to dequeue video input frame buffer: %d.\n", TAG, ret);
	}
	return ret;
}

static void *capture_encoder_thread(void *arg)
{
	hb_s32 ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		vio_gtest_dbg("%s Invalid argument!\n", TAG);
		return NULL;
	}

	while (!ret && !ctx->cap_encoder_thread_finished) {
		ret = read_capture_frame(ctx);
		if (ret) {
			vio_gtest_dbg("%s %s happens error!\n", TAG, __FUNCTION__);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("%s Exit %s(ret=%d, stopping=%d, capture finished=%d)!\n", TAG, __FUNCTION__, ret, ctx->terminate,
		      ctx->cap_encoder_thread_finished);
	return NULL;
}

int startCaptureEncoder(MediaRecorderTestContext *mr_ctx)
{
	int mc_ret = 0, thread_ret = 0;
	media_codec_context_t *vcodec_ctx;
	mc_video_codec_enc_params_t *enc_params;
	chn_img_info_t info;

	if (!mr_ctx || !mr_ctx->capEncCtx) {
		vio_gtest_dbg("%s Invalid parameters.\n", TAG);
		return -1;
	}
#ifdef ENABLE_WRITE_FILE
	char debugOutputFile[MAX_FILE_PATH];
	//coverity[overrun-buffer-arg:SUPPRESS]
	snprintf(debugOutputFile, MAX_FILE_PATH * 2, "%s/debugCapture.stream", G_OUTPUT_PREFIX);
	mr_ctx->capEncoderfp = fopen(debugOutputFile, "wb");
	if (!mr_ctx->capEncoderfp) {
		vio_gtest_dbg("%s Failed to open %s.\n", TAG, debugOutputFile);
	}
#endif

	// setup video encoder context
	vcodec_ctx = mr_ctx->capEncCtx;
	enc_params = &vcodec_ctx->video_enc_params;
	memset(&info, 0x00, sizeof(chn_img_info_t));

	mc_ret = get_pym_layer_info(mr_ctx->cap_pipeline, mr_ctx->cap_pym_layer_id, &info);
	if (mc_ret < 0) {
		vio_gtest_dbg("%s Failed to get camera information.\n", TAG);
		return -1;
	}

	if (info.buf_count <= 0 || info.format != MEM_PIX_FMT_NV12) {
		vio_gtest_dbg("%s Invalid IPU buffer count or format.\n", TAG);
		return -1;
	}
	if (mr_ctx->testCodec == TEST_CODEC_ID_MJPEG) {
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_MJPEG;
	} else if (mr_ctx->testCodec == TEST_CODEC_ID_JPEG) {
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_JPEG;
	} else {
		vio_gtest_dbg("%s Invalid codec id(%d). Should be [%d, %d]. "
			      "Using %d to do encoding.\n",
			      TAG, mr_ctx->testCodec, TEST_CODEC_ID_MJPEG, TEST_CODEC_ID_JPEG, TEST_CODEC_ID_MJPEG);
		mr_ctx->testCodec = TEST_CODEC_ID_MJPEG;
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_MJPEG;
	}
	vcodec_ctx->encoder = 1;
	enc_params->width = info.width;
	enc_params->height = info.height;
	enc_params->pix_fmt = (info.format == MEM_PIX_FMT_NV12) ? MC_PIXEL_FORMAT_NV12 : MC_PIXEL_FORMAT_YUV420P;
	enc_params->frame_buf_count = info.buf_count;
	enc_params->external_frame_buf = 1;
	enc_params->bitstream_buf_count = 5;
	switch (mr_ctx->testCameraRotate) {
	case 0:
		enc_params->rot_degree = MC_CCW_0;
		break;
	case 90:
		enc_params->rot_degree = MC_CCW_90;
		break;
	case 180:
		enc_params->rot_degree = MC_CCW_180;
		break;
	case 270:
		enc_params->rot_degree = MC_CCW_270;
		break;
	default:
		enc_params->rot_degree = MC_CCW_0;
		break;
	}

	if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_MJPEG) {
		enc_params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		mc_ret = hb_mm_mc_get_rate_control_config(vcodec_ctx, &enc_params->rc_params);
		if (mc_ret) {
			vio_gtest_dbg("%s Failed to get rate control config.\n", TAG);
			return -1;
		}
	}

	// Allocate camera information buffer
	mr_ctx->capCamBuf =
		(MRCameraBuffer *)malloc(vcodec_ctx->video_enc_params.frame_buf_count * sizeof(MRCameraBuffer));
	if (!mr_ctx->capCamBuf) {
		vio_gtest_dbg("%s Failed to allocate camera buffer!\n", TAG);
		return -1;
	}
	memset(mr_ctx->capCamBuf, 0x00, vcodec_ctx->video_enc_params.frame_buf_count * sizeof(MRCameraBuffer));
	pthread_mutex_init(&mr_ctx->cap_cam_buf_lock, NULL);

	// initialize media codec
	mc_ret = hb_mm_mc_initialize(vcodec_ctx);
	if (mc_ret) {
		return -1;
	}

	mc_ret = hb_mm_mc_configure(vcodec_ctx);
	if (mc_ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	mc_av_codec_startup_params_t startup_params;
	startup_params.video_enc_startup_params.receive_frame_number = 0;
	mc_ret = hb_mm_mc_start(vcodec_ctx, &startup_params);
	if (mc_ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	if ((thread_ret = pthread_create(&mr_ctx->capture_encoder_thread, NULL, capture_encoder_thread, mr_ctx)) != 0) {
		vio_gtest_dbg("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		hb_mm_mc_stop(vcodec_ctx);
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	return 0;
}

int stopCaptureEncoder(MediaRecorderTestContext *mr_ctx)
{
	int ret = 0;
	void *status;
	if (!mr_ctx || !mr_ctx->capEncCtx) {
		vio_gtest_dbg("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->capture_encoder_thread) {
		if ((ret = pthread_join(mr_ctx->capture_encoder_thread, &status)) == 0) {
			mr_ctx->capture_encoder_thread = 0;
		} else {
			vio_gtest_dbg("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

	hb_mm_mc_stop(mr_ctx->capEncCtx);

	ret = hb_mm_mc_release(mr_ctx->capEncCtx);

	if (mr_ctx->capCamBuf) {
		free(mr_ctx->capCamBuf);
	}
	pthread_mutex_destroy(&mr_ctx->cap_cam_buf_lock);
#ifdef ENABLE_WRITE_FILE
	if (mr_ctx->capEncoderfp)
		fclose(mr_ctx->capEncoderfp);
#endif
	return ret;
}

static int save_capture_stream(MediaRecorderTestContext *ctx)
{
	int ret = 0;
	media_codec_context_t *capEncCtx;
	if (!ctx || !ctx->capEncCtx) {
		vio_gtest_dbg("%s Failed to read video stream.\n", TAG);
		return -1;
	}
	capEncCtx = ctx->capEncCtx;

	media_codec_buffer_t streamBuffer;
	memset(&streamBuffer, 0x00, sizeof(media_codec_buffer_t));
	ret = hb_mm_mc_dequeue_output_buffer(capEncCtx, &streamBuffer, NULL, 30);
	if (!ret) {
		media_codec_buffer_t inputBuffer;
		memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
		if (ctx->testCodec == TEST_CODEC_ID_MJPEG && ctx->saveCapFp) {
			fwrite(streamBuffer.vstream_buf.vir_ptr, 1, streamBuffer.vstream_buf.size, ctx->saveCapFp);
		} else {
			static int64_t frameIdx = 0;
			FILE *fp = NULL;
			char outputFileName[MAX_FILE_PATH];
			char outputSuffix[MAX_FILE_PATH] = ".jpg";
			//coverity[overrun-buffer-arg:SUPPRESS]
			snprintf(outputFileName, MAX_FILE_PATH * 4, "%s%s_smoke%ld%s", ctx->video_output_prefix,
				 mGlobalCodecName[ctx->testCodec], frameIdx++, outputSuffix);
			fp = fopen(outputFileName, "wb");
			if (!fp) {
				printf("%s Failed to open %s.\n", TAG, outputFileName);
			} else {
				fwrite(streamBuffer.vstream_buf.vir_ptr, 1, streamBuffer.vstream_buf.size, fp);
				fclose(fp);
			}
		}

		ret = hb_mm_mc_queue_output_buffer(capEncCtx, &streamBuffer, -1);
		if (ret) {
			vio_gtest_dbg("%s Failed to queue video output stream: %d.\n", TAG, ret);
		}
		pthread_mutex_lock(&ctx->cap_cam_buf_lock);
		for (uint32_t k = 0; k < capEncCtx->video_enc_params.frame_buf_count; k++) {
			if (ctx->capCamBuf[k].valid && ctx->capCamBuf[k].src_idx == streamBuffer.vstream_buf.src_idx) {
				//hb_vio_free_ipubuf(ctx->pipeline, &(ctx->capCamBuf[k].buf));
				free_vio_img_to_pym(ctx->cap_pipeline, &(ctx->capCamBuf[k].buf));
				ctx->capCamBuf[k].valid = 0;
				ctx->capCamBuf[k].src_idx = -1;
				break;
			}
		}
		pthread_mutex_unlock(&ctx->cap_cam_buf_lock);
		if (ctx->terminate || streamBuffer.vstream_buf.stream_end) {
			vio_gtest_dbg("%s There is no more input data!\n", TAG);
			inputBuffer.vframe_buf.frame_end = 1;
			ctx->save_capture_thread_finished = 1;
		}
	} else if (ctx->terminate) {
		ctx->save_capture_thread_finished = 1;
		ret = 0;
	} else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	} else {
		vio_gtest_dbg("%s Failed to dequeue video output stream buffer: %d.\n", TAG, ret);
	}

	if (ctx->save_capture_thread_finished) {
		pthread_mutex_lock(&ctx->cap_cam_buf_lock);
		for (uint32_t k = 0; k < capEncCtx->video_enc_params.frame_buf_count; k++) {
			if (ctx->capCamBuf[k].valid) {
				//hb_vio_free_ipubuf(ctx->pipeline, &(ctx->capCamBuf[k].buf));
				free_vio_img_to_pym(ctx->cap_pipeline, &(ctx->capCamBuf[k].buf));
				ctx->capCamBuf[k].valid = 0;
				ctx->capCamBuf[k].src_idx = -1;
			}
		}
		pthread_mutex_unlock(&ctx->cap_cam_buf_lock);
	}
	return ret;
}

static void *save_capture_thread(void *arg)
{
	int ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		vio_gtest_dbg("%s Invalid argument!\n", TAG);
		return NULL;
	}

	while (!ret && !ctx->save_capture_thread_finished) {
		ret = save_capture_stream(ctx);
		if (ret) {
			vio_gtest_dbg("%s %s happens error!\n", TAG, __FUNCTION__);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n", TAG, __FUNCTION__, ret, ctx->terminate,
		      ctx->save_capture_thread_finished);
	return NULL;
}

int startSaveCapture(MediaRecorderTestContext *mr_ctx)
{
	int thread_ret = 0;
	char outputFileName[MAX_FILE_PATH];

	if (!mr_ctx || !mr_ctx->capEncCtx) {
		vio_gtest_dbg("%s Invalid parameters.\n", TAG);
		return -1;
	}

	if (mr_ctx->testCodec == TEST_CODEC_ID_MJPEG) {
		char outputSuffix[MAX_FILE_PATH] = "_smoke.mjpeg";
		//coverity[overrun-buffer-arg:SUPPRESS]
		snprintf(outputFileName, MAX_FILE_PATH * 3, "%s%s%s", mr_ctx->video_output_prefix,
			 mGlobalCodecName[mr_ctx->testCodec], outputSuffix);
		mr_ctx->saveCapFp = fopen(outputFileName, "wb");
		if (!mr_ctx->saveCapFp) {
			vio_gtest_dbg("%s Failed to open %s.\n", TAG, outputFileName);
			return -1;
		}
	}
	if ((thread_ret = pthread_create(&mr_ctx->save_capture_thread, NULL, save_capture_thread, mr_ctx)) != 0) {
		vio_gtest_dbg("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		return -1;
	}
	return 0;
}

int stopSaveCapture(MediaRecorderTestContext *mr_ctx)
{
	int ret = 0;
	void *status;
	if (!mr_ctx || !mr_ctx->capEncCtx) {
		vio_gtest_dbg("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->save_capture_thread) {
		if ((ret = pthread_join(mr_ctx->save_capture_thread, &status)) == 0) {
			mr_ctx->save_capture_thread = 0;
		} else {
			vio_gtest_dbg("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

	if (mr_ctx->testCodec == TEST_CODEC_ID_MJPEG) {
		if (mr_ctx->saveCapFp) {
			fclose(mr_ctx->saveCapFp);
		}
	}
	return ret;
}

static int read_capture_stream(MediaRecorderTestContext *ctx)
{
	int ret = 0, ret2 = 0;
	media_codec_context_t *capEncCtx;
	media_codec_context_t *capDecCtx;
	int readDone = 0;
	if (!ctx || !ctx->capEncCtx || !ctx->capDecCtx) {
		vio_gtest_dbg("%s Failed to read video stream.\n", TAG);
		return -1;
	}
	capEncCtx = ctx->capEncCtx;
	capDecCtx = ctx->capDecCtx;

	media_codec_buffer_t streamBuffer;
	memset(&streamBuffer, 0x00, sizeof(media_codec_buffer_t));
	ret = hb_mm_mc_dequeue_output_buffer(capEncCtx, &streamBuffer, NULL, 30);
	if (!ret) {
		media_codec_buffer_t inputBuffer;
		memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
		while (!ret && !readDone && !ctx->terminate && !ctx->cap_decoder_thread_finished) {
			ret = hb_mm_mc_dequeue_input_buffer(capDecCtx, &inputBuffer, 30);
			if (!ret) {
#ifdef ENABLE_WRITE_FILE
				if (ctx->capEncoderfp) {
					fwrite(streamBuffer.vstream_buf.vir_ptr, 1, streamBuffer.vstream_buf.size,
					       ctx->capEncoderfp);
				}
#endif
				memcpy(inputBuffer.vstream_buf.vir_ptr, streamBuffer.vstream_buf.vir_ptr,
				       streamBuffer.vstream_buf.size);
				inputBuffer.vstream_buf.size = streamBuffer.vstream_buf.size;
				ret = hb_mm_mc_queue_output_buffer(capEncCtx, &streamBuffer, -1);
				if (ret) {
					printf("%s Failed to queue video output stream: %d.\n", TAG, ret);
				}
				pthread_mutex_lock(&ctx->cap_cam_buf_lock);
				for (uint32_t k = 0; k < capEncCtx->video_enc_params.frame_buf_count; k++) {
					if (ctx->capCamBuf[k].valid &&
					    ctx->capCamBuf[k].src_idx == streamBuffer.vstream_buf.src_idx) {
						//hb_vio_free_ipubuf(ctx->pipeline, &(ctx->capCamBuf[k].buf));
						free_vio_img_to_pym(ctx->cap_pipeline, &(ctx->capCamBuf[k].buf));
						ctx->capCamBuf[k].valid = 0;
						ctx->capCamBuf[k].src_idx = -1;
						break;
					}
				}
				pthread_mutex_unlock(&ctx->cap_cam_buf_lock);
				if (ctx->terminate || streamBuffer.vstream_buf.stream_end) {
					printf("%s There is no more input data!\n", TAG);
					inputBuffer.vframe_buf.frame_end = 1;
					ctx->cap_decoder_thread_finished = 1;
				}
				ret2 = hb_mm_mc_queue_input_buffer(capDecCtx, &inputBuffer, -1);
				if (ret2) {
					printf("%s Failed to queue video input stream buffer: %d.\n", TAG, ret2);
				}
				readDone = 1;
			} else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
				ret = 0;
			} else {
				printf("%s Failed to dequeue video input stream buffer: %d.\n", TAG, ret);
				readDone = 1;
			}
		}
	} else if (ctx->terminate) {
		ctx->cap_decoder_thread_finished = 1;
		ret = 0;
	} else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	} else {
		printf("%s Failed to dequeue video output stream buffer: %d.\n", TAG, ret);
	}

	if (ctx->cap_decoder_thread_finished) {
		pthread_mutex_lock(&ctx->cap_cam_buf_lock);
		for (uint32_t k = 0; k < capEncCtx->video_enc_params.frame_buf_count; k++) {
			if (ctx->capCamBuf[k].valid) {
				//hb_vio_free_ipubuf(ctx->pipeline, &(ctx->capCamBuf[k].buf));
				free_vio_img_to_pym(ctx->cap_pipeline, &(ctx->capCamBuf[k].buf));
				ctx->capCamBuf[k].valid = 0;
				ctx->capCamBuf[k].src_idx = -1;
			}
		}
		pthread_mutex_unlock(&ctx->cap_cam_buf_lock);
	}

	return ret ? ret : ret2;
}

static void *capture_decoder_thread(void *arg)
{
	int ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		printf("%s Invalid argument!\n", TAG);
		return NULL;
	}

	while (!ret && !ctx->cap_decoder_thread_finished) {
		ret = read_capture_stream(ctx);
		if (ret) {
			printf("%s %s happens error!\n", TAG, __FUNCTION__);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
		usleep(TEST_SLEEP_TIME);
	}

	printf("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n", TAG, __FUNCTION__, ret, ctx->terminate,
	       ctx->cap_decoder_thread_finished);
	return NULL;
}

int startCaptureDecoder(MediaRecorderTestContext *mr_ctx)
{
	int mc_ret = 0, thread_ret = 0;
	media_codec_context_t *vcodec_ctx;
	mc_video_codec_dec_params_t *dec_params;
	chn_img_info_t info;

	if (!mr_ctx || !mr_ctx->capDecCtx) {
		printf("%s Invalid parameters.\n", TAG);
		return -1;
	}
	vcodec_ctx = mr_ctx->capDecCtx;
	dec_params = &vcodec_ctx->video_dec_params;

	memset(&info, 0x00, sizeof(chn_img_info_t));

	mc_ret = get_pym_layer_info(mr_ctx->cap_pipeline, mr_ctx->cap_pym_layer_id, &info);
	if (mc_ret < 0) {
		printf("%s Failed to get camera information.\n", TAG);
		return -1;
	}

	if (info.buf_count <= 0 || info.format != MEM_PIX_FMT_NV12) {
		printf("%s Invalid IPU buffer count or format.\n", TAG);
		return -1;
	}

	if (mr_ctx->testCodec == TEST_CODEC_ID_MJPEG) {
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_MJPEG;
	} else if (mr_ctx->testCodec == TEST_CODEC_ID_JPEG) {
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_JPEG;
	} else {
		printf("%s Invalid codec id(%d). Should be [%d, %d]. "
		       "Using %d to do decoding.\n",
		       TAG, mr_ctx->testCodec, TEST_CODEC_ID_MJPEG, TEST_CODEC_ID_JPEG, TEST_CODEC_ID_MJPEG);
		mr_ctx->testCodec = TEST_CODEC_ID_MJPEG;
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_MJPEG;
	}
	vcodec_ctx->encoder = 0;
	dec_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	dec_params->bitstream_buf_size = (info.width * info.height * 3 / 2 + 0x3ff) & ~0x3ff;
	dec_params->bitstream_buf_count = 5;
	dec_params->frame_buf_count = 5;
	if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_MJPEG) {
		dec_params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		dec_params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	} else {
		dec_params->jpeg_dec_config.frame_crop_enable = 0;
		dec_params->jpeg_dec_config.rot_degree = MC_CCW_0;
		dec_params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	}

	// initialize media codec
	mc_ret = hb_mm_mc_initialize(vcodec_ctx);
	if (mc_ret) {
		return -1;
	}

	mc_ret = hb_mm_mc_configure(vcodec_ctx);
	if (mc_ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	mc_ret = hb_mm_mc_start(vcodec_ctx, NULL);
	if (mc_ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	if ((thread_ret = pthread_create(&mr_ctx->capture_decoder_thread, NULL, capture_decoder_thread, mr_ctx)) != 0) {
		printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		hb_mm_mc_stop(vcodec_ctx);
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	return 0;
}

int stopCaptureDecoder(MediaRecorderTestContext *mr_ctx)
{
	int ret = 0;
	void *status;
	if (!mr_ctx || !mr_ctx->capDecCtx) {
		printf("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->capture_decoder_thread) {
		if ((ret = pthread_join(mr_ctx->capture_decoder_thread, &status)) == 0) {
			mr_ctx->capture_decoder_thread = 0;
		} else {
			printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

	hb_mm_mc_stop(mr_ctx->capDecCtx);

	ret = hb_mm_mc_release(mr_ctx->capDecCtx);

	return ret;
}

static int read_video_frame(MediaRecorderTestContext *ctx)
{
	int ret = 0;
	int vio_ret = 0;
	uint32_t j, k = 0;
	media_codec_context_t *vcodec_ctx;
	if (!ctx || !ctx->encCtx) {
		vio_gtest_dbg("%s Failed to read video frame.\n", TAG);
		return -1;
	}
	vcodec_ctx = ctx->encCtx;

	hb_vio_buffer_t data;
	buf_trans_controler *vpm_buf_ctl = NULL;
	if (ctx->vpm_context != NULL) {
		vpm_buf_ctl = ctx->vpm_context->buf_ctl[HB_VIO_PYM_DATA_V3];
	}

	if (ctx->use_post_buf == 1) {
		vio_ret = get_vio_img_from_post((VIO_DATA_TYPE_E)ctx->channel_id, (PYM_LAYER_TYPE)ctx->pym_layer_id,
						vpm_buf_ctl, &data);
	} else {
		vio_ret = get_vio_img_from_pym(ctx->pipeline, (VIO_DATA_TYPE_E)ctx->channel_id,
					       (PYM_LAYER_TYPE)ctx->pym_layer_id, &data);
	}

	if (vio_ret < 0) {
		vio_gtest_dbg("%s Failed to get vio data.\n", TAG);
		return -1;
	}

	vio_gtest_dbg("%s Go hb_mm_mc_dequeue_input_buffer.\n", TAG);

	media_codec_buffer_t inputBuffer;
	memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
	ret = hb_mm_mc_dequeue_input_buffer(vcodec_ctx, &inputBuffer, 30);
	if (!ret) {
		// Free the encoded camera source buffer
		pthread_mutex_lock(&ctx->cam_buf_lock);
		for (k = 0; k < vcodec_ctx->video_enc_params.frame_buf_count; k++) {
			if (ctx->camBuf[k].valid && ctx->camBuf[k].src_idx == inputBuffer.vframe_buf.src_idx) {
				if (ctx->use_post_buf == 1) {
					free_vio_img_to_post(ctx->pipeline, vpm_buf_ctl, &(ctx->camBuf[k].buf));
				} else {
					free_vio_img_to_pym(ctx->pipeline, &(ctx->camBuf[k].buf));
				}
				ctx->camBuf[k].valid = 0;
				ctx->camBuf[k].src_idx = -1;
				break;
			}
		}
		for (j = 0; j < 3; j++) {
			inputBuffer.vframe_buf.vir_ptr[j] = (hb_u8 *)data.img_addr.addr[j];
			inputBuffer.vframe_buf.phy_ptr[j] = data.img_addr.paddr[j];
			inputBuffer.vframe_buf.fd[j] = data.img_info.fd[j];
		}
		inputBuffer.vframe_buf.size = 0;
		for (j = 0; j < data.img_info.planeCount; j++) {
			inputBuffer.vframe_buf.size += data.img_info.size[j];
		}

		// store the input camera buffer info
		for (k = 0; k < vcodec_ctx->video_enc_params.frame_buf_count; k++) {
			if (!ctx->camBuf[k].valid) {
				ctx->camBuf[k].buf = data;
				ctx->camBuf[k].src_idx = inputBuffer.vframe_buf.src_idx;
				ctx->camBuf[k].valid = 1;
				break;
			}
		}
		pthread_mutex_unlock(&ctx->cam_buf_lock);
		if (ctx->terminate) {
			vio_gtest_dbg("%s There is no more input data!\n", TAG);
			inputBuffer.vframe_buf.frame_end = 1;
			ctx->encoder_thread_finished = 1;
		}
		ret = hb_mm_mc_queue_input_buffer(vcodec_ctx, &inputBuffer, -1);
		if (ret) {
			if (ctx->use_post_buf == 1) {
				free_vio_img_to_post(ctx->pipeline, vpm_buf_ctl, &data);
			} else {
				free_vio_img_to_pym(ctx->pipeline, &data);
			}
			vio_gtest_dbg("%s Failed to queue video input frame buffer: %d.\n", TAG, ret);
		}
	} else if (ctx->terminate) {
		if (ctx->use_post_buf == 1) {
			free_vio_img_to_post(ctx->pipeline, vpm_buf_ctl, &data);
		} else {
			free_vio_img_to_pym(ctx->pipeline, &data);
		}
		ret = 0;
		ctx->encoder_thread_finished = 1;
	} else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		if (ctx->use_post_buf == 1) {
			free_vio_img_to_post(ctx->pipeline, vpm_buf_ctl, &data);
		} else {
			free_vio_img_to_pym(ctx->pipeline, &data);
		}
		ret = 0;
	} else {
		if (ctx->use_post_buf == 1) {
			free_vio_img_to_post(ctx->pipeline, vpm_buf_ctl, &data);
		} else {
			free_vio_img_to_pym(ctx->pipeline, &data);
		}
		vio_gtest_dbg("%s Failed to dequeue video input frame buffer: %d.\n", TAG, ret);
	}
	return ret;
}

static void *video_encoder_thread(void *arg)
{
	int ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		vio_gtest_dbg("%s Invalid argument!\n", TAG);
		return NULL;
	}
	vio_gtest_dbg("%s %s video_encoder_thread Start.\n", TAG, __FUNCTION__);

	while (!ret && !ctx->encoder_thread_finished) {
		ret = read_video_frame(ctx);
		if (ret && !ctx->terminate) {
			vio_gtest_dbg("%s %s happens error!\n", TAG, __FUNCTION__);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n", TAG, __FUNCTION__, ret, ctx->terminate,
		      ctx->encoder_thread_finished);
	return NULL;
}

int startEncoder(MediaRecorderTestContext *mr_ctx)
{
	int mc_ret = 0, thread_ret = 0;
	media_codec_context_t *vcodec_ctx;
	mc_video_codec_enc_params_t *enc_params;
	chn_img_info_t info;

	if (!mr_ctx || !mr_ctx->encCtx) {
		vio_gtest_dbg("%s Invalid parameters.\n", TAG);
		return -1;
	}
#ifdef ENABLE_WRITE_FILE
	char debugOutputFile[MAX_FILE_PATH];
	//coverity[overrun-buffer-arg:SUPPRESS]
	snprintf(debugOutputFile, MAX_FILE_PATH * 2, "%s/debug.stream", G_OUTPUT_PREFIX);
	if (mr_ctx->encoderfp == NULL) {
		mr_ctx->encoderfp = fopen(debugOutputFile, "wb");
	}
	if (!mr_ctx->encoderfp) {
		vio_gtest_dbg("%s Failed to open %s.\n", TAG, debugOutputFile);
	}
#endif

	// setup video encoder context
	vcodec_ctx = mr_ctx->encCtx;
	enc_params = &vcodec_ctx->video_enc_params;
	memset(&info, 0x00, sizeof(chn_img_info_t));

	mc_ret = get_pym_layer_info(mr_ctx->pipeline, mr_ctx->pym_layer_id, &info);
	if (mc_ret < 0) {
		vio_gtest_dbg("%s Failed to get camera %u information.\n", TAG, mr_ctx->pipeline);
		return -1;
	}
	vio_gtest_dbg("%s Get camera %u information done.\n", TAG, mr_ctx->pipeline);

	if (info.buf_count <= 0 || info.format != MEM_PIX_FMT_NV12) {
		vio_gtest_dbg("%s Invalid IPU buffer count or format.\n", TAG);
		return -1;
	}
	if (mr_ctx->testCodec == TEST_CODEC_ID_H265) {
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_H265;
	} else if (mr_ctx->testCodec == TEST_CODEC_ID_H264) {
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_H264;
	} else {
		vio_gtest_dbg("%s Invalid codec id(%d). Should be [%d, %d]. Using %d to do "
			      "encoding\n",
			      TAG, mr_ctx->testCodec, TEST_CODEC_ID_H265, TEST_CODEC_ID_H264, TEST_CODEC_ID_H265);
		mr_ctx->testCodec = TEST_CODEC_ID_H265;
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_H265;
	}
	vcodec_ctx->encoder = 1;
	enc_params->width = info.width;
	enc_params->height = info.height;
	enc_params->pix_fmt = (info.format == MEM_PIX_FMT_NV12) ? MC_PIXEL_FORMAT_NV12 : MC_PIXEL_FORMAT_YUV420P;
	enc_params->frame_buf_count = info.buf_count;
	enc_params->external_frame_buf = 1;
	enc_params->bitstream_buf_count = 5;
	enc_params->h265_enc_config.lossless_mode = 0;
	enc_params->h265_enc_config.tmvp_enable = 1;
	switch (mr_ctx->testCameraRotate) {
	case 0:
		enc_params->rot_degree = MC_CCW_0;
		break;
	case 90:
		enc_params->rot_degree = MC_CCW_90;
		break;
	case 180:
		enc_params->rot_degree = MC_CCW_180;
		break;
	case 270:
		enc_params->rot_degree = MC_CCW_270;
		break;
	default:
		enc_params->rot_degree = MC_CCW_0;
		break;
	}

	if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_H264) {
		enc_params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
		mc_ret = hb_mm_mc_get_rate_control_config(vcodec_ctx, &enc_params->rc_params);
		if (!mc_ret) {
			enc_params->rc_params.h264_cbr_params.bit_rate = 5000;
			enc_params->rc_params.h264_cbr_params.frame_rate = mr_ctx->fps;
			enc_params->rc_params.h264_cbr_params.intra_period = 30;
			enc_params->gop_params.decoding_refresh_type = 2;
			enc_params->gop_params.gop_preset_idx = 2;
			enc_params->mir_direction = MC_DIRECTION_NONE;
			enc_params->frame_cropping_flag = 0;
		}
	} else { // MEDIA_CODEC_ID_H265
		if (enc_params->h265_enc_config.lossless_mode == 1) {
			enc_params->rc_params.mode = MC_AV_RC_MODE_H265VBR;
			mc_ret = hb_mm_mc_get_rate_control_config(vcodec_ctx, &enc_params->rc_params);
			vio_gtest_dbg("%s lossless_mode enable in H265 fps %d.\n", TAG, mr_ctx->fps);
			enc_params->rc_params.h265_vbr_params.intra_period = 30;
			enc_params->rc_params.h265_vbr_params.frame_rate = mr_ctx->fps;
			enc_params->rc_params.h265_vbr_params.intra_qp = 20;
			enc_params->rc_params.h265_vbr_params.qp_map_enable = 0;
			enc_params->gop_params.decoding_refresh_type = 2;
			enc_params->gop_params.gop_preset_idx = 2;
		} else {
			enc_params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
			mc_ret = hb_mm_mc_get_rate_control_config(vcodec_ctx, &enc_params->rc_params);
			if (!mc_ret) {
				enc_params->rc_params.h265_cbr_params.bit_rate = 5000;
				enc_params->rc_params.h265_cbr_params.frame_rate = mr_ctx->fps;
				enc_params->rc_params.h265_cbr_params.intra_period = 30;
				enc_params->gop_params.decoding_refresh_type = 2;
				enc_params->gop_params.gop_preset_idx = 2;
				enc_params->mir_direction = MC_DIRECTION_NONE;
				enc_params->frame_cropping_flag = 0;
			}
		}
	}

	if (mc_ret) {
		vio_gtest_dbg("%s Failed to setup video encoder context %u.\n", TAG, mr_ctx->pipeline);
		return -1;
	}

	// Allocate camera information buffer
	mr_ctx->camBuf =
		(MRCameraBuffer *)malloc(vcodec_ctx->video_enc_params.frame_buf_count * sizeof(MRCameraBuffer));
	if (!mr_ctx->camBuf) {
		vio_gtest_dbg("%s Failed to allocate camera buffer!\n", TAG);
		return -1;
	}
	memset(mr_ctx->camBuf, 0x00, vcodec_ctx->video_enc_params.frame_buf_count * sizeof(MRCameraBuffer));
	pthread_mutex_init(&mr_ctx->cam_buf_lock, NULL);

	// initialize media codec
	mc_ret = hb_mm_mc_initialize(vcodec_ctx);
	if (mc_ret) {
		vio_gtest_dbg("%s hb_mm_mc_initialize %u Failed.\n", TAG, mr_ctx->pipeline);
		return -1;
	}
	vio_gtest_dbg("%s hb_mm_mc_initialize %u done.\n", TAG, mr_ctx->pipeline);

	mc_ret = hb_mm_mc_configure(vcodec_ctx);
	if (mc_ret) {
		vio_gtest_dbg("%s hb_mm_mc_configure Failed.\n", TAG);
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}
	vio_gtest_dbg("%s hb_mm_mc_configure %u done.\n", TAG, mr_ctx->pipeline);

	mc_av_codec_startup_params_t startup_params;
	startup_params.video_enc_startup_params.receive_frame_number = 0;
	mc_ret = hb_mm_mc_start(vcodec_ctx, &startup_params);
	if (mc_ret) {
		vio_gtest_dbg("%s hb_mm_mc_start %u Failed.\n", TAG, mr_ctx->pipeline);
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}
	vio_gtest_dbg("%s  hb_mm_mc_start %u done.\n", TAG, mr_ctx->pipeline);

	if ((thread_ret = pthread_create(&mr_ctx->video_encoder_thread, NULL, video_encoder_thread, mr_ctx)) != 0) {
		vio_gtest_dbg("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		hb_mm_mc_stop(vcodec_ctx);
		hb_mm_mc_release(vcodec_ctx);
		return -1;
		vio_gtest_dbg("%s video_encoder_thread %u done.\n", TAG, mr_ctx->pipeline);
	}
	vio_gtest_dbg("=== %s startEncoder %d done. ===\n", TAG, mr_ctx->pipeline);

	return 0;
}

int stopEncoder(MediaRecorderTestContext *mr_ctx)
{
	int ret = 0;
	void *status;
	if (!mr_ctx || !mr_ctx->encCtx) {
		vio_gtest_dbg("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->video_encoder_thread) {
		if ((ret = pthread_join(mr_ctx->video_encoder_thread, &status)) == 0) {
			mr_ctx->video_encoder_thread = 0;
		} else {
			vio_gtest_dbg("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

	hb_mm_mc_stop(mr_ctx->encCtx);

	ret = hb_mm_mc_release(mr_ctx->encCtx);

	if (mr_ctx->camBuf) {
		free(mr_ctx->camBuf);
	}
	pthread_mutex_destroy(&mr_ctx->cam_buf_lock);
#ifdef ENABLE_WRITE_FILE
	if (mr_ctx->encoderfp)
		fclose(mr_ctx->encoderfp);
#endif
	vio_gtest_dbg("=== %s stopEncoder %d done. ===\n", TAG, mr_ctx->pipeline);

	return ret;
}

static int read_video_stream(MediaRecorderTestContext *ctx)
{
	int ret = 0, ret2 = 0;
	media_codec_context_t *encCtx;
	media_codec_context_t *decCtx;
	int readDone = 0;
	if (!ctx || !ctx->encCtx || !ctx->decCtx) {
		vio_gtest_dbg("%s Failed to read video stream.\n", TAG);
		return -1;
	}
	encCtx = ctx->encCtx;
	decCtx = ctx->decCtx;
	buf_trans_controler *vpm_buf_ctl = NULL;
	if (ctx->vpm_context != NULL) {
		vpm_buf_ctl = ctx->vpm_context->buf_ctl[HB_VIO_PYM_DATA_V3];
	}
	media_codec_buffer_t streamBuffer;
	memset(&streamBuffer, 0x00, sizeof(media_codec_buffer_t));
	ret = hb_mm_mc_dequeue_output_buffer(encCtx, &streamBuffer, NULL, 30);
	if (!ret) {
		media_codec_buffer_t inputBuffer;
		memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
		while (!ret && !readDone && !ctx->terminate && !ctx->decoder_thread_finished) {
			ret = hb_mm_mc_dequeue_input_buffer(decCtx, &inputBuffer, 30);
			if (!ret) {
#if 0
	            if (ctx->encoderfp) {
	                fwrite(streamBuffer.vstream_buf.vir_ptr, 1,
	                    streamBuffer.vstream_buf.size, ctx->encoderfp);
	            }
#endif
				vio_gtest_dbg("%s read video stream done.\n", TAG);

				memcpy(inputBuffer.vstream_buf.vir_ptr, streamBuffer.vstream_buf.vir_ptr,
				       streamBuffer.vstream_buf.size);
				inputBuffer.vstream_buf.size = streamBuffer.vstream_buf.size;
				ret = hb_mm_mc_queue_output_buffer(encCtx, &streamBuffer, -1);
				if (ret) {
					vio_gtest_dbg("%s Failed to queue video output stream: %d.\n", TAG, ret);
				}
				pthread_mutex_lock(&ctx->cam_buf_lock);
				for (uint32_t k = 0; k < encCtx->video_enc_params.frame_buf_count; k++) {
					if (ctx->camBuf[k].valid &&
					    ctx->camBuf[k].src_idx == streamBuffer.vstream_buf.src_idx) {
						//hb_vio_free_ipubuf(ctx->pipeline, &(ctx->camBuf[k].buf));
						if (ctx->use_post_buf == 1) {
							free_vio_img_to_post(ctx->pipeline, vpm_buf_ctl,
									     &(ctx->camBuf[k].buf));
						} else {
							free_vio_img_to_pym(ctx->pipeline, &(ctx->camBuf[k].buf));
						}
						ctx->camBuf[k].valid = 0;
						ctx->camBuf[k].src_idx = -1;
						break;
					}
				}
				pthread_mutex_unlock(&ctx->cam_buf_lock);
				if (ctx->terminate || streamBuffer.vstream_buf.stream_end) {
					vio_gtest_dbg("%s There is no more input data!\n", TAG);
					inputBuffer.vframe_buf.frame_end = 1;
					ctx->decoder_thread_finished = 1;
				}
				ret2 = hb_mm_mc_queue_input_buffer(decCtx, &inputBuffer, -1);
				if (ret2) {
					vio_gtest_dbg("%s Failed to queue video input stream buffer: %d.\n", TAG, ret2);
				}
				readDone = 1;
			} else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
				ret = 0;
			} else {
				vio_gtest_dbg("%s Failed to dequeue video input stream buffer: %d.\n", TAG, ret);
				readDone = 1;
			}
		}
	} else if (ctx->terminate) {
		ctx->decoder_thread_finished = 1;
		ret = 0;
	} else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	} else {
		vio_gtest_dbg("%s Failed to dequeue video output stream buffer: %d.\n", TAG, ret);
	}

	if (ctx->decoder_thread_finished) {
		pthread_mutex_lock(&ctx->cam_buf_lock);
		for (uint32_t k = 0; k < encCtx->video_enc_params.frame_buf_count; k++) {
			if (ctx->camBuf[k].valid) {
				//hb_vio_free_ipubuf(ctx->pipeline, &(ctx->camBuf[k].buf));
				if (ctx->use_post_buf == 1) {
					free_vio_img_to_post(ctx->pipeline, vpm_buf_ctl, &(ctx->camBuf[k].buf));
				} else {
					free_vio_img_to_pym(ctx->pipeline, &(ctx->camBuf[k].buf));
				}
				ctx->camBuf[k].valid = 0;
				ctx->camBuf[k].src_idx = -1;
			}
		}
		pthread_mutex_unlock(&ctx->cam_buf_lock);
	}
	return ret ? ret : ret2;
}

static void *video_decoder_thread(void *arg)
{
	int ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		vio_gtest_dbg("%s Invalid argument!\n", TAG);
		return NULL;
	}

	while (!ret && !ctx->decoder_thread_finished) {
		ret = read_video_stream(ctx);
		if (ret) {
			printf("%s %s happens error!\n", TAG, __FUNCTION__);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n", TAG, __FUNCTION__, ret, ctx->terminate,
		      ctx->decoder_thread_finished);
	return NULL;
}

int startDecoder(MediaRecorderTestContext *mr_ctx)
{
	int mc_ret = 0, thread_ret = 0;
	media_codec_context_t *vcodec_ctx;
	mc_video_codec_dec_params_t *dec_params;
	chn_img_info_t info;

	if (!mr_ctx || !mr_ctx->decCtx) {
		vio_gtest_dbg("%s Invalid parameters.\n", TAG);
		return -1;
	}
	vcodec_ctx = mr_ctx->decCtx;
	dec_params = &vcodec_ctx->video_dec_params;

	memset(&info, 0x00, sizeof(chn_img_info_t));

	mc_ret = get_pym_layer_info(mr_ctx->pipeline, mr_ctx->pym_layer_id, &info);
	if (mc_ret < 0) {
		vio_gtest_dbg("%s Failed to get camera information.\n", TAG);
		return -1;
	}

	if (info.buf_count <= 0 || info.format != MEM_PIX_FMT_NV12) {
		printf("%s Invalid IPU buffer count or format.\n", TAG);
		return -1;
	}
	vio_gtest_dbg("%s startDecoder in.\n", TAG);

	if (mr_ctx->testCodec == TEST_CODEC_ID_H265) {
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_H265;
	} else if (mr_ctx->testCodec == TEST_CODEC_ID_H264) {
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_H264;
	} else {
		vio_gtest_dbg("%s Invalid codec id(%d). Should be [%d, %d]. Using %d to do "
			      "encoding\n",
			      TAG, mr_ctx->testCodec, TEST_CODEC_ID_H265, TEST_CODEC_ID_H264, TEST_CODEC_ID_H265);
		mr_ctx->testCodec = TEST_CODEC_ID_H265;
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_H265;
	}
	vcodec_ctx->encoder = 0;
	dec_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	dec_params->bitstream_buf_size = (((info.width) + 0x1f) & ~0x1f) * (((info.height) + 0x1f) & ~0x1f) * 1.5;
	dec_params->bitstream_buf_count = 6;
	dec_params->frame_buf_count = 6;
	if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_H265) {
		dec_params->h265_dec_config.bandwidth_Opt = 1;
		dec_params->h265_dec_config.reorder_enable = 1;
		dec_params->h265_dec_config.skip_mode = 0;
		dec_params->h265_dec_config.cra_as_bla = 0;
		dec_params->h265_dec_config.dec_temporal_id_mode = 0;
		dec_params->h265_dec_config.target_dec_temporal_id_plus1 = 0;
	} else {
		dec_params->h264_dec_config.bandwidth_Opt = 1;
		dec_params->h264_dec_config.reorder_enable = 1;
		dec_params->h264_dec_config.skip_mode = 0;
	}

	// initialize media codec
	mc_ret = hb_mm_mc_initialize(vcodec_ctx);
	if (mc_ret) {
		return -1;
	}
	vio_gtest_dbg("%s startDecoder hb_mm_mc_initialize done.\n", TAG);

	mc_ret = hb_mm_mc_configure(vcodec_ctx);
	if (mc_ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}
	vio_gtest_dbg("%s startDecoder hb_mm_mc_configure done.\n", TAG);

	mc_ret = hb_mm_mc_start(vcodec_ctx, NULL);
	if (mc_ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}
	vio_gtest_dbg("%s startDecoder hb_mm_mc_start done.\n", TAG);

	if ((thread_ret = pthread_create(&mr_ctx->video_decoder_thread, NULL, video_decoder_thread, mr_ctx)) != 0) {
		vio_gtest_dbg("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		hb_mm_mc_stop(vcodec_ctx);
		hb_mm_mc_release(vcodec_ctx);
		return -1;
		vio_gtest_dbg("%s video_decoder_thread done.\n", TAG);
	}

	return 0;
}

int stopDecoder(MediaRecorderTestContext *mr_ctx)
{
	hb_s32 ret = 0;
	void *status;
	if (!mr_ctx || !mr_ctx->decCtx) {
		vio_gtest_dbg("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->video_decoder_thread) {
		if ((ret = pthread_join(mr_ctx->video_decoder_thread, &status)) == 0) {
			mr_ctx->video_decoder_thread = 0;
		} else {
			vio_gtest_dbg("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

	hb_mm_mc_stop(mr_ctx->decCtx);

	ret = hb_mm_mc_release(mr_ctx->decCtx);

	return ret;
}

static int display_video_frame(MediaRecorderTestContext *ctx)
{
	int ret = 0;
	media_codec_context_t *decCtx;
	if (!ctx || (!ctx->decCtx && !ctx->capDecCtx)) {
		vio_gtest_dbg("%s Failed to display video frame.\n", TAG);
		return -1;
	}

	if (ctx->decCtx) {
		decCtx = ctx->decCtx;
	} else if (ctx->capDecCtx) {
		decCtx = ctx->capDecCtx;
	} else {
		vio_gtest_dbg("%s No ctx to display.\n", TAG);
		return -1;
	}
	media_codec_buffer_t frameBuffer;
	memset(&frameBuffer, 0x00, sizeof(media_codec_buffer_t));
	media_codec_output_buffer_info_t outputInfo;
	memset(&outputInfo, 0x00, sizeof(media_codec_output_buffer_info_t));
	ret = hb_mm_mc_dequeue_output_buffer(decCtx, &frameBuffer, &outputInfo, 30);
	if (!ret) {
#ifdef ENABLE_DISPLAY
		/* display */
		hb_disp_set_video_bufaddr(frameBuffer.vframe_buf.vir_ptr[0], frameBuffer.vframe_buf.vir_ptr[1], NULL,
					  NULL);
		usleep(1000000 / ctx->fps);
		if (hb_disp_get_display_done() != 1) {
			vio_gtest_dbg("%s Warning:display isn't finished!\n", TAG);
		}
#endif
#ifdef ENABLE_WRITE_FILE
		if (ctx->fp) {
			fwrite(frameBuffer.vframe_buf.vir_ptr[0], 1, frameBuffer.vframe_buf.size, ctx->fp);
		}
#endif

		if (ctx->terminate || frameBuffer.vframe_buf.frame_end) {
			vio_gtest_dbg("%s There is no more output data!\n", TAG);
			ctx->display_thread_finished = 1;
		}
		ret = hb_mm_mc_queue_output_buffer(decCtx, &frameBuffer, -1);
		if (ret) {
			vio_gtest_dbg("%s Failed to queue video output frame: %d.\n", TAG, ret);
		}
	} else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	} else {
		vio_gtest_dbg("%s Failed to dequeue video output frame buffer: %d.\n", TAG, ret);
	}
	if (ctx->terminate) {
		ctx->display_thread_finished = 1;
	}
	return ret;
}

static void *video_display_thread(void *arg)
{
	int ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		vio_gtest_dbg("%s Invalid argument!\n", TAG);
		return NULL;
	}

	while (!ret && !ctx->display_thread_finished) {
		ret = display_video_frame(ctx);
		if (ret) {
			vio_gtest_dbg("%s %s happens error!\n", TAG, __FUNCTION__);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n", TAG, __FUNCTION__, ret, ctx->terminate,
		      ctx->display_thread_finished);
	return NULL;
}

int start_media_Display(MediaRecorderTestContext *mr_ctx)
{
	int thread_ret = 0;

#ifdef ENABLE_DISPLAY
	int ret = 0;
	//	ret = hb_disp_init_cfg(IAR_TEST_CFG_PATH);
	ret = hb_disp_init_dev_cfg(0, IAR_TEST_CFG_PATH);
	if (ret < 0) {
		vio_gtest_dbg("%s Failed to init system display.\n", TAG);
		return -1;
	}

	ret = hb_disp_start();
	if (ret < 0) {
		hb_disp_close();
		vio_gtest_dbg("%s Failed to start system display.\n", TAG);
		return -1;
	}

	ret = hb_disp_layer_off(2);
	if (ret < 0) {
		hb_disp_close();
		vio_gtest_dbg("%s Failed to turn off graphic layer.\n", TAG);
		return -1;
	}

#endif

#ifdef ENABLE_WRITE_FILE
	char debugOutputFile[MAX_FILE_PATH];
	//coverity[overrun-buffer-arg:SUPPRESS]
	snprintf(debugOutputFile, MAX_FILE_PATH * 2, "%s/debug.yuv", G_OUTPUT_PREFIX);
	mr_ctx->fp = fopen(debugOutputFile, "wb");
	if (!mr_ctx->fp) {
		vio_gtest_dbg("%s Failed to open %s.\n", TAG, debugOutputFile);
	}
#endif

	if ((thread_ret = pthread_create(&mr_ctx->video_display_thread, NULL, video_display_thread, mr_ctx)) != 0) {
		vio_gtest_dbg("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		return -1;
	}

	return 0;
}

int stop_media_Display(MediaRecorderTestContext *mr_ctx)
{
	int ret = 0;
	void *status;
	if (!mr_ctx) {
		vio_gtest_dbg("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->video_display_thread) {
		if ((ret = pthread_join(mr_ctx->video_display_thread, &status)) == 0) {
			mr_ctx->video_display_thread = 0;
		} else {
			vio_gtest_dbg("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}
#ifdef ENABLE_DISPLAY
	hb_disp_stop();
	hb_disp_close();
#endif
#ifdef ENABLE_WRITE_FILE
	if (mr_ctx->fp)
		fclose(mr_ctx->fp);
#endif

	return 0;
}

static int read_video_mux_stream(MediaRecorderTestContext *ctx)
{
	hb_s32 ret = 0;
	media_codec_context_t *encCtx;
	mx_stream_t mxStream;
	if (!ctx || !ctx->encCtx || !ctx->muxCtx) {
		vio_gtest_dbg("%s Failed to read video stream.\n", TAG);
		return -1;
	}
	encCtx = ctx->encCtx;
	buf_trans_controler *vpm_buf_ctl = NULL;
	if (ctx->vpm_context != NULL) {
		vpm_buf_ctl = ctx->vpm_context->buf_ctl[HB_VIO_PYM_DATA_V3];
	}
	media_codec_buffer_t streamBuffer;
	media_codec_output_buffer_info_t info;
	memset(&streamBuffer, 0x00, sizeof(media_codec_buffer_t));
	ret = hb_mm_mc_dequeue_output_buffer(encCtx, &streamBuffer, &info, 30);
	if (!ret) {
		memset(&mxStream, 0x00, sizeof(mx_stream_t));
		mxStream.is_audio = 0;
		mxStream.vir_ptr = streamBuffer.vstream_buf.vir_ptr;
		mxStream.phy_ptr = streamBuffer.vstream_buf.phy_ptr;
		mxStream.size = streamBuffer.vstream_buf.size;
		mxStream.pts = streamBuffer.vstream_buf.pts;
		mxStream.is_key_frame = (info.video_stream_info.nalu_type == MC_H264_NALU_TYPE_I ||
					 info.video_stream_info.nalu_type == MC_H265_NALU_TYPE_I) ?
						1 :
						0;
		hb_mm_mx_write_stream(ctx->muxCtx, &mxStream);
		ret = hb_mm_mc_queue_output_buffer(encCtx, &streamBuffer, -1);
		if (ret) {
			vio_gtest_dbg("%s Failed to queue video output stream: %d.\n", TAG, ret);
		}
		pthread_mutex_lock(&ctx->cam_buf_lock);
		for (uint32_t k = 0; k < encCtx->video_enc_params.frame_buf_count; k++) {
			if (ctx->camBuf[k].valid && ctx->camBuf[k].src_idx == streamBuffer.vstream_buf.src_idx) {
				if (ctx->use_post_buf == 1) {
					free_vio_img_to_post(ctx->pipeline, vpm_buf_ctl, &(ctx->camBuf[k].buf));
				} else {
					free_vio_img_to_pym(ctx->pipeline, &(ctx->camBuf[k].buf));
				}
				ctx->camBuf[k].valid = 0;
				ctx->camBuf[k].src_idx = -1;
				break;
			}
		}
		pthread_mutex_unlock(&ctx->cam_buf_lock);
		if (ctx->terminate || streamBuffer.vstream_buf.stream_end) {
			printf("%s There is no more input data!\n", TAG);
			ctx->muxer_thread_finished = 1;
		}
	} else if (ctx->terminate) {
		ctx->muxer_thread_finished = 1;
		ret = 0;
	} else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	} else {
		vio_gtest_dbg("%s Failed to dequeue video output stream buffer: %d.\n", TAG, ret);
	}

	if (ctx->muxer_thread_finished) {
		pthread_mutex_lock(&ctx->cam_buf_lock);
		for (uint32_t k = 0; k < encCtx->video_enc_params.frame_buf_count; k++) {
			if (ctx->camBuf[k].valid) {
				if (ctx->use_post_buf == 1) {
					free_vio_img_to_post(ctx->pipeline, vpm_buf_ctl, &(ctx->camBuf[k].buf));
				} else {
					free_vio_img_to_pym(ctx->pipeline, &(ctx->camBuf[k].buf));
				}
				ctx->camBuf[k].valid = 0;
				ctx->camBuf[k].src_idx = -1;
			}
		}
		pthread_mutex_unlock(&ctx->cam_buf_lock);
	}

	return ret;
}

static void *video_muxer_thread(void *arg)
{
	hb_s32 ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		vio_gtest_dbg("%s Invalid argument!\n", TAG);
		return NULL;
	}
	vio_gtest_dbg("%s video_muxer_thread START\n", TAG);

	while (!ret && !ctx->muxer_thread_finished) {
		ret = read_video_mux_stream(ctx);
		if (ret) {
			vio_gtest_dbg("%s %s happens error!\n", TAG, __FUNCTION__);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n", TAG, __FUNCTION__, ret, ctx->terminate,
		      ctx->muxer_thread_finished);
	return NULL;
}

int startMuxer(MediaRecorderTestContext *mr_ctx)
{
	hb_s32 mx_ret = 0, thread_ret = 0;
	char outputSuffix[MAX_FILE_PATH] = "_mux_smoke.mp4";
	media_muxer_context_t *vmuxer_ctx;
	mx_stream_params_t videoStream;

	if (!mr_ctx || !mr_ctx->muxCtx) {
		vio_gtest_dbg("%s Invalid parameters.\n", TAG);
		return -1;
	}
	vmuxer_ctx = mr_ctx->muxCtx;
	memset(vmuxer_ctx, 0x00, sizeof(media_muxer_context_t));
	mx_ret = hb_mm_mx_get_default_context(vmuxer_ctx);
	if (mx_ret != 0) {
		vio_gtest_dbg("%s Failed to get default muxer information.\n", TAG);
		return -1;
	}

	struct timeval start_time;
	gettimeofday(&start_time, NULL);
	//coverity[overrun-buffer-arg:SUPPRESS]
	snprintf(mr_ctx->mxOutputFileName, MAX_FILE_PATH * 4, "%s%s_%ld%s", mr_ctx->video_output_prefix,
		 mGlobalCodecName[mr_ctx->testCodec], start_time.tv_sec, outputSuffix);
	vmuxer_ctx->output_file_name = mr_ctx->mxOutputFileName;

	vio_gtest_dbg("%s startMuxer for output %s.\n", TAG, mr_ctx->mxOutputFileName);

	memset(&videoStream, 0x00, sizeof(mx_stream_params_t));
	if (mr_ctx->testCodec == TEST_CODEC_ID_H264) {
		videoStream.codec_id = MEDIA_CODEC_ID_H264;
		videoStream.video_params.bit_rate = mr_ctx->encCtx->video_enc_params.rc_params.h264_cbr_params.bit_rate;
		videoStream.video_params.frame_rate =
			mr_ctx->encCtx->video_enc_params.rc_params.h264_cbr_params.frame_rate;
		videoStream.video_params.intra_period =
			mr_ctx->encCtx->video_enc_params.rc_params.h264_cbr_params.intra_period;
	} else {
		if (mr_ctx->testCodec == TEST_CODEC_ID_H265) {
			videoStream.codec_id = MEDIA_CODEC_ID_H265;
			videoStream.video_params.bit_rate =
				mr_ctx->encCtx->video_enc_params.rc_params.h265_cbr_params.bit_rate;
			if (mr_ctx->encCtx->video_enc_params.h265_enc_config.lossless_mode == 1) {
				videoStream.video_params.frame_rate =
					mr_ctx->encCtx->video_enc_params.rc_params.h265_vbr_params.frame_rate;
			} else {
				videoStream.video_params.frame_rate =
					mr_ctx->encCtx->video_enc_params.rc_params.h265_cbr_params.frame_rate;
			}
			videoStream.video_params.intra_period =
				mr_ctx->encCtx->video_enc_params.rc_params.h265_cbr_params.intra_period;
		} else {
			printf("%s Invalid codec id(%d). Should be [%d, %d]. Using %d to do "
			       "encoding\n",
			       TAG, mr_ctx->testCodec, TEST_CODEC_ID_H265, TEST_CODEC_ID_H264, TEST_CODEC_ID_H265);
			mr_ctx->testCodec = TEST_CODEC_ID_H265;
			videoStream.codec_id = MEDIA_CODEC_ID_H265;
		}
	}

	videoStream.video_params.pix_fmt = mr_ctx->encCtx->video_enc_params.pix_fmt;
	videoStream.video_params.width = mr_ctx->encCtx->video_enc_params.width;
	videoStream.video_params.height = mr_ctx->encCtx->video_enc_params.height;
	videoStream.numerator = 1;
	videoStream.denominator = 90000;

	// initialize media codec
	mx_ret = hb_mm_mx_initialize(vmuxer_ctx);
	if (mx_ret) {
		return -1;
	}
	vio_gtest_dbg("%s hb_mm_mx_initialize done.\n", TAG);

	mx_ret = hb_mm_mx_add_stream(vmuxer_ctx, &videoStream);
	if (mx_ret) {
		return -1;
	}
	vio_gtest_dbg("%s hb_mm_mx_add_stream done.\n", TAG);

	mx_ret = hb_mm_mx_start(vmuxer_ctx);
	if (mx_ret) {
		return -1;
	}
	vio_gtest_dbg("%s hb_mm_mx_start done.\n", TAG);

	if ((thread_ret = pthread_create(&mr_ctx->video_muxer_thread, NULL, video_muxer_thread, mr_ctx)) != 0) {
		printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		hb_mm_mx_stop(vmuxer_ctx);
		return -1;
	}
	vio_gtest_dbg("%s startMuxer done.\n", TAG);

	return 0;
}

int stopMuxer(MediaRecorderTestContext *mr_ctx)
{
	hb_s32 ret = 0;
	void *status;
	if (!mr_ctx || !mr_ctx->muxCtx) {
		printf("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->video_muxer_thread) {
		if ((ret = pthread_join(mr_ctx->video_muxer_thread, &status)) == 0) {
			mr_ctx->video_muxer_thread = 0;
		} else {
			printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

	ret = hb_mm_mx_stop(mr_ctx->muxCtx);

	return ret;
}

static int read_video_sender_stream(MediaRecorderTestContext *ctx)
{
	hb_s32 ret = 0;
	media_codec_context_t *encCtx;

	if (!ctx || !ctx->encCtx) {
		vio_gtest_dbg("%s Failed to read_video_sender_stream.\n", TAG);
		return -1;
	}
	encCtx = ctx->encCtx;
	buf_trans_controler *vpm_buf_ctl = NULL;
	if (ctx->vpm_context != NULL) {
		vpm_buf_ctl = ctx->vpm_context->buf_ctl[HB_VIO_PYM_DATA_V3];
	}
	media_codec_buffer_t streamBuffer;
	media_codec_output_buffer_info_t info;
	memset(&streamBuffer, 0x00, sizeof(media_codec_buffer_t));

	vio_gtest_dbg("%s before hb_mm_mc_dequeue_output_buffer ret=: %d.\n", TAG, ret);
	ret = hb_mm_mc_dequeue_output_buffer(encCtx, &streamBuffer, &info, 30);

	vio_gtest_dbg("%s after hb_mm_mc_dequeue_output_buffer ret=: %d.\n", TAG, ret);

	if (!ret) {
		//send to eth

		if (ctx->encoderfp == NULL) {
			send_video_data_to_hbplayer(ctx, &info, &streamBuffer);

			vio_gtest_dbg("%s after send_video_data_to_hbplayer ret=: %d.\n", TAG, ret);
		} else {
			//write to emmc
			fwrite(streamBuffer.vstream_buf.vir_ptr, 1, streamBuffer.vstream_buf.size, ctx->encoderfp);

			vio_gtest_dbg("%s after fwrite ret=: %d.\n", TAG, ret);
		}

		ret = hb_mm_mc_queue_output_buffer(encCtx, &streamBuffer, -1);
		if (ret) {
			vio_gtest_dbg("%s Failed to queue video output stream: %d.\n", TAG, ret);
		}
		pthread_mutex_lock(&ctx->cam_buf_lock);
		for (uint32_t k = 0; k < encCtx->video_enc_params.frame_buf_count; k++) {
			if (ctx->camBuf[k].valid && ctx->camBuf[k].src_idx == streamBuffer.vstream_buf.src_idx) {
				if (ctx->use_post_buf == 1) {
					free_vio_img_to_post(ctx->pipeline, vpm_buf_ctl, &(ctx->camBuf[k].buf));
				} else {
					free_vio_img_to_pym(ctx->pipeline, &(ctx->camBuf[k].buf));
				}
				ctx->camBuf[k].valid = 0;
				ctx->camBuf[k].src_idx = -1;
				break;
			}
		}
		pthread_mutex_unlock(&ctx->cam_buf_lock);
		if (ctx->terminate || streamBuffer.vstream_buf.stream_end) {
			printf("%s There is no more input data!\n", TAG);
			ctx->sender_thread_finished = 1;
		}
	} else if (ctx->terminate) {
		ctx->sender_thread_finished = 1;
		ret = 0;
		vio_gtest_dbg("%s  dequeue video output stream buffer: %d. teminate\n", TAG, ret);
	} else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
		vio_gtest_dbg("%s  dequeue video output stream buffer: %d. timemout\n", TAG, ret);
	} else {
		vio_gtest_dbg("%s Failed to dequeue video output stream buffer: %d.\n", TAG, ret);
	}

	if (ctx->sender_thread_finished) {
		pthread_mutex_lock(&ctx->cam_buf_lock);
		for (uint32_t k = 0; k < encCtx->video_enc_params.frame_buf_count; k++) {
			if (ctx->camBuf[k].valid) {
				if (ctx->use_post_buf == 1) {
					free_vio_img_to_post(ctx->pipeline, vpm_buf_ctl, &(ctx->camBuf[k].buf));
				} else {
					free_vio_img_to_pym(ctx->pipeline, &(ctx->camBuf[k].buf));
				}
				ctx->camBuf[k].valid = 0;
				ctx->camBuf[k].src_idx = -1;
			}
		}
		pthread_mutex_unlock(&ctx->cam_buf_lock);
	}

	return ret;
}

static void *video_sender_thread(void *arg)
{
	hb_s32 ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		vio_gtest_dbg("%s Invalid argument!\n", TAG);
		return NULL;
	}
	vio_gtest_dbg("%s video_sender_thread %u START\n", TAG, ctx->pipeline);

	while (!ret && !ctx->sender_thread_finished) {
		ret = read_video_sender_stream(ctx);
		if (ret) {
			vio_gtest_dbg("%s %s happens error!\n", TAG, __FUNCTION__);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n", TAG, __FUNCTION__, ret, ctx->terminate,
		      ctx->sender_thread_finished);
	return NULL;
}

int startSender(MediaRecorderTestContext *mr_ctx)
{
	hb_s32 mx_ret = 0, thread_ret = 0;

	vio_gtest_dbg("%s start_sender %u.\n", TAG, mr_ctx->pipeline);

	if ((thread_ret = pthread_create(&mr_ctx->video_sender_thread, NULL, video_sender_thread, mr_ctx)) != 0) {
		printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		return -1;
	}
	vio_gtest_dbg("%s start_sender %u done.\n", TAG, mr_ctx->pipeline);

	return 0;
}

int stopSender(MediaRecorderTestContext *mr_ctx)
{
	hb_s32 ret = 0;
	void *status;
	if (!mr_ctx) {
		printf("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->video_sender_thread) {
		if ((ret = pthread_join(mr_ctx->video_sender_thread, &status)) == 0) {
			mr_ctx->video_sender_thread = 0;
		} else {
			printf("%s Failed to pipe %u pthread_join ret(%d)\n", TAG, mr_ctx->pipeline, ret);
		}
	}
	vio_gtest_dbg("%s stopSender %u done.\n", TAG, mr_ctx->pipeline);

	return ret;
}

//===
static int build_dec_seq_header(uint8_t *pbHeader, const media_codec_id_t codStd, const AVStream *st, int *sizelength)
{
	AVCodecParameters *avc = st->codecpar;

	uint8_t *pbMetaData = avc->extradata;
	int nMetaData = avc->extradata_size;
	uint8_t *p = pbMetaData;
	uint8_t *a = p + 4 - ((uint64_t)p & 3);
	uint8_t *t = pbHeader;
	int size;
	int sps, pps, i, nal;

	size = 0;
	*sizelength = 4; // default size length(in bytes) = 4
	if (codStd == MEDIA_CODEC_ID_H264) {
		if (nMetaData > 1 && pbMetaData && pbMetaData[0] == 0x01) {
			// check mov/mo4 file format stream
			p += 4;
			*sizelength = (*p++ & 0x3) + 1;
			sps = (*p & 0x1f); // Number of sps
			p++;
			for (i = 0; i < sps; i++) {
				nal = (*p << 8) + *(p + 1) + 2;
				SET_BYTE(t, 0x00);
				SET_BYTE(t, 0x00);
				SET_BYTE(t, 0x00);
				SET_BYTE(t, 0x01);
				SET_BUFFER(t, p + 2, nal - 2);
				p += nal;
				size += (nal - 2 + 4); // 4 => length of start code to be inserted
			}

			pps = *(p++); // number of pps
			for (i = 0; i < pps; i++) {
				nal = (*p << 8) + *(p + 1) + 2;
				SET_BYTE(t, 0x00);
				SET_BYTE(t, 0x00);
				SET_BYTE(t, 0x00);
				SET_BYTE(t, 0x01);
				SET_BUFFER(t, p + 2, nal - 2);
				p += nal;
				size += (nal - 2 + 4); // 4 => length of start code to be inserted
			}
		} else if (nMetaData > 3) {
			size = -1; // return to meaning of invalid stream data;
			for (; p < a; p++) {
				if (p[0] == 0 && p[1] == 0 && p[2] == 1) {
					// find startcode
					size = avc->extradata_size;
					//coverity[check_after_deref:SUPPRESS]
					if (pbMetaData && 0x00 == pbMetaData[size - 1]) {
						size -= 1;
					}
					if (!pbHeader || !pbMetaData)
						return 0;
					SET_BUFFER(pbHeader, pbMetaData, size);
					break;
				}
			}
		}
	} else if (codStd == MEDIA_CODEC_ID_H265) {
		if (nMetaData > 1 && pbMetaData && pbMetaData[0] == 0x01) {
			static const int8_t nalu_header[4] = { 0, 0, 0, 1 };
			int numOfArrays = 0;
			uint16_t numNalus = 0;
			uint16_t nalUnitLength = 0;
			uint32_t offset = 0;

			p += 21;
			*sizelength = (*p++ & 0x3) + 1;
			numOfArrays = *p++;

			while (numOfArrays--) {
				p++; // NAL type
				numNalus = (*p << 8) + *(p + 1);
				p += 2;
				for (i = 0; i < numNalus; i++) {
					nalUnitLength = (*p << 8) + *(p + 1);
					p += 2;
					//if(i == 0)
					{
						memcpy(pbHeader + offset, nalu_header, 4);
						offset += 4;
						memcpy(pbHeader + offset, p, nalUnitLength);
						offset += nalUnitLength;
					}
					p += nalUnitLength;
				}
			}

			size = offset;
		} else if (nMetaData > 3) {
			size = -1; // return to meaning of invalid stream data;

			for (; p < a; p++) {
				if (p[0] == 0 && p[1] == 0 && p[2] == 1) // find startcode
				{
					size = avc->extradata_size;
					//coverity[check_after_deref:SUPPRESS]
					if (!pbHeader || !pbMetaData)
						return 0;
					SET_BUFFER(pbHeader, pbMetaData, size);
					break;
				}
			}
		}
	} else {
		SET_BUFFER(pbHeader, pbMetaData, nMetaData);
		size = nMetaData;
	}

	return size;
}

static int read_video_stream_from_file(MediaRecorderTestContext *ctx)
{
	int ret = 0;
	media_codec_context_t *decCtx;
	uint8_t *seqHeader = NULL;
	media_codec_buffer_t inputBuffer;
	if (!ctx || !ctx->decCtx || !ctx->avContext) {
		vio_gtest_dbg("%s Failed to read video stream from file.\n", TAG);
		return -1;
	}
	decCtx = ctx->decCtx;
	memset(&inputBuffer, 0x00, sizeof(inputBuffer));

	ret = hb_mm_mc_dequeue_input_buffer(decCtx, &inputBuffer, 30);

	if (!ret) {
		if (!ctx->avpacket.size) {
			ret = av_read_frame(ctx->avContext, &ctx->avpacket);
		}
		if (ret < 0) {
			if (ret == AVERROR_EOF || ctx->avContext->pb->eof_reached == 1) {
				vio_gtest_dbg("%s There is no more input data!\n", TAG);
			} else {
				vio_gtest_dbg("%s Failed to av_read_frame error(0x%08x)\n", TAG, ret);
			}
			inputBuffer.vstream_buf.stream_end = 1;
			inputBuffer.vstream_buf.size = 0;
			ctx->eos = 1;
			ret = 0;
		} else {
			if (ctx->firstPacket != 0) {
				AVCodecParameters *codec;
				int retSize = 0;
				int headerSize = 0;
				codec = ctx->avContext->streams[ctx->videoIndex]->codecpar;
				headerSize = codec->extradata_size + 1024;
				seqHeader = (uint8_t *)malloc(headerSize);
				if (seqHeader == NULL) {
					vio_gtest_dbg("%s Failed to mallock seqHeader\n", TAG);
					ret = -1;
					ctx->eos = 1;
					av_packet_unref(&ctx->avpacket);
					ctx->avpacket.size = 0;
					return ret;
				}
				memset((void *)seqHeader, 0x00, headerSize);
				ctx->seqHeaderSize = build_dec_seq_header(seqHeader, ctx->decCtx->codec_id,
									  ctx->avContext->streams[ctx->videoIndex],
									  &retSize);
				if (ctx->seqHeaderSize < 0) {
					ret = -1;
					ctx->eos = 1;
					free(seqHeader);
					av_packet_unref(&ctx->avpacket);
					ctx->avpacket.size = 0;
					vio_gtest_dbg("%s seqHeaderSize < 0\n", TAG);
					return ret;
				}
				ctx->firstPacket = 0;
			}
			if ((ctx->avpacket.size <= (int)inputBuffer.vstream_buf.size) &&
			    (ctx->seqHeaderSize <= (int)inputBuffer.vstream_buf.size)) {
				int bufSize = 0;
				if (ctx->seqHeaderSize && seqHeader != NULL) {
					vio_gtest_dbg(
						"%s inputBuffer.vstream_buf.vir_ptr %p seqHeader %p seqHeaderSize %d \n",
						TAG, inputBuffer.vstream_buf.vir_ptr, seqHeader, ctx->seqHeaderSize);
					memcpy((char *)inputBuffer.vstream_buf.vir_ptr, seqHeader, ctx->seqHeaderSize);
					bufSize = ctx->seqHeaderSize;
					free(seqHeader);
					seqHeader = NULL;
				} else {
					vio_gtest_dbg(
						"%s inputBuffer.vstream_buf.vir_ptr %p avpacket.data %p avpacket.size %d \n",
						TAG, inputBuffer.vstream_buf.vir_ptr, ctx->avpacket.data,
						ctx->avpacket.size);
					int offset = 0;
					if (ctx->seqHeaderSize != 0 &&
					    strstr(ctx->avContext->iformat->name, "mp4") != NULL) {
						if (ctx->avpacket.size > ctx->seqHeaderSize) {
							offset = ctx->seqHeaderSize - 1;
						}
						ctx->seqHeaderSize = 0;
					}
					memcpy((char *)inputBuffer.vstream_buf.vir_ptr, ctx->avpacket.data + offset,
					       ctx->avpacket.size - offset);
					if (strstr(ctx->avContext->iformat->name, "mp4") != NULL) {
						inputBuffer.vstream_buf.vir_ptr[0] = 0x00;
						inputBuffer.vstream_buf.vir_ptr[1] = 0x00;
						inputBuffer.vstream_buf.vir_ptr[2] = 0x00;
						inputBuffer.vstream_buf.vir_ptr[3] = 0x01;
					}
					bufSize = ctx->avpacket.size;
					av_packet_unref(&ctx->avpacket);
					ctx->avpacket.size = 0;
				}
				inputBuffer.vstream_buf.size = bufSize;
			} else {
				vio_gtest_dbg("%s The stream buffer is too small!\n", TAG);
				ret = -1;
				ctx->eos = 1;
				av_packet_unref(&ctx->avpacket);
				ctx->avpacket.size = 0;
				free(seqHeader);
				return ret;
			}
		}
#ifdef ENABLE_FILE_DECODE_WRITE_FILE
		if (ctx->file_decoderfp) {
			fwrite(inputBuffer.vstream_buf.vir_ptr, 1, inputBuffer.vstream_buf.size, ctx->file_decoderfp);
		}
#endif
		ret = hb_mm_mc_queue_input_buffer(decCtx, &inputBuffer, 100);
		if (ret < 0) {
			vio_gtest_dbg("%s read video hb_mm_mc_queue_input_buffer fail.\n", TAG);
		} else {
			vio_gtest_dbg("%s file decodec hb_mm_mc_queue_input_buffer done.\n", TAG);
		}
	}

	if (ret != 0 && ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		char info[256];
		hb_mm_strerror(ret, info, 256);
		vio_gtest_dbg("%s dequeue input buffer fail.(%s)\n", TAG, info);
		if (ctx->avpacket.size != 0) {
			av_packet_unref(&ctx->avpacket);
			ctx->avpacket.size = 0;
		}
	} else if (ret == (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
		//vio_gtest_dbg("%s read video hb_mm_mc_dequeue_input_buffer. retry\n", TAG);
	}
	free(seqHeader);
	return ret;
}

static void *file_video_decoder_thread(void *arg)
{
	int ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		vio_gtest_dbg("%s Invalid argument!\n", TAG);
		return NULL;
	}

	while (!ret && !ctx->eos && ctx->terminate != 1) {
		ret = read_video_stream_from_file(ctx);
		if (ret < 0) {
			printf("%s %s happens error. ret %d\n", TAG, __FUNCTION__, ret);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n", TAG, __FUNCTION__, ret, ctx->terminate,
		      ctx->eos);
	return NULL;
}

int startFileDecoder(MediaRecorderTestContext *mr_ctx)
{
	int ret = 0, thread_ret = 0;
	char inputSuffix[MAX_FILE_PATH] = "_dec.mp4";
	media_codec_context_t *vcodec_ctx;
	mc_video_codec_dec_params_t *dec_params;
	int pic_width, pic_height;

	if (!mr_ctx || !mr_ctx->decCtx) {
		vio_gtest_dbg("%s Invalid parameters.\n", TAG);
		return -1;
	}

#ifdef ENABLE_FILE_DECODE_WRITE_FILE
	char debugOutputFile[MAX_FILE_PATH];
	snprintf(debugOutputFile, MAX_FILE_PATH * 2, "%sfiledecodec.stream", G_OUTPUT_PREFIX);
	mr_ctx->file_decoderfp = fopen(debugOutputFile, "wb");

	if (!mr_ctx->file_decoderfp) {
		vio_gtest_dbg("%s Failed to open %s.\n", TAG, debugOutputFile);
	}
	vio_gtest_dbg("%s Jamy file check parameters.fd %d file %s\n", TAG, mr_ctx->file_decoderfp, debugOutputFile);
#endif

	vcodec_ctx = mr_ctx->decCtx;
	dec_params = &vcodec_ctx->video_dec_params;

	if (mr_ctx->testCodec == TEST_CODEC_ID_H265) {
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_H265;
	} else if (mr_ctx->testCodec == TEST_CODEC_ID_H264) {
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_H264;
	} else {
		vio_gtest_dbg("%s Invalid codec id(%d). Should be [%d, %d]. Using %d to do "
			      "encoding\n",
			      TAG, mr_ctx->testCodec, TEST_CODEC_ID_H265, TEST_CODEC_ID_H264, TEST_CODEC_ID_H265);
		mr_ctx->testCodec = TEST_CODEC_ID_H265;
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_H265;
	}
	//coverity[overrun-buffer-arg:SUPPRESS]
	snprintf(mr_ctx->decInputFileName, MAX_FILE_PATH * 3, "%s%s%s", mr_ctx->video_output_prefix,
		 mGlobalCodecName[mr_ctx->testCodec], inputSuffix);

	ret = avformat_open_input(&mr_ctx->avContext, mr_ctx->decInputFileName, 0, 0);
	if (ret != 0) {
		vio_gtest_dbg("%s Failed to do avformat_open_input %s.\n", TAG, mr_ctx->decInputFileName);
		return -1;
	}
	ret = avformat_find_stream_info(mr_ctx->avContext, 0);
	if (ret != 0) {
		vio_gtest_dbg("%s Failed to do avformat_find_stream_info.\n", TAG);
		return -1;
	}
	mr_ctx->videoIndex = av_find_best_stream(mr_ctx->avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
	if (mr_ctx->videoIndex < 0) {
		vio_gtest_dbg("%s Invalid video index %d.\n", TAG, mr_ctx->videoIndex);
		return -1;
	}

	av_init_packet(&mr_ctx->avpacket);
	mr_ctx->eos = 0;
	mr_ctx->seqHeaderSize = 0;
	mr_ctx->firstPacket = 1;

	vcodec_ctx->encoder = 0;
	dec_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	pic_width = mr_ctx->avContext->streams[mr_ctx->videoIndex]->codecpar->width;
	pic_height = mr_ctx->avContext->streams[mr_ctx->videoIndex]->codecpar->height;
	dec_params->bitstream_buf_size = ((pic_width + 0x1f) & ~0x1f) * ((pic_height + 0x1f) & ~0x1f) * 1.5;
	dec_params->bitstream_buf_count = 6;
	dec_params->frame_buf_count = 6;
	if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_H265) {
		dec_params->h265_dec_config.bandwidth_Opt = 1;
		dec_params->h265_dec_config.reorder_enable = 1;
		dec_params->h265_dec_config.skip_mode = 0;
		dec_params->h265_dec_config.cra_as_bla = 0;
		dec_params->h265_dec_config.dec_temporal_id_mode = 0;
		dec_params->h265_dec_config.target_dec_temporal_id_plus1 = 0;
	} else {
		dec_params->h264_dec_config.bandwidth_Opt = 1;
		dec_params->h264_dec_config.reorder_enable = 1;
		dec_params->h264_dec_config.skip_mode = 0;
	}

	// initialize media codec
	ret = hb_mm_mc_initialize(vcodec_ctx);
	if (ret) {
		return -1;
	}
	vio_gtest_dbg("%s hb_mm_mc_initialize done.\n", TAG);

	ret = hb_mm_mc_configure(vcodec_ctx);
	if (ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}
	vio_gtest_dbg("%s hb_mm_mc_configure done.\n", TAG);

	ret = hb_mm_mc_start(vcodec_ctx, NULL);
	if (ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}
	vio_gtest_dbg("%s hb_mm_mc_start done.\n", TAG);

	if ((thread_ret = pthread_create(&mr_ctx->video_decoder_thread, NULL, file_video_decoder_thread, mr_ctx)) !=
	    0) {
		vio_gtest_dbg("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		hb_mm_mc_stop(vcodec_ctx);
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}
	vio_gtest_dbg("%s video_decoder_thread done.\n", TAG);

	return 0;
}

int stopFileDecoder(MediaRecorderTestContext *mr_ctx)
{
	hb_s32 ret = 0;
	void *status;
	if (!mr_ctx || !mr_ctx->decCtx) {
		vio_gtest_dbg("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->video_decoder_thread) {
		if ((ret = pthread_join(mr_ctx->video_decoder_thread, &status)) == 0) {
			mr_ctx->video_decoder_thread = 0;
		} else {
			vio_gtest_dbg("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

#ifdef ENABLE_FILE_DECODE_WRITE_FILE
	if (mr_ctx->file_decoderfp) {
		fclose(mr_ctx->file_decoderfp);
	}
#endif
	hb_mm_mc_stop(mr_ctx->decCtx);

	ret = hb_mm_mc_release(mr_ctx->decCtx);

	return ret;
}

static int codec_frame_trans_vpsbuf(const media_codec_buffer_t *frame_buf, hb_vio_buffer_t *vpm_buf)
{
	if (frame_buf == NULL || vpm_buf == NULL) {
		vio_gtest_dbg("%s null param in codec_frame_trans_vpsbuf\n", TAG);
		return -1;
	}

	vpm_buf->img_addr.paddr[0] = frame_buf->vframe_buf.phy_ptr[0];
	vpm_buf->img_addr.paddr[1] = frame_buf->vframe_buf.phy_ptr[1];
	vpm_buf->img_addr.paddr[2] = frame_buf->vframe_buf.phy_ptr[2];

	vpm_buf->img_addr.addr[0] = frame_buf->vframe_buf.vir_ptr[0];
	vpm_buf->img_addr.addr[1] = frame_buf->vframe_buf.vir_ptr[1];
	vpm_buf->img_addr.addr[2] = frame_buf->vframe_buf.vir_ptr[2];

	vpm_buf->img_info.size[0] = frame_buf->vframe_buf.compSize[0];
	vpm_buf->img_info.size[1] = frame_buf->vframe_buf.compSize[1];
	vpm_buf->img_info.size[2] = frame_buf->vframe_buf.compSize[2];

	vpm_buf->img_addr.width = frame_buf->vframe_buf.width;
	vpm_buf->img_addr.height = frame_buf->vframe_buf.height;
	vpm_buf->img_addr.stride_size = frame_buf->vframe_buf.stride;
	vpm_buf->img_info.buf_index = frame_buf->vframe_buf.src_idx;
	vpm_buf->img_info.planeCount = 2;

	vio_gtest_dbg("codec buf info size %d x %d stride %d buf_idx %d\n", vpm_buf->img_addr.width,
		      vpm_buf->img_addr.height, vpm_buf->img_addr.stride_size, vpm_buf->img_info.buf_index);

	vio_gtest_dbg("codec bufinfo paddr0 0x%llx paddr1 0x%llx, vaddr0 0x%lx vaddr1 0x%lx, plane0 %u plane1 %u\n",
		      vpm_buf->img_addr.paddr[0], vpm_buf->img_addr.paddr[1], (uintptr_t)vpm_buf->img_addr.addr[0],
		      (uintptr_t)vpm_buf->img_addr.addr[1], vpm_buf->img_info.size[0], vpm_buf->img_info.size[1]);

	if (vpm_buf->img_addr.addr[0] == NULL || vpm_buf->img_addr.addr[1] == NULL || vpm_buf->img_addr.width == 0 ||
	    vpm_buf->img_addr.height == 0 || vpm_buf->img_info.size[0] == 0 || vpm_buf->img_info.size[1] == 0) {
		vio_gtest_dbg("invaild codec buf info.\n");
		return -1;
	}

	return 0;
}

static int pym_feedback_codec(const media_codec_buffer_t *frame_buf, vpm_test_context *context)
{
	int ret = 0;
	char fb_src_file[80];

	if (frame_buf == NULL || context == NULL) {
		vio_gtest_dbg("%s null param in pym_feedback_codec\n", TAG);
		return -1;
	}
	work_info_t *info = &context->work_info;

	hb_vio_buffer_t src_vpm_buf;
	pym_buffer_v3_t pym_buf;

	VIO_DATA_TYPE_E pym_data_type;
	uint32_t pym_id = context->pym_id;
	info->work_count++;

	pym_data_type = HB_VIO_PYM_DATA_V3;
	PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)context->pym_show_layer;

	vio_gtest_dbg("%s pym_feedback_codec start.\n", TAG);

	memset(&src_vpm_buf, 0, sizeof(hb_vio_buffer_t));
	ret = codec_frame_trans_vpsbuf(frame_buf, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("%s codec_frame_trans_vpsbuf failed. invaild buf\n", TAG);
		return -1;
	}

	if (context->need_dump) {
		snprintf(fb_src_file, sizeof(fb_src_file), "pym_codec_fb_src_loop%d.yuv", info->work_count);
		dumpToFile2plane(fb_src_file, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
				 src_vpm_buf.img_info.size[0], src_vpm_buf.img_info.size[1]);
	}

	vio_gtest_dbg("RUN PYM buf info paddr0 0x%llx paddr1 0x%llx,vaddr0 0x%lx vaddr1 0x%lx, plane0 %u plane1 %u\n",
		      src_vpm_buf.img_addr.paddr[0], src_vpm_buf.img_addr.paddr[1], (uintptr_t)src_vpm_buf.img_addr.addr[0],
		      (uintptr_t)src_vpm_buf.img_addr.addr[1], src_vpm_buf.img_info.size[0], src_vpm_buf.img_info.size[1]);

	vio_gtest_dbg("RUN PYM buf info size %d x %d stride %d buf_idx %d\n", src_vpm_buf.img_addr.width,
		      src_vpm_buf.img_addr.height, src_vpm_buf.img_addr.stride_size, src_vpm_buf.img_info.buf_index);

	ret = hb_vio_run_pym(info->pipe_id, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u) hb_vio_run_pym failed\n", info->pipe_id);
		return -1;
	}

	ret = hb_vio_get_data(info->pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u) HB_VIO_PYM_ADV_DATA get failed\n", info->pipe_id);
		return -1;
	}

	pym_buf_info_print(&pym_buf);

	if (context->need_bpu_process == 1) {
		ret = bpu_module_process(context, pym_data_type, &pym_buf, pym_layer_type, NULL); //Normal buf NULL
		if (ret < 0) {
			vio_gtest_dbg(" pipe(%u) bpu_module_process failed\n", info->pipe_id);
		}
	}

#if 0
	uint64_t vaddr = (uint64_t)pym_buf.src_out.addr[0];
	uint64_t size = pym_buf.pym_img_info.size[0];

	ret = hb_mem_flush_buf_with_vaddr(vaddr, size);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  failed\n", info->pipe_id);
	} else {
		vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  sucess\n", info->pipe_id);
	}
#endif

#ifdef ENABLE_HBPLAYER
	if (context->pym_show_layer >= PYM_DS0_DATA && context->pym_show_layer < PYM_INVAILD_DATA &&
	    context->isp_show != HBPLAYER_ISP_DATA_ENABLE && (context->hbplayer_show)) {
		pym_img_hbplayer_show((void *)multi_media_event, &pym_buf, pym_layer_type);
	}
#endif

#ifdef ENABLE_DISPLAY
	if (context->iar_display > 0 && context->pym_show_layer >= 0) {
		address_info_t img_info;
		memset(&img_info, 0, sizeof(address_info_t));
		int ret = pym_layer_img_info_attach(&pym_buf, pym_layer_type, &img_info);
		if (ret == 0) {
			display_frame_yuv((void *)img_info.addr[0], (void *)img_info.addr[1]);
			vio_gtest_dbg("pym layer %d info for iar set done\n", (int)pym_layer_type);
		} else {
			vio_gtest_dbg("pym layer %d info invaild for iar.\n", (int)pym_layer_type);
		}
	}
#endif

	if (1 == context->need_dump) {
		//worker thread dump
		dp_info_t dump_info = {0};
		dump_info.pipe_id = info->pipe_id;
		dump_info.enable = PYM_BUF_DUMP;
		memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
		dp_worker_data_process(&dump_info);
	} else if (2 == context->need_dump) {
		//local dump
		dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame %d buf%d free failed.\n", info->pipe_id, pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
	} else {
		vio_gtest_dbg("pipe(%u)pym frame %d buf%d free done.\n", info->pipe_id, pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
	}
	return ret;
	return -1;
}

static int feedback_yuv_to_vio(MediaRecorderTestContext *ctx)
{
	int ret = 0;
	media_codec_context_t *decCtx;
	if (!ctx || (!ctx->decCtx && !ctx->capDecCtx)) {
		vio_gtest_dbg("%s Failed to display video frame.\n", TAG);
		return -1;
	}

	if (ctx->decCtx) {
		decCtx = ctx->decCtx;
	} else if (ctx->capDecCtx) {
		decCtx = ctx->capDecCtx;
	} else {
		vio_gtest_dbg("%s No ctx to display.\n", TAG);
		return -1;
	}

	vpm_test_context *vpm_ctx = ctx->vpm_context;

	media_codec_buffer_t frameBuffer;
	memset(&frameBuffer, 0x00, sizeof(media_codec_buffer_t));
	media_codec_output_buffer_info_t outputInfo;
	memset(&outputInfo, 0x00, sizeof(media_codec_output_buffer_info_t));

	ret = hb_mm_mc_dequeue_output_buffer(decCtx, &frameBuffer, &outputInfo, 30);
	if (!ret) {
		//feedback to vio
		ret = pym_feedback_codec(&frameBuffer, vpm_ctx);
		if (ret < 0) {
			ret = hb_mm_mc_queue_output_buffer(decCtx, &frameBuffer, -1);
			if (ret) {
				vio_gtest_dbg("%s Failed to queue video output frame: %d.\n", TAG, ret);
			} else {
				vio_gtest_dbg("%s queue video output frame done %d.\n", TAG, ret);
			}
			vio_gtest_dbg("%s pym_feedback_codec failed.\n", TAG);
			return -1;
		}
		if (ctx->terminate || frameBuffer.vframe_buf.frame_end) {
			vio_gtest_dbg("%s There is no more output data. terminate %d frame_end %d\n", TAG,
				      ctx->terminate, frameBuffer.vframe_buf.frame_end);
			ctx->feedback_thread_finished = 1;
		}
		ret = hb_mm_mc_queue_output_buffer(decCtx, &frameBuffer, -1);
		if (ret) {
			vio_gtest_dbg("%s Failed to queue video output frame: %d.\n", TAG, ret);
		} else {
			vio_gtest_dbg("%s queue video output frame done %d.\n", TAG, ret);
		}
	} else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	} else {
		vio_gtest_dbg("%s Failed to dequeue video output frame buffer: %d.\n", TAG, ret);
	}
	if (ctx->terminate) {
		ctx->feedback_thread_finished = 1;
	}
	return ret;
}

static void *vio_feedback_thread(void *arg)
{
	int ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		vio_gtest_dbg("%s Invalid argument!\n", TAG);
		return NULL;
	}

	while (!ret && !ctx->feedback_thread_finished) {
		ret = feedback_yuv_to_vio(ctx);
		if (ret) {
			vio_gtest_dbg("%s %s happens error!\n", TAG, __FUNCTION__);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n", TAG, __FUNCTION__, ret, ctx->terminate,
		      ctx->feedback_thread_finished);
	return NULL;
}

int startVIOFeedback(MediaRecorderTestContext *mr_ctx)
{
	int thread_ret = 0;

	if ((thread_ret = pthread_create(&mr_ctx->feedback_vio_thread, NULL, vio_feedback_thread, mr_ctx)) != 0) {
		vio_gtest_dbg("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		return -1;
	}

	return 0;
}

int stopVIOFeedback(MediaRecorderTestContext *mr_ctx)
{
	int ret = 0;
	void *status;
	if (!mr_ctx) {
		vio_gtest_dbg("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->feedback_vio_thread) {
		if ((ret = pthread_join(mr_ctx->feedback_vio_thread, &status)) == 0) {
			mr_ctx->feedback_vio_thread = 0;
		} else {
			vio_gtest_dbg("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

	return ret;
}

static hb_s32 display_dec_frame(MediaRecorderTestContext *ctx)
{
	hb_s32 ret = 0;
	media_codec_context_t *decCtx;

	if (!ctx || (!ctx->decCtx)) {
		vio_gtest_dbg("%s Failed to display video frame.\n", TAG);
		return -1;
	}

	if (ctx->decCtx) {
		decCtx = ctx->decCtx;
	} else {
		vio_gtest_dbg("%s No ctx to display.\n", TAG);
		return -1;
	}
	media_codec_buffer_t frameBuffer;
	memset(&frameBuffer, 0x00, sizeof(media_codec_buffer_t));
	media_codec_output_buffer_info_t outputInfo;
	memset(&outputInfo, 0x00, sizeof(media_codec_output_buffer_info_t));
	ret = hb_mm_mc_dequeue_output_buffer(decCtx, &frameBuffer, &outputInfo, 30);
	if (!ret) {
#ifdef ENABLE_DISPLAY
		/* display */
		if (ctx->terminate || frameBuffer.vframe_buf.frame_end) {
			vio_gtest_dbg("%s There is no more output data!\n", TAG);
			ctx->display_thread_finished = 1;
		} else {
			hb_disp_set_video_bufaddr(frameBuffer.vframe_buf.vir_ptr[0], frameBuffer.vframe_buf.vir_ptr[1],
						  NULL, NULL);
			if (ctx->fps != 0) {
				usleep(1000000 / ctx->fps);
			}
			if (hb_disp_get_display_done() != 1) {
				vio_gtest_dbg("%s Warning:display isn't finished!\n", TAG);
			}
		}
#endif
		ret = hb_mm_mc_queue_output_buffer(decCtx, &frameBuffer, -1);
		if (ret) {
			vio_gtest_dbg("%s Failed to queue video output frame: %d.\n", TAG, ret);
		}
	} else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	} else {
		vio_gtest_dbg("%s Failed to dequeue video output frame buffer: %d.\n", TAG, ret);
	}
	if (ctx->terminate) {
		ctx->display_thread_finished = 1;
	}
	return ret;
}

static void *dec_display_thread(void *arg)
{
	hb_s32 ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		vio_gtest_dbg("%s Invalid argument!\n", TAG);
		return NULL;
	}

	while (!ret && !ctx->display_thread_finished) {
		ret = display_dec_frame(ctx);
		if (ret) {
			vio_gtest_dbg("%s %s happens error!\n", TAG, __FUNCTION__);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
	}

	vio_gtest_dbg("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n", TAG, __FUNCTION__, ret, ctx->terminate,
		      ctx->display_thread_finished);
	return NULL;
}

int startDisplay(MediaRecorderTestContext *mr_ctx)
{
	hb_s32 thread_ret = 0;

	vio_gtest_dbg("%s Display cfg file name %s\n", TAG, mr_ctx->dispCfgFileName);

#ifdef ENABLE_DISPLAY
	int ret = 0;
	ret = hb_disp_init_dev_cfg(0, mr_ctx->dispCfgFileName);
	if (ret < 0) {
		vio_gtest_dbg("%s Failed to init system display.\n", TAG);
		return -1;
	}

	ret = hb_disp_start();
	if (ret < 0) {
		hb_disp_close();
		vio_gtest_dbg("%s Failed to start system display.\n", TAG);
		return -1;
	}

	ret = hb_disp_layer_off(1);
	if (ret < 0) {
		hb_disp_close();
		vio_gtest_dbg("%s Failed to turn off graphic layer1.\n", TAG);
		return -1;
	}
	ret = hb_disp_layer_off(2);
	if (ret < 0) {
		hb_disp_close();
		vio_gtest_dbg("%s Failed to turn off graphic layer2.\n", TAG);
		return -1;
	}
	ret = hb_disp_layer_off(3);
	if (ret < 0) {
		hb_disp_close();
		vio_gtest_dbg("%s Failed to turn off graphic layer3.\n", TAG);
		return -1;
	}

#endif

	if ((thread_ret = pthread_create(&mr_ctx->video_display_thread, NULL, dec_display_thread, mr_ctx)) != 0) {
		vio_gtest_dbg("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		return -1;
	}

	return 0;
}

int stopDisplay(MediaRecorderTestContext *mr_ctx)
{
	hb_s32 ret = 0;
	void *status;
	if (!mr_ctx) {
		vio_gtest_dbg("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->video_display_thread) {
		if ((ret = pthread_join(mr_ctx->video_display_thread, &status)) == 0) {
			mr_ctx->video_display_thread = 0;
		} else {
			vio_gtest_dbg("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}
#ifdef ENABLE_DISPLAY
	hb_disp_stop();
	hb_disp_close();
#endif

	return 0;
}

static int read_input_stream(MediaRecorderTestContext *ctx)
{
	int ret = 0;
	media_codec_context_t *decCtx;
	uint8_t *seqHeader = NULL;
	media_codec_buffer_t inputBuffer;

	if (!ctx || !ctx->decCtx || !ctx->avContext) {
		vio_gtest_dbg("%s Failed to read video stream from file.\n", TAG);
		return -1;
	}
	decCtx = ctx->decCtx;
	memset(&inputBuffer, 0x00, sizeof(inputBuffer));

	ret = hb_mm_mc_dequeue_input_buffer(decCtx, &inputBuffer, 30);

	if (!ret) {
		if (!ctx->avpacket.size) {
			ret = av_read_frame(ctx->avContext, &ctx->avpacket);
		}
		if (ret < 0) {
			if (ret == AVERROR_EOF || ctx->avContext->pb->eof_reached == 1) {
				vio_gtest_dbg("%s There is no more input data!\n", TAG);
			} else {
				vio_gtest_dbg("%s Failed to av_read_frame error(0x%08x)\n", TAG, ret);
			}
			inputBuffer.vstream_buf.stream_end = 1;
			inputBuffer.vstream_buf.size = 0;
			ctx->eos = 1;
			ret = 0;
		} else {
			if (ctx->firstPacket != 0) {
				AVCodecParameters *codec;
				int retSize = 0;
				int headerSize = 0;
				codec = ctx->avContext->streams[ctx->videoIndex]->codecpar;
				headerSize = codec->extradata_size + 1024;
				seqHeader = (uint8_t *)malloc(headerSize);
				if (seqHeader == NULL) {
					vio_gtest_dbg("%s Failed to malloc seqHeader\n", TAG);
					ret = -1;
					ctx->eos = 1;
					av_packet_unref(&ctx->avpacket);
					ctx->avpacket.size = 0;
					return ret;
				}
				memset((void *)seqHeader, 0x00, headerSize);
				ctx->seqHeaderSize = build_dec_seq_header(seqHeader, ctx->decCtx->codec_id,
									  ctx->avContext->streams[ctx->videoIndex],
									  &retSize);
				if (ctx->seqHeaderSize < 0) {
					ret = -1;
					ctx->eos = 1;
					free(seqHeader);
					av_packet_unref(&ctx->avpacket);
					ctx->avpacket.size = 0;
					return ret;
				}
				ctx->firstPacket = 0;
			}
			if ((ctx->avpacket.size <= (int)inputBuffer.vstream_buf.size) &&
			    (ctx->seqHeaderSize <= (int)inputBuffer.vstream_buf.size)) {
				int bufSize = 0;
				if (ctx->seqHeaderSize && seqHeader != NULL) {
					memcpy((char *)inputBuffer.vstream_buf.vir_ptr, seqHeader, ctx->seqHeaderSize);
					bufSize = ctx->seqHeaderSize;
					free(seqHeader);
					seqHeader = NULL;
				} else {
					memcpy((char *)inputBuffer.vstream_buf.vir_ptr, ctx->avpacket.data,
					       ctx->avpacket.size);
					bufSize = ctx->avpacket.size;
					av_packet_unref(&ctx->avpacket);
					ctx->avpacket.size = 0;
				}
				inputBuffer.vstream_buf.size = bufSize;
			} else {
				vio_gtest_dbg("%s The stream buffer is too small!\n", TAG);
				ret = -1;
				ctx->eos = 1;
				av_packet_unref(&ctx->avpacket);
				ctx->avpacket.size = 0;
				free(seqHeader);
				return ret;
			}
		}
		ret = hb_mm_mc_queue_input_buffer(decCtx, &inputBuffer, 100);
	}

	if (ret != 0 && ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		char info[256];
		hb_mm_strerror(ret, info, 256);
		vio_gtest_dbg("%s dequeue input buffer fail.(%s)\n", TAG, info);
		if (ctx->avpacket.size != 0) {
			av_packet_unref(&ctx->avpacket);
			ctx->avpacket.size = 0;
		}
	} else if (ret == (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	}
	free(seqHeader);
	return ret;
}

static void *emmc_video_decoder_thread(void *arg)
{
	int ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		vio_gtest_dbg("%s Invalid argument!\n", TAG);
		return NULL;
	}

	while (!ret && !ctx->eos && ctx->terminate != 1) {
		ret = read_input_stream(ctx);
		if (ret) {
			vio_gtest_dbg("%s %s happens error!\n", TAG, __FUNCTION__);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
	}

	vio_gtest_dbg("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n", TAG, __FUNCTION__, ret, ctx->terminate,
		      ctx->eos);
	return NULL;
}

int startEMMCDecoder(MediaRecorderTestContext *mr_ctx)
{
	int ret = 0, thread_ret = 0;
	media_codec_context_t *vcodec_ctx;
	mc_video_codec_dec_params_t *dec_params;
	int pic_width, pic_height;

	if (!mr_ctx || !mr_ctx->decCtx) {
		vio_gtest_dbg("%s Invalid parameters.\n", TAG);
		return -1;
	}
	vcodec_ctx = mr_ctx->decCtx;
	dec_params = &vcodec_ctx->video_dec_params;

	if (mr_ctx->testCodec == TEST_CODEC_ID_H265) {
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_H265;
	} else {
		vio_gtest_dbg("%s Invalid codec id(%d). Should be %d. Using %d to do "
			      "encoding\n",
			      TAG, mr_ctx->testCodec, TEST_CODEC_ID_H265, TEST_CODEC_ID_H265);
		mr_ctx->testCodec = TEST_CODEC_ID_H265;
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_H265;
	}

	vio_gtest_dbg("%s Decode file name %s\n", TAG, mr_ctx->eMMCdecFileName);

	ret = avformat_open_input(&mr_ctx->avContext, mr_ctx->eMMCdecFileName, 0, 0);
	if (ret != 0) {
		vio_gtest_dbg("%s Failed to do avformat_open_input.\n", TAG);
		return -1;
	}
	ret = avformat_find_stream_info(mr_ctx->avContext, 0);
	if (ret != 0) {
		vio_gtest_dbg("%s Failed to do avformat_find_stream_info.\n", TAG);
		return -1;
	}
	mr_ctx->videoIndex = av_find_best_stream(mr_ctx->avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
	if (mr_ctx->videoIndex < 0) {
		vio_gtest_dbg("%s Invalid video index %d.\n", TAG, mr_ctx->videoIndex);
		return -1;
	}

	av_init_packet(&mr_ctx->avpacket);
	mr_ctx->eos = 0;
	mr_ctx->seqHeaderSize = 0;
	mr_ctx->firstPacket = 1;

	vcodec_ctx->encoder = 0;
	dec_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	pic_width = mr_ctx->avContext->streams[mr_ctx->videoIndex]->codecpar->width;
	pic_height = mr_ctx->avContext->streams[mr_ctx->videoIndex]->codecpar->height;
	dec_params->bitstream_buf_size = ((pic_width + 0x1f) & ~0x1f) * ((pic_height + 0x1f) & ~0x1f) * 1.5;
	dec_params->bitstream_buf_count = 6;
	dec_params->frame_buf_count = 6;
	dec_params->h265_dec_config.bandwidth_Opt = 1;
	dec_params->h265_dec_config.reorder_enable = 1;
	dec_params->h265_dec_config.skip_mode = 0;
	dec_params->h265_dec_config.cra_as_bla = 0;
	dec_params->h265_dec_config.dec_temporal_id_mode = 0;
	dec_params->h265_dec_config.target_dec_temporal_id_plus1 = 0;

	ret = hb_mm_mc_initialize(vcodec_ctx);
	if (ret) {
		return -1;
	}

	ret = hb_mm_mc_configure(vcodec_ctx);
	if (ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	ret = hb_mm_mc_start(vcodec_ctx, NULL);
	if (ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	if ((thread_ret = pthread_create(&mr_ctx->video_decoder_thread, NULL, emmc_video_decoder_thread, mr_ctx)) !=
	    0) {
		vio_gtest_dbg("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		hb_mm_mc_stop(vcodec_ctx);
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	return 0;
}

int stopEMMCDecoder(MediaRecorderTestContext *mr_ctx)
{
	hb_s32 ret = 0;
	void *status;
	if (!mr_ctx || !mr_ctx->decCtx) {
		vio_gtest_dbg("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->video_decoder_thread) {
		if ((ret = pthread_join(mr_ctx->video_decoder_thread, &status)) == 0) {
			mr_ctx->video_decoder_thread = 0;
		} else {
			vio_gtest_dbg("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

	hb_mm_mc_stop(mr_ctx->decCtx);

	ret = hb_mm_mc_release(mr_ctx->decCtx);

	return ret;
}
