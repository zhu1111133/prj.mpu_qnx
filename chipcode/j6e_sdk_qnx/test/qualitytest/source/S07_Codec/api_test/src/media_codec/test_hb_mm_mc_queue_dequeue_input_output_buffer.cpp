/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*  \file   media_codec_api_gtest_j5.cpp
*  \brief  test codec api
*  \author jinkai.shen
*  \date   2023.09.20
*/

#include <iostream>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <gtest/gtest.h>

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */
#include "libswresample/swresample.h"
#include "libavutil/frame.h"
#include "libavformat/avformat.h"
#include "libavcodec/avcodec.h"
#ifdef __cplusplus
}
#endif  /* __cplusplus */

#include "common.h"

using namespace ::testing;

class MediaCodecTest :public testing::Test {
protected:
	static void SetUpTestCase() {
		std::cout << "Setup MediaCodecTest test case" << std::endl;
	}

	static void TearDownTestCase() {
		std::cout << "Tear down MediaCodecTest test case" << std::endl;
	}

	virtual void SetUp() {
		mOutputPrefix = G_OUTPUT_PREFIX;
		mInputPrefix = G_VIDEO_INPUT_PREFIX;
		mJpegInputPrefix = G_JPEG_INPUT_PREFIX;
		mMjpegInputPrefix = G_JPEG_INPUT_PREFIX;
		mOutputSpecPrefix = G_VIDEO_OUTPUT_SPEC_PREFIX;
		mInputSpecPrefix = G_VIDEO_INPUT_SPEC_PREFIX;
	}

	virtual void TearDown() {
	}

public:
	uint32_t mCoreIdx;
	const char* mOutputPrefix;
	const char* mInputPrefix;
	const char* mOutputSpecPrefix;
	const char* mInputSpecPrefix;
	const char* mJpegInputPrefix;
	const char* mMjpegInputPrefix;
};


void queue_dequeue_input_output_buffer(media_codec_context_t* context, media_codec_buffer_t* inputBuffer,
	media_codec_buffer_t* outputBuffer) {
	EXPECT_EQ(hb_mm_mc_queue_input_buffer(context, inputBuffer, -1),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_queue_output_buffer(context, outputBuffer, 10000),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_dequeue_input_buffer(context, inputBuffer, 10000),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_dequeue_output_buffer(context, outputBuffer, NULL, -1),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	return;
}
TEST_F(MediaCodecTest, test_hb_mm_mc_queue_dequeue_input_output_buffer_H265) {
	FILE* outputFp;
	FILE* inputFp;
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_640x480.h265";
	char inputSuffix[MAX_FILE_PATH] = "input_640x480_yuv420p.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	printf("%s\n", inputFileName);
	init_params_H265();

	outputFp = fopen(outputFileName, "wb");
	ASSERT_NE(outputFp, nullptr);
	inputFp = fopen(inputFileName, "rb");
	ASSERT_NE(inputFp, nullptr);

	media_codec_buffer_t inputBuffer;
	memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
	media_codec_buffer_t outputBuffer;
	memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
	// Test before initialization
	printf("Test before initialization ......\n");
	queue_dequeue_input_output_buffer(&context, &inputBuffer, &outputBuffer);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	// Test after initialization
	printf("Test after initialization ......\n");
	queue_dequeue_input_output_buffer(&context, &inputBuffer, &outputBuffer);

	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	// Test after configure
	printf("Test after configure ......\n");
	queue_dequeue_input_output_buffer(&context, &inputBuffer, &outputBuffer);

	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);

	//Test invalid parameters
	printf("Test invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_queue_input_buffer(NULL, &inputBuffer, -1),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_queue_input_buffer(&context, NULL, -1),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	EXPECT_EQ(hb_mm_mc_queue_output_buffer(NULL, &outputBuffer, -1),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_queue_output_buffer(&context, NULL, -1),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	EXPECT_EQ(hb_mm_mc_dequeue_input_buffer(NULL, &inputBuffer, -1),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_dequeue_input_buffer(&context, NULL, -1),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	EXPECT_EQ(hb_mm_mc_dequeue_output_buffer(NULL, &outputBuffer, NULL, -1),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_dequeue_output_buffer(&context, NULL, NULL, -1),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_queue_input_buffer(&context, &inputBuffer, -1),
		(int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_queue_output_buffer(&context, &outputBuffer, -1),
		(int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_dequeue_input_buffer(&context, &inputBuffer, -1),
		(int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_dequeue_output_buffer(&context, &outputBuffer, NULL, -1),
		(int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);

	context.instance_index = tmp;

	//Test normal case
	printf("Test normal case ......\n");
	for (hb_u32 i = 0; i < params->frame_buf_count; i++) {
		ASSERT_EQ(hb_mm_mc_dequeue_input_buffer(&context, &inputBuffer, 10000),
			(int32_t)0);
		int ret = fread(inputBuffer.vframe_buf.vir_ptr[0], 1,
			inputBuffer.vframe_buf.size, inputFp);
		if (ret <= 0) {
			ret = fseek(inputFp, 0, SEEK_SET);
			ASSERT_EQ(ret, 0);
		}
		EXPECT_EQ(hb_mm_mc_queue_input_buffer(&context, &inputBuffer, 10000),
			(int32_t)0);
	}
	for (hb_u32 i = 0; i < params->frame_buf_count; i++) {
		ASSERT_EQ(hb_mm_mc_dequeue_output_buffer(&context, &outputBuffer, NULL, 10000),
			(int32_t)0);
		fwrite(outputBuffer.vstream_buf.vir_ptr, 1,
			outputBuffer.vstream_buf.size, outputFp);
		EXPECT_EQ(hb_mm_mc_queue_output_buffer(&context, &outputBuffer, 10000),
			(int32_t)0);
	}
	//Test after pause
	printf("Test after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	queue_dequeue_input_output_buffer(&context, &inputBuffer, &outputBuffer);
	//Test after stop
	printf("Test after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	queue_dequeue_input_output_buffer(&context, &inputBuffer, &outputBuffer);
	//Test after release
	printf("Test after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	queue_dequeue_input_output_buffer(&context, &inputBuffer, &outputBuffer);

	if (inputFp) {
		fclose(inputFp);
	}
	if (outputFp) {
		fclose(outputFp);
	}
}
