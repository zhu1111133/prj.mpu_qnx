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

TEST_F(MediaCodecTest, test_hb_mm_mc_insert_user_data_H265) {
	init_params_H265();

	uint8_t uuid[] = "dc45e9bde6d948b7962cd820d923eeef+HorizonAI";
	hb_u32 length = sizeof(uuid) / sizeof(uuid[0]);

	//Test insert_user_data before initialize
	printf("Test insert_user_data before initialize ......\n");
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_insert_user_data(NULL, uuid, length), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, NULL, length), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, -1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, 1025), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	// Test insert_user_data after initialize
	printf("Test insert_user_data after initialize ......\n");
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)0);

	// Test insert_user_data after configure
	printf("Test insert_user_data after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)0);

	// Test insert_user_data again
	printf("Test insert_user_data again ......\n");
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)0);

	// Test insert_user_data after start
	printf("Test insert_user_data after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)0);

	// Test insert_user_data after pause
	printf("Test insert_user_data after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)0);//5

	// Test insert_user_data after stop
	printf("Test insert_user_data after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)0);//6
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)0);//7
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)0);//8
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)0);//9
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)0);//10
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)HB_MEDIA_ERR_PARAMS_SET_FAILURE);//11 User data cache is full!

	// Test insert_user_data after release
	printf("Test insert_user_data after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test decoding 
	init_dec_params_H265();
	printf("Test insert_user_data when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_insert_user_data(&context, uuid, length), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
