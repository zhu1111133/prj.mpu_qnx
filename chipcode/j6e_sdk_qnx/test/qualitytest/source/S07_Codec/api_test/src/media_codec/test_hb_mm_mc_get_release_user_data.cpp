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

void get_release_user_data(media_codec_context_t* in_context, hb_s32& ret, hb_s32 time_out) {
	mc_user_data_buffer_t test;
	memset(&test, 0x00, sizeof(mc_user_data_buffer_t));
	//Get values
	ret = hb_mm_mc_get_user_data(in_context, &test, time_out);
	printf("test data size is %d\n", test.size);
	printf("test data phys_addr is %lu\n", test.phys_addr);
	printf("test data virt_addr is %p\n", test.virt_addr);
	//Release values
	if (!ret) {
		EXPECT_EQ(hb_mm_mc_release_user_data(in_context, &test), 0);
	}
	return;
}

TEST_F(MediaCodecTest, test_hb_mm_mc_get_release_user_data_H265) {
	init_dec_params_H265();

	// Test get&release_user_data before initialize
	printf("Test get&release_user_data before initialize ......\n");
	mc_user_data_buffer_t test1;
	memset(&test1, 0x00, sizeof(mc_user_data_buffer_t));
	EXPECT_EQ(hb_mm_mc_get_user_data(&context, &test1, 100), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	printf("test1 data size is %d\n", test1.size);
	printf("test1 data phys_addr is %lu\n", test1.phys_addr);
	printf("test1 data virt_addr is %p\n", test1.virt_addr);

	EXPECT_EQ(hb_mm_mc_release_user_data(&context, &test1), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	mc_user_data_buffer_t test2;
	memset(&test2, 0x00, sizeof(mc_user_data_buffer_t));
	EXPECT_EQ(hb_mm_mc_get_user_data(NULL, &test2, 100), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_user_data(&context, NULL, 100), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release_user_data(NULL, &test2), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release_user_data(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_get_user_data(&context, &test2, 100), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_release_user_data(&context, &test2), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;
	hb_s32 get_ret;
	// Test get&release_user_data after initialize
	printf("Test get&release_user_data after initialize ......\n");
	get_release_user_data(&context, get_ret, 100);
	EXPECT_EQ(get_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release_user_data(&context, &test1), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test get&release_user_data after configure
	printf("Test get&release_user_data after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	get_release_user_data(&context, get_ret, 1000);
	EXPECT_EQ(get_ret, (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT);

	// Test get&release_user_data again
	printf("Test get&release_user_data again ......\n");
	get_release_user_data(&context, get_ret, 0);
	EXPECT_EQ(get_ret, (int32_t)HB_MEDIA_ERR_UNKNOWN);

	// Test get&release_user_data after start
	printf("Test get&release_user_data after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	get_release_user_data(&context, get_ret, 1000);
	EXPECT_EQ(get_ret, (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT);
	EXPECT_EQ(hb_mm_mc_release_user_data(&context, &test1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test get&release_user_data after pause
	printf("Test get&release_user_data after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	get_release_user_data(&context, get_ret, 1000);
	EXPECT_EQ(get_ret, (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT);

	// Test get&release_user_data after stop
	printf("Test get&release_user_data after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	get_release_user_data(&context, get_ret, 100);
	EXPECT_EQ(get_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release_user_data(&context, &test1), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test get&release_user_data after release
	printf("Test get&release_user_data after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	get_release_user_data(&context, get_ret, 100);
	EXPECT_EQ(get_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release_user_data(&context, &test1), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test encoding 
	init_params_H265();
	printf("Test get&release_user_data when encoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_user_data(&context, &test1, 100), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release_user_data(&context, &test1), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
