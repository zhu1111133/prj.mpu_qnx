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

void set_get_transform_config_H265(media_codec_context_t* in_context, hb_s32& ret, hb_u32 chroma_cb_qp_offset,
	hb_u32 chroma_cr_qp_offset, hb_u32 user_scaling_list_enable) {
	mc_video_transform_params_t trans_params;
	memset(&trans_params, 0x00, sizeof(mc_video_transform_params_t));
	mc_video_transform_params_t test;
	memset(&test, 0x00, sizeof(mc_video_transform_params_t));
	//Set values
	trans_params.h265_transform.chroma_cb_qp_offset = chroma_cb_qp_offset;
	trans_params.h265_transform.chroma_cr_qp_offset = chroma_cr_qp_offset;
	trans_params.h265_transform.user_scaling_list_enable = user_scaling_list_enable;
	ret = hb_mm_mc_set_transform_config(in_context, &trans_params);
	//Get values
	EXPECT_EQ(hb_mm_mc_get_transform_config(in_context, &test), 0);
	if (!ret) {
		EXPECT_EQ(test.h265_transform.chroma_cb_qp_offset, trans_params.h265_transform.chroma_cb_qp_offset);
		EXPECT_EQ(test.h265_transform.chroma_cr_qp_offset, trans_params.h265_transform.chroma_cr_qp_offset);
		EXPECT_EQ(test.h265_transform.user_scaling_list_enable, trans_params.h265_transform.user_scaling_list_enable);
	}
	return;
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_transform_config_H265) {
	init_params_H265();

	// Test the values before initialize
	mc_video_transform_params_t test1;
	memset(&test1, 0x00, sizeof(mc_video_transform_params_t));
	EXPECT_EQ(hb_mm_mc_get_transform_config(&context, &test1), (int32_t)0);
	EXPECT_EQ(test1.h265_transform.chroma_cb_qp_offset, (int32_t)0); //Values[0] for J5
	EXPECT_EQ(test1.h265_transform.chroma_cr_qp_offset, (int32_t)0);
	EXPECT_EQ(test1.h265_transform.user_scaling_list_enable, (uint32_t)0);

	mc_video_transform_params_t trans_params;
	memset(&trans_params, 0x00, sizeof(mc_video_transform_params_t));
	trans_params.h265_transform.chroma_cb_qp_offset = 0; 
	trans_params.h265_transform.chroma_cr_qp_offset = 0;
	trans_params.h265_transform.user_scaling_list_enable = 0;
	EXPECT_EQ(hb_mm_mc_set_transform_config(&context, &trans_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);


	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	mc_video_transform_params_t test2;
	memset(&test2, 0x00, sizeof(mc_video_transform_params_t));
	EXPECT_EQ(hb_mm_mc_set_transform_config(NULL, &trans_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_transform_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_transform_config(NULL, &test2), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_transform_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_transform_config(&context, &trans_params), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_get_transform_config(&context, &test2), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	hb_s32 set_ret;
	// Test set&get_transform_config after initialize
	printf("Test set&get_transform_config after initialize ......\n");
	set_get_transform_config_H265(&context, set_ret, 0, 0, 0);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_transform_config again
	printf("Test set&get_transform_config again ......\n");
	//参数均为正常返回成功
	set_get_transform_config_H265(&context, set_ret, 0, 0, 1);
	EXPECT_EQ(set_ret, 0);
	set_get_transform_config_H265(&context, set_ret, 0, 0, 1);
	EXPECT_EQ(set_ret, 0);

	// test three params
	//此处返回为0成功，说明接口未对用于j5的chroma_cb_qp_offset参数范围（==0）进行校验
	set_get_transform_config_H265(&context, set_ret, 13, 0, 1); //[-12~12]
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);  //error,ret = 0

	set_get_transform_config_H265(&context, set_ret, -13, 0, 1); 
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS); 

	//此处返回为0成功，说明接口未对用于j5的chroma_cr_qp_offset参数范围（==0）进行校验
	set_get_transform_config_H265(&context, set_ret, 0, -13, 1); //[-12~12]
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS); //error,ret = 0

	set_get_transform_config_H265(&context, set_ret, 0, 13, 1); 
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS); 

    //此处返回为0成功，说明接口已经对用于j5的user_scaling_list_enable参数范围进行校验
	set_get_transform_config_H265(&context, set_ret, 0, 0, -1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);


	// Test set&get_transform_config after configure
	printf("Test set&get_transform_config after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_transform_config_H265(&context, set_ret, 0, 0, 0);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_transform_config again
	printf("Test set&get_transform_config again ......\n");
	set_get_transform_config_H265(&context, set_ret, 0, 0, 1);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_transform_config after start
	printf("Test set&get_transform_config after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	set_get_transform_config_H265(&context, set_ret, -13, -13, -1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_transform_config after pause
	printf("Test set&get_transform_config after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	set_get_transform_config_H265(&context, set_ret, 1, 1, 2);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_transform_config after stop
	printf("Test set&get_transform_config after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	set_get_transform_config_H265(&context, set_ret, 0, 0, 1);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_transform_config after release
	printf("Test set&get_transform_config after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	set_get_transform_config_H265(&context, set_ret, 0, 0, 0);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test decoding 
	init_dec_params_H265();
	printf("Test set&get_transform_config when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_transform_config(&context, &trans_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_get_transform_config(&context, &test2), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_transform_config_H264) {
	init_params_H264();
	mc_video_transform_params_t trans_params;
	memset(&trans_params, 0x00, sizeof(mc_video_transform_params_t));

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	trans_params.h264_transform.transform_8x8_enable = -1;
	EXPECT_EQ(hb_mm_mc_set_transform_config(&context, &trans_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	trans_params.h264_transform.transform_8x8_enable = 2;
	EXPECT_EQ(hb_mm_mc_set_transform_config(&context, &trans_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}