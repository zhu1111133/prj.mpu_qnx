#ifndef __VIO_API_UTILITIES_H__
#define __VIO_API_UTILITIES_H__

#ifdef __cplusplus
extern "C" {
#endif
#include "hb_vpm_data_info.h"

int testSetUP(int api_order, const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg, uint32_t cam_index,
	      uint32_t cam_mask, int sensor_type);
void testTearDown(int api_order, uint32_t pipe_mask, uint32_t cam_index, uint32_t cam_mask, int sensor_type);

void dumpVioBuf(uint32_t pipeline_id, hb_vio_buffer_t src_buf, uint32_t loops, uint32_t type);
int testPYMFeedback(uint32_t pipeline_id, hb_vio_buffer_t *src_buf, const char *fbyuv);

int test_read_yuv420_file(const char *filename, char *addr0, char *addr1, uint32_t y_size);

int gdc_cfg_bin_gen_adv(const char *layout_file, char *config_file, void **cfg_buf, uint64_t *config_size);

int testWithGdcSetUP(const char *gdc_cfg, uint32_t gdc_id, int rotate, int is_gdc_opt, int api_order,
		     const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg, uint32_t cam_index,
		     uint32_t cam_mask, int sensor_type);
void testWithGdcTearDown(const char *gdc_cfg, uint32_t gdc_id, int rotate, int is_gdc_opt, int api_order,
			 uint32_t pipe_mask, uint32_t cam_index, uint32_t cam_mask, int sensor_type);

int testFeedbackWithType(uint32_t pipeline_id, hb_vio_buffer_t *src_buf, VIO_DATA_TYPE_E fb_type);

#ifdef __cplusplus
}
#endif
#endif
