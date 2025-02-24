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
		mOutputPrefix = G_OUTPUT_PREFIX;
		mInputPrefix = G_VIDEO_INPUT_PREFIX;
		mJpegInputPrefix = G_JPEG_INPUT_PREFIX;
		mMjpegInputPrefix = G_JPEG_INPUT_PREFIX;
		mOutputSpecPrefix = G_VIDEO_OUTPUT_SPEC_PREFIX;
		mInputSpecPrefix = G_VIDEO_INPUT_SPEC_PREFIX;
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

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_H265) {
	init_params_H265();

	// Test before initialization
	printf("Test before initialization ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	// Test after initialization
	printf("Test after initialization ......\n");

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_configure(NULL),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	//Test modified instance_index
	printf("Test modified instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_configure(&context),
		(int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	// Test normal case
	printf("Test normal case ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);

	// Test configuration again
	printf("Test configuration again ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	printf("Test after release......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context),
		(int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

}

/********************Test Configure Params*******************/
#ifdef APARAMTEST
TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_bit_rate1) {
	init_params_flac();
	//bit_rate
	audio_params->bit_rate = -1;
	audio_params->frame_buf_count = 200;
	audio_params->packet_count = 200;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_bit_rate2) {
	init_params_flac();

	//bit_rate
	audio_params->bit_rate = 320001;
	audio_params->frame_buf_count = 200;
	audio_params->packet_count = 200;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_bit_rate3) {
	init_params_flac();

	//bit_rate
	audio_params->bit_rate = 0.5;
	audio_params->frame_buf_count = 200;
	audio_params->packet_count = 200;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_bit_rate4) {
	init_params_flac();

	// bit_rate
	// audio_params->bit_rate = 1;
	audio_params->frame_buf_count = 200;
	audio_params->packet_count = 200;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_frame_size) {
	init_params_flac();
	//frame_size
	audio_params->bit_rate = 16000;
	audio_params->frame_size = 5;
	audio_params->frame_buf_count = 200;
	audio_params->packet_count = 200;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_frame_buf_count1) {
	init_params_flac();

	//frame_buf_count
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 0;
	audio_params->packet_count = 200;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_frame_buf_count2) {
	init_params_flac();

	//frame_buf_count
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 201;
	audio_params->packet_count = 200;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

/* TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_frame_buf_count4) {
	init_params_flac();
	EXPECT_EQ(hb_mm_mc_get_default_context(context.codec_id, TRUE, &context), (int32_t)0);
	//frame_buf_count
	audio_params->bit_rate = 16000;
	//audio_params->frame_buf_count = 1;
	audio_params->packet_count = 200;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_packet_count1) {
	init_params_flac();

	//packet_count
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 0;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_packet_count2) {
	init_params_flac();

	//packet_count
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 201;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_packet_count3) {
	init_params_flac();

	//packet_count
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 1.5;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

/* TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_packet_count4) {
	init_params_flac();
	EXPECT_EQ(hb_mm_mc_get_default_context(context.codec_id, TRUE, &context), (int32_t)0);
	//packet_count
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	//audio_params->packet_count = 1;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_channel_layout1) {
	init_params_flac();

	//channel_layout
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_NONE;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_channel_layout3) {
	init_params_flac();

	//channel_layout
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_TOTAL;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//无效默认值
/* TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_channel_layout4) {
	init_params_flac();

	//channel_layout
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	//audio_params->channel_layout =  MC_AV_CHANNEL_LAYOUT_TOTAL;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_channels1) {
	init_params_flac();

	//channels
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = -1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_channels2) {
	init_params_flac();

	//channels
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 3;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//无效默认值
/* TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_channels3) {
	init_params_flac();

	//channels
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	//audio_params->channels = 3;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

//error，默认值取值应为-1有效，实际4无效
/* TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_config_profile3) {
	init_params_flac();
	printf("audio_flac_config.profile: %d\n", audio_flac_config.profile);
	//config_profile
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	//audio_flac_config.profile = MC_FLAC_LPC_TYPE_TOTAOL ;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

//error 默认取值5有效，实际13无效
/* TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_compression_level3) {
	init_params_flac();

	//compression_level
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_FIXED;
	//audio_flac_config.compression_level = 13;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

//error 关联profile、type默认值错误
/* TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_config) {
	init_params_flac();

	//config
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	//audio_flac_config.profile = MC_FLAC_LPC_TYPE_FIXED ;
	//audio_flac_config.compression_level = 13;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_config_profile1) {
	init_params_flac();

	//config_profile
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_DEFAULT;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_config_profile2) {
	init_params_flac();

	//config_profile
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_TOTAOL;
	audio_flac_config.compression_level = 12;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	printf("audio_flac_config.profile: %d\n", audio_flac_config.profile);

}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_compression_level1) {
	init_params_flac();

	//compression_level
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_FIXED;
	audio_flac_config.compression_level = -1;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_compression_level2) {
	init_params_flac();

	//compression_level
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_flac_config.profile = MC_FLAC_LPC_TYPE_FIXED;
	audio_flac_config.compression_level = 13;
	audio_params->enc_config = &audio_flac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_sample_fmt1) {
	//sample_fmt
	mc_audio_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context,0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 100;
	params->packet_count = 100;
	params->sample_fmt = MC_AV_SAMPLE_FMT_TOTAL;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	config.compression_level = 12;
	params->enc_config = &config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

/* TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_sample_fmt2) {
	//sample_fmt
	mc_audio_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context,0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 100;
	params->packet_count = 100;
	//params->sample_fmt = MC_AV_SAMPLE_FMT_TOTAL;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	config.compression_level = 12;
	params->enc_config = &config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_sample_fmt3) {
	//sample_fmt
	mc_audio_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context,0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 100;
	params->packet_count = 100;
	params->sample_fmt = MC_AV_SAMPLE_FMT_NONE;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	config.compression_level = 12;
	params->enc_config = &config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_sample_rate1) {
	//sample_rate
	mc_audio_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context,0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 100;
	params->packet_count = 100;
	params->sample_fmt = MC_AV_SAMPLE_FMT_U8;
	params->sample_rate = MC_AV_SAMPLE_RATE_TOTAL;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	config.compression_level = 12;
	params->enc_config = &config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//无效默认值
/* TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_sample_rate2) {
	//sample_rate
	mc_audio_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context,0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 100;
	params->packet_count = 100;
	params->sample_fmt = MC_AV_SAMPLE_FMT_U8;
	//params->sample_rate = MC_AV_SAMPLE_RATE_TOTAL;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	config.compression_level = 12;
	params->enc_config = &config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
 */
TEST_F(MediaCodecTest, test_encoding_case_audio_flac_params_sample_rate3) {
	//sample_rate
	mc_audio_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context,0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 100;
	params->packet_count = 100;
	params->sample_fmt = MC_AV_SAMPLE_FMT_U8;
	params->sample_rate = MC_AV_SAMPLE_RATE_NONE;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_LEVINSON;
	config.compression_level = 12;
	params->enc_config = &config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//aac_enc
TEST_F(MediaCodecTest, test_encoding_case_audio_aac_params_bit_rate1) {
	init_params_aac();

	//bit_rate
	audio_params->bit_rate = -1;
	audio_params->frame_buf_count = 200;
	audio_params->packet_count = 200;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_aac_config.profile = MC_AAC_PROFILE_MAIN;
	audio_aac_config.type = MC_AAC_DATA_TYPE_ADTS;
	audio_params->enc_config = &audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_unregister_audio_encoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_aac_params_bit_rate2) {
	init_params_aac();

	//bit_rate
	audio_params->bit_rate = 320001;
	audio_params->frame_buf_count = 200;
	audio_params->packet_count = 200;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_aac_config.profile = MC_AAC_PROFILE_MAIN;
	audio_aac_config.type = MC_AAC_DATA_TYPE_ADTS;
	audio_params->enc_config = &audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_unregister_audio_encoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_aac_params_bit_rate3) {
	init_params_aac();

	//bit_rate
	audio_params->bit_rate = 0.5;
	audio_params->frame_buf_count = 200;
	audio_params->packet_count = 200;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_aac_config.profile = MC_AAC_PROFILE_MAIN;
	audio_aac_config.type = MC_AAC_DATA_TYPE_ADTS;
	audio_params->enc_config = &audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_unregister_audio_encoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

/* TEST_F(MediaCodecTest, test_encoding_case_audio_aac_params_bit_rate4) {
	init_params_aac();

	//bit_rate
	//audio_params->bit_rate = 0.5;
	audio_params->frame_buf_count = 200;
	audio_params->packet_count = 200;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_aac_config.profile = MC_AAC_PROFILE_MAIN;
	audio_aac_config.type = MC_AAC_DATA_TYPE_ADTS;
	audio_params->enc_config = &audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_unregister_audio_encoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

//error，默认值取值MAIN有效,实际取值TOTAL无效
//TEST_F(MediaCodecTest, test_encoding_case_audio_aac_params_config_profile2) {
//	init_params_aac();
//	//config_profile
//	audio_params->bit_rate = 16000;
//	audio_params->frame_buf_count = 100;
//	audio_params->packet_count = 100;
//	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
//	audio_params->channels = 1;
//	//audio_aac_config.profile = MC_AAC_PROFILE_TOTAL;
//	audio_aac_config.type = MC_AAC_DATA_TYPE_ADTS;
//	audio_params->enc_config = &audio_aac_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_unregister_audio_encoder(handle), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

//error，默认值ADTS有效，实际total无效
//TEST_F(MediaCodecTest, test_encoding_case_audio_aac_params_config_type2) {
//	init_params_aac();
//	//config_type
//	audio_params->bit_rate = 16000;
//	audio_params->frame_buf_count = 100;
//	audio_params->packet_count = 100;
//	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
//	audio_params->channels = 1;
//	audio_aac_config.profile = MC_AAC_PROFILE_MAIN;
//	//audio_aac_config.type = MC_AAC_DATA_TYPE_TOTAOL;
//	audio_params->enc_config = &audio_aac_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_unregister_audio_encoder(handle), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

//error，关联profile、type默认值错误
//TEST_F(MediaCodecTest, test_encoding_case_audio_aac_params_config) {
//	init_params_aac();
//	//config
//	audio_params->bit_rate = 16000;
//	audio_params->frame_buf_count = 100;
//	audio_params->packet_count = 100;
//	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
//	audio_params->channels = 1;
//	//audio_aac_config.profile = MC_AAC_PROFILE_MAIN;
//	//audio_aac_config.type = MC_AAC_DATA_TYPE_TOTAOL;
//	audio_params->enc_config = &audio_aac_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_unregister_audio_encoder(handle), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

TEST_F(MediaCodecTest, test_encoding_case_audio_aac_params_config_profile1) {
	init_params_aac();
	//config_profile
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_aac_config.profile = MC_AAC_PROFILE_TOTAL;
	audio_aac_config.type = MC_AAC_DATA_TYPE_ADTS;
	audio_params->enc_config = &audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_unregister_audio_encoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_aac_params_config_type1) {
	init_params_aac();

	//config_type
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_aac_config.profile = MC_AAC_PROFILE_MAIN;
	audio_aac_config.type = MC_AAC_DATA_TYPE_TOTAOL;
	audio_params->enc_config = &audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_unregister_audio_encoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//mulaw_enc

TEST_F(MediaCodecTest, test_encoding_case_audio_mulaw_params_frame_buf_count1) {
	init_params_mulaw();

	//frame_buf_count
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 0;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_mulaw_params_frame_buf_count2) {
	init_params_mulaw();

	//frame_buf_count
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 201;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

/* TEST_F(MediaCodecTest, test_encoding_case_audio_mulaw_params_frame_buf_count3) {
	init_params_mulaw();

	//frame_buf_count
	audio_params->bit_rate = 16000;
	//audio_params->frame_buf_count = 201;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

//alaw_enc

TEST_F(MediaCodecTest, test_encoding_case_audio_alaw_params_packet_count1) {
	init_params_alaw();

	//packet_count
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 0;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_alaw_params_packet_count2) {
	init_params_alaw();

	//packet_count
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 201;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

/* TEST_F(MediaCodecTest, test_encoding_case_audio_alaw_params_packet_count3) {
	init_params_alaw();

	//packet_count
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	//audio_params->packet_count = 0;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

//adpcm_enc
TEST_F(MediaCodecTest, test_encoding_case_audio_adpcm_params_channel_layout1) {
	init_params_adpcm();

	//channel_layout
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_NONE;
	audio_params->channels = 1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//g726_enc
TEST_F(MediaCodecTest, test_encoding_case_audio_g726_params_channels1) {
	init_params_g726();

	//channels
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = -1;
	audio_g726_config.bit_rate = MC_G726_BPS_32K;
	audio_params->enc_config = &audio_g726_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_encoding_case_audio_g726_params_channels2) {
	init_params_g726();

	//channels
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 3;
	audio_g726_config.bit_rate = MC_G726_BPS_32K;
	audio_params->enc_config = &audio_g726_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

/* TEST_F(MediaCodecTest, test_encoding_case_audio_g726_params_channels3) {
	init_params_g726();

	//channels
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	//audio_params->channels = 3;
	audio_g726_config.bit_rate = MC_G726_BPS_32K;
	audio_params->enc_config = &audio_g726_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

TEST_F(MediaCodecTest, test_encoding_case_audio_g726_params_config_bit_rate1) {
	init_params_g726();

	//config_bit_rate
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	audio_g726_config.bit_rate = MC_G726_BPS_TOTAL;
	audio_params->enc_config = &audio_g726_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

/* TEST_F(MediaCodecTest, test_encoding_case_audio_g726_params_config_bit_rate2) {
	init_params_g726();

	//config_bit_rate
	audio_params->bit_rate = 16000;
	audio_params->frame_buf_count = 100;
	audio_params->packet_count = 100;
	audio_params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_params->channels = 1;
	//audio_g726_config.bit_rate = MC_G726_BPS_TOTAL;
	audio_params->enc_config = &audio_g726_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

TEST_F(MediaCodecTest, test_encoding_case_audio_g726_params_sample_fmt) {
	//sample_fmt
	mc_audio_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM_G726;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_NONE;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_g726_enc_config_t config;
	config.bit_rate = MC_G726_BPS_32K;
	params->enc_config = &config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//encoder_err
TEST_F(MediaCodecTest, test_encoding_case_audio_g726_params_encoder) {
	mc_audio_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM_G726;
	context.encoder = FALSE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_FLT;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_g726_enc_config_t config;
	config.bit_rate = MC_G726_BPS_32K;
	params->enc_config = &config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//flac_dec
TEST_F(MediaCodecTest, test_decoding_case_audio_flac_params_feed_mode1) {
	//feed_mode
	init_dec_params_flac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_NONE;
	dec_audio_params->packet_buf_size = 32768;
	dec_audio_params->packet_count = 5;
	dec_audio_params->frame_cache_size = 128;
	dec_audio_params->frame_buf_count = 5;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_flac_params_feed_mode2) {
	//feed_mode
	init_dec_params_flac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_TOTAL;
	dec_audio_params->packet_buf_size = 32768;
	dec_audio_params->packet_count = 5;
	dec_audio_params->frame_cache_size = 128;
	dec_audio_params->frame_buf_count = 5;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

/* TEST_F(MediaCodecTest, test_decoding_case_audio_flac_params_feed_mode3) {
	//feed_mode
	init_dec_params_flac();
	//dec_audio_params->feed_mode = MC_FEEDING_MODE_TOTAL;
	dec_audio_params->packet_buf_size = 32768;
	dec_audio_params->packet_count = 5;
	dec_audio_params->frame_cache_size = 128;
	dec_audio_params->frame_buf_count = 5;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

TEST_F(MediaCodecTest, test_decoding_case_audio_flac_params_packet_buf_size1) {
	//packet_buf_size
	init_dec_params_flac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_audio_params->packet_buf_size = -1;
	dec_audio_params->packet_count = 5;
	dec_audio_params->frame_cache_size = 128;
	dec_audio_params->frame_buf_count = 5;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_flac_params_packet_buf_size2) {
	//packet_buf_size
	init_dec_params_flac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_audio_params->packet_buf_size = 40000;
	dec_audio_params->packet_count = 5;
	dec_audio_params->frame_cache_size = 128;
	dec_audio_params->frame_buf_count = 5;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

/* TEST_F(MediaCodecTest, test_decoding_case_audio_flac_params_packet_buf_size3) {
	//packet_buf_size
	init_dec_params_flac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	//dec_audio_params->packet_buf_size = 40000;
	dec_audio_params->packet_count = 5;
	dec_audio_params->frame_cache_size = 128;
	dec_audio_params->frame_buf_count = 5;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

TEST_F(MediaCodecTest, test_decoding_case_audio_flac_params_packet_count1) {
	//packet_count
	init_dec_params_flac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_audio_params->packet_buf_size = 32768;
	dec_audio_params->packet_count = 0;
	dec_audio_params->frame_cache_size = 128;
	dec_audio_params->frame_buf_count = 5;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_flac_params_packet_count2) {
	//packet_count
	init_dec_params_flac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_audio_params->packet_buf_size = 32768;
	dec_audio_params->packet_count = 201;
	dec_audio_params->frame_cache_size = 128;
	dec_audio_params->frame_buf_count = 5;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

/* TEST_F(MediaCodecTest, test_decoding_case_audio_flac_params_packet_count3) {
	//packet_count
	init_dec_params_flac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_audio_params->packet_buf_size = 32768;
	//dec_audio_params->packet_count = 201;
	dec_audio_params->frame_cache_size = 128;
	dec_audio_params->frame_buf_count = 5;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

TEST_F(MediaCodecTest, test_decoding_case_audio_flac_params_frame_buf_count1) {
	//frame_buf_count
	init_dec_params_flac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_audio_params->packet_buf_size = 32768;
	dec_audio_params->packet_count = 5;
	dec_audio_params->frame_cache_size = 128;
	dec_audio_params->frame_buf_count = 0;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_flac_params_frame_buf_count2) {
	//frame_buf_count
	init_dec_params_flac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_audio_params->packet_buf_size = 32768;
	dec_audio_params->packet_count = 5;
	dec_audio_params->frame_cache_size = 128;
	dec_audio_params->frame_buf_count = 201;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

/* TEST_F(MediaCodecTest, test_decoding_case_audio_flac_params_frame_buf_count3) {
	//frame_buf_count 应5
	init_dec_params_flac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_audio_params->packet_buf_size = 32768;
	dec_audio_params->packet_count = 5;
	dec_audio_params->frame_cache_size = 128;
	//dec_audio_params->frame_buf_count = 201;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

//aac_dec
TEST_F(MediaCodecTest, test_decoding_case_audio_aac_params_feed_mode1) {
	//feed_mode1
	init_dec_params_aac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_NONE;
	dec_audio_aac_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_aac_config.channels = 1;
	dec_audio_aac_config.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	dec_audio_params->dec_config = &dec_audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	printf("handle: %d\n", handle);
	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_aac_params_feed_mode2) {
	//feed_mode1
	init_dec_params_aac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_TOTAL;
	dec_audio_aac_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_aac_config.channels = 1;
	dec_audio_aac_config.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	dec_audio_params->dec_config = &dec_audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_aac_params_feed_mode3) {
	//feed_mode1
	init_dec_params_aac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	dec_audio_aac_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_aac_config.channels = 1;
	dec_audio_aac_config.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	dec_audio_params->dec_config = &dec_audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_aac_params_config_sample_rate1) {
	//config.sample_rate
	init_dec_params_aac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	dec_audio_aac_config.sample_rate = MC_AV_SAMPLE_RATE_NONE;
	dec_audio_aac_config.channels = 1;
	dec_audio_aac_config.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	dec_audio_params->dec_config = &dec_audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_aac_params_config_sample_rate2) {
	//config.sample_rate
	init_dec_params_aac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	dec_audio_aac_config.sample_rate = MC_AV_SAMPLE_RATE_TOTAL;
	dec_audio_aac_config.channels = 1;
	dec_audio_aac_config.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	dec_audio_params->dec_config = &dec_audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//无效默认值
//TEST_F(MediaCodecTest, test_decoding_case_audio_aac_params_config_sample_rate3) {
//	//config.sample_rate
//	init_dec_params_aac();
//	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
//	//dec_audio_aac_config.sample_rate = MC_AV_SAMPLE_RATE_TOTAL;
//	dec_audio_aac_config.channels = 1;
//	dec_audio_aac_config.sample_fmt = MC_AV_SAMPLE_FMT_S16;
//	dec_audio_params->dec_config = &dec_audio_aac_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
//	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

TEST_F(MediaCodecTest, test_decoding_case_audio_aac_params_config_channels1) {
	//config.channels
	init_dec_params_aac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	dec_audio_aac_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_aac_config.channels = -1;
	dec_audio_aac_config.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	dec_audio_params->dec_config = &dec_audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_aac_params_config_channels2) {
	//config.channels
	init_dec_params_aac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	dec_audio_aac_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_aac_config.channels = 3;
	dec_audio_aac_config.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	dec_audio_params->dec_config = &dec_audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//无效默认值
//TEST_F(MediaCodecTest, test_decoding_case_audio_aac_params_config_channels3) {
//	//config.channels
//	init_dec_params_aac();
//	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
//	dec_audio_aac_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
//	//dec_audio_aac_config.channels = 3;
//	dec_audio_aac_config.sample_fmt = MC_AV_SAMPLE_FMT_S16;
//	dec_audio_params->dec_config = &dec_audio_aac_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
//	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

TEST_F(MediaCodecTest, test_decoding_case_audio_aac_params_config_sample_fmt1) {
	//config.sample_fmt
	init_dec_params_aac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	dec_audio_aac_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_aac_config.channels = 1;
	dec_audio_aac_config.sample_fmt = MC_AV_SAMPLE_FMT_NONE;
	dec_audio_params->dec_config = &dec_audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_aac_params_config_sample_fmt2) {
	//config.sample_fmt
	init_dec_params_aac();
	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	dec_audio_aac_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_aac_config.channels = 1;
	dec_audio_aac_config.sample_fmt = MC_AV_SAMPLE_FMT_TOTAL;
	dec_audio_params->dec_config = &dec_audio_aac_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//无效默认值  值不固定，有概率pass或者fail
//TEST_F(MediaCodecTest, test_decoding_case_audio_aac_params_config_sample_fmt3) {
//	//config.sample_fmt
//	init_dec_params_aac();
//	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
//	dec_audio_aac_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
//	dec_audio_aac_config.channels = 1;
//	//dec_audio_aac_config.sample_fmt = MC_AV_SAMPLE_FMT_TOTAL;
//	dec_audio_params->dec_config = &dec_audio_aac_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
//	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

//无效默认值  值不固定，有概率pass或者fail
//TEST_F(MediaCodecTest, test_decoding_case_audio_aac_params_config) {
//	//config.sample_fmt
//	init_dec_params_aac();
//	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
//	dec_audio_aac_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
//	//dec_audio_aac_config.channels = 1;
//	//dec_audio_aac_config.sample_fmt = MC_AV_SAMPLE_FMT_S16;
//	dec_audio_params->dec_config = &dec_audio_aac_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
//	EXPECT_EQ(hb_mm_mc_unregister_audio_decoder(handle), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

//mulaw_dec
TEST_F(MediaCodecTest, test_decoding_case_audio_mulaw_params_packet_buf_size1) {
	//packet_buf_size
	init_dec_params_mulaw();
	dec_audio_params->packet_buf_size = -1;
	dec_audio_mulaw_config.channels = 1;
	dec_audio_mulaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_params->dec_config = &dec_audio_mulaw_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_mulaw_params_packet_buf_size2) {
	//packet_buf_size
	init_dec_params_mulaw();
	dec_audio_params->packet_buf_size = 0;
	dec_audio_mulaw_config.channels = 1;
	dec_audio_mulaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_params->dec_config = &dec_audio_mulaw_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
//无效默认值  值不固定，有概率pass或者fail
//TEST_F(MediaCodecTest, test_decoding_case_audio_mulaw_params_packet_buf_size3) {
//	//packet_buf_size
//	init_dec_params_mulaw();
//	//dec_audio_params->packet_buf_size = -1;
//	dec_audio_mulaw_config.channels = 1;
//	dec_audio_mulaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
//	dec_audio_params->dec_config = &dec_audio_mulaw_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

TEST_F(MediaCodecTest, test_decoding_case_audio_mulaw_params_config_channels1) {
	//config.channels
	init_dec_params_mulaw();
	dec_audio_params->packet_buf_size = 1024;
	dec_audio_mulaw_config.channels = -1;
	dec_audio_mulaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_params->dec_config = &dec_audio_mulaw_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_mulaw_params_config_channels2) {
	//config.channels
	init_dec_params_mulaw();
	dec_audio_params->packet_buf_size = 1024;
	dec_audio_mulaw_config.channels = 3;
	dec_audio_mulaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_params->dec_config = &dec_audio_mulaw_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//无效默认值  值不固定，有概率pass或者fail
//TEST_F(MediaCodecTest, test_decoding_case_audio_mulaw_params_config_channels3) {
//	//config.channels
//	init_dec_params_mulaw();
//	dec_audio_params->packet_buf_size = 1024;
//	//dec_audio_mulaw_config.channels = 3;
//	dec_audio_mulaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
//	dec_audio_params->dec_config = &dec_audio_mulaw_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

TEST_F(MediaCodecTest, test_decoding_case_audio_mulaw_params_config_sample_rate1) {
	//config.sample_rate
	init_dec_params_mulaw();
	dec_audio_params->packet_buf_size = 1024;
	dec_audio_mulaw_config.channels = 1;
	dec_audio_mulaw_config.sample_rate = MC_AV_SAMPLE_RATE_NONE;
	dec_audio_params->dec_config = &dec_audio_mulaw_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_mulaw_params_config_sample_rate2) {
	//config.sample_rate
	init_dec_params_mulaw();
	dec_audio_params->packet_buf_size = 1024;
	dec_audio_mulaw_config.channels = 1;
	dec_audio_mulaw_config.sample_rate = MC_AV_SAMPLE_RATE_TOTAL;
	dec_audio_params->dec_config = &dec_audio_mulaw_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//无效默认值  值不固定，有概率pass或者fail
//TEST_F(MediaCodecTest, test_decoding_case_audio_mulaw_params_config_sample_rate3) {
//	//config.sample_rate
//	init_dec_params_mulaw();
//	dec_audio_params->packet_buf_size = 1024;
//	dec_audio_mulaw_config.channels = 1;
//	//dec_audio_mulaw_config.sample_rate = MC_AV_SAMPLE_RATE_TOTAL;
//	dec_audio_params->dec_config = &dec_audio_mulaw_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

//无效默认值  值不固定，有概率pass或者fail
//TEST_F(MediaCodecTest, test_decoding_case_audio_mulaw_params_config) {
//	//config
//	init_dec_params_mulaw();
//	dec_audio_params->packet_buf_size = 1024;
//	//dec_audio_mulaw_config.channels = 1;
//	//dec_audio_mulaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
//	dec_audio_params->dec_config = &dec_audio_mulaw_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

//alaw_dec
TEST_F(MediaCodecTest, test_decoding_case_audio_alaw_params_packet_count1) {
	//packet_count
	init_dec_params_alaw();
	dec_audio_params->packet_count = 0;
	dec_audio_alaw_config.channels = 1;
	dec_audio_alaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_params->dec_config = &dec_audio_alaw_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_alaw_params_packet_count2) {
	//packet_count
	init_dec_params_alaw();
	dec_audio_params->packet_count = 201;
	dec_audio_alaw_config.channels = 1;
	dec_audio_alaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_params->dec_config = &dec_audio_alaw_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

/* TEST_F(MediaCodecTest, test_decoding_case_audio_alaw_params_packet_count3) {
	//packet_count
	init_dec_params_alaw();
	//dec_audio_params->packet_count = 201;
	dec_audio_alaw_config.channels = 1;
	dec_audio_alaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_params->dec_config = &dec_audio_alaw_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

TEST_F(MediaCodecTest, test_decoding_case_audio_alaw_params_config_channels1) {
	//config.channels
	init_dec_params_alaw();
	dec_audio_params->packet_count = 5;
	dec_audio_alaw_config.channels = -1;
	dec_audio_alaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_params->dec_config = &dec_audio_alaw_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//无效默认值  值不固定，有概率pass或者fail
//TEST_F(MediaCodecTest, test_decoding_case_audio_alaw_params_config_channels2) {
//	//config.channels
//	init_dec_params_alaw();
//	dec_audio_params->packet_count = 5;
//	//dec_audio_alaw_config.channels = 0;
//	dec_audio_alaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
//	dec_audio_params->dec_config = &dec_audio_alaw_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

TEST_F(MediaCodecTest, test_decoding_case_audio_alaw_params_config_channels3) {
	//config.channels
	init_dec_params_alaw();
	dec_audio_params->packet_count = 5;
	dec_audio_alaw_config.channels = 3;
	dec_audio_alaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_params->dec_config = &dec_audio_alaw_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_alaw_params_config_sample_rate1) {
	//config.sample_rate
	init_dec_params_alaw();
	dec_audio_params->packet_count = 5;
	dec_audio_alaw_config.channels = 1;
	dec_audio_alaw_config.sample_rate = MC_AV_SAMPLE_RATE_NONE;
	dec_audio_params->dec_config = &dec_audio_alaw_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_alaw_params_config_sample_rate2) {
	//config.sample_rate
	init_dec_params_alaw();
	dec_audio_params->packet_count = 5;
	dec_audio_alaw_config.channels = 1;
	dec_audio_alaw_config.sample_rate = MC_AV_SAMPLE_RATE_TOTAL;
	dec_audio_params->dec_config = &dec_audio_alaw_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//无效默认值  值不固定，有概率pass或者fail
//TEST_F(MediaCodecTest, test_decoding_case_audio_alaw_params_config_sample_rate3) {
//	//config.sample_rate
//	init_dec_params_alaw();
//	dec_audio_params->packet_count = 5;
//	dec_audio_alaw_config.channels = 1;
//	//dec_audio_alaw_config.sample_rate = MC_AV_SAMPLE_RATE_TOTAL;
//	dec_audio_params->dec_config = &dec_audio_alaw_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

//无效默认值  值不固定，有概率pass或者fail
//TEST_F(MediaCodecTest, test_decoding_case_audio_alaw_params_config) {
//	//config
//	init_dec_params_alaw();
//	dec_audio_params->packet_count = 5;
//	//dec_audio_alaw_config.channels = 1;
//	//dec_audio_alaw_config.sample_rate = MC_AV_SAMPLE_RATE_TOTAL;
//	dec_audio_params->dec_config = &dec_audio_alaw_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

//g726_dec
TEST_F(MediaCodecTest, test_decoding_case_audio_g726_params_frame_cache_size1) {
	//frame_cache_size
	init_dec_params_g726();
	dec_audio_params->frame_cache_size = 0;
	dec_audio_g726_config.bit_rate = MC_G726_BPS_32K;
	dec_audio_params->dec_config = &dec_audio_g726_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_g726_params_frame_cache_size2) {
	//frame_cache_size
	init_dec_params_g726();
	dec_audio_params->frame_cache_size = 201;
	dec_audio_g726_config.bit_rate = MC_G726_BPS_32K;
	dec_audio_params->dec_config = &dec_audio_g726_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_g726_params_frame_cache_size3) {
	//frame_cache_size
	init_dec_params_g726();
	printf("dec_audio_params->frame_cache_size = %d\n", dec_audio_params->frame_cache_size);//5
	dec_audio_g726_config.bit_rate = MC_G726_BPS_32K;
	dec_audio_params->dec_config = &dec_audio_g726_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_g726_params_config_bit_rate1) {
	//config.bit_rate
	init_dec_params_g726();
	dec_audio_params->frame_cache_size = 100;
	dec_audio_g726_config.bit_rate = MC_G726_BPS_TOTAL;
	dec_audio_params->dec_config = &dec_audio_g726_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

//无效默认值  值不固定，有概率pass或者fail
//TEST_F(MediaCodecTest, test_decoding_case_audio_g726_params_config_bit_rate2) {
//	//config.bit_rate
//	init_dec_params_g726();
//	dec_audio_params->frame_cache_size = 100;
//	//dec_audio_g726_config.bit_rate = MC_G726_BPS_TOTAL;
//	dec_audio_params->dec_config = &dec_audio_g726_config;
//	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
//	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
//	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
//}

//adpcm_dec
TEST_F(MediaCodecTest, test_decoding_case_audio_adpcm_params_frame_buf_count1) {
	//frame_buf_count
	init_dec_params_adpcm();
	dec_audio_params->frame_buf_count = 0;
	dec_audio_adpcm_config.channels = 1;
	dec_audio_params->dec_config = &dec_audio_adpcm_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_adpcm_params_frame_buf_count2) {
	//frame_buf_count
	init_dec_params_adpcm();
	dec_audio_params->frame_buf_count = 201;
	dec_audio_adpcm_config.channels = 1;
	dec_audio_params->dec_config = &dec_audio_adpcm_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_adpcm_params_frame_buf_count3) {
	//frame_buf_count
	init_dec_params_adpcm();
	dec_audio_params->frame_buf_count = -1;
	dec_audio_adpcm_config.channels = 1;
	dec_audio_params->dec_config = &dec_audio_adpcm_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_adpcm_params_config_channels1) {
	//config.channels
	init_dec_params_adpcm();
	dec_audio_params->frame_buf_count = 5;
	dec_audio_adpcm_config.channels = -1;
	dec_audio_params->dec_config = &dec_audio_adpcm_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_adpcm_params_config_channels2) {
	//config.channels
	init_dec_params_adpcm();
	dec_audio_params->frame_buf_count = 5;
	dec_audio_adpcm_config.channels = 0;
	dec_audio_params->dec_config = &dec_audio_adpcm_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_decoding_case_audio_adpcm_params_config_channels3) {
	//config.channels
	init_dec_params_adpcm();
	dec_audio_params->frame_buf_count = 5;
	dec_audio_adpcm_config.channels = 3;
	dec_audio_params->dec_config = &dec_audio_adpcm_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

/* TEST_F(MediaCodecTest, test_decoding_case_audio_adpcm_params_config_channels4) {
	//config.channels
	init_dec_params_adpcm();
	dec_audio_params->frame_buf_count = 5;
	//dec_audio_adpcm_config.channels = 3;
	dec_audio_params->dec_config = &dec_audio_adpcm_config;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
} */

#endif
#ifdef VPARAMTEST
TEST_F(MediaCodecTest, test_H264_enc) {
	int32_t ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H264;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, 0);
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}
// H265_config_params
TEST_F(MediaCodecTest, test_H265_config_params_msppe_n1) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	params->h265_enc_config.main_still_picture_profile_enable = -1;
	// params->h265_enc_config.h265_tier = 1;
	// params->h265_enc_config.transform_skip_enabled_flag = 1;
	// params->h265_enc_config.tmvp_enable = 1;
	// params->h265_enc_config.wpp_enable = 1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_H265_config_params_msppe_2) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	params->h265_enc_config.main_still_picture_profile_enable = 2;
	// params->h265_enc_config.h265_tier = 1;
	// params->h265_enc_config.transform_skip_enabled_flag = 1;
	// params->h265_enc_config.tmvp_enable = 1;
	// params->h265_enc_config.wpp_enable = 1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_H265_config_params_tier_n1) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	// params->h265_enc_config.main_still_picture_profile_enable = 2;
	params->h265_enc_config.h265_tier = -1;
	// params->h265_enc_config.transform_skip_enabled_flag = 1;
	// params->h265_enc_config.tmvp_enable = 1;
	// params->h265_enc_config.wpp_enable = 1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_H265_config_params_tier_2) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	// params->h265_enc_config.main_still_picture_profile_enable = 2;
	params->h265_enc_config.h265_tier = 2;
	// params->h265_enc_config.transform_skip_enabled_flag = 1;
	// params->h265_enc_config.tmvp_enable = 1;
	// params->h265_enc_config.wpp_enable = 1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_H265_config_params_tier_1_level_LEVEL3_1) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	// params->h265_enc_config.main_still_picture_profile_enable = 2;
	params->h265_enc_config.h265_tier = 1;
	params->h265_enc_config.h265_level = MC_H265_LEVEL3_1;
	// params->h265_enc_config.transform_skip_enabled_flag = 1;
	// params->h265_enc_config.tmvp_enable = 1;
	// params->h265_enc_config.wpp_enable = 1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_H265_config_params_tier_1_level_LEVEL3) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	// params->h265_enc_config.main_still_picture_profile_enable = 2;
	params->h265_enc_config.h265_tier = 1;
	params->h265_enc_config.h265_level = MC_H265_LEVEL3;
	// params->h265_enc_config.transform_skip_enabled_flag = 1;
	// params->h265_enc_config.tmvp_enable = 1;
	// params->h265_enc_config.wpp_enable = 1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_H265_config_params_tier_1_level_LEVEL2_1) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	// params->h265_enc_config.main_still_picture_profile_enable = 2;
	params->h265_enc_config.h265_tier = 1;
	params->h265_enc_config.h265_level = MC_H265_LEVEL2_1;
	// params->h265_enc_config.transform_skip_enabled_flag = 1;
	// params->h265_enc_config.tmvp_enable = 1;
	// params->h265_enc_config.wpp_enable = 1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_H265_config_params_tier_1_level_LEVEL2) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	// params->h265_enc_config.main_still_picture_profile_enable = 2;
	params->h265_enc_config.h265_tier = 1;
	params->h265_enc_config.h265_level = MC_H265_LEVEL2;
	// params->h265_enc_config.transform_skip_enabled_flag = 1;
	// params->h265_enc_config.tmvp_enable = 1;
	// params->h265_enc_config.wpp_enable = 1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_H265_config_params_tier_1_level_LEVEL1) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	// params->h265_enc_config.main_still_picture_profile_enable = 2;
	params->h265_enc_config.h265_tier = 1;
	params->h265_enc_config.h265_level = MC_H265_LEVEL1;
	// params->h265_enc_config.transform_skip_enabled_flag = 1;
	// params->h265_enc_config.tmvp_enable = 1;
	// params->h265_enc_config.wpp_enable = 1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_H265_config_params_tsef_n1) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	// params->h265_enc_config.main_still_picture_profile_enable = 2;
	// params->h265_enc_config.h265_tier = 2;
	params->h265_enc_config.transform_skip_enabled_flag = -1;
	// params->h265_enc_config.tmvp_enable = 1;
	// params->h265_enc_config.wpp_enable = 1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_H265_config_params_tsef_2) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	// params->h265_enc_config.main_still_picture_profile_enable = 2;
	// params->h265_enc_config.h265_tier = 2;
	params->h265_enc_config.transform_skip_enabled_flag = 2;
	// params->h265_enc_config.tmvp_enable = 1;
	// params->h265_enc_config.wpp_enable = 1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_H265_config_params_tmvp_n1) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	// params->h265_enc_config.main_still_picture_profile_enable = 2;
	// params->h265_enc_config.h265_tier = 2;
	// params->h265_enc_config.transform_skip_enabled_flag = 2;
	params->h265_enc_config.tmvp_enable = -1;
	// params->h265_enc_config.wpp_enable = 1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_H265_config_params_tmvp_2) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	// params->h265_enc_config.main_still_picture_profile_enable = 2;
	// params->h265_enc_config.h265_tier = 2;
	// params->h265_enc_config.transform_skip_enabled_flag = 2;
	params->h265_enc_config.tmvp_enable = 2;
	// params->h265_enc_config.wpp_enable = 1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_H265_config_params_wpp_n1) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	// params->h265_enc_config.main_still_picture_profile_enable = 2;
	// params->h265_enc_config.h265_tier = 2;
	// params->h265_enc_config.transform_skip_enabled_flag = 2;
	// params->h265_enc_config.tmvp_enable = 2;
	params->h265_enc_config.wpp_enable = -1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_H265_config_params_wpp_2) {
	int ret = 0;
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 640;
	params->height = 480;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 30;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	//h265_config
	// params->h265_enc_config.main_still_picture_profile_enable = 2;
	// params->h265_enc_config.h265_tier = 2;
	// params->h265_enc_config.transform_skip_enabled_flag = 2;
	// params->h265_enc_config.tmvp_enable = 2;
	params->h265_enc_config.wpp_enable = 2;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_video_width) {
	//width  ---H265：[256,8192]
	printf("Test mc_video_codec_enc_params_t.width ......\n");
	init_params_H265();
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// 超边界
	params->width = 256-8;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->width = 8192+8;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// 非8对齐
	params->width = 256+1;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->width = 8192-1;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->width = 256;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	params->width = 8192;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);

	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_video_height) {
	//height  ---H265：[128,4096]
	printf("Test mc_video_codec_enc_params_t.height ......\n");
	init_params_H265();
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// 超边界
	params->height = 128-8;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->height = 4096+8;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// 非8对齐
	params->height = 128+1;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->height = 4096-1;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->height = 128;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	params->height = 4096;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_video_pix_fmt) {
	//pix_fmt  ---H265：MC_PIXEL_FORMAT_YUV420P, MC_PIXEL_FORMAT_NV12, MC_PIXEL_FORMAT_NV21
	printf("Test mc_video_codec_enc_params_t.pix_fmt ......\n");
	init_params_H265();
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_NV21;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_NV16;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_NV61;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_YVYU422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_UYVY422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_VYUY422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_YUV444;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->pix_fmt = MC_PIXEL_FORMAT_NV24;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->pix_fmt = MC_PIXEL_FORMAT_NV42;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->pix_fmt = MC_PIXEL_FORMAT_YUV440P;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->pix_fmt = MC_PIXEL_FORMAT_YUV400;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_enc_case_video_frame_buf_count) {
	//frame_buf_count  ---H265:[1,31],MJPEG/JPEG:[1,65536]

	printf("Test mc_video_codec_enc_params_t.frame_buf_count ......\n");
	init_params_H265();
	params->frame_buf_count = 0;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->frame_buf_count = 65537;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->frame_buf_count = 32;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_video_external_frame_buf) {
	//external_frame_buf  ---[0,1]
	printf("Test mc_video_codec_enc_params_t.external_frame_buf ......\n");
	init_params_H265();
	params->external_frame_buf = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->external_frame_buf = 2;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_video_bitstream_buf_count) {
	//bitstream_buf_count  ---[1,65536]
	printf("Test mc_video_codec_enc_params_t.bitstream_buf_count ......\n");
	init_params_H265();
	params->bitstream_buf_count = 0;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->bitstream_buf_count = 65537;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_video_bitstream_buf_size) {
	//bitstream_buf_size ---[1,65536]
	printf("Test mc_video_codec_enc_params_t.bitstream_buf_size ......\n");
	init_params_H265();

	params->bitstream_buf_size = 0;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);

	params->bitstream_buf_size = 65537;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_video_mc_video_rate_control_mode_t) {
	//mc_video_rate_control_mode_t ---[0, 11]
	printf("Test mc_video_codec_enc_params_t.mc_video_rate_control_mode_t ......\n");
	init_params_H265();

	params->rc_params.mode= (mc_video_rate_control_mode_t)-2;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->rc_params.mode= (mc_video_rate_control_mode_t)20;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_video_rot_degree) {
	//rot_degree ---[0, 3]
	printf("Test mc_video_codec_enc_params_t.rot_degree  ......\n");
	init_params_H265();

	params->rot_degree= (mc_rotate_degree_t)-1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->rot_degree= (mc_rotate_degree_t)5;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_video_mir_direction) {
	//mir_direction ---[0, 3]
	printf("Test mc_video_codec_enc_params_t.mir_direction ......\n");
	init_params_H265();

	params->mir_direction= (mc_mirror_direction_t)-1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->mir_direction= (mc_mirror_direction_t)5;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_video_frame_cropping_flag) {
	//frame_cropping_flag ---0, 1
	printf("Test mc_video_codec_enc_params_t.frame_cropping_flag  ......\n");
	init_params_H265();

	params->frame_cropping_flag= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->frame_cropping_flag= 2;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_video_crop_rect_x_pos) {
	//x_pos ---[0, 8192]
	printf("Test mc_video_codec_enc_params_t.x_pos  ......\n");
	init_params_H265();

	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->crop_rect.x_pos= 8193;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
// TEST_F(MediaCodecTest, test_enc_case_video_enable_user_pts) {
// 	//enable_user_pts ---TRUE, FALSE
// 	printf("Test mc_video_codec_enc_params_t.enable_user_pts  ......\n");
// 	init_params_H265();

// 	params->enable_user_pts= NULL;
// 	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
// 	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
// 	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
// }
TEST_F(MediaCodecTest, test_enc_case_video_h264_enc_config_h264_profile) {
	//h264_profile ---[0, 7]
	printf("Test mc_video_codec_enc_params_t.  ......\n");
	init_params_H264();

	params->h264_enc_config.h264_profile= (mc_h264_profile_t)-1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->h264_enc_config.h264_profile= (mc_h264_profile_t)8;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}
TEST_F(MediaCodecTest, test_enc_case_video_h264_enc_config_h264_level) {
	//h264_level ---[0, 52]
	printf("Test mc_video_codec_enc_params_t.h264_level  ......\n");
	init_params_H264();

	params->h264_enc_config.h264_level= (mc_h264_level_t)-1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->h264_enc_config.h264_level= (mc_h264_level_t)60;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}
TEST_F(MediaCodecTest, test_h265_config_frame_lossless_mode) {
	//lossless_mode ---0, 1
	printf("Test mc_video_codec_enc_params_t.lossless_mode  ......\n");
	init_params_H265();

	params->h265_enc_config.lossless_mode= -1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	params->h265_enc_config.lossless_mode= 2;

	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}
TEST_F(MediaCodecTest, test_enc_case_video_decoding_refresh_type) {
	//gop_params.decoding_refresh_type  ---[0,2]
	printf("Test mc_video_codec_enc_params_t.gop_params.decoding_refresh_type ......\n");
	init_params_H265();
	params->gop_params.decoding_refresh_type = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->gop_params.decoding_refresh_type = 3;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_video_gop_preset_idx) {
	//gop_params.gop_preset_idx  ---[0,9]
	printf("Test mc_video_codec_enc_params_t.gop_params.gop_preset_idx ......\n");
	init_params_H265();
	params->gop_params.gop_preset_idx = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->gop_params.gop_preset_idx = 10;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_video_custom_gop_size) {
	//gop_params.custom_gop_size  ---[1,8]
	printf("Test mc_video_codec_enc_params_t.gop_params.custom_gop_size ......\n");
	init_params_H265();
	params->gop_params.gop_preset_idx = 0;
	params->gop_params.custom_gop_size = 0;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->gop_params.custom_gop_size = 9;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_dec_case_video_feed_mode) {
	//feed_mode ---[0, 2]
	printf("Test mc_video_codec_enc_params_t.feed_mode  ......\n");
	init_dec_params_H265();

	dec_params->feed_mode = (mc_av_stream_feeding_mode_t)-2;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->feed_mode = (mc_av_stream_feeding_mode_t)3;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_video_custom_gop_pic_param) {
	//gop_params.custom_gop_pic_param
	init_params_H265();
	params->gop_params.gop_preset_idx = 0;
	params->gop_params.custom_gop_size = 8;
	//gop_params.custom_gop_pic_param[0].pic_type  ---[0,2]
	printf("Test mc_video_codec_enc_params_t.gop_params.custom_gop_pic_param[0].pic_type ......\n");
	params->gop_params.custom_gop_pic_param[0].pic_type = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->gop_params.custom_gop_pic_param[0].pic_type = 3;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->gop_params.custom_gop_pic_param[0].pic_type = 0;
	//gop_params.custom_gop_pic_param[0].poc_offset  ---[1,custom_gop_size]
	printf("Test mc_video_codec_enc_params_t.gop_params.custom_gop_pic_param[0].poc_offset ......\n");
	params->gop_params.custom_gop_pic_param[0].poc_offset = 0;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->gop_params.custom_gop_pic_param[0].poc_offset = params->gop_params.custom_gop_size + 1;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->gop_params.custom_gop_pic_param[0].poc_offset = 1;
	//gop_params.custom_gop_pic_param[0].pic_qp  ---[0,51]
	printf("Test mc_video_codec_enc_params_t.gop_params.custom_gop_pic_param[0].pic_qp ......\n");
	params->gop_params.custom_gop_pic_param[0].pic_qp = -1;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->gop_params.custom_gop_pic_param[0].pic_qp = 52;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->gop_params.custom_gop_pic_param[0].pic_qp = 30;
	//gop_params.custom_gop_pic_param[0].num_ref_picL0  ---[Values[0] for J5
	printf("Test mc_video_codec_enc_params_t.gop_params.custom_gop_pic_param[0].num_ref_picL0 ......\n");
	params->gop_params.custom_gop_pic_param[0].num_ref_picL0 = -1;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->gop_params.custom_gop_pic_param[0].num_ref_picL0 = 1;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->gop_params.custom_gop_pic_param[0].num_ref_picL0 = 0;
	//gop_params.custom_gop_pic_param[0].ref_pocL0  ---[-custom_gop_size,custom_gop_size]
	printf("Test mc_video_codec_enc_params_t.gop_params.custom_gop_pic_param[0].ref_pocL0 ......\n");
	params->gop_params.custom_gop_pic_param[0].ref_pocL0 = -(params->gop_params.custom_gop_size + 1);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->gop_params.custom_gop_pic_param[0].ref_pocL0 = params->gop_params.custom_gop_size + 1;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->gop_params.custom_gop_pic_param[0].ref_pocL0 = 0;
	//gop_params.custom_gop_pic_param[0].ref_pocL1  ---[-custom_gop_size,custom_gop_size]
	printf("Test mc_video_codec_enc_params_t.gop_params.custom_gop_pic_param[0].ref_pocL1 ......\n");
	params->gop_params.custom_gop_pic_param[0].ref_pocL1 = -(params->gop_params.custom_gop_size + 1);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->gop_params.custom_gop_pic_param[0].ref_pocL1 = params->gop_params.custom_gop_size + 1;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->gop_params.custom_gop_pic_param[0].ref_pocL1 = 0;
	//gop_params.custom_gop_pic_param[0].temporal_id  ---[0,6]
	printf("Test mc_video_codec_enc_params_t.gop_params.custom_gop_pic_param[0].temporal_id ......\n");
	params->gop_params.custom_gop_pic_param[0].temporal_id = -1;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->gop_params.custom_gop_pic_param[0].temporal_id = 7;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	params->gop_params.custom_gop_pic_param[0].temporal_id = 1;
}

TEST_F(MediaCodecTest, test_dec_case_video_pix_format) {
	//pix_format  ---MC_PIXEL_FORMAT_YUV420P,MC_PIXEL_FORMAT_NV12,MC_PIXEL_FORMAT_NV21 for H265
	init_dec_params_H265();
	printf("Test mc_video_codec_dec_params_t.pix_fmt ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV21;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV16;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV61;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_YVYU422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_UYVY422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_VYUY422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUV444;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV24;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV42;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUV440P;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUV400;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->pix_fmt = (mc_pixel_format_t)20;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_dec_case_video_bitstream_buf_size) {
	//bitstream_buf_size  ---[1024,2^31-1]
	init_dec_params_H265();
	printf("Test mc_video_codec_dec_params_t.bitstream_buf_size ......\n");
	dec_params->bitstream_buf_size = 1023;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->bitstream_buf_size = 2147483648;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_dec_case_video_bitstream_buf_count) {
	//bitstream_buf_size  ---[1,65536]
	init_dec_params_H265();
	printf("Test mc_video_codec_dec_params_t.bitstream_buf_count ......\n");
	dec_params->bitstream_buf_count = 0;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->bitstream_buf_count = 65537;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_dec_case_video_external_bitstream_buf) {
	//external_bitstream_buf ---0, 1
	printf("Test mc_video_codec_dec_params_t.external_bitstream_buf  ......\n");
	init_dec_params_H265();

	dec_params->external_bitstream_buf= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->external_bitstream_buf= 2;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_dec_case_video_mc_h264_dec_config_t_reorder_enable) {
	//reorder_enable ---0, 1
	printf("Test mc_video_codec_dec_params_t.  ......\n");
	init_dec_params_H264();

	dec_params->h264_dec_config.reorder_enable= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->h264_dec_config.reorder_enable= 2;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_dec_case_video_mc_h264_dec_config_t_bandwidth_Opt) {
	//bandwidth_Opt ---0, 1
	printf("Test mc_video_codec_dec_params_t.  ......\n");
	init_dec_params_H264();

	dec_params->h264_dec_config.bandwidth_Opt= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->h264_dec_config.bandwidth_Opt= 2;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_dec_case_video_h264_dec_config_skip_mode) {
	//skip_mode ---[0, 3]
	printf("Test mc_video_codec_dec_params_t.skip_mode  ......\n");
	init_dec_params_H264();

	dec_params->h264_dec_config.skip_mode = 4;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->h264_dec_config.skip_mode = 0;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);

	dec_params->h264_dec_config.skip_mode = 1;
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);

	dec_params->h264_dec_config.skip_mode = 2;
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);

	dec_params->h264_dec_config.skip_mode = 3;
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_dec_case_video_mc_h265_dec_config_t_reorder_enable) {
	//reorder_enable ---0, 1
	printf("Test mc_video_codec_dec_params_t.reorder_enable  ......\n");
	init_dec_params_H265();

	dec_params->h265_dec_config.reorder_enable= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->h265_dec_config.reorder_enable= 2;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_dec_case_video_mc_h265_dec_config_t_bandwidth_Opt) {
	//bandwidth_Opt ---0, 1
	printf("Test mc_video_codec_dec_params_t.bandwidth_Opt  ......\n");
	init_dec_params_H265();

	dec_params->h265_dec_config.bandwidth_Opt= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->h265_dec_config.bandwidth_Opt= 2;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_dec_case_video_frame_buf_count) {
	//frame_buf_count  ---[1,31]
	init_dec_params_H265();
	printf("Test mc_video_codec_dec_params_t.frame_buf_count ......\n");
	dec_params->frame_buf_count = 0;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->frame_buf_count = 32;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_dec_case_video_h265_dec_config_skip_mode) {
	//h265_dec_config.skip_mode  ---0x00\0x01\0x02\0x03
	init_dec_params_H265();
	printf("Test mc_video_codec_dec_params_t.h265_dec_config.skip_mode ......\n");
	dec_params->h265_dec_config.skip_mode = 4;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->h265_dec_config.skip_mode = 0;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	dec_params->h265_dec_config.skip_mode = 1;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	dec_params->h265_dec_config.skip_mode = 2;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	//only for xj3
	// dec_params->h265_dec_config.skip_mode = 3;
	// EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_dec_case_video_h265_dec_config_cra_as_bla) {
	//h265_dec_config.cra_as_bla  ---0/1
	init_dec_params_H265();
	printf("Test mc_video_codec_dec_params_t.h265_dec_config.cra_as_bla ......\n");
	dec_params->h265_dec_config.cra_as_bla = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->h265_dec_config.cra_as_bla = 0;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	dec_params->h265_dec_config.cra_as_bla = 1;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	dec_params->h265_dec_config.cra_as_bla = 2;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	sleep(3);
}
TEST_F(MediaCodecTest, test_dec_case_video_mc_h265_dec_config_t_dec_temporal_id_mode) {
	// dec_temporal_id_mode ---0, 1
	printf("Test mc_video_codec_dec_params_t.h265_dec_config.dec_temporal_id_mode  ......\n");
	init_dec_params_H265();

	dec_params->h265_dec_config.dec_temporal_id_mode= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->h265_dec_config.dec_temporal_id_mode= 2;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_dec_case_video_mc_h265_dec_config_t_dec_target_dec_temporal_id_plus1) {
	//
	printf("Test mc_video_codec_dec_params_t.h265_dec_config.target_dec_temporal_id_plus1  ......\n");
	init_dec_params_H265();

	dec_params->h265_dec_config.target_dec_temporal_id_plus1= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->h265_dec_config.target_dec_temporal_id_plus1= 8;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
//bitstream_buf_size
TEST_F(MediaCodecTest,test_encoding_case_h265_bitstream_lt_file_size){
	hb_s32 ret = 0;
    char inputFileName[MAX_FILE_PATH];
    char inputSuffix[MAX_FILE_PATH] = "input_3840x2160_yuv420p.yuv";
    snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
             mInputPrefix, inputSuffix);
    mc_video_codec_enc_params_t *params;
    media_codec_context_t context;
    memset(&context, 0x00, sizeof(media_codec_context_t));
    context.codec_id = MEDIA_CODEC_ID_H265;
    context.encoder = TRUE;
    params = &context.video_enc_params;
	params->width = 3840;
	params->height = 2160;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	EXPECT_EQ(ret, (int32_t)0);
	params->rc_params.h265_cbr_params.intra_period = 2046;
	params->rc_params.h265_cbr_params.intra_qp = 50;
	params->rc_params.h265_cbr_params.bit_rate = 699999;
	params->rc_params.h265_cbr_params.frame_rate = 240;
	params->rc_params.h265_cbr_params.initial_rc_qp = 62;
	params->rc_params.h265_cbr_params.vbv_buffer_size = 2999;
	params->rc_params.h265_cbr_params.ctu_level_rc_enalbe = 0;
	params->rc_params.h265_cbr_params.min_qp_I = 1;
	params->rc_params.h265_cbr_params.max_qp_I = 10;
	params->rc_params.h265_cbr_params.min_qp_P = 2;
	params->rc_params.h265_cbr_params.max_qp_P = 11;
	params->rc_params.h265_cbr_params.min_qp_B = 3;
	params->rc_params.h265_cbr_params.max_qp_B = 12;
	params->rc_params.h265_cbr_params.hvs_qp_enable = 0;
	params->rc_params.h265_cbr_params.hvs_qp_scale = 3;
	params->rc_params.h265_cbr_params.max_delta_qp = 11;
	params->rc_params.h265_cbr_params.qp_map_enable = 0;

	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	
	params->bitstream_buf_size = 532480;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	printf("inputFileName = %s\n",inputFileName);
	do_sync_encoding_api(&ctx);
}

TEST_F(MediaCodecTest,test_encoding_case_h265_bitstream_lt_m_value){
	hb_s32 ret = 0;
    char inputFileName[MAX_FILE_PATH];
    char inputSuffix[MAX_FILE_PATH] = "input_320x240_yuv420p.yuv";
    snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
             mInputPrefix, inputSuffix);
    mc_video_codec_enc_params_t *params;
    media_codec_context_t context;
    memset(&context, 0x00, sizeof(media_codec_context_t));
    context.codec_id = MEDIA_CODEC_ID_H265;
    context.encoder = TRUE;
    params = &context.video_enc_params;
    params->width = 320;
    params->height = 240;
    params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
    params->frame_buf_count = 5;
    params->external_frame_buf = FALSE;
    params->bitstream_buf_count = 5;
    params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
    ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
    EXPECT_EQ(ret, (int32_t)0);
    params->rc_params.h265_cbr_params.bit_rate = 5000;
    params->rc_params.h265_cbr_params.frame_rate = 30;
    params->rc_params.h265_cbr_params.intra_period = 30;
    params->gop_params.decoding_refresh_type = 2;
    params->gop_params.gop_preset_idx = 2;
    params->rot_degree = MC_CCW_0;
    params->mir_direction = MC_DIRECTION_NONE;
    params->frame_cropping_flag = FALSE;
	//bitstream_gt_file_size
	params->bitstream_buf_size = 64512;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	ASSERT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest,test_encoding_case_h265_bitstream_not_multiple_1024){
	hb_s32 ret = 0;
    char inputFileName[MAX_FILE_PATH];
    char inputSuffix[MAX_FILE_PATH] = "input_320x240_yuv420p.yuv";
    snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
             mInputPrefix, inputSuffix);
    mc_video_codec_enc_params_t *params;
    media_codec_context_t context;
    memset(&context, 0x00, sizeof(media_codec_context_t));
    context.codec_id = MEDIA_CODEC_ID_H265;
    context.encoder = TRUE;
    params = &context.video_enc_params;
    params->width = 320;
    params->height = 240;
    params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
    params->frame_buf_count = 5;
    params->external_frame_buf = FALSE;
    params->bitstream_buf_count = 5;
    params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
    ret = hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
    EXPECT_EQ(ret, (int32_t)0);
    params->rc_params.h265_cbr_params.bit_rate = 5000;
    params->rc_params.h265_cbr_params.frame_rate = 30;
    params->rc_params.h265_cbr_params.intra_period = 30;
    params->gop_params.decoding_refresh_type = 2;
    params->gop_params.gop_preset_idx = 2;
    params->rot_degree = MC_CCW_0;
    params->mir_direction = MC_DIRECTION_NONE;
    params->frame_cropping_flag = FALSE;
	//bitstream_gt_file_size
	params->bitstream_buf_size = 497660;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	ASSERT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}
void set_get_explicit_header_config(media_codec_context_t* context, hb_s32& ret, hb_s32 status) {
	hb_s32 exp_params;
	hb_s32 test;
	//Set values
	exp_params = status;
	ret = hb_mm_mc_set_explicit_header_config(context, exp_params);
	//Get values
	EXPECT_EQ(hb_mm_mc_get_explicit_header_config(context, &test), (int32_t)0);
	if (!ret) {
		EXPECT_EQ(test, exp_params);
	}
	return;
}
TEST_F(MediaCodecTest, test_hb_mm_mc_get_set_explicit_header_config_H265) {
	init_params_H265();
	// Test set&get_explicit_header_config before initialize
	printf("Test set&get_explicit_header_config before initialize ......\n");
	hb_s32 test1;
	EXPECT_EQ(hb_mm_mc_get_explicit_header_config(&context, &test1), (int32_t)0);
	EXPECT_EQ(test1, (int32_t)1);

	test1 = 0;
	EXPECT_EQ(hb_mm_mc_set_explicit_header_config(&context, test1), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_set_explicit_header_config(NULL, 1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_explicit_header_config(&context, -1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_explicit_header_config(&context, 2), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_explicit_header_config(NULL, &test1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_explicit_header_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = 20;
	EXPECT_EQ(hb_mm_mc_get_explicit_header_config(&context, &test1), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_set_explicit_header_config(&context, test1), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	hb_s32 set_ret;
	// Test set&get_explicit_header_config after initialize
	printf("Test set&get_explicit_header_config after initialize ......\n");
	set_get_explicit_header_config(&context, set_ret, 0);
	EXPECT_EQ(set_ret, 0);
	set_get_explicit_header_config(&context, set_ret, 1);
	EXPECT_EQ(set_ret, 0);

	// Test set&get_explicit_header_config after configure
	printf("Test set&get_explicit_header_config after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_explicit_header_config(&context, set_ret, 0);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	set_get_explicit_header_config(&context, set_ret, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_explicit_header_config again
	printf("Test set&get_explicit_header_config again ......\n");
	set_get_explicit_header_config(&context, set_ret, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_explicit_header_config after start
	printf("Test set&get_explicit_header_config after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	set_get_explicit_header_config(&context, set_ret, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_explicit_header_config after pause
	printf("Test set&get_explicit_header_config after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	set_get_explicit_header_config(&context, set_ret, 1);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_explicit_header_config after stop
	printf("Test set&get_explicit_header_config after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	set_get_explicit_header_config(&context, set_ret, 1);
	EXPECT_EQ(set_ret, (int32_t)0);
	set_get_explicit_header_config(&context, set_ret, 0);
	EXPECT_EQ(set_ret, (int32_t)0);

	// Test set&get_explicit_header_config after release
	printf("Test set&get_explicit_header_config after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	set_get_explicit_header_config(&context, set_ret, 0);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
}
TEST_F(MediaCodecTest, test_hb_mm_mc_get_set_roi_avg_qp) {
	init_params_H265();//CBR
	// Test before init
	printf("Test set&get_roi_avg_qp before initialize ......\n");
	hb_u32 val_qp;
	EXPECT_EQ(hb_mm_mc_get_roi_avg_qp(&context, &val_qp), (int32_t)0);
	EXPECT_EQ(val_qp, (uint32_t)0);

	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, 25), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters ......\n");
	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(NULL, 1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, -1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, 52), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_roi_avg_qp(NULL, &val_qp), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_roi_avg_qp(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	printf("Test modified context instance_index ......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = 20;
	EXPECT_EQ(hb_mm_mc_get_roi_avg_qp(&context, &val_qp), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, 25), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	context.codec_id = MEDIA_CODEC_ID_JPEG;
	EXPECT_EQ(hb_mm_mc_get_roi_avg_qp(&context, &val_qp), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	printf("val_qp = %d\n",val_qp);
	EXPECT_EQ(0, printf_context(&context));
	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, 25), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED); //HB_MEDIA_ERR_INVALID_PARAMS
	//EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, 25), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = FALSE;
	EXPECT_EQ(hb_mm_mc_get_roi_avg_qp(&context, &val_qp), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, 25), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	context.encoder = TRUE;

	// Test set&get_roi_avg_qp after initialize
	printf("Test set&get_roi_avg_qp after initialize ......\n");
	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, 25), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_roi_avg_qp(&context, &val_qp), (int32_t)0);
	EXPECT_EQ(val_qp, (uint32_t)25);

	// Test set&get_roi_avg_qp after configure
	printf("Test set&get_roi_avg_qp after configure ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, 18), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_roi_avg_qp(&context, &val_qp), (int32_t)0);
	EXPECT_EQ(val_qp, (uint32_t)18);

	// Test set&get_roi_avg_qp again
	printf("Test set&get_roi_avg_qp again ......\n");
	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, 18), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_roi_avg_qp(&context, &val_qp), (int32_t)0);
	EXPECT_EQ(val_qp, (uint32_t)18);

	// Test set&get_roi_avg_qp after start
	printf("Test set&get_roi_avg_qp after start ......\n");
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, 48), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_roi_avg_qp(&context, &val_qp), (int32_t)0);
	EXPECT_EQ(val_qp, (uint32_t)48);

	// Test set&get_roi_avg_qp after pause
	printf("Test set&get_roi_avg_qp after pause ......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, 25), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_roi_avg_qp(&context, &val_qp), (int32_t)0);
	EXPECT_EQ(val_qp, (uint32_t)25);

	// Test set&get_roi_avg_qp after stop
	printf("Test set&get_roi_avg_qp after stop ......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, 30), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_roi_avg_qp(&context, &val_qp), (int32_t)0);
	EXPECT_EQ(val_qp, (uint32_t)30);

	mc_rate_control_params_t rc_params;
	memset(&rc_params, 0x00, sizeof(mc_rate_control_params_t));
	// Test AVBR
	rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &rc_params), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, 48), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_roi_avg_qp(&context, &val_qp), (int32_t)0);
	EXPECT_EQ(val_qp, (uint32_t)48);

	// Test set&get_roi_avg_qp after release
	printf("Test set&get_roi_avg_qp after release ......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_roi_avg_qp(&context, 48), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_get_roi_avg_qp(&context, &val_qp), (int32_t)0);
	EXPECT_EQ(val_qp, (uint32_t)0);

}

// TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_max_bit_rate_config_H265) {
// 	init_params_H265();
// 	// Test set&get_max_bit_rate_config before initialize
// 	printf("Test before initialize ......\n");
// 	hb_u32 max_get_bitrate = 0;
// 	EXPECT_EQ(hb_mm_mc_get_max_bit_rate_config(&context, &max_get_bitrate), (int32_t)0);

// 	hb_u32 max_set_bitrate = 70000;
// 	EXPECT_EQ(hb_mm_mc_set_max_bit_rate_config(&context, max_set_bitrate), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

// 	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

// 	// Test invalid parameters
// 	printf("Test invalid parameters ......\n");
// 	EXPECT_EQ(hb_mm_mc_set_max_bit_rate_config(NULL, max_set_bitrate), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
// 	EXPECT_EQ(hb_mm_mc_set_max_bit_rate_config(&context, -1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
// 	EXPECT_EQ(hb_mm_mc_get_max_bit_rate_config(NULL, &max_get_bitrate), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
// 	EXPECT_EQ(hb_mm_mc_get_max_bit_rate_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
// 	// Test modified context instance_index
// 	printf("Test modified context instance_index ......\n");
// 	int32_t tmp = context.instance_index;
// 	context.instance_index = -1;
// 	EXPECT_EQ(hb_mm_mc_set_max_bit_rate_config(&context, max_set_bitrate), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
// 	EXPECT_EQ(hb_mm_mc_get_max_bit_rate_config(&context, &max_get_bitrate), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
// 	context.instance_index = tmp;
// 	// Test set&get_intra_refresh_config after initialize
// 	printf("Test after initialize ......\n");
// 	EXPECT_EQ(hb_mm_mc_set_max_bit_rate_config(&context, max_set_bitrate), 0);
// 	EXPECT_EQ(hb_mm_mc_get_max_bit_rate_config(&context, &max_get_bitrate), 0);

// 	// Test again
// 	printf("Test again ......\n");
// 	EXPECT_EQ(hb_mm_mc_set_max_bit_rate_config(&context, max_set_bitrate), 0);
// 	EXPECT_EQ(hb_mm_mc_get_max_bit_rate_config(&context, &max_get_bitrate), 0);

// 	// Test invalid Params
// 	EXPECT_EQ(hb_mm_mc_set_max_bit_rate_config(&context, 700001), 0);
// 	EXPECT_EQ(hb_mm_mc_get_max_bit_rate_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

// 	// Test set&get_intra_refresh_config after configure
// 	printf("Test after configure......\n");
// 	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
// 	EXPECT_EQ(hb_mm_mc_set_max_bit_rate_config(&context, max_set_bitrate), 0);
// 	EXPECT_EQ(hb_mm_mc_get_max_bit_rate_config(&context, &max_get_bitrate), 0);

// 	// Test set&get_intra_refresh_config after start
// 	printf("Test after start ......\n");
// 	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
// 	EXPECT_EQ(hb_mm_mc_set_max_bit_rate_config(&context, max_set_bitrate), 0);
// 	EXPECT_EQ(hb_mm_mc_get_max_bit_rate_config(&context, &max_get_bitrate), 0);

// 	// Test set&get_intra_refresh_config after pause
// 	printf("Test after pause ......\n");
// 	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
// 	EXPECT_EQ(hb_mm_mc_set_max_bit_rate_config(&context, max_set_bitrate), 0);
// 	EXPECT_EQ(hb_mm_mc_get_max_bit_rate_config(&context, &max_get_bitrate), 0);

// 	// Test set&get_intra_refresh_config after stop
// 	printf("Test after stop ......\n");
// 	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
// 	EXPECT_EQ(hb_mm_mc_set_max_bit_rate_config(&context, max_set_bitrate), 0);
// 	EXPECT_EQ(hb_mm_mc_get_max_bit_rate_config(&context, &max_get_bitrate), 0);

// 	// Test set&get_intra_refresh_config after release
// 	printf("Test after release ......\n");
// 	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
// 	EXPECT_EQ(hb_mm_mc_set_max_bit_rate_config(&context, max_set_bitrate), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
// 	EXPECT_EQ(hb_mm_mc_get_max_bit_rate_config(&context, &max_get_bitrate), 0);

// 	// Test decoding
// 	init_dec_params_H265();
// 	printf("Test set&get_intra_refresh_config when decoding ......\n");
// 	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
// 	EXPECT_EQ(hb_mm_mc_set_max_bit_rate_config(&context, max_set_bitrate), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
// 	EXPECT_EQ(hb_mm_mc_get_max_bit_rate_config(&context, &max_get_bitrate), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
// 	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
// }

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_invalid_params) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	// Test after initialization
	printf("Test after initialization ......\n");

	context.encoder = -1;

	// Test invalid parameters
	printf("Test invalid parameters, encoder:-1 ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	context.encoder = 2;

	// Test invalid parameters
	printf("Test invalid parameters, encoder:2 ......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context),
		(int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_video_pixfmt) {
	init_params_H265();

	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_NV21;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_frame_count) {
	init_params_H265();

	params->frame_buf_count = 0;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->frame_buf_count = 65537;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_stream_count) {
	init_params_H265();

	params->bitstream_buf_count = 0;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->bitstream_buf_count = 65537;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_rate_control) {
	init_params_H265();

	params->rc_params.mode= MC_AV_RC_MODE_NONE;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->rc_params.mode= MC_AV_RC_MODE_TOTAL;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

#endif
#ifdef JPARAMTEST
TEST_F(MediaCodecTest, test_enc_case_jpeg_frame_buf_count) {
	//frame_buf_count  ---H265:[1,31],MJPEG/JPEG:[1,65536]

	printf("Test mc_video_codec_enc_params_t.frame_buf_count ......\n");
	init_enc_params_JPEG();
	params->frame_buf_count = 0;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->frame_buf_count = 65537;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_jpeg_width) {
	//width  ---MJPEG/JPEG：[32, 8192]
	printf("Test mc_video_codec_enc_params_t.width ......\n");
	init_enc_params_JPEG();
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	params->width = 31;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->width = 8193;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->width = 32;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	params->width = 8192;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_jpeg_height) {
	//height  ---MJPEG/JPEG：[32, 8192]
	printf("Test mc_video_codec_enc_params_t.height ......\n");
	init_enc_params_JPEG();
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	params->height = 31;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	params->height = 8193;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->height = 32;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	params->height = 8192;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_enc_case_jpeg_pix_fmt) {
	//pix_fmt  ---MJPEG/JPEG：[0,15]

	printf("Test mc_video_codec_enc_params_t.pix_fmt ......\n");
	init_enc_params_JPEG();
	params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_YVYU422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_UYVY422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_VYUY422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_NV21;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_NV16;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_NV61;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	params->pix_fmt = MC_PIXEL_FORMAT_YUV444; 
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444P; 
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	
	params->pix_fmt = MC_PIXEL_FORMAT_NV24; 
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	
	params->pix_fmt = MC_PIXEL_FORMAT_NV42; 
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	
	params->pix_fmt = MC_PIXEL_FORMAT_YUV440P; 
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	
	params->pix_fmt = MC_PIXEL_FORMAT_YUV400;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	
	params->pix_fmt = MC_PIXEL_FORMAT_NONE; //Not Support
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	params->pix_fmt = MC_PIXEL_FORMAT_TOTAL; //Not Support
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_dec_case_jpeg_pix_fmt) {
	//pix_fmt  ---MJPEG/JPEG：[-1,14]

	init_dec_params_JPEG();
	printf("Test mc_video_codec_dec_params_t.pix_fmt= MC_PIXEL_FORMAT_NV12......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_NONE ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_NONE;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_YUYV422 ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_NV21 ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV21;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_YUV422P ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_NV16 ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV16;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_NV61 ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV61;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_YUV420P ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_YVYU422 ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_YVYU422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_UYVY422 ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_UYVY422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_VYUY422 ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_VYUY422;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_YUV444 ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUV444;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_YUV444P ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_NV24 ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV24;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_NV42 ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV42;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_YUV440P ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUV440P;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	printf("Test mc_video_codec_dec_params_t.pix_fmt=MC_PIXEL_FORMAT_YUV400 ......\n");
	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUV400;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	dec_params->pix_fmt = MC_PIXEL_FORMAT_TOTAL;
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_crop_x_pos_gt_width) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 1928;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = 960;
	params->crop_rect.height = 696;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_crop_y_pos_gt_height) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 1096;
	params->crop_rect.width = 960;
	params->crop_rect.height = 696;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_crop_rect_width_gt_width) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = 1920;
	params->crop_rect.height = 696;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_crop_rect_height_gt_height) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 0;
	params->crop_rect.y_pos = 0;
	params->crop_rect.width = 1280;
	params->crop_rect.height = 1096;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_crop_rect_all_eq0_0) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 0;
	params->crop_rect.y_pos = 0;
	params->crop_rect.width = 0;
	params->crop_rect.height = 0;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_crop_rect_all_eq0_1) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 1920;
	params->crop_rect.y_pos = 1088;
	params->crop_rect.width = 0;
	params->crop_rect.height = 0;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_CCW90_and_crop_invalid_height) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = 960;
	//crop后的height不与8对齐
	params->crop_rect.height = 700; //696

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_CCW90_and_crop_invalid_width) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = 952;
	//crop后的width不与16对齐
	params->crop_rect.height = 704;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_CCW270_and_crop_invalid_height) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_270;
	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = 960;
	//crop后的height不与8对齐
	params->crop_rect.height = 700;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_CCW270_and_crop_invalid_width) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_270;
	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = 952;
	//crop后的width不与16对齐
	params->crop_rect.height = 704;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_CCW90_and_crop_invalid_x_pos) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 10;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = 960;
	//crop的 x_pos 不与8对齐
	params->crop_rect.height = 704;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_CCW90_and_crop_invalid_y_pos) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 10;
	params->crop_rect.width = 960;
	//crop的 y_pos 不与8对齐
	params->crop_rect.height = 704;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_crop_invalid_x_pos) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 10;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = 960;
	//crop的 x_pos 不与8对齐
	params->crop_rect.height = 704;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_crop_invalid_y_pos) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 10;
	params->crop_rect.width = 960;
	//crop的 y_pos 不与8对齐
	params->crop_rect.height = 704;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_CCW90_invalid_height) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;

	params = &context.video_enc_params;
	params->width = 1920;
	//height 不与8对齐
	params->height = 1081;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->frame_cropping_flag = 0;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_CCW270_invalid_height) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	//height 不与8对齐
	params->height = 1081; 
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_270;
	params->frame_cropping_flag = 0;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_bitstream_buf_size_lt_file_size) {
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_nv12.yuv";
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->frame_cropping_flag = 0;
	//小于任意一帧
	//params->bitstream_buf_size = 139264;
	params->bitstream_buf_size = 32768;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(MediaCodecTestContext));
	ctx.context = &context;
	printf("inputFileName = %s\n",inputFileName);
	ctx.inputFileName = inputFileName;
	do_sync_encoding_api(&ctx);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_bitstream_buf_size_lt_m_value) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->frame_cropping_flag = 0;
	//小于最小值
	params->bitstream_buf_size = 7168;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	ASSERT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_jpeg_bitstream_buf_size_not_multiple_4096) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->frame_cropping_flag = 0;
	//非4096对齐
	params->bitstream_buf_size = 142752;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	ASSERT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}
//jpeg set config 配置参数测试
TEST_F(MediaCodecTest, test_hb_mm_mc_set_jpeg_config_ccw90_crop_height_invalid) {
	//静态设置旋转90,动态crop height不与16对齐
	printf("test-cw90-crop-height-invalid");
	mc_video_codec_enc_params_t* params1;
	media_codec_context_t context1;
	memset(&context1, 0x00, sizeof(context1));
	context1.codec_id = MEDIA_CODEC_ID_JPEG;
	context1.encoder = TRUE;
	params1 = &context1.video_enc_params;
	params1->width = 1920;
	params1->height = 1088;
	params1->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params1->frame_buf_count = 5;
	params1->external_frame_buf = FALSE;
	params1->bitstream_buf_count = 5;
	params1->rot_degree = MC_CCW_90;
	params1->mir_direction = MC_DIRECTION_NONE;
	params1->frame_cropping_flag = FALSE;

	mc_jpeg_enc_params_t enc_params1;
	memset(&enc_params1, 0x00, sizeof(enc_params1));
	enc_params1.crop_en = 1;
	enc_params1.crop_rect.x_pos = 8;
	enc_params1.crop_rect.y_pos = 8;
	enc_params1.crop_rect.width = 960;
	enc_params1.crop_rect.height = 696;

	ASSERT_EQ(hb_mm_mc_initialize(&context1), 0);
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context1, &enc_params1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context1);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_jpeg_config_ccw90_crop_width_invalid) {
	//静态设置旋转90,动态crop width不与16对齐
	printf("test-cw90-crop-height-invalid");
	mc_video_codec_enc_params_t* params1;
	media_codec_context_t context1;
	memset(&context1, 0x00, sizeof(context1));
	context1.codec_id = MEDIA_CODEC_ID_JPEG;
	context1.encoder = TRUE;
	params1 = &context1.video_enc_params;
	params1->width = 1920;
	params1->height = 1088;
	params1->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params1->frame_buf_count = 5;
	params1->external_frame_buf = FALSE;
	params1->bitstream_buf_count = 5;
	params1->rot_degree = MC_CCW_90;
	params1->mir_direction = MC_DIRECTION_NONE;
	params1->frame_cropping_flag = FALSE;

	mc_jpeg_enc_params_t enc_params1;
	memset(&enc_params1, 0x00, sizeof(enc_params1));
	enc_params1.crop_en = 1;
	enc_params1.crop_rect.x_pos = 8;
	enc_params1.crop_rect.y_pos = 8;
	enc_params1.crop_rect.width = 952;
	enc_params1.crop_rect.height = 704;

	ASSERT_EQ(hb_mm_mc_initialize(&context1), 0);
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context1, &enc_params1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context1);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_jpeg_config_ccw90_crop_x_pos_invalid) {
	//静态设置旋转90,动态crop x_pos不与8对齐
	printf("test-cw90-crop-height-invalid");
	mc_video_codec_enc_params_t* params1;
	media_codec_context_t context1;
	memset(&context1, 0x00, sizeof(context1));
	context1.codec_id = MEDIA_CODEC_ID_JPEG;
	context1.encoder = TRUE;
	params1 = &context1.video_enc_params;
	params1->width = 1920;
	params1->height = 1088;
	params1->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params1->frame_buf_count = 5;
	params1->external_frame_buf = FALSE;
	params1->bitstream_buf_count = 5;
	params1->rot_degree = MC_CCW_90;
	params1->mir_direction = MC_DIRECTION_NONE;
	params1->frame_cropping_flag = FALSE;

	mc_jpeg_enc_params_t enc_params1;
	memset(&enc_params1, 0x00, sizeof(enc_params1));
	enc_params1.crop_en = 1;
	enc_params1.crop_rect.x_pos = 10;
	enc_params1.crop_rect.y_pos = 8;
	enc_params1.crop_rect.width = 960;
	enc_params1.crop_rect.height = 704;

	ASSERT_EQ(hb_mm_mc_initialize(&context1), 0);
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context1, &enc_params1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context1);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_jpeg_config_ccw90_crop_y_pos_invalid) {
	//静态设置旋转90,动态crop y_pos不与8对齐
	printf("test-cw90-crop-height-invalid");
	mc_video_codec_enc_params_t* params1;
	media_codec_context_t context1;
	memset(&context1, 0x00, sizeof(context1));
	context1.codec_id = MEDIA_CODEC_ID_JPEG;
	context1.encoder = TRUE;
	params1 = &context1.video_enc_params;
	params1->width = 1920;
	params1->height = 1088;
	params1->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params1->frame_buf_count = 5;
	params1->external_frame_buf = FALSE;
	params1->bitstream_buf_count = 5;
	params1->rot_degree = MC_CCW_90;
	params1->mir_direction = MC_DIRECTION_NONE;
	params1->frame_cropping_flag = FALSE;

	mc_jpeg_enc_params_t enc_params1;
	memset(&enc_params1, 0x00, sizeof(enc_params1));
	enc_params1.crop_en = 1;
	enc_params1.crop_rect.x_pos = 8;
	enc_params1.crop_rect.y_pos = 10;
	enc_params1.crop_rect.width = 960;
	enc_params1.crop_rect.height = 704;

	ASSERT_EQ(hb_mm_mc_initialize(&context1), 0);
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context1, &enc_params1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context1);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_jpeg_config_ccw270_crop_height_invalid) {
	//静态设置旋转270,动态crop height不与16对齐
	printf("test-cw90-crop-height-invalid");
	mc_video_codec_enc_params_t* params1;
	media_codec_context_t context1;
	memset(&context1, 0x00, sizeof(context1));
	context1.codec_id = MEDIA_CODEC_ID_JPEG;
	context1.encoder = TRUE;
	params1 = &context1.video_enc_params;
	params1->width = 1920;
	params1->height = 1088;
	params1->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params1->frame_buf_count = 5;
	params1->external_frame_buf = FALSE;
	params1->bitstream_buf_count = 5;
	params1->rot_degree = MC_CCW_270;
	params1->mir_direction = MC_DIRECTION_NONE;
	params1->frame_cropping_flag = FALSE;

	mc_jpeg_enc_params_t enc_params1;
	memset(&enc_params1, 0x00, sizeof(enc_params1));
	enc_params1.crop_en = 1;
	enc_params1.crop_rect.x_pos = 8;
	enc_params1.crop_rect.y_pos = 8;
	enc_params1.crop_rect.width = 960;
	enc_params1.crop_rect.height = 696;

	ASSERT_EQ(hb_mm_mc_initialize(&context1), 0);
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context1, &enc_params1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context1);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_jpeg_config_ccw270_crop_width_invalid) {
	//静态设置旋转270,动态crop width不与16对齐
	printf("test-cw90-crop-height-invalid");
	mc_video_codec_enc_params_t* params1;
	media_codec_context_t context1;
	memset(&context1, 0x00, sizeof(context1));
	context1.codec_id = MEDIA_CODEC_ID_JPEG;
	context1.encoder = TRUE;
	params1 = &context1.video_enc_params;
	params1->width = 1920;
	params1->height = 1088;
	params1->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params1->frame_buf_count = 5;
	params1->external_frame_buf = FALSE;
	params1->bitstream_buf_count = 5;
	params1->rot_degree = MC_CCW_270;
	params1->mir_direction = MC_DIRECTION_NONE;
	params1->frame_cropping_flag = FALSE;

	mc_jpeg_enc_params_t enc_params1;
	memset(&enc_params1, 0x00, sizeof(enc_params1));
	enc_params1.crop_en = 1;
	enc_params1.crop_rect.x_pos = 8;
	enc_params1.crop_rect.y_pos = 8;
	enc_params1.crop_rect.width = 952;
	enc_params1.crop_rect.height = 704;

	ASSERT_EQ(hb_mm_mc_initialize(&context1), 0);
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context1, &enc_params1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context1);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_jpeg_config_ccw270_crop_x_pos_invalid) {
	//静态设置旋转90,动态crop x_pos不与8对齐
	printf("test-cw90-crop-height-invalid");
	mc_video_codec_enc_params_t* params1;
	media_codec_context_t context1;
	memset(&context1, 0x00, sizeof(context1));
	context1.codec_id = MEDIA_CODEC_ID_JPEG;
	context1.encoder = TRUE;
	params1 = &context1.video_enc_params;
	params1->width = 1920;
	params1->height = 1088;
	params1->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params1->frame_buf_count = 5;
	params1->external_frame_buf = FALSE;
	params1->bitstream_buf_count = 5;
	params1->rot_degree = MC_CCW_270;
	params1->mir_direction = MC_DIRECTION_NONE;
	params1->frame_cropping_flag = FALSE;

	mc_jpeg_enc_params_t enc_params1;
	memset(&enc_params1, 0x00, sizeof(enc_params1));
	enc_params1.crop_en = 1;
	enc_params1.crop_rect.x_pos = 10;
	enc_params1.crop_rect.y_pos = 8;
	enc_params1.crop_rect.width = 960;
	enc_params1.crop_rect.height = 704;

	ASSERT_EQ(hb_mm_mc_initialize(&context1), 0);
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context1, &enc_params1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context1);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_jpeg_config_crop_x_pos_gt_width) {
	printf("test-cw90-crop-height-invalid");
	mc_video_codec_enc_params_t* params1;
	media_codec_context_t context1;
	memset(&context1, 0x00, sizeof(context1));
	context1.codec_id = MEDIA_CODEC_ID_JPEG;
	context1.encoder = TRUE;
	params1 = &context1.video_enc_params;
	params1->width = 1920;
	params1->height = 1088;
	params1->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params1->frame_buf_count = 5;
	params1->external_frame_buf = FALSE;
	params1->bitstream_buf_count = 5;
	params1->rot_degree = MC_CCW_270;
	params1->mir_direction = MC_DIRECTION_NONE;
	params1->frame_cropping_flag = FALSE;

	mc_jpeg_enc_params_t enc_params1;
	memset(&enc_params1, 0x00, sizeof(enc_params1));
	enc_params1.crop_en = 1;
	enc_params1.crop_rect.x_pos = 1928;
	enc_params1.crop_rect.y_pos = 8;
	enc_params1.crop_rect.width = 960;
	enc_params1.crop_rect.height = 704;

	ASSERT_EQ(hb_mm_mc_initialize(&context1), 0);
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context1, &enc_params1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context1);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_jpeg_config_crop_y_pos_gt_height) {
	printf("test-cw90-crop-height-invalid");
	mc_video_codec_enc_params_t* params1;
	media_codec_context_t context1;
	memset(&context1, 0x00, sizeof(context1));
	context1.codec_id = MEDIA_CODEC_ID_JPEG;
	context1.encoder = TRUE;
	params1 = &context1.video_enc_params;
	params1->width = 1920;
	params1->height = 1088;
	params1->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params1->frame_buf_count = 5;
	params1->external_frame_buf = FALSE;
	params1->bitstream_buf_count = 5;
	params1->rot_degree = MC_CCW_270;
	params1->mir_direction = MC_DIRECTION_NONE;
	params1->frame_cropping_flag = FALSE;

	mc_jpeg_enc_params_t enc_params1;
	memset(&enc_params1, 0x00, sizeof(enc_params1));
	enc_params1.crop_en = 1;
	enc_params1.crop_rect.x_pos = 8;
	enc_params1.crop_rect.y_pos = 1096;
	enc_params1.crop_rect.width = 960;
	enc_params1.crop_rect.height = 704;

	ASSERT_EQ(hb_mm_mc_initialize(&context1), 0);
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context1, &enc_params1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context1);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_jpeg_config_crop_rect_width_gt_width) {
	printf("test-cw90-crop-height-invalid");
	mc_video_codec_enc_params_t* params1;
	media_codec_context_t context1;
	memset(&context1, 0x00, sizeof(context1));
	context1.codec_id = MEDIA_CODEC_ID_JPEG;
	context1.encoder = TRUE;
	params1 = &context1.video_enc_params;
	params1->width = 1920;
	params1->height = 1088;
	params1->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params1->frame_buf_count = 5;
	params1->external_frame_buf = FALSE;
	params1->bitstream_buf_count = 5;
	params1->rot_degree = MC_CCW_0;
	params1->mir_direction = MC_DIRECTION_NONE;
	params1->frame_cropping_flag = FALSE;

	mc_jpeg_enc_params_t enc_params1;
	memset(&enc_params1, 0x00, sizeof(enc_params1));
	enc_params1.crop_en = 1;
	enc_params1.crop_rect.x_pos = 8;
	enc_params1.crop_rect.y_pos = 8;
	enc_params1.crop_rect.width = 1920;
	enc_params1.crop_rect.height = 704;

	ASSERT_EQ(hb_mm_mc_initialize(&context1), 0);
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context1, &enc_params1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context1);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_jpeg_config_crop_rect_height_gt_height) {
	printf("test-cw90-crop-height-invalid");
	mc_video_codec_enc_params_t* params1;
	media_codec_context_t context1;
	memset(&context1, 0x00, sizeof(context1));
	context1.codec_id = MEDIA_CODEC_ID_JPEG;
	context1.encoder = TRUE;
	params1 = &context1.video_enc_params;
	params1->width = 1920;
	params1->height = 1088;
	params1->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params1->frame_buf_count = 5;
	params1->external_frame_buf = FALSE;
	params1->bitstream_buf_count = 5;
	params1->rot_degree = MC_CCW_270;
	params1->mir_direction = MC_DIRECTION_NONE;
	params1->frame_cropping_flag = FALSE;

	mc_jpeg_enc_params_t enc_params1;
	memset(&enc_params1, 0x00, sizeof(enc_params1));
	enc_params1.crop_en = 1;
	enc_params1.crop_rect.x_pos = 8;
	enc_params1.crop_rect.y_pos = 8;
	enc_params1.crop_rect.width = 1280;
	enc_params1.crop_rect.height = 1088;

	ASSERT_EQ(hb_mm_mc_initialize(&context1), 0);
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context1, &enc_params1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context1);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_jpeg_config_crop_rect_all_eq0_0) {
	printf("test-cw90-crop-height-invalid");
	mc_video_codec_enc_params_t* params1;
	media_codec_context_t context1;
	memset(&context1, 0x00, sizeof(context1));
	context1.codec_id = MEDIA_CODEC_ID_JPEG;
	context1.encoder = TRUE;
	params1 = &context1.video_enc_params;
	params1->width = 1920;
	params1->height = 1088;
	params1->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params1->frame_buf_count = 5;
	params1->external_frame_buf = FALSE;
	params1->bitstream_buf_count = 5;
	params1->rot_degree = MC_CCW_270;
	params1->mir_direction = MC_DIRECTION_NONE;
	params1->frame_cropping_flag = FALSE;

	mc_jpeg_enc_params_t enc_params1;
	memset(&enc_params1, 0x00, sizeof(enc_params1));
	enc_params1.crop_en = 1;
	enc_params1.crop_rect.x_pos = 0;
	enc_params1.crop_rect.y_pos = 0;
	enc_params1.crop_rect.width = 0;
	enc_params1.crop_rect.height = 0;

	ASSERT_EQ(hb_mm_mc_initialize(&context1), 0);
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context1, &enc_params1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context1);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_jpeg_config_crop_rect_all_eq0_1) {
	printf("test-cw90-crop-height-invalid");
	mc_video_codec_enc_params_t* params1;
	media_codec_context_t context1;
	memset(&context1, 0x00, sizeof(context1));
	context1.codec_id = MEDIA_CODEC_ID_JPEG;
	context1.encoder = TRUE;
	params1 = &context1.video_enc_params;
	params1->width = 1920;
	params1->height = 1088;
	params1->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params1->frame_buf_count = 5;
	params1->external_frame_buf = FALSE;
	params1->bitstream_buf_count = 5;
	params1->rot_degree = MC_CCW_270;
	params1->mir_direction = MC_DIRECTION_NONE;
	params1->frame_cropping_flag = FALSE;

	mc_jpeg_enc_params_t enc_params1;
	memset(&enc_params1, 0x00, sizeof(enc_params1));
	enc_params1.crop_en = 1;
	enc_params1.crop_rect.x_pos = 1920;
	enc_params1.crop_rect.y_pos = 1088;
	enc_params1.crop_rect.width = 0;
	enc_params1.crop_rect.height = 0;

	ASSERT_EQ(hb_mm_mc_initialize(&context1), 0);
	EXPECT_EQ(hb_mm_mc_set_jpeg_config(&context1, &enc_params1), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context1);
}

static void do_sync_decoding(void* arg) {
	int ret = 0;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	FILE* inFile = NULL;
	media_codec_context_t* context = ctx->context;
	ASSERT_NE(context, nullptr);
	char* inputFileName = ctx->inputFileName;
	printf("inputFileName: %s\n", inputFileName);
	ASSERT_NE(inputFileName, nullptr);

	inFile = fopen(inputFileName, "rb");
	ASSERT_NE(inFile, nullptr);
	fseek(inFile, 0, SEEK_END);
	int bsSize = ftell(inFile);
	fseek(inFile, 0, SEEK_SET);
	EXPECT_GT(bsSize, 0);
	if (bsSize <= 0) {
		return;
	}

	ASSERT_EQ(hb_mm_mc_initialize(context), 0);
	ASSERT_EQ(hb_mm_mc_configure(context), 0);
	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ASSERT_EQ(hb_mm_mc_start(context, &startup_params), 0);

	media_codec_buffer_t inputBuffer;
	memset(&inputBuffer, 0, sizeof(media_codec_buffer_t));
	EXPECT_EQ(hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000), 0);
	ret = fread(inputBuffer.vstream_buf.vir_ptr, bsSize, 1, inFile);
	EXPECT_EQ(ret, 1);

	EXPECT_EQ(hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100), 0);

	media_codec_buffer_t outputBuffer;
	memset(&outputBuffer, 0, sizeof(media_codec_buffer_t));
	if (ctx->error == 1) {
		EXPECT_EQ(hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, NULL, 1000), int32_t(HB_MEDIA_ERR_UNKNOWN));
	}
	else {
		EXPECT_EQ(hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, NULL, 1000), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	}

	EXPECT_EQ(hb_mm_mc_release(context), 0);
}
//解码限制条件
TEST_F(MediaCodecTest, test_dec_case_jpeg_rotator_with_format) {
	//转换格式同时旋转操作
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_3840x2160_nv21.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_3840x2160_nv21.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1920 * 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_90;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 0;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_mirror_with_format) {
	//转换格式同时镜像操作
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_3840x2160_nv21.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_3840x2160_nv21.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1920 * 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_HORIZONTAL;
	params->jpeg_dec_config.frame_crop_enable = 0;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_rotate_with_crop) {
	//旋转和crop同时操作
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1920 * 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_90;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 640;
	params->jpeg_dec_config.crop_rect.width = 960;
	params->jpeg_dec_config.crop_rect.y_pos = 0;
	params->jpeg_dec_config.crop_rect.x_pos = 0;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	ASSERT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_mirror_with_crop) {
	//镜像和crop同时操作
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1920 * 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_HORIZONTAL;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 640;
	params->jpeg_dec_config.crop_rect.width = 960;
	params->jpeg_dec_config.crop_rect.y_pos = 0;
	params->jpeg_dec_config.crop_rect.x_pos = 0;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	ASSERT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv422p_cw90_to_yuv422p) {
	//yuv422p旋转90指定非yuv440p
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_3840x2160_yuv422p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_3840x2160_yuv422p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 3840 * 2160;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_90;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 0;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.error = 0;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv422p_cw270_to_NV61) {
	//yuv422p旋转270指定非yuv440p
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_3840x2160_yuv422p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_3840x2160_yuv422p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 3840 * 2160;
	params->pix_fmt = MC_PIXEL_FORMAT_NV61;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_270;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 0;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.error = 0;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv422p_stream) {
	//feed_mode MC_FEEDING_MODE_STREAM_SIZE 
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_3840x2160_yuv422p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_3840x2160_yuv422p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 3840 * 2160;
	params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 0;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	ASSERT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv422p_crop_width_not_multiple16) {
	//yuv422 crop width 不与16对齐
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_3840x2160_yuv422p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_3840x2160_yuv422p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 3840 * 2160;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 640;
	params->jpeg_dec_config.crop_rect.width = 900;
	params->jpeg_dec_config.crop_rect.y_pos = 0;
	params->jpeg_dec_config.crop_rect.x_pos = 0;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.error = 0;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv422p_crop_height_not_multiple8) {
	//yuv422 crop height 不与8对齐
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_3840x2160_yuv422p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_3840x2160_yuv422p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 3840 * 2160;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 588;
	params->jpeg_dec_config.crop_rect.width = 960;
	params->jpeg_dec_config.crop_rect.y_pos = 0;
	params->jpeg_dec_config.crop_rect.x_pos = 0;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.error = 0;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv422p_crop_x_pos_not_multiple16) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_3840x2160_yuv422p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_3840x2160_yuv422p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 3840 * 2160;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.width = 960;
	params->jpeg_dec_config.crop_rect.height = 640;
	params->jpeg_dec_config.crop_rect.x_pos = 8;
	params->jpeg_dec_config.crop_rect.y_pos = 8;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.error = 0;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv422p_crop_y_pos_not_multiple8) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_3840x2160_yuv422p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_3840x2160_yuv422p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 3840 * 2160;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.width = 960;
	params->jpeg_dec_config.crop_rect.height = 640;
	params->jpeg_dec_config.crop_rect.x_pos = 16;
	params->jpeg_dec_config.crop_rect.y_pos = 4;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv420p_crop_width_not_multiple16) {
	//yuv420 crop width 不与16对齐
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1280x720_yuv420p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1280x720_yuv420p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1280 * 720;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 640;
	params->jpeg_dec_config.crop_rect.width = 900;
	params->jpeg_dec_config.crop_rect.y_pos = 0;
	params->jpeg_dec_config.crop_rect.x_pos = 0;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv420p_crop_height_not_multiple16) {
	//yuv420 crop height 不与16对齐
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1280x720_yuv420p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1280x720_yuv420p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1280 * 720;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 600;
	params->jpeg_dec_config.crop_rect.width = 960;
	params->jpeg_dec_config.crop_rect.y_pos = 0;
	params->jpeg_dec_config.crop_rect.x_pos = 0;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv420p_crop_x_pos_not_multiple16) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1280x720_yuv420p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1280x720_yuv420p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1280 * 720;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 720;
	params->jpeg_dec_config.crop_rect.width = 960;
	params->jpeg_dec_config.crop_rect.y_pos = 16;
	params->jpeg_dec_config.crop_rect.x_pos = 8;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv420p_crop_y_pos_not_multiple16) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1280x720_yuv420p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1280x720_yuv420p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1280 * 720;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 720;
	params->jpeg_dec_config.crop_rect.width = 960;
	params->jpeg_dec_config.crop_rect.y_pos = 8;
	params->jpeg_dec_config.crop_rect.x_pos = 16;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv444p_crop_width_not_multiple8) {
	//yuv444 crop width 不与8对齐
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv444p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1920 * 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 640;
	params->jpeg_dec_config.crop_rect.width = 804;
	params->jpeg_dec_config.crop_rect.y_pos = 0;
	params->jpeg_dec_config.crop_rect.x_pos = 0;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv444p_crop_height_not_multiple8) {
	//yuv444 crop height 不与8对齐
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv444p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1920 * 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 604;
	params->jpeg_dec_config.crop_rect.width = 960;
	params->jpeg_dec_config.crop_rect.y_pos = 0;
	params->jpeg_dec_config.crop_rect.x_pos = 0;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv444p_crop_x_pos_not_multiple8) {
	//yuv444 crop height 不与8对齐
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv444p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1920 * 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 720;
	params->jpeg_dec_config.crop_rect.width = 960;
	params->jpeg_dec_config.crop_rect.y_pos = 8;
	params->jpeg_dec_config.crop_rect.x_pos = 4;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv444p_crop_y_pos_not_multiple8) {
	//yuv444 crop height 不与8对齐
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv444p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1920 * 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 720;
	params->jpeg_dec_config.crop_rect.width = 960;
	params->jpeg_dec_config.crop_rect.y_pos = 4;
	params->jpeg_dec_config.crop_rect.x_pos = 8;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv444p_crop_rect_height_gt_height) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv444p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1920 * 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 1096;
	params->jpeg_dec_config.crop_rect.width = 1280;
	params->jpeg_dec_config.crop_rect.y_pos = 0;
	params->jpeg_dec_config.crop_rect.x_pos = 0;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv444p_crop_rect_width_gt_width) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv444p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1920 * 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 1280;
	params->jpeg_dec_config.crop_rect.width = 1928;
	params->jpeg_dec_config.crop_rect.y_pos = 0;
	params->jpeg_dec_config.crop_rect.x_pos = 0;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv444p_crop_rect_y_pos_gt_height) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv444p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1920 * 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 720;
	params->jpeg_dec_config.crop_rect.width = 1280;
	params->jpeg_dec_config.crop_rect.y_pos = 1096;
	params->jpeg_dec_config.crop_rect.x_pos = 0;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv444p_crop_rect_x_pos_gt_width) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv444p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1920 * 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 720;
	params->jpeg_dec_config.crop_rect.width = 1280;
	params->jpeg_dec_config.crop_rect.y_pos = 0;
	params->jpeg_dec_config.crop_rect.x_pos = 1928;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv444p_crop_rect_all_eq0_0) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv444p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1920 * 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 0;
	params->jpeg_dec_config.crop_rect.width = 0;
	params->jpeg_dec_config.crop_rect.y_pos = 0;
	params->jpeg_dec_config.crop_rect.x_pos = 0;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv444p_crop_rect_all_eq0_1) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv444p.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(context));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->bitstream_buf_size = 1920 * 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = 1;
	params->jpeg_dec_config.crop_rect.height = 0;
	params->jpeg_dec_config.crop_rect.width = 0;
	params->jpeg_dec_config.crop_rect.y_pos = 1920;
	params->jpeg_dec_config.crop_rect.x_pos = 1088;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_dec_case_jpeg_yuv422p_to_yuv444) {
	//yuv422p转yuv444
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422P_to_yuv444.yuv";
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv422p.jpg";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mJpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = FALSE;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}
//mjpeg
TEST_F(MediaCodecTest, test_enc_case_mjpeg_crop_x_pos_gt_width) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->mjpeg_enc_config.extended_sequential = 0;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;

	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 1928;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = 960;
	params->crop_rect.height = 640;

	params->external_frame_buf = FALSE;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
	params->rc_params.mjpeg_fixqp_params.quality_factor = 50;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_crop_y_pos_gt_height) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->mjpeg_enc_config.extended_sequential = 0;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;

	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 1096;
	params->crop_rect.width = 960;
	params->crop_rect.height = 640;

	params->external_frame_buf = FALSE;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
	params->rc_params.mjpeg_fixqp_params.quality_factor = 50;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_crop_rect_width_gt_width) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->mjpeg_enc_config.extended_sequential = 0;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;

	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 0;
	params->crop_rect.y_pos = 0;
	params->crop_rect.width = 1928;
	params->crop_rect.height = 640;

	params->external_frame_buf = FALSE;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
	params->rc_params.mjpeg_fixqp_params.quality_factor = 50;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_crop_rect_height_gt_height) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->mjpeg_enc_config.extended_sequential = 0;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;

	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 0;
	params->crop_rect.y_pos = 0;
	params->crop_rect.width = 1920;
	params->crop_rect.height = 1096;

	params->external_frame_buf = FALSE;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
	params->rc_params.mjpeg_fixqp_params.quality_factor = 50;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_crop_rect_all_eq0_0) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->mjpeg_enc_config.extended_sequential = 0;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;

	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 0;
	params->crop_rect.y_pos = 0;
	params->crop_rect.width = 0;
	params->crop_rect.height = 0;

	params->external_frame_buf = FALSE;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
	params->rc_params.mjpeg_fixqp_params.quality_factor = 50;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_crop_rect_all_eq0_1) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->mjpeg_enc_config.extended_sequential = 0;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;

	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 1920;
	params->crop_rect.y_pos = 1088;
	params->crop_rect.width = 0;
	params->crop_rect.height = 0;

	params->external_frame_buf = FALSE;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
	params->rc_params.mjpeg_fixqp_params.quality_factor = 50;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_CCW90_and_crop_invalid_height) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->mjpeg_enc_config.extended_sequential = 0;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->mir_direction = MC_DIRECTION_NONE;

	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = 961; //宽对齐
	//crop后的height不与16对齐
	params->crop_rect.height = 696; //高不对齐

	params->external_frame_buf = FALSE;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
	params->rc_params.mjpeg_fixqp_params.quality_factor = 50;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_CCW90_and_crop_invalid_width) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->mjpeg_enc_config.extended_sequential = 0;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->mir_direction = MC_DIRECTION_NONE;

	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 8;
	//crop后的 width 不与16对齐
	params->crop_rect.width = 952; //宽不对齐
	params->crop_rect.height = 720; //高对齐

	params->external_frame_buf = FALSE;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
	params->rc_params.mjpeg_fixqp_params.quality_factor = 50;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_CCW90_and_crop_invalid_x_pos) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->mjpeg_enc_config.extended_sequential = 0;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->mir_direction = MC_DIRECTION_NONE;

	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 10;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = 1280;
	params->crop_rect.height = 720;

	params->external_frame_buf = FALSE;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
	params->rc_params.mjpeg_fixqp_params.quality_factor = 50;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_CCW90_and_crop_invalid_y_pos) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->mjpeg_enc_config.extended_sequential = 0;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->mir_direction = MC_DIRECTION_NONE;

	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 10;
	params->crop_rect.width = 1280;
	params->crop_rect.height = 720;

	params->external_frame_buf = FALSE;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
	params->rc_params.mjpeg_fixqp_params.quality_factor = 50;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_crop_invalid_x_pos) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->mjpeg_enc_config.extended_sequential = 0;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->mir_direction = MC_DIRECTION_NONE;

	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 10;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = 1280;
	params->crop_rect.height = 720;

	params->external_frame_buf = FALSE;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
	params->rc_params.mjpeg_fixqp_params.quality_factor = 50;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_crop_invalid_y_pos) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->mjpeg_enc_config.extended_sequential = 0;
	params->width = 1920;
	params->height = 1088;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->mir_direction = MC_DIRECTION_NONE;

	params->frame_cropping_flag = 1;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 10;
	params->crop_rect.width = 1280;
	params->crop_rect.height = 720;

	params->external_frame_buf = FALSE;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
	params->rc_params.mjpeg_fixqp_params.quality_factor = 50;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_ccw90_invalid_height) {
	mc_video_codec_enc_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->mjpeg_enc_config.extended_sequential = 0;
	params->width = 1920;
	params->height = 1080;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->mir_direction = MC_DIRECTION_NONE;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_bitstream_lt_file_size) {
    char inputFileName[MAX_FILE_PATH];
    char inputSuffix[MAX_FILE_PATH] = "input_640x480_yuv420p.yuv";
    snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
             mMjpegInputPrefix, inputSuffix);
    mc_video_codec_enc_params_t *params;
    media_codec_context_t context;
    memset(&context, 0x00, sizeof(media_codec_context_t));
    context.codec_id = MEDIA_CODEC_ID_MJPEG;
    context.encoder = TRUE;
    params = &context.video_enc_params;  
    params->mjpeg_enc_config.extended_sequential = 0;
    params->width = 640;
    params->height = 480;
    params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
    params->frame_buf_count = 5;
    params->bitstream_buf_count = 5;
    params->rot_degree = MC_CCW_0;
    params->mir_direction = MC_DIRECTION_NONE;
    params->frame_cropping_flag = FALSE;
    params->external_frame_buf = FALSE;
    params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
    params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
    params->rc_params.mjpeg_fixqp_params.quality_factor = 50;
	//bitstream
	params->bitstream_buf_size = 20480;

    MediaCodecTestContext ctx;
    memset(&ctx, 0x00, sizeof(ctx));
    ctx.context = &context;
    ctx.inputFileName = inputFileName;
    do_sync_encoding_api(&ctx);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_bitstream_lt_m_value) {
    mc_video_codec_enc_params_t *params;
    media_codec_context_t context;
    memset(&context, 0x00, sizeof(media_codec_context_t));
    context.codec_id = MEDIA_CODEC_ID_MJPEG;
    context.encoder = TRUE;
    params = &context.video_enc_params;  
    params->mjpeg_enc_config.extended_sequential = 0;
    params->width = 640;
    params->height = 480;
    params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
    params->frame_buf_count = 5;
    params->bitstream_buf_count = 5;
    params->rot_degree = MC_CCW_0;
    params->mir_direction = MC_DIRECTION_NONE;
    params->frame_cropping_flag = FALSE;
    params->external_frame_buf = TRUE;
    params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
    params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
    params->rc_params.mjpeg_fixqp_params.quality_factor = 50;
	//bitstream
	params->bitstream_buf_size = 7186;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_enc_case_mjpeg_bitstream_not_multiple_4096) {
    mc_video_codec_enc_params_t *params;
    media_codec_context_t context;
    memset(&context, 0x00, sizeof(media_codec_context_t));
    context.codec_id = MEDIA_CODEC_ID_MJPEG;
    context.encoder = TRUE;
    params = &context.video_enc_params;  
    params->mjpeg_enc_config.extended_sequential = 0;
    params->width = 640;
    params->height = 480;
    params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
    params->frame_buf_count = 5;
    params->bitstream_buf_count = 5;
    params->rot_degree = MC_CCW_0;
    params->mir_direction = MC_DIRECTION_NONE;
    params->frame_cropping_flag = FALSE;
    params->external_frame_buf = TRUE;
    params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
    params->rc_params.mjpeg_fixqp_params.frame_rate = 30;
    params->rc_params.mjpeg_fixqp_params.quality_factor = 50;
	//bitstream
	params->bitstream_buf_size = 3582976;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_rotator_with_format) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv422p.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_180;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_mirror_with_format) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv422p.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_HORIZONTAL;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_mirror_with_crop) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv422p.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_HORIZONTAL;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 16;
	params->mjpeg_dec_config.crop_rect.y_pos = 16;
	params->mjpeg_dec_config.crop_rect.width = 1280;
	params->mjpeg_dec_config.crop_rect.height = 720;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_rot_with_crop) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv422p.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_180;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 16;
	params->mjpeg_dec_config.crop_rect.y_pos = 16;
	params->mjpeg_dec_config.crop_rect.width = 1280;
	params->mjpeg_dec_config.crop_rect.height = 720;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_nv61_cw90_to_nv61) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1280x720_nv61.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1280x720_nv61_CCW_90_HOR_VER.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NV61;
	params->bitstream_buf_size = 1280 * 720;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_90;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_nv61_cw270_to_yuv422p) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1280x720_nv61.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1280x720_yuv422p_CCW_270.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	params->bitstream_buf_size = 1280 * 720;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_270;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv422p_stream) {
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV440P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	ASSERT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv422p_crop_width_not_with_multiple16) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv422p.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 0;
	params->mjpeg_dec_config.crop_rect.y_pos = 0;
	params->mjpeg_dec_config.crop_rect.width = 1272;
	params->mjpeg_dec_config.crop_rect.height = 720;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv422p_crop_height_not_with_multiple8) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv422p.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 0;
	params->mjpeg_dec_config.crop_rect.y_pos = 0;
	params->mjpeg_dec_config.crop_rect.width = 1280;
	params->mjpeg_dec_config.crop_rect.height = 716;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv422p_crop_x_pos_not_with_multiple16) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv422p.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 8;
	params->mjpeg_dec_config.crop_rect.y_pos = 0;
	params->mjpeg_dec_config.crop_rect.width = 1280;
	params->mjpeg_dec_config.crop_rect.height = 720;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv422p_crop_y_pos_not_with_multiple8) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv422p.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 0;
	params->mjpeg_dec_config.crop_rect.y_pos = 4;
	params->mjpeg_dec_config.crop_rect.width = 1280;
	params->mjpeg_dec_config.crop_rect.height = 720;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv420p_crop_width_not_with_multiple16) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv420p.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 16;
	params->mjpeg_dec_config.crop_rect.y_pos = 16;
	params->mjpeg_dec_config.crop_rect.width = 1272;
	params->mjpeg_dec_config.crop_rect.height = 720;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv420p_crop_height_not_with_multiple16) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv420p.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 16;
	params->mjpeg_dec_config.crop_rect.y_pos = 16;
	params->mjpeg_dec_config.crop_rect.width = 1280;
	params->mjpeg_dec_config.crop_rect.height = 712;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv420p_crop_x_pos_not_with_multiple16) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv420p.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 8;
	params->mjpeg_dec_config.crop_rect.y_pos = 16;
	params->mjpeg_dec_config.crop_rect.width = 1280;
	params->mjpeg_dec_config.crop_rect.height = 720;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv420p_crop_y_pos_not_with_multiple16) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv420p.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 16;
	params->mjpeg_dec_config.crop_rect.y_pos = 8;
	params->mjpeg_dec_config.crop_rect.width = 1280;
	params->mjpeg_dec_config.crop_rect.height = 720;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv444p_crop_width_not_with_multiple8) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 8;
	params->mjpeg_dec_config.crop_rect.y_pos = 8;
	params->mjpeg_dec_config.crop_rect.width = 1276;
	params->mjpeg_dec_config.crop_rect.height = 720;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv444p_crop_height_not_with_multiple8) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 8;
	params->mjpeg_dec_config.crop_rect.y_pos = 8;
	params->mjpeg_dec_config.crop_rect.width = 1280;
	params->mjpeg_dec_config.crop_rect.height = 716;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv444p_crop_x_pos_not_with_multiple8) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 4;
	params->mjpeg_dec_config.crop_rect.y_pos = 8;
	params->mjpeg_dec_config.crop_rect.width = 1280;
	params->mjpeg_dec_config.crop_rect.height = 720;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);;
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv444p_crop_y_pos_not_with_multiple8) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 8;
	params->mjpeg_dec_config.crop_rect.y_pos = 4;
	params->mjpeg_dec_config.crop_rect.width = 1280;
	params->mjpeg_dec_config.crop_rect.height = 720;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv444p_crop_rect_width_gt_width) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 0;
	params->mjpeg_dec_config.crop_rect.y_pos = 0;
	params->mjpeg_dec_config.crop_rect.width = 1928;
	params->mjpeg_dec_config.crop_rect.height = 720;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv444p_crop_rect_height_gt_height) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 0;
	params->mjpeg_dec_config.crop_rect.y_pos = 0;
	params->mjpeg_dec_config.crop_rect.width = 1920;
	params->mjpeg_dec_config.crop_rect.height = 1096;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv444p_crop_rect_x_pos_gt_width) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 1928;
	params->mjpeg_dec_config.crop_rect.y_pos = 0;
	params->mjpeg_dec_config.crop_rect.width = 1920;
	params->mjpeg_dec_config.crop_rect.height = 720;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv444p_crop_rect_y_pos_gt_height) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 0;
	params->mjpeg_dec_config.crop_rect.y_pos = 1096;
	params->mjpeg_dec_config.crop_rect.width = 1920;
	params->mjpeg_dec_config.crop_rect.height = 720;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv444p_crop_rect_all0_0) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 0;
	params->mjpeg_dec_config.crop_rect.y_pos = 0;
	params->mjpeg_dec_config.crop_rect.width = 0;
	params->mjpeg_dec_config.crop_rect.height = 0;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv444p_crop_rect_all0_1) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv444p.jpg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_2nv12.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->mjpeg_dec_config.frame_crop_enable = 1;
	params->mjpeg_dec_config.crop_rect.x_pos = 1920;
	params->mjpeg_dec_config.crop_rect.y_pos = 1088;
	params->mjpeg_dec_config.crop_rect.width = 0;
	params->mjpeg_dec_config.crop_rect.height = 0;

	ASSERT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	hb_mm_mc_release(&context);
}

TEST_F(MediaCodecTest, test_dec_case_mjpeg_yuv422p_to_yuv444) {
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1088_yuv422p.mjpeg";
	char outputSuffix[MAX_FILE_PATH] = "output_1920x1088_yuv422p_to_yuv444.yuv";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mMjpegInputPrefix, inputSuffix);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_MJPEG;
	context.encoder = FALSE;
	params = &context.video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->mjpeg_dec_config.rot_degree = MC_CCW_0;
	params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_decoding(&ctx);
}

#endif // JPARAMTEST


