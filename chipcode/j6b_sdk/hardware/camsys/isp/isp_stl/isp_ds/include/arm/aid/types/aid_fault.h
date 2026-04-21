/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2022 ARM or its affiliates
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; version 2.
* This program is distributed in the hope that it will be useful, but
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
* or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
* for more details.
* You should have received a copy of the GNU General Public License along
* with this program; if not, write to the Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*
*/

/** @file aid_fault.h
 * Faults.
 * This contains the fault enumeration.
 * @ingroup types
 */

#ifndef ARM_AID_FAULT_H
#define ARM_AID_FAULT_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  List of fault types.
 * @ingroup types
 */
typedef enum {
    /* 0x1c48*/
    ic_sconfig_pclk_top_apb_fault_s_address_range = 0,
    ic_sconfig_pclk_top_apb_fault_h_rvalid,
    ic_sconfig_top_apb_fault_s_address_range,
    ic_sconfig_top_apb_fault_h_rvalid,
    mcfe_error_serializer1_unsupported_format,
    mcfe_error_serializer1_output_overflow,
    mcfe_error_fifo_in_crc1_fifo_crc_mismatch,
    mcfe_error_fifo_in_crc1_crc_fifo_overflow,
    mcfe_error_axi_writer1_bresp,
    mcfe_error_axi_writer1_awmaxwait,
    mcfe_error_axi_writer1_wmaxwait,
    mcfe_error_axi_writer1_wxact_ostand,
    mcfe_error_axi_writer1_user_intfc,
    mcfe_error_axi_writer1_fifo_fail_full,
    mcfe_error_axi_writer1_fifo_fail_empty,
    mcfe_error_axi_writer1_frame_dropped,
    mcfe_error_fb_manager1_internal,
    mcfe_error_fb_manager1_pool_overflow,
    mcfe_error_serializer2_unsupported_format,
    mcfe_error_serializer2_output_overflow,
    mcfe_error_fifo_in_crc2_fifo_crc_mismatch,
    mcfe_error_fifo_in_crc2_crc_fifo_overflow,
    mcfe_error_axi_writer2_bresp,
    mcfe_error_axi_writer2_awmaxwait,
    mcfe_error_axi_writer2_wmaxwait,
    mcfe_error_axi_writer2_wxact_ostand,
    mcfe_error_axi_writer2_user_intfc,
    mcfe_error_axi_writer2_fifo_fail_full,
    mcfe_error_axi_writer2_fifo_fail_empty,
    mcfe_error_axi_writer2_frame_dropped,
    mcfe_error_fb_manager2_internal,
    mcfe_error_fb_manager2_pool_overflow,

    /* 0x1c4c */
    mcfe_error_serializer3_unsupported_format,
    mcfe_error_serializer3_output_overflow,
    mcfe_error_fifo_in_crc3_fifo_crc_mismatch,
    mcfe_error_fifo_in_crc3_crc_fifo_overflow,
    mcfe_error_axi_writer3_bresp,
    mcfe_error_axi_writer3_awmaxwait,
    mcfe_error_axi_writer3_wmaxwait,
    mcfe_error_axi_writer3_wxact_ostand,
    mcfe_error_axi_writer3_user_intfc,
    mcfe_error_axi_writer3_fifo_fail_full,
    mcfe_error_axi_writer3_fifo_fail_empty,
    mcfe_error_axi_writer3_frame_dropped,
    mcfe_error_fb_manager3_internal,
    mcfe_error_fb_manager3_pool_overflow,
    mcfe_error_serializer4_unsupported_format,
    mcfe_error_serializer4_output_overflow,
    mcfe_error_fifo_in_crc4_fifo_crc_mismatch,
    mcfe_error_fifo_in_crc4_crc_fifo_overflow,
    mcfe_error_axi_writer4_bresp,
    mcfe_error_axi_writer4_awmaxwait,
    mcfe_error_axi_writer4_wmaxwait,
    mcfe_error_axi_writer4_wxact_ostand,
    mcfe_error_axi_writer4_user_intfc,
    mcfe_error_axi_writer4_fifo_fail_full,
    mcfe_error_axi_writer4_fifo_fail_empty,
    mcfe_error_axi_writer4_frame_dropped,
    mcfe_error_fb_manager4_internal,
    mcfe_error_fb_manager4_pool_overflow,
    mcfe_error_axi_reader1_armaxwait,
    mcfe_error_axi_reader1_rresp,
    mcfe_error_axi_reader1_rxnfr_ostand,
    mcfe_error_axi_reader1_user_intfc,

    /* 0x1c50 */
    mcfe_error_axi_reader1_fifo_fail_full,
    mcfe_error_axi_reader1_fifo_fail_empty,
    mcfe_error_fifo_out_crc1_fifo_crc_mismatch,
    mcfe_error_fifo_out_crc1_crc_fifo_overflow,
    mcfe_error_deserializer1_unsupported_format,
    mcfe_error_deserializer1_geometry,
    mcfe_error_deserializer1_underrun,
    mcfe_error_axi_reader2_armaxwait,
    mcfe_error_axi_reader2_rresp,
    mcfe_error_axi_reader2_rxnfr_ostand,
    mcfe_error_axi_reader2_user_intfc,
    mcfe_error_axi_reader2_fifo_fail_full,
    mcfe_error_axi_reader2_fifo_fail_empty,
    mcfe_error_fifo_out_crc2_fifo_crc_mismatch,
    mcfe_error_fifo_out_crc2_crc_fifo_overflow,
    mcfe_error_deserializer2_unsupported_format,
    mcfe_error_deserializer2_geometry,
    mcfe_error_deserializer2_underrun,
    mcfe_error_axi_reader3_armaxwait,
    mcfe_error_axi_reader3_rresp,
    mcfe_error_axi_reader3_rxnfr_ostand,
    mcfe_error_axi_reader3_user_intfc,
    mcfe_error_axi_reader3_fifo_fail_full,
    mcfe_error_axi_reader3_fifo_fail_empty,
    mcfe_error_fifo_out_crc3_fifo_crc_mismatch,
    mcfe_error_fifo_out_crc3_crc_fifo_overflow,
    mcfe_error_deserializer3_unsupported_format,
    mcfe_error_deserializer3_geometry,
    mcfe_error_deserializer3_underrun,
    mcfe_error_axi_reader4_armaxwait,
    mcfe_error_axi_reader4_rresp,
    mcfe_error_axi_reader4_rxnfr_ostand,

    /* 0x1c54 */
    mcfe_error_axi_reader4_user_intfc,
    mcfe_error_axi_reader4_fifo_fail_full,
    mcfe_error_axi_reader4_fifo_fail_empty,
    mcfe_error_fifo_out_crc4_fifo_crc_mismatch,
    mcfe_error_fifo_out_crc4_crc_fifo_overflow,
    mcfe_error_deserializer4_unsupported_format,
    mcfe_error_deserializer4_geometry,
    mcfe_error_deserializer4_underrun,
    mcfe_error_synchronizer_framing,
    mcfe_error_scheduler_input_statistics_overrun_0,
    mcfe_error_scheduler_input_statistics_overrun_1,
    mcfe_error_scheduler_input_statistics_overrun_2,
    mcfe_error_scheduler_input_statistics_overrun_3,
    mcfe_error_scheduler_config,
    mcfe_error_scheduler_internal_error,
    mcfe_error_scheduler_read_geometry_mismatch,
    mcfe_error_scheduler_pq_overflow,
    mcfe_error_scheduler_pq_underflow,
    mcfe_error_scheduler_pq_invalid_slot_mode,
    mcfe_error_scheduler_slot_error,
    mcfe_error_scoreboard_access_0,
    mcfe_error_scoreboard_access_1,
    mcfe_error_scoreboard_access_2,
    mcfe_error_scoreboard_access_3,
    mcfe_error_scoreboard_access_4,
    mcfe_error_scoreboard_invalid_command_0,
    mcfe_error_scoreboard_invalid_command_1,
    mcfe_error_scoreboard_invalid_command_2,
    mcfe_error_scoreboard_invalid_command_3,
    mcfe_error_scoreboard_invalid_command_4,
    mcfe_error_scoreboard_buffer_collision,
    mcfe_error_scoreboard_crc_mismatch_0,

    /* 0x1c58 */
    mcfe_error_scoreboard_crc_mismatch_1,
    mcfe_error_scoreboard_crc_mismatch_2,
    mcfe_error_scoreboard_crc_mismatch_3,
    mcfe_error_scoreboard_crc_mismatch_4,
    mcfe_error_buffer_config_buffer_access,
    mcfe_error_buffer_config_internal_fault,
    mcfe_error_buffer_config_config_crc_mismatch,
    mcfe_error_config_dma_armaxwait,
    mcfe_error_config_dma_rresp,
    mcfe_error_config_dma_rxnfr_ostand,
    mcfe_error_config_dma_user_intfc,
    mcfe_error_config_dma_rfifo_fail_full,
    mcfe_error_config_dma_rfifo_fail_empty,
    mcfe_error_config_dma_bresp,
    mcfe_error_config_dma_awmaxwait,
    mcfe_error_config_dma_wmaxwait,
    mcfe_error_config_dma_wxact_ostand,
    mcfe_error_config_dma_wfifo_fail_full,
    mcfe_error_config_dma_wfifo_fail_empty,
    mcfe_error_config_dma_read_overflow,
    mcfe_error_config_dma_axi_overread,
    mcfe_error_config_dma_axi_overwrite,
    mcfe_error_config_dma_internal,
    mcfe_error_arbiter_bc_access_out_of_range_0,
    mcfe_error_arbiter_bc_access_out_of_range_1,
    mcfe_error_arbiter_bc_access_out_of_range_2,
    mcfe_error_arbiter_bc_access_out_of_range_3,
    mcfe_error_arbiter_bc_access_out_of_range_4,
    mcfe_error_arbiter_bc_fifo_overflow,
    mcbe_error_serializer1_unsupported_format,
    mcbe_error_serializer1_output_overflow,
    mcbe_error_fifo_in_crc1_fifo_crc_mismatch,

    /* 0x1c5c */
    mcbe_error_fifo_in_crc1_crc_fifo_overflow,
    mcbe_error_axi_writer1_bresp,
    mcbe_error_axi_writer1_awmaxwait,
    mcbe_error_axi_writer1_wmaxwait,
    mcbe_error_axi_writer1_wxact_ostand,
    mcbe_error_axi_writer1_user_intfc,
    mcbe_error_axi_writer1_fifo_fail_full,
    mcbe_error_axi_writer1_fifo_fail_empty,
    mcbe_error_axi_writer1_frame_dropped,
    mcbe_error_fb_manager1_internal,
    mcbe_error_fb_manager1_pool_overflow,
    mcbe_error_serializer2_unsupported_format,
    mcbe_error_serializer2_output_overflow,
    mcbe_error_fifo_in_crc2_fifo_crc_mismatch,
    mcbe_error_fifo_in_crc2_crc_fifo_overflow,
    mcbe_error_axi_writer2_bresp,
    mcbe_error_axi_writer2_awmaxwait,
    mcbe_error_axi_writer2_wmaxwait,
    mcbe_error_axi_writer2_wxact_ostand,
    mcbe_error_axi_writer2_user_intfc,
    mcbe_error_axi_writer2_fifo_fail_full,
    mcbe_error_axi_writer2_fifo_fail_empty,
    mcbe_error_axi_writer2_frame_dropped,
    mcbe_error_fb_manager2_internal,
    mcbe_error_fb_manager2_pool_overflow,
    mcbe_error_serializer3_unsupported_format,
    mcbe_error_serializer3_output_overflow,
    mcbe_error_fifo_in_crc3_fifo_crc_mismatch,
    mcbe_error_fifo_in_crc3_crc_fifo_overflow,
    mcbe_error_axi_writer3_bresp,
    mcbe_error_axi_writer3_awmaxwait,
    mcbe_error_axi_writer3_wmaxwait,

    /* 0x1c60 */
    mcbe_error_axi_writer3_wxact_ostand,
    mcbe_error_axi_writer3_user_intfc,
    mcbe_error_axi_writer3_fifo_fail_full,
    mcbe_error_axi_writer3_fifo_fail_empty,
    mcbe_error_axi_writer3_frame_dropped,
    mcbe_error_fb_manager3_internal,
    mcbe_error_fb_manager3_pool_overflow,
    mcbe_error_serializer4_unsupported_format,
    mcbe_error_serializer4_output_overflow,
    mcbe_error_fifo_in_crc4_fifo_crc_mismatch,
    mcbe_error_fifo_in_crc4_crc_fifo_overflow,
    mcbe_error_axi_writer4_bresp,
    mcbe_error_axi_writer4_awmaxwait,
    mcbe_error_axi_writer4_wmaxwait,
    mcbe_error_axi_writer4_wxact_ostand,
    mcbe_error_axi_writer4_user_intfc,
    mcbe_error_axi_writer4_fifo_fail_full,
    mcbe_error_axi_writer4_fifo_fail_empty,
    mcbe_error_axi_writer4_frame_dropped,
    mcbe_error_fb_manager4_internal,
    mcbe_error_fb_manager4_pool_overflow,
    mcbe_error_scoreboard_access_0,
    mcbe_error_scoreboard_access_1,
    mcbe_error_scoreboard_access_2,
    mcbe_error_scoreboard_access_3,
    mcbe_error_scoreboard_access_4,
    mcbe_error_scoreboard_invalid_command_0,
    mcbe_error_scoreboard_invalid_command_1,
    mcbe_error_scoreboard_invalid_command_2,
    mcbe_error_scoreboard_invalid_command_3,
    mcbe_error_scoreboard_invalid_command_4,
    mcbe_error_scoreboard_buffer_collision,

    /* 0x1c64 */
    mcbe_error_scoreboard_crc_mismatch_0,
    mcbe_error_scoreboard_crc_mismatch_1,
    mcbe_error_scoreboard_crc_mismatch_2,
    mcbe_error_scoreboard_crc_mismatch_3,
    mcbe_error_scoreboard_crc_mismatch_4,
    mcbe_error_buffer_config_buffer_access,
    mcbe_error_buffer_config_internal_fault,
    mcbe_error_buffer_config_config_crc_mismatch,
    mcbe_error_arbiter_bc_access_out_of_range_0,
    mcbe_error_arbiter_bc_access_out_of_range_1,
    mcbe_error_arbiter_bc_access_out_of_range_2,
    mcbe_error_arbiter_bc_access_out_of_range_3,
    mcbe_error_arbiter_bc_access_out_of_range_4,
    mcbe_error_arbiter_bc_fifo_overflow,
    stream_crossbar_error_invalid_configuration,
    video_test_gen_config_checker_config_error,
    scaler_raw_crc_data_bist_o_fault_crc_mismatch,
    scaler_raw_bist_sequencer_error_test_timeout,
    scaler_raw_bist_sequencer_error_test_collision,
    scaler_raw_config_checker_config_error,
    scaler_raw_delay_line_checker_delay_line_error,
    scaler_raw_line_repeat_detector_repeating_line_warning,
    scaler_raw_line_repeat_detector_repeating_line_error,
    scaler_rgb_crc_data_bist_o_fault_crc_mismatch,
    scaler_rgb_bist_sequencer_error_test_timeout,
    scaler_rgb_bist_sequencer_error_test_collision,
    scaler_rgb_config_checker_config_error,
    scaler_rgb_line_repeat_detector_repeating_line_warning,
    scaler_rgb_line_repeat_detector_repeating_line_error,
    scaler_rgb_delay_line_check_delay_line_error,
    frame_check_sensor_1_fault_o,
    frame_repeat_sensor_1_repeating_frame_warning,

    /* 0x1c68 */
    frame_repeat_sensor_1_repeating_frame_error,
    metering_hist_1_config_checker_config_error,
    frame_check_sensor_2_fault_o,
    frame_repeat_sensor_2_repeating_frame_warning,
    frame_repeat_sensor_2_repeating_frame_error,
    metering_hist_2_config_checker_config_error,
    frame_check_sensor_3_fault_o,
    frame_repeat_sensor_3_repeating_frame_warning,
    frame_repeat_sensor_3_repeating_frame_error,
    metering_hist_3_config_checker_config_error,
    frame_check_sensor_4_fault_o,
    frame_repeat_sensor_4_repeating_frame_warning,
    frame_repeat_sensor_4_repeating_frame_error,
    metering_hist_4_config_checker_config_error,
    frame_check_isp_fault_o,
    input_formatter_parameter_error,
    input_formatter_config_checker_config_error,
    frame_stitch_crc_data_bist_o_fault_crc_mismatch,
    frame_stitch_bist_sequencer_error_test_timeout,
    frame_stitch_bist_sequencer_error_test_collision,
    frame_stitch_config_checker_config_error,
    fstitch1_line_repeat_detector_repeating_line_warning,
    fstitch1_line_repeat_detector_repeating_line_error,
    fstitch1_delay_line_check_delay_line_error,
    fstitch2_line_repeat_detector_repeating_line_warning,
    fstitch2_line_repeat_detector_repeating_line_error,
    fstitch2_delay_line_check_delay_line_error,
    fstitch3_line_repeat_detector_repeating_line_warning,
    fstitch3_line_repeat_detector_repeating_line_error,
    fstitch3_delay_line_check_delay_line_error,
    frame_repeat_isp_repeating_frame_warning,
    frame_repeat_isp_repeating_frame_error,

    /* 0x1c6c */
    gamma_fe_config_checker_config_error,
    gamma_fesq_config_checker_config_error,
    raw_frontend_crc_data_bist_o_fault_crc_mismatch,
    raw_frontend_bist_sequencer_error_test_timeout,
    raw_frontend_bist_sequencer_error_test_collision,
    raw_frontend_config_checker_config_error,
    exp_fifo_error_serializer_unsupported_format,
    exp_fifo_error_serializer_output_overflow,
    exp_fifo_error_fifo_in_crc_fifo_crc_mismatch,
    exp_fifo_error_fifo_in_crc_crc_fifo_overflow,
    exp_fifo_error_deserializer_unsupported_format,
    exp_fifo_error_deserializer_geometry,
    defect_pixel_config_checker_config_error,
    sinter_crc_data_bist_o_fault_crc_mismatch,
    sinter_bist_sequencer_error_test_timeout,
    sinter_bist_sequencer_error_test_collision,
    sinter_config_checker_config_error,
    ca_correction_delay_line_checker_delay_line_error,
    ca_correction_error_range,
    ca_correction_error_cache,
    ca_correction_error_address,
    ca_correction_config_checker_config_error,
    gamma_besq_config_checker_config_error,
    gamma_be0_config_checker_config_error,
    gamma_be1_config_checker_config_error,
    white_balance_config_checker_config_error,
    radial_shading_crc_data_bist_o_fault_crc_mismatch,
    radial_shading_bist_sequencer_error_test_timeout,
    radial_shading_bist_sequencer_error_test_collision,
    radial_shading_config_checker_config_error,
    mesh_shading_config_checker_config_error,
    iridix_iridix_error_parameter,

    /* 0x1c70 */
    iridix_iridix_error_internal,
    iridix_crc_data_bist_o_fault_crc_mismatch,
    iridix_bist_sequencer_error_test_timeout,
    iridix_bist_sequencer_error_test_collision,
    iridix_config_checker_config_error,
    antifog_hist_config_checker_config_error,
    demosaic_delay_line_checker_delay_line_error,
    demosaic_line_repeat_detector_repeating_line_warning,
    demosaic_line_repeat_detector_repeating_line_error,
    demosaic_crc_data_bist_o_fault_crc_mismatch,
    demosaic_bist_sequencer_error_test_timeout,
    demosaic_bist_sequencer_error_test_collision,
    demosaic_config_checker_config_error,
    pf_correction_config_checker_config_error,
    color_matrix_config_checker_config_error,
    crop_config_checker_config_error,
    frame_check_isp_crop_fault_o,
    cnr_crc_data_bist_o_fault_crc_mismatch,
    reserved_338,
    reserved_339,
    cnr_bist_sequencer_error_test_timeout,
    cnr_bist_sequencer_error_test_collision,
    cnr_config_checker_config_error,
    out_format_crc_data_bist_o_fault_crc_mismatch,
    out_format_bist_sequencer_error_test_timeout,
    out_format_bist_sequencer_error_test_collision,
    out_format_config_checker_config_error,
    frame_check_isp_out_2_fault_o,
    frame_check_isp_out_3_fault_o,
    frame_check_isp_out_1_fault_o,
    scaler_raw_scaler_raw_fifo_crc_error,
    reserved_351,

    /* 0x1c74 */
    reserved_352,
    reserved_353,
    reserved_354,
    reserved_355,
    reserved_356,
    reserved_357,
    reserved_358,
    reserved_359,
    crc_check_1_fault_crc_mismatch,
    crc_check_2_fault_crc_mismatch,
    crc_check_3_fault_crc_mismatch,
    crc_check_a1_fault_crc_mismatch,
    crc_check_a2_fault_crc_mismatch,
    crc_check_a3_fault_crc_mismatch,
    crop_rccb_config_checker_config_error,
    pc_fifo_error_serializer1_unsupported_format,
    pc_fifo_error_serializer1_output_overflow,
    pc_fifo_error_fifo_in_crc1_fifo_crc_mismatch,
    pc_fifo_error_fifo_in_crc1_crc_fifo_overflow,
    pc_fifo_error_serializer2_unsupported_format,
    pc_fifo_error_serializer2_output_overflow,
    pc_fifo_error_fifo_in_crc2_fifo_crc_mismatch,
    pc_fifo_error_fifo_in_crc2_crc_fifo_overflow,
    pc_fifo_error_synchronizer_framing,
    pc_fifo_error_combiner_framing,
    pc_fifo_error_combiner_configuration,
    pc_fifo_error_deserializer_unsupported_format,
    pc_fifo_error_deserializer_geometry,
    crop_pc_fs_config_checker_config_error,
    crop_pc_dp_config_checker_config_error,
    metering_aexp_config_checker_config_error,
    metering_awb_config_checker_config_error,

    /* 0x1c78 */
    raw_frontend_line_repeat_detector_repeating_line_warning,
    raw_frontend_line_repeat_detector_repeating_line_error,
    raw_frontend_delay_line5_check_delay_line_error,
    sinter_delay_line_check_delay_line_error,
    iridix_delay_line_check_delay_line_error,
    out_format_yuv_uv_delay_line_check_delay_line_error,
    out_format_uv_delay_line_check_delay_line_error,
    out_format_ab_delay_line_check_delay_line_error,
    interrupts_error_interrupt_double,
    frame_check_sensor_1_error_active_width_below_limit,
    frame_check_sensor_1_error_active_width_above_limit,
    frame_check_sensor_1_error_active_height_below_limit,
    frame_check_sensor_1_error_active_height_above_limit,
    frame_check_sensor_1_error_horizontal_blank_below_limit,
    frame_check_sensor_1_error_horizontal_blank_above_limit,
    frame_check_sensor_1_error_vertical_blank_below_limit,
    frame_check_sensor_1_error_vertical_blank_above_limit,
    frame_check_sensor_1_error_field_during_active_video,
    frame_check_sensor_1_error_extra_field_during_vblanking,
    frame_check_sensor_1_error_manual_trigger,
    frame_check_sensor_1_error_internal_fault,
    frame_check_sensor_2_error_active_width_below_limit,
    frame_check_sensor_2_error_active_width_above_limit,
    frame_check_sensor_2_error_active_height_below_limit,
    frame_check_sensor_2_error_active_height_above_limit,
    frame_check_sensor_2_error_horizontal_blank_below_limit,
    frame_check_sensor_2_error_horizontal_blank_above_limit,
    frame_check_sensor_2_error_vertical_blank_below_limit,
    frame_check_sensor_2_error_vertical_blank_above_limit,
    frame_check_sensor_2_error_field_during_active_video,
    frame_check_sensor_2_error_extra_field_during_vblanking,
    frame_check_sensor_2_error_manual_trigger,

    /* 0x1c7c */
    frame_check_sensor_2_error_internal_fault,
    frame_check_sensor_3_error_active_width_below_limit,
    frame_check_sensor_3_error_active_width_above_limit,
    frame_check_sensor_3_error_active_height_below_limit,
    frame_check_sensor_3_error_active_height_above_limit,
    frame_check_sensor_3_error_horizontal_blank_below_limit,
    frame_check_sensor_3_error_horizontal_blank_above_limit,
    frame_check_sensor_3_error_vertical_blank_below_limit,
    frame_check_sensor_3_error_vertical_blank_above_limit,
    frame_check_sensor_3_error_field_during_active_video,
    frame_check_sensor_3_error_extra_field_during_vblanking,
    frame_check_sensor_3_error_manual_trigger,
    frame_check_sensor_3_error_internal_fault,
    frame_check_sensor_4_error_active_width_below_limit,
    frame_check_sensor_4_error_active_width_above_limit,
    frame_check_sensor_4_error_active_height_below_limit,
    frame_check_sensor_4_error_active_height_above_limit,
    frame_check_sensor_4_error_horizontal_blank_below_limit,
    frame_check_sensor_4_error_horizontal_blank_above_limit,
    frame_check_sensor_4_error_vertical_blank_below_limit,
    frame_check_sensor_4_error_vertical_blank_above_limit,
    frame_check_sensor_4_error_field_during_active_video,
    frame_check_sensor_4_error_extra_field_during_vblanking,
    frame_check_sensor_4_error_manual_trigger,
    frame_check_sensor_4_error_internal_fault,
    frame_check_isp_error_active_width_below_limit,
    frame_check_isp_error_active_width_above_limit,
    frame_check_isp_error_active_height_below_limit,
    frame_check_isp_error_active_height_above_limit,
    frame_check_isp_error_horizontal_blank_below_limit,
    frame_check_isp_error_horizontal_blank_above_limit,
    frame_check_isp_error_vertical_blank_below_limit,

    /* 0x1c80 */
    frame_check_isp_error_vertical_blank_above_limit,
    frame_check_isp_error_field_during_active_video,
    frame_check_isp_error_extra_field_during_vblanking,
    frame_check_isp_error_manual_trigger,
    frame_check_isp_error_internal_fault,
    frame_check_isp_crop_error_active_width_below_limit,
    frame_check_isp_crop_error_active_width_above_limit,
    frame_check_isp_crop_error_active_height_below_limit,
    frame_check_isp_crop_error_active_height_above_limit,
    frame_check_isp_crop_error_horizontal_blank_below_limit,
    frame_check_isp_crop_error_horizontal_blank_above_limit,
    frame_check_isp_crop_error_vertical_blank_below_limit,
    frame_check_isp_crop_error_vertical_blank_above_limit,
    frame_check_isp_crop_error_field_during_active_video,
    frame_check_isp_crop_error_extra_field_during_vblanking,
    frame_check_isp_crop_error_manual_trigger,
    frame_check_isp_crop_error_internal_fault,
    frame_check_isp_out_2_error_active_width_below_limit,
    frame_check_isp_out_2_error_active_width_above_limit,
    frame_check_isp_out_2_error_active_height_below_limit,
    frame_check_isp_out_2_error_active_height_above_limit,
    frame_check_isp_out_2_error_horizontal_blank_below_limit,
    frame_check_isp_out_2_error_horizontal_blank_above_limit,
    frame_check_isp_out_2_error_vertical_blank_below_limit,
    frame_check_isp_out_2_error_vertical_blank_above_limit,
    frame_check_isp_out_2_error_field_during_active_video,
    frame_check_isp_out_2_error_extra_field_during_vblanking,
    frame_check_isp_out_2_error_manual_trigger,
    frame_check_isp_out_2_error_internal_fault,
    frame_check_isp_out_3_error_active_width_below_limit,
    frame_check_isp_out_3_error_active_width_above_limit,
    frame_check_isp_out_3_error_active_height_below_limit,

    /* 0x1c84 */
    frame_check_isp_out_3_error_active_height_above_limit,
    frame_check_isp_out_3_error_horizontal_blank_below_limit,
    frame_check_isp_out_3_error_horizontal_blank_above_limit,
    frame_check_isp_out_3_error_vertical_blank_below_limit,
    frame_check_isp_out_3_error_vertical_blank_above_limit,
    frame_check_isp_out_3_error_field_during_active_video,
    frame_check_isp_out_3_error_extra_field_during_vblanking,
    frame_check_isp_out_3_error_manual_trigger,
    frame_check_isp_out_3_error_internal_fault,
    frame_check_isp_out_1_error_active_width_below_limit,
    frame_check_isp_out_1_error_active_width_above_limit,
    frame_check_isp_out_1_error_active_height_below_limit,
    frame_check_isp_out_1_error_active_height_above_limit,
    frame_check_isp_out_1_error_horizontal_blank_below_limit,
    frame_check_isp_out_1_error_horizontal_blank_above_limit,
    frame_check_isp_out_1_error_vertical_blank_below_limit,
    frame_check_isp_out_1_error_vertical_blank_above_limit,
    frame_check_isp_out_1_error_field_during_active_video,
    frame_check_isp_out_1_error_extra_field_during_vblanking,
    frame_check_isp_out_1_error_manual_trigger,
    frame_check_isp_out_1_error_internal_fault,
    ic_sconfig_pclk_top_cdma_fault_s_address_range,
    ic_sconfig_pclk_top_cdma_fault_h_rvalid,
    ic_sconfig_vclk2_top_fault_s_address_range,
    ic_sconfig_vclk2_top_fault_h_rvalid,
    ic_sconfig_vclk_top_fault_s_address_range,
    ic_sconfig_vclk_top_fault_h_rvalid,
    ic_sconfig_frontend_top_fault_s_address_range,
    ic_sconfig_frontend_top_fault_h_rvalid,
    ic_sconfig_top_cdma_fault_s_address_range,
    ic_sconfig_top_cdma_fault_h_rvalid,
    ic_serror_metering_arb_access_out_of_range_0,

    /* 0x1c88 */
    ic_serror_metering_arb_access_out_of_range_1,
    ic_serror_arb_hist_access_out_of_range_0,
    ic_serror_arb_hist_access_out_of_range_1,
    ic_serror_arb_hist_access_out_of_range_2,
    ic_serror_arb_hist_access_out_of_range_3,
    ic_serror_arb_hist_access_out_of_range_4,
    raw_frontend_delay_line_checker_delay_line_error,
    pf_correction_crc_data_bist_o_fault_crc_mismatch,
    pf_correction_bist_sequencer_error_test_timeout,
    pf_correction_bist_sequencer_error_test_collision,
    wi_parity_error_m_awreadychk,
    wi_parity_error_m_wreadychk,
    wi_parity_error_m_bvalidchk,
    wi_parity_error_m_arreadychk,
    wi_parity_error_m_rvalidchk,
    wi_parity_error_m_bidchk,
    wi_parity_error_m_brespchk,
    wi_parity_error_m_ridchk,
    wi_parity_error_m_rdatachk,
    wi_parity_error_m_rrespchk,
    wi_parity_error_m_rlastchk,
    wo_parity_error_m_awreadychk,
    wo_parity_error_m_wreadychk,
    wo_parity_error_m_bvalidchk,
    wo_parity_error_m_arreadychk,
    wo_parity_error_m_rvalidchk,
    wo_parity_error_m_bidchk,
    wo_parity_error_m_brespchk,
    wo_parity_error_m_ridchk,
    wo_parity_error_m_rdatachk,
    wo_parity_error_m_rrespchk,
    wo_parity_error_m_rlastchk,

    /* 0x1c8c */
    ro_cdma_axi_araddr_error_readychk,
    ro_cdma_axi_araddr_error_validchk,
    ro_cdma_axi_rdata_error_readychk,
    ro_cdma_axi_rdata_error_validchk,

    ISP_EVENT_ID_ECC,
    ISP_EVENT_ID_DS_LIB,

    AID_SW_FAULT_RBC_CRC_UNAVAILABLE, ///< Raised when buffer HW CRC is not ready on RBC update. See @ref rbc.
    AID_SW_FAULT_RBC_CRC_MISMATCH, ///< Raised when buffer HW CRC does not match expected value on RBC update. See @ref
                                   ///< rbc.

    AID_SW_FAULT_MOB_POST_FAILED,    ///< Module-level BIST POST failed.
    AID_SW_FAULT_MOB_RUNTIME_FAILED, ///< Module-level BIST runtime tests failed.

    AID_SW_FAULT_TLB_OUTPUT_CRC_MISMATCH,   /**< Indicates that the calculated CRC and reference CRC values
                                                 did not match on one or more channels for an output (streaming or out
                                               buffer)   CRC check at the end of a TLBIST test run. */
    AID_SW_FAULT_TLB_PIPELINE_CRC_MISMATCH, /**< Indicates that the calculated CRC and reference CRC values did not
                                               match on one or more channels for an intermediate pipeline CRC check
                                               during a TLBIST test run. */
    AID_SW_FAULT_TLB_STATS_CRC_MISMATCH,    /**< Indicates that the calculated CRC and reference CRC values did not
                                               match on one or more channels for a statistics CRC check
                                               during a TLBIST test run. */
    AID_SW_FAULT_MCC_FRAME_QUEUE_EMPTY,     ///< MCFE CRC frame queue empty.
    AID_SW_FAULT_MCC_FRAME_QUEUE_OVERFLOW,  ///< MCFE CRC frame queue overflow.
    AID_SW_FAULT_MCC_INVALID_FRAME_CRC_SCHEDULED, ///< MCFE CRC invalid scheduled frame CRC.

    AID_SW_FAULT_CPC_FAIL_ON_CDMA_WRITE, ///< Config path check fail on CDMA write.

    AID_SW_FAULT_FIT_IC_METERING_ACCESS_OUT_OF_RANGE, ///< Metering memory access error (out of range)
    AID_SW_FAULT_FIT_IC_VCLK_ADDRESS_RANGE,           ///< Memory access to address outside of valid address range
    AID_SW_FAULT_FIT_IC_VCLK2_ADDRESS_RANGE,          ///< Memory access to address outside of valid address range
    AID_SW_FAULT_FIT_IC_PCLK_ADDRESS_RANGE,           ///< Memory access to address outside of valid address range
    AID_SW_FAULT_FIT_FRAME_CHECK_MANUAL_TRIGGER,      ///< Manual trigger is used for fault line testing
    AID_SW_FAULT_FIT_FRAME_CHECK_VBLANK_ABOVE_LIMIT,  ///< Measured vblank period ≥ Vblank max
    AID_SW_FAULT_FIT_FRAME_CHECK_VBLANK_BELOW_LIMIT,  ///< Measured vblank period ≤ Vblank min
    AID_SW_FAULT_FIT_FRAME_CHECK_HBLANK_ABOVE_LIMIT,  ///< Measured hblank period ≥ Hblank max
    AID_SW_FAULT_FIT_FRAME_CHECK_HBLANK_BELOW_LIMIT,  ///< Measured hblank period ≤ Hblank min
    AID_SW_FAULT_FIT_FRAME_CHECK_HEIGHT_ABOVE_LIMIT,  ///< Measured frame height > Active height
    AID_SW_FAULT_FIT_FRAME_CHECK_HEIGHT_BELOW_LIMIT,  ///< Measured frame height < Active height
    AID_SW_FAULT_FIT_FRAME_CHECK_WIDTH_ABOVE_LIMIT,   ///< Measured frame width > Active width
    AID_SW_FAULT_FIT_FRAME_CHECK_WIDTH_BELOW_LIMIT,   ///< Measured frame width < Active width
    AID_SW_FAULT_FIT_LINE_REPEAT_DETECTOR_ERROR,      ///< Number of consecutive lines > 32.
    AID_SW_FAULT_FIT_LINE_REPEAT_DETECTOR_WARNING,    ///< Number of consecutive lines > 2
    AID_SW_FAULT_FIT_CRC_CHECK_OUTPUT_MISMATCH,       ///< Output CRC doesn't match reference CRC
    AID_SW_FAULT_FIT_FRAME_CHECK_FAULT_COLLECTOR,     ///< Indicates that there is a fault
    AID_SW_FAULT_FIT_MBIST_TEST_COLLISION,            ///< Indicates that video signal was detected during BIST
    AID_SW_FAULT_FIT_MBIST_CRC_MISMATCH,              ///< Indicates that CRC and reference CRC did not match after BIST
    AID_SW_FAULT_FIT_IRIDIX_INTERNAL_ERROR,           ///< Unexpected underflow or overflow in the NEQ LUT
    AID_SW_FAULT_FIT_IRIDIX_PARAMETER_ERROR,          ///< Unsorted nodes or duplicated nodes in the GlobalTM
    AID_SW_FAULT_FIT_CA_CORRECTION_ADDRESS_ERROR,     ///< Incorrect mesh size
    AID_SW_FAULT_FIT_CA_CORRECTION_ADDRESS_RANGE_ERROR,  ///< Incorrect mesh data causing out of range memory access
    AID_SW_FAULT_FIT_CONFIG_CHECKER_CONFIGURATION_FAULT, ///< Configuration update available when module is busy
    AID_SW_FAULT_FIT_FRAME_REPEAT_ERROR,   ///< Indicates that the latest CRC matches 3 or more CRCs from the 5 previous
                                           ///< frames
    AID_SW_FAULT_FIT_FRAME_REPEAT_WARNING, ///< Indicates that the latest CRC matches at least 1, but less than 3 CRCs
                                           ///< from the 5 previous frames.
    AID_SW_FAULT_FIT_INPUT_FORMATTER_PARAMETER_ERROR, ///< Incorrect knee-point order
    AID_SW_FAULT_FIT_STREAM_CROSSBAR_INVALID_CONFIG,  ///< Incorrect stream crossbar configuration
    AID_SW_FAULT_FIT_MCBE_BUFFER_ACCESS_ERROR,        ///< Indicates access to invalid buffer
    AID_SW_FAULT_FIT_MCBE_AXI_WRITER_FRAME_DROPPED,   ///< AXI writer is unable to accept input data
    AID_SW_FAULT_FIT_MCBE_AXI_WRITER_USER_INTFC,      ///< AXI transaction configuration error
    AID_SW_FAULT_FIT_MCBE_AXI_WRITER_WXACT_OSTAND,    ///< The outstanding transaction response limit has been reached
    AID_SW_FAULT_FIT_MCBE_AXI_WRITER_WMAXWAIT,        ///< Timeout waiting for WREADY after WVALID raised
    AID_SW_FAULT_FIT_MCBE_SERIALIZER_UNSUPPORTED_FMT, ///< Configured data width is out of range
    AID_SW_FAULT_FIT_CDMA_AXI_OVERWRITE,              ///< Slot config size is too small to fit all write units
    AID_SW_FAULT_FIT_CDMA_AXI_OVERREAD,               ///< Slot config size is too small to fit all read units
    AID_SW_FAULT_FIT_CDMA_AXI_WRITER_WXACT_OSTAND,    ///< The outstanding transaction response limit has been reached
    AID_SW_FAULT_FIT_CDMA_AXI_WRITER_WMAXWAIT,        ///< Timeout waiting for WREADY after WVALID raised
    AID_SW_FAULT_FIT_CDMA_AXI_READER_RXNFR_OSTAND,    ///< The outstanding transaction response limit has been reached
    AID_SW_FAULT_FIT_MCFE_BUFFER_ACCESS_ERROR,        ///< Indicates access to invalid buffer
    AID_SW_FAULT_FIT_MCFE_SCHEDULER_SLOT_ERROR,       ///< Slot error occurred
    AID_SW_FAULT_FIT_MCFE_SCHEDULER_PQ_INVALID_SLOT_MODE,   ///< Error adding slot to the process queue
    AID_SW_FAULT_FIT_MCFE_SCHEDULER_READ_GEOMETRY_MISMATCH, ///< Slot input geometry doesn’t match Top
    AID_SW_FAULT_FIT_MCFE_SCHEDULER_INPUT_STATS_OVERRUN, ///< New request to transfer stats while current request is in
                                                         ///< progress
    AID_SW_FAULT_FIT_MCFE_DESERIALIZER_UNSUPPORTED_FMT,  ///< Configured data width is out of range
    AID_SW_FAULT_FIT_MCFE_AXI_READER_RXNFR_OSTAND,    ///< The outstanding transaction response limit has been reached
    AID_SW_FAULT_FIT_MCFE_AXI_READER_ARMAXWAIT,       ///< Timeout waiting for ARREADY after ARVALID raised
    AID_SW_FAULT_FIT_MCFE_FB_MANAGER_POOL_OVERFLOW,   ///< Every buffer in the pool is allocated to the current slot
    AID_SW_FAULT_FIT_MCFE_AXI_WRITER_FRAME_DROPPED,   ///< AXI writer is unable to accept input data
    AID_SW_FAULT_FIT_MCFE_AXI_WRITER_WXACT_OSTAND,    ///< The outstanding transaction response limit has been reached
    AID_SW_FAULT_FIT_MCFE_AXI_WRITER_WMAXWAIT,        ///< Timeout waiting for WREADY after WVALID raised
    AID_SW_FAULT_FIT_MCFE_SERIALIZER_OUTPUT_OVERFLOW, ///< Raised if the ready signal is low when valid_o is high
    AID_SW_FAULT_FIT_MCFE_SERIALIZER_UNSUPPORTED_FMT, ///< Configured data width is out of range
    AID_SW_FAULT_FIT_MCFE_DUAL_LINE_NOT_SUPPORTED,    ///< Dual line mode is active
    AID_SW_FAULT_FIT_RECOVERY_FLOW_FAILED,            ///< Raised if the post test recovery fails (timeout)
    AID_FAULT_MAX,                                    ///< Number of items in this enum.
    AID_MODSTATUS_STARTED ,    ///< Module has started.
    AID_MODSTATUS_NOT_AVAILABLE,  ///< Module is not available (failed to start, etc.)
    AID_MODSTATUS_NOT_CONFIGURED, ///< Module has not been configured but has been invoked. Make sure the respective
                                  ///< module has been started before a callback for that module is invoked.
    AID_MODSTATUS_TEST_DONE,      ///< Module test has been done.

    AID_MODSTATUS_MAX, ///< Number of elements in this enumeration.
} aid_fault_t;

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_FAULT_H*/
