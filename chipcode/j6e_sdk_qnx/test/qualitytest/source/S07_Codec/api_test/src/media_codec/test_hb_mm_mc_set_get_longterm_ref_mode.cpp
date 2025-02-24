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

void set_get_longterm_ref_mode(media_codec_context_t* context, hb_s32& ret, hb_u32 use_longterm, hb_u32 using_period, hb_u32 period) {
	mc_video_longterm_ref_mode_t ref_mode;
	memset(&ref_mode, 0x00, sizeof(mc_video_longterm_ref_mode_t));
	mc_video_longterm_ref_mode_t test;
	memset(&test, 0x00, sizeof(mc_video_longterm_ref_mode_t));
	//Set values
	ref_mode.use_longterm = use_longterm;
	ref_mode.longterm_pic_using_period = using_period;
	ref_mode.longterm_pic_period = period;
	ret = hb_mm_mc_set_longterm_ref_mode(context, &ref_mode);
	//Get values
	EXPECT_EQ(hb_mm_mc_get_longterm_ref_mode(context, &test), (int32_t)0);
	if (!ret) {
		EXPECT_EQ(test.use_longterm, ref_mode.use_longterm);
		EXPECT_EQ(test.longterm_pic_using_period, ref_mode.longterm_pic_using_period);
		EXPECT_EQ(test.longterm_pic_period, ref_mode.longterm_pic_period);
	}
	return;
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_longterm_ref_mode_H265) {
	init_params_H265();

	// Test get_longterm & set_longterm before initialize
	printf("Test before initialize ......\n");
	mc_video_longterm_ref_mode_t test1;
	memset(&test1, 0x00, sizeof(mc_video_longterm_ref_mode_t));
	EXPECT_EQ(hb_mm_mc_get_longterm_ref_mode(&context, &test1), (int32_t)0);
	EXPECT_EQ(test1.use_longterm, (uint32_t)FALSE);
	EXPECT_EQ(test1.longterm_pic_using_period, (uint32_t)0);
	EXPECT_EQ(test1.longterm_pic_period, (uint32_t)0);

	mc_video_longterm_ref_mode_t ref_mode;
	memset(&ref_mode, 0x00, sizeof(mc_video_longterm_ref_mode_t));
	EXPECT_EQ(hb_mm_mc_set_longterm_ref_mode(&context, &ref_mode), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	//
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	mc_video_longterm_ref_mode_t test_0;
	EXPECT_EQ(hb_mm_mc_set_longterm_ref_mode(NULL, &ref_mode), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_longterm_ref_mode(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_longterm_ref_mode(NULL, &test_0), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_longterm_ref_mode(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_longterm_ref_mode(&context, &ref_mode), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_get_longterm_ref_mode(&context, &test_0), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	// Test set_longterm & get_longterm after initialize
	printf("Test after initialize ......\n");
	int32_t set_ret;
	set_get_longterm_ref_mode(&context, set_ret, 1, 20, 30);
	EXPECT_EQ(set_ret, 0);

	// Test get_longterm & set_longterm after configure
	printf("Test after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_longterm_ref_mode(&context, set_ret, 1, 40, 50);
	EXPECT_EQ(set_ret, 0);

	// Test again
	printf("Test again ......\n");
	set_get_longterm_ref_mode(&context, set_ret, 1, 40, 50);
	EXPECT_EQ(set_ret, 0);

	// Test set_longterm & get_longterm after start
	printf("Test after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);

	//Test use_longterm = -1,2
	set_get_longterm_ref_mode(&context, set_ret, -1, 10, 80);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_longterm_ref_mode(&context, set_ret, 2, 10, 80);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	set_get_longterm_ref_mode(&context, set_ret, 1, 10, 80);
	EXPECT_EQ(set_ret, 0);

	// Test use_longterm = 0
	set_get_longterm_ref_mode(&context, set_ret, 0, 10, 80);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test period < 0
	set_get_longterm_ref_mode(&context, set_ret, 1, -1, -1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set_longterm & get_longterm after pause
	printf("Test after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	set_get_longterm_ref_mode(&context, set_ret, 1, 50, 30);
	EXPECT_EQ(set_ret, 0);

	// Test set_longterm & get_longterm after stop
	printf("Test after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	set_get_longterm_ref_mode(&context, set_ret, 1, 10, 80);
	EXPECT_EQ(set_ret, 0);

	// Test set_longterm & get_longterm after release
	printf("Test after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	set_get_longterm_ref_mode(&context, set_ret, 1, 20, 70);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test decoding 
	init_dec_params_H265();
	printf("Test set&get_longterm when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_longterm_ref_mode(&context, &ref_mode), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_get_longterm_ref_mode(&context, &test_0), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
