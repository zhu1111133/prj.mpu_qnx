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

void set_get_3dnr_enc_config(media_codec_context_t* context, hb_s32& ret, mc_video_3dnr_enc_params_t userdata) {
	mc_video_3dnr_enc_params_t enc_params;
	memset(&enc_params, 0x00, sizeof(mc_video_3dnr_enc_params_t));
	mc_video_3dnr_enc_params_t test;
	memset(&test, 0x00, sizeof(mc_video_3dnr_enc_params_t));
	//Set values
	enc_params = userdata;
	ret = hb_mm_mc_set_3dnr_enc_config(context, &enc_params);
	//Get values
	EXPECT_EQ(hb_mm_mc_get_3dnr_enc_config(context, &test), (int32_t)0);
	if (!ret) {
		EXPECT_EQ(test.nr_y_enable, enc_params.nr_y_enable);
		EXPECT_EQ(test.nr_cb_enable, enc_params.nr_cb_enable);
		EXPECT_EQ(test.nr_cr_enable, enc_params.nr_cr_enable);
		EXPECT_EQ(test.nr_est_enable, enc_params.nr_est_enable);
		EXPECT_EQ(test.nr_intra_weightY, enc_params.nr_intra_weightY);
		EXPECT_EQ(test.nr_intra_weightCb, enc_params.nr_intra_weightCb);
		EXPECT_EQ(test.nr_intra_weightCr, enc_params.nr_intra_weightCr);
		EXPECT_EQ(test.nr_inter_weightY, enc_params.nr_inter_weightY);
		EXPECT_EQ(test.nr_inter_weightCb, enc_params.nr_inter_weightCb);
		EXPECT_EQ(test.nr_inter_weightCr, enc_params.nr_inter_weightCr);
		EXPECT_EQ(test.nr_noise_sigmaY, enc_params.nr_noise_sigmaY);
		EXPECT_EQ(test.nr_noise_sigmaCb, enc_params.nr_noise_sigmaCb);
		EXPECT_EQ(test.nr_noise_sigmaCr, enc_params.nr_noise_sigmaCr);
	}
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_3dnr_enc_config_get) {
	init_params_H265();//The API is just for H265
	// Test before initialize
	printf("Test set&get_3dnr_enc_config before initialize ......\n");
	mc_video_3dnr_enc_params_t test;
	memset(&test, 0x00, sizeof(mc_video_3dnr_enc_params_t));
	EXPECT_EQ(hb_mm_mc_get_3dnr_enc_config(&context, &test), (int32_t)0);
	EXPECT_EQ(test.nr_intra_weightY, (uint32_t)7);
	EXPECT_EQ(test.nr_inter_weightY, (uint32_t)4);
	EXPECT_EQ(test.nr_y_enable, (uint32_t)0);
	EXPECT_EQ(test.nr_noise_sigmaY, (uint32_t)0);

	mc_video_3dnr_enc_params_t enc_params;
	memset(&enc_params, 0x00, sizeof(mc_video_3dnr_enc_params_t));
	enc_params = test;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, &enc_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(NULL, &enc_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_y_enable = -1;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_y_enable = 2;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_cb_enable = -1;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_cb_enable = 2;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_cr_enable = -1;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_cr_enable = 2;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_est_enable = -1;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_est_enable = 2;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_intra_weightCr = -1;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_intra_weightCr = 32;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_inter_weightY = -1;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_inter_weightY = 32;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_inter_weightCb = -1;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_inter_weightCb = 32;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_inter_weightCr = -1;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_inter_weightCr = 32;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_noise_sigmaY = -1;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_noise_sigmaY = 256;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_noise_sigmaCb = -1;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_noise_sigmaCb = 256;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_noise_sigmaCr = -1;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, &enc_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params.nr_noise_sigmaCr = 256;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, &enc_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	enc_params = test;
	EXPECT_EQ(hb_mm_mc_get_3dnr_enc_config(NULL, &test), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_3dnr_enc_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(&context, &enc_params), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_get_3dnr_enc_config(&context, &test), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	hb_s32 set_ret;
	// Test set&get_3dnr_enc_config after release
	printf("Test set&get_3dnr_enc_config after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	set_get_3dnr_enc_config(&context, set_ret, enc_params);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
}
