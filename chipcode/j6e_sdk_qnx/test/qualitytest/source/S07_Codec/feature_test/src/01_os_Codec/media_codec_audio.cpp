/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*  \file   media_codec_audio_j6.cpp
*  \brief  test codec api
*  \author jinkai.shen
*  \date   2023.09.20
*/

#include <gtest/gtest.h>
extern "C"
{
#include "libswresample/swresample.h"
#include "libavutil/frame.h"
#include "libavformat/avformat.h"
#include "libavcodec/avcodec.h"
}

#include "common.h"
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
#define gettid() syscall(SYS_gettid)
#ifdef TAG
#undef TAG
#endif
#define TAG "MediaCodecAudioTest"
#define MAX_INSTANCE 32
using namespace ::testing;

namespace mediaCodec {
namespace audio {
namespace test {

static int handle;
class MediaCodecAudioTest:public testing::Test {
protected:
static void SetUpTestCase() {
	test_info(TAG, "Setup MediaCodecAudioTest test case");
}
static void TearDownTestCase() {
	test_info(TAG, "Tear down MediaCodecAudioTest test case");
}
virtual void SetUp() {
	mTestTime = g_mc_test_time;
	mTestCodec = g_mc_CodecId;
	if (g_mc_thread_num > 0 && g_mc_thread_num < MAX_INSTANCE) {
		mTestThreadNum = g_mc_thread_num;
	} else {
		test_info(TAG, "%s Invalid thread number %d. Using default 1.",
			g_mc_thread_num);
		mTestThreadNum = 1;
	}
	if (g_mc_Codec_Id == 9) {
		int ret;
		if (g_mc_encoder == 1) {
			mc_audio_encode_param_t encoder;
			encoder.ff_type = MEDIA_CODEC_ID_AAC;
			snprintf(encoder.ff_codec_name, sizeof(encoder.ff_codec_name), "aacenc");
			encoder.ff_audio_open_encoder = ff_audio_aac_open_encoder;
			encoder.ff_audio_encode_frame = ff_audio_aac_encode_frm;
			encoder.ff_audio_close_encoder = ff_audio_aac_close_encoder;
			ret = hb_mm_mc_register_audio_encoder(&handle, &encoder);
			ASSERT_EQ(ret, 0);
		} else {
			mc_audio_decode_param_t decoder;
			decoder.ff_type = MEDIA_CODEC_ID_AAC;
			snprintf(decoder.ff_codec_name, sizeof(decoder.ff_codec_name), "aacdec");
			decoder.ff_audio_open_decoder = ff_audio_aac_open_decoder;
			decoder.ff_audio_decode_frame = ff_audio_aac_decode_frm;
			decoder.ff_audio_close_decoder = ff_audio_aac_close_decoder;
			ret = hb_mm_mc_register_audio_decoder(&handle, &decoder);
			ASSERT_EQ(ret, 0);
		}
	}
}

virtual void TearDown(){
	int ret;
	if (mTestCodec == 3 && handle > 0) {
		ret = hb_mm_mc_unregister_audio_encoder(handle);
		if (ret < 0) {
			test_err(TAG, "%s unregister audio codec failed");
		}
		handle = 0;
	}
}

public:
	uint32_t mCoreIdx;
	const char *mInputPrefix;
	const char *mOutputSpecPrefix;
	const char *mInputSpecPrefix;
	int32_t mTestTime;
	int32_t mTestThreadNum;
	int32_t mTestCodec;
};

static void do_sync_encoding(void *arg) {
	hb_s32 ret = 0;
	FILE *inputFp;
	FILE *outputFp;
	int noMoreInput = 0;
	int lastStream = 0;
	int step = 0, count = 0;
	Uint64 lastTime = 0;
	Uint64 curTime = 0;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t *context = ctx->context;
	char *inputFileName = ctx->inputFileName;
	char *outputFileName = ctx->outputFileName;
	ASSERT_NE(context, nullptr);
	test_info(TAG, "%s Inputfile:%s", inputFileName);
	test_info(TAG, "%s Outputfile:%s", outputFileName);
	ASSERT_NE(inputFileName, nullptr);
	ASSERT_NE(outputFileName, nullptr);
	inputFp = fopen(inputFileName, "rb");
	ASSERT_NE(inputFp, nullptr);
	outputFp = fopen(outputFileName, "wb");
	ASSERT_NE(outputFp, nullptr);
	//get current time
	lastTime = osal_gettime();
	test_debug(TAG, "Step %d initialize (pid=%d, tid=%ld) (outFile=%s, FileFd=%p)",
			step++, getpid(), gettid(), outputFileName, outputFp);
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (hb_s32)0);
	test_debug(TAG, "Step %d configure (pid=%d, tid=%ld)",
			step++, getpid(), gettid());
	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (hb_s32)0);
	test_debug(TAG, "Step %d start (pid=%d, tid=%ld)", step++, getpid(), gettid());
	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	EXPECT_EQ(ret, (hb_s32)0);
	do {
		if (!noMoreInput) {
			test_debug(TAG, "Step %d dequeue input (pid=%d, tid=%ld)", step++, getpid(), gettid());
			// process input buffers
			media_codec_buffer_t inputBuffer;
			memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
			ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
			test_info(TAG, "%s input buffer viraddr %p phy addr %x, size = %d",
					inputBuffer.aframe_buf.vir_ptr, inputBuffer.aframe_buf.phy_ptr, inputBuffer.aframe_buf.size);
			if (!ret) {
				test_debug(TAG, "Step %d feed input (pid=%d, tid=%ld)",
						step++, getpid(), gettid());
				if (ctx->stabilityTest) {
					curTime = osal_gettime();
					if ((curTime - lastTime)/1000 < (uint32_t)ctx->duration) {
						ret = fread(inputBuffer.aframe_buf.vir_ptr, 1, inputBuffer.aframe_buf.size, inputFp);
						if (ret <= 0) {
							if (fseek(inputFp, 0, SEEK_SET)) {
								test_err(TAG, "%s Failed to rewind input file (pid=%d, tid=%ld)",getpid(), gettid());
							} else {
								ret = fread(inputBuffer.aframe_buf.vir_ptr, 1,inputBuffer.aframe_buf.size, inputFp);
								if (ret <= 0) {
									 test_err(TAG, "%s Failed to read input file (pid=%d, tid=%ld)",getpid(), gettid());
								}
							}
						}
					} else {
						test_info(TAG, "%s Time up(%d) (pid=%d, tid=%ld)",ctx->duration, getpid(), gettid());
						ret = 0;
					}
					if (!ret) {
						test_info(TAG, "%s There is no more input data!");
						inputBuffer.aframe_buf.frame_end = TRUE;
						noMoreInput = 1;
					}
				} else {
					count = fread(inputBuffer.aframe_buf.vir_ptr, 1,
						inputBuffer.aframe_buf.size, inputFp);
					if (count < (int)inputBuffer.aframe_buf.size) {
						test_info(TAG, "%s There is no more input data!");
						inputBuffer.aframe_buf.frame_end = TRUE;
						noMoreInput = 1;
						inputBuffer.aframe_buf.size = 0;
					}
				}
				ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
				EXPECT_EQ(ret, (hb_s32)0);
			} else {
				test_info(TAG, "%s dequeue input buffer fail.");
				if (ret == (hb_s32)HB_MEDIA_ERR_UNKNOWN || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED)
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
			ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer,&info, 10);
			test_info(TAG, "%s output bufferviraddr %p phy addr %x, size = %ld, outFile = %p",
					outputBuffer.astream_buf.vir_ptr,outputBuffer.astream_buf.phy_ptr,
					outputBuffer.astream_buf.size, outputFp);
			if (!ret && outputFp) {
				test_debug(TAG, "Step %d write output file (pid=%d, tid=%ld)",step++, getpid(), gettid());
				if (outputBuffer.astream_buf.size > 0 && !ctx->stabilityTest)
					fwrite(outputBuffer.astream_buf.vir_ptr, outputBuffer.astream_buf.size, 1, outputFp);
				ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
				EXPECT_EQ(ret, (hb_s32)0);
				if (outputBuffer.astream_buf.stream_end) {
					test_info(TAG, "%s There is no more output data!");
					lastStream = 1;
					break;
				}
				if (ret)
					break;
			} else {
				test_info(TAG, "%s dequeue output buffer fail.");
				if (ret == (hb_s32)HB_MEDIA_ERR_UNKNOWN
					|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
					break;
				}
			}
		}
	}while(TRUE);
	sleep(1);
	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (hb_s32)0);
	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (hb_s32)0);
	if (inputFp)
		fclose(inputFp);
	if (outputFp)
		fclose(outputFp);
}

static void do_sync_decoding(void *arg) {
	FILE *inputFp;
	FILE *outputFp;
	hb_s32 ret = 0;
	Int32 eos = 0;
	Int32 lastFrame = 0;
	int step = 0, count = 0;
	Uint64 lastTime = 0;
	Uint64 curTime = 0;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t *context = ctx->context;
	char *inputFileName = ctx->inputFileName;
	char *outputFileName = ctx->outputFileName;
	ASSERT_NE(context, nullptr);
	ASSERT_NE(inputFileName, nullptr);
	ASSERT_NE(outputFileName, nullptr);
	inputFp = fopen(inputFileName, "rb");
	ASSERT_NE(inputFp, nullptr);
	outputFp = fopen(outputFileName, "wb");
	ASSERT_NE(outputFp, nullptr);
	lastTime = osal_gettime();			//get current time

	test_debug(TAG, "Step %d initialize (pid=%d, tid=%ld) (outFile=%s, FileFd=%p)",
			step++, getpid(), gettid(), outputFileName, outputFp);
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	test_debug(TAG, "Step %d configure (pid=%d, tid=%ld)", step++, getpid(), gettid());
	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	test_debug(TAG, "Step %d start (pid=%d, tid=%ld)", step++, getpid(), gettid());
	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	EXPECT_EQ(ret, (int32_t)0);
	do {
		if (!eos) {
			test_debug(TAG, "Step %d dequeue input (pid=%d, tid=%ld)", step++, getpid(), gettid());
			media_codec_buffer_t inputBuffer;
			memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
			ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
			//EXPECT_EQ(ret, (int32_t)0);
			test_info(TAG, "%s input buffer viraddr %p phy addr %x, size = %d",
					inputBuffer.astream_buf.vir_ptr,inputBuffer.astream_buf.phy_ptr,inputBuffer.astream_buf.size);
			if (!ret) {
				if (ctx->stabilityTest) {
					curTime = osal_gettime();
					if ((curTime - lastTime)/1000 < (uint32_t)ctx->duration) {
						count = fread(inputBuffer.astream_buf.vir_ptr, 1,
							inputBuffer.astream_buf.size, inputFp);
						if (count <= 0) {
							if (fseek(inputFp, 0, SEEK_SET)) {
								test_err(TAG, "%s Failed to rewind input file (pid=%d, tid=%ld)",
									getpid(), gettid());
							} else {
								count = fread(inputBuffer.astream_buf.vir_ptr, 1,
									inputBuffer.astream_buf.size, inputFp);
							}
							if (count <= 0) {
								test_err(TAG, "%s Failed to read input file (pid=%d, tid=%ld)",
									getpid(), gettid());
							}
						}
					} else {
						test_info(TAG, "%s Time up(%d) (pid=%d, tid=%ld)",ctx->duration, getpid(), gettid());
						count = 0;
					}
				} else {
					count = fread(inputBuffer.astream_buf.vir_ptr, 1,
						inputBuffer.astream_buf.size, inputFp);inputBuffer.astream_buf.size = count;
				}
				if (!count) {
					test_info(TAG, "%s There is no more input data!");
					inputBuffer.astream_buf.stream_end= TRUE; eos = 1;
				}
				ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
			} else {
			    if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
                    test_info(TAG, "%s dequeue input buffer fail.");
                    if (ret == (hb_s32)HB_MEDIA_ERR_UNKNOWN || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
                        break;
                    }
				}
			}
		}
		if (!lastFrame) {
			test_debug(TAG, "Step %d dequeue output (pid=%d, tid=%ld)", step++, getpid(), gettid());
			// process output buffers
			media_codec_buffer_t outputBuffer;
			media_codec_output_buffer_info_t info;
			memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
			memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
			ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, 10);
			test_info(TAG, "%s output bufferviraddr %p phy addr %x, size = %ld, outFile = %p",
					outputBuffer.aframe_buf.vir_ptr,
					outputBuffer.aframe_buf.phy_ptr,
					outputBuffer.aframe_buf.size, outputFp);
			if (!ret && outputFp) {
				test_debug(TAG, "Step %d write output file (pid=%d, tid=%ld)",
						step++, getpid(), gettid());
				if (outputBuffer.aframe_buf.size > 0 && !ctx->stabilityTest)
					fwrite(outputBuffer.aframe_buf.vir_ptr, outputBuffer.aframe_buf.size, 1, outputFp);
				ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
				if (outputBuffer.aframe_buf.frame_end) {
					test_info(TAG, "%s There is no more output data!");
					lastFrame = 1;
					break;
				}
				if (ret)
					break;
			} else {
				test_info(TAG, "%s dequeue output buffer fail.");
				if (ret == (hb_s32)HB_MEDIA_ERR_UNKNOWN
					|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
					break;
				}
			}
		}
	}while(TRUE);
	sleep(3);
	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (int32_t)0);
	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (int32_t)0);
	if (inputFp)
		fclose(inputFp);
	if (outputFp)
		fclose(outputFp);
}

static void do_sync_decoding_stream(void *args) {
	FILE *inputFp;
	FILE *outputFp;
	hb_s32 ret = 0;
	int step = 0, count = 0;
	int lastStream = 0;
	hb_u32 frame_num = 0;
	Uint64 lastTime = 0;
	Uint64 curTime = 0;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)args;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t *context = ctx->context;
	char *inputFileName = ctx->inputFileName;
	char *outputFileName = ctx->outputFileName;
	ASSERT_NE(context, nullptr);
	ASSERT_NE(inputFileName, nullptr);
	ASSERT_NE(outputFileName, nullptr);
	inputFp = fopen(inputFileName, "rb");
	ASSERT_NE(inputFp, nullptr);
	outputFp = fopen(outputFileName, "wb");
	ASSERT_NE(outputFp, nullptr);
	//get current time
	lastTime = osal_gettime();
	ASSERT_EQ(hb_mm_mc_initialize(context), 0);
	ASSERT_EQ(hb_mm_mc_configure(context), (int32_t)0);
	ASSERT_EQ(hb_mm_mc_start(context, NULL), (int32_t)0);
	//open file, get stream information
	AVFormatContext *pFormatCtx;
	pFormatCtx = avformat_alloc_context();
	ASSERT_NE(pFormatCtx, nullptr);
	if (avformat_open_input(&pFormatCtx, inputFileName, NULL, NULL) != 0) {
		test_err(TAG, "Could not open input stream");
		avformat_close_input(&(pFormatCtx));
	}
	if (avformat_find_stream_info(pFormatCtx, NULL) < 0) {
		test_err(TAG, "Could not find stream info");
	}
	AVPacket *avpkt = av_packet_alloc();
	if (NULL == avpkt) {
		av_packet_unref(avpkt);
	}
	AVPacket *avpkt1 = av_packet_alloc();
	if (NULL == avpkt) {
		av_packet_unref(avpkt);
	}
	if (ctx->stabilityTest) {
		av_read_frame(pFormatCtx, avpkt1);
	}
	while(TRUE) {
		if (!ret) {
			// process input buffers
			media_codec_buffer_t inputBuffer;
			memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
			ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
			EXPECT_EQ(ret, (int32_t)0);
			test_debug(TAG, "input buffer viraddr %p phy addr %x, size = %d",
					inputBuffer.astream_buf.vir_ptr, inputBuffer.astream_buf.phy_ptr,
					inputBuffer.astream_buf.size);
			if (!ret) {
				if (ctx->stabilityTest) {
					curTime = osal_gettime();
					if ((curTime - lastTime)/1000 < (uint32_t)ctx->duration) {
						inputBuffer.astream_buf.size = avpkt1->size;
						memcpy(inputBuffer.astream_buf.vir_ptr, avpkt1->data, inputBuffer.astream_buf.size);
						count = inputBuffer.astream_buf.size;
						frame_num ++;
					} else {
					    if (frame_num < context->video_dec_params.frame_buf_count)
					    {
                            inputBuffer.astream_buf.size = avpkt1->size;
                            memcpy(inputBuffer.astream_buf.vir_ptr, avpkt1->data, inputBuffer.astream_buf.size);
					    }
						test_debug(TAG, "Time up(%d) (pid=%d, tid=%ld)",ctx->duration, getpid(), gettid());
						count = 0;
					}
				} else {
					ret = av_read_frame(pFormatCtx, avpkt);
					if (ret < 0)
						break;
					inputBuffer.astream_buf.size = avpkt->size;
					memcpy(inputBuffer.astream_buf.vir_ptr, avpkt->data, inputBuffer.astream_buf.size);
					count = inputBuffer.astream_buf.size;
				}
				if (!count) {
					test_debug(TAG, "There is no more input data!");
					inputBuffer.astream_buf.stream_end= TRUE;
					ret = 1;
				}
				ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
			} else {
				test_debug(TAG, "dequeue input buffer fail.");
			}
		}

		if (!lastStream) {
			// process output buffers
			media_codec_buffer_t outputBuffer;
			media_codec_output_buffer_info_t info;
			memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
			memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
			ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer,&info, 3000);
			//EXPECT_EQ(ret, (int32_t)0);
			test_debug(TAG, "output bufferviraddr %p phy addr %x, size = %ld, outFile = %p",
					outputBuffer.aframe_buf.vir_ptr, outputBuffer.aframe_buf.phy_ptr,
					outputBuffer.aframe_buf.size, outputFp);
			if (!ret && outputFp) {
				test_debug(TAG, "Step %d write output file (pid=%d, tid=%ld)",step++, getpid(), gettid());
				if (!ctx->stabilityTest)
					fwrite(outputBuffer.aframe_buf.vir_ptr, outputBuffer.aframe_buf.size, 1, outputFp);
				ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
				if (outputBuffer.aframe_buf.frame_end) {
					test_debug(TAG, "There is no more output data!");
					lastStream = 1;
					break;
				}
				if (ret)
					break;
			} else {
			    if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
                    test_debug(TAG, "dequeue output buffer fail.");
				}
			}
		}
		av_packet_unref(avpkt);
	}
	sleep(1);
	ASSERT_EQ(hb_mm_mc_stop(context), (int32_t)0);
	ASSERT_EQ(hb_mm_mc_release(context), (int32_t)0);
	avformat_close_input(&(pFormatCtx));
	avformat_free_context(pFormatCtx);
	av_packet_free(&avpkt);
	av_packet_free(&avpkt1);
	fclose(inputFp);
	fclose(outputFp);
}

TEST_F(MediaCodecAudioTest, test_normal) {
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = static_cast<media_codec_id_t>(g_mc_Codec_Id);
	if (g_mc_encoder == 1) {
		mc_audio_codec_enc_params_t *params;
		context.encoder = g_mc_encoder;
		params = &context.audio_enc_params;
		params->bit_rate = g_mc_bit_rate;
		params->frame_buf_count = g_mc_frame_buf_count;
		params->packet_count = g_mc_packet_count;
		params->sample_fmt = static_cast<mc_audio_sample_format_t>(g_mc_sample_fmt);
		params->sample_rate = static_cast<mc_audio_sample_rate_t>(g_mc_sample_rate);
		params->channel_layout = static_cast<mc_audio_channel_layout_t>(g_mc_channel_layout);
		params->channels = g_mc_channels;
		switch (g_mc_Codec_Id) {
			case 4:
				mc_flac_enc_config_t config_flac;
				context.codec_id = MEDIA_CODEC_ID_FLAC;
				config_flac.compression_level = 5;
				config_flac.profile = MC_FLAC_LPC_TYPE_FIXED;
				params->enc_config = &config_flac;
				break;
			case 9:
				mc_aac_enc_config_t config_aac;
				context.codec_id = MEDIA_CODEC_ID_AAC;
				config_aac.profile = MC_AAC_PROFILE_SSR;
				config_aac.type = MC_AAC_DATA_TYPE_ADTS;
				params->enc_config = &config_aac;
				break;
			case 8:
				mc_adpcm_enc_config_t config_adpcm;
				context.codec_id = MEDIA_CODEC_ID_ADPCM;
				params->enc_config = &config_adpcm;
				break;
			case 7:
				mc_g726_enc_config_t config_g726;
				context.codec_id = MEDIA_CODEC_ID_ADPCM_G726;
				config_g726.bit_rate = MC_G726_BPS_16K;
				params->enc_config = &config_g726;
				break;
			case 6:
				mc_alaw_enc_config_t config_alaw;
				context.codec_id = MEDIA_CODEC_ID_PCM_ALAW;
				params->enc_config = &config_alaw;
				break;
			case 5:
				mc_mulaw_enc_config_t config_mulaw;
				context.codec_id = MEDIA_CODEC_ID_PCM_MULAW;
				params->enc_config = &config_mulaw;
				break;
			default:
				test_err(TAG, "invalid codec id (%d)", g_mc_Codec_Id);
				break;
		}
		MediaCodecTestContext ctx;
		memset(&ctx, 0x00, sizeof(ctx));
		ctx.context = &context;
		ctx.inputFileName = g_mc_input_file;
		ctx.outputFileName = g_mc_output_file;
		do_sync_encoding(&ctx);
	}
	else {
		mc_audio_codec_dec_params_t *params;
		context.encoder = g_mc_encoder;
		params = &context.audio_dec_params;
		params->feed_mode = static_cast<mc_av_stream_feeding_mode_t>(g_mc_feed_mode);
		params->packet_buf_size = g_mc_packet_buf_size;
		params->packet_count = g_mc_packet_count;
		params->frame_cache_size = g_mc_frame_cache_size;
		params->frame_buf_count = g_mc_frame_buf_count;
		mc_adpcm_dec_config_t config;
		config.channels = g_mc_channels;
		config.sample_rate = static_cast<mc_audio_sample_rate_t>(g_mc_sample_rate);
		params->dec_config = &config;
		MediaCodecTestContext ctx;
		memset(&ctx, 0x00, sizeof(ctx));
		ctx.context = &context;
		ctx.inputFileName = g_mc_input_file;
		ctx.outputFileName = g_mc_output_file;
		do_sync_decoding(&ctx);
	}
}

TEST_F(MediaCodecAudioTest, test_multiFork_normal) {
	int mthread_num = g_mc_fork_num;
	pid_t child[mthread_num];
	int status;
	char outputFileName[mthread_num][MAX_FILE_PATH];
	MediaCodecTestContext ctx[mthread_num];
	media_codec_context_t context[mthread_num];

	for (int i = 0;i < mthread_num;i++) {
		child[i] = fork();
		if (child[i] < 0) {
				test_debug(TAG, "Failed to create child process(current %d, parent %d)!",getpid(), getppid());
				exit(1);
		}
		else if (child[i] == 0) {
			if (g_mc_Codec_Id == 4) {
				snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "output_multiFork_", mthread_num, i, ".flac");
			} else {
				snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "output_multiFork_", mthread_num, i, ".aac");
			}
			
			test_debug(TAG, "In child process %d(parent %d).", getpid(), getppid());
			memset(&context[i], 0x00, sizeof(media_codec_context_t));
			// context[i].codec_id = static_cast<media_codec_id_t>(mGlobalCodec_Id);
			if (g_mc_encoder == 1) {
				mc_audio_codec_enc_params_t *params;
				context[i].encoder = g_mc_encoder;
				params = &context[i].audio_enc_params;
				params->bit_rate = g_mc_bit_rate;
				params->frame_buf_count = g_mc_frame_buf_count;
				params->packet_count = g_mc_packet_count;
				params->sample_fmt = static_cast<mc_audio_sample_format_t>(g_mc_sample_fmt);
				params->sample_rate = static_cast<mc_audio_sample_rate_t>(g_mc_sample_rate);
				params->channel_layout = static_cast<mc_audio_channel_layout_t>(g_mc_channel_layout);
				params->channels = g_mc_channels;
				switch (g_mc_Codec_Id) {
					case 4:
						mc_flac_enc_config_t config_flac;
						context[i].codec_id = MEDIA_CODEC_ID_FLAC;
						config_flac.compression_level = 5;
						config_flac.profile = MC_FLAC_LPC_TYPE_FIXED;
						params->enc_config = &config_flac;
						break;
					case 9:
						mc_aac_enc_config_t config_aac;
						context[i].codec_id = MEDIA_CODEC_ID_AAC;
						config_aac.profile = MC_AAC_PROFILE_SSR;
						config_aac.type = MC_AAC_DATA_TYPE_ADTS;
						params->enc_config = &config_aac;
						break;
					case 8:
						mc_adpcm_enc_config_t config_adpcm;
						context[i].codec_id = MEDIA_CODEC_ID_ADPCM;
						params->enc_config = &config_adpcm;
						break;
					case 7:
						mc_g726_enc_config_t config_g726;
						context[i].codec_id = MEDIA_CODEC_ID_ADPCM_G726;
						config_g726.bit_rate = MC_G726_BPS_16K;
						params->enc_config = &config_g726;
						break;
					case 6:
						mc_alaw_enc_config_t config_alaw;
						context[i].codec_id = MEDIA_CODEC_ID_PCM_ALAW;
						params->enc_config = &config_alaw;
						break;
					case 5:
						mc_mulaw_enc_config_t config_mulaw;
						context[i].codec_id = MEDIA_CODEC_ID_PCM_MULAW;
						params->enc_config = &config_mulaw;
						break;
					default:
						test_err(TAG, "invalid codec id (%d)", g_mc_Codec_Id);
						break;
				}
				memset(&ctx, 0x00, sizeof(ctx[i]));
				ctx[i].context = &context[i];
				ctx[i].inputFileName = g_mc_input_file;
				ctx[i].outputFileName = g_mc_output_file;
				
				do_sync_encoding(&ctx[i]);
			}
			else {
				snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%d%s%d%s", g_mc_output_dir, "output_multiFork_", mthread_num, i, ".pcm");

				mc_audio_codec_dec_params_t *params;
				context[i].encoder = g_mc_encoder;
				params = &context[i].audio_dec_params;
				params->feed_mode = static_cast<mc_av_stream_feeding_mode_t>(g_mc_feed_mode);
				params->packet_buf_size = g_mc_packet_buf_size;
				params->packet_count = g_mc_packet_count;
				params->frame_cache_size = g_mc_frame_cache_size;
				params->frame_buf_count = g_mc_frame_buf_count;
				mc_adpcm_dec_config_t config;
				config.channels = g_mc_channels;
				config.sample_rate = static_cast<mc_audio_sample_rate_t>(g_mc_sample_rate);
				params->dec_config = &config;
			
				memset(&ctx, 0x00, sizeof(ctx[i]));
				ctx[i].context = &context[i];
				ctx[i].inputFileName = g_mc_input_file;
				ctx[i].outputFileName = g_mc_output_file;
				do_sync_decoding(&ctx[i]);
			}
		}
	}
	for (int i = 0;i < mthread_num;i++) {
			waitpid(child[i], &status, 0);
			test_debug(TAG, "Child process exited with status %d.", status);
	}
}

TEST_F(MediaCodecAudioTest, test_stability_multi_encoding_case) {
	pthread_t thread_id[MAX_INSTANCE];
	void* retVal[MAX_INSTANCE];
	media_codec_context_t context[32];
	MediaCodecTestContext ctx[MAX_INSTANCE];
	mc_audio_codec_enc_params_t *params;
	hb_s32 i = 0;
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output.stream";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",mOutputSpecPrefix, outputSuffix);

	for (i = 0; i < mTestThreadNum; i++) {
		memset(&context[i], 0x00, sizeof(media_codec_context_t));
		context[i].encoder = g_mc_encoder;
		params = &context[i].audio_enc_params;
		params->bit_rate = g_mc_bit_rate;
		params->frame_buf_count = g_mc_frame_buf_count;
		params->packet_count = g_mc_packet_count;
		params->sample_fmt = static_cast<mc_audio_sample_format_t>(g_mc_sample_fmt);
		params->sample_rate = static_cast<mc_audio_sample_rate_t>(g_mc_sample_rate);
		params->channel_layout = static_cast<mc_audio_channel_layout_t>(g_mc_channel_layout);
		params->channels = g_mc_channels;
		
		switch (g_mc_Codec_Id) {
			case 4:
				mc_flac_enc_config_t config_flac;
				context[i].codec_id = MEDIA_CODEC_ID_FLAC;
				config_flac.compression_level = 5;
				config_flac.profile = MC_FLAC_LPC_TYPE_FIXED;
				params->enc_config = &config_flac;
				break;
			case 9:
				mc_aac_enc_config_t config_aac;
				context[i].codec_id = MEDIA_CODEC_ID_AAC;
				config_aac.profile = MC_AAC_PROFILE_SSR;
				config_aac.type = MC_AAC_DATA_TYPE_ADTS;
				params->enc_config = &config_aac;
				break;
			case 8:
				mc_adpcm_enc_config_t config_adpcm;
				context[i].codec_id = MEDIA_CODEC_ID_ADPCM;
				params->enc_config = &config_adpcm;
				break;
			case 7:
				mc_g726_enc_config_t config_g726;
				context[i].codec_id = MEDIA_CODEC_ID_ADPCM_G726;
				config_g726.bit_rate = MC_G726_BPS_16K;
				params->enc_config = &config_g726;
				break;
			case 6:
				mc_alaw_enc_config_t config_alaw;
				context[i].codec_id = MEDIA_CODEC_ID_PCM_ALAW;
				params->enc_config = &config_alaw;
				break;
			case 5:
				mc_mulaw_enc_config_t config_mulaw;
				context[i].codec_id = MEDIA_CODEC_ID_PCM_MULAW;
				params->enc_config = &config_mulaw;
				break;
			default:
				test_err(TAG, "invalid codec id (%d)", g_mc_Codec_Id);
				break;
		}

		memset(&ctx[i], 0x00, sizeof(ctx[i]));
		ctx[i].context = &context[i];
		ctx[i].inputFileName = g_mc_input_file;
		ctx[i].outputFileName = outputFileName;
		ctx[i].stabilityTest = 1;
		ctx[i].duration = mTestTime;
		ctx[i].testThreadNum = mTestThreadNum;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_encoding, &ctx[i]);
		test_debug(TAG, "Start multi encoding(%ld)!", thread_id[i]);
	}

	for (i = 0; i < mTestThreadNum; i++) {
		pthread_join(thread_id[i], &retVal[i]);
		test_debug(TAG, "Thread (%ld) return = %ld", thread_id[i],
			(intptr_t)retVal[i]);
	}
}

TEST_F(MediaCodecAudioTest, test_stability_multi_decoding_case) {
	pthread_t thread_id[MAX_INSTANCE];
	void* retVal[MAX_INSTANCE];
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context[MAX_INSTANCE];
	MediaCodecTestContext ctx[MAX_INSTANCE];
	hb_s32 i = 0;
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "8k_s16_1c.";
	char outputSuffix[MAX_FILE_PATH] = "output.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputSpecPrefix, outputSuffix);
	char extendName[MAX_FILE_PATH];
	switch (g_mc_Codec_Id) {
		case 4:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"flac");
			break;
		case 9:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"aac");
			break;
		case 8:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"adpcm");
			break;
		case 7:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"g726");
			break;
		case 6:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"alaw");
			break;
		case 5:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"mulaw");
			break;
		default:
			test_err(TAG, "invalid codec id (%d)", g_mc_Codec_Id);
			break;
	}
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s%s",
		mInputSpecPrefix, inputSuffix, extendName);

	for (i = 0; i < mTestThreadNum; i++) {
		context[i].encoder = FALSE;
		params = &context[i].audio_dec_params;
		params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
		params->packet_buf_size = 2048;
		params->packet_count = 5;
		params->frame_cache_size = 128;
		params->frame_buf_count = 5;
		mc_flac_dec_config_t config_flac;
		mc_aac_dec_config_t config_aac;
		mc_adpcm_dec_config_t config_adpcm;
		mc_g726_dec_config_t config_g726;
		mc_alaw_dec_config_t config_alaw;
		mc_mulaw_dec_config_t config_mulaw;
		switch (mTestCodec) {
			case 2:
				context[i].codec_id = MEDIA_CODEC_ID_FLAC;
				params->dec_config = &config_flac;
				break;
			case 3:
				context[i].codec_id = MEDIA_CODEC_ID_AAC;
				config_aac.sample_rate = MC_AV_SAMPLE_RATE_8000;
				config_aac.channels = 1;
				config_aac.sample_fmt = MC_AV_SAMPLE_FMT_S16;
				params->dec_config = &config_aac;
				break;
			case 4:
				context[i].codec_id = MEDIA_CODEC_ID_ADPCM;
				config_adpcm.sample_rate = MC_AV_SAMPLE_RATE_8000;
				config_adpcm.channels = 1;
				params->dec_config = &config_adpcm;
				break;
			case 5:
				context[i].codec_id = MEDIA_CODEC_ID_ADPCM_G726;
				config_g726.bit_rate = MC_G726_BPS_16K;
				params->dec_config = &config_g726;
				break;
			case 6:
				context[i].codec_id = MEDIA_CODEC_ID_PCM_ALAW;
				config_alaw.channels = 1;
				config_alaw.sample_rate = MC_AV_SAMPLE_RATE_8000;
				params->dec_config = &config_alaw;
				break;
			case 7:
				context[i].codec_id = MEDIA_CODEC_ID_PCM_MULAW;
				config_mulaw.channels = 1;
				config_mulaw.sample_rate = MC_AV_SAMPLE_RATE_8000;
				params->dec_config = &config_mulaw;
				break;
			default:
				test_err(TAG, "invalid codec id (%d)", mTestCodec);
				break;
		}

		memset(&ctx[i], 0x00, sizeof(ctx[i]));
		ctx[i].inputFileName = inputFileName;
		ctx[i].outputFileName = outputFileName;
		ctx[i].stabilityTest = 1;
		ctx[i].duration = mTestTime;
		ctx[i].context = &context[i];
		if (mTestCodec == 2 || mTestCodec == 3) {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_decoding_stream, &ctx[i]);
		} else {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_decoding, &ctx[i]);
		}
		test_info(TAG, "Start multi decoding(%ld)!", thread_id[i]);
	}

	for (i = 0; i < mTestThreadNum; i++) {
		pthread_join(thread_id[i], &retVal[i]);
		test_debug(TAG, "Thread (%ld) return = %ld", thread_id[i],
			(intptr_t)retVal[i]);
	}
}

TEST_F(MediaCodecAudioTest, test_stability_multi_encoding_decoding_case) {
    pthread_t thread_id[2];
    void* retVal[2];
    media_codec_context_t context[2];
    MediaCodecTestContext ctx[2];
    //encoding
    mc_audio_codec_enc_params_t *params;
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "8k_s16_1c.pcm";
	char outputSuffix[MAX_FILE_PATH] = "output.stream";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputSpecPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputSpecPrefix, inputSuffix);
    memset(&context[0], 0x00, sizeof(media_codec_context_t));
	memset(&context[1], 0x00, sizeof(media_codec_context_t));
    context[0].encoder = TRUE;
    params = &context[0].audio_enc_params;
    params->bit_rate = 16000;
    params->frame_buf_count = 5;
    params->packet_count = 5;
    params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
    params->sample_rate = MC_AV_SAMPLE_RATE_8000;
    params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
    params->channels = 1;
    switch (g_mc_Codec_Id) {
		case 4:
			mc_flac_enc_config_t config_flac;
			context[0].codec_id = MEDIA_CODEC_ID_FLAC;
			config_flac.compression_level = 5;
			config_flac.profile = MC_FLAC_LPC_TYPE_FIXED;
			params->enc_config = &config_flac;
			break;
		case 9:
			mc_aac_enc_config_t config_aac;
			context[0].codec_id = MEDIA_CODEC_ID_AAC;
			config_aac.profile = MC_AAC_PROFILE_SSR;
			config_aac.type = MC_AAC_DATA_TYPE_ADTS;
			params->enc_config = &config_aac;
			break;
		case 8:
			mc_adpcm_enc_config_t config_adpcm;
			context[0].codec_id = MEDIA_CODEC_ID_ADPCM;
			params->enc_config = &config_adpcm;
			break;
		case 7:
			mc_g726_enc_config_t config_g726;
			context[0].codec_id = MEDIA_CODEC_ID_ADPCM_G726;
			config_g726.bit_rate = MC_G726_BPS_16K;
			params->enc_config = &config_g726;
			break;
		case 6:
			mc_alaw_enc_config_t config_alaw;
			context[0].codec_id = MEDIA_CODEC_ID_PCM_ALAW;
			params->enc_config = &config_alaw;
			break;
		case 5:
			mc_mulaw_enc_config_t config_mulaw;
			context[0].codec_id = MEDIA_CODEC_ID_PCM_MULAW;
			params->enc_config = &config_mulaw;
			break;
		default:
			test_err(TAG, "invalid codec id (%d)", mTestCodec);
			break;
	}

	memset(&ctx[0], 0x00, sizeof(ctx[0]));
	ctx[0].context = &context[0];
	ctx[0].inputFileName = inputFileName;
	ctx[0].outputFileName = outputFileName;
	ctx[0].stabilityTest = 1;
	ctx[0].duration = mTestTime;
	ctx[0].testThreadNum = mTestThreadNum;
	pthread_create(&thread_id[0], NULL, (void* (*)(void*))do_sync_encoding, &ctx[0]);
	test_debug(TAG, "TestTime=%d s",mTestTime);
    test_debug(TAG, "Start encoding(%ld)!", thread_id[0]);
    
    //decoding
    int handle;
	int ret;
    mc_audio_codec_dec_params_t *params_dec;
    char outputFileName_dec[MAX_FILE_PATH];
	char inputFileName_dec[MAX_FILE_PATH];
	char inputSuffix_dec[MAX_FILE_PATH] = "8k_s16_1c.";
	char outputSuffix_dec[MAX_FILE_PATH] = "output.pcm";
	snprintf(outputFileName_dec, MAX_FILE_PATH, "%s%s",
		mOutputSpecPrefix, outputSuffix_dec);
	char extendName[MAX_FILE_PATH];
	switch (mTestCodec) {
		case 2:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"flac");
			break;
		case 3:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"aac");
			break;
		case 4:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"adpcm");
			break;
		case 5:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"g726");
			break;
		case 6:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"alaw");
			break;
		case 7:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"mulaw");
			break;
		default:
			test_err(TAG, "invalid codec id (%d)", mTestCodec);
			break;
}
	snprintf(inputFileName_dec, MAX_FILE_PATH, "%s%s%s",
		mInputSpecPrefix, inputSuffix_dec, extendName);
	test_debug(TAG, "inputFileName_dec:%s", inputFileName_dec);
	if (mTestCodec == 3) {
		mc_audio_decode_param_t decoder;
		decoder.ff_type = MEDIA_CODEC_ID_AAC;
		snprintf(decoder.ff_codec_name, sizeof(decoder.ff_codec_name), "aacdec");
		decoder.ff_audio_open_decoder = ff_audio_aac_open_decoder;
		decoder.ff_audio_decode_frame = ff_audio_aac_decode_frm;
		decoder.ff_audio_close_decoder = ff_audio_aac_close_decoder;
		ret = hb_mm_mc_register_audio_decoder(&handle, &decoder);
		ASSERT_EQ(ret, 0);
	}
    context[1].encoder = FALSE;
	params_dec = &context[1].audio_dec_params;
	params_dec->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params_dec->packet_buf_size = 2048;
	params_dec->packet_count = 5;
	params_dec->frame_cache_size = 128;
	params_dec->frame_buf_count = 5;
	switch (g_mc_Codec_Id) {
		case 4:
			mc_flac_enc_config_t config_flac;
			context[1].codec_id = MEDIA_CODEC_ID_FLAC;
			config_flac.compression_level = 5;
			config_flac.profile = MC_FLAC_LPC_TYPE_FIXED;
			params->enc_config = &config_flac;
			break;
		case 9:
			mc_aac_enc_config_t config_aac;
			context[1].codec_id = MEDIA_CODEC_ID_AAC;
			config_aac.profile = MC_AAC_PROFILE_SSR;
			config_aac.type = MC_AAC_DATA_TYPE_ADTS;
			params->enc_config = &config_aac;
			break;
		case 8:
			mc_adpcm_enc_config_t config_adpcm;
			context[1].codec_id = MEDIA_CODEC_ID_ADPCM;
			params->enc_config = &config_adpcm;
			break;
		case 7:
			mc_g726_enc_config_t config_g726;
			context[1].codec_id = MEDIA_CODEC_ID_ADPCM_G726;
			config_g726.bit_rate = MC_G726_BPS_16K;
			params->enc_config = &config_g726;
			break;
		case 6:
			mc_alaw_enc_config_t config_alaw;
			context[1].codec_id = MEDIA_CODEC_ID_PCM_ALAW;
			params->enc_config = &config_alaw;
			break;
		case 5:
			mc_mulaw_enc_config_t config_mulaw;
			context[1].codec_id = MEDIA_CODEC_ID_PCM_MULAW;
			params->enc_config = &config_mulaw;
			break;
		default:
			test_err(TAG, "invalid codec id (%d)", g_mc_Codec_Id);
			break;
	}

	memset(&ctx[1], 0x00, sizeof(ctx[1]));
	ctx[1].inputFileName = inputFileName_dec;
	ctx[1].outputFileName = outputFileName_dec;
	ctx[1].stabilityTest = 1;
	ctx[1].duration = mTestTime;
	ctx[1].context = &context[1];
	if (mTestCodec == 2 || mTestCodec == 3) {
		pthread_create(&thread_id[1], NULL, (void* (*)(void*))do_sync_decoding_stream, &ctx[1]);
	} else {
		pthread_create(&thread_id[1], NULL, (void* (*)(void*))do_sync_decoding, &ctx[1]);
	}
    test_debug(TAG, "TestTime=%d s",mTestTime);
	test_debug(TAG, "Start decoding(%ld)!", thread_id[1]);
            
    for (int i = 0; i < 2; i++) {
        pthread_join(thread_id[i], &retVal[i]);
        test_debug(TAG, "Thread (%ld) return = %ld", thread_id[i],
            (intptr_t)retVal[i]);
    }
    
    if (mTestCodec == 3) {
		ret = hb_mm_mc_unregister_audio_decoder(handle);
		ASSERT_EQ(ret, 0);
	}
}

TEST_F(MediaCodecAudioTest, test_enc_normal) {
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	MediaCodecTestContext ctx;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE_V2;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = g_mx_bit_rate;
	params->frame_buf_count = g_mc_frame_buf_count;
	params->packet_count = g_mc_packet_count;
	params->sample_fmt = static_cast<mc_audio_sample_format_t>(g_mc_sample_fmt);
	params->sample_rate = static_cast<mc_audio_sample_rate_t>(g_mc_sample_rate);
	params->channel_layout = static_cast<mc_audio_channel_layout_t>(g_mc_channel_layout);
	params->channels = g_mc_channels;
	params->enc_config = &config;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = g_mc_input_file;
	ctx.outputFileName = g_mc_output_file;
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_dec_normal) {
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = static_cast<media_codec_id_t>(g_mc_Codec_Id);
	mc_audio_codec_dec_params_t *params;
	context.encoder = g_mc_encoder;
	params = &context.audio_dec_params;
	params->feed_mode = static_cast<mc_av_stream_feeding_mode_t>(g_mc_feed_mode);
	params->packet_buf_size = g_mc_packet_buf_size;
	params->packet_count = g_mc_packet_count;
	params->frame_cache_size = g_mc_frame_cache_size;
	params->frame_buf_count = g_mc_frame_buf_count;
	mc_adpcm_dec_config_t config;
	config.channels = g_mc_channels;
	config.sample_rate = static_cast<mc_audio_sample_rate_t>(g_mc_sample_rate);
	params->dec_config = &config;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = g_mc_input_file;
	ctx.outputFileName = g_mc_output_file;
	do_sync_decoding(&ctx);
}

}  // namespace test
}// namespace audio
}  // namespace mediaCodec
