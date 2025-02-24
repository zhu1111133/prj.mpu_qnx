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

int get_media_codec_descriptor(const media_codec_descriptor_t* media_codec_descriptor) {
	printf("------------------------------------\n");
	printf("long_name is : %s\n", media_codec_descriptor->long_name);
	printf("mime_type is ：%s\n", media_codec_descriptor->mime_types);
	printf("name is      : %s\n", media_codec_descriptor->name);
	printf("id is        : %d\n", (media_codec_id_t)media_codec_descriptor->id);
	printf("mode is      : %d\n", (media_codec_mode_t)media_codec_descriptor->mode);
	printf("------------------------------------\n");
	return 0;
}

TEST_F(MediaCodecTest, test_hb_mm_mc_get_descriptor) {
	// Test invalid parameters
	printf("Test get_descriptor with invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_get_descriptor(MEDIA_CODEC_ID_NONE), nullptr);
	EXPECT_EQ(hb_mm_mc_get_descriptor(MEDIA_CODEC_ID_TOTAL), nullptr);

	// Test normal case
	printf("Test get_descriptor with normal cases ......\n");
	const media_codec_descriptor_t* media_codec_descriptor;
	for (int id = MEDIA_CODEC_ID_H264; id <= MEDIA_CODEC_ID_AAC; id++) {
		media_codec_descriptor = hb_mm_mc_get_descriptor((media_codec_id_t)id);
		EXPECT_NE(media_codec_descriptor, nullptr);
		EXPECT_EQ(get_media_codec_descriptor(media_codec_descriptor), 0);
	}

	//repeat get descriptor for the same id
	printf("repeat get descriptor for the same id ......\n");
	for (int j = 0; j < 10; j++) {
		media_codec_descriptor = hb_mm_mc_get_descriptor(MEDIA_CODEC_ID_H264);
		EXPECT_EQ(get_media_codec_descriptor(media_codec_descriptor), 0);
	}

	printf("test sequence of invocation\n");
	media_codec_descriptor = hb_mm_mc_get_descriptor(MEDIA_CODEC_ID_H265);
	EXPECT_EQ(get_media_codec_descriptor(media_codec_descriptor), 0);

	init_params_H265();
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	media_codec_descriptor = hb_mm_mc_get_descriptor(MEDIA_CODEC_ID_H265);
	EXPECT_EQ(get_media_codec_descriptor(media_codec_descriptor), 0);

	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	media_codec_descriptor = hb_mm_mc_get_descriptor(MEDIA_CODEC_ID_H265);
	EXPECT_EQ(get_media_codec_descriptor(media_codec_descriptor), 0);

	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	media_codec_descriptor = hb_mm_mc_get_descriptor(MEDIA_CODEC_ID_H265);
	EXPECT_EQ(get_media_codec_descriptor(media_codec_descriptor), 0);
}
