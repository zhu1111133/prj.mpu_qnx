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

void set_get_rate_control_config(mc_video_rate_control_mode_t in_mode, media_codec_context_t* in_context, hb_s32& ret, RateControlConfig* user_data) {
	mc_rate_control_params_t test;
	memset(&test, 0x00, sizeof(mc_rate_control_params_t));
	mc_rate_control_params_t rc_params;
	memset(&rc_params, 0x00, sizeof(mc_rate_control_params_t));
	switch (in_mode) {
	case MC_AV_RC_MODE_H265FIXQP:
		//Set values
		rc_params.mode = MC_AV_RC_MODE_H265FIXQP;
		rc_params.h265_fixqp_params.force_qp_I = user_data->force_qp_I;
		rc_params.h265_fixqp_params.force_qp_P = user_data->force_qp_P;
		rc_params.h265_fixqp_params.force_qp_B = user_data->force_qp_B;
		rc_params.h265_fixqp_params.intra_period = user_data->intra_period;
		rc_params.h265_fixqp_params.frame_rate = user_data->frame_rate;
		ret = hb_mm_mc_set_rate_control_config(in_context, &rc_params);
		//Get values
		EXPECT_EQ(hb_mm_mc_get_rate_control_config(in_context, &test), 0);
		if (!ret) {
			EXPECT_EQ(test.mode, rc_params.mode);
			EXPECT_EQ(test.h265_fixqp_params.frame_rate, rc_params.h265_fixqp_params.frame_rate);
			EXPECT_EQ(test.h265_fixqp_params.intra_period, rc_params.h265_fixqp_params.intra_period);
			EXPECT_EQ(test.h265_fixqp_params.force_qp_I, rc_params.h265_fixqp_params.force_qp_I);
			EXPECT_EQ(test.h265_fixqp_params.force_qp_P, rc_params.h265_fixqp_params.force_qp_P);
			EXPECT_EQ(test.h265_fixqp_params.force_qp_B, rc_params.h265_fixqp_params.force_qp_B);
		}
		break;
	case MC_AV_RC_MODE_H265CBR:
		//Set Values
		rc_params.mode = MC_AV_RC_MODE_H265CBR;
		rc_params.h265_cbr_params.bit_rate = user_data->bit_rate;
		rc_params.h265_cbr_params.frame_rate = user_data->frame_rate;
		rc_params.h265_cbr_params.intra_period = user_data->intra_period;
		rc_params.h265_cbr_params.intra_qp = user_data->intra_qp;
		rc_params.h265_cbr_params.initial_rc_qp = user_data->initial_rc_qp;
		rc_params.h265_cbr_params.vbv_buffer_size = user_data->vbv_buffer_size;
		rc_params.h265_cbr_params.ctu_level_rc_enalbe = user_data->ctu_level_rc_enalbe;
		ret = hb_mm_mc_set_rate_control_config(in_context, &rc_params);
		//Get Values
		EXPECT_EQ(hb_mm_mc_get_rate_control_config(in_context, &test), 0);
		if (!ret) {
			EXPECT_EQ(test.mode, rc_params.mode);
			EXPECT_EQ(test.h265_cbr_params.bit_rate, rc_params.h265_cbr_params.bit_rate);
			EXPECT_EQ(test.h265_cbr_params.frame_rate, rc_params.h265_cbr_params.frame_rate);
			EXPECT_EQ(test.h265_cbr_params.intra_period, rc_params.h265_cbr_params.intra_period);
			EXPECT_EQ(test.h265_cbr_params.intra_qp, rc_params.h265_cbr_params.intra_qp);
			EXPECT_EQ(test.h265_cbr_params.initial_rc_qp, rc_params.h265_cbr_params.initial_rc_qp);
			EXPECT_EQ(test.h265_cbr_params.vbv_buffer_size, rc_params.h265_cbr_params.vbv_buffer_size);
			EXPECT_EQ(test.h265_cbr_params.ctu_level_rc_enalbe, rc_params.h265_cbr_params.ctu_level_rc_enalbe);
		}
		break;
	case MC_AV_RC_MODE_H265VBR:
		//Set Values
		rc_params.mode = MC_AV_RC_MODE_H265VBR;
		rc_params.h265_vbr_params.intra_qp = user_data->intra_qp;
		rc_params.h265_vbr_params.intra_period = user_data->intra_period;
		rc_params.h265_vbr_params.frame_rate = user_data->frame_rate;
		rc_params.h265_vbr_params.qp_map_enable = user_data->qp_map_enable;
		ret = hb_mm_mc_set_rate_control_config(in_context, &rc_params);
		//Get Values
		EXPECT_EQ(hb_mm_mc_get_rate_control_config(in_context, &test), 0);
		if (!ret) {
			EXPECT_EQ(test.mode, rc_params.mode);
			EXPECT_EQ(test.h265_vbr_params.intra_qp, rc_params.h265_vbr_params.intra_qp);
			EXPECT_EQ(test.h265_vbr_params.intra_period, rc_params.h265_vbr_params.intra_period);
			EXPECT_EQ(test.h265_vbr_params.frame_rate, rc_params.h265_vbr_params.frame_rate);
			EXPECT_EQ(test.h265_vbr_params.qp_map_enable, rc_params.h265_vbr_params.qp_map_enable);
		}
		break;
	case MC_AV_RC_MODE_H265AVBR:
		//Set Values
		rc_params.mode = MC_AV_RC_MODE_H265AVBR;
		rc_params.h265_avbr_params.intra_qp = user_data->intra_qp;
		rc_params.h265_avbr_params.intra_period = user_data->intra_period;
		rc_params.h265_avbr_params.bit_rate = user_data->bit_rate;
		rc_params.h265_avbr_params.frame_rate = user_data->frame_rate;
		rc_params.h265_avbr_params.initial_rc_qp = user_data->initial_rc_qp;
		rc_params.h265_avbr_params.vbv_buffer_size = user_data->vbv_buffer_size;
		rc_params.h265_avbr_params.ctu_level_rc_enalbe = user_data->ctu_level_rc_enalbe;
		ret = hb_mm_mc_set_rate_control_config(in_context, &rc_params);
		//Get Values
		EXPECT_EQ(hb_mm_mc_get_rate_control_config(in_context, &test), 0);
		if (!ret) {
			EXPECT_EQ(test.mode, rc_params.mode);
			EXPECT_EQ(test.h265_avbr_params.intra_qp, rc_params.h265_avbr_params.intra_qp);
			EXPECT_EQ(test.h265_avbr_params.intra_period, rc_params.h265_avbr_params.intra_period);
			EXPECT_EQ(test.h265_avbr_params.bit_rate, rc_params.h265_avbr_params.bit_rate);
			EXPECT_EQ(test.h265_avbr_params.frame_rate, rc_params.h265_avbr_params.frame_rate);
			EXPECT_EQ(test.h265_avbr_params.initial_rc_qp, rc_params.h265_avbr_params.initial_rc_qp);
			EXPECT_EQ(test.h265_avbr_params.vbv_buffer_size, rc_params.h265_avbr_params.vbv_buffer_size);
			EXPECT_EQ(test.h265_avbr_params.ctu_level_rc_enalbe, rc_params.h265_avbr_params.ctu_level_rc_enalbe);
		}
		break;
	case MC_AV_RC_MODE_H265QPMAP:
		//Set Values
		rc_params.mode = MC_AV_RC_MODE_H265QPMAP;
		rc_params.h265_qpmap_params.intra_period = user_data->intra_period;
		rc_params.h265_qpmap_params.frame_rate = user_data->frame_rate;
		rc_params.h265_qpmap_params.qp_map_array =
			(unsigned char*)malloc((user_data->qp_count) * sizeof(unsigned char));
		EXPECT_NE(rc_params.h265_qpmap_params.qp_map_array, nullptr);
		if (rc_params.h265_qpmap_params.qp_map_array == NULL) {
			return;
		}
		rc_params.h265_qpmap_params.qp_map_array_count = user_data->qp_count;

		for (int i = 0; i < user_data->qp_count; i++) {
			rc_params.h265_qpmap_params.qp_map_array[i] = 30;
		}
		ret = hb_mm_mc_set_rate_control_config(in_context, &rc_params);
		//Get Values
		EXPECT_EQ(hb_mm_mc_get_rate_control_config(in_context, &test), 0);
		if (!ret) {
			EXPECT_EQ(test.mode, rc_params.mode);
			EXPECT_EQ(test.h265_qpmap_params.intra_period, rc_params.h265_qpmap_params.intra_period);
			EXPECT_EQ(test.h265_qpmap_params.frame_rate, rc_params.h265_qpmap_params.frame_rate);
		}
//		 if (rc_params.h265_qpmap_params.qp_map_array)
//		 	free(rc_params.h265_qpmap_params.qp_map_array);
		break;
	default:
		break;
	}
	return;
}

void Fst_print_RC_default_params(mc_rate_control_params_t* rc_params, mc_video_rate_control_mode_t in_mode) {
	switch (in_mode) {
	case MC_AV_RC_MODE_H265FIXQP:
		printf("rc_params->h265_fixqp_params.frame_rate=%u \n", rc_params->h265_fixqp_params.frame_rate);
		printf("rc_params->h265_fixqp_params.intra_period=%u \n", rc_params->h265_fixqp_params.intra_period);
		printf("rc_params->h265_fixqp_params.force_qp_I=%u \n", rc_params->h265_fixqp_params.force_qp_I);
		printf("rc_params->h265_fixqp_params.force_qp_P=%u \n", rc_params->h265_fixqp_params.force_qp_P);
		printf("rc_params->h265_fixqp_params.force_qp_B=%u \n", rc_params->h265_fixqp_params.force_qp_B);
		break;
	case MC_AV_RC_MODE_H265CBR:
		printf("rc_params->h265_cbr_params.bit_rate=%u \n", rc_params->h265_cbr_params.bit_rate);
		printf("rc_params->h265_cbr_params.frame_rate=%u \n", rc_params->h265_cbr_params.frame_rate);
		printf("rc_params->h265_cbr_params.intra_period=%u \n", rc_params->h265_cbr_params.intra_period);
		printf("rc_params->h265_cbr_params.intra_qp=%u \n", rc_params->h265_cbr_params.intra_qp);
		printf("rc_params->h265_cbr_params.initial_rc_qp=%u \n", rc_params->h265_cbr_params.initial_rc_qp);
		printf("rc_params->h265_cbr_params.vbv_buffer_size=%u \n", rc_params->h265_cbr_params.vbv_buffer_size);
		printf("rc_params->h265_cbr_params.ctu_level_rc_enalbe=%u \n", rc_params->h265_cbr_params.ctu_level_rc_enalbe);
		printf("rc_params->h265_cbr_params.min_qp_I=%u \n", rc_params->h265_cbr_params.min_qp_I);
		printf("rc_params->h265_cbr_params.max_qp_I=%u \n", rc_params->h265_cbr_params.max_qp_I);
		printf("rc_params->h265_cbr_params.min_qp_P=%u \n", rc_params->h265_cbr_params.min_qp_P);
		printf("rc_params->h265_cbr_params.max_qp_P=%u \n", rc_params->h265_cbr_params.max_qp_P);
		printf("rc_params->h265_cbr_params.min_qp_B=%u \n", rc_params->h265_cbr_params.min_qp_B);
		printf("rc_params->h265_cbr_params.max_qp_B=%u \n", rc_params->h265_cbr_params.max_qp_B);
		printf("rc_params->h265_cbr_params.hvs_qp_enable=%u \n", rc_params->h265_cbr_params.hvs_qp_enable);
		printf("rc_params->h265_cbr_params.hvs_qp_scale=%d \n", rc_params->h265_cbr_params.hvs_qp_scale);
		printf("rc_params->h265_cbr_params.max_delta_qp=%u \n", rc_params->h265_cbr_params.max_delta_qp);
		printf("rc_params->h265_cbr_params.qp_map_enable=%d \n", rc_params->h265_cbr_params.qp_map_enable);
		break;
	case MC_AV_RC_MODE_H265VBR:
		printf("rc_params->h265_vbr_params.intra_qp=%u \n", rc_params->h265_vbr_params.intra_qp);
		printf("rc_params->h265_vbr_params.intra_period=%u \n", rc_params->h265_vbr_params.intra_period);
		printf("rc_params->h265_vbr_params.frame_rate=%u \n", rc_params->h265_vbr_params.frame_rate);
		printf("rc_params->h265_vbr_params.qp_map_enable=%d \n", rc_params->h265_vbr_params.qp_map_enable);
		break;
	case MC_AV_RC_MODE_H265AVBR:
		printf("rc_params->h265_avbr_params.intra_qp=%u \n", rc_params->h265_avbr_params.intra_qp);
		printf("rc_params->h265_avbr_params.intra_period=%u \n", rc_params->h265_avbr_params.intra_period);
		printf("rc_params->h265_avbr_params.bit_rate=%u \n", rc_params->h265_avbr_params.bit_rate);
		printf("rc_params->h265_avbr_params.frame_rate=%u \n", rc_params->h265_avbr_params.frame_rate);
		printf("rc_params->h265_avbr_params.initial_rc_qp=%u \n", rc_params->h265_avbr_params.initial_rc_qp);
		printf("rc_params->h265_avbr_params.vbv_buffer_size=%u \n", rc_params->h265_avbr_params.vbv_buffer_size);
		printf("rc_params->h265_avbr_params.ctu_level_rc_enalbe=%u \n", rc_params->h265_avbr_params.ctu_level_rc_enalbe);
		printf("rc_params->h265_avbr_params.min_qp_I=%u \n", rc_params->h265_avbr_params.min_qp_I);
		printf("rc_params->h265_avbr_params.max_qp_I=%u \n", rc_params->h265_avbr_params.max_qp_I);
		printf("rc_params->h265_avbr_params.min_qp_P=%u \n", rc_params->h265_avbr_params.min_qp_P);
		printf("rc_params->h265_avbr_params.max_qp_P=%u \n", rc_params->h265_avbr_params.max_qp_P);
		printf("rc_params->h265_avbr_params.min_qp_B=%u \n", rc_params->h265_avbr_params.min_qp_B);
		printf("rc_params->h265_avbr_params.max_qp_B=%u \n", rc_params->h265_avbr_params.max_qp_B);
		printf("rc_params->h265_avbr_params.hvs_qp_enable=%u \n", rc_params->h265_avbr_params.hvs_qp_enable);
		printf("rc_params->h265_avbr_params.hvs_qp_scale=%d \n", rc_params->h265_avbr_params.hvs_qp_scale);
		printf("rc_params->h265_avbr_params.max_delta_qp=%u \n", rc_params->h265_avbr_params.max_delta_qp);
		printf("rc_params->h265_avbr_params.qp_map_enable=%d \n", rc_params->h265_avbr_params.qp_map_enable);
		break;
	case MC_AV_RC_MODE_H265QPMAP:
		printf("rc_params->h265_qpmap_params.intra_period=%u \n", rc_params->h265_qpmap_params.intra_period);
		printf("rc_params->h265_qpmap_params.frame_rate=%u \n", rc_params->h265_qpmap_params.frame_rate);
		printf("rc_params->h265_qpmap_params.qp_map_array_count=%u \n", rc_params->h265_qpmap_params.qp_map_array_count);
		break;
	default:
		break;
	}
}

TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_rate_control_config_H265) {
	init_params_H265();

	mc_rate_control_params_t rc_params;
	memset(&rc_params, 0x00, sizeof(mc_rate_control_params_t));
	rc_params.mode = MC_AV_RC_MODE_H265FIXQP;
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &rc_params), (int32_t)0);
	Fst_print_RC_default_params(&rc_params, MC_AV_RC_MODE_H265FIXQP);
	rc_params.mode = MC_AV_RC_MODE_H265VBR;
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &rc_params), (int32_t)0);
	Fst_print_RC_default_params(&rc_params, MC_AV_RC_MODE_H265VBR);
	rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &rc_params), (int32_t)0);
	Fst_print_RC_default_params(&rc_params, MC_AV_RC_MODE_H265AVBR);
	rc_params.mode = MC_AV_RC_MODE_H265QPMAP;
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &rc_params), (int32_t)0);
	Fst_print_RC_default_params(&rc_params, MC_AV_RC_MODE_H265QPMAP);
	rc_params.mode = MC_AV_RC_MODE_H265CBR;
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &rc_params), (int32_t)0);
	Fst_print_RC_default_params(&rc_params, MC_AV_RC_MODE_H265CBR);

	init_params_H265();
    //before initialize
	printf("Test before initialize......\n");

	rc_params.mode = MC_AV_RC_MODE_H265FIXQP;
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &rc_params), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);

	// Test invalid parameters
	printf("Test invalid parameters......\n");
	mc_rate_control_params_t test2;
	memset(&test2, 0x00, sizeof(mc_rate_control_params_t));
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(NULL, &rc_params), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(NULL, &test2), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified context instance_index
	printf("Test modified context instance_index......\n");
	int32_t tmp = context.instance_index;
	context.instance_index = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &test2), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
	context.instance_index = tmp;

	hb_s32 set_ret;
	RateControlConfig user_data;
	user_data.intra_period = 20;
	user_data.frame_rate = 30;
	user_data.bit_rate = 5000;
	user_data.intra_qp = 20;
	user_data.initial_rc_qp = 50;
	user_data.vbv_buffer_size = 2000;
	user_data.mb_level_rc_enalbe = 1;
	user_data.ctu_level_rc_enalbe = 1;
	user_data.qp_map_enable = 1;
	user_data.force_qp_I = 20;
	user_data.force_qp_P = 20;
	user_data.force_qp_B = 20;
	// user_data.qp_count = (((params->width) + 0x3f) & ~0x3f) / 64 *
	// 	(((params->height) + 0x3f) & ~0x3f) / 64;
	user_data.qp_count = (((params->width) + 0x3f) & ~0x3f) / 32 *
		(((params->height) + 0x3f) & ~0x3f) / 32;

	// Test set&get_rate_control_config after initialize
	printf("Test MC_AV_RC_MODE_H265CBR......\n");
	//MC_AV_RC_MODE_H265CBR
	set_get_rate_control_config(MC_AV_RC_MODE_H265CBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, 0);
	user_data.frame_rate = 25;
	user_data.initial_rc_qp = 30;
	user_data.ctu_level_rc_enalbe = 0;
	set_get_rate_control_config(MC_AV_RC_MODE_H265CBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, 0);
	//after configure
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_rate_control_config(MC_AV_RC_MODE_H265AVBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	//set again
	set_get_rate_control_config(MC_AV_RC_MODE_H265CBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, 0);
	user_data.frame_rate = 30;
	user_data.initial_rc_qp = 50;
	user_data.ctu_level_rc_enalbe = 1;
	set_get_rate_control_config(MC_AV_RC_MODE_H265CBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	//MC_AV_RC_MODE_H265AVBR
	printf("Test MC_AV_RC_MODE_H265AVBR......\n");
	set_get_rate_control_config(MC_AV_RC_MODE_H265AVBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, 0);
	user_data.frame_rate = 20;
	user_data.initial_rc_qp = 30;
	user_data.ctu_level_rc_enalbe = 0;
	set_get_rate_control_config(MC_AV_RC_MODE_H265AVBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, 0);
	//after configure
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_rate_control_config(MC_AV_RC_MODE_H265VBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	//set again
	set_get_rate_control_config(MC_AV_RC_MODE_H265AVBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, 0);
	user_data.frame_rate = 30;
	user_data.initial_rc_qp = 50;
	user_data.ctu_level_rc_enalbe = 1;
	set_get_rate_control_config(MC_AV_RC_MODE_H265VBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	//MC_AV_RC_MODE_H265VBR
	printf("Test MC_AV_RC_MODE_H265VBR......\n");
	set_get_rate_control_config(MC_AV_RC_MODE_H265VBR, &context, set_ret, &user_data);

	//after configure
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_rate_control_config(MC_AV_RC_MODE_H265QPMAP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	//MC_AV_RC_MODE_H265QPMAP
	printf("Test MC_AV_RC_MODE_H265QPMAP......\n");
	set_get_rate_control_config(MC_AV_RC_MODE_H265QPMAP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, 0);
	user_data.frame_rate = 25;
	set_get_rate_control_config(MC_AV_RC_MODE_H265QPMAP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, 0);

	//after configure
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_rate_control_config(MC_AV_RC_MODE_H265FIXQP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	//set again
	set_get_rate_control_config(MC_AV_RC_MODE_H265QPMAP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, 0);
	user_data.frame_rate = 30;
	set_get_rate_control_config(MC_AV_RC_MODE_H265QPMAP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	//MC_AV_RC_MODE_H265FIXQP
	printf("Test MC_AV_RC_MODE_H265FIXQP......\n");
	set_get_rate_control_config(MC_AV_RC_MODE_H265FIXQP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, 0);
	user_data.frame_rate = 25;
	set_get_rate_control_config(MC_AV_RC_MODE_H265FIXQP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, 0);
	//after configure
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	set_get_rate_control_config(MC_AV_RC_MODE_H265CBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	//set again
	set_get_rate_control_config(MC_AV_RC_MODE_H265FIXQP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, 0);
	user_data.frame_rate = 30;
	set_get_rate_control_config(MC_AV_RC_MODE_H265FIXQP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);

	//invalid params
	user_data.intra_period = -1;
	set_get_rate_control_config(MC_AV_RC_MODE_H265QPMAP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.intra_period = 20;
	user_data.frame_rate = -1;
	set_get_rate_control_config(MC_AV_RC_MODE_H265AVBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.frame_rate = 30;
	user_data.bit_rate = -1;
	set_get_rate_control_config(MC_AV_RC_MODE_H265AVBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.bit_rate = 2000;
	user_data.intra_qp = -1;
	set_get_rate_control_config(MC_AV_RC_MODE_H265VBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.intra_qp = 30;
	user_data.initial_rc_qp = -1;
	set_get_rate_control_config(MC_AV_RC_MODE_H265CBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.initial_rc_qp = 51;
	user_data.vbv_buffer_size = 9;
	set_get_rate_control_config(MC_AV_RC_MODE_H265CBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.vbv_buffer_size = 2000;
	user_data.ctu_level_rc_enalbe = -1;
	set_get_rate_control_config(MC_AV_RC_MODE_H265AVBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.ctu_level_rc_enalbe = 0;
	user_data.qp_map_enable = -1;
	set_get_rate_control_config(MC_AV_RC_MODE_H265VBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.qp_map_enable = 1;
	user_data.force_qp_I = -1;
	set_get_rate_control_config(MC_AV_RC_MODE_H265FIXQP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.force_qp_I = 30;
	user_data.force_qp_P = -1;
	set_get_rate_control_config(MC_AV_RC_MODE_H265FIXQP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.force_qp_P = 30;
	user_data.force_qp_B = -1;
	set_get_rate_control_config(MC_AV_RC_MODE_H265FIXQP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.force_qp_B = 30;

	user_data.intra_period = 2048;
	set_get_rate_control_config(MC_AV_RC_MODE_H265QPMAP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.intra_period = 20;
	user_data.frame_rate = 241;
	set_get_rate_control_config(MC_AV_RC_MODE_H265AVBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.frame_rate = 30;
	user_data.bit_rate = 700001;
	set_get_rate_control_config(MC_AV_RC_MODE_H265AVBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.bit_rate = 2000;
	user_data.intra_qp = 52;
	set_get_rate_control_config(MC_AV_RC_MODE_H265VBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.intra_qp = 30;
	user_data.initial_rc_qp = 64;
	set_get_rate_control_config(MC_AV_RC_MODE_H265CBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.initial_rc_qp = 51;
	user_data.vbv_buffer_size = 3001;
	set_get_rate_control_config(MC_AV_RC_MODE_H265CBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.vbv_buffer_size = 2000;
	user_data.ctu_level_rc_enalbe = 2;
	set_get_rate_control_config(MC_AV_RC_MODE_H265AVBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.ctu_level_rc_enalbe = 0;
	user_data.qp_map_enable = 2;
	set_get_rate_control_config(MC_AV_RC_MODE_H265VBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.qp_map_enable = 1;
	user_data.force_qp_I = 52;
	set_get_rate_control_config(MC_AV_RC_MODE_H265FIXQP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.force_qp_I = 30;
	user_data.force_qp_P = 52;
	set_get_rate_control_config(MC_AV_RC_MODE_H265FIXQP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.force_qp_P = 30;
	user_data.force_qp_B = 52;
	set_get_rate_control_config(MC_AV_RC_MODE_H265FIXQP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	user_data.force_qp_B = 30;

	// Test set&get_rate_control_config after start
	printf("Test set&get_rate_control_config after start......\n");
	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	user_data.intra_period = 200;
	user_data.frame_rate = 30;
	set_get_rate_control_config(MC_AV_RC_MODE_H265FIXQP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)0);

	// Test set&get_rate_control_config after pause
	printf("Test set&get_rate_control_config after pause......\n");
	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	set_get_rate_control_config(MC_AV_RC_MODE_H265VBR, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test set&get_rate_control_config after stop
	printf("Test set&get_rate_control_config after stop......\n");
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	user_data.intra_period = -1;
	user_data.frame_rate = -1;
	set_get_rate_control_config(MC_AV_RC_MODE_H265FIXQP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test set&get_rate_control_config after release
	printf("Test set&get_rate_control_config after release......\n");
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	set_get_rate_control_config(MC_AV_RC_MODE_H265FIXQP, &context, set_ret, &user_data);
	EXPECT_EQ(set_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test decoding 
	init_dec_params_H265();
	if (rc_params.h265_qpmap_params.qp_map_array)
	    free(rc_params.h265_qpmap_params.qp_map_array);
	printf("Test set&get_rate_control_config when decoding ......\n");
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &test2), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_hb_mm_mc_set_get_rate_control_config_H264) {
	mc_rate_control_params_t rc_params;
	memset(&rc_params, 0x00, sizeof(mc_rate_control_params_t));
	init_params_H264();

	//test CBR
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &rc_params), (int32_t)0);
	rc_params.mode = MC_AV_RC_MODE_H264CBR;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), (int32_t)0);

	rc_params.h264_cbr_params.frame_rate = 25;
	rc_params.h264_cbr_params.initial_rc_qp = 30;
	rc_params.h264_cbr_params.mb_level_rc_enalbe = 0;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), (int32_t)0);

	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	rc_params.mode = MC_AV_RC_MODE_H264CBR;
	rc_params.h264_cbr_params.frame_rate = 25;
	rc_params.h264_cbr_params.initial_rc_qp = 30;
	rc_params.h264_cbr_params.mb_level_rc_enalbe = 0;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), 0);

	EXPECT_EQ(hb_mm_mc_start(&context, NULL), (int32_t)0);
	rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	rc_params.mode = MC_AV_RC_MODE_H264CBR;
	rc_params.h264_cbr_params.frame_rate = 25;
	rc_params.h264_cbr_params.initial_rc_qp = 30;
	rc_params.h264_cbr_params.mb_level_rc_enalbe = 0;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), 0);

	EXPECT_EQ(hb_mm_mc_pause(&context), (int32_t)0);
	rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	rc_params.mode = MC_AV_RC_MODE_H264CBR;
	rc_params.h264_cbr_params.frame_rate = 25;
	rc_params.h264_cbr_params.initial_rc_qp = 30;
	rc_params.h264_cbr_params.mb_level_rc_enalbe = 0;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), 0);

	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), 0);

	rc_params.h264_cbr_params.frame_rate = 25;
	rc_params.h264_cbr_params.initial_rc_qp = 30;
	rc_params.h264_cbr_params.mb_level_rc_enalbe = 0;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), 0);

	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
	rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	rc_params.h264_cbr_params.frame_rate = 25;
	rc_params.h264_cbr_params.initial_rc_qp = 30;
	rc_params.h264_cbr_params.mb_level_rc_enalbe = 0;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	//test AVBR
	EXPECT_EQ(hb_mm_mc_initialize(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &rc_params), (int32_t)0);
	rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), (int32_t)0);

	rc_params.h264_cbr_params.frame_rate = 25;
	rc_params.h264_cbr_params.initial_rc_qp = 30;
	rc_params.h264_cbr_params.mb_level_rc_enalbe = 0;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), (int32_t)0);

	EXPECT_EQ(hb_mm_mc_configure(&context), (int32_t)0);
	rc_params.mode = MC_AV_RC_MODE_H264CBR;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	rc_params.h264_cbr_params.frame_rate = 25;
	rc_params.h264_cbr_params.initial_rc_qp = 30;
	rc_params.h264_cbr_params.mb_level_rc_enalbe = 0;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &rc_params), 0);
	EXPECT_EQ(hb_mm_mc_stop(&context), (int32_t)0);
	EXPECT_EQ(hb_mm_mc_release(&context), (int32_t)0);
}
TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_cbr_intra_period) {
	init_params_H264();

	params->rc_params.h264_cbr_params.intra_period = 2048;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
	params->rc_params.h264_cbr_params.intra_period = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_cbr_intra_qp) {
	init_params_H264();

	params->rc_params.h264_cbr_params.intra_qp = 52;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
	params->rc_params.h264_cbr_params.initial_rc_qp=-1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_cbr_bitrate) {
	init_params_H264();

	params->rc_params.h264_cbr_params.bit_rate = 700001;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.bit_rate = -1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_cbr_frame_rate) {
	init_params_H264();

	params->rc_params.h264_cbr_params.frame_rate = 241;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.frame_rate = -1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_cbr_initial_rc_qp) {
	init_params_H264();

	params->rc_params.h264_cbr_params.initial_rc_qp = 64;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.initial_rc_qp = -1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_cbr_vbv_buffer) {
	init_params_H264();

	params->rc_params.h264_cbr_params.vbv_buffer_size = 3001;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
	params->rc_params.h264_cbr_params.vbv_buffer_size = 9;
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.vbv_buffer_size = 9;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_cbr_mb_rc) {
	init_params_H264();

	params->rc_params.h264_cbr_params.mb_level_rc_enalbe = -1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.mb_level_rc_enalbe = 2;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_cbr_qp) {
	init_params_H264();

	params->rc_params.h264_cbr_params.min_qp_I= 52;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.min_qp_I= -1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.max_qp_I = 52;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.max_qp_I = -1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.min_qp_I = 20;
	params->rc_params.h264_cbr_params.max_qp_I = 2;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.max_qp_P= -1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.min_qp_P= 52;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.min_qp_P= -1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.max_qp_P = 52;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.max_qp_P= -1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.min_qp_P = 20;
	params->rc_params.h264_cbr_params.max_qp_P = 2;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.min_qp_B= 52;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.min_qp_B= -1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.max_qp_B = 52;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.max_qp_B= -1;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.min_qp_B = 20;
	params->rc_params.h264_cbr_params.max_qp_B = 2;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_cbr_hvs_qp) {
	init_params_H264();

	params->rc_params.h264_cbr_params.hvs_qp_enable = 2; 
	params->rc_params.h264_cbr_params.hvs_qp_scale = 2;
	params->rc_params.h264_cbr_params.max_delta_qp = 10;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.hvs_qp_enable = -1; 
	params->rc_params.h264_cbr_params.hvs_qp_scale = 2;
	params->rc_params.h264_cbr_params.max_delta_qp = 10;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.hvs_qp_enable = 1; 
	params->rc_params.h264_cbr_params.hvs_qp_scale = 5;
	params->rc_params.h264_cbr_params.max_delta_qp = 10;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.hvs_qp_enable = 1; 
	params->rc_params.h264_cbr_params.hvs_qp_scale = 2;
	params->rc_params.h264_cbr_params.max_delta_qp = 52;

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_cbr_qp_map) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.qp_map_enable = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_cbr_params.qp_map_enable = 2;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_vbr_intra_period) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264VBR;
	params->rc_params.h264_vbr_params.intra_period = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264VBR;
	params->rc_params.h264_vbr_params.intra_period = 2048;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_vbr_intra_qp) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264VBR;
	params->rc_params.h264_vbr_params.intra_qp = 52;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264VBR;
	params->rc_params.h264_vbr_params.intra_qp = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_vbr_frame_rate) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264VBR;
	params->rc_params.h264_vbr_params.frame_rate = 0;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264VBR;
	params->rc_params.h264_vbr_params.frame_rate = 241;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_vbr_qp_map) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264VBR;
	params->rc_params.h264_vbr_params.qp_map_enable = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264VBR;
	params->rc_params.h264_vbr_params.qp_map_enable = 2;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_qpmap_intra_period) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264QPMAP;
	params->rc_params.h264_qpmap_params.intra_period = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264QPMAP;
	params->rc_params.h264_qpmap_params.intra_period = 2048;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_qpmap_frame_rate) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264QPMAP;
	params->rc_params.h264_qpmap_params.frame_rate = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264QPMAP;
	params->rc_params.h264_qpmap_params.frame_rate = 0;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264QPMAP;
	params->rc_params.h264_qpmap_params.frame_rate = 241;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_qpmap_map_array) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264QPMAP;
	params->rc_params.h264_qpmap_params.qp_map_array = (hb_byte)-1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264QPMAP;
	params->rc_params.h264_qpmap_params.qp_map_array = (hb_byte)52;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_qpmap_array_count) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264QPMAP;
	params->rc_params.h264_qpmap_params.qp_map_array_count = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264QPMAP;
	params->rc_params.h264_qpmap_params.qp_map_array_count = 52;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_intra_period) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.intra_period = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.intra_period = 2048;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_intra_qp) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.intra_qp = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);


	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.intra_qp = 2048;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_intra_frame_rate) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.frame_rate = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.frame_rate = 65537;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_intra_bit_rate) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.bit_rate = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.bit_rate = 700001;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_rc_intra_qp) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.initial_rc_qp = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.initial_rc_qp = 64;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_vbv_buffer_size) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.vbv_buffer_size = 9;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_mb_level_rc_enalbe) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.mb_level_rc_enalbe = 2;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_min_qp_I) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.min_qp_I= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);


	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.min_qp_I= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_max_qp_I) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.max_qp_I= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.max_qp_I= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.max_qp_I= 2;
	params->rc_params.h264_avbr_params.min_qp_I= 20;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_min_qp_P) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.min_qp_P= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);


	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.min_qp_P= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_max_qp_P) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.max_qp_P= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.max_qp_P= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.max_qp_P= 2;
	params->rc_params.h264_avbr_params.min_qp_P= 20;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_min_qp_B) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.min_qp_B= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);


	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.min_qp_B= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_max_qp_B) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.max_qp_B= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.max_qp_B= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.max_qp_B= 2;
	params->rc_params.h264_avbr_params.min_qp_B= 20;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_hvs_qp_en) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_avbr_params.hvs_qp_enable = 2; 
	params->rc_params.h264_avbr_params.hvs_qp_scale = -1;
	params->rc_params.h264_avbr_params.max_delta_qp = 10;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.h264_avbr_params.hvs_qp_enable = 2; 
	params->rc_params.h264_avbr_params.hvs_qp_scale = 2;
	params->rc_params.h264_avbr_params.max_delta_qp = 10;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.hvs_qp_enable = -1; 
	params->rc_params.h264_avbr_params.hvs_qp_scale = 2;
	params->rc_params.h264_avbr_params.max_delta_qp = 10;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.hvs_qp_enable = 1; 
	params->rc_params.h264_avbr_params.hvs_qp_scale = 5;
	params->rc_params.h264_avbr_params.max_delta_qp = 10;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.hvs_qp_enable = 1; 
	params->rc_params.h264_avbr_params.hvs_qp_scale = 2;
	params->rc_params.h264_avbr_params.max_delta_qp = 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.hvs_qp_enable = 1; 
	params->rc_params.h264_avbr_params.hvs_qp_scale = 2;
	params->rc_params.h264_avbr_params.max_delta_qp = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_avbr_qp_map_en) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.qp_map_enable = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264AVBR;
	params->rc_params.h264_avbr_params.qp_map_enable = 2;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_fixqp_intra_period) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264FIXQP;
	params->rc_params.h264_fixqp_params.intra_period= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264FIXQP;
	params->rc_params.h264_fixqp_params.intra_period= 2048;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_fixqp_frame_rate) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264FIXQP;
	params->rc_params.h264_fixqp_params.intra_period= 241;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_fixqp_force_qp_I) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264FIXQP;
	params->rc_params.h264_fixqp_params.force_qp_I= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264FIXQP;
	params->rc_params.h264_fixqp_params.force_qp_I= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_fixqp_force_qp_P) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264FIXQP;
	params->rc_params.h264_fixqp_params.force_qp_P= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264FIXQP;
	params->rc_params.h264_fixqp_params.force_qp_P= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h264_fixqp_force_qp_B) {
	init_params_H264();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264FIXQP;
	params->rc_params.h264_fixqp_params.force_qp_B= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H264FIXQP;
	params->rc_params.h264_fixqp_params.force_qp_B= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_intra_period) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.intra_period = 2048;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.intra_period = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_intra_qp) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.intra_qp = 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_intra_rc_qp) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.intra_period = 2048;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);


	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.initial_rc_qp=-1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_bitrate) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.bit_rate = 700001;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);


	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.bit_rate = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_frame_rate) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.frame_rate = 241;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);


	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.frame_rate = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_initial_rc_qp) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.initial_rc_qp = 64;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);


	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.initial_rc_qp = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_vbv_buffer_size) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.vbv_buffer_size = 3001;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);


	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.vbv_buffer_size = 9;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.vbv_buffer_size = 9;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_ctu_level_rc) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.ctu_level_rc_enalbe = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.ctu_level_rc_enalbe = 2;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_min_qp_I) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.min_qp_I= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.min_qp_I= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_max_qp_I) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.max_qp_I= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.max_qp_I= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.min_qp_I = 20;
	params->rc_params.h265_cbr_params.max_qp_I = 2;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_min_qp_P) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.min_qp_P= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.min_qp_P= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_max_qp_P) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.max_qp_P= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.max_qp_P= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.min_qp_P = 20;
	params->rc_params.h265_cbr_params.max_qp_P = 2;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_min_qp_B) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.min_qp_B= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.min_qp_B= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_max_qp_B) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.max_qp_B= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.max_qp_B= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.min_qp_B = 20;
	params->rc_params.h265_cbr_params.max_qp_B = 2;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_hvs_qp_en) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.hvs_qp_enable = 2;
	params->rc_params.h265_cbr_params.hvs_qp_scale = 2;
	params->rc_params.h265_cbr_params.max_delta_qp = 10;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.hvs_qp_enable = -1; 
	params->rc_params.h265_cbr_params.hvs_qp_scale = 2;
	params->rc_params.h265_cbr_params.max_delta_qp = 10;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.hvs_qp_enable = 1; 
	params->rc_params.h265_cbr_params.hvs_qp_scale = 5;
	params->rc_params.h265_cbr_params.max_delta_qp = 10;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.hvs_qp_enable = 1; 
	params->rc_params.h265_cbr_params.hvs_qp_scale = 2;
	params->rc_params.h265_cbr_params.max_delta_qp = 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_vbr_intra_period) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265VBR;
	params->rc_params.h265_vbr_params.intra_period = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265VBR;
	params->rc_params.h265_vbr_params.intra_period = 2048;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_vbr_intra_qp) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265VBR;
	params->rc_params.h265_vbr_params.intra_qp = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265VBR;
	params->rc_params.h265_vbr_params.intra_qp = 52;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_vbr_frame_rate) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265VBR;
	params->rc_params.h265_vbr_params.frame_rate = 0;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265VBR;
	params->rc_params.h265_vbr_params.frame_rate = 241;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_cbr_qp_map_en) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.qp_map_enable = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	params->rc_params.h265_cbr_params.qp_map_enable = 2;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_vbr_qp_map_en) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265VBR;
	params->rc_params.h265_vbr_params.qp_map_enable = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265VBR;
	params->rc_params.h265_vbr_params.qp_map_enable = 2;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_qpmap_frame_rate) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265QPMAP;
	params->rc_params.h265_qpmap_params.frame_rate = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265QPMAP;
	params->rc_params.h265_qpmap_params.frame_rate = 0;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265QPMAP;
	params->rc_params.h265_qpmap_params.frame_rate = 241;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

/*
TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_qpmap_qp_map_array) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265QPMAP;
	params->rc_params.h265_qpmap_params.qp_map_array = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265QPMAP;
	params->rc_params.h265_qpmap_params.qp_map_array = 241;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}
*/
TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_qpmap_qp_map_array_count) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265QPMAP;
	params->rc_params.h265_qpmap_params.qp_map_array_count = -1;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265QPMAP;
	params->rc_params.h265_qpmap_params.qp_map_array_count = 241;
	EXPECT_EQ(hb_mm_mc_set_rate_control_config(&context, &params->rc_params), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_avbr_rc_intra_qp) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.initial_rc_qp = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.initial_rc_qp = 64;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_avbr_vbv_buffer_size) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.vbv_buffer_size = 9;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_avbr_min_qp_I) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.min_qp_I = 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.min_qp_I = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_avbr_max_qp_I) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.max_qp_I = 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.max_qp_I = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.min_qp_I = 20;
	params->rc_params.h265_avbr_params.max_qp_I = 2;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_avbr_min_qp_P) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.min_qp_P = 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.min_qp_P = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_avbr_max_qp_P) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.max_qp_P = 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.max_qp_P = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.min_qp_P = 20;
	params->rc_params.h265_avbr_params.max_qp_P = 2;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_avbr_min_qp_B) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.min_qp_B = 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.min_qp_B = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_avbr_max_qp_B) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.max_qp_B = 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.max_qp_B = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.min_qp_B = 20;
	params->rc_params.h265_avbr_params.max_qp_B = 2;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_avbr_hvs_qp_en) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.hvs_qp_enable = 2; 
	params->rc_params.h265_avbr_params.hvs_qp_scale = -1;
	params->rc_params.h265_avbr_params.max_delta_qp = 10;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.hvs_qp_enable = 2; 
	params->rc_params.h265_avbr_params.hvs_qp_scale = 2;
	params->rc_params.h265_avbr_params.max_delta_qp = 10;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.hvs_qp_enable = -1; 
	params->rc_params.h265_avbr_params.hvs_qp_scale = 2;
	params->rc_params.h265_avbr_params.max_delta_qp = 10;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.hvs_qp_enable = 1; 
	params->rc_params.h265_avbr_params.hvs_qp_scale = 5;
	params->rc_params.h265_avbr_params.max_delta_qp = 10;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.hvs_qp_enable = 1; 
	params->rc_params.h265_avbr_params.hvs_qp_scale = 2;
	params->rc_params.h265_avbr_params.max_delta_qp = 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.hvs_qp_enable = 1; 
	params->rc_params.h265_avbr_params.hvs_qp_scale = 2;
	params->rc_params.h265_avbr_params.max_delta_qp = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_avbr_qp_map_en) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.qp_map_enable = -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265AVBR;
	params->rc_params.h265_avbr_params.qp_map_enable = 2;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_fixqp_intra_period) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265FIXQP;
	params->rc_params.h265_fixqp_params.intra_period= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265FIXQP;
	params->rc_params.h265_fixqp_params.intra_period= 2048;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_fixqp_frame_rate) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265FIXQP;
	params->rc_params.h265_fixqp_params.frame_rate= 0;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265FIXQP;
	params->rc_params.h265_fixqp_params.frame_rate= 241;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_fixqp_force_qp_I) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265FIXQP;
	params->rc_params.h265_fixqp_params.force_qp_I= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265FIXQP;
	params->rc_params.h265_fixqp_params.force_qp_I= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_fixqp_force_qp_P) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265FIXQP;
	params->rc_params.h265_fixqp_params.force_qp_P= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265FIXQP;
	params->rc_params.h265_fixqp_params.force_qp_P= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

TEST_F(MediaCodecTest, test_hb_mm_mc_configure_h265_fixqp_force_qp_B) {
	init_params_H265();

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265FIXQP;
	params->rc_params.h265_fixqp_params.force_qp_B= -1;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);

	EXPECT_EQ(hb_mm_mc_get_rate_control_config(&context, &params->rc_params), (int32_t)0);
	params->rc_params.mode = MC_AV_RC_MODE_H265FIXQP;
	params->rc_params.h265_fixqp_params.force_qp_B= 52;
	EXPECT_EQ(hb_mm_mc_initialize(&context), 0);
	EXPECT_EQ(hb_mm_mc_configure(&context), int32_t(HB_MEDIA_ERR_INVALID_PARAMS));
	EXPECT_EQ(hb_mm_mc_release(&context), 0);
}

