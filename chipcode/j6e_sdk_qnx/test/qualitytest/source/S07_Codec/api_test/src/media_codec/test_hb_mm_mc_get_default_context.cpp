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



TEST_F(MediaCodecTest, test_hb_mm_mc_get_default_context) {
	media_codec_context_t context;
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_get_default_context(MEDIA_CODEC_ID_NONE,
		TRUE, &context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_default_context(MEDIA_CODEC_ID_TOTAL,
		FALSE, &context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_default_context(MEDIA_CODEC_ID_H264,
		FALSE, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test normal case
	printf("Test normal cases ......\n");
	for (int id = MEDIA_CODEC_ID_H265; id <= MEDIA_CODEC_ID_AAC; id++) {
		EXPECT_EQ(hb_mm_mc_get_default_context((media_codec_id_t)id,
			FALSE, &context), (int32_t)0);
		EXPECT_EQ(0, printf_context(&context));

		EXPECT_EQ(hb_mm_mc_get_default_context((media_codec_id_t)id,
			TRUE, &context), (int32_t)0);
		EXPECT_EQ(0, printf_context(&context));
	}

}
