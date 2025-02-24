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

void set_get_jpeg_config(media_codec_context_t* context, hb_s32& ret, hb_u32 q_factor,
	hb_u32 r_interval) {
	mc_jpeg_enc_params_t enc_params;
	memset(&enc_params, 0x00, sizeof(mc_jpeg_enc_params_t));
	mc_jpeg_enc_params_t test;
	memset(&test, 0x00, sizeof(mc_jpeg_enc_params_t));
	//Set values
	enc_params.restart_interval = r_interval;
	enc_params.quality_factor = q_factor;
	memset(&enc_params.chroma_quant_table, 0, 64 * sizeof(hb_u8));
	memset(&enc_params.luma_quant_table, 0, 64 * sizeof(hb_u8));
	ret = hb_mm_mc_set_jpeg_config(context, &enc_params);
	//Get values
	EXPECT_EQ(hb_mm_mc_get_jpeg_config(context, &test), (int32_t)0);
	if (!ret) {
		EXPECT_EQ(test.restart_interval, enc_params.restart_interval);
		EXPECT_EQ(test.quality_factor, enc_params.quality_factor);
	}
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_jpeg_config) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;

	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = mGlobalUserWidth;
	params->height = mGlobalUserHeight;
	params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	// Test before initialize
	printf("Test set&get_jpeg_config before initialize ......\n");
	mc_jpeg_enc_params_t test;
	memset(&test, 0x00, sizeof(mc_jpeg_enc_params_t));
	EXPECT_EQ(hb_mm_mc_get_jpeg_config(&context, &test), (int32_t)0);
	EXPECT_EQ(test.restart_interval, (uint32_t)0);
	EXPECT_EQ(test.quality_factor, (uint32_t)50);

	mc_jpeg_enc_params_t enc_params;
	memset(&enc_params, 0x00, sizeof(mc_jpeg_enc_params_t));
	hb_s8 encMap[64] = { 50, };
	for (int32_t i = 0; i < 64; i++) {
		enc_params.chroma_quant_table[i] = encMap[i];
		enc_params.luma_quant_table[i] = encMap[i];
	}
	enc_params.restart_interval = 1;
	enc_params.quality_factor = 50;
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context, &enc_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(NULL, &enc_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_jpeg_config(NULL, &test), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_jpeg_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context, &enc_params), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_get_jpeg_config(&context, &test), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	// Test set invalid parameters
	printf("Test set_jpeg_config with invalid parameters ......\n");
	enc_params.quality_factor = -1; //[0,100]
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context, &enc_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.quality_factor = 101; //[0,100]
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context, &enc_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.quality_factor = 50;
	enc_params.restart_interval = -1;//[0~(picwidth+15)>>4 * (picheight+15)>>4 * 2]
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context, &enc_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	int val = (((params->width) + 0x0f) / 16) * (((params->height) + 0x0f) / 16) * 2;
	enc_params.restart_interval = val + 1;//[0~(picwidth+15)>>4 * (picheight+15)>>4 * 2]
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context, &enc_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.restart_interval = 1;

	hb_s32 set_ret;
	set_get_jpeg_config(&context, set_ret, 50, val + 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);


	// Test set&get_jpeg_config after initialize
	printf("Test set&get_jpeg_config after initialize ......\n");
	set_get_jpeg_config(&context, set_ret, 50, 10);
	EXPECT_EQ(set_ret, 0);
	set_get_jpeg_config(&context, set_ret, 5, 1);
	EXPECT_EQ(set_ret, 0);
	// Test set&get_jpeg_config after configure
	printf("Test set&get_jpeg_config after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_jpeg_config(&context, set_ret, 50, 10);
	EXPECT_EQ(set_ret, 0);
	set_get_jpeg_config(&context, set_ret, 5, 1);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_jpeg_config after start
	printf("Test set&get_jpeg_config after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	set_get_jpeg_config(&context, set_ret, 60, 40);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_jpeg_config after pause
	printf("Test set&get_jpeg_config after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	set_get_jpeg_config(&context, set_ret, 30, 80);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_jpeg_config after stop
	printf("Test set&get_jpeg_config after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	set_get_jpeg_config(&context, set_ret, 20, 60);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_jpeg_config after release
	printf("Test set&get_jpeg_config after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	set_get_jpeg_config(&context, set_ret, 50, 10);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

}
