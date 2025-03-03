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


TEST_F(MediaCodecTest, test_hb_mm_mc_set_callback_H265) {
	init_params_H265();

	media_codec_callback_t userCb;
	userCb.on_input_buffer_available = on_encoder_input_buffer_available_api;
	userCb.on_output_buffer_available = on_encoder_output_buffer_available_api;
	userCb.on_media_codec_message = on_encoder_media_codec_message;
	AsyncMediaCtx asyncCtx;
	memset(&asyncCtx, 0x00, sizeof(AsyncMediaCtx));
	asyncCtx.ctx = &context;

	// Test before initialization
	printf("Test before initialization ......\n");
	EXPECT_EQ(hb_mm_mc_set_callback(&context, &userCb, &asyncCtx),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_set_callback(NULL, &userCb, &asyncCtx),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_callback(&context, NULL, &asyncCtx),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_callback(&context, &userCb, NULL),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test normal case
	printf("Test normal case ......\n");
	EXPECT_EQ(hb_mm_mc_set_callback(&context, &userCb, &asyncCtx),
		(int32_t)0);

	// Test set_callback again
	printf("Test set_callback again ......\n");
	EXPECT_EQ(hb_mm_mc_set_callback(&context, &userCb, &asyncCtx),
		(int32_t)0);
	asyncCtx.lastStream = FALSE;
	EXPECT_EQ(hb_mm_mc_set_callback(&context, &userCb, &asyncCtx),
		(int32_t)0);

	// Test modified instance_index
	printf("Test modified instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_callback(&context, &userCb, &asyncCtx),
		(int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	//Test after configure
	printf("Test after configure ......\n");
	asyncCtx.lastStream = FALSE;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_callback(&context, &userCb, &asyncCtx),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	//Test after start
	printf("Test after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_callback(&context, &userCb, &asyncCtx),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	//Test after pause
	printf("Test after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_callback(&context, &userCb, &asyncCtx),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	//Test after stop
	printf("Test after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_callback(&context, &userCb, &asyncCtx),
		(int32_t)0);

	//Test after release
	printf("Test after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_callback(&context, &userCb, &asyncCtx),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
}
