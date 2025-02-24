#ifndef __OPENWFD_COMMON_H__
#define __OPENWFD_COMMON_H__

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

#include "WF/wfd.h"
#include "owfimage.h"

#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include "hbmem.h"

#include "log.h"
#include "common_log.h"
#include "disp_common.h"

#define WFD_DEFAULT_DEVICE_ID (0)

typedef enum enum_static_configure {
	DISPLAY_CFG_S_NONE = 0,
	DISPLAY_CFG_S_UPSCALE, // for the whole plane
	DISPLAY_CFG_S_ROI,
	DISPLAY_CFG_S_XPOS,
	DISPLAY_CFG_S_FLIP,
	DISPLAY_CFG_S_MIRROR,
	DISPLAY_CFG_S_MASK,
} static_configure_e;

typedef enum enum_dynamic_configure {
	DISPLAY_CFG_D_NONE = 0,
	DISPLAY_CFG_D_ROI,
	DISPLAY_CFG_D_XPOS,
	DISPLAY_CFG_D_OUTPUT_BRIGHT,
	DISPLAY_CFG_D_OUTPUT_CONTRAST,
	DISPLAY_CFG_D_OUTPUT_SATURATION,
	DISPLAY_CFG_D_OUTPUT_HUE,
	DISPLAY_CFG_D_OUTPUT_GAMMA,
	DISPLAY_CFG_D_UPSCALE, // for the whole plane
	DISPLAY_CFG_D_PIPELINE,
	DISPLAY_CFG_D_PIPELINE_ROI,
	DISPLAY_CFG_D_PIPELINE_XPOS,
	DISPLAY_CFG_D_PIPELINE_ALPHA,
	DISPLAY_CFG_D_PIPELINE_MASK,
} dynamic_configure_e;

typedef struct upscale_cfg_s {
	uint32_t src_width;
	uint32_t src_height;
	uint32_t tgt_width;
	uint32_t tgt_height;
} upscale_cfg_t;

typedef struct test_openwfd_ctx_s {
	time_t	 run_time;
	time_t	 end_time;
	uint32_t dev_id_mask;
	uint32_t pipe_mask;
} test_openwfd_ctx_t;

extern test_openwfd_ctx_t g_openwfd_ctx;

typedef struct test_openwfd_node_s {
	uint32_t	    dev_id;
	pthread_t	    dev_thread;
	void		   *dev_reval;
	uint32_t	    frame_count;
	float		    ampli_coeff; // upscale coefficient
	static_configure_e  wfd_static_cfg;
	dynamic_configure_e wfd_dynamic_cfg;
	float32_t	    gamma_val;
	WFDDevice	    dev;
	WFDPort		    port;
	char		   *img_file[MAX_LAYER_NUM];
	int32_t		    width[MAX_LAYER_NUM];
	int32_t		    height[MAX_LAYER_NUM];
	char		   *data[MAX_LAYER_NUM];
	OWF_PIXEL_FORMAT    format[MAX_LAYER_NUM];
	WFDint		    roi_rect[MAX_LAYER_NUM][4] = {0, 0, 0, 0};
	WFDint		    xpos_rect[MAX_LAYER_NUM][4];
	WFDPipeline	    pipeline[MAX_LAYER_NUM];
	WFDEGLImage	    image[MAX_LAYER_NUM];
	WFDSource	    source[MAX_LAYER_NUM];
	WFDMask		    mask[MAX_LAYER_NUM];
	WFDint		   *devIds;
	WFDint		   *portIds;
	WFDint		   *pipelineIds;
	WFDPortMode	   *portModes;
	WFDint		    alpha;
	int32_t		    variate;
} test_openwfd_node_t;

int32_t test_openwfd_init(test_openwfd_node_t *openwfd_node);

int32_t test_openwfd_deinit(test_openwfd_node_t *openwfd_node);

int32_t test_openwfd_commit(test_openwfd_node_t *openwfd_node);

void *test_openwfd_commit_thread(void *arg);

int32_t test_openwfd_configure(test_openwfd_node_t *openwfd_node);

int32_t test_openwfd_cfg_pipeline(test_openwfd_node_t *openwfd_node);

#ifdef __cplusplus
}
#endif
#endif // __OPENWFD_COMMON_H__