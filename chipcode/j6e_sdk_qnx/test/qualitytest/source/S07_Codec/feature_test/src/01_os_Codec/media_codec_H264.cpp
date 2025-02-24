/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*  \file   media_codec_H264_j6.cpp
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
#include "stitch_test_utilities.h"
#include "common.h"
extern "C" {
#include <libavformat/avformat.h>
}
#define gettid() syscall(SYS_gettid)
#define MAX_FILE_PATH               256

#define FALSE 0
#define TRUE 1
#ifdef TAG
#undef TAG
#endif
#define TAG "MediaCodecTest_H264"

#define QP_MAP_BIT_RATE 16
#define roi_map_BIT_RATE 64
using namespace ::testing;

class MediaCodecH264TestFunc :public testing::Test {
protected:
	static void SetUpTestCase() {
		test_info(TAG, "Setup MediaCodecTest test case");
	}

	static void TearDownTestCase() {
		test_info(TAG, "Tear down MediaCodecTest test case");
	}

	virtual void SetUp() {
		if (g_mc_test_pixfmt >= MC_PIXEL_FORMAT_YUV420P &&
			g_mc_test_pixfmt <= MC_PIXEL_FORMAT_NV61) {
			mGlobalPixFmt = (mc_pixel_format_t)g_mc_test_pixfmt;
		}
		else {
			test_warn(TAG, "Invalid pixel format %d. Using default 0.",
				g_mc_test_pixfmt);
			mGlobalPixFmt = MC_PIXEL_FORMAT_YUV420P;
		}
		mTestTime = g_mc_test_time;
		if (g_mc_thread_num > 0 && g_mc_thread_num <= MAX_VPU_INSTANCE) {
			mTestThreadNum = g_mc_thread_num;
		}
		else {
			test_warn(TAG, "Invalid thread number %d. Using default 1.",
				g_mc_thread_num);
			mTestThreadNum = 1;
		}
	}

	virtual void TearDown()
	{
		if (mGlobalDefaultCfgFlag == TRUE) {
			test_info(TAG, "rm default cfg.");
			FILE* fp;
			char command[MAX_FILE_PATH];
			snprintf(command, MAX_FILE_PATH, "rm -f /etc/libmm/enc.cfg /etc/libmm/default.cfg  /userdata/libmm/default.cfg /userdata/libmm/enc.cfg;");
			fp = popen(command, "r");
			ASSERT_EQ(pclose(fp), 0);
		}
	}

public:
	mc_pixel_format_t mGlobalPixFmt;
	int32_t mTestTime;
	int32_t mTestThreadNum;
	
	pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
	void init_encParams_h264_CBR(media_codec_context_t* context);
	void init_decParams_h264(media_codec_context_t* context);
};
void MediaCodecH264TestFunc::init_encParams_h264_CBR(media_codec_context_t* context) {
	mc_video_codec_enc_params_t* params;
	context->codec_id = MEDIA_CODEC_ID_H264;
	context->encoder = TRUE;
	
	if (g_mc_priority != 0) {
		pthread_mutex_lock(&mutex);
		context->priority = static_cast<mc_video_cmd_prio_t>(g_mc_priority);
		g_mc_priority ++;
		test_info(TAG, "g_mc_priority:%d", g_mc_priority);
		pthread_mutex_unlock(&mutex);
	}

	params = &context->video_enc_params;
	params->width = g_mc_pic_width;
	params->height = g_mc_pic_height;
	params->pix_fmt = mGlobalPixFmt;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.bit_rate = 5000;
	params->rc_params.h264_cbr_params.frame_rate = 30;
	params->rc_params.h264_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
};
void MediaCodecH264TestFunc::init_decParams_h264(media_codec_context_t* context) {
	mc_video_codec_dec_params_t* params;
	context->codec_id = MEDIA_CODEC_ID_H264;
	context->encoder = FALSE;
	if (g_mc_priority != 0) {
		pthread_mutex_lock(&mutex);
		context->priority = static_cast<mc_video_cmd_prio_t>(g_mc_priority);
		g_mc_priority ++;
		test_info(TAG, "g_mc_priority:%d", g_mc_priority);
		pthread_mutex_unlock(&mutex);
	}

	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->bitstream_buf_size = g_mc_pic_width * g_mc_pic_height * 1.5;
	params->bitstream_buf_count = 6;
	params->external_bitstream_buf = 0;
	params->frame_buf_count = 6;
	params->h264_dec_config.bandwidth_Opt = TRUE;
	params->h264_dec_config.reorder_enable = TRUE;
	params->h264_dec_config.skip_mode = 0;
};


static void do_sync_encoding(void* arg) {
	hb_s32 ret = 0;
	ExternalFrameBuffer* exFb = NULL;
	int step = 0;
	int noMoreInput = 0;
	int lastStream = 0;
	Uint64 lastTime = 0;
	Uint64 curTime = 0;
	int32_t fd_ion = 0;
	FILE* inFile;
	FILE* outFile;
	char* md5_value = g_mc_md5;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	char* inputFileName = ctx->inputFileName;
	char* outputFileName = ctx->outputFileName;
	ASSERT_NE(context, nullptr);
	ASSERT_NE(inputFileName, nullptr);
	ASSERT_NE(outputFileName, nullptr);

	test_debug(TAG, "inputFile: %s", inputFileName);
	inFile = fopen(inputFileName, "rb");
	ASSERT_NE(inFile, nullptr);
	outFile = fopen(outputFileName, "wb");
	ASSERT_NE(outFile, nullptr);

	EXPECT_EQ(hb_mem_module_open(), 0);

	if (context->video_enc_params.external_frame_buf) {
		hb_mem_common_buf_t com_buf = {0, };
		int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_DMA;
		EXPECT_EQ(hb_mem_alloc_com_buf(context->video_enc_params.frame_buf_count * sizeof(ExternalFrameBuffer), hbmem_flags, &com_buf),0);
		exFb = (ExternalFrameBuffer*)com_buf.virt_addr;
		fd_ion = com_buf.fd;
		ASSERT_NE(exFb, nullptr);

		for (Uint32 i = 0; i < context->video_enc_params.frame_buf_count; i++) {
			exFb[i].buf.size = context->video_enc_params.width
				* context->video_enc_params.height * 3 / 2; // only for yuv420;
			EXPECT_EQ(allocate_ion_mem(&exFb[i].buf), 0);
			exFb[i].valid = 1;
			exFb[i].src_idx = i;
		}
	}

	test_debug(TAG, "Step %d initialize (pid=%d, tid=%ld) (outFile=%s, FileFd=%p)",
			step++, getpid(), gettid(), outputFileName, outFile);
	//get current time
	Uint64 init_time = osal_gettime();
	ASSERT_EQ(hb_mm_mc_initialize(context), (int32_t)0);
	set_message(ctx);

	media_codec_callback_t callback;
	callback.on_vlc_buffer_message = on_vlc_buffer_message;
	if (ctx->vlc_buf_size > 0) {
		ret = hb_mm_mc_set_vlc_buffer_listener(context, &callback, ctx);
		ASSERT_EQ(ret, (int32_t)0);
	}
	media_codec_buffer_t inputBuffer;

	int loop_times = 0;
	while (loop_times <= ctx->testLoop) {
		lastTime = osal_gettime();
		int tmp_lastTime_dur[g_mc_thread_num] = {0};
		int tmp_lastTime_start[g_mc_thread_num] = {0};
		int tmp_lastTime_end[g_mc_thread_num] = {0};
		int tmp_starttime[g_mc_thread_num] = {0};
		int input_num[g_mc_thread_num] = {0};
		float durTime [g_mc_thread_num] = {0};
	    int tmp_input_num[g_mc_thread_num] = {0};
		loop_times++;
		if (ctx->testLoop) {
			fclose(inFile);
			inFile = fopen(inputFileName, "rb");
			ASSERT_NE(inFile, nullptr);
			noMoreInput = 0;
			lastStream = 0;
		}
		// add set config before configure for test debug info, because of J5P-5223
		if (g_mc_test_debug_info == 1) {
			EXPECT_EQ(hb_mm_mc_set_intra_refresh_config(context, &ctx->intra_refr), (int32_t)0);
		}
		
		test_debug(TAG, "Step %d configure (pid=%d, tid=%ld)",
				step++, getpid(), gettid());
		EXPECT_EQ(hb_mm_mc_configure(context), (int32_t)0);

		test_debug(TAG, "Step %d start (pid=%d, tid=%ld)",
				step++, getpid(), gettid());
		mc_av_codec_startup_params_t startup_params;
		startup_params.video_enc_startup_params.receive_frame_number = ctx->receive_frame;
		EXPECT_EQ(hb_mm_mc_start(context, &startup_params), (int32_t)0);
		if (ctx->flush_flag) {
			EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
		}

		do {
			input_num[ctx->pipeid]++;
			tmp_lastTime_start[ctx->pipeid] = osal_gettime_nsec();
			if (!noMoreInput) {
				test_debug(TAG, "Step %d dequeue input (pid=%d, tid=%ld)",
						step++, getpid(), gettid());
				// process input buffers
				memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
				ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 5000);
				static bool start_time_flag = true;
				if (g_mc_test_start_time == 1 && start_time_flag == true) {
					int tmp_time = 100;
					start_time_flag = false;
					tmp_starttime[ctx->pipeid] = osal_gettime();
                    tmp_time = tmp_starttime[ctx->pipeid] - init_time;
                    EXPECT_LE(tmp_time, 20);
				}
				test_debug(TAG, "input buffer viraddr %p phy addr %lu, size = %d",
						inputBuffer.vframe_buf.vir_ptr[0], inputBuffer.vframe_buf.phy_ptr[0],
						inputBuffer.vframe_buf.size);

				if (!ret) {
					test_debug(TAG, "Step %d read input file (pid=%d, tid=%ld)",
							step++, getpid(), gettid());
					if (ctx->stabilityTest) {
						curTime = osal_gettime();
						if ((curTime - lastTime) / 1000 < (uint32_t)ctx->duration) {
							tmp_lastTime_end[ctx->pipeid] = osal_gettime_nsec();
							tmp_lastTime_dur[ctx->pipeid] = tmp_lastTime_dur[ctx->pipeid] + tmp_lastTime_end[ctx->pipeid] - tmp_lastTime_start[ctx->pipeid];
							ret = fread(inputBuffer.vframe_buf.vir_ptr[0], 1,
								inputBuffer.vframe_buf.size, inFile);
							if (ret <= 0) {
								if (fseek(inFile, 0, SEEK_SET)) {
									test_debug(TAG, "Failed to rewind input file (pid=%d, tid=%ld)",
										getpid(), gettid());
								}
								else {
									ret = fread(inputBuffer.vframe_buf.vir_ptr[0], 1,
										inputBuffer.vframe_buf.size, inFile);
									if (ret <= 0) {
										test_debug(TAG, "Failed to read input file (pid=%d, tid=%ld)",
											getpid(), gettid());
									}
								}
							}
							tmp_lastTime_start[ctx->pipeid] = osal_gettime_nsec();
							if (ctx->dynamic_flag) {
								set_dynamic_message(ctx);
							}
						}
						else {
							test_debug(TAG, "Time up(%d) (pid=%d, tid=%ld)",
								ctx->duration, getpid(), gettid());
							ret = 0;
						}
					}
					else if (context->video_enc_params.external_frame_buf) {
						// release input buffer and take it as the new input buffer
						Uint32 k = 0;
						for (; k < context->video_enc_params.frame_buf_count; k++) {
							if (exFb[k].valid &&
								exFb[k].src_idx == inputBuffer.vframe_buf.src_idx) {
								break;
							}
						}
						int size = context->video_enc_params.width
							* context->video_enc_params.height;
						ASSERT_NE(k, context->video_enc_params.frame_buf_count);
						ret = fread((char*)exFb[inputBuffer.vframe_buf.src_idx].buf.virt_addr,
							1, size * 3 / 2, inFile);
						test_debug(TAG, "read size %d %d %lu %p %s %ld", size * 3 / 2,
								ret, exFb[inputBuffer.vframe_buf.src_idx].buf.virt_addr,
								inFile, inputFileName, ftell(inFile));
						inputBuffer.vframe_buf.vir_ptr[0] = (hb_u8*)
							exFb[inputBuffer.vframe_buf.src_idx].buf.virt_addr;
						inputBuffer.vframe_buf.vir_ptr[1] = (hb_u8*)
							exFb[inputBuffer.vframe_buf.src_idx].buf.virt_addr
							+ (size);
						inputBuffer.vframe_buf.vir_ptr[2] = (hb_u8*)
							exFb[inputBuffer.vframe_buf.src_idx].buf.virt_addr
							+ (size * 5 / 4);
						inputBuffer.vframe_buf.phy_ptr[0] =
							exFb[inputBuffer.vframe_buf.src_idx].buf.phys_addr;
						inputBuffer.vframe_buf.phy_ptr[1] =
							exFb[inputBuffer.vframe_buf.src_idx].buf.phys_addr
							+ (size);
						inputBuffer.vframe_buf.phy_ptr[2] =
							exFb[inputBuffer.vframe_buf.src_idx].buf.phys_addr
							+ (size * 5 / 4);
						inputBuffer.vframe_buf.size = exFb[inputBuffer.vframe_buf.src_idx].buf.size;
						inputBuffer.vframe_buf.fd[0] = -1;
					}
					else {
						ret = fread(inputBuffer.vframe_buf.vir_ptr[0], 1,
							inputBuffer.vframe_buf.size, inFile);
					}
					if (!ret) {
						test_debug(TAG, "There is no more input data!");
						inputBuffer.vframe_buf.frame_end = TRUE;
						noMoreInput = 1;
					}

					test_debug(TAG, "Step %d queue input (pid=%d, tid=%ld)",
							step++, getpid(), gettid());

					if (ctx->dynamic_flag)
						set_dynamic_message(ctx);

					if (input_num[ctx->pipeid] == ctx->skip_pic_num) {
						test_info(TAG, "skip frame num: %d!", ctx->skip_pic_num);
						EXPECT_EQ(hb_mm_mc_skip_pic(context, inputBuffer.vframe_buf.src_idx), (int32_t)0);
					}
					if (input_num[ctx->pipeid] == ctx->req_idr_num) {
						test_info(TAG, "Request the IDR Frame!");
						EXPECT_EQ(hb_mm_mc_request_idr_frame(context), (int32_t)0);
					}
					//idr_frame
					if (input_num[ctx->pipeid] == ctx->enable_idr_num) {
						test_info(TAG, "Enable IDR Frame:%d!", ctx->enable_idr_num);
						EXPECT_EQ(hb_mm_mc_enable_idr_frame(context,
							1), (int32_t)0);
					}
					if (input_num[ctx->pipeid] == ctx->force_headerd) {
						EXPECT_EQ(hb_mm_mc_request_idr_header(context,
							2), (int32_t)0);
					}
					if (input_num[ctx->pipeid] == ctx->insert_userData_num) {
						uint8_t uuid[] = "dc45e9bd-e6d948b7-962cd820-d923eeef+HorizonAILast";
						hb_u32 length = sizeof(uuid) / sizeof(uuid[0]);
						EXPECT_EQ(hb_mm_mc_insert_user_data(context, uuid, length), (int32_t)0);
					}
					// RC+qpmap
					if (ctx->rc_qpmap) {
						int qp_count;
						inputBuffer.vframe_buf.qp_map_valid = 1;
						qp_count = ((context->video_enc_params.width + 0x0f) & ~0x0f) / 16 *
								(((context->video_enc_params.height) + 0x0f) & ~0x0f) / 16;

						inputBuffer.vframe_buf.qp_map_array_count = qp_count;
						inputBuffer.vframe_buf.qp_map_array =
							(unsigned char*)malloc(qp_count * sizeof(unsigned char));
						memset(inputBuffer.vframe_buf.qp_map_array, 50,
							inputBuffer.vframe_buf.qp_map_array_count);
					}
					inputBuffer.vframe_buf.pts = 32567;
					if (ctx->sleep_flag) {
						test_info(TAG, "before queue_input_buffer, sleep %d s", ctx->sleep_flag);
						sleep(ctx->sleep_flag);
					}
					ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
					EXPECT_EQ(ret, (int32_t)0);
					if (ctx->rc_qpmap) {
						if (inputBuffer.vframe_buf.qp_map_array)
							free(inputBuffer.vframe_buf.qp_map_array);
					}
				}
				else {
					test_debug(TAG, "dequeue input buffer fail.");
					if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
						|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED)
						break;
				}
			}
			
			if (!lastStream) {
				test_debug(TAG, "Step %d dequeue output (pid=%d, tid=%ld)",
						step++, getpid(), gettid());
				// process output buffers
				media_codec_buffer_t outputBuffer;
				media_codec_output_buffer_info_t info;
				memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
				memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
				ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, 100);
				//ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, 3000);
				test_debug(TAG, "output bufferviraddr %p phy addr %lu, size = %u, outFile = %p",
						outputBuffer.vstream_buf.vir_ptr, outputBuffer.vstream_buf.phy_ptr,
						outputBuffer.vstream_buf.size, outFile);
				if (!ret && outFile) {
					if (input_num[ctx->pipeid] == ctx->skip_pic_num
						|| (input_num[ctx->pipeid] - ctx->skip_pic_num) == -1
						|| (input_num[ctx->pipeid] - ctx->skip_pic_num) == 1) {
						test_debug(TAG, "input_num: %d", input_num[ctx->pipeid]);
						test_debug(TAG, "info.video_stream_info.pic_skipped: %d", info.video_stream_info.pic_skipped);
					}
					if (ctx->message == ENC_CONFIG_ENABLE_EXP_HEADER)
						test_debug(TAG, "-- %6d %x %x", outputBuffer.vstream_buf.size,
							outputBuffer.vstream_buf.vir_ptr[3], outputBuffer.vstream_buf.vir_ptr[4]);

					check_video_stream_buffer_info(&outputBuffer, &info, 1);

					test_debug(TAG, "Step %d write output file (pid=%d, tid=%ld)",
							step++, getpid(), gettid());
					if ((!ctx->stabilityTest) && (!ctx->testLoop)) {
						fwrite(outputBuffer.vstream_buf.vir_ptr, outputBuffer.vstream_buf.size, 1, outFile);
					}

					test_debug(TAG, "Step %d queue output (pid=%d, tid=%ld)",
							step++, getpid(), gettid());
					ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
					EXPECT_EQ(ret, (int32_t)0);
					if (outputBuffer.vstream_buf.stream_end) {
						test_debug(TAG, "There is no more output data!");
						lastStream = 1;
						break;
					}
					if (ret)
						break;
				}
				else {
					if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
						|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
                        test_err(TAG, "dequeue output buffer fail.");
						break;
					}
				}
			}
			tmp_lastTime_end[ctx->pipeid] = osal_gettime_nsec();
			tmp_lastTime_dur[ctx->pipeid] = tmp_lastTime_dur[ctx->pipeid] + tmp_lastTime_end[ctx->pipeid] - tmp_lastTime_start[ctx->pipeid];
			if (ctx->performance && tmp_lastTime_dur[ctx->pipeid] > 1000000) {
				durTime[ctx->pipeid] = float(tmp_lastTime_dur[ctx->pipeid]) / 1000000.0;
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

		if (ctx->testLoop)
			sleep(1);
		if (ctx->flush_flag) {
			EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
		}
		EXPECT_EQ(hb_mm_mc_stop(context), (int32_t)0);

	}
	EXPECT_EQ(hb_mm_mc_release(context), (int32_t)0);
	unsigned int ptid = pthread_self();
	test_info(TAG, "tid %u run done!", ptid);
	
	if (context->video_enc_params.external_frame_buf) {
		if (exFb) {
			for (Uint32 i = 0; i < context->video_enc_params.frame_buf_count; i++) {
				EXPECT_EQ(release_ion_mem(&exFb[i].buf), 0);
			}
			free_ion_mem(fd_ion);
		}
	}

	if (inFile)
		fclose(inFile);
	if (outFile)
		fclose(outFile);

	EXPECT_EQ(hb_mem_module_close(), 0);
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, outputFileName), 1);
	}
}

static void do_sync_decoding(void* arg) {
	FILE* inFile;
	FILE* outFile, * outFile_1, * outFile_2;
	char* md5_value = g_mc_md5;
	int ret = 0, error = 0;
	int32_t eos = 0;
	int32_t lastFrame = 0;
	int step = 0;
	int pym_num = 0;
	int gdc_num = 0;
	int stitch_num = 0;
	uint32_t feedingSize;
	uint64_t lastTime = 0;
	uint64_t curTime = 0;
	AVFormatContext* avContext = NULL;
	AVPacket avpacket = { 0 };
	int videoIndex;
	uint8_t* seqHeader = NULL;
	int seqHeaderSize = 0;
	int firstPacket = 0;
	ExternalStreamBuffer* exBs = NULL;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	char* inputFileName = ctx->inputFileName;
	char* outputFileName = ctx->outputFileName;

	ASSERT_NE(context, nullptr);
	ASSERT_NE(inputFileName, nullptr);
	ASSERT_NE(outputFileName, nullptr);

	outFile = fopen(outputFileName, "wb");
	ASSERT_NE(outFile, nullptr);

	if (ctx->outputFileName_1 && strlen(ctx->outputFileName_1) != 0) {
		char* outputFileName_1 = ctx->outputFileName_1;
		ASSERT_NE(outputFileName_1, nullptr);
		outFile_1 = fopen(outputFileName_1, "wb");
		ASSERT_NE(outFile_1, nullptr);
	}
	if (ctx->outputFileName_2 && strlen(ctx->outputFileName_2) != 0) {
		char* outputFileName_2 = ctx->outputFileName_2;
		ASSERT_NE(outputFileName_2, nullptr);
		outFile_2 = fopen(outputFileName_2, "wb");
		ASSERT_NE(outFile_2, nullptr);
	}

	if (context->video_dec_params.feed_mode ==
		MC_FEEDING_MODE_FRAME_SIZE) {
		EXPECT_GE(avformat_open_input(&avContext, inputFileName, 0, 0), (int32_t)0);
		EXPECT_GE(avformat_find_stream_info(avContext, 0), (int32_t)0);
		videoIndex = av_find_best_stream(avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
		EXPECT_GE(videoIndex, (int32_t)0);
		av_init_packet(&avpacket);
	}
	else {
		inFile = fopen(inputFileName, "rb");
		ASSERT_NE(inFile, nullptr);
		feedingSize = ctx->feedingSize;
		if (feedingSize == 0) {
			uint32_t KB = 1024;
			int32_t probability10;

			srand((uint32_t)time(NULL));
			feedingSize = rand() % MAX_FEEDING_SIZE;
			probability10 = (feedingSize % 100) < 10;
			if (feedingSize < KB) {
				if (probability10 == FALSE)
					feedingSize *= 100;
			}
		}
		test_debug(TAG, "Feeding size = %d", feedingSize);
	}

	EXPECT_EQ(hb_mem_module_open(), 0);

	uint64_t init_time = osal_gettime();
	test_debug(TAG, "Step %d initialize (pid=%d, tid=%ld) (outFile=%s, FileFd=%p)",
			step++, getpid(), gettid(), outputFileName, outFile);
	ASSERT_EQ(hb_mm_mc_initialize(context), (int32_t)0);
	int fd_ion = 0;
	if (context->video_dec_params.external_bitstream_buf) {
		hb_mem_common_buf_t com_buf = {0, };
		int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_DMA;
		EXPECT_EQ(hb_mem_alloc_com_buf(context->video_dec_params.bitstream_buf_count * sizeof(ExternalStreamBuffer), hbmem_flags, &com_buf),0);
		exBs = (ExternalStreamBuffer*)com_buf.virt_addr;
		fd_ion = com_buf.fd;
		ASSERT_NE(exBs, nullptr);

		for (Uint32 i = 0; i < context->video_dec_params.bitstream_buf_count; i++) {
			exBs[i].buf.size = context->video_dec_params.bitstream_buf_size;
			EXPECT_EQ(allocate_ion_mem(&exBs[i].buf), 0);
			exBs[i].valid = 1;
			exBs[i].src_idx = i;
		}
	}

	media_codec_callback_t callback;
	callback.on_vlc_buffer_message = on_vlc_buffer_message;
	if (ctx->vlc_buf_size > 0) {
		ret = hb_mm_mc_set_vlc_buffer_listener(context, &callback, ctx);
		ASSERT_EQ(ret, (int32_t)0);
	}

	int loop_times = 0;
	while (loop_times <= ctx->testLoop) {
		//get current time
		lastTime = osal_gettime();
		float tmp_lastTime_dur[g_mc_thread_num] = {0};
		float tmp_lastTime_start[g_mc_thread_num] = {0};
		float tmp_lastTime_end[g_mc_thread_num] = {0};
		int tmp_starttime[g_mc_thread_num] = {0};
		int input_num[g_mc_thread_num] = {0};
		float durTime [g_mc_thread_num] = {0};
		int tmp_input_num[g_mc_thread_num] = {0};
		loop_times++;
		if (ctx->testLoop) {
			if (avContext) {
				avformat_close_input(&avContext);
				EXPECT_GE(avformat_open_input(&avContext, inputFileName, 0, 0), (int32_t)0);
				EXPECT_GE(avformat_find_stream_info(avContext, 0), (int32_t)0);
				videoIndex = av_find_best_stream(avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
				EXPECT_GE(videoIndex, (int32_t)0);
				av_init_packet(&avpacket);
			}
			if (!(context->video_dec_params.feed_mode == MC_FEEDING_MODE_FRAME_SIZE)) {
				fseek(inFile, 0, SEEK_SET);
			}
			if (seqHeader) {
				free(seqHeader);
				seqHeader = NULL;
			}

			eos = 0;
			lastFrame = 0;
		}
		test_debug(TAG, "Step %d configure (pid=%d, tid=%ld)", step++, getpid(), gettid());
		EXPECT_EQ(hb_mm_mc_configure(context), (int32_t)0);

		test_debug(TAG, "Step %d start (pid=%d, tid=%ld)", step++, getpid(), gettid());
		mc_av_codec_startup_params_t startup_params;
		memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
		EXPECT_EQ(hb_mm_mc_start(context, &startup_params), (int32_t)0);
	
		if (ctx->flush_flag) {
			EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
		}
		media_codec_buffer_t inputBuffer;
		int loop = 0;
		do {
			if (!eos) {
				input_num[ctx->pipeid] ++;
				if (loop && context->video_dec_params.feed_mode ==
					MC_FEEDING_MODE_FRAME_SIZE) {
					if (avContext)
						avformat_close_input(&avContext);
					avContext = NULL;
					avpacket = { 0 };
					firstPacket = 0;
					EXPECT_GE(avformat_open_input(&avContext, inputFileName, 0, 0), (int32_t)0);
					EXPECT_GE(avformat_find_stream_info(avContext, 0), (int32_t)0);
					videoIndex = av_find_best_stream(avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
					EXPECT_GE(videoIndex, (int32_t)0);
					av_init_packet(&avpacket);
				}
				test_debug(TAG, "Step %d dequeue input (pid=%d, tid=%ld)", step++, getpid(), gettid());
				// process input buffers
				tmp_lastTime_start[ctx->pipeid] = osal_gettime_nsec();
				memset(&inputBuffer, 0, sizeof(media_codec_buffer_t));
				ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 5000);
				static bool start_time_flag = true;
				if (g_mc_test_start_time == 1 && start_time_flag == true) {
					int tmp_time = 100;
					start_time_flag = false;
					tmp_starttime[ctx->pipeid] = osal_gettime();
                    tmp_time = tmp_starttime[ctx->pipeid] - init_time;
					test_debug(TAG, "tmp_time: %d", tmp_time);
                    EXPECT_LE(tmp_time, 20);
				}
				//EXPECT_EQ(ret, (int32_t)0);
				if (!ret) {
					test_debug(TAG, "input buffer viraddr %p phy addr %lu, size = %d",
							inputBuffer.vstream_buf.vir_ptr, inputBuffer.vstream_buf.phy_ptr,
							inputBuffer.vstream_buf.size);
					test_debug(TAG, "Step %d feed input (pid=%d, tid=%ld)", step++, getpid(), gettid());
					if (context->video_dec_params.feed_mode ==
						MC_FEEDING_MODE_FRAME_SIZE) {

						if (!avpacket.size) {
							error = av_read_frame(avContext, &avpacket);
						}
						if (ctx->stabilityTest) {
							if (avpacket.size == 0) {
								curTime = osal_gettime();
								tmp_lastTime_end[ctx->pipeid] = osal_gettime_nsec();
								tmp_lastTime_dur[ctx->pipeid] = tmp_lastTime_dur[ctx->pipeid] + tmp_lastTime_end[ctx->pipeid] - tmp_lastTime_start[ctx->pipeid];
								if ((curTime - lastTime) / 1000 >= (uint32_t)ctx->duration) {
									test_debug(TAG, "Time up(%d) (pid=%d, tid=%ld)",
										ctx->duration, getpid(), gettid());
									inputBuffer.vstream_buf.stream_end = TRUE;
									inputBuffer.vstream_buf.size = 0;
									error = 0;
									break;
								} else {
									test_debug(TAG, "There is no more input data!");
									if (avContext)
										avformat_close_input(&avContext);
									avContext = NULL;
									avpacket = { 0 };
									firstPacket = 0;
									EXPECT_GE(avformat_open_input(&avContext, inputFileName, 0, 0), (int32_t)0);
									EXPECT_GE(avformat_find_stream_info(avContext, 0), (int32_t)0);
									videoIndex = av_find_best_stream(avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
									EXPECT_GE(videoIndex, (int32_t)0);
									av_init_packet(&avpacket);
									error = av_read_frame(avContext, &avpacket);		
								}
								tmp_lastTime_start[ctx->pipeid] = osal_gettime_nsec();
							}
						}
						
						test_debug(TAG, "avpacket.size:%d", avpacket.size);
						if (error < 0) {
							if (avContext != NULL && (error == AVERROR_EOF || avContext->pb->eof_reached == TRUE)) {
							 	if (!loop)
							 		eos = 1;
							}
							else {
								test_err(TAG, "Failed to av_read_frame error(0x%08x)",
									error);
								eos = 1;
							}
							if (eos) {
								inputBuffer.vstream_buf.stream_end = TRUE;
								inputBuffer.vstream_buf.size = 0;
								error = 0;
							}
						}
						else {
							loop = 0;
							seqHeaderSize = 0;
							if (firstPacket) {
								AVCodecParameters* codec;
								int retSize = 0;
								codec = avContext->streams[videoIndex]->codecpar;
								seqHeader = (uint8_t*)malloc(codec->extradata_size + 1024);
								if (seqHeader == NULL) {
									test_debug(TAG, "Failed to mallock seqHeader",
										TAG);
									error = eos = 1;
									break;
								}
								memset((void*)seqHeader, 0x00, codec->extradata_size + 1024);

								seqHeaderSize = build_dec_seq_header(seqHeader,
									context->codec_id,
									avContext->streams[videoIndex], &retSize);
								if (seqHeaderSize < 0) {
									test_debug(TAG, "Failed to build seqHeader",
										TAG);
									error = eos = 1;
									break;
								}

								firstPacket = 0;
							}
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
								if ((avpacket.size <= (int)exBs[k].buf.size)
									&& (seqHeaderSize <= (int)exBs[k].buf.size)) {
									int bufSize = 0;
									if (seqHeaderSize) {
										memcpy((char*)exBs[k].buf.virt_addr,
											seqHeader, seqHeaderSize);
										bufSize = seqHeaderSize;
									}
									else {
										memcpy((char*)exBs[k].buf.virt_addr,
											avpacket.data, avpacket.size);
										bufSize = avpacket.size;
										av_packet_unref(&avpacket);
										avpacket.size = 0;
									}
									inputBuffer.vstream_buf.size = bufSize;

									inputBuffer.vstream_buf.fd = exBs[k].buf.fd;
									inputBuffer.vstream_buf.phy_ptr =
										exBs[k].buf.phys_addr;
									inputBuffer.vstream_buf.vir_ptr =
										(hb_u8*)exBs[k].buf.virt_addr;
								}
								else {
									test_err(TAG, "The external stream buffer is too small!");
									error = eos = 1;
									break;
								}
							}
							else {
								if ((avpacket.size <= (int)inputBuffer.vstream_buf.size)
									&& (seqHeaderSize <= (int)inputBuffer.vstream_buf.size)) {
									int bufSize = 0;
									if (seqHeaderSize) {
										memcpy((char*)inputBuffer.vstream_buf.vir_ptr,
											seqHeader, seqHeaderSize);
										bufSize = seqHeaderSize;
									}
									else {
										memcpy((char*)inputBuffer.vstream_buf.vir_ptr,
											avpacket.data, avpacket.size);
										bufSize = avpacket.size;
										av_packet_unref(&avpacket);
										avpacket.size = 0;
									}
									inputBuffer.vstream_buf.size = bufSize;
								}
								else {
									test_err(TAG, "The stream buffer is too small!");
									error = eos = 1;
									break;
								}
							}
							if (seqHeader) {
								free(seqHeader);
								seqHeader = NULL;
							}
						}
					}
					else {
						uint32_t size = (inputBuffer.vstream_buf.size < feedingSize) ?
							inputBuffer.vstream_buf.size : feedingSize;
						char* pointer = NULL;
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
							pointer = (char*)exBs[k].buf.virt_addr;
							inputBuffer.vstream_buf.fd = exBs[k].buf.fd;
							inputBuffer.vstream_buf.phy_ptr =
								exBs[k].buf.phys_addr;
							inputBuffer.vstream_buf.vir_ptr =
								(hb_u8*)exBs[k].buf.virt_addr;
						}
						else {
							pointer = (char*)inputBuffer.vstream_buf.vir_ptr;
						}
						ret = fread(pointer, 1, size, inFile);
						if (!ret && ctx->stabilityTest) {
							test_debug(TAG, "Rewind stream (pid=%d, tid=%ld)",
									getpid(), gettid());
							if (fseek(inFile, 0, SEEK_SET)) {
								test_debug(TAG, "Failed to rewind input file (pid=%d, tid=%ld)",
									getpid(), gettid());
							}
							else {
								ret = fread(pointer, 1, size, inFile);
								if (ret <= 0) {
									test_debug(TAG, "Failed to read input file (pid=%d, tid=%ld)",
										getpid(), gettid());
								}
							}
						}
						inputBuffer.vstream_buf.size = ret > 0 ? ret : 0;
						if (ret <= 0) {
							test_info(TAG, "There is no more input data!");
							inputBuffer.vstream_buf.stream_end = TRUE;
							inputBuffer.vstream_buf.size = 0;
							eos = 1;
						}
						if (ctx->stabilityTest) {
							curTime = osal_gettime();
							if ((curTime - lastTime) / 1000 >= (uint32_t)ctx->duration) {
								test_debug(TAG, "Time up(%d) (pid=%d, tid=%ld)",
									ctx->duration, getpid(), gettid());
								eos = 1;
								inputBuffer.vstream_buf.stream_end = TRUE;
							}
						}
					}
					if (ctx->sleep_flag) {
						test_info(TAG, "before queue_input_buffer, sleep %d s", ctx->sleep_flag);
						sleep(ctx->sleep_flag);
					}

					test_debug(TAG, "Step %d queue input (pid=%d, tid=%ld)", step++, getpid(), gettid());
					ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
					EXPECT_EQ(ret, (int32_t)0);
				}
				else {
					char info[256];
					hb_mm_strerror(ret, info, 256);
					test_warn(TAG, "dequeue input buffer fail.(%s)", info);
				}
			}
			
			if (!lastFrame) {
				test_debug(TAG, "Step %d dequeue output (pid=%d, tid=%ld)", step++, getpid(), gettid());
				// process output buffers
				media_codec_buffer_t outputBuffer;
				media_codec_output_buffer_info_t info;
				memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
				memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
				ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, 100);

				if (!ret && outFile) {
					check_video_frame_buffer_info(&outputBuffer, &info, 1);
					test_debug(TAG, "output bufferviraddr %p phy addr %lu, size = %u, outFile = %p",
							outputBuffer.vframe_buf.vir_ptr[0], outputBuffer.vframe_buf.phy_ptr[0],
							outputBuffer.vframe_buf.size, outFile);

					test_debug(TAG, "Step %d write output file (pid=%d, tid=%ld)", step++, getpid(), gettid());
					if ((!ctx->stabilityTest) && (!ctx->testLoop)) {
						if (info.video_frame_info.sequence_no == 0) {
							fwrite(outputBuffer.vframe_buf.vir_ptr[0], outputBuffer.vframe_buf.size, 1, outFile);
						}
						else if (info.video_frame_info.sequence_no == 1) {
							fwrite(outputBuffer.vframe_buf.vir_ptr[0], outputBuffer.vframe_buf.size, 1, outFile_1);
						}
						else if (info.video_frame_info.sequence_no == 2) {
							fwrite(outputBuffer.vframe_buf.vir_ptr[0], outputBuffer.vframe_buf.size, 1, outFile_2);
						}
					}
					if (ctx->pymTest > 0 && outputBuffer.vframe_buf.size != 0) {
						test_debug(TAG, "Send to pym.");
						int ret;

						int y_size = 3840*2160;
						pym_buffer_v3_t output_buf;
						int pid = getpid();
						memset(&output_buf, 0, sizeof(pym_buffer_v3_t));

						test_debug(TAG, "fillback pym buffer viraddr %p phy addr %lu, y_size = %d, pipeid = %d",
						 outputBuffer.vframe_buf.vir_ptr[0], outputBuffer.vframe_buf.phy_ptr[0],y_size, ctx->pipeid);
						
						if(ctx->pymTest == 1)
						{
							(void)fillback_pym(ctx->pipeid, reinterpret_cast<char*>(outputBuffer.vframe_buf.vir_ptr[0]), reinterpret_cast<char*>(outputBuffer.vframe_buf.vir_ptr[0]) + y_size, &output_buf);
						}
						test_debug(TAG, "output frame id %d", output_buf.pym_img_info.frame_id);
						dump_pym_v3(output_buf, pym_num, pid);
						pym_num = pym_num + 1;
						ret = hb_vio_free_pymbuf(ctx->pipeid, HB_VIO_PYM_DATA_V3, &output_buf);
						EXPECT_EQ(ret, (int32_t)0);
					}
					if (ctx->gdcTest > 0 && outputBuffer.vframe_buf.size != 0) {
						test_debug(TAG, "Send to gdc.");
    					hb_vio_buffer_t dst_buf;
						int pid = getpid();
						
						int y_size = 3840*2160;
						memset(&dst_buf, 0, sizeof(hb_vio_buffer_t));
						(void)fillback_gdc(ctx->pipeid, reinterpret_cast<char*>(outputBuffer.vframe_buf.vir_ptr[0]), reinterpret_cast<char*>(outputBuffer.vframe_buf.vir_ptr[0]) + y_size, 0, &dst_buf);
						test_debug(TAG, "output frame id %d", dst_buf.img_info.frame_id);
						ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_buf.img_addr.addr[0], dst_buf.img_info.size[0]);
						EXPECT_EQ(ret, (int32_t)0);
						dump_vio_buf(HB_VIO_GDC_DATA, pid, &dst_buf);
						gdc_num ++;
						ret = hb_vio_free_gdcbuf(ctx->pipeid, &dst_buf);
						EXPECT_EQ(ret, (int32_t)0);
					}
					if (ctx->stitchTest > 0 && outputBuffer.vframe_buf.size != 0) {
						frame_t dst_frame = {0};
						frame_t src_frame[4] = {0};
						static hb_mem_graphic_buf_t src_buf[4];
						static stitch_resource_t stitch_resource;
						int pid = getpid();
						char filename[64] = { 0 };
						memset(src_frame, 0, 4 * sizeof(frame_t));
						hb_mem_module_open();
						static int read_flag = 0;

						if (read_flag == 0) {
							for (int i = 0; i < 4; i++) {
								alloc_graphic_buffer(&src_buf[i], 3840, 2160, 1, MEM_PIX_FMT_NV12);
								read_yuv420_file("fb_2160p_0.yuv", (char *)src_buf[i].virt_addr[0], (char *)src_buf[i].virt_addr[1], src_buf[i].size[0]);
							}
							memset(&stitch_resource, 0, sizeof(stitch_resource_t));
							stitch_cfg_parser("stitch_roi_cfg_2160p.json", &stitch_resource);
							read_flag = 1;
						}
						
						for (int i = 0; i < 4; i++) {
							hb_mem_flush_buf_with_vaddr((uint64_t)src_buf[i].virt_addr[0], src_buf[i].size[0]);
							hb_mem_flush_buf_with_vaddr((uint64_t)src_buf[i].virt_addr[1], src_buf[i].size[1]);
							src_frame[i].pic_id = 0;
							src_frame[i].virt_y_addr = (char *)src_buf[i].virt_addr[0];
							src_frame[i].virt_uv_addr = (char *)src_buf[i].virt_addr[1];
						}
						
						lut_table_t lut_table = {0};
						init_lut_buf(stitch_resource, &lut_table);
						stitch_num ++;

						memset(&dst_frame, 0, sizeof(frame_t));
						fb_stitch_4_pic_internal_buf(stitch_resource, &lut_table, src_frame, &dst_frame);
						sprintf(filename, "pid%d_dst_cnt%d_%d_%d.yuv", pid, stitch_num, stitch_resource.out_w, stitch_resource.out_h);
						dumpToFile2plane(filename, (char *)(dst_frame.virt_y_addr),
									(char *)(dst_frame.virt_uv_addr), dst_frame.y_size,
									dst_frame.uv_size); 
						hb_videostitch_releaseframe(&dst_frame);

						free_lut_buf(stitch_resource, &lut_table);
						hb_mem_module_close();
					}
					test_debug(TAG, "Step %d queue output (pid=%d, tid=%ld)", step++, getpid(), gettid());
					//get_userdata
					static int get_userdata_c = 1;
					if (ctx->enable_get_userdata && !get_userdata_c) {
						get_userdata_c++;
						mc_user_data_buffer_t userdata = { 0 };
						ret = hb_mm_mc_get_user_data(context, &userdata, 0);
						test_info(TAG, "ret:%d", ret);
						if (!ret) {
							test_info(TAG, "Get userdata %d:", userdata.size);
							for (uint32_t i = 0; i < userdata.size; i++) {
								if (i < 16) {
									test_info(TAG, "userdata[i]:%x", userdata.virt_addr[i]);
								}
								else {
									test_info(TAG, "userdata[i]:%c", userdata.virt_addr[i]);
								}
							}
							ret = hb_mm_mc_release_user_data(context, &userdata);
						}
					}
					else {
						get_userdata_c = 0;
					}
					ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
					EXPECT_EQ(ret, (int32_t)0);
					if (outputBuffer.vframe_buf.frame_end) {
						test_debug(TAG, "There is no more output data!");
						lastFrame = 1;
						break;
					}
					if (ret)
						break;
				}
				else {
					char info[256];
					hb_mm_strerror(ret, info, 256);
					test_info(TAG, "dequeue output buffer fail.(%s)", info);
					if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
						|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
						break;
					}
					if (ctx->stabilityTest && eos == 1) {
						break;
					}
				}
			}
			tmp_lastTime_end[ctx->pipeid] = osal_gettime_nsec();
			tmp_lastTime_dur[ctx->pipeid] = tmp_lastTime_dur[ctx->pipeid] + tmp_lastTime_end[ctx->pipeid] - tmp_lastTime_start[ctx->pipeid];
			if (ctx->performance && tmp_lastTime_dur[ctx->pipeid] > 1000000) {
				durTime[ctx->pipeid] = float(tmp_lastTime_dur[ctx->pipeid]) / 1000000.0;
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

		if (ctx->testLoop)
			sleep(1);
		
		if (ctx->flush_flag) {
			EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
		}
		EXPECT_EQ(hb_mm_mc_stop(context), (int32_t)0);
	}
	EXPECT_EQ(hb_mm_mc_release(context), (int32_t)0);
	test_info(TAG, "tid %lu run done!", pthread_self());
	
	if (context->video_dec_params.feed_mode == MC_FEEDING_MODE_FRAME_SIZE) {
		if (avContext)
			avformat_close_input(&avContext);
		if (seqHeader) {
			free(seqHeader);
			seqHeader = NULL;
		}
	}
	else {
		if (inFile) {
			fclose(inFile);
		}
	}

	if (context->video_dec_params.external_bitstream_buf) {
		if (exBs) {
			for (Uint32 i = 0; i < context->video_dec_params.bitstream_buf_count; i++) {
				EXPECT_EQ(release_ion_mem(&exBs[i].buf), 0);
			}
			free_ion_mem(fd_ion);
		}
	}

	if (outFile)
		fclose(outFile);
	if (outFile_1)
		fclose(outFile_1);
	if (outFile_2)
		fclose(outFile_2);
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, outputFileName), 1);
	}
	EXPECT_EQ(hb_mem_module_close(), 0);
}

static void on_encoder_input_buffer_available(hb_ptr userdata, media_codec_buffer_t* inputBuffer) {
	AsyncMediaCtx* asyncCtx = (AsyncMediaCtx*)userdata;
	int step = 0;
	hb_s32 ret = 0;
	int noMoreInput = 0;
	uint64_t curTime = 0;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	ASSERT_NE(asyncCtx->inFile, nullptr);
	ASSERT_NE(inputBuffer, nullptr);

	if (asyncCtx->targetFps <= 0) {
		asyncCtx->targetFps = 60;
	}

	test_debug(TAG, "input buffer viraddr %p phy addr %lu, size = %d",
			inputBuffer->vframe_buf.vir_ptr[0], inputBuffer->vframe_buf.phy_ptr[0],
			inputBuffer->vframe_buf.size);

	if (!noMoreInput) {
		test_debug(TAG, "Step %d read input file (pid=%d, tid=%ld)",
				step++, getpid(), gettid());
		if (asyncCtx->pfTest) {
			curTime = osal_gettime();
			if ((curTime - asyncCtx->startTime) / 1000 < (uint32_t)asyncCtx->duration) {
				ret = fread(inputBuffer->vframe_buf.vir_ptr[0], 1,
					inputBuffer->vframe_buf.size, asyncCtx->inFile);
				if (ret <= 0) {
					if (fseek(asyncCtx->inFile, 0, SEEK_SET)) {
						test_debug(TAG, "Failed to rewind input file (pid=%d, tid=%ld)",
							getpid(), gettid());
					}
					else {
						ret = fread(inputBuffer->vframe_buf.vir_ptr[0], 1,
							inputBuffer->vframe_buf.size, asyncCtx->inFile);
						if (ret <= 0) {
							test_debug(TAG, "Failed to read input file (pid=%d, tid=%ld)",
								getpid(), gettid());
						}
					}
				}
			}
		}
		else {
			ret = fread(inputBuffer->vframe_buf.vir_ptr[0], 1, inputBuffer->vframe_buf.size, asyncCtx->inFile);
		}
		if (!ret) {
			test_debug(TAG, "There is no more input data!");
			inputBuffer->vframe_buf.frame_end = TRUE;
			noMoreInput = 1;
		}
	}
	else {
		test_debug(TAG, "Don't call me again!!!(%s)", __FUNCTION__);
		inputBuffer->vframe_buf.frame_end = TRUE;
		inputBuffer->vframe_buf.size = 0;
	}
}
static void on_encoder_output_buffer_available(hb_ptr userdata, media_codec_buffer_t* outputBuffer,
	media_codec_output_buffer_info_t* extraInfo) {
	AsyncMediaCtx* asyncCtx = (AsyncMediaCtx*)userdata;
	int step = 0;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	ASSERT_NE(asyncCtx->outFile, nullptr);
	ASSERT_NE(outputBuffer, nullptr);
	ASSERT_NE(extraInfo, nullptr);

	mc_h264_h265_output_stream_info_t info = extraInfo->video_stream_info;

	test_debug(TAG, "output bufferviraddr %p phy addr %lu, size = %u, outFile = %p, info=%p",
			outputBuffer->vstream_buf.vir_ptr, outputBuffer->vstream_buf.phy_ptr,
			outputBuffer->vstream_buf.size, asyncCtx->outFile, &info);
	test_debug(TAG, "Step %d write output file (pid=%d, tid=%ld)",
			step++, getpid(), gettid());

	if (!asyncCtx->pfTest)
		fwrite(outputBuffer->vstream_buf.vir_ptr, outputBuffer->vstream_buf.size, 1, asyncCtx->outFile);

	if (outputBuffer->vstream_buf.stream_end) {
		test_debug(TAG, "There is no more output data!");
		asyncCtx->lastStream = 1;
	}
}
static void do_async_encoding(void* arg) {
	FILE* outFile, * inFile;
	char* md5_value = g_mc_md5;
	int step = 0;
	AsyncMediaCtx asyncCtx;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	char* inputFileName = ctx->inputFileName;
	char* outputFileName = ctx->outputFileName;
	ASSERT_NE(context, nullptr);
	ASSERT_NE(inputFileName, nullptr);
	ASSERT_NE(outputFileName, nullptr);

	test_debug(TAG, "InputFileName = %s", inputFileName);
	test_debug(TAG, "OutputFileName = %s", outputFileName);
	inFile = fopen(inputFileName, "rb");
	ASSERT_NE(inFile, nullptr);
	outFile = fopen(outputFileName, "wb");
	ASSERT_NE(outFile, nullptr);

	memset(&asyncCtx, 0x00, sizeof(AsyncMediaCtx));
	asyncCtx.ctx = context;
	asyncCtx.inFile = inFile;
	asyncCtx.outFile = outFile;
	asyncCtx.lastStream = 0;
	asyncCtx.pfTest = ctx->pfTest;
	asyncCtx.targetFps = ctx->targetFps;
	asyncCtx.duration = ctx->duration;
	//get current time
	asyncCtx.startTime = osal_gettime();

	test_debug(TAG, "Step %d initialize (pid=%d, tid=%ld) (outFile=%s, FileFd=%p)",
			step++, getpid(), gettid(), outputFileName, outFile);
	ASSERT_EQ(hb_mm_mc_initialize(context), (int32_t)0);
	set_message(ctx);

	test_debug(TAG, "Step %d register listener (pid=%d, tid=%ld)",
			step++, getpid(), gettid());
	media_codec_callback_t callback;
	callback.on_input_buffer_available = on_encoder_input_buffer_available;
	callback.on_output_buffer_available = on_encoder_output_buffer_available;
	callback.on_media_codec_message = on_encoder_media_codec_message;
	EXPECT_EQ(hb_mm_mc_set_callback(context, &callback, &asyncCtx), (int32_t)0);

	test_debug(TAG, "Step %d configure (pid=%d, tid=%ld)",
			step++, getpid(), gettid());
	EXPECT_EQ(hb_mm_mc_configure(context), (int32_t)0);

	test_debug(TAG, "Step %d start (pid=%d, tid=%ld)",
			step++, getpid(), gettid());
	mc_av_codec_startup_params_t startup_params;
	startup_params.video_enc_startup_params.receive_frame_number = 0;
	EXPECT_EQ(hb_mm_mc_start(context, &startup_params), (int32_t)0);
	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}

	/* coverity[+top_of_loop] */  // 屏蔽Top of the loop警告
	while (!asyncCtx.lastStream) {
		sleep(1);
	}
	
	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}
	EXPECT_EQ(hb_mm_mc_stop(context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(context), (int32_t)0);

	if (inFile)
		fclose(inFile);
	if (outFile)
		fclose(outFile);
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, outputFileName), 1);
	}
}

static void on_decocder_input_buffer_available(hb_ptr userdata, media_codec_buffer_t* inputBuffer) {
	AsyncMediaCtx* asyncCtx = (AsyncMediaCtx*)userdata;
	int step = 0, noMoreInput = 0, error = 0;
	uint8_t* seqHeader = NULL;
	int seqHeaderSize = 0;
	uint64_t curTime = 0;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	ASSERT_NE(asyncCtx->avContext, nullptr);
	ASSERT_NE(asyncCtx->avpacket, nullptr);
	ASSERT_NE(inputBuffer, nullptr);

	test_debug(TAG, "input buffer viraddr %p phy addr %lu, size = %d",
			inputBuffer->vstream_buf.vir_ptr, inputBuffer->vstream_buf.phy_ptr,
			inputBuffer->vstream_buf.size);

	int loop = 0;
	if (!noMoreInput) {
		// if (loop) {
		// 	if (asyncCtx->avContext)
		// 		avformat_close_input(&asyncCtx->avContext);
		// 	asyncCtx->avContext = NULL;
		// 	asyncCtx->avpacket = { 0 };
		// 	ASSERT_GE(avformat_open_input(&asyncCtx->avContext, asyncCtx->inputFileName, 0, 0), (int32_t)0);
		// 	ASSERT_GE(avformat_find_stream_info(asyncCtx->avContext, 0), (int32_t)0);
		// 	asyncCtx->videoIndex = av_find_best_stream(asyncCtx->avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
		// 	ASSERT_GE(asyncCtx->videoIndex, (int32_t)0);
		// 	av_init_packet(asyncCtx->avpacket);
		// 	asyncCtx->firstPacket = 1;
		// 	asyncCtx->lastStream = 0;
		// }
		test_debug(TAG, "Step %d read input file (pid=%d, tid=%ld)", step++, getpid(), gettid());
		if (!asyncCtx->avpacket->size) {
			error = av_read_frame(asyncCtx->avContext, asyncCtx->avpacket);
		}
		if (error < 0) {
			if (error == AVERROR_EOF || asyncCtx->avContext->pb->eof_reached == TRUE) {
				if (asyncCtx->pfTest) {
					curTime = osal_gettime();
					if ((curTime - asyncCtx->startTime) / 1000 >= (uint32_t)asyncCtx->duration) {
						test_debug(TAG, "Time up(%d) (pid=%d, tid=%ld)", asyncCtx->duration, getpid(), gettid());
					}
					else {
						loop = 1;
						inputBuffer->vstream_buf.stream_end = FALSE;
						inputBuffer->vstream_buf.size = 0;
					}
				}
				if (!loop) {
					test_debug(TAG, "There is no more input data!");
					noMoreInput = 1;
				}
			}
			else {
				test_debug(TAG, "Failed to av_read_frame error(0x%08x)", error);
				noMoreInput = 1;
			}
			if (noMoreInput)
			{
				inputBuffer->vstream_buf.stream_end = TRUE;
				inputBuffer->vstream_buf.size = 0;
			}

		}
		else {
			loop = 0;
			seqHeaderSize = 0;
			if (asyncCtx->firstPacket) {
				AVCodecParameters* codec;
				int retSize = 0;
				codec = asyncCtx->avContext->streams[asyncCtx->videoIndex]->codecpar;
				seqHeader = (uint8_t*)malloc(codec->extradata_size + 1024);
				if (seqHeader == NULL) {
					test_err(TAG, "Failed to mallock seqHeader");
					noMoreInput = 1;
					inputBuffer->vstream_buf.stream_end = TRUE;
					inputBuffer->vstream_buf.size = 0;
					return;
				}
				memset((void*)seqHeader, 0x00, codec->extradata_size + 1024);

				seqHeaderSize = build_dec_seq_header(seqHeader,
					asyncCtx->ctx->codec_id,
					asyncCtx->avContext->streams[asyncCtx->videoIndex], &retSize);
				if (seqHeaderSize < 0) {
					test_err(TAG, "Failed to build seqHeader",
						TAG);
					noMoreInput = 1;
					inputBuffer->vstream_buf.stream_end = TRUE;
					inputBuffer->vstream_buf.size = 0;
					if (seqHeader) {
						free(seqHeader);
						seqHeader = NULL;
					}
					return;
				}

				asyncCtx->firstPacket = 0;
			}
			if ((asyncCtx->avpacket->size <= (int)inputBuffer->vstream_buf.size)
				&& (seqHeaderSize <= (int)inputBuffer->vstream_buf.size)) {
				int bufSize = 0;
				if (seqHeaderSize) {
					memcpy((char*)inputBuffer->vstream_buf.vir_ptr,
						seqHeader, seqHeaderSize);
					bufSize = seqHeaderSize;
				}
				else {
					memcpy((char*)inputBuffer->vstream_buf.vir_ptr,
						asyncCtx->avpacket->data, asyncCtx->avpacket->size);
					bufSize = asyncCtx->avpacket->size;
					av_packet_unref(asyncCtx->avpacket);
					asyncCtx->avpacket->size = 0;
				}
				inputBuffer->vstream_buf.size = bufSize;
			}
			else {
				test_warn(TAG, "The stream buffer is too small!");
				noMoreInput = 1;
			}
			if (seqHeader) {
				free(seqHeader);
				seqHeader = NULL;
			}
		}

		if (noMoreInput) {
			test_info(TAG, "There is no more input data!");
			inputBuffer->vstream_buf.stream_end = TRUE;
			inputBuffer->vstream_buf.size = 0;
		}
	}
	else {
		test_debug(TAG, "Don't call me again!!!(%s)", __FUNCTION__);
		inputBuffer->vstream_buf.stream_end = TRUE;
		inputBuffer->vstream_buf.size = 0;
	}
}

static void on_decocder_output_buffer_available(hb_ptr userdata, media_codec_buffer_t* outputBuffer, media_codec_output_buffer_info_t* extraInfo) {
	AsyncMediaCtx* asyncCtx = (AsyncMediaCtx*)userdata;
	int step = 0;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	ASSERT_NE(asyncCtx->outFile, nullptr);
	ASSERT_NE(outputBuffer, nullptr);
	ASSERT_NE(extraInfo, nullptr);

	mc_h264_h265_output_frame_info_t info = extraInfo->video_frame_info;

	test_debug(TAG, "output bufferviraddr %p phy addr %lu, size = %u, outFile = %p, info=%p",
			outputBuffer->vframe_buf.vir_ptr[0], outputBuffer->vframe_buf.phy_ptr[0],
			outputBuffer->vframe_buf.size, asyncCtx->outFile, &info);
	test_debug(TAG, "Step %d write output file (pid=%d, tid=%ld)",
			step++, getpid(), gettid());
	if (!asyncCtx->pfTest)
		fwrite(outputBuffer->vframe_buf.vir_ptr[0], outputBuffer->vframe_buf.size, 1, asyncCtx->outFile);

	if (outputBuffer->vframe_buf.frame_end) {
		test_debug(TAG, "There is no more output data!");
		asyncCtx->lastStream = 1;
	}
}

static void do_async_decoding(void* arg) {
	FILE* outFile;
	char* md5_value = g_mc_md5;
	int step = 0;
	AVFormatContext* avContext = NULL;
	AVPacket avpacket = { 0 };
	int videoIndex;
	AsyncMediaCtx asyncCtx;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	char* inputFileName = ctx->inputFileName;
	char* outputFileName = ctx->outputFileName;

	ASSERT_NE(context, nullptr);
	ASSERT_NE(inputFileName, nullptr);
	ASSERT_NE(outputFileName, nullptr);
	ASSERT_EQ(context->video_dec_params.feed_mode, MC_FEEDING_MODE_FRAME_SIZE);

	ASSERT_GE(avformat_open_input(&avContext, inputFileName, 0, 0), (int32_t)0);
	ASSERT_GE(avformat_find_stream_info(avContext, 0), (int32_t)0);
	videoIndex = av_find_best_stream(avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
	ASSERT_GE(videoIndex, (int32_t)0);
	av_init_packet(&avpacket);

	outFile = fopen(outputFileName, "wb");
	ASSERT_NE(outFile, nullptr);

	test_debug(TAG, "Step %d initialize (pid=%d, tid=%ld) (outFile=%s, FileFd=%p)",
			step++, getpid(), gettid(), outputFileName, outFile);
	ASSERT_EQ(hb_mm_mc_initialize(context), (int32_t)0);

	memset(&asyncCtx, 0x00, sizeof(AsyncMediaCtx));
	asyncCtx.ctx = context;
	asyncCtx.avContext = avContext;
	asyncCtx.avpacket = &avpacket;
	asyncCtx.videoIndex = videoIndex;
	asyncCtx.firstPacket = 1;
	asyncCtx.outFile = outFile;
	asyncCtx.inputFileName = inputFileName;
	asyncCtx.lastStream = 0;
	asyncCtx.pfTest = ctx->pfTest;
	asyncCtx.duration = ctx->duration;
	//get current time
	asyncCtx.startTime = osal_gettime();

	test_debug(TAG, "Step %d register listener (pid=%d, tid=%ld)",
			step++, getpid(), gettid());
	media_codec_callback_t callback;
	callback.on_input_buffer_available = on_decocder_input_buffer_available;
	callback.on_output_buffer_available = on_decocder_output_buffer_available;
	callback.on_media_codec_message = on_decocder_media_codec_message;
	EXPECT_EQ(hb_mm_mc_set_callback(context, &callback, &asyncCtx), (int32_t)0);

	test_debug(TAG, "Step %d configure (pid=%d, tid=%ld)", step++, getpid(), gettid());
	EXPECT_EQ(hb_mm_mc_configure(context), (int32_t)0);

	test_debug(TAG, "Step %d start (pid=%d, tid=%ld)", step++, getpid(), gettid());
	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	EXPECT_EQ(hb_mm_mc_start(context, &startup_params), (int32_t)0);
	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}

	while (!asyncCtx.lastStream) {
		sleep(1);
	}

	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}
	EXPECT_EQ(hb_mm_mc_stop(context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(context), (int32_t)0);

	avformat_close_input(&avContext);

	if (outFile)
		fclose(outFile);
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, outputFileName), 1);
	}
}

static void do_poll_encoding_select(void* arg) {
	hb_s32 ret = 0;
	int pollFd;
	FILE* outFile;
	char* md5_value = g_mc_md5;
	int lastStream = 0;
	int step = 0;
	fd_set readFds;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	char* outputFileName = ctx->outputFileName;
	ASSERT_NE(context, nullptr);
	ASSERT_NE(outputFileName, nullptr);

	outFile = fopen(outputFileName, "wb");
	ASSERT_NE(outFile, nullptr);

	EXPECT_EQ(hb_mm_mc_get_fd(context, &pollFd), 0);
	EXPECT_GT(pollFd, 0);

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
				while (status.cur_output_buf_cnt--) {
					memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
					memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
					ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, 1000);
					EXPECT_EQ(ret, (int32_t)0);
					test_debug(TAG, "output bufferviraddr %p phy addr %lu, size = %u, outFile = %p",
							outputBuffer.vstream_buf.vir_ptr, outputBuffer.vstream_buf.phy_ptr,
							outputBuffer.vstream_buf.size, outFile);
					if (!ret && outFile) {
						test_debug(TAG, "Step %d write output file (pid=%d, tid=%ld)",
								step++, getpid(), gettid());
						fwrite(outputBuffer.vstream_buf.vir_ptr, outputBuffer.vstream_buf.size, 1, outFile);

						test_debug(TAG, "Step %d queue output (pid=%d, tid=%ld)",
								step++, getpid(), gettid());
						ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
						EXPECT_EQ(ret, (int32_t)0);
						if (outputBuffer.vstream_buf.stream_end) {
							test_debug(TAG, "There is no more output data!");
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
					ASSERT_EQ(hb_mm_mc_get_status(context, &status), (int32_t)0);
				}
			}
		}
	} while (!lastStream && !ctx->abnormal);
	test_debug(TAG, "Quit thread %s.", __FUNCTION__);

	ASSERT_EQ(hb_mm_mc_close_fd(context, pollFd), 0);

	if (outFile)
		fclose(outFile);
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, outputFileName), 1);
	}
}
static void do_poll_encoding(void* arg) {
	pthread_t thread_id;
	void* retVal;
	hb_s32 ret = 0;
	ExternalFrameBuffer* exFb = NULL;
	FILE* inFile;
	int noMoreInput = 0;
	int step = 0;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	char* inputFileName = ctx->inputFileName;
	char* outputFileName = ctx->outputFileName;
	ASSERT_NE(context, nullptr);
	ASSERT_NE(inputFileName, nullptr);
	ASSERT_NE(outputFileName, nullptr);

	inFile = fopen(inputFileName, "rb");
	ASSERT_NE(inFile, nullptr);

	EXPECT_EQ(hb_mem_module_open(), 0);
	int32_t fd_ion = 0;
	if (context->video_enc_params.external_frame_buf) {
		hb_mem_common_buf_t com_buf = {0, };
		int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_DMA;
		EXPECT_EQ(hb_mem_alloc_com_buf(context->video_enc_params.frame_buf_count * sizeof(ExternalFrameBuffer), hbmem_flags, &com_buf),0);
		exFb = (ExternalFrameBuffer*)com_buf.virt_addr;
		fd_ion = com_buf.fd;
		ASSERT_NE(exFb, nullptr);

		for (Uint32 i = 0; i < context->video_enc_params.frame_buf_count; i++) {
			exFb[i].buf.size = context->video_enc_params.width
				* context->video_enc_params.height * 3 / 2; // only for yuv420;
			ASSERT_EQ(allocate_ion_mem(&exFb[i].buf), 0);
			exFb[i].valid = 1;
			exFb[i].src_idx = i;
		}
	}

	test_debug(TAG, "Step %d initialize (pid=%d, tid=%ld) (outFile=%s)",
			step++, getpid(), gettid(), outputFileName);
	ASSERT_EQ(hb_mm_mc_initialize(context), (int32_t)0);
	set_message(ctx);

	test_debug(TAG, "Step %d configure (pid=%d, tid=%ld)",
			step++, getpid(), gettid());
	EXPECT_EQ(hb_mm_mc_configure(context), (int32_t)0);

	test_debug(TAG, "Step %d start (pid=%d, tid=%ld)",
			step++, getpid(), gettid());
	mc_av_codec_startup_params_t startup_params;
	startup_params.video_enc_startup_params.receive_frame_number = 0;
	EXPECT_EQ(hb_mm_mc_start(context, &startup_params), (int32_t)0);
	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}

	pthread_create(&thread_id, NULL, (void* (*)(void*))do_poll_encoding_select, ctx);

	do {
		test_debug(TAG, "Step %d dequeue input (pid=%d, tid=%ld)",
				step++, getpid(), gettid());
		// process input buffers
		media_codec_buffer_t inputBuffer;
		memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
		ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 7000);
		EXPECT_EQ(ret, (int32_t)0);
		test_debug(TAG, "input buffer viraddr %p phy addr %lu, size = %d",
				inputBuffer.vframe_buf.vir_ptr[0], inputBuffer.vframe_buf.phy_ptr[0],
				inputBuffer.vframe_buf.size);

		if (!ret) {
			test_debug(TAG, "Step %d read input file (pid=%d, tid=%ld)",
					step++, getpid(), gettid());
			if (!context->video_enc_params.external_frame_buf) {
				ret = fread(inputBuffer.vframe_buf.vir_ptr[0], 1, inputBuffer.vframe_buf.size, inFile);
			}
			else {
				// release input buffer and take it as the new input buffer
				Uint32 k = 0;
				for (; k < context->video_enc_params.frame_buf_count; k++) {
					if (exFb[k].valid &&
						exFb[k].src_idx == inputBuffer.vframe_buf.src_idx) {
						break;
					}
				}
				ASSERT_NE(k, context->video_enc_params.frame_buf_count);
				int size = context->video_enc_params.width
					* context->video_enc_params.height;
				ret = fread((void*)exFb[inputBuffer.vframe_buf.src_idx].buf.virt_addr,
					1, size * 3 / 2, inFile);
				test_debug(TAG, "read size %d %d %lu %p", size * 3 / 2,
						ret, exFb[inputBuffer.vframe_buf.src_idx].buf.virt_addr,
						inFile);
				inputBuffer.vframe_buf.vir_ptr[0] = (hb_u8*)
					exFb[inputBuffer.vframe_buf.src_idx].buf.virt_addr;
				inputBuffer.vframe_buf.vir_ptr[1] = (hb_u8*)
					exFb[inputBuffer.vframe_buf.src_idx].buf.virt_addr
					+ (size);
				inputBuffer.vframe_buf.vir_ptr[2] = (hb_u8*)
					exFb[inputBuffer.vframe_buf.src_idx].buf.virt_addr
					+ (size * 5 / 4);
				inputBuffer.vframe_buf.phy_ptr[0] =
					exFb[inputBuffer.vframe_buf.src_idx].buf.phys_addr;
				inputBuffer.vframe_buf.phy_ptr[1] =
					exFb[inputBuffer.vframe_buf.src_idx].buf.phys_addr
					+ (size);
				inputBuffer.vframe_buf.phy_ptr[2] =
					exFb[inputBuffer.vframe_buf.src_idx].buf.phys_addr
					+ (size * 5 / 4);
				inputBuffer.vframe_buf.size = exFb[inputBuffer.vframe_buf.src_idx].buf.size;
				inputBuffer.vframe_buf.fd[0] = -1;
			}
			if (!ret) {
				test_debug(TAG, "There is no more input data!");
				inputBuffer.vframe_buf.frame_end = TRUE;
				noMoreInput = 1;
			}
			if (ctx->sleep_flag) {
				test_info(TAG, "before queue_input_buffer, sleep %d s", ctx->sleep_flag);
				sleep(ctx->sleep_flag);
			}
			test_debug(TAG, "Step %d queue input (pid=%d, tid=%ld)",
					step++, getpid(), gettid());
			ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
			EXPECT_EQ(ret, (int32_t)0);
		}
		else {
			test_info(TAG, "dequeue input buffer fail.");
			if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
				|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
				break;
			}
		}
	} while (!noMoreInput && !ctx->abnormal);

	pthread_join(thread_id, &retVal);
	test_debug(TAG, "thread return = %ld", (intptr_t)retVal);

	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}
	EXPECT_EQ(hb_mm_mc_stop(context), (int32_t)0);

	EXPECT_EQ(hb_mm_mc_release(context), (int32_t)0);
	test_debug(TAG, "Quit thread %s.", __FUNCTION__);

	if (context->video_enc_params.external_frame_buf) {
		if (exFb) {
			for (Uint32 i = 0; i < context->video_enc_params.frame_buf_count; i++) {
				ASSERT_EQ(release_ion_mem(&exFb[i].buf), 0);
			}
			free_ion_mem(fd_ion);
		}
	}
	EXPECT_EQ(hb_mem_module_close(), 0);
	if (inFile)
		fclose(inFile);
}
static void do_poll_decoding_select(void* arg) {
	hb_s32 ret = 0;
	int pollFd;
	FILE* outFile;
	char* md5_value = g_mc_md5;
	int32_t lastFrame = 0;
	int step = 0;
	fd_set readFds;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	char* outputFileName = ctx->outputFileName;
	ASSERT_NE(context, nullptr);
	ASSERT_NE(outputFileName, nullptr);

	outFile = fopen(outputFileName, "wb");
	ASSERT_NE(outFile, nullptr);

	EXPECT_EQ(hb_mm_mc_get_fd(context, &pollFd), 0);
	EXPECT_GT(pollFd, 0);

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
				EXPECT_EQ(hb_mm_mc_get_status(context, &status), (int32_t)0);

				test_debug(TAG, "output count %d input count %d", status.cur_output_buf_cnt, status.cur_input_buf_cnt);
				media_codec_buffer_t outputBuffer;
				media_codec_output_buffer_info_t info;
				// while (status.cur_output_buf_cnt--) {
					memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
					memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
					ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, 1000);
					//EXPECT_EQ(ret, (int32_t)0);
					if (!ret && outFile) {
						test_debug(TAG, "output bufferviraddr %p phy addr %lu, size = %u, outFile = %p",
								outputBuffer.vframe_buf.vir_ptr[0], outputBuffer.vframe_buf.phy_ptr[0],
								outputBuffer.vframe_buf.size, outFile);
						test_debug(TAG, "Step %d write output file (pid=%d, tid=%ld)", step++, getpid(), gettid());
						if (!ctx->stabilityTest)
							fwrite(outputBuffer.vframe_buf.vir_ptr[0], outputBuffer.vframe_buf.size, 1, outFile);

						test_debug(TAG, "Step %d queue output (pid=%d, tid=%ld)", step++, getpid(), gettid());
						ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
						EXPECT_EQ(ret, (int32_t)0);
						if (outputBuffer.vframe_buf.frame_end) {
							test_debug(TAG, "There is no more output data!");
							lastFrame = 1;
							break;
						}
						if (ret)
							break;
					}
					else {
						test_info(TAG, "dequeue output buffer fail.");
						if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
							|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
							ctx->abnormal = TRUE;
							break;
						}
					}
				// 	ASSERT_EQ(hb_mm_mc_get_status(context, &status), (int32_t)0);
				// }
			}
		}
	} while (!lastFrame && !ctx->abnormal);
	test_debug(TAG, "Quit thread %s.",  __FUNCTION__);
	ASSERT_EQ(hb_mm_mc_close_fd(context, pollFd), 0);
	if (outFile)
		fclose(outFile);
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, outputFileName), 1);
	}
}
static void do_poll_decoding(void* arg) {
	pthread_t thread_id;
	void* retVal;
	hb_s32 ret = 0, error = 0;
	int32_t eos = 0;
	int step = 0;
	char* md5_value = g_mc_md5;
	uint64_t lastTime = 0;
	uint64_t curTime = 0;

	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	char* inputFileName = ctx->inputFileName;
	char* outputFileName = ctx->outputFileName;

	ASSERT_NE(context, nullptr);
	ASSERT_NE(inputFileName, nullptr);
	ASSERT_NE(outputFileName, nullptr);
	//ASSERT_NE(context->video_dec_params.feed_mode, MC_FEEDING_MODE_STREAM_SIZE);

	// uint8_t* seqHeader = NULL;
	int seqHeaderSize = 0;
	// int firstPacket = 0;
	AVFormatContext* avContext = NULL;
	AVPacket avpacket = { 0 };
	int videoIndex;
	EXPECT_GE(avformat_open_input(&avContext, inputFileName, NULL, NULL), (int32_t)0);
	EXPECT_GE(avformat_find_stream_info(avContext, NULL), (int32_t)0);
	videoIndex = av_find_best_stream(avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
	ASSERT_GE(videoIndex, (int32_t)0);
	av_init_packet(&avpacket);

	//get current time
	lastTime = osal_gettime();
	int tmp_lastTime_dur[g_mc_thread_num] = {0};
	int tmp_lastTime_start[g_mc_thread_num] = {0};
	int tmp_lastTime_end[g_mc_thread_num] = {0};
	int tmp_input_num[g_mc_thread_num] = {0};
	int input_num[g_mc_thread_num] = {0};
	float durTime [g_mc_thread_num] = {0};

	test_debug(TAG, "Step %d initialize (pid=%d, tid=%ld) (outFile=%s)",
			step++, getpid(), gettid(), outputFileName);
	ASSERT_EQ(hb_mm_mc_initialize(context), (int32_t)0);

	test_debug(TAG, "Step %d configure (pid=%d, tid=%ld)", step++, getpid(), gettid());
	EXPECT_EQ(hb_mm_mc_configure(context), (int32_t)0);

	test_debug(TAG, "Step %d start (pid=%d, tid=%ld)", step++, getpid(), gettid());
	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	EXPECT_EQ(hb_mm_mc_start(context, &startup_params), (int32_t)0);
	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}

	pthread_create(&thread_id, NULL, (void* (*)(void*))do_poll_decoding_select, ctx);

	media_codec_buffer_t inputBuffer;
	do {
		input_num[ctx->pipeid] ++;
		tmp_lastTime_start[ctx->pipeid] = osal_gettime();
		test_debug(TAG, "Step %d dequeue input (pid=%d, tid=%ld)", step++, getpid(), gettid());
		// process input buffers
		memset(&inputBuffer, 0, sizeof(media_codec_buffer_t));
		ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 5000);
		//EXPECT_EQ(ret, (int32_t)0);
		if (!ret) {
			test_debug(TAG, "input buffer viraddr %p phy addr %lu, size = %d",
					inputBuffer.vstream_buf.vir_ptr, inputBuffer.vstream_buf.phy_ptr,
					inputBuffer.vstream_buf.size);
			test_debug(TAG, "Step %d read input file (pid=%d, tid=%ld)", step++, getpid(), gettid());
			if (!avpacket.size) {
				error = av_read_frame(avContext, &avpacket);
			}
			if (ctx->stabilityTest) {
				if (avpacket.size == 0) {
					curTime = osal_gettime();
					if ((curTime - lastTime) / 1000 >= (uint32_t)ctx->duration) {
						test_debug(TAG, "Time up(%d) (pid=%d, tid=%ld)",
							ctx->duration, getpid(), gettid());
						inputBuffer.vframe_buf.frame_end = TRUE;
						inputBuffer.vstream_buf.size = 0;
						eos = 1;
						// break;
					}
					else {
						tmp_lastTime_end[ctx->pipeid] = osal_gettime();
						tmp_lastTime_dur[ctx->pipeid] = tmp_lastTime_dur[ctx->pipeid] + tmp_lastTime_end[ctx->pipeid] - tmp_lastTime_start[ctx->pipeid];
						if (avContext)
							avformat_close_input(&avContext);
						avContext = NULL;
						avpacket = { 0 };
						// firstPacket = 0;
						EXPECT_GE(avformat_open_input(&avContext, inputFileName, NULL, NULL), (int32_t)0);
						//EXPECT_GE(avformat_find_stream_info(avContext, NULL), (int32_t)0);
						//videoIndex = av_find_best_stream(avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
						ASSERT_GE(videoIndex, (int32_t)0);
						av_init_packet(&avpacket);
						if (!avpacket.size) {
							error = av_read_frame(avContext, &avpacket);
							test_debug(TAG, "1:avpacket.size=%d....", avpacket.size);
						}
						tmp_lastTime_start[ctx->pipeid] = osal_gettime();
						goto read_deal;
					}
				}
			}
			if (error < 0) {
				if (error == AVERROR_EOF || avContext->pb->eof_reached == TRUE) {
					test_debug(TAG, "There is no more input data!");
					eos = 1;
				}
				else {
					test_debug(TAG, "Failed to av_read_frame error(0x%08x)", error);
					eos = 1;
				}
				if (eos)
				{
					inputBuffer.vstream_buf.stream_end = TRUE;
					inputBuffer.vstream_buf.size = 0;
					error = 0;
				}
			}
			else {
			read_deal:
				seqHeaderSize = 0;
				if ((avpacket.size <= (int)inputBuffer.vstream_buf.size)
					&& (seqHeaderSize <= (int)inputBuffer.vstream_buf.size)) {
					int bufSize = 0;
					memcpy((char*)inputBuffer.vstream_buf.vir_ptr,
						avpacket.data, avpacket.size);
					bufSize = avpacket.size;
					av_packet_unref(&avpacket);
					avpacket.size = 0;
					inputBuffer.vstream_buf.size = bufSize;
				}
				else {
					test_debug(TAG, "The stream buffer is too small!");
					error = eos = 1;
					break;
				}
			}
			if (eos) {
				test_debug(TAG, "There is no more input data!");
				inputBuffer.vstream_buf.stream_end = TRUE;
				inputBuffer.vstream_buf.size = 0;
			}
			if (ctx->sleep_flag) {
				test_info(TAG, "before queue_input_buffer, sleep %d s", ctx->sleep_flag);
				sleep(ctx->sleep_flag);
			}
			test_debug(TAG, "Step %d queue input (pid=%d, tid=%ld)", step++, getpid(), gettid());
			ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
			EXPECT_EQ(ret, (int32_t)0);
		}
		else {
			test_info(TAG, "dequeue input buffer fail");
			if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
				|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
				break;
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
	} while (!eos && !ctx->abnormal);
	
	pthread_join(thread_id, &retVal);
	test_debug(TAG, "thread return = %ld", (intptr_t)retVal);

	EXPECT_EQ(error, (int32_t)0);
	if (ctx->flush_flag) {
		EXPECT_EQ(hb_mm_mc_flush(context), (int32_t)0);
	}
	EXPECT_EQ(hb_mm_mc_stop(context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(context), (int32_t)0);

	if (avContext)
		avformat_close_input(&avContext);

	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, outputFileName), 1);
	}
}

TEST_F(MediaCodecH264TestFunc, test_enc_normal) {
	int32_t ret = 0;
	int32_t qp_count = 0;
	int32_t i = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H264;
	context.encoder = g_mc_encoder;
	context.priority = static_cast<mc_video_cmd_prio_t>(g_mc_priority);
	params = &context.video_enc_params;
	params->width = g_mc_pic_width;
	params->height = g_mc_pic_height;
	params->pix_fmt = static_cast<mc_pixel_format_t>(g_mc_test_pixfmt);
	params->frame_buf_count = g_mc_frame_buf_count;
	params->external_frame_buf = g_mc_external_frame_buf;
	params->bitstream_buf_count = g_mc_bitstream_buf_count;
	params->rot_degree = static_cast<mc_rotate_degree_t>(g_mc_rot_degree);
	params->mir_direction = static_cast<mc_mirror_direction_t>(g_mc_mir_direction);
	params->frame_cropping_flag = g_mc_frame_cropping_flag;
	params->enable_user_pts = g_mc_enable_user_pts;
	
	// enc_config_t
	params->h264_enc_config.h264_profile = static_cast<mc_h264_profile_t>(g_mc_h264_profile);
	params->h264_enc_config.h264_level = static_cast<mc_h264_level_t>(g_mc_h264_level);
	params->h264_enc_config.extended_sequential = static_cast<mc_pixel_10bit_format_t>(g_mc_extended_sequential);

    if (g_mc_frame_cropping_flag == 1) {
        params->crop_rect.x_pos = g_mc_crop_rect_x_pos;
        params->crop_rect.y_pos = g_mc_crop_rect_y_pos;
        params->crop_rect.width = g_mc_cropRect_Width;
        params->crop_rect.height = g_mc_cropRect_Height;
    }
	params->rc_params.mode = static_cast<mc_video_rate_control_mode_t>(g_mc_mode);
	switch (params->rc_params.mode) {
		case 0:
			ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
			EXPECT_EQ(ret, (int32_t)0);
			params->rc_params.h264_cbr_params.intra_period = g_mc_intra_period;
			params->rc_params.h264_cbr_params.intra_qp = g_mc_intra_qp;
			params->rc_params.h264_cbr_params.bit_rate = g_mc_bit_rate;
			params->rc_params.h264_cbr_params.frame_rate = g_mc_frame_rate;
			params->rc_params.h264_cbr_params.initial_rc_qp = g_mc_initial_rc_qp;
            params->rc_params.h264_cbr_params.vbv_buffer_size = g_mc_vbv_buffer_size;
            params->rc_params.h264_cbr_params.mb_level_rc_enalbe = g_mc_mb_level_rc_enalbe;
			params->rc_params.h264_cbr_params.min_qp_I = g_mc_min_qp_I;
			params->rc_params.h264_cbr_params.max_qp_I = g_mc_max_qp_I;
			params->rc_params.h264_cbr_params.min_qp_P = g_mc_min_qp_P;
			params->rc_params.h264_cbr_params.max_qp_P = g_mc_max_qp_P;
			params->rc_params.h264_cbr_params.min_qp_B = g_mc_min_qp_B;
			params->rc_params.h264_cbr_params.max_qp_B = g_mc_max_qp_B;
			params->rc_params.h264_cbr_params.hvs_qp_enable = g_mc_hvs_qp_enable;
			params->rc_params.h264_cbr_params.hvs_qp_scale = g_mc_hvs_qp_scale;
			params->rc_params.h264_cbr_params.max_delta_qp = g_mc_max_delta_qp;
			params->rc_params.h264_cbr_params.qp_map_enable = g_mc_qp_map_enable;
			break;
		case 1:
			ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
			EXPECT_EQ(ret, (int32_t)0);
			params->rc_params.h264_vbr_params.intra_period = g_mc_intra_period;
			params->rc_params.h264_vbr_params.intra_qp = g_mc_intra_qp;
			params->rc_params.h264_vbr_params.frame_rate = g_mc_frame_rate;
			params->rc_params.h264_vbr_params.qp_map_enable = g_mc_qp_map_enable;
			break;
		case 2:
			ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
			EXPECT_EQ(ret, (int32_t)0);
			params->rc_params.h264_avbr_params.intra_period = g_mc_intra_period;
			params->rc_params.h264_avbr_params.intra_qp = g_mc_intra_qp;
			params->rc_params.h264_avbr_params.bit_rate = g_mc_bit_rate;
			params->rc_params.h264_avbr_params.frame_rate = g_mc_frame_rate;
			params->rc_params.h264_avbr_params.initial_rc_qp = g_mc_initial_rc_qp;
            params->rc_params.h264_avbr_params.vbv_buffer_size = g_mc_vbv_buffer_size;
            params->rc_params.h264_avbr_params.mb_level_rc_enalbe = g_mc_mb_level_rc_enalbe;
			params->rc_params.h264_avbr_params.min_qp_I = g_mc_min_qp_I;
			params->rc_params.h264_avbr_params.max_qp_I = g_mc_max_qp_I;
			params->rc_params.h264_avbr_params.min_qp_P = g_mc_min_qp_P;
			params->rc_params.h264_avbr_params.max_qp_P = g_mc_max_qp_P;
			params->rc_params.h264_avbr_params.min_qp_B = g_mc_min_qp_B;
			params->rc_params.h264_avbr_params.max_qp_B = g_mc_max_qp_B;
			params->rc_params.h264_avbr_params.hvs_qp_enable = g_mc_hvs_qp_enable;
			params->rc_params.h264_avbr_params.hvs_qp_scale = g_mc_hvs_qp_scale;
			params->rc_params.h264_avbr_params.max_delta_qp = g_mc_max_delta_qp;
			params->rc_params.h264_avbr_params.qp_map_enable = g_mc_qp_map_enable;
			break;
		case 3:
			ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
			EXPECT_EQ(ret, (int32_t)0);
			params->rc_params.h264_fixqp_params.intra_period = g_mc_intra_period;
			params->rc_params.h264_fixqp_params.frame_rate = g_mc_frame_rate;
			params->rc_params.h264_fixqp_params.force_qp_I = g_mc_force_qp_I;
			params->rc_params.h264_fixqp_params.force_qp_P = g_mc_force_qp_P;
			params->rc_params.h264_fixqp_params.force_qp_B = g_mc_force_qp_B;
			break;
		case 4:
			ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
			EXPECT_EQ(ret, (int32_t)0);
			params->rc_params.h264_qpmap_params.intra_period = g_mc_intra_period;
			params->rc_params.h264_qpmap_params.frame_rate = g_mc_frame_rate;
			qp_count = (((params->width) + 0x0f) & ~0x0f) / QP_MAP_BIT_RATE * (((params->height) + 0x0f) & ~0x0f) / QP_MAP_BIT_RATE;
			test_debug(TAG, "qp_count:%d", qp_count);
			params->rc_params.h264_qpmap_params.qp_map_array =
				(unsigned char*)malloc(qp_count * sizeof(unsigned char));
			params->rc_params.h264_qpmap_params.qp_map_array_count = qp_count;
			for (i = 0; i < qp_count; i++) {
				params->rc_params.h264_qpmap_params.qp_map_array[i] = g_mc_qp_map_array;
			}
			break;
		default:
			test_err(TAG, "g_mc_mode:%d is err, need to be [0,4]", g_mc_mode);
		  	break;
	}
	
	params->gop_params.decoding_refresh_type = g_mc_decoding_refresh_type;
	params->gop_params.gop_preset_idx = g_mc_gop_preset_idx;

    //自定义gop大小为8最小值
	if (g_mc_gop_preset_idx == 0) {
		params->gop_params.custom_gop_size = g_mc_custom_gop_size;
		for (i = 0; i < g_mc_custom_gop_size; i++) {
			//图像的帧类型为P帧
			params->gop_params.custom_gop_pic_param[i].pic_type = 1;
			params->gop_params.custom_gop_pic_param[i].poc_offset = i + 1;
			params->gop_params.custom_gop_pic_param[i].pic_qp = 51;
			params->gop_params.custom_gop_pic_param[i].num_ref_picL0 = 0;
			params->gop_params.custom_gop_pic_param[i].ref_pocL0 = i;
			params->gop_params.custom_gop_pic_param[i].ref_pocL1 = (i == 0) ? (g_mc_custom_gop_size) : 0;
			params->gop_params.custom_gop_pic_param[i].temporal_id = 6;
		}
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = g_mc_input_file;
	ctx.outputFileName = g_mc_output_file;
	ctx.receive_frame = g_mc_receive_frame;
	ctx.performance = g_mc_performance;
	ctx.checkfps = g_mc_checkfps;
	if (g_mc_qp_map_enable == 1) {
		ctx.rc_qpmap = 1;
	}
	if (g_mc_skip_pic_num > 0) {
		ctx.skip_pic_num = g_mc_skip_pic_num;
	}

	if (g_mc_deblk_filter == TRUE) {
		mc_video_deblk_filter_params_t* deblk_filter = &ctx.deblk_filter;
		ret = hb_mm_mc_get_deblk_filter_config(&context, deblk_filter);
		EXPECT_EQ(ret, (int32_t)0);
		//去块滤波参数为最大值
		deblk_filter->h264_deblk.disable_deblocking_filter_idc = g_mc_disable_deblocking_filter_idc;
		deblk_filter->h264_deblk.slice_alpha_c0_offset_div2 = g_mc_slice_alpha_c0_offset_div2;
		deblk_filter->h264_deblk.slice_beta_offset_div2 = g_mc_slice_beta_offset_div2;
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_DEBLK_FILTER);
	}

	if (g_mc_insert_userdata_flag == TRUE) {
		ctx.insert_userData_num = g_mc_insert_userData_num;
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_INSERT_USERDATA);
	}

	if (g_mc_longterm == TRUE) {
		mc_video_longterm_ref_mode_t* ref_mode = &ctx.ref_mode;
		ret = hb_mm_mc_get_longterm_ref_mode(&context, ref_mode);
		EXPECT_EQ(ret, (int32_t)0);
		//使能长期参考帧模式为使能
		ref_mode->use_longterm = g_mc_use_longterm;
		//长期参考周期为正常范围内得值
		ref_mode->longterm_pic_period = g_mc_longterm_pic_period;
		ref_mode->longterm_pic_using_period = g_mc_longterm_pic_using_period;
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_LONGTERM_REF);
	}

	if (g_mc_intra_refresh == TRUE) {
		mc_video_intra_refresh_params_t* intra_refr = &ctx.intra_refr;
		ret = hb_mm_mc_get_intra_refresh_config(&context, intra_refr);
		EXPECT_EQ(ret, (int32_t)0);
		intra_refr->intra_refresh_mode = g_mc_intra_refresh_mode;
		intra_refr->intra_refresh_arg = g_mc_intra_refresh_arg;
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_INTRA_REFRESH);
	}

	if (g_ms_entropy_flag == TRUE) {
		mc_h264_entropy_params_t* entropy = &ctx.entropy;
		ret = hb_mm_mc_get_entropy_config(&context, entropy);
		EXPECT_EQ(ret, (int32_t)0);
		//CAVLC
		entropy->entropy_coding_mode = g_mc_entropy_coding_mode;
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_ENTROPY);
	}

	if (g_mc_enable_idr_flag == TRUE) {
		test_debug(TAG, "ctx.enable_idr_num: %d", g_mc_enable_idr);
		ctx.enable_idr_num = g_mc_enable_idr;
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_ENABLE_IDR);
	}
	
	if (g_mc_vui_timing_flag == TRUE) {
		mc_video_vui_timing_params_t* vui_timing = &ctx.vui_timing;
		ret = hb_mm_mc_get_vui_timing_config(&context, vui_timing);
		EXPECT_EQ(ret, (int32_t)0);
		vui_timing->h264_timing.vui_num_units_in_tick = g_mc_vui_num_units_in_tick;
		vui_timing->h264_timing.vui_time_scale = g_mc_vui_time_scale;
		vui_timing->h264_timing.fixed_frame_rate_flag = g_mc_fixed_frame_rate_flag;
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_VUI_TIMING);
	}

	if (g_mc_slice_flag == TRUE) {
		mc_video_slice_params_t* slice = &ctx.slice;
		ret = hb_mm_mc_get_slice_config(&context, slice);
		EXPECT_EQ(ret, (int32_t)0);
		slice->h264_slice.h264_slice_mode = g_mc_h264_slice_mode;
		slice->h264_slice.h264_slice_arg = g_mc_h264_slice_arg;
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_SLICE);
	}

	if (g_mc_smart_bg_flag == TRUE) {
		mc_video_smart_bg_enc_params_t* smart_bg = &ctx.smart_bg;
		ret = hb_mm_mc_get_smart_bg_enc_config(&context, smart_bg);
		EXPECT_EQ(ret, (int32_t)0);
		//使能智能背景检测模式
		smart_bg->bg_detect_enable = g_mc_bg_detect_enable;
		smart_bg->bg_threshold_diff = g_mc_bg_threshold_diff;
		smart_bg->bg_threshold_mean_diff = g_mc_bg_threshold_mean_diff;
		smart_bg->bg_lambda_qp = g_mc_bg_lambda_qp;
		smart_bg->bg_delta_qp = g_mc_bg_delta_qp;
		smart_bg->s2fme_disable = g_mc_s2fme_disable;
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_SMART_BG);
	}

	if (g_mc_pred_unit_flag == TRUE) {
		mc_video_pred_unit_params_t* pred_unit = &ctx.pred_unit;
		ret = hb_mm_mc_get_pred_unit_config(&context, pred_unit);
		EXPECT_EQ(ret, (int32_t)0);
		pred_unit->h264_intra_pred.constrained_intra_pred_flag = g_mc_constrained_intra_pred_flag;
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_PRED_UNIT);
	}

	if (g_mc_transform_flag == TRUE) {
		mc_video_transform_params_t* transform = &ctx.transform;
		ret = hb_mm_mc_get_transform_config(&context, transform);
		EXPECT_EQ(ret, (int32_t)0);
		transform->h264_transform.transform_8x8_enable = g_mc_transform_8x8_enable;
		transform->h264_transform.chroma_cb_qp_offset = g_mc_chroma_cb_qp_offset;
		transform->h264_transform.chroma_cr_qp_offset = g_mc_chroma_cr_qp_offset;
		transform->h264_transform.user_scaling_list_enable = g_mc_user_scaling_list_enable;
		const uint8_t intra4x4_luma[16] = { 6,13,20,28,13,20,28,32,
			20,28,32,37,28,32,37,42 };
		const uint8_t intra4x4_chromau[16] = { 6,13,20,28,13,20,28,32,
			20,28,32,37,28,32,37,42 };
		const uint8_t intra4x4_chromav[16] = { 6,13,20,28,13,20,28,32,
			20,28,32,37,28,32,37,42 };
		const uint8_t inter4x4_luma[16] = { 10,14,20,24,14,20,24,27,
			20,24,27,30,24,27,30,34 };
		const uint8_t inter4x4_chromau[16] = { 10,14,20,24,14,20,24,27,
			20,24,27,30,24,27,30,34 };
		const uint8_t inter4x4_chromav[16] = { 10,14,20,24,14,20,24,27,
			20,24,27,30,24,27,30,34 };
		const uint8_t intra8x8_luma[64] = { 6,10,13,16,18,23,25,27,
			10,11,16,18,23,25,27,29,
			13,16,18,23,25,27,29,31,
			16,18,23,25,27,29,31,33,
			18,23,25,27,29,31,33,36,
			23,25,27,29,31,33,36,38,
			25,27,29,31,33,36,38,40,
			27,29,31,33,36,38,40,42
		};
		const uint8_t inter8x8_luma[64] = { 9,13,15,17,19,21,22,24,
			13,13,17,19,21,22,24,25,
			16,17,19,21,22,24,25,27,
			17,19,21,22,24,25,27,28,
			19,21,22,24,25,27,28,30,
			21,22,24,25,27,28,30,32,
			22,24,25,27,28,30,32,33,
			24,25,27,28,30,32,33,35
		};
		for (i = 0; i < 16; i++) {
			transform->h264_transform.scaling_list_4x4[0][i] =
				intra4x4_luma[i];
		}
		for (i = 0; i < 16; i++) {
			transform->h264_transform.scaling_list_4x4[1][i] =
				intra4x4_chromau[i];
			transform->h264_transform.scaling_list_4x4[2][i] =
				intra4x4_chromav[i];
			transform->h264_transform.scaling_list_4x4[3][i] =
				inter4x4_luma[i];
			transform->h264_transform.scaling_list_4x4[4][i] =
				inter4x4_chromau[i];
			transform->h264_transform.scaling_list_4x4[5][i] =
				inter4x4_chromav[i];
		}
		for (i = 0; i < 64; i++) {
			transform->h264_transform.scaling_list_8x8[0][i] =
				intra8x8_luma[i];
			transform->h264_transform.scaling_list_8x8[1][i] =
				inter8x8_luma[i];
		}
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_TRANSFORM);
	}

	// 设置roi值, J6 not support
	mc_video_roi_params_t* roi = &ctx.roi;
	if (g_mc_roi_flag == TRUE) {
		roi->roi_enable = g_mc_roi_enable;
		roi->roi_map_array_count = (((params->width+0x0f)&~0x0f) >> 4)
			*(((params->height+0x0f)&~0x0f) >> 4);
		roi->roi_map_array =
			(unsigned char*)malloc(roi->roi_map_array_count*sizeof(unsigned char));
		if (roi->roi_map_array) {
			for (unsigned int i=0; i<roi->roi_map_array_count/2; i++) {
				roi->roi_map_array[i] = g_mc_roi_map_array;
			}
		}
		test_info(TAG, "roi->roi_enable: %d", roi->roi_enable);
		test_info(TAG, "roi->roi_map_array_count: %d", roi->roi_map_array_count);
		test_info(TAG, "roi->g_mc_roi_map_array: %d", g_mc_roi_map_array);
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_ROI);
	}

	// 平均QP
	if (g_mc_averageQp_flag == TRUE) {
		ctx.averageQp = g_mc_averageQp;
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_ENABLE_AVERAGE_QP);
	}
	if (g_mc_force_header_flag == TRUE) {
		ctx.force_headert = g_mc_force_header;
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_REQUEST_IDR_HEADER);
	}
	
	if (g_mc_req_idr_num_flag == TRUE) {
		ctx.req_idr_num = g_mc_req_idr_num;
	}
    //vui参数
	if (g_mc_config_vui_flag == TRUE) {
		mc_video_vui_params_t* vui_params = &ctx.vui;
		ret = hb_mm_mc_get_vui_config(&context, vui_params);
		EXPECT_EQ(ret, (int32_t)0);
		vui_params->h264_vui.aspect_ratio_info_present_flag = g_mc_aspect_ratio_info_present_flag;
		vui_params->h264_vui.aspect_ratio_idc = g_mc_aspect_ratio_idc;
		vui_params->h264_vui.sar_width = g_mc_sar_width;
		vui_params->h264_vui.sar_height = g_mc_sar_height;
		vui_params->h264_vui.overscan_info_present_flag = g_mc_overscan_info_present_flag;
		vui_params->h264_vui.overscan_appropriate_flag = g_mc_overscan_appropriate_flag;
		vui_params->h264_vui.video_signal_type_present_flag = g_mc_video_signal_type_present_flag;
		vui_params->h264_vui.video_format = g_mc_video_format;
		vui_params->h264_vui.video_full_range_flag = g_mc_video_full_range_flag;
		vui_params->h264_vui.colour_description_present_flag = g_mc_colour_description_present_flag;
		vui_params->h264_vui.colour_primaries = g_mc_colour_primaries;
		vui_params->h264_vui.transfer_characteristics = g_mc_transfer_characteristics;
		vui_params->h264_vui.matrix_coefficients = g_mc_matrix_coefficients;
		vui_params->h264_vui.vui_timing_info_present_flag = g_mc_vui_timing_info_present_flag;
		vui_params->h264_vui.vui_num_units_in_tick = g_mc_vui_num_units_in_tick;
		vui_params->h264_vui.vui_time_scale = g_mc_vui_time_scale;
		vui_params->h264_vui.vui_fixed_frame_rate_flag = g_mc_vui_fixed_frame_rate_flag;
		vui_params->h264_vui.bitstream_restriction_flag = g_mc_bitstream_restriction_flag;
		ctx.message = (ENC_CONFIG_MESSAGE)(ctx.message | ENC_CONFIG_VUI);
	}

	if (g_mc_pred_unit_flag == TRUE) {
		// mc_video_pred_unit_params_t* punit = &ctx.pred_unit;
		ctx.message = (ENC_CONFIG_MESSAGE)(ENC_CONFIG_PRED_UNIT | ctx.message);
	}

	if (mGlobalDefaultCfgFlag == TRUE) {
		FILE* fp;
		char command[MAX_FILE_PATH];
		snprintf(command, MAX_FILE_PATH, "cp %s %s", mGlobalDefaultCfgFileSource, mGlobalDefaultCfgFileDest);
		fp = popen(command, "r");
		ret = pclose(fp);
		ASSERT_EQ(ret, 0);
		if (strlen(mGlobalDefaultCfgCommand) != 0) {
			fp = popen(mGlobalDefaultCfgCommand, "r");
			ret = pclose(fp);
			test_info(TAG, "command: %s", mGlobalDefaultCfgCommand);
		}
		test_debug(TAG, "cp %s %s", mGlobalDefaultCfgFileSource, mGlobalDefaultCfgFileDest);
	}

	do_sync_encoding(&ctx);
	if (g_mc_mode == 4 and params->rc_params.h264_qpmap_params.qp_map_array)
		free(params->rc_params.h264_qpmap_params.qp_map_array);
	
	if (g_mc_roi_flag == TRUE) {
		if (roi->roi_map_array)
			free(roi->roi_map_array);
	}
}

TEST_F(MediaCodecH264TestFunc, test_dec_normal) {
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H264;
	context.encoder = g_mc_encoder;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = static_cast<mc_pixel_format_t>(g_mc_test_pixfmt);
	params->bitstream_buf_size = g_mc_bitstream_buf_size;
	params->external_bitstream_buf = g_mc_external_bitstream_buf;
	params->bitstream_buf_count = g_mc_bitstream_buf_count;
	params->frame_buf_count = g_mc_frame_buf_count;
	params->h264_dec_config.bandwidth_Opt = g_mc_bandwidth_Opt;
	params->h264_dec_config.reorder_enable = g_mc_reorder_enable;
	params->h264_dec_config.skip_mode = g_mc_skip_mode;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.enable_get_userdata = g_mc_enable_get_userdata;
	ctx.inputFileName = g_mc_input_file;
	ctx.outputFileName = g_mc_output_file;
	ctx.outputFileName_1 = g_mc_output_file_1;
	ctx.outputFileName_2 = g_mc_output_file_2;
	ctx.outputFileName_3 = g_mc_output_file_3;
	ctx.outputFileName_4 = g_mc_output_file_4;
	ctx.outputFileName_5 = g_mc_output_file_5;
	ctx.outputFileName_6 = g_mc_output_file_6;
	do_sync_decoding(&ctx);
}

//Multi-thread encoding Test
TEST_F(MediaCodecH264TestFunc, test_t_encoding_case_multiThrd) {
	int mthread_num = mTestThreadNum;
	pthread_t thread_id[mthread_num];
	void* retVal[mthread_num];
	MediaCodecTestContext ctx[mthread_num];
	media_codec_context_t context[mthread_num];
	char outputFileName[mthread_num][MAX_FILE_PATH];

	for (int i = 0;i < mthread_num;i++) {
		// 4 Thread: H264 encoding
		snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "/multiThrd_", mthread_num, "_H264_", i, ".h264");

		memset(&context[i], 0x00, sizeof(media_codec_context_t));
		init_encParams_h264_CBR(&context[i]);

		memset(&ctx[i], 0x00, sizeof(MediaCodecTestContext));
		ctx[i].context = &context[i];
		ctx[i].pipeid = i;
		ctx[i].inputFileName = g_mc_input_file;
		ctx[i].outputFileName = outputFileName[i];
		ctx[i].stabilityTest = g_mc_stabilityTest;
		ctx[i].performance = g_mc_performance;
		ctx[i].checkfps = g_mc_checkfps;
		ctx[i].duration = mTestTime;
		ctx[i].testLoop = g_mc_test_loop;
		ctx[i].sleep_flag = g_mc_sleep_flag;
		ctx[i].flush_flag = g_mc_need_flush;
		if (g_mc_asyncTest) {
			ctx[i].pfTest = 0;
			ctx[i].targetFps = g_mc_frame_rate;
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_async_encoding, &ctx[i]);
			test_info(TAG, "Start H264 multi async encoding(%ld)!", thread_id[i]);
		} else if (g_mc_poll_test) {
			ctx[i].abnormal = 0;
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_poll_encoding, &ctx[i]);
			test_info(TAG, "Start H264 multi poll encoding(%ld)!", thread_id[i]);
		} else  {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_encoding, &ctx[i]);
			test_info(TAG, "Start H264 multi sync encoding(%ld)!", thread_id[i]);
		}
	}

	for (int i = 0;i < mthread_num;i++) {
		pthread_join(thread_id[i], &retVal[i]);
        test_info(TAG, "thread: %ld return %ld", thread_id[i], (intptr_t)retVal[i]);
	}
}

//Multi-thread decoding Test
TEST_F(MediaCodecH264TestFunc, test_t_decoding_case_multiThrd) {
	int mthread_num = mTestThreadNum;
	int ret;
	pthread_t thread_id[mthread_num];
	void* retVal[mthread_num];
	MediaCodecTestContext ctx[mthread_num];
	media_codec_context_t context[mthread_num];
	char outputFileName[mthread_num][MAX_FILE_PATH];
	if (g_mc_test_pym == 1) {
		ret = hb_vio_init("16_pym_2160p.json");
		EXPECT_EQ(ret, (int32_t)0);
	}
	if (g_mc_test_gdc == 1) {
		ret = hb_vio_init("16_gdc_2160p.json");
		EXPECT_EQ(ret, (int32_t)0);
	}
	if (g_mc_test_stitch > 0) {
		ret = hb_videostitch_init();
		EXPECT_EQ(ret, (int32_t)0);
	}
	// Thread: H264 decoding
	for (int i = 0;i < mthread_num;i++) {
		// 2 Thread: H264 decoding
		snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "yuv420p_multiThrd_", mthread_num, "_H264_", i, ".yuv");
		
		memset(&context[i], 0x00, sizeof(media_codec_context_t));
		init_decParams_h264(&context[i]);
		if (g_mc_test_pym == 1 || g_mc_test_gdc == 1) {
			hb_vio_start_pipeline(i);
			if (g_mc_test_gdc == 1) {
				ret = gdc_cfg_bin_update(i, (char *)"2160p_90_affine.json", 0);
				EXPECT_EQ(ret, (int32_t)0);
			}
		}
		memset(&ctx[i], 0x00, sizeof(MediaCodecTestContext));
		ctx[i].context = &context[i];
		ctx[i].inputFileName = g_mc_input_file;
		ctx[i].pymTest = g_mc_test_pym;
		ctx[i].gdcTest = g_mc_test_gdc;
		ctx[i].stitchTest = g_mc_test_stitch;
		ctx[i].outputFileName = outputFileName[i];
		ctx[i].stabilityTest = g_mc_stabilityTest;
		ctx[i].pipeid = i;
		ctx[i].performance = g_mc_performance;
		ctx[i].checkfps = g_mc_checkfps;
		ctx[i].duration = mTestTime;
		ctx[i].testLoop = g_mc_test_loop;
		ctx[i].sleep_flag = g_mc_sleep_flag;
		ctx[i].flush_flag = g_mc_need_flush;
		if (g_mc_asyncTest) {
			ctx[i].pfTest = 0;
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_async_decoding, &ctx[i]);
			test_info(TAG, "Start H264 multi async decoding(%ld)!", thread_id[i]);
		} else if (g_mc_poll_test) {
			ctx[i].abnormal = 0;
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_poll_decoding, &ctx[i]);
			test_info(TAG, "Start H264 multi poll encoding(%ld)!", thread_id[i]);
		} else {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_decoding, &ctx[i]);
			test_info(TAG, "Start H264 multi sync decoding(%ld)!", thread_id[i]);
		}
	}

	for (int i = 0;i < mthread_num;i++) {
		pthread_join(thread_id[i], &retVal[i]);
        test_info(TAG, "thread: %ld return %ld", thread_id[i], (intptr_t)retVal[i]);
		if (g_mc_test_pym == 1 and g_mc_test_gdc ==1) {
			ret = hb_vio_stop_pipeline(i);
			EXPECT_EQ(ret, (int32_t)0);
		}
	}
	if (g_mc_test_pym == 1 and g_mc_test_gdc == 1) {
		ret = hb_vio_deinit();
		EXPECT_EQ(ret, (int32_t)0);
	} 
	if (g_mc_test_stitch > 0) {
		ret = hb_videostitch_deinit();
		EXPECT_EQ(ret, (int32_t)0);
	}
}

//Multi-fork encoding Test
TEST_F(MediaCodecH264TestFunc, test_t_encoding_case_multiFork) {
	int mthread_num = g_mc_fork_num;
	pid_t child[mthread_num];
	int status;
	char outputFileName[mthread_num][MAX_FILE_PATH];
	MediaCodecTestContext ctx[mthread_num];
	media_codec_context_t context[mthread_num];
	//Process: yuv422p encode
	for (int i = 0;i < mthread_num;i++) {
		child[i] = fork();
		if (child[i] < 0) {
			test_debug(TAG, "Failed to create child process(current %d, parent %d)!",
			 getpid(), getppid());
			exit(1);
		}
		else if (child[i] == 0) {
			test_debug(TAG, "In child process %d(parent %d).", getpid(), getppid());
			snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "multiFork_", mthread_num, "_H264_", i, ".h264");
			
			memset(&context[i], 0x00, sizeof(media_codec_context_t));
			init_encParams_h264_CBR(&context[i]);

			memset(&ctx[i], 0x00, sizeof(ctx[i]));
			ctx[i].context = &context[i];
			ctx[i].inputFileName = g_mc_input_file;
			ctx[i].outputFileName = outputFileName[i];
			ctx[i].stabilityTest = g_mc_stabilityTest;
			ctx[i].duration = mTestTime;
			if (g_mc_asyncTest) {
				ctx[i].pfTest = 0;
				ctx[i].targetFps = g_mc_frame_rate;
				test_info(TAG, "Start H264 multi async encoding(%d)!", child[i]);
				do_async_encoding(&ctx[i]);
			} else if (g_mc_poll_test) {
				ctx[i].abnormal = 0;
				test_info(TAG, "Start H264 multi poll encoding(%d)!", child[i]);
				do_poll_encoding(&ctx[i]);
			} else {
				test_info(TAG, "Start H264 multi sync encoding(%d)!", child[i]);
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

//Multi-fork decoding Test
TEST_F(MediaCodecH264TestFunc, test_t_decoding_case_multiFork) {
	int mthread_num = g_mc_fork_num;
	pid_t child[mthread_num];
	int status;
	char outputFileName[mthread_num][MAX_FILE_PATH];
	MediaCodecTestContext ctx[mthread_num];
	media_codec_context_t context[mthread_num];
	//Process: yuv422p decode
	for (int i = 0;i < mthread_num;i++) {
		child[i] = fork();
		if (child[i] < 0) {
			test_debug(TAG, "Failed to create child process(current %d, parent %d)!",
			getpid(), getppid());
			exit(1);
		}
		else if (child[i] == 0) {
			test_debug(TAG, "In child process %d(parent %d).", getpid(), getppid());
			snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "yuv420p_multiFork_", mthread_num, "_H264_", i, ".yuv");

			memset(&context[i], 0x00, sizeof(media_codec_context_t));
			init_decParams_h264(&context[i]);

			memset(&ctx[i], 0x00, sizeof(ctx[i]));
			ctx[i].context = &context[i];
			ctx[i].inputFileName = g_mc_input_file;
			ctx[i].outputFileName = outputFileName[i];
			ctx[i].stabilityTest = g_mc_stabilityTest;
			ctx[i].duration = mTestTime;
			if (g_mc_asyncTest) {
				ctx[i].pfTest = 0;
				test_info(TAG, "Start H264 multi async decoding(%d)!", child[i]);
				do_async_decoding(&ctx[i]);
			} else if (g_mc_poll_test) {
				ctx[i].abnormal = 0;
				test_info(TAG, "Start H264 multi poll decoding(%d)!", child[i]);
				do_poll_decoding(&ctx[i]);
			} else {
				test_info(TAG, "Start H264 multi sync decoding(%d)!", child[i]);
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

//Multi-thread encoding & decoding mixed Test
TEST_F(MediaCodecH264TestFunc, test_t_encoding_decoding_case_multiThrd) {
	int mthread_num = mTestThreadNum;
	pthread_t thread_id[mthread_num];
	void* retVal[mthread_num];

	// Thread: H264 encoding
	MediaCodecTestContext ctx[mthread_num];
	media_codec_context_t context[mthread_num];
	char encinputSuffix[MAX_FILE_PATH] = "input_320x240_yuv420p.yuv";
	char decinputSuffix[MAX_FILE_PATH] = "input_320x240_normal.h264";
	char outputFileName[mthread_num][MAX_FILE_PATH];
	char inputFileName[mthread_num][MAX_FILE_PATH];

	for (int i = 0;i < mthread_num;i++) {
		if (i % 2 == 0) {
			// Thread: H264 encoding
			test_debug(TAG, "In child encoding thread %d(parent %d).", getpid(), getppid());
			snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "multiThrd_", mthread_num, "_H264_", i, ".h264");
			snprintf(inputFileName[i], MAX_FILE_PATH, "%s%s", g_mc_input_dir, encinputSuffix);
			
			memset(&context[i], 0x00, sizeof(media_codec_context_t));
			init_encParams_h264_CBR(&context[i]);

			memset(&ctx[i], 0x00, sizeof(MediaCodecTestContext));
			ctx[i].context = &context[i];
			ctx[i].inputFileName = inputFileName[i];
			ctx[i].outputFileName = outputFileName[i];
			ctx[i].stabilityTest = g_mc_stabilityTest;
			ctx[i].duration = mTestTime;
			ctx[i].testLoop = g_mc_test_loop;
			if (g_mc_asyncTest) {
				ctx[i].pfTest = 0;
				ctx[i].targetFps = g_mc_frame_rate;
				pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_async_encoding, &ctx[i]);
				test_info(TAG, "Start H264 multi async encoding(%ld)!", thread_id[i]);
			} else if (g_mc_poll_test) {
				ctx[i].abnormal = 0;
				pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_poll_encoding, &ctx[i]);
				test_info(TAG, "Start H264 multi poll encoding(%ld)!", thread_id[i]);
			} else  {
				pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_encoding, &ctx[i]);
				test_info(TAG, "Start H264 multi sync encoding(%ld)!", thread_id[i]);
			}
		}
		else {
			// Thread: H264 decoding
			test_debug(TAG, "In child decoding thread %d(parent %d).", getpid(), getppid());
			snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "multiThrd_", mthread_num, "_H264_", i, ".yuv");
			snprintf(inputFileName[i], MAX_FILE_PATH, "%s%s", g_mc_input_dir, decinputSuffix);
			
			memset(&context[i], 0x00, sizeof(media_codec_context_t));
			init_decParams_h264(&context[i]);

			memset(&ctx[i], 0x00, sizeof(MediaCodecTestContext));
			ctx[i].context = &context[i];
			ctx[i].inputFileName = inputFileName[i];
			ctx[i].outputFileName = outputFileName[i];
			ctx[i].stabilityTest = g_mc_stabilityTest;
			ctx[i].duration = mTestTime;
			ctx[i].testLoop = g_mc_test_loop;
			if (g_mc_asyncTest) {
				ctx[i].pfTest = 0;
				pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_async_decoding, &ctx[i]);
				test_info(TAG, "Start H264 multi async decoding(%ld)!", thread_id[i]);
			} else if (g_mc_poll_test) {
				ctx[i].abnormal = 0;
				pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_poll_decoding, &ctx[i]);
				test_info(TAG, "Start H264 multi poll encoding(%ld)!", thread_id[i]);
			} else {
				pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_decoding, &ctx[i]);
				test_info(TAG, "Start H264 multi sync decoding(%ld)!", thread_id[i]);
			}
		}
	}

	for (int i = 0;i < mthread_num;i++) {
		pthread_join(thread_id[i], &retVal[i]);
        test_debug(TAG, "thread: %ld return %ld", thread_id[i], (intptr_t)retVal[i]);
	}
}

//Multi-fork encoding & decoding mixed Test
TEST_F(MediaCodecH264TestFunc, test_t_encoding_decoding_case_multiFork) {
	int mthread_num = g_mc_fork_num;
	pid_t child[mthread_num];
	int status;
	char outputFileName[mthread_num][MAX_FILE_PATH];
	char inputFileName[mthread_num][MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_320x240_yuv420p.yuv";
	char decinputSuffix[MAX_FILE_PATH] = "input_320x240_normal.h264";
	MediaCodecTestContext ctx[mthread_num];
	media_codec_context_t context[mthread_num];

	for (int i = 0;i < mthread_num;i++) {
		child[i] = fork();
		if (child[i] < 0) {
			test_debug(TAG, "Failed to create child process(current %d, parent %d)!",
			 getpid(), getppid());
			exit(1);
		}
		else if (child[i] == 0) {
			//Process-1: yuv422p encoding
			if (i % 2 == 0) {
				test_debug(TAG, "In child encoding process %d(parent %d).", getpid(), getppid());
				
				snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "multiFork_", mthread_num, "_H264_", i, ".h264");
				snprintf(inputFileName[i], MAX_FILE_PATH, "%s%s", g_mc_input_dir, inputSuffix);
				
				memset(&context[i], 0x00, sizeof(media_codec_context_t));
				init_encParams_h264_CBR(&context[i]);

				memset(&ctx[i], 0x00, sizeof(ctx[i]));
				ctx[i].context = &context[i];
				ctx[i].inputFileName = inputFileName[i];
				ctx[i].outputFileName = outputFileName[i];
				ctx[i].stabilityTest = g_mc_stabilityTest;
				ctx[i].duration = mTestTime;
				if (g_mc_asyncTest) {
					ctx[i].pfTest = 0;
					ctx[i].targetFps = g_mc_frame_rate;
					test_info(TAG, "Start H264 multi async encoding(%d)!", child[i]);
					do_async_encoding(&ctx[i]);
				} else if (g_mc_poll_test) {
					ctx[i].abnormal = 0;
					test_info(TAG, "Start H264 multi poll encoding(%d)!", child[i]);
					do_poll_encoding(&ctx[i]);
				} else {
					test_info(TAG, "Start H264 multi sync encoding(%d)!", child[i]);
					do_sync_encoding(&ctx[i]);
				}
				exit(0);
			}
			else {
				test_debug(TAG, "In child decoding process %d(parent %d).", getpid(), getppid());
				snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "yuv420p_multiFork_", mthread_num, "_H264_", i, ".yuv");
				snprintf(inputFileName[i], MAX_FILE_PATH, "%s%s", g_mc_input_dir, decinputSuffix);
				

				memset(&context[i], 0x00, sizeof(media_codec_context_t));
				init_decParams_h264(&context[i]);

				memset(&ctx[i], 0x00, sizeof(ctx[i]));
				ctx[i].context = &context[i];
				ctx[i].inputFileName = inputFileName[i];
				ctx[i].outputFileName = outputFileName[i];
				ctx[i].stabilityTest = g_mc_stabilityTest;
				ctx[i].duration = mTestTime;
				if (g_mc_asyncTest) {
					ctx[i].pfTest = 0;
					test_info(TAG, "Start H264 multi async decoding(%d)!", child[i]);
					do_async_decoding(&ctx[i]);
					
				} else if (g_mc_poll_test) {
					ctx[i].abnormal = 0;
					do_poll_decoding(&ctx[i]);
					test_info(TAG, "Start H264 multi poll decoding(%d)!", child[i]);
				} else {
					do_sync_decoding(&ctx[i]);
					test_info(TAG, "Start H264 multi sync decoding(%d)!", child[i]);
				}
				exit(0);
			}
			
		}
	}
	for (int i = 0;i < mthread_num;i++) {
		waitpid(child[i], &status, 0);
		test_debug(TAG, "Child process exited with status %d.", status);
	}
}

TEST_F(MediaCodecH264TestFunc, test_simple_complex_scene_case) {
    hb_s32 ret = 0;
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output/output_1920x1280_simple_complex_scen.h264";
	char inputSuffix[MAX_FILE_PATH] = "res/video/input_1920x1280_simple_complex_scen_test.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s",
		 outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		g_mc_input_dir, inputSuffix);
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H264;
	context.encoder = TRUE;
	hb_mm_mc_get_default_context(context.codec_id, context.encoder, &context);
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1280;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->external_frame_buf = TRUE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	ASSERT_EQ(ret, (int32_t)0);
	
    params->rc_params.h264_cbr_params.intra_period = 30;
    params->rc_params.h264_cbr_params.intra_qp = 30;
    params->rc_params.h264_cbr_params.bit_rate = 8000;
    params->rc_params.h264_cbr_params.frame_rate = 30;
	params->rc_params.h264_cbr_params.initial_rc_qp = 30;
	params->rc_params.h264_cbr_params.vbv_buffer_size = 10;
    params->rc_params.h264_cbr_params.max_qp_I = 31;
	
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	params->rc_params.h264_cbr_params.vbv_buffer_size = 10;
	params->rc_params.h264_cbr_params.bit_rate = 8000;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	hb_u32 *max_bitrate = &ctx.max_bitrate;
	ret = hb_mm_mc_get_max_bit_rate_config(&context, max_bitrate);
	ASSERT_EQ(ret, (int32_t)0);
	*max_bitrate = params->rc_params.h264_cbr_params.bit_rate;
	ctx.message = ENC_CONFIG_TRANS_BITRATE;
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_encoding(&ctx);
}