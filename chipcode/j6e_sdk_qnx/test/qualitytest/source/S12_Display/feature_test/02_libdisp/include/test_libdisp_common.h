#ifndef __TEST_LIBDISP_COMMON_H__
#define __TEST_LIBDISP_COMMON_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <getopt.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

#include "idu_interface.h"

#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include "hbmem.h"

#include "log.h"
#include "common_log.h"
#include "disp_common.h"

typedef enum enum_static_configure {
	DISPLAY_CFG_S_NONE = 0,
	DISPLAY_CFG_S_LAYER_ON_OFF = 1 << 0,
	DISPLAY_CFG_S_WRITEBACK = 1 << 1,
	DISPLAY_CFG_S_TIMING = 1 << 2,
	DISPLAY_CFG_S_OUTPUT = 1 << 3,
	DISPLAY_CFG_S_OUTPUT_ENDIAN = 1 << 4,
	DISPLAY_CFG_S_OUTPUT_BRIGHT = 1 << 5,
	DISPLAY_CFG_S_OUTPUT_CONTRAST = 1 << 6,
	DISPLAY_CFG_S_OUTPUT_SATURATION = 1 << 7,
	DISPLAY_CFG_S_OUTPUT_HUE = 1 << 8,
	DISPLAY_CFG_S_OUTPUT_GAMMA = 1 << 9,
	DISPLAY_CFG_S_UPSCALING_CFG = 1 << 10, // for individual layers
	DISPLAY_CFG_S_UPSCALE = 1 << 11, // for the whole plane
	DISPLAY_CFG_S_LAYER_ON_ALL = 1 << 12,
	DISPLAY_CFG_S_OUTPUT_DITHERING = 1 << 13,
	DISPLAY_CFG_S_OUTPUT_ONESHOT = 1 << 14,
} static_configure_e;

typedef enum enum_dynamic_configure {
	DISPLAY_CFG_D_NONE = 0,
	DISPLAY_CFG_D_LAYER_ON_OFF = 1 << 0,
	DISPLAY_CFG_D_TIMING = 1 << 1,
	DISPLAY_CFG_D_UPSCALING_CFG = 1 << 2, // for individual layers
	DISPLAY_CFG_D_UPSCALE = 1 << 3, // for the whole plane
	DISPLAY_CFG_D_CHANNEL = 1 << 4,
	DISPLAY_CFG_D_CHANNEL_PRI = 1 << 5,
	DISPLAY_CFG_D_CHANNEL_ROI = 1 << 6,
	DISPLAY_CFG_D_CHANNEL_XPOS = 1 << 7,
	DISPLAY_CFG_D_CHANNEL_ALPHA = 1 << 8,
	DISPLAY_CFG_D_LAYER_ON_ALL = 1 << 9,
} dynamic_configure_e;

typedef struct upscale_cfg_s {
	uint32_t src_width;
	uint32_t src_height;
	uint32_t tgt_width;
	uint32_t tgt_height;
} upscale_cfg_t;

typedef struct test_display_ctx_s {
	char	*idu_cfg_file;
	time_t	 run_time;
	time_t	 end_time;
	uint32_t idu_id_mask;
	uint32_t layer_mask;
	uint32_t api_layer_on;
	uint32_t capture;
	char	*image_file;
	char	*image_format;
	char	*image_size;
	uint32_t interface_with_id; // 0: with _id, 1: without _id
	uint32_t wait_interface;
	uint32_t check_tx_stl;
	uint32_t set_interface_type;
	char    *md5_value;
	char	*layer_image[MAX_LAYER_NUM];
	uint32_t layer_format[MAX_LAYER_NUM];
	uint32_t layer_size[MAX_LAYER_NUM];
} test_display_ctx_t;

extern test_display_ctx_t g_display_ctx;

typedef struct test_display_node_s {
	uint32_t	     idu_id;
	uint8_t	     layer_mask;
	pthread_t	     idu_thread;
	char	*layer_image[MAX_LAYER_NUM];
	void		    *idu_reval;
	char		    *src_buffer[MAX_LAYER_NUM];
	hb_mem_graphic_buf_t layer_image_hbmem[MAX_LAYER_NUM];
	uint32_t	     layer_format[MAX_LAYER_NUM]; // hbmem graphic
	uint32_t	     layer_w[MAX_LAYER_NUM];
	uint32_t	     layer_h[MAX_LAYER_NUM];
	int32_t		     layer_size[MAX_LAYER_NUM];
	uint32_t	     frame_count;
	int32_t		     split_cnt;
	int32_t		     idu_reset;
	float		     ampli_coeff; // upscale coefficient
	// layer operation state
	uint32_t	     operation_state[MAX_LAYER_NUM];
	// the growth direction of the value
	uint32_t	     decrease_value;
	static_configure_e   idu_static_cfg;
	dynamic_configure_e  idu_dynamic_cfg;
	float32_t	     gamma_val;
	disp_timing_t	     user_timing;
	upscaling_cfg_t	     upscaling_cfg[MAX_LAYER_NUM];
	upscale_cfg_t	     upscale_cfg;
	output_cfg_t	     output_cfg;
	channel_base_cfg_t   channel_base_cfg[MAX_LAYER_NUM];
	int32_t           oneshot_en;
} test_display_node_t;

typedef enum enum_image_size {
	IMAGE_SIZE_2880_2160 = 0,
	IMAGE_SIZE_2048_1280,
	IMAGE_SIZE_1920_1280,
	IMAGE_SIZE_1920_1080,
	IMAGE_SIZE_1280_720,
	IMAGE_SIZE_800_480,
	IMAGE_SIZE_TOP
} image_size_e;

extern test_display_node_t g_display_node;

/**
 * @brief prepare the idu layer buffer and initialize the idu
 *
 * @param display_node // idu context, 2-element array
 * @return int32_t
 */
int32_t test_display_init(test_display_node_t *display_node);

int32_t test_display_deinit(test_display_node_t *display_node);

int32_t test_display_sendframe(test_display_node_t *display_node);

void *test_display_sendframe_thread(void *arg);

/**
 * @brief apply for hbmem memory in yuv format
 *
 * @param[in] path file path
 * @param[out] hbmem_buffer hbmem_buffer
 * @param[in] w hbmem_buffer width
 * @param[in] h hbmem_buffer height
 * @param[in] format hbmem_buffer format
 * @param[out] buffer standby buffer
 * @return yuv size
 */
int32_t prepare_image_buffer(char *path, hb_mem_graphic_buf_t *hbmem_buffer,
			     uint32_t w, uint32_t h, uint32_t format,
			     char **buffer);

int32_t test_display_configure_display(test_display_node_t *display_node);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // __TEST_LIBDISP_COMMON_H__