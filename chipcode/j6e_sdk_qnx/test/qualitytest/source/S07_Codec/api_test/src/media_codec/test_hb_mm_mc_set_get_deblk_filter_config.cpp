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


void set_get_deblk_filter_config_H265(media_codec_context_t* in_context, hb_s32& ret, hb_u32 disable_flag, hb_s32 beta,
	hb_s32 tc, hb_u32 enabled_flag) {
	mc_video_deblk_filter_params_t deblk_flt;
	memset(&deblk_flt, 0x00, sizeof(mc_video_deblk_filter_params_t));
	mc_video_deblk_filter_params_t test;
	memset(&test, 0x00, sizeof(mc_video_deblk_filter_params_t));
	//Set Values
	deblk_flt.h265_deblk.slice_deblocking_filter_disabled_flag = disable_flag;
	deblk_flt.h265_deblk.slice_beta_offset_div2 = beta;
	deblk_flt.h265_deblk.slice_tc_offset_div2 = tc;
	deblk_flt.h265_deblk.slice_loop_filter_across_slices_enabled_flag = enabled_flag;
	ret = hb_mm_mc_set_deblk_filter_config(in_context, &deblk_flt);

	//Get Values
	EXPECT_EQ(hb_mm_mc_get_deblk_filter_config(in_context, &test), 0);
	if (!ret) {
		EXPECT_EQ(test.h265_deblk.slice_deblocking_filter_disabled_flag, deblk_flt.h265_deblk.slice_deblocking_filter_disabled_flag);
		EXPECT_EQ(test.h265_deblk.slice_beta_offset_div2, deblk_flt.h265_deblk.slice_beta_offset_div2);
		EXPECT_EQ(test.h265_deblk.slice_tc_offset_div2, deblk_flt.h265_deblk.slice_tc_offset_div2);
		EXPECT_EQ(test.h265_deblk.slice_loop_filter_across_slices_enabled_flag, deblk_flt.h265_deblk.slice_loop_filter_across_slices_enabled_flag);
	}
	return;
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_deblk_filter_config_H265) {
	init_params_H265();

	// Test set&get_deblk_filter_config before initialize
	printf("Test set&get_deblk_filter_config before initialize ......\n");
	mc_video_deblk_filter_params_t test1;
	memset(&test1, 0x00, sizeof(mc_video_deblk_filter_params_t));
	EXPECT_EQ(hb_mm_mc_get_deblk_filter_config(&context, &test1), (int32_t)0);
	EXPECT_EQ(test1.h265_deblk.slice_deblocking_filter_disabled_flag, (uint32_t)0);
	EXPECT_EQ(test1.h265_deblk.slice_beta_offset_div2, (int32_t)0);
	EXPECT_EQ(test1.h265_deblk.slice_tc_offset_div2, (int32_t)0);
	EXPECT_EQ(test1.h265_deblk.slice_loop_filter_across_slices_enabled_flag, (uint32_t)1);

	mc_video_deblk_filter_params_t deblk_flt;
	memset(&deblk_flt, 0x00, sizeof(mc_video_deblk_filter_params_t));
	deblk_flt.h265_deblk.slice_deblocking_filter_disabled_flag = 1;
	deblk_flt.h265_deblk.slice_beta_offset_div2 = 6;
	deblk_flt.h265_deblk.slice_tc_offset_div2 = -6;
	deblk_flt.h265_deblk.slice_loop_filter_across_slices_enabled_flag = 1;
	EXPECT_EQ(hb_mm_mc_set_deblk_filter_config(&context, &deblk_flt), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	mc_video_deblk_filter_params_t test2;
	memset(&test2, 0x00, sizeof(mc_video_deblk_filter_params_t));
	EXPECT_EQ(hb_mm_mc_set_deblk_filter_config(NULL, &deblk_flt), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_deblk_filter_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_deblk_filter_config(NULL, &test2), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_deblk_filter_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_deblk_filter_config(&context, &deblk_flt), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_get_deblk_filter_config(&context, &test2), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;
	hb_s32 set_ret;
	// Test set&get_deblk_filter_config after initialize
	printf("Test set&get_deblk_filter_config after initialize ......\n");
	set_get_deblk_filter_config_H265(&context, set_ret, 1, 6, -6, 1);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_deblk_filter_config after configure
	printf("Test set&get_deblk_filter_config after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_deblk_filter_config_H265(&context, set_ret, 0, 3, -4, 0);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_deblk_filter_config again
	printf("Test set&get_deblk_filter_config again ......\n");
	set_get_deblk_filter_config_H265(&context, set_ret, 0, 3, -4, 0);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_deblk_filter_config after start
	printf("Test set&get_deblk_filter_config after star ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	set_get_deblk_filter_config_H265(&context, set_ret, -1, 3, -4, 0);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_deblk_filter_config_H265(&context, set_ret, 3, 3, -4, 0);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	deblk_flt.h264_deblk.slice_alpha_c0_offset_div2= -7;
	EXPECT_EQ(hb_mm_mc_set_deblk_filter_config(&context, &deblk_flt), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS );
	deblk_flt.h264_deblk.slice_alpha_c0_offset_div2= 7;
	EXPECT_EQ(hb_mm_mc_set_deblk_filter_config(&context, &deblk_flt), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS );
	set_get_deblk_filter_config_H265(&context, set_ret, -1, 2, -5, 0);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_deblk_filter_config_H265(&context, set_ret, 2, 2, -5, 0);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_deblk_filter_config_H265(&context, set_ret, 1, 2, -5, -1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_deblk_filter_config_H265(&context, set_ret, 1, 2, -5, 2);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_deblk_filter_config after pause
	printf("Test set&get_deblk_filter_config after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	set_get_deblk_filter_config_H265(&context, set_ret, 1, -7, -3, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_deblk_filter_config_H265(&context, set_ret, 1, 7, -3, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_deblk_filter_config_H265(&context, set_ret, 1, 3, -7, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_deblk_filter_config_H265(&context, set_ret, 1, 3, 7, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_rate_control_config after stop
	printf("Test set&get_rate_control_config after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	set_get_deblk_filter_config_H265(&context, set_ret, 1, 2, -5, 1);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_deblk_filter_config after release
	printf("Test set&get_deblk_filter_config after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	set_get_deblk_filter_config_H265(&context, set_ret, 1, 2, -5, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test decoding 
	init_dec_params_H265();
	printf("Test set&get_deblk_filter_config when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_deblk_filter_config(&context, &deblk_flt), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_get_deblk_filter_config(&context, &test2), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
