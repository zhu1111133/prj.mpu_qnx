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
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"

char g_cam_config[PATH_MAX] = "no input cam json";    // cam config_file
char g_vpm_config[PATH_MAX] = "no input vpm json";
char g_gdc_config[PATH_MAX] = "no input gdc json";
char g_yuv_file[PATH_MAX] = "no input yuv file";
int g_cam_index = 0;          // cam index --> mipi host/dev
int g_yuv_x_size = 0;
int g_yuv_y_size = 0;
int g_out_x_size = 0;
int g_out_y_size = 0;
int g_pym_save = 0;
int g_port_mask = 0;
int g_loop_count = INT_MAX;
int g_exec_time = INT_MAX - 10000;
int g_recovery_mode = 0;
int g_recovery_flag = 0;
int g_pym_show_layer = -1;
static int g_process_status = 1;
struct timeval start_time;

#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
tool_event_t *vio_scenario_sample_event;

typedef enum PYM_LAYER_TYPE_S {
	PYM_DS0_DATA,
	PYM_DS1_DATA,
	PYM_DS2_DATA,
	PYM_DS3_DATA,
	PYM_DS4_DATA,
	PYM_DS5_DATA,
	PYM_INVAILD_DATA
} PYM_LAYER_TYPE;
#endif

#define vio_print_err(format, ...) printf("[ERR] pym: " format, ##__VA_ARGS__)
#define vio_print_info(format, ...) printf("[INFO] pym: " format, ##__VA_ARGS__)
#define vio_print_dbg(format, ...) printf("[DBG] pym: " format, ##__VA_ARGS__)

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
    puts("  -v --vpm_config_file          vpm.json\n"
         "  -c --cam_config_file          hb_j6dev.json\n"
         "  -m --port_mask                every bit corresponds pipe id(ex: 3 means pipe 0 and pipe 1)\n"
         "  -l --loop_count               loop count for every pipe running\n"
         "  -s --save_to_yuvfile          0: off, 1: save 1 yuv file\n"
         "  -t --exec_time                execution time in milliseconds(ms)\n"
         "  -e --pym_show_layer           hbplayer show: -1: off; > 0: layer\n"
         "  -r --recovery_mode            0: off, 1: recovery mode, default is 0\n"
         "Example: \n"
         "   ./vio_scenario_sample -v vpm.json -y 1080p.yuv -m 1 -l 10 -s 1 -t 2000 -e 2 -r 0\n");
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
        "v:c:m:l:s:t:e:r:";
        static const struct option long_options[] = {
            {"vpm_config_file",     1, 0, 'v'},
            {"cam_config_file",     1, 0, 'c'},
            {"port_mask",           1, 0, 'm'},
            {"loop_count",          1, 0, 'l'},
            {"save_to_yuvfile",     1, 0, 's'},
            {"exec_time",           1, 0, 't'},
            {"pym_show_layer",      1, 0, 'e'},
            {"recovery_mode",       1, 0, 'r'},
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
        case 's':
            g_pym_save = atoi(optarg);
            // printf("save_to_yuvfile = %d\n", g_pym_save);
            break;
        case 'm':
            g_port_mask = atoi(optarg);
            // printf("g_port_mask = %d\n", g_port_mask);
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
        case 'r':
            g_recovery_mode = atoi(optarg);
            // printf("g_recovery_mode = %d\n", g_recovery_mode);
            break;
        default:
            print_opts(argv[0]);
            break;
        }
    }

    return ret;
}

int pym_img_hbplayer_show(void *event, const pym_buffer_v3_t *pym_buf, PYM_LAYER_TYPE enable_layer)
{
	uint32_t pipe_id = 0;
	uint32_t img_width = 0;
	uint32_t img_height = 0;
	uint32_t img_stride_size = 0;
	char *plane0_addr = NULL;
	char *plane1_addr = NULL;
	uint32_t type_index = 0;
	uint32_t ds_index = 0;

	if (pym_buf == NULL || enable_layer >= PYM_INVAILD_DATA || event == NULL) {
		vio_print_dbg("invaild param set, err.");
		return -1;
	}
	pipe_id = pym_buf->pym_img_info.pipeline_id;
	int buf_index = pym_buf->pym_img_info.buf_index;

#ifdef ENABLE_HBPLAYER
	pic_info_t hbplayer_info = {0};
	hbplayer_info.type = YUV_DATA;
	hbplayer_info.format = YUVNV12;
	hbplayer_info.frame_id = pym_buf->pym_img_info.frame_id;
	hbplayer_info.pipe_id = pym_buf->pym_img_info.pipeline_id;
	hbplayer_info.chn_id = enable_layer;

	ds_index = (uint32_t)enable_layer;
	if (enable_layer >= PYM_DS0_DATA && enable_layer <= PYM_DS5_DATA) {

		img_width = pym_buf->ds_out[ds_index].width;
		img_height = pym_buf->ds_out[ds_index].height;
		img_stride_size = pym_buf->ds_out[ds_index].stride_size;
		plane0_addr = pym_buf->ds_out[ds_index].addr[0];
		plane1_addr = pym_buf->ds_out[ds_index].addr[1];
	}
	hbplayer_info.width = img_width;
	hbplayer_info.height = img_height;
	hbplayer_info.stride = img_stride_size;

	uint32_t size = img_stride_size * img_height;
	if (size == 0 || plane0_addr == NULL || plane1_addr == NULL) {
		vio_print_dbg(
			"Pipe(%u)layer type %d off %d invaild frame %d buf%d size w x h = %d x %d stride %d, skip send hbplayer\n",
			pipe_id, enable_layer, type_index, hbplayer_info.frame_id, buf_index, hbplayer_info.width,
			hbplayer_info.height, hbplayer_info.stride);
		return -1;
	}
	hb_tool_send_yuv_pic((tool_event_t *)event, &hbplayer_info, (void *)plane0_addr, size, (void *)(plane1_addr),
			     size / 2, 0, 0);
#endif
	return 0;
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

int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1)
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

int dumpToFile(char *filename, char *srcBuf, unsigned int size)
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

void dump_pym_buf(uint32_t pipe_id, pym_buffer_v3_t *pym_buf, int count)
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

void *vio_recov_worker_thread(void *arg)
{
	int32_t ret;
	uint32_t pipe_id;

	pipe_id = *(int32_t *)arg;
	vio_print_info("pipe(%u) pym recovery worker_thread ready!\n", pipe_id);
	usleep(100000);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((g_port_mask >> id) & 0x0001) == 0)
			continue;
		vio_print_dbg("recovery: stop pipeline %d\n", id);
		hb_vio_stop_pipeline(id);
	}

	hb_cam_deinit(0);
	hb_vio_deinit();

	ret = hb_vio_init(g_vpm_config);
	if (ret < 0) {
		vio_print_err("recovery: hb_vio_init failed, please check sensor!\n");
		return NULL;
	}

	ret = hb_cam_init(0, g_cam_config);
	if (ret < 0) {
		hb_vio_deinit();
		vio_print_err("recovery: hb_cam_init failed, please check sensor!\n");
		return NULL;
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((g_port_mask >> id) & 0x0001) == 0)
			continue;
		ret = hb_vio_start_pipeline(id);
		vio_print_info("recovery: start pipeline %d\n", id);
		if (ret < 0) {
			hb_cam_deinit(0);
			hb_vio_deinit();
			vio_print_err("recovery: hb_vio_start_pipeline failed, please check sensor!\n");
		}
	}

	return NULL;
}

int vio_worker_func(uint32_t pipe_id, int loop_count)
{
	int ret = 0, recovery_time = 0;
	pthread_t recov_thid[HB_VIO_PIPELINE_MAX];
	pym_buffer_v3_t pym_buf;
	VIO_DATA_TYPE_E pym_data_type;
	pym_data_type = HB_VIO_PYM_DATA_V3;
	struct timeval recovery_start_time, recovery_current_time;
#ifdef ENABLE_HBPLAYER
	PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)g_pym_show_layer;
#endif

	if (g_recovery_mode == 0) {
		ret = hb_vio_get_data(pipe_id, pym_data_type, &pym_buf);
		if (ret < 0) {
			vio_print_err("Pipe(%u) HB_VIO_PYM_ADV_DATA get failed\n", pipe_id);
			goto err;
		}
	} else {
		gettimeofday(&recovery_start_time, NULL);
		while(1) {
			if (g_recovery_flag == 0) {
				ret = hb_vio_get_data(pipe_id, pym_data_type, &pym_buf);
				if (ret < 0) {
					g_recovery_flag = 1;
					vio_print_err("pipe(%u) HB_VIO_PYM_ADV_DATA get failed\n", pipe_id);
					ret = pthread_create(&recov_thid[pipe_id], NULL, vio_recov_worker_thread,
					    (void *)(&pipe_id));
					pthread_join(recov_thid[pipe_id], NULL);
					g_recovery_flag = 0;
					gettimeofday(&recovery_current_time, NULL);
					recovery_time = (recovery_current_time.tv_sec - recovery_start_time.tv_sec) * 1000 + (recovery_current_time.tv_usec - recovery_start_time.tv_usec) / 1000;
					if (recovery_time > 15000) {
						vio_print_err("recovery: reach maximum recovery time: %ds, recovery failed!\n", 15);
						g_loop_count = 0;
						break;
					}
				} else {
					break;
				}
			} else {
				usleep(30000);
				return -1;
			}
		}
	}

	if (g_pym_save >= loop_count)
		dump_pym_buf(pipe_id, &pym_buf, loop_count);

#ifdef ENABLE_HBPLAYER
	if (g_pym_show_layer >= PYM_DS0_DATA && g_pym_show_layer < PYM_INVAILD_DATA) {
		pym_img_hbplayer_show((void *)vio_scenario_sample_event, &pym_buf, pym_layer_type);
	}
#endif

	ret = hb_vio_free_pymbuf(pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		vio_print_err("pipe(%u) pym frame%d buf%d free failed.\n", pipe_id, pym_buf.pym_img_info.frame_id,
				pym_buf.pym_img_info.buf_index);
		goto err;
	}

err:
	return ret;
}

void *vio_worker_thread(void *arg)
{
	int32_t ret;
	uint32_t pipe_id;
	int32_t run_count = 0;

	pipe_id = *(int32_t *)arg;
	vio_print_dbg("pipe(%u) pym feedback worker_thread ready!\n", pipe_id);

	while (run_count < g_loop_count && elapsed_time() < g_exec_time) {
		run_count++;
		ret = vio_worker_func(pipe_id, run_count);
		if (ret < 0) {
			run_count--;
			vio_print_err("pipe(%u) pym_feedback_worker failed\n", pipe_id);
		}
		usleep(100);
	}

	if (run_count == g_loop_count) {
		vio_print_dbg("Reach maximum loops: %d\n", g_loop_count);
	}
	else if (elapsed_time() >= g_exec_time) {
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
	lpwm_dynamic_t lpwm_dynamic = {0};

	signal(SIGINT, get_exit_signal);

	// get opts
	ret = get_opts_for_vio(argc, argv);
	if (ret < 0) {
		vio_print_err("get opts err!\n");
		goto err;
    }

	ret = hb_vio_init(g_vpm_config);
	if (ret < 0) {
		vio_print_err("hb_vio_init\n");
		goto err;
    }

	lpwm_dynamic.offset = 12;//default + phace diff
	hb_cam_set_lpwm_ctrl(0, 0, &lpwm_dynamic);
	if (ret < 0) {
		vio_print_err("hb_cam_set_lpwm_ctrl failed, no need return\n");
    }

	ret = hb_cam_init(0, g_cam_config);
	if (ret < 0) {
		hb_vio_deinit();
		vio_print_err("hb_cam_init\n");
		goto err;
	}

#ifdef ENABLE_HBPLAYER
	vio_scenario_sample_event = hb_tool_start_transfer(0);
	if (vio_scenario_sample_event != NULL) {
		hb_tool_event_setcb(vio_scenario_sample_event, NULL, NULL, NULL, NULL, NULL);
	} else {
		vio_print_err("vio_scenario_sample_event is NULL\n");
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
			vio_print_err("hb_vio_start_pipeline\n");
			goto err;
		}
		ret = hb_cam_start(id);
		if (ret < 0) {
			hb_vio_stop_pipeline(id);
			hb_cam_deinit(0);
			hb_vio_deinit();
			vio_print_err("hb_cam_start\n");
			goto err;
		}

		pipe_id[id] = id;
		ret = pthread_create(&thid[id], NULL, vio_worker_thread,
				     (void *)(&pipe_id[id]));

		vio_print_dbg("pipe(%d)Test vio work thread---running.\n", id);
	}

	sleep(1);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((g_port_mask >> id) & 0x0001) == 0)
			continue;
		vio_print_dbg("pipe(%d)Test vio work thread---try stop.\n", id);
	}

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
			vio_print_err("hb_cam_stop\n");
			goto err;
		}
		ret = hb_vio_stop_pipeline(id);
		if (ret < 0) {
			hb_cam_deinit(0);
			hb_vio_deinit();
			vio_print_err("hb_vio_stop_pipeline\n");
			goto err;
		}

	}

	ret = hb_cam_deinit(0);
	ret |= hb_vio_deinit();

err:
    return ret;
}
