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

void set_get_vui_timing_config_H265(media_codec_context_t* in_context, hb_s32& ret, hb_u32 num_units, hb_u32 time_scale, hb_u32 diff_one_minus1) {
	mc_video_vui_timing_params_t test;
	memset(&test, 0x00, sizeof(mc_video_vui_timing_params_t));
	mc_video_vui_timing_params_t vui_timing;
	memset(&vui_timing, 0x00, sizeof(mc_video_vui_timing_params_t));
	//Set values
	vui_timing.h265_timing.vui_num_units_in_tick = num_units;
	vui_timing.h265_timing.vui_time_scale = time_scale;
	vui_timing.h265_timing.vui_num_ticks_poc_diff_one_minus1 = diff_one_minus1;
	ret = hb_mm_mc_set_vui_timing_config(in_context, &vui_timing);
	//Get values
	EXPECT_EQ(hb_mm_mc_get_vui_timing_config(in_context, &test), (int32_t)0);
	if (!ret) {
		EXPECT_EQ(test.h265_timing.vui_num_units_in_tick, vui_timing.h265_timing.vui_num_units_in_tick);
		EXPECT_EQ(test.h265_timing.vui_time_scale, vui_timing.h265_timing.vui_time_scale);
		EXPECT_EQ(test.h265_timing.vui_num_ticks_poc_diff_one_minus1, vui_timing.h265_timing.vui_num_ticks_poc_diff_one_minus1);
	}
	return;
}

void set_get_vui_timing_config_H264(media_codec_context_t* in_context, hb_s32& ret, hb_u32 num_units, hb_u32 time_scale, hb_u32 flag) {
	mc_video_vui_timing_params_t test;
	memset(&test, 0x00, sizeof(mc_video_vui_timing_params_t));
	mc_video_vui_timing_params_t vui_timing;
	memset(&vui_timing, 0x00, sizeof(mc_video_vui_timing_params_t));
	//Set values
	vui_timing.h264_timing.vui_num_units_in_tick = num_units;
	vui_timing.h264_timing.vui_time_scale = time_scale;
	vui_timing.h264_timing.fixed_frame_rate_flag = flag;
	ret = hb_mm_mc_set_vui_timing_config(in_context, &vui_timing);
	//Get values
	EXPECT_EQ(hb_mm_mc_get_vui_timing_config(in_context, &test), (int32_t)0);
	if (!ret) {
		EXPECT_EQ(test.h264_timing.vui_num_units_in_tick, vui_timing.h264_timing.vui_num_units_in_tick);
		EXPECT_EQ(test.h264_timing.vui_time_scale, vui_timing.h264_timing.vui_time_scale);
		EXPECT_EQ(test.h264_timing.fixed_frame_rate_flag, vui_timing.h264_timing.fixed_frame_rate_flag);
	}
	return;
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_vui_timing_config_H265) {
	init_params_H265();
	// Test get_vui_timing_config after modified parameters ......
	printf("Test get_vui_timing_config after\n");
	params->rc_params.h265_cbr_params.frame_rate = 0;
	mc_video_vui_timing_params_t test1;
	memset(&test1, 0x00, sizeof(mc_video_vui_timing_params_t));
	EXPECT_EQ(hb_mm_mc_get_vui_timing_config(&context, &test1), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_vui_timing_config before initialize
	printf("Test set&get_vui_timing_config before initialize ......\n");
	params->rc_params.h265_cbr_params.frame_rate = 30;
	memset(&test1, 0x00, sizeof(mc_video_vui_timing_params_t));
	EXPECT_EQ(hb_mm_mc_get_vui_timing_config(&context, &test1), (int32_t)0);
	EXPECT_EQ(test1.h265_timing.vui_num_units_in_tick, (uint32_t)1000);
	EXPECT_EQ(test1.h265_timing.vui_time_scale, (uint32_t)params->rc_params.h265_cbr_params.frame_rate * 1000);
	EXPECT_EQ(test1.h265_timing.vui_num_ticks_poc_diff_one_minus1, (int32_t)0);

	mc_video_vui_timing_params_t vui_timing;
	memset(&vui_timing, 0x00, sizeof(mc_video_vui_timing_params_t));
	vui_timing.h265_timing.vui_num_units_in_tick = 2000;
	vui_timing.h265_timing.vui_time_scale = 50000;
	vui_timing.h265_timing.vui_num_ticks_poc_diff_one_minus1 = 1000;

	EXPECT_EQ(hb_mm_mc_set_vui_timing_config(&context, &vui_timing), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	mc_video_vui_timing_params_t test2;
	memset(&test2, 0x00, sizeof(mc_video_vui_timing_params_t));
	EXPECT_EQ(hb_mm_mc_set_vui_timing_config(NULL, &vui_timing), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_vui_timing_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_vui_timing_config(NULL, &test2), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_vui_timing_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_vui_timing_config(&context, &vui_timing), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_get_vui_timing_config(&context, &test2), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;
	hb_s32 set_ret;
	// Test set&get_vui_timing_config after initialize
	printf("Test set&get_vui_timing_config after initialize ......\n");
	set_get_vui_timing_config_H265(&context, set_ret, 1000, 30000, 2000);
	EXPECT_EQ(set_ret, 0);

	set_get_vui_timing_config_H265(&context, set_ret, 2000, 50000, 1000);
	EXPECT_EQ(set_ret, 0);
	// Test set&get_vui_timing_config after configure
	printf("Test set&get_vui_timing_config after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_vui_timing_config_H265(&context, set_ret, 3000, 70000, 2000);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_vui_timing_config again
	printf("Test set&get_vui_timing_config again ......\n");
	set_get_vui_timing_config_H265(&context, set_ret, 2000, 50000, 1000);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_vui_timing_config after start
	printf("Test set&get_vui_timing_config after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	set_get_vui_timing_config_H265(&context, set_ret, -1, 50000, 1000);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_vui_timing_config_H265(&context, set_ret, 2147483648, 50000, 1000);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_vui_timing_config after pause
	printf("Test set&get_vui_timing_config after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	set_get_vui_timing_config_H265(&context, set_ret, 2000, -1, 1000);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_vui_timing_config_H265(&context, set_ret, 2000, 2147483648, 1000);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_vui_timing_config after stop
	printf("Test set&get_vui_timing_config after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	set_get_vui_timing_config_H265(&context, set_ret, 2000, 50000, -1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_vui_timing_config_H265(&context, set_ret, 2000, 50000, 2147483647);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_vui_timing_config after release
	printf("Test set&get_vui_timing_config after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	set_get_vui_timing_config_H265(&context, set_ret, 2000, 50000, 1000);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test decoding 
	init_dec_params_H265();
	printf("Test set&get_vui_timing_config when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_vui_timing_config(&context, &vui_timing), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_get_vui_timing_config(&context, &test2), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);

}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_vui_timing_config_H264) {
	init_params_H264();
	// Test get_vui_timing_config after modified parameters ......
	printf("Test get_vui_timing_config after\n");
	params->rc_params.h264_cbr_params.frame_rate = 0;
	mc_video_vui_timing_params_t test1;
	memset(&test1, 0x00, sizeof(mc_video_vui_timing_params_t));
	EXPECT_EQ(hb_mm_mc_get_vui_timing_config(&context, &test1), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_vui_timing_config before initialize
	printf("Test set&get_vui_timing_config before initialize ......\n");
	params->rc_params.h264_cbr_params.frame_rate = 30;
	memset(&test1, 0x00, sizeof(mc_video_vui_timing_params_t));
	EXPECT_EQ(hb_mm_mc_get_vui_timing_config(&context, &test1), (int32_t)0);
	EXPECT_EQ(test1.h264_timing.vui_num_units_in_tick, (uint32_t)1000);
	EXPECT_EQ(test1.h264_timing.vui_time_scale, (uint32_t)params->rc_params.h264_cbr_params.frame_rate * 1000);
	EXPECT_EQ(test1.h264_timing.fixed_frame_rate_flag, (uint32_t)1);

	mc_video_vui_timing_params_t vui_timing;
	memset(&vui_timing, 0x00, sizeof(mc_video_vui_timing_params_t));
	vui_timing.h264_timing.vui_num_units_in_tick = 2000;
	vui_timing.h264_timing.vui_time_scale = 50000;
	vui_timing.h264_timing.fixed_frame_rate_flag = 1;

	EXPECT_EQ(hb_mm_mc_set_vui_timing_config(&context, &vui_timing), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	mc_video_vui_timing_params_t test2;
	memset(&test2, 0x00, sizeof(mc_video_vui_timing_params_t));
	EXPECT_EQ(hb_mm_mc_set_vui_timing_config(NULL, &vui_timing), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_vui_timing_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_vui_timing_config(NULL, &test2), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_vui_timing_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_vui_timing_config(&context, &vui_timing), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_get_vui_timing_config(&context, &test2), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;
	hb_s32 set_ret;
	// Test set&get_vui_timing_config after initialize
	printf("Test set&get_vui_timing_config after initialize ......\n");
	set_get_vui_timing_config_H264(&context, set_ret, 1000, 30000, 1);
	EXPECT_EQ(set_ret, 0);

	set_get_vui_timing_config_H264(&context, set_ret, 2000, 50000, 1);
	EXPECT_EQ(set_ret, 0);
	// Test set&get_vui_timing_config after configure
	printf("Test set&get_vui_timing_config after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_vui_timing_config_H264(&context, set_ret, 3000, 70000, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_vui_timing_config again
	printf("Test set&get_vui_timing_config again ......\n");
	set_get_vui_timing_config_H264(&context, set_ret, 2000, 50000, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_vui_timing_config after start
	printf("Test set&get_vui_timing_config after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	set_get_vui_timing_config_H264(&context, set_ret, -1, 50000, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_vui_timing_config_H264(&context, set_ret, 2147483648, 50000, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_vui_timing_config after pause
	printf("Test set&get_vui_timing_config after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	set_get_vui_timing_config_H264(&context, set_ret, 2000, -1, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_vui_timing_config_H264(&context, set_ret, 2000, 2147483648, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_vui_timing_config_H264(&context, set_ret, 2000, 50000, -1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_vui_timing_config_H264(&context, set_ret, 2000, 50000, 2);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_vui_timing_config after stop
	printf("Test set&get_vui_timing_config after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	set_get_vui_timing_config_H264(&context, set_ret, 2000, 50000, -1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_vui_timing_config_H264(&context, set_ret, 2000, 50000, 2);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_vui_timing_config after release
	printf("Test set&get_vui_timing_config after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	set_get_vui_timing_config_H264(&context, set_ret, 2000, 50000, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test decoding
	init_dec_params_H264();
	printf("Test set&get_vui_timing_config when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_vui_timing_config(&context, &vui_timing), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_get_vui_timing_config(&context, &test2), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);

}