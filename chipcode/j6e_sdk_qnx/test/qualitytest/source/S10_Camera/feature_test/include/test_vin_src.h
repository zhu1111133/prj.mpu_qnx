#ifndef __TEST_VIN_SRC_H__
#define __TEST_VIN_SRC_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdarg.h>
#include <vio_log.h>
#include "hb_api_isp.h"
#include "hb_comm_isp.h"
#include "hb_isp_internal.h"

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "hb_mem_mgr.h"
#include "log.h"
#include "vio_test_utilities.h"
#include "hbplay_vin_isp.h"
#include "hb_tool_server.h"
extern tool_event_t *vpm_vin_event;


#define MAX_GET_FAIL_COUNT 10

#define MAX_VIO_TEST_PRINT_LENGTH 512
#define MAX_VIO_TEST_LARGE_PRINT_LENGTH 1024
#define TIME_CALCULATE_UNIT_1000      1000
#define TIME_CALCULATE_UNIT_1000000   1000000
#define TIME_CALCULATE_UNIT_FLOAT_1000000   1000000.0f
#define MAX_PIPE_NUM 4
#define DEFAULT_FPS 30
#define MAX_DS_LAYER_NUM 6
#define PYM_LAYER_MAX (12)
#define DS_TYPE_OFFSET 6u
#define	CAM_START_MAX 33554431

extern int g_test_running;
extern uint32_t timer_terminate_flag;
extern pthread_t g_cam_reset_tid; 

typedef struct vin_test_context_s {
	uint32_t init_deint_loops;
	uint32_t cam_init_mask;
	uint32_t cam_start_stop_loops;
	uint32_t cam_vio_init;
	uint32_t need_start_vio;
	uint32_t get_param; //内参
	uint32_t set_fps_ctrl;
	uint32_t set_fps_ctrl_in[MAX_PIPE];
	uint32_t set_fps_ctrl_out[MAX_PIPE];
	uint32_t set_fps_ctrl_num[MAX_PIPE]; //跳帧
	uint32_t enable_diag_inject; //诊断
	uint32_t cam_start_all; //0:hb_cam_start/hb_cam_stop; 1:hb_cam_start_all/hb_cam_stop_all
	uint32_t get_retry_num; //get data失败后的重试次数
	uint32_t	ipi_reset;
	uint32_t	entry_num;
	uint32_t ipi_reset_stat_bit;
	struct timespec	ipi_reset0_time[MAX_PIPE_NUM];
	struct timespec	ipi_reset1_time[MAX_PIPE_NUM];
	uint32_t pause_manual;
	uint32_t g_pause_manual_run;
	pthread_t pause_manual_tid;
	uint32_t pause_pipe_mask;
	uint32_t partial_enable;
	uint32_t g_good_mask;
	uint32_t frame_loss_count[MAX_PIPE];
	uint32_t fail_cnt[MAX_PIPE];
	uint32_t g_cam_reset_run;
	uint32_t fps[MAX_PIPE];
	uint32_t get_data_loops;
	uint32_t need_print_sns;
	uint32_t get_sns_info_type;
	uint32_t cam_pipeline;
	uint32_t recov_pipe_mask;
	uint32_t cam_data_type; //0 raw,1yuv,2emb
	uint32_t get_data_api;
	uint32_t cond_time;
	uint32_t cam_status;
	uint32_t check_frameinfo;
	uint32_t stop_during_pause;
	uint32_t sleep_after_init;
	int info_check;
	uint32_t pattern;
	int32_t switch_fps;
	int32_t parse_emb;
	int32_t get_fps;
	int32_t i2c_read;
	pthread_t switch_fps_tid;
	uint32_t g_dynamic_switch_fps_run;
	uint32_t g_run;
	pthread_t in_out_fps_tid;
	uint32_t check_fps;
	uint32_t cam_reset;
	uint32_t pym_show_layer;
	char* fb_input_file;
	uint32_t pwr_enable;
	uint32_t hbplayer_show_cim;
	uint32_t hbplayer_show_pym;
	uint32_t benchmark_test;                             // enable benchmark test
    uint32_t trace_enable;                               // enable trace for debug, default 1
    uint32_t exit_on_error;                              // exit test program when encounter error
	uint32_t	lpwm_trig_tv;
	uint32_t	sensor_lpwm_tv;
	uint32_t	cam_start_mask;
}vin_test_context_t;

typedef struct test_vin_context_s {
	uint32_t	   pipe_id;
	VIO_DATA_TYPE_E	   data_type;
	pthread_t	   thread;
	uint32_t get_retry_num;
    uint32_t fps[MAX_PIPE];
} test_vin_context_t;

typedef struct work_info_s {
	pthread_t thid;
	pthread_t qthid;
	uint32_t pipe_id;
	pthread_mutex_t qlock; 
    pthread_cond_t qready;  // 添加条件变量成员
    uint32_t camera_reset;       // 添加 camera_reset 成员
} work_info_t;

typedef struct test_thread_info_s{
	uint32_t pipe_id;
	pthread_t tid;
} test_thread_info_t;


typedef struct fb_info_s {
	pthread_t thid;
	uint pipe_id;
	uint32_t data_type;
	uint32_t need_dump;
    uint32_t get_data_loops;
	uint32_t gdc_rotate;
} fb_info_t;


extern vin_test_context_t vin_ctx;
extern vio_test_context_t vio_ctx;

#define DEFAULT_COND_TIME 0


/**
 * vio_cam_stop: cam_stop\cam_stop_all
 * author:jieda.li
 * @vio_ctx: test context structure
 * @vin_ctx: hb_cam_stop_all  0 disable;  1 enabled
*/
int vio_cam_stop(vio_test_context_t vio_ctx, vin_test_context_t vin_ctx);

/**
 * vio_cam_start: cam_start_all cam_start test.
 * author:jieda.li
 * @vio_ctx: test context structure
 * @vin_ctx: cam_init_mask  0 disable;  1 enabled
*/
int vio_cam_start(vio_test_context_t vio_ctx, vin_test_context_t vin_ctx);

/**
 * vio_pipe_start: vio_init\cam_init\vio_start test.
 * author:jieda.li
 * @vio_ctx: test context structure
 * @vin_ctx: cam_init_mask  0 disable;  1 enabled
*/
int vio_pipe_start(vio_test_context_t vio_ctx, vin_test_context_t *vin_ctx);

/**
 * vio_pipe_stop: vio_stop\vio_deinit
 * author:jieda.li
 * @vio_ctx: test context structure
 * @vin_ctx: enable_diag_inject  0 disable;  1 enabled
*/
int vio_pipe_stop(vio_test_context_t vio_ctx, vin_test_context_t vin_ctx);

/**
 * frame_drop_cnt_thread: Monitor and report the number of frames lost
 * author:jieda.li
*/
void *frame_drop_cnt_thread(void *arg);

void sig_handler(int signum);

void* fb_sif_raw_worker(void* arg);

void* fb_cim_raw_worker(void* arg);

void* vin_get_data_work(void* arg);

void vcs_print_sns_info(cam_parameter_t *sp);

int32_t ipi_reset_func(vin_test_context_t vin_ctx);

//int vps_pwr_callback (pwr_act_t act, void *arg);

/**
 * cam_reset_retry: Reset the camera
 * author:jieda.li
 * @bad_mask: Used to indicate which cameras need to be reset
 * @worker: Set to 1 to activate the camera reset flag
*/
int cam_reset_retry();

void *resume_timer_thread(void *arg);

void print_img_info(uint32_t pipe_id, VIO_INFO_TYPE_E info_type);

void sig_usr_handler_1(int signum);

void check_frame_info_usr_lpwm(image_info_t former_frame_info, image_info_t current_frame_info, int fps, int64_t time_tolerance, int check_mask);

#ifndef BIT
	#define BIT(n)  (1UL << (n))
#endif

#ifdef __cplusplus
}
#endif
#endif
