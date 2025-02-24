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

static int32_t compare_smart_bg(mc_video_smart_bg_enc_params_t *a,
                mc_video_smart_bg_enc_params_t *b) {
    EXPECT_EQ(a->bg_detect_enable, b->bg_detect_enable);
    EXPECT_EQ(a->bg_threshold_diff, b->bg_threshold_diff);
    EXPECT_EQ(a->bg_threshold_mean_diff, b->bg_threshold_mean_diff);
    EXPECT_EQ(a->bg_lambda_qp, b->bg_lambda_qp);
    EXPECT_EQ(a->bg_delta_qp, b->bg_delta_qp);
    EXPECT_EQ(a->s2fme_disable, b->s2fme_disable);
    if (a->bg_detect_enable != b->bg_detect_enable ||
        a->bg_threshold_diff != b->bg_threshold_diff ||
        a->bg_threshold_mean_diff != b->bg_threshold_mean_diff ||
        a->bg_lambda_qp != b->bg_lambda_qp ||
        a->bg_delta_qp != b->bg_delta_qp ||
        a->s2fme_disable != b->s2fme_disable) {
        return -1;
    }
    return 0;
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_smart_bg_enc_config) {
    hb_s32 ret = 0;
    init_params_H265();

    hb_s32 (*getFunc)(media_codec_context_t *context, mc_video_smart_bg_enc_params_t *params) = hb_mm_mc_get_smart_bg_enc_config;
    hb_s32 (*setFunc)(media_codec_context_t *context, const mc_video_smart_bg_enc_params_t *params) = hb_mm_mc_set_smart_bg_enc_config;

    // 1. Test the values before initialize
    mc_video_smart_bg_enc_params_t test1;
    memset(&test1, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(test1.bg_detect_enable, (uint32_t)0);
    ASSERT_EQ(test1.bg_lambda_qp, (int32_t)32);

    // 2. Set the values before initialize
    mc_video_smart_bg_enc_params_t smart_bg;
    memset(&smart_bg, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
    smart_bg.bg_detect_enable = 0;
    ret = setFunc(&context, &smart_bg);
    ASSERT_NE(ret, (int32_t)0);

    ret = hb_mm_mc_initialize(&context);
    ASSERT_EQ(ret, (int32_t)0);
    ret = getFunc(NULL, &test1);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    ret = getFunc(&context, NULL);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    ret = setFunc(NULL, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    ret = setFunc(&context, NULL);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    smart_bg.bg_detect_enable= -1;
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    smart_bg.bg_detect_enable = 2;
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    smart_bg.bg_threshold_diff = -1;
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    smart_bg.bg_threshold_diff = 256;
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    smart_bg.bg_threshold_mean_diff = -1;
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    smart_bg.bg_threshold_mean_diff = 256;
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    smart_bg.bg_lambda_qp = -1;
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    smart_bg.bg_lambda_qp = 52;
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    smart_bg.bg_delta_qp = -17;
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    smart_bg.bg_delta_qp = 16;
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    smart_bg.s2fme_disable = -1;
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    smart_bg.s2fme_disable = 2;
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    int32_t tmp = context.instance_index;
    context.instance_index = -1;
    ret = getFunc(&context, &test1);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_INSTANCE);
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_INSTANCE);
    context.instance_index = tmp;

    memset(&smart_bg, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
    smart_bg.bg_detect_enable = 0;
    ret = setFunc(&context, &smart_bg);
    ASSERT_EQ(ret, (int32_t)0);

    memset(&smart_bg, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
    smart_bg.bg_detect_enable = 1;
    smart_bg.bg_threshold_diff = 200;
    smart_bg.bg_threshold_mean_diff = 100;
    smart_bg.bg_lambda_qp = 30;
    smart_bg.bg_delta_qp = 10;
    smart_bg.s2fme_disable = 1;
    ret = setFunc(&context, &smart_bg);
    ASSERT_EQ(ret, (int32_t)0);

    // 3. Test the values before configure
    memset(&test1, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_smart_bg(&test1, &smart_bg), (int32_t)0);

    ret = hb_mm_mc_configure(&context);
    ASSERT_EQ(ret, (int32_t)0);

    // 4. Test the values after configure
    memset(&test1, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_smart_bg(&test1, &smart_bg), (int32_t)0);

    memset(&smart_bg, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
    smart_bg.bg_detect_enable = 0;
    ret = setFunc(&context, &smart_bg);
    ASSERT_NE(ret, (int32_t)0);

    memset(&smart_bg, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
    smart_bg.bg_detect_enable = 1;
    smart_bg.bg_threshold_diff = 100;
    smart_bg.bg_threshold_mean_diff = 200;
    smart_bg.bg_lambda_qp = 40;
    smart_bg.bg_delta_qp = 5;
    smart_bg.s2fme_disable = 0;
    ret = setFunc(&context, &smart_bg);
    ASSERT_EQ(ret, (int32_t)0);

    // 5. Test the values after configure again
    memset(&test1, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_smart_bg(&test1, &smart_bg), (int32_t)0);

    memset(&smart_bg, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
    smart_bg.bg_detect_enable = 1;
    smart_bg.bg_threshold_diff = 50;
    smart_bg.bg_threshold_mean_diff = 100;
    smart_bg.bg_lambda_qp = 41;
    smart_bg.bg_delta_qp = 8;
    smart_bg.s2fme_disable = 1;
    ret = setFunc(&context, &smart_bg);
    ASSERT_EQ(ret, (int32_t)0);

    // 6. Test the values after muti-setting
    memset(&test1, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_smart_bg(&test1, &smart_bg), (int32_t)0);

    // 7. Test after start
    ret = hb_mm_mc_start(&context, NULL);
    EXPECT_EQ(ret, (int32_t)0);
    memset(&test1, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_smart_bg(&test1, &smart_bg), (int32_t)0);
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, 0);

    // 8. Test after stop and pause
    ret = hb_mm_mc_pause(&context);
    EXPECT_EQ(ret, (int32_t)0);
    memset(&test1, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_smart_bg(&test1, &smart_bg), (int32_t)0);

    smart_bg.bg_threshold_diff=-1;
    smart_bg.bg_threshold_mean_diff=-1;
    smart_bg.bg_lambda_qp=-1;
    smart_bg.bg_delta_qp=-17;
    smart_bg.s2fme_disable=-1;
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);

    ret = hb_mm_mc_stop(&context);
    EXPECT_EQ(ret, (int32_t)0);
    memset(&test1, 0x00, sizeof(mc_video_smart_bg_enc_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);

    smart_bg.bg_threshold_diff=256;
    smart_bg.bg_threshold_mean_diff=256;
    smart_bg.bg_lambda_qp=52;
    smart_bg.bg_delta_qp=16;
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);

    ret = hb_mm_mc_release(&context);
    EXPECT_EQ(ret, (int32_t)0);
    ret = getFunc(&context, &test1);
    EXPECT_EQ(ret, (int32_t)0);
    ret = setFunc(&context, &smart_bg);
    EXPECT_EQ(ret, HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
}
