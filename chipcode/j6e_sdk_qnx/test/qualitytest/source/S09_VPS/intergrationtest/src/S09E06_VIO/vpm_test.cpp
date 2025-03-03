#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <getopt.h>

#include "gtest/gtest.h"
#include "vpm_test.h"
#include "common_utils.h"
#define vio_test_pr_fmt(fmt) "[VIO TEST MAIN]:[%s][%d]" fmt, __func__, __LINE__

using namespace ::testing;

const char *const buf_name[HB_VIO_DATA_TYPE_MAX] = {
	"ipu_ds0",	 "ipu_ds1",   "ipu_ds2",      "ipu_ds3",    "ipu_ds4",
	"ipu_us", //5
	"pym_feed_src",	 "pym",	      "sif_feed_src", "sif_raw",
	"sif_yuv", //10
	"isp_yuv",	 "gdc",	      "gdc1",	      "iar_wb",
	"gdc_feed_src", //15
	"gdc1_feed_src", "pym_layer", "Md",	      "isp_raw",    "pym_commmon",
	"pym_v2", //21
	"pym_v3", //22
	"cim_raw",	 "cim_yuv",   "cim_roi",      "embed_data", "embed_info"
};

const char *const buf_format[MEM_PIX_FMT_TOTAL] = {
	"MEM_PIX_FMT_RGB565",  "MEM_PIX_FMT_RGB24",   "MEM_PIX_FMT_BGR24",   "MEM_PIX_FMT_ARGB",
	"MEM_PIX_FMT_RGBA",    "MEM_PIX_FMT_ABGR",    "MEM_PIX_FMT_BGRA",    "MEM_PIX_FMT_YUV420P",
	"MEM_PIX_FMT_NV12",    "MEM_PIX_FMT_NV21",    "MEM_PIX_FMT_YUV422P", "MEM_PIX_FMT_NV16",
	"MEM_PIX_FMT_NV61",    "MEM_PIX_FMT_YUYV422", "MEM_PIX_FMT_YVYU422", "MEM_PIX_FMT_UYVY422",
	"MEM_PIX_FMT_VYUY422", "MEM_PIX_FMT_YUV444",  "MEM_PIX_FMT_YUV444P", "MEM_PIX_FMT_NV24",
	"MEM_PIX_FMT_NV42",    "MEM_PIX_FMT_YUV440P", "MEM_PIX_FMT_YUV400",  "MEM_PIX_FMT_RAW8",
	"MEM_PIX_FMT_RAW10",   "MEM_PIX_FMT_RAW12",   "MEM_PIX_FMT_RAW14",   "MEM_PIX_FMT_RAW16",
	"MEM_PIX_FMT_RAW20",   "MEM_PIX_FMT_RAW24"

};

const char *vio_cfg_file;
const char *cam_cfg_file;
const char *iar_cfg_file;
const char *gdc_cfg;
const char *gdc_fb_pic;
const char *raw_dir;
const char *pym_fb_pic;
const char *isp_fb_pic;
const char *cim_fb_pic;
const char *isp_cfg_file;
const char *stitch_cfg;
const char *video_file;
const char *md5_str;
const char *bpu_hbm_file;

uint32_t pipe_mask = 0;
uint32_t timeout_period = 0;
uint32_t codec_enable_mask = 0;
uint32_t bpu_enable_mask = 0;
uint32_t use_gpu = 0;
int32_t pipe_id = 0;
int32_t data_type = -1;
int32_t loop;
int32_t run_time;
int32_t cam_index = 0;
//int32_t port_index = 0;
int32_t need_dump;
int32_t need_pym_fb;
int32_t need_cim_fb;
int32_t need_pause = 0;
uint32_t sleep_time = 0;
uint32_t stop_get_data = 0;
int32_t need_gdc_process = -1; //-1 disable, rotate 0,90,180,270
int32_t need_pym_process;
int32_t condition_time;
int32_t need_callback;
int32_t need_bypass;
int32_t hbm_type;
int32_t vin_dynamic;
int32_t iar_display = -1;
int32_t pym_show_layer = -1;
int32_t isp_show = 0;
int32_t hbplayer_show = 0;
int32_t frame_info_check_enable = 1;
uint32_t isp_cfg_index = 0;
uint32_t isp_static_param = 0; // enable static set
uint32_t isp_dynamic_param = 0; // enable dynamic set
uint32_t isp_freeze_firmware = 0;
uint32_t isp_get_context = 0;
int32_t need_isp_fb = 0;
uint32_t md5_check = 0;
uint32_t cam_start_stop;
uint32_t vio_start_stop;
uint32_t soc_version = 0;
int32_t cam_diag_inj = 0;

int32_t measure_fps_start[HB_VIO_PIPELINE_MAX];

#define MAX_PIPE 24

int get_pym_data_pipe_mask = 0;
int fb_raw_pipe_mask = 0;
int fb_pym_pipe_mask = 0;
int fb_gdc_pipe_mask = 0;
int gdc_pipe_mask = 0;
int gdc_api_test = 0; //0:hb_vio_run_gdc; 1:hb_vio_run_gdc_opt; 2:hb_vio_run_gdc_adv; 3:hb_vio_run_gdc_adv_user
int get_data_api = 0; //0:hb_vio_get_data; 1:hb_vio_get_data_conditional
int cam_start_all = 0; //0:hb_cam_start/hb_cam_stop; 1:hb_cam_start_all/hb_cam_stop_all
int need_start_vio = 1; //0:not start vio for cim test only; 1:start vio for vps test

int gdc_rotate[MAX_PIPE] = { -1 };
int is_gdc_opt[MAX_PIPE] = { 0 }; //0: not opt gdc_id; 1: opt gdc_id
int pipe_width[MAX_PIPE] = { 0 }; //width used by gdc init
int set_fps_ctrl_in[MAX_PIPE] = { 0 };
int set_fps_ctrl_out[MAX_PIPE] = { 0 };
int set_fps_ctrl_num[MAX_PIPE] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
uint32_t first_frame_id[MAX_PIPE] = { 0 };
int get_data_loops = 1000;
int api_process_loops = 1;
int camera_start_stop_loops = 1;
char *idu_cfg_file = { 0 }; //idu 配置文件

int vio_mode_mask = 0; //0:ddr-pym, 1:otf-pym
int cimdma_ddr_pym_mask = 0; // cim_dma yuv data feedback to pym, 1:fb pym, 0: pym junction mode

int data_type_mask = 0;
int cond_time = 100;
int isp_yuv_type = 0; //0: yuv420sp: nv12; 1:yuv422: nv16
int print_log = 0; //1: do not print debug log, 0: print debug log
int fail_cnt[MAX_PIPE] = { 0 }; //get data failed count
int need_codec = 0; //1:enencodec 0:not encodec
int need_encode_time = 0; //1:enencodec 0:not encodec
int open_get_ae_awb_stat_2a = 0; //不等于0:open 0:close
int frame_id_check_mode =
	0; //0:check frame id, 1:check frame id and stop process once detect frame loss, 2:don't check frame id
int get_frame_num =
	0; //0:get frame and free at once  >0: the number of get frames consecutively, currently only use to test pym ping-pong buffer
int expected_buf_num[MAX_PIPE] = {
	0
}; //only use to test pym ping-pong buffer, call get_pym_expected_buf_num() to set this value
int need_print_sns = 0; //0:no print sns info; 1: print
int get_sns_info_type = 0; //0:从 sensor中读取；1:从eeprom中读取;2:从sensor&eeprom中读取
int get_retry_num = 10; //get data失败后的重试次数
int modify_paddr = 0; //0:不修改; 1:修改为范围内; 2:修改为小于范围; 3:修改为大于范围
int random_core_dump = -1;
int get_param = 0; // get param test, 0: dont get param, 1: get param after vio start
int cam_vio_init = 0; // 1: cam init -> vio init ; 0: vio init -> cam init
int enable_diag_inject = 0; // 1: enable diag injection, 0: disable diag injection
int recov_pipe_mask = 0;
int wait_time = 0; // wait time before get data, use to test get data conditional
uint8_t check_first2byte = 0; // print first 2 bytes of image data
uint8_t image_ssim = 0;
uint8_t gdc_adv_user_test = 0;
int pym_layer_to_gdc[MAX_PIPE] = { 0 };
int gdc_pipe_id = -1;
int gdc_input_width[MAX_PIPE] = { 0 }; //only support affine mode
int gdc_input_height[MAX_PIPE] = { 0 }; //only support affine mode
uint32_t vio_service_get_2a = 0;
uint32_t check_2a = 0;
int gdc_output_width[MAX_PIPE] = { 0 };
int gdc_output_height[MAX_PIPE] = { 0 };

/* bpu */
const char *g_hbm;
const char *g_model_name;
int32_t g_bpu_id;
uint32_t g_core_mask;
int32_t g_hbm_type = -1;
int32_t hb_player_enable = 0;
int32_t bpu_func_test;
int32_t need_bpu_codec;
int32_t pym_enable_layer;
int bpu_pipe_mask = 0;
int codec_pipe_mask = 0;
int bpu_loop = 0;

using namespace std;

const char *cim_isp0_otf_pym0 = "cim_isp0_otf_pym0.json";
const char *cim_isp0_otf_pym1 = "cim_isp0_otf_pym1.json"; // invalid cfg
const char *cim_isp1_otf_pym0 = "cim_isp1_otf_pym0.json"; // invalid cfg
const char *cim_isp1_otf_pym1 = "cim_isp1_otf_pym1.json";
const char *cim_isp0_ddr_pym0 = "cim_isp0_ddr_pym0.json";
const char *cim_isp0_ddr_pym0_1 = "cim_isp0_ddr_pym0_1.json";
const char *cim_isp0_ddr_pym1 = "cim_isp0_ddr_pym1.json";
const char *cim_isp0_ddr_pym1_1 = "cim_isp0_ddr_pym1_1.json";
const char *cim_isp0_ddr_pym2 = "cim_isp0_ddr_pym2.json";
const char *cim_isp0_ddr_pym2_1 = "cim_isp0_ddr_pym2_1.json";
const char *cim_isp1_ddr_pym0 = "cim_isp1_ddr_pym0.json";
const char *cim_isp1_ddr_pym0_1 = "cim_isp1_ddr_pym0_1.json";
const char *cim_isp1_ddr_pym1 = "cim_isp1_ddr_pym1.json";
const char *cim_isp1_ddr_pym1_1 = "cim_isp1_ddr_pym1_1.json";
const char *cim_isp1_ddr_pym2 = "cim_isp1_ddr_pym2.json";
const char *cim_isp1_ddr_pym2_1 = "cim_isp1_ddr_pym2_1.json";
const char *gdc_ddr_cim = "gdc_ddr_cim.json";
const char *gdc_ddr_cimdma = "gdc_ddr_cimdma.json";

const char *cimdma_isp0_otf_pym0 = "cimdma_isp0_otf_pym0.json";
const char *cimdma_isp0_otf_pym1 = "cimdma_isp0_otf_pym1.json"; // invalid cfg
const char *cimdma_isp1_otf_pym0 = "cimdma_isp1_otf_pym0.json"; // invalid cfg
const char *cimdma_isp1_otf_pym1 = "cimdma_isp1_otf_pym1.json";

const char *cimdma_isp0_ddr_pym1 = "cimdma_isp0_ddr_pym1.json";
const char *cimdma_isp0_ddr_pym2 = "cimdma_isp0_ddr_pym2.json";
const char *cimdma_isp1_ddr_pym0 = "cimdma_isp1_ddr_pym0.json";
const char *cimdma_isp1_ddr_pym1 = "cimdma_isp1_ddr_pym1.json";
const char *cimdma_isp1_ddr_pym2 = "cimdma_isp1_ddr_pym2.json";

const char *cim_pym0 = "";
const char *cim_pym1 = "";
const char *cimdma_pym0 = "";
const char *cimdma_pym1 = "";
const char *cimdma_pym2 = "";

const char *fb_8m_yuv = "fb_2160p_0.yuv";
const char *fb_2m_yuv = "fb_1080p_0.yuv";
const char *fb_1m_yuv = "fb_720p_0.yuv";

// test vio cfg
const char *pym0_fb_8m_cfg = "1_pipe_ddr_pym0_2160p.json";
const char *pym1_fb_8m_cfg = "1_pipe_ddr_pym1_2160p.json";
const char *pym2_fb_8m_cfg = "1_pipe_ddr_pym2_2160p.json";
const char *pym0_fb_2m_cfg = "1_pipe_ddr_pym0_1080p.json";
const char *pym1_fb_2m_cfg = "1_pipe_ddr_pym1_1080p.json";
const char *pym2_fb_2m_cfg = "1_pipe_ddr_pym2_1080p.json";

const char *pym0_fb_1m_cfg = "1_pipe_ddr_pym0_720p.json";
const char *pym1_fb_1m_cfg = "1_pipe_ddr_pym1_720p.json";
const char *pym2_fb_1m_cfg = "1_pipe_ddr_pym2_720p.json";

//test gdc cfg
const char *gdc_affine_720_0 = "";
const char *gdc_affine_720_90 = "";
const char *gdc_affine_720_180 = "";
const char *gdc_affine_720_270 = "";
const char *gdc_affine_1080_0 = "1080p_0_affine.json";
const char *gdc_affine_1080_90 = "1080p_90_affine.json";
const char *gdc_affine_1080_180 = "1080p_180_affine.json";
const char *gdc_affine_1080_270 = "1080p_270_affine.json";
const char *gdc_affine_2160_0 = "";
const char *gdc_affine_2160_90 = "";
const char *gdc_affine_2160_180 = "";
const char *gdc_affine_2160_270 = "";

const char *gdc_custom_720_0 = "";
const char *gdc_custom_720_90 = "";
const char *gdc_custom_720_180 = "";
const char *gdc_custom_720_270 = "";
const char *gdc_custom_1080_0 = "";
const char *gdc_custom_1080_90 = "";
const char *gdc_custom_1080_180 = "";
const char *gdc_custom_1080_270 = "";
const char *gdc_custom_2160_0 = "";
const char *gdc_custom_2160_90 = "";
const char *gdc_custom_2160_180 = "";
const char *gdc_custom_2160_270 = "";

const char *vio_cfg_pipe_1 = "/app/testcase/S09_VPS/testsuite/cfg/vio_api/1_pipe_ddr_pym0_4096p.json";
const char *vio_cfg_pipe_1_wrong_format =
	"/app/testcase/S09_VPS/testsuite/cfg/vio_api/1_pipe_ddr_pym0_4096p_wrong_format.json";
const char *vio_cfg_pipes_24 =
	"/app/testcase/S09_VPS/testsuite/cfg/vio_api/24_pipe_ddr_pym0_1080p_16_pipe_gdc_8_pipe.json";
const char *vio_cfg_pipes_1_ddr_gdc_1080p = "/app/testcase/S09_VPS/testsuite/cfg/vio_api/1_pipe_ddr_gdc0_1080p.json";

const char *vio_cfg_pipes_1_ddr_gdc_1080p_pipe1 =
	"/app/testcase/S09_VPS/testsuite/cfg/vio_api/1_pipe_ddr_gdc0_1080p_pipe1.json";
const char *vio_cfg_pipes_1_ddr_isp_1080p = "/app/testcase/S09_VPS/testsuite/cfg/vio_api/1_pipe_ddr_isp0_1080p.json";
const char *vio_cfg_pipes_1_ddr_isp_1080p_raw_out =
	"/app/testcase/S09_VPS/testsuite/cfg/vio_api/vio_cfg_pipes_1_ddr_isp_1080p_raw_out.json";
const char *cimdma_isp0_ddr_pym0 = "/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_cim_ddr_isp0_ddr_pym0.json";
const char *cimdma_isp0_raw_out = "/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_cim_ddr_isp0_raw_out.json";
const char *cimdma_ddr_yuv_ddr_pym0 =
	"/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_tp_yuv_cim0_ddr_4k_vapi_pym.json";
const char *sensor_cimdma_ddr_isp_pym_vpm =
	"/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_4k/vpm_config.json";
const char *sensor_cimdma_ddr_isp_pym_hb_j6dev =
	"/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_4k/hb_j6dev.json";

const char *dummy_sensor_cimdma_ddr_isp_vpm =
	"/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_cim0_ddr_isp0_4k/vpm_config.json";
const char *dummy_sensor_cimdma_ddr_isp_hb_j6dev =
	"/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_cim0_ddr_isp0_4k/hb_j6dev.json";

const char *sen_x3c_cim0_ddr_isp0_pym0_mode1_480p_pause =
	"/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_x3c_cim0_ddr_isp0_pym0_mode1_480p_pause/vpm_config.json";
const char *sen_x3c_cim0_ddr_isp0_pym0_mode1_480p_pause_hb_j6dev =
	"/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V/1v_cfg/hb_j6dev.json";

const char *sensor_cimdma_ddr_isp_pym_hb_j6dev_wrong_fromat =
	"/app/testcase/S09_VPS/testsuite/cfg/vio_api/hbn_sen_cim_raw_isp0_pym0_wrong_format/hb_j6dev.json";

const char *gdc_cfg_file_0 = "/app/testcase/S09_VPS/testsuite/cfg/vio_api/1080p_0_affine.json";
const char *gdc_cfg_file_90 = "/app/testcase/S09_VPS/testsuite/cfg/vio_api/1080p_90_affine.json";
const char *gdc_cfg_file_180 = "/app/testcase/S09_VPS/testsuite/cfg/vio_api/1080p_180_affine.json";
const char *gdc_cfg_file_270 = "/app/testcase/S09_VPS/testsuite/cfg/vio_api/1080p_270_affine.json";
const char *vio_cfg_pipes_1_ddr_gdc_1080p_90 =
	"/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_gdc0_1080p_rotate_90/vpm_config.json";
const char *vio_cfg_pipes_1_ddr_gdc_1080p_pipe2 =
	"/app/testcase/S09_VPS/testsuite/cfg/vio_api/1_pipe_ddr_gdc0_1080p_pipe2.json";
const char *vio_cfg_ddr_gdc_1080p_adv_user =
	"/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_gdc0_1080p_adv_user/vpm_config.json";
const char *vio_cfg_ddr_gdc_1080p_adv_user_90 =
	"/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_gdc0_1080p_adv_user_90/vpm_config.json";

const char *vio_cfg_ddr_gdc_1080p_adv_service =
	"/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_pipe0_ddr_gdc0_1080p_adv_service/vpm_config.json";
const char *vio_cfg_ddr_gdc_1080p_adv_service_90 =
	"/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_pipe0_ddr_gdc0_1080p_90_adv_service/vpm_config.json";

const char *gdc_cfg_file;

uint32_t cam_index_isp1; // cam_index for isp1
uint32_t vio_pipe_mask;
uint32_t cam_port_mask;
uint32_t ddr_pym = 0;
uint32_t api_loop_times;
uint32_t sensor_type = 0; // 0:feedback, 1:1080P yuv, 2:1080P raw, 3:4k raw
uint32_t pym_type = 0; // 0:pym0, 1:pym1, 2:pym2
int get_loops = 50;
int loop_times = 100;
uint32_t is_cim_input = 1; // 0:cimdma_input; 1:cim_input
void *g_config_buffer = NULL;

param_t gdc_parm = {
	FMT_SEMIPLANAR_420, // format
	{ 1920, 1080 }, // in.w  in.h
	{ 1080, 1920 }, // out.w out.h
	0, // x_offset
	0, // y_offset
	1080, // diameter
	180, // fov
};

point_t point = { 0.0, 0.0 };
window_t wnds = {
	{ 0, 0, 720, 1280 }, // out_r
	AFFINE,
	{ 0, 0, 1920, 1080 }, // input_roi_r x,y,w,h
	0, // pan
	0, // tilt
	1.77777778, // zoom
	0, // strength
	0, // strengthY
	0, // angle
	0, // elevation
	0, // azimuth
	0, // keep_ratio
	0, // FOV_h
	0, // FOV_w
	0, // cylindricity_y
	0, // cylindricity_x
	"gen_gdc_test_cfg", // custom_file
	{ 0, 0, 0, 0, 0, 0, 0, &point }, // custom
	0.0, // trapezoid_left_angle
	1.1, // trapezoid_right_angle
};
uint32_t wnd_num = 1;
uint32_t gdc_id = 0;
int rotate = -1;

void print_usage(const char *prog)
{
	vio_gtest_dbg("Usage: %s \n", prog);
	puts("  -v --vio_config       vio config file path\n"
	     "  -c --camera cfg      camera cfg file\n"
	     "  -C --camera index      camera index\n"
	     "  -r --run_time         time measured in seconds the program runs\n"
	     "  -p --pipe_id          pipe type\n"
	     "  -M --pipe_mask        pipe mask\n"
	     "  -t --data_type        data type\n"
	     "  -l --loop             need while/loop\n"
	     "  -d --dump             dump img\n"
	     "  -F --feedback         pym feedback\n"
	     "  -z --pym_fb_pic       pym feedbakc img\n"
	     "  -G --gdc_process	gdc process\n"
	     "  -P --process          need pym process\n"
	     "  -T --condition_time   get condition time\n"
	     "  -n --raw_feedback     get raw file path\n"
	     "  -U --gdc_bin_cfg_path gdc cfg bin path\n"
	     "  -w --gdc_fb_pic       gdc fb pic\n"
	     "  -b --callback_enable  callback enable\n"
	     "  -H --hbm type 0 : detect\n"
	     "  -D --iar display -1 : off >= 0 : type\n"
	     "  -y --iar display cfg\n"
	     "  -e --pym hbplayer show: -1: off  > 0: layer\n"
	     "  -E --ISP hbplayer show: 1: off 0\n"
	     "  -S --hbplayer show: 1: off 0\n"
	     "  -k --frame id check on: 1, off 0\n"
	     "  -I --isp_cfg_file      isp_cfg.json \n"
	     "  -i --isp_cfg_index     isp_cfg config_x \n"
	     "  -A --isp_static_param  isp_static_param \n"
	     "  -a --isp_dynamic_param isp_dynamic_param \n"
	     "  -f --isp_raw_file_input isp_raw_file_input \n"
	     "  -m --md5_check         enable md5_check\n"
	     "  -j --codec_enable_mask         enable codec\n"
	     "  -o --bpu_enable_mask         enable bpu process\n"
	     "  -s --stitch_cfg         stitch_cfg file\n"
	     "  -V --video_file         video h265 file\n"
	     "  -Q --cim_fb_pic         cim feedback img\n"
	     "  -q --cim_feedback       cim feedback en\n)"
	     "  -Z --isp_set    1. isp freeze firmware; 2. set context; 3. get context\n"
	     "  -K --md5_str    the string of md5 value\n"
	     "  -g --gpu    use gpu flag\n"
	     "  -O --bpu_hbm    bpu hbm file path\n"
	     "  -R --cam_diag_inj	create cam diag inject thread\n"
	     "  -J --sleep time after getdata\n");
	exit(1);
}

void parse_opts(int argc, char *argv[])
{
	while (1) {
		//Y left
		static const char short_options[] =
			"v:c:C:r:p:M:t:l:d:F:z:G:P:T:n:U:w:b:H:h:D:y:e:E:S:k:I:i:A:a:f:m:x:X:j:o:s:V:Q:q:u:Z:B:K:g:L:O:J:W:R:";
		static const struct option long_options[] = {
			{ "vio_config", 1, 0, 'v' },
			{ "camera_cfg", 1, 0, 'c' },
			{ "camera_index", 1, 0, 'C' },
			{ "run_time", 1, 0, 'r' },
			{ "pipe_num", 1, 0, 'p' },
			{ "pipe_mask", 1, 0, 'M' },
			{ "data_type", 1, 0, 't' },
			{ "loop", 1, 0, 'l' },
			{ "dump", 1, 0, 'd' },
			{ "feedback", 1, 0, 'F' },
			{ "pym_fb_pic", 1, 0, 'z' },
			{ "gdc_process", 1, 0, 'G' },
			{ "process", 1, 0, 'P' },
			{ "condition_time", 1, 0, 'T' },
			{ "raw_feedback", 1, 0, 'n' },
			{ "gdc_bin_cfg", 1, 0, 'U' },
			{ "gdc_fb_pic", 1, 0, 'w' },
			{ "callback_enable", 1, 0, 'b' },
			{ "hbm_type", 1, 0, 'H' },
			{ "vin_dynamic", 1, 0, 'h' },
			{ "iar display", 1, 0, 'D' },
			{ "iar cfg file", 1, 0, 'y' },
			{ "pym layer", 1, 0, 'e' },
			{ "isp show", 1, 0, 'E' },
			{ "hbplayer show", 1, 0, 'S' },
			{ "frame info check", 1, 0, 'k' },
			{ "isp_cfg_file", 1, NULL, 'I' },
			{ "isp_cfg_index", 1, NULL, 'i' },
			{ "isp_static_param", 1, NULL, 'A' },
			{ "isp_dynamic_param", 1, NULL, 'a' },
			{ "isp_src_file", 1, NULL, 'f' },
			{ "md5_check", 1, 0, 'm' },
			{ "cam_start_stop", 1, 0, 'x' },
			{ "vio_start_stop", 1, 0, 'X' },
			{ "codec_enable_mask", 1, 0, 'j' },
			{ "bpu_enable_mask", 1, 0, 'o' },
			{ "stitch_cfg", 1, 0, 's' },
			{ "video_file", 1, 0, 'V' },
			{ "cim_fb_pic", 1, 0, 'Q' },
			{ "need_cim_fb", 1, 0, 'q' },
			{ "need_pause", 1, 0, 'u' },
			{ "md5_str", 1, NULL, 'K' },
			{ NULL, 0, 0, 0 },
			{ "vio_config", 1, 0, 'v' },
			{ "camera_cfg", 1, 0, 'c' },
			{ "camera_index", 1, 0, 'C' },
			{ "run_time", 1, 0, 'r' },
			{ "pipe_num", 1, 0, 'p' },
			{ "pipe_mask", 1, 0, 'M' },
			{ "data_type", 1, 0, 't' },
			{ "loop", 1, 0, 'l' },
			{ "dump", 1, 0, 'd' },
			{ "feedback", 1, 0, 'F' },
			{ "pym_fb_pic", 1, 0, 'z' },
			{ "gdc_process", 1, 0, 'G' },
			{ "process", 1, 0, 'P' },
			{ "condition_time", 1, 0, 'T' },
			{ "raw_feedback", 1, 0, 'n' },
			{ "gdc_bin_cfg", 1, 0, 'U' },
			{ "gdc_fb_pic", 1, 0, 'w' },
			{ "callback_enable", 1, 0, 'b' },
			{ "hbm_type", 1, 0, 'H' },
			{ "iar display", 1, 0, 'D' },
			{ "iar cfg file", 1, 0, 'y' },
			{ "pym layer", 1, 0, 'e' },
			{ "isp show", 1, 0, 'E' },
			{ "hbplayer show", 1, 0, 'S' },
			{ "frame info check", 1, 0, 'k' },
			{ "isp_cfg_file", 1, NULL, 'I' },
			{ "isp_cfg_index", 1, NULL, 'i' },
			{ "isp_static_param", 1, NULL, 'A' },
			{ "isp_dynamic_param", 1, NULL, 'a' },
			{ "isp_src_file", 1, NULL, 'f' },
			{ "md5_check", 1, 0, 'm' },
			{ "cam_start_stop", 1, 0, 'x' },
			{ "vio_start_stop", 1, 0, 'X' },
			{ "codec_enable_mask", 1, 0, 'j' },
			{ "bpu_enable_mask", 1, 0, 'o' },
			{ "stitch_cfg", 1, 0, 's' },
			{ "video_file", 1, 0, 'V' },
			{ "isp_set", 1, 0, 'Z' },
			{ "need_isp_fb", 1, 0, 'B' },
			{ "use_gpu", 1, 0, 'g' },
			{ "timeout_period", 1, 0, 'L' },
			{ "bpu_hbm_file", 1, NULL, 'O' },
			{ "sleep_time", 1, NULL, 'J' },
			{ "stop get data if get error", 1, NULL, 'W' },
			{"cam_diag_inj", 1, 0, 'R'},
			{ NULL, 0, 0, 0 },
		};

		int cmd_ret;

		cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);
		if (cmd_ret == -1)
			break;

		switch (cmd_ret) {
		case 'v':
			vio_cfg_file = optarg;
			printf("vio_cfg_file = %s\n", vio_cfg_file);
			break;
		case 'c':
			cam_cfg_file = optarg;
			printf("cam_cfg_file = %s\n", cam_cfg_file);
			break;
		case 'C':
			cam_index = atoi(optarg);
			vio_gtest_info("cam_index = %d\n", cam_index);
			break;
		case 'r':
			run_time = atoi(optarg);
			vio_gtest_info("run_time = %d\n", run_time);
			break;
		case 'p':
			pipe_id = atoi(optarg);
			vio_gtest_info("pipe_num = %d\n", pipe_id);
			break;
		case 'M':
			pipe_mask = strtol(optarg, NULL, 0);
			vio_pipe_mask = pipe_mask;
			vio_gtest_info("pipe_mask = %d(0x%x)\n", pipe_mask, pipe_mask);
			break;
		case 't':
			data_type = atoi(optarg);
			vio_gtest_info("data_type = %d\n", data_type);
			break;
		case 'l':
			loop = atoi(optarg);
			get_loops = loop;
			loop_times = loop;
			vio_gtest_info("loop = %d\n", loop);
			break;
		case 'd':
			need_dump = atoi(optarg);
			vio_gtest_info("need_dump = %d\n", need_dump);
			break;
		case 'F':
			need_pym_fb = atoi(optarg);
			vio_gtest_info("need_pym_feedback = %d\n", need_pym_fb);
			break;
		case 'z':
			pym_fb_pic = optarg;
			vio_gtest_info("pym_feedback_pic = %s\n", pym_fb_pic);
			break;
		case 'P':
			need_pym_process = atoi(optarg);
			vio_gtest_info("need_pym_process = %d\n", need_pym_process);
			break;
		case 'G':
			need_gdc_process = atoi(optarg);
			vio_gtest_info("need_gdc_process = %d\n", need_gdc_process);
			break;
		case 'T':
			condition_time = atoi(optarg);
			vio_gtest_info("condition_time = %d\n", condition_time);
			break;
		case 'n':
			raw_dir = optarg;
			vio_gtest_info("raw_dir = %s\n", raw_dir);
			break;
		case 'b':
			need_callback = atoi(optarg);
			vio_gtest_info("need_callback = %d\n", need_callback);
			break;
		case 'U':
			gdc_cfg = optarg;
			vio_gtest_info("gdc_cfg = %s\n", gdc_cfg);
			break;
		case 'w':
			gdc_fb_pic = optarg;
			vio_gtest_info("gdc_fb_pic = %s\n", gdc_fb_pic);
			break;
		case 'H':
			hbm_type = atoi(optarg);
			vio_gtest_info("hbm_type = %d\n", hbm_type);
			break;
		case 'h':
			vin_dynamic = atoi(optarg);
			vio_gtest_info("vin_dynamic = %d\n", vin_dynamic);
			break;
		case 'D':
			iar_display = strtol(optarg, NULL, 0);
			vio_gtest_info("iar_display = %d(0x%x)\n", iar_display, iar_display);
			break;
		case 'y':
			iar_cfg_file = optarg;
			vio_gtest_info("iar_cfg_file = %s\n", iar_cfg_file);
			break;
		case 'e':
			pym_show_layer = atoi(optarg);
			vio_gtest_info("pym_show_layer = %d\n", pym_show_layer);
			break;
		case 'E':
			isp_show = atoi(optarg);
			vio_gtest_info("isp_show = %d\n", isp_show);
			break;
		case 'S':
			hbplayer_show = atoi(optarg);
			vio_gtest_info("hbplayer = %d\n", hbplayer_show);
			break;
		case 'k':
			frame_info_check_enable = atoi(optarg);
			vio_gtest_info("frame_info_check_enable = %d\n", frame_info_check_enable);
			break;
		case 'I':
			isp_cfg_file = optarg;
			vio_gtest_info("isp_cfg_file = %s\n", isp_cfg_file);
			break;
		case 'i':
			isp_cfg_index = atoi(optarg);
			vio_gtest_info("isp_cfg_index = %d\n", isp_cfg_index);
			break;
		case 'A':
			isp_static_param = atoi(optarg);
			vio_gtest_info("isp_static_param = %d\n", isp_static_param);
			break;
		case 'a':
			isp_dynamic_param = atoi(optarg);
			vio_gtest_info("isp_dynamic_param = %d\n", isp_dynamic_param);
			break;
		case 'm':
			md5_check = atoi(optarg);
			vio_gtest_info("md5_check = %d\n", md5_check);
			break;
		case 'x':
			cam_start_stop = atoi(optarg);
			vio_gtest_info("cam_start_stop = %d\n", cam_start_stop);
			break;
		case 'X':
			vio_start_stop = atoi(optarg);
			vio_gtest_info("vio_start_stop = %d\n", vio_start_stop);
			break;
		case 'j':
			codec_enable_mask = atoi(optarg);
			vio_gtest_info("codec_enable_mask = %d\n", codec_enable_mask);
			break;
		case 'o':
			bpu_enable_mask = atoi(optarg);
			vio_gtest_info("bpu_enable_mask = %d\n", bpu_enable_mask);
			break;
		case 's':
			stitch_cfg = optarg;
			vio_gtest_info("stitch_cfg = %s\n", stitch_cfg);
			break;
		case 'V':
			video_file = optarg;
			printf("video_file:%s\n", video_file);
			vio_gtest_info("video_file = %s\n", video_file);
			break;
		case 'f':
			isp_fb_pic = optarg;
			printf("isp_fb_pic:%s\n", isp_fb_pic);
			vio_gtest_info("isp_fb_pic = %s\n", isp_fb_pic);
			break;
		case 'Q':
			cim_fb_pic = optarg;
			printf("cim_fb_pic:%s\n", cim_fb_pic);
			break;
		case 'q':
			need_cim_fb = atoi(optarg);
			printf("need_cim_fb = %d\n", need_cim_fb);
			break;
		case 'u':
			need_pause = atoi(optarg);
			printf("need_pause = %d\n", need_pause);
			break;
		case 'Z':
			switch(atoi(optarg)) {
				case 1:
					isp_freeze_firmware = 1;
					break;
				case 2:
					isp_get_context = 1;
					break;
				default:
					break;
			}
			printf("isp_set:%d\n", atoi(optarg));
			break;
		case 'B':
			need_isp_fb = atoi(optarg);
			printf("need_isp_fb:%d\n", need_isp_fb);
			break;
		case 'K':
			md5_str = optarg;
			printf("md5_str = %s\n", md5_str);
			break;
		case 'g':
			use_gpu = atoi(optarg);
			printf("need_pause = %d\n", use_gpu);
			break;
		case 'L':
			timeout_period = atoi(optarg);
			printf("timeout_period = %d\n", timeout_period);
			break;
		case 'O':
			bpu_hbm_file = optarg;
			vio_gtest_info("bpu_hbm_file = %s\n", bpu_hbm_file);
			break;
		case 'J':
			sleep_time = atoi(optarg);
			printf("sleep_time = %d\n", sleep_time);
			break;
		case 'W':
			stop_get_data = atoi(optarg);
			printf("stop get data if error flag = %d\n", stop_get_data);
			break;
		case 'R':
			cam_diag_inj = atoi(optarg);
			printf("cam_diag_inj:%d\n", cam_diag_inj);
			vio_gtest_info("cam_diag_inj = %d\n", cam_diag_inj);
			break;
		default:
			print_usage(argv[0]);
			break;
		}
	}
}

int main(int argc, char **argv)
{
	int sret;
	testing::InitGoogleTest(&argc, argv);

	parse_opts(argc, argv);
	soc_version = soc_ver_check();

	if (argc < 2) {
		print_usage(argv[0]);
		vio_gtest_info("Goodbye J5 Test.\n");
		exit(1);
	}

	sret = RUN_ALL_TESTS();

	vio_gtest_info("Vio GTest sret = %d\n", sret);

	return sret;
}
