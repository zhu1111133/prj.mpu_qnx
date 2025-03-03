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


void set_get_vui_config_H265(media_codec_context_t* context, hb_s32& ret, mc_video_vui_params_t* userdata) {
	mc_video_vui_params_t vui_params;
	memset(&vui_params, 0x00, sizeof(mc_video_vui_params_t));
	mc_video_vui_params_t test;
	memset(&test, 0x00, sizeof(mc_video_vui_params_t));
	//Set values
	vui_params.h265_vui = userdata->h265_vui;
	ret = hb_mm_mc_set_vui_config(context, &vui_params);
	//Get values
	EXPECT_EQ(hb_mm_mc_get_vui_config(context, &test), (int32_t)0);
	if (!ret) {
		EXPECT_EQ(test.h265_vui.aspect_ratio_info_present_flag, vui_params.h265_vui.aspect_ratio_info_present_flag);
		EXPECT_EQ(test.h265_vui.aspect_ratio_idc, vui_params.h265_vui.aspect_ratio_idc);
		EXPECT_EQ(test.h265_vui.sar_width, vui_params.h265_vui.sar_width);
		EXPECT_EQ(test.h265_vui.sar_height, vui_params.h265_vui.sar_height);
		EXPECT_EQ(test.h265_vui.overscan_info_present_flag, vui_params.h265_vui.overscan_info_present_flag);
		EXPECT_EQ(test.h265_vui.overscan_appropriate_flag, vui_params.h265_vui.overscan_appropriate_flag);
		EXPECT_EQ(test.h265_vui.video_signal_type_present_flag, vui_params.h265_vui.video_signal_type_present_flag);
		EXPECT_EQ(test.h265_vui.video_format, vui_params.h265_vui.video_format);
		EXPECT_EQ(test.h265_vui.video_full_range_flag, vui_params.h265_vui.video_full_range_flag);
		EXPECT_EQ(test.h265_vui.colour_description_present_flag, vui_params.h265_vui.colour_description_present_flag);
		EXPECT_EQ(test.h265_vui.colour_primaries, vui_params.h265_vui.colour_primaries);
		EXPECT_EQ(test.h265_vui.transfer_characteristics, vui_params.h265_vui.transfer_characteristics);
		EXPECT_EQ(test.h265_vui.matrix_coefficients, vui_params.h265_vui.matrix_coefficients);
		EXPECT_EQ(test.h265_vui.vui_timing_info_present_flag, vui_params.h265_vui.vui_timing_info_present_flag);
		EXPECT_EQ(test.h265_vui.vui_num_units_in_tick, vui_params.h265_vui.vui_num_units_in_tick);
		EXPECT_EQ(test.h265_vui.vui_time_scale, vui_params.h265_vui.vui_time_scale);
		EXPECT_EQ(test.h265_vui.vui_poc_proportional_to_timing_flag, vui_params.h265_vui.vui_poc_proportional_to_timing_flag);
		EXPECT_EQ(test.h265_vui.vui_num_ticks_poc_diff_one_minus1, vui_params.h265_vui.vui_num_ticks_poc_diff_one_minus1);
		EXPECT_EQ(test.h265_vui.bitstream_restriction_flag, vui_params.h265_vui.bitstream_restriction_flag);
	}
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_vui_config_get_H265) {
	init_params_H265();
	// Test before initialize
	printf("Test set&get_vui_config before initialize ......\n");
	mc_video_vui_params_t test;
	memset(&test, 0x00, sizeof(mc_video_vui_params_t));
	EXPECT_EQ(hb_mm_mc_get_vui_config(&context, &test), (int32_t)0);
	EXPECT_EQ(test.h265_vui.aspect_ratio_idc, (int32_t)1);
	EXPECT_EQ(test.h265_vui.vui_num_units_in_tick, (uint32_t)1000);

	mc_video_vui_params_t vui_params;
	memset(&vui_params, 0x00, sizeof(mc_video_vui_params_t));
	vui_params = test;
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_set_vui_config(NULL, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_vui_config(NULL, &test), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_vui_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_get_vui_config(&context, &test), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	// Test set invalid parameters
	printf("Test set_vui_config with invalid parameters ......\n");
	vui_params.h265_vui.aspect_ratio_info_present_flag = -1; //[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.aspect_ratio_info_present_flag = 2;
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.aspect_ratio_info_present_flag = 0;
	vui_params.h265_vui.sar_width = 0;//(0,65535]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	//    vui_params.h265_vui.sar_width = 65536;//(0,65535]
	//    EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.sar_width = 1;
	vui_params.h265_vui.sar_height = 0;//(0,65535]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	//    vui_params.h265_vui.sar_height = 65536;//(0,65535]
	//    EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.sar_height = 1;
	vui_params.h265_vui.overscan_info_present_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.overscan_info_present_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.overscan_info_present_flag = 1;
	vui_params.h265_vui.overscan_appropriate_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.overscan_appropriate_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.overscan_appropriate_flag = 1;
	vui_params.h265_vui.video_signal_type_present_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.video_signal_type_present_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.video_signal_type_present_flag = 1;
	vui_params.h265_vui.video_format = -1;//[0,7]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.video_format = 8;//[0,7]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.video_format = 1;
	vui_params.h265_vui.video_full_range_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.video_full_range_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.video_full_range_flag = 1;
	vui_params.h265_vui.colour_description_present_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.colour_description_present_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.colour_description_present_flag = 1;
	vui_params.h265_vui.vui_timing_info_present_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.vui_timing_info_present_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.vui_timing_info_present_flag = 1;
	vui_params.h265_vui.vui_num_units_in_tick = -1;//[0,2^31 - 1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.vui_num_units_in_tick = 2147483648;//[0,2^31 - 1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.vui_num_units_in_tick = 1;
	vui_params.h265_vui.vui_time_scale = -1;//[0,2^31 - 1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.vui_time_scale = 2147483648;//[0,2^31 - 1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.vui_time_scale = 1;
	vui_params.h265_vui.vui_num_ticks_poc_diff_one_minus1 = -1;//[0,2^31 - 2]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.vui_num_ticks_poc_diff_one_minus1 = 2147483648;//[0,2^31 - 2]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.vui_num_ticks_poc_diff_one_minus1 = 1;
	vui_params.h265_vui.vui_poc_proportional_to_timing_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.vui_poc_proportional_to_timing_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.vui_poc_proportional_to_timing_flag = 1;
	vui_params.h265_vui.bitstream_restriction_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.bitstream_restriction_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h265_vui.bitstream_restriction_flag = 1;

	hb_s32 set_ret;
	// Test set&get_vui_config after initialize
	printf("Test set&get_vui_config after initialize ......\n");
	vui_params.h265_vui.aspect_ratio_info_present_flag = 0;
	set_get_vui_config_H265(&context, set_ret, &vui_params);
	EXPECT_EQ(set_ret, 0);
	vui_params.h265_vui.aspect_ratio_info_present_flag = 1;
	set_get_vui_config_H265(&context, set_ret, &vui_params);
	EXPECT_EQ(set_ret, (int32_t)0);

	/*Unsupported dynamic vui for current product.*/

	// // Test set&get_vui_config after configure
	// printf("Test set&get_vui_config after configure ......\n");
	// EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	// set_get_vui_config_H265(&context, set_ret, &vui_params);
	// EXPECT_EQ(set_ret, (int32_t)0);

	// // Test set&get_vui_config after start
	// printf("Test set&get_vui_config after start ......\n");
	// EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	// set_get_vui_config_H265(&context, set_ret, &vui_params);
	// EXPECT_EQ(set_ret, (int32_t)0);

	// // Test set&get_vui_config after pause
	// printf("Test set&get_vui_config after pause ......\n");
	// EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	// set_get_vui_config_H265(&context, set_ret, &vui_params);
	// EXPECT_EQ(set_ret, (int32_t)0);

	// // Test set&get_vui_config after stop
	// printf("Test set&get_vui_config after stop ......\n");
	// EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	set_get_vui_config_H265(&context, set_ret, &vui_params);
	EXPECT_EQ(set_ret, 0);
	vui_params.h265_vui.aspect_ratio_info_present_flag = -1;
	set_get_vui_config_H265(&context, set_ret, &vui_params);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_vui_config after release
	printf("Test set&get_vui_config after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	set_get_vui_config_H265(&context, set_ret, &vui_params);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test decoding 
	init_dec_params_H265();
	printf("Test set&get_vui_config when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_vui_config(&context, &test), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_vui_config_get_H264) {
	init_params_H264();
	mc_video_vui_params_t vui_params;
	memset(&vui_params, 0x00, sizeof(mc_video_vui_params_t));

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	// Test set invalid parameters
	printf("Test set_vui_config with invalid parameters ......\n");
	vui_params.h264_vui.aspect_ratio_info_present_flag = -1; //[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.aspect_ratio_info_present_flag = 2;
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.aspect_ratio_info_present_flag = 0;
	vui_params.h264_vui.sar_width = 0;//(0,65535]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	//    vui_params.h264_vui.sar_width = 65536;//(0,65535]
	//    EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.sar_width = 1;
	vui_params.h264_vui.sar_height = 0;//(0,65535]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	//    vui_params.h264_vui.sar_height = 65536;//(0,65535]
	//    EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.sar_height = 1;
	vui_params.h264_vui.overscan_info_present_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.overscan_info_present_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.overscan_info_present_flag = 1;
	vui_params.h264_vui.overscan_appropriate_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.overscan_appropriate_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.overscan_appropriate_flag = 1;
	vui_params.h264_vui.video_signal_type_present_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.video_signal_type_present_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.video_signal_type_present_flag = 1;
	vui_params.h264_vui.video_format = -1;//[0,7]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.video_format = 8;//[0,7]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.video_format = 1;
	vui_params.h264_vui.video_full_range_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.video_full_range_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.video_full_range_flag = 1;
	vui_params.h264_vui.colour_description_present_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.colour_description_present_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.colour_description_present_flag = 1;
	vui_params.h264_vui.vui_timing_info_present_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.vui_timing_info_present_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.vui_timing_info_present_flag = 1;
	vui_params.h264_vui.vui_num_units_in_tick = -1;//[0,2^31 - 1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.vui_num_units_in_tick = 2147483648;//[0,2^31 - 1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.vui_num_units_in_tick = 1;
	vui_params.h264_vui.vui_time_scale = -1;//[0,2^31 - 1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.vui_time_scale = 2147483648;//[0,2^31 - 1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.vui_time_scale = 1;
	vui_params.h264_vui.vui_fixed_frame_rate_flag = -1;//0, 1
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.vui_fixed_frame_rate_flag = 2;//0, 1
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.vui_fixed_frame_rate_flag = 1;
	vui_params.h264_vui.bitstream_restriction_flag = -1;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.bitstream_restriction_flag = 2;//[0,1]
	EXPECT_EQ(hb_mm_mc_set_vui_config(&context, &vui_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	vui_params.h264_vui.bitstream_restriction_flag = 1;
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}