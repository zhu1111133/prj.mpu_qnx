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

static int32_t compare_mode_decision(mc_video_mode_decision_params_t *a,
                mc_video_mode_decision_params_t *b) {
    EXPECT_EQ(a->mode_decision_enable, b->mode_decision_enable);
    EXPECT_EQ(a->pu04_delta_rate, b->pu04_delta_rate);
    EXPECT_EQ(a->pu08_delta_rate, b->pu08_delta_rate);
    EXPECT_EQ(a->pu16_delta_rate, b->pu16_delta_rate);
    EXPECT_EQ(a->pu32_delta_rate, b->pu32_delta_rate);
    EXPECT_EQ(a->pu04_intra_planar_delta_rate, b->pu04_intra_planar_delta_rate);
    EXPECT_EQ(a->pu04_intra_dc_delta_rate, b->pu04_intra_dc_delta_rate);
    EXPECT_EQ(a->pu04_intra_angle_delta_rate, b->pu04_intra_angle_delta_rate);
    EXPECT_EQ(a->pu08_intra_planar_delta_rate, b->pu08_intra_planar_delta_rate);
    EXPECT_EQ(a->pu08_intra_dc_delta_rate, b->pu08_intra_dc_delta_rate);
    EXPECT_EQ(a->pu08_intra_angle_delta_rate, b->pu08_intra_angle_delta_rate);
    EXPECT_EQ(a->pu16_intra_planar_delta_rate, b->pu16_intra_planar_delta_rate);
    EXPECT_EQ(a->pu16_intra_dc_delta_rate, b->pu16_intra_dc_delta_rate);
    EXPECT_EQ(a->pu16_intra_angle_delta_rate, b->pu16_intra_angle_delta_rate);
    EXPECT_EQ(a->pu32_intra_planar_delta_rate, b->pu32_intra_planar_delta_rate);
    EXPECT_EQ(a->pu32_intra_dc_delta_rate, b->pu32_intra_dc_delta_rate);
    EXPECT_EQ(a->pu32_intra_angle_delta_rate, b->pu32_intra_angle_delta_rate);
    EXPECT_EQ(a->cu08_intra_delta_rate, b->cu08_intra_delta_rate);
    EXPECT_EQ(a->cu08_inter_delta_rate, b->cu08_inter_delta_rate);
    EXPECT_EQ(a->cu08_merge_delta_rate, b->cu08_merge_delta_rate);
    EXPECT_EQ(a->cu16_intra_delta_rate, b->cu16_intra_delta_rate);
    EXPECT_EQ(a->cu16_inter_delta_rate, b->cu16_inter_delta_rate);
    EXPECT_EQ(a->cu16_merge_delta_rate, b->cu16_merge_delta_rate);
    EXPECT_EQ(a->cu32_intra_delta_rate, b->cu32_intra_delta_rate);
    EXPECT_EQ(a->cu32_inter_delta_rate, b->cu32_inter_delta_rate);
    EXPECT_EQ(a->cu32_merge_delta_rate, b->cu32_merge_delta_rate);
    if (a->mode_decision_enable != b->mode_decision_enable ||
        a->pu04_delta_rate != b->pu04_delta_rate ||
        a->pu08_delta_rate != b->pu08_delta_rate ||
        a->pu16_delta_rate != b->pu16_delta_rate ||
        a->pu32_delta_rate != b->pu32_delta_rate ||
        a->pu04_intra_planar_delta_rate != b->pu04_intra_planar_delta_rate ||
        a->pu04_intra_dc_delta_rate != b->pu04_intra_dc_delta_rate ||
        a->pu04_intra_angle_delta_rate != b->pu04_intra_angle_delta_rate ||
        a->pu08_intra_planar_delta_rate != b->pu08_intra_planar_delta_rate ||
        a->pu08_intra_dc_delta_rate != b->pu08_intra_dc_delta_rate ||
        a->pu08_intra_angle_delta_rate != b->pu08_intra_angle_delta_rate ||
        a->pu16_intra_planar_delta_rate != b->pu16_intra_planar_delta_rate ||
        a->pu16_intra_dc_delta_rate != b->pu16_intra_dc_delta_rate ||
        a->pu16_intra_angle_delta_rate != b->pu16_intra_angle_delta_rate ||
        a->pu32_intra_planar_delta_rate != b->pu32_intra_planar_delta_rate ||
        a->pu32_intra_dc_delta_rate != b->pu32_intra_dc_delta_rate ||
        a->pu32_intra_angle_delta_rate != b->pu32_intra_angle_delta_rate ||
        a->cu08_intra_delta_rate != b->cu08_intra_delta_rate ||
        a->cu08_inter_delta_rate != b->cu08_inter_delta_rate ||
        a->cu08_merge_delta_rate != b->cu08_merge_delta_rate ||
        a->cu16_intra_delta_rate != b->cu16_intra_delta_rate ||
        a->cu16_inter_delta_rate != b->cu16_inter_delta_rate ||
        a->cu16_merge_delta_rate != b->cu16_merge_delta_rate ||
        a->cu32_intra_delta_rate != b->cu32_intra_delta_rate ||
        a->cu32_inter_delta_rate != b->cu32_inter_delta_rate ||
        a->cu32_merge_delta_rate!= b->cu32_merge_delta_rate) {
        return -1;
    }
    return 0;
}

TEST_F(MediaCodecTest, test_hb_mm_mc_get_mode_decision_config) {
    hb_s32 ret = 0;
    init_params_H265();

    hb_s32 (*getFunc)(media_codec_context_t *context, mc_video_mode_decision_params_t *params) = hb_mm_mc_get_mode_decision_config;
    hb_s32 (*setFunc)(media_codec_context_t *context, const mc_video_mode_decision_params_t *params) = hb_mm_mc_set_mode_decision_config;

    // 1. Test the values before initialize
    mc_video_mode_decision_params_t test1;
    memset(&test1, 0x00, sizeof(mc_video_mode_decision_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(test1.mode_decision_enable, (uint32_t)0);
    ASSERT_EQ(test1.pu04_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu08_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu16_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu32_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu04_intra_planar_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu04_intra_dc_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu04_intra_angle_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu08_intra_planar_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu08_intra_dc_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu08_intra_angle_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu16_intra_planar_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu16_intra_dc_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu16_intra_angle_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu32_intra_planar_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu32_intra_dc_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.pu32_intra_angle_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.cu08_intra_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.cu08_inter_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.cu08_merge_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.cu16_intra_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.cu16_inter_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.cu16_merge_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.cu32_intra_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.cu32_inter_delta_rate, (int32_t)0);
    ASSERT_EQ(test1.cu32_merge_delta_rate, (int32_t)0);

    // 2. Set the values before initialize
    mc_video_mode_decision_params_t mode_dec;
    memset(&mode_dec, 0x00, sizeof(mc_video_mode_decision_params_t));
    mode_dec.mode_decision_enable = 1;
    mode_dec.pu04_delta_rate = 200;
    mode_dec.pu04_intra_dc_delta_rate = 100;
    mode_dec.cu08_intra_delta_rate = 100;
    mode_dec.cu32_inter_delta_rate = 200;
    ret = setFunc(&context, &mode_dec);
    ASSERT_NE(ret, (int32_t)0);

    ret = hb_mm_mc_initialize(&context);
    ASSERT_EQ(ret, (int32_t)0);
    ret = getFunc(NULL, &mode_dec);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    ret = getFunc(&context, NULL);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    ret = setFunc(NULL, &mode_dec);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    ret = setFunc(&context, NULL);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    int32_t tmp = context.instance_index;
    context.instance_index = -1;
    ret = getFunc(&context, &mode_dec);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_INSTANCE);
    ret = setFunc(&context, &mode_dec);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_INSTANCE);
    context.instance_index = tmp;

    memset(&mode_dec, 0x00, sizeof(mc_video_mode_decision_params_t));
    mode_dec.mode_decision_enable = 1;
    mode_dec.pu04_delta_rate = 200;
    mode_dec.pu04_intra_dc_delta_rate = 100;
    mode_dec.cu08_intra_delta_rate = 100;
    mode_dec.cu32_inter_delta_rate = 200;
    ret = setFunc(&context, &mode_dec);
    ASSERT_EQ(ret, (int32_t)0);

    mode_dec.mode_decision_enable = 0;
    ret = setFunc(&context, &mode_dec);
    ASSERT_EQ(ret, (int32_t)0);

    // 3. Test the values before configure
    memset(&test1, 0x00, sizeof(mc_video_mode_decision_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_mode_decision(&test1, &mode_dec), (int32_t)0);

    ret = hb_mm_mc_configure(&context);
    ASSERT_EQ(ret, (int32_t)0);

    // 4. Test the values after configure
    memset(&test1, 0x00, sizeof(mc_video_mode_decision_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_mode_decision(&test1, &mode_dec), (int32_t)0);

    memset(&mode_dec, 0x00, sizeof(mc_video_mode_decision_params_t));
    mode_dec.mode_decision_enable = 1;
    mode_dec.pu04_delta_rate = 100;
    mode_dec.pu04_intra_dc_delta_rate = 200;
    mode_dec.cu08_intra_delta_rate = 200;
    mode_dec.cu32_inter_delta_rate = 100;
    ret = setFunc(&context, &mode_dec);
    ASSERT_EQ(ret, (int32_t)0);

    // 5. Test the values after configure again
    memset(&test1, 0x00, sizeof(mc_video_mode_decision_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_mode_decision(&test1, &mode_dec), (int32_t)0);

    memset(&mode_dec, 0x00, sizeof(mc_video_mode_decision_params_t));
    mode_dec.mode_decision_enable = 1;
    mode_dec.pu04_delta_rate = 50;
    mode_dec.pu04_intra_dc_delta_rate = 50;
    mode_dec.cu08_intra_delta_rate = 50;
    mode_dec.cu32_inter_delta_rate = 50;
    ret = setFunc(&context, &mode_dec);
    ASSERT_EQ(ret, (int32_t)0);

    // 6. Test the values after muti-setting
    memset(&test1, 0x00, sizeof(mc_video_mode_decision_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_mode_decision(&test1, &mode_dec), (int32_t)0);

    // Test after start pause stop
    ret = hb_mm_mc_start(&context, NULL);
    EXPECT_EQ(ret, (int32_t)0);
    memset(&test1, 0x00, sizeof(mc_video_mode_decision_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    mode_dec.mode_decision_enable=1;
    mode_dec.pu04_delta_rate=-1;
    mode_dec.pu04_intra_dc_delta_rate=-1;
    mode_dec.cu08_intra_delta_rate=-1;
    mode_dec.cu32_inter_delta_rate=-1;
    ret = setFunc(&context, &mode_dec);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);

    ret = hb_mm_mc_pause(&context);
    EXPECT_EQ(ret, (int32_t)0);
    memset(&test1, 0x00, sizeof(mc_video_mode_decision_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    mode_dec.mode_decision_enable=1;
    mode_dec.pu04_delta_rate=256;
    mode_dec.pu04_intra_dc_delta_rate=256;
    mode_dec.cu08_intra_delta_rate=256;
    mode_dec.cu32_inter_delta_rate=256;
    ret = setFunc(&context, &mode_dec);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);

    ret = hb_mm_mc_stop(&context);
    EXPECT_EQ(ret, (int32_t)0);
    memset(&test1, 0x00, sizeof(mc_video_mode_decision_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    mode_dec.mode_decision_enable=-1;
    mode_dec.pu04_delta_rate=200;
    mode_dec.pu04_intra_dc_delta_rate=200;
    mode_dec.cu08_intra_delta_rate=200;
    mode_dec.cu32_inter_delta_rate=200;
    ret = setFunc(&context, &mode_dec);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);

    ret = hb_mm_mc_release(&context);
    EXPECT_EQ(ret, (int32_t)0);
    memset(&test1, 0x00, sizeof(mc_video_mode_decision_params_t));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    mode_dec.mode_decision_enable=1;
    mode_dec.pu04_delta_rate=200;
    mode_dec.pu04_intra_dc_delta_rate=100;
    mode_dec.cu08_intra_delta_rate=100;
    mode_dec.cu32_inter_delta_rate=200;
    ret = setFunc(&context, &mode_dec);
    EXPECT_EQ(ret, HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
}
