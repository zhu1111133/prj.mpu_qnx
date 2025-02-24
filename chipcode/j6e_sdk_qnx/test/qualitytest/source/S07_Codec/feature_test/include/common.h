/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __TEST_COMMON_H__
#define __TEST_COMMON_H__

#include <iostream>
#include <sys/syscall.h>

#include "include/aac.h"
#include "hb_media_codec.h"
#include "hb_media_error.h"
#include "common_log.h"

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "hb_mem_mgr.h"

#include "gdc_json_parser.h"
#include "vio_test_utilities.h"
#include "hb_videostitch_interface.h"
#include "cJSON.h"

#define SET_BYTE(_p, _b) \
    *_p++ = (unsigned char)_b;

#define SET_BUFFER(_p, _buf, _len) \
    memcpy(_p, _buf, _len); \
    (_p) += (_len);

#define COMMONTEST
#define VPARAMTEST
#define JPARAMTEST
#define APARAMTEST

#define MD5_SIZE      16
#define MAX_MEDIA_MUXER_TASK  32
#define MAX_VPU_INSTANCE  32
#define MAX_JPU_INSTANCE  64
#define MAX_FEEDING_SIZE  0x400000        /* 4MBytes */
#define MAX_CODEC_NUM     20

#define gettid() syscall(SYS_gettid)
#define MAX_FILE_PATH               256
#define FALSE 0
#define TRUE 1
#define TAG "[MediaCodecTest]"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
#define MD5_SIZE      16


extern int32_t g_mc_pic_width;
extern int32_t g_mc_pic_height;


extern char mGlobalCodecName[MAX_CODEC_NUM][MAX_FILE_PATH];

extern char g_mc_output_dir[MAX_FILE_PATH];
extern char g_mc_input_dir[MAX_FILE_PATH];
extern char g_mc_output_file[MAX_FILE_PATH];
extern char g_mc_output_file_1[MAX_FILE_PATH];
extern char g_mc_output_file_2[MAX_FILE_PATH];
extern char g_mc_output_file_3[MAX_FILE_PATH];
extern char g_mc_output_file_4[MAX_FILE_PATH];
extern char g_mc_output_file_5[MAX_FILE_PATH];
extern char g_mc_output_file_6[MAX_FILE_PATH];
extern char g_mc_input_file[MAX_FILE_PATH];
extern char g_mc_md5[MAX_FILE_PATH];

extern int32_t g_mc_extended_sequential;
extern int32_t g_mc_test_debug_info;
extern int32_t g_mc_test_start_time;
extern int32_t g_mc_need_flush;
extern int32_t g_mc_need_dump;
extern int32_t g_mc_skip_pic_num;
extern int32_t g_mc_test_time;
extern int32_t g_mc_camera_on;
extern int32_t g_mc_Codec_Id;
extern int32_t g_mc_pic_rotate;
extern int32_t g_mc_CodecId;
extern int32_t g_mc_thread_num;
extern int32_t g_mc_priority;
extern int32_t g_mc_fork_num;
extern int32_t g_mc_test_loop;
extern mc_pixel_format_t mGlobalPixFmt;
extern char mGlobalPixFmtName[][MAX_FILE_PATH];
extern char mGlobal12BPixFmtName[][MAX_FILE_PATH];
extern int32_t g_mc_test_pixfmt;
extern float g_mc_bit_rate;
extern int32_t g_mc_test_12bit;
extern int32_t g_mc_exter_param;
extern int32_t g_mc_sample_fmt;
extern int32_t g_mc_sample_rate;
extern int32_t g_mc_channel_layout;
extern int32_t g_mc_encoder;
extern int32_t g_mc_frame_buf_count;
extern int32_t g_mc_channels;
extern int32_t g_mc_packet_count;
extern int32_t g_mc_aac_enc_profile;
extern int32_t g_mc_aac_enc_type;
extern int32_t g_mc_frame_cache_size;
extern int32_t g_mc_packet_buf_size;
extern int32_t g_mc_feed_mode;
extern int32_t g_mc_test_pym;
extern int32_t g_mc_test_gdc;
extern int32_t g_mc_test_stitch;
extern int32_t g_mc_checkfps;

extern int32_t g_mc_enable_get_userdata;
extern int32_t g_mc_receive_frame;
extern int32_t g_mc_enable_user_pts;
extern int32_t g_mc_performance;
extern int32_t g_mc_stabilityTest;
extern int32_t g_mc_asyncTest;
extern int32_t g_mc_poll_test;

extern int32_t g_mc_rot_degree;      // JPEG parmas
extern int32_t g_mc_mir_direction;
extern int32_t g_mc_bitstream_buf_count;
extern int32_t g_mc_bitstream_buf_size;
extern int32_t g_mc_frame_cropping_flag;
extern int32_t g_mc_external_frame_buf;

extern int32_t g_mc_quality_factor;
extern int32_t g_mc_restart_interval;
extern int32_t g_mc_huff_table_valid;
extern int32_t g_mc_sleep_flag;
extern int32_t g_mc_quant_table_flag;
extern int32_t g_mc_quant_table_value;

extern int32_t g_mc_frame_crop_enable;
extern int32_t g_mc_cropRect_Width;
extern int32_t g_mc_cropRect_Height;
extern int32_t g_mc_crop_rect_x_pos;
extern int32_t g_mc_crop_rect_y_pos;

extern int32_t g_mc_wpp_enable;           //h265
extern int32_t g_mc_main_still_picture_profile_enable;
extern int32_t g_mc_h265_level;
extern int32_t g_mc_h265_tier;
extern int32_t g_mc_transform_skip_enabled_flag;
extern int32_t g_mc_lossless_mode;
extern int32_t g_mc_tmvp_enable;

extern int32_t g_mc_h264_profile;
extern int32_t g_mc_h264_level;

extern int32_t g_mc_intra_period;
extern int32_t g_mc_intra_qp;
extern int32_t g_mc_frame_rate;
extern int32_t g_mc_qp_map_enable;

extern int32_t g_mc_mode;
extern int32_t g_mc_reorder_enable;
extern int32_t g_mc_bandwidth_Opt;
extern int32_t g_mc_skip_mode;
extern int32_t g_mc_cra_as_bla;
extern int32_t g_mc_dec_temporal_id_mode;
extern int32_t g_mc_target_dec_temporal_id_plus1;
extern int32_t g_mc_external_bitstream_buf;
extern char mGlobalpcie[MAX_FILE_PATH];

extern int32_t g_mc_initial_rc_qp;
extern int32_t g_mc_vbv_buffer_size;
extern int32_t g_mc_ctu_level_rc_enalbe;
extern int32_t g_mc_min_qp_I;
extern int32_t g_mc_max_qp_I;
extern int32_t g_mc_min_qp_P;
extern int32_t g_mc_max_qp_P;
extern int32_t g_mc_min_qp_B;
extern int32_t g_mc_max_qp_B;
extern int32_t g_mc_hvs_qp_enable;
extern int32_t g_mc_hvs_qp_scale;
extern int32_t g_mc_max_delta_qp;
extern int32_t g_mc_force_qp_I;
extern int32_t g_mc_force_qp_P;
extern int32_t g_mc_force_qp_B;
extern int32_t g_mc_mb_level_rc_enalbe;
extern int32_t g_mc_qp_map_array;
extern int32_t g_mc_qp_map_array_count; 
extern int32_t g_mc_decoding_refresh_type;

// GOP
extern int32_t g_mc_gop_preset_idx;
extern int32_t g_mc_custom_gop_size;
extern int32_t g_mc_pic_type;
extern int32_t g_mc_poc_offset;
extern int32_t g_mc_pic_qp;
extern int32_t g_mc_num_ref_picL0;
extern int32_t g_mc_ref_pocL0;
extern int32_t g_mc_ref_pocL1;
extern int32_t g_mc_temporal_id;

//SAO
extern int32_t g_mc_sample_adaptive_offset_enabled_flag;

//force_header
extern int32_t g_mc_force_header;

// enable idr
extern int32_t g_mc_enable_idr;

// Define the parameters of longterm reference mode
extern uint32_t g_mc_use_longterm;
extern uint32_t g_mc_longterm_pic_period;
extern uint32_t g_mc_longterm_pic_using_period;

// Define the parameters of H264/H265 intra refresh.
extern int32_t g_mc_intra_refresh_mode;
extern uint32_t g_mc_intra_refresh_arg;

// Define the parameter of deblocking filter
extern int32_t g_mc_slice_beta_offset_div2;
extern int32_t g_mc_disable_deblocking_filter_idc;
extern int32_t g_mc_slice_alpha_c0_offset_div2;
extern int32_t g_mc_slice_deblocking_filter_disabled_flag;
extern int32_t g_mc_slice_tc_offset_div2;
extern int32_t g_mc_slice_loop_filter_across_slices_enabled_flag;

// Define the parameter of h264 entropy coding
extern uint32_t g_mc_entropy_coding_mode;

//VUI Timeing parameter
extern int32_t g_mc_fixed_frame_rate_flag;
extern int32_t g_mc_aspect_ratio_info_present_flag;
extern int32_t g_mc_aspect_ratio_idc;
extern int32_t g_mc_sar_width;
extern int32_t g_mc_sar_height;
extern int32_t g_mc_overscan_info_present_flag;
extern int32_t g_mc_overscan_appropriate_flag;
extern int32_t g_mc_video_signal_type_present_flag;
extern int32_t g_mc_video_format;
extern int32_t g_mc_video_full_range_flag;
extern int32_t g_mc_colour_description_present_flag;
extern int32_t g_mc_colour_primaries;
extern int32_t g_mc_transfer_characteristics;
extern int32_t g_mc_matrix_coefficients;
extern int32_t g_mc_vui_timing_info_present_flag;
extern int32_t g_mc_vui_num_units_in_tick;
extern int32_t g_mc_vui_time_scale;
extern int32_t g_mc_vui_fixed_frame_rate_flag;
extern int32_t g_mc_vui_poc_proportional_to_timing_flag;
extern int32_t g_mc_vui_num_ticks_poc_diff_one_minus1;
extern int32_t g_mc_bitstream_restriction_flag;

// Define the parameters of longterm reference mode
extern int32_t g_mc_h264_slice_mode;
extern int32_t g_mc_h264_slice_arg;
extern int32_t g_mc_h265_independent_slice_mode;
extern int32_t g_mc_h265_independent_slice_arg;
extern int32_t g_mc_h265_dependent_slice_mode;
extern int32_t g_mc_h265_dependent_slice_arg;
extern uint32_t g_mc_mjpeg_slice_height;

// Define the parameters of h264/h265 smart backgroud encoding
extern int32_t g_mc_bg_detect_enable;
extern int32_t g_mc_bg_threshold_diff;
extern int32_t g_mc_bg_threshold_mean_diff;
extern int32_t g_mc_bg_lambda_qp;
extern int32_t g_mc_bg_delta_qp;
extern int32_t g_mc_s2fme_disable;

// intra_pred & pred_unit
extern uint32_t g_mc_intra_nxn_enable;
extern int32_t g_mc_constrained_intra_pred_flag;
extern int32_t g_mc_strong_intra_smoothing_enabled_flag;
extern int32_t g_mc_max_num_merge;

// transform
extern int32_t g_mc_transform_8x8_enable;
extern int32_t g_mc_chroma_cb_qp_offset;
extern int32_t g_mc_chroma_cr_qp_offset;
extern int32_t g_mc_user_scaling_list_enable;
extern int32_t g_mc_scaling_list_4x4;
extern int32_t g_mc_scaling_list_8x8;
extern int32_t g_mc_scaling_list_16x16;
extern int32_t g_mc_scaling_list_32x32;
extern int32_t g_mc_scaling_list_dc_16x16;
extern int32_t g_mc_scaling_list_dc_32x32;

// roi
extern int32_t g_mc_roi_enable;
extern int32_t g_mc_roi_map_array;
extern int32_t g_mc_roi_map_array_count;
extern int32_t g_mc_roi_mode;
extern int32_t g_mc_roi_idx;
extern int32_t g_mc_roi_val;
extern int32_t g_mc_roi_delta_qp;

// mode decision
extern int32_t g_mc_mode_decision_enable;
extern int32_t g_mc_pu04_delta_rate;
extern int32_t g_mc_pu08_delta_rate;
extern int32_t g_mc_pu16_delta_rate;
extern int32_t g_mc_pu32_delta_rate;
extern int32_t g_mc_pu04_intra_planar_delta_rate;
extern int32_t g_mc_pu04_intra_dc_delta_rate;
extern int32_t g_mc_pu04_intra_angle_delta_rate;
extern int32_t g_mc_pu08_intra_planar_delta_rate;
extern int32_t g_mc_pu08_intra_dc_delta_rate;
extern int32_t g_mc_pu08_intra_angle_delta_rate;
extern int32_t g_mc_pu16_intra_planar_delta_rate;
extern int32_t g_mc_pu16_intra_dc_delta_rate;
extern int32_t g_mc_pu16_intra_angle_delta_rate;
extern int32_t g_mc_pu32_intra_planar_delta_rate;
extern int32_t g_mc_pu32_intra_dc_delta_rate;
extern int32_t g_mc_pu32_intra_angle_delta_rate;
extern int32_t g_mc_cu08_intra_delta_rate;
extern int32_t g_mc_cu08_inter_delta_rate;
extern int32_t g_mc_cu08_merge_delta_rate;
extern int32_t g_mc_cu16_intra_delta_rate;
extern int32_t g_mc_cu16_inter_delta_rate;
extern int32_t g_mc_cu16_merge_delta_rate;
extern int32_t g_mc_cu32_intra_delta_rate;
extern int32_t g_mc_cu32_inter_delta_rate;
extern int32_t g_mc_cu32_merge_delta_rate;

extern uint32_t g_mc_nr_y_enable;
extern uint32_t g_mc_nr_cb_enable;
extern uint32_t g_mc_nr_cr_enable;
extern uint32_t g_mc_nr_est_enable;
extern uint32_t g_mc_nr_intra_weightY;
extern uint32_t g_mc_nr_intra_weightCb;
extern uint32_t g_mc_nr_intra_weightCr;
extern uint32_t g_mc_nr_inter_weightY;
extern uint32_t g_mc_nr_inter_weightCb;
extern uint32_t g_mc_nr_inter_weightCr;
extern uint32_t g_mc_nr_noise_sigmaY;
extern uint32_t g_mc_nr_noise_sigmaCb;
extern uint32_t g_mc_nr_noise_sigmaCr;

//default cfg
extern char mGlobalDefaultCfgFileSource[MAX_FILE_PATH];
extern char mGlobalDefaultCfgFileDest[MAX_FILE_PATH];
extern char mGlobalDefaultCfgCommand[MAX_FILE_PATH];
// 
extern int32_t g_mc_averageQp;

// 
extern int32_t g_mc_insert_userData_num;

//
extern int32_t g_mc_req_idr_num;

extern bool g_mc_crop;
extern bool g_mc_longterm;
extern bool g_mc_intra_refresh;
extern bool g_mc_deblk_filter;
extern bool g_mc_sao_flag;
extern bool g_ms_entropy_flag;
extern bool g_mc_vui_timing_flag;
extern bool g_mc_config_vui_flag;
extern bool g_mc_slice_flag;
extern bool g_mc_smart_bg_flag;
extern bool g_mc_intra_pred_flag;
extern bool g_mc_pred_unit_flag;
extern bool g_mc_transform_flag;
extern bool g_mc_roi_flag;
extern bool g_mc_mode_decision;
extern bool g_mc_3dnr_enc_flag;
extern bool g_mc_force_header_flag;
extern bool g_mc_req_idr_num_flag;
extern bool g_mc_enable_idr_flag;
extern bool mGlobalDefaultCfgFlag;
extern bool g_mc_averageQp_flag;
extern bool g_mc_insert_userdata_flag;
extern bool g_mc_vlc_buf_listener_flag;

extern mc_video_codec_enc_params_t* params;
extern mc_video_codec_dec_params_t* dec_params;
extern media_codec_context_t context;
extern mc_audio_codec_enc_params_t* audio_params;
extern mc_audio_codec_dec_params_t* dec_audio_params;
extern mc_flac_enc_config_t audio_flac_config;
extern mc_aac_enc_config_t audio_aac_config;
extern mc_g726_enc_config_t audio_g726_config;
extern mc_alaw_dec_config_t dec_audio_alaw_config;
extern mc_aac_dec_config_t dec_audio_aac_config;
extern mc_mulaw_dec_config_t dec_audio_mulaw_config;
extern mc_g726_dec_config_t dec_audio_g726_config;
extern mc_adpcm_dec_config_t dec_audio_adpcm_config;
extern int handle;

// muxer params
extern int32_t g_mx_video_codec_id;
extern int32_t g_mx_audio_id;
extern char* kOutputFile;
extern char* kInputVideoFile;
extern char* kInputAudioFile;
// extern char* mjson_c_file;
extern int32_t g_mx_width;
extern int32_t g_mx_height;
extern int32_t mtest_log;
extern int32_t mtest_thread_num;
extern int32_t g_mx_subtitle;
extern int32_t g_mx_bit_rate;
extern int32_t g_mx_frame_rate;
extern int32_t g_mx_intra_period;
extern int32_t g_mx_sample_fmt;
extern int32_t g_mx_sample_rate;
extern int32_t g_mx_channel_layout;
extern int32_t g_mx_channels;
extern int32_t g_mx_thread_num;
extern int32_t g_mx_pipeline_num;
extern char* vpm_cfg_file;
extern char* vin_cfg_file;
extern int32_t g_mx_needCamera;
extern int32_t g_mx_cam_index;
extern int32_t time_end;
extern int32_t g_mx_run_time;
extern int32_t g_mx_loop_api_test;
// extern int32_t ipu_share;
extern int32_t g_mx_probe_normal;
extern uint32_t g_mx_fps;
extern int32_t g_mx_stability_test;

//recorder
// extern uint32_t pipe_mask;
// extern uint32_t channel_id;
// extern uint32_t data_type;
// extern uint32_t duration;
// extern uint32_t file_size;
// extern uint32_t bit_rate;
// extern uint32_t fps;
// extern uint32_t intra_period;
// extern uint32_t camera_rotate;
// extern uint32_t camera_direction;
// extern uint32_t audio_id;
// extern uint32_t sample_fmt;
// extern uint32_t sample_rate;
// extern uint32_t channel_layout;
// extern uint32_t channel_num;
// extern uint32_t recorder_fix;
// extern uint32_t init_deinit_loop_test;
// extern uint32_t start_stop_loop_test;
// extern uint32_t reverse;
// extern char* output_prefix;

#ifndef TRUE
#define TRUE            1
#endif /* TRUE */
#ifndef FALSE
#define FALSE           0
#endif /* FALSE */
typedef uint8_t 		Uint8;
typedef uint32_t		Uint32;
typedef uint16_t		Uint16;
typedef int8_t			Int8;
typedef int32_t 		Int32;
typedef int16_t 		Int16;
#if defined(_MSC_VER)
typedef unsigned __int64 Uint64;
typedef __int64 		 Int64;
#else
typedef uint64_t		Uint64;
typedef int64_t 		Int64;
#endif

typedef enum ENC_CONFIG_MESSAGE {
	ENC_CONFIG_NONE = (0 << 0),
	ENC_CONFIG_LONGTERM_REF = (1 << 0),
	ENC_CONFIG_INTRA_REFRESH = (1 << 1),
	ENC_CONFIG_RATE_CONTROL = (1 << 2),
	ENC_CONFIG_DEBLK_FILTER = (1 << 3),
	ENC_CONFIG_SAO = (1 << 4),
	ENC_CONFIG_ENTROPY = (1 << 5),
	ENC_CONFIG_VUI_TIMING = (1 << 6),
	ENC_CONFIG_SLICE = (1 << 7),
	ENC_CONFIG_REQUEST_IDR = (1 << 8),
	ENC_CONFIG_SKIP_PIC = (1 << 9),
	ENC_CONFIG_SMART_BG = (1 << 10),
	ENC_CONFIG_MONOCHROMA = (1 << 11),
	ENC_CONFIG_PRED_UNIT = (1 << 12),
	ENC_CONFIG_TRANSFORM = (1 << 13),
	ENC_CONFIG_ROI = (1 << 14),
	ENC_CONFIG_MODE_DECISION = (1 << 15),
	ENC_CONFIG_USER_DATA = (1 << 16),
	ENC_CONFIG_MJPEG = (1 << 17),
	ENC_CONFIG_JPEG = (1 << 18),
	ENC_CONFIG_CAMERA = (1 << 19),
	ENC_CONFIG_INSERT_USERDATA = (1 << 20),
	ENC_CONFIG_VUI = (1 << 21),
	ENC_CONFIG_3DNR = (1 << 22),
	ENC_CONFIG_REQUEST_IDR_HEADER = (1 << 23),
	ENC_CONFIG_ENABLE_IDR = (1 << 24),
	ENC_CONFIG_ENABLE_EXP_HEADER = (1 << 26),
	ENC_CONFIG_ENABLE_AVERAGE_QP = (1 << 27),
	ENC_CONFIG_TOTAL = (1 << 25),
    ENC_CONFIG_TRANS_BITRATE = (1 << 28),
	ENC_CONFIG_SET_JPEG = (1 << 29),
} ENC_CONFIG_MESSAGE;

typedef struct MediaCodecTestContext {
	int testThreadNum;
	media_codec_context_t* context;
	char* inputFileName;
	char* outputFileName;
	char* outputFileName_1;
	char* outputFileName_2;
	char* outputFileName_3;
	char* outputFileName_4;
	char* outputFileName_5;
	char* outputFileName_6;
	char* outputFileDir;

	uint32_t feedingSize;
	int req_idr_num;
	int skip_pic_num;
	int insert_userData_num;
	int enable_get_userdata;
	int enable_explicit_header;
	int pfTest;
	int stabilityTest;
	int pymTest;
	int gdcTest;
	int stitchTest;
	int pipeid;
	int targetFps;
	int32_t duration; // s
	uint32_t force_headert;	//request_idr_header
	int enable_idr_num;
	int force_headerd;
	int rc_qpmap; // RC + qpmap
	int averageQp;
	int check_info;
	int vlc_buf_size;
	int testLoop;
	int performance;
	int checkfps;
	int receive_frame;
	hb_u32 max_bitrate;
	int flush_flag;
	// MJPEG
	int bit12Test;
	int abnormal;
	int abnormalQuit;
	// JPEG
	int sleep_flag;
	int setjpeg;
	int _pts;

	//ENC_CONFIG_MESSAGE message;
	mc_video_longterm_ref_mode_t ref_mode;
	mc_rate_control_params_t rc_params;
	mc_video_intra_refresh_params_t intra_refr;
	mc_video_deblk_filter_params_t deblk_filter;
	mc_h265_sao_params_t sao;
	mc_video_vui_params_t vui;
	mc_video_vui_timing_params_t vui_timing;
	mc_video_slice_params_t slice;
	mc_video_3dnr_enc_params_t noise_reduction;
	mc_video_smart_bg_enc_params_t smart_bg;
	mc_video_pred_unit_params_t pred_unit;
	mc_video_transform_params_t transform;
	mc_video_roi_params_t roi;
	mc_video_mode_decision_params_t mode_decision;
	ENC_CONFIG_MESSAGE message;
	mc_h264_entropy_params_t entropy;

	mc_jpeg_enc_params_t jpeg_params;
	mc_mjpeg_enc_params_t mjpeg_params;

	mc_jpeg_enc_params_t jp_e_params;
	int error;

	// H264 params
	int dynamic_flag;
	int ref_mode_num;
	int rate_control_num;
	int deblk_filter_num;
	int set_entropy_num;
	int set_slice_num;
	int smart_bg_num;
	int set_pred_num;
	int set_transform_num;
	int set_roi_num;
	int mode_decision_num;
	int set_vui_num;
	int vui_timing_num;
	int set_3dnr_num;
	int force_header_idx;
	int enable_idr_idx;
} MediaCodecTestContext;

typedef struct AsyncMediaCtx {

	hb_u32* fb; // encoder
	media_codec_context_t* ctx; // encoder and decoder
	AVFormatContext* avContext; //decoder
	AVPacket* avpacket; //decoder
	int videoIndex; //decoder
	int firstPacket; //decoder
	int ion_fd; // encoder
	FILE* inFile;//encoder
	FILE* outFile; // encoder and decoder
	char* inputFileName;
	int lastStream; // encoder and decoder
	int pfTest;
	int targetFps;
	Uint64 startTime;
	int32_t duration; // s
	int OneJpgSize;
	int bit12Test;

	//audio params
	AVFormatContext *iVFmtCtx_temp;

} AsyncMediaCtx;

typedef struct RateControlConfig {
	hb_u32 intra_period;
	hb_u32 frame_rate;
	hb_u32 bit_rate;
	hb_u32 intra_qp;
	hb_u32 initial_rc_qp;
	hb_u32 vbv_buffer_size;
	hb_u32 mb_level_rc_enalbe;
	hb_u32 ctu_level_rc_enalbe;//H265
	hb_u32 qp_map_enable;
	hb_u32 force_qp_I;
	hb_u32 force_qp_P;
	hb_u32 force_qp_B;
	int qp_count;
}RateControlConfig;

typedef enum codec_id {
	TEST_CODEC_ID_H265,
	TEST_CODEC_ID_H264,
	TEST_CODEC_ID_FLAC,
	TEST_CODEC_ID_AAC,
	TEST_CODEC_ID_ADPCM,
	TEST_CODEC_ID_ADPCM_G726,
	TEST_CODEC_ID_PCM_ALAW,
	TEST_CODEC_ID_PCM_MULAW,
	TEST_CODEC_ID_MJPEG,
	TEST_CODEC_ID_JPEG,
	TEST_CODEC_ID_TOTAL,
} codec_id;

typedef struct ion_buffer_t {
    int32_t size;
    uint64_t phys_addr;
    uint64_t   virt_addr;
    int fd;
    int64_t handle;
} ion_buffer_t;

typedef struct ExternalFrameBuffer {
	ion_buffer_t buf;
	int32_t valid;
	int32_t src_idx;
} ExternalFrameBuffer;

typedef struct ExternalStreamBuffer {
	ion_buffer_t buf;
	int32_t valid;
	int32_t src_idx;
} ExternalStreamBuffer;

int compare_md5_value(int md5Size, char* md5value, char* outputFileName);
int allocate_ion_mem(ion_buffer_t *vb);
int release_ion_mem(ion_buffer_t *vb);
int malloc_ion_mem(int32_t size, hb_mem_common_buf_t* com_buf);
int free_ion_mem(int32_t fd);

void on_encoder_media_codec_message(hb_ptr userdata, hb_s32 error);

uint64_t osal_gettime(void);
uint64_t osal_gettime_nsec(void);

int register_audio_aac_encoder(int* handle);
int unregister_audio_acc_encoder(int handle);

int get_system_time_ms(void);
void set_message(MediaCodecTestContext* ctx);

// common_printf.cpp
void check_video_stream_buffer_info(media_codec_buffer_t* outputBuffer, media_codec_output_buffer_info_t* info, bool codec_flag);
void check_video_frame_buffer_info(media_codec_buffer_t* outputBuffer, media_codec_output_buffer_info_t* info, bool codec_flag);
void printf_def_cfg(int codec_id, void* arg, int num);
void check_muxer_input_params();

// common_video.cpp
int build_dec_seq_header(uint8_t* pbHeader, const media_codec_id_t codStd, const AVStream* st, int* sizelength);
void set_dynamic_message(MediaCodecTestContext* ctx);
void on_vlc_buffer_message(hb_ptr userdata, hb_s32* vlc_buf);
void on_decocder_media_codec_message(hb_ptr userdata, hb_s32 error);

// common_vio.cpp
int stopVIO();
int startVIO();
#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* __TEST_COMMON_H__ */
