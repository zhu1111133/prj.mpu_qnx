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


void set_get_roi_config_ex(media_codec_context_t* in_context, hb_s32& ret, hb_u32 roi_enable,
		hb_u32 roi_mode,hb_u32 roi_idx,hb_u8 roi_val,hb_u32 roi_delta_qp,mc_av_codec_rect_t crop_rect) {

	mc_video_roi_params_ex_t  test;
	memset(&test, 0x00, sizeof(mc_video_roi_params_ex_t ));
	mc_video_roi_params_ex_t  roi_params;
	memset(&roi_params, 0x00, sizeof(mc_video_roi_params_ex_t ));
	//Set values
	roi_params.roi_enable = roi_enable;
	roi_params.roi_mode = roi_mode;
	roi_params.roi_idx = roi_idx;
	roi_params.roi_val = roi_val;
	roi_params.roi_delta_qp = roi_delta_qp;
	roi_params.crop_rect.x_pos = crop_rect.x_pos;
	roi_params.crop_rect.y_pos = crop_rect.y_pos;
	roi_params.crop_rect.width = crop_rect.width;
	roi_params.crop_rect.height = crop_rect.height;

	ret = hb_mm_mc_set_roi_config_ex(in_context, &roi_params);
	//Get values
	EXPECT_EQ(hb_mm_mc_get_roi_config_ex(in_context, roi_idx,&test), 0);
	if (!ret) {
		EXPECT_EQ(test.roi_enable, roi_params.roi_enable);
		EXPECT_EQ(test.roi_mode, roi_params.roi_mode);
		EXPECT_EQ(test.roi_idx, roi_params.roi_idx);
		EXPECT_EQ(test.roi_val, roi_params.roi_val);
		EXPECT_EQ(test.roi_delta_qp, roi_params.roi_delta_qp);
		EXPECT_EQ(test.crop_rect.x_pos, roi_params.crop_rect.x_pos);
		EXPECT_EQ(test.crop_rect.y_pos, roi_params.crop_rect.y_pos);
		EXPECT_EQ(test.crop_rect.width, roi_params.crop_rect.width);
		EXPECT_EQ(test.crop_rect.height, roi_params.crop_rect.height);
	}
	return;
}

/*
TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_roi_config_ex_H265) {
	init_params_H265();
	// Test set&get_roi_config_ex before initialize
	printf("Test set&get_roi_config_ex before initialize ......\n");
	mc_video_roi_params_ex_t  test1;
	memset(&test1, 0x00, sizeof(mc_video_roi_params_ex_t ));
	EXPECT_EQ(hb_mm_mc_get_roi_config_ex(&context,30, &test1), (int32_t)0);
	EXPECT_EQ(test1.roi_enable, (uint32_t)FALSE);
	EXPECT_EQ(test1.roi_mode, (uint32_t)0);
	EXPECT_EQ(test1.roi_idx, (uint32_t)30);
	EXPECT_EQ(test1.roi_val, (uint8_t)'\0');
	EXPECT_EQ(test1.roi_delta_qp, (uint32_t)3);
	EXPECT_EQ(test1.crop_rect.x_pos, (uint32_t)0);
	EXPECT_EQ(test1.crop_rect.y_pos, (uint32_t)0);
	EXPECT_EQ(test1.crop_rect.width,(uint32_t)0);
	EXPECT_EQ(test1.crop_rect.height, (uint32_t)0);

	mc_video_roi_params_ex_t  roi_params;
	memset(&roi_params, 0x00, sizeof(mc_video_roi_params_ex_t ));
	roi_params.roi_enable = 1;
	// unsigned char roiMap[MC_VIDEO_MAX_MB_NUM] = { 30, };
	// roi_params.roi_map_array = roiMap;
	// roi_params.roi_map_array_count = (((params->width) + 0x3f) & ~0x3f) / 32 *
	// 	(((params->height) + 0x3f) & ~0x3f) / 32;
	roi_params.roi_mode = 1;
	roi_params.roi_idx = 30;
	roi_params.roi_val = 6;
	roi_params.roi_delta_qp = 30;
	roi_params.crop_rect.x_pos = 0;
	roi_params.crop_rect.y_pos = 0;
	roi_params.crop_rect.width = 10;
	roi_params.crop_rect.height = 8;

	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(&context, &roi_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	mc_video_roi_params_ex_t  test2;
	memset(&test2, 0x00, sizeof(mc_video_roi_params_ex_t ));
	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(NULL, &roi_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_roi_config_ex(NULL,30, &test2), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_roi_config_ex(&context,30, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	roi_params.roi_mode = -1;
	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(&context, &roi_params), (int32_t)HB_MEDIA_ERR_UNSUPPORTED_FEATURE);
	roi_params.roi_mode = 3;
	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(&context, &roi_params), (int32_t)HB_MEDIA_ERR_UNSUPPORTED_FEATURE);
	roi_params.roi_idx = -1;
	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(&context, &roi_params), (int32_t)HB_MEDIA_ERR_UNSUPPORTED_FEATURE);
	roi_params.roi_idx = 64;
	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(&context, &roi_params), (int32_t)HB_MEDIA_ERR_UNSUPPORTED_FEATURE);
	roi_params.roi_enable = -1;
	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(&context, &roi_params), (int32_t)HB_MEDIA_ERR_UNSUPPORTED_FEATURE);
	roi_params.roi_enable = 2;
	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(&context, &roi_params), (int32_t)HB_MEDIA_ERR_UNSUPPORTED_FEATURE);
	roi_params.roi_mode = 1;
	roi_params.roi_val = -1;
	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(&context, &roi_params), (int32_t)HB_MEDIA_ERR_UNSUPPORTED_FEATURE);
	roi_params.roi_val = 9;
	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(&context, &roi_params), (int32_t)HB_MEDIA_ERR_UNSUPPORTED_FEATURE);
	roi_params.roi_mode = 2;
	roi_params.roi_val = 9;
	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(&context, &roi_params), (int32_t)HB_MEDIA_ERR_UNSUPPORTED_FEATURE);
	roi_params.crop_rect.x_pos = -1;
	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(&context, &roi_params), (int32_t)HB_MEDIA_ERR_UNSUPPORTED_FEATURE);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(&context, &roi_params), (int32_t)HB_MEDIA_ERR_UNSUPPORTED_FEATURE);
	EXPECT_EQ(hb_mm_mc_get_roi_config_ex(&context,30, &test2), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	hb_s32 set_ret;
	// hb_u32 array_count = ((params->width + 0x3f) & ~0x3f) / 32 *
	// 	(((params->height) + 0x3f) & ~0x3f) / 32;
	// // Test set&get_roi_config_ex after initialize
	// printf("Test set&get_roi_config_ex after initialize ......\n");
	// unsigned char roiMap1[MC_VIDEO_MAX_MB_NUM] = { 30, };
	hb_u32 roi_enable = 1;
	hb_u32 roi_mode = 1;
	hb_u32 roi_idx = 30;
	hb_u8 roi_val = 6;
	hb_u32 roi_delta_qp1 = 30;
	mc_av_codec_rect_t crop_rect;
	crop_rect.x_pos = 0;
	crop_rect.y_pos = 0;
	crop_rect.width = 10;
	crop_rect.height = 8;
	params->rc_params.h265_cbr_params.hvs_qp_enable = 0;
	set_get_roi_config_ex(&context, set_ret, roi_enable, 0, roi_idx, roi_val, roi_delta_qp1, crop_rect);
	EXPECT_EQ(set_ret, 0);

	set_get_roi_config_ex(&context, set_ret, roi_enable, 1, roi_idx, roi_val, roi_delta_qp1, crop_rect);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_roi_config_ex after configure
	printf("Test set&get_roi_config_ex after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	hb_u32 roi_delta_qp2 = 30;
	set_get_roi_config_ex(&context, set_ret, roi_enable, 0, roi_idx, roi_val, roi_delta_qp2, crop_rect);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_roi_config_ex again
	printf("Test set&get_roi_config_ex again ......\n");
	set_get_roi_config_ex(&context, set_ret, roi_enable, 1, roi_idx, roi_val, roi_delta_qp1, crop_rect);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_roi_config_ex after start
	printf("Test set&get_roi_config_ex after start ......\n");

	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	hb_u32 roi_delta_qp3 = 60;
	set_get_roi_config_ex(&context, set_ret, roi_enable, 1, roi_idx, roi_val, roi_delta_qp3, crop_rect);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_roi_config_ex after pause
	printf("Test set&get_roi_config_ex after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	hb_u32 roi_delta_qp4 = 51;
	set_get_roi_config_ex(&context, set_ret, roi_enable, 1, roi_idx, roi_val, roi_delta_qp4, crop_rect);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_roi_config_ex after stop
	printf("Test set&get_roi_config_ex after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	hb_u32 roi_delta_qp5 = 30;
	set_get_roi_config_ex(&context, set_ret, roi_enable, -1, roi_idx, roi_val, roi_delta_qp5, crop_rect);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	set_get_roi_config_ex(&context, set_ret, 2, 1, roi_idx, roi_val, roi_delta_qp5, crop_rect);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_roi_config_ex after release
	printf("Test set&get_roi_config_ex after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	hb_u32 roi_delta_qp6 = 60;
	set_get_roi_config_ex(&context, set_ret, roi_enable, 1, roi_idx, roi_val, roi_delta_qp6, crop_rect);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test decoding 
	init_dec_params_H265();
	printf("Test set&get_roi_config_ex when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_roi_config_ex(&context, &roi_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_get_roi_config_ex(&context, 30,&test2), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
*/