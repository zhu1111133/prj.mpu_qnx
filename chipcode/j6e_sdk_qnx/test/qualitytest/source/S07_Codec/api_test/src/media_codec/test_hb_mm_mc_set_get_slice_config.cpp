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

void set_get_slice_config_H265(media_codec_context_t* in_context, hb_s32& ret, hb_s32 ind_slice_mode, hb_s32 ind_slice_arg,
	hb_s32 dep_slice_mode, hb_s32 dep_slice_arg) {
	mc_video_slice_params_t slice_params;
	memset(&slice_params, 0x00, sizeof(mc_video_slice_params_t));
	mc_video_slice_params_t test;
	memset(&test, 0x00, sizeof(mc_video_slice_params_t));
	//Set values
	slice_params.h265_slice.h265_independent_slice_mode = ind_slice_mode;
	slice_params.h265_slice.h265_independent_slice_arg = ind_slice_arg;
	slice_params.h265_slice.h265_dependent_slice_mode = dep_slice_mode;
	slice_params.h265_slice.h265_dependent_slice_arg = dep_slice_arg;
	ret = hb_mm_mc_set_slice_config(in_context, &slice_params);
	//Get values
	EXPECT_EQ(hb_mm_mc_get_slice_config(in_context, &test), 0);
	if (!ret) {
		EXPECT_EQ(test.h265_slice.h265_independent_slice_mode, slice_params.h265_slice.h265_independent_slice_mode);
		EXPECT_EQ(test.h265_slice.h265_independent_slice_arg, slice_params.h265_slice.h265_independent_slice_arg);
		EXPECT_EQ(test.h265_slice.h265_dependent_slice_mode, slice_params.h265_slice.h265_dependent_slice_mode);
		EXPECT_EQ(test.h265_slice.h265_dependent_slice_arg, slice_params.h265_slice.h265_dependent_slice_arg);
	}
	return;
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_slice_config_H265) {
	init_params_H265();
	// Test set&get_slice_config before initialize
	printf("Test set&get_slice_config before initialize ......\n");
	mc_video_slice_params_t test1;
	memset(&test1, 0x00, sizeof(mc_video_slice_params_t));
	EXPECT_EQ(hb_mm_mc_get_slice_config(&context, &test1), (int32_t)0);
	EXPECT_EQ(test1.h265_slice.h265_independent_slice_mode, (int32_t)0);
	EXPECT_EQ(test1.h265_slice.h265_independent_slice_arg, (int32_t)0);
	EXPECT_EQ(test1.h265_slice.h265_dependent_slice_mode, (int32_t)0);
	EXPECT_EQ(test1.h265_slice.h265_dependent_slice_arg, (int32_t)0);

	mc_video_slice_params_t slice_params;
	memset(&slice_params, 0x00, sizeof(mc_video_slice_params_t));
	slice_params.h265_slice.h265_independent_slice_mode = 1;
	slice_params.h265_slice.h265_independent_slice_arg = 30;
	slice_params.h265_slice.h265_dependent_slice_mode = 0;
	slice_params.h265_slice.h265_dependent_slice_arg = 60;
	EXPECT_EQ(hb_mm_mc_set_slice_config(&context, &slice_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	mc_video_slice_params_t test2;
	memset(&test2, 0x00, sizeof(mc_video_slice_params_t));
	EXPECT_EQ(hb_mm_mc_set_slice_config(NULL, &slice_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_slice_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_slice_config(NULL, &test2), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_slice_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_slice_config(&context, &slice_params), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_get_slice_config(&context, &test2), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;
	hb_s32 set_ret;
	// Test set&get_slice_config after initialize
	printf("Test set&get_slice_config after initialize ......\n");
	set_get_slice_config_H265(&context, set_ret, 1, 30, 0, 60);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_slice_config after configure
	printf("Test set&get_slice_config after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_slice_config_H265(&context, set_ret, 0, 80, 1, 20);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_slice_config again
	printf("Test set&get_slice_config again ......\n");
	set_get_slice_config_H265(&context, set_ret, 0, 80, 1, 20);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_slice_config after start
	printf("Test set&get_slice_config after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	set_get_slice_config_H265(&context, set_ret, -1, -100, -1, -200);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_slice_config after pause
	printf("Test set&get_slice_config after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	set_get_slice_config_H265(&context, set_ret, 2, 65536, 2, 65536);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_slice_config after stop
	printf("Test set&get_slice_config after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	set_get_slice_config_H265(&context, set_ret, 1, 200, 1, 200);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_slice_config after release
	printf("Test set&get_slice_config after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	set_get_slice_config_H265(&context, set_ret, 1, 100, 1, 200);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test decoding 
	init_dec_params_H265();
	printf("Test set&get_slice_config when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_slice_config(&context, &slice_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_get_slice_config(&context, &test2), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);

}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_slice_config_H264) {
	init_params_H264();
	mc_video_slice_params_t slice_params;
	memset(&slice_params, 0x00, sizeof(mc_video_slice_params_t));
	slice_params.h264_slice.h264_slice_mode = 1;
	slice_params.h264_slice.h264_slice_arg = 30;

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	slice_params.h264_slice.h264_slice_mode = -1;
	EXPECT_EQ(hb_mm_mc_set_slice_config(&context, &slice_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	slice_params.h264_slice.h264_slice_mode = 2;
	EXPECT_EQ(hb_mm_mc_set_slice_config(&context, &slice_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	slice_params.h264_slice.h264_slice_mode = 0;
	EXPECT_EQ(hb_mm_mc_set_slice_config(&context, &slice_params), 0);
	slice_params.h264_slice.h264_slice_mode = 1;
	slice_params.h264_slice.h264_slice_arg = -1;
	EXPECT_EQ(hb_mm_mc_set_slice_config(&context, &slice_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	slice_params.h264_slice.h264_slice_arg = 2147483648;
	EXPECT_EQ(hb_mm_mc_set_slice_config(&context, &slice_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	slice_params.h264_slice.h264_slice_arg = 1;
	EXPECT_EQ(hb_mm_mc_set_slice_config(&context, &slice_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_slice_config_JPEG) {
	mc_video_codec_enc_params_t* params;
	mc_video_slice_params_t slice_params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	slice_params.mjpeg_slice.mjpeg_slice_height = 1028 + 1;
	EXPECT_EQ(hb_mm_mc_set_slice_config(&context, &slice_params), (int32_t)HB_MEDIA_ERR_UNSUPPORTED_FEATURE);
	slice_params.mjpeg_slice.mjpeg_slice_height = -1;
	EXPECT_EQ(hb_mm_mc_set_slice_config(&context, &slice_params), (int32_t)HB_MEDIA_ERR_UNSUPPORTED_FEATURE);

	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}