#ifndef __TUNING_TOOL_H__
#define __TUNING_TOOL_H__

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <getopt.h>
#include <dirent.h>
#include <sys/stat.h>
#include <pthread.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/mman.h>
#include <time.h>
#include <stdarg.h>

#include "hb_vio_interface.h"
#include "hb_mem_mgr.h"
#include "hb_api_isp.h"
#include "hbn_vpf_interface.h"
#include "hbn_api_isp.h"
#include "isp_vnode.h"
#include "hbn_vpf_interface.h"
#include "hb_camera_interface.h"
#include "pr_comp.h"
#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
#endif

#define MAX_FILES (65535u)
#define MAX_PATH (512u)
#define MAX_DUMP_CNT (5u)
#define tuning_pr_fmt(fmt) "[Tuning]:[%s][%d]" fmt "\n", __func__, __LINE__
#define tuning_log(fmt, ...) tuning_utils_log_warpper(tuning_pr_fmt(fmt), ##__VA_ARGS__)
#define RAW (0u)
#define YUV (1u)
#define RGB (2u)
#define YUV_RAW (3u)

typedef struct vpm_param_s {
	char *vpm_file; // for vpm cfg file
	char *img_path;
	int pipe_id;
} vpm_param_t;

typedef struct vin_param_s {
	char *vin_file; // for vin cfg file
	uint32_t index;
	uint32_t port;
	uint32_t bypass_en;
} vin_param_t;

typedef struct tuning_data_s {
	uint32_t ae_head;
	uint32_t ae_info[9];
	uint32_t awb_head;
	uint32_t awb_info[3];
} tuning_data_t;

typedef struct isp_param_s {
	char *hp_file; // for hobot_player cfg file
	char *input_dirpath;
	char *output_dirpath;
	uint32_t fb_loop_cnt;
	uint32_t dump_cnt;
	uint32_t dump_index;
	uint64_t run_time;
	uint32_t en_get_ctx;
	uint32_t en_set_ctx;
	uint32_t en_get_aeinfo;
	uint32_t en_set_aeinfo;
	uint32_t en_hbplayer;
	uint32_t en_ynr;
	uint32_t en_ynr_debug;
	uint32_t raw_num;
	uint32_t ctx_num;
	uint32_t raw_format;
	uint32_t width;
	uint32_t height;
	uint32_t type; // raw/rgb/yuv/yuv_raw
	VIO_DATA_TYPE_E data_type;
	isp_context_t isp_ctx[MAX_DUMP_CNT];
	hb_vio_buffer_t isp_buf[MAX_DUMP_CNT];
	tuning_data_t tuning_data[MAX_DUMP_CNT];
	hbn_vnode_handle_t vnode_fd;
} isp_param_t;

typedef struct pym_param_s {
	uint32_t dump_index;
	VIO_DATA_TYPE_E data_type;
	pym_buffer_v3_t pym_buf[MAX_DUMP_CNT];
} pym_param_t;

typedef struct codec_param_s {
	uint32_t quality_factor;
	uint32_t enable;
} codec_param_t;

typedef struct tool_param_s {
	uint32_t work_mode;
	uint32_t dual_sensor;
	vpm_param_t vpm_param;
	vin_param_t vin_param;
	isp_param_t isp_param;
	pym_param_t pym_param;
	codec_param_t codec_param;
} tool_param_t;

typedef enum ENUM_PYM_LAYER_TYPE {
	PYM_DS0_DATA, //6
	PYM_DS1_DATA,
	PYM_DS2_DATA,
	PYM_DS3_DATA,
	PYM_DS4_DATA,
	PYM_DS5_DATA, //11
	PYM_INVAILD_DATA
} PYM_LAYER_TYPE_E;

void  tuning_utils_log_warpper(const char *format, ...);
int32_t get_raw_files(const char *dir_path, char file_list[][MAX_PATH]);
int32_t get_ctx_files(const char *dir_path, char file_list[][MAX_PATH]);
int32_t time_cost_ms(struct timeval *start, struct timeval *end);
int32_t dumpToFileAppend(char *filename, char *srcBuf, unsigned int size);
int32_t dumpToFile(char *filename, char *srcBuf, unsigned int size);
int32_t dumpToFile2plane(char *filename, char *srcBuf1, char *srcBuf2, unsigned int size1, unsigned int size2);
int32_t tuning_isp_hbplayer_show(void *event, const hb_vio_buffer_t *normal_buf, void* tuning_data);
int32_t tuning_pym_hbplayer_show(void *event, const pym_buffer_v3_t *pym_buf, PYM_LAYER_TYPE_E enable_layer);
int32_t tuning_hbn_isp_hbplayer_show(void *event, uint32_t pipe_id, hbn_vnode_image_group_t* img_group, void* tuning_data);
int32_t tuning_hbn_ynr_hbplayer_show(void* event, uint32_t pipe_id, hbn_vnode_image_group_t* img_group);
#ifdef ENABLE_HBPLAYER
int32_t send_awb_stats_info(tool_event_t *ev, uint8_t pipe);
int32_t send_ae_stats_info(tool_event_t *ev, uint8_t pipe);

int32_t user_reg_ctrl_func(uint32_t pipeline, uint32_t plugin_id, uint32_t offset,
		uint32_t *data, uint32_t size, uint32_t direction, uint32_t type, void *arg);
int32_t user_hb_api_ctrl_func(uint32_t pipeline, uint32_t plugin_id, uint32_t direction,
		uint32_t cmd, uint32_t id, uint32_t *value, void *arg);
int32_t user_hb_calib_ctrl_func(uint32_t pipeline, uint32_t plugin_id, uint32_t direction, uint32_t type, uint32_t id,
		uint32_t width, uint32_t rows, uint32_t cols, void *data, uint32_t size, void *arg);
int32_t user_common_ctrl_func(cmd_header_new_t *message, void *ptr, uint32_t size, void *arg);
void send_meta_info(tool_event_t *ev, uint8_t pipe, void *metadata, uint64_t timestamps, uint32_t frame_id);
#endif

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
