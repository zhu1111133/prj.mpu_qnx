// Copyright 2022, Inc.
// All rights reserved.
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include "iar_draw.h"
#include "common_utils.h"
#include "bpu_process.h"
#include "hbdk_type.h"
#ifdef ENABLE_DISPLAY
#include "idu_interface.h"
#endif
#define vio_test_pr_fmt(fmt) "[VIO TEST UTIL IAR]:[%s][%d]" fmt, __func__, __LINE__

#ifdef ENABLE_DISPLAY
static char *logo_yuvFrameBufferAddr0 = NULL;
#endif

int32_t start_idu_display(vpm_test_context *vpm_ctx)
{
#ifdef ENABLE_DISPLAY
	int ret = 0;
	char iar_cfg[MAX_VIO_FILE_NAME];
	int disp_id = 0;

	if (vpm_ctx->iar_display_cfg != NULL) {
		ret = hb_disp_init_dev_cfg(disp_id, vpm_ctx->iar_display_cfg);
		vio_gtest_info("Pipe(%u) layer%d idu%d init user cfg %s \n", vpm_ctx->work_info.pipe_id,
			       vpm_ctx->pym_show_layer, disp_id, vpm_ctx->iar_display_cfg);
	} else if ((ret = access(IDU_1080P_TEST_CFG_PATH, R_OK)) == 0) {
		ret = hb_disp_init_dev_cfg(disp_id, IDU_1080P_TEST_CFG_PATH);
		vio_gtest_info("Pipe(%u) layer%d idu%d init default cfg %s \n", vpm_ctx->work_info.pipe_id,
			       vpm_ctx->pym_show_layer, disp_id, IDU_1080P_TEST_CFG_PATH);
	} else {
		vio_gtest_err("Pipe(%u) idu init cfg %s null\n", vpm_ctx->work_info.pipe_id, IDU_1080P_TEST_CFG_PATH);
		return -1;
	}

	if (ret < 0) {
		vio_gtest_err("Pipe(%u) idu init failed.\n", vpm_ctx->work_info.pipe_id);
		return -1;
	}

	ret = hb_disp_layer_off_id(2, disp_id) || hb_disp_layer_off_id(3, disp_id);
	if (ret < 0) {
		hb_disp_close_id(disp_id);
		vio_gtest_err("Pipe(%u) Failed to to turn off graphic layer.\n", vpm_ctx->work_info.pipe_id);
		return -1;
	}

	ret = hb_disp_start_id(disp_id);
	if (ret < 0) {
		hb_disp_close_id(disp_id);
		vio_gtest_err("Pipe(%u) Failed to start system display.\n", vpm_ctx->work_info.pipe_id);
		return -1;
	}
	char src_pic_path_yuv[128];
	char *yuvFrameBufferAddr0 = NULL;
	char *yuvFrameBufferAddr1 = NULL;
	strncpy(src_pic_path_yuv, "/app/bin/libdisp/res/video/input_318x98_nv12_watermark.yuv",
		sizeof(src_pic_path_yuv));
	int y_size = 318 * 98;

	yuvFrameBufferAddr0 = malloc(y_size * 3 / 2);
	if (yuvFrameBufferAddr0 != NULL) {
		yuvFrameBufferAddr1 = yuvFrameBufferAddr0 + y_size;
	}

	vio_gtest_info("start display.yuvFrameBufferAddr0,1 =%p,%p,size = %d\n", yuvFrameBufferAddr0,
		       yuvFrameBufferAddr1, y_size);

	if (yuvFrameBufferAddr0 != NULL && yuvFrameBufferAddr1 != NULL) {
		read_yuv420_file(src_pic_path_yuv, yuvFrameBufferAddr0, yuvFrameBufferAddr1, y_size);
		logo_yuvFrameBufferAddr0 = yuvFrameBufferAddr0;
	}

#endif
	return 0;
}

int32_t start_iar_display(vpm_test_context *vpm_ctx)
{
#ifdef ENABLE_DISPLAY
	int ret = 0;
	char iar_cfg[MAX_VIO_FILE_NAME];
	/* iar_display:
	 * bit[0]:   idu0 enable
	 * bit[1]:   idu1 enable
	 * bit[2]:   idu0 display enable
	 * bit[3]:   idu1 display enable
	 * bit[7:4]: idu0 pipe select
	 * bit[11:8]: idu0 pipe layer select
	 * bit[15:12]: idu1 pipe select
	 * bit[19:16]: idu1 pipe layer select
	 * */
	int disp_id = -1;

	if ((vpm_ctx->iar_display & 0x1) && (vpm_ctx->work_info.pipe_id == ((vpm_ctx->iar_display >> 4) & 0xf))) {
		disp_id = 0;
		vpm_ctx->pym_show_layer = ((vpm_ctx->iar_display >> 8) & 0xf);
	} else if ((vpm_ctx->iar_display & 0x2) &&
		   (vpm_ctx->work_info.pipe_id == ((vpm_ctx->iar_display >> 12) & 0xf))) {
		disp_id = 1;
		vpm_ctx->pym_show_layer = ((vpm_ctx->iar_display >> 16) & 0xf);
	} else {
		/* this pipe not need idu display */
		vpm_ctx->iar_display = -1;
		return 0;
	}

	if (vpm_ctx->iar_display_cfg != NULL) {
		ret = hb_disp_init_dev_cfg(disp_id, vpm_ctx->iar_display_cfg);
		vio_gtest_info("Pipe(%u) layer%d idu%d init user cfg %s \n", vpm_ctx->work_info.pipe_id,
			       vpm_ctx->pym_show_layer, disp_id, vpm_ctx->iar_display_cfg);
	} else if ((ret = access(IAR_TEST_CFG_PATH, R_OK)) == 0) {
		ret = hb_disp_init_dev_cfg(disp_id, IAR_TEST_CFG_PATH);
		vio_gtest_info("Pipe(%u) layer%d idu%d init default cfg %s \n", vpm_ctx->work_info.pipe_id,
			       vpm_ctx->pym_show_layer, disp_id, IAR_TEST_CFG_PATH);
	} else {
		vio_gtest_err("Pipe(%u) idu init cfg %s null\n", vpm_ctx->work_info.pipe_id, IAR_TEST_CFG_PATH);
		return -1;
	}

	if (ret < 0) {
		vio_gtest_err("Pipe(%u) idu init failed.\n", vpm_ctx->work_info.pipe_id);
		return -1;
	}

	ret = hb_disp_layer_off_id(2, disp_id) || hb_disp_layer_off_id(3, disp_id);
	if (ret < 0) {
		hb_disp_close_id(disp_id);
		vio_gtest_err("Pipe(%u) Failed to to turn off graphic layer.\n", vpm_ctx->work_info.pipe_id);
		return -1;
	}

	ret = hb_disp_start_id(disp_id);
	if (ret < 0) {
		hb_disp_close_id(disp_id);
		vio_gtest_err("Pipe(%u) Failed to start system display.\n", vpm_ctx->work_info.pipe_id);
		return -1;
	}

#endif
	return 0;
}

int32_t stop_iar_display(vpm_test_context *vpm_ctx)
{
#ifdef ENABLE_DISPLAY
	int disp_id = -1;

	if ((vpm_ctx->iar_display & 0x1) && (vpm_ctx->work_info.pipe_id == ((vpm_ctx->iar_display >> 4) & 0xf))) {
		disp_id = 0;
	} else if ((vpm_ctx->iar_display & 0x2) &&
		   (vpm_ctx->work_info.pipe_id == ((vpm_ctx->iar_display >> 12) & 0xf))) {
		disp_id = 1;
	} else {
		/* this pipe not need idu display */
		return 0;
	}

	hb_disp_stop_id(disp_id);
	hb_disp_close_id(disp_id);
	vio_gtest_dbg("Pipe(%u) idu%d stopDisplay.\n", vpm_ctx->work_info.pipe_id, disp_id);
#endif
	return 0;
}

int32_t stop_idu_display(vpm_test_context *vpm_ctx)
{
#ifdef ENABLE_DISPLAY
	int disp_id = 0;

	hb_disp_stop_id(disp_id);
	hb_disp_close_id(disp_id);
	vio_gtest_dbg("Pipe(%u) idu%d stopDisplay.\n", vpm_ctx->work_info.pipe_id, disp_id);

	if (logo_yuvFrameBufferAddr0 != NULL) {
		free(logo_yuvFrameBufferAddr0);
		logo_yuvFrameBufferAddr0 = NULL;
	}
#endif
	return 0;
}

int32_t display_frame_yuv(void *addr0_y, void *addr0_c)
{
	int32_t ret = 0;
	if (addr0_y == NULL || addr0_c == NULL) {
		vio_gtest_dbg("Null farme set.\n");
		return -1;
	}
#ifdef ENABLE_DISPLAY
	/* display */
	ret = hb_disp_set_video_bufaddr(addr0_y, addr0_c, NULL, NULL);
	if (hb_disp_get_display_done() != 1) {
		vio_gtest_dbg("Warning:display isn't finished!\n");
		ret = -1;
	}
#endif
	return ret;
}

int32_t display_frame_yuv_ctx(void *addr0_y, void *addr0_c, vpm_test_context *vpm_ctx)
{
	int32_t ret = 0;
	if (addr0_y == NULL || addr0_c == NULL) {
		vio_gtest_dbg("Null farme set.\n");
		return -1;
	}
#ifdef ENABLE_DISPLAY
	int disp_id = -1;

	if ((vpm_ctx->iar_display & 0x1) && (vpm_ctx->work_info.pipe_id == ((vpm_ctx->iar_display >> 4) & 0xf))) {
		if (vpm_ctx->iar_display & 0x4)
			return -2;
		disp_id = 0;
	} else if ((vpm_ctx->iar_display & 0x2) &&
		   (vpm_ctx->work_info.pipe_id == ((vpm_ctx->iar_display >> 12) & 0xf))) {
		if (vpm_ctx->iar_display & 0x8)
			return -2;
		disp_id = 1;
	} else {
		/* this pipe not need idu display */
		return 0;
	}

	/* display */
	ret = hb_disp_set_video_bufaddr_id(addr0_y, addr0_c, NULL, NULL, disp_id);
	if (hb_disp_get_display_done_id(disp_id) != 1) {
		vio_gtest_dbg("Warning:display isn't finished!\n");
		ret = -1;
	}
	vio_gtest_dbg("Pipe(%u) idu%d Display done.\n", vpm_ctx->work_info.pipe_id, disp_id);
#endif
	return ret;
}

int32_t display_idu_frame_yuv_ctx(void *addr0_y, void *addr0_c)
{
	int32_t ret = 0;
	if (addr0_y == NULL || addr0_c == NULL) {
		vio_gtest_err("Null farme set.\n");
		return -1;
	}
#ifdef ENABLE_DISPLAY

	int disp_id = 0;

	/* display */
	if (logo_yuvFrameBufferAddr0 == NULL)
		ret = hb_disp_set_video_bufaddr_id(addr0_y, addr0_c, NULL, NULL, disp_id);
	else
		ret = hb_disp_set_video_bufaddr_id(addr0_y, addr0_c, logo_yuvFrameBufferAddr0, NULL, disp_id);

	if (hb_disp_get_display_done_id(disp_id) != 1) {
		vio_gtest_err("Warning:display isn't finished!\n");
		ret = -1;
	}
	vio_gtest_dbg("idu%d Display done.\n", disp_id);
#endif
	return ret;
}

static void draw_dot(char *frame, int pbyte, int x, int y, int color, int disp_w, int disp_h)
{
	if (pbyte < 0 || pbyte > 4) {
		vio_gtest_dbg("Inviidl Point pbyte %d for draw\n", pbyte);
		return;
	}

	if (x >= disp_w || y >= disp_h) {
		vio_gtest_dbg("Skip ！Point at (%d x %d) for limit(%d x %d) over limit\n", x, y, disp_w, disp_h);
		return;
	}

	frame += ((y * disp_w) + x) * pbyte;

	while (pbyte) {
		pbyte--;
		//vio_gtest_dbg("check Frame %x Point pbyte %d for draw x%d y%d disp_w %d\n", frame, pbyte, x, y, disp_w);
		frame[pbyte] = (color >> (pbyte * 8)) & 0xFF;
	}
}

static void draw_hline(char *frame, int pbyte, int x0, int x1, int y, int color, int disp_w, int disp_h)
{
	int xi, xa;

	xi = (x0 < x1) ? x0 : x1;
	xa = (x0 > x1) ? x0 : x1;
	while (xi <= xa) {
		draw_dot(frame, pbyte, xi, y, color, disp_w, disp_h);
		xi++;
	}
}

static void draw_vline(char *frame, int pbyte, int x, int y0, int y1, int color, int disp_w, int disp_h)
{
	uint32_t yi, ya;

	yi = (y0 < y1) ? y0 : y1;
	ya = (y0 > y1) ? y0 : y1;
	while (yi <= ya) {
		draw_dot(frame, pbyte, x, yi, color, disp_w, disp_h);
		yi++;
	}
}

void iar_draw_rect(char *frame, int x0, int y0, int x1, int y1, int color, int fill, int disp_w, int disp_h)
{
	int xi, xa, yi, ya;
	int pbyte = IAR_DRAW_PBYTE;
	int line_width = pbyte;

	if (frame == NULL) {
		vio_gtest_dbg("Null frame to draw !!!\n");
		return;
	}

	vio_gtest_dbg("Dot pbyte %d ===rect :: x0 %d y0 %d x1 %d y1 %d color %d fill %d disp_w %d disp_h %d\n", pbyte,
		      x0, y0, x1, y1, color, fill, disp_w, disp_h);
	xi = (x0 < x1) ? x0 : x1; //left
	xa = (x0 > x1) ? x0 : x1; //right
	yi = (y0 < y1) ? y0 : y1; //top
	ya = (y0 > y1) ? y0 : y1; //bottom

	vio_gtest_dbg("Dot pbyte %d ===rect :: x0 %d y0 %d x1 %d y1 %d color %d fill %d disp_w %d disp_h %d\n", pbyte, 
			  xi, ya, xa, yi, color, fill, disp_w, disp_h);

	if (fill) {
		while (yi <= ya) {
			draw_hline(frame, pbyte, xi, xa, yi, color, disp_w, disp_h);
			yi++;
		}
	} else {
		if (ya < line_width || yi > (disp_h - line_width) || xi > (disp_w - line_width) ||
		    xa > (disp_w - line_width)) {
			vio_gtest_dbg("======invaild point return========\n");
			return;
		}

		for (int i = 0; i < line_width; i++) {
			draw_hline(frame, pbyte, xi, xa, yi + i, color, disp_w, disp_h);
			draw_hline(frame, pbyte, xi, xa, ya - i, color, disp_w, disp_h);
			draw_vline(frame, pbyte, xi + i, yi, ya, color, disp_w, disp_h);
			draw_vline(frame, pbyte, xa + i, yi, ya, color, disp_w, disp_h);
		}
	}
}

int iar_draw_init(void)
{
	int fb = -1;
	fb = open("/dev/fb0", O_RDWR);
	if (fb < 0) {
		vio_gtest_dbg("iar fb open /dev/fb0 failed.\n");
		return -1;
	}
	return fb;
}

void iar_draw_deinit(int fd)
{
	if (fd > 0) {
		close(fd);
	}
}

int iar_buf_map(dispaly_type type, int fb, char *buf, int *size)
{
	uint32_t screen_size = 0;
	if (fb < 0 || size == NULL) {
		vio_gtest_dbg("invaild param. null in iar_buf_map\n");
		return -1;
	}
	switch (type) {
	case LCD_800_480: {
		screen_size = 800 * 480 * 4;
		break;
	}
	case MIPI_720_1280: {
		screen_size = 720 * 1280 * 4;
		break;
	}
	case MIPI_1080_1920: {
		screen_size = 1080 * 1920 * 4;
		break;
	}
	case HDMI_1920_1080: {
		screen_size = 1920 * 1080 * 4;
		break;
	}
	case IPI_1920_1080: {
		screen_size = 1920 * 1080 * 4;
		break;
	}
	default:
		vio_gtest_dbg("iar type invaild type %d.\n", (int)type);
		return -1;
	}

	buf = (char *)mmap(0, screen_size, PROT_READ | PROT_WRITE, MAP_SHARED, fb, 0);
	if (buf == NULL) {
		vio_gtest_dbg("iar fb map failed. type %d. size %u\n", (int)type, screen_size);
		return -1;
	}
	*size = screen_size;
	vio_gtest_dbg("iar fb map sucess type %d. addr %p size %u\n", (int)type, buf, screen_size);
	free(buf);
	return 0;
}

int iar_buf_unmap(char *buf, int iar_size)
{
	int ret = 0;
	ret = munmap(buf, iar_size);
	if (ret < 0) {
		vio_gtest_dbg("iar fb unmap %p failed. size %u\n", buf, iar_size);
	}
	vio_gtest_dbg("iar fb unmap sucess. size %u\n", iar_size);
	return ret;
}

#if 0
int iar_draw_box(char *buf, int iar_size, dispaly_type type,
		 bernoulli_hw_detection_post_process_bbox_with_pad_type_t *box_person, uint16_t person_box_num,
		 bernoulli_hw_detection_post_process_bbox_with_pad_type_t *box_vehicle, uint16_t vehicle_box_num)
{
	if (type > MAX_DISPLAY_TYPE || buf == NULL || iar_size == 0 || box_person == NULL || box_vehicle == NULL ||
	    (person_box_num == 0 && vehicle_box_num == 0)) {
		vio_gtest_dbg("invaild param. person_box_num %u, vehicle_box_num %u iar_size %d\n", person_box_num,
			      vehicle_box_num, iar_size);
		return -1;
	}

	float left_point;
	float top_point;
	float right_point;
	float bottom_point;

	uint16_t draw_left;
	uint16_t draw_top;
	uint16_t draw_right;
	uint16_t draw_bottom;

	//disp info
	int disp_w = disp_info[type].disp_w;
	int disp_h = disp_info[type].disp_h;
	//HARD CODE ONLY ONE BOX FOR PERSON & VEHICLE TODO@Jamy.12.14

	//person box drawing
	left_point = (box_person[0].left / 4);
	top_point = (box_person[0].top / 4);
	right_point = (box_person[0].right / 4);
	bottom_point = (box_person[0].bottom / 4);

	if (type == LCD_800_480 || type == HDMI_1920_1080 || IPI_1920_1080 == 4) {
		draw_left = (uint16_t)(left_point);
		draw_top = (uint16_t)(top_point);
		draw_right = (uint16_t)(right_point);
		draw_bottom = (uint16_t)(bottom_point);
	} else if (type == MIPI_720_1280) {
		draw_left = 720 - (uint16_t)(top_point);
		draw_top = (uint16_t)(right_point);
		draw_right = 720 - (uint16_t)(bottom_point);
		draw_bottom = (uint16_t)(left_point);
	}

	//make clean fb
	memset(buf, 0x0, iar_size);

	if (person_box_num != 0) {
		iar_draw_rect(buf, draw_left, draw_top, draw_right, draw_bottom, 0xffff0000, 0, disp_w, disp_w);
		vio_gtest_dbg("Person::disp Type %d num %d draw point is(%d, %d), (%d, %d) in disp(%d x %d)\n", type,
			      person_box_num, draw_left, draw_top, draw_right, draw_bottom, disp_w, disp_h);
	} else {
		vio_gtest_dbg("SKIP person draw (num %d)!  Type %d draw point is(%d, %d), (%d, %d)in disp(%d x %d)\n",
			      person_box_num, type, draw_left, draw_top, draw_right, draw_bottom, disp_w, disp_h);
	}

	//vehicle box drawing
	left_point = (box_vehicle[0].left / 4);
	top_point = (box_vehicle[0].top / 4);
	right_point = (box_vehicle[0].right / 4);
	bottom_point = (box_vehicle[0].bottom / 4);

	if (type == LCD_800_480 || type == HDMI_1920_1080 || type == IPI_1920_1080) {
		draw_left = (uint16_t)(left_point);
		draw_top = (uint16_t)(top_point);
		draw_right = (uint16_t)(right_point);
		draw_bottom = (uint16_t)(bottom_point);
	} else if (type == MIPI_720_1280) {
		draw_left = 720 - (uint16_t)(top_point);
		draw_top = (uint16_t)(right_point);
		draw_right = 720 - (uint16_t)(bottom_point);
		draw_bottom = (uint16_t)(left_point);
	}

	if (vehicle_box_num != 0) {
		iar_draw_rect(buf, draw_left, draw_top, draw_right, draw_bottom, 0xff00ff00, 0, disp_w, disp_w);
		vio_gtest_dbg("Vehicle ::disp Type %d num %d draw point is(%d, %d), (%d, %d) in disp(%d x %d)\n", type,
			      vehicle_box_num, draw_left, draw_top, draw_right, draw_bottom, disp_w, disp_h);
	} else {
		vio_gtest_dbg("SKIP vehicle (num %d) Type %d draw point is(%d, %d), (%d, %d) in disp(%d x %d)\n",
			      vehicle_box_num, type, draw_left, draw_top, draw_right, draw_bottom, disp_w, disp_h);
	}
	return 0;
}
#endif
