#include "sample.h"

static int write_output_streams(MediaCodecTestContext *ctx, media_codec_buffer_t *outputBuffer)
{
	int32_t ret = 0;

	if (ctx == NULL) {
		return -1;
	}

	if (ctx->context == NULL || ctx->inFile == NULL || ctx->outFile == NULL || outputBuffer == NULL) {
		printf("Invalid parameters.\n");
		return -1;
	}

	fwrite(outputBuffer->vstream_buf.vir_ptr, outputBuffer->vstream_buf.size,
		1, ctx->outFile);

	return ret;
}

static int read_input_frames(MediaCodecTestContext *ctx, media_codec_buffer_t *inputBuffer)
{
	Int32 doRead = TRUE, doRewind = FALSE, ret = 0;
	Uint32 bufIdx = 0, srcIdx = 0;
	void *bufPtr = NULL;
	size_t bufSize = 0;

	if (ctx == NULL) {
		return -1;
	}

	if (ctx->context == NULL || ctx->inFile == NULL ||
		ctx->outFile == NULL || inputBuffer == NULL) {
		printf("Invalid parameters.\n");
		return -1;
	}

	if (ctx->context->video_enc_params.external_frame_buf) {
		// release input buffer and take it as the new input buffer
		for (bufIdx = 0; bufIdx < ctx->context->video_enc_params.frame_buf_count;
			bufIdx++) {
			if (ctx->exFb[bufIdx].valid &&
				ctx->exFb[bufIdx].src_idx == inputBuffer->vframe_buf.src_idx) {
				srcIdx = inputBuffer->vframe_buf.src_idx;
				break;
			}
		}

		if (bufIdx == ctx->context->video_enc_params.frame_buf_count) {
			return -1;
		}
		bufPtr = (void *)ctx->exFb[srcIdx].buf.virt_addr;
		bufSize = inputBuffer->vframe_buf.size;
		inputBuffer->vframe_buf.vir_ptr[0] = (hb_u8 *)ctx->exFb[srcIdx].buf.virt_addr;
		inputBuffer->vframe_buf.phy_ptr[0] = ctx->exFb[srcIdx].buf.phys_addr;
		inputBuffer->vframe_buf.vir_ptr[1] = (hb_u8 *)
			ctx->exFb[srcIdx].buf.virt_addr + inputBuffer->vframe_buf.compSize[0];
		inputBuffer->vframe_buf.phy_ptr[1] =
			ctx->exFb[srcIdx].buf.phys_addr + inputBuffer->vframe_buf.compSize[0];
		if (inputBuffer->vframe_buf.compSize[2] != 0U) {
			inputBuffer->vframe_buf.vir_ptr[2] = (hb_u8 *)
				inputBuffer->vframe_buf.vir_ptr[1] + inputBuffer->vframe_buf.compSize[1];
			inputBuffer->vframe_buf.phy_ptr[2] =
				inputBuffer->vframe_buf.phy_ptr[1] + inputBuffer->vframe_buf.compSize[1];
		}
		inputBuffer->vframe_buf.fd[0] = ctx->exFb[srcIdx].buf.fd;
		if (ctx->readonce != 0) {
			return bufSize;
		}
	} else {
		bufPtr = inputBuffer->vframe_buf.vir_ptr[0];
		bufSize = inputBuffer->vframe_buf.size;
	}

	if (doRead == FALSE) {
		return ret;
	}

	do {
		ret = fread(bufPtr, 1, bufSize, ctx->inFile);
		if ((ret <= 0) && (doRewind == FALSE) &&
			(feof(ctx->inFile) == 0)) {
			printf("Failed to read input file (size=%lu)\n", bufSize);
		}

		if (ret <= 0 && doRewind == TRUE) {
			if(fseek(ctx->inFile, 0, SEEK_SET)) {
				printf("Failed to rewind input file\n");
				break;
			}
		}
	} while (ret == 0 && doRewind == TRUE);

	if (ctx->qpmap_enable) {
		inputBuffer->vframe_buf.qp_map_valid = 1;
		inputBuffer->vframe_buf.qp_map_array = ctx->qpmap_array;
		inputBuffer->vframe_buf.qp_map_array_count = ctx->qpmap_count;
	}

	return ret;
}


static int read_non_align_input_frames(MediaCodecTestContext *ctx, media_codec_buffer_t *inputBuffer)
{
	Int32 ret = 0, doRewind = FALSE;
	Uint32 bufIdx = 0, srcIdx = 0;
	void *bufPtr = NULL;
	size_t bufSize = 0, yOffset = 0, uvOffset = 0;

	if (ctx == NULL || ctx->context == NULL ||
		ctx->inFile == NULL || ctx->outFile == NULL || inputBuffer == NULL) {
		printf("Invalid parameters.\n");
		return -1;
	}

	do {
		if (ctx->context->video_enc_params.external_frame_buf) {
			// release input buffer and take it as the new input buffer
			for (bufIdx = 0; bufIdx < ctx->context->video_enc_params.frame_buf_count;
				bufIdx++) {
				if (ctx->exFb[bufIdx].valid &&
					ctx->exFb[bufIdx].src_idx == inputBuffer->vframe_buf.src_idx) {
					srcIdx = inputBuffer->vframe_buf.src_idx;
					break;
				}
			}
			if (bufIdx == ctx->context->video_enc_params.frame_buf_count) {
				return -1;
			}

			// simulate previous module prepare data.
			bufPtr = (void *)ctx->exFb[srcIdx].buf.virt_addr;
			bufSize = ctx->exFb[srcIdx].buf.size;
			ret = fread(bufPtr, 1, bufSize, ctx->inFile);

			// pointer to external buffer. (codec will use by map phys addr)
			if (ctx->context->video_enc_params.pix_fmt == MC_PIXEL_FORMAT_YUV420P) {
				yOffset = ctx->crop_y * ctx->orign_w + ctx->crop_x;
				uvOffset = ctx->crop_y/2 * ctx->orign_w/2 + ctx->crop_x/2;	/* U Plane or V Plane */
				inputBuffer->vframe_buf.vir_ptr[0] = (hb_u8 *)bufPtr + yOffset;
				inputBuffer->vframe_buf.vir_ptr[1] = (hb_u8 *)bufPtr + (bufSize * 2 / 3) + uvOffset;
				inputBuffer->vframe_buf.vir_ptr[2] = (hb_u8 *)bufPtr + (bufSize * 2 / 3 * 5 / 4) + uvOffset;

				inputBuffer->vframe_buf.phy_ptr[0] = ctx->exFb[srcIdx].buf.phys_addr + yOffset;
				inputBuffer->vframe_buf.phy_ptr[1] = ctx->exFb[srcIdx].buf.phys_addr + (bufSize * 2 / 3) + uvOffset;
				inputBuffer->vframe_buf.phy_ptr[2] = ctx->exFb[srcIdx].buf.phys_addr + (bufSize * 2 / 3 * 5 / 4) + uvOffset;
				inputBuffer->vframe_buf.fd[0] = ctx->exFb[srcIdx].buf.fd;
				inputBuffer->vframe_buf.stride = ctx->orign_w;	// read stride
			} else if (ctx->context->video_enc_params.pix_fmt == MC_PIXEL_FORMAT_NV12) {
				yOffset = ctx->crop_y * ctx->orign_w + ctx->crop_x;
				uvOffset = (ctx->crop_y/2 * ctx->orign_w/2 + ctx->crop_x/2) *2;	/* UV Plane */
				inputBuffer->vframe_buf.vir_ptr[0] = (hb_u8 *)bufPtr + yOffset;
				inputBuffer->vframe_buf.vir_ptr[1] = (hb_u8 *)bufPtr + (bufSize * 2 / 3) + uvOffset;

				inputBuffer->vframe_buf.phy_ptr[0] = ctx->exFb[srcIdx].buf.phys_addr + yOffset;
				inputBuffer->vframe_buf.phy_ptr[1] = ctx->exFb[srcIdx].buf.phys_addr + (bufSize * 2 / 3) + uvOffset;
				inputBuffer->vframe_buf.fd[0] = ctx->exFb[srcIdx].buf.fd;
				inputBuffer->vframe_buf.stride = ctx->orign_w;	// read stride
			} else {
				printf("%s: Not support pix_fmt = %d.\n", __FUNCTION__, ctx->context->video_enc_params.pix_fmt);
				return -1;
			}
		} else {
			printf("%s: Not support internal buffer.\n", __FUNCTION__);
			return -1;
		}

		if (ret <= 0 && doRewind == TRUE) {
			if(fseek(ctx->inFile, 0, SEEK_SET)) {
				printf("Failed to rewind input file\n");
				break;
			}
		}
	} while (ret == 0 && doRewind == TRUE);

	if (ctx->qpmap_enable) {
		inputBuffer->vframe_buf.qp_map_valid = 1;
		inputBuffer->vframe_buf.qp_map_array = ctx->qpmap_array;
		inputBuffer->vframe_buf.qp_map_array_count = ctx->qpmap_count;
	}

	return ret;
}

void do_sync_encoding(void *arg)
{
	hb_s32 ret = 0;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	media_codec_context_t *context = NULL;
	media_codec_buffer_t inputBuffer;
	media_codec_buffer_t outputBuffer;
	media_codec_output_buffer_info_t info;

	ret = check_and_init_test(ctx);
	if (ret != 0) {
		printf("check_and_init_test failed(%d).\n", ret);
		return;
	}

	context = ctx->context;
	ret = hb_mm_mc_initialize(context);
	if (ret != 0) {
		printf("hb_mm_mc_initialize failed(%d).\n", ret);
		return;
	}

	// set_message(ctx);

	ret = hb_mm_mc_configure(context);
	if (ret != 0) {
		printf("hb_mm_mc_configure failed(%d).\n", ret);
		hb_mm_mc_release(context);
		return;
	}

	mc_av_codec_startup_params_t startup_params;
	startup_params.video_enc_startup_params.receive_frame_number = 0;
	ret = hb_mm_mc_start(context, &startup_params);
	if (ret != 0) {
		printf("hb_mm_mc_start failed(%d).\n", ret);
		hb_mm_mc_release(context);
		return;
	}

	do {
		// process input buffers
		memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
		ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
		if (ret == 0) {
			ret = read_input_frames(ctx, &inputBuffer);
			if (ret <= 0) {
				printf("There is no more input data(ret=%d)!\n", ret);
				inputBuffer.vframe_buf.size = 0;
				inputBuffer.vframe_buf.frame_end = TRUE;
			}

			ctx->input_num++;
			// ASSERT_EQ(do_encode_params_setting(ctx, &inputBuffer), 0);

			ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
			if (ret != 0) {
				break;
			}
		} else {
			printf("dequeue input buffer fail(%d).\n", ret);
			if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
				break;
			}
		}

		// process output buffers
		memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
		memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
		ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, 3000);
		if (ret == 0) {
			write_output_streams(ctx, &outputBuffer);
			ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
			if (outputBuffer.vstream_buf.stream_end) {
				printf("There is no more output data!\n");
				break;
			}
			if (ret) {
				break;
			}
		} else {
			printf("dequeue output buffer fail(ret=0x%x).\n", ret);
			if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
				break;
			}
		}
	} while(TRUE);

	ret = hb_mm_mc_stop(context);
	if (ret != 0) {
		printf("hb_mm_mc_stop failed(%d).\n", ret);
	}

	ret = hb_mm_mc_release(context);
	if (ret != 0) {
		printf("hb_mm_mc_release failed(%d).\n", ret);
	}

	check_and_release_test(ctx);

}


// poll mode
static void do_poll_encoding_select(void *arg)
{
	hb_s32 ret = 0;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	media_codec_context_t *context = ctx->context;
	int pollFd = ctx->pollEncFd;
	media_codec_buffer_t outputBuffer;
	media_codec_output_buffer_info_t info;

	do {
		fd_set readFds;
		struct timeval tv = {
			.tv_sec = 3,
			.tv_usec = 0,
		};
		FD_ZERO(&readFds);
		FD_SET(pollFd, &readFds);
		ret = select(pollFd+1, &readFds, NULL, NULL, &tv);
		if (ret < 0) {
			printf("%s: Failed to select fd = %d.(err %s)\n",
				__FUNCTION__, pollFd, strerror(errno));
			break;
		}
		else if (ret == 0) {
			printf("%s: Time out to select fd = %d.\n", __FUNCTION__, pollFd);
			break;
		}
		if (!FD_ISSET(pollFd, &readFds)) {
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
	} while (!ctx->lastStream);

	ret = hb_mm_mc_close_fd(context, pollFd);
	if (ret != 0) {
		printf("%s: hb_mm_mc_close_fd fail(ret=0x%x).\n", __FUNCTION__, ret);
	}
	printf("%s: Quit thread.\n", __FUNCTION__);
}

void do_poll_encoding(void *arg)
{
	pthread_t thread_id;
	hb_s32 ret = 0;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	media_codec_context_t *context;
	media_codec_buffer_t inputBuffer;

	ret = check_and_init_test(ctx);
	if (ret != 0) {
		printf("%s: check_and_init_test failed(%d).\n", __FUNCTION__, ret);
		return;
	}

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
	pthread_create(&thread_id, NULL, (void* (*)(void*))do_poll_encoding_select, ctx);

	do {
		// process input buffers
		memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
		ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
		if (ret == (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
			printf("%s: Timeout to dequeue input buffer.\n", __FUNCTION__);
			continue;
		} else if (ret < 0) {
			printf("%s: dequeue input buffer fail(%d).\n", __FUNCTION__, ret);
			break;
		}

		if (ctx->crop_align_test) {
			ret = read_non_align_input_frames(ctx, &inputBuffer);
		} else {
			ret = read_input_frames(ctx, &inputBuffer);
		}
		if (ret <= 0) {
			printf("%s: There is no more input data(ret=%d)!\n", __FUNCTION__, ret);
			inputBuffer.vframe_buf.size = 0;
			inputBuffer.vframe_buf.frame_end = TRUE;
			ctx->lastFrame = 1;
		}

		ctx->input_num++;
		// ASSERT_EQ(do_encode_params_setting(ctx, &inputBuffer), 0);

		ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
		if (ret != 0) {
			printf("%s: queue input buffer fail(%d).\n", __FUNCTION__, ret);
			break;
		}
	} while(!ctx->lastFrame);

	pthread_join(thread_id, NULL);

	ret = hb_mm_mc_stop(context);
	if (ret != 0) {
		printf("%s: hb_mm_mc_stop failed(%d).\n", __FUNCTION__, ret);
	}

	ret = hb_mm_mc_release(context);
	if (ret != 0) {
		printf("%s: hb_mm_mc_release failed(%d).\n", __FUNCTION__, ret);
	}

	check_and_release_test(ctx);
	printf("%s: Quit thread.\n", __FUNCTION__);
}
