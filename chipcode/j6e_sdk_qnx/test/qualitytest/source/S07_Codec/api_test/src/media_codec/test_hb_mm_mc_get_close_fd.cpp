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


TEST_F(MediaCodecTest, test_hb_mm_mc_get_close_fd_H265) {
	init_params_H265();
	hb_s32 selectFd = -1;

	//Test get_close_fd before initialize
	printf("Test get_close_fd before initialize ......\n");
	EXPECT_EQ(hb_mm_mc_get_fd(&context, &selectFd), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(0, printf_context(&context));
	printf("selectFd = %d\n", selectFd);
	EXPECT_EQ(hb_mm_mc_close_fd(&context, selectFd), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_get_fd(NULL, &selectFd), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_fd(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_close_fd(NULL, selectFd), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_close_fd(&context, -1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_get_fd(&context, &selectFd), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	printf("selectFd = %d\n", selectFd);
	EXPECT_EQ(0, printf_context(&context));
	EXPECT_EQ(hb_mm_mc_close_fd(&context, selectFd), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	// Test get_close_fd after initialize
	printf("Test get_close_fd after initialize ......\n");
	EXPECT_EQ(hb_mm_mc_get_fd(&context, &selectFd), (int32_t)0);
	EXPECT_GE(selectFd, 0);
	if (selectFd < 0) {
		return;
	}
	EXPECT_EQ(hb_mm_mc_close_fd(&context, selectFd), (int32_t)0);
	selectFd = -1;

	// Test get_close_fd after configure
	printf("Test get_close_fd after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_fd(&context, &selectFd), (int32_t)0);
	EXPECT_GE(selectFd, 0);
	if (selectFd < 0) {
		return;
	}

	EXPECT_EQ(hb_mm_mc_close_fd(&context, selectFd), (int32_t)0);
	selectFd = -1;

	// Test get_close_fd again
	printf("Test get_close_fd again ......\n");
	EXPECT_EQ(hb_mm_mc_get_fd(&context, &selectFd), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_fd(&context, &selectFd), (int32_t)0);
	EXPECT_GE(selectFd, 0);
	if (selectFd < 0) {
		return;
	}

	EXPECT_EQ(hb_mm_mc_close_fd(&context, selectFd), (int32_t)0);
	selectFd = -1;
	EXPECT_EQ(hb_mm_mc_close_fd(&context, selectFd), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	selectFd = -1;

	// Test get_close_fd after start
	printf("Test get_close_fd after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_fd(&context, &selectFd), (int32_t)0);
	EXPECT_GE(selectFd, 0);
	if (selectFd < 0) {
		return;
	}

	EXPECT_EQ(hb_mm_mc_close_fd(&context, selectFd), (int32_t)0);
	selectFd = -1;

	// Test get_close_fd after pause
	printf("Test get_close_fd after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_fd(&context, &selectFd), (int32_t)0);
	EXPECT_GE(selectFd, 0);
	if (selectFd < 0) {
		return;
	}

	EXPECT_EQ(hb_mm_mc_close_fd(&context, selectFd), (int32_t)0);
	selectFd = -1;

	// Test get_close_fd after stop
	printf("Test get_close_fd after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_fd(&context, &selectFd), (int32_t)0);
	EXPECT_GE(selectFd, 0);
	if (selectFd < 0) {
		return;
	}

	EXPECT_EQ(hb_mm_mc_close_fd(&context, selectFd), (int32_t)0);
	selectFd = -1;

	// Test get_close_fd after release
	printf("Test get_close_fd after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_fd(&context, &selectFd), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_close_fd(&context, selectFd), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	selectFd = -1;

	// Test decoding
	init_dec_params_H265();
	printf("Test get_close_fd when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_fd(&context, &selectFd), (int32_t)0);
	EXPECT_GE(selectFd, 0);
	if (selectFd < 0) {
		return;
	}
	EXPECT_EQ(hb_mm_mc_close_fd(&context, selectFd), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
