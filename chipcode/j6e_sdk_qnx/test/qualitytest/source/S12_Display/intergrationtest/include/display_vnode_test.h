#ifndef DISPLAY_TEST
#define DISPLAY_TEST
#include "linux/types.h"
#include <cstdint>
#include <stdint.h>
#include <string>
#include <sys/types.h>
#include "pthread.h"

#include "hbn_vpf_interface.h"
#ifdef __cplusplus
extern "C" {
#endif

extern uint32_t loop;
extern const char* vnode_cfg;
extern char* pattern;
extern uint32_t time_ms;
extern uint32_t idu_idx;
extern uint32_t need_dump;
extern uint32_t check_md5;
extern uint32_t loop_back;
extern uint32_t pipe_mask;

typedef struct disp_test_params_s {
	uint32_t idu_id;
	uint32_t run_time;
	uint32_t loop_cnt;
	uint32_t loop_flow_id;
	hbn_vnode_handle_t vin_fd;
	hbn_vflow_handle_t loop_vflow_fd;
	pthread_t loop_thread_id;
	uint32_t flow_end;
	uint32_t flow_ready;
	char golden[200];
	char pattern[200];
	uint32_t set_pattern;
	char vnode_cfg[400];
	pthread_t thread_id;
	uint32_t check_md5;
	uint32_t check_crc;
	char md5[33];
	char crc0[5];
	char crc1[5];
	uint32_t golden_crc[2];
	uint32_t dump;
	std::string extra_str;
	int32_t ret;
} disp_test_params_t;

typedef struct disp_camera_param_s {
	char camera_cfg[400];
	char vpm_cfg[400];
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX];
	pthread_t camera_start_thread_id;
	disp_test_params_t *param[2];
	int32_t ret;
} disp_camera_param_t;

extern disp_camera_param_t *camera_param;

void check_display_test_params(disp_test_params_t *param);

#ifdef __cplusplus
}
#endif

#endif