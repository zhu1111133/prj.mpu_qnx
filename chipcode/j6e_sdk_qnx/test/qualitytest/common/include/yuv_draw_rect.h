#ifndef __J5_VIO_TEST_YUV_DRAW_RECT__
#define __J5_VIO_TEST_YUV_DRAW_RECT__

#include <stdio.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

#include "vio_log.h"
#include "vio_test_utilities.h"
#include "common_log.h"

#define READ_MAX (1024)

typedef unsigned char uInt8;
typedef unsigned short uInt16;
typedef unsigned int uInt32;
typedef char Int8;
typedef short Int16;
typedef int Int32;

typedef enum {
	TYPE_YUV422I_UYVY,
	TYPE_YUV422I_YUYV,
	TYPE_YUV420SP_NV12,
	TYPE_YUV420SP_NV21,
	TYPE_YUV422P,
	TYPE_YUV444I,
	TYPE_YUV444P,
} YuvType;

typedef enum {
	YUV_GREEN,
	YUV_RED,
	YUV_BLUE,
	YUV_PURPLE,
	YUV_DARK_GREEN,
	YUV_YELLOW,
	YUV_LIGHT_BLUE,
	YUV_LIGHT_PURPLE,
	YUV_DARK_BLACK,
	YUV_GRAY,
	YUV_WHITE,
	YUV_COLOR_MAX,
} YuvColorIdx;

typedef struct {
	uInt8 Y;
	uInt8 U;
	uInt8 V;
} stYuvColor;

typedef struct {
	uInt16 x;
	uInt16 y;
} stPoint;

typedef struct {
	stPoint startPoint;
	stPoint endPoint;
	uInt16 lineWidth;
	YuvColorIdx clrIdx;
} stDrawLineInfo;

typedef struct {
	YuvType yuvType;
	uInt8 *pYBuff;
	uInt8 *pUVBuff;
	uInt16 width;
	uInt16 height;
} stYuvBuffInfo;

static stYuvColor s_color_table[YUV_COLOR_MAX] = {
	{ 0x00, 0x00, 0x00 }, // green
	{ 0x00, 0x00, 0xff }, // red
	{ 0x00, 0xff, 0x00 }, // blue
	{ 0x00, 0xff, 0xff }, // purple
	{ 0xff, 0x00, 0x00 }, // dark green
	{ 0xff, 0x00, 0xff }, // yellow
	{ 0xff, 0xff, 0x00 }, // light blue
	{ 0xff, 0xff, 0xff }, // light purple
	{ 0x00, 0x80, 0x80 }, // dark black
	{ 0x80, 0x80, 0x80 }, // gray
	{ 0xff, 0x80, 0x80 }, // white
};

Int32 yuv_draw_rect(stYuvBuffInfo *yuvBuffInfo, uInt16 left, uInt16 top, uInt16 right, uInt16 bottom, YuvColorIdx color,
		    uInt16 lineWidth);

Int32 read_file_2buf(const char *file, uInt8 *pOut);

#ifdef __cplusplus
}
#endif

#endif
