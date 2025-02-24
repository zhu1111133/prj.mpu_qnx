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

TEST_F(MediaCodecTest, test_hb_mm_mc_request_idr_header_H265) {
	init_params_H265();
	//Test request_idr_header before initialize
	printf("Test request_idr_header before initialize ......\n");
	EXPECT_EQ(hb_mm_mc_request_idr_header(&context, 1), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_request_idr_header(NULL, 1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_request_idr_header(&context, -1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS); //[0,2]
	EXPECT_EQ(hb_mm_mc_request_idr_header(&context, 3), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_request_idr_header(&context, 1), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	// Test request_idr_header after initialize
	printf("Test request_idr_header after initialize ......\n");
	EXPECT_EQ(hb_mm_mc_request_idr_header(&context, 1), (int32_t)0);

	/*Unsupported dynamic request idr header for current product.*/

	// Test request_idr_header after configure
	printf("Test request_idr_header after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_request_idr_header(&context, 0), (int32_t)0);

	// Test request_idr_header again
	printf("Test request_idr_header again ......\n");
	EXPECT_EQ(hb_mm_mc_request_idr_header(&context, 0), (int32_t)0);

	// Test request_idr_header after start
	printf("Test request_idr_header after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_request_idr_header(&context, 2), (int32_t)0);

	// Test request_idr_header after pause
	printf("Test request_idr_header after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_request_idr_header(&context, 0), (int32_t)0);

	// Test request_idr_header after stop
	printf("Test request_idr_header after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_request_idr_header(&context, 1), (int32_t)0);

	// Test request_idr_header after release
	printf("Test request_idr_header after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_request_idr_header(&context, 1), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test decoding 
	init_dec_params_H265();
	printf("Test request_idr_header when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_enable_idr_frame(&context, 1), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}