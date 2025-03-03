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

void check_video_stream_buffer_info(media_codec_buffer_t* outputBuffer, media_codec_output_buffer_info_t* info, bool codec_flag) {
	test_verbose(TAG, "outputBuffer.type = %d", outputBuffer->type);
	test_verbose(TAG, "outputBuffer.vstream_buf.size = %d", outputBuffer->vstream_buf.size);
	test_verbose(TAG, "outputBuffer.vstream_buf.pts = %lu", outputBuffer->vstream_buf.pts);
	test_verbose(TAG, "outputBuffer.vstream_buf.src_idx = %d", outputBuffer->vstream_buf.src_idx);
	test_verbose(TAG, "outputBuffer.vstream_buf.fd = %d", outputBuffer->vstream_buf.fd);
	test_verbose(TAG, "outputBuffer.vstream_buf.stream_end = %d", outputBuffer->vstream_buf.stream_end);
	if (codec_flag == TRUE) {
		test_verbose(TAG, "video_stream_info.frame_index = %d", info->video_stream_info.frame_index);
		test_verbose(TAG, "video_stream_info.nalu_type = %d", info->video_stream_info.nalu_type);
		test_verbose(TAG, "video_stream_info.slice_num = %d", info->video_stream_info.slice_num);
		test_verbose(TAG, "video_stream_info.dependent_slice_num = %d", info->video_stream_info.dependent_slice_num);
		test_verbose(TAG, "video_stream_info.independent_slice_num = %d", info->video_stream_info.independent_slice_num);
		test_verbose(TAG, "video_stream_info.pic_skipped = %d", info->video_stream_info.pic_skipped);
		test_verbose(TAG, "video_stream_info.intra_block_num = %d", info->video_stream_info.intra_block_num);
		test_verbose(TAG, "video_stream_info.skip_block_num = %d", info->video_stream_info.skip_block_num);
		test_verbose(TAG, "video_stream_info.avg_mb_qp = %d", info->video_stream_info.avg_mb_qp);
		test_verbose(TAG, "video_stream_info.enc_pic_byte = %d", info->video_stream_info.enc_pic_byte);
		test_verbose(TAG, "video_stream_info.enc_gop_pic_idx = %d", info->video_stream_info.enc_gop_pic_idx);
		test_verbose(TAG, "video_stream_info.enc_pic_poc = %d", info->video_stream_info.enc_pic_poc);
		test_verbose(TAG, "video_stream_info.enc_src_idx = %d", info->video_stream_info.enc_src_idx);
		test_verbose(TAG, "video_stream_info.enc_pic_cnt = %d", info->video_stream_info.enc_pic_cnt);
		test_verbose(TAG, "video_stream_info.enc_error_reason = %d", info->video_stream_info.enc_error_reason);
		test_verbose(TAG, "video_stream_info.enc_warn_info = %d", info->video_stream_info.enc_warn_info);
		test_verbose(TAG, "video_stream_info.frame_cycle = %d", info->video_stream_info.frame_cycle);
	} else {
		test_verbose(TAG, "jpeg_stream_info.frame_cycle = %d", info->jpeg_stream_info.frame_cycle);
		test_verbose(TAG, "jpeg_stream_info.frame_start_addr = %x", info->jpeg_stream_info.frame_start_addr);
		test_verbose(TAG, "jpeg_stream_info.frame_size = %d", info->jpeg_stream_info.frame_size);
	}
}

void check_video_frame_buffer_info(media_codec_buffer_t* outputBuffer, media_codec_output_buffer_info_t* info, bool codec_flag) {
	test_verbose(TAG, "outputBuffer.type = %d", outputBuffer->type);
	test_verbose(TAG, "outputBuffer.vframe_buf.size = %d", outputBuffer->vframe_buf.size);
	test_verbose(TAG, "outputBuffer.vframe_buf.width = %d", outputBuffer->vframe_buf.width);
	test_verbose(TAG, "outputBuffer.vframe_buf.height = %d", outputBuffer->vframe_buf.height);
	test_verbose(TAG, "outputBuffer.vframe_buf.pix_fmt = %d", outputBuffer->vframe_buf.pix_fmt);
	test_verbose(TAG, "outputBuffer.vframe_buf.stride = %d", outputBuffer->vframe_buf.stride);
	test_verbose(TAG, "outputBuffer.vframe_buf.vstride = %d", outputBuffer->vframe_buf.vstride);
	test_verbose(TAG, "outputBuffer.vframe_buf.pts = %lu", outputBuffer->vframe_buf.pts);
	test_verbose(TAG, "outputBuffer.vframe_buf.src_idx = %d", outputBuffer->vframe_buf.src_idx);
	test_verbose(TAG, "outputBuffer.vframe_buf.fd[0] = %d", outputBuffer->vframe_buf.fd[0]);
	test_verbose(TAG, "outputBuffer.vframe_buf.fd[1] = %d", outputBuffer->vframe_buf.fd[1]);
	test_verbose(TAG, "outputBuffer.vframe_buf.fd[2] = %d", outputBuffer->vframe_buf.fd[2]);
	test_verbose(TAG, "outputBuffer.vframe_buf.frame_end = %d", outputBuffer->vframe_buf.frame_end);
	if (codec_flag == TRUE) {
		test_verbose(TAG, "video_frame_info.decode_result = %d", info->video_frame_info.decode_result);
		test_verbose(TAG, "video_frame_info.frame_display_index = %d", info->video_frame_info.frame_display_index);
		test_verbose(TAG, "video_frame_info.frame_decoded_index = %d", info->video_frame_info.frame_decoded_index);
		test_verbose(TAG, "video_frame_info.nalu_type = %d", info->video_frame_info.nalu_type);
		test_verbose(TAG, "video_frame_info.err_mb_in_frame_decoded = %d", info->video_frame_info.err_mb_in_frame_decoded);
		test_verbose(TAG, "video_frame_info.total_mb_in_frame_decoded = %d", info->video_frame_info.total_mb_in_frame_decoded);
		test_verbose(TAG, "video_frame_info.err_mb_in_frame_display = %d", info->video_frame_info.err_mb_in_frame_display);
		test_verbose(TAG, "video_frame_info.total_mb_in_frame_display = %d", info->video_frame_info.total_mb_in_frame_display);
		test_verbose(TAG, "video_frame_info.display_rect.x_pos = %d", info->video_frame_info.display_rect.x_pos);
		test_verbose(TAG, "video_frame_info.display_rect.y_pos = %d", info->video_frame_info.display_rect.y_pos);
		test_verbose(TAG, "video_frame_info.display_rect.width = %d", info->video_frame_info.display_rect.width);
		test_verbose(TAG, "video_frame_info.display_rect.height = %d", info->video_frame_info.display_rect.height);
		test_verbose(TAG, "video_frame_info.display_width = %d", info->video_frame_info.display_width);
		test_verbose(TAG, "video_frame_info.display_height = %d", info->video_frame_info.display_height);
		test_verbose(TAG, "video_frame_info.decoded_rect.x_pos = %d", info->video_frame_info.decoded_rect.x_pos);
		test_verbose(TAG, "video_frame_info.decoded_rect.y_pos = %d", info->video_frame_info.decoded_rect.y_pos);
		test_verbose(TAG, "video_frame_info.decoded_rect.width = %d", info->video_frame_info.decoded_rect.width);
		test_verbose(TAG, "video_frame_info.decoded_rect.height = %d", info->video_frame_info.decoded_rect.height);
		test_verbose(TAG, "video_frame_info.aspect_rate_info = %d", info->video_frame_info.aspect_rate_info);
		test_verbose(TAG, "video_frame_info.frame_rate_numerator = %d", info->video_frame_info.frame_rate_numerator);
		test_verbose(TAG, "video_frame_info.frame_rate_denominator = %d", info->video_frame_info.frame_rate_denominator);
		test_verbose(TAG, "video_frame_info.display_poc = %d", info->video_frame_info.display_poc);
		test_verbose(TAG, "video_frame_info.decoded_poc = %d", info->video_frame_info.decoded_poc);
		test_verbose(TAG, "video_frame_info.error_reason = %d", info->video_frame_info.error_reason);
		test_verbose(TAG, "video_frame_info.warn_info = %d", info->video_frame_info.warn_info);
		test_verbose(TAG, "video_frame_info.sequence_no = %d", info->video_frame_info.sequence_no);
		test_verbose(TAG, "video_frame_info.temporal_id = %d", info->video_frame_info.temporal_id);
		test_verbose(TAG, "video_frame_info.output_flag = %d", info->video_frame_info.output_flag);
		test_verbose(TAG, "video_frame_info.ctu_size = %d", info->video_frame_info.ctu_size);
	}
    else {
		test_verbose(TAG, "jpeg_frame_info.decode_result = %d", info->jpeg_frame_info.decode_result);
		test_verbose(TAG, "jpeg_frame_info.frame_display_index = %d", info->jpeg_frame_info.frame_display_index);
		test_verbose(TAG, "jpeg_frame_info.err_rst_idx = %d", info->jpeg_frame_info.err_rst_idx);
		test_verbose(TAG, "jpeg_frame_info.err_pos_x = %d", info->jpeg_frame_info.err_pos_x);
		test_verbose(TAG, "jpeg_frame_info.err_pos_y = %d", info->jpeg_frame_info.err_pos_y);
		test_verbose(TAG, "jpeg_frame_info.display_width = %d", info->jpeg_frame_info.display_width);
		test_verbose(TAG, "jpeg_frame_info.display_height = %d", info->jpeg_frame_info.display_height);
		test_verbose(TAG, "jpeg_frame_info.extended_sequential = %d", info->jpeg_frame_info.extended_sequential);
		test_verbose(TAG, "jpeg_frame_info.stream_start_addr = %x", info->jpeg_frame_info.stream_start_addr);
		test_verbose(TAG, "jpeg_frame_info.stream_size = %d", info->jpeg_frame_info.stream_size);
	}
}

void printf_def_cfg(int codec_id, void* arg, int num) {
	if (num == 0) {
		mc_video_codec_enc_params_t* params = (mc_video_codec_enc_params_t*)arg;
		if (params->rc_params.mode == 0) {
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.bit_rate: %d !!!", params->rc_params.h264_cbr_params.bit_rate);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.vbv_buffer_size: %d !!!", params->rc_params.h264_cbr_params.vbv_buffer_size);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.frame_rate: %d !!!", params->rc_params.h264_cbr_params.frame_rate);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.intra_qp: %d !!!", params->rc_params.h264_cbr_params.intra_qp);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.initial_rc_qp: %d !!!", params->rc_params.h264_cbr_params.initial_rc_qp);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.min_qp_P: %d !!!", params->rc_params.h264_cbr_params.min_qp_I);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.max_qp_I: %d !!!", params->rc_params.h264_cbr_params.max_qp_I);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.min_qp_P: %d !!!", params->rc_params.h264_cbr_params.min_qp_P);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.max_qp_P: %d !!!", params->rc_params.h264_cbr_params.max_qp_P);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.min_qp_B: %d !!!", params->rc_params.h264_cbr_params.min_qp_B);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.max_qp_B: %d !!!", params->rc_params.h264_cbr_params.max_qp_B);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.hvs_qp_enable: %d !!!", params->rc_params.h264_cbr_params.hvs_qp_enable);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.hvs_qp_scale: %d !!!", params->rc_params.h264_cbr_params.hvs_qp_scale);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.max_delta_qp: %d !!!", params->rc_params.h264_cbr_params.max_delta_qp);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.mb_level_rc_enalbe: %d !!!", params->rc_params.h264_cbr_params.mb_level_rc_enalbe);
			test_verbose(TAG, "****** params.rc_params.h264_cbr_params.intra_period: %d !!!", params->rc_params.h264_cbr_params.intra_period);
		}
		else if (params->rc_params.mode == 1) {
			test_verbose(TAG, "****** params.rc_params.h264_vbr_params.frame_rate: %d !!!", params->rc_params.h264_vbr_params.frame_rate);
			test_verbose(TAG, "****** params.rc_params.h264_vbr_params.intra_qp: %d !!!", params->rc_params.h264_vbr_params.intra_qp);
			test_verbose(TAG, "****** params.rc_params.h264_vbr_params.intra_period: %d !!!", params->rc_params.h264_vbr_params.intra_period);
		}
		else if (params->rc_params.mode == 2) {
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.bit_rate: %d !!!", params->rc_params.h264_avbr_params.bit_rate);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.vbv_buffer_size: %d !!!", params->rc_params.h264_avbr_params.vbv_buffer_size);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.frame_rate: %d !!!", params->rc_params.h264_avbr_params.frame_rate);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.intra_qp: %d !!!", params->rc_params.h264_avbr_params.intra_qp);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.initial_rc_qp: %d !!!", params->rc_params.h264_avbr_params.initial_rc_qp);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.min_qp_P: %d !!!", params->rc_params.h264_avbr_params.min_qp_I);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.max_qp_I: %d !!!", params->rc_params.h264_avbr_params.max_qp_I);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.min_qp_P: %d !!!", params->rc_params.h264_avbr_params.min_qp_P);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.max_qp_P: %d !!!", params->rc_params.h264_avbr_params.max_qp_P);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.min_qp_B: %d !!!", params->rc_params.h264_avbr_params.min_qp_B);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.max_qp_B: %d !!!", params->rc_params.h264_avbr_params.max_qp_B);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.hvs_qp_enable: %d !!!", params->rc_params.h264_avbr_params.hvs_qp_enable);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.hvs_qp_scale: %d !!!", params->rc_params.h264_avbr_params.hvs_qp_scale);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.max_delta_qp: %d !!!", params->rc_params.h264_avbr_params.max_delta_qp);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.mb_level_rc_enalbe: %d !!!", params->rc_params.h264_avbr_params.mb_level_rc_enalbe);
			test_verbose(TAG, "****** params.rc_params.h264_avbr_params.intra_period: %d !!!", params->rc_params.h264_avbr_params.intra_period);
		}
		else if (params->rc_params.mode == 3) {
			test_verbose(TAG, "****** params.rc_params.h264_fixqp_params.frame_rate: %d !!!", params->rc_params.h264_fixqp_params.frame_rate);
			test_verbose(TAG, "****** params.rc_params.h264_fixqp_params.intra_period: %d !!!", params->rc_params.h264_fixqp_params.intra_period);
		}
		else if (params->rc_params.mode == 4) {
			test_verbose(TAG, "****** params.rc_params.h264_qpmap_params.frame_rate: %d !!!", params->rc_params.h264_qpmap_params.frame_rate);
			test_verbose(TAG, "****** params.rc_params.h264_qpmap_params.intra_period: %d !!!", params->rc_params.h264_qpmap_params.intra_period);
		}
        else if (params->rc_params.mode == 5) {
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.bit_rate: %d !!!", params->rc_params.h265_cbr_params.bit_rate);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.vbv_buffer_size: %d !!!", params->rc_params.h265_cbr_params.vbv_buffer_size);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.frame_rate: %d !!!", params->rc_params.h265_cbr_params.frame_rate);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.intra_qp: %d !!!", params->rc_params.h265_cbr_params.intra_qp);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.initial_rc_qp: %d !!!", params->rc_params.h265_cbr_params.initial_rc_qp);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.min_qp_P: %d !!!", params->rc_params.h265_cbr_params.min_qp_I);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.max_qp_I: %d !!!", params->rc_params.h265_cbr_params.max_qp_I);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.min_qp_P: %d !!!", params->rc_params.h265_cbr_params.min_qp_P);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.max_qp_P: %d !!!", params->rc_params.h265_cbr_params.max_qp_P);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.min_qp_B: %d !!!", params->rc_params.h265_cbr_params.min_qp_B);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.max_qp_B: %d !!!", params->rc_params.h265_cbr_params.max_qp_B);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.hvs_qp_enable: %d !!!", params->rc_params.h265_cbr_params.hvs_qp_enable);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.hvs_qp_scale: %d !!!", params->rc_params.h265_cbr_params.hvs_qp_scale);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.max_delta_qp: %d !!!", params->rc_params.h265_cbr_params.max_delta_qp);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.ctu_level_rc_enalbe: %d !!!", params->rc_params.h265_cbr_params.ctu_level_rc_enalbe);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.mb_level_rc_enalbe: %d !!!", params->rc_params.h265_cbr_params.ctu_level_rc_enalbe);
			test_verbose(TAG, "****** params.rc_params.h265_cbr_params.intra_period: %d !!!", params->rc_params.h265_cbr_params.intra_period);
		}
		else if (params->rc_params.mode == 6) {
			test_verbose(TAG, "****** params.rc_params.h265_vbr_params.frame_rate: %d !!!", params->rc_params.h265_vbr_params.frame_rate);
			test_verbose(TAG, "****** params.rc_params.h265_vbr_params.intra_qp: %d !!!", params->rc_params.h265_vbr_params.intra_qp);
			test_verbose(TAG, "****** params.rc_params.h265_vbr_params.intra_period: %d !!!", params->rc_params.h265_vbr_params.intra_period);

		}
		else if (params->rc_params.mode == 7) {
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.bit_rate: %d !!!", params->rc_params.h265_avbr_params.bit_rate);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.vbv_buffer_size: %d !!!", params->rc_params.h265_avbr_params.vbv_buffer_size);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.frame_rate: %d !!!", params->rc_params.h265_avbr_params.frame_rate);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.intra_qp: %d !!!", params->rc_params.h265_avbr_params.intra_qp);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.initial_rc_qp: %d !!!", params->rc_params.h265_avbr_params.initial_rc_qp);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.min_qp_P: %d !!!", params->rc_params.h265_avbr_params.min_qp_I);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.max_qp_I: %d !!!", params->rc_params.h265_avbr_params.max_qp_I);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.min_qp_P: %d !!!", params->rc_params.h265_avbr_params.min_qp_P);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.max_qp_P: %d !!!", params->rc_params.h265_avbr_params.max_qp_P);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.min_qp_B: %d !!!", params->rc_params.h265_avbr_params.min_qp_B);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.max_qp_B: %d !!!", params->rc_params.h265_avbr_params.max_qp_B);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.hvs_qp_enable: %d !!!", params->rc_params.h265_avbr_params.hvs_qp_enable);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.hvs_qp_scale: %d !!!", params->rc_params.h265_avbr_params.hvs_qp_scale);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.max_delta_qp: %d !!!", params->rc_params.h265_avbr_params.max_delta_qp);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.ctu_level_rc_enalbe: %d !!!", params->rc_params.h265_avbr_params.ctu_level_rc_enalbe);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.mb_level_rc_enalbe: %d !!!", params->rc_params.h265_avbr_params.ctu_level_rc_enalbe);
			test_verbose(TAG, "****** params.rc_params.h265_avbr_params.intra_period: %d !!!", params->rc_params.h265_avbr_params.intra_period);
		}
		else if (params->rc_params.mode == 8) {
			test_verbose(TAG, "****** params.rc_params.h265_fixqp_params.frame_rate: %d !!!", params->rc_params.h265_fixqp_params.frame_rate);
			test_verbose(TAG, "****** params.rc_params.h265_fixqp_params.intra_period: %d !!!", params->rc_params.h265_fixqp_params.intra_period);
		}
		else {
			test_verbose(TAG, "****** params.rc_params.h265_qpmap_params.frame_rate: %d !!!", params->rc_params.h265_qpmap_params.frame_rate);
			test_verbose(TAG, "****** params.rc_params.h265_qpmap_params.intra_period: %d !!!", params->rc_params.h265_qpmap_params.intra_period);
		}
	}
	else if (num == 1) {
		mc_video_longterm_ref_mode_t* ref_mode = (mc_video_longterm_ref_mode_t*)arg;
		test_verbose(TAG, "****** ref_mode.use_longterm: %d !!!", ref_mode->use_longterm);
		test_verbose(TAG, "****** ref_mode.longterm_pic_period: %d !!!", ref_mode->longterm_pic_period);
		test_verbose(TAG, "****** ref_mode.longterm_pic_using_period: %d !!!", ref_mode->longterm_pic_using_period);
	}
	else if (num == 2) {
		mc_video_roi_params_ex_t* roi = (mc_video_roi_params_ex_t*)arg;
		test_verbose(TAG, "****** roi.roi_enable: %d !!!", roi->roi_enable);
		// test_verbose(TAG, "****** roi.roi_map_array_count: %d !!!", roi->roi_map_array_count);
		// for(int i=0; i<roi->roi_map_array_count; i++){
			// test_verbose(TAG, "****** roi->roi_map_array[%d]: %d !!!", i, roi->roi_map_array[i]);
		// }
	}
	else if (num == 3) {
		mc_video_pred_unit_params_t* pred_unit = (mc_video_pred_unit_params_t*)arg;
		if (codec_id == 1) {
			test_verbose(TAG, "****** pred_unit.h265_pred_unit.intra_nxn_enable: %d !!!", pred_unit->h265_pred_unit.intra_nxn_enable);
			test_verbose(TAG, "****** pred_unit.h265_pred_unit.constrained_intra_pred_flag: %d !!!", pred_unit->h265_pred_unit.constrained_intra_pred_flag);
			test_verbose(TAG, "****** pred_unit.h265_pred_unit.strong_intra_smoothing_enabled_flag: %d !!!", pred_unit->h265_pred_unit.strong_intra_smoothing_enabled_flag);
			test_verbose(TAG, "****** pred_unit.h265_pred_unit.max_num_merge: %d !!!", pred_unit->h265_pred_unit.max_num_merge);
		}
        else {
            test_verbose(TAG, "****** pred_unit.h264_intra_pred.constrained_intra_pred_flag: %d !!!", pred_unit->h264_intra_pred.constrained_intra_pred_flag);
        }
	}
	else if (num == 4) {
		mc_video_transform_params_t* transform_params = (mc_video_transform_params_t*)arg;
        if (codec_id == 1) {
            test_verbose(TAG, "****** transform_params->h265_transform.chroma_cb_qp_offset: %d !!!", transform_params->h265_transform.chroma_cb_qp_offset);
            test_verbose(TAG, "****** transform_params->h265_transform.chroma_cr_qp_offset: %d !!!", transform_params->h265_transform.chroma_cr_qp_offset);
            test_verbose(TAG, "****** transform_params->h265_transform.user_scaling_list_enable: %d !!!", transform_params->h265_transform.user_scaling_list_enable);
        }
        else {
            test_verbose(TAG, "****** transform_params->h264_transform.chroma_cb_qp_offset: %d !!!", transform_params->h264_transform.chroma_cb_qp_offset);
            test_verbose(TAG, "****** transform_params->h264_transform.chroma_cr_qp_offset: %d !!!", transform_params->h264_transform.chroma_cr_qp_offset);
            test_verbose(TAG, "****** transform_params->h264_transform.user_scaling_list_enable: %d !!!", transform_params->h264_transform.user_scaling_list_enable);
            test_verbose(TAG, "****** transform_params->h264_transform.transform_8x8_enable: %d !!!", transform_params->h264_transform.transform_8x8_enable);
        }
		
	}
	else if (num == 5) {
		mc_video_deblk_filter_params_t* deblk_filter = (mc_video_deblk_filter_params_t*)arg;
        if (codec_id == 1) {
            test_verbose(TAG, "****** deblk_filter->h265_deblk.slice_deblocking_filter_disabled_flag: %d !!!", deblk_filter->h265_deblk.slice_deblocking_filter_disabled_flag);
            test_verbose(TAG, "****** deblk_filter->h265_deblk.slice_tc_offset_div2: %d !!!", deblk_filter->h265_deblk.slice_tc_offset_div2);
            test_verbose(TAG, "****** deblk_filter->h265_deblk.slice_beta_offset_div2: %d !!!", deblk_filter->h265_deblk.slice_beta_offset_div2);
            test_verbose(TAG, "****** deblk_filter->h265_deblk.slice_loop_filter_across_slices_enabled_flag: %d !!!", deblk_filter->h265_deblk.slice_loop_filter_across_slices_enabled_flag);
        }
        else {
            test_verbose(TAG, "****** deblk_filter->h264_deblk.disable_deblocking_filter_idc: %d !!!", deblk_filter->h264_deblk.disable_deblocking_filter_idc);
            test_verbose(TAG, "****** deblk_filter->h264_deblk.slice_alpha_c0_offset_div2: %d !!!", deblk_filter->h264_deblk.slice_alpha_c0_offset_div2);
            test_verbose(TAG, "****** deblk_filter->h264_deblk.slice_beta_offset_div2: %d !!!", deblk_filter->h264_deblk.slice_beta_offset_div2);
        }
	}
	else if (num == 6) {
		mc_video_smart_bg_enc_params_t* smart_bg = (mc_video_smart_bg_enc_params_t*)arg;
		test_verbose(TAG, "****** smart_bg->bg_detect_enable: %d !!!", smart_bg->bg_detect_enable);
		test_verbose(TAG, "****** smart_bg->bg_threshold_diff: %d !!!", smart_bg->bg_threshold_diff);
		test_verbose(TAG, "****** smart_bg->bg_threshold_mean_diff: %d !!!", smart_bg->bg_threshold_mean_diff);
		test_verbose(TAG, "****** smart_bg->bg_lambda_qp: %d !!!", smart_bg->bg_lambda_qp);
		test_verbose(TAG, "****** smart_bg->bg_delta_qp: %d !!!", smart_bg->bg_delta_qp);
		test_verbose(TAG, "****** smart_bg->s2fme_disable: %d !!!", smart_bg->s2fme_disable);
	}
	else if (num == 8) {
		media_codec_context_t* context = (media_codec_context_t*)arg;
		test_verbose(TAG, "****** context.video_enc_params.frame_cropping_flag: %d !!!", context->video_enc_params.frame_cropping_flag);
		test_verbose(TAG, "****** context.video_enc_params.crop_rect.x_pos: %d !!!", context->video_enc_params.crop_rect.x_pos);
		test_verbose(TAG, "****** context.video_enc_params.crop_rect.y_pos: %d !!!", context->video_enc_params.crop_rect.y_pos);
		test_verbose(TAG, "****** context.video_enc_params.crop_rect.width: %d !!!", context->video_enc_params.crop_rect.width);
		test_verbose(TAG, "****** context.video_enc_params.crop_rect.height: %d !!!", context->video_enc_params.crop_rect.height);
	}
	else if (num == 9) {
		mc_video_slice_params_t* slice_params = (mc_video_slice_params_t*)arg;
        if (codec_id == 1) {
            test_verbose(TAG, "****** slice_params.h265_slice.h265_independent_slice_mode: %d !!!", slice_params->h265_slice.h265_independent_slice_mode);
            test_verbose(TAG, "****** slice_params.h265_slice.h265_independent_slice_arg: %d !!!", slice_params->h265_slice.h265_independent_slice_arg);
            test_verbose(TAG, "****** slice_params.h265_slice.h265_dependent_slice_mode: %d !!!", slice_params->h265_slice.h265_dependent_slice_mode);
            test_verbose(TAG, "****** slice_params.h265_slice.h265_dependent_slice_arg: %d !!!", slice_params->h265_slice.h265_dependent_slice_arg);
        }
        else {
            test_verbose(TAG, "****** slice_params.h264_slice.h264_slice_mode: %d !!!", slice_params->h264_slice.h264_slice_mode);
            test_verbose(TAG, "****** slice_params.h264_slice.h264_slice_arg: %d !!!", slice_params->h264_slice.h264_slice_arg);
        }
	}
	else if (num == 10) {
		mc_video_intra_refresh_params_t* intra_refresh = (mc_video_intra_refresh_params_t*)arg;
		test_verbose(TAG, "****** intra_refresh.intra_refresh_mode: %d !!!", intra_refresh->intra_refresh_mode);
		test_verbose(TAG, "****** intra_refresh.intra_refresh_arg: %d !!!", intra_refresh->intra_refresh_arg);
	}
	else if (num == 11) {
		mc_h265_sao_params_t* sao = (mc_h265_sao_params_t*)arg;
		test_verbose(TAG, "****** sao.sample_adaptive_offset_enabled_flag: %d !!!", sao->sample_adaptive_offset_enabled_flag);
	}
	else if (num == 12) {
		media_codec_context_t* context = (media_codec_context_t*)arg;
        if (codec_id == 1) {
            test_verbose(TAG, "****** context.video_enc_params.h265_enc_config.main_still_picture_profile_enable: %d !!!", \
                    context->video_enc_params.h265_enc_config.main_still_picture_profile_enable);
            test_verbose(TAG, "****** context.video_enc_params.h265_enc_config.h265_level: %d !!!", context->video_enc_params.h265_enc_config.h265_level);
            test_verbose(TAG, "****** context.video_enc_params.h265_enc_config.h265_tier: %d !!!", context->video_enc_params.h265_enc_config.h265_tier);
            test_verbose(TAG, "****** context.video_enc_params.h265_enc_config.transform_skip_enabled_flag: %d !!!", \
                    context->video_enc_params.h265_enc_config.transform_skip_enabled_flag);
            test_verbose(TAG, "****** context.video_enc_params.h265_enc_config.lossless_mode: %d !!!", context->video_enc_params.h265_enc_config.lossless_mode);
            test_verbose(TAG, "****** context.video_enc_params.h265_enc_config.tmvp_enable: %d !!!", context->video_enc_params.h265_enc_config.tmvp_enable);
            test_verbose(TAG, "****** context.video_enc_params.h265_enc_config.wpp_enable: %d !!!", context->video_enc_params.h265_enc_config.wpp_enable);
        }
        else {
            test_verbose(TAG, "****** context.video_enc_params.h264_enc_config.h264_profile: %d !!!", context->video_enc_params.h264_enc_config.h264_profile);
            test_verbose(TAG, "****** context.video_enc_params.h264_enc_config.h264_level: %d !!!", context->video_enc_params.h264_enc_config.h264_level);
        }
	}
	else if (num == 13) {
		mc_video_vui_timing_params_t* vui_timing = (mc_video_vui_timing_params_t*)arg;
        if (codec_id == 1) {
            test_verbose(TAG, "****** vui_timing.h265_timing.vui_num_units_in_tick: %d !!!", vui_timing->h265_timing.vui_num_units_in_tick);
            test_verbose(TAG, "****** vui_timing.h265_timing.vui_time_scale: %d !!!", vui_timing->h265_timing.vui_time_scale);
            test_verbose(TAG, "****** vui_timing.h265_timing.vui_num_ticks_poc_diff_one_minus1: %d !!!", vui_timing->h265_timing.vui_num_ticks_poc_diff_one_minus1);
        }
        else {
            test_verbose(TAG, "****** vui_timing.h264_timing.vui_num_units_in_tick: %d !!!", vui_timing->h264_timing.vui_num_units_in_tick);
            test_verbose(TAG, "****** vui_timing.h264_timing.vui_time_scale: %d !!!", vui_timing->h264_timing.vui_time_scale);
            test_verbose(TAG, "****** vui_timing.h264_timing.fixed_frame_rate_flag: %d !!!", vui_timing->h264_timing.fixed_frame_rate_flag);
        }
	}
	else if (num == 14) {
		mc_video_3dnr_enc_params_t* _3dnr_enc = (mc_video_3dnr_enc_params_t*)arg;
		test_verbose(TAG, "****** _3dnr_enc.nr_y_enable: %d !!!", _3dnr_enc->nr_y_enable);
		test_verbose(TAG, "****** _3dnr_enc.nr_cb_enable: %d !!!", _3dnr_enc->nr_cb_enable);
		test_verbose(TAG, "****** _3dnr_enc.nr_cr_enable: %d !!!", _3dnr_enc->nr_cr_enable);
		test_verbose(TAG, "****** _3dnr_enc.nr_est_enable: %d !!!", _3dnr_enc->nr_est_enable);
		test_verbose(TAG, "****** _3dnr_enc.nr_intra_weightY: %d !!!", _3dnr_enc->nr_intra_weightY);
		test_verbose(TAG, "****** _3dnr_enc.nr_intra_weightCb: %d !!!", _3dnr_enc->nr_intra_weightCb);
		test_verbose(TAG, "****** _3dnr_enc.nr_intra_weightCr: %d !!!", _3dnr_enc->nr_intra_weightCr);
		test_verbose(TAG, "****** _3dnr_enc.nr_inter_weightY: %d !!!", _3dnr_enc->nr_inter_weightY);
		test_verbose(TAG, "****** _3dnr_enc.nr_inter_weightCb: %d !!!", _3dnr_enc->nr_inter_weightCb);
		test_verbose(TAG, "****** _3dnr_enc.nr_inter_weightCr: %d !!!", _3dnr_enc->nr_inter_weightCr);
		test_verbose(TAG, "****** _3dnr_enc.nr_noise_sigmaY: %d !!!", _3dnr_enc->nr_noise_sigmaY);
		test_verbose(TAG, "****** _3dnr_enc.nr_noise_sigmaCb: %d !!!", _3dnr_enc->nr_noise_sigmaCb);
		test_verbose(TAG, "****** _3dnr_enc.nr_noise_sigmaCr: %d !!!", _3dnr_enc->nr_noise_sigmaCr);
	}
	else if (num == 15) {
		mc_video_mode_decision_params_t* mode_decision = (mc_video_mode_decision_params_t*)arg;
		test_verbose(TAG, "****** mode_decision.mode_decision_enable: %d !!!", mode_decision->mode_decision_enable);
		test_verbose(TAG, "****** mode_decision.pu04_delta_rate: %d !!!", mode_decision->pu04_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu08_delta_rate: %d !!!", mode_decision->pu08_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu16_delta_rate: %d !!!", mode_decision->pu16_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu32_delta_rate: %d !!!", mode_decision->pu32_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu04_intra_planar_delta_rate: %d !!!", mode_decision->pu04_intra_planar_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu04_intra_dc_delta_rate: %d !!!", mode_decision->pu04_intra_dc_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu04_intra_angle_delta_rate: %d !!!", mode_decision->pu04_intra_angle_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu08_intra_planar_delta_rate: %d !!!", mode_decision->pu08_intra_planar_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu08_intra_dc_delta_rate: %d !!!", mode_decision->pu08_intra_dc_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu08_intra_angle_delta_rate: %d !!!", mode_decision->pu08_intra_angle_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu16_intra_planar_delta_rate: %d !!!", mode_decision->pu16_intra_planar_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu16_intra_dc_delta_rate: %d !!!", mode_decision->pu16_intra_dc_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu16_intra_angle_delta_rate: %d !!!", mode_decision->pu16_intra_angle_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu32_intra_planar_delta_rate: %d !!!", mode_decision->pu32_intra_planar_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu32_intra_dc_delta_rate: %d !!!", mode_decision->pu32_intra_dc_delta_rate);
		test_verbose(TAG, "****** mode_decision.pu32_intra_angle_delta_rate: %d !!!", mode_decision->pu32_intra_angle_delta_rate);
		test_verbose(TAG, "****** mode_decision.cu08_intra_delta_rate: %d !!!", mode_decision->cu08_intra_delta_rate);
		test_verbose(TAG, "****** mode_decision.cu08_inter_delta_rate: %d !!!", mode_decision->cu08_inter_delta_rate);
		test_verbose(TAG, "****** mode_decision.cu08_merge_delta_rate: %d !!!", mode_decision->cu08_merge_delta_rate);
		test_verbose(TAG, "****** mode_decision.cu16_intra_delta_rate: %d !!!", mode_decision->cu16_intra_delta_rate);
		test_verbose(TAG, "****** mode_decision.cu16_inter_delta_rate: %d !!!", mode_decision->cu16_inter_delta_rate);
		test_verbose(TAG, "****** mode_decision.cu16_merge_delta_rate: %d !!!", mode_decision->cu16_merge_delta_rate);
		test_verbose(TAG, "****** mode_decision.cu32_intra_delta_rate: %d !!!", mode_decision->cu32_intra_delta_rate);
		test_verbose(TAG, "****** mode_decision.cu32_inter_delta_rate: %d !!!", mode_decision->cu32_inter_delta_rate);
		test_verbose(TAG, "****** mode_decision.cu32_merge_delta_rate: %d !!!", mode_decision->cu32_merge_delta_rate);
	}
	else if (num == 16) {
		media_codec_context_t* context = (media_codec_context_t*)arg;
		test_verbose(TAG, "****** context.video_enc_params.gop_params.decoding_refresh_type: %d !!!", context->video_enc_params.gop_params.decoding_refresh_type);
		test_verbose(TAG, "****** context.video_enc_params.gop_params.gop_preset_idx: %d !!!", context->video_enc_params.gop_params.gop_preset_idx);
		test_verbose(TAG, "****** context.video_enc_params.gop_params.custom_gop_size: %d !!!", context->video_enc_params.gop_params.custom_gop_size);
	}
}

void check_muxer_input_params() {
	test_verbose(TAG, "g_mx_fps = %d", g_mx_fps);
	test_verbose(TAG, "g_mx_probe_normal = %d", g_mx_probe_normal);
	test_verbose(TAG, "g_mx_loop_api_test = %d", g_mx_loop_api_test);
	test_verbose(TAG, "g_mx_run_time = %d", g_mx_run_time);
	test_verbose(TAG, "g_mx_run_time = %d", g_mx_run_time);
	test_verbose(TAG, "g_mx_pipeline_num = %d", g_mx_pipeline_num);
	test_verbose(TAG, "g_mx_thread_num = %d", g_mx_thread_num);
	test_verbose(TAG, "g_mx_channels = %d", g_mx_channels);
	test_verbose(TAG, "g_mx_channel_layout = %d", g_mx_channel_layout);
	test_verbose(TAG, "g_mx_sample_rate = %d", g_mx_sample_rate);
	test_verbose(TAG, "g_mx_sample_fmt = %d", g_mx_sample_fmt);
	test_verbose(TAG, "g_mx_intra_period = %d", g_mx_intra_period);
	test_verbose(TAG, "g_mx_frame_rate = %d", g_mx_frame_rate);
	test_verbose(TAG, "g_mx_bit_rate = %d", g_mx_bit_rate);
	test_verbose(TAG, "g_mx_subtitle = %d", g_mx_subtitle);
	test_verbose(TAG, "g_mx_height = %d", g_mx_height);
	test_verbose(TAG, "g_mx_width = %d", g_mx_width);
	test_verbose(TAG, "g_mx_audio_id = %d", g_mx_audio_id);
	test_verbose(TAG, "g_mx_video_codec_id = %d", g_mx_video_codec_id);
}