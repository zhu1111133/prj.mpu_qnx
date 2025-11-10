#include <unistd.h>
// #include "bits/getopt_core.h"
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
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_mem_mgr.h"

char *g_cam_config = NULL;
char *g_vpm_config = NULL;
char *g_raw_file = NULL;
int32_t g_dump_count = 0;
uint64_t g_port_mask = 0;
int32_t g_loop_count = 0;
int32_t g_load_raw_flag[10] = { 0 };

#define isp_print_err(format, ...) printf("[ERR] isp: " format, ##__VA_ARGS__)
#define isp_print_info(format, ...) printf("[INFO] isp: " format, ##__VA_ARGS__)
#define isp_print_dbg(format, ...) printf("[DBG] isp: " format, ##__VA_ARGS__)
#define VIO_TEST_TIME_CALCULATE_UNIT_1000 1000
#define VIO_TEST_TIME_CALCULATE_UNIT_1000000 1000000
#define MEASURE_STEP 100

static void get_exit_signal(int signal)
{
	if (signal == SIGINT) {
		isp_print_info("\nCtrl+C Exit isp test...\n");
		g_loop_count = 0;
	}
}

static int64_t time_cost_ms(struct timeval *start, struct timeval *end)
{
	int64_t time_ms = -1;
	time_ms =
		(int64_t)((end->tv_sec * 1000 + end->tv_usec / 1000) - (start->tv_sec * 1000 + start->tv_usec / 1000));
	return time_ms;
}

static void vpm_test_calculate_fps(int32_t startFlag, int32_t stopFlag, uint32_t pipe_id)
{
	static struct timeval startTime[HB_VIO_PIPELINE_MAX];
	static struct timeval endTime[HB_VIO_PIPELINE_MAX];
	static float frameCount[HB_VIO_PIPELINE_MAX] = { 0 };

	if (1 == startFlag) {
		(void)gettimeofday(&(startTime[pipe_id]), NULL);
		frameCount[pipe_id] = 0.0;
	} else if (1 == stopFlag) {
		(void)gettimeofday(&(endTime[pipe_id]), NULL);
		int64_t time_measure_gap = time_cost_ms(&(startTime[pipe_id]), &endTime[pipe_id]);
		float real_fps = 0.0;
		float real_gap = (float)time_measure_gap / 1000.0;

		real_fps = frameCount[pipe_id] / real_gap;
		isp_print_info(
			"Pipe(%u)Total time(%ld)ms Average fps %0.3f = frame count %0.1f in %0.3fs.\n",
			pipe_id, time_measure_gap, real_fps, frameCount[pipe_id], real_gap);
		frameCount[pipe_id] = 0;
	} else {
		frameCount[pipe_id]++;
	}
}

static void print_opts(const char *prog)
{
	printf("\n**********************show help**********************\n");
	printf("Usage: %s \n", prog);
	puts("  -v --vpm_config_file          vpm_config.json\n"
	     "  -c --cam_config_file          hb_j6dev.json\n"
	     "  -y --raw_file                 input raw file\n"
	     "  -m --port_mask                every bit corresponds pipe id(ex: 3 means pipe 0 and pipe 1)\n"
	     "  -l --loop_count               loop count for every pipe running\n"
	     "  -d --dump_count               dump count\n"
	     "Example: \n"
	     "   ./isp_sample -v vpm_config.json -y 4k.raw -m 1 -l 1000 -d 0\n"
	     "   ./isp_sample -v vpm_config.json -c hb_j6dev.json -y 4k.raw -m 1 -l 1000 -d 0\n");
	printf("********************show help end********************\n");
	exit(1);
}

static int32_t get_opts_for_isp(int argc, char *argv[])
{
	int32_t ret = 0;
	if (argc < 2) {
		print_opts(argv[0]);
		return -1;
	}

	while (1) {
		static const char short_options[] = "c:v:y:m:l:d:";
		static const struct option long_options[] = {
			{ "vpm_config_file", 1, 0, 'v' }, { "input_yuv_img_file", 1, 0, 'y' },
			{ "port_mask", 1, 0, 'm' },	  { "work_count", 1, 0, 'l' },
			{ "dump_count", 1, 0, 'd' },	  { NULL, 0, 0, 0 },
			{ "cam_config_file", 1, 0, 'c' },
		};

		int cmd_ret;
		cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);
		if (cmd_ret == -1) {
			break;
		}

		switch (cmd_ret) {
		case 'c':
			g_cam_config = optarg;
			break;
		case 'v':
			g_vpm_config = optarg;
			break;
		case 'y':
			g_raw_file = optarg;
			break;
		case 'd':
			g_dump_count = atoi(optarg);
			break;
		case 'm':
			g_port_mask = atoi(optarg);
			break;
		case 'l':
			g_loop_count = atoi(optarg);
			break;
		default:
			print_opts(argv[0]);
			break;
		}
	}
	return ret;
}

static int32_t load_file_2_buff_nosize(const char *path, char *filebuff)
{
	FILE *file = NULL;
	struct stat statbuf;
	uint32_t size_read = 0;

	file = fopen(path, "r");
	if (NULL == file) {
		isp_print_dbg("file %s open failed\n", path);
		return -1;
	}
	(void)stat(path, &statbuf);
	if (0 == statbuf.st_size) {
		isp_print_dbg("read file size is zero:%s, %ld\n", path, statbuf.st_size);
		fclose(file);
		return -1;
	}
	size_read = fread(filebuff, 1, statbuf.st_size, file);
	fclose(file);
	isp_print_dbg("file %s read size %u\n", path, size_read);
	return size_read;
}

static int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		isp_print_err("open(%s) fail\n", filename);
		return -1;
	}

	buffer = (char *)malloc(size + size1);
	if (buffer == NULL) {
		isp_print_err("ERR:malloc file\n");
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

	isp_print_dbg("filedump(%s, size(%d) is successed\n", filename, size);
	return 0;
}

int32_t isp_feedback_worker_func(uint32_t pipe_id, int work_count)
{
	int32_t ret = 0;
	hb_vio_buffer_t fb_buf;
	hb_vio_buffer_t buf;
	VIO_DATA_TYPE_E data_type = HB_VIO_ISP_YUV_DATA;
	char yuv_file[100] = { 0 };

	ret = hb_vio_get_data(pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, &fb_buf);
	if (ret < 0) {
		isp_print_err("Pipe(%u)can't get fd src buffer, retry...\n", pipe_id);
		goto err;
	}

	if (g_load_raw_flag[fb_buf.img_info.buf_index] != 1) {
		ret = load_file_2_buff_nosize(g_raw_file, fb_buf.img_addr.addr[0]);
		if (ret < 0) {
			goto err;
		}
		hb_mem_flush_buf_with_vaddr((uint64_t)fb_buf.img_addr.addr[0], fb_buf.img_info.size[0]);
		g_load_raw_flag[fb_buf.img_info.buf_index] = 1;
	}

	ret = hb_vio_run_raw(pipe_id, &fb_buf, 1000);
	if (ret < 0) {
		hb_vio_free_ispbuf(pipe_id, &buf);
		isp_print_err("pipe(%u)hb_vio_run_raw failed\n", pipe_id);
		goto err;
	}

	ret = hb_vio_get_data(pipe_id, data_type, &buf);
	if (ret < 0) {
		isp_print_err("Pipe(%u) HB_VIO_isp_ADV_DATA get failed\n", pipe_id);
		goto err;
	}

	if (g_dump_count > work_count) {
		snprintf(yuv_file, sizeof(yuv_file), "%dx%d_isp_index%04d.yuv", buf.img_addr.width, buf.img_addr.height,
			 work_count);
		hb_mem_invalidate_buf_with_vaddr((uint64_t)buf.img_addr.addr[0], buf.img_info.size[0]);
		hb_mem_invalidate_buf_with_vaddr((uint64_t)buf.img_addr.addr[1], buf.img_info.size[1]);
		dumpToFile2plane(yuv_file, buf.img_addr.addr[0], buf.img_addr.addr[1], buf.img_info.size[0],
				 buf.img_info.size[1]);
	}

	ret = hb_vio_free_ispbuf(pipe_id, &buf);
	if (ret < 0) {
		isp_print_err("pipe(%u)isp index%d buf%d free failed.\n", pipe_id, work_count, buf.img_info.buf_index);
		goto err;
	}
err:
	return ret;
}

void *isp_feedback_worker_thread(void *arg)
{
	int32_t ret;
	uint32_t pipe_id;
	int32_t run_count = 0;

	pipe_id = *(int32_t *)arg;
	isp_print_dbg("pipe(%u) isp feedback worker_thread Ready !\n", pipe_id);
	while (run_count < g_loop_count) {
		if (run_count % MEASURE_STEP == 0) {
			vpm_test_calculate_fps(1, 0, pipe_id);
		}
		ret = isp_feedback_worker_func(pipe_id, run_count);
		if (ret < 0) {
			isp_print_err("pipe(%u) isp_feedback_worker faild\n", pipe_id);
			break;
		}
		vpm_test_calculate_fps(0, 0, pipe_id);
		if (run_count % MEASURE_STEP == MEASURE_STEP -1) {
			vpm_test_calculate_fps(0, 1, pipe_id);
		}
		run_count++;
	}
	isp_print_dbg("pipe(%u) isp feedback worker thread quit !\n", pipe_id);

	return NULL;
}

int main(int argc, char *argv[])
{
	int ret = 0;
	pthread_t thid[HB_VIO_PIPELINE_MAX];
	uint32_t pipe_id[HB_VIO_PIPELINE_MAX];

	signal(SIGINT, get_exit_signal);

	// get opts
	ret = get_opts_for_isp(argc, argv);
	if (ret < 0) {
		isp_print_err("get opts err\n");
		return -1;
	}

	ret = hb_vio_init(g_vpm_config);
	if (ret < 0) {
		isp_print_err("hb_vio_init failed\n");
		goto err;
	}

	if (g_cam_config != NULL) {
		ret = hb_cam_init(0, g_cam_config);
		if (ret < 0) {
			isp_print_err("hb_cam_init failed\n");
			goto err;
		} else {
			isp_print_dbg("hb_cam_init finished\n");
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((g_port_mask >> id) & 0x0001) == 0)
			continue;

		ret = hb_vio_start_pipeline(id);
		if (ret < 0) {
			isp_print_err("hb_vio_start_pipeline failed\n");
			goto err;
		}

		pipe_id[id] = id;
		ret = pthread_create(&thid[id], NULL, isp_feedback_worker_thread, (void *)(&pipe_id[id]));

		isp_print_dbg("pipe(%d)Test isp work thread---running.\n", id);
	}

	sleep(1);
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((g_port_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(thid[id], NULL);
		isp_print_dbg("pipe(%d)Test isp work thread---join done.\n", id);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((g_port_mask >> id) & 0x0001) == 0)
			continue;
		ret = hb_vio_stop_pipeline(id);
		if (ret < 0) {
			isp_print_err("hb_vio_stop_pipeline\n");
			goto err;
		}
	}

	if (g_cam_config != NULL) {
		ret = hb_cam_deinit(0);
		if (ret < 0) {
			isp_print_err("hb_cam_deinit failed\n");
			goto err;
		}
	}
	ret = hb_vio_deinit();

err:
	return ret;
}
