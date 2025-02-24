/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*  \file   media_codec_H265_j6.cpp
*  \brief  test codec api
*  \author jinkai.shen
*  \date   2023.09.20
*/
#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
#include <libavutil/md5.h>
#ifdef __cplusplus
}
#endif				/* __cplusplus */

#include "common.h"
#include <gtest/gtest.h>

using namespace ::testing;

mc_video_codec_enc_params_t* params;
mc_video_codec_dec_params_t* dec_params;
media_codec_context_t context;
mc_audio_codec_enc_params_t* audio_params;
mc_audio_codec_dec_params_t* dec_audio_params;
mc_flac_enc_config_t audio_flac_config;
mc_aac_enc_config_t audio_aac_config;
mc_g726_enc_config_t audio_g726_config;
mc_adpcm_enc_config_t audio_adpcm_config;
mc_alaw_enc_config_t audio_alaw_config;
mc_mulaw_enc_config_t audio_mulaw_config;
mc_alaw_dec_config_t dec_audio_alaw_config;
mc_aac_dec_config_t dec_audio_aac_config;
mc_mulaw_dec_config_t dec_audio_mulaw_config;
mc_g726_dec_config_t dec_audio_g726_config;
mc_adpcm_dec_config_t dec_audio_adpcm_config;
mc_flac_dec_config_t dec_audio_flac_config;
int handle;

uint8_t uuid[] = "dc45e9bd-e6d948b7-962cd820-d923eeef+HorizonAI";
uint8_t uuid2[] = "dc45e9bd-e6d948b7-962cd820-d923eeef+HorizonAI2";
uint8_t uuid3[] = "dc45e9bd-e6d948b7-962cd820-d923eeef+HorizonAI3";
uint8_t uuid4[] = "dc45e9bd-e6d948b7-962cd820-d923eeef+HorizonAI4";
uint8_t uuid5[] = "dc45e9bd-e6d948b7-962cd820-d923eeef+HorizonAI5";

int allocate_ion_mem(ion_buffer_t *vb)
{
	int ret = 0;
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
							HB_MEM_USAGE_PRIV_HEAP_DMA;
	hb_mem_common_buf_t com_buf = {0, };

	if (!vb) {
		test_err(TAG, "buffer handle(%p).", vb);
		return -1;
	}

	ret = hb_mem_alloc_com_buf(vb->size, hbmem_flags, &com_buf);
	if (ret != 0) {
		test_err(TAG, "Failed to allocate ion memory.(%d)", ret);
		return -1;
	}

	vb->fd = com_buf.fd;
	vb->handle = 0;
	vb->phys_addr = com_buf.phys_addr;
	vb->virt_addr = (uint64_t)com_buf.virt_addr;

	return ret;
}

int release_ion_mem(ion_buffer_t *vb)
{
	int32_t ret;
	if (!vb) {
		test_err(TAG, "buffer handle(%p).", vb);
		return -1;
	}

	ret = hb_mem_free_buf(vb->fd);
	return ret;
}

int malloc_ion_mem(int32_t size, hb_mem_common_buf_t com_buf)
{
	int ret = 0;
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
							HB_MEM_USAGE_PRIV_HEAP_DMA;
	com_buf = {0, };
	ret = hb_mem_alloc_com_buf(size, hbmem_flags, &com_buf);
	if (ret != 0) {
		test_err(TAG, "Failed to allocate ion memory.(%d)", ret);
		return -1;
	}
	return 0;
}

int free_ion_mem(int32_t fd)
{
	int ret = hb_mem_free_buf(fd);
	return ret;
}

uint64_t osal_gettime(void)
{
	struct timespec tp;
	clock_gettime(CLOCK_MONOTONIC, &tp);
	return ((uint64_t)tp.tv_sec*1000 + tp.tv_nsec/1000000);
}


uint64_t osal_gettime_nsec(void)
{
	struct timespec tp;
	clock_gettime(CLOCK_MONOTONIC, &tp);
	return ((uint64_t)tp.tv_sec*1000000 + tp.tv_nsec/1000);
}

void on_encoder_media_codec_message(hb_ptr userdata, hb_s32 error) {
	AsyncMediaCtx* asyncCtx = (AsyncMediaCtx*)userdata;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	if (error) {
		asyncCtx->lastStream = 1;
		test_err(TAG, "ERROR happened!");
	}
}

int register_audio_aac_encoder(int* handle) {
    //register aac
    mc_audio_encode_param_t encoder;
    encoder.ff_type = MEDIA_CODEC_ID_AAC;
    snprintf(encoder.ff_codec_name, sizeof(encoder.ff_codec_name), "%s", "aacenc");
    // encoder.ff_codec_name = (char *)"aacenc";
    encoder.ff_audio_open_encoder = ff_audio_aac_open_encoder;
    encoder.ff_audio_encode_frame = ff_audio_aac_encode_frm;
    encoder.ff_audio_close_encoder = ff_audio_aac_close_encoder;
    int ret = hb_mm_mc_register_audio_encoder(handle, &encoder);
    if (ret < 0) {
        test_err(TAG, "hb_mm_mc_register_audio_encoder error!");
        return -1;
    }
    test_debug(TAG, "handle: %d", handle);
    return 0;
}

int unregister_audio_acc_encoder(int handle) {
	int ret;
	if (handle > 0) {
		ret = hb_mm_mc_unregister_audio_encoder(handle);
		if (ret < 0) {
			test_err(TAG, "unregister audio codec failed");
			return -1;
		}
		handle = 0;
	}
	else {
		test_err(TAG, "unregister audio codec failed, err handle: %d", handle);
		return -1;
	}
	return 0;
}

int get_system_time_ms(void) {
	uint64_t sys_us;
	struct timeval currtime;
	gettimeofday(&currtime, NULL);
	sys_us = currtime.tv_sec * 1000000 + currtime.tv_usec;
	return sys_us / 1000;
}

void set_message(MediaCodecTestContext* ctx) {
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	ASSERT_NE(context, nullptr);
	test_debug(TAG, "set message %d", ctx->message);
	if (ctx->message & ENC_CONFIG_RATE_CONTROL) {
		EXPECT_EQ(hb_mm_mc_set_rate_control_config(context, &context->video_enc_params.rc_params),
			(int32_t)0);
	}
	if (ctx->message & ENC_CONFIG_LONGTERM_REF) {
		EXPECT_EQ(hb_mm_mc_set_longterm_ref_mode(context, &ctx->ref_mode),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_INTRA_REFRESH) {
		EXPECT_EQ(hb_mm_mc_set_intra_refresh_config(context, &ctx->intra_refr),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_DEBLK_FILTER) {
		EXPECT_EQ(hb_mm_mc_set_deblk_filter_config(context, &ctx->deblk_filter),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_SAO) {
		EXPECT_EQ(hb_mm_mc_set_sao_config(context, &ctx->sao),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_ENTROPY) {
		EXPECT_EQ(hb_mm_mc_set_entropy_config(context, &ctx->entropy),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_VUI_TIMING) {
		EXPECT_EQ(hb_mm_mc_set_vui_timing_config(context, &ctx->vui_timing),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_SLICE) {
		EXPECT_EQ(hb_mm_mc_set_slice_config(context, &ctx->slice),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_SMART_BG) {
		EXPECT_EQ(hb_mm_mc_set_smart_bg_enc_config(context, &ctx->smart_bg),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_PRED_UNIT) {
		EXPECT_EQ(hb_mm_mc_set_pred_unit_config(context, &ctx->pred_unit),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_TRANSFORM) {
		EXPECT_EQ(hb_mm_mc_set_transform_config(context, &ctx->transform),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_ROI) {
		test_info(TAG, "hb_mm_mc_set_roi_config");
        ASSERT_EQ(hb_mm_mc_set_roi_config(context, &ctx->roi),
            (int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_MODE_DECISION) {
		EXPECT_EQ(hb_mm_mc_set_mode_decision_config(context, &ctx->mode_decision),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_VUI) {
		test_debug(TAG, "vui_params->h265_vui.video_full_range_flag = %d", ctx->vui.h265_vui.video_full_range_flag);
		EXPECT_EQ(hb_mm_mc_set_vui_config(context, &ctx->vui),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_INSERT_USERDATA) {
		int ret = 0;
		hb_u32 length = sizeof(uuid) / sizeof(uuid[0]);
		ret = hb_mm_mc_insert_user_data(context, uuid, length);
		test_debug(TAG, "insert user data 1 %d", ret);
		ASSERT_EQ(ret, (int32_t)0);
		length = sizeof(uuid2) / sizeof(uuid2[0]);
		ret = hb_mm_mc_insert_user_data(context, uuid2, length);
		test_debug(TAG, "insert user data 2 %d", ret);
		ASSERT_EQ(ret, (int32_t)0);
		length = sizeof(uuid3) / sizeof(uuid3[0]);
		ret = hb_mm_mc_insert_user_data(context, uuid3, length);
		test_debug(TAG, "insert user data 3 %d", ret);
		ASSERT_EQ(ret, (int32_t)0);
		length = sizeof(uuid4) / sizeof(uuid4[0]);
		ret = hb_mm_mc_insert_user_data(context, uuid4, length);
		test_debug(TAG, "insert user data 4 %d", ret);
		ASSERT_EQ(ret, (int32_t)0);
		length = sizeof(uuid5) / sizeof(uuid5[0]);
		ret = hb_mm_mc_insert_user_data(context, uuid5, length);
		test_debug(TAG, "insert user data 5 %d", ret);
		ASSERT_EQ(ret, (int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_ENABLE_IDR) {
		// disable idr frame first
		EXPECT_EQ(hb_mm_mc_enable_idr_frame(context, 0), (int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_REQUEST_IDR_HEADER) {
		EXPECT_EQ(hb_mm_mc_request_idr_header(context, ctx->force_headert),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_3DNR) {
		EXPECT_EQ(hb_mm_mc_set_3dnr_enc_config(context, &ctx->noise_reduction),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_ENABLE_EXP_HEADER) {
		ASSERT_EQ(hb_mm_mc_set_explicit_header_config(context, ctx->enable_explicit_header),
			(int32_t)0);
	}
	if (ctx->message & ENC_CONFIG_ENABLE_AVERAGE_QP) {
		ASSERT_EQ(hb_mm_mc_set_roi_avg_qp(context, ctx->averageQp),
			(int32_t)0);
	}
	if (ctx->message & ENC_CONFIG_SET_JPEG) {
		EXPECT_EQ(hb_mm_mc_set_jpeg_config(context, &ctx->jp_e_params), (int32_t)0);
	}
	if (ctx->message & ENC_CONFIG_MJPEG) {
		ASSERT_EQ(hb_mm_mc_set_mjpeg_config(context, &ctx->mjpeg_params),
			(int32_t)0);
	}
}

int compare_md5_value(int md5Size, char* md5value, char* outputFileName)
{
	int idx, ret = 0;
	uint8_t md5TargetVal[MD5_SIZE] = {0,};
	for (idx = 0; idx < md5Size*2; idx++) {
		uint8_t v;
		v = (md5value[idx] <= '9' ? md5value[idx] - '0' : md5value[idx] - 'a' + 10);
		if (idx & 1) {
			md5TargetVal[idx / 2] |= v;
		} else {
			md5TargetVal[idx / 2] = v << 4;
		}
	}
	uint8_t md5CurVal[MD5_SIZE] = {0,};
	unsigned char * srcDataVir;
	int srcLen, len;
	FILE *fr = fopen(outputFileName, "rb");

	if (fr == NULL) {
		test_err(TAG, "open(%s) fail", outputFileName);
		return 0;
	}
	fseek(fr, 0, SEEK_END);
	srcLen = ftell(fr);
	fseek(fr, 0, SEEK_SET);

	srcDataVir = (unsigned char *)malloc(srcLen);
	len = fread(srcDataVir, 1, srcLen, fr);
	if (len != srcLen) {
		test_debug(TAG, "fread failed");
	}
	fclose(fr);
	av_md5_sum(md5CurVal, srcDataVir, srcLen);

	for (idx = 0; idx < md5Size; idx++) {
		if (md5CurVal[idx] != md5TargetVal[idx]) {
			test_debug(TAG, "Mismatch md5 index=%d src=0x%x target=0x%x.",
				idx, md5CurVal[idx], md5TargetVal[idx]);
			break;
		}
	}
	if (idx == md5Size) {
		if (g_mc_need_dump == 0)
			unlink(outputFileName); // 删除文件
		ret = 1;
	} else {
		ret = 0;
		test_debug(TAG, "Target md5: ");
		for (idx = 0; idx < md5Size; idx++) {
			printf("%02x", md5TargetVal[idx]);
		}
		printf("\n");
		test_debug(TAG, "Current md5(src vir %p, len %d): ", srcDataVir, srcLen);
		for (idx = 0; idx < md5Size; idx++) {
			printf("%02x", md5CurVal[idx]);
		}
		printf("\n");
	}
	if (srcDataVir) {
		free(srcDataVir);
		srcDataVir = NULL;
	}
	return ret;
}