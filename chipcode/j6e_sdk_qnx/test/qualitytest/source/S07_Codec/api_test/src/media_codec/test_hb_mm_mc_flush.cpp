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

TEST_F(MediaCodecTest, test_hb_mm_mc_flush_H265) {

	init_params_H265();

	media_codec_state_t state = MEDIA_CODEC_STATE_NONE;

	// Test before initialization
	printf("Test before initialization ......\n");
	EXPECT_EQ(hb_mm_mc_flush(&context),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	// Test before configure
	printf("Test before configure ......\n");
	EXPECT_EQ(hb_mm_mc_flush(&context),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);

	//Test before start
	printf("Test before start ......\n");
	EXPECT_EQ(hb_mm_mc_flush(&context),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_flush(NULL),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test modified instance_index
	printf("Test modified instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_flush(&context),
		(int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	EXPECT_EQ(hb_mm_mc_get_state(&context, &state), (int32_t)0);
	EXPECT_EQ(state, (int32_t)MEDIA_CODEC_STATE_STARTED); //MEDIA_CODEC_STATE_STARTED状态

	// Test normal case
	printf("Test normal case ......\n");
	EXPECT_EQ(hb_mm_mc_flush(&context), (int32_t)0); //450,HB_MEDIA_ERR_OPERATION_NOT_ALLOWED

	EXPECT_EQ(hb_mm_mc_get_state(&context, &state), (int32_t)0);
	EXPECT_EQ(state, (int32_t)MEDIA_CODEC_STATE_STARTED); //MEDIA_CODEC_STATE_ERROR状态

	// Test flush again
	printf("Test flush again ......\n");
	EXPECT_EQ(hb_mm_mc_flush(&context), (int32_t)0); //450,HB_MEDIA_ERR_OPERATION_NOT_ALLOWED

	// Test after stop
	printf("Test after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0); //450,HB_MEDIA_ERR_OPERATION_NOT_ALLOWED
	EXPECT_EQ(hb_mm_mc_flush(&context),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	// Test after release
	printf("Test after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_flush(&context),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
}
