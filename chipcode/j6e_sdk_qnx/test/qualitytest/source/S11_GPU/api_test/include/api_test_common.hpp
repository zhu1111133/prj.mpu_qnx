/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_API_TEST_COMMON
#define HB_API_TEST_COMMON
#include <stdio.h>
#include <libdrm/drm_fourcc.h>
#include <stdint.h>

#define CHECK(x)                                                                                                       \
	do                                                                                                             \
	{                                                                                                              \
		if (!(x))                                                                                              \
		{                                                                                                      \
			printf("[ERROR] %s:%d (%s) not satisfied\n", __FILE__, __LINE__, #x);                          \
		}                                                                                                      \
	} while (0)
#define ASSERT_TRUE_WITH_RETURN_VAL(x, val)                                                                            \
	do                                                                                                             \
	{                                                                                                              \
		if (!(x))                                                                                              \
		{                                                                                                      \
			printf("[ERROR] %s:%d (%s) not satisfied\n", __FILE__, __LINE__, #x);                          \
			return val;										       \
		}                                                                                                      \
	} while (0)

extern char *default_drm_device;
extern int32_t debug_option;

/* Returns the number of planes represented by a fourcc format. */
static inline uint32_t drm_fourcc_format_get_num_planes(uint32_t format) {
	switch (format) {
	default:
		return 0;

	case DRM_FORMAT_C8:
	case DRM_FORMAT_R8:
	case DRM_FORMAT_RGB332:
	case DRM_FORMAT_BGR233:
	case DRM_FORMAT_XRGB4444:
	case DRM_FORMAT_XBGR4444:
	case DRM_FORMAT_RGBX4444:
	case DRM_FORMAT_BGRX4444:
	case DRM_FORMAT_ARGB4444:
	case DRM_FORMAT_ABGR4444:
	case DRM_FORMAT_RGBA4444:
	case DRM_FORMAT_BGRA4444:
	case DRM_FORMAT_XRGB1555:
	case DRM_FORMAT_XBGR1555:
	case DRM_FORMAT_RGBX5551:
	case DRM_FORMAT_BGRX5551:
	case DRM_FORMAT_ARGB1555:
	case DRM_FORMAT_ABGR1555:
	case DRM_FORMAT_RGBA5551:
	case DRM_FORMAT_BGRA5551:
	case DRM_FORMAT_RGB565:
	case DRM_FORMAT_BGR565:
	case DRM_FORMAT_RGB888:
	case DRM_FORMAT_BGR888:
	case DRM_FORMAT_XRGB8888:
	case DRM_FORMAT_XBGR8888:
	case DRM_FORMAT_RGBX8888:
	case DRM_FORMAT_BGRX8888:
	case DRM_FORMAT_ARGB8888:
	case DRM_FORMAT_ABGR8888:
	case DRM_FORMAT_RGBA8888:
	case DRM_FORMAT_BGRA8888:
	case DRM_FORMAT_XRGB2101010:
	case DRM_FORMAT_XBGR2101010:
	case DRM_FORMAT_RGBX1010102:
	case DRM_FORMAT_BGRX1010102:
	case DRM_FORMAT_ARGB2101010:
	case DRM_FORMAT_ABGR2101010:
	case DRM_FORMAT_RGBA1010102:
	case DRM_FORMAT_BGRA1010102:
	case DRM_FORMAT_YUYV:
	case DRM_FORMAT_YVYU:
	case DRM_FORMAT_UYVY:
	case DRM_FORMAT_VYUY:
	case DRM_FORMAT_AYUV:
	case DRM_FORMAT_ABGR16161616F:
	case DRM_FORMAT_AXBXGXRX106106106106:
	case DRM_FORMAT_R16:
	case DRM_FORMAT_GR1616:
	case DRM_FORMAT_Y410:
	case DRM_FORMAT_Y0L2:
	case DRM_FORMAT_Y210:
	case DRM_FORMAT_YUV420_8BIT:
	case DRM_FORMAT_YUV420_10BIT:
		return 1;

	case DRM_FORMAT_NV12:
	case DRM_FORMAT_NV21:
	case DRM_FORMAT_NV16:
	case DRM_FORMAT_NV61:
	case DRM_FORMAT_P010:
	case DRM_FORMAT_P016:
	case DRM_FORMAT_P210:
	case DRM_FORMAT_NV15:
		return 2;

	case DRM_FORMAT_YUV410:
	case DRM_FORMAT_YVU410:
	case DRM_FORMAT_YUV411:
	case DRM_FORMAT_YVU411:
	case DRM_FORMAT_YUV420:
	case DRM_FORMAT_YVU420:
	case DRM_FORMAT_YUV422:
	case DRM_FORMAT_YVU422:
	case DRM_FORMAT_YUV444:
	case DRM_FORMAT_YVU444:
	case DRM_FORMAT_Q410:
	case DRM_FORMAT_Q401:
		return 3;
	}
}

static inline const char *drm_fourcc_format_to_string(uint32_t format)
{
	switch (format) {
	case DRM_FORMAT_C8:
		return "DRM_FORMAT_C8";
	case DRM_FORMAT_R8:
		return "DRM_FORMAT_R8";
	case DRM_FORMAT_RGB332:
		return "DRM_FORMAT_RGB332";
	case DRM_FORMAT_BGR233:
		return "DRM_FORMAT_BGR233";
	case DRM_FORMAT_XRGB4444:
		return "DRM_FORMAT_XRGB4444";
	case DRM_FORMAT_XBGR4444:
		return "DRM_FORMAT_XBGR4444";
	case DRM_FORMAT_RGBX4444:
		return "DRM_FORMAT_RGBX4444";
	case DRM_FORMAT_BGRX4444:
		return "DRM_FORMAT_BGRX4444";
	case DRM_FORMAT_ARGB4444:
		return "DRM_FORMAT_ARGB4444";
	case DRM_FORMAT_ABGR4444:
		return "DRM_FORMAT_ABGR4444";
	case DRM_FORMAT_RGBA4444:
		return "DRM_FORMAT_RGBA4444";
	case DRM_FORMAT_BGRA4444:
		return "DRM_FORMAT_BGRA4444";
	case DRM_FORMAT_XRGB1555:
		return "DRM_FORMAT_XRGB1555";
	case DRM_FORMAT_XBGR1555:
		return "DRM_FORMAT_XBGR1555";
	case DRM_FORMAT_RGBX5551:
		return "DRM_FORMAT_RGBX5551";
	case DRM_FORMAT_BGRX5551:
		return "DRM_FORMAT_BGRX5551";
	case DRM_FORMAT_ARGB1555:
		return "DRM_FORMAT_ARGB1555";
	case DRM_FORMAT_ABGR1555:
		return "DRM_FORMAT_ABGR1555";
	case DRM_FORMAT_RGBA5551:
		return "DRM_FORMAT_RGBA5551";
	case DRM_FORMAT_BGRA5551:
		return "DRM_FORMAT_BGRA5551";
	case DRM_FORMAT_RGB565:
		return "DRM_FORMAT_RGB565";
	case DRM_FORMAT_BGR565:
		return "DRM_FORMAT_BGR565";
	case DRM_FORMAT_RGB888:
		return "DRM_FORMAT_RGB888";
	case DRM_FORMAT_BGR888:
		return "DRM_FORMAT_BGR888";
	case DRM_FORMAT_XRGB8888:
		return "DRM_FORMAT_XRGB8888";
	case DRM_FORMAT_XBGR8888:
		return "DRM_FORMAT_XBGR8888";
	case DRM_FORMAT_RGBX8888:
		return "DRM_FORMAT_RGBX8888";
	case DRM_FORMAT_BGRX8888:
		return "DRM_FORMAT_BGRX8888";
	case DRM_FORMAT_ARGB8888:
		return "DRM_FORMAT_ARGB8888";
	case DRM_FORMAT_ABGR8888:
		return "DRM_FORMAT_ABGR8888";
	case DRM_FORMAT_RGBA8888:
		return "DRM_FORMAT_RGBA8888";
	case DRM_FORMAT_BGRA8888:
		return "DRM_FORMAT_BGRA8888";
	case DRM_FORMAT_XRGB2101010:
		return "DRM_FORMAT_XRGB2101010";
	case DRM_FORMAT_XBGR2101010:
		return "DRM_FORMAT_XBGR2101010";
	case DRM_FORMAT_RGBX1010102:
		return "DRM_FORMAT_RGBX1010102";
	case DRM_FORMAT_BGRX1010102:
		return "DRM_FORMAT_BGRX1010102";
	case DRM_FORMAT_ARGB2101010:
		return "DRM_FORMAT_ARGB2101010";
	case DRM_FORMAT_ABGR2101010:
		return "DRM_FORMAT_ABGR2101010";
	case DRM_FORMAT_RGBA1010102:
		return "DRM_FORMAT_RGBA1010102";
	case DRM_FORMAT_BGRA1010102:
		return "DRM_FORMAT_BGRA1010102";
	case DRM_FORMAT_YUYV:
		return "DRM_FORMAT_YUYV";
	case DRM_FORMAT_YVYU:
		return "DRM_FORMAT_YVYU";
	case DRM_FORMAT_UYVY:
		return "DRM_FORMAT_UYVY";
	case DRM_FORMAT_VYUY:
		return "DRM_FORMAT_VYUY";
	case DRM_FORMAT_AYUV:
		return "DRM_FORMAT_AYUV";
	case DRM_FORMAT_ABGR16161616F:
		return "DRM_FORMAT_ABGR16161616F";
	case DRM_FORMAT_R16:
		return "DRM_FORMAT_R16";
	case DRM_FORMAT_GR1616:
		return "DRM_FORMAT_GR1616";
	case DRM_FORMAT_Y410:
		return "DRM_FORMAT_Y410";
	case DRM_FORMAT_Y0L2:
		return "DRM_FORMAT_Y0L2";
	case DRM_FORMAT_Y210:
		return "DRM_FORMAT_Y210";
	case DRM_FORMAT_YUV420_8BIT:
		return "DRM_FORMAT_YUV420_8BIT";
	case DRM_FORMAT_YUV420_10BIT:
		return "DRM_FORMAT_YUV420_10BIT";
	case DRM_FORMAT_NV12:
		return "DRM_FORMAT_NV12";
	case DRM_FORMAT_NV21:
		return "DRM_FORMAT_NV21";
	case DRM_FORMAT_NV16:
		return "DRM_FORMAT_NV16";
	case DRM_FORMAT_NV61:
		return "DRM_FORMAT_NV61";
	case DRM_FORMAT_P010:
		return "DRM_FORMAT_P010";
	case DRM_FORMAT_P016:
		return "DRM_FORMAT_P016";
	case DRM_FORMAT_P210:
		return "DRM_FORMAT_P210";
	case DRM_FORMAT_YUV410:
		return "DRM_FORMAT_YUV410";
	case DRM_FORMAT_YVU410:
		return "DRM_FORMAT_YVU410";
	case DRM_FORMAT_YUV411:
		return "DRM_FORMAT_YUV411";
	case DRM_FORMAT_YVU411:
		return "DRM_FORMAT_YVU411";
	case DRM_FORMAT_YUV420:
		return "DRM_FORMAT_YUV420";
	case DRM_FORMAT_YVU420:
		return "DRM_FORMAT_YVU420";
	case DRM_FORMAT_YUV422:
		return "DRM_FORMAT_YUV422";
	case DRM_FORMAT_YVU422:
		return "DRM_FORMAT_YVU422";
	case DRM_FORMAT_YUV444:
		return "DRM_FORMAT_YUV444";
	case DRM_FORMAT_YVU444:
		return "DRM_FORMAT_YVU444";
	case DRM_FORMAT_NV15:
		return "DRM_FORMAT_NV15";
	case DRM_FORMAT_Q410:
		return "DRM_FORMAT_Q410";
	case DRM_FORMAT_Q401:
		return "DRM_FORMAT_Q401";
	case DRM_FORMAT_AXBXGXRX106106106106:
		return "DRM_FORMAT_AXBXGXRX106106106106";
	case DRM_FORMAT_INVALID:
		return "DRM_FORMAT_INVALID";
	default:
		return "UNKNOWN-FOURCC";
	}
}

#endif // HB_API_TEST_COMMON