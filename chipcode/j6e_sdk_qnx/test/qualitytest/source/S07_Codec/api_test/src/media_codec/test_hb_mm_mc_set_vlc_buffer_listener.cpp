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
#define TAG "[MediaCodecTest]"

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

static void on_vlc_buffer_message(hb_ptr userdata, hb_s32* vlc_buf) {
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)userdata;
	ASSERT_NE(vlc_buf, nullptr);
	ASSERT_NE(ctx, nullptr);
	ASSERT_GE(ctx->vlc_buf_size, 0);
	printf("%s %s VLC Buffer size = %d; Reset to %d.\n", TAG, __FUNCTION__,
			*vlc_buf, ctx->vlc_buf_size);

	*vlc_buf = ctx->vlc_buf_size;
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_vlc_buffer_listener_H265) {
	init_params_H265();
	media_codec_callback_t callback;
	memset(&callback, 0x00, sizeof(media_codec_callback_t));
	callback.on_vlc_buffer_message = on_vlc_buffer_message;
	MediaCodecTestContext ctx;
	//Test set_vlc_buffer_listener before initialize
	printf("Test set_vlc_buffer_listener before initialize ......\n");
	EXPECT_EQ(hb_mm_mc_set_vlc_buffer_listener(&context,  &callback, &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_set_vlc_buffer_listener(NULL, &callback, &ctx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	//EXPECT_EQ(hb_mm_mc_set_vlc_buffer_listener(&context, NULL, ctx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS); //[0,3]
	EXPECT_EQ(hb_mm_mc_set_vlc_buffer_listener(&context, &callback, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_vlc_buffer_listener(&context, &callback, &ctx), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	// Test set_vlc_buffer_listener after initialize
	printf("Test set_vlc_buffer_listener after initialize ......\n");
	EXPECT_EQ(hb_mm_mc_set_vlc_buffer_listener(&context, &callback, &ctx), (int32_t)0);

	// Test set_vlc_buffer_listener again
	printf("Test set_vlc_buffer_listener again ......\n");
	EXPECT_EQ(hb_mm_mc_set_vlc_buffer_listener(&context, &callback, &ctx), (int32_t)0);

	// Test set_vlc_buffer_listener after configure
	printf("Test set_vlc_buffer_listener after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_vlc_buffer_listener(&context, &callback, &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set_vlc_buffer_listener after start
	printf("Test set_vlc_buffer_listener after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_vlc_buffer_listener(&context, &callback, &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set_vlc_buffer_listener after pause
	printf("Test set_vlc_buffer_listener after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_vlc_buffer_listener(&context, &callback, &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set_vlc_buffer_listener after stop
	printf("Test set_vlc_buffer_listener after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_vlc_buffer_listener(&context, &callback, &ctx), (int32_t)0);

	// Test set_vlc_buffer_listener after release
	printf("Test set_vlc_buffer_listener after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_vlc_buffer_listener(&context, &callback, &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test decoding
	init_dec_params_H265();
	printf("Test set_vlc_buffer_listener when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_vlc_buffer_listener(&context, &callback, &ctx), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
