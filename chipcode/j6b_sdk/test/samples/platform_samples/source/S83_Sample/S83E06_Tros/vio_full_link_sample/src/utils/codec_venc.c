/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "codec_process.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include <poll.h>

#define ENCODE_PYM_DS_OUT 0
#define LAST_FRAME_FLAG	(uint64_t)(-1)
pthread_t codec_thid[HB_VIO_PIPELINE_MAX];	// Notes: MAX_VPU_INSTANCE=32
MediaCodecTestContext g_codec_ctx[HB_VIO_PIPELINE_MAX];

char g_outputfilename[HB_VIO_PIPELINE_MAX][255];
int g_codec_width = 512;
int g_codec_height = 512;

int32_t push_pym_buffer_to_post_for_codec(uint32_t pipe_id,
		pym_buffer_v3_t *pym_buf, int32_t is_last_frame)
{
	MediaCodecTestContext *ctx = &g_codec_ctx[pipe_id];
	buf_trans_controler *buf_ctl = ctx->previous_module_buf_ctl;
	if (buf_ctl == NULL) {
		printf("buf_ctl was null.\n");
		return -1;
	}
	if (pym_buf == NULL && is_last_frame == 0) {
		printf("pym_buf == NULL and not last frame.\n");
		return -1;
	}
	buf_ctl_en_lock(buf_ctl);
	queue_node_t *buf_node = (queue_node_t *)pop_queue(buf_ctl, FREE);
	if (buf_node == NULL) {
		buf_ctl_un_lock(buf_ctl);
		printf("pym trans free node was null, release pym buf.\n");
		if (pym_buf != NULL)
			hb_vio_free_pymbuf(pipe_id, pym_buf->pym_img_info.data_type, pym_buf);
		return -1;
	}
	if (is_last_frame == 1) {
		buf_node->pym_buf_v3.pym_img_info.time_stamp = LAST_FRAME_FLAG;
		push_queue(buf_ctl, &(buf_node->node), READY);
	} else {
		// buf_node->pym_buf_v3 = *pym_buf;
		if (pym_buf == NULL) {
			printf("%s pym_buf was null.\n",__func__);
			return -1;
		}

		memcpy(&buf_node->pym_buf_v3, pym_buf, sizeof(*pym_buf));
		push_queue(buf_ctl, &(buf_node->node), READY);
	}
	buf_ctl_un_lock(buf_ctl);
	return 0;
}


static int get_vio_img_from_post(MediaCodecTestContext *ctx,
		buf_trans_controler *buf_ctl, pym_buffer_v3_t *pym_buf)
{
	if (buf_ctl == NULL || buf_ctl->data_type != HB_VIO_PYM_DATA_V3 || pym_buf == NULL) {
		printf("%s: invaild params.\n", __func__);
		return -1;
	}

	int ret = 0;
	queue_node_t *buf_node = NULL;
	struct timeval time_now, time_update;
	int64_t time_start_ms, time_update_ms;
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
				memcpy(pym_buf, &buf_node->pym_buf_v3, sizeof(*pym_buf));
				push_queue(buf_ctl, &(buf_node->node), PROCESS);
			}
			buf_ctl_un_lock(buf_ctl);
		} else {
			break;
		}
		if (ctx->terminate == TRUE) {
			return 0;
		}
		usleep(500);
		gettimeofday(&time_update, NULL);
		time_update_ms = time_update.tv_sec * 1000 + time_update.tv_usec / 1000;
	}

	if (buf_node == NULL) {
		printf("GET pym ready buf failed in time %lu\n", timeout);
		ret = -1;
	}
	return ret;
}

static int check_vio_img_encode_output(buf_trans_controler *buf_ctl,
					media_codec_buffer_t *output_buffer)
{
	if (buf_ctl == NULL || buf_ctl->data_type != HB_VIO_PYM_DATA_V3) {
		printf("%s: invaild params.\n", __func__);
		return -1;
	}
	int32_t ret = -1;
	int32_t pipeline = buf_ctl->id;

	buf_ctl_en_lock(buf_ctl);
	if (output_buffer->vstream_buf.stream_end == FALSE) {
		queue_head *node_pos, *node_next;
		queue_node_t *buf_node = NULL;
		pym_buffer_v3_t *pym_buf = NULL;
		list_for_each_safe(node_pos, node_next, &buf_ctl->buf_queue[PROCESS]) {
			buf_node = (queue_node_t *)list_entry(node_pos, queue_node_t, node);
			pym_buf = &buf_node->pym_buf_v3;
			if (pym_buf->pym_img_info.time_stamp == output_buffer->vstream_buf.pts) {
				trans_buf_queue(buf_ctl, node_pos, DONE);
				ret = 0;
				break;
			}
		}
	} else {
		queue_flush_Alltofree(buf_ctl);
		printf("pipe(%d) stream_end: status{FREE(%d) READY(%d) PROCESS(%d) DONE(%d)}\n",
			pipeline, buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
			buf_ctl->queued_count[PROCESS], buf_ctl->queued_count[DONE]);
		ret = 0;
	}
	buf_ctl_un_lock(buf_ctl);
	return ret;
}

static int free_vio_img_to_post(buf_trans_controler *buf_ctl)
{
	if (buf_ctl == NULL || buf_ctl->data_type != HB_VIO_PYM_DATA_V3) {
		printf("free_vio_img_to_post == > invaild param set\n");
		return -1;
	}
	int32_t pipeline = buf_ctl->id;
	queue_node_t *buf_node = NULL;
	pym_buffer_v3_t *pym_buf = NULL;

	buf_ctl_en_lock(buf_ctl);
	while (!vio_test_list_empty(&buf_ctl->buf_queue[DONE])) {
		buf_node = (queue_node_t *)pop_queue(buf_ctl, DONE);
		if (buf_node != NULL) {
			pym_buf = &buf_node->pym_buf_v3;
			hb_vio_free_pymbuf(pipeline, pym_buf->pym_img_info.data_type, pym_buf);
			push_queue(buf_ctl, &(buf_node->node), FREE);
		}
	}
	buf_ctl_un_lock(buf_ctl);
	return 0;
}

static int32_t read_video_frame(MediaCodecTestContext *ctx)
{
	int32_t ret = 0, pipe_id;
	media_codec_buffer_t inputBuffer;
	pym_buffer_v3_t pym_buf = {0};
	address_info_t *srcbuf = NULL;
	media_codec_context_t *context = ctx->context;
	buf_trans_controler *buf_ctl = ctx->previous_module_buf_ctl;
	if (context == NULL || buf_ctl == NULL) {
		printf("%s: Null encode task or buffer controller.\n", __FUNCTION__);
		return -1;
	}
	if (!context->video_enc_params.external_frame_buf) {	// nv12
		printf("%s: Not support internal buffer mode, skip.\n", __FUNCTION__);
		return -1;
	}

	pipe_id = buf_ctl->id;
	ret = get_vio_img_from_post(ctx, buf_ctl, &pym_buf);
	if (ctx->terminate == TRUE) {
		return 0;
	} else if (ret < 0) {
		printf("%s: pym buffer is null.\n", __FUNCTION__);
		return -1;
	}

	// process input buffers
	memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
	ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
	if (ret == (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		printf("%s: Timeout to dequeue input buffer.\n", __FUNCTION__);
		return ret;
	} else if (ret < 0) {
		printf("%s: dequeue input buffer fail(%d).\n", __FUNCTION__, ret);
		return ret;
	}

	srcbuf = &pym_buf.ds_out[ENCODE_PYM_DS_OUT];
	if (srcbuf == NULL || srcbuf->addr[0] == 0 || srcbuf->paddr[0] == 0) {
		printf("%s: ERROR: invalid ds0 buffer addr.\n", __FUNCTION__);
	} else {
		inputBuffer.vframe_buf.vir_ptr[0] = (hb_u8*)srcbuf->addr[0];
		inputBuffer.vframe_buf.vir_ptr[1] = (hb_u8*)srcbuf->addr[1];
		inputBuffer.vframe_buf.phy_ptr[0] = srcbuf->paddr[0];
		inputBuffer.vframe_buf.phy_ptr[1] = srcbuf->paddr[1];
		inputBuffer.vframe_buf.fd[0] = srcbuf->fd[0];
		inputBuffer.vframe_buf.pts = pym_buf.pym_img_info.time_stamp;
		if (pym_buf.pym_img_info.time_stamp != LAST_FRAME_FLAG) {
			printf("%s: pipe(%d) map frame(%d) buffer phys_addr(0x%lx).\n",
				__FUNCTION__, pipe_id, pym_buf.pym_img_info.frame_id,
				inputBuffer.vframe_buf.phy_ptr[0]);
		} else {
			printf("%s: There is no more input data!\n", __FUNCTION__);
			inputBuffer.vframe_buf.size = 0;
			inputBuffer.vframe_buf.frame_end = TRUE;
			ctx->lastFrame = 1;
		}
	}

	// ctx->input_num++;
	// ASSERT_EQ(do_encode_params_setting(ctx, &inputBuffer), 0);
	ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
	if (ret != 0) {
		printf("%s: queue input buffer fail(%d).\n", __FUNCTION__, ret);
	}
	return ret;
}


static int write_output_streams(MediaCodecTestContext *ctx, media_codec_buffer_t *outputBuffer)
{
	int32_t ret = 0;

	if (ctx == NULL) {
		return -1;
	}

	if (ctx->context == NULL || ctx->outFile == NULL || outputBuffer == NULL) {
		printf("Invalid parameters.\n");
		return -1;
	}

	fwrite(outputBuffer->vstream_buf.vir_ptr, outputBuffer->vstream_buf.size,
		1, ctx->outFile);

	return ret;
}

// poll mode
static void *do_poll_encoding_select(void *arg)
{
	hb_s32 ret = -1;
	int32_t poll_timeout = 3000;
	struct pollfd pfds = { 0 };
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	media_codec_context_t *context = ctx->context;
	int pollFd = ctx->pollEncFd;
	media_codec_buffer_t outputBuffer;
	media_codec_output_buffer_info_t info;

	if ((ctx->outFile == NULL) &&
		(ctx->outputFileName != NULL)) {
		ctx->outFile = fopen(ctx->outputFileName, "wb+");
		if (ctx->outFile == NULL) {
			printf("%s: Failed to open %s\n", __FUNCTION__, ctx->outputFileName);
			return NULL;
		}
	}

	do {
		pfds.fd = pollFd;
		pfds.events = (short)((uint16_t)POLLIN | (uint16_t)POLLERR);
		pfds.revents = 0;

		ret = poll(&pfds, 1, poll_timeout);
		if (ret < 0) {
			printf("%s: Failed to select fd = %d.(err %s)\n",
				 __FUNCTION__, pollFd, strerror(errno));
			break;
		} else if (ret == 0) {
			printf("%s: Timeout to poll fd = %d.\n", __FUNCTION__, pollFd);
			continue;
		}
		if (((uint16_t)pfds.revents & (uint16_t)POLLIN) == 0u) {
			printf("%s: Failed to test pollFd = %d in readFds.\n",
				__FUNCTION__, pollFd);
			continue;
		}
		// mc_inter_status_t status;
		// ASSERT_EQ(hb_mm_mc_get_status(context, &status), (int32_t)0);

		// process output buffers
		memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
		memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
		ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, 3000);
		if (ret == (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
			printf("%s: Timeout to dequeue output buffer.\n", __FUNCTION__);
			continue;
		} else if (ret < 0) {
			printf("%s: dequeue output buffer fail(ret=0x%x).\n", __FUNCTION__, ret);
			break;
		}

		/* buf_ctl: check pym buffer and free it. */
		ret = check_vio_img_encode_output(ctx->previous_module_buf_ctl,
				&outputBuffer);
		free_vio_img_to_post(ctx->previous_module_buf_ctl);
		if (ret < 0) {
			printf("%s: check_vio_img_encode_output fail\n", __FUNCTION__);
			break;
		}

		write_output_streams(ctx, &outputBuffer);
		ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
		if (outputBuffer.vstream_buf.stream_end) {
			printf("%s: There is no more output data!\n", __FUNCTION__);
			ctx->lastStream = 1;
			break;
		}
		if (ret) {
			break;
		}
	} while (!ctx->terminate && !ctx->lastStream);
	printf("%s: Reach lastStream(%d) or terminate(%d).\n",
		__FUNCTION__, ctx->lastStream, ctx->terminate);

	if (ctx->outFile != NULL) {
		(void)fclose(ctx->outFile);
	}
	return NULL;
}

void do_poll_encoding(void *arg)
{
	pthread_t thread_id;
	hb_s32 ret = 0;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	media_codec_context_t *context;

	context = ctx->context;
	ret = hb_mm_mc_initialize(context);
		if (ret != 0) {
		printf("%s: hb_mm_mc_initialize failed(%d).\n", __FUNCTION__, ret);
		return;
	}
	// set_message(ctx);

	ret = hb_mm_mc_configure(context);
	if (ret != 0) {
		printf("%s: hb_mm_mc_configure failed(%d).\n", __FUNCTION__, ret);
		hb_mm_mc_release(context);
		return;
	}

	mc_av_codec_startup_params_t startup_params;
	startup_params.video_enc_startup_params.receive_frame_number = 0;
	ret = hb_mm_mc_start(context, &startup_params);
	if (ret != 0) {
		printf("%s: hb_mm_mc_start failed(%d).\n", __FUNCTION__, ret);
		hb_mm_mc_release(context);
		return;
	}

	ret = hb_mm_mc_get_fd(context, &ctx->pollEncFd);
	if (ret != 0) {
		printf("%s: hb_mm_mc_get_fd failed(%d).\n", __FUNCTION__, ret);
		hb_mm_mc_stop(context);
		hb_mm_mc_release(context);
		return;
	}
	(void)pthread_create(&thread_id, NULL, (void* (*)(void*))do_poll_encoding_select, ctx);

	do {
		ret = read_video_frame(ctx);
		if (ret < 0) {
			printf("Fail to read_video_frame(ret=%d)\n", ret);
			ctx->terminate = 1;
		}
	} while (!ctx->terminate && !ctx->lastFrame);

	pthread_join(thread_id, NULL);
	ret = hb_mm_mc_close_fd(context, ctx->pollEncFd);
	if (ret != 0) {
		printf("%s: hb_mm_mc_close_fd fail(ret=0x%x).\n", __FUNCTION__, ret);
	}

	ret = hb_mm_mc_stop(context);
	if (ret != 0) {
		printf("%s: hb_mm_mc_stop failed(%d).\n", __FUNCTION__, ret);
	}

	ret = hb_mm_mc_release(context);
	if (ret != 0) {
		printf("%s: hb_mm_mc_release failed(%d).\n", __FUNCTION__, ret);
	}

	printf("%s: Quit thread.\n", __FUNCTION__);
}


static int get_rc_params(media_codec_context_t *context, mc_rate_control_params_t *rc_params)
{
	int ret = 0;
	ret = hb_mm_mc_get_rate_control_config(context, rc_params);
	if (ret != 0) {
		printf("Failed to get rc params ret=0x%x\n", ret);
		return -1;
	}
	switch (rc_params->mode) {
	case MC_AV_RC_MODE_H264CBR:
		rc_params->h264_cbr_params.intra_period = 30;
		rc_params->h264_cbr_params.intra_qp = 30;
		rc_params->h264_cbr_params.bit_rate = 5000;
		rc_params->h264_cbr_params.frame_rate = 30;
		rc_params->h264_cbr_params.initial_rc_qp = 20;
		rc_params->h264_cbr_params.vbv_buffer_size = 20;
		rc_params->h264_cbr_params.mb_level_rc_enalbe = 1;
		rc_params->h264_cbr_params.min_qp_I = 8;
		rc_params->h264_cbr_params.max_qp_I = 50;
		rc_params->h264_cbr_params.min_qp_P = 8;
		rc_params->h264_cbr_params.max_qp_P = 50;
		rc_params->h264_cbr_params.min_qp_B = 8;
		rc_params->h264_cbr_params.max_qp_B = 50;
		rc_params->h264_cbr_params.hvs_qp_enable = 1;
		rc_params->h264_cbr_params.hvs_qp_scale = 2;
		rc_params->h264_cbr_params.max_delta_qp = 10;
		rc_params->h264_cbr_params.qp_map_enable = 0;
		break;
	case MC_AV_RC_MODE_H264VBR:
		rc_params->h264_vbr_params.intra_qp = 20;
		rc_params->h264_vbr_params.intra_period = 30;
		rc_params->h264_vbr_params.intra_qp = 35;
		break;
	case MC_AV_RC_MODE_H264AVBR:
		rc_params->h264_avbr_params.intra_period = 15;
		rc_params->h264_avbr_params.intra_qp = 25;
		rc_params->h264_avbr_params.bit_rate = 2000;
		rc_params->h264_avbr_params.vbv_buffer_size = 3000;
		rc_params->h264_avbr_params.min_qp_I = 15;
		rc_params->h264_avbr_params.max_qp_I = 50;
		rc_params->h264_avbr_params.min_qp_P = 15;
		rc_params->h264_avbr_params.max_qp_P = 45;
		rc_params->h264_avbr_params.min_qp_B = 15;
		rc_params->h264_avbr_params.max_qp_B = 48;
		rc_params->h264_avbr_params.hvs_qp_enable = 0;
		rc_params->h264_avbr_params.hvs_qp_scale = 2;
		rc_params->h264_avbr_params.max_delta_qp = 5;
		rc_params->h264_avbr_params.qp_map_enable = 0;
		break;
	case MC_AV_RC_MODE_H264FIXQP:
		rc_params->h264_fixqp_params.force_qp_I = 23;
		rc_params->h264_fixqp_params.force_qp_P = 23;
		rc_params->h264_fixqp_params.force_qp_B = 23;
		rc_params->h264_fixqp_params.intra_period = 23;
		break;
	case MC_AV_RC_MODE_H264QPMAP:
		break;
	case MC_AV_RC_MODE_H265CBR:
		rc_params->h265_cbr_params.intra_period = 20;
		rc_params->h265_cbr_params.intra_qp = 30;
		rc_params->h265_cbr_params.bit_rate = 5000;
		rc_params->h265_cbr_params.frame_rate = 30;
		if (context->video_enc_params.width >= 480 ||
			context->video_enc_params.height >= 480) {
			rc_params->h265_cbr_params.initial_rc_qp = 30;
			rc_params->h265_cbr_params.vbv_buffer_size = 3000;
			rc_params->h265_cbr_params.ctu_level_rc_enalbe = 1;
		} else {
			rc_params->h265_cbr_params.initial_rc_qp = 20;
			rc_params->h265_cbr_params.vbv_buffer_size = 20;
			rc_params->h265_cbr_params.ctu_level_rc_enalbe = 1;
		}
		rc_params->h265_cbr_params.min_qp_I = 8;
		rc_params->h265_cbr_params.max_qp_I = 50;
		rc_params->h265_cbr_params.min_qp_P = 8;
		rc_params->h265_cbr_params.max_qp_P = 50;
		rc_params->h265_cbr_params.min_qp_B = 8;
		rc_params->h265_cbr_params.max_qp_B = 50;
		rc_params->h265_cbr_params.hvs_qp_enable = 1;
		rc_params->h265_cbr_params.hvs_qp_scale = 2;
		rc_params->h265_cbr_params.max_delta_qp = 10;
		rc_params->h265_cbr_params.qp_map_enable = 0;
		break;
	case MC_AV_RC_MODE_H265VBR:
		rc_params->h265_vbr_params.intra_qp = 20;
		rc_params->h265_vbr_params.intra_period = 30;
		rc_params->h265_vbr_params.intra_qp = 35;
		break;
	case MC_AV_RC_MODE_H265AVBR:
		rc_params->h265_avbr_params.intra_period = 15;
		rc_params->h265_avbr_params.intra_qp = 25;
		rc_params->h265_avbr_params.bit_rate = 2000;
		rc_params->h265_avbr_params.vbv_buffer_size = 3000;
		rc_params->h265_avbr_params.min_qp_I = 15;
		rc_params->h265_avbr_params.max_qp_I = 50;
		rc_params->h265_avbr_params.min_qp_P = 15;
		rc_params->h265_avbr_params.max_qp_P = 45;
		rc_params->h265_avbr_params.min_qp_B = 15;
		rc_params->h265_avbr_params.max_qp_B = 48;
		rc_params->h265_avbr_params.hvs_qp_enable = 0;
		rc_params->h265_avbr_params.hvs_qp_scale = 2;
		rc_params->h265_avbr_params.max_delta_qp = 5;
		rc_params->h265_avbr_params.qp_map_enable = 0;
		break;
	case MC_AV_RC_MODE_H265FIXQP:
		rc_params->h265_fixqp_params.force_qp_I = 23;
		rc_params->h265_fixqp_params.force_qp_P = 23;
		rc_params->h265_fixqp_params.force_qp_B = 23;
		rc_params->h265_fixqp_params.intra_period = 23;
		break;
	case MC_AV_RC_MODE_H265QPMAP:
		break;
	default:
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		break;
	}
	return ret;
}

// Notes: you can use previous module info to init.
void *codec_encoding(void *arg)
{
	struct sched_param s_parm;
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context;
	int32_t pipe_id = *(int32_t *)arg;
	MediaCodecTestContext *ctx = &g_codec_ctx[pipe_id];

	memset(&s_parm, 0, sizeof(s_parm));
	s_parm.sched_priority = 60;
	pthread_setschedparam(pthread_self(), SCHED_FIFO, &s_parm);

	context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	if (context == NULL) {
		printf("%s: malloc media_codec_context_t failed\n", __func__);
		return NULL;
	}

	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = MEDIA_CODEC_ID_H265;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = g_codec_width;
	params->height = g_codec_height;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->external_frame_buf = TRUE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	get_rc_params(context, &params->rc_params);

	params->gop_params.decoding_refresh_type = 2;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	params->gop_params.gop_preset_idx = 9;
#else
	params->gop_params.gop_preset_idx = 2;
#endif
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->enable_user_pts = TRUE;

	memset(ctx, 0x00, sizeof(MediaCodecTestContext));
	ctx->context = context;
	ctx->inputFileName = NULL;	// connect_previous_module
	ctx->previous_module_buf_ctl = buf_trans_controler_init(pipe_id, HB_VIO_PYM_DATA_V3, 8);
	if (ctx->previous_module_buf_ctl == NULL) {
		printf("%s: buf_trans_controler_init fail\n", __func__);
		free(context);
		return NULL;
	}
	snprintf(g_outputfilename[pipe_id], sizeof(g_outputfilename[pipe_id]),
				"%dx%d_pipe%d_pym_ds%d_total.h265",
				g_codec_width, g_codec_height, pipe_id, ENCODE_PYM_DS_OUT);
	ctx->outputFileName = g_outputfilename[pipe_id];

	do_poll_encoding(ctx);
	buf_trans_controler_deinit(ctx->previous_module_buf_ctl);
	free(context);
	return NULL;
}