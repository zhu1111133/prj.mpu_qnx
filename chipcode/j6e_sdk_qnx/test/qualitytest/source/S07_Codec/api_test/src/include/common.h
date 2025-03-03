/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __TEST_COMMON_H__
#define __TEST_COMMON_H__

#include <iostream>
#include <sys/syscall.h>

#include "aac.h"
#include "hb_media_codec.h"
#include "hb_media_error.h"
#include "ffmpeg_audio_interface.h"
#include "common_log.h"

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "hb_mem_mgr.h"

#define COMMONTEST
#define VPARAMTEST
#define JPARAMTEST
#define APARAMTEST

#define MAX_MEDIA_MUXER_TASK  32
#define MAX_VPU_INSTANCE  32
#define MAX_JPU_INSTANCE  64
#define MAX_FEEDING_SIZE  0x400000        /* 4MBytes */
#define MAX_CODEC_NUM     20

#define gettid() syscall(SYS_gettid)
#define MAX_FILE_PATH               256
#define FALSE 0
#define TRUE 1

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
#define MAX_FILE_PATH 256
#define MAX_FILE_PATH_X2 (MAX_FILE_PATH + 32)
#define MAX_FILE_PATH_X4 1400
#define MD5_SIZE      16
extern char G_CFG_FILE[MAX_FILE_PATH];
extern char G_OUTPUT_PREFIX[MAX_FILE_PATH];
extern char G_VIDEO_INPUT_PREFIX[MAX_FILE_PATH];
extern char G_VIDEO_OUTPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];
extern char G_VIDEO_INPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];
extern char G_DEFAULT_VIDEO_OUTPUT_SUFFIX[];
extern char G_DEFAULT_VIDEO_INPUT_SUFFIX[];

extern char G_JPEG_INPUT_PREFIX[MAX_FILE_PATH];
extern char G_JPEG_OUTPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];
extern char G_JPEG_INPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];

extern char G_AUDIO_INPUT_PREFIX[MAX_FILE_PATH];
extern char G_AUDIO_INPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];
extern char G_AUDIO_OUTPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];

extern char G_CONFIG_INPUT_PREFIX[MAX_FILE_PATH];

extern int32_t mGlobalUserWidth;
extern int32_t mGlobalUserHeight;

extern char mGlobalCodecName[MAX_CODEC_NUM][MAX_FILE_PATH];

extern int32_t mGlobalTestTime;
extern int32_t mGlobalTestInitTime;
extern int32_t mGlobalCameraOn;
extern int32_t mGlobalRotate;
extern int32_t mGlobalCodecId;
extern int32_t mGlobalLog;
extern int32_t mGlobalThreadNum;
extern int32_t mGlobalMd5;
extern int32_t mGlobalStoreMd5;
extern char mGlobalPixFmtName[][MAX_FILE_PATH];
extern char mGlobal10MSBPixFmtName[][MAX_FILE_PATH];
extern char mGlobal10LSBPixFmtName[][MAX_FILE_PATH];
extern char mGlobal12BPixFmtName[][MAX_FILE_PATH];
extern int32_t mGlobalUserPixFmt;
extern float mGlobalBitrate;
extern int32_t mGlobal12Bit;
extern int32_t mGlobalPF;
extern int32_t mGlobalWorkMode;
extern int32_t mGlobalBufMode;
extern int32_t mGlobalFeedMode;
extern int32_t mGlobalRCMode;
extern int32_t mGlobalDelay;
extern int32_t mGlobalDelayTime;
extern int32_t mGlobalFrameRate;
extern int32_t mGlobalReadOnce;
extern int32_t mGlobalCompressionLevel;
extern int32_t mGlobalGopPresetIdx;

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

#define THREAD_WORK_MODE_POLL 0
#define THREAD_WORK_MODE_ASYNC 1
#define THREAD_WORK_MODE_SYNC 2

#define THREAD_BUF_MODE_INTERNAL 0
#define THREAD_BUF_MODE_EXTERNAL 1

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
	int pipeid;
	int stabilityParaTest;
	int targetFps;
	int testLog;
	int32_t duration; // s
	uint32_t force_headert;	//request_idr_header
	int enable_idr_num;
	int force_headerd;
	int rc_qpmap; // RC + qpmap
	int averageQp;
	int check_info;
	int vlc_buf_size;
	int testLoop;
	int receive_frame;
	hb_u32 max_bitrate;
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
	mc_video_roi_params_ex_t roi;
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
	uint32_t force_header;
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
	int testLog;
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
    unsigned long   virt_addr;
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

int allocate_ion_mem(int fd, ion_buffer_t *vb);

int release_ion_mem(int fd, ion_buffer_t *vb);

void do_sync_encoding_api(void *arg);

void init_params_H265();

void init_dec_params_H265();

void init_params_H264();

void init_dec_params_H264();

int printf_context(media_codec_context_t* context);

void on_encoder_input_buffer_available_api(hb_ptr userdata, media_codec_buffer_t* inputBuffer);
void on_encoder_output_buffer_available_api(hb_ptr userdata, media_codec_buffer_t* outputBuffer, media_codec_output_buffer_info_t* extraInfo);
void on_encoder_media_codec_message(hb_ptr userdata, hb_s32 error);

void init_params_flac();
void init_params_aac();
void init_params_mulaw();
void init_params_alaw();
void init_params_adpcm();
void init_params_g726();
void init_dec_params_flac();
void init_dec_params_aac();
void init_dec_params_mulaw();
void init_dec_params_alaw();
void init_dec_params_g726();
void init_dec_params_adpcm();

void init_enc_params_JPEG();
void init_dec_params_JPEG();

uint64_t osal_gettime(void);

int register_audio_aac_func();

// get pym date
int PymDumpToFile2plane(char* filename, char* srcBuf, char* srcBuf1, unsigned int size, unsigned int size1, int width,
    int height, int stride);
void dump_pym_v2(int pipeline_id, pym_buffer_v2_t pym_buf, int k, int pid);
int fillback_pym(int pipeline_id, char* srcBuf, char* srcBuf1, pym_buffer_v2_t* output_buf);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* __TEST_COMMON_H__ */
