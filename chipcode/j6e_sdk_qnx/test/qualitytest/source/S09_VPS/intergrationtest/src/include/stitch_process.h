#ifndef __J5_VIO_TEST_STITCH_PROCESS__
#define __J5_VIO_TEST_STITCH_PROCESS__

#include "hb_videostitch_interface.h"
#include "hb_vpm_data_info.h"
#include "buf_queue.h"
#include "buf_info_convert.h"
#include "hb_vpfhl_interface.h"

#ifdef __cplusplus
extern "C" {
#endif

#define STITCH_SRC_IMAGE_CH 4u
#define STITCH_MAX_ROI 12u
#define STITCH_MAX_SRC_NUM 4u

#define STITCH_PIPE 15 //TMP ID For TEST

typedef enum { FOUR_FROM_ONE, TWO_FROM_ONE } FAKE_STITCH_MODE;

typedef struct stitch_resource_s {
	uint32_t src_nums;
	uint32_t roi_num;
	uint32_t out_w;
	uint32_t out_h;
	roi_cfg_t roi_cfg[STITCH_MAX_ROI];
	cgp_addr_t cgp_addr;
	lut_table_t lut_table;
	int stitch_buf_num;
	frameinfo_t src_img;
	hbn_vnode_image_t dst_img;
	char alpha_file[100];
	char beta_file[100];
	uint32_t alpha_file_size;
	uint32_t beta_file_size;
	uint32_t src_w[STITCH_MAX_SRC_NUM];
	uint32_t src_h[STITCH_MAX_SRC_NUM];
	char test_image_file[STITCH_MAX_SRC_NUM][100];
	vpm_test_context ctx;
	buf_trans_controler *src_buf_ctl[STITCH_SRC_IMAGE_CH];
	buf_trans_controler *dst_buf_ctl;
	uint32_t running;
	uint32_t using_bpu_process;
	vpm_test_context *context_with_bpu;
	sthAttr sthattr;
} stitch_resource_t;

int stitch_cfg_parser(const char *cfg_file, stitch_resource_t *res_cfg);
int stitch_init(const char *alpha_file, const char *beta_file, stitch_resource_t *resource);
void stitch_deinit(stitch_resource_t *resource);

#ifdef __cplusplus
}
#endif

#endif
