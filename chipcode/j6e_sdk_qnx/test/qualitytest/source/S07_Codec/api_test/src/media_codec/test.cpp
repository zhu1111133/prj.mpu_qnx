// /*
// * Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
// *  \file   media_codec_api_gtest_j5.cpp
// *  \brief  test codec api
// *  \author jinkai.shen
// *  \date   2023.09.20
// */

// #include <iostream>
// #include <time.h>
// #include <unistd.h>
// #include <sys/syscall.h>
// #include <gtest/gtest.h>


// #ifdef __cplusplus
// extern "C" {
// #endif  /* __cplusplus */
// #include "libswresample/swresample.h"
// #include "libavutil/frame.h"
// #include "libavformat/avformat.h"
// #include "libavcodec/avcodec.h"
// #ifdef __cplusplus
// }
// #endif  /* __cplusplus */

// #include "common.h"

// using namespace ::testing;

// class MediaCodecTest :public testing::TestWithParam<int> {
// // class MediaCodecTest :public testing::TestWithParam<tuple<bool, int, bool> {
// // protected:
// // 	static void SetUpTestCase() {
// // 		std::cout << "Setup MediaCodecTest test case" << std::endl;
// // 		char command[MAX_FILE_PATH];
// // 		snprintf(command, MAX_FILE_PATH, "%s%s",
// //                     "mkdir -p ", G_OUTPUT_PREFIX);
// //         	std::cout<<command;
// // 		system(command);
// // 	}

// // 	static void TearDownTestCase() {
// // 		std::cout << "Tear down MediaCodecTest test case" << std::endl;
// // 	}

// // 	virtual void SetUp() {
// // 	}

// // 	virtual void TearDown() {
// // 	}

// // public:

// };


// INSTANTIATE_TEST_SUITE_P(Test_initialize, MediaCodecTest, testing::Values(0,1,2,3));
// // INSTANTIATE_TEST_CASE_P(Test_initialize, MediaCodecTest, testing::Values(0,1,2,3));
// // INSTANTIATE_TYPED_TEST_CASE_P(Test_initialize, MediaCodecTest, testing::Values(0,1,2,3));
// // INSTANTIATE_TYPED_TEST_SUITE_P(Test_initialize, MediaCodecTest, testing::Values(0,1,2,3));

// TEST_P(MediaCodecTest, test) {
// 	int a = GetParam();
//     // bool a = get<0>(GetParam())
//     // int b = get<1>(GetParam())
//     // bool c = get<2>(GetParam())
// 	init_params_H265();

// 	// Test NULL parameters
// 	printf("Test NULL parameters ......\n");
// 	EXPECT_EQ(hb_mm_mc_initialize(NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

// 	// Test invalid parameters
// 	printf("Test invalid parameters ......\n");
// 	context.codec_id = MEDIA_CODEC_ID_NONE;
// 	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
// 	context.codec_id = MEDIA_CODEC_ID_TOTAL;
// 	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

// 	// Test normal case
// 	printf("Test normal case ......\n");
// 	context.codec_id = MEDIA_CODEC_ID_H265;
// 	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
// 	EXPECT_NE(context.instance_index, -1);

// 	// Test reinitialize
// 	printf("Test reinitialize ......\n");
// 	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

// 	// Test modified instance_index
// 	printf("Test modified instance_index ......\n");
// 	int32_t tmp = context.instance_index;
// 	context.instance_index = a;
// 	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
// 	context.instance_index = tmp;

// 	//Test after release
// 	printf("Test after release ......\n");
// 	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
// 	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
// 	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
// }
