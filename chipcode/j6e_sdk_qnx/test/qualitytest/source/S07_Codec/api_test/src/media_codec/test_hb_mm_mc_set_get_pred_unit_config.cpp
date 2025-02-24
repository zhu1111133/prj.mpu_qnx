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

void set_get_pred_unit_config_H265(media_codec_context_t* in_context, hb_s32& ret, hb_u32 intra_nxn_enable, hb_u32 pred_flag,
	hb_u32 enabled_flag, hb_u32 max_num_merge) {

	mc_video_pred_unit_params_t pred_unit;
	memset(&pred_unit, 0x00, sizeof(mc_video_pred_unit_params_t));
	mc_video_pred_unit_params_t test;
	memset(&test, 0x00, sizeof(mc_video_pred_unit_params_t));
	//Set values
	pred_unit.h265_pred_unit.intra_nxn_enable = intra_nxn_enable;
	pred_unit.h265_pred_unit.constrained_intra_pred_flag = pred_flag;
	pred_unit.h265_pred_unit.strong_intra_smoothing_enabled_flag = enabled_flag;
	pred_unit.h265_pred_unit.max_num_merge = max_num_merge;
	ret = hb_mm_mc_set_pred_unit_config(in_context, &pred_unit);
	//Get values
	EXPECT_EQ(hb_mm_mc_get_pred_unit_config(in_context, &test), 0);
	if (!ret) {
		EXPECT_EQ(test.h265_pred_unit.intra_nxn_enable, pred_unit.h265_pred_unit.intra_nxn_enable);
		EXPECT_EQ(test.h265_pred_unit.constrained_intra_pred_flag,
			pred_unit.h265_pred_unit.constrained_intra_pred_flag);
		EXPECT_EQ(test.h265_pred_unit.strong_intra_smoothing_enabled_flag,
			pred_unit.h265_pred_unit.strong_intra_smoothing_enabled_flag);
		EXPECT_EQ(test.h265_pred_unit.max_num_merge, pred_unit.h265_pred_unit.max_num_merge);
	}
	return;
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_pred_unit_config_H265) {
	init_params_H265();

	// Test set&get_pred_unit_config before initialize
	printf("Test set&get_pred_unit_config before initialize ......\n");
	mc_video_pred_unit_params_t test1;
	memset(&test1, 0x00, sizeof(mc_video_pred_unit_params_t));
	EXPECT_EQ(hb_mm_mc_get_pred_unit_config(&context, &test1), (int32_t)0);
	EXPECT_EQ(test1.h265_pred_unit.intra_nxn_enable, (uint32_t)TRUE);
	EXPECT_EQ(test1.h265_pred_unit.constrained_intra_pred_flag, (uint32_t)0);
	EXPECT_EQ(test1.h265_pred_unit.strong_intra_smoothing_enabled_flag, (uint32_t)0);
	EXPECT_EQ(test1.h265_pred_unit.max_num_merge, (uint32_t)0);

	mc_video_pred_unit_params_t pred_unit;
	memset(&pred_unit, 0x00, sizeof(mc_video_pred_unit_params_t));
	pred_unit.h265_pred_unit.intra_nxn_enable = 0;
	pred_unit.h265_pred_unit.constrained_intra_pred_flag = 1;
	pred_unit.h265_pred_unit.strong_intra_smoothing_enabled_flag = 1;
	pred_unit.h265_pred_unit.max_num_merge = 1;
	EXPECT_EQ(hb_mm_mc_set_pred_unit_config(&context, &pred_unit), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	mc_video_pred_unit_params_t test2;
	memset(&test2, 0x00, sizeof(mc_video_pred_unit_params_t));
	EXPECT_EQ(hb_mm_mc_set_pred_unit_config(NULL, &pred_unit), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_pred_unit_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_pred_unit_config(NULL, &test2), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_pred_unit_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_pred_unit_config(&context, &pred_unit), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_get_pred_unit_config(&context, &test2), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;
	hb_s32 set_ret;
	// Test set&get_pred_unit_config after initialize
	printf("Test set&get_pred_unit_config after initialize ......\n");
	set_get_pred_unit_config_H265(&context, set_ret, 0, 0, 0, 0);
	EXPECT_EQ(set_ret, 0);

	set_get_pred_unit_config_H265(&context, set_ret, 1, 1, 1, 1); //Values[0] for J5
	EXPECT_EQ(set_ret, 0);

	set_get_pred_unit_config_H265(&context, set_ret, 1, 1, 0, 1); //j5 flag==0
	EXPECT_EQ(set_ret, 0);

	// Test set&get_pred_unit_config after configure
	printf("Test set&get_pred_unit_config after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_pred_unit_config_H265(&context, set_ret, 0, 0, 0, 0);
	EXPECT_EQ(set_ret, (int32_t)0);

	// Test set&get_pred_unit_config again
	printf("Test set&get_pred_unit_config again ......\n");
	set_get_pred_unit_config_H265(&context, set_ret, 1, 1, 0, 1);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_pred_unit_config after start
	printf("Test set&get_pred_unit_config after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	set_get_pred_unit_config_H265(&context, set_ret, 0, 0, 0, 2);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_pred_unit_config after pause
	printf("Test set&get_pred_unit_config after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	set_get_pred_unit_config_H265(&context, set_ret, -1, -1, -1, -1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_pred_unit_config after stop
	printf("Test set&get_pred_unit_config after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	set_get_pred_unit_config_H265(&context, set_ret, 2, 2, 2, 3);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_pred_unit_config after release
	printf("Test set&get_pred_unit_config after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	set_get_pred_unit_config_H265(&context, set_ret, 0, 1, 1, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test decoding 
	init_dec_params_H265();
	printf("Test set&get_pred_unit_config when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_pred_unit_config(&context, &pred_unit), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_get_pred_unit_config(&context, &test2), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_pred_unit_config_H264) {
	init_params_H264();
	mc_video_pred_unit_params_t pred_unit;
	memset(&pred_unit, 0x00, sizeof(mc_video_pred_unit_params_t));

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	pred_unit.h264_intra_pred.constrained_intra_pred_flag = -1;
	EXPECT_EQ(hb_mm_mc_set_pred_unit_config(&context, &pred_unit), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	pred_unit.h264_intra_pred.constrained_intra_pred_flag = 2;
	EXPECT_EQ(hb_mm_mc_set_pred_unit_config(&context, &pred_unit), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}