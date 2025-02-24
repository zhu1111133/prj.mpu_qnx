#ifndef __VPS_TEST_H__
#define __VPS_TEST_H__

#ifdef __cplusplus
extern "C" {
#endif
#include <pthread.h>
#include "vio_test_utilities.h"
#include "buf_queue.h"
#include "hbn_vpf_interface.h"
#include "hb_powerctl.h"

#define MAX_PIPE 24
#define MAX_PYM_HW_ID 5
#define MAX_GDC_HW_ID 1
#define MAX_DS_LAYER_NUM 6
#define MAX_BL_LAYER_NUM 5

typedef struct vps_test_context_s {
    int fb_pym_pipe_mask;                           // pipe mask of fillback pym
    int fb_ynr_pipe_mask;                           // pipe mask of fillback ynr
    int fb_gdc_pipe_mask;                           // pipe mask of fillback gdc
    int get_data_pipe_mask;                         // pipe mask of get data
    char* fb_input_file[MAX_PIPE];                  // fillback input file
    int gdc_pipe_mask;                              // pipe mask of gdc, use to set gdc cfg
    int gdc_api[MAX_PIPE];                          // 0:hb_vio_run_gdc; 1:hb_vio_run_gdc_opt; 2:hb_vio_run_gdc_adv; 3: hb_vio_run_gdc_adv_user
    char* gdc_layout_cfg[MAX_PIPE];                 // gdc layout config file
    int gdc_rotate[MAX_PIPE];                       // gdc rotate
    int get_data_api;                               // 0: hb_vio_get_data; 1:hb_vio_get_data_conditional
    int cond_time;                                  // cond_time for hb_vio_get_data_conditional
    int fps[MAX_PIPE];                              // expect fps to run, default 30, use to check image info etc.
    int get_retry_num;                              // retry num when get data failed
    int fb_input_width[MAX_PIPE];                   // gdc/pym input width, use in gdc adv/adv_user user config, pym src create src buf
    int fb_input_height[MAX_PIPE];                  // gdc/pym input height, use in gdc adv/adv_user user config, pym src create src buf
    int gdc_output_width[MAX_PIPE];                 // gdc_output_width, use in adv/adv_user user config
    int gdc_output_height[MAX_PIPE];                // gdc_output_height, use in adv/adv_user user config
    int usr_alloc_src_buf[MAX_PIPE];                // use user alloc fb src buf, instead of get from BSP
    int gdc_id[MAX_PIPE];                           // gdc hw id
    int init_deinit_loops;                          // vio & cam init-start-stop-deinit loops
    int restart_loops;                              // vio & cam start-stop loops
    int fb_sth_pipe_mask;                           // pipe mask of fillback stitch
    int sth_test_case;                              // fillback stitch test case
    char* sth_cfg_file[MAX_PIPE];                   // stitch config file
    int sth_work_mode;                              // stitch working mode, 0: user alloc dst buf; 1: stitch alloc dst buf;
    int get_consecutively_num;                      // 0: get frame and free at once  >0: the number of get frames consecutively, only support pym
    int ignore_frameinfo_check;                     // 0: check frame info, 1: dont check frame info
    int isp_run_pym_mask;                           // pipe mask of get isp buf and run pym
    int cim_run_pym_mask;                           // pipe mask of get cim buf and run pym
    int get_pym_run_gdc_mask;                       // pipe mask of get pym data and run gdc
    int pym_trans_layer[MAX_PIPE];                  // pym layer(0-5) to run gdc/stitch etc.
    int run_gdc_pipe_id;                            // Specify a separate pipe id for running gdc, mainly use when enable vio_service
    int adv_user_decouple_test;                     // enable gdc adv user decouple test
    int run_post_process;                           // bitwise decide post process type, see post_process_type_e
    int sth_post_process_pipe;                      // choose continuous 4 pipe to run stitch post process, e.g 4, means pipe 4-7 run stitch
    char* gdc_cfg_bin[MAX_PIPE];                    // gdc cfg bin file
    buf_trans_controler* buf_ctl[MAX_PIPE];         // buf controler
    int pym_hw_id[MAX_PIPE];                        // decide which pym hw id to use
    int pym_vpfhl_test_mode;                        // test mode of pym vpfhl test, see enum vpfhl_pym_test_mode
    int pym_roi_info[60];                           // pym roi info, use in pym_vpfhl_test
    int pym_vpfhl_mask;                             // pym vpfhl thread mask
    int pym_ds_roi_en;                              // pym vpfhl ds roi en
    int get_data_mult_thread;                       // get diff data type of one pipeline in mult thread
    int datatype_mask[MAX_PIPE];                    // get data type mask
    int get_2a_pipe_mask;                           // get isp 2a pipe mask
    int info_check;                                 // info check mask, see info_check_e 
    int calc_memcpy_time;                           // image memcpy test, use to test cache buf performance
    int usr_alloc_dst_buf;                          // mode of usr alooc dst buf, use in stitch/gdc
    int gdc_vpfhl_test_mode;                        // test mode of gdc vpfhl test, see enum vpfhl_gdc_test_mode
    int gdc_vpfhl_mask;                             // gdc vpfhl thread mask
    int get_param_pipe_mask;                        // get param pipe mask
    char* multi_process_config;                     // multi-module integrated link
    int img_compare;                                // fillback scenario compare each frame, only dump when image is different
    int sleep_before_get_data;                      // sleep time before get data
    int fb_isp_pipe_mask;                           // pipe mask of fillback isp
    int partial_enable;                             // partial enabl, allow only start good mask
    int sth_vpfhl_test_mode;                        // test mode of stitch vpfhl test, see enum vpfhl_stitch_test_mode
    int sth_vpfhl_mask;                             // pym vpfhl thread mask
    int check_isp_pym_frameid;                      // check isp and pym frame id
    int sleep_during_get_data;                      // sleep every 100 frames
    int push_data_rate;                             // frequency of post process push data to queue
    int enable_pwr_cb;                              // register power ctl callback
    int try_cam_reset;                              // try to cam reset
    int benchmark_test;                             // enable benchmark test
    int trace_enable;                               // enable trace for debug, default 1
    int exit_on_error;                              // exit test program when encounter error
} vps_test_context_t;

typedef enum thread_work {
    THREAD_WORK_DEFAULT = 0,
    FILLBACK_YNR,
    FILLBACK_PYM,
    FILLBACK_GDC,
    FILLBACK_STITCH,
    GET_DATA,
    VPFHL_PYM,
    VPFHL_GDC,
    VPFHL_STITCH,
    FILLBACK_ISP,
    MAX_THREAD_WORK
} thread_work_e;

typedef struct {
    int mask;
    thread_work_e work;
} work_mapping_t;

typedef enum PYM_LAYER_TYPE_S {
	PYM_DS0_DATA,
	PYM_DS1_DATA,
	PYM_DS2_DATA,
	PYM_DS3_DATA,
	PYM_DS4_DATA,
	PYM_DS5_DATA,
	PYM_INVAILD_DATA
} PYM_LAYER_TYPE;

typedef struct test_thread_info_s{
    int pipe_id;
    int get_data_type_mask;
    int need_calc_fps;
    pthread_t tid;
    pthread_t post_process_tid;
    thread_work_e work;
} test_thread_info_t;

typedef struct data_process_info_s {
    gdc_config_t gdc_user_cfg;
} data_process_info_t;

typedef enum post_process_type {
    POST_PROCESS_STITCH = 0,
    POST_PROCESS_GPU,
    POST_PROCESS_BPU,
    POST_PROCESS_IDU,
    POST_PROCESS_CODEC,
    POST_PROCESS_BPU_CODEC,
    POST_PROCESS_BPU_IDU,
    MAX_POST_PROCESS
} post_process_type_e;

typedef struct idu_test_config_s {
	uint32_t idu_id;
	char	*addr_y;
	char	*addr_c;
	uint32_t data_size;
} idu_test_config_t;

extern int g_timer_terminate_flag;
extern vps_test_context_t vps_ctx;
extern vio_test_context_t vio_ctx;
extern hbn_vnode_handle_t g_pym_handle[MAX_PYM_HW_ID];
extern hbn_vnode_handle_t g_gdc_handle[MAX_GDC_HW_ID];
extern hbn_vnode_handle_t g_sth_handle;
extern int g_test_running;
extern int g_test_suspended[MAX_PIPE];

#define VIO_INIT 1
#define CAM_INIT 2
#define VIO_START 4
#define CAM_START 8
#define VIO_DEINIT 1
#define CAM_DEINIT 2
#define VIO_STOP 4
#define CAM_STOP 8

#define GET_DATA_PYM_V3_MASK 4194304
#define DEFAULT_RETRY_NUM 10
#define DEFAULT_LOOPS 1
#define DEFAULT_GET_DATA_LOOPS 1000
#define DEFAULT_COND_TIME 0
#define DEFAULT_FPS 30
#define USE_GET_DATA 0
#define USE_GET_DATA_CONDITIONAL 1

#define TEST_SLEEP_TIME	500 //us

#define DISCONTINUOUS_COM_BUF 1
#define CONTINUOUS_COM_BUF 2
#define DISCONTINUOUS_GRAPH_BUF 3
#define CONTINUOUS_GRAPH_BUF 4

#define API_RUN_GDC 0
#define API_RUN_GDC_OPT 1
#define API_RUN_GDC_ADV 2
#define API_RUN_GDC_ADV_USER 3
#define API_RUN_GDC_ADV_NULL_USER_CFG 4
#define API_RUN_GDC_ADV_USER_NULL_USER_CFG 5
#define API_RUN_GDC_WITHOUT_SET_CFG 6            //only use as abnormal test

#define ISP_DATA 0
#define PYM_DATA 1
#define DATA_INDEX_MAX 2

#define NO_CHECK_FPS 0

void *frame_drop_cnt_thread(void *arg);
void sig_handler(int signum);
void* vps_test_thread(void* arg);
int count_pipe_num(int mask);
void vps_test_setup();
void vps_test_teardown();
int align_16(int num);
int align_down_2(int num);
void init_gdc_user_cfg(int in_width, int in_height, int out_width, int out_height, char* layout_cfg, gdc_config_t* gdc_user_config);
calc_fps_flag_e get_frame_flag(uint32_t index);
int image_compare_nv12(int pipe_id, int index, int width, int height, int stride, char* yaddr, char* uvaddr);
int image_compare_pym_buf(int pipe_id, int index, pym_buffer_v3_t pym_buf);
int get_fb_dump_flag(int thread_id, int index, int width, int height, int stride, char* yaddr, char* uvaddr);
int32_t get_vio_multi_flag(void);
int32_t idu_test_process(idu_test_config_t *idu_ctx);
int vps_pwr_callback (pwr_act_t act, void *arg);
int init_fb_src_buf(int pipe_id, char* srcBuf, VIO_DATA_TYPE_E type, hb_vio_buffer_t* fb_src_buf);
void start_vio_trace();
void endless_loop();
void extract_trace();

#ifdef __cplusplus
}
#endif
#endif
