#ifndef __TEST_ISP_COMMON_DATA_H__
#define __TEST_ISP_COMMON_DATA_H__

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

#include "log.h"
#include "common_log.h"
#include "vio_log.h"
#include "hbplay_vin_isp.h"

#include "hb_tool_server.h"
extern tool_event_t *vpm_isp_event;


/*#ifndef LOG_TAG
#define LOG_TAG "ISP_TEST"
#endif*/

#ifndef NULL
#define NULL ((void *)0)
#endif

#define DS_TYPE_OFFSET 6u
#define PYM_LAYER_MAX (12)
#define MAX_PIPE 24
#define DEFAULT_FPS 30
#define DEFAULT_COND_TIME 0
#define FEEDBACK_LOOP_MAX 1
#define DIFF_MD5 1
#define API_RUN_GDC 0
#define API_RUN_GDC_OPT 1
#define API_RUN_GDC_ADV 2
#define API_RUN_GDC_ADV_USER 3
#define API_RUN_GDC_ADV_NULL_USER_CFG 4
#define API_RUN_GDC_ADV_USER_NULL_USER_CFG 5
#define API_RUN_GDC_WITHOUT_SET_CFG 6            //only use as abnormal test

#define BIT(i) (1UL << (i))


typedef struct {
    uint32_t last_full_sum;
    uint32_t last_full_mean;
    uint32_t last_rg_mean;
    uint32_t last_bg_mean;
    bool is_first_call;
} statistics_info_t;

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
	RUN_FUNC_FB_RAW_AE = (1 << 10),
	RUN_FUNC_PYM = (1 << 11),
	RUN_FUNC_PYM_GET_ISP = (1 << 12)
} func_type_selection_e;

typedef struct isp_buf_s {
	uint32_t addr_size[3];
	char	*addr_y;
	char	*addr_uv;
	char	*addr_raw;
	char	*ae_info;
} isp_buf_t;

typedef struct calib_parameter_s {
	uint32_t  width;
	uint32_t  rows;
	uint32_t  cols;
	uint8_t	 *value_u8;
	uint16_t *value_u16;
	uint32_t *value_u32;
	char	  name[50];
} calib_parameter_t;

extern calib_parameter_t g_calib_parame;

typedef struct command_parameter_s {
	uint32_t section;
	uint32_t command;
	uint32_t value;
} command_parameter_t;

extern command_parameter_t g_command_parame;

typedef struct hardware_parameter_s {
	char	  name[100];
	uint32_t  rows;
	uint32_t  value;
	uint32_t *value_s;
} hardware_parameter_t;

extern hardware_parameter_t g_hardware_parame;

typedef struct test_isp_tuning_s {
	isp_module_ctrl_u      unModCtrl;
	isp_cmd_api_t	       cmd_api;
	ae_info_t	       ae_info;
	awb_info_t	       awb_info;
	isp_statistics_t       ae_statistics;
	isp_statistics_t       awb_statistics;
	isp_hist_thresh_info_t hist_thresh_info;
} test_isp_tuning_t;

extern test_isp_tuning_t g_tuning_ctx;

typedef struct vio_test_common_context_s  {
	char		     *vpm_cfg_file;
	char		     *cam_cfg_file;
	uint32_t	      cam_index;
	uint32_t	      vio_pipe_mask;
	uint32_t	      cam_port_mask;
	uint32_t	      pipeline;
	uint32_t	      need_dump;
	char		     *output_dir;
	uint32_t	      hbplayer_show_pym;
	//uint32_t	      hbplayer_show;
	uint32_t	      get_data_loops;
	char		     *isp_cfg_file;
	uint32_t	      isp_index;
	time_t		      run_time;
	func_type_selection_e func_type;
	uint32_t	      get_tuning;
	uint32_t	      ae_5bin_weight;
	uint32_t	      raw_caseid;
	char		     *isp_raw_file;
	uint32_t	      static_param;
	uint32_t	      dynamic_param;
	uint32_t	      isp_stability;
	uint32_t	      image_compare;
	uint32_t	      pym_show_layer;
	uint32_t	      auto_tuning;
	char		     *tuning_cfg_file;
	uint32_t	      tuning_index;
	uint32_t	      tuning_val_index;
	uint32_t	      tuning_2a;
	time_t		      end_time;
	uint32_t		  isp_printf_check;
	uint32_t		get_data_api;
	uint32_t		data_type_mask;
	uint32_t		cond_time;
	uint32_t 		check_frameinfo;
	int 			fps[MAX_PIPE];
	int 			info_check;
	int 			isp_free_buf;
	int 			init_deinit_loops;
	int 			restart_loops;
	uint32_t 		check_fps;
	uint32_t 		dynamic_pause;
	uint32_t 		hbplayer_show_isp;
	uint32_t 		ae_awb_debug;
	uint32_t		solt_2a_info;
	uint32_t		check_frameid;
	uint32_t		feedback_loop;
	uint32_t		ae_info_id;
	uint32_t		diff_md5;
	uint32_t		x3c60_dgain;
	int 			gdc_pipe_mask; 
	char			*gdc_layout_cfg[MAX_PIPE];
	int 			gdc_api[MAX_PIPE];  
	uint32_t 		chroma_calculate; 
	uint32_t		isp_yuv_sensor;
	uint32_t		isp_cur_lux;
	uint32_t		check_frame_loops;
	uint32_t		trace_enable;
	uint32_t		exit_on_error;
	uint32_t		benchmark_test;
} vio_test_common_context_t;

extern vio_test_common_context_t g_vio_ctx;

typedef struct test_isp_context_s {
	pthread_t	      thread;
	void		     *retval;
	uint32_t	      pipe_id;
	uint32_t	      error_num;
	uint32_t	      isp_online_pym;
	int		      stream_output_format;
	int		      dma_output_format;
	int		      pym_mode;
	char		      raw_file[100];
	VIO_DATA_TYPE_E	      data_type; //isp data type
	test_isp_tuning_t    *tuning_ctx;
	calib_parameter_t    *calib_parame;
	command_parameter_t  *command_parame;
	hardware_parameter_t *hardware_parame;

} test_isp_context_t;

typedef struct ae_stats_info_s {
	uint32_t stats[1024];
} ae_stats_info_t;

typedef struct _stats_s {
	uint32_t u16Rg;
	uint32_t u16Bg;
	uint32_t u32Sum;
} stats_s;

typedef struct awb_stats_info_s {
	struct _stats_s stats[255];
} awb_stats_info_t;

typedef enum enum_static_config_param {
	STATIC_NULL_SET = 0,
	STATIC_SET_MODULE_CTRL = (1 << 0),
	STATIC_RUN_ALGO = (1 << 1),
	STATIC_CMD_COMMAND = (1 << 2),
	STATIC_SET_AE_INFO = (1 << 3),
	STATIC_SET_AWB_INFO = (1 << 4),
	STATIC_HIST_THRESH_INFO = (1 << 5),
	STATIC_SET_LOG_LEVEL = (1 << 6)
} static_config_param_e;

typedef enum enum_dynamic_config_param {
	DYNAMIC_NULL_SET = 0,
	DYNAMIC_SET_MODULE_CTRL = (1 << 0),
	DYNAMIC_SET_MODULE_CTRL_ALL = (1 << 1),
	DYNAMIC_RUN_ALGO = (1 << 2),
	DYNAMIC_SET_AE_INFO = (1 << 3),
	DYNAMIC_SET_AWB_INFO = (1 << 4),
	DYNAMIC_HIST_THRESH_INFO = (1 << 5)
} dynamic_config_param_e;

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // __TEST_ISP_COMMON_DATA_H__