#ifndef __TEST_API_ISP_SRC_H__
#define __TEST_API_ISP_SRC_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdarg.h>

#include "hb_api_isp.h"
#include "hb_comm_isp.h"
#include "hb_isp_internal.h"

#include "hb_vpm_data_info.h"
#include "hb_vpm_common.h"
#include "hb_vio_interface.h"
#include "hb_vin_data_info.h"

#include "hb_mem_mgr.h"
#include "log.h"

#include "vio_test_utilities.h"
#include "vio_log.h"

#ifndef LOG_TAG
#define LOG_TAG "ISP_API_TEST"
#endif

#define ISP_MAX_PIPE_NUM 8
#define MAX_LOOP_NUM 1000

#define VIO_INIT 1
#define CAM_INIT 2
#define VIO_START 4
#define CAM_START 8
#define VIO_DEINIT 1
#define CAM_DEINIT 2
#define VIO_STOP 4
#define CAM_STOP 8

// #define BIT(i) (1UL << (i))

typedef enum enum_func_type_selection {
	RUN_FUNC_NULL = 0,
	RUN_FUNC_GET_ISP = (1 << 0),
	RUN_FUNC_ISP_FB_GET_ISP = (1 << 1),
	RUN_FUNC_GET_PYM = (1 << 2),
	RUN_FUNC_ISP_FB_GET_PYM = (1 << 3),
	RUN_FUNC_GET_ISP_TUNING = (1 << 4),
	RUN_FUNC_PYM_CONDITIONAL = (1 << 5),
	RUN_FUNC_AUTO_TUNING = (1 << 6),
	RUN_FUNC_GET_RAW_CONTEXT = (1 << 7),
	RUN_FUNC_FB_RAW_CONTEXT = (1 << 8),
	RUN_FUNC_GET_RAW_AE = (1 << 9),
	RUN_FUNC_FB_RAW_AE = (1 << 10)
} func_type_selection_e;

typedef struct calib_parameter_s {
	uint32_t  pipe_id;
	uint32_t  width;
	uint32_t  rows;
	uint32_t  cols;
	uint8_t	 *value_u8;
	uint16_t *value_u16;
	uint32_t *value_u32;
	char	  name[50];
} calib_parameter_t;

typedef struct command_parameter_s {
	uint32_t pipe_id;
	uint32_t section;
	uint32_t command;
	uint32_t value;
} command_parameter_t;

typedef struct hardware_parameter_s {
	uint32_t  pipe_id;
	char	  name[100];
	uint32_t  rows;
	uint32_t  value;
	uint32_t *value_s;
} hardware_parameter_t;

typedef struct isp_pipeline_ctx_s {
	time_t		      end_time;
	uint32_t          thread_mask;
	uint32_t	      static_param;
	uint32_t	      dynamic_param;
	uint32_t	      isp_stability;
	uint32_t	      image_compare;
	uint32_t	      get_tuning;
	uint32_t	      ae_5bin_weight;
	char		      raw_file[100];
	uint32_t	      raw_caseid;
	uint32_t	      pym_show_layer;
	char		     *output_dir;
	uint32_t	      auto_tuning;
	char		     *tuning_cfg_file;
	uint32_t	      tuning_index;
	uint32_t	      tuning_val_index;
	calib_parameter_t     calib_parameter;
	command_parameter_t   command_parameter;
	hardware_parameter_t  hardware_parameter;
	func_type_selection_e func_type;

} isp_pipeline_ctx_t;

extern vio_test_context_t vio_ctx;
extern isp_pipeline_ctx_t isp_pipe_ctx;

#ifdef __cplusplus
}
#endif // __cplusplus
#endif // __TEST_API_ISP_SRC_H__
