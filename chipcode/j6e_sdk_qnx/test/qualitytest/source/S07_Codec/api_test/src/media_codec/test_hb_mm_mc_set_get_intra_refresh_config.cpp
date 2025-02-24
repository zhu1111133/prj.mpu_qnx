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


void set_get_intra_refresh_config(media_codec_context_t* context, hb_s32& ret,
	hb_s32 refresh_mode, hb_u32 refresh_arg) {
	mc_video_intra_refresh_params_t intra_ref;
	memset(&intra_ref, 0x00, sizeof(mc_video_intra_refresh_params_t));
	mc_video_intra_refresh_params_t test;
	memset(&test, 0x00, sizeof(mc_video_intra_refresh_params_t));
	//Set values
	intra_ref.intra_refresh_mode = refresh_mode;
	intra_ref.intra_refresh_arg = refresh_arg;
	ret = hb_mm_mc_set_intra_refresh_config(context, &intra_ref);
	//Get values
	EXPECT_EQ(hb_mm_mc_get_intra_refresh_config(context, &test), (int32_t)0);
	if (!ret) {
		EXPECT_EQ(test.intra_refresh_mode, intra_ref.intra_refresh_mode);
		EXPECT_EQ(test.intra_refresh_arg, intra_ref.intra_refresh_arg);
	}
	return;
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_intra_refresh_config_H265) {
	init_params_H265();
	// Test set&get_intra_refresh_config before initialize
	printf("Test before initialize ......\n");
	mc_video_intra_refresh_params_t test1;
	memset(&test1, 0x00, sizeof(mc_video_intra_refresh_params_t));
	EXPECT_EQ(hb_mm_mc_get_intra_refresh_config(&context, &test1), (int32_t)0);
	EXPECT_EQ(test1.intra_refresh_mode, (int32_t)FALSE);
	EXPECT_EQ(test1.intra_refresh_arg, (uint32_t)0);

	mc_video_intra_refresh_params_t intra_ref;
	memset(&intra_ref, 0x00, sizeof(mc_video_intra_refresh_params_t));
	EXPECT_EQ(hb_mm_mc_set_intra_refresh_config(&context, &intra_ref), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	mc_video_intra_refresh_params_t test_0;
	EXPECT_EQ(hb_mm_mc_set_intra_refresh_config(NULL, &intra_ref), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_intra_refresh_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_intra_refresh_config(NULL, &test_0), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_intra_refresh_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_intra_refresh_config(&context, &intra_ref), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_get_intra_refresh_config(&context, &test_0), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;
	hb_s32 set_ret;
	// Test set&get_intra_refresh_config after initialize
	printf("Test after initialize ......\n");
	set_get_intra_refresh_config(&context, set_ret, 1, 20);
	EXPECT_EQ(set_ret, 0);

	// Test again
	printf("Test again ......\n");
	set_get_intra_refresh_config(&context, set_ret, 2, 60);
	EXPECT_EQ(set_ret, 0);

	// Test invalid Params
	set_get_intra_refresh_config(&context, set_ret, 1, -1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_intra_refresh_config(&context, set_ret, -1, 30);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_intra_refresh_config(&context, set_ret, 1, 25);//just for H265
	EXPECT_EQ(set_ret, 0);

	// Test set&get_intra_refresh_config after configure
	printf("Test after configure......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_intra_refresh_config(&context, set_ret, 2, 60);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_intra_refresh_config after start
	printf("Test after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	set_get_intra_refresh_config(&context, set_ret, -1, 20);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_intra_refresh_config(&context, set_ret, 5, 20);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_intra_refresh_config after pause
	printf("Test after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	set_get_intra_refresh_config(&context, set_ret, 0, 10);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_intra_refresh_config after stop
	printf("Test after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	set_get_intra_refresh_config(&context, set_ret, 3, 30);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_intra_refresh_config after release
	printf("Test after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	set_get_intra_refresh_config(&context, set_ret, 2, 50);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test decoding 
	init_dec_params_H265();
	printf("Test set&get_intra_refresh_config when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_intra_refresh_config(&context, &intra_ref), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_get_intra_refresh_config(&context, &test_0), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
