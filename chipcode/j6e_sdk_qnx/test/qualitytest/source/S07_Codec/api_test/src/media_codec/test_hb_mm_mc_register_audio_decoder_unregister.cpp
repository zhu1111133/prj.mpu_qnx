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


#define gettid() syscall(SYS_gettid)
#define MAX_FILE_PATH               256
#define FALSE 0
#define TRUE 1
#define TAG "[MediaCodecTest]"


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

TEST_F(MediaCodecTest, test_hb_mm_mc_register_audio_decoder_unregister) {
	int handle;
	int handle_agein;
	mc_audio_decode_param_t decoder;
	memset(&decoder, 0x0, sizeof(mc_audio_encode_param_t));
	decoder.ff_type = MEDIA_CODEC_ID_AAC;
	snprintf(decoder.ff_codec_name, sizeof(decoder.ff_codec_name), "aacenc");
	decoder.ff_audio_open_decoder = ff_audio_aac_open_decoder;
	decoder.ff_audio_decode_frame = ff_audio_aac_decode_frm;
	decoder.ff_audio_close_decoder = ff_audio_aac_close_decoder;
	// Test register_audio_decoder in normal
	printf("Test register_audio_decoder ......\n");
	EXPECT_EQ(hb_mm_mc_register_audio_decoder(&handle, &decoder), (int32_t)0);

	printf("Test register_audio_decoder again......\n");
	EXPECT_EQ(hb_mm_mc_register_audio_decoder(&handle_agein, &decoder), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	printf("Test unregister_audio_decoder ......\n");
	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)0);

	printf("Test unregister_audio_decoder again......\n");
	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)HB_MEDIA_ERR_CODEC_NOT_FOUND);//454

	// Test register_audio_decoder invalid parameters
	printf("Test register_audio_decoder invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_register_audio_decoder(NULL, &decoder), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_register_audio_decoder(&handle, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
}

