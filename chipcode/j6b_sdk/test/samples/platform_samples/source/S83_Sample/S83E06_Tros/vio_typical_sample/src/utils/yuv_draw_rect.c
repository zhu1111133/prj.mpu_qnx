// Copyright 2022, Inc.
// All rights reserved.

#include "yuv_draw_rect.h"
#include "vio_typical_sample.h"

static stYuvColor s_color_table[YUV_COLOR_MAX] = {
    {0x00, 0x00, 0x00}, // green
    {0x00, 0x00, 0xff}, // red
    {0x00, 0xff, 0x00}, // blue
    {0x00, 0xff, 0xff}, // purple
    {0xff, 0x00, 0x00}, // dark green
    {0xff, 0x00, 0xff}, // yellow
    {0xff, 0xff, 0x00}, // light blue
    {0xff, 0xff, 0xff}, // light purple
    {0x00, 0x80, 0x80}, // dark black
    {0x80, 0x80, 0x80}, // gray
    {0xff, 0x80, 0x80}, // white
};

Int32 read_file_2buf(const char *file, uInt8 *pOut) {
  Int32 size = 0;
  uInt8 *p = pOut;
  FILE *fp = fopen(file, "rb");
  if (fp == NULL)
    return -1;
  if (fp && pOut) {
    int n = 0;
    while ((n = fread(p, 1, READ_MAX, fp)) > 0) {
      size += n;
      p += n;
      if (n < READ_MAX)
        break;
    }
    fclose(fp);
    vio_print_dbg("	%s, size = %d\n", file, size);
  } else {
    fclose(fp);
    vio_print_dbg("Open %s png file fail\n", file);
  }

  return size;
}

static void yuv_setdata(uInt8 *YBuff, uInt8 *UVBuff, YuvType yuvType,
                        uInt16 width, uInt16 height, stPoint draw_point,
                        YuvColorIdx clrIdx) {
  switch (yuvType) {
  case TYPE_YUV422I_UYVY:
  case TYPE_YUV422I_YUYV: {
    /*
                    UYVY UYVY UYVY UYVY
            */
    uInt32 tmp = draw_point.y * width * 2;
    uInt32 y_offset = 0, u_offset = 0, v_offset = 0;
    if (yuvType == TYPE_YUV422I_UYVY) {
      u_offset = tmp + draw_point.x / 2 * 4;
      v_offset = u_offset + 2;
      y_offset = u_offset + 1;
    } else {
      y_offset = tmp + draw_point.x / 2 * 4;
      u_offset = y_offset + 1;
      v_offset = u_offset + 2;
    }
    YBuff[y_offset] = s_color_table[clrIdx].Y;
    YBuff[y_offset + 2] = s_color_table[clrIdx].Y;
    YBuff[u_offset] = s_color_table[clrIdx].U;
    YBuff[v_offset] = s_color_table[clrIdx].V;
  } break;
  case TYPE_YUV420SP_NV12:
  case TYPE_YUV420SP_NV21: {
    /*
                    YY YY
                    YY YY
                    UV UV
            */
    uInt32 y_offset = draw_point.y * width + draw_point.x;
    uInt32 u_offset = 0, v_offset = 0;
    YBuff[y_offset] = s_color_table[clrIdx].Y;

    if (yuvType == TYPE_YUV420SP_NV12) {
      u_offset = (draw_point.y / 2) * width + draw_point.x / 2 * 2;
      v_offset = u_offset + 1;
    } else {
      v_offset = (draw_point.y / 2) * width + draw_point.x / 2 * 2;
      u_offset = v_offset + 1;
    }
    UVBuff[u_offset] = s_color_table[clrIdx].U;
    UVBuff[v_offset] = s_color_table[clrIdx].V;
    // vio_print_dbg("[%d, %d]: y_offset = %d, u_offset = %d, v_offset = %d\n",
    //	draw_point.x, draw_point.y, y_offset, u_offset, v_offset);
  } break;
  case TYPE_YUV444P: {
    /*
                    YYYYYYYY
                    UUUUUUUU
                    VVVVVVVV
            */
    uInt32 y_offset = 0, u_offset = 0, v_offset = 0;
    uInt32 plane_size = width * height;
    y_offset = draw_point.y * width + draw_point.x;
    u_offset = y_offset;
    v_offset = plane_size + u_offset;
    YBuff[y_offset] = s_color_table[clrIdx].Y;
    UVBuff[u_offset] = s_color_table[clrIdx].U;
    UVBuff[v_offset] = s_color_table[clrIdx].V;
  } break;
  case TYPE_YUV444I: {
    /*
                    YUV YUV YUV YUV YUV YUV YUV YUV
            */
    uInt32 y_offset = 0, u_offset = 0, v_offset = 0;
    y_offset = draw_point.y * width * 3 + draw_point.x * 3;
    u_offset = y_offset + 1;
    v_offset = u_offset + 1;
    YBuff[y_offset] = s_color_table[clrIdx].Y;
    YBuff[u_offset] = s_color_table[clrIdx].U;
    YBuff[v_offset] = s_color_table[clrIdx].V;
  } break;
  case TYPE_YUV422P: {
    /*
                    YYYYYYYY
                    UUUU
                    VVVV
            */
    uInt32 y_offset = 0, u_offset = 0, v_offset = 0;
    uInt32 plane_size = width * height / 2;
    y_offset = draw_point.y * width + draw_point.x;
    u_offset = (draw_point.y / 2) * width + draw_point.x / 2;
    v_offset = plane_size + u_offset;
    YBuff[y_offset] = s_color_table[clrIdx].Y;
    UVBuff[u_offset] = s_color_table[clrIdx].U;
    UVBuff[v_offset] = s_color_table[clrIdx].V;
  } break;
  }
}

static void yuv_drawline(stYuvBuffInfo *pYuvBuffInfo,
                         stDrawLineInfo *pDrawLineInfo) {
  if (!pYuvBuffInfo || !pYuvBuffInfo->pYBuff || !pYuvBuffInfo->pUVBuff) {
    vio_print_dbg("null param./n");
    return;
  }

  uInt8 *YBuff = NULL, *UVBuff = NULL;
  uInt16 x0 = pDrawLineInfo->startPoint.x, y0 = pDrawLineInfo->startPoint.y;
  uInt16 x1 = pDrawLineInfo->endPoint.x, y1 = pDrawLineInfo->endPoint.y;

  if (pDrawLineInfo->lineWidth == 0) {
    pDrawLineInfo->lineWidth = 1;
    vio_print_dbg("reset invaild lineWidth 0 -> 1 !./n");
  }
  x0 = (x0 >= pYuvBuffInfo->width) ? (x0 - pDrawLineInfo->lineWidth) : x0;
  x1 = (x1 >= pYuvBuffInfo->width) ? (x1 - pDrawLineInfo->lineWidth) : x1;
  y0 = (y0 >= pYuvBuffInfo->height) ? (y0 - pDrawLineInfo->lineWidth) : y0;
  y1 = (y1 >= pYuvBuffInfo->height) ? (y1 - pDrawLineInfo->lineWidth) : y1;

  uInt16 dx = (x0 > x1) ? (x0 - x1) : (x1 - x0);
  uInt16 dy = (y0 > y1) ? (y0 - y1) : (y1 - y0);

  Int16 xstep = (x0 < x1) ? 1 : -1;
  Int16 ystep = (y0 < y1) ? 1 : -1;
  Int16 nstep = 0, eps = 0;

  stPoint draw_point;
  draw_point.x = x0;
  draw_point.y = y0;

  switch (pYuvBuffInfo->yuvType) {
  case TYPE_YUV422I_UYVY:
  case TYPE_YUV422I_YUYV:
  case TYPE_YUV444I: {
    YBuff = pYuvBuffInfo->pYBuff;
  } break;
  case TYPE_YUV420SP_NV12:
  case TYPE_YUV420SP_NV21:
  case TYPE_YUV444P:
  case TYPE_YUV422P: {
    YBuff = pYuvBuffInfo->pYBuff;
    UVBuff = pYuvBuffInfo->pUVBuff;
  } break;
  default:
    return;
  }

  // 布雷森汉姆算法画线
  if (dx > dy) {
    while (nstep <= dx) {
      // coverity[var_deref_model:SUPPRESS]
      yuv_setdata(YBuff, UVBuff, pYuvBuffInfo->yuvType, pYuvBuffInfo->width,
                  pYuvBuffInfo->height, draw_point, pDrawLineInfo->clrIdx);
      eps += dy;
      if ((eps << 1) >= dx) {
        draw_point.y += ystep;
        eps -= dx;
      }
      draw_point.x += xstep;
      nstep++;
    }
  } else {
    while (nstep <= dy) {
      // coverity[var_deref_model:SUPPRESS]
      yuv_setdata(YBuff, UVBuff, pYuvBuffInfo->yuvType, pYuvBuffInfo->width,
                  pYuvBuffInfo->height, draw_point, pDrawLineInfo->clrIdx);
      eps += dx;
      if ((eps << 1) >= dy) {
        draw_point.x += xstep;
        eps -= dy;
      }
      draw_point.y += ystep;
      nstep++;
    }
  }
}

Int32 yuv_draw_rect(stYuvBuffInfo *yuvBuffInfo, uInt16 left, uInt16 top,
                    uInt16 right, uInt16 bottom, YuvColorIdx color,
                    uInt16 lineWidth) {
  if (yuvBuffInfo == NULL) {
    vio_print_dbg("INVAILD BUF SET.\n");
    return -1;
  }

  if (yuvBuffInfo->width < left || yuvBuffInfo->width < right ||
      yuvBuffInfo->height < bottom || yuvBuffInfo->height < top) {
    vio_print_dbg("skip draw!,draw rect beyond range, "
                  "widthxheight=%dx%d,left=%d,right=%d,bottom=%d,top=%d\n",
                  yuvBuffInfo->width, yuvBuffInfo->height, left, right, bottom,
                  top);
    return 0;
  }

  stDrawLineInfo drawLineInfo;
  drawLineInfo.clrIdx = color;
  drawLineInfo.lineWidth = lineWidth;

  //以图片左上顶点为（0，0）原点
  //框的上横线
  drawLineInfo.startPoint.x = left;
  drawLineInfo.startPoint.y = top;
  drawLineInfo.endPoint.x = right;
  drawLineInfo.endPoint.y = top;
  yuv_drawline(yuvBuffInfo, &drawLineInfo);
#ifdef DEBUG_VPS_TEST_INFO
  vio_print_dbg(
      "line H (x) point %d -> %d  V (y)point %d -> %d color %d linewidth %d \n",
      drawLineInfo.startPoint.x, drawLineInfo.endPoint.x,
      drawLineInfo.startPoint.y, drawLineInfo.endPoint.y, drawLineInfo.clrIdx,
      drawLineInfo.lineWidth);
#endif
  //框的左竖线
  drawLineInfo.startPoint.x = left;
  drawLineInfo.startPoint.y = top;
  drawLineInfo.endPoint.x = left;
  drawLineInfo.endPoint.y = bottom;
  yuv_drawline(yuvBuffInfo, &drawLineInfo);
#ifdef DEBUG_VPS_TEST_INFO
  vio_print_dbg(
      "line H (x) point %d -> %d  V (y)point %d -> %d color %d linewidth %d \n",
      drawLineInfo.startPoint.x, drawLineInfo.endPoint.x,
      drawLineInfo.startPoint.y, drawLineInfo.endPoint.y, drawLineInfo.clrIdx,
      drawLineInfo.lineWidth);
#endif
  //框的下横线
  drawLineInfo.startPoint.x = left;
  drawLineInfo.startPoint.y = bottom;
  drawLineInfo.endPoint.x = right;
  drawLineInfo.endPoint.y = bottom;
  yuv_drawline(yuvBuffInfo, &drawLineInfo);
#ifdef DEBUG_VPS_TEST_INFO
  vio_print_dbg("line H (x) point %d -> %d  V (y)point %d -> %d  color %d "
                "linewidth %d \n",
                drawLineInfo.startPoint.x, drawLineInfo.endPoint.x,
                drawLineInfo.startPoint.y, drawLineInfo.endPoint.y,
                drawLineInfo.clrIdx, drawLineInfo.lineWidth);
#endif
  //框的右竖线
  drawLineInfo.startPoint.x = right;
  drawLineInfo.startPoint.y = top;
  drawLineInfo.endPoint.x = right;
  drawLineInfo.endPoint.y = bottom;
  yuv_drawline(yuvBuffInfo, &drawLineInfo);
#ifdef DEBUG_VPS_TEST_INFO
  vio_print_dbg(
      "line H (x) point %d -> %d V (y)point %d -> %d  color %d linewidth %d \n",
      drawLineInfo.startPoint.x, drawLineInfo.endPoint.x,
      drawLineInfo.startPoint.y, drawLineInfo.endPoint.y, drawLineInfo.clrIdx,
      drawLineInfo.lineWidth);
#endif
  return 0;
}

// static void draw_rect_test(stYuvBuffInfo *yuvBuffInfo)
// {
// 	stDrawLineInfo drawLineInfo;
// 	drawLineInfo.clrIdx = YUV_RED;
// 	drawLineInfo.lineWidth = 5;
// 	drawLineInfo.startPoint.x = 160;
// 	drawLineInfo.startPoint.y = 140;
// 	drawLineInfo.endPoint.x = 560;
// 	drawLineInfo.endPoint.y = 340;
// 	yuv_drawline(yuvBuffInfo, &drawLineInfo);

// 	drawLineInfo.clrIdx = YUV_PURPLE;
// 	drawLineInfo.lineWidth = 5;
// 	drawLineInfo.startPoint.x = 560;
// 	drawLineInfo.startPoint.y = 140;
// 	drawLineInfo.endPoint.x = 160;
// 	drawLineInfo.endPoint.y = 340;
// 	yuv_drawline(yuvBuffInfo, &drawLineInfo);

// 	drawLineInfo.clrIdx = YUV_YELLOW;
// 	drawLineInfo.lineWidth = 5;
// 	drawLineInfo.startPoint.x = 160;
// 	drawLineInfo.startPoint.y = 140;
// 	drawLineInfo.endPoint.x = 560;
// 	drawLineInfo.endPoint.y = 140;
// 	yuv_drawline(yuvBuffInfo, &drawLineInfo);

// 	drawLineInfo.clrIdx = YUV_GREEN;
// 	drawLineInfo.lineWidth = 5;
// 	drawLineInfo.startPoint.x = 160;
// 	drawLineInfo.startPoint.y = 140;
// 	drawLineInfo.endPoint.x = 160;
// 	drawLineInfo.endPoint.y = 340;
// 	yuv_drawline(yuvBuffInfo, &drawLineInfo);

// 	drawLineInfo.clrIdx = YUV_BLUE;
// 	drawLineInfo.lineWidth = 5;
// 	drawLineInfo.startPoint.x = 160;
// 	drawLineInfo.startPoint.y = 340;
// 	drawLineInfo.endPoint.x = 560;
// 	drawLineInfo.endPoint.y = 340;
// 	yuv_drawline(yuvBuffInfo, &drawLineInfo);

// 	drawLineInfo.clrIdx = YUV_WHITE;
// 	drawLineInfo.lineWidth = 5;
// 	drawLineInfo.startPoint.x = 560;
// 	drawLineInfo.startPoint.y = 140;
// 	drawLineInfo.endPoint.x = 560;
// 	drawLineInfo.endPoint.y = 340;
// 	yuv_drawline(yuvBuffInfo, &drawLineInfo);
// }

#if 0
int main(int argc, char** argv)
{
	stYuvBuffInfo yuvBuffInfo;
	uInt8 *pBuff = (uInt8*)malloc(sizeof(uInt8) * 10 * 0x100000); // 10M

	// 测试 NV12 格式
	Int32 size = read_file_tobuf("yuv_data.nv12", pBuff);
	yuvBuffInfo.width = 1280;
	yuvBuffInfo.height = 704;
	yuvBuffInfo.pYBuff = pBuff;
	yuvBuffInfo.pUVBuff = pBuff + yuvBuffInfo.width * yuvBuffInfo.height;
	yuvBuffInfo.yuvType = TYPE_YUV420SP_NV12;
	//draw_rect_test(&yuvBuffInfo);
	yuv_draw_rect(&yuvBuffInfo, 160, 140, 560, 340, YUV_LIGHT_PURPLE, 10);
	FILE* fp_save = fopen("./yuv_data_line.nv12", "wb+");
	fwrite(pBuff, size, 1, fp_save);
	fclose(fp_save);

#if 0
	// 测试 NV21 格式
	size = read_file("yuv_data.nv21", pBuff);
	yuvBuffInfo.pYuvBuff = pBuff;
	yuvBuffInfo.width = 720;
	yuvBuffInfo.height = 480;
	yuvBuffInfo.yuvType = TYPE_YUV420SP_NV21;
	draw_rect_test(&yuvBuffInfo);
	fp_save = fopen("./yuv_data_line.nv21", "wb+");
	fwrite(pBuff, size, 1, fp_save);
	fclose(fp_save);

	// 测试UYVY 格式
	memset(pBuff, 0, sizeof(uInt8) * 10 * 0x100000);
	size = read_file("yuv_data.uyvy", pBuff);
	yuvBuffInfo.pYuvBuff = pBuff;
	yuvBuffInfo.width = 720;
	yuvBuffInfo.height = 480;
	yuvBuffInfo.yuvType = TYPE_YUV422I_UYVY;
	draw_rect_test(&yuvBuffInfo);
	fp_save = fopen("./yuv_data_line.uyvy", "wb+");
	fwrite(pBuff, size, 1, fp_save);

	// 测试YUYV 格式
	memset(pBuff, 0, sizeof(uInt8) * 10 * 0x100000);
	size = read_file("yuv_data.yuyv", pBuff);
	yuvBuffInfo.pYuvBuff = pBuff;
	yuvBuffInfo.width = 720;
	yuvBuffInfo.height = 480;
	yuvBuffInfo.yuvType = TYPE_YUV422I_YUYV;
	draw_rect_test(&yuvBuffInfo);
	fp_save = fopen("./yuv_data_line.yuyv", "wb+");
	fwrite(pBuff, size, 1, fp_save);

	// 测试YUV444P 格式
	memset(pBuff, 0, sizeof(uInt8) * 10 * 0x100000);
	size = read_file("yuv_data.yuv444p", pBuff);
	yuvBuffInfo.pYuvBuff = pBuff;
	yuvBuffInfo.width = 720;
	yuvBuffInfo.height = 480;
	yuvBuffInfo.yuvType = TYPE_YUV444P;
	draw_rect_test(&yuvBuffInfo);
	fp_save = fopen("./yuv_data_line.yuv444p", "wb+");
	fwrite(pBuff, size, 1, fp_save);

	// 测试YUV444I 格式
	memset(pBuff, 0, sizeof(uInt8) * 10 * 0x100000);
	size = read_file("yuv_data.yuv444i", pBuff);
	yuvBuffInfo.pYuvBuff = pBuff;
	yuvBuffInfo.width = 720;
	yuvBuffInfo.height = 480;
	yuvBuffInfo.yuvType = TYPE_YUV444I;
	draw_rect_test(&yuvBuffInfo);
	fp_save = fopen("./yuv_data_line.yuv444i", "wb+");
	fwrite(pBuff, size, 1, fp_save);

	// 测试YUV422P 格式
	memset(pBuff, 0, sizeof(uInt8) * 10 * 0x100000);
	size = read_file("yuv_data.yuv422p", pBuff);
	yuvBuffInfo.pYuvBuff = pBuff;
	yuvBuffInfo.width = 720;
	yuvBuffInfo.height = 480;
	yuvBuffInfo.yuvType = TYPE_YUV422P;
	draw_rect_test(&yuvBuffInfo);
	fp_save = fopen("./yuv_data_line.yuv422p", "wb+");
	fwrite(pBuff, size, 1, fp_save);
	fclose(fp_save);
#endif
	free(pBuff);
	return 0;
}

#endif
