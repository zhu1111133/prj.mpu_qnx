/*
* Copyright (c) 2023 Horizon Robotics Co., Ltd. All rights reserved
*  \file   media_codec_H265_j6.cpp
*  \brief  test codec api
*  \author jinkai.shen
*  \date   2023.09.20
*/

//#include <gmock/gmock.h>
#include "gtest/gtest.h"
#include "CLI11.hpp"
#include "common.h"

#include <unistd.h>
#include <iostream>

using namespace ::testing;

#define TAG "[MediaCodecTest]"
#define MAX_GETOPT_OPTIONS 100

char g_mc_input_dir[MAX_FILE_PATH];
char g_mc_output_dir[MAX_FILE_PATH];

char g_mc_output_file[MAX_FILE_PATH];
char g_mc_output_file_1[MAX_FILE_PATH];
char g_mc_output_file_2[MAX_FILE_PATH];
char g_mc_output_file_3[MAX_FILE_PATH];
char g_mc_output_file_4[MAX_FILE_PATH];
char g_mc_output_file_5[MAX_FILE_PATH];
char g_mc_output_file_6[MAX_FILE_PATH];
char g_mc_input_file[MAX_FILE_PATH];
char g_mc_md5[MAX_FILE_PATH];

// input dir
std::string StringinputDir;
std::string StringOutputDir;
std::string StringOutputFile;
std::string StringOutputFile1;
std::string StringOutputFile2;
std::string StringOutputFile3;
std::string StringOutputFile4;
std::string StringOutputFile5;
std::string StringOutputFile6;
std::string StringInputFile;
std::string Stringmd5;

int32_t g_mc_need_flush = 0;
int32_t g_mc_test_start_time = 0;
int32_t g_mc_need_dump = 0;
// Test debug info
int32_t g_mc_test_debug_info = 0;
// Default input image width size
int32_t g_mc_pic_width = 3840;
// Default input image height size
int32_t g_mc_pic_height = 2160;
// Default test case duration, which is used only for stability
int32_t g_mc_test_time = 5; 
// whether to use camera
int32_t g_mc_camera_on = 0;
//0, 90, 180, 270
int32_t g_mc_pic_rotate = 0; 
// 0: h265; 1: h264; 2: flac; 3: aac; 4: adpcm; 5: g726; 6: alaw 7: mulaw 8: mjpeg 9: jpeg
int32_t g_mc_CodecId = 0;
int32_t g_mc_Codec_Id = -1;
// priority
int32_t g_mc_priority = 0;
// thread number
int32_t g_mc_thread_num = 4; 
// fork num
int32_t g_mc_fork_num = 4;
// test loop num, for stability
int32_t g_mc_test_loop = 0; 
// Test recharge pym
int32_t g_mc_test_pym = 0;
// Test recharge gdc
int32_t g_mc_test_gdc = 0;
// Test recharge gdc
int32_t g_mc_test_stitch = 0;
// Specify the frame number that MediaCodec should receive
int32_t g_mc_receive_frame = 0;
// skip pic num
int32_t g_mc_skip_pic_num = -1;
// External parameters passed to the test case
int32_t g_mc_exter_param = 0;
// Specify the feeding mode of bitstream
int32_t g_mc_feed_mode = -1;
// The number of input FrameBuffer
int32_t g_mc_frame_buf_count = 5;
// Audio sample format
int32_t g_mc_sample_fmt = -1;
// Specify encoder or decoder, 0:decoder, 1:encoder
int32_t g_mc_encoder = 1;
// Audio sample rate
int32_t g_mc_sample_rate = -1;
// enable get userdata
int32_t g_mc_enable_get_userdata = 0;
// Audio channel layout.
int32_t g_mc_channel_layout = -1;
// Number of audio channels
int32_t g_mc_channels = 0;
// AAC profile
int32_t g_mc_aac_enc_profile = 0;
int32_t g_mc_aac_enc_type = 0;
// Number of encoded audio packet. It's used as a output buffer cache.
int32_t g_mc_packet_count = 5;
// Compression level
int32_t g_mc_compression_level = 0;
// It's the output buffer size in internal_frame_size unit
int32_t g_mc_frame_cache_size = 0;
// The size of audio packet
int32_t g_mc_packet_buf_size = 0;
// VPU/JPU can rotate counterclockwise incoming pictures before starting the ecode process. The decode process doesn't support rotation.
int32_t g_mc_rot_degree = 0;                                // JPEG parmas
// VPU/JPU can mirror incoming pictures before starting the ecode process. The decode process doesn't support mirror operation
int32_t g_mc_mir_direction = 0;
// Specify the count of bitstream buffers
int32_t g_mc_bitstream_buf_count = 5;
// Specify the size of bitstream buffers
int32_t g_mc_bitstream_buf_size = 0;        //1024*1024*10
// VPU generates frame_cropping_flag syntax in the SPS header
int32_t g_mc_frame_cropping_flag = 0;
// Set user pts. Using user frame buffer pts to set the stream pts.
int32_t g_mc_enable_user_pts = 0;
// The value specifies that MediaCodec should using exteranl input frame buffer
int32_t g_mc_external_frame_buf = 0;
// JPU can crop decoded picture
int32_t g_mc_frame_crop_enable = 0;
// This crop width size
int32_t g_mc_cropRect_Width = 0;
// This crop height size
int32_t g_mc_cropRect_Height = 0;
// This crop x size
int32_t g_mc_crop_rect_x_pos = 0;
// This crop y size
int32_t g_mc_crop_rect_y_pos = 0;
// It enables wave-front parallel processing
int32_t g_mc_wpp_enable = 0; 
// bit form
int32_t g_mc_extended_sequential = 0;
// It enables wave-front parallel processing
int32_t g_mc_main_still_picture_profile_enable = 0;
// It enables wave-front parallel processing
int32_t g_mc_h265_level = 0;
// It enables wave-front parallel processing
int32_t g_mc_h265_tier = 0;
// It enables wave-front parallel processing
int32_t g_mc_transform_skip_enabled_flag = 1;
// It enables wave-front parallel processing
int32_t g_mc_lossless_mode = 0;
// It enables wave-front parallel processing
int32_t g_mc_tmvp_enable = 1;
// Define the H264 profile
int32_t g_mc_h264_profile = 0;
// Define the H264 level
int32_t g_mc_h264_level = 0;
// I frame interval
int32_t g_mc_intra_period = 28;
// A quantization parameter of intra picture
int32_t g_mc_intra_qp = 0;
// The target frame rate of the encoded data in fps
int32_t g_mc_frame_rate = 30;
// Enables or disables QP map
int32_t g_mc_qp_map_enable = 0;
int32_t g_mc_mode = -1;
// Support frame reordering. That is, the coded order may be different from the presentation order of the corresponding frames.The valid numbers are as follows
int32_t g_mc_reorder_enable = 1;
// Support bandwidth optimization feature which allows VPU to skip writing compressed format of non-reference pictures or linear format of non-display pictures to the frame buffer for BW saving reason.The valid numbers are as follows.
int32_t g_mc_bandwidth_Opt = 1;
// Skip frame function enable and operation mode The valid numbers are as follows.
int32_t g_mc_skip_mode = 0;
// Handle CRA picture as BLA. It skips RASL pictures followd by CRA pictures.
int32_t g_mc_cra_as_bla = 0;
// Set the mode of temporal ID selection.The valid numbers are as follows.
int32_t g_mc_dec_temporal_id_mode = 0;
// If temporal_id_dec_mode is 0, thie field is used as an absolute target temporal id(TARGET_DEC_TEMP_ID_PLUS1)
int32_t g_mc_target_dec_temporal_id_plus1 = 1;
// The value specifies that MediaCodec should using exteranl input bitstream buffer
int32_t g_mc_external_bitstream_buf = 0;
// Specifies the initial QP by user. If this value is smaller than 0 or larger than 51, the initial QP is decided by F/W.
int32_t g_mc_initial_rc_qp = 63;
// Specifies the size of the VBV buffer in msec
int32_t g_mc_vbv_buffer_size = 3000;
// The rate control can work in frame level and MB level
int32_t g_mc_ctu_level_rc_enalbe = 0;
// A minimum QP of I picture for rate control
int32_t g_mc_min_qp_I = 8;
int32_t g_mc_max_qp_I = 51;
int32_t g_mc_min_qp_P = 8;
int32_t g_mc_max_qp_P = 51;
int32_t g_mc_min_qp_B = 8;
int32_t g_mc_max_qp_B = 51;
// Enables or disables CU QP derivation based on CU variance.
int32_t g_mc_hvs_qp_enable = 1;
// A QP scaling factor for subCTU QP adjustment when hvs_qp_enable is 1
int32_t g_mc_hvs_qp_scale = 2;
// Specifies maximum delta QP of HVS QP
int32_t g_mc_max_delta_qp = 10;
// A force picture quantization parameter for I picture
int32_t g_mc_force_qp_I = 0;
int32_t g_mc_force_qp_P = 0;
int32_t g_mc_force_qp_B = 0;
int32_t g_mc_mb_level_rc_enalbe = 0;
// Specify the qp map
int32_t g_mc_qp_map_array = 0;
int32_t g_mc_qp_map_array_count = 0;
int32_t g_mc_test_pixfmt = 0;
int32_t g_mc_decoding_refresh_type = 2;
// performance test
int32_t g_mc_performance = 0;
//fps check
int32_t g_mc_checkfps = 0;
// stability test
int32_t g_mc_stabilityTest = 0;
// async test
int32_t g_mc_asyncTest = 0;
// poll test
int32_t g_mc_poll_test = 0;
// gop
int32_t g_mc_gop_preset_idx = 2;
int32_t g_mc_custom_gop_size = 1;
int32_t g_mc_pic_type = 0;
int32_t g_mc_poc_offset = 0;
int32_t g_mc_pic_qp = 30;
int32_t g_mc_num_ref_picL0 = 0;
int32_t g_mc_ref_pocL0 = 0;
int32_t g_mc_ref_pocL1 = 0;
int32_t g_mc_temporal_id = 0;

// jpeg
int32_t g_mc_quality_factor = 50;
int32_t g_mc_restart_interval = 0;
int32_t g_mc_huff_table_valid = 0;
int32_t g_mc_sleep_flag = 0;
int32_t g_mc_quant_table_flag = 0;
int32_t g_mc_quant_table_value = 0;

// the ROI average QP.
int32_t g_mc_averageQp = 0;

// Insert user data.
int32_t g_mc_insert_userData_num = -1;

int32_t g_mc_req_idr_num = -1;

float g_mc_bit_rate = 5000.0; //kbps
int32_t g_mc_test_12bit = 0;

int32_t g_mc_sample_adaptive_offset_enabled_flag = 1;
char mGlobalpcie[MAX_FILE_PATH];
std::string Stringpcie;

// force_header
int32_t g_mc_force_header = 0;

// enable idr
int32_t g_mc_enable_idr = 1;

// Define the parameters of longterm reference mode
uint32_t g_mc_use_longterm = 0;
uint32_t g_mc_longterm_pic_period = 0;
uint32_t g_mc_longterm_pic_using_period = 0;

// Define the parameters of H264/H265 intra refresh.
int32_t g_mc_intra_refresh_mode = 0;
uint32_t g_mc_intra_refresh_arg = 0;

// Define the parameter of deblocking filter
int32_t g_mc_slice_beta_offset_div2 = 0;
int32_t g_mc_disable_deblocking_filter_idc = 0;
int32_t g_mc_slice_alpha_c0_offset_div2 = 0;
int32_t g_mc_slice_deblocking_filter_disabled_flag = 0;
int32_t g_mc_slice_tc_offset_div2 = 0;
int32_t g_mc_slice_loop_filter_across_slices_enabled_flag = 1;

// Define the parameter of h264 entropy coding
uint32_t g_mc_entropy_coding_mode = 1;

//VUI Timeing parameter
int32_t g_mc_fixed_frame_rate_flag = 0;
int32_t g_mc_aspect_ratio_info_present_flag = 0;
int32_t g_mc_aspect_ratio_idc = 1;
int32_t g_mc_sar_width = 1;
int32_t g_mc_sar_height = 1;
int32_t g_mc_overscan_info_present_flag = 0;
int32_t g_mc_overscan_appropriate_flag = 0;
int32_t g_mc_video_signal_type_present_flag = 0;
int32_t g_mc_video_format = 0;
int32_t g_mc_video_full_range_flag = 0;
int32_t g_mc_colour_description_present_flag = 0;
int32_t g_mc_colour_primaries = 0;
int32_t g_mc_transfer_characteristics = 0;
int32_t g_mc_matrix_coefficients = 0;
int32_t g_mc_vui_timing_info_present_flag = 0;
int32_t g_mc_vui_num_units_in_tick = 1000;
int32_t g_mc_vui_time_scale = 0;
int32_t g_mc_vui_fixed_frame_rate_flag = 1;
int32_t g_mc_vui_poc_proportional_to_timing_flag = 0;
int32_t g_mc_vui_num_ticks_poc_diff_one_minus1 = 0;
int32_t g_mc_bitstream_restriction_flag = 0;

// Define the parameters of longterm reference mode
int32_t g_mc_h264_slice_mode = 0;
int32_t g_mc_h264_slice_arg = 0;
int32_t g_mc_h265_independent_slice_mode = 0;
int32_t g_mc_h265_independent_slice_arg = 0;
int32_t g_mc_h265_dependent_slice_mode = 0;
int32_t g_mc_h265_dependent_slice_arg = 0;
uint32_t g_mc_mjpeg_slice_height = 0;

// Define the parameters of h264/h265 smart backgroud encoding
int32_t g_mc_bg_detect_enable = 0;
int32_t g_mc_bg_threshold_diff = 8;
int32_t g_mc_bg_threshold_mean_diff = 1;
int32_t g_mc_bg_lambda_qp = 32;
int32_t g_mc_bg_delta_qp = 3;
int32_t g_mc_s2fme_disable = 0;

// h265 pred unit params
uint32_t g_mc_intra_nxn_enable = 1;
int32_t g_mc_constrained_intra_pred_flag = 0;
int32_t g_mc_strong_intra_smoothing_enabled_flag = 0;
int32_t g_mc_max_num_merge = 2;

// h264 transform params
int32_t g_mc_transform_8x8_enable = 0;
int32_t g_mc_chroma_cb_qp_offset = 0;
int32_t g_mc_chroma_cr_qp_offset = 0;
int32_t g_mc_user_scaling_list_enable = 0;
int32_t g_mc_scaling_list_4x4 = 0;
int32_t g_mc_scaling_list_8x8 = 0;
int32_t g_mc_scaling_list_16x16 = 0;
int32_t g_mc_scaling_list_32x32 = 0;
int32_t g_mc_scaling_list_dc_16x16 = 0;
int32_t g_mc_scaling_list_dc_32x32 = 0;

// Define the parameters of H264/H265 ROI encoding
int32_t g_mc_roi_enable = 0;
int32_t g_mc_roi_map_array = 0;
int32_t g_mc_roi_map_array_count = 0;
int32_t g_mc_roi_mode = 0;
int32_t g_mc_roi_idx = 0;
int32_t g_mc_roi_val = 0;
int32_t g_mc_roi_delta_qp = 3;

// Define the parameters of block encoding mode decision.
int32_t g_mc_mode_decision_enable = 0;
int32_t g_mc_pu04_delta_rate = 0;
int32_t g_mc_pu08_delta_rate = 0;
int32_t g_mc_pu16_delta_rate = 0;
int32_t g_mc_pu32_delta_rate = 0;
int32_t g_mc_pu04_intra_planar_delta_rate = 0;
int32_t g_mc_pu04_intra_dc_delta_rate = 0;
int32_t g_mc_pu04_intra_angle_delta_rate = 0;
int32_t g_mc_pu08_intra_planar_delta_rate = 0;
int32_t g_mc_pu08_intra_dc_delta_rate = 0;
int32_t g_mc_pu08_intra_angle_delta_rate = 0;
int32_t g_mc_pu16_intra_planar_delta_rate = 0;
int32_t g_mc_pu16_intra_dc_delta_rate = 0;
int32_t g_mc_pu16_intra_angle_delta_rate = 0;
int32_t g_mc_pu32_intra_planar_delta_rate = 0;
int32_t g_mc_pu32_intra_dc_delta_rate = 0;
int32_t g_mc_pu32_intra_angle_delta_rate = 0;
int32_t g_mc_cu08_intra_delta_rate = 0;
int32_t g_mc_cu08_inter_delta_rate = 0;
int32_t g_mc_cu08_merge_delta_rate = 0;
int32_t g_mc_cu16_intra_delta_rate = 0;
int32_t g_mc_cu16_inter_delta_rate = 0;
int32_t g_mc_cu16_merge_delta_rate = 0;
int32_t g_mc_cu32_intra_delta_rate = 0;
int32_t g_mc_cu32_inter_delta_rate = 0;
int32_t g_mc_cu32_merge_delta_rate = 0;

// video 3dnr enc params
uint32_t g_mc_nr_y_enable = 0;
uint32_t g_mc_nr_cb_enable = 0;
uint32_t g_mc_nr_cr_enable = 0;
uint32_t g_mc_nr_est_enable = 0;
uint32_t g_mc_nr_intra_weightY = 7;
uint32_t g_mc_nr_intra_weightCb = 7;
uint32_t g_mc_nr_intra_weightCr = 7;
uint32_t g_mc_nr_inter_weightY = 4;
uint32_t g_mc_nr_inter_weightCb = 4;
uint32_t g_mc_nr_inter_weightCr = 4;
uint32_t g_mc_nr_noise_sigmaY = 0;
uint32_t g_mc_nr_noise_sigmaCb = 0;
uint32_t g_mc_nr_noise_sigmaCr = 0;

//default cfg
std::string StringDefaultCfgFileSource;
std::string StringDefaultCfgFileDest;
std::string StringDefaultCfgCommand;
// default cfg file
char mGlobalDefaultCfgFileSource[MAX_FILE_PATH];
char mGlobalDefaultCfgFileDest[MAX_FILE_PATH];
char mGlobalDefaultCfgCommand[MAX_FILE_PATH];


// whether to use crop
bool g_mc_crop = FALSE;
// whether to use logterm
bool g_mc_longterm = FALSE;
// whether to use intra refresh
bool g_mc_intra_refresh = FALSE;
// whether to use deblk filter
bool g_mc_deblk_filter = FALSE;
// whether to use sao
bool g_mc_sao_flag = FALSE;
// whether to use entropy
bool g_ms_entropy_flag = FALSE;
// whether to use vui timing
bool g_mc_vui_timing_flag = FALSE;
// whether to use vui timing
bool g_mc_config_vui_flag = FALSE;
// whether to use slice
bool g_mc_slice_flag = FALSE;
// whether to use smartbg
bool g_mc_smart_bg_flag = FALSE;
// whether to use intra pred
bool g_mc_intra_pred_flag = FALSE;
// whether to use pred unit
bool g_mc_pred_unit_flag = FALSE;
// whether to use transform
bool g_mc_transform_flag = FALSE;
// whether to use roi
bool g_mc_roi_flag = FALSE;
// whether to use mode decision
bool g_mc_mode_decision = FALSE;
// whether to use 3dnr enc
bool g_mc_3dnr_enc_flag = FALSE;
// whether to use force header
bool g_mc_force_header_flag = FALSE;
// whether to use enable idr
bool g_mc_enable_idr_flag = FALSE;
// whether to use default cfg
bool mGlobalDefaultCfgFlag = FALSE;
// whether to use average qp
bool g_mc_averageQp_flag = FALSE;
// whether to use insert userdata
bool g_mc_insert_userdata_flag = FALSE;
// whether to req idr num
bool g_mc_req_idr_num_flag = FALSE;
//
bool g_mc_vlc_buf_listener_flag = FALSE;

// Muxer 
int32_t g_mx_video_codec_id = -1;
int32_t g_mx_audio_id = -1;
int32_t g_mx_width = 0;
int32_t g_mx_height = 0;
int32_t g_mx_subtitle = 0;
int32_t g_mx_bit_rate = 0;
int32_t g_mx_frame_rate = 0;
int32_t g_mx_intra_period = 0;
int32_t g_mx_sample_fmt = -1;
int32_t g_mx_sample_rate = -1;
int32_t g_mx_channel_layout = -1;
int32_t g_mx_channels = 0;
int32_t g_mx_thread_num = 1;
int32_t g_mx_pipeline_num = 1;
std::string mvpm_cfg_file;
std::string mvin_cfg_file;
std::string mOutputFile;
std::string mInputVideoFile;
std::string mInputAudioFile;
char* vpm_cfg_file;
char* vin_cfg_file;
char* kOutputFile;
char* kInputVideoFile;
char* kInputAudioFile;
int32_t g_mx_cam_index = 1;
int32_t g_mx_run_time = 10;
int32_t g_mx_loop_api_test = 0;
int32_t g_mx_probe_normal = 0;
uint32_t g_mx_fps;
int32_t g_mx_stability_test = 0;


int main(int argc, char* argv[]) {
    ::testing::InitGoogleTest(&argc, argv);
    
    CLI::App app{"Codec parames description"};
    app.add_option("--output_dir", StringOutputDir, "An output prefix path");
    app.add_option("--input_dir", StringinputDir,  "An input prefix path");
    app.add_option("--output_file", StringOutputFile, "An output file path");
    app.add_option("--output_file1", StringOutputFile1, "An output file path");
    app.add_option("--output_file2", StringOutputFile2, "An output file path");
    app.add_option("--output_file3", StringOutputFile3, "An output file path");
    app.add_option("--output_file4", StringOutputFile4, "An output file path");
    app.add_option("--output_file5", StringOutputFile5, "An output file path");
    app.add_option("--output_file6", StringOutputFile6, "An output file path");
    app.add_option("--input_file", StringInputFile, "An input file path");
    app.add_option("--md5", Stringmd5, "An output file md5 value");
    app.add_option("--pic_width", g_mc_pic_width, "Input picture width, [256, 8192]");
    app.add_option("--pic_height", g_mc_pic_height, "Input picture height, [128, 8192]");
    app.add_option("--test_time", g_mc_test_time, "Specify the test time duration, (0, )");
    app.add_option("--test_loop",  g_mc_test_loop, "Specify the number of test durations , (0, )");
    app.add_option("--test_camera",  g_mc_camera_on, "Specify the real camera sensor for smoke test, 0:off, 1:on");
    app.add_option("--test_rotate", g_mc_pic_rotate, "Specify the encoding rotate of real camera sensor for smoke test, [0, 90, 180, 270]");
    app.add_option("--test_codec", g_mc_CodecId, "Specify the encoding codec id, 0:h265, 1:h264, 8:mjpeg, 9:jpeg");
    app.add_option("--test_thread", g_mc_thread_num, "Specify the test thread number for stability test, (0, 32].");
    app.add_option("--pcie_transfer", Stringpcie, "Over pcie transmission");
    app.add_option("--test_pym", g_mc_test_pym, "decoding to pym");
    app.add_option("--test_gdc", g_mc_test_gdc, "decoding to gdc");
    app.add_option("--test_stitch", g_mc_test_stitch, "decoding to stitch");
    app.add_option("--enable_get_userdata", g_mc_enable_get_userdata, "enable get userdata");
    app.add_option("--receive_frame", g_mc_receive_frame, "receive frame");
    app.add_option("--skip_pic_num", g_mc_skip_pic_num, "skip pic num");
    app.add_option("--performance", g_mc_performance, "performance test");
    app.add_option("--checkfps", g_mc_checkfps, "checkfps test");
    app.add_option("--stabilityTest", g_mc_stabilityTest, "stability test");
    app.add_option("--asyncTest", g_mc_asyncTest, "async test");
    app.add_option("--pollTest", g_mc_poll_test, "poll test");
    app.add_option("--set_config_before_config", g_mc_test_debug_info, "set config befor init config");
    app.add_option("--priority", g_mc_priority, "");
    app.add_option("--need_dump", g_mc_need_dump, "when md5 value is corrent, while need to dump picture, default no");
    app.add_option("--start_time", g_mc_test_start_time, "test start time");
    app.add_option("--need_flush", g_mc_need_flush, "test need flush first");

    app.add_option("--test_pixfmt", g_mc_test_pixfmt, "Specify the yuv pixel fmt, 0:yuv420p, 1:nv12, 2:nv21");
    app.add_option("--bit_rate",g_mc_bit_rate, "Specify the bitrate(kbps), such as 5000.0");
    app.add_option("--test_12bit", g_mc_test_12bit, "Specify the 12 bit, 0:8bit, 1:12bit");
    app.add_option("--exter_param", g_mc_exter_param, "External parameters passed to the test case");
    app.add_option("--test_encoder", g_mc_encoder, "Specify encoder or decoder, 0:decoder, 1:encoder");
    app.add_option("--test_fork", g_mc_fork_num, "Number of parallel processes");
    app.add_option("--packet_count", g_mc_packet_count, "Number of encoded audio packet. It's used as a output buffer cache");
    app.add_option("--frame_buf_count", g_mc_frame_buf_count, "The number of input FrameBuffer");
    app.add_option("--sample_fmt", g_mc_sample_fmt, "Audio sample format");
    app.add_option("--sample_rate", g_mc_sample_rate, "Audio sample rate");
    app.add_option("--channel_layout", g_mc_channel_layout, "Audio sample layout");
    app.add_option("--channels", g_mc_channels, "Number of audio channels. It's related with channel layout");
    app.add_option("--aac_enc_profile", g_mc_aac_enc_profile, "AAC profile");
    app.add_option("--aac_enc_type", g_mc_aac_enc_type, "AAC data type");
    app.add_option("--compression_level", g_mc_compression_level, "Compression level");
    app.add_option("--codec_id", g_mc_Codec_Id, "Specify the codec type");
    app.add_option("--frame_cache_size", g_mc_frame_cache_size, "It's the output buffer size in internal_frame_size unit");
    app.add_option("--packet_buf_size", g_mc_packet_buf_size, "The size of audio packet");
    app.add_option("--feed_mode", g_mc_feed_mode, "Specify the feeding mode of bitstream");
    app.add_option("--rot_degree", g_mc_rot_degree, "VPU/JPU can rotate counterclockwise incoming pictures before starting the ecode process. The decode process doesn't support rotation.");
    app.add_option("--mir_direction", g_mc_mir_direction, "VPU/JPU can mirror incoming pictures before starting the ecode process. The decode process doesn't support mirror operation");
    app.add_option("--bitstream_buf_count", g_mc_bitstream_buf_count, "Specify the count of bitstream buffers");
    app.add_option("--bitstream_buf_size", g_mc_bitstream_buf_size, "Specify the size of bitstream buffers");
    app.add_option("--frame_cropping_flag", g_mc_frame_cropping_flag, "VPU generates frame_cropping_flag syntax in the SPS header");
    app.add_option("--enable_user_pts", g_mc_enable_user_pts, "Set user pts. Using user frame buffer pts to set the stream pts.");
    app.add_option("--external_frame_buf", g_mc_external_frame_buf, "The value specifies that MediaCodec should using exteranl input frame buffer");
    app.add_option("--frame_crop_enable", g_mc_frame_crop_enable, "JPU can crop decoded picture");
    
    // h265 enc_config_t
    app.add_option("--main_still_picture_profile_enable", g_mc_main_still_picture_profile_enable, "It enables wave-front parallel processing");
    app.add_option("--h265_level", g_mc_h265_level, "It enables wave-front parallel processing");
    app.add_option("--h265_tier", g_mc_h265_tier, "It enables wave-front parallel processing");
    app.add_option("--transform_skip_enabled_flag", g_mc_transform_skip_enabled_flag, "It enables wave-front parallel processing");
    app.add_option("--lossless_mode", g_mc_lossless_mode, "It enables wave-front parallel processing");
    app.add_option("--tmvp_enable", g_mc_tmvp_enable, "It enables wave-front parallel processing");
    app.add_option("--wpp_enable", g_mc_wpp_enable, "It enables wave-front parallel processing");
    app.add_option("--extended_sequential", g_mc_extended_sequential, "It enables bit form");
    // h264 enc_config_t
    app.add_option("--h264_profile", g_mc_h264_profile, "Define the H264 profile.");
    app.add_option("--h264_level", g_mc_h264_level, "Define the H264 level");
    
    app.add_option("--mode", g_mc_mode, "Rate control mode");
    app.add_option("--intra_period", g_mc_intra_period, "I frame interval");
    app.add_option("--intra_qp", g_mc_intra_qp, "A quantization parameter of intra picture");
    app.add_option("--frame_rate", g_mc_frame_rate, "The target frame rate of the encoded data in fps");
    app.add_option("--qp_map_enable", g_mc_qp_map_enable, "Enables or disables QP map.");
    app.add_option("--reorder_enable", g_mc_reorder_enable, "Support frame reordering. That is, the coded order may be different from the presentation order of the corresponding frames.The valid numbers are as follows.");
    app.add_option("--bandwidth_Opt", g_mc_bandwidth_Opt, "Support bandwidth optimization feature which allows VPU to skip writing compressed format of non-reference pictures or linear format of non-display pictures to the frame buffer for BW saving reason.The valid numbers are as follows.");
    app.add_option("--skip_mode", g_mc_skip_mode, "Skip frame function enable and operation mode The valid numbers are as follows.");
    app.add_option("--cra_as_bla", g_mc_cra_as_bla, "Handle CRA picture as BLA. It skips RASL pictures followd by CRA pictures.");
    app.add_option("--dec_temporal_id_mode", g_mc_dec_temporal_id_mode, "Set the mode of temporal ID selection.The valid numbers are as follows.");
    app.add_option("--target_dec_temporal_id_plus1", g_mc_target_dec_temporal_id_plus1, "If temporal_id_dec_mode is 0, thie field is used as an absolute target temporal id(TARGET_DEC_TEMP_ID_PLUS1)");
    app.add_option("--external_bitstream_buf", g_mc_external_bitstream_buf, "The value specifies that MediaCodec should using exteranl input bitstream buffer");
    app.add_option("--initial_rc_qp", g_mc_initial_rc_qp, "Specifies the initial QP by user. If this value is smaller than 0 or larger than 51, the initial QP is decided by F/W.");
    app.add_option("--vbv_buffer_size", g_mc_vbv_buffer_size, "Specifies the size of the VBV buffer in msec");
    app.add_option("--mb_level_rc_enalbe", g_mc_mb_level_rc_enalbe, "The rate control can work in frame level and MB level");
    app.add_option("--ctu_level_rc_enalbe", g_mc_ctu_level_rc_enalbe, "The rate control can work in frame level and ctu level.");
    app.add_option("--min_qp_I", g_mc_min_qp_I, "A minimum QP of I picture for rate control");
    app.add_option("--max_qp_I", g_mc_max_qp_I, "A maximum QP of I picture for rate control");
    app.add_option("--min_qp_P", g_mc_min_qp_P, "A minimum QP of P picture for rate control");
    app.add_option("--max_qp_P", g_mc_max_qp_P, "A maximum QP of P picture for rate control");
    app.add_option("--min_qp_B", g_mc_min_qp_B, "A minimum QP of B picture for rate control");
    app.add_option("--max_qp_B", g_mc_max_qp_B, "A maximum QP of B picture for rate control");
    app.add_option("--hvs_qp_enable", g_mc_hvs_qp_enable, "Enables or disables CU QP derivation based on CU variance.");
    app.add_option("--hvs_qp_scale", g_mc_hvs_qp_scale, "A QP scaling factor for subCTU QP adjustment when hvs_qp_enable is 1.");
    app.add_option("--max_delta_qp", g_mc_max_delta_qp, "Specifies maximum delta QP of HVS QP.");
    app.add_option("--force_qp_I", g_mc_force_qp_I, "A force picture quantization parameter for I picture.");
    app.add_option("--force_qp_P", g_mc_force_qp_P, "A force picture quantization parameter for P picture.");
    app.add_option("--force_qp_B", g_mc_force_qp_B, "A force picture quantization parameter for B picture.");
    app.add_option("--qp_map_array", g_mc_qp_map_array, "Specify the qp map.");
    app.add_option("--qp_map_array_count", g_mc_qp_map_array_count, "Specify the qp map number.");
    app.add_option("--decoding_refresh_type", g_mc_decoding_refresh_type, "Specify the qp map number.");
    
    // GOP
    app.add_option("--gop_preset_idx", g_mc_gop_preset_idx, "A GOP structure preset option.");
    app.add_option("--custom_gop_size", g_mc_custom_gop_size, "The size of custom GOP.");
    app.add_option("--pic_type", g_mc_pic_type, "A picture type of Nth picture in the custom GOP.");
    app.add_option("--poc_offset", g_mc_poc_offset, "A POC of Nth picture in the custom GOP.");
    app.add_option("--pic_qp", g_mc_pic_qp, "A quantization parameter of Nth picture in the custom GOP.");
    app.add_option("--num_ref_picL0", g_mc_num_ref_picL0, "The number of reference L0 of Nth picture in the custom GOP.");
    app.add_option("--ref_pocL0", g_mc_ref_pocL0, "A POC of reference L0 of Nth picture in the custom GOP.");
    app.add_option("--ref_pocL1", g_mc_ref_pocL1, "A POC of reference L1 of Nth picture in the custom GOP.");
    app.add_option("--temporal_id", g_mc_temporal_id, "A temporal ID of Nth picture in the custom GOP.");

    // jpeg enc_config_t
    app.add_option("--quality_factor", g_mc_quality_factor, "This quality factor");
    app.add_option("--restart_interval", g_mc_restart_interval, "This restart interval");
    app.add_option("--huff_table_valid", g_mc_huff_table_valid, "This huff table valid");
    app.add_option("--sleep_flag", g_mc_sleep_flag, "This sleep flag");
    app.add_option("--quant_table_flag", g_mc_quant_table_flag, "This quant table flag");
    app.add_option("--quant_table_value", g_mc_quant_table_value, "This quant table flag");

    auto crop = app.add_subcommand("crop", "frame crop enable");
    if (crop) {
        crop->add_option("--crop_rect_width", g_mc_cropRect_Width, "This crop width size");
        crop->add_option("--crop_rect_height", g_mc_cropRect_Height, "This crop height size");
        crop->add_option("--crop_rect_x_pos", g_mc_crop_rect_x_pos, "This crop x size");
        crop->add_option("--crop_rect_y_pos", g_mc_crop_rect_y_pos, "This crop y size");
    }

    auto longterm = app.add_subcommand("longterm", "Define the parameters of longterm reference mode");
    if (longterm) {
        longterm->add_option("--use_longterm", g_mc_use_longterm, "It enables long-term reference mode.");
        longterm->add_option("--longterm_pic_period", g_mc_longterm_pic_period, "It specifies the period of long-term reference picture.");
        longterm->add_option("--longterm_pic_using_period", g_mc_longterm_pic_using_period, "It specifies the period of using long-term reference picture.");
    }

    auto intra_refresh = app.add_subcommand("intra_refresh", "Define the parameters of H264/H265 intra refresh");
    if (intra_refresh) {
        intra_refresh->add_option("--intra_refresh_mode", g_mc_intra_refresh_mode, "An intra refresh mode, only applied in H264/H265.");
        intra_refresh->add_option("--intra_refresh_arg", g_mc_intra_refresh_arg, "It specifies an intra MB or CTU refresh interval.");
    }

    auto deblk_filter = app.add_subcommand("deblk_filter", "Define the parameter of deblocking filter.");
    if (deblk_filter) {
        deblk_filter->add_option("--slice_beta_offset_div2", g_mc_slice_beta_offset_div2, "It's changable PPS parameters.");
        // H264
        deblk_filter->add_option("--disable_deblocking_filter_idc", g_mc_disable_deblocking_filter_idc, "It's changable PPS parameters.");
        deblk_filter->add_option("--slice_alpha_c0_offset_div2", g_mc_slice_alpha_c0_offset_div2, "It's changable PPS parameters.");
        // H265
        deblk_filter->add_option("--slice_deblocking_filter_disabled_flag", g_mc_slice_deblocking_filter_disabled_flag, "It's changable PPS parameters.");
        deblk_filter->add_option("--slice_tc_offset_div2", g_mc_slice_tc_offset_div2, "It's changable PPS parameters.");
        deblk_filter->add_option("--slice_loop_filter_across_slices_enabled_flag", g_mc_slice_loop_filter_across_slices_enabled_flag, "It's changable PPS parameters.");
    }

    auto Sao = app.add_subcommand("sao", "Define the parameter of h265 sample adaptive offset (SAO)");
    if (Sao) {
        Sao->add_option("--sample_adaptive_offset_enabled_flag", g_mc_sample_adaptive_offset_enabled_flag, "It applies the sample adaptive offset process to the reconstructed picture after the deblocking filter process.");
    }
    auto entropy = app.add_subcommand("entropy", "Define the parameter of h264 entropy coding.");
    if (entropy) {
        entropy->add_option("--entropy_coding_mode", g_mc_entropy_coding_mode, "It selects the entropy coding method used in the encoding process.");
    }
    auto force_header = app.add_subcommand("force_header", "Request the VPS/SPS/PPS header");
    if (force_header) {
        force_header->add_option("--force_header", g_mc_force_header, "0 : No froced header(VPS/SPS/PPS);1 : Forced header before IDR frame;2 : Forced header before I frame for H264 or forced header before CRA and IDR frame for H265");
    }
    auto enable_idr = app.add_subcommand("enable_idr", "Enable the IDR Frame");
    if (enable_idr) {
        enable_idr->add_option("--enable_idr", g_mc_enable_idr, "");
    }
    auto vui_timing = app.add_subcommand("vui_timing", "Define the parameter of h265 vui");
    if (vui_timing) {
        // H264
        vui_timing->add_option("--vui_num_units_in_tick", g_mc_vui_num_units_in_tick, "h264 vui params");
        vui_timing->add_option("--vui_time_scale", g_mc_vui_time_scale, "h264 vui params");
        vui_timing->add_option("--vui_num_ticks_poc_diff_one_minus1", g_mc_vui_num_ticks_poc_diff_one_minus1, "h264 vui params");
        // H264
        vui_timing->add_option("--fixed_frame_rate_flag", g_mc_fixed_frame_rate_flag, "Enable the IDR Frame.");
    }
    auto config_vui = app.add_subcommand("config_vui", "Define the parameter of h265 vui");
    if (config_vui) {
        config_vui->add_option("--aspect_ratio_info_present_flag", g_mc_aspect_ratio_info_present_flag, "h264 vui params");
        config_vui->add_option("--aspect_ratio_idc", g_mc_aspect_ratio_idc, "h264 vui params");
        config_vui->add_option("--sar_width", g_mc_sar_width, "h264 vui params");
        config_vui->add_option("--sar_height", g_mc_sar_height, "h264 vui params");
        config_vui->add_option("--overscan_info_present_flag", g_mc_overscan_info_present_flag, "h264 vui params");
        config_vui->add_option("--overscan_appropriate_flag", g_mc_overscan_appropriate_flag, "h264 vui params");
        config_vui->add_option("--video_signal_type_present_flag", g_mc_video_signal_type_present_flag, "h264 vui params");
        config_vui->add_option("--video_format", g_mc_video_format, "h264 vui params");
        config_vui->add_option("--video_full_range_flag", g_mc_video_full_range_flag, "h264 vui params");
        config_vui->add_option("--colour_description_present_flag", g_mc_colour_description_present_flag, "h264 vui params");
        config_vui->add_option("--colour_primaries", g_mc_colour_primaries, "h264 vui params");
        config_vui->add_option("--transfer_characteristics", g_mc_transfer_characteristics, "h264 vui params");
        config_vui->add_option("--matrix_coefficients", g_mc_matrix_coefficients, "h264 vui params");
        config_vui->add_option("--vui_timing_info_present_flag", g_mc_vui_timing_info_present_flag, "h264 vui params");
        config_vui->add_option("--vui_num_units_in_tick", g_mc_vui_num_units_in_tick, "h264 vui params");
        config_vui->add_option("--vui_time_scale", g_mc_vui_time_scale, "h264 vui params");
        config_vui->add_option("--vui_fixed_frame_rate_flag", g_mc_vui_fixed_frame_rate_flag, "h264 vui params");
        config_vui->add_option("--vui_poc_proportional_to_timing_flag", g_mc_vui_poc_proportional_to_timing_flag, "h264 vui params");
        config_vui->add_option("--vui_num_ticks_poc_diff_one_minus1", g_mc_vui_num_ticks_poc_diff_one_minus1, "h264 vui params");
        config_vui->add_option("--bitstream_restriction_flag", g_mc_bitstream_restriction_flag, "h264 vui params");
    }
    
    auto slice = app.add_subcommand("slice", "Define the parameters of H264 slice encode.");
    if (slice) {
        slice->add_option("--h264_slice_mode", g_mc_h264_slice_mode, "A slice mode for independent slice.");
        slice->add_option("--h264_slice_arg", g_mc_h264_slice_arg, "The number of MB for a slice when h264_slice_mode is set with 1.");
        slice->add_option("--h265_independent_slice_mode", g_mc_h265_independent_slice_mode, "A slice mode for independent slice.");
        slice->add_option("--h265_independent_slice_arg", g_mc_h265_independent_slice_arg, "The number of CTU for a slice when independSliceMode is set with 1.");
        slice->add_option("--h265_dependent_slice_mode", g_mc_h265_dependent_slice_mode, "A slice mode for dependent slice.");
        slice->add_option("--h265_dependent_slice_arg", g_mc_h265_dependent_slice_arg, "The number of CTU or bytes for a slice when h265_dependent_slice_mode is set with 1 or 2.");
        slice->add_option("--mjpeg_slice_height", g_mc_mjpeg_slice_height, "It specifies a slice height for slice encoding.");
    }
    auto smart_bg = app.add_subcommand("smart_bg", "Define the parameters of h264/h265 smart backgroud encoding.");
    if (smart_bg) {
        smart_bg->add_option("--bg_detect_enable", g_mc_bg_detect_enable, "It enables background detection");
        smart_bg->add_option("--bg_threshold_diff", g_mc_bg_threshold_diff, "It specifies the threshold of max difference that is used in s2me block.");
        smart_bg->add_option("--bg_threshold_mean_diff", g_mc_bg_threshold_mean_diff, "It specifies the threshold of mean difference that is used in s2me block.");
        smart_bg->add_option("--bg_lambda_qp", g_mc_bg_lambda_qp, "It specifies the minimum lambda QP value to be used in the background area.");
        smart_bg->add_option("--bg_delta_qp", g_mc_bg_delta_qp, "It specifies the difference between the lambda QP value of background and the lambda QP value of foreground.");
        smart_bg->add_option("--s2fme_disable", g_mc_s2fme_disable, "It disables s2me_fme (only for AVC encoder).");
    }
    auto intra_pred = app.add_subcommand("intra_pred", "Define the parameters of H264 intra perdiction.");
    if (intra_pred) {
        intra_pred->add_option("--constrained_intra_pred_flag", g_mc_constrained_intra_pred_flag, "h264 intra pred params");
    }
    auto pred_unit = app.add_subcommand("pred_unit", "Define the parameters of H265 prediction unit.");
    if (pred_unit) {
        pred_unit->add_option("--intra_nxn_enable", g_mc_intra_nxn_enable, "It enables intra NxN PUs in intra CUs.");
        pred_unit->add_option("--constrained_intra_pred_flag", g_mc_constrained_intra_pred_flag, "h264 intra pred params");
        pred_unit->add_option("--strong_intra_smoothing_enabled_flag", g_mc_strong_intra_smoothing_enabled_flag, "h265 pred unit params");
        pred_unit->add_option("--max_num_merge", g_mc_max_num_merge, "It specifies the number of merge candidates in RDO (0,1 or 2). HEVC only.");
    }

    auto transform = app.add_subcommand("transform", "Define the parameters of H265 prediction unit.");
    if (transform) {
        transform->add_option("--transform_8x8_enable", g_mc_transform_8x8_enable, "It enables 8x8 transform.");
        transform->add_option("--chroma_cb_qp_offset", g_mc_chroma_cb_qp_offset, "The value of chroma(Cb) QP offset.");
        transform->add_option("--chroma_cr_qp_offset", g_mc_chroma_cr_qp_offset, "The value of chroma(Cr) QP offset.");
        transform->add_option("--user_scaling_list_enable", g_mc_user_scaling_list_enable, "Enable the user scaling list.");
        transform->add_option("--scaling_list_4x4", g_mc_scaling_list_4x4, "The element is listed as follows. And each element has 16 coefficients.");
        transform->add_option("--scaling_list_8x8", g_mc_scaling_list_8x8, "The element is listed as follows. And each element has 64 coefficients.");
        transform->add_option("--scaling_list_16x16", g_mc_scaling_list_16x16, "The element is listed as follows. And each element has 64 coefficients.");
        transform->add_option("--scaling_list_32x32", g_mc_scaling_list_32x32, "The element is listed as follows. And each element has 64 coefficients.INTRA32X32_LUMA, INTER32X32_LUMA");
        transform->add_option("--scaling_list_dc_16x16", g_mc_scaling_list_dc_16x16, "The element is listed as follows. And each element has 1 coefficient.");
        transform->add_option("--scaling_list_dc_32x32", g_mc_scaling_list_dc_32x32, "The element is listed as follows. And each element has 1 coefficient.");
    }

    auto roi = app.add_subcommand("roi", "Define the parameters of H264/H265 ROI encoding.");
    if (roi) {
        roi->add_option("--roi_enable", g_mc_roi_enable, "It enable ROI encoding throughout the sequence level.");
        roi->add_option("--roi_map_array", g_mc_roi_map_array, "Specify the ROI map.");
        roi->add_option("--roi_map_array_count", g_mc_roi_map_array_count, "Specify the ROI map number.");
        roi->add_option("--roi_mode", g_mc_roi_mode, "It specifies ROI mode.");
        roi->add_option("--roi_idx", g_mc_roi_idx, "It specifies ROI index. Max 64 number roi regions are supported.");
        roi->add_option("--roi_val", g_mc_roi_val, "It specifies ROI values for CTUs in the specified region.");
        roi->add_option("--roi_delta_qp", g_mc_roi_delta_qp, "It specifies ROI Delta QP for CTU ROI map mode.");
    }
    auto mode_decision = app.add_subcommand("mode_decision", "Define the parameters of block encoding mode decision.");
    if (mode_decision) {
        mode_decision->add_option("--mode_decision_enable", g_mc_mode_decision_enable, "It enables mode decision.");
        mode_decision->add_option("--pu04", g_mc_pu04_delta_rate, "A value which is added to the total cost of 4x4 blocks");
        mode_decision->add_option("--pu08", g_mc_pu08_delta_rate, "A value which is added to the total cost of 8x8 blocks");
        mode_decision->add_option("--pu16", g_mc_pu16_delta_rate, "A value which is added to the total cost of 16x16 blocks");
        mode_decision->add_option("--pu32", g_mc_pu32_delta_rate, "A value which is added to the total cost of 32x32 blocks");
        mode_decision->add_option("--pu04_intra_planar", g_mc_pu04_intra_planar_delta_rate, "A value which is added to rate when calculating cost(=distortion + rate)");
        mode_decision->add_option("--pu04_intra_dc", g_mc_pu04_intra_dc_delta_rate, "A value which is added to rate when calculating cost(=distortion + rate)");
        mode_decision->add_option("--pu04_intra_angle", g_mc_pu04_intra_angle_delta_rate, "A value which is added to rate when calculating cost(=distortion + rate)");
        mode_decision->add_option("--pu08_intra_planar", g_mc_pu08_intra_planar_delta_rate, "A value which is added to rate when calculating cost(=distortion + rate)");
        mode_decision->add_option("--pu08_intra_dc", g_mc_pu08_intra_dc_delta_rate, "A value which is added to rate when calculating cost(=distortion + rate)");
        mode_decision->add_option("--pu08_intra_angle", g_mc_pu08_intra_angle_delta_rate, "A value which is added to rate when calculating cost(=distortion + rate)");
        mode_decision->add_option("--pu16_intra_planar", g_mc_pu16_intra_planar_delta_rate, "A value which is added to rate when calculating cost(=distortion + rate)");
        mode_decision->add_option("--pu16_intra_dc", g_mc_pu16_intra_dc_delta_rate, "A value which is added to rate when calculating cost(=distortion + rate)");
        mode_decision->add_option("--pu16_intra_angle", g_mc_pu16_intra_angle_delta_rate, "A value which is added to rate when calculating cost(=distortion + rate)");
        mode_decision->add_option("--pu32_intra_planar", g_mc_pu32_intra_planar_delta_rate, "A value which is added to rate when calculating cost(=distortion + rate)");
        mode_decision->add_option("--pu32_intra_dc", g_mc_pu32_intra_dc_delta_rate, "A value which is added to rate when calculating cost(=distortion + rate)");
        mode_decision->add_option("--pu32_intra_angle", g_mc_pu32_intra_angle_delta_rate, "A value which is added to rate when calculating cost(=distortion + rate)");
        mode_decision->add_option("--cu08_intra", g_mc_cu08_intra_delta_rate, "A value which is added to rate when calculating cost for merge CU8x8, Values[0~255]");
        mode_decision->add_option("--cu08_inter", g_mc_cu08_inter_delta_rate, "A value which is added to rate when calculating cost for merge CU8x8, Values[0~255]");
        mode_decision->add_option("--cu08_merge", g_mc_cu08_merge_delta_rate, "A value which is added to rate when calculating cost for merge CU8x8, Values[0~255]");
        mode_decision->add_option("--cu16_intra", g_mc_cu16_intra_delta_rate, "A value which is added to rate when calculating cost for merge CU16x16, Values[0~255]");
        mode_decision->add_option("--cu16_inter", g_mc_cu16_inter_delta_rate, "A value which is added to rate when calculating cost for merge CU16x16, Values[0~255]");
        mode_decision->add_option("--cu16_merge", g_mc_cu16_merge_delta_rate, "A value which is added to rate when calculating cost for merge CU16x16, Values[0~255]");
        mode_decision->add_option("--cu32_intra", g_mc_cu32_intra_delta_rate, "A value which is added to rate when calculating cost for inter CU32x32, Values[0~255]");
        mode_decision->add_option("--cu32_inter", g_mc_cu32_inter_delta_rate, "A value which is added to rate when calculating cost for inter CU32x32, Values[0~255]");
        mode_decision->add_option("--cu32_merge", g_mc_cu32_merge_delta_rate, "A value which is added to rate when calculating cost for merge CU32x32, Values[0~255]");
    }

    auto nr_enc = app.add_subcommand("3dnr_enc", "Define the parameters of 3DNR encoding.");
    if (nr_enc) {
        nr_enc->add_option("--nr_y_enable", g_mc_nr_y_enable, "It enables noise reduction algorithm to Y component.");
        nr_enc->add_option("--nr_cb_enable", g_mc_nr_cb_enable, "It enables noise reduction algorithm to Cb component.");
        nr_enc->add_option("--nr_cr_enable", g_mc_nr_cr_enable, "It enables noise reduction algorithm to Cr component.");
        nr_enc->add_option("--nr_est_enable", g_mc_nr_est_enable, "It enables noise estimation for noise reduction. When this is disabled,");
        nr_enc->add_option("--nr_intra_weightY", g_mc_nr_intra_weightY, "A weight to Y noise level for intra picture (0 ~ 31).");
        nr_enc->add_option("--nr_intra_weightCb", g_mc_nr_intra_weightCb, "A weight to Cb noise level for intra picture (0 ~ 31).");
        nr_enc->add_option("--nr_intra_weightCr", g_mc_nr_intra_weightCr, "A weight to Cr noise level for intra picture (0 ~ 31).");
        nr_enc->add_option("--nr_inter_weightY", g_mc_nr_inter_weightY, "A weight to Y noise level for inter picture (0 ~ 31).");
        nr_enc->add_option("--nr_inter_weightCb", g_mc_nr_inter_weightCb, "A weight to Cb noise level for inter picture (0 ~ 31).");
        nr_enc->add_option("--nr_inter_weightCr", g_mc_nr_inter_weightCr, "A weight to Cr noise level for inter picture (0 ~ 31).");
        nr_enc->add_option("--nr_noise_sigmaY", g_mc_nr_noise_sigmaY, "It specifies Y noise standard deviation when nr_est_enable is 0.");
        nr_enc->add_option("--nr_noise_sigmaCb", g_mc_nr_noise_sigmaCb, "It specifies Cb noise standard deviation when nr_est_enable is 0.");
        nr_enc->add_option("--nr_noise_sigmaCr", g_mc_nr_noise_sigmaCr, "It specifies Cr noise standard deviation when nr_est_enable is 0.");
    }

    auto default_cfg = app.add_subcommand("default_cfg", "/userdata/libmm/default.cfg and /etc/libmm/enc.cfg");
    if (default_cfg) {
        default_cfg->add_option("--default_cfg_file_source", StringDefaultCfgFileSource, "default cfg file source");
        default_cfg->add_option("--default_cfg_file_dest", StringDefaultCfgFileDest, "default cfg file dest");
        default_cfg->add_option("--default_cfg_command", StringDefaultCfgCommand, "default cfg common to edit cfg file");
    }

    auto averageQp = app.add_subcommand("averageQp", "/userdata/libmm/default.cfg and /etc/libmm/enc.cfg");
    if (averageQp) {
        averageQp->add_option("--averageQp", g_mc_averageQp, "the ROI average QP.");
    }

    auto insert_userdata = app.add_subcommand("insert_userdata", "");
    if (insert_userdata) {
        insert_userdata->add_option("--insert_userData_num", g_mc_insert_userData_num, "Insert user data.");
    }

    auto req_idr = app.add_subcommand("req_idr", "");
    if (req_idr) {
        req_idr->add_option("--req_idr_num", g_mc_req_idr_num, "Request idr NUM.");
    }

    auto vlc_buf_listener = app.add_subcommand("vlc_buf_listener", "");

    app.add_option("--mcodec_id", g_mx_video_codec_id, "H264:0 H265:1");
    app.add_option("--maudio_id", g_mx_audio_id, "codec_id: FLAC=4 AAC=9");
    app.add_option("--mthread_num", g_mx_thread_num, "mthread_num");
    app.add_option("--mwidth", g_mx_width, "mthread_num");
    app.add_option("--mheight", g_mx_height, "pic_height");
    app.add_option("--msubtitle", g_mx_subtitle, "subtitle");
    app.add_option("--mbit_rate", g_mx_bit_rate, "mbit_rate");
    app.add_option("--mframe_rate", g_mx_frame_rate, "mframe_rate");
    app.add_option("--mintra_period", g_mx_intra_period, "mintra_period");
    app.add_option("--msample_fmt", g_mx_sample_fmt, "msample_fmt");
    app.add_option("--msample_rate", g_mx_sample_rate, "msample_rate");
    app.add_option("--mchannel_layout", g_mx_channel_layout, "mchannel_layout");
    app.add_option("--mchannels", g_mx_channels, "mchannels");
    app.add_option("--pipeline_num", g_mx_pipeline_num, "pipeline_num");
    app.add_option("--vpm_cfg_file", mvpm_cfg_file, "");
    app.add_option("--cam_index", g_mx_cam_index, "");
    app.add_option("--run_time", g_mx_run_time, "");
    app.add_option("--probe_normal", g_mx_probe_normal, "");
    app.add_option("--vin_cfg_file", mvin_cfg_file, "");
    app.add_option("--minput_ivfile", mInputVideoFile, "input_Videofile");
    app.add_option("--minput_iafile", mInputAudioFile, "input_Videofile");
    app.add_option("--moutput_file", mOutputFile, "output_file");
    app.add_option("--mstability", g_mx_stability_test, "g_mx_stability_test");

    CLI11_PARSE(app, argc, argv);
    test_debug(TAG, "Load parameter complete!");
    if (mvpm_cfg_file.size() != 0)
        vpm_cfg_file = &mvpm_cfg_file[0];
    if (mvin_cfg_file.size() != 0)
        vin_cfg_file = &mvin_cfg_file[0];
    if (mInputVideoFile.size() != 0)
        kInputVideoFile = &mInputVideoFile[0];
    if (mInputAudioFile.size() != 0)
        kInputAudioFile = &mInputAudioFile[0];
    if (mOutputFile.size() != 0)
        kOutputFile = &mOutputFile[0];
    // Whether subcommands exist
    if (app.got_subcommand(vlc_buf_listener)) {
        test_debug(TAG, "The vlc buf listener function was enabled!");
        g_mc_vlc_buf_listener_flag = TRUE;
    }
    if (app.got_subcommand(insert_userdata)) {
        test_debug(TAG, "The insert userdata function was enabled!");
        g_mc_insert_userdata_flag = TRUE;
    }
    if (app.got_subcommand(averageQp)) {
        test_debug(TAG, "The averageQp function was enabled!");
        g_mc_averageQp_flag = TRUE;
    }
    if (app.got_subcommand(mode_decision)) {
        test_debug(TAG, "The mode decision function was enabled!");
        g_mc_mode_decision = TRUE;
    }
    if (app.got_subcommand(nr_enc)) {
        test_debug(TAG, "The 3dnr enc function was enabled!");
        g_mc_3dnr_enc_flag = TRUE;
    }
    if (app.got_subcommand(roi)) {
        test_debug(TAG, "The roi function was enabled!");
        g_mc_roi_flag = TRUE;
    }
    if (app.got_subcommand(transform)) {
        test_debug(TAG, "The transform function was enabled!");
        g_mc_transform_flag = TRUE;
    }
    if (app.got_subcommand(smart_bg)) {
        test_debug(TAG, "The smart bg function was enabled!");
        g_mc_smart_bg_flag = TRUE;
    }
    if (app.got_subcommand(intra_pred)) {
        test_debug(TAG, "The intra pred function was enabled!");
        g_mc_intra_pred_flag = TRUE;
    }
    if (app.got_subcommand(pred_unit)) {
        test_debug(TAG, "The pred unit function was enabled!");
        g_mc_pred_unit_flag = TRUE;
    }
    if (app.got_subcommand(slice)) {
        test_debug(TAG, "The slice function was enabled!");
        g_mc_slice_flag = TRUE;
    }
    if (app.got_subcommand(vui_timing)) {
        test_debug(TAG, "The vui timing function was enabled!");
        g_mc_vui_timing_flag = TRUE;
    }
    if (app.got_subcommand(config_vui)) {
        test_debug(TAG, "The vui timing function was enabled!");
        g_mc_config_vui_flag = TRUE;
    }
    if (app.got_subcommand(Sao)) {
        test_debug(TAG, "The sao function was enabled!");
        g_mc_sao_flag = TRUE;
    }
    if (app.got_subcommand(deblk_filter)) {
        test_debug(TAG, "The deblk filter function was enabled!");
        g_mc_deblk_filter = TRUE;
    }
    if (app.got_subcommand(crop)) {
        test_debug(TAG, "The crop function was enabled!");
        g_mc_crop = TRUE;
    }
    if (app.got_subcommand(entropy)) {
        test_debug(TAG, "The entropy function was enabled!");
        g_ms_entropy_flag = TRUE;
    }
    if (app.got_subcommand(intra_refresh)) {
        test_debug(TAG, "The intra refresh function was enabled!");
        g_mc_intra_refresh = TRUE;
    }
    if (app.got_subcommand(longterm)) {
        test_debug(TAG, "The longterm function was enabled!");
        g_mc_longterm = TRUE;
    }
    if (app.got_subcommand(force_header)) {
        test_debug(TAG, "The force header function was enabled!");
        g_mc_force_header_flag = TRUE;
    }
    if (app.got_subcommand(req_idr)) {
        test_debug(TAG, "The req idr num function was enabled!");
        g_mc_req_idr_num_flag = TRUE;
    }
    if (app.got_subcommand(enable_idr)) {
        test_debug(TAG, "The enable idr function was enabled!");
        g_mc_enable_idr_flag = TRUE;
    }
    if (app.got_subcommand(default_cfg)) {
        test_debug(TAG, "The default cfg function was enabled!");
        mGlobalDefaultCfgFlag = TRUE;
        if (StringDefaultCfgFileDest.size() != 0) 
        strcpy(mGlobalDefaultCfgFileDest, StringDefaultCfgFileDest.c_str());
        if (StringDefaultCfgFileSource.size() != 0) 
        strcpy(mGlobalDefaultCfgFileSource, StringDefaultCfgFileSource.c_str());
        if (StringDefaultCfgCommand.size() != 0)
        strcpy(mGlobalDefaultCfgCommand, StringDefaultCfgCommand.c_str());
        if (access("/userdata/libmm/", 0) == -1) {
            test_debug(TAG, "/userdata/libmm/ not exit, create it!");
            mkdir("/userdata/libmm/", S_IRWXU);
        }
        if (access("/etc/libmm/", 0) == -1) {
            test_debug(TAG, "/etc/libmm/ not exit, create it!");
            mkdir("/etc/libmm/", S_IRWXU);
        }
        test_debug(TAG, "Source file: %s", mGlobalDefaultCfgFileSource);
        test_debug(TAG, "Dest file: %s", mGlobalDefaultCfgFileDest);
        test_debug(TAG, "command: %s", StringDefaultCfgCommand);
    }
    // Default current out directory
    if (StringOutputDir.size() == 0 and StringOutputFile.size() == 0) {
        StringOutputDir = "output";
    }

    // Default current bitstream_buf_size]
    if (g_mc_bitstream_buf_size == 0) {
        g_mc_bitstream_buf_size = g_mc_pic_width * g_mc_pic_height * 1.5;
        g_mc_bitstream_buf_size = (((g_mc_bitstream_buf_size) + 0x3ff) & ~0x3ff);
        if (g_mc_bitstream_buf_size < 65536) {
            g_mc_bitstream_buf_size = 65536;
        }
    }
    
    if (StringinputDir.size() != 0) 
        strcpy(g_mc_input_dir, StringinputDir.c_str());
    if (StringOutputDir.size() != 0) {
        strcpy(g_mc_output_dir, StringOutputDir.c_str());
        if (access(g_mc_output_dir, 0) == -1) {
            test_debug(TAG, "dir not exit, create it!");
            mkdir(g_mc_output_dir, S_IRWXU);
        }
    }
    if (StringInputFile.size() != 0) {
        strcpy(g_mc_input_file, StringInputFile.c_str());
        if (access(g_mc_input_file, 0) == -1) {
            test_err(TAG, "Input file not exit!");
            exit(-1);
        }
    }
    if (Stringmd5.size() != 0) {
        strcpy(g_mc_md5, Stringmd5.c_str());
    }else {
        g_mc_md5[0] = '\0';
    }
    if (StringOutputFile.size() != 0)
        strcpy(g_mc_output_file, StringOutputFile.c_str());
    if (StringOutputFile1.size() != 0)
        strcpy(g_mc_output_file_1, StringOutputFile1.c_str());
    if (StringOutputFile2.size() != 0)
        strcpy(g_mc_output_file_2, StringOutputFile2.c_str());
    if (StringOutputFile3.size() != 0)
        strcpy(g_mc_output_file_3, StringOutputFile3.c_str());
    if (StringOutputFile4.size() != 0)
        strcpy(g_mc_output_file_4, StringOutputFile4.c_str());
    if (StringOutputFile5.size() != 0)
        strcpy(g_mc_output_file_5, StringOutputFile5.c_str());
    if (StringOutputFile6.size() != 0)
        strcpy(g_mc_output_file_6, StringOutputFile6.c_str());
    if (Stringpcie.size() != 0)
        strcpy(mGlobalpcie, Stringpcie.c_str());

    if (g_mc_vui_time_scale == 0) {
        g_mc_vui_time_scale = g_mc_frame_rate * 1000;
    }
    // std::cout << StringInputFile << std::endl; 
    test_info(TAG, "InputFile: %s", g_mc_input_file);
    test_info(TAG, "OutputFile: %s", g_mc_output_file);
    test_info(TAG, "InputDir: %s", g_mc_input_dir);
    test_info(TAG, "OutputDir: %s", g_mc_output_dir);
    return RUN_ALL_TESTS();
}
