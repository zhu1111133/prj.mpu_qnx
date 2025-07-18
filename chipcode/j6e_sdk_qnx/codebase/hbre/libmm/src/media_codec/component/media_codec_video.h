/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_CODEC_VIDEO_H
#define HB_MEDIA_CODEC_VIDEO_H

#include "hb_media_codec.h"
#include "main_helper.h"

#define ALIGN_16_BIT_SHIFT 4
#define ALIGN_32_BIT_SHIFT 5
#define ALIGN_64_BIT_SHIFT 6

#define USER_CFG_FILE_NAME "/etc/libmm/enc.cfg"
#define USER_USERDATA_CFG_FILE_NAME "/userdata/libmm/enc.cfg"
#define DEFAULT_CFG_FILE_NAME "/etc/libmm/default.cfg"
#define DEFAULT_USERDATA_CFG_FILE_NAME "/userdata/libmm/default.cfg"

#define DEFAULT_CORE_IDX                    0

#define DEFAULT_KB_SIZE                     1024U
#define DEFAULT_KB_BITRATE                  1000
#define DEFAULT_U_KB_BITRATE                1000U

#define UINT_VAL_MAX                        2147483647U
// Default media codec context parameters
#define DEFAULT_PIXEL_WIDTH                 0
#define DEFAULT_PIXEL_HEIGHT                0
#define MIN_ENC_FRAME_BUF_CNT               1U
#define DEFAULT_ENC_FRAME_BUF_CNT           5U
#define MAX_H2645_ENC_FRAME_BUF_CNT         31U
#define MAX_ENC_FRAME_BUF_CNT               65536U
#define MIN_ENC_BITSTREAM_BUF_CNT           1U
#define DEFAULT_ENC_BITSTREAM_BUF_CNT       5U
#define MAX_ENC_BITSTREAM_BUF_CNT           65536U
#define MIN_ENC_BITSTREAM_BUF_SIZE          (64U*1024U)
#define DEFAULT_ENC_BITSTREAM_BUF_SIZE      (10U*1024U*1024U)
#define MAX_ENC_BITSTREAM_BUF_SIZE          UINT_VAL_MAX
#define ENC_BITSTREAM_BUF_ALIGN             1024U

#define MIN_DEC_FRAME_BUF_CNT               1U
#define DEFAULT_DEC_FRAME_BUF_CNT           5U
#define MAX_DEC_FRAME_BUF_CNT               31U
#define MIN_DEC_BITSTREAM_BUF_CNT           1U
#define MIN_WAVE420_DEC_BITSTREAM_BUF_CNT   2U
#define DEFAULT_DEC_BITSTREAM_BUF_CNT       5U
#define MAX_DEC_BITSTREAM_BUF_CNT           65536U
#define MIN_DEC_BITSTREAM_BUF_SIZE          1024U
#define DEFAULT_DEC_BITSTREAM_BUF_SIZE      (10U*1024U*1024U)
#define MAX_DEC_BITSTREAM_BUF_SIZE          UINT_VAL_MAX
#define JPEG_DEC_BITSTREAM_ALIGN            1024U

// X3e striction
#define MAX_X3E_H2645_RESOLUTION            (2688*1944)
#define MAX_X3E_H2645_WIDTH                 2688
#define MAX_X3E_H2645_HEIGHT_ROT            2688
#define MAX_X3E_H2645_HEIGHT                1944

#define H2645_CROP_ALIGN                    2U
#define H2645_MIN_CROP_WIDTH                0U
#define H2645_MAX_CROP_WIDTH                8192U
#define H2645_MIN_CROP_HEIGHT               0U
#define H2645_MAX_CROP_HEIGHT               8192U
#define H2645_WAVE420_MAX_CROP_HEIGHT       4096
#define H2645_WAVE521_MAX_CROP_HEIGHT       4096
// H264 parameters restriction
#define H264_MIN_ENC_PIX_WIDTH              256
#define H264_MAX_ENC_PIX_WIDTH              8192
#define H264_MIN_ENC_PIX_HEIGHT             128
#define H264_MAX_ENC_PIX_HEIGHT             8192
#define H264_WAVE420_MAX_ENC_PIX_HEIGHT     4096
#define H264_WAVE521_MAX_ENC_PIX_HEIGHT     4096
#define H264_MIN_DEC_PIX_WIDTH              32
#define H264_MAX_DEC_PIX_WIDTH              8192
#define H264_MIN_DEC_PIX_HEIGHT             32
#define H264_MAX_DEC_PIX_HEIGHT             8192
#define H264_WAVE420_MAX_DEC_PIX_HEIGHT     4096
#define H264_WAVE521_MAX_DEC_PIX_HEIGHT     4096
#define H264_PIX_SIZE_ALIGN                 8
#define H264_DEC_SKIP_MODE_NORMAL           0x00U
#define H264_DEC_SKIP_MODE_NON_IRAP         0x01U
#define H264_DEC_SKIP_MODE_NON_REF          0x02U
#define H264_DEC_SKIP_MODE_THUMB            0x03U

// H265 parameters restriction
#define H265_MIN_ENC_PIX_WIDTH              256
#define H265_MAX_ENC_PIX_WIDTH              8192
#define H265_MIN_ENC_PIX_HEIGHT             128
#define H265_MAX_ENC_PIX_HEIGHT             8192
#define H265_WAVE420_MAX_ENC_PIX_HEIGHT     4096
#define H265_WAVE521_MAX_ENC_PIX_HEIGHT     4096
#define H265_MIN_DEC_PIX_WIDTH              8
#define H265_MAX_DEC_PIX_WIDTH              8192
#define H265_MIN_DEC_PIX_HEIGHT             8
#define H265_MAX_DEC_PIX_HEIGHT             8192
#define H265_WAVE420_MAX_DEC_PIX_HEIGHT     4096
#define H265_WAVE521_MAX_DEC_PIX_HEIGHT     4096
#define H265_PIX_SIZE_ALIGN                 8
#define H265_DEC_SKIP_MODE_NORMAL           0x00U
#define H265_DEC_SKIP_MODE_NON_IRAP         0x01U
#define H265_DEC_SKIP_MODE_NON_REF          0x02U
#define H265_DEC_SKIP_MODE_THUMB            0x03U

#define H265_DEC_TEMPORAL_ID_MODE0          0U
#define H265_DEC_TEMPORAL_ID_MODE1          1U
#define H265_MIN_DEC_TARGET_TEMPORAL_ID_PLUS1          0U
#define H265_MAX_DEC_TARGET_TEMPORAL_ID_PLUS1          7U

// H264 rate control CBR parameters restriction
#define RC_MIN_INTRA_PERIOD                 0U
#define RC_DEFAULT_INTRA_PERIOD             28U
#define RC_MAX_INTRA_PERIOD                 2047U
#define RC_MIN_INTRA_QP                     0U
#define RC_DEFAULT_INTRA_QP                 30U
#define RC_MAX_INTRA_QP                     51U
#define RC_H264_MIN_BIT_RATE                0U
#define RC_H264_MAX_BIT_RATE                700000U
#define RC_H265_MIN_BIT_RATE                0U
#define RC_DEFAULT_BIT_RATE                 1000U
#define RC_H265_MAX_BIT_RATE                700000U
#define RC_MIN_FRAME_RATE                   1U
#define RC_DEFAULT_FRAME_RATE               30U
#define RC_MAX_FRAME_RATE                   240U
#define RC_MIN_INITIAL_QP                   0U
#define RC_DEFAULT_INITIAL_QP               63U
#define RC_MAX_INITIAL_QP                   63U
#define RC_MIN_VBV_BUF_SIZE                 10
#define RC_DEFAULT_CBR_VBV_BUF_SIZE         10
#define RC_DEFAULT_AVBR_VBV_BUF_SIZE        3000
#define RC_MAX_VBV_BUF_SIZE                 3000
#define RC_DEFAULT_MB_LEVEL_ENABLE          1U
#define RC_MIN_QP                           0U
#define RC_MAX_QP                           51U
#define RC_DEFAULT_MIN_I_QP                 8U
#define RC_DEFAULT_MAX_I_QP                 51U
#define RC_DEFAULT_MIN_P_QP                 8U
#define RC_DEFAULT_MAX_P_QP                 51U
#define RC_DEFAULT_MIN_B_QP                 8U
#define RC_DEFAULT_MAX_B_QP                 51U
#define RC_DEFAULT_HVS_QP_ENABLE            1U
#define RC_MIN_HVS_QP_SCALE                 0
#define RC_DEFAULT_HVS_QP_SCALE             2
#define RC_MAX_HVS_QP_SCALE                 4
#define RC_MIN_DELTA_QP                     0U
#define RC_MAX_DELTA_QP                     12U
#define RC_DEFAULT_MAX_DELTA_QP             10U
#define RC_DEFAULT_FORCE_I_QP               0U
#define RC_DEFAULT_FORCE_P_QP               0U
#define RC_DEFAULT_FORCE_B_QP               0U
#define RC_MIN_QP_MAP_ARRAY_COUNT           1U
#define RC_DEFAULT_QP_MAP_ARRAY_COUNT       0U

// GOP parameters
#define GOP_DECODING_REFRESH_TYPE_NON_IRAP  0
#define GOP_DECODING_REFRESH_TYPE_CRA       1
#define GOP_DECODING_REFRESH_TYPE_IDR       2
#define GOP_MIN_PRESET_IDX                  0U
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define GOP_DEFAULT_PRESET_IDX              9U
#else
#define GOP_DEFAULT_PRESET_IDX              2U
#endif
#define GOP_MAX_PRESET_IDX                  9U
#define GOP_420_PRESET_IDX1                 1U
#define GOP_420_PRESET_IDX2                 2U
#define GOP_420_PRESET_IDX6                 6U
#define GOP_420_PRESET_IDX9                 9U
#define GOP_MIN_CUSTOM_SIZE                 1
#define GOP_MAX_CUSTOM_SIZE                 8
#define GOP_PIC_TYPE_I                      0U
#define GOP_PIC_TYPE_P                      1U
#define GOP_PIC_TYPE_B                      2U
#define GOP_MIN_POC_OFFSET                  1
#define GOP_MAX_POC_OFFSET                  8
#define GOP_MIN_PIC_QP                      0U
#define GOP_MAX_PIC_QP                      51U
#define GOP_MIN_REF_L0_NUM                  0
#define GOP_MAX_REF_L0_NUM                  1
#define GOP_MIN_REF_L0_POC                  (-8)
#define GOP_MAX_REF_L0_POC                  8
#define GOP_MIN_REF_L1_POC                  (-8)
#define GOP_MAX_REF_L1_POC                  8
#define GOP_MIN_TEMPORAL_ID                 0U
#define GOP_MAX_TEMPORAL_ID                 6U

// longterm reference parameters
#define LONGTERM_PIC_MAX_USING_PERIOD       INT_MAX
#define LONGTERM_PIC_MAX_PERIOD             INT_MAX

// intra refresh parameters
#define INTRA_REFRESH_MODE_OFF              0
#define INTRA_REFRESH_ROW_MODE              1
#define INTRA_REFRESH_COLUMN_MODE           2
#define INTRA_REFRESH_STEP_MODE             3
#define INTRA_REFRESH_ADAPTIVE_MODE         4
#define INTRA_REFRESH_MAX_ARG               INT_MAX

// deblock filter parameters
#define DEBLK_FILTER_DISABLE_IDC0           0U
#define DEBLK_FILTER_DISABLE_IDC1           1U
#define DEBLK_FILTER_DISABLE_IDC2           2U
#define DEBLK_FILTER_MIN_DIV                (-6)
#define DEBLK_FILTER_MAX_DIV                6

// SAO parameters

// entropy parameters
#define ENTROPY_CODING_MODE_CAVLC           0U
#define ENTROPY_CODING_MODE_CABAC           1U

// VUI Timing parameters
#define VUI_TIMING_MAX_TICK                 INT_MAX
#define VUI_TIMING_DEFAULT_TICK             1000U
#define VUI_TIMING_MAX_TIME_SCALE           INT_MAX
#define VUI_TIMING_MIN_TICKS_POC            0U
#define VUI_TIMING_MAX_TICKS_POC            (INT_MAX - 1)
#define VUI_MAX_ASPECT_RATION_IDC           255U
#define VUI_DEFAULT_ASPECT_RATION_IDC       1U
#define VUI_MIN_ASPECT_RATION_IDC           0U
#define VUI_MAX_SAR_HEIGHT                  65535U
#define VUI_DEFAULT_SAR_HEIGHT              1U
#define VUI_MIN_SAR_HEIGHT                  1U
#define VUI_MAX_SAR_WIDTH                   65535U
#define VUI_DEFAULT_SAR_WIDTH               1U
#define VUI_MIN_SAR_WIDTH                   1U
#define VUI_H264_MAX_VIDEO_FORMAT           7U
#define VUI_H264_DEFAULT_VIDEO_FORMAT       0U
#define VUI_H264_MIN_VIDEO_FORMAT           0U
#define VUI_H265_MAX_VIDEO_FORMAT           5U
#define VUI_H265_DEFAULT_VIDEO_FORMAT       0U
#define VUI_H265_MIN_VIDEO_FORMAT           0U
#define VUI_MAX_COLOUR_PRI                  255U
#define VUI_DEFAULT_COLOUR_PRI              0U
#define VUI_MIN_COLOUR_PRI                  0U
#define VUI_MAX_TRANS_CHAR                  255U
#define VUI_DEFAULT_TRANS_CHAR              0U
#define VUI_MIN_TRANS_CHAR                  0U
#define VUI_MAX_MATRIX_COE                  255U
#define VUI_DEFAULT_MATRIX_COE              0U
#define VUI_MIN_MATRIX_COE                  0U


// slice parameters
#define SLICE_H264_MODE_OFF                 0
#define SLICE_H264_MB_MODE                  1
#define SLICE_H264_MIN_ARG                  6
#define SLICE_H264_MAX_ARG                  INT_MAX
#define SLICE_H264_MAX_SLICE_NUM            1500

#define SLICE_H265_INDEPENDENT_MODE_OFF     0
#define SLICE_H265_INDEPEND_CTU_MODE     1
#define SLICE_H265_INDEPEND_CTU_MODE_WITH_INT  2
#define SLICE_H265_INDEPENDENT_MIN_ARG      0
#define SLICE_H265_INDEPENDENT_MAX_ARG      UI16_MAX
#define SLICE_H265_DEPENDENT_MODE_OFF       0
#define SLICE_H265_DEPENDENT_CTU_MODE       1
#define SLICE_H265_DEPENDENT_BYTE_MODE      2
#define SLICE_H265_DEPENDENT_CTU_MODE_WITH_INT    3
#define SLICE_H265_DEPENDENT_BYTE_MODE_WITH_INT   4
#define SLICE_H265_DEPENDENT_MIN_ARG        0
#define SLICE_H265_DEPENDENT_MAX_ARG        UI16_MAX

// SEI user data
#define USER_DATA_MIN_LENGTH                0U
#define USER_DATA_MAX_LENGTH                1024U

// 3dnr
#define NR_MAX_INTRA_WEIGHT               31U
#define NR_MIN_INTRA_WEIGHT               0U
#define NR_DEFAULT_INTRA_WEIGHT           7U
#define NR_MAX_INTER_WEIGHT               31U
#define NR_MIN_INTER_WEIGHT               0U
#define NR_DEFAULT_INTER_WEIGHT           4U
#define NR_MAX_SIGMA                      255U
#define NR_MIN_SIGMA                      0U
#define NR_DEFAULT_SIGMA                  0U

// smart bg parameters
#define BG_THRESHOLD_MIN_DIFF               0
#define BG_THRESHOLD_MAX_DIFF               255
#define BG_THRESHOLD_DEFAULT_DIFF           8
#define BG_THRESHOLD_DEFAULT_MEAN_DIFF      1
#define BG_LAMBDA_MIN_QP                    0
#define BG_LAMBDA_MAX_QP                    255
#define BG_LAMBDA_DEFAULT_QP                32
#define BG_DELTA_MIN_QP                     (-16)
#define BG_DELTA_MAX_QP                     15
#define BG_DELTA_DEFAULT_QP                 3

// h265 predict unit parameters
#define PRED_UNIT_MIN_NUM_MERGE             0U
#define PRED_UNIT_MAX_NUM_MERGE             2U

// Transform parameters
#define TRANS_CHROMA_MIN_QP_OFFSET          (-12)
#define TRANS_CHROMA_MAX_QP_OFFSET          12
#define TRANS_CHROMA_CB_DEFAULT_QP_OFFSET   0
#define TRANS_CHROMA_CR_DEFAULT_QP_OFFSET   0
#define TRANS_SCALING_LIST_MODE_OFF         0U
#define TRANS_SCALING_LIST_MODE_USER        1U
#define TRANS_SCALING_LIST_MODE_DEFAULT     2U
#define TRANS_SCALING_LIST_MIN_VALUE        1
#define TRANS_SCALING_LIST_MAX_VALUE        255

// Mode decision parameters
#define MODE_DECISION_MIN_DELTA_RATE        0
#define MODE_DECISION_MAX_DELTA_RATE        255
#define MODE_DECISION_DEFAULT_DELTA_RATE    0

// Force picture type
#define FORCE_PIC_TYPE_I                    0U
#define FORCE_PIC_TYPE_P                    1U
#define FORCE_PIC_TYPE_B                    2U
#define FORCE_PIC_TYPE_IDR                  3U
#define FORCE_PIC_TYPE_CRA                  4U

// Force IDR Header
#define FORCE_IDR_HEADER_0                  0U
#define FORCE_IDR_HEADER_1                  1U
#define FORCE_IDR_HEADER_2                  2U

// Recommended encode mode
#define RECOMMENEDED_ENC_MODE_0             0
#define RECOMMENEDED_ENC_MODE_1             1
#define RECOMMENEDED_ENC_MODE_2             2
#define RECOMMENEDED_ENC_MODE_3             3

// Explicit Header status
#define EXPLICIT_HEADER_DEFAULT_STATUS              1

// ROI Avg QP
#define ROI_DEFAULT_AVG_QP                  0

// ROI
#define ROI_CTU_DISABE_MODE                 0U
#define ROI_CTU_ROI_MODE                    1U
#define ROI_CTU_ROI_QP_MODE                 2U
#define ROI_CTU_MIN_IMPORTANT_LEVEL         0U
#define ROI_CTU_MAX_IMPORTANT_LEVEL         8U
#define ROI_CTU_MIN_QP                      0U
#define ROI_CTU_MAX_QP                      51U
#define ROI_CTU_MIN_DELTA_QP                0U
#define ROI_CTU_MAX_DELTA_QP                51U
#define ROI_CTU_DEFAULT_DELTA_QP            3U

// TRANSBITRATE
#define RC_TRANS_MIN_BIT_RATE               0U
#define RC_TRANS_MAX_BIT_RATE               700000U
#define RC_TRANS_DEFAULT_BIT_RATE           0U

typedef enum ENC_CONFIG_MESSAGE {
	ENC_CONFIG_NONE = (0UL << 0U),
	ENC_CONFIG_LONGTERM_REF = (1UL << 0U),
	ENC_CONFIG_INTRA_REFRESH = (1UL << 1U),
	ENC_CONFIG_RATE_CONTROL = (1UL << 2U),
	ENC_CONFIG_DEBLK_FILTER = (1UL << 3U),
	ENC_CONFIG_SAO = (1UL << 4U),
	ENC_CONFIG_ENTROPY = (1UL << 5U),
	ENC_CONFIG_VUI_TIMING = (1UL << 6U),
	ENC_CONFIG_SLICE = (1UL << 7U),
	ENC_CONFIG_REQUEST_IDR = (1UL << 8U),
	ENC_CONFIG_SKIP_PIC = (1UL << 9U),
	ENC_CONFIG_SMART_BG = (1UL << 10U),
	ENC_CONFIG_MONOCHROMA = (1UL << 11U),
	ENC_CONFIG_PRED_UNIT = (1UL << 12U),
	ENC_CONFIG_TRANSFORM = (1UL << 13U),
	ENC_CONFIG_ROI = (1UL << 14U),
	ENC_CONFIG_MODE_DECISION = (1UL << 15U),
	ENC_CONFIG_USER_DATA = (1UL << 16U),
	ENC_CONFIG_MJPEG = (1UL << 17U),
	ENC_CONFIG_JPEG = (1UL << 18U),
	ENC_CONFIG_CAMERA = (1UL << 19U),
	ENC_CONFIG_INSERT_USERDATA = (1UL << 20U),
	ENC_CONFIG_VUI = (1UL << 21U),
	ENC_CONFIG_3DNR = (1UL << 22U),
	ENC_CONFIG_REQUEST_IDR_HEADER = (1UL << 23U),
	ENC_CONFIG_ENABLE_IDR = (1UL << 24U),
	ENC_CONFIG_ENCODE_MODE = (1UL << 25U),
	ENC_CONFIG_ENABLE_EXP_HEADER = (1UL << 26U),
	ENC_CONFIG_ROI_AVG_QP = (1UL << 27U),
	ENC_CONFIG_ROI_EX = (1UL << 28U),
	ENC_CONFIG_TRANS_BITRATE = (1UL << 29U),
	ENC_CONFIG_TOTAL = (1UL << 30U),
} ENC_CONFIG_MESSAGE;

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	media_codec_id_t mc_video_get_h26x_base_type(media_codec_id_t codec_id);
#else
	#define mc_video_get_h26x_base_type(codec_id)	(codec_id)
#endif
	Int32 mc_video_check_h264_cbr_params(const mc_h264_cbr_params_t *params);
	Int32 mc_video_check_h264_vbr_params(const mc_h264_vbr_params_t *params);
	Int32 mc_video_check_h264_avbr_params(const mc_h264_avbr_params_t *params);
	Int32 mc_video_check_h264_fixqp_params(const mc_h264_fix_qp_params_t *params);
	Int32 mc_video_check_h264_qpmap_params(const mc_h264_qp_map_params_t *params,
			hb_s32 width, hb_s32 height);
	Int32 mc_video_check_h265_cbr_params(const mc_h265_cbr_params_t *params);
	Int32 mc_video_check_h265_vbr_params(const mc_h265_vbr_params_t *params);
	Int32 mc_video_check_h265_avbr_params(const mc_h265_avbr_params_t *params);
	Int32 mc_video_check_h265_fixqp_params(const mc_h265_fix_qp_params_t *params);
	Int32 mc_video_check_h265_qpmap_params(const mc_h265_qp_map_params_t * params,
			hb_s32 width, hb_s32 height, ProductId product_id);
	Int32 mc_video_check_transrate_params(const hb_u32 * params,
			ProductId product_id);
	Int32 mc_video_check_rate_control_undymaic_params(const mc_rate_control_params_t *params,
			const mc_rate_control_params_t *prevParams);
	Int32 mc_video_check_rate_control_params(const mc_rate_control_params_t* params,
			hb_s32 width, hb_s32 height, ProductId product_id);
	void mc_video_get_default_h264_cbr_params(mc_h264_cbr_params_t *params);
	void mc_video_get_default_h264_vbr_params(mc_h264_vbr_params_t *params);
	void mc_video_get_default_h264_avbr_params(mc_h264_avbr_params_t *params);
	void mc_video_get_default_h264_qpmap_params(mc_h264_qp_map_params_t *params);
	void mc_video_get_default_h264_fixqp_params(mc_h264_fix_qp_params_t *params);
	void mc_video_get_default_h265_cbr_params(mc_h265_cbr_params_t *params);
	void mc_video_get_default_h265_vbr_params(mc_h265_vbr_params_t *params);
	void mc_video_get_default_h265_avbr_params(mc_h265_avbr_params_t *params);
	void mc_video_get_default_h265_qpmap_params(mc_h265_qp_map_params_t *params);
	void mc_video_get_default_h265_fixqp_params(mc_h265_fix_qp_params_t *params);
	void mc_video_get_default_transrate_params(hb_u32 * params);
	Int32 mc_video_get_default_rate_control_params(mc_rate_control_params_t* params);
	void mc_video_set_dynamic_transrate_params(EncChangeParam * dynamicParams,
			VideoEncConfig * encConfig,
			hb_u32 * params);
	Int32 mc_video_set_dynamic_rate_control_params(EncChangeParam *dynamicParams,
			VideoEncConfig *encConfig,
			mc_rate_control_params_t *params);
	Int32 mc_video_check_custom_gop_params(const mc_video_gop_params_t *params,
			hb_s32 product_id);
	Int32 mc_video_check_gop_params(const mc_video_gop_params_t * params,
			hb_s32 product_id);
	Int32 mc_video_check_h264enc_params(const mc_video_codec_enc_params_t *params,
			hb_s32 product_id);
	Int32 mc_video_check_h265enc_params(const mc_video_codec_enc_params_t *params,
			hb_s32 product_id);
	Int32 mc_video_check_h264dec_params(const mc_video_codec_dec_params_t *params,
			hb_s32 product_id);
	Int32 mc_video_check_h265dec_params(const mc_video_codec_dec_params_t *params,
			hb_s32 product_id);
	Int32 mc_video_check_mc_context_init_validity(hb_s32 product_id,
			media_codec_id_t id, BOOL encoder);
	Int32 mc_video_check_mc_context_validity(const media_codec_context_t *ctx,
			hb_s32 product_id, hb_s32 chip_id);
	void mc_video_get_default_h264enc_params(mc_video_codec_enc_params_t *params);
	void mc_video_get_default_h265enc_params(mc_video_codec_enc_params_t *params);
	void mc_video_get_default_h264dec_params(mc_video_codec_dec_params_t *params);
	void mc_video_get_default_h265dec_params(mc_video_codec_dec_params_t *params);
	void mc_video_print_videoEnc_params(EncOpenParam * params,
			VideoEncConfig * inputEncConfig);
	Int32 mc_video_setup_videoenc_params(media_codec_context_t * ctx,
			EncOpenParam * params,
			VideoEncConfig * inputEncConfig);
	Int32 mc_video_setup_videodec_params(media_codec_context_t * ctx,
			DecOpenParam * params,
			VideoDecConfig * inputDecConfig);
	Int32 mc_video_check_longtermRef_params(const mc_video_longterm_ref_mode_t *params);
	void mc_video_get_default_longtermRef_params(mc_video_longterm_ref_mode_t * params);
	Int32 mc_video_set_dynamic_longtermRef_params(EncChangeParam *dynamicParams,
			VideoEncConfig * encConfig,
			mc_video_longterm_ref_mode_t* params);
	Int32 mc_video_check_intraRefresh_params(const mc_video_intra_refresh_params_t* params,
			media_codec_id_t id, ProductId product_id);
	void mc_video_get_default_intraRefresh_params(mc_video_intra_refresh_params_t * params,
		media_codec_id_t id);
	Int32 mc_video_check_deblkFilter_params(const mc_video_deblk_filter_params_t *params,
			media_codec_id_t id);
	void mc_video_get_default_deblkFilter_params(mc_video_deblk_filter_params_t * params,
			media_codec_id_t id);
	Int32 mc_video_set_dynamic_deblkFilter_params(EncChangeParam *dynamicParams,
			VideoEncConfig * encConfig,
			mc_video_deblk_filter_params_t * params);
	Int32 mc_video_check_sao_params(const mc_h265_sao_params_t * params);
	void mc_video_get_default_sao_params(mc_h265_sao_params_t * params);
	Int32 mc_video_check_entropy_params(const mc_h264_entropy_params_t *params);
	void mc_video_get_default_entropy_params(mc_h264_entropy_params_t *params);
	Int32 mc_video_set_dynamic_entropy_params(EncChangeParam *dynamicParams,
			VideoEncConfig * encConfig,
			const mc_h264_entropy_params_t *params);
	Int32 mc_video_check_VUITiming_params(const mc_video_vui_timing_params_t
			* params, media_codec_id_t id);
	void mc_video_get_default_VUITiming_params(mc_video_vui_timing_params_t* params,
			media_codec_id_t id,
			Uint32 frameRate);
	Int32 mc_video_check_VUI_params(const mc_video_vui_params_t *params,
			media_codec_id_t id);
	void mc_video_get_default_VUI_params(mc_video_vui_params_t *params,
			media_codec_id_t id, Uint32 frameRate);
	Int32 mc_video_set_dynamic_vui_params(EncChangeParam * dynamicParams,
			VideoEncConfig *encConfig,
			const mc_video_vui_params_t * params);
	Int32 mc_video_check_slice_params(const mc_video_slice_params_t *params,
			media_codec_id_t id, int32_t width, int32_t height);
	void mc_video_get_default_slice_params(mc_video_slice_params_t * params,
			media_codec_id_t id);
	Int32 mc_video_set_dynamic_slice_params(EncChangeParam * dynamicParams,
			VideoEncConfig *encConfig,
			const mc_video_slice_params_t *params);
	Int32 mc_video_check_userdata_params(
			const mc_external_user_data_info_t * params);
	Int32 mc_video_set_dynamic_userdata_params(EncChangeParam * dynamicParams,
			VideoEncConfig * encConfig,
			const mc_external_user_data_info_t * params);
	Int32 mc_video_check_forcePicType_params(const mc_video_force_pic_type_t* params,
			media_codec_id_t id);
	void mc_video_get_default_forcePicType_params(mc_video_force_pic_type_t * params,
			media_codec_id_t id);
	Int32 mc_video_set_dynamic_forcePicType_params(EncChangeParam *dynamicParams,
			VideoEncConfig *encConfig,
			const mc_video_force_pic_type_t* params);
	Int32 mc_video_set_dynamic_enableIdr_params(
			EncChangeParam * dynamicParams,
			VideoEncConfig * encConfig,
			int32_t enable);
	Int32 mc_video_check_forceIdrHeader_params(uint32_t force_header);
	Int32 mc_video_set_dynamic_forceIdrHeader_params(
			EncChangeParam * dynamicParams,
			VideoEncConfig * encConfig,
			const hb_u32 *params);
	Int32 mc_video_check_smartBG_params(const mc_video_smart_bg_enc_params_t* params);
	void mc_video_get_default_smartBG_params(mc_video_smart_bg_enc_params_t* params);
	Int32 mc_video_set_dynamic_smartBG_params(EncChangeParam *  dynamicParams,
			VideoEncConfig *encConfig,
			const mc_video_smart_bg_enc_params_t *params);
	Int32 mc_video_check_3dnr_params(const mc_video_3dnr_enc_params_t *params);
	void mc_video_get_default_3dnr_params(mc_video_3dnr_enc_params_t *params);
	Int32 mc_video_set_dynamic_3dnr_params(EncChangeParam * dynamicParams,
			VideoEncConfig *encConfig,
			const mc_video_3dnr_enc_params_t *params);
	Int32 mc_video_check_monochroma_params(const mc_video_monochroma_params_t *params);
	void mc_video_get_default_monochroma_params(mc_video_monochroma_params_t * params);
	Int32 mc_video_check_predUnit_params(const mc_video_pred_unit_params_t *params,
			media_codec_id_t id);
	void mc_video_get_default_predUnit_params(mc_video_pred_unit_params_t *params,
			media_codec_id_t id);
	Int32 mc_video_set_dynamic_predUnit_params(EncChangeParam *dynamicParams,
			VideoEncConfig *encConfig,
			const mc_video_pred_unit_params_t *params);
	Int32 mc_video_check_transform_params(const mc_video_transform_params_t* params,
			media_codec_id_t id, hb_s32 product_id);
	void mc_video_get_default_transform_params(mc_video_transform_params_t *params,
			media_codec_id_t id);
	Int32 mc_video_set_dynamic_transform_params(EncChangeParam *dynamicParams,
			VideoEncConfig * encConfig,
			mc_video_transform_params_t *params);
	Int32 mc_video_get_roi_mode(const mc_rate_control_params_t *params,
			hb_u32 *roi_mode, ProductId product_id);
	Int32 mc_video_check_roi_params(
			const mc_video_roi_params_t * params,
			media_codec_id_t id, hb_s32 width, hb_s32 height);
	void mc_video_get_default_roi_params(mc_video_roi_params_t * params);
	Int32 mc_video_set_dynamic_roi_params(EncChangeParam * dynamicParams,
			VideoEncConfig *encConfig,
			const mc_video_roi_params_t * params);
	Int32 mc_video_check_roi_avgQP_params(const hb_u32 * params,
			ProductId product_id);
	void mc_video_get_default_roi_avgQP_params(hb_u32 * params);
	Int32 mc_video_set_dynamic_roi_avgQP_params(EncChangeParam * dynamicParams,
			VideoEncConfig *encConfig,
			const hb_u32 * params);
	Int32 mc_video_check_roi_params_ex(const mc_video_roi_params_ex_t * params,
			media_codec_id_t id, hb_s32 width, hb_s32 height);
	//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
	void mc_video_get_default_roi_params_ex(hb_u32 roi_idx,
			mc_video_roi_params_ex_t * params);
	//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
	Int32 mc_video_set_dynamic_roi_params_ex(EncChangeParam * dynamicParams,
			VideoEncConfig * encConfig,
			const mc_video_roi_params_ex_t * params);
	Int32 mc_video_check_modeDecision_params(const mc_video_mode_decision_params_t* params);
	void mc_video_get_default_modeDecision_params(mc_video_mode_decision_params_t * params);
	Int32 mc_video_set_dynamic_modeDecision_params(EncChangeParam *dynamicParams,
			VideoEncConfig *encConfig,
			const mc_video_mode_decision_params_t* params);
	Int32 mc_video_check_encodeMode_params(hb_s32 mode);
	void mc_video_get_default_encodeMode_params(hb_s32 *mode);
	void mc_video_get_default_explicitHeader_params(hb_s32 *status);
	hb_u32 mc_video_get_enc_frame_rate(media_codec_context_t * context);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_CODEC_VIDEO_H */
