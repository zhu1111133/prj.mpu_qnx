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


TEST_F(MediaCodecTest, test_hb_mm_mc_register_audio_encoder_unregister) {
	int handle;
	mc_audio_encode_param_t encoder;
	memset(&encoder, 0x0, sizeof(mc_audio_encode_param_t));
	encoder.ff_type = MEDIA_CODEC_ID_AAC;
	snprintf(encoder.ff_codec_name, sizeof(encoder.ff_codec_name), "aacenc");
	encoder.ff_audio_open_encoder = ff_audio_aac_open_encoder;
	encoder.ff_audio_encode_frame = ff_audio_aac_encode_frm;
	encoder.ff_audio_close_encoder = ff_audio_aac_close_encoder;

	// Test register_audio_encoder in normal
	printf("Test register_audio_encoder ......\n");
	EXPECT_EQ(hb_mm_mc_register_audio_encoder(&handle, &encoder), (int32_t)0);

	printf("Test register_audio_encoder again......\n");
	EXPECT_EQ(hb_mm_mc_register_audio_encoder(&handle, &encoder), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED); //0

	printf("Test unregister_audio_encoder ......\n");
	EXPECT_EQ(hb_mm_mc_unregister_audio_encoder(handle), (int32_t)0);

	printf("Test unregister_audio_encoder again......\n");
	EXPECT_EQ(hb_mm_mc_unregister_audio_encoder(handle), (int32_t)HB_MEDIA_ERR_CODEC_NOT_FOUND); //454

	// Test register_audio_encoder invalid parameters
	printf("Test register_audio_encoder invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_register_audio_encoder(NULL, &encoder), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_register_audio_encoder(&handle, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
}
