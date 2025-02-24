// Copyright 2022, Inc.
// All rights reserved.
#ifndef __J5_VIO_TEST_IAR_DRAW__
#define __J5_VIO_TEST_IAR_DRAW__

#ifdef __cplusplus
extern "C" {
#endif

#include "vpm_test.h"

#define IAR_TEST_CFG_PATH "/app/bin/vps/vpm/cfg/idu_cfg/idu.json"
#define IDU_1080P_TEST_CFG_PATH "/app/bin/vps/vpm/cfg/idu_cfg/idu_hdmi_1080p.json"

typedef enum draw_pbyte_e { YUV_DRAW_PBYTE = 1, IAR_DRAW_PBYTE = 4 } draw_pbyte;

typedef enum dispaly_type_e {
	LCD_800_480,
	MIPI_720_1280,
	MIPI_1080_1920, //3
	HDMI_1920_1080,
	IPI_1920_1080,
	MAX_DISPLAY_TYPE
} dispaly_type;

typedef struct disp_size {
	int disp_w;
	int disp_h;
	dispaly_type type;
} disp_size_t;

static disp_size_t disp_info[MAX_DISPLAY_TYPE] = { { 800, 480, LCD_800_480 },
						   { 270, 1280, MIPI_720_1280 },
						   { 1080, 1920, MIPI_1080_1920 },
						   { 1920, 1080, HDMI_1920_1080 },
						   { 1920, 480, IPI_1920_1080 } };

void iar_draw_rect(char *frame, int x0, int y0, int x1, int y1, int color, int fill, int disp_w, int disp_h);
int32_t start_iar_display(vpm_test_context *vpm_ctx);
int32_t stop_iar_display(vpm_test_context *vpm_ctx);
int32_t display_frame_yuv(void *addr0_y, void *addr0_c);
int32_t display_frame_yuv_ctx(void *addr0_y, void *addr0_c, vpm_test_context *vpm_ctx);
int32_t display_idu_frame_yuv_ctx(void *addr0_y, void *addr0_c);
int32_t start_idu_display(vpm_test_context *vpm_ctx);
int32_t stop_idu_display(vpm_test_context *vpm_ctx);

#ifdef __cplusplus
}
#endif

#endif
