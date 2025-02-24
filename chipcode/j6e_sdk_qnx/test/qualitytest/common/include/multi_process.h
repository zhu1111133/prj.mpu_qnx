#ifndef __MULTI_PROCESS_H__
#define __MULTI_PROCESS_H__

#ifdef MULTI_PROCESS
#include <pthread.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <stdint.h>
#include <stdlib.h>

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "hbn_vpf_interface.h"
#include "hb_vpm_common.h"
#include "hb_api_isp.h"

#include <hb_bpu.h>
#include <hb_bpu_mem.h>
#include "hb_mem_mgr.h"
#include "hbmem.h"

#include "bpu_os_dnn.h"
#include "bpu_os_src.h"
#include "bpu_os_libbpu.h"
#include "common_log.h"
#include "vio_log.h"
#include "buf_queue.h"
#include "vps_test.h"
#include "video_codec.h"

#define THREAD_POOL_SIZE 5

typedef struct task_node_s {
	queue_head    node;
	trans_state_e state;
	uint32_t      node_id;
	void *(*func)(void *);
	void *arg;
} task_node_t;

typedef struct thread_pool {
	uint32_t	pipeline;
	uint32_t	node_num;
	uint32_t	task_end;
	int32_t		busy_task;
	int32_t		first_work;
	uint32_t	queued_count[MAX_STATE];
	task_node_t    *task_nodes;
	pthread_t	threads[THREAD_POOL_SIZE];
	queue_head	buf_queue[MAX_STATE];
	pthread_mutex_t lock;
	pthread_cond_t	cond;
	pthread_mutex_t process_lock;
	pthread_cond_t	process_cond;
} thread_pool;

typedef struct idu_test_ctx_s {
	uint32_t idu_id;
	char	*addr_y;
	char	*addr_c;
	uint32_t data_size;
	uint32_t data_type;
} idu_test_ctx_t;

typedef struct idu_test_cmd_s {
	uint32_t idu_id_mask;
	uint32_t vps_bind_idu;
	char	 idu_config[100];
} idu_test_cmd_t;

typedef struct bpu_test_obj_s {
	hb_bpu_core_t core;
} bpu_test_obj_t;

#endif
typedef struct multi_process_cmd_s {
#ifdef MULTI_PROCESS
	bpu_test_cmd_t	  bpu_cmd;
	MediaCodecTestCmd code_cmd;
	idu_test_cmd_t	  idu_cmd;
	bpu_test_obj_t	  bpu_obj;
	uint32_t	  run_post_process[MAX_PIPE];
	uint32_t	  vio_data_type[MAX_PIPE];
	uint32_t	  pym_layer[MAX_PIPE];
	uint32_t	  enable_bpu;
	uint32_t	  enable_codec;
	uint32_t	  enable_idu;
	uint32_t	  idu_id[MAX_PIPE];
	uint32_t	  idu_data_type[MAX_PIPE];
	uint32_t	  buf_ctl_num;
	uint32_t	  timeout;

	multi_process_cmd_s()
	{
		memset((void *)&bpu_cmd, 0x0, sizeof(bpu_test_cmd_t));
		memset((void *)&code_cmd, 0x0, sizeof(MediaCodecTestCmd));
		memset((void *)&idu_cmd, 0x0, sizeof(idu_test_cmd_t));
		memset((void *)&bpu_obj, 0x0, sizeof(bpu_test_obj_t));
		memset((void *)run_post_process, 0x0, sizeof(run_post_process));
		memset((void *)vio_data_type, 0x0, sizeof(vio_data_type));
		memset((void *)pym_layer, 0x0, sizeof(pym_layer));
		enable_bpu = 0;
		enable_codec = 0;
		enable_idu = 0;
		memset((void *)idu_id, 0x0, sizeof(idu_id));
		memset((void *)idu_data_type, 0x0, sizeof(idu_data_type));
		buf_ctl_num = 6;
		timeout = 5000;
	};
#endif
} multi_process_cmd_t;

typedef struct multi_process_ctx_s {
#ifdef MULTI_PROCESS
	bpu_test_ctx_t		 bpu_ctx;
	MediaRecorderTestContext mr_ctx;
	idu_test_ctx_t		 idu_ctx;
	uint32_t		 run_post_process;
	uint32_t		 work_id;
	uint32_t		 vio_data_type;
	uint32_t		 pym_layer;
	buf_trans_controler	*buf_ctl;
	hb_vio_buffer_t		*data;
	uint32_t		 timeout;
#endif
} multi_process_ctx_t;

#ifdef MULTI_PROCESS
int32_t prepare_multi_process_cmd(multi_process_cmd_t *multi_process_cmd,
				  char		      *multi_process_config);

int32_t bpu_process_init(bpu_test_cmd_t *bpu_cmd, bpu_test_obj_t *bpu_obj);

int32_t bpu_process_deinit(bpu_test_obj_t *bpu_obj);

int32_t idu_process_init(uint32_t idu_id, const char *idu_config);

int32_t idu_process_deinit(uint32_t idu_id);

int32_t multi_process_config_pipeline(multi_process_cmd_t *multi_process_cmd,
				      multi_process_ctx_t *multi_process_ctx,
				      buf_trans_controler *buf_ctl,
				      int32_t work_id, int32_t data_index);

int32_t multi_process_release_pipeline(multi_process_ctx_t *multi_process_ctx);

void *bpu_process_thread(void *arg);

void *run_multi_post_process_thread(void *arg);
#endif
#endif