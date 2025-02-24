#include <iostream>
#include <map>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <vector>
#include <fstream>

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "hbn_vpf_interface.h"
#include "hb_vpm_common.h"
#include "hb_api_isp.h"
#include "cJSON.h"

#include <hb_bpu.h>
#include <hb_bpu_mem.h>

#include "idu_interface.h"
#include "multi_process.h"
#include "bpu_os_src.h"
#include "bpu_os_libbpu.h"
#include "vio_log.h"
#include "buf_queue.h"
#include "vps_test.h"
#include "video_codec.h"

int32_t bpu_process_init(bpu_test_cmd_t *bpu_cmd, bpu_test_obj_t *bpu_obj)
{
	int32_t ret = 0;

	// Model loading preparation
	ret = bpu_dnn_init(bpu_cmd->hbm_file);
	if (ret) {
		return -1;
	}

	// Open the bpu core / hb_mem
	hb_bpu_core_t core;
	ret = test_bpu_core_init(core, bpu_cmd->core_mask, bpu_cmd->method);
	if (ret) {
		return -1;
	}

	bpu_obj->core = core;

	return 0;
}

int32_t bpu_process_deinit(bpu_test_obj_t *bpu_obj)
{
	// release resource
	hb_bpu_core_close(bpu_obj->core);
	bpu_dnn_deinit();

	return 0;
}

int32_t idu_process_init(uint32_t idu_id_mask, const char *idu_config)
{
	int32_t ret = 0;

	for (int32_t i = 0; i < 2; i++) {
		if (idu_id_mask & (1 << i)) {
			ret = hb_disp_init_dev_cfg(i, idu_config);
			if (ret) {
				test_vio_err("disp_init(%d) ret=%d\n", i, ret);
				return -1;
			}
			ret = hb_disp_start_id(i);
			if (ret) {
				test_vio_err("disp_start(%d) ret=%d\n", i, ret);
				return -1;
			}
		}
	}

	return 0;
}

int32_t idu_process_deinit(uint32_t idu_id_mask)
{
	for (int32_t i = 0; i < 2; i++) {
		if (idu_id_mask & (1 << i)) {
			hb_disp_stop_id(i);
			hb_disp_close_id(i);
		}
	}

	return 0;
}

int push_task_queue(thread_pool *ctl, queue_head *node, trans_state_e state)
{
	if (ctl == NULL || node == NULL) {
		test_vio_err("buf_trans_controler was null");
		return -1;
	}

	if (((task_node_t *)node)->state == state && (state != FREE)) {
		vio_test_list_del(node);
		ctl->queued_count[state]--;
	}

	((task_node_t *)node)->state = state;
	vio_test_list_add_tail(&(((task_node_t *)node)->node),
			       &ctl->buf_queue[state]);
	ctl->queued_count[state]++;
	return 0;
}

queue_head *pop_task_queue(thread_pool *ctl, trans_state_e state)
{
	queue_head *node = NULL;
	if (ctl == NULL) {
		test_vio_err("thread_pool was NULL !!!\n");
		return NULL;
	}
	if (state == MAX_STATE) {
		test_vio_err("trans state was MAX_STATE !!!\n");
		return NULL;
	}
	if (vio_test_list_empty(&ctl->buf_queue[state])) {
		return NULL;
	}

	node = list_first(&ctl->buf_queue[state]);
	if (node) {
		vio_test_list_del(node);
		ctl->queued_count[state]--;
		((task_node_t *)node)->state = MAX_STATE;
	}
	return node;
}

void *worker(void *arg)
{
	thread_pool *pool = (thread_pool *)arg;
	if (!pool->first_work) {
		pool->first_work += 1;
		pool->busy_task = 0;
	}
	pthread_t worker_id = pthread_self();

	test_vio_verbose("pipe(%d) worker(%u) ready.\n", pool->pipeline,
			 worker_id);
	while (1) {
		pthread_mutex_lock(&pool->lock);
		while (pool->queued_count[READY] == 0) {
			pthread_cond_wait(&pool->cond, &pool->lock);
		}
		test_vio_verbose("pipe(%d) worker(%u) execute.\n",
				 pool->pipeline, worker_id);
		if (pool->task_end == 1) {
			pthread_mutex_unlock(&pool->lock);
			break;
		}
		task_node_t *task_node =
			(task_node_t *)pop_task_queue(pool, READY);
		pool->queued_count[PROCESS]++;
		pthread_mutex_unlock(&pool->lock);

		// task parallelism
		if (task_node->func) {
			task_node->func(task_node->arg);
		} else {
			test_vio_err(
				"pool->task_end eq %d, task_node->func is NULL.\n",
				pool->task_end);
			break;
		}

		pthread_mutex_lock(&pool->lock);
		pool->queued_count[PROCESS]--;
		push_task_queue(pool, &task_node->node, DONE);
		while (!vio_test_list_empty(&pool->buf_queue[DONE])) {
			task_node_t *task_node =
				(task_node_t *)pop_task_queue(pool, DONE);
			if (task_node != NULL) {
				task_node->func = NULL;
				task_node->arg = NULL;
				push_task_queue(pool, &(task_node->node), FREE);
				test_vio_verbose(
					"task DONE trans to FREE "
					"Put pipe(%u) worker(%u) done(FREE_Q %d READY_Q %d PROCESS %d DONE_Q %d).\n",
					pool->pipeline, worker_id,
					pool->queued_count[FREE],
					pool->queued_count[READY],
					pool->queued_count[PROCESS],
					pool->queued_count[DONE]);
			}
		}
		pool->busy_task--;
		pthread_cond_broadcast(&pool->cond);
		pthread_mutex_unlock(&pool->lock);
	}
	test_vio_verbose("pipe(%d) worker(%u) stop.\n", pool->pipeline,
			 worker_id);
	return NULL;
}

void thread_pool_add_task(thread_pool *pool, void *(*func)(void *), void *arg)
{
	pthread_mutex_lock(&pool->lock);
	if (pool->queued_count[FREE] == 0) {
		test_vio_err("Thread pool is full.\n");
		pthread_mutex_unlock(&pool->lock);
		return;
	}
	task_node_t *task_node = (task_node_t *)pop_task_queue(pool, FREE);
	if (task_node) {
		task_node->func = func;
		task_node->arg = arg;
		push_task_queue(pool, &(task_node->node), READY);
		pool->busy_task++;
	} else {
		test_vio_err("Thread task_node is full.\n");
		pthread_mutex_unlock(&pool->lock);
		return;
	}

	pthread_cond_signal(&pool->cond);
	pthread_mutex_unlock(&pool->lock);
}

int32_t thread_pool_init(thread_pool *pool, uint32_t pipeline)
{
	int32_t i;

	if (pool != NULL) {
		pool->pipeline = pipeline;
		pool->busy_task = 0;
		pool->node_num = THREAD_POOL_SIZE;
		pool->first_work = 0;
		pool->task_nodes = (task_node_t *)malloc(sizeof(task_node_t) *
							 pool->node_num);
		if (pool->task_nodes == NULL) {
			test_vio_err("task_nodes create failed\n");
			return -1;
		}
		memset(pool->task_nodes, 0,
		       sizeof(task_node_t) * pool->node_num);

		for (auto i : { FREE, READY, PROCESS, DONE, MAX_STATE }) {
			pool->queued_count[i] = 0;
			INIT_LIST_HEAD(&(pool->buf_queue[i]));
		}

		for (uint32_t i = 0; i < pool->node_num; i++) {
			((task_node_t *)(pool->task_nodes) + i)->node_id = i;
			push_task_queue(
				pool,
				&(((task_node_t *)(pool->task_nodes) + i)->node),
				FREE);
		}

		pthread_mutex_init(&pool->lock, NULL);
		pthread_cond_init(&pool->cond, NULL);

		for (i = 0; i < THREAD_POOL_SIZE; i++) {
			pthread_create(&pool->threads[i], NULL, worker,
				       (void *)pool);
		}
	}

	return 0;
}

int32_t thread_pool_destroy(thread_pool *pool)
{
	pthread_mutex_lock(&pool->lock);
	pool->queued_count[READY]++;
	pool->task_end = 1;
	pthread_cond_broadcast(&pool->cond);
	pthread_mutex_unlock(&pool->lock);

	int32_t i;
	for (i = 0; i < THREAD_POOL_SIZE; i++) {
		pthread_join(pool->threads[i], NULL);
	}

	if (pool != NULL) {
		if (pool->task_nodes) {
			free(pool->task_nodes);
			pthread_mutex_destroy(&pool->lock);
			pthread_cond_destroy(&pool->cond);
		}
	}

	return 0;
}

int32_t prepare_multi_process_cmd(multi_process_cmd_t *multi_process_cmd,
				  char		      *multi_process_config)
{
	/*配置文件
	一个独立节点配置enable_bpu
	一个独立节点配置bpu_cmd
	一个独立节点配置codec_cmd
	多个pipeline的节点，每个pipeline 节点参数：
    --对应的run_post_process，表示并发跑哪些模块
    --对应的vio_data_type，表示从pym/vio链表拿数据
    --对应的pym_layer,表示用哪一个图层的数据
    */

	uint32_t file_size;
	cJSON	*json;
	cJSON	*first_item;
	cJSON	*second;
	cJSON	*third;

	if (!multi_process_config) {
		test_vio_err("multi_process_config is NULL.\n");
		return -1;
	}

	std::ifstream input_file(multi_process_config, std::ifstream::binary);
	if (!input_file.is_open()) {
		test_vio_err("input_file is NULL\n");
		return -1;
	}
	input_file.seekg(0, std::ifstream::end);
	file_size = input_file.tellg();
	if (file_size == 0) {
		test_vio_err("file_size is 0\n");
		return -1;
	}
	input_file.seekg(0, std::ifstream::beg);
	char *buffer = new char[sizeof(char) * file_size];
	if (!buffer) {
		test_vio_err("buffer is nullptr\n");
		return -1;
	}
	input_file.read(buffer, file_size);
	input_file.close();

	json = cJSON_Parse(buffer);
	// bpu cmd
	first_item = cJSON_GetObjectItem(json, "enable_bpu");
	if (first_item) {
		multi_process_cmd->enable_bpu = first_item->valueint;
	}
	if (multi_process_cmd->enable_bpu) {
		first_item = cJSON_GetObjectItem(json, "bpu_cmd_node");
		if (first_item) {
			second = cJSON_GetObjectItem(first_item, "core_mask");
			if (second) {
				multi_process_cmd->bpu_cmd.core_mask =
					second->valueint;
			}
			second = cJSON_GetObjectItem(first_item, "method");
			if (second) {
				multi_process_cmd->bpu_cmd.method =
					(hb_bpu_choose_t)second->valueint;
			}
			second = cJSON_GetObjectItem(first_item, "task_type");
			if (second) {
				multi_process_cmd->bpu_cmd.task_type =
					second->valueint;
			}
			second = cJSON_GetObjectItem(first_item, "alloc_type");
			if (second) {
				multi_process_cmd->bpu_cmd.alloc_type =
					second->valueint;
			}
			second = cJSON_GetObjectItem(first_item, "is_output");
			if (second) {
				multi_process_cmd->bpu_cmd.is_output =
					second->valueint;
			}
			second =
				cJSON_GetObjectItem(first_item, "input_stride");
			if (second) {
				multi_process_cmd->bpu_cmd.input_stride =
					second->valueint;
			}
			second = cJSON_GetObjectItem(first_item, "hbm_file");
			if (second) {
				strcpy(multi_process_cmd->bpu_cmd.hbm_file,
				       second->valuestring);
			} else {
				test_vio_err("hbm_file is nullptr\n");
				return -1;
			}
			second = cJSON_GetObjectItem(first_item, "graph_name");
			if (second) {
				multi_process_cmd->bpu_cmd.graph_name =
					second->valuestring;
			}
			second = cJSON_GetObjectItem(first_item, "output_dir");
			if (second) {
				multi_process_cmd->bpu_cmd.output_dir =
					second->valuestring;
			}
			second = cJSON_GetObjectItem(first_item, "compar_md5");
			if (second) {
				multi_process_cmd->bpu_cmd.compar_md5 =
					second->valueint;
			}
		} else {
			test_vio_err("bpu_cmd_node is nullptr\n");
			return -1;
		}
	}
	// codec cmd
	first_item = cJSON_GetObjectItem(json, "enable_codec");
	if (first_item) {
		multi_process_cmd->enable_codec = first_item->valueint;
	}
	if (multi_process_cmd->enable_codec) {
		first_item = cJSON_GetObjectItem(json, "codec_cmd_node");
		if (first_item) {
			second = cJSON_GetObjectItem(first_item, "codec_id");
			if (second) {
				multi_process_cmd->code_cmd.codec_id =
					second->valueint;
			}
			second = cJSON_GetObjectItem(first_item,
						     "testCameraRotate");
			if (second) {
				multi_process_cmd->code_cmd.testCameraRotate =
					second->valueint;
			}
			second = cJSON_GetObjectItem(first_item, "debugWrite");
			if (second) {
				multi_process_cmd->code_cmd
					.debugWriteEncoderFile =
					second->valueint;
			}
			second = cJSON_GetObjectItem(first_item, "outdir");
			if (second) {
				strcpy(multi_process_cmd->code_cmd.outdir,
				       second->valuestring);
			} else {
				strcpy(multi_process_cmd->code_cmd.outdir,
				       "./");
			}
			second = cJSON_GetObjectItem(first_item, "fps");
			if (second) {
				multi_process_cmd->code_cmd.fps =
					second->valueint;
			} else {
				multi_process_cmd->code_cmd.fps = 30;
			}
		}
	}
	// enable at least one node
	if (!multi_process_cmd->enable_codec &&
	    !multi_process_cmd->enable_bpu) {
		test_vio_err("enable at least one node\n");
		return -1;
	}
	// idu cmd
	first_item = cJSON_GetObjectItem(json, "enable_idu");
	if (first_item) {
		multi_process_cmd->enable_idu = first_item->valueint;
	}
	if (multi_process_cmd->enable_idu) {
		first_item = cJSON_GetObjectItem(json, "idu_cmd_node");
		if (first_item) {
			second = cJSON_GetObjectItem(first_item, "idu_id_mask");
			if (second) {
				multi_process_cmd->idu_cmd.idu_id_mask =
					second->valueint;
			}
			second =
				cJSON_GetObjectItem(first_item, "vps_bind_idu");
			if (second) {
				multi_process_cmd->idu_cmd.vps_bind_idu =
					second->valueint;
			}
			if (!multi_process_cmd->idu_cmd.vps_bind_idu) {
				second = cJSON_GetObjectItem(first_item,
							     "idu_config");
				if (second) {
					strcpy(multi_process_cmd->idu_cmd
						       .idu_config,
					       second->valuestring);
				}
			}
		}
	}

	// buf_ctl_num
	first_item = cJSON_GetObjectItem(json, "buf_ctl_num");
	if (first_item) {
		multi_process_cmd->buf_ctl_num = first_item->valueint;
	}

	first_item = cJSON_GetObjectItem(json, "timeout");
	if (first_item) {
		multi_process_cmd->timeout = first_item->valueint;
	}

	// pipeline config
	first_item = cJSON_GetObjectItem(json, "pipeline_config");
	if (first_item) {
		int32_t json_size = cJSON_GetArraySize(first_item);
		for (int32_t f = 0; f < json_size; f++) {
			second = cJSON_GetArrayItem(first_item, f);
			if (second) {
				third = cJSON_GetObjectItem(second,
							    "run_post_process");
				if (third) {
					multi_process_cmd->run_post_process[f] =
						third->valueint;
				}
				third = cJSON_GetObjectItem(second,
							    "vio_data_type");
				if (third) {
					multi_process_cmd->vio_data_type[f] =
						third->valueint;
				}
				third = cJSON_GetObjectItem(second,
							    "pym_layer");
				if (third) {
					multi_process_cmd->pym_layer[f] =
						third->valueint;
				}
				third = cJSON_GetObjectItem(second, "idu_id");
				if (third) {
					multi_process_cmd->idu_id[f] =
						third->valueint;
				}
				third = cJSON_GetObjectItem(second,
							    "idu_data_type");
				if (third) {
					multi_process_cmd->idu_data_type[f] =
						third->valueint;
				}
			}
		}
	} else {
		test_vio_err("pipeline_config is nullptr\n");
		return -1;
	}

	delete[] buffer;
	cJSON_Delete(json);

	return 0;
}

int32_t get_pym_layer_info(uint32_t pipeline, PYM_LAYER_TYPE pym_layer,
			   chn_img_info_t *info)
{
	int		ret = -1;
	VIO_INFO_TYPE_E info_type = HB_VIO_PYM_V3_IMG_INFO;

	if (pipeline >= HB_VIO_PIPELINE_MAX || info == NULL || pym_layer < 0 ||
	    pym_layer >= HB_VIO_PYM_MAX_LAYER) {
		test_vio_err("Invalid pym_layer information.\n");
		return -1;
	}

	chn_img_info_t pym_info[HB_VIO_PYM_MAX_LAYER];
	memset(pym_info, 0x00, sizeof(pym_info));
	ret = hb_vio_get_param(pipeline, info_type, &pym_info);
	if (ret < 0) {
		test_vio_err("hb_vio_get_param failed\n");
		return ret;
	}
	test_vio_verbose("pym layer(%d)info.buf count %d size = %d x %d\n",
		      (int)pym_layer, pym_info[pym_layer].buf_count,
		      pym_info[pym_layer].width, pym_info[pym_layer].height);
	memcpy(info, &pym_info[pym_layer], sizeof(chn_img_info_t));

	return ret;
}

int32_t multi_process_config_pipeline(multi_process_cmd_t *multi_process_cmd,
				      multi_process_ctx_t *multi_process_ctx,
				      buf_trans_controler *buf_ctl,
				      int32_t work_id, int32_t data_index)
{
	int32_t ret = 0;

	// common
	multi_process_ctx->work_id = work_id;
	multi_process_ctx->vio_data_type =
		multi_process_cmd->vio_data_type[data_index];
	multi_process_ctx->pym_layer = multi_process_cmd->pym_layer[data_index];
	multi_process_ctx->run_post_process =
		multi_process_cmd->run_post_process[data_index];
	multi_process_ctx->buf_ctl = buf_ctl;
	multi_process_ctx->timeout = multi_process_cmd->timeout;

	// configure the context for each thread
	for (int32_t i = 0; i < MAX_POST_PROCESS; i++) {
		// data_index start at 0
		if (multi_process_cmd->run_post_process[data_index] & BIT(i)) {
			if (i == POST_PROCESS_BPU ||
			    i == POST_PROCESS_BPU_CODEC) {
				test_config_thread_ctx_dnn(
					multi_process_cmd->bpu_cmd,
					multi_process_cmd->bpu_obj.core,
					work_id, multi_process_ctx->bpu_ctx);
			}
			// configure and initialize each codec context
			if (i == POST_PROCESS_CODEC ||
			    i == POST_PROCESS_BPU_CODEC) {
				multi_process_ctx->mr_ctx.fps =
					multi_process_cmd->code_cmd.fps;
				ret = get_pym_layer_info(
					multi_process_ctx->work_id,
					(PYM_LAYER_TYPE)
						multi_process_ctx->pym_layer,
					&multi_process_ctx->mr_ctx.chn_info);
				if (ret) {
					return -1;
				}
				ret = test_config_codec_ctx(
					multi_process_cmd->code_cmd,
					&multi_process_ctx->mr_ctx, work_id);
				if (ret) {
					return -1;
				}
				test_init_codec(&multi_process_ctx->mr_ctx);
				if (ret) {
					return -1;
				}
			}
			if (i == POST_PROCESS_IDU ||
			    i == POST_PROCESS_BPU_IDU) {
				multi_process_ctx->idu_ctx.idu_id =
					multi_process_cmd->idu_id[data_index];
				multi_process_ctx->idu_ctx.data_type =
					multi_process_cmd
						->idu_data_type[data_index];
			}
		}
	}

	return 0;
}

int32_t multi_process_release_pipeline(multi_process_ctx_t *multi_process_ctx)
{
	for (int32_t i = 0; i < MAX_POST_PROCESS; i++) {
		if (multi_process_ctx->run_post_process & BIT(i)) {
			if (i == POST_PROCESS_CODEC ||
			    i == POST_PROCESS_BPU_CODEC) {
				test_release_codec(&multi_process_ctx->mr_ctx);
			}
		}
	}
	return 0;
}

int get_img_info_from_pym(PYM_LAYER_TYPE	 pym_layer,
			  const pym_buffer_v3_t *pym_data,
			  hb_vio_buffer_t	*data)
{
	if (data == NULL || pym_data == NULL || pym_layer >= PYM_INVAILD_DATA ||
	    pym_layer < PYM_DS0_DATA) {
		test_vio_err("get_img_info_from_pym -> invaild param set\n");
		return -1;
	}
	uint32_t pipe_id = pym_data->pym_img_info.pipeline_id;
	data->img_info = pym_data->pym_img_info;

	switch (pym_layer) {
	case PYM_DS0_DATA:
	case PYM_DS1_DATA:
	case PYM_DS2_DATA:
	case PYM_DS3_DATA:
	case PYM_DS4_DATA:
	case PYM_DS5_DATA:
		data->img_addr = pym_data->ds_out[pym_layer];
		break;
	default:
		test_vio_err(
			"Pipe(%u) get_img_info_from_pym not support pym layer type%d.\n",
			pipe_id, (int)pym_layer);
		return -1;
	}

	data->img_info.size[0] = data->img_addr.width * data->img_addr.height;
	data->img_info.size[1] = data->img_info.size[0] / 2;
	if (data->img_info.size[0] == 0) {
		test_vio_err(
			"Pipe(%u) get_img_info_from_pym width or height == 0 %d %d.\n",
			pipe_id, data->img_addr.width, data->img_addr.height);
		return -1;
	}
	test_vio_info(
		"Pipe(%u)Pym layer %d info: frame %d buf %d w x h = %d x %d addr0 %p, addr1 %p pddr0 0x%llx pddr1 0x%llx size0 %u size1 %u\n",
		pipe_id, pym_layer, data->img_info.frame_id,
		data->img_info.buf_index, data->img_addr.width,
		data->img_addr.height, data->img_addr.addr[0],
		data->img_addr.addr[1], data->img_addr.paddr[0],
		data->img_addr.paddr[1], data->img_info.size[0],
		data->img_info.size[1]);
	return 0;
}

int32_t get_vio_img_from_post(VIO_DATA_TYPE_E	   data_type,
			      PYM_LAYER_TYPE	   pym_layer,
			      buf_trans_controler *buf_ctl,
			      hb_vio_buffer_t *data, queue_node_t **buf_node,
			      uint32_t data_timeout)
{
	if (buf_ctl == NULL || data == NULL || pym_layer >= PYM_INVAILD_DATA ||
	    pym_layer < PYM_DS0_DATA) {
		test_vio_err(
			"invaild param set. buf_ctl(%p) data(%p) pym_layer(%d<=%d<%d) chn_type(%d>=%d)\n",
			buf_ctl, data, PYM_INVAILD_DATA, pym_layer,
			PYM_DS0_DATA, data_type, HB_VIO_PYM_DATA_V3);
		return -1;
	}
#if 0
	if (data_type != buf_ctl->data_type) {
		test_vio_err("invaild buf_ctl type %d != chn_type %d\n",
			     buf_ctl->data_type, data_type);
		return -1;
	}
#endif
	int		 ret = 0;
	queue_node_t	*buf_node_new = NULL;
	pym_buffer_v3_t *pym_data;
	struct timespec	 time_now;
	struct timespec	 time_update;

	int64_t time_start_ms;
	int64_t time_update_ms;
	int64_t timeout = data_timeout; //5s

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	time_start_ms = time_now.tv_sec * 1000 + time_now.tv_nsec / 1000 / 1000;
	clock_gettime(CLOCK_MONOTONIC, &time_update);
	time_update_ms =
		time_update.tv_sec * 1000 + time_update.tv_nsec / 1000 / 1000;
	while ((time_update_ms - time_start_ms < timeout)) {
		if (buf_node_new == NULL) {
			buf_ctl_en_lock(buf_ctl);
			buf_node_new =
				(queue_node_t *)pop_queue(buf_ctl, READY);
			if (buf_node_new != NULL) {
				buf_ctl->queued_count[PROCESS]++; //JUST FOR COUNT
			}
			buf_ctl_un_lock(buf_ctl);
		} else {
			break;
		}
		if (g_test_running == 0) {
			test_vio_info("test is ending, exit...");
			return -1;
		}
		usleep(500);
		clock_gettime(CLOCK_MONOTONIC, &time_update);
		time_update_ms = time_update.tv_sec * 1000 +
				 time_update.tv_nsec / 1000 / 1000;
	}
	if (buf_node_new != NULL) {
		if (buf_node_new->data_type == HB_VIO_PYM_DATA_V3) {
			pym_data = &(buf_node_new->pym_buf_v3);
			ret = get_img_info_from_pym(pym_layer, pym_data, data);
			if (ret < 0) {
				buf_ctl_en_lock(buf_ctl);
				push_queue(buf_ctl, &(buf_node_new->node),
					   READY);
				buf_ctl_un_lock(buf_ctl);
				test_vio_err(
					"get_img_info_from_pym failed in post get.s put back ready data.\n");
				return -1;
			}
		} else {
			data->img_info = buf_node_new->normal_buf.img_info;
			data->img_addr = buf_node_new->normal_buf.img_addr;
		}
		*buf_node = buf_node_new;
	} else {
		test_vio_warn("GET pym ready buf failed in time %lu\n",
			      timeout);
		ret = -1;
	}
	if (!data->img_addr.addr[0]) {
		test_vio_err("img_addr is null.\n");
		ret = -1;
	}
	return ret;
}

int free_vio_img_to_post(uint32_t pipeline, buf_trans_controler *buf_ctl,
			 hb_vio_buffer_t *data, queue_node_t *buf_node)
{
	if (data == NULL || buf_ctl == NULL) {
		test_vio_err("free_vio_img_to_post == > invaild param set\n");
		return -1;
	}
	if (data->img_info.data_type > HB_VIO_PYM_DATA_V3) {
		test_vio_err("invaild data type set %d\n",
			     data->img_info.data_type);
		return -1;
	}
	pym_buffer_v3_t *pym_buf = NULL;
	hb_vio_buffer_t *vio_buf = NULL;
	uint32_t	 frame_id;
	int32_t		 buf_index;
	if (buf_node == NULL) {
		test_vio_err("invaild buf info for buf ctl free\n");
		return -1;
	}

	buf_ctl_en_lock(buf_ctl);
	push_queue(buf_ctl, &(buf_node->node), DONE);
	buf_ctl->queued_count[PROCESS]--;

	while (!vio_test_list_empty(&buf_ctl->buf_queue[DONE])) {
		queue_node_t *buf_node_done =
			(queue_node_t *)pop_queue(buf_ctl, DONE);
		if (buf_node_done != NULL) {
			if (buf_node_done->data_type == HB_VIO_PYM_DATA_V3) {
				pym_buf = &buf_node_done->pym_buf_v3;
				hb_vio_free_pymbuf(pipeline, HB_VIO_PYM_DATA_V3,
						   pym_buf);
				frame_id = pym_buf->pym_img_info.frame_id;
				buf_index = pym_buf->pym_img_info.buf_index;
			} else {
				vio_buf = &buf_node_done->normal_buf;
				hb_vio_free_gdcbuf(pipeline, vio_buf);
				frame_id = vio_buf->img_info.frame_id;
				buf_index = vio_buf->img_info.buf_index;
			}
			push_queue(buf_ctl, &(buf_node_done->node), FREE);
			test_vio_info(
				"PYM DONE trans to FREE "
				"Put pipe(%u)data type(%d)frame(%d) buf_idx(%d) done(FREE_Q %d READY_Q %d PROCESS %d DONE_Q %d).\n",
				pipeline, buf_node_done->data_type, frame_id,
				buf_index, buf_ctl->queued_count[FREE],
				buf_ctl->queued_count[READY],
				buf_ctl->queued_count[PROCESS],
				buf_ctl->queued_count[DONE]);
		}
	}
	buf_ctl_un_lock(buf_ctl);
	return 0;
}

void *bpu_process_thread(void *arg)
{
	// user configuration

	bpu_test_ctx_t *bpu_ctx = (bpu_test_ctx_t *)arg;
	struct timespec graph_set, graph_done;
	int32_t		time_ms = -1;

	clock_gettime(CLOCK_MONOTONIC, &graph_set);

	bpu_dnn_process(bpu_ctx->thread_id, bpu_ctx->addr_0, bpu_ctx->pym_w,
			bpu_ctx->pym_h);

	clock_gettime(CLOCK_MONOTONIC, &graph_done);
	time_ms = time_cost_ms(&graph_set, &graph_done);
	test_vio_verbose("pipe(%d) graph delay(%dms).\n", bpu_ctx->thread_id,
			 time_ms);

	return NULL;
}

void *codec_enc_in_process_thread(void *arg)
{
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	read_video_frame(ctx);

	return NULL;
}

void *codec_enc_out_process_thread(void *arg)
{
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	read_video_stream(ctx);

	return NULL;
}

void *idu_process_thread(void *arg)
{
	int32_t		ret = 0;
	uint64_t	request_vsync_count = 1;
	idu_test_ctx_t *idu_ctx = (idu_test_ctx_t *)arg;

	// layer 0
	ret = hb_disp_check_video_bufaddr_valid_id(idu_ctx->data_size * 8, 0,
						   idu_ctx->idu_id);
	if (ret) {
		test_vio_err("idu(%d) check_video_bufaddr_valid ret=%d\n",
			     idu_ctx->idu_id, ret);
	}

	ret = hb_disp_set_video_bufaddr_id(idu_ctx->idu_id, 0,
					   (void *)idu_ctx->addr_y,
					   (void *)idu_ctx->addr_c);
	if (ret) {
		test_vio_err("idu(%d) set_video_bufaddr ret=%d\n",
			     idu_ctx->idu_id, ret);
	}
	ret = hb_disp_get_disp_done_sync_id(idu_ctx->idu_id,
					    request_vsync_count);
	if (ret) {
		test_vio_err("idu(%d)  get_disp_done_sync ret=%d\n",
			     idu_ctx->idu_id, ret);
	}

	test_vio_verbose("idu(%d) process done.\n", idu_ctx->idu_id);

	return NULL;
}

void *bpu_codec_enc_in_process_thread(void *arg)
{
	multi_process_ctx_t *multi_process_ctx = (multi_process_ctx_t *)arg;

	bpu_process_thread((void *)&multi_process_ctx->bpu_ctx);

	codec_enc_in_process_thread((void *)&multi_process_ctx->mr_ctx);

	return NULL;
}

void *bpu_idu_process_thread(void *arg)
{
	multi_process_ctx_t *multi_process_ctx = (multi_process_ctx_t *)arg;

	bpu_process_thread((void *)&multi_process_ctx->bpu_ctx);

	idu_process_thread((void *)&multi_process_ctx->idu_ctx);

	return NULL;
}

void *run_multi_post_process_thread(void *arg)
{
	int32_t		     ret;
	hb_vio_buffer_t	     data;
	multi_process_ctx_t *multi_process_ctx = (multi_process_ctx_t *)arg;
	queue_node_t	    *buf_node;
	thread_pool	     pool;
	int32_t		     get_type_num = 0;

	// Handle both pym and gdc
	for (int32_t data_type_index = 0;
	     data_type_index < HB_VIO_DATA_TYPE_MAX; data_type_index++) {
		if (multi_process_ctx->vio_data_type & BIT(data_type_index)) {
			get_type_num += 1;
		}
	}

	// creating a thread pool
	memset((void *)&pool, 0x00, sizeof(thread_pool));
	thread_pool_init(&pool, multi_process_ctx->work_id);

	for (uint32_t f = 0; f < vio_ctx.get_data_loops * get_type_num; f++) {
		memset(&data, 0x0, sizeof(hb_vio_buffer_t));
		// fetch data from a linked list
		ret = get_vio_img_from_post(
			(VIO_DATA_TYPE_E)multi_process_ctx->vio_data_type,
			(PYM_LAYER_TYPE)multi_process_ctx->pym_layer,
			multi_process_ctx->buf_ctl, &data, &buf_node,
			multi_process_ctx->timeout);
		if (ret) {
			break;
		}

		// a frame of data is used by multiple threads
		for (int32_t i = 0; i < MAX_POST_PROCESS; i++) {
			if (multi_process_ctx->run_post_process & BIT(i)) {
				if (i == POST_PROCESS_BPU_CODEC) {
					multi_process_ctx->bpu_ctx.addr_0 =
						data.img_addr.addr[0];
					multi_process_ctx->bpu_ctx.pym_w =
						data.img_addr.width;
					multi_process_ctx->bpu_ctx.pym_h =
						data.img_addr.height;
					multi_process_ctx->mr_ctx.buf_info =
						&data.img_addr;
					// mark the last frame of codec
					if (multi_process_ctx->mr_ctx
						    .debugWriteEncoderFile) {
						if (f % 1000 == 0 && f != 0) {
							multi_process_ctx->mr_ctx
								.output_update =
								1;
						}
						if (multi_process_ctx->mr_ctx
							    .output_update ==
						    1) {
							test_update_codec_output_file(
								&multi_process_ctx
									 ->mr_ctx);
						}
					}
					if (f == (vio_ctx.get_data_loops - 1)) {
						multi_process_ctx->mr_ctx
							.terminate = 1;
					}
					thread_pool_add_task(
						&pool,
						(void *(*)(void *))
							bpu_codec_enc_in_process_thread,
						arg);
					thread_pool_add_task(
						&pool,
						(void *(*)(void *))
							codec_enc_out_process_thread,
						(void *)&multi_process_ctx
							->mr_ctx);
				}
				if (i == POST_PROCESS_BPU_IDU) {
					multi_process_ctx->bpu_ctx.addr_0 =
						data.img_addr.addr[0];
					multi_process_ctx->bpu_ctx.pym_w =
						data.img_addr.width;
					multi_process_ctx->bpu_ctx.pym_h =
						data.img_addr.height;
					multi_process_ctx->idu_ctx.addr_y =
						data.img_addr.addr[0];
					multi_process_ctx->idu_ctx.addr_c =
						data.img_addr.addr[1];
					multi_process_ctx->idu_ctx.data_size =
						data.img_addr.width *
						data.img_addr.height * 3 / 2;
					thread_pool_add_task(
						&pool,
						(void *(*)(void *))
							bpu_idu_process_thread,
						arg);
				}
				if (i == POST_PROCESS_CODEC) {
					// mark the last frame of codec
					if (multi_process_ctx->mr_ctx
						    .debugWriteEncoderFile) {
						if (f % 1000 == 0 && f != 0) {
							multi_process_ctx->mr_ctx
								.output_update =
								1;
						}
						if (multi_process_ctx->mr_ctx
							    .output_update ==
						    1) {
							test_update_codec_output_file(
								&multi_process_ctx
									 ->mr_ctx);
						}
					}
					if (f == (vio_ctx.get_data_loops - 1)) {
						multi_process_ctx->mr_ctx
							.terminate = 1;
					}
					multi_process_ctx->mr_ctx.buf_info =
						&data.img_addr;
					// codec input and output 1 threads
					thread_pool_add_task(
						&pool,
						(void *(*)(void *))
							codec_enc_in_process_thread,
						(void *)&multi_process_ctx
							->mr_ctx);
					thread_pool_add_task(
						&pool,
						(void *(*)(void *))
							codec_enc_out_process_thread,
						(void *)&multi_process_ctx
							->mr_ctx);
				}
				if (i == POST_PROCESS_BPU) {
					multi_process_ctx->bpu_ctx.addr_0 =
						data.img_addr.addr[0];
					multi_process_ctx->bpu_ctx.pym_w =
						data.img_addr.width;
					multi_process_ctx->bpu_ctx.pym_h =
						data.img_addr.height;
					thread_pool_add_task(
						&pool,
						(void *(*)(void *))
							bpu_process_thread,
						(void *)&multi_process_ctx
							->bpu_ctx);
				}
				if (i == POST_PROCESS_IDU &&
				    buf_node->data_type ==
					    multi_process_ctx->idu_ctx
						    .data_type) {
					multi_process_ctx->idu_ctx.addr_y =
						data.img_addr.addr[0];
					multi_process_ctx->idu_ctx.addr_c =
						data.img_addr.addr[1];
					multi_process_ctx->idu_ctx.data_size =
						data.img_addr.width *
						data.img_addr.height * 3 / 2;
					thread_pool_add_task(
						&pool,
						(void *(*)(void *))
							idu_process_thread,
						(void *)&multi_process_ctx
							->idu_ctx);
				}
			}
		}

		// wait for all threads to finish processing
		pthread_mutex_lock(&pool.lock);
		test_vio_verbose("pipe(%d) cond_wait pool.busy_task(%d).\n",
			      multi_process_ctx->work_id, pool.busy_task);
		while (pool.busy_task > 0) {
			pthread_cond_wait(&pool.cond, &pool.lock);
		}
		pthread_mutex_unlock(&pool.lock);
		free_vio_img_to_post(multi_process_ctx->work_id,
				     multi_process_ctx->buf_ctl, &data,
				     buf_node);
	}

	// destroy thread pool
	thread_pool_destroy(&pool);

	pthread_exit(NULL);
}