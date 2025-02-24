/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*  \file   media_codec_mjpeg_j6.cpp
*  \brief  test codec api
*  \author jinkai.shen
*  \date   2023.09.20
*/

#include <iostream>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <gtest/gtest.h>
#include "hb_media_codec.h"
#include "hb_media_error.h"
#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
#include <libavformat/avformat.h>
#include <libavutil/timestamp.h>
#include <libavutil/log.h>
#include <libavutil/md5.h>
#ifdef __cplusplus
}
#endif				/* __cplusplus */

#define gettid() syscall(SYS_gettid)
#define MAX_FILE_PATH               256

#define FALSE 0
#define TRUE 1
#ifdef TAG
#undef TAG
#endif
#define TAG "MediaCodecTest_MJPEG"
using namespace ::testing;

uint8_t uuidm[] = "HorizonAI";

class MediaCodecMJpegTest :public testing::Test {
protected:
	static void SetUpTestCase() {
		test_info(TAG, "Setup MediaCodecMJpegTest test case");
	}

	static void TearDownTestCase() {
		test_info(TAG, "Tear down MediaCodecMJpegTest test case");
	}

	virtual void SetUp() {
        g_mc_bitstream_buf_size = (((g_mc_bitstream_buf_size) + 0xfff) & ~0xfff);
    	av_log_set_level(AV_LOG_QUIET);
		mGlobalWidth = g_mc_pic_width;
		mGlobalHeight = g_mc_pic_height;
		if (g_mc_test_pixfmt >= MC_PIXEL_FORMAT_YUV420P &&
			g_mc_test_pixfmt <= MC_PIXEL_FORMAT_YUV400) {
			mGlobalPixFmt = (mc_pixel_format_t)g_mc_test_pixfmt;
		}
		else {
			test_warn(TAG, "Invalid pixel format %d. Using default 0.",
				g_mc_test_pixfmt);
			mGlobalPixFmt = MC_PIXEL_FORMAT_YUV420P;
		}
		mTestTime = g_mc_test_time;
		mTestLoop = g_mc_test_loop;
		if (g_mc_thread_num > 0 && g_mc_thread_num <= MAX_JPU_INSTANCE) {
			mTestThreadNum = g_mc_thread_num;
		}
		else {
			test_warn(TAG, "Invalid thread number %d. Using default 1.",
				g_mc_thread_num);
			mTestThreadNum = 1;
		}
		if (g_mc_asyncTest == 1 || g_mc_asyncTest == 0) {
			mAsyncTest = g_mc_asyncTest;
		}
		else {
			test_warn(TAG, "Invalid async test %d. Using default 0.",
				g_mc_asyncTest);
			mAsyncTest = 0;
		}
		if (g_mc_poll_test == 1 || g_mc_poll_test == 0) {
			mPollTest = g_mc_poll_test;
		}
		else {
			test_warn(TAG, "Invalid poll test %d. Using default 0.",
				g_mc_poll_test);
			mPollTest = 0;
		}
	}

	virtual void TearDown()
	{
	}

public:
	int32_t mGlobalWidth;
	int32_t mGlobalHeight;
	mc_pixel_format_t mGlobalPixFmt;
	int32_t mTestTime;
	int32_t mTestThreadNum;
	int32_t mTestLoop;
	int32_t mAsyncTest;
	int32_t mPollTest;
};

static int read_encoding_frame(media_codec_context_t* ctx, hb_s32 bytePerPixel,
	media_codec_buffer_t* inputBuffer, ExternalFrameBuffer* exFb,
	FILE* inFile) {
	int ret = 0;

	if (!ctx || !inputBuffer || !inFile) {
		return -1;
	}
	int lumaSize = 0, chromaSize = 0, chromaCbSize = 0, chromaCrSize = 0;
	mc_pixel_format_t pix_fmt = ctx->video_enc_params.pix_fmt;
	hb_s32 width = ctx->video_enc_params.width;
	hb_s32 height = ctx->video_enc_params.height;
	hb_u8* input_virY = inputBuffer->vframe_buf.vir_ptr[0];
	hb_u8* input_virCb = inputBuffer->vframe_buf.vir_ptr[1];
	hb_u8* input_virCr = inputBuffer->vframe_buf.vir_ptr[2];

	if (ctx->video_enc_params.external_frame_buf && !exFb) {
		return -1;
	}

	switch (pix_fmt) {
		case MC_PIXEL_FORMAT_YUV420P:
		case MC_PIXEL_FORMAT_NV12:
		case MC_PIXEL_FORMAT_NV21:
			lumaSize = width * height * bytePerPixel;
			chromaSize = lumaSize / 2;
			if (ctx->video_enc_params.external_frame_buf) {
				input_virY = inputBuffer->vframe_buf.vir_ptr[0] = (hb_u8*)
					exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr;
				input_virCb = inputBuffer->vframe_buf.vir_ptr[1] = (hb_u8*)
					exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr
					+ (lumaSize);
				input_virCr = inputBuffer->vframe_buf.vir_ptr[2] =
					(pix_fmt == MC_PIXEL_FORMAT_YUV420P) ?
					(hb_u8*)exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr
					+ (lumaSize + chromaSize / 2) : 0;
				inputBuffer->vframe_buf.phy_ptr[0] =
					exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr;
				inputBuffer->vframe_buf.phy_ptr[1] =
					exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr
					+ (lumaSize);
				inputBuffer->vframe_buf.phy_ptr[2] =
					(pix_fmt == MC_PIXEL_FORMAT_YUV420P) ?
					exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr
					+ (lumaSize + chromaSize / 2) : 0;
				inputBuffer->vframe_buf.size = exFb[inputBuffer->vframe_buf.src_idx].buf.size;
				inputBuffer->vframe_buf.fd[0] = -1;
			}
			ret = fread(input_virY, lumaSize, 1, inFile);
			if (pix_fmt == MC_PIXEL_FORMAT_YUV420P) {
				chromaCbSize = chromaCrSize = chromaSize / 2;
				ret = fread(input_virCb, chromaCbSize, 1, inFile);
				ret = fread(input_virCr, chromaCrSize, 1, inFile);
			}
			else {
				ret = fread(input_virCb, chromaSize, 1, inFile);
			}
			break;
		case MC_PIXEL_FORMAT_YUV422P:
		case MC_PIXEL_FORMAT_NV16:
		case MC_PIXEL_FORMAT_NV61:
		case MC_PIXEL_FORMAT_YUV440P:
			lumaSize = width * height * bytePerPixel;
			chromaSize = lumaSize;
			if (ctx->video_enc_params.external_frame_buf) {
				input_virY = inputBuffer->vframe_buf.vir_ptr[0] = (hb_u8*)
					exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr;
				input_virCb = inputBuffer->vframe_buf.vir_ptr[1] = (hb_u8*)
					exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr
					+ (lumaSize);
				input_virCr = inputBuffer->vframe_buf.vir_ptr[2] =
					((pix_fmt == MC_PIXEL_FORMAT_YUV422P) ||
						(pix_fmt == MC_PIXEL_FORMAT_YUV440P)) ?
					(hb_u8*)exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr
					+ (lumaSize + chromaSize / 2) : 0;
				inputBuffer->vframe_buf.phy_ptr[0] =
					exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr;
				inputBuffer->vframe_buf.phy_ptr[1] =
					exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr
					+ (lumaSize);
				inputBuffer->vframe_buf.phy_ptr[2] =
					((pix_fmt == MC_PIXEL_FORMAT_YUV422P) ||
						(pix_fmt == MC_PIXEL_FORMAT_YUV440P)) ?
					exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr
					+ (lumaSize + chromaSize / 2) : 0;
				inputBuffer->vframe_buf.size = exFb[inputBuffer->vframe_buf.src_idx].buf.size;
				inputBuffer->vframe_buf.fd[0] = -1;
			}
			ret = fread(input_virY, lumaSize, 1, inFile);
			if (pix_fmt == MC_PIXEL_FORMAT_YUV422P ||
				pix_fmt == MC_PIXEL_FORMAT_YUV440P) {
				chromaCbSize = chromaCrSize = chromaSize / 2;
				ret = fread(input_virCb, chromaCbSize, 1, inFile);
				ret = fread(input_virCr, chromaCrSize, 1, inFile);
			}
			else {
				ret = fread(input_virCb, chromaSize, 1, inFile);
			}
			break;
		case MC_PIXEL_FORMAT_UYVY422:
		case MC_PIXEL_FORMAT_VYUY422:
		case MC_PIXEL_FORMAT_YVYU422:
		case MC_PIXEL_FORMAT_YUYV422:
		case MC_PIXEL_FORMAT_YUV444:
		case MC_PIXEL_FORMAT_YUV400:
			if (pix_fmt == MC_PIXEL_FORMAT_YUV444) {
				lumaSize = width * height * bytePerPixel * 3;
			}
			else if (pix_fmt == MC_PIXEL_FORMAT_YUV400) {
				lumaSize = width * height * bytePerPixel * 1;
			}
			else {
				lumaSize = width * height * bytePerPixel * 2;
			}
			if (ctx->video_enc_params.external_frame_buf) {
				input_virY = inputBuffer->vframe_buf.vir_ptr[0] = (hb_u8*)
					exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr;
				input_virCb = inputBuffer->vframe_buf.vir_ptr[1] = 0;
				input_virCr = inputBuffer->vframe_buf.vir_ptr[2] = 0;
				inputBuffer->vframe_buf.phy_ptr[0] =
					exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr;
				inputBuffer->vframe_buf.phy_ptr[1] = 0;
				inputBuffer->vframe_buf.phy_ptr[2] = 0;
				inputBuffer->vframe_buf.size = exFb[inputBuffer->vframe_buf.src_idx].buf.size;
				inputBuffer->vframe_buf.fd[0] = -1;
			}
			ret = fread(input_virY, lumaSize, 1, inFile);
			break;
		case MC_PIXEL_FORMAT_YUV444P:
		case MC_PIXEL_FORMAT_NV24:
		case MC_PIXEL_FORMAT_NV42:
			lumaSize = width * height * bytePerPixel;
			chromaSize = 2 * lumaSize;
			if (ctx->video_enc_params.external_frame_buf) {
				input_virY = inputBuffer->vframe_buf.vir_ptr[0] = (hb_u8*)
					exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr;
				input_virCb = inputBuffer->vframe_buf.vir_ptr[1] = (hb_u8*)
					exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr
					+ (lumaSize);
				input_virCr = inputBuffer->vframe_buf.vir_ptr[2] =
					(pix_fmt == MC_PIXEL_FORMAT_YUV444P) ?
					(hb_u8*)exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr
					+ (lumaSize + chromaSize / 2) : 0;
				inputBuffer->vframe_buf.phy_ptr[0] =
					exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr;
				inputBuffer->vframe_buf.phy_ptr[1] =
					exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr
					+ (lumaSize);
				inputBuffer->vframe_buf.phy_ptr[2] =
					(pix_fmt == MC_PIXEL_FORMAT_YUV444P) ?
					exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr
					+ (lumaSize + chromaSize / 2) : 0;
				inputBuffer->vframe_buf.size = exFb[inputBuffer->vframe_buf.src_idx].buf.size;
				inputBuffer->vframe_buf.fd[0] = -1;
			}
			ret = fread(input_virY, lumaSize, 1, inFile);
			if (pix_fmt == MC_PIXEL_FORMAT_YUV444P) {
				chromaCbSize = chromaCrSize = chromaSize / 2;
				ret = fread(input_virCb, chromaCbSize, 1, inFile);
				ret = fread(input_virCr, chromaCrSize, 1, inFile);
			}
			else {
				ret = fread(input_virCb, chromaSize, 1, inFile);
			}
			break;
		default:
			ret = -1;
			break;
	}
	//test_debug(TAG, "Luma size %d, chroma size %d", lumaSize, chromaSize);
	return ret;
}

static void do_sync_decoding(void* arg) {
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	FILE* inFile = NULL, * outFile = NULL;
	// hb_u32 bsSize = 0, remain = 0;
	hb_s32 ret = 0;
	hb_s32 noMoreInput = 0;
	hb_s32 lastStream = 0;
	uint64_t lastTime = 0;
	uint64_t curTime = 0;
	AVFormatContext* avContext = NULL;
	AVPacket avpacket = { 0 };
	int videoIndex;
	ExternalStreamBuffer* exBs = NULL;

	media_codec_context_t* context = ctx->context;
	char* inputFileName = ctx->inputFileName;
	char* outFileName = ctx->outputFileName;
	char* md5_value = g_mc_md5;

	ASSERT_NE(inputFileName, nullptr);
	ASSERT_NE(outFileName, nullptr);

	test_debug(TAG, "Inputfile:%s", inputFileName);
	test_debug(TAG, "Outputfile:%s", outFileName);

	/* open bit stream file & output file */
	// inFile = fopen(inputFileName, "rb");
	// ASSERT_NE(inFile, nullptr);

	outFile = fopen(outFileName, "wb");
	ASSERT_NE(outFile, nullptr);


	int fd_ion = 0;

	ASSERT_EQ(context->video_dec_params.feed_mode, MC_FEEDING_MODE_FRAME_SIZE);
	if (context->video_dec_params.feed_mode == MC_FEEDING_MODE_FRAME_SIZE) {
		ASSERT_GE(avformat_open_input(&avContext, inputFileName, 0, 0), (int32_t)0);
		ASSERT_GE(avformat_find_stream_info(avContext, 0), (int32_t)0);
		videoIndex = av_find_best_stream(avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
		ASSERT_GE(videoIndex, (int32_t)0);
		av_init_packet(&avpacket);
	}

	if (context->video_dec_params.external_bitstream_buf) {
		EXPECT_EQ(hb_mem_module_open(), 0);
		hb_mem_common_buf_t com_buf = {0, };
		int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_DMA;
		EXPECT_EQ(hb_mem_alloc_com_buf(context->video_dec_params.bitstream_buf_count * sizeof(ExternalStreamBuffer), hbmem_flags, &com_buf),0);
		exBs = (ExternalStreamBuffer*)com_buf.virt_addr;
		fd_ion = com_buf.fd;
		ASSERT_NE(exBs, nullptr);

		for (Uint32 i = 0; i < context->video_dec_params.bitstream_buf_count; i++) {
			exBs[i].buf.size = context->video_dec_params.bitstream_buf_size;
			ASSERT_EQ(allocate_ion_mem(&exBs[i].buf), 0);
			exBs[i].valid = 1;
			exBs[i].src_idx = i;
		}
	}

	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);
	int loop_times = 0;
	while (loop_times <= ctx->testLoop) {
		//get current time
		lastTime = osal_gettime();
		int tmp_lastTime_dur[g_mc_thread_num] = {0};
		int tmp_lastTime_start[g_mc_thread_num] = {0};
		int tmp_lastTime_end[g_mc_thread_num] = {0};
		int input_num[g_mc_thread_num] = {0};
		float durTime [g_mc_thread_num] = {0};
		int tmp_input_num[g_mc_thread_num] = {0};
		loop_times++;
		if (ctx->testLoop) {
			if (avContext)
				avformat_close_input(&avContext);
			ASSERT_GE(avformat_open_input(&avContext, inputFileName, 0, 0), (int32_t)0);
			ASSERT_GE(avformat_find_stream_info(avContext, 0), (int32_t)0);
			videoIndex = av_find_best_stream(avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
			ASSERT_GE(videoIndex, (int32_t)0);
			av_init_packet(&avpacket);
			noMoreInput = 0;
			lastStream = 0;
		}
		ret = hb_mm_mc_configure(context);
		if (ret) {
			hb_mm_mc_release(context);
		}
		ASSERT_EQ(ret, (int32_t)0);

		mc_av_codec_startup_params_t startup_params;
		memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
		ret = hb_mm_mc_start(context, &startup_params);
		if (ctx->flush_flag) {
			EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
		}
		if (ret) {
			hb_mm_mc_release(context);
		}
		ASSERT_EQ(ret, (int32_t)0);

		int loop = 0;
		do {
			input_num[ctx->pipeid]++;
			if (loop) {
				if (avContext)
					avformat_close_input(&avContext);
				avContext = NULL;
				avpacket = { 0 };
				ASSERT_GE(avformat_open_input(&avContext, inputFileName, 0, 0), (int32_t)0);
				ASSERT_GE(avformat_find_stream_info(avContext, 0), (int32_t)0);
				videoIndex = av_find_best_stream(avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
				ASSERT_GE(videoIndex, (int32_t)0);
				av_init_packet(&avpacket);
			}
			tmp_lastTime_start[ctx->pipeid] = osal_gettime();
			if (!noMoreInput) {
				/* process input stream */
				media_codec_buffer_t inputBuffer;
				memset(&inputBuffer, 0, sizeof(media_codec_buffer_t));
				/* dequeue input buffer */
				ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
				if (!ret) {
					if (context->video_dec_params.feed_mode ==
						MC_FEEDING_MODE_FRAME_SIZE) {
						ret = av_read_frame(avContext, &avpacket);
						if (ret < 0) {
							if (ret == AVERROR_EOF || avContext->pb->eof_reached == TRUE) {
								test_debug(TAG, "There is no more input data, %d!", avpacket.size);
								if (ctx->stabilityTest) {
									curTime = osal_gettime();
									tmp_lastTime_end[ctx->pipeid] = osal_gettime();
									tmp_lastTime_dur[ctx->pipeid] = tmp_lastTime_dur[ctx->pipeid] + tmp_lastTime_end[ctx->pipeid] - tmp_lastTime_start[ctx->pipeid];
									if ((curTime - lastTime) / 1000 >= (uint32_t)ctx->duration) {
										test_info(TAG, "Time up(%d) (pid=%d, tid=%ld)",
											ctx->duration, getpid(), gettid());
										noMoreInput = 1;
										inputBuffer.vstream_buf.stream_end = TRUE;
										break;
									}
									else {
										loop = 1;
										// inputBuffer.vstream_buf.stream_end = FALSE;
										// inputBuffer.vstream_buf.size = 0;
										if (avContext)
											avformat_close_input(&avContext);
										avContext = NULL;
										avpacket = { 0 };
										ASSERT_GE(avformat_open_input(&avContext, inputFileName, 0, 0), (int32_t)0);
										ASSERT_GE(avformat_find_stream_info(avContext, 0), (int32_t)0);
										videoIndex = av_find_best_stream(avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
										ASSERT_GE(videoIndex, (int32_t)0);
										av_init_packet(&avpacket);
										ret = av_read_frame(avContext, &avpacket);
										test_debug(TAG, "1:avpacket.size=%d....", avpacket.size);

									}
									tmp_lastTime_start[ctx->pipeid] = osal_gettime();
								}
							}
							else {
								test_debug(TAG, "Failed to av_read_frame error(0x%08x)", ret);
							}
							if (context->video_dec_params.external_bitstream_buf) {
								Uint32 k = 0;
								for (; k < context->video_dec_params.bitstream_buf_count; k++) {
									if (exBs[k].valid &&
										exBs[k].src_idx == inputBuffer.vstream_buf.src_idx) {
										break;
									}
								}
								ASSERT_NE(k, context->video_dec_params.bitstream_buf_count);
								inputBuffer.vstream_buf.fd = exBs[k].buf.fd;
								inputBuffer.vstream_buf.phy_ptr =
									exBs[k].buf.phys_addr;
								inputBuffer.vstream_buf.vir_ptr =
									(hb_u8*)exBs[k].buf.virt_addr;
							}

							if (!loop) {
								inputBuffer.vstream_buf.size = 0;
								inputBuffer.vstream_buf.stream_end = TRUE;
								noMoreInput = 1;
								// break;
							}
						}
						if (ret >= 0 || (ctx->stabilityTest)) {
							loop = 0;
							if (context->video_dec_params.external_bitstream_buf) {
								// release input buffer and take it as the new input buffer
								Uint32 k = 0;
								for (; k < context->video_dec_params.bitstream_buf_count; k++) {
									if (exBs[k].valid &&
										exBs[k].src_idx == inputBuffer.vstream_buf.src_idx) {
										break;
									}
								}
								ASSERT_NE(k, context->video_dec_params.bitstream_buf_count);
								if ((avpacket.size <= (int)exBs[k].buf.size)) {
									memcpy((char*)exBs[k].buf.virt_addr,
										avpacket.data, avpacket.size);
									inputBuffer.vstream_buf.size = avpacket.size;
									av_packet_unref(&avpacket);
									avpacket.size = 0;

									inputBuffer.vstream_buf.fd = exBs[k].buf.fd;
									inputBuffer.vstream_buf.phy_ptr =
										exBs[k].buf.phys_addr;
									inputBuffer.vstream_buf.vir_ptr =
										(hb_u8*)exBs[k].buf.virt_addr;
								}
								else {
									test_err(TAG, "The external stream buffer is too small!");
									noMoreInput = 1;
									// break;
								}
							}
							else {
								if ((avpacket.size <= (int)inputBuffer.vstream_buf.size)) {
									memcpy((char*)inputBuffer.vstream_buf.vir_ptr,
										avpacket.data, avpacket.size);
									inputBuffer.vstream_buf.size = avpacket.size;
									av_packet_unref(&avpacket);
									avpacket.size = 0;
								}
								else {
									test_err(TAG, "The stream buffer is too small!");
									noMoreInput = 1;
									// break;
								}
							}
						}
					}
					test_debug(TAG, "Fill input buffer and enqueue size=%d vir=%p phy=0x%x",
						inputBuffer.vstream_buf.size,
						inputBuffer.vstream_buf.vir_ptr, inputBuffer.vstream_buf.phy_ptr);
					if (ctx->sleep_flag)
						sleep(ctx->sleep_flag);
					/* queue input buffer */
					ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
				}
				else {
					test_debug(TAG, "Dequeue input buffer failed ret = 0x%x", ret);
					if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
						break;
					}
				}
			}

			if (!lastStream) {
				/* process output frame */
				media_codec_buffer_t outputBuffer;
				memset(&outputBuffer, 0, sizeof(media_codec_buffer_t));
				media_codec_output_buffer_info_t info;
				memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
				/* dequeue output buffer */
				ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, 1000);
				if (!ret) {
					/* consume output buffer (just write y component to file this time) */
					// test_debug(TAG, "ptr: 0x%x len: %d", outputBuffer.vframe_buf.vir_ptr[0], outputBuffer.vframe_buf.size);
					test_debug(TAG, "Dequeue output buffer Ptr: %p len: %d",
						outputBuffer.vframe_buf.vir_ptr[0],
						outputBuffer.vframe_buf.size);

					check_video_frame_buffer_info(&outputBuffer, &info, 0);
					if ((!ctx->stabilityTest) && (!ctx->testLoop))
						fwrite(outputBuffer.vframe_buf.vir_ptr[0], outputBuffer.vframe_buf.size, 1, outFile);

					/* enqueue(turn back) output buffer */
					hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);

					// test_debug(TAG, "dequeue output buffer and render");

					if (outputBuffer.vframe_buf.frame_end) {
						test_info(TAG, "The end of stream. No more output buffer");
						lastStream = 1;
						break;
					}
				}
				else {
					test_debug(TAG, "Dequeue output buffer failed(ret=0x%x)", ret);
					if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
						break;
					}
				}
			}
			tmp_lastTime_end[ctx->pipeid] = osal_gettime();
			tmp_lastTime_dur[ctx->pipeid] = tmp_lastTime_dur[ctx->pipeid] + tmp_lastTime_end[ctx->pipeid] - tmp_lastTime_start[ctx->pipeid];
			if (ctx->performance && tmp_lastTime_dur[ctx->pipeid] > 1000) {
				durTime[ctx->pipeid] = float(tmp_lastTime_dur[ctx->pipeid]) / 1000.0;
				test_info(TAG, "Pipeid %d Total Average fps %0.3f = frame count %d in %0.3fs.", ctx->pipeid, (input_num[ctx->pipeid] - tmp_input_num[ctx->pipeid]) / durTime[ctx->pipeid], (input_num[ctx->pipeid] - tmp_input_num[ctx->pipeid]), durTime[ctx->pipeid]);
				if (ctx->checkfps) {
					if (ctx->checkfps > int((input_num[ctx->pipeid] - tmp_input_num[ctx->pipeid]) / durTime[ctx->pipeid])) {
						test_err(TAG, "Pipeid %d Total Average fps %0.3f, but need %d",  ctx->pipeid, (input_num[ctx->pipeid] - tmp_input_num[ctx->pipeid]) / durTime[ctx->pipeid], ctx->checkfps);
						EXPECT_EQ(1, (int32_t)0);
					}
				}
				tmp_lastTime_dur[ctx->pipeid] = 0;
				tmp_input_num[ctx->pipeid] = input_num[ctx->pipeid];
			}
		} while (TRUE);
		test_debug(TAG, "Quitting thread!");
		if (ctx->testLoop)
			sleep(1);
		if (ctx->flush_flag) {
			EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
		}
		ret = hb_mm_mc_stop(context);
		EXPECT_EQ(ret, (int32_t)0);
	}

	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (int32_t)0);

	if (outFile)
		fclose(outFile);
	if (context->video_dec_params.feed_mode ==
		MC_FEEDING_MODE_FRAME_SIZE) {
		if (avContext)
			avformat_close_input(&avContext);
	}
	else {
		if (inFile)
			fclose(inFile);
	}
	if (context->video_dec_params.external_bitstream_buf) {
		if (exBs) {
			for (Uint32 i = 0; i < context->video_dec_params.bitstream_buf_count; i++) {
				ASSERT_EQ(release_ion_mem(&exBs[i].buf), 0);
			}
			free_ion_mem(fd_ion);
		}
		EXPECT_EQ(hb_mem_module_close(), 0);
	}
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, outFileName), 1);
	}
	return;
}

static void do_sync_encoding(void* arg) {
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	FILE* inFile = NULL, * outFile = NULL;
	hb_u32 tmpSize = 0;
	hb_s32 ret = 0;
	hb_s32 noMoreInput = 0;
	hb_s32 lastStream = 0;
	uint64_t lastTime = 0;
	uint64_t curTime = 0;
	int n1 = 0;
	int n2 = 0;
	int t1 = 0;
	int t2 = 0;
	int sum_time = 0;
	int32_t fps = 0;
	int fd_ion = 0;
	ExternalFrameBuffer* exFb = NULL;
	media_codec_context_t* context = ctx->context;
	char* inputFileName = ctx->inputFileName;
	char* outFileName = ctx->outputFileName;
	char* md5_value = g_mc_md5;

	ASSERT_NE(inputFileName, nullptr);
	ASSERT_NE(outFileName, nullptr);

	test_debug(TAG, "inputfile:%s", inputFileName);
	test_debug(TAG, "outputfile:%s", outFileName);
	/* open bit stream file & output file */
	inFile = fopen(inputFileName, "rb");
	ASSERT_NE(inFile, nullptr);
	outFile = fopen(outFileName, "wb");
	ASSERT_NE(outFile, nullptr);

	if (context->video_enc_params.external_frame_buf) {
		EXPECT_EQ(hb_mem_module_open(), 0);
		hb_mem_common_buf_t com_buf = {0, };
		int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_DMA;
		EXPECT_EQ(hb_mem_alloc_com_buf(context->video_enc_params.frame_buf_count * sizeof(ExternalFrameBuffer), hbmem_flags, &com_buf),0);
		exFb = (ExternalFrameBuffer*)com_buf.virt_addr;
		fd_ion = com_buf.fd;
		ASSERT_NE(exFb, nullptr);

		float bitDepth = 0.0f;
		int bytePerPixel = ((ctx->bit12Test ? 12 : 8) + 7) / 8;
		mc_pixel_format_t pix_fmt = context->video_enc_params.pix_fmt;
		if (pix_fmt >= MC_PIXEL_FORMAT_YUV420P &&
			pix_fmt <= MC_PIXEL_FORMAT_NV21) {
			bitDepth = bytePerPixel * 3 / 2.0;
		}
		else if (pix_fmt >= MC_PIXEL_FORMAT_YUV422P &&
			pix_fmt <= MC_PIXEL_FORMAT_VYUY422) {
			bitDepth = bytePerPixel * 2;
		}
		else if (pix_fmt >= MC_PIXEL_FORMAT_YUV444 &&
			pix_fmt <= MC_PIXEL_FORMAT_NV42) {
			bitDepth = bytePerPixel * 3;
		}
		else if (pix_fmt == MC_PIXEL_FORMAT_YUV440P) {
			bitDepth = bytePerPixel * 2;
		}
		else if (pix_fmt == MC_PIXEL_FORMAT_YUV400) {
			bitDepth = bytePerPixel * 1;
		}
		else {
			test_debug(TAG, "Invalid pix_fmt %d.", pix_fmt);
			ASSERT_NE(bitDepth, 0);
		}
		for (Uint32 i = 0; i < context->video_enc_params.frame_buf_count; i++) {
			exFb[i].buf.size = context->video_enc_params.width
				* context->video_enc_params.height * bitDepth;
			ASSERT_EQ(allocate_ion_mem(&exFb[i].buf), 0);
			exFb[i].valid = 1;
			exFb[i].src_idx = i;
		}
		test_debug(TAG, "exFb[i].buf.size:%d", exFb[0].buf.size);
	}
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	set_message(ctx);
	int loop_times = 0;
	while (loop_times <= ctx->testLoop) {
			//get current time
		lastTime = osal_gettime();
		int tmp_lastTime_dur[g_mc_thread_num] = {0};
		int tmp_lastTime_start[g_mc_thread_num] = {0};
		int tmp_lastTime_end[g_mc_thread_num] = {0};
		int input_num[g_mc_thread_num] = {0};
		float durTime [g_mc_thread_num] = {0};
		int tmp_input_num[g_mc_thread_num] = {0};
		loop_times++;
		if (ctx->testLoop) {
			if (inFile)
				fclose(inFile);
			inFile = fopen(inputFileName, "rb");
			ASSERT_NE(inFile, nullptr);
			noMoreInput = 0;
			lastStream = 0;
		}
		ret = hb_mm_mc_configure(context);
		ASSERT_EQ(ret, (int32_t)0);

		mc_av_codec_startup_params_t startup_params;
		memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
		startup_params.video_enc_startup_params.receive_frame_number = ctx->receive_frame;
		ret = hb_mm_mc_start(context, &startup_params);
		if (ctx->flush_flag) {
			EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
		}
		if (ret) {
			hb_mm_mc_release(context);
		}
		ASSERT_EQ(ret, (int32_t)0);
#if 0
		sleep(1);
		hb_u8 p[] = "hello world";
		test_debug(TAG, "insert user data...%p %d", p, strlen("hello world") + 1);
		hb_mm_mc_insert_user_data(context, p, strlen("hello world") + 1);
		sleep(1);
#endif
		/* encode loop */
		for (;;) {
			input_num[ctx->pipeid]++;
			tmp_lastTime_start[ctx->pipeid] = osal_gettime();
			if (!noMoreInput) {
				/* process input stream */
				media_codec_buffer_t inputBuffer;
				memset(&inputBuffer, 0, sizeof(media_codec_buffer_t));
				/* dequeue input buffer */
				ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
				test_debug(TAG, "input buffer viraddr %p phy addr %x, size = %d",
					inputBuffer.vframe_buf.vir_ptr[0], inputBuffer.vframe_buf.phy_ptr[0],
					inputBuffer.vframe_buf.size);
				if (!ret) {
					if (context->video_enc_params.external_frame_buf) {
						// release input buffer and take it as the new input buffer
						Uint32 k = 0;
						for (; k < context->video_enc_params.frame_buf_count; k++) {
							if (exFb[k].valid &&
								exFb[k].src_idx == inputBuffer.vframe_buf.src_idx) {
								break;
							}
						}
						ASSERT_NE(k, context->video_enc_params.frame_buf_count);
					}

					int bytePerPixel = ((ctx->bit12Test ? 12 : 8) + 7) / 8;
					if (ctx->stabilityTest) {
						curTime = osal_gettime();
						tmp_lastTime_end[ctx->pipeid] = osal_gettime();
						tmp_lastTime_dur[ctx->pipeid] = tmp_lastTime_dur[ctx->pipeid] + tmp_lastTime_end[ctx->pipeid] - tmp_lastTime_start[ctx->pipeid];
						if ((curTime - lastTime) / 1000 < (uint32_t)ctx->duration) {
							ret = read_encoding_frame(ctx->context, bytePerPixel, &inputBuffer, NULL, inFile);
							if (ret <= 0) {
								if (fseek(inFile, 0, SEEK_SET)) {
									test_info(TAG, "Failed to rewind input file (pid=%d, tid=%ld)",
										getpid(), gettid());
								}
								else {
									ret = read_encoding_frame(ctx->context, bytePerPixel, &inputBuffer, NULL, inFile);
									if (ret <= 0) {
										test_info(TAG, "Failed to read input file (pid=%d, tid=%ld)",
											getpid(), gettid());
									}
								}
							}
						}
						else {
							test_info(TAG, "Time up(%d) (pid=%d, tid=%ld)",
								ctx->duration, getpid(), gettid());
							ret = 0;
						}
						tmp_lastTime_start[ctx->pipeid] = osal_gettime();
					}
					else {
						ret = read_encoding_frame(ctx->context, bytePerPixel, &inputBuffer, exFb, inFile);
					}
					if (ret <= 0) {
						test_debug(TAG, "Fread %d framebuffer filed. error-%d", tmpSize, ret);
						// TODO: eos mechanism need to be designed. (meet jpeg&mjpeg both)
						inputBuffer.vframe_buf.size = 0;
						inputBuffer.vframe_buf.frame_end = TRUE;
						noMoreInput = 1;
					}
					test_debug(TAG, "Feed yuv size: %d", inputBuffer.vframe_buf.size);
					inputBuffer.vframe_buf.pts = 10;
					t1 = get_system_time_ms();
					if (ctx->sleep_flag)
						sleep(ctx->sleep_flag);
					ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
				}
				else {
					test_debug(TAG, "Dequeue input buffer failed, ret = 0x%x", ret);
					if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
						break;
					}
				}
			}
			if (!lastStream) {
				/* process output frame */
				media_codec_buffer_t outputBuffer;
				memset(&outputBuffer, 0, sizeof(media_codec_buffer_t));
				media_codec_output_buffer_info_t info;
				memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
				/* dequeue output buffer */
				ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, 1000);
				test_debug(TAG, "output bufferviraddr %p phy addr %x, size = %ld, outFile = %p",
					outputBuffer.vstream_buf.vir_ptr, outputBuffer.vstream_buf.phy_ptr,
					outputBuffer.vstream_buf.size, outFile);

				t2 = get_system_time_ms();
				if (!ret) {
					check_video_stream_buffer_info(&outputBuffer, &info, 0);
					/////
					/* consume output buffer */
					test_debug(TAG, "Dequeue Ptr: %p len: %d", outputBuffer.vstream_buf.vir_ptr,
						outputBuffer.vstream_buf.size);
					if ((!ctx->stabilityTest) && (!ctx->testLoop))
						fwrite(outputBuffer.vstream_buf.vir_ptr, outputBuffer.vstream_buf.size, 1, outFile);

					/* enqueue(turn back) output buffer */
					hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
					sum_time += ((n2 - n1) + (t2 - t1));
					fps++;
					if (fps % 100 == 0) {
						test_debug(TAG, "fps: %d", fps / (sum_time / 1000));
					}
					test_debug(TAG, "Dequeue output buffer and render %d  %d", n2 - n1, t2 - t1);
					if (outputBuffer.vstream_buf.stream_end) {
						test_info(TAG, "end of stream. no more output buffer");
						lastStream = 1;
						break;
					}
				}
				else {
					test_debug(TAG, "dequeue output buffer failed(0x%x)", ret);
					if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
						break;
					}
				}
			}
			tmp_lastTime_end[ctx->pipeid] = osal_gettime();
			tmp_lastTime_dur[ctx->pipeid] = tmp_lastTime_dur[ctx->pipeid] + tmp_lastTime_end[ctx->pipeid] - tmp_lastTime_start[ctx->pipeid];
			if (ctx->performance && tmp_lastTime_dur[ctx->pipeid] > 1000) {
				durTime[ctx->pipeid] = float(tmp_lastTime_dur[ctx->pipeid]) / 1000.0;
				test_info(TAG, "Pipeid %d Total Average fps %0.3f = frame count %d in %0.3fs.", ctx->pipeid, (input_num[ctx->pipeid] - tmp_input_num[ctx->pipeid]) / durTime[ctx->pipeid], (input_num[ctx->pipeid] - tmp_input_num[ctx->pipeid]), durTime[ctx->pipeid]);
				if (ctx->checkfps) {
					if (ctx->checkfps > int((input_num[ctx->pipeid] - tmp_input_num[ctx->pipeid]) / durTime[ctx->pipeid])) {
						test_err(TAG, "Pipeid %d Total Average fps %0.3f, but need %d",  ctx->pipeid, (input_num[ctx->pipeid] - tmp_input_num[ctx->pipeid]) / durTime[ctx->pipeid], ctx->checkfps);
						EXPECT_EQ(1, (int32_t)0);
					}
				}
				tmp_lastTime_dur[ctx->pipeid] = 0;
				tmp_input_num[ctx->pipeid] = input_num[ctx->pipeid];
			}
		}
		test_info(TAG, "Quitting thread!");

		if (ctx->testLoop) {
			if (ctx->flush_flag) {
				EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
			}
			ret = hb_mm_mc_stop(context);
			EXPECT_EQ(ret, (int32_t)0);
		}
	}

	if (!ctx->abnormalQuit) {
		if (!ctx->testLoop) {
			ret = hb_mm_mc_stop(context);
			EXPECT_EQ(ret, (int32_t)0);
		}
		ret = hb_mm_mc_release(context);
		EXPECT_EQ(ret, (int32_t)0);
	}
	if (outFile)
		fclose(outFile);
	if (inFile)
		fclose(inFile);

	if (context->video_enc_params.external_frame_buf) {
		if (exFb) {
			for (Uint32 i = 0; i < context->video_enc_params.frame_buf_count; i++) {
				ASSERT_EQ(release_ion_mem(&exFb[i].buf), 0);
			}
			free_ion_mem(fd_ion);
		}
		EXPECT_EQ(hb_mem_module_close(), 0);
	}
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, outFileName), 1);
	}
	return;
}

static void on_encoder_input_buffer_available(hb_ptr userdata, media_codec_buffer_t* inputBuffer) {
	AsyncMediaCtx* asyncCtx = (AsyncMediaCtx*)userdata;
	int step = 0, noMoreInput = 0;
	hb_s32 ret = 0;
	int bytePerPixel;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	ASSERT_NE(asyncCtx->inFile, nullptr);
	ASSERT_NE(inputBuffer, nullptr);

	if (asyncCtx->targetFps <= 0) {
		asyncCtx->targetFps = 60;
	}
	bytePerPixel = ((asyncCtx->bit12Test ? 12 : 8) + 7) / 8;

	test_debug(TAG, "input buffer viraddr %p phy addr %x, size = %d",
			inputBuffer->vframe_buf.vir_ptr[0], inputBuffer->vframe_buf.phy_ptr[0],
			inputBuffer->vframe_buf.size);

	if (!noMoreInput) {
		test_debug(TAG, "Step %d feed input (pid=%d, tid=%ld)", step++, getpid(), gettid());
		ret = read_encoding_frame(asyncCtx->ctx, bytePerPixel, inputBuffer, NULL,
			asyncCtx->inFile);
		if (!ret) {
			inputBuffer->vframe_buf.size = 0;
			inputBuffer->vframe_buf.frame_end = TRUE;
			noMoreInput = 1;
			test_info(TAG, "There is no more input data!");
		}
	}
}

static void on_encoder_output_buffer_available(hb_ptr userdata, media_codec_buffer_t* outputBuffer, media_codec_output_buffer_info_t* extraInfo) {
	AsyncMediaCtx* asyncCtx = (AsyncMediaCtx*)userdata;
	int step = 0;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	ASSERT_NE(asyncCtx->outFile, nullptr);
	ASSERT_NE(outputBuffer, nullptr);
	ASSERT_NE(extraInfo, nullptr);

	test_debug(TAG, "output bufferviraddr %p phy addr %x, size = %ld, outFile = %p,",
			outputBuffer->vstream_buf.vir_ptr, outputBuffer->vstream_buf.phy_ptr,
			outputBuffer->vstream_buf.size, asyncCtx->outFile);
	test_debug(TAG, "Step %d write output file (pid=%d, tid=%ld)",
			step++, getpid(), gettid());
	if (!asyncCtx->pfTest) {
		fwrite(outputBuffer->vstream_buf.vir_ptr, outputBuffer->vstream_buf.size, 1, asyncCtx->outFile);
	}
	if (outputBuffer->vstream_buf.stream_end) {
		asyncCtx->lastStream = 1;
	}
}

static void do_async_encoding(void* arg) {
	hb_s32 ret = 0;
	FILE* outFile;
	FILE* inFile;
	int step = 0;
	AsyncMediaCtx asyncCtx;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	char* inputFileName = ctx->inputFileName;
	char* outputFileName = ctx->outputFileName;
	char* md5_value = g_mc_md5;
	ASSERT_NE(context, nullptr);
	ASSERT_NE(inputFileName, nullptr);
	ASSERT_NE(outputFileName, nullptr);
	inFile = fopen(inputFileName, "rb");
	ASSERT_NE(inFile, nullptr);
	outFile = fopen(outputFileName, "wb");
	ASSERT_NE(outFile, nullptr);
	test_info(TAG, "Inputfile:%s", inputFileName);
	test_info(TAG, "Outputfile:%s", outputFileName);

	memset(&asyncCtx, 0x00, sizeof(AsyncMediaCtx));
	asyncCtx.ctx = context;
	asyncCtx.inFile = inFile;
	asyncCtx.outFile = outFile;
	asyncCtx.lastStream = 0;
	asyncCtx.bit12Test = ctx->bit12Test;
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);
	test_debug(TAG, "Step %d register listener (pid=%d, tid=%ld)",
			step++, getpid(), gettid());
	media_codec_callback_t callback;
	callback.on_input_buffer_available = on_encoder_input_buffer_available;
	callback.on_output_buffer_available = on_encoder_output_buffer_available;
	callback.on_media_codec_message = on_encoder_media_codec_message;
	ret = hb_mm_mc_set_callback(context, &callback, &asyncCtx);
	ASSERT_EQ(ret, (int32_t)0);
	test_debug(TAG, "Step %d configure (pid=%d, tid=%d)",
			step++, getpid(), gettid());
	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);
	test_debug(TAG, "Step %d start (pid=%d, tid=%ld)",
			step++, getpid(), gettid());
	mc_av_codec_startup_params_t startup_params;
	startup_params.video_enc_startup_params.receive_frame_number = 0;
	ret = hb_mm_mc_start(context, &startup_params);
	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}
	EXPECT_EQ(ret, (int32_t)0);
	while (!asyncCtx.lastStream) {
		sleep(1);
	}
	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}
	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (int32_t)0);
	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (int32_t)0);
	if (outFile)
		fclose(outFile);
	if (inFile)
		fclose(inFile);
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, outputFileName), 1);
	}
}

static void on_decoder_input_buffer_available(hb_ptr userdata, media_codec_buffer_t* inputBuffer) {
	AsyncMediaCtx* asyncCtx = (AsyncMediaCtx*)userdata;
	int step = 0, noMoreInput = 0;
	hb_s32 ret = 0;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	ASSERT_NE(asyncCtx->inFile, nullptr);
	ASSERT_NE(inputBuffer, nullptr);
	ASSERT_GE(asyncCtx->OneJpgSize, 0);

	if (asyncCtx->targetFps <= 0) {
		asyncCtx->targetFps = 60;
	}

	test_debug(TAG, "input buffer viraddr %p phy addr %x, size = %d",
			inputBuffer->vstream_buf.vir_ptr,
			inputBuffer->vstream_buf.phy_ptr,
			inputBuffer->vstream_buf.size);

	if (!noMoreInput) {
		test_debug(TAG, "Step %d feed input (pid=%d, tid=%ld)", step++, getpid(), gettid());
		ret = fread((void*)inputBuffer->vstream_buf.vir_ptr, 1,
			asyncCtx->OneJpgSize, asyncCtx->inFile);
		if (!ret) {
			inputBuffer->vstream_buf.size = 0;
			inputBuffer->vstream_buf.stream_end = TRUE;
			noMoreInput = 1;
			test_info(TAG, "There is no more input data!");
		}
		else {
			inputBuffer->vstream_buf.size = asyncCtx->OneJpgSize;
		}
	}
}
static void on_decoder_output_buffer_available(hb_ptr userdata, media_codec_buffer_t* outputBuffer, media_codec_output_buffer_info_t* extraInfo) {
	AsyncMediaCtx* asyncCtx = (AsyncMediaCtx*)userdata;
	int step = 0;
	// static hb_s32 loop = 0;
	// char buffer[100];
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	ASSERT_NE(asyncCtx->outFile, nullptr);
	ASSERT_NE(outputBuffer, nullptr);
	ASSERT_NE(extraInfo, nullptr);

	test_debug(TAG, "output bufferviraddr %p phy addr %x, size = %ld, outFile = %p,",
			outputBuffer->vframe_buf.vir_ptr[0],
			outputBuffer->vframe_buf.phy_ptr[0],
			outputBuffer->vframe_buf.size, asyncCtx->outFile);
	test_debug(TAG, "Step %d write output file (pid=%d, tid=%ld)",
			step++, getpid(), gettid());
	if (!asyncCtx->pfTest) {
		fwrite(outputBuffer->vframe_buf.vir_ptr[0], outputBuffer->vframe_buf.size,
			1, asyncCtx->outFile);
	}

	if (outputBuffer->vframe_buf.frame_end) {
		asyncCtx->lastStream = 1;
	}
}
static void on_decoder_media_codec_message(hb_ptr userdata, hb_s32 error) {
	AsyncMediaCtx* asyncCtx = (AsyncMediaCtx*)userdata;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	if (error) {
		asyncCtx->lastStream = 1;
		test_info(TAG, "ERROR happened!");
	}
}
static void do_async_decoding(void* arg) {
	hb_s32 ret = 0;
	FILE* outFile;
	FILE* inFile;
	int step = 0;
	int bsSize = 0;
	AsyncMediaCtx asyncCtx;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	char* inputFileName = ctx->inputFileName;
	char* outputFileName = ctx->outputFileName;
	char* md5_value = g_mc_md5;
	ASSERT_NE(context, nullptr);
	ASSERT_NE(inputFileName, nullptr);
	ASSERT_NE(outputFileName, nullptr);
	inFile = fopen(inputFileName, "rb");
	ASSERT_NE(inFile, nullptr);
	outFile = fopen(outputFileName, "wb");
	ASSERT_NE(outFile, nullptr);
	test_debug(TAG, "Inputfile:%s", inputFileName);
	test_debug(TAG, "Outputfile:%s", outputFileName);
	fseek(inFile, 0, SEEK_END);
	bsSize = ftell(inFile);
	fseek(inFile, 0, SEEK_SET);

	memset(&asyncCtx, 0x00, sizeof(AsyncMediaCtx));
	asyncCtx.ctx = context;
	asyncCtx.inFile = inFile;
	asyncCtx.outFile = outFile;
	asyncCtx.lastStream = 0;
	asyncCtx.OneJpgSize = bsSize;
	asyncCtx.bit12Test = ctx->bit12Test;
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);
	test_debug(TAG, "Step %d register listener (pid=%d, tid=%ld)",
			step++, getpid(), gettid());
	media_codec_callback_t callback;
	callback.on_input_buffer_available = on_decoder_input_buffer_available;
	callback.on_output_buffer_available = on_decoder_output_buffer_available;
	callback.on_media_codec_message = on_decoder_media_codec_message;
	ret = hb_mm_mc_set_callback(context, &callback, &asyncCtx);
	ASSERT_EQ(ret, (int32_t)0);
	test_debug(TAG, "Step %d configure (pid=%d, tid=%d)",
			step++, getpid(), gettid());
	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);
	test_debug(TAG, "Step %d start (pid=%d, tid=%ld)",
			step++, getpid(), gettid());
	mc_av_codec_startup_params_t startup_params;
	startup_params.video_enc_startup_params.receive_frame_number = 0;
	ret = hb_mm_mc_start(context, &startup_params);
	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}
	EXPECT_EQ(ret, (int32_t)0);
	while (!asyncCtx.lastStream) {
		sleep(1);
	}
	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}
	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (int32_t)0);
	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (int32_t)0);
	if (outFile)
		fclose(outFile);
	if (inFile)
		fclose(inFile);
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, outputFileName), 1);
	}
}

static void do_poll_encoding_select(void* arg) {
	hb_s32 ret = 0;
	int pollFd;
	FILE* outFile;
	int lastStream = 0;
	int step = 0;
	fd_set readFds;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	char* outputFileName = ctx->outputFileName;
	ASSERT_NE(context, nullptr);
	ASSERT_NE(outputFileName, nullptr);

	test_debug(TAG, "outputFile: %s", outputFileName);

	outFile = fopen(outputFileName, "wb");
	ASSERT_NE(outFile, nullptr);

	ASSERT_EQ(hb_mm_mc_get_fd(context, &pollFd), 0);
	ASSERT_GT(pollFd, 0);

	do {
		FD_ZERO(&readFds);
		FD_SET(pollFd, &readFds);
		ret = select(pollFd + 1, &readFds, NULL, NULL, NULL);
		if (ret < 0) {
			test_debug(TAG, "Failed to select fd = %d.(err %s)", pollFd, strerror(errno));
			ctx->abnormal = TRUE;
			break;
		}
		else if (ret == 0) {
			test_debug(TAG, "Time out to select fd = %d.", pollFd);
			ctx->abnormal = TRUE;
			break;
		}
		else {
			if (FD_ISSET(pollFd, &readFds)) {
				test_debug(TAG, "Step %d dequeue output (pid=%d, tid=%ld)",
						step++, getpid(), gettid());
				// process output buffers
				mc_inter_status_t status;
				ASSERT_EQ(hb_mm_mc_get_status(context, &status), (int32_t)0);
				test_debug(TAG, "output count %d input count %d", status.cur_output_buf_cnt, status.cur_input_buf_cnt);
				media_codec_buffer_t outputBuffer;
				media_codec_output_buffer_info_t info;
				//while (status.cur_output_buf_cnt--) {
				memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
				memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
				ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, 1000);
				EXPECT_EQ(ret, (int32_t)0);

				test_debug(TAG, "output bufferviraddr %p phy addr %x, size = %ld, outFile = %p",
						outputBuffer.vstream_buf.vir_ptr, outputBuffer.vstream_buf.phy_ptr,
						outputBuffer.vstream_buf.size, outFile);
				if (!ret && outFile) {
					test_debug(TAG, "Step %d write output file (pid=%d, tid=%ld)",
							 step++, getpid(), gettid());
					if ((!ctx->pfTest) && (!ctx->stabilityTest))
						fwrite(outputBuffer.vstream_buf.vir_ptr, outputBuffer.vstream_buf.size, 1, outFile);
					test_debug(TAG, "Step %d queue output (pid=%d, tid=%ld)",
							 step++, getpid(), gettid());
					ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
					EXPECT_EQ(ret, (int32_t)0);
					if (outputBuffer.vstream_buf.stream_end) {
						test_info(TAG, "There is no more output data!");
						lastStream = 1;
						break;
					}
					if (ret) {
						ctx->abnormal = TRUE;
						break;
					}
				}
				else {
					test_info(TAG, "dequeue output buffer fail.");
					if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
						|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
						ctx->abnormal = TRUE;
						break;
					}
				}
				//}
			}
		}
	} while (!lastStream && !ctx->abnormal);
	test_debug(TAG, "Quit thread %s.", __FUNCTION__);

	ASSERT_EQ(hb_mm_mc_close_fd(context, pollFd), 0);

	if (outFile)
		fclose(outFile);
}
static void do_poll_encoding(void* arg) {
	pthread_t thread_id;
	void* retVal;
	hb_s32 ret = 0;
	FILE* inFile;
	int noMoreInput = 0;
	int step = 0;
	hb_s32 bsSize;
	uint64_t lastTime = 0;
	uint64_t curTime = 0;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	char* inputFileName = ctx->inputFileName;
	char* outputFileName = ctx->outputFileName;
	char* md5_value = g_mc_md5;
	ASSERT_NE(context, nullptr);
	ASSERT_NE(inputFileName, nullptr);
	test_debug(TAG, "Inputfile:%s", inputFileName);

	inFile = fopen(inputFileName, "rb");
	ASSERT_NE(inFile, nullptr);
	fseek(inFile, 0, SEEK_END);
	bsSize = ftell(inFile);
	fseek(inFile, 0, SEEK_SET);

	//get current time
	lastTime = osal_gettime();

	test_debug(TAG, "Step %d initialize (pid=%d, tid=%ld) (inFile=%s)",
			 step++, getpid(), gettid(), inputFileName);
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);
	// set_message(ctx);
	test_debug(TAG, "Step %d configure (pid=%d, tid=%d)",
			 step++, getpid(), gettid());
	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	test_debug(TAG, "Step %d start (pid=%d, tid=%ld)",
			 step++, getpid(), gettid());
	mc_av_codec_startup_params_t startup_params;
	startup_params.video_enc_startup_params.receive_frame_number = 0;
	ret = hb_mm_mc_start(context, &startup_params);
	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}
	EXPECT_EQ(ret, (int32_t)0);

	pthread_create(&thread_id, NULL, (void* (*)(void*))do_poll_encoding_select, ctx);
	int bytePerPixel = ((ctx->bit12Test ? 12 : 8) + 7) / 8;
	//int count = 1;
	do {
		test_debug(TAG, "Step %d dequeue input (pid=%d, tid=%ld)",
				 step++, getpid(), gettid());
		// process input buffers
		media_codec_buffer_t inputBuffer;
		memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
		ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);

		if (!ret) {
			test_debug(TAG, "input buffer viraddr %p phy addr %x, size = %d",
					 inputBuffer.vframe_buf.vir_ptr[0], inputBuffer.vframe_buf.phy_ptr[0],
					inputBuffer.vframe_buf.size);
			if (ctx->stabilityTest || ctx->pfTest) {
				curTime = osal_gettime();
				if ((curTime - lastTime) / 1000 < (uint32_t)ctx->duration) {
					int t1 = get_system_time_ms();
					ret = read_encoding_frame(ctx->context, bytePerPixel, &inputBuffer, NULL, inFile);
					int t2 = get_system_time_ms();
					test_debug(TAG, "1:read_encoding_frame cost: %d", t2 - t1);
					if (ret <= 0) {
						if (fseek(inFile, 0, SEEK_SET)) {
							test_info(TAG, "Failed to rewind input file (pid=%d, tid=%ld)",
								getpid(), gettid());
						}
						else {
							t1 = get_system_time_ms();
							ret = read_encoding_frame(ctx->context, bytePerPixel, &inputBuffer, NULL, inFile);
							t2 = get_system_time_ms();
							test_debug(TAG, "2:read_encoding_frame cost: %d", t2 - t1);
							if (ret <= 0) {
								test_info(TAG, "Failed to read input file (pid=%d, tid=%ld)",
									getpid(), gettid());
							}
						}
					}
				}
				else {
					test_info(TAG, "Time up(%d) (pid=%d, tid=%ld)",
						ctx->duration, getpid(), gettid());
					ret = 0;
				}
			}
			else {
				ret = read_encoding_frame(ctx->context, bytePerPixel, &inputBuffer, NULL, inFile);
			}
			if (ret <= 0) {
				test_info(TAG, "Fread %d bit stream end. ret-%d",
					bsSize, ret);
				// TODO: eos mechanism need to be designed. (meet jpeg&mjpeg both)
				inputBuffer.vframe_buf.size = 0;
				inputBuffer.vframe_buf.frame_end = TRUE;
				noMoreInput = 1;
			}

			ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
			EXPECT_EQ(ret, (int32_t)0);

		}
		else {
			test_info(TAG, "dequeue input buffer fail.");
			if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
				|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
				ctx->abnormal = TRUE;
				break;
			}
		}
	} while (!noMoreInput && !ctx->abnormal);

	pthread_join(thread_id, &retVal);
	test_debug(TAG, "thread return = %ld", (intptr_t)retVal);

	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}
	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (int32_t)0);
	test_debug(TAG, "Quit thread %s.", __FUNCTION__);

	if (inFile)
		fclose(inFile);
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, outputFileName), 1);
	}
}
static void do_poll_decoding_select(void* arg) {
	hb_s32 ret = 0;
	int pollFd;
	FILE* outFile;
	Int32 lastFrame = 0;
	int step = 0;
	fd_set readFds;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	char* outputFileName = ctx->outputFileName;
	ASSERT_NE(context, nullptr);
	ASSERT_NE(outputFileName, nullptr);

	test_debug(TAG, "outputFile: %s", outputFileName);

	outFile = fopen(outputFileName, "wb");
	ASSERT_NE(outFile, nullptr);

	ASSERT_EQ(hb_mm_mc_get_fd(context, &pollFd), 0);
	ASSERT_GT(pollFd, 0);
	//int count = 1;
	do {
		FD_ZERO(&readFds);
		FD_SET(pollFd, &readFds);
		ret = select(pollFd + 1, &readFds, NULL, NULL, NULL);
		if (ret < 0) {
			test_debug(TAG, "Failed to select fd = %d.(err %s)", pollFd, strerror(errno));
			ctx->abnormal = TRUE;
			break;
		}
		else if (ret == 0) {
			test_debug(TAG, "Time out to select fd = %d.", pollFd);
			ctx->abnormal = TRUE;
			break;
		}
		else {
			if (FD_ISSET(pollFd, &readFds)) {
				test_debug(TAG, "Step %d dequeue output (pid=%d, tid=%ld)", step++, getpid(), gettid());
				// process output buffers
				mc_inter_status_t status;
				ASSERT_EQ(hb_mm_mc_get_status(context, &status), (int32_t)0);
				test_debug(TAG, "output count %d input count %d", status.cur_output_buf_cnt, status.cur_input_buf_cnt);
				media_codec_buffer_t outputBuffer;
				media_codec_output_buffer_info_t info;
				while (status.cur_output_buf_cnt--) {
					memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
					memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
					ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, 1000);
					//EXPECT_EQ(ret, (int32_t)0);
					if (!ret && outFile) {
						test_debug(TAG, "output bufferviraddr %p phy addr %x, size = %ld, outFile = %p",
								outputBuffer.vframe_buf.vir_ptr[0], outputBuffer.vframe_buf.phy_ptr[0],
								outputBuffer.vframe_buf.size, outFile);
						test_debug(TAG, "Step %d write output file (pid=%d, tid=%ld)", step++, getpid(), gettid());
						if ((!ctx->pfTest) && (!ctx->stabilityTest))
							fwrite(outputBuffer.vframe_buf.vir_ptr[0], outputBuffer.vframe_buf.size, 1, outFile);
						test_debug(TAG, "Step %d queue output (pid=%d, tid=%ld)", step++, getpid(), gettid());
						ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
						EXPECT_EQ(ret, (int32_t)0);
						if (outputBuffer.vframe_buf.frame_end) {
							test_info(TAG, "There is no more output data!");
							lastFrame = 1;
							break;
						}
						if (ret)
							break;
					}
					else {
						test_debug(TAG, "dequeue output buffer fail.");
						if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
							|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
							ctx->abnormal = TRUE;
							break;
						}
					}
				}
			}
		}
	} while (!lastFrame && !ctx->abnormal);
	test_debug(TAG, "Quit thread %s.", __FUNCTION__);

	ASSERT_EQ(hb_mm_mc_close_fd(context, pollFd), 0);

	if (outFile)
		fclose(outFile);
}

static void do_poll_decoding(void* arg) {
	pthread_t thread_id;
	void* retVal;
	hb_s32 ret = 0, error = 0;
	int32_t eos = 0;
	FILE* inFile;
	hb_u32 bsSize = 0, tmpSize = 0, remain = 0;
	int step = 0;
	uint64_t lastTime = 0;
	uint64_t curTime = 0;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	char* inputFileName = ctx->inputFileName;
	char* outputFileName = ctx->outputFileName;
	char* md5_value = g_mc_md5;
	ASSERT_NE(context, nullptr);
	ASSERT_NE(inputFileName, nullptr);
	ASSERT_EQ(context->video_dec_params.feed_mode, MC_FEEDING_MODE_FRAME_SIZE);
	test_debug(TAG, "Inputfile:%s", inputFileName);

	/* open bit stream file & output file */
	inFile = fopen(inputFileName, "rb");
	ASSERT_NE(inFile, nullptr);

	fseek(inFile, 0, SEEK_END);
	bsSize = ftell(inFile);
	fseek(inFile, 0, SEEK_SET);
	remain = bsSize;

	//get current time
	lastTime = osal_gettime();

	test_debug(TAG, "Step %d initialize (pid=%d, tid=%ld) (inFile=%s)",
			   step++, getpid(), gettid(), inputFileName);
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	test_debug(TAG, "Step %d create (pid=%d, tid=%ld)", step++, getpid(), gettid());

	test_debug(TAG, "Step %d configure (pid=%d, tid=%d)", step++, getpid(), gettid());
	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	test_debug(TAG, "Step %d start (pid=%d, tid=%ld)", step++, getpid(), gettid());
	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}
	EXPECT_EQ(ret, (int32_t)0);

	pthread_create(&thread_id, NULL, (void* (*)(void*))do_poll_decoding_select, ctx);
	//int count = 1;
	do {
		test_debug(TAG, "Step %d dequeue input (pid=%d, tid=%ld)", step++, getpid(), gettid());
		// process input buffers
		media_codec_buffer_t inputBuffer;
		memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
		ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
		//EXPECT_EQ(ret, (int32_t)0);
		if (!ret) {
			test_debug(TAG, "input buffer viraddr %p phy addr %x, size = %d",
					 inputBuffer.vstream_buf.vir_ptr, inputBuffer.vstream_buf.phy_ptr,
					inputBuffer.vstream_buf.size);

			test_debug(TAG, "Step %d feed input (pid=%d, tid=%ld)", step++, getpid(), gettid());

			tmpSize = (remain <= inputBuffer.vstream_buf.size) ?
				remain : inputBuffer.vstream_buf.size;
			if (ctx->stabilityTest || ctx->pfTest) {
				curTime = osal_gettime();
				if ((curTime - lastTime) / 1000 < (uint32_t)ctx->duration) {
					ret = fread(inputBuffer.vstream_buf.vir_ptr, tmpSize, 1, inFile);
					if (ret <= 0) {
						if (fseek(inFile, 0, SEEK_SET)) {
							test_debug(TAG, "Failed to rewind input file (pid=%d, tid=%ld)",
								 getpid(), gettid());
						}
						else {
							ret = fread(inputBuffer.vstream_buf.vir_ptr, tmpSize, 1, inFile);
							if (ret <= 0) {
								test_debug(TAG, "Failed to read input file (pid=%d, tid=%ld)",
									 getpid(), gettid());
							}
						}
					}
				}
				else {
					test_debug(TAG, "Time up(%d) (pid=%d, tid=%ld)",
						 ctx->duration, getpid(), gettid());
					ret = 0;
				}
			}
			else {
				ret = fread(inputBuffer.vstream_buf.vir_ptr, tmpSize, 1, inFile);
			}
			if (ret <= 0) {
				test_info(TAG, "Fread %d bit stream end. ret-%d",
					 tmpSize, ret);
				// TODO: eos mechanism need to be designed. (meet jpeg&mjpeg both)
				inputBuffer.vstream_buf.size = 0;
				inputBuffer.vstream_buf.stream_end = TRUE;
				eos = 1;
				//break;
			}
			if (feof(inFile)) {
				inputBuffer.vstream_buf.stream_end = TRUE;
				eos = 1;
			}
			//EXPECT_EQ(ret, (int32_t)TRUE);
			test_debug(TAG, "Step %d queue input (pid=%d, tid=%ld)", step++, getpid(), gettid());
			ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
			EXPECT_EQ(ret, (int32_t)0);
		}
		else {
			test_debug(TAG, "dequeue input buffer fail");
			if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
				|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
				ctx->abnormal = TRUE;
				break;
			}
		}
	} while (!eos && !ctx->abnormal);

	pthread_join(thread_id, &retVal);
	test_debug(TAG, "thread return = %ld", (intptr_t)retVal);

	EXPECT_EQ(error, (int32_t)0);
	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}
	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (int32_t)0);

	if (inFile)
		fclose(inFile);
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, outputFileName), 1);
	}
}



TEST_F(MediaCodecMJpegTest, test_enc_mjpeg_normal) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	MediaCodecTestContext ctx;

	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = mGlobalWidth;
	params->height = mGlobalHeight;
	params->pix_fmt = mGlobalPixFmt;
	params->frame_buf_count = g_mc_frame_buf_count;
	params->bitstream_buf_count = g_mc_bitstream_buf_count;
	params->rot_degree = static_cast<mc_rotate_degree_t>(g_mc_rot_degree);
	params->mir_direction = static_cast<mc_mirror_direction_t>(g_mc_mir_direction);
	params->frame_cropping_flag = g_mc_frame_cropping_flag;
	params->external_frame_buf = g_mc_external_frame_buf;
	params->crop_rect.width = g_mc_cropRect_Width;
	params->crop_rect.height = g_mc_cropRect_Height;
	params->crop_rect.x_pos = g_mc_crop_rect_x_pos;
	params->crop_rect.y_pos = g_mc_crop_rect_y_pos;
	params->mjpeg_enc_config.extended_sequential = g_mc_test_12bit;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = g_mc_frame_rate;
	params->rc_params.mjpeg_fixqp_params.quality_factor = g_mc_quality_factor;
	params->bitstream_buf_size = g_mc_bitstream_buf_size;


	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = g_mc_input_file;
	ctx.outputFileName = g_mc_output_file;
	if (g_mc_insert_userdata_flag == TRUE) {
		ctx.message = ENC_CONFIG_INSERT_USERDATA;
	}
	ctx.receive_frame = g_mc_receive_frame;
	ctx.sleep_flag = g_mc_sleep_flag;
	ctx.flush_flag = g_mc_need_flush;
	ctx.bit12Test = g_mc_test_12bit;

	if (mAsyncTest == 1){
		do_async_encoding(&ctx);
	}
	else if (mPollTest == 1){
		do_poll_encoding(&ctx);
	}
	else {
		do_sync_encoding(&ctx);
	}
}

TEST_F(MediaCodecMJpegTest, test_dec_mjpeg_normal) {
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	MediaCodecTestContext ctx;
	
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = static_cast<mc_av_stream_feeding_mode_t>(g_mc_feed_mode);
	params->pix_fmt = mGlobalPixFmt;
	params->bitstream_buf_size = g_mc_bitstream_buf_size;
	params->bitstream_buf_count = g_mc_bitstream_buf_count;
	params->external_bitstream_buf = g_mc_external_bitstream_buf;
	params->frame_buf_count = g_mc_frame_buf_count;
	params->mjpeg_dec_config.rot_degree = static_cast<mc_rotate_degree_t>(g_mc_rot_degree);
	params->mjpeg_dec_config.mir_direction = static_cast<mc_mirror_direction_t>(g_mc_mir_direction);
	params->mjpeg_dec_config.frame_crop_enable = g_mc_frame_crop_enable;
	params->mjpeg_dec_config.crop_rect.width = g_mc_cropRect_Width;
	params->mjpeg_dec_config.crop_rect.height = g_mc_cropRect_Height;
	params->mjpeg_dec_config.crop_rect.x_pos = g_mc_crop_rect_x_pos;
	params->mjpeg_dec_config.crop_rect.y_pos = g_mc_crop_rect_y_pos;
	ctx.sleep_flag = g_mc_sleep_flag;
	ctx.flush_flag = g_mc_need_flush;

	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = g_mc_input_file;
	ctx.outputFileName = g_mc_output_file;

	if (mAsyncTest == 1){
		do_async_decoding(&ctx);
	}
	else if (mPollTest == 1){
		do_poll_decoding(&ctx);
	}
	else {
		do_sync_decoding(&ctx);
	}
}

TEST_F(MediaCodecMJpegTest, test_enc_mjpeg_multiThrd) {
	int mthread_num = mTestThreadNum;
	pthread_t thread_id[mthread_num];
	void* retVal[mthread_num];
	MediaCodecTestContext ctx[mthread_num];
	media_codec_context_t context[mthread_num];
	char outputFileName[mthread_num][MAX_FILE_PATH];
	mc_video_codec_enc_params_t* params;

	for (int i = 0;i < mthread_num;i++) {
		snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "/multiThrd_", mthread_num, "_MJPEG_", i, ".jpg");
		
		memset(&context[i], 0x00, sizeof(media_codec_context_t));
		context[i].codec_id = MEDIA_CODEC_ID_MJPEG;
		context[i].encoder = TRUE;
		params = &context[i].video_enc_params;
		params->width = mGlobalWidth;
		params->height = mGlobalHeight;
		params->pix_fmt = mGlobalPixFmt;
		params->frame_buf_count = g_mc_frame_buf_count;
		params->bitstream_buf_count = g_mc_bitstream_buf_count;
		params->rot_degree = static_cast<mc_rotate_degree_t>(g_mc_rot_degree);
		params->mir_direction = static_cast<mc_mirror_direction_t>(g_mc_mir_direction);
		params->frame_cropping_flag = g_mc_frame_cropping_flag;
		params->external_frame_buf = g_mc_external_frame_buf;
		params->bitstream_buf_size = g_mc_bitstream_buf_size;
		params->crop_rect.width = g_mc_cropRect_Width;
		params->crop_rect.height = g_mc_cropRect_Height;
		params->crop_rect.x_pos = g_mc_crop_rect_x_pos;
		params->crop_rect.y_pos = g_mc_crop_rect_y_pos;
		params->mjpeg_enc_config.restart_interval = g_mc_restart_interval;
		params->mjpeg_enc_config.extended_sequential = g_mc_test_12bit;
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		params->rc_params.mjpeg_fixqp_params.frame_rate = g_mc_frame_rate;
		params->rc_params.mjpeg_fixqp_params.quality_factor = g_mc_quality_factor;

		memset(&ctx[i], 0x00, sizeof(MediaCodecTestContext));
		ctx[i].context = &context[i];
		ctx[i].pipeid = i;
		ctx[i].inputFileName = g_mc_input_file;
		ctx[i].outputFileName = outputFileName[i];
		ctx[i].sleep_flag = g_mc_sleep_flag;
		ctx[i].stabilityTest = g_mc_stabilityTest;
		ctx[i].performance = g_mc_performance;
		ctx[i].checkfps = g_mc_checkfps;
		ctx[i].testLoop = mTestLoop;
		ctx[i].duration = mTestTime;

		if (mAsyncTest == 1){
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_async_encoding, &ctx[i]);
		}
		else if (mPollTest == 1){
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_poll_encoding, &ctx[i]);
		}
		else {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_encoding, &ctx[i]);
		}
	}

	for (int i = 0;i < mthread_num;i++) {
		pthread_join(thread_id[i], &retVal[i]);
        test_debug(TAG, "thread: %ld return %ld", thread_id[i], (intptr_t)retVal[i]);
	}
}

TEST_F(MediaCodecMJpegTest, test_dec_mjpeg_multiThrd) {
	int mthread_num = mTestThreadNum;
	pthread_t thread_id[mthread_num];
	void* retVal[mthread_num];
	MediaCodecTestContext ctx[mthread_num];
	media_codec_context_t context[mthread_num];
	char outputFileName[mthread_num][MAX_FILE_PATH];
	mc_video_codec_dec_params_t* params;

	for (int i = 0;i < mthread_num;i++) {
		snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "/multiThrd_", mthread_num, "_MJPEG_", i, ".yuv");
		memset(&context[i], 0x00, sizeof(media_codec_context_t));
		context[i].codec_id = MEDIA_CODEC_ID_MJPEG;
		context[i].encoder = FALSE;
		params = &context[i].video_dec_params;
		params->feed_mode = static_cast<mc_av_stream_feeding_mode_t>(g_mc_feed_mode);
		params->pix_fmt = mGlobalPixFmt;
		params->bitstream_buf_size = g_mc_bitstream_buf_size;
		params->bitstream_buf_count = g_mc_bitstream_buf_count;
		params->external_bitstream_buf = g_mc_external_bitstream_buf;
		params->frame_buf_count = g_mc_frame_buf_count;
		params->mjpeg_dec_config.rot_degree = static_cast<mc_rotate_degree_t>(g_mc_rot_degree);
		params->mjpeg_dec_config.mir_direction = static_cast<mc_mirror_direction_t>(g_mc_mir_direction);
		params->mjpeg_dec_config.frame_crop_enable = g_mc_frame_crop_enable;
		params->mjpeg_dec_config.crop_rect.width = g_mc_cropRect_Width;
		params->mjpeg_dec_config.crop_rect.height = g_mc_cropRect_Height;
		params->mjpeg_dec_config.crop_rect.x_pos = g_mc_crop_rect_x_pos;
		params->mjpeg_dec_config.crop_rect.y_pos = g_mc_crop_rect_y_pos;

		memset(&ctx[i], 0x00, sizeof(MediaCodecTestContext));
		ctx[i].context = &context[i];
		ctx[i].pipeid = i;
		ctx[i].inputFileName = g_mc_input_file;
		ctx[i].outputFileName = outputFileName[i];
		ctx[i].sleep_flag = g_mc_sleep_flag;
		ctx[i].stabilityTest = g_mc_stabilityTest;
		ctx[i].performance = g_mc_performance;
		ctx[i].checkfps = g_mc_checkfps;
		ctx[i].testLoop = mTestLoop;
		ctx[i].duration = mTestTime;

		if (mAsyncTest == 1){
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_async_decoding, &ctx[i]);
		}
		else if (mPollTest == 1){
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_poll_decoding, &ctx[i]);
		}
		else {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_decoding, &ctx[i]);
		}
	}

	for (int i = 0;i < mthread_num;i++) {
		pthread_join(thread_id[i], &retVal[i]);
        test_debug(TAG, "thread: %ld return %ld", thread_id[i], (intptr_t)retVal[i]);
	}
}

TEST_F(MediaCodecMJpegTest, test_enc_mjpeg_multiFork) {
	int mthread_num = g_mc_fork_num;
	pid_t child[mthread_num];
	int status;
	char outputFileName[mthread_num][MAX_FILE_PATH];
	mc_video_codec_enc_params_t* params;
	MediaCodecTestContext ctx[mthread_num];
	media_codec_context_t context[mthread_num];

	for (int i = 0;i < mthread_num;i++) {
		child[i] = fork();
		if (child[i] < 0) {
			test_err(TAG, "Failed to create child process(current %d, parent %d)!",
				getpid(), getppid());
			exit(1);
		}
		else if (child[i] == 0) {
			test_debug(TAG, "In child process %d(parent %d).", getpid(), getppid());
			snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "/multiFork_", mthread_num, "_MJPEG_", i, ".jpg");
			
			memset(&context[i], 0x00, sizeof(media_codec_context_t));
			context[i].codec_id = MEDIA_CODEC_ID_MJPEG;
			context[i].encoder = TRUE;
			params = &context[i].video_enc_params;
			params->width = mGlobalWidth;
			params->height = mGlobalHeight;
			params->pix_fmt = mGlobalPixFmt;
			params->frame_buf_count = g_mc_frame_buf_count;
			params->bitstream_buf_count = g_mc_bitstream_buf_count;
			params->rot_degree = static_cast<mc_rotate_degree_t>(g_mc_rot_degree);
			params->mir_direction = static_cast<mc_mirror_direction_t>(g_mc_mir_direction);
			params->frame_cropping_flag = g_mc_frame_cropping_flag;
			params->external_frame_buf = g_mc_external_frame_buf;
			params->bitstream_buf_size = g_mc_bitstream_buf_size;
			params->crop_rect.width = g_mc_cropRect_Width;
			params->crop_rect.height = g_mc_cropRect_Height;
			params->crop_rect.x_pos = g_mc_crop_rect_x_pos;
			params->crop_rect.y_pos = g_mc_crop_rect_y_pos;
			params->mjpeg_enc_config.restart_interval = g_mc_restart_interval;
			params->mjpeg_enc_config.huff_table_valid = g_mc_huff_table_valid;
			params->mjpeg_enc_config.extended_sequential = g_mc_test_12bit;
			params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
			params->rc_params.mjpeg_fixqp_params.frame_rate = g_mc_frame_rate;
			params->rc_params.mjpeg_fixqp_params.quality_factor = g_mc_quality_factor;

			memset(&ctx[i], 0x00, sizeof(ctx[i]));
			ctx[i].context = &context[i];
			ctx[i].inputFileName = g_mc_input_file;
			ctx[i].outputFileName = outputFileName[i];
			ctx[i].sleep_flag = g_mc_sleep_flag;

			if (mAsyncTest == 1){
				do_async_encoding(&ctx[i]);
			}
			else if (mPollTest == 1){
				do_poll_encoding(&ctx[i]);
			}
			else {
				do_sync_encoding(&ctx[i]);
			}
			exit(0);
		}
	}
	for (int i = 0;i < mthread_num;i++) {
		waitpid(child[i], &status, 0);
		test_debug(TAG, "Child process exited with status %d.", status);
	}
}

TEST_F(MediaCodecMJpegTest, test_dec_mjpeg_multiFork) {
	int mthread_num = g_mc_fork_num;
	pid_t child[mthread_num];
	int status;
	char outputFileName[mthread_num][MAX_FILE_PATH];
	mc_video_codec_dec_params_t* params;
	MediaCodecTestContext ctx[mthread_num];
	media_codec_context_t context[mthread_num];

	for (int i = 0;i < mthread_num;i++) {
		child[i] = fork();
		if (child[i] < 0) {
			test_err(TAG, "Failed to create child process(current %d, parent %d)!",
				getpid(), getppid());
			exit(1);
		}
		else if (child[i] == 0) {
			test_debug(TAG, "In child process %d(parent %d).", getpid(), getppid());
			snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "/multiFork_", mthread_num, "_MJPEG_", i, ".yuv");
			
			memset(&context[i], 0x00, sizeof(media_codec_context_t));
			context[i].codec_id = MEDIA_CODEC_ID_MJPEG;
			context[i].encoder = FALSE;
			params = &context[i].video_dec_params;
			params->feed_mode = static_cast<mc_av_stream_feeding_mode_t>(g_mc_feed_mode);
			params->pix_fmt = mGlobalPixFmt;
			params->bitstream_buf_size = g_mc_bitstream_buf_size;
			params->bitstream_buf_count = g_mc_bitstream_buf_count;
			params->external_bitstream_buf = g_mc_external_bitstream_buf;
			params->frame_buf_count = g_mc_frame_buf_count;
			params->mjpeg_dec_config.rot_degree = static_cast<mc_rotate_degree_t>(g_mc_rot_degree);
			params->mjpeg_dec_config.mir_direction = static_cast<mc_mirror_direction_t>(g_mc_mir_direction);
			params->mjpeg_dec_config.frame_crop_enable = g_mc_frame_crop_enable;
			params->mjpeg_dec_config.crop_rect.width = g_mc_cropRect_Width;
			params->mjpeg_dec_config.crop_rect.height = g_mc_cropRect_Height;
			params->mjpeg_dec_config.crop_rect.x_pos = g_mc_crop_rect_x_pos;
			params->mjpeg_dec_config.crop_rect.y_pos = g_mc_crop_rect_y_pos;

			memset(&ctx[i], 0x00, sizeof(ctx[i]));
			ctx[i].context = &context[i];
			ctx[i].inputFileName = g_mc_input_file;
			ctx[i].outputFileName = outputFileName[i];
			ctx[i].sleep_flag = g_mc_sleep_flag;

			if (mAsyncTest == 1){
				do_async_decoding(&ctx[i]);
			}
			else if (mPollTest == 1){
				do_poll_decoding(&ctx[i]);
			}
			else {
				do_sync_decoding(&ctx[i]);
			}
			exit(0);
		}
	}
	for (int i = 0;i < mthread_num;i++) {
		waitpid(child[i], &status, 0);
		test_debug(TAG, "Child process exited with status %d.", status);
	}
}

TEST_F(MediaCodecMJpegTest, test_enc_mjpeg_huff) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = mGlobalWidth;
	params->height = mGlobalHeight;
	params->pix_fmt = mGlobalPixFmt;
	params->frame_buf_count = g_mc_frame_buf_count;
	params->bitstream_buf_count = g_mc_bitstream_buf_count;
	params->rot_degree = static_cast<mc_rotate_degree_t>(g_mc_rot_degree);
	params->mir_direction = static_cast<mc_mirror_direction_t>(g_mc_mir_direction);
	params->frame_cropping_flag = g_mc_frame_cropping_flag;
	params->external_frame_buf = g_mc_external_frame_buf;
	params->bitstream_buf_size = g_mc_bitstream_buf_size;
	params->crop_rect.width = g_mc_cropRect_Width;
	params->crop_rect.height = g_mc_cropRect_Height;
	params->crop_rect.x_pos = g_mc_crop_rect_x_pos;
	params->crop_rect.y_pos = g_mc_crop_rect_y_pos;
	params->mjpeg_enc_config.restart_interval = g_mc_restart_interval;
	params->mjpeg_enc_config.huff_table_valid = TRUE;
	params->mjpeg_enc_config.extended_sequential = g_mc_test_12bit;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = g_mc_frame_rate;
	params->rc_params.mjpeg_fixqp_params.quality_factor = g_mc_quality_factor;

	static unsigned char lumaDcBits[16] = {
	0x00, 0x01, 0x05, 0x01, 0x01, 0x01, 0x01, 0x01,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char lumaDcValue[16] = {
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
	0x08, 0x09, 0x0A, 0x0B, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char lumaAcBits[16] = {
	0x00, 0x02, 0x01, 0x03, 0x03, 0x02, 0x04, 0x03,
	0x05, 0x05, 0x04, 0x04, 0x00, 0x00, 0x01, 0x7D,
	};
	static unsigned char lumaAcValue[162] = {
	0x01, 0x02, 0x03, 0x00, 0x04, 0x11, 0x05, 0x12,
	0x21, 0x31, 0x41, 0x06, 0x13, 0x51, 0x61, 0x07,
	0x22, 0x71, 0x14, 0x32, 0x81, 0x91, 0xA1, 0x08,
	0x23, 0x42, 0xB1, 0xC1, 0x15, 0x52, 0xD1, 0xF0,
	0x24, 0x33, 0x62, 0x72, 0x82, 0x09, 0x0A, 0x16,
	0x17, 0x18, 0x19, 0x1A, 0x25, 0x26, 0x27, 0x28,
	0x29, 0x2A, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39,
	0x3A, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49,
	0x4A, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59,
	0x5A, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
	0x6A, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79,
	0x7A, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89,
	0x8A, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98,
	0x99, 0x9A, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7,
	0xA8, 0xA9, 0xAA, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6,
	0xB7, 0xB8, 0xB9, 0xBA, 0xC2, 0xC3, 0xC4, 0xC5,
	0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xD2, 0xD3, 0xD4,
	0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xE1, 0xE2,
	0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA,
	0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8,
	0xF9, 0xFA };
	static unsigned char chromaDcBits[16] = {
	0x00, 0x03, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
	0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char chromaDcValue[16] = {
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
	0x08, 0x09, 0x0A, 0x0B, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char chromaAcBits[16] = {
	0x00, 0x02, 0x01, 0x02, 0x04, 0x04, 0x03, 0x04,
	0x07, 0x05, 0x04, 0x04, 0x00, 0x01, 0x02, 0x77,
	};
	static unsigned char chromaAcValue[162] = {
	0x00, 0x01, 0x02, 0x03, 0x11, 0x04, 0x05, 0x21,
	0x31, 0x06, 0x12, 0x41, 0x51, 0x07, 0x61, 0x71,
	0x13, 0x22, 0x32, 0x81, 0x08, 0x14, 0x42, 0x91,
	0xA1, 0xB1, 0xC1, 0x09, 0x23, 0x33, 0x52, 0xF0,
	0x15, 0x62, 0x72, 0xD1, 0x0A, 0x16, 0x24, 0x34,
	0xE1, 0x25, 0xF1, 0x17, 0x18, 0x19, 0x1A, 0x26,
	0x27, 0x28, 0x29, 0x2A, 0x35, 0x36, 0x37, 0x38,
	0x39, 0x3A, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48,
	0x49, 0x4A, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58,
	0x59, 0x5A, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68,
	0x69, 0x6A, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78,
	0x79, 0x7A, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
	0x88, 0x89, 0x8A, 0x92, 0x93, 0x94, 0x95, 0x96,
	0x97, 0x98, 0x99, 0x9A, 0xA2, 0xA3, 0xA4, 0xA5,
	0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xB2, 0xB3, 0xB4,
	0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xC2, 0xC3,
	0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xD2,
	0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA,
	0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9,
	0xEA, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8,
	0xF9, 0xFA, };

	memcpy(params->mjpeg_enc_config.huff_luma_dc_bits, lumaDcBits, sizeof(lumaDcBits));
	memcpy(params->mjpeg_enc_config.huff_luma_dc_val, lumaDcValue, sizeof(lumaDcValue));
	memcpy(params->mjpeg_enc_config.huff_luma_ac_bits, lumaAcBits, sizeof(lumaAcBits));
	memcpy(params->mjpeg_enc_config.huff_luma_ac_val, lumaAcValue, sizeof(lumaAcValue));
	memcpy(params->mjpeg_enc_config.huff_chroma_dc_val, chromaDcValue, sizeof(chromaDcValue));
	memcpy(params->mjpeg_enc_config.huff_chroma_dc_bits, chromaDcBits, sizeof(chromaDcBits));
	memcpy(params->mjpeg_enc_config.huff_chroma_ac_val, chromaAcValue, sizeof(chromaAcValue));
	memcpy(params->mjpeg_enc_config.huff_chroma_ac_bits, chromaAcBits, sizeof(chromaAcBits));

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = g_mc_input_file;
	ctx.outputFileName = g_mc_output_file;
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecMJpegTest, test_enc_mjpeg_set_table) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = mGlobalWidth;
	params->height = mGlobalHeight;
	params->pix_fmt = mGlobalPixFmt;
	params->frame_buf_count = g_mc_frame_buf_count;
	params->bitstream_buf_count = g_mc_bitstream_buf_count;
	params->rot_degree = static_cast<mc_rotate_degree_t>(g_mc_rot_degree);
	params->mir_direction = static_cast<mc_mirror_direction_t>(g_mc_mir_direction);
	params->frame_cropping_flag = g_mc_frame_cropping_flag;
	params->external_frame_buf = g_mc_external_frame_buf;
	params->bitstream_buf_size = g_mc_bitstream_buf_size;
	params->crop_rect.width = g_mc_cropRect_Width;
	params->crop_rect.height = g_mc_cropRect_Height;
	params->crop_rect.x_pos = g_mc_crop_rect_x_pos;
	params->crop_rect.y_pos = g_mc_crop_rect_y_pos;
	params->mjpeg_enc_config.restart_interval = g_mc_restart_interval;
	params->mjpeg_enc_config.huff_table_valid = g_mc_huff_table_valid;
	params->mjpeg_enc_config.extended_sequential = g_mc_test_12bit;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = g_mc_frame_rate;
	params->rc_params.mjpeg_fixqp_params.quality_factor = g_mc_quality_factor;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = g_mc_input_file;
	ctx.outputFileName = g_mc_output_file;
	//Mjpeg cfg
	mc_mjpeg_enc_params_t* mjpeg_params = &ctx.mjpeg_params;;
	memset(mjpeg_params, 0x00, sizeof(mc_mjpeg_enc_params_t));
	uint8_t quant_table[64] = { 7, 8, 10, 6, 5, 7, 11, 3,
							   7, 8, 10, 6, 5, 7, 11, 3,
							   7, 8, 10, 6, 5, 7, 11, 3,
							   7, 8, 10, 6, 5, 7, 11, 3,
							   7, 8, 10, 6, 5, 7, 11, 3,
							   7, 8, 10, 6, 5, 7, 11, 3,
							   7, 8, 10, 6, 5, 7, 11, 3,
							   7, 8, 10, 6, 5, 7, 11, 3
	};
	for (int i = 0; i < 64;i++) {
		mjpeg_params->luma_quant_table[i] = quant_table[i];
		mjpeg_params->chroma_quant_table[i] = quant_table[i];
	}
	mjpeg_params->restart_interval = ((params->width + 15) >> 4) * ((params->height + 15) >> 4) * 2;
	ctx.message = ENC_CONFIG_MJPEG;
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecMJpegTest, test_enc_dec_mjpeg_multiFork) {
	media_codec_context_t context[MAX_JPU_INSTANCE];
	mc_video_codec_enc_params_t* Eparams;
	mc_video_codec_dec_params_t* Dparams;
	MediaCodecTestContext ctx[MAX_JPU_INSTANCE];
	int thrd_num = mTestThreadNum;
	pid_t child[thrd_num];
	int i = 0;
	int status;

	char outputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH];
	char inputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH];

	for (i = 0;i < thrd_num;i++) {
		memset(&ctx[i], 0x00, sizeof(ctx[i]));
		memset(&context[i], 0x00, sizeof(media_codec_context_t));
		context[i].codec_id = MEDIA_CODEC_ID_MJPEG;
		
		child[i] = fork();
		if (child[i] < 0) {
			printf("%s Failed to create child process(current %d, parent %d)!\n",
				TAG, getpid(), getppid());
			exit(1);
		}
		else if (child[i] == 0) {
			if (i % 2 == 0) {
				snprintf(inputFileName[i], MAX_FILE_PATH, "%s%s", g_mc_input_dir, "input_352x288_yuv422p.yuv");
				snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "/multiThrd_", thrd_num, "_MJPEG_", i, ".jpg");

				context[i].encoder = TRUE;
				Eparams = &context[i].video_enc_params;
				Eparams->width = mGlobalWidth;
				Eparams->height = mGlobalHeight;
				Eparams->pix_fmt = mGlobalPixFmt;
				Eparams->frame_buf_count = g_mc_frame_buf_count;
				Eparams->bitstream_buf_count = g_mc_bitstream_buf_count;
				Eparams->rot_degree = static_cast<mc_rotate_degree_t>(g_mc_rot_degree);
				Eparams->mir_direction = static_cast<mc_mirror_direction_t>(g_mc_mir_direction);
				Eparams->frame_cropping_flag = g_mc_frame_cropping_flag;
				Eparams->external_frame_buf = g_mc_external_frame_buf;
				Eparams->crop_rect.width = g_mc_cropRect_Width;
				Eparams->crop_rect.height = g_mc_cropRect_Height;
				Eparams->crop_rect.x_pos = g_mc_crop_rect_x_pos;
				Eparams->crop_rect.y_pos = g_mc_crop_rect_y_pos;
				Eparams->mjpeg_enc_config.restart_interval = g_mc_restart_interval;
				Eparams->mjpeg_enc_config.extended_sequential = g_mc_test_12bit;
				Eparams->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
				Eparams->rc_params.mjpeg_fixqp_params.frame_rate = g_mc_frame_rate;
				Eparams->rc_params.mjpeg_fixqp_params.quality_factor = g_mc_quality_factor;

				ctx[i].context = &context[i];
				ctx[i].inputFileName = inputFileName[i];
				ctx[i].outputFileName = outputFileName[i];
				ctx[i].pipeid = i;
				ctx[i].performance = g_mc_performance;
				ctx[i].stabilityTest = g_mc_stabilityTest;
				ctx[i].testLoop = mTestLoop;
				ctx[i].duration = mTestTime;

				if (mAsyncTest == 1){
					do_async_encoding(&ctx[i]);
				}
				else if (mPollTest == 1){
					do_poll_encoding(&ctx[i]);
				}
				else {
					do_sync_encoding(&ctx[i]);
				}
				exit(0);
			}
			else {
				snprintf(inputFileName[i], MAX_FILE_PATH, "%s%s", g_mc_input_dir, "input_352x288_ref.jpg");
				snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "/multiThrd_", thrd_num, "_MJPEG_", i, ".yuv");
				context[i].encoder = FALSE;
				Dparams = &context[i].video_dec_params;
				Dparams->feed_mode = static_cast<mc_av_stream_feeding_mode_t>(g_mc_feed_mode);
				Dparams->pix_fmt = mGlobalPixFmt;
				Dparams->bitstream_buf_size = g_mc_bitstream_buf_size;
				Dparams->bitstream_buf_count = g_mc_bitstream_buf_count;
				Dparams->external_bitstream_buf = g_mc_external_bitstream_buf;
				Dparams->frame_buf_count = g_mc_frame_buf_count;
				Dparams->mjpeg_dec_config.rot_degree = static_cast<mc_rotate_degree_t>(g_mc_rot_degree);
				Dparams->mjpeg_dec_config.mir_direction = static_cast<mc_mirror_direction_t>(g_mc_mir_direction);
				Dparams->mjpeg_dec_config.frame_crop_enable = g_mc_frame_crop_enable;
				Dparams->mjpeg_dec_config.crop_rect.width = g_mc_cropRect_Width;
				Dparams->mjpeg_dec_config.crop_rect.height = g_mc_cropRect_Height;
				Dparams->mjpeg_dec_config.crop_rect.x_pos = g_mc_crop_rect_x_pos;
				Dparams->mjpeg_dec_config.crop_rect.y_pos = g_mc_crop_rect_y_pos;

				ctx[i].context = &context[i];
				ctx[i].inputFileName = inputFileName[i];
				ctx[i].outputFileName = outputFileName[i];
				ctx[i].pipeid = i;
				ctx[i].performance = g_mc_performance;
				ctx[i].stabilityTest = g_mc_stabilityTest;
				ctx[i].testLoop = mTestLoop;
				ctx[i].duration = mTestTime;

				if (mAsyncTest == 1){
					do_async_decoding(&ctx[i]);
				}
				else if (mPollTest == 1){
					do_poll_decoding(&ctx[i]);
				}
				else {
					do_sync_decoding(&ctx[i]);
				}
				exit(0);
			}
		}
		else {
			
			
		}
	}

	for (int i = 0;i < thrd_num;i++) {
		waitpid(child[i], &status, 0);
		test_debug(TAG, "Child process exited with status %d.", status);
	}
}

TEST_F(MediaCodecMJpegTest, test_enc_dec_mjpeg_multiThrd) {
	pthread_t thread_id[MAX_JPU_INSTANCE];
	void* retVal[MAX_JPU_INSTANCE];
	media_codec_context_t context[MAX_JPU_INSTANCE];
	mc_video_codec_enc_params_t* Eparams;
	mc_video_codec_dec_params_t* Dparams;
	MediaCodecTestContext ctx[MAX_JPU_INSTANCE];
	int thrd_num = mTestThreadNum;
	int i = 0;

	char outputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH];
	char inputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH];

	for (i = 0;i < thrd_num;i++) {
		memset(&ctx[i], 0x00, sizeof(ctx[i]));
		memset(&context[i], 0x00, sizeof(media_codec_context_t));
		context[i].codec_id = MEDIA_CODEC_ID_MJPEG;
		if (i == 0 || i % 2 == 0) {
			snprintf(inputFileName[i], MAX_FILE_PATH, "%s%s", g_mc_input_dir, "input_352x288_yuv422p.yuv");
			snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "/multiThrd_", thrd_num, "_MJPEG_", i, ".jpg");

			context[i].encoder = TRUE;
			Eparams = &context[i].video_enc_params;
			Eparams->width = mGlobalWidth;
			Eparams->height = mGlobalHeight;
			Eparams->pix_fmt = mGlobalPixFmt;
			Eparams->frame_buf_count = g_mc_frame_buf_count;
			Eparams->bitstream_buf_count = g_mc_bitstream_buf_count;
			Eparams->rot_degree = static_cast<mc_rotate_degree_t>(g_mc_rot_degree);
			Eparams->mir_direction = static_cast<mc_mirror_direction_t>(g_mc_mir_direction);
			Eparams->frame_cropping_flag = g_mc_frame_cropping_flag;
			Eparams->external_frame_buf = g_mc_external_frame_buf;
			Eparams->crop_rect.width = g_mc_cropRect_Width;
			Eparams->crop_rect.height = g_mc_cropRect_Height;
			Eparams->crop_rect.x_pos = g_mc_crop_rect_x_pos;
			Eparams->crop_rect.y_pos = g_mc_crop_rect_y_pos;
			Eparams->mjpeg_enc_config.restart_interval = g_mc_restart_interval;
			Eparams->mjpeg_enc_config.extended_sequential = g_mc_test_12bit;
			Eparams->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
			Eparams->rc_params.mjpeg_fixqp_params.frame_rate = g_mc_frame_rate;
			Eparams->rc_params.mjpeg_fixqp_params.quality_factor = g_mc_quality_factor;

			ctx[i].context = &context[i];
			ctx[i].inputFileName = inputFileName[i];
			ctx[i].outputFileName = outputFileName[i];
			ctx[i].pipeid = i;
			ctx[i].performance = g_mc_performance;
			ctx[i].stabilityTest = g_mc_stabilityTest;
			ctx[i].testLoop = mTestLoop;
			ctx[i].duration = mTestTime;

			if (mAsyncTest == 1){
				pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_async_encoding, &ctx[i]);
			}
			else if (mPollTest == 1){
				pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_poll_encoding, &ctx[i]);
			}
			else {
				pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_encoding, &ctx[i]);
			}
			
		}
		else {
			snprintf(inputFileName[i], MAX_FILE_PATH, "%s%s", g_mc_input_dir, "input_352x288_yuv420p.mjpeg");
			snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "/multiThrd_", thrd_num, "_MJPEG_", i, ".yuv");

			context[i].encoder = FALSE;
			Dparams = &context[i].video_dec_params;
			Dparams->feed_mode = static_cast<mc_av_stream_feeding_mode_t>(g_mc_feed_mode);
			Dparams->pix_fmt = mGlobalPixFmt;
			Dparams->bitstream_buf_size = g_mc_bitstream_buf_size;
			Dparams->bitstream_buf_count = g_mc_bitstream_buf_count;
			Dparams->external_bitstream_buf = g_mc_external_bitstream_buf;
			Dparams->frame_buf_count = g_mc_frame_buf_count;
			Dparams->mjpeg_dec_config.rot_degree = static_cast<mc_rotate_degree_t>(g_mc_rot_degree);
			Dparams->mjpeg_dec_config.mir_direction = static_cast<mc_mirror_direction_t>(g_mc_mir_direction);
			Dparams->mjpeg_dec_config.frame_crop_enable = g_mc_frame_crop_enable;
			Dparams->mjpeg_dec_config.crop_rect.width = g_mc_cropRect_Width;
			Dparams->mjpeg_dec_config.crop_rect.height = g_mc_cropRect_Height;
			Dparams->mjpeg_dec_config.crop_rect.x_pos = g_mc_crop_rect_x_pos;
			Dparams->mjpeg_dec_config.crop_rect.y_pos = g_mc_crop_rect_y_pos;

			ctx[i].context = &context[i];
			ctx[i].inputFileName = inputFileName[i];
			ctx[i].outputFileName = outputFileName[i];
			ctx[i].pipeid = i;
			ctx[i].performance = g_mc_performance;
			ctx[i].stabilityTest = g_mc_stabilityTest;
			ctx[i].testLoop = mTestLoop;
			ctx[i].duration = mTestTime;

			if (mAsyncTest == 1){
				pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_async_decoding, &ctx[i]);
			}
			else if (mPollTest == 1){
				pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_poll_decoding, &ctx[i]);
			}
			else {
				pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_decoding, &ctx[i]);
			}
		}
	}

	for (i = 0; i < thrd_num; i++) {
		pthread_join(thread_id[i], &retVal[i]);
		test_debug(TAG, "thread1 return = %ld\n", (intptr_t)retVal[i]);
	}
}


