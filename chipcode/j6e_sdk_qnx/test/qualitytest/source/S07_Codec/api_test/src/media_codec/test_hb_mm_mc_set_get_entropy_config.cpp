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

static int32_t compare_entropy_params(mc_h264_entropy_params_t *a,
                mc_h264_entropy_params_t *b) {
    EXPECT_EQ(a->entropy_coding_mode, b->entropy_coding_mode);
    if (a->entropy_coding_mode != b->entropy_coding_mode) {
        return -1;
    }
    return 0;
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_entropy_config) {
    init_params_H264();
    hb_s32 ret = 0;
    hb_s32 (*getFunc)(media_codec_context_t *context, mc_h264_entropy_params_t *params) = hb_mm_mc_get_entropy_config;
    hb_s32 (*setFunc)(media_codec_context_t *context, const mc_h264_entropy_params_t *params) = hb_mm_mc_set_entropy_config;

    // 1. Test the values before initialize
    context.codec_id = MEDIA_CODEC_ID_H265;
    mc_h264_entropy_params_t test1;
    memset(&test1, 0x00, sizeof(test1));
    ret = getFunc(&context, &test1);
    ASSERT_NE(ret, (int32_t)0);

    // 2. Test the values before initialize
    context.codec_id = MEDIA_CODEC_ID_H264;
    memset(&test1, 0x00, sizeof(test1));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(test1.entropy_coding_mode, (uint32_t)1);

    ret = getFunc(NULL, &test1);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    ret = getFunc(&context, NULL);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);

    // 3. Set the values before initialize
    mc_h264_entropy_params_t entropy_params;
    memset(&entropy_params, 0x00, sizeof(entropy_params));
    entropy_params.entropy_coding_mode = 0;
    ret = setFunc(&context, &entropy_params);
    ASSERT_NE(ret, (int32_t)0);
    ret = setFunc(NULL, &entropy_params);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    ret = setFunc(&context, NULL);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);

    ret = hb_mm_mc_initialize(&context);
    ASSERT_EQ(ret, (int32_t)0);

    memset(&entropy_params, 0x00, sizeof(entropy_params));
    entropy_params.entropy_coding_mode = 0;
    ret = setFunc(&context, &entropy_params);
    ASSERT_EQ(ret, (int32_t)0);
    entropy_params.entropy_coding_mode = -1;
    ret = setFunc(&context, &entropy_params);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    entropy_params.entropy_coding_mode = 2;
    ret = setFunc(&context, &entropy_params);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    entropy_params.entropy_coding_mode = 0;

    int32_t tmp = context.instance_index;
    context.instance_index = -1;
    ret = getFunc(&context, &test1);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_INSTANCE);
    ret = setFunc(&context, &entropy_params);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_INSTANCE);
    context.instance_index = tmp;

    // 4. Test the values before configure
    memset(&test1, 0x00, sizeof(test1));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_entropy_params(&test1, &entropy_params), (int32_t)0);

    ret = hb_mm_mc_configure(&context);
    ASSERT_EQ(ret, (int32_t)0);

    // 5. Test the values after configure
    memset(&test1, 0x00, sizeof(test1));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_entropy_params(&test1, &entropy_params), (int32_t)0);

    memset(&entropy_params, 0x00, sizeof(entropy_params));
    entropy_params.entropy_coding_mode = 1;
    ret = setFunc(&context, &entropy_params);
    ASSERT_EQ(ret, (int32_t)0);

    // 6. Test the values after configure again
    memset(&test1, 0x00, sizeof(test1));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_entropy_params(&test1, &entropy_params), (int32_t)0);

    memset(&entropy_params, 0x00, sizeof(entropy_params));
    entropy_params.entropy_coding_mode = 0;
    ret = setFunc(&context, &entropy_params);
    ASSERT_EQ(ret, (int32_t)0);

    // 7. Test the values after muti-setting
    memset(&test1, 0x00, sizeof(test1));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_entropy_params(&test1, &entropy_params), (int32_t)0);

    // 8. test after start and pause
    ret = hb_mm_mc_start(&context, NULL);
    EXPECT_EQ(ret, (int32_t)0);
    memset(&test1, 0x00, sizeof(test1));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_entropy_params(&test1, &entropy_params), (int32_t)0);

    memset(&entropy_params, 0x00, sizeof(entropy_params));
    entropy_params.entropy_coding_mode = -1;
    ret = setFunc(&context, &entropy_params);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    entropy_params.entropy_coding_mode = 0;

    ret = hb_mm_mc_pause(&context);
    EXPECT_EQ(ret, (int32_t)0);
    memset(&test1, 0x00, sizeof(test1));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);
    ASSERT_EQ(compare_entropy_params(&test1, &entropy_params), (int32_t)0);

    memset(&entropy_params, 0x00, sizeof(entropy_params));
    entropy_params.entropy_coding_mode = -1;
    ret = setFunc(&context, &entropy_params);
    EXPECT_EQ(ret, HB_MEDIA_ERR_INVALID_PARAMS);
    entropy_params.entropy_coding_mode = 0;

    ret = hb_mm_mc_stop(&context);
    EXPECT_EQ(ret, (int32_t)0);
    memset(&test1, 0x00, sizeof(test1));
    ret = getFunc(&context, &test1);
    ASSERT_EQ(ret, (int32_t)0);

    memset(&entropy_params, 0x00, sizeof(entropy_params));
    entropy_params.entropy_coding_mode = 0;
    ret = setFunc(&context, &entropy_params);
    ASSERT_EQ(ret, (int32_t)0);

    ret = hb_mm_mc_release(&context);
    EXPECT_EQ(ret, (int32_t)0);
    ret = getFunc(&context, &test1);
    EXPECT_EQ(ret, (int32_t)0);
    ret = setFunc(&context, &entropy_params);
    EXPECT_EQ(ret, HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
}