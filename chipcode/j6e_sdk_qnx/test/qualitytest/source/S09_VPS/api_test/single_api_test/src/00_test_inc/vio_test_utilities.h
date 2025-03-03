#ifndef __VIO_TEST_UTILITIES_H__
#define __VIO_TEST_UTILITIES_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdarg.h>
#include <time.h>

#include "hb_vpm_data_info.h"
//#include "hb_vpm_interface.h"
#include "log.h"
#include "hb_api_isp.h"
#include "buf_queue.h"
#include "hb_camera_data_info.h"

#define RET_OK 0

typedef struct work_info_s {
	pthread_t thid;
	uint pipe_id;
	int data_type;
	int vio_mode;
	int get_data_loops;
	int is_gdc;
	int need_dump;
	int open_get_ae_awb_stat_2a;
	uint32_t work_count;
	uint32_t core_mask;
	int32_t enable_layer;
	pym_buffer_v2_t *pym_img_info_v2;
	int32_t pym_show_layer;
	int32_t need_bpu_process;
	int32_t need_codec_process;
	int32_t need_codec_data;
	buf_trans_controler *buf_ctl[HB_VIO_DATA_TYPE_MAX];
} work_info_t;

typedef struct fb_info_s {
	pthread_t thid;
	uint pipe_id;
	int data_type;
	int need_dump;
	int gdc_rotate;
} fb_info_t;

typedef struct _stats_s {
	uint32_t u16Rg;
	uint32_t u16Bg;
	uint32_t u32Sum;
} stats_s;

typedef struct _awb_stats_info_s {
	struct _stats_s stats[255];
} awb_stats_info;

typedef struct _ae_stats_info_s {
	uint32_t stats[1024];
} ae_stats_info;

#define MAX_PIPE 24u
#define MAX_GET_FAIL_COUNT 10u

#ifndef BIT
#define BIT(n) (1UL << (n))
#endif

#define test_api_info(format, ...) printf("\n%s[%d] [TESTCASE] info: " format "\n", __func__, __LINE__, ##__VA_ARGS__)
#define test_api_func_case(format, ...) \
	printf("\n%s[%d] [TESTCASE] func case: " format "\n", __func__, __LINE__, ##__VA_ARGS__)
#define test_api_bad_case(format, ...) \
	printf("\n%s[%d] [TESTCASE] bad case: " format "\n", __func__, __LINE__, ##__VA_ARGS__)

#define MAX_VIO_TEST_PRINT_LENGTH 512
#define MAX_VIO_TEST_LARGE_PRINT_LENGTH 1024
#define TIME_CALCULATE_UNIT_1000 1000
#define TIME_CALCULATE_UNIT_1000000 1000000
#define TIME_CALCULATE_UNIT_FLOAT_1000000 1000000.0f

typedef enum vio_test_log_level {
	NONE = 0,
	VIO_TEST_INFO,
	VIO_TEST_DEBUG,
	VIO_TEST_BAD,
	MAX_VIO_TESTLOG_LEVEL
} vio_test_log_level_e;

#define test_vio_info(fmt, ...) vio_test_utils_log_warpper(VIO_TEST_INFO, fmt, ##__VA_ARGS__)
#define test_vio_debug(fmt, ...) vio_test_utils_log_warpper(VIO_TEST_DEBUG, fmt, ##__VA_ARGS__)
#define test_vio_bad(fmt, ...) vio_test_utils_log_warpper(VIO_TEST_BAD, fmt, ##__VA_ARGS__)

extern int cam_start_all;
extern int cond_time;
extern int get_data_api;
extern int get_data_loops;
extern void *g_config_buffer;
extern char *idu_cfg_file;

extern int gdc_pipe_mask;
extern int gdc_cfg[MAX_PIPE];
extern int gdc_rotate[MAX_PIPE];
extern int is_gdc_opt[MAX_PIPE];
extern int pipe_width[MAX_PIPE];
extern int isp_yuv_type;
extern int print_log;
extern int fail_cnt[MAX_PIPE];
extern int set_fps_ctrl_in[MAX_PIPE];
extern int set_fps_ctrl_out[MAX_PIPE];
extern int set_fps_ctrl_num[MAX_PIPE];
extern uint32_t first_frame_id[MAX_PIPE];
extern int frame_id_check_mode;
extern int need_start_vio;
extern int get_frame_num;
extern int expected_buf_num[MAX_PIPE];
extern int get_retry_num;
extern int modify_paddr;
extern int random_core_dump;
extern int cimdma_ddr_pym_mask;
extern int get_param;
extern int cam_vio_init;
extern int enable_diag_inject;
extern int recov_pipe_mask;
extern int wait_time;
extern uint8_t check_first2byte;
extern uint8_t image_ssim;
extern uint8_t gdc_adv_user_test;
extern int gdc_api_test;
extern int pym_layer_to_gdc[MAX_PIPE];
extern int gdc_pipe_id;
extern int gdc_input_width[MAX_PIPE];
extern int gdc_input_height[MAX_PIPE];
extern int gdc_output_width[MAX_PIPE];
extern int gdc_output_height[MAX_PIPE];
extern uint32_t vio_service_get_2a;
extern uint32_t check_2a;

/*
===bpu===
*/
extern const char *g_hbm;
extern const char *g_model_name;
extern int32_t g_bpu_id;
extern uint32_t g_core_mask;
extern int32_t g_hbm_type;
extern int32_t hb_player_enable;
extern int32_t bpu_func_test;
extern int32_t need_bpu_codec;
extern int32_t pym_enable_layer;
extern int need_codec;
extern int bpu_loop;
extern const char *const buf_name[HB_VIO_DATA_TYPE_MAX];

int64_t vio_test_utils_get_cost_time_ms(const struct timeval *start, const struct timeval *end);

void vio_test_utils_log_warpper(vio_test_log_level_e level, const char *format, ...);

int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1);

int dumpToFile(char *filename, char *srcBuf, unsigned int size);

int PymDumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1, int width,
			int height, int stride);

int read_yuv420_file(const char *filename, char *addr0, char *addr1, uint32_t y_size);

int gdc_cfg_bin_gen(const char *layout_file, char *config_file, uint64_t *config_size);

int vio_cam_start(int vio_pipe_mask, int cam_port_mask, uint cam_index, char *vio_cfg, char *cam_cfg, int need_codec);

int vio_cam_stop(int vio_pipe_mask, int cam_port_mask, uint cam_index, int need_codec);

int vio_pipe_start(int vio_pipe_mask, int cam_port_mask, uint cam_index, char *vio_cfg, char *cam_cfg);

int vio_pipe_stop(int vio_pipe_mask, int cam_port_mask, uint cam_index);

int get_data(int pipeline_id, int data_type, int vio_mode, int get_data_loops, int need_dump,
	     int open_get_ae_awb_stat_2a);

/*bpu*/
int get_data_to_bpu(work_info_t *info);

/*bpu*/
int time_cost_ms(struct timeval *start, struct timeval *end);

char *read_file_to_buf(const char *file_name);

void *pym_data_worker(void *arg);

void *fb_raw_worker(void *arg);

void *fb_yuv_worker(void *arg);

void *isp_data_worker(void *arg);

void *fb_gdc_adv_user_worker(void *arg);

int startIDU();

int display_frame_yuv(char *addr0_y, char *addr0_c, uint32_t addr0_y_size, uint32_t addr0_c_size);

void dump_pym_v2(int pipeline_id, pym_buffer_v2_t pym_buf, int k, int pid);

void dump_pym_common(int pipeline_id, pym_buffer_common_t pym_buf, int k, int pid);

void dump_yuv(int pipeline_id, hb_vio_buffer_t yuv_buf, int data_type, int k, int pid);

void dump_yuv_nv16(int pipeline_id, hb_vio_buffer_t yuv_buf, int data_type, int k, int pid);

void parse_arr_args(char *optarg, int *ret);

int32_t test_vcs_set_sched_policy(int32_t priority);

void print_img_info(uint32_t pipe_id, VIO_INFO_TYPE_E info_type);

int get_pym_expected_buf_num(char *vio_cfg);

int cam_diag_inject_start(void);

void cam_diag_inject_stop(void);

/*
func: print pipe's time info, include timestamp, tv, and each process cost
pipeline_id: pipe id
data_type: get data type
buf: frameinfo
frame_start: each frame start time
process_start: each process start time
*/
void print_debug_info(int pid, int pipeline_id, VIO_DATA_TYPE_E data_type, void *buf, struct timeval *frame_start);

/*
func: print pipe's fps info, include system time diff between 2 frames, and each second get frames
pipeline_id: pipe id
time_last: the system time when got last frame, using to compute time diff between 2 frames
time_start_fps: each second start to statics frames
fps_cnt: each second get frames number
*/
void print_fps_info(int pid, int pipeline_id, VIO_DATA_TYPE_E data_type, struct timeval *time_last,
		    struct timeval *time_start_fps, int *fps_cnt);

void print_fps_info(int pid, int pipeline_id, VIO_DATA_TYPE_E data_type, struct timeval *time_last,
		    struct timeval *time_start_fps, int *fps_cnt);
void vcs_print_sns_info(cam_parameter_t *sp);

#ifdef __cplusplus
}
#endif
#endif
