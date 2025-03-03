/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*  \file   media_codec_H265_j6.cpp
*  \brief  test codec api
*  \author jinkai.shen
*  \date   2023.09.20
*/
#include "common.h"
#include <gtest/gtest.h>

using namespace ::testing;


int build_dec_seq_header(uint8_t* pbHeader,
	const media_codec_id_t codStd, const AVStream* st, int* sizelength)
{
	AVCodecParameters* avc = st->codecpar;

	uint8_t* pbMetaData = avc->extradata;
	int nMetaData = avc->extradata_size;
	uint8_t* p = pbMetaData;
	uint8_t* a = p + 4 - ((long)p & 3);
	uint8_t* t = pbHeader;
	int         size;
	int         sps, pps, i, nal;

	size = 0;
	*sizelength = 4; // default size length(in bytes) = 4
	if (codStd == MEDIA_CODEC_ID_H264) {
		if (nMetaData > 1 && pbMetaData && pbMetaData[0] == 0x01) {
			// check mov/mo4 file format stream
			p += 4;
			*sizelength = (*p++ & 0x3) + 1;
			sps = (*p & 0x1f); // Number of sps
			p++;
			for (i = 0; i < sps; i++) {
				nal = (*p << 8) + *(p + 1) + 2;
				SET_BYTE(t, 0x00);
				SET_BYTE(t, 0x00);
				SET_BYTE(t, 0x00);
				SET_BYTE(t, 0x01);
				SET_BUFFER(t, p + 2, nal - 2);
				p += nal;
				size += (nal - 2 + 4); // 4 => length of start code to be inserted
			}

			pps = *(p++); // number of pps
			for (i = 0; i < pps; i++)
			{
				nal = (*p << 8) + *(p + 1) + 2;
				SET_BYTE(t, 0x00);
				SET_BYTE(t, 0x00);
				SET_BYTE(t, 0x00);
				SET_BYTE(t, 0x01);
				SET_BUFFER(t, p + 2, nal - 2);
				p += nal;
				size += (nal - 2 + 4); // 4 => length of start code to be inserted
			}
		}
		else if (nMetaData > 3) {
			size = -1;// return to meaning of invalid stream data;
			for (; p < a; p++) {
				if (p[0] == 0 && p[1] == 0 && p[2] == 1) {
					// find startcode
					size = avc->extradata_size;
					if (pbMetaData && 0x00 == pbMetaData[size - 1]) {
						size -= 1;
					}
					if (!pbHeader || !pbMetaData)
						return 0;
					SET_BUFFER(pbHeader, pbMetaData, size);
					break;
				}
			}
		}
	}
	else if (codStd == MEDIA_CODEC_ID_H265) {
		if (nMetaData > 1 && pbMetaData && pbMetaData[0] == 0x01) {
			static const int8_t nalu_header[4] = { 0, 0, 0, 1 };
			int numOfArrays = 0;
			uint16_t numNalus = 0;
			uint16_t nalUnitLength = 0;
			uint32_t offset = 0;

			p += 21;
			*sizelength = (*p++ & 0x3) + 1;
			numOfArrays = *p++;

			while (numOfArrays--) {
				p++;   // NAL type
				numNalus = (*p << 8) + *(p + 1);
				p += 2;
				for (i = 0;i < numNalus;i++)
				{
					nalUnitLength = (*p << 8) + *(p + 1);
					p += 2;
					//if(i == 0)
					{
						memcpy(pbHeader + offset, nalu_header, 4);
						offset += 4;
						memcpy(pbHeader + offset, p, nalUnitLength);
						offset += nalUnitLength;
					}
					p += nalUnitLength;
				}
			}

			size = offset;
		}
		else if (nMetaData > 3) {
			size = -1;// return to meaning of invalid stream data;

			for (; p < a; p++)
			{
				if (p[0] == 0 && p[1] == 0 && p[2] == 1) // find startcode
				{
					size = avc->extradata_size;
					if (!pbHeader || !pbMetaData)
						return 0;
					SET_BUFFER(pbHeader, pbMetaData, size);
					break;
				}
			}
		}
	}
	else {
		SET_BUFFER(pbHeader, pbMetaData, nMetaData);
		size = nMetaData;
	}

	return size;
}


void set_dynamic_message(MediaCodecTestContext* ctx) {
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t* context = ctx->context;
	ASSERT_NE(context, nullptr);

	test_debug(TAG, "set dynamic message %d", ctx->message);

	mc_video_longterm_ref_mode_t* ref_mode = &ctx->ref_mode;
	hb_mm_mc_get_longterm_ref_mode(context, ref_mode);
	ref_mode->use_longterm = TRUE;
	ref_mode->longterm_pic_using_period = 20;
	ref_mode->longterm_pic_period = 30;
	ctx->message = ENC_CONFIG_LONGTERM_REF;
	if (ctx->message & ENC_CONFIG_LONGTERM_REF) {
		ASSERT_EQ(hb_mm_mc_set_longterm_ref_mode(context, &ctx->ref_mode),
			(int32_t)0);
	}

	mc_rate_control_params_t* rc_params = &ctx->rc_params;
	rc_params->mode = context->video_enc_params.rc_params.mode;
	hb_mm_mc_get_rate_control_config(context, rc_params);
	switch (rc_params->mode) {
		case MC_AV_RC_MODE_H265CBR:
			rc_params->h265_cbr_params.bit_rate = 5000;
			rc_params->h265_cbr_params.intra_period = 60;
			break;
		case MC_AV_RC_MODE_H265VBR:
			rc_params->h265_vbr_params.intra_qp = 20;
			rc_params->h265_vbr_params.intra_period = 30;
			break;
		case MC_AV_RC_MODE_H265AVBR:
			rc_params->h265_avbr_params.intra_period = 15;
			rc_params->h265_avbr_params.intra_qp = 25;
			rc_params->h265_avbr_params.bit_rate = 2000;
			rc_params->h265_avbr_params.vbv_buffer_size = 3000;
			rc_params->h265_avbr_params.min_qp_I = 15;
			rc_params->h265_avbr_params.max_qp_I = 50;
			rc_params->h265_avbr_params.min_qp_P = 15;
			rc_params->h265_avbr_params.max_qp_P = 45;
			rc_params->h265_avbr_params.min_qp_B = 15;
			rc_params->h265_avbr_params.max_qp_B = 48;
			rc_params->h265_avbr_params.hvs_qp_enable = 0;
			rc_params->h265_avbr_params.hvs_qp_scale = 2;
			rc_params->h265_avbr_params.max_delta_qp = 5;
			rc_params->h265_avbr_params.qp_map_enable = 0;
			break;
		case MC_AV_RC_MODE_H265FIXQP:
			rc_params->h265_fixqp_params.force_qp_I = 23;
			rc_params->h265_fixqp_params.force_qp_P = 23;
			rc_params->h265_fixqp_params.force_qp_B = 23;
			rc_params->h265_fixqp_params.intra_period = 23;
			break;
		case MC_AV_RC_MODE_H265QPMAP:
			break;
		default:
			test_err(TAG, "g_mc_mode:%s is err, need to be [5,9]", g_mc_mode);
			break;
	}
	ctx->message = ENC_CONFIG_RATE_CONTROL;
	if (ctx->message & ENC_CONFIG_RATE_CONTROL) {
		ASSERT_EQ(hb_mm_mc_set_rate_control_config(context, &ctx->rc_params),
			(int32_t)0);
	}

	mc_video_deblk_filter_params_t* deblk_filter = &ctx->deblk_filter;
	hb_mm_mc_get_deblk_filter_config(context, deblk_filter);
	deblk_filter->h265_deblk.slice_deblocking_filter_disabled_flag = 1;
	deblk_filter->h265_deblk.slice_beta_offset_div2 = 6;
	deblk_filter->h265_deblk.slice_tc_offset_div2 = 6;
	deblk_filter->h265_deblk.slice_loop_filter_across_slices_enabled_flag = 1;

	ctx->message = ENC_CONFIG_DEBLK_FILTER;
	if (ctx->message & ENC_CONFIG_DEBLK_FILTER) {
		ASSERT_EQ(hb_mm_mc_set_deblk_filter_config(context, &ctx->deblk_filter),
			(int32_t)0);
	}

	/* ctx->message = ENC_CONFIG_REQUEST_IDR_HEADER;
	if (ctx->message & ENC_CONFIG_REQUEST_IDR_HEADER) {
		ASSERT_EQ(hb_mm_mc_request_idr_header(context, ctx->force_headert),
			(int32_t)0);
	} */

	//ctx->message = ENC_CONFIG_ENABLE_IDR;
	if (ctx->message & ENC_CONFIG_ENABLE_IDR) {
		ASSERT_EQ(hb_mm_mc_enable_idr_frame(context, ctx->enable_idr_num),
			(int32_t)0);
	}

	ctx->skip_pic_num = 16;
	ctx->message = ENC_CONFIG_SKIP_PIC;

	mc_video_slice_params_t* slice = &ctx->slice;
	hb_mm_mc_get_slice_config(context, slice);
	slice->h265_slice.h265_dependent_slice_mode = 0;
	slice->h265_slice.h265_dependent_slice_arg = 80;
	slice->h265_slice.h265_independent_slice_mode = 1;
	slice->h265_slice.h265_independent_slice_arg = 100;

	ctx->message = ENC_CONFIG_SLICE;
	if (ctx->message & ENC_CONFIG_SLICE) {
		ASSERT_EQ(hb_mm_mc_set_slice_config(context, &ctx->slice),
			(int32_t)0);
	}

/* 	if (context->codec_id == MEDIA_CODEC_ID_H265) {
		mc_video_3dnr_enc_params_t* noise_rd = &ctx->noise_reduction;
		hb_mm_mc_get_3dnr_enc_config(context, noise_rd);
		ctx->message = ENC_CONFIG_3DNR;
		if (ctx->message & ENC_CONFIG_3DNR) {
			ASSERT_EQ(hb_mm_mc_set_3dnr_enc_config(context, &ctx->noise_reduction),
				(int32_t)0);
		}
	} */
	mc_video_smart_bg_enc_params_t* smart_bg = &ctx->smart_bg;
	hb_mm_mc_get_smart_bg_enc_config(context, smart_bg);
	smart_bg->bg_detect_enable = 0;
	smart_bg->bg_threshold_diff = 8;
	smart_bg->bg_threshold_mean_diff = 1;
	smart_bg->bg_lambda_qp = 32;
	smart_bg->bg_delta_qp = 3;
	smart_bg->s2fme_disable = 0;
	ctx->message = ENC_CONFIG_SMART_BG;
	if (ctx->message & ENC_CONFIG_SMART_BG) {
		ASSERT_EQ(hb_mm_mc_set_smart_bg_enc_config(context, &ctx->smart_bg),
			(int32_t)0);
	}

	mc_video_pred_unit_params_t* pred_unit = &ctx->pred_unit;
	hb_mm_mc_get_pred_unit_config(context, pred_unit);
	pred_unit->h265_pred_unit.intra_nxn_enable = 1;
	pred_unit->h265_pred_unit.constrained_intra_pred_flag = 1;
	pred_unit->h265_pred_unit.strong_intra_smoothing_enabled_flag = 0;
	pred_unit->h265_pred_unit.max_num_merge = 2;

	ctx->message = ENC_CONFIG_PRED_UNIT;
	if (ctx->message & ENC_CONFIG_PRED_UNIT) {
		ASSERT_EQ(hb_mm_mc_set_pred_unit_config(context, &ctx->pred_unit),
			(int32_t)0);
	}

	mc_video_transform_params_t* transform = &ctx->transform;
	hb_mm_mc_get_transform_config(context, transform);
	// transform->h265_transform.chroma_cb_qp_offset = 6;
	transform->h265_transform.chroma_cr_qp_offset = 0;
	transform->h265_transform.user_scaling_list_enable = 0;

	ctx->message = ENC_CONFIG_TRANSFORM;
	if (ctx->message & ENC_CONFIG_TRANSFORM) {
		ASSERT_EQ(hb_mm_mc_set_transform_config(context, &ctx->transform),
			(int32_t)0);
	}
	
#ifdef J5
	mc_video_roi_params_ex_t* roi = &ctx->roi;
	hb_mm_mc_get_roi_config_ex(context, 0, roi);
	roi->roi_enable = 0;
	roi->roi_mode = 0;
	ctx->message = ENC_CONFIG_ROI;
	if (ctx->message & ENC_CONFIG_ROI) {
		ASSERT_EQ(hb_mm_mc_set_roi_config_ex(context, &ctx->roi),
			(int32_t)0);
	}
#endif

	if (context->codec_id == MEDIA_CODEC_ID_H265) {
		mc_video_mode_decision_params_t* mode_decision = &ctx->mode_decision;
		hb_mm_mc_get_mode_decision_config(context, mode_decision);
		mode_decision->mode_decision_enable = FALSE;
		mode_decision->pu04_delta_rate = 76;
		mode_decision->pu08_delta_rate = 80;
		mode_decision->pu16_delta_rate = 86;
		mode_decision->pu32_delta_rate = 87;
		mode_decision->pu04_intra_planar_delta_rate = 0;
		mode_decision->pu04_intra_dc_delta_rate = 0;
		mode_decision->pu04_intra_angle_delta_rate = 0;
		mode_decision->pu08_intra_planar_delta_rate = 0;
		mode_decision->pu08_intra_dc_delta_rate = 0;
		mode_decision->pu08_intra_angle_delta_rate = 0;
		mode_decision->pu16_intra_planar_delta_rate = 0;
		mode_decision->pu16_intra_dc_delta_rate = 0;
		mode_decision->pu16_intra_angle_delta_rate = 0;
		mode_decision->pu32_intra_planar_delta_rate = 0;
		mode_decision->pu32_intra_dc_delta_rate = 0;
		mode_decision->pu32_intra_angle_delta_rate = 0;
		mode_decision->cu08_intra_delta_rate = 0;
		mode_decision->cu08_inter_delta_rate = 0;
		mode_decision->cu08_merge_delta_rate = 0;
		mode_decision->cu16_intra_delta_rate = 0;
		mode_decision->cu16_inter_delta_rate = 0;
		mode_decision->cu16_merge_delta_rate = 0;
		mode_decision->cu32_intra_delta_rate = 0;
		mode_decision->cu32_inter_delta_rate = 0;
		mode_decision->cu32_merge_delta_rate = 0;
		ctx->message = ENC_CONFIG_MODE_DECISION;
		if (ctx->message & ENC_CONFIG_MODE_DECISION) {
			ASSERT_EQ(hb_mm_mc_set_mode_decision_config(context, &ctx->mode_decision),
				(int32_t)0);
		}
	}
}

void on_vlc_buffer_message(hb_ptr userdata, hb_s32* vlc_buf) {
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)userdata;
	ASSERT_NE(vlc_buf, nullptr);
	ASSERT_NE(ctx, nullptr);
	ASSERT_GE(ctx->vlc_buf_size, 0);
	test_debug(TAG, "VLC Buffer size = %d; Reset to %d.", __FUNCTION__,
			*vlc_buf, ctx->vlc_buf_size);
	*vlc_buf = ctx->vlc_buf_size;
}

void on_decocder_media_codec_message(hb_ptr userdata, hb_s32 error) {
	AsyncMediaCtx* asyncCtx = (AsyncMediaCtx*)userdata;
	EXPECT_NE(asyncCtx, nullptr);
	EXPECT_NE(asyncCtx->ctx, nullptr);
	EXPECT_NE(asyncCtx->outFile, nullptr);
	if (error) {
		asyncCtx->lastStream = 1;
		test_err(TAG, "ERROR happened!");
	}
}