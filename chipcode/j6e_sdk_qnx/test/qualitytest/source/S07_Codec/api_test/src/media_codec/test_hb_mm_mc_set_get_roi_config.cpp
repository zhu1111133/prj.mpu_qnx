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

void set_get_roi_config(media_codec_context_t* in_context, hb_s32& ret, hb_u32 roi_enable, unsigned char* roiMap, hb_u32 array_count) {
	mc_video_roi_params_t test;
	memset(&test, 0x00, sizeof(mc_video_roi_params_t));
	mc_video_roi_params_t roi_params;
	memset(&roi_params, 0x00, sizeof(mc_video_roi_params_t));
	//Set values
	roi_params.roi_enable = roi_enable;
	roi_params.roi_map_array = roiMap;
	roi_params.roi_map_array_count = array_count;
	ret = hb_mm_mc_set_roi_config(in_context, &roi_params);
	//Get values
	EXPECT_EQ(hb_mm_mc_get_roi_config(in_context, &test), 0);
	if (!ret) {
		EXPECT_EQ(test.roi_enable, roi_params.roi_enable);
		EXPECT_EQ(test.roi_map_array, roi_params.roi_map_array);
		EXPECT_EQ(test.roi_map_array_count, roi_params.roi_map_array_count);
	}
	return;
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_roi_config_H265) {
	init_params_H265();
	// Test set&get_roi_config before initialize
	printf("Test set&get_roi_config before initialize ......\n");
	mc_video_roi_params_t test1;
	memset(&test1, 0x00, sizeof(mc_video_roi_params_t));
	EXPECT_EQ(hb_mm_mc_get_roi_config(&context, &test1), (int32_t)0);
	EXPECT_EQ(test1.roi_enable, (uint32_t)FALSE);
	EXPECT_EQ(test1.roi_map_array, nullptr);
	EXPECT_EQ(test1.roi_map_array_count, (uint32_t)0);

	mc_video_roi_params_t roi_params;
	memset(&roi_params, 0x00, sizeof(mc_video_roi_params_t));
	roi_params.roi_enable = 1;
	unsigned char roiMap[MC_VIDEO_MAX_MB_NUM] = { 30, };
	roi_params.roi_map_array = roiMap;
	roi_params.roi_map_array_count = (((params->width) + 0x3f) & ~0x3f) / 32 *
		(((params->height) + 0x3f) & ~0x3f) / 32;
	EXPECT_EQ(hb_mm_mc_set_roi_config(&context, &roi_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	mc_video_roi_params_t test2;
	memset(&test2, 0x00, sizeof(mc_video_roi_params_t));
	EXPECT_EQ(hb_mm_mc_set_roi_config(NULL, &roi_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_roi_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	roi_params.roi_enable = -1;
	EXPECT_EQ(hb_mm_mc_set_roi_config(&context, &roi_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	roi_params.roi_enable = 2;
	EXPECT_EQ(hb_mm_mc_set_roi_config(&context, &roi_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	unsigned char roiMap_test[MC_VIDEO_MAX_MB_NUM] = {52,};
	roi_params.roi_map_array = roiMap_test;
	EXPECT_EQ(hb_mm_mc_set_roi_config(&context, &roi_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	roi_params.roi_map_array_count = -1;
	EXPECT_EQ(hb_mm_mc_set_roi_config(&context, &roi_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	roi_params.roi_map_array_count = MC_VIDEO_MAX_CTU_NUM + 1;
	EXPECT_EQ(hb_mm_mc_set_roi_config(&context, &roi_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	EXPECT_EQ(hb_mm_mc_get_roi_config(NULL, &test2), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_roi_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_roi_config(&context, &roi_params), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_get_roi_config(&context, &test2), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	hb_s32 set_ret;
	hb_u32 array_count = ((params->width + 0x3f) & ~0x3f) / 32 *
		(((params->height) + 0x3f) & ~0x3f) / 32;
	// Test set&get_roi_config after initialize
	printf("Test set&get_roi_config after initialize ......\n");
	unsigned char roiMap1[MC_VIDEO_MAX_MB_NUM] = { 30, };
	set_get_roi_config(&context, set_ret, 0, roiMap1, array_count);
	EXPECT_EQ(set_ret, 0);

	set_get_roi_config(&context, set_ret, 1, roiMap1, array_count);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_roi_config after configure
	printf("Test set&get_roi_config after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	unsigned char roiMap2[MC_VIDEO_MAX_MB_NUM] = { 30, };
	set_get_roi_config(&context, set_ret, 0, roiMap2, array_count);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_roi_config again
	printf("Test set&get_roi_config again ......\n");
	set_get_roi_config(&context, set_ret, 1, roiMap1, array_count);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_roi_config after start
	printf("Test set&get_roi_config after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	unsigned char roiMap3[MC_VIDEO_MAX_MB_NUM] = { 50, };
	set_get_roi_config(&context, set_ret, 1, roiMap3, 20);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_roi_config after pause
	printf("Test set&get_roi_config after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	unsigned char roiMap4[MC_VIDEO_MAX_MB_NUM] = { 50, };
	set_get_roi_config(&context, set_ret, 1, roiMap4, array_count);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_roi_config after stop
	printf("Test set&get_roi_config after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	unsigned char roiMap5[MC_VIDEO_MAX_MB_NUM] = { 30, };
	set_get_roi_config(&context, set_ret, -1, roiMap5, array_count);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	set_get_roi_config(&context, set_ret, 2, roiMap5, array_count);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_roi_config after release
	printf("Test set&get_roi_config after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	unsigned char roiMap6[MC_VIDEO_MAX_MB_NUM] = { 60, };
	set_get_roi_config(&context, set_ret, 1, roiMap6, array_count);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
}