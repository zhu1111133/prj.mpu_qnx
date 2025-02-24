#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
#include "hb_media_codec.h"
#include "hb_media_error.h"
#include "video_codec.h"

int32_t test_update_codec_output_file(MediaRecorderTestContext *mr_ctx)
{
	media_codec_context_t *vcodec_ctx;
	vcodec_ctx = &mr_ctx->encCtx;
	char		output_file[100];
	struct timespec cur_time;

	mr_ctx->output_update = 0;
	mr_ctx->output_num++;

	if (mr_ctx->encoderfp) {
		fclose(mr_ctx->encoderfp);
	}
	clock_gettime(CLOCK_MONOTONIC, &cur_time);
	if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_H264) {
		snprintf(output_file, 100, "%s/pipe%d_outtime%010d.h264",
			 mr_ctx->outdir, mr_ctx->pipeline, cur_time.tv_sec);
	} else if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_H265) {
		snprintf(output_file, 100, "%s/pipe%d_outtime%010d.h265",
			 mr_ctx->outdir, mr_ctx->pipeline, cur_time.tv_sec);
	} else if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_MJPEG) {
		snprintf(output_file, 100, "%s/pipe%d_outtime%010d.mjpeg",
			 mr_ctx->outdir, mr_ctx->pipeline, cur_time.tv_sec);
	}

	mr_ctx->encoderfp = fopen(output_file, "wb");
	if (!mr_ctx->encoderfp) {
		test_vio_err("%d Failed to open file %s.\n", mr_ctx->pipeline,
			     output_file);
	}

	return 0;
}

int32_t test_config_codec_ctx(MediaCodecTestCmd		codec_cmd,
			      MediaRecorderTestContext *mr_ctx,
			      int32_t			pipeline)
{
	int32_t			     mc_ret = 0;
	struct timespec		     cur_time;
	media_codec_context_t	    *vcodec_ctx;
	mc_video_codec_enc_params_t *enc_params;
	mr_ctx->terminate = 0;
	mr_ctx->error = 0;
	mr_ctx->pipeline = pipeline;
	mr_ctx->testCameraRotate = codec_cmd.testCameraRotate;
	mr_ctx->codec_id = codec_cmd.codec_id;
	mr_ctx->debugWriteEncoderFile = codec_cmd.debugWriteEncoderFile;
	mr_ctx->outdir = malloc(100);
	strcpy(mr_ctx->outdir, codec_cmd.outdir);
	mr_ctx->output_num = 0;
	mr_ctx->output_update = 0;

	vcodec_ctx = &mr_ctx->encCtx;
	enc_params = &vcodec_ctx->video_enc_params;

	if (mr_ctx->chn_info.buf_count <= 0 || mr_ctx->chn_info.format != 8) {
		test_vio_err("Invalid IPU buffer count %d or format %d.\n",
			     mr_ctx->chn_info.buf_count,
			     mr_ctx->chn_info.format);
		return -1;
	}
	if (mr_ctx->codec_id == 0) {
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_H264;
		test_vio_info("MEDIA_CODEC_ID_H264");
	} else if (mr_ctx->codec_id == 1) {
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_H265;
		test_vio_info("MEDIA_CODEC_ID_H265");
	} else if (mr_ctx->codec_id == 3) {
		vcodec_ctx->codec_id = MEDIA_CODEC_ID_MJPEG;
		test_vio_info("MEDIA_CODEC_ID_MJPEG");
	} else {
		test_vio_err("Invalid codec_id %d.", mr_ctx->codec_id);
	}
	// vcodec_ctx->codec_id = (mr_ctx->codec_id) ? MEDIA_CODEC_ID_H265 :
	// 					    MEDIA_CODEC_ID_H264;
	vcodec_ctx->encoder = 1;
	enc_params->width = mr_ctx->chn_info.width;
	enc_params->height = mr_ctx->chn_info.height;
	test_vio_info("pipe(%d) enc_params->width %d enc_params->height %d\n",
		      mr_ctx->pipeline, enc_params->width, enc_params->height);
	enc_params->pix_fmt = (mr_ctx->chn_info.format == 8) ?
				      MC_PIXEL_FORMAT_NV12 :
				      MC_PIXEL_FORMAT_YUV420P;
	enc_params->frame_buf_count = 6;
	enc_params->external_frame_buf = 1;
	enc_params->bitstream_buf_count = 6;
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
		mc_ret = hb_mm_mc_get_rate_control_config(
			vcodec_ctx, &enc_params->rc_params);
		if (!mc_ret) {
			enc_params->rc_params.h264_cbr_params.bit_rate = 5000;
			enc_params->rc_params.h264_cbr_params.frame_rate =
				mr_ctx->fps;
			enc_params->rc_params.h264_cbr_params.intra_period = 30;
			enc_params->gop_params.decoding_refresh_type = 2;
			enc_params->gop_params.gop_preset_idx = 2;
			enc_params->mir_direction = MC_DIRECTION_NONE;
			enc_params->frame_cropping_flag = 0;
		}
	} else if (vcodec_ctx->codec_id ==
		   MEDIA_CODEC_ID_H265) { // MEDIA_CODEC_ID_H265
		enc_params->h265_enc_config.lossless_mode = 0;
		enc_params->h265_enc_config.tmvp_enable = 1;
		if (enc_params->h265_enc_config.lossless_mode == 1) {
			enc_params->rc_params.mode = MC_AV_RC_MODE_H265VBR;
			mc_ret = hb_mm_mc_get_rate_control_config(
				vcodec_ctx, &enc_params->rc_params);
			test_vio_info("lossless_mode enable in H265 fps %d.\n",
				      mr_ctx->fps);
			enc_params->rc_params.h265_vbr_params.intra_period = 30;
			enc_params->rc_params.h265_vbr_params.frame_rate =
				mr_ctx->fps;
			enc_params->rc_params.h265_vbr_params.intra_qp = 20;
			enc_params->rc_params.h265_vbr_params.qp_map_enable = 0;
			enc_params->gop_params.decoding_refresh_type = 2;
			enc_params->gop_params.gop_preset_idx = 2;
		} else {
			enc_params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
			mc_ret = hb_mm_mc_get_rate_control_config(
				vcodec_ctx, &enc_params->rc_params);
			if (!mc_ret) {
				enc_params->rc_params.h265_cbr_params.bit_rate =
					5000;
				enc_params->rc_params.h265_cbr_params
					.frame_rate = mr_ctx->fps;
				enc_params->rc_params.h265_cbr_params
					.intra_period = 30;
				enc_params->gop_params.decoding_refresh_type =
					2;
				enc_params->gop_params.gop_preset_idx = 2;
				enc_params->mir_direction = MC_DIRECTION_NONE;
				enc_params->frame_cropping_flag = 0;
			}
		}
	} else if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_MJPEG) {
		enc_params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		enc_params->rc_params.mjpeg_fixqp_params.frame_rate =
			mr_ctx->fps;
		enc_params->rc_params.mjpeg_fixqp_params.quality_factor = 0;
	}
	if (mr_ctx->debugWriteEncoderFile) {
		char output_file[100];
		clock_gettime(CLOCK_MONOTONIC, &cur_time);
		if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_H264) {
			snprintf(output_file, 100,
				 "%s/pipe%d_outtime%010d.h264", mr_ctx->outdir,
				 mr_ctx->pipeline, cur_time.tv_sec);
		} else if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_H265) {
			snprintf(output_file, 100,
				 "%s/pipe%d_outtime%010d.h265", mr_ctx->outdir,
				 mr_ctx->pipeline, cur_time.tv_sec);
		} else if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_MJPEG) {
			snprintf(output_file, 100,
				 "%s/pipe%d_outtime%010d.mjpeg", mr_ctx->outdir,
				 mr_ctx->pipeline, cur_time.tv_sec);
		}
		mr_ctx->encoderfp = fopen(output_file, "wb");
		if (!mr_ctx->encoderfp) {
			test_vio_err("%d Failed to open file %s.\n",
				     mr_ctx->pipeline, output_file);
		}
	}

	if (mc_ret) {
		test_vio_err("Failed to setup video encoder %d context.\n",
			     mr_ctx->pipeline);
		return -1;
	}

	return 0;
}

int32_t test_init_codec(MediaRecorderTestContext *mr_ctx)
{
	int32_t mc_ret = 0;
	// initialize media codec
	mc_ret = hb_mm_mc_initialize(&mr_ctx->encCtx);
	if (mc_ret) {
		test_vio_err("hb_mm_mc_initialize %u Failed.\n",
			     mr_ctx->pipeline);
		return -1;
	}
	test_vio_verbose("hb_mm_mc_initialize %u done.\n", mr_ctx->pipeline);

	mc_ret = hb_mm_mc_configure(&mr_ctx->encCtx);
	if (mc_ret) {
		test_vio_err("hb_mm_mc_configure %u Failed.\n",
			     mr_ctx->pipeline);
		hb_mm_mc_release(&mr_ctx->encCtx);
		return -1;
	}
	test_vio_verbose("hb_mm_mc_configure %u done.\n", mr_ctx->pipeline);

	mc_av_codec_startup_params_t startup_params;
	startup_params.video_enc_startup_params.receive_frame_number = 0;
	mc_ret = hb_mm_mc_start(&mr_ctx->encCtx, &startup_params);
	if (mc_ret) {
		test_vio_err("hb_mm_mc_start %u Failed.\n", mr_ctx->pipeline);
		hb_mm_mc_release(&mr_ctx->encCtx);
		return -1;
	}
	test_vio_verbose("hb_mm_mc_start %u done.\n", mr_ctx->pipeline);

	return 0;
}

int32_t test_release_codec(MediaRecorderTestContext *mr_ctx)
{
	hb_mm_mc_stop(&mr_ctx->encCtx);
	hb_mm_mc_release(&mr_ctx->encCtx);

	if (mr_ctx->debugWriteEncoderFile) {
		if (mr_ctx->encoderfp) {
			fclose(mr_ctx->encoderfp);
		}
	}
	if (mr_ctx->outdir != NULL) {
		free(mr_ctx->outdir);
	}

	return 0;
}

int32_t read_video_frame(MediaRecorderTestContext *ctx)
{
	hb_s32		       ret = 0;
	uint32_t	       j;
	media_codec_context_t *vcodec_ctx;
	if (!ctx || !ctx->buf_info->addr[0]) {
		test_vio_err("pipe(%d) Failed to read video frame.\n",
			     ctx->pipeline);
		return -1;
	} else {
		test_vio_verbose("pipe(%d) read video frame.\n", ctx->pipeline);
	}

	vcodec_ctx = &ctx->encCtx;
	media_codec_buffer_t inputBuffer;
	memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
	ret = hb_mm_mc_dequeue_input_buffer(vcodec_ctx, &inputBuffer, 3000);
	if (!ret) {
		for (j = 0; j < 3; j++) {
			inputBuffer.vframe_buf.vir_ptr[j] =
				(hb_u8 *)ctx->buf_info->addr[j];
			inputBuffer.vframe_buf.phy_ptr[j] =
				ctx->buf_info->paddr[j];
			inputBuffer.vframe_buf.fd[j] = ctx->buf_info->fd[j];
		}
		inputBuffer.vframe_buf.size =
			ctx->buf_info->width * ctx->buf_info->height * 3 / 2;
		if (inputBuffer.vframe_buf.size == 0) {
			test_vio_err("pipe(%d) size is 0.\n", ctx->pipeline);
			return -1;
		}

		if (ctx->terminate) {
			inputBuffer.vframe_buf.frame_end = 1;
		}

		ret = hb_mm_mc_queue_input_buffer(vcodec_ctx, &inputBuffer, -1);
		if (ret) {
			test_vio_err(
				"pipe(%d) Failed to queue video input frame buffer: %d.\n",
				ctx->pipeline, ret);
		}
	} else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		test_vio_info("pipe(%d) HB_MEDIA_ERR_WAIT_TIMEOUT\n",
			      ctx->pipeline);
		ret = 0;
	} else {
		test_vio_err(
			"pipe(%d) Failed to dequeue video input frame buffer: %d.\n",
			ctx->pipeline, ret);
	}
	test_vio_verbose("pipe(%d) read video frame done.\n", ctx->pipeline);
	return ret;
}

int32_t read_video_stream(MediaRecorderTestContext *ctx)
{
	hb_s32		       ret = 0;
	media_codec_context_t *encCtx;
	if (!ctx) {
		test_vio_err("pipe(%d) Failed to read video stream.\n",
			     ctx->pipeline);
		return -1;
	} else {
		test_vio_verbose("pipe(%d) read video stream.\n", ctx->pipeline);
	}
	encCtx = &ctx->encCtx;

	media_codec_buffer_t streamBuffer;
	memset(&streamBuffer, 0x00, sizeof(media_codec_buffer_t));
	ret = hb_mm_mc_dequeue_output_buffer(encCtx, &streamBuffer, NULL, 3000);
	if (!ret) {
		if (ctx->debugWriteEncoderFile) {
			if (ctx->encoderfp) {
				fwrite(streamBuffer.vstream_buf.vir_ptr, 1,
				       streamBuffer.vstream_buf.size,
				       ctx->encoderfp);
			}
		}
		/* Users can add sending stream process here */

		ret = hb_mm_mc_queue_output_buffer(encCtx, &streamBuffer, -1);
		if (ret) {
			test_vio_err(
				"pipe(%d) Failed to queue video output stream: %d.\n",
				ctx->pipeline, ret);
		}
	} else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	} else {
		test_vio_err(
			"pipe(%d) Failed to dequeue video output stream buffer: %d.\n",
			ctx->pipeline, ret);
	}
	test_vio_verbose("pipe(%d) read video stream done.\n", ctx->pipeline);
	return ret;
}