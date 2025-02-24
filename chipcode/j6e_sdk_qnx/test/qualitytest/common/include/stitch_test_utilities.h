#ifndef __STITCH_TEST_UTILITIES_H__
#define __STITCH_TEST_UTILITIES_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdarg.h>
#include <time.h>
#include "hb_videostitch_interface.h"
#include "hb_mem_mgr.h"

typedef struct stitch_resource_s {
	uint32_t src_nums;
	uint32_t roi_num;
	uint32_t out_w;
	uint32_t out_h;
	roi_cfg_t	roi_cfg[ROI_MAX];
	cgp_addr_t	cgp_addr;
	lut_table_t lut_table;
	int stitch_buf_num;
	char alpha_file[100];
	char beta_file[100];
	uint32_t alpha_file_size;
	uint32_t beta_file_size;
	uint32_t src_w[FRAME_MAX];
	uint32_t src_h[FRAME_MAX];
	char test_image_file[FRAME_MAX][100];
	uint32_t running;
	uint32_t using_bpu_process;
}stitch_resource_t;

int stitch_test_init(void);
int stitch_test_deinit(void);
int stitch_cfg_parser(const char *cfg_file, stitch_resource_t *res_cfg);
void init_lut_buf(stitch_resource_t resource, lut_table_t* lut_table);
void free_lut_buf(stitch_resource_t resource, lut_table_t* lut_table);
void fb_stitch_4_pic_internal_buf(stitch_resource_t resource, lut_table_t* lut_table, frame_t* src_frame, frame_t* dst_frame);

extern pthread_mutex_t g_sth_mutex;

#ifdef __cplusplus
}
#endif
#endif
