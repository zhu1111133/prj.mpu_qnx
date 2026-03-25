/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <getopt.h>
#include <dirent.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <limits.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/time.h>
#include "vio_full_link_sample.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "dp_worker.h"

char g_cam_config[PATH_MAX] = "no input cam json";
char g_vpm_config[PATH_MAX] = "no input vpm json";
char g_bpu_hbm[PATH_MAX] = "no input bpu hbm file";
int g_pym_save = 0;
int g_codec_save = 0;
uint64_t g_port_mask = 0;
int g_bpu_enable_mask = 0;
int g_codec_enable_mask = 0;
int g_loop_count = INT_MAX;
int g_exec_time = INT_MAX;
int g_pym_show_layer = -1;
static int g_process_status = 1;
struct timeval start_time;

#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
#include "buf_info_convert.h"
tool_event_t *vio_full_link_sample_event;
#endif

#ifdef ENABLE_BPU
#include "bpu_dnn.h"
#include "buf_info_convert.h"
static pthread_mutex_t g_pym_lock = PTHREAD_MUTEX_INITIALIZER;
#endif

#ifdef ENABLE_MULTI_MEDIA
#include "codec_process.h"
#endif

static void get_exit_signal(int signal) {
	if (signal == SIGINT) {
		vio_print_info("\nCtrl+C Exit pym test...\n");
		g_process_status = 0;
		g_loop_count = 0;
	}
}

static void start_timer() {
	gettimeofday(&start_time, NULL);
}

static int elapsed_time() {
	struct timeval current_time;
	gettimeofday(&current_time, NULL);
	return (current_time.tv_sec - start_time.tv_sec) * 1000 + (current_time.tv_usec - start_time.tv_usec) / 1000;
}

static void print_opts(const char *prog)
{
	printf("\n**********************show help**********************\n");
	printf("Usage: %s \n", prog);
	puts("  -v --vpm_config_file		  vpm.json\n"
		 "  -c --cam_config_file		  hb_j6dev.json\n"
		 "  -O --bpu_hbm_file			 bpu hbm file path\n"
		 "  -m --port_mask				every bit corresponds pipe id(ex: 3 means pipe 0 and pipe 1)\n"
		 "  -o --bpu_enable_mask		  every bit corresponds pipe id that enables bpu process\n"
		 "  -j --codec_enable_mask		every bit corresponds pipe id that enables codec\n"
		 "  -l --loop_count			   loop count for every pipe running\n"
		 "  -s --save_to_yuvfile		  0: off, 1: save 1 yuv file\n"
		 "  -f --save_to_codecfile		0: off, 1: save 1 frame to codec file\n"
		 "  -t --exec_time				execution time in milliseconds(ms)\n"
		 "  -e --pym_show_layer		   hbplayer show: -1: off; > 0: layer;if enable codec or bpu,should set 0\n"
		 "Example: \n"
		 "   ./vio_full_link_sample -v vpm.json -c hb_j6dev.json -O model.hbm -m 1 -o 1 -j 1 -l 10 -s 10 -f 100 -t 2000 -e 0\n");
		 printf("********************show help end********************\n");
	exit(1);
}

int get_opts_for_vio(int argc, char *argv[])
{
	int ret = 0;

	if (argc < 2) {
		print_opts(argv[0]);
		return -1;
	}

	while (1) {
		static const char short_options[] =
		"v:c:O:m:o:j:l:s:f:t:e:";
		static const struct option long_options[] = {
			{"vpm_config_file",	 1, 0, 'v'},
			{"cam_config_file",	 1, 0, 'c'},
			{"bpu_hbm_file",		1, 0, 'O'},
			{"port_mask",		   1, 0, 'm'},
			{"bpu_enable_mask",	 1, 0, 'o'},
			{"codec_enable_mask",   1, 0, 'j'},
			{"loop_count",		  1, 0, 'l'},
			{"save_to_yuvfile",	 1, 0, 's'},
			{"save_to_codecfile",   1, 0, 'f'},
			{"exec_time",		   1, 0, 't'},
			{"pym_show_layer",	  1, 0, 'e'},
			{NULL, 0, 0, 0},
		};

		int cmd_ret;
		cmd_ret =
			getopt_long(argc, argv, short_options, long_options, NULL);
		if (cmd_ret == -1) {
			break;
		}

		switch (cmd_ret) {
		case 'v':
			realpath(optarg, g_vpm_config);
			// printf("vpm_config_file = %s\n", g_vpm_config);
			break;
		case 'c':
			realpath(optarg, g_cam_config);
			// printf("cam_config_file = %s\n", g_vpm_config);
			break;
		case 'O':
			realpath(optarg, g_bpu_hbm);
			// printf("bpu_hbm_file = %s\n", g_bpu_hbm);
			break;
		case 's':
			g_pym_save = atoi(optarg);
			// printf("save_to_yuvfile = %d\n", g_pym_save);
			break;
		case 'f':
			g_codec_save = atoi(optarg);
			// printf("save_to_codecfile = %d\n", g_codec_save);
			break;
		case 'm':
			g_port_mask = atoi(optarg);
			// printf("g_port_mask = %d\n", g_port_mask);
			break;
		case 'o':
			g_bpu_enable_mask = atoi(optarg);
			// printf("g_bpu_enable_mask = %d\n", g_bpu_enable_mask);
			break;
		case 'j':
			g_codec_enable_mask = atoi(optarg);
			// printf("g_codec_enable_mask = %d\n", g_codec_enable_mask);
			break;
		case 'l':
			g_loop_count = atoi(optarg);
			// printf("g_loop_count = %d\n", g_loop_count);
			break;
		case 't':
			g_exec_time = atoi(optarg);
			// printf("g_exec_time = %d\n", g_exec_time);
			break;
		case 'e':
			g_pym_show_layer = atoi(optarg);
			// printf("g_pym_show_layer = %d\n", g_pym_show_layer);
			break;
		default:
			print_opts(argv[0]);
			break;
		}
	}

	return ret;
}

int read_yuv420_file(const char *filename, char *addr0, char *addr1, uint32_t y_size)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		vio_print_err("ERR(%s):null param.\n", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");
	char *buffer = NULL;

	if (Fd == NULL) {
		vio_print_err("ERR(%s):open(%s) fail\n", __func__, filename);
		return -1;
	}

	buffer = (char *)malloc(y_size + y_size / 2);

	if (buffer == NULL) {
		fclose(Fd);
		vio_print_err("ERR(%s):no memory\n", __func__);
		return -1;
	}

	if (fread(buffer, 1, y_size, Fd) != y_size) {
		fclose(Fd);
		free(buffer);
		vio_print_err("read bin(%s) to addr fail #1\n", filename);
		return -1;
	}

	if (fread(buffer + y_size, 1, y_size / 2, Fd) != y_size / 2) {
		fclose(Fd);
		free(buffer);
		vio_print_err("read bin(%s) to addr fail #2\n", filename);
		return -1;
	}

	memcpy(addr0, buffer, y_size);
	memcpy(addr1, buffer + y_size, y_size / 2);

	fflush(Fd);

	if (Fd)
		fclose(Fd);
	if (buffer)
		free(buffer);

	vio_print_dbg("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
	return 0;
}

static int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		vio_print_err("open(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size + size1);

	if (buffer == NULL) {
		vio_print_err("ERR:malloc file");
		fclose(yuvFd);
		return -1;
	}

	memcpy(buffer, srcBuf, size);
	memcpy(buffer + size, srcBuf1, size1);

	fflush(stdout);

	fwrite(buffer, 1, size + size1, yuvFd);

	fflush(yuvFd);

	if (yuvFd)
		fclose(yuvFd);
	if (buffer)
		free(buffer);

	vio_print_dbg("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}

static int dumpToFile(char *filename, char *srcBuf, unsigned int size)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		vio_print_err("ERRopen(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size);

	if (buffer == NULL) {
		vio_print_err(":malloc file");
		fclose(yuvFd);
		return -1;
	}

	memcpy(buffer, srcBuf, size);

	fflush(stdout);

	fwrite(buffer, 1, size, yuvFd);

	fflush(yuvFd);

	if (yuvFd)
		fclose(yuvFd);
	if (buffer)
		free(buffer);

	vio_print_dbg("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
static void dump_pym_buf(uint32_t pipe_id, pym_buffer_v3_t *pym_buf, int count)
{
	char file_name[128];
	int size;
	int32_t loop_count = count;

	if (pym_buf == NULL) {
		vio_print_err("dump_pym_buf buf null.\n");
		return;
	}

	for (int32_t i = 0; i < 6; i++) {
		snprintf(file_name, sizeof(file_name), "%dx%d_pipe%u_pym_ds%d_f%u_roi_%d.yuv",
			 pym_buf->ds_out[i].stride_size, pym_buf->ds_out[i].height, pipe_id, i,
			 pym_buf->pym_img_info.frame_id, loop_count);
		size = pym_buf->ds_out[i].height * pym_buf->ds_out[i].stride_size;
		if (pym_buf->ds_out[i].addr[0] != NULL) {
			if (pym_buf->ds_out[i].addr[1] != NULL) {
				dumpToFile2plane(file_name, pym_buf->ds_out[i].addr[0], pym_buf->ds_out[i].addr[1],
						 size, size / 2);
			} else {
				dumpToFile(file_name, pym_buf->ds_out[i].addr[0], size);
			}
			vio_print_dbg("ds%d w%dxh%d %s\n", i, pym_buf->ds_out[i].stride_size, pym_buf->ds_out[i].height,
					  file_name);
		}
	}
}
#pragma GCC diagnostic pop

int vio_worker_func(uint32_t pipe_id, int loop_count)
{
	int ret = 0;
	pym_buffer_v3_t pym_buf;
	VIO_DATA_TYPE_E pym_data_type;
	pym_data_type = HB_VIO_PYM_DATA_V3;
	dp_info_t dump_info = {0};

	ret = hb_vio_get_data(pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		vio_print_err("Pipe(%u) HB_VIO_PYM_ADV_DATA get failed\n", pipe_id);
		goto err;
	}

#ifdef ENABLE_BPU
	if (((g_bpu_enable_mask >> pipe_id) & 0x0001) != 0) {
		address_info_t img_info_bpu;
		memset(&img_info_bpu, 0, sizeof(address_info_t));
		ret = pym_layer_img_info_attach(&pym_buf, (PYM_LAYER_TYPE)g_pym_show_layer, &img_info_bpu);
		if (ret < 0) {
			vio_print_err("pipe(%u)pym frame%d buf%d attch failed.\n", pipe_id, pym_buf.pym_img_info.frame_id,
				  pym_buf.pym_img_info.buf_index);
			goto err;
		}
		pthread_mutex_lock(&g_pym_lock);
		bpu_dnn_process(pipe_id, img_info_bpu.addr[0], img_info_bpu.width, img_info_bpu.height, 0);
		pthread_mutex_unlock(&g_pym_lock);
		//vio_print_info("pipe(%u) bpu process done\n", pipe_id);
	}
#endif

#ifdef ENABLE_HBPLAYER
	if (g_pym_show_layer >= PYM_DS0_DATA && g_pym_show_layer < PYM_INVAILD_DATA) {
		pym_img_hbplayer_show((void *)vio_full_link_sample_event, &pym_buf, (PYM_LAYER_TYPE)g_pym_show_layer);
	}
#endif

	if (g_pym_save >= loop_count) {
		//worker thread dump
		dump_info.pipe_id = pipe_id;
		dump_info.enable = PYM_BUF_DUMP;
		memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
		dp_worker_data_process(&dump_info);

	}

#ifdef ENABLE_MULTI_MEDIA
	if (g_codec_save >= loop_count) {
		push_pym_buffer_to_post_for_codec(pipe_id, &pym_buf, FALSE);
		if (g_codec_save == loop_count)	{
			// if last frame, push an empty frame more.
			push_pym_buffer_to_post_for_codec(pipe_id, NULL, TRUE);
		}
	} else {
		ret = hb_vio_free_pymbuf(pipe_id, pym_data_type, &pym_buf);
		if (ret < 0) {
			vio_print_err("pipe(%u)pym frame%d buf%d free failed.\n", pipe_id, pym_buf.pym_img_info.frame_id,
					pym_buf.pym_img_info.buf_index);
			goto err;
		}
	}
#else
	ret = hb_vio_free_pymbuf(pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		vio_print_err("pipe(%u)pym frame%d buf%d free failed.\n", pipe_id, pym_buf.pym_img_info.frame_id,
				  pym_buf.pym_img_info.buf_index);
		goto err;
	}
#endif

err:
	return ret;
}

void *vio_worker_thread(void *arg)
{
	int32_t ret;
	uint32_t pipe_id;
	int32_t run_count = 0;
	struct sched_param s_parm;

	pipe_id = *(int32_t *)arg;
	vio_print_dbg("pipe(%u) pym feedback worker_thread Ready !\n", pipe_id);

	memset(&s_parm, 0, sizeof(s_parm));
	s_parm.sched_priority = 60;
	pthread_setschedparam(pthread_self(), SCHED_FIFO, &s_parm);

	while (run_count < g_loop_count && elapsed_time() < g_exec_time) {
		run_count++;
		ret = vio_worker_func(pipe_id, run_count);
		if (ret < 0) {
			vio_print_err("pipe(%u) pym_feedback_worker faild\n", pipe_id);
			break;
		}
		usleep(100);
	}

	if (run_count == g_loop_count) {
		vio_print_dbg("Reach maximum loops: %d\n", g_loop_count);
	}
	else if (g_loop_count != 0) {
		vio_print_dbg("Reach maximum execution time: %dms.\n", g_exec_time);
	}

	vio_print_dbg("pipe(%u) pym feedback worker thread quit !\n", pipe_id);

	return NULL;
}


int main(int argc, char *argv[])
{
	int ret = 0;
	pthread_t thid[HB_VIO_PIPELINE_MAX];
	uint32_t pipe_id[HB_VIO_PIPELINE_MAX];

	signal(SIGINT, get_exit_signal);

		// get opts
	ret = get_opts_for_vio(argc, argv);
	if (ret < 0) {
		vio_print_err("get opts err!\n");
		return -1;
	}

	dp_worker_init();

#ifdef ENABLE_BPU
	ret = bpu_dnn_init(g_bpu_hbm);
	if (ret < 0) {
		vio_print_err("bpu_hbm_init\n");
		goto err;
	}
#endif

	ret = hb_vio_init(g_vpm_config);
	if (ret < 0) {
		vio_print_err("hb_vio_init\n");
		goto err;
	}

	ret = hb_cam_init(0, g_cam_config);
	if (ret < 0) {
		hb_vio_deinit();
		vio_print_err("hb_cam_init\n");
		goto err;
	}

#ifdef ENABLE_HBPLAYER
	vio_full_link_sample_event = hb_tool_start_transfer(0);
	if (vio_full_link_sample_event != NULL) {
		hb_tool_event_setcb(vio_full_link_sample_event, NULL, NULL, NULL, NULL, NULL);
	} else {
		vio_print_err("vio_full_link_sample_event is NULL\n");
		ret = -1;
		goto err;
	}
#endif

	start_timer();
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((g_port_mask >> id) & 0x0001) == 0)
			continue;

		ret = hb_vio_start_pipeline(id);
		if (ret < 0) {
			hb_cam_deinit(0);
			hb_vio_deinit();
			vio_print_err("hb_vio_start_pipeline");
			goto err;
		}
		else {
			vio_print_info("hb_vio_start_pipeline done");
		}
		ret = hb_cam_start(id);
		if (ret < 0) {
			hb_vio_stop_pipeline(id);
			hb_cam_deinit(0);
			hb_vio_deinit();
			vio_print_err("hb_cam_start");
			goto err;
		}
		pipe_id[id] = id;
#ifdef ENABLE_MULTI_MEDIA
		ret = pthread_create(&codec_thid[id], NULL, codec_encoding,
					 (void *)(&pipe_id[id]));
		vio_print_dbg("pipe(%d)Test encode work thread---running.\n", id);
#endif
		(void)pthread_create(&thid[id], NULL, vio_worker_thread,
					 (void *)(&pipe_id[id]));

		vio_print_dbg("pipe(%d)Test vio work thread---running.\n", id);
	}

	sleep(1);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((g_port_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(thid[id], NULL);
		vio_print_dbg("pipe(%d)Test vio work thread---join done.\n", id);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((g_port_mask >> id) & 0x0001) == 0)
			continue;

		ret = hb_cam_stop(id);
		if (ret < 0) {
			hb_vio_stop_pipeline(id);
			hb_cam_deinit(0);
			hb_vio_deinit();
			vio_print_err("hb_cam_stop");
			goto err;
		}
		ret = hb_vio_stop_pipeline(id);
		if (ret < 0) {
			hb_cam_deinit(0);
			hb_vio_deinit();
			vio_print_err("hb_vio_stop_pipeline");
			goto err;
		}
	}

#ifdef ENABLE_MULTI_MEDIA
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((g_port_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(codec_thid[id], NULL);
		vio_print_dbg("pipe(%d)Test encode work thread---join done.\n", id);
	}
#endif

	dp_worker_deinit();


#ifdef ENABLE_BPU
	bpu_dnn_deinit();
#endif

	ret = hb_cam_deinit(0);
	ret |= hb_vio_deinit();

err:
	return ret;
}
