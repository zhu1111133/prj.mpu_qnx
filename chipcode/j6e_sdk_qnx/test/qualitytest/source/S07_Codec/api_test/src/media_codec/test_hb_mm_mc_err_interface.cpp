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

TEST_F(MediaCodecTest, test_hb_mm_strerror) {
	char info[256];
	hb_mm_strerror(-1, info, 256);
	EXPECT_EQ(strncmp(info, "Operation not permitted", 256), (int32_t)0);
	hb_mm_strerror(-26435436, info, 256);
	EXPECT_EQ(strncmp(info, "Error number -26435436 occurred", 256), (int32_t)0);
	hb_mm_strerror(-268435455, info, 256);
	EXPECT_EQ(strncmp(info, "Unknown error", 256), (int32_t)0);
	hb_mm_strerror(0, info, 256);
	EXPECT_EQ(strncmp(info, "Error number 0 occurred", 256), (int32_t)0);
	EXPECT_EQ(hb_mm_strerror(0, NULL, 256), (int32_t)-1);
	EXPECT_EQ(hb_mm_strerror(0, info, 1), (int32_t)-1);
	EXPECT_EQ(hb_mm_strerror(0, info, 256), (int32_t)-1);
}

TEST_F(MediaCodecTest, test_hb_mm_make_error_string) {
	char info[256];
	EXPECT_EQ(strncmp(hb_mm_make_error_string(-1, info, 256),
		"Operation not permitted", 256), (int32_t)0);
	EXPECT_EQ(strncmp(hb_mm_make_error_string(-26435436, info, 256),
		"Error number -26435436 occurred", 256), (int32_t)0);
	EXPECT_EQ(strncmp(hb_mm_make_error_string(-268435455, info, 256),
		"Unknown error", 256), (int32_t)0);
	EXPECT_EQ(strncmp(hb_mm_make_error_string(0, info, 256),
		"Error number 0 occurred", 256), (int32_t)0);
	EXPECT_EQ(hb_mm_make_error_string(0, NULL, 256), (char *)NULL);
	EXPECT_EQ(hb_mm_make_error_string(0, info, 1), info);
	EXPECT_EQ(hb_mm_make_error_string(0, info, 256), info);
}
