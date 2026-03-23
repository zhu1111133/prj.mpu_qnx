/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HB_IDU_COMMON_H
#define HB_IDU_COMMON_H

#ifdef HOBOT_MCU_CAMSYS
#include "camsys_common.h"
#endif

#ifdef __linux__
#include <linux/kernel.h>
#endif
#ifndef IDU_PRINT_INFO
#define IDU_PRINT_INFO "IDU"
#endif

#ifndef __FILENAME__
#define __FILENAME__ (&(__builtin_strrchr(__FILE__, '/')[1]))
#endif

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IDU_INFO(format, ...) \
		osal_pr_info("[I|%s|%s+%d]: " format  , \
		 IDU_PRINT_INFO, __FILENAME__, __LINE__, ##__VA_ARGS__);
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IDU_WARN(format, ...) \
		osal_pr_warn("[W|%s|%s+%d]: " format  , \
		 IDU_PRINT_INFO, __FILENAME__, __LINE__, ##__VA_ARGS__);
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IDU_DBG(format, ...) \
		osal_pr_debug("[D|%s|%s+%d]: " format  , \
		 IDU_PRINT_INFO, __FILENAME__, __LINE__, ##__VA_ARGS__);
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IDU_ERR(format, ...) \
		osal_pr_err("[E|%s|%s+%d]: " format  , \
		 IDU_PRINT_INFO, __FILENAME__, __LINE__, ##__VA_ARGS__);


#define IDU_DEV_NAME "idu"
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define IDU_DEV_NUM  1U /**< IDU number of controller */
#else
#define IDU_DEV_NUM  2U /**< IDU number of controller */
#endif
#define MAX_FRAME_BUF_WIDTH	(3840U)
#define MAX_FRAME_BUF_HIGHT	(2160U)
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define MAX_FRAME_IN_WIDTH	(3840U) /**< MAX frame width per layer */
#else
#define MAX_FRAME_IN_WIDTH	(2880U) /**< MAX frame width per layer */
#endif

#define MAX_FRAME_IN_HIGHT	(2160U) /**< MAX frame hight per layer */
#define MAX_FRAME_OUTPUT_WIDTH	(3840U) /**< MAX frame width per layer */
#define MAX_FRAME_OUTPUT_HIGHT	(2160U) /**< MAX frame hight per layer */
#define PALETTE_SRAM_SIZE	(256U)  /**< IDU color palette entries */

/**
 * @enum idu_dev_index
 * IDU index of the controller
 */
enum idu_dev_index {
	IDU0 = 0,
	IDU1 = 1,
};

/**
 * @enum idu_planar_e
 * YUV planar index
 */
enum idu_planar_e {
	Y_PLANAR = 0U,
	U_PLANAR = 1U,
	V_PLANAR = 2U,
	MAX_PLANAR = 3U,
};

/**
 * @enum idu_alpha_select_e
 * IDU alpha select mode.
 * Note: layer B has higher priority, BR is alpha value of layer B.
 * choose whether the higher the alpha value is, the more transparent it is.
 */
enum idu_alpha_select_e {
	/* 0: (layerA * (~BR + 1) + layerB * BR) >> 8 */
	ALPHA_SELECT_0 = 0, /**< the smaller alpha value get more transparent, 0 is transparent, 255 is non-transparent  */
	/* 1: (layerA * BR + layerB * (~BR + 1)) >> 8 */
	ALPHA_SELECT_1 = 1, /**< the larger alpha value get more transparent, 255 is transparent, 0 is non-transparent  */
};

/**
 * @enum idu_overlay_mode_e
 * IDU overlay mode.
 * Set overlay mode for layer when the layer merging with merged result output by the pipeline backward.
 */
enum idu_overlay_mode_e {
	OV_MODE_TRANSPARENT = 0,
	OV_MODE_AND = 1,
	OV_MODE_OR = 2,
	OV_MODE_INV = 3,
};

/**
 * @enum idu_priority_e
 * IDU priority of read channel.
 * Set overlay mode for layer when the layer merging with merged result output by the pipeline backward.
 */
enum idu_priority_e {
	IDU_PRI_1 = 0,
	IDU_PRI_2 = 1,
	IDU_PRI_3 = 2,
	IDU_PRI_4 = 3,
	IDU_PRI_5 = 4,
	IDU_PRI_6 = 5,
	IDU_PRI_MAX = 6,
};

/**
 * @enum idu_scale_algoritm_e
 * select scale algoritm
 */
enum idu_scale_algoritm_e {
	ALGO_BILINEAR = 0,
	ALGO_DDT = 1,
};

/**
 * @enum idu_capture_source_e
 * write back source
 */
enum idu_capture_source_e {
	OVERLAY_OUTPUT = 0,
	DE_OUTPUT = 1,
};

/**
 * @enum idu_input_channel
 * input channel index
 */
enum idu_input_channel {
	IDU_CHANNEL1 = 0U,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	IDU_CHANNEL2 = 1U,
	IDU_CHANNEL3 = 2U,
	IDU_CHANNEL4 = 3U,
#ifdef CONFIG_HOBOT_CHIP_J6X
	IDU_CHANNEL5 = 4U,
	IDU_CHANNEL6 = 5U,
#endif
#endif
	IDU_CHANNEL_NUM,
};

enum idu_event_type_e {
	IDU_NONE,
	IDU_DONE,
	IDU_ERROR,
	IDU_RUN,
	IDU_EXIT,
};

/**
 * @enum idu_format_yuv_e
 * data format of input YUV channel, IDU_CHANNEL1/IDU_CHANNEL2 is YUV channel for J5
 * data format of input YUV channel, IDU_CHANNEL1/IDU_CHANNEL2/IDU_CHANNEL5/IDU_CHANNEL6
 * is YUV channel for J6X
 */
enum idu_format_yuv_e {
	FORMAT_YUV422_UYVY = 0,
	FORMAT_YUV422_VYUY = 1,
	FORMAT_YUV422_YUYV = 2,
	FORMAT_YUV422_YVYU = 3,
	FORMAT_YUV422SP_UV = 4,
	FORMAT_YUV422SP_VU = 5,
	FORMAT_YUV420SP_UV = 6,
	FORMAT_YUV420SP_VU = 7,
	FORMAT_YUV422P_UV  = 8,
	FORMAT_YUV422P_VU  = 9,
	FORMAT_YUV420P_UV  = 10,
	FORMAT_YUV420P_VU  = 11,
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	FORMAT_YUV422SP_UV_10_8_8 = 20,
	FORMAT_YUV422SP_VU_10_8_8 = 21,
	FORMAT_YUV420SP_UV_10_8_8 = 22,
	FORMAT_YUV420SP_VU_10_8_8 = 23,
	FORMAT_YUV422SP_UV_12_8_8 = 36,
	FORMAT_YUV422SP_VU_12_8_8 = 37,
	FORMAT_YUV420SP_UV_12_8_8 = 38,
	FORMAT_YUV420SP_VU_12_8_8 = 39,
#endif
	FORMAT_MAX_NUM,
};

/**
 * @enum idu_format_rgb_e
 * data format of input RGB channel, IDU_CHANNEL3/IDU_CHANNEL4 is RGB channel
 */
enum idu_format_rgb_e {
	FORMAT_8BPP     = 0,
	FORMAT_RGB565   = 1,
	FORMAT_RGB888UP = 2,
	FORMAT_RGB888P  = 3,
	FORMAT_ARGB8888 = 4,
	FORMAT_RGBA8888 = 5,
};

/**
 * @enum idu_format_dpi_e
 * data format of output DPI interface
 */
enum idu_format_dpi_e {
	DPI_RGB888 = 0,
	DPI_RGB666CFG1 = 1,
	DPI_RGB666CFG2 = 2,
	DPI_RGB565CFG1 = 3,
	DPI_RGB565_CFG2 = 4,
	DPI_RGB565_CFG3 = 5,
	DPI_YUV = 6,
};

#ifdef  CONFIG_HOBOT_CHIP_J5
enum idu_out_format_e {
	IDU_OUT_FORMAT_RGB,
	IDU_OUT_FORMAT_YUV444,
	IDU_OUT_FORMAT_NV16,
};
#endif

/**
 * @enum idu_format_capture_e
 * data format of writeback channel
 */
enum idu_format_capture_e {
	CAPTURE_FORMAT_YUV422_UYVY = 0,
	CAPTURE_FORMAT_YUV422_VYUY = 1,
	CAPTURE_FORMAT_YUV422_YUYV = 2,
	CAPTURE_FORMAT_YUV422_YVYU = 3,
	CAPTURE_FORMAT_YUV420SP_UV = 4,
	CAPTURE_FORMAT_YUV420SP_VU = 5,
	CAPTURE_FORMAT_RGB888      = 6,
};

/**
 * @enum gamma_segment
 * gamma index, there has 31 groups of gamma
 */
enum gamma_segment {
	SEG_X1_X4,
	SEG_X5_X8,
	SEG_X9_X12,
	SEG_X13_X15,
	SEG_Y1_Y4,
	SEG_Y5_Y8,
	SEG_Y9_Y12,
	SEG_Y13_Y15,
	GAMMA_SEG_NUM,
};

/**
 * @enum gamma_ch
 * gamma channel, include R channel, G channel, B channel.
 * a entry includes R channel, G channel, B channel.There is a total of GAMMA_SEG_NUM entries.
 */
enum gamma_ch {
	CH_R,
	CH_G,
	CH_B,
	GAMMA_CH_NUM,
};

/**
 * @enum idu_bg_mode
 * idu background and VPG mode
 */
enum idu_bg_mode {
	BG_PURE_COLOR = 0,
#ifdef CONFIG_HOBOT_CHIP_J6X
	BG_HORI_CB = 1,
	BG_VERTI_CB = 2,
	BG_WHITE_BRD = 3,
	BG_MODE_NUM = 4,
#endif
};

/**
 * @struct idu_keycolor_cfg
 * @brief the range of keycolor, if low and high are equal, filter only low color.
 * @NO{S12E01C02}
 */
struct idu_keycolor_cfg {
#ifdef CONFIG_HOBOT_CHIP_J6X
	/**
	 * @var idu_keycolor_cfg::low
	 * Low level of key color range, YUV444 format Y:U:V(23-bit->0-bit)
	 * range:[0, 0xffffff]; default: 0
	 */
	uint32_t low;

	/**
	 * @var idu_keycolor_cfg::high
	 * High level of key color range, YUV444 format Y:U:V(23-bit->0-bit)
	 * range:[0, 0xffffff]; default: 0
	 */
	uint32_t high;
#elif CONFIG_HOBOT_CHIP_J5
	uint32_t keycolor;
#endif

	bool dirty;
};

/**
 * @struct idu_roi_cfg
 * @brief roi configuration
 * @NO{S12E01C02}
 */
struct idu_roi_cfg {
	/**
	 * @var idu_roi_cfg::x
	 * Top left coordinate x
	 * range:[0, MAX_FRAME_IN_WIDTH); default: 0
	 */
	uint32_t x;

	/**
	 * @var idu_roi_cfg::y
	 * Top left coordinate y
	 * range:[0, MAX_FRAME_IN_HIGH); default: 0
	 */
	uint32_t y;

	/**
	 * @var idu_roi_cfg::width
	 * roiped width starting at x
	 * range:[0, MAX_FRAME_IN_WIDTH - x]; default: 0
	 */
	uint32_t width;

	/**
	 * @var idu_roi_cfg::high
	 * roiped height starting at y
	 * range:[0, MAX_FRAME_IN_HIGH - y]; default: 0
	 */
	uint32_t height;

	bool dirty;
};

/**
 * @struct idu_alpha_blending_cfg
 * @brief alpha blending configuration
 * @NO{S12E01C02}
 */
struct idu_alpha_blending_cfg {
	/**
	 * @var idu_alpha_blending_cfg::priority
	 * priority of channel
	 * range:[IDU_PRI_1, IDU_PRI_6]; default: 0
	 */
	enum idu_priority_e     priority;

	/**
	 * @var idu_alpha_blending_cfg::ov_en
	 * overlay enable
	 * range:[0, 1]; default: 0
	 */
	uint8_t                    ov_en;

	/**
	 * @var idu_alpha_blending_cfg::ov_mode
	 * overlay mode
	 * range:[OV_MODE_TRANSPARENT, OV_MODE_INV]; default: 0
	 */
	enum idu_overlay_mode_e ov_mode;

	/**
	 * @var idu_alpha_blending_cfg::alpha_en
	 * alpha-blending enable
	 * range:[0, 1]; default: 0
	 */
	uint8_t                    alpha_en;

	/**
	 * @var idu_alpha_blending_cfg::alpha_sel
	 * alpha slect mode
	 * range:[ALPHA_SELECT_0, ALPHA_SELECT_1]; default: 0
	 */
	enum idu_alpha_select_e alpha_sel;

	/**
	 * @var idu_alpha_blending_cfg::global_alpha
	 * global alpha value
	 * range:[0, 0xff]; default: 0
	 */
	uint32_t                global_alpha;

	bool dirty;
};

/**
 * @struct idu_position_cfg
 * @brief display position configuration
 * @NO{S12E01C02}
 */
struct idu_position_cfg {
	/**
	 * @var idu_position_cfg::xposition
	 * Top left coordinate x
	 * range:[0, MAX_FRAME_OUTPUT_WIDTH); default: 0 12bit
	 */
	uint32_t                xposition;

	/**
	 * @var idu_position_cfg::yposition
	 * Top left coordinate y
	 * range:[0, MAX_FRAME_OUTPUT_HIGHT); default: 0
	 */
	uint32_t                yposition;

	bool dirty;
};

/**
 * @struct idu_scaling_cfg
 * @brief display scaling configuration
 * @NO{S12E01C02}
 */
struct idu_scaling_cfg {
	/**
	 * @var idu_scaling_cfg::enable
	 * enable scaling or bypass up-scaling, don't support down-scaling.
	 * notice: 2 rgb layer don't support up-scaling.
	 */
	uint8_t enable;

	/**
	 * @var idu_scaling_cfg::algorithm
	 * Algorithm used by the scaling module
	 * range:[ALGO_BILINEAR, ALGO_DDT]; default: ALGO_BILINEAR
	 */
	enum idu_scale_algoritm_e algorithm;

#ifdef CONFIG_HOBOT_CHIP_J5
	/**
	 * @var idu_scaling_cfg::src_width
	 * Src width of the image output the scaling module
	 * range:(0, MAX_FRAME_OUTPUT_WIDTH]; default: 0
	 */
	uint32_t src_width;

	/**
	 * @var idu_scaling_cfg::src_height
	 * Src height of the image output the scaling module
	 * range:(0, MAX_FRAME_OUTPUT_HIGHT]; default: 0
	 */
	uint32_t src_height;
#endif

	/**
	 * @var idu_scaling_cfg::dst_width
	 * Dst width of the image output the scaling module
	 * range:(0, MAX_FRAME_OUTPUT_WIDTH]; default: 0
	 */
	uint32_t dst_width;

	/**
	 * @var idu_scaling_cfg::dst_height
	 * Dst height of the image output the scaling module
	 * range:(0, MAX_FRAME_OUTPUT_HIGHT]; default: 0
	 */
	uint32_t dst_height;

	/**
	 * @var idu_scaling_cfg::step_x
	 * horizontal step for up-scaling
	 * range:[0, 4096 * (src_width -1) / (dst_width -1)]; default: 0
	 */
	uint32_t step_x;

	/**
	 * @var idu_scaling_cfg::step_y
	 * vertical step for up-scaling.
	 * range:[0, 4096 * (src_height -1) / (dst_height -1)]; default: 0
	 */
	uint32_t step_y;

	bool dirty;
};

/**
 * @struct idu_scaling_ex_cfg
 * @brief display scaling configuration
 * @NO{S12E01C02}
 */
struct idu_scaling_ex_cfg {
	/**
	 * @var idu_scaling_cfg::enable
	 * enable scaling or bypass up-scaling, don't support down-scaling.
	 * notice: 2 rgb layer don't support up-scaling.
	 */
	uint8_t enable;

	/**
	 * @var idu_scaling_cfg::src_width
	 * Src width of the image output the scaling module
	 * range:(0, MAX_FRAME_OUTPUT_WIDTH]; default: 0
	 */
	uint32_t src_width;

	/**
	 * @var idu_scaling_cfg::src_height
	 * Src height of the image output the scaling module
	 * range:(0, MAX_FRAME_OUTPUT_HIGHT]; default: 0
	 */
	uint32_t src_height;

	/**
	 * @var idu_scaling_cfg::dst_width
	 * Dst width of the image output the scaling module
	 * range:(0, MAX_FRAME_OUTPUT_WIDTH]; default: 0
	 */
	uint32_t dst_width;

	/**
	 * @var idu_scaling_cfg::dst_height
	 * Dst height of the image output the scaling module
	 * range:(0, MAX_FRAME_OUTPUT_HIGHT]; default: 0
	 */
	uint32_t dst_height;
	bool dirty;
};

/**
 * @struct idu_channel_base_cfg
 * @brief base configuration
 * @NO{S12E01C02}
 */
struct idu_channel_base_cfg {
	/**
	 * @var idu_channel_base_cfg::enable
	 * Channel enable flag
	 * range:[0, 1]; default: 0, 0 disable layer, 1 enable layer
	 */
	uint8_t                 enable;

	/**
	 * @var idu_channel_base_cfg::format
	 * Image format
	 * range:[FORMAT_YUV422_UYVY, FORMAT_YUV420P_VU]; default: 0
	 * range:[FORMAT_8BPP, FORMAT_RGBA8888]; default: 0
	 */
	uint32_t                format;

	/*
	 * @var idu_channel_base_cfg::endian_sel
	 * only for ARGB/RGBA input format
	 * range:[0, 1]; default: 0, 0 is little-endian, 1 is big-endian
	 */
	uint32_t                endian_sel;

	/**
	 * @var idu_channel_base_cfg::rgb565_convert_sel
	 * RGB565TORGB888 algorithm
	 * range:[0, 1]; default: 0, 0: zero padding, 1: compensate low bits
	 */
	uint32_t                rgb565_convert_sel;

	/**
	 * @var idu_channel_base_cfg::palette
	 * color palette table
	 * range:[0, 0xff]; default: 0
	 */
	uint32_t                palette[PALETTE_SRAM_SIZE];

	/**
	 * @var idu_channel_base_cfg::img_width
	 * Image source width
	 * range:(0, MAX_FRAME_IN_WIDTH]; default: 0
	 */
	uint32_t                img_width;

	/**
	 * @var idu_channel_base_cfg::img_height
	 * Image source height
	 * range:(0, MAX_FRAME_HIGHT]; default: 0
	 */
	uint32_t                img_height;

	/**
	 * @var idu_channel_base_cfg::flip_en
	 * flip: flip_y
	 * range:[0, 1]; default: 0
	 */
	uint8_t                 flip_en;

	/**
	 * @var idu_channel_base_cfg::mirror_en
	 * mirror: flip_x, flip_en && mirror_en is flip_xy
	 * range:[0, 1]; default: 0
	 */
	uint8_t                 mirror_en;
	uint32_t                threshold;

	bool dirty;
};

/**
 * @struct idu_channel_cfg
 * @brief idu channel structure
 * @NO{S12E01C02}
 */
struct idu_channel_cfg {
	/**
	 * @var idu_channel_cfg::id
	 * Channel id
	 * range:[IDU_CHANNEL1, IDU_CHANNEL4]; default: 0 for J5
	 * range:[IDU_CHANNEL1, IDU_CHANNEL6]; default: 0 for J6X
	 */
	uint8_t                 id;

	/* Buffer info */
	uint32_t                planar_num;
	uint32_t                planar_size[MAX_PLANAR];
	uint32_t                total_size;

	struct idu_channel_base_cfg base;

	/**
	 * @var idu_channel_cfg::roi
	 * Crop Size
	 */
	struct idu_roi_cfg    roi;

	/**
	 * @var idu_channel_cfg::pos
	 * Display Postion
	 */
	struct idu_position_cfg  pos;

	/**
	 * @var idu_channel_cfg::keycolor
	 * Keycolor in YUV format and YUV layer
	 */
	struct idu_keycolor_cfg keycolor;

	/**
	 * @var idu_channel_cfg::alpha_blending
	 * Alpha blending
	 */
	struct idu_alpha_blending_cfg alpha_blending;

	/**
	 * @var idu_channel_cfg::scaling
	 * scaling in YUV format and in YUV layer
	 */
	struct idu_scaling_cfg scaling;
};

/**
 * @struct idu_gamma_cfg
 * @brief gamma structure
 * @NO{S12E01C02}
 */
struct idu_gamma_cfg {
	/**
	 * @var idu_gamma_cfg::enable
	 * enable or bypass
	 * range:[0, 1]; default: 0
	 */
	uint8_t enable;

	/**
	 * @var idu_gamma_cfg::gamma
	 * scaling in YUV format and in YUV layer
	 * Storage of gamma data :
	 * X1_R, X1_G, X1_B
	 * X2_R, X2_G, X2_B
	 * ......
	 * X15_R, X15_G, X15_B
	 * Y1_start_R,Y1_start_G, Y1_start_B
	 * ......
	 * Y16_R, Y16_G, Y16_B
	 * range:[0, 0xff]; default: 0
	 */
	uint32_t gamma_val[GAMMA_SEG_NUM][GAMMA_CH_NUM];

	uint32_t gamma_y16;

	bool dirty;
};

/**
 * @struct idu_bchs_cfg
 * @brief Brightness Contrast Hue Saturation configuration
 * @NO{S12E01C02}
 */
struct idu_bchs_cfg {
	/**
	 * @var idu_bchs_cfg::bright_en
	 * brightness enable or disable
	 * range:[0, 1]; default: 0, 0: disable brightness, 1 enable brightness
	 */
	uint8_t bright_en;

	/**
	 * @var idu_bchs_cfg::off_bright
	 * brightness offset
	 * range:[-128, 127]; default: 0, -128: darkest, 127: brightest
	 */
	int8_t off_bright;

	/**
	 * @var idu_bchs_cfg::contrast_en
	 * contrast enable or disable
	 * range:[0, 1]; default: 0, 0: disable contrast, 1 enable contrast
	 */
	uint8_t contrast_en;

	/**
	 * @var idu_bchs_cfg::contrast_val
	 * Contrast_val = 32 *contrast, contrast = [0,2), contrast_val = [0, 64)
	 * range:[0, 64); default: 0
	 */
	uint8_t contrast_val;

	/**
	 * @var idu_bchs_cfg::off_contrast
	 * Contrast offset
	 * range:[0, 255]; default: 0
	 */
	uint8_t off_contrast;

	/**
	 * @var idu_bchs_cfg::hue_en
	 * hue enable or disable
	 * range:[0, 1]; default: 0, 0: disable hue, 1 enable hue
	 */
	uint8_t hue_en;

	/**
	 * @var idu_bchs_cfg::theta_sign
	 * Sign of hue angle
	 * range:[0, 1]; default: 0, 0:postive, 1:negative
	 */
	uint8_t theta_sign;

	/**
	 * @var idu_bchs_cfg::theta_abs
	 * Absolute value of hue angle
	 * range:[0, 180]; default: 0. theta_sign and theta_abs together is range[0, 360]
	 */
	uint8_t theta_abs;

	/**
	 * @var idu_bchs_cfg::saturation_en
	 * saturation enable or disable
	 * range:[0, 1]; default: 0, 0: disable saturation, 1 enable saturation
	 */
	uint8_t saturation_en;

	/**
	 * @var idu_bchs_cfg::saturation_val
	 * saturation_val value, saturation_val = 64 *saturation, saturation = [0,4), contrast_val = [0, 256)
	 * range:[0, 256); default: 0. 0: saturation maximum, 255: saturation minimization
	 */
	uint8_t saturation_val;

	bool dirty;
};

/**
 * @struct idu_dither_cfg
 * @brief dither configuration
 * @NO{S12E01C02}
 */
struct idu_dither_cfg {
	/**
	 * @var idu_dither_cfg::enable
	 * Dithering enable, 1: Enable, 0: Bypass(output RGB888)
	 * range:[0, 1]; default: 0. 0: disable dither, 1: enable dither
	 */
	uint8_t enable;

	/**
	 * @var idu_dither_cfg::dither_flag
	 * Dithering flag
	 * range:[0, 1]; default: 0. 0: output RGB666, 1: output RGB565
	 */
	uint8_t dither_flag;

	bool dirty;
};

/**
 * @struct idu_output_cfg
 * @brief idu display timing
 * @NO{S12E01C02}
 */
struct idu_output_cfg {
	/**
	 * @var idu_output_cfg::one_shot_en
	 * One shot enable, 1: One shot mode, 0: Continuous mode
	 * range:[0, 1]; default: 0.
	 */
	uint8_t one_shot_en;

	/**
	 * @var idu_output_cfg::bt601_709_sel
	 * RGB2YUV or YUV2TGB algorithm, bt601 is standard definition, bi709 is high definition
	 * range:[0, 1]; default: 0, 0: bt601, 1: bt709
	 */
	uint32_t bt601_709_sel;

	/**
	 * @var idu_format_dpi_e::format
	 * output format
	 * range:[DPI_RGB888 , DPI_RGB565CFG3]; default: DPI_RGB888
	 */
	enum idu_format_dpi_e format;

	/**
	 * @var idu_output_cfg::width
	 * output width
	 * range:[0, MAX_FRAME_OUTPUT_WIDTH]; default: 0
	 */
	uint32_t width;

	/**
	 * @var idu_output_cfg::height
	 * output height
	 * range:[0, MAX_FRAME_OUTPUT_HIGHT]; default: 0
	 */
	uint32_t height;

	/**
	 * @var idu_output_cfg::hbp
	 * horizontal back porch, is not standard, hbp = hbp(standard) + hsw(standard)
	 * range:[0, 1023]; default: 0.
	 */
	uint32_t hbp;

	/**
	 * @var idu_output_cfg::hfp
	 * horizontal front porch, hfp is standard
	 * range:[0, 1023]; default: 0.
	 */
	uint32_t hfp;

	/**
	 * @var idu_output_cfg::hsw
	 * horizontal sync width. hsw is standard
	 * range:[0, 1023]; default: 0.
	 */
	uint32_t hsw;

	/**
	 * @var idu_output_cfg::vbp
	 * vertical back porch, is not standard, vbp = vbp(standard) + vsw(standard)
	 * range:[0, 1023]; default: 0.
	 */
	uint32_t vbp;

	/**
	 * @var idu_output_cfg::vfp
	 * vertical front porch, vfp is standard
	 * range:[0, 1023]; default: 0.
	 */
	uint32_t vfp;

	/**
	 * @var idu_output_cfg::vsw
	 * vertical sync width. vsw is standard
	 * range:[0, 1023]; default: 0.
	 */
	uint32_t vsw;

	bool dirty;
};

/**
 * @struct idu_capture_base_cfg
 * @brief capture path base configuration
 * @NO{S12E01C02}
 */
struct idu_capture_base_cfg {
	/**
	 * @var idu_capture_base_cfg::enable
	 * capture enable or not
	 * range:[0, 1]; default: 0. 0 is disable capture, 1 is enable capture.
	 */
	uint8_t        enable;

	/**
	 * @var idu_capture_base_cfg::source
	 * capture source
	 * range:[OVERLAY_OUTPUT, DE_OUTPUT]; default: 0.
	 */
	enum idu_capture_source_e source;

	/**
	 * @var idu_capture_base_cfg::format
	 * data format that is written to DDR
	 * range:[CAPTURE_FORMAT_YUV422_UYVY, CAPTURE_FORMAT_RGB888]; default: 0.
	 */
	uint32_t    format;

		/**
	 * @var idu_capture_base_cfg::width
	 * image width that is written to DDR
	 * range:(0, MAX_FRAME_OUTPUT_WIDTH]; default: 0.
	 */
	uint32_t	width;

	/**
	 * @var idu_capture_base_cfg::height
	 * image height that is written to DDR
	 * range:(0, MAX_FRAME_OUTPUT_HIGHT]; default: 0.
	 */
	uint32_t	height;

	bool        dirty;
};

/**
 * @struct idu_capture_cfg
 * @brief capture path configuration
 * @NO{S12E01C02}
 */
struct idu_capture_cfg {
	/**
	 * @var idu_capture_cfg::base
	 * capture path base configuration
	 */
	struct idu_capture_base_cfg base;

	/**
	 * @var idu_capture_cfg::width
	 * image width that is written to DDR
	 * range:(0, MAX_FRAME_OUTPUT_WIDTH]; default: 0.
	 */
	uint32_t    width;

	/**
	 * @var idu_capture_cfg::height
	 * image height that is written to DDR
	 * range:(0, MAX_FRAME_OUTPUT_HIGHT]; default: 0.
	 */
	uint32_t    height;

	/**
	 * @var idu_capture_cfg::planar_num
	 * planar number
	 * range:[0, MAX_PLANAR]; default: 0.
	 */
	uint32_t    planar_num;

	/**
	 * @var idu_capture_cfg::planar_size
	 * size per plannar, just for YUV format
	 * range:(0, 0); default: 0.
	 */
	uint32_t    planar_size[MAX_PLANAR];

	/**
	 * @var idu_capture_cfg::total_size
	 * total size of capture framebuffer
	 * range:(0, ); default: 0.
	 */
	uint32_t    total_size;
};

/**
 * @struct idu_bg_cfg
 * @brief background color
 * @NO{S12E01C02}
 */
struct idu_bg_cfg {
	/**
	 * @var idu_bg_cfg::mode
	 * background mode
	 * range:[BG_PURE_COLOR, BG_WHITE_BRD]; default: 0.
	 */
	enum idu_bg_mode mode;

	/**
	 * @var idu_bg_cfg::color
	 * if mode is BG_PURE_COLOR, use color, YUV444 format Y:U:V(23-bit->0-bit)
	 * range:[0, 0xffffff]; default: 0.
	 */
	uint32_t color;

	bool dirty;
};

#endif //IDU_COMMON_H
