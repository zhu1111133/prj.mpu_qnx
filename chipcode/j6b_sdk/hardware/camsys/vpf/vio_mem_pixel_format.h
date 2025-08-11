/**
 * @file: vio_mem_pixel_format.h
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef VIO_MEM_PIXEL_FORMAT_H
#define VIO_MEM_PIXEL_FORMAT_H

/**
 * @enum mem_pixel_format_t
 * @brief Define the buffer format of graphic buffer.
 * @NO{S21E04C01I}
 */
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
enum mem_pixel_format_t {
	MEM_PIX_FMT_NONE = -1,	/**< none number.*/

	MEM_PIX_FMT_RGB565,		/**< packed RGB 5:6:5, 16bpp,*/
	MEM_PIX_FMT_RGB24,		/**< packed RGB 8:8:8, 24bpp, RGBRGB...*/
	MEM_PIX_FMT_BGR24,		/**< packed RGB 8:8:8, 24bpp, BGRBGR...*/
	MEM_PIX_FMT_ARGB,		/**< packed ARGB 8:8:8:8, 32bpp, ARGBARGB...*/
	MEM_PIX_FMT_RGBA,		/**< packed RGBA 8:8:8:8, 32bpp, RGBARGBA...*/
	MEM_PIX_FMT_ABGR,		/**< packed ABGR 8:8:8:8, 32bpp, ABGRABGR...*/
	MEM_PIX_FMT_BGRA,		/**< packed BGRA 8:8:8:8, 32bpp, BGRABGRA...*/
	MEM_PIX_FMT_YUV420P,	/**< planar YUV 4:2:0, 12bpp, 1 plane for Y and
							 * 1 plane for the UV components, which are
							 * interleaved (first byte U and the following
							 * byte V).*/
	MEM_PIX_FMT_NV12,		/**< as above, but U and V bytes are swapped */
	MEM_PIX_FMT_NV21,		/**< planar YUV 4:2:2, 16bpp, (1 Cr & Cb sample per 2x1 Y samples) */
	MEM_PIX_FMT_YUV422P,	/**< interleaved chroma (first byte U and the following byte V)
							 * YUV 4:2:2, 16bpp, (1 Cr & Cb sample per 2x1 Y samples)
							 */
	MEM_PIX_FMT_NV16,		/**< * interleaved chroma (first byte V and the following byte U)
							 * YUV 4:2:2, 16bpp, (1 Cr & Cb sample per 2x1 Y samples)
							 */
	MEM_PIX_FMT_NV61,		/**< packed YUV 4:2:2, 16bpp, Y0 Cb Y1 Cr */
	MEM_PIX_FMT_YUYV422,	/**< packed YUV 4:2:2, 16bpp, Y0 Cr Y1 Cb */
	MEM_PIX_FMT_YVYU422,	/**< packed YUV 4:2:2, 16bpp, Cb Y0 Cr Y1 */
	MEM_PIX_FMT_UYVY422,	/**< packed YUV 4:2:2, 16bpp, Cr Y0 Cb Y1 */
	MEM_PIX_FMT_VYUY422,	/**< packed YUV 4:4:4, 24bpp, (1 Cr & Cb sample per 1x1 Y samples) */
	MEM_PIX_FMT_YUV444,		/**< planar YUV 4:4:4, 24bpp, (1 Cr & Cb sample per 1x1 Y samples) */
	MEM_PIX_FMT_YUV444P,	/**< */
	MEM_PIX_FMT_NV24,		/**< */
	MEM_PIX_FMT_NV42,		/**< */
	MEM_PIX_FMT_YUV440P,	/**< planar YUV 4:4:0 (1 Cr & Cb sample per 1x2 Y samples) */
	MEM_PIX_FMT_YUV400,		/**< Gray Y, YUV 4:0:0 */
	MEM_PIX_FMT_RAW8,		/**< raw8 format*/
	MEM_PIX_FMT_RAW10,		/**< raw10 format*/
	MEM_PIX_FMT_RAW12,		/**< raw12 format*/
	MEM_PIX_FMT_RAW14,		/**< raw14 format*/
	MEM_PIX_FMT_RAW16,		/**< raw16 format*/
	MEM_PIX_FMT_RAW20,		/**< raw20 format*/
	MEM_PIX_FMT_RAW24,		/**< raw24 format*/
	MEM_PIX_FMT_YUV420P_10_8_8,	/**< planar YUV 4:2:0, 10bit 8bit 8bit */
	MEM_PIX_FMT_YUV420P_12_8_8,	/**< planar YUV 4:2:0, 12bit 8bit 8bit */
	MEM_PIX_FMT_NV12_10_8_8,	/**< planar YUV 4:2:0, 10bit 8bit 8bit */
	MEM_PIX_FMT_NV12_12_8_8,	/**< planar YUV 4:2:0, 12bit 8bit 8bit */
	MEM_PIX_FMT_NV16_10_8_8,	/**< planar YUV 4:2:2, 10bit 8bit 8bit */
	MEM_PIX_FMT_NV16_12_8_8,	/**< planar YUV 4:2:2, 12bit 8bit 8bit */
	MEM_PIX_FMT_TOTAL,		/**< the number of pix format*/
};


#endif /* VIO_MEM_PIXEL_FORMAT_H */
