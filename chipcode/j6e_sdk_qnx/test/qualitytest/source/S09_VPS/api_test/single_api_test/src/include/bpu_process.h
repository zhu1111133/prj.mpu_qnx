// Copyright 2022, Inc.
// All rights reserved.

#ifndef __J5_VIO_TEST_BPU_PROCESS__
#define __J5_VIO_TEST_BPU_PROCESS__

//#include "hbdk_hbrt.h"
//#include "plat_cnn.h"
#include "hb_vpm_data_info.h"
#include "vpm_test.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef MAX_OUTPUT_NUM
#define MAX_OUTPUT_NUM (128)
#endif

#define DEFAULT_FC_TIMEOUT (9999)
#define MAX_BPU_RI_ID (255)

//#define VPS_BPU_BUF_COPY 1
#define DEBUG_VPS_TEST_INFO 1

#if 0
extern hbrt_model_handle_t g_model_handle;
extern const hbrt_feature_handle_t *g_feature_handle;
extern bpu_addr_t g_bpu_region;
extern int g_bpu_total_size;


typedef enum {
	HBM_DETECT,
	HBM_MODEL_OPT_3,
	HBM_MAX,
}hbm_type_e;


typedef struct model_output_info {
	uint32_t size;
	void *addr;
} model_output_info_t;

int bpu_model_load(const char *hbm_file, const char *request_model_name, hbrt_model_handle_t *model_handle);
int bpu_feature_handle_load(hbrt_model_handle_t model_handle,
								const hbrt_feature_handle_t **feature_handle,
								int *feature_num,
								int *total_size);
bpu_addr_t bpu_mem_attach(int total_size);
void bpu_mem_unattach(bpu_addr_t output_region);


//for highway output transf
void gray2rgb(float *output_buf, char *rgb_buf, uint32_t size);

#endif

int bpu_module_process(vpm_test_context *TestContext, VIO_DATA_TYPE_E data_type, pym_buffer_v3_t *pym_buf,
		       PYM_LAYER_TYPE enable_layer, hb_vio_buffer_t *normal_buf);

#ifdef __cplusplus
}
#endif

#endif
