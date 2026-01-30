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
#include <sys/stat.h>
#include <sys/mman.h>
#include <limits.h>
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_mem_mgr.h"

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
uint64_t g_port_mask = 0;
int g_loop_count = 0;
static int g_process_status = 1;

#define pym_print_err(format, ...) printf("[ERR] pym: " format, ##__VA_ARGS__)
#define pym_print_info(format, ...) printf("[INFO] pym: " format, ##__VA_ARGS__)
#define pym_print_dbg(format, ...) printf("[DBG] pym: " format, ##__VA_ARGS__)

static void get_exit_signal(int signal) {
    if (signal == SIGINT) {
        pym_print_info("\nCtrl+C Exit pym test...\n");
        g_process_status = 0;
        g_loop_count = 0;
    }
}

static void print_opts(const char *prog)
{
    printf("\n**********************show help**********************\n");
    printf("Usage: %s \n", prog);
    puts("  -v --vpm_config_file          vpm.json\n"
         "  -y --input_yuv_img_file       input yuv420sp file\n"
         "  -m --port_mask                every bit corresponds pipe id(ex: 3 means pipe 0 and pipe 1)\n"
         "  -l --loop_count               loop count for every pipe running\n"
         "  -s --save_to_yuvfile          0: off, 1: save 1 yuv file\n"
         "Example: \n"
         "   ./pym_sample -v vpm.json -y 1080p.yuv -m 1 -l 10 -s 1\n");
         printf("********************show help end********************\n");
    exit(1);
}

int get_opts_for_pym(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2) {
        print_opts(argv[0]);
        return -1;
    }

    while (1) {
        static const char short_options[] =
        "v:y:m:l:s:";
        static const struct option long_options[] = {
            {"vpm_config_file",     1, 0, 'v'},
            {"input_yuv_img_file",  1, 0, 'y'},
            {"port_mask",           1, 0, 'm'},
            {"loop_count",          1, 0, 'l'},
            {"save_to_yuvfile",     1, 0, 's'},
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
        case 'y':
            realpath(optarg, g_yuv_file);
            // printf("yuv_file = %s\n", g_yuv_file);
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
		pym_print_err("ERR(%s):null param.\n", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");
	char *buffer = NULL;

	if (Fd == NULL) {
		pym_print_err("ERR(%s):open(%s) fail\n", __func__, filename);
		return -1;
	}

	buffer = (char *)malloc(y_size + y_size / 2);

	if (buffer == NULL) {
		fclose(Fd);
		pym_print_err("malloc buffer fail\n");
		return -1;
	}
	if (fread(buffer, 1, y_size, Fd) != y_size) {
		free(buffer);
		fclose(Fd);
		pym_print_err("read bin(%s) to addr fail #1\n", filename);
		return -1;
	}

	if (fread(buffer + y_size, 1, y_size / 2, Fd) != y_size / 2) {
		free(buffer);
		fclose(Fd);
		pym_print_err("read bin(%s) to addr fail #2\n", filename);
		return -1;
	}

	memcpy(addr0, buffer, y_size);
	memcpy(addr1, buffer + y_size, y_size / 2);

	fflush(Fd);
	fclose(Fd);

	free(buffer);

	pym_print_dbg("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
	return 0;
}

int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		pym_print_err("open(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size + size1);

	if (buffer == NULL) {
		pym_print_err("ERR:malloc file");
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

	pym_print_dbg("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}

int dumpToFile(char *filename, char *srcBuf, unsigned int size)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		pym_print_err("ERRopen(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size);

	if (buffer == NULL) {
		pym_print_err(":malloc file");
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

	pym_print_dbg("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}

void dump_pym_buf(uint32_t pipe_id, pym_buffer_v3_t *pym_buf, int count)
{
	char file_name[128];
	int size;
	int32_t loop_count = count;

	if (pym_buf == NULL) {
		pym_print_err("dump_pym_buf buf null.\n");
		return;
	}

	for (int32_t i = 0; i < 6; i++) {
		snprintf(file_name, sizeof(file_name), "%dx%d_pipe%u_pym_ds%d_f%u_roi_%d.yuv",
			 pym_buf->ds_out[i].stride_size, pym_buf->ds_out[i].height, pipe_id, i,
			 pym_buf->pym_img_info.frame_id, loop_count);
		size = pym_buf->ds_out[i].height * pym_buf->ds_out[i].stride_size;
		if (pym_buf->ds_out[i].addr[0] != NULL) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)pym_buf->ds_out[i].addr[0], size);
			if (pym_buf->ds_out[i].addr[1] != NULL) {
				hb_mem_invalidate_buf_with_vaddr((uint64_t)pym_buf->ds_out[i].addr[1], size / 2);
				dumpToFile2plane(file_name, pym_buf->ds_out[i].addr[0], pym_buf->ds_out[i].addr[1],
						 size, size / 2);
			} else {
				dumpToFile(file_name, pym_buf->ds_out[i].addr[0], size);
			}
			pym_print_dbg("ds%d w%dxh%d %s\n", i, pym_buf->ds_out[i].stride_size, pym_buf->ds_out[i].height,
				      file_name);
		}
	}
}

int pym_feedback_worker_func(uint32_t pipe_id, int loop_count)
{
	int ret = 0;

	hb_vio_buffer_t src_vpm_buf;
	pym_buffer_v3_t pym_buf;

	VIO_DATA_TYPE_E fb_data_type;
	VIO_DATA_TYPE_E pym_data_type;

	fb_data_type = HB_VIO_PYM_FEEDBACK_SRC_DATA;
	pym_data_type = HB_VIO_PYM_DATA_V3;

	ret = hb_vio_get_data(pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		pym_print_err("Pipe(%u)can't get fd src buffer, retry...\n", pipe_id);
		goto err;
	}

	read_yuv420_file(g_yuv_file, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
			 src_vpm_buf.img_info.size[0]);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_info.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_vpm_buf.img_addr.addr[1], src_vpm_buf.img_info.size[1]);

	ret = hb_vio_run_pym(pipe_id, &src_vpm_buf);
	if (ret < 0) {
		hb_vio_free_pymbuf(pipe_id, fb_data_type, &src_vpm_buf);
		pym_print_err("pipe(%u)hb_vio_run_pym failed\n", pipe_id);
		goto err;
	}

	ret = hb_vio_get_data(pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		hb_vio_free_pymbuf(pipe_id, fb_data_type, &src_vpm_buf);
		pym_print_err("Pipe(%u) HB_VIO_PYM_ADV_DATA get failed\n", pipe_id);
		goto err;
	}

    if (g_pym_save >= loop_count) {
		dump_pym_buf(pipe_id, &pym_buf, loop_count);
	}

	ret = hb_vio_free_pymbuf(pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		pym_print_err("pipe(%u)pym frame%d src buf%d free failed.\n", pipe_id,
			      src_vpm_buf.img_info.frame_id, src_vpm_buf.img_info.buf_index);
		goto err;
	}

	ret |= hb_vio_free_pymbuf(pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		pym_print_err("pipe(%u)pym frame%d buf%d free failed.\n", pipe_id, pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
		goto err;
	}

err:
	return ret;
}

void *pym_feedback_worker_thread(void *arg)
{
	int32_t ret;
	uint32_t pipe_id;
    int32_t run_count = 0;

    pipe_id = *(int32_t *)arg;
	pym_print_dbg("pipe(%u) pym feedback worker_thread Ready !\n", pipe_id);

	while (run_count < g_loop_count) {
        run_count++;
		ret = pym_feedback_worker_func(pipe_id, run_count);
		if (ret < 0) {
			pym_print_err("pipe(%u) pym_feedback_worker faild\n", pipe_id);
            break;
		}
		usleep(100);
	}

	pym_print_dbg("pipe(%u) pym feedback worker thread quit !\n", pipe_id);

	return NULL;
}
int main(int argc, char *argv[])
{
    int ret = 0;
    pthread_t thid[HB_VIO_PIPELINE_MAX];
	uint32_t pipe_id[HB_VIO_PIPELINE_MAX];

    signal(SIGINT, get_exit_signal);

        // get opts
    ret = get_opts_for_pym(argc, argv);
    if (ret < 0) {
        pym_print_err("get opts err!\n");
        return -1;
    }

	ret = hb_vio_init(g_vpm_config);
    if (ret < 0) {
        pym_print_err("hb_vio_init");
        goto err;
    }


	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((g_port_mask >> id) & 0x0001) == 0)
			continue;

		ret = hb_vio_start_pipeline(id);
        if (ret < 0) {
            pym_print_err("hb_vio_start_pipeline");
            goto err;     
        }

		pipe_id[id] = id;
		(void)pthread_create(&thid[id], NULL, pym_feedback_worker_thread,
				     (void *)(&pipe_id[id]));

		pym_print_dbg("pipe(%d)Test pym work thread---running.\n", id);
	}

	sleep(1);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((g_port_mask >> id) & 0x0001) == 0)
			continue;
		pym_print_dbg("pipe(%d)Test pym work thread---try stop.\n", id);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((g_port_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(thid[id], NULL);
		pym_print_dbg("pipe(%d)Test pym work thread---join done.\n", id);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((g_port_mask >> id) & 0x0001) == 0)
			continue;
		ret = hb_vio_stop_pipeline(id);
        if (ret < 0) {
            pym_print_err("hb_vio_stop_pipeline");
            goto err;     
        }
	}
	ret = hb_vio_deinit();

err:
    return ret;
}
