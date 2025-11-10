
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <getopt.h>
#include <dirent.h>
#include <signal.h>
#include <string.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>

#include "hash.h"

#include "hb_mem_mgr.h"
#include "idu_interface.h"
#include "hbn_idu_cfg.h"
#include "hb_camera_interface.h"
#include "hb_vio_interface.h"


#define disp_sample_err(format, ...) printf("[ERR] display: " format, ##__VA_ARGS__)
#define disp_sample_info(format, ...) printf("[INFO] display: " format, ##__VA_ARGS__)
#define disp_sample_dbg(format, ...) if (enable_debug) \
					printf("[DBG] display: " format, ##__VA_ARGS__)
#define MAX_PIPELINE 24


char version[10];
uint32_t loop = 1;
const char *vnode_cfg = NULL;
char *pattern = NULL;
uint32_t time_s=10;
uint32_t idu_idx;
uint32_t need_dump = 0;
uint32_t loop_back = 0;
uint64_t pipe_mask = 0;
uint32_t enable_debug = 0;
uint32_t vpf_bind = 0;
uint32_t with_sensor = 0;
uint32_t check_md5 = 0;

typedef struct disp_sample_params_s {
	uint32_t idu_id;
	uint32_t run_time;
	uint32_t loop_cnt;
	uint32_t work_cnt;
	uint32_t pipe_id;
	uint32_t loop_flow_id;
	pthread_t loop_thread_id;
	uint32_t flow_end;
	uint32_t flow_ready;
	char golden[200];
	char pattern[200];
	char md5[33];
	uint32_t check_md5;
	uint32_t set_pattern;
	char vnode_cfg[400];
	pthread_t thread_id;
	uint32_t dump;
	int32_t ret;
} disp_sample_params_t;

typedef struct disp_sample_camera_param_s {
	char camera_cfg[400];
	char vpm_cfg[400];
	pthread_t camera_start_thread_id;
	disp_sample_params_t *param[2];
	int32_t ret;
} disp_sample_camera_param_t;

disp_sample_camera_param_t g_camera_param = {0};

int32_t hb_display_sample_work_func();
int32_t pym_idu_bind_func();
int32_t camera_vps_idu_bind_func();

static const char short_options[] ="vl:V:t:T:D:d:P:p:L:gB:s:hMm:";

static const struct option long_options[] = {
			{ "version", 0, 0, 'v' },
			{ "loop", 1, 0, 'l' },
			{ "vnode_cfg", 1, 0, 'V' },
			{ "enable output dump", 1, 0, 'D' },
			{ "idu hw device id", 1, 0, 'd' },
			{ "Plane config", 1, 0, 'P' },
			{ "Pattern path", 1, 0, 'p' },
			{ "MD5 Check", 1, 0, 'M' },
			{ "loop back", 1, 0, 'L' },
			{ "vio bind", 1, 0, 'B' },
			{ "with sensor", 1, 0, 's' },
			{ "time", 1, 0, 'T' },
			{ "pipeline mask", 1, 0, 'm' },
			{ "debug", 1, 0, 'g' },
			{ "help", 1, 0, 'h' },
		};

static void print_usage(const char *prog)
{
	puts(	"Usage:"
		"  \t-v --version       Display test case version\n"
		"  \t-l --loop       Excute count\n"
		"  \t-V --vnode_cfg  vnode config file\n"
		"  \t-D --dump_enable dump flag\n"
		"  \t-d --device  idu hw device id\n"
		"  \t-p --Pattern  pattern path\n"
		"  \t-M --md5  md5 check\n"
		"  \t-L --loop_back  loop back\n"
		"  \t-B --vio_bind  vio bind\n"
		"  \t-s --sensor  with sensor\n"
		"  \t-T --tims  time(s)\n"
		"  \t-m --pipe_mask pipeline mask\n"
		"  \t-g --debug    enable debug log\n"
		"  \t-h --help    help info\n"
	);
	exit(1);
}

static void parse_opts(int argc, char *argv[])
{

	while (1) {
		int cmd_ret;

		cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);

		if (cmd_ret == -1)
			break;

		switch (cmd_ret) {
		case 'v':
			strncpy(version, "0.0.0", sizeof(version));
			printf("displayTest %s\n", version);
			break;
		case 'l':
			loop = atoi(optarg);
			disp_sample_info("loop = %d\n", loop);
			break;
		case  'V':
			vnode_cfg = optarg;
			disp_sample_info("display cfg = %s\n", vnode_cfg);
			break;
		case  'D':
			need_dump = atoi(optarg);
			disp_sample_info("dump flag = %x\n", need_dump);
			break;
		case  'd':
			idu_idx = atoi(optarg);
			disp_sample_info("display device index = %x\n", idu_idx);
			break;
		case 'p':
			pattern = optarg;
			disp_sample_info("display pattern = %s\n", pattern);
			break;
		case 'M':
			check_md5 = 1;
			disp_sample_info("enable md5_check\n");
			break;
		case 'L':
			loop_back = atoi(optarg);
			break;
		case 'B':
			vpf_bind = atoi(optarg);
			break;
		case 's':
			with_sensor = atoi(optarg);
			break;
		case 'T':
			time_s = atoi(optarg);
			break;
		case 'g':
			enable_debug = 1;
			break;
		case 'm':
			pipe_mask = atoi(optarg);
			break;
		case 'h':
			print_usage(argv[0]);
			break;
		default:
			print_usage(argv[0]);
			break;
		}
	}
}

int main(int argc, char** argv) {
	int32_t ret = 0;

	parse_opts(argc, argv);
	if (argc < 1) {
		print_usage(argv[0]);
		disp_sample_info("Exit Display Sample.\n");
		exit(1);
	}

	if (vpf_bind == 0) {
		ret = hb_display_sample_work_func();
	} else {
		if (with_sensor)
			ret = camera_vps_idu_bind_func();
		else
			ret = pym_idu_bind_func();
	}


	disp_sample_info("Exit Display Sample[%d].\n", ret);

	return ret;
}

uint32_t hbmem_format_to_bpp(int32_t format)
{
	uint32_t bpp;

	switch (format) {
		case MEM_PIX_FMT_RGB24:
			bpp = 24;
			break;
		case MEM_PIX_FMT_ARGB:
		case MEM_PIX_FMT_RGBA:
			bpp = 32;
			break;
		case MEM_PIX_FMT_RGB565:
		case MEM_PIX_FMT_NV16:
		case MEM_PIX_FMT_NV61:
		case MEM_PIX_FMT_YUV422P:
		case MEM_PIX_FMT_UYVY422:
		case MEM_PIX_FMT_VYUY422:
		case MEM_PIX_FMT_YUYV422:
		case MEM_PIX_FMT_YVYU422:
			bpp = 16;
			break;
		case MEM_PIX_FMT_YUV420P:
		case MEM_PIX_FMT_NV21:
		case MEM_PIX_FMT_NV12:
			bpp = 12;
			break;
		case  MEM_PIX_FMT_RAW8:
			bpp = 8;
			break;
		case (uint32_t)MEM_PIX_FMT_NV12_10_8_8:
		case (uint32_t)MEM_PIX_FMT_NV12_12_8_8:
			bpp = 20U;
			break;
		default:
			bpp = 0;
			break;
	}

	return bpp;
}

int32_t hbn_alloc_graphic_buffer(hbn_vnode_image_t *img, uint32_t width, uint32_t height, uint32_t cached, int32_t format)
{
	int32_t ret;
	int64_t alloc_flags = 0;

	alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
		      HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_HW_DISPLAY | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;

	memset(img, 0, sizeof(hbn_vnode_image_t));
	if (cached == 1)
		alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;

	ret = hb_mem_alloc_graph_buf(width, height, format, alloc_flags, 0, 0, &img->buffer);
	if (ret < 0) {
		disp_sample_err("hb_mem_alloc_graph_buf ret %d failed \n", ret);
		return ret;
	}

	disp_sample_dbg("%s alloc buffer\n", __func__);

	return ret;
}

int read_packed_file(const char *filename, uint8_t *addr0, uint32_t y_size)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		disp_sample_dbg("ERR(%s):null param.\n", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");

	if (Fd == NULL) {
		disp_sample_dbg("ERR(%s):open(%s) fail\n", __func__, filename);
		return -1;
	}

	if (fread(addr0, 1, y_size, Fd) != y_size) {
		disp_sample_dbg("read bin(%s) to addr fail #1\n", filename);
		fclose(Fd);
		return -1;
	}

	fflush(Fd);

	if (Fd)
		fclose(Fd);

	disp_sample_dbg("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
	return 0;
}

int read_yuv420_file(const char *filename, char *addr0, char *addr1, uint32_t y_size)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		disp_sample_dbg("ERR(%s):null param.\n", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");
	char *buffer = NULL;

	if (Fd == NULL) {
		disp_sample_dbg("ERR(%s):open(%s) fail\n", __func__, filename);
		return -1;
	}

	buffer = (char *)malloc(y_size + y_size / 2);

	if (buffer == NULL) {
		fclose(Fd);
		return -1;
	}

	if (fread(buffer, 1, y_size, Fd) != y_size) {
		disp_sample_dbg("read bin(%s) to addr fail #1\n", filename);
		free(buffer);
		fclose(Fd);
		return -1;
	}

	if (fread(buffer + y_size, 1, y_size / 2, Fd) != y_size / 2) {
		disp_sample_dbg("read bin(%s) to addr fail #2\n", filename);
		free(buffer);
		fclose(Fd);
		return -1;
	}

	memcpy(addr0, buffer, y_size);
	memcpy(addr1, buffer + y_size, y_size / 2);

	fflush(Fd);

	if (Fd)
		fclose(Fd);
	if (buffer)
		free(buffer);

	disp_sample_dbg("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
	return 0;
}

int read_yuv420sp_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint32_t y_size, uint32_t order)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		disp_sample_dbg("ERR(%s):null param.\n", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");

	if (Fd == NULL) {
		disp_sample_dbg("ERR(%s):open(%s) fail\n", __func__, filename);
		return -1;
	}

	if (fread(addr0, 1, y_size, Fd) != y_size) {
		disp_sample_dbg("read bin(%s) to addr fail #1\n", filename);
		fclose(Fd);
		return -1;
	}

	if (fread(addr1, 1, y_size / 2, Fd) != y_size / 2) {
		disp_sample_dbg("read bin(%s) to addr fail #2\n", filename);
		fclose(Fd);
		return -1;
	}

	fflush(Fd);

	if (Fd)
		fclose(Fd);

	disp_sample_dbg("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
	return 0;
}

int read_yuv420sp_1088_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint32_t y_size, uint32_t uv_size, uint32_t order)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		disp_sample_dbg("ERR(%s):null param.\n", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");

	if (Fd == NULL) {
		disp_sample_dbg("ERR(%s):open(%s) fail\n", __func__, filename);
		return -1;
	}

	if (fread(addr0, 1, y_size, Fd) != y_size) {
		disp_sample_dbg("read bin(%s) to addr fail #1\n", filename);
		fclose(Fd);
		return -1;
	}

	if (fread(addr1, 1, uv_size, Fd) != uv_size) {
		disp_sample_dbg("read bin(%s) to addr fail #2\n", filename);
		fclose(Fd);
		return -1;
	}

	fflush(Fd);

	if (Fd)
		fclose(Fd);

	disp_sample_dbg("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
	return 0;
}

int read_yuv420p_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint8_t *addr2, uint32_t y_size, uint32_t order)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		disp_sample_dbg("ERR(%s):null param.\n", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");

	if (Fd == NULL) {
		disp_sample_dbg("ERR(%s):open(%s) fail\n", __func__, filename);
		return -1;
	}

	if (fread(addr0, 1, y_size, Fd) != y_size) {
		disp_sample_dbg("read bin(%s) to addr fail #1\n", filename);
		fclose(Fd);
		return -1;
	}

	if (fread(addr1, 1, y_size / 4, Fd) != y_size / 4) {
		disp_sample_dbg("read bin(%s) to addr fail #2\n", filename);
		fclose(Fd);
		return -1;
	}

	if (fread(addr2, 1, y_size / 4, Fd) != y_size / 4) {
		disp_sample_dbg("read bin(%s) to addr fail #2\n", filename);
		fclose(Fd);
		return -1;
	}

	fflush(Fd);

	if (Fd)
		fclose(Fd);

	disp_sample_dbg("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
	return 0;
}

int read_yuv422p_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint8_t *addr2, uint32_t y_size, uint32_t order)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		disp_sample_dbg("ERR(%s):null param.\n", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");

	if (Fd == NULL) {
		disp_sample_dbg("ERR(%s):open(%s) fail\n", __func__, filename);
		return -1;
	}

	if (fread(addr0, 1, y_size, Fd) != y_size) {
		disp_sample_dbg("read bin(%s) to addr fail #1\n", filename);
		fclose(Fd);
		return -1;
	}

	if (fread(addr1, 1, y_size / 2, Fd) != y_size / 2) {
		disp_sample_dbg("read bin(%s) to addr fail #2\n", filename);
		fclose(Fd);
		return -1;
	}

	if (fread(addr2, 1, y_size / 2, Fd) != y_size / 2) {
		disp_sample_dbg("read bin(%s) to addr fail #2\n", filename);
		fclose(Fd);
		return -1;
	}

	fflush(Fd);

	if (Fd)
		fclose(Fd);

	disp_sample_dbg("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
	return 0;
}

int32_t read_yuv422sp_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint32_t y_size, uint32_t order)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		disp_sample_dbg("ERR(%s):null param.\n", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");

	if (Fd == NULL) {
		disp_sample_dbg("ERR(%s):open(%s) fail\n", __func__, filename);
		return -1;
	}

	if (fread(addr0, 1, y_size, Fd) != y_size) {
		disp_sample_dbg("read bin(%s) to addr fail #1\n", filename);
		fclose(Fd);
		return -1;
	}

	if (fread(addr1, 1, y_size, Fd) != y_size) {
		disp_sample_dbg("read bin(%s) to addr fail #2\n", filename);
		fclose(Fd);
		return -1;
	}

	fflush(Fd);

	if (Fd)
		fclose(Fd);

	disp_sample_dbg("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
	return 0;
}


int32_t read_pattern_file(const char* filename, hb_mem_graphic_buf_t *buf)
{
	int ret;

	switch (buf->format) {
		case  MEM_PIX_FMT_NV16:
		case  MEM_PIX_FMT_NV61:
			ret = read_yuv422sp_file(filename, buf->virt_addr[0], buf->virt_addr[1], buf->size[0], 0);
			break;
		case  MEM_PIX_FMT_NV12:
		case  MEM_PIX_FMT_NV21:
			ret = read_yuv420sp_file(filename, buf->virt_addr[0], buf->virt_addr[1], buf->size[0], 0);
			break;
		case  MEM_PIX_FMT_YUV420P:
			ret = read_yuv420p_file(filename, buf->virt_addr[0], buf->virt_addr[1], buf->virt_addr[2], buf->size[0], 0);
			break;
		case  MEM_PIX_FMT_YUV422P:
			ret = read_yuv422p_file(filename, buf->virt_addr[0], buf->virt_addr[1], buf->virt_addr[2], buf->size[0], 0);
			break;
		case MEM_PIX_FMT_UYVY422:
		case MEM_PIX_FMT_VYUY422:
		case MEM_PIX_FMT_YUYV422:
		case MEM_PIX_FMT_YVYU422:
		case MEM_PIX_FMT_RGB24:
		case MEM_PIX_FMT_ARGB:
		case MEM_PIX_FMT_RGBA:
		case MEM_PIX_FMT_RGB565:
		case MEM_PIX_FMT_RAW8:
			ret = read_packed_file(filename, buf->virt_addr[0], buf->size[0]);
			break;
		case MEM_PIX_FMT_NV12_10_8_8:
		case MEM_PIX_FMT_NV12_12_8_8:
			ret = read_yuv420sp_1088_file(filename, buf->virt_addr[0], buf->virt_addr[1], buf->size[0], buf->size[1], 0);
			break;
		default:
			ret = -1;
			break;
	}

	return ret;
}

int32_t disp_save_file(char* filename, uint8_t** buf, uint64_t *size, uint32_t plane_num)
{
	FILE *fp = NULL;
	size_t written;
	uint32_t i;

	fp = fopen(filename, "wb");
	if (fp == NULL) {
		disp_sample_err("open(%s) fail\n", filename);
		return -1;
	}

	for (i = 0; i < plane_num; i++) {
		written = fwrite(buf[i], 1, size[i], fp);
		if (written != size[i]) {
			disp_sample_err("Failed to write buf[%d] to file %s, written = %ld, size = %ld\n", i, filename, written, size[i]);
			perror("fwrite");
			fclose(fp);
			return -1;
		}
	}

	fflush(fp);
	fclose(fp);
	disp_sample_dbg("Dumpfile(%s) successed\n", filename);
	return 0;
}

int32_t cam_save_file(char* filename, hb_vio_buffer_t *vbuf)
{
	FILE *fp = NULL;
	size_t written;
	uint32_t i;

	fp = fopen(filename, "wb");
	if (fp == NULL) {
		disp_sample_err("open(%s) fail\n", filename);
		return -1;
	}

	for (i = 0; i < vbuf->img_info.planeCount; i++) {
		written = fwrite(vbuf->img_addr.addr[i], 1, vbuf->img_info.size[i], fp);
		if (written != vbuf->img_info.size[i]) {
			disp_sample_err("Failed to write buf[%d] to file %s, written = %ld, size = %d\n", i, filename, written, vbuf->img_info.size[i]);
			perror("fwrite");
			fclose(fp);
			return -1;
		}
	}

	fflush(fp);
	fclose(fp);
	disp_sample_dbg("Dumpfile(%s) successed\n", filename);
	return 0;
}

#define MD5_STR_LENGTH  (33)
int32_t disp_compare_md5_v3(void *vaddr, size_t size, char *golden_md5)
{
	char res_md5[33];

	hash_buffer_md5(res_md5, MD5_STR_LENGTH, vaddr, size);

	if (strncmp(res_md5, golden_md5, 33)) {
		disp_sample_err("MD5 check failed[result:%s][gloden:%s]\n", res_md5, golden_md5);
		return -1;
	} else {
		disp_sample_info("MD5 check Success[result:%s][gloden:%s]\n", res_md5, golden_md5);
	}

	return 0;
}

int32_t disp_read_golden(char *reasult, char *md5)
{
	char *buf = NULL;
	struct stat statbuf;
	cJSON *root, *tmp_node = NULL;
	FILE *file = NULL;

	file = fopen(reasult, "r");
	if (NULL == file) {
		disp_sample_err("%s file open filed.\n", reasult);
		return -1;
	}

	(void)stat(reasult, &statbuf);
	if (0 == statbuf.st_size) {
		disp_sample_err("reasult size is zero.\n");
		fclose(file);
		return -1;
	}

	buf = (char *)malloc(statbuf.st_size);
	if (NULL == buf) {
		disp_sample_err("Filed to malloc buf.\n");
		fclose(file);
		return -1;
	}

	memset(buf, 0, statbuf.st_size);
	if (fread(buf, 1, statbuf.st_size, file) != statbuf.st_size) {
		disp_sample_err("Filed to read golden file.\n");
		fclose(file);
		free(buf);
		return -1;
	}

	root = cJSON_Parse((const char *)buf);
	if (NULL == root) {
		disp_sample_err("Parse resault file root filed.\n");
		fclose(file);
		free(buf);
		return -1;
	}
	if (md5 != NULL) {
		disp_sample_dbg("Read golden md5:%s", md5);
		tmp_node = cJSON_GetObjectItem(root, "md5sum");
		strncpy(md5, tmp_node->valuestring, 33);
		// STRCPY_JSON_STRING(root, md5sum, md5);
	}

	fclose(file);
	free(buf);

	return 0;
}

static void check_display_test_params(disp_sample_params_t *param)
{
	if (loop > 0) {
		param->loop_cnt = loop;
	}
	if (vnode_cfg != NULL) {
		snprintf(param->vnode_cfg, sizeof(param->vnode_cfg), "%s/idu_config.json", vnode_cfg);
		if (loop_back == 1) {
			snprintf(g_camera_param.camera_cfg, sizeof(g_camera_param.camera_cfg), "%s/hb_j6dev.json", vnode_cfg);
			disp_sample_dbg("param->camera_cfg = %s\n", g_camera_param.camera_cfg);
			snprintf(g_camera_param.vpm_cfg, sizeof(g_camera_param.vpm_cfg), "%s/vpm_config.json", vnode_cfg);
			disp_sample_dbg("param->vpm_cfg = %s\n", g_camera_param.vpm_cfg);
		}
	}
	if (pattern != NULL) {
		snprintf(param->pattern, sizeof(param->pattern), "%s", pattern);
		param->set_pattern = 1;
	}
	if (check_md5) {
		disp_sample_dbg("Read golden md5 file");
		param->check_md5 = check_md5;
		snprintf(param->golden, sizeof(param->golden), "%s/golden/golden.json", vnode_cfg);
		disp_read_golden(param->golden, param->md5);
	}

	param->dump = need_dump;
	disp_sample_dbg("param->dump = %d\n", param->dump);
}

static int32_t camera_vflow_init_all(disp_sample_camera_param_t *camera)
{
	int32_t ret = 0;

	if (loop_back == 0)
		return ret;

	disp_sample_dbg("hb_vio_init(%s)\n", camera->vpm_cfg);
	ret = hb_vio_init(camera->vpm_cfg);
	if (ret < 0) {
		disp_sample_err("hb_vio_init () error %d\n", ret);
		return ret;
	}

	disp_sample_dbg("hb_cam_init(0, %s)\n", camera->camera_cfg);
	ret = hb_cam_init(0, camera->camera_cfg);
	if (ret < 0) {
		disp_sample_err("hb_cam_init(0, %s) error %d\n", camera->camera_cfg, ret);
		hb_vio_deinit();
	}

	return ret;
}

static int32_t camera_vflow_start_all(disp_sample_camera_param_t *camera)
{
	int32_t ret = 0;
	uint32_t start_cnt = 0;
	uint32_t i;

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (camera->param[i] != NULL) {
			ret = hb_vio_start_pipeline(camera->param[i]->pipe_id);
			if (ret < 0) {
				while (i > 0) {
					i--;
					if (camera->param[i] != NULL)
						hb_vio_stop_pipeline(camera->param[i]->pipe_id);
				}
				break;
			}
			start_cnt++;
		}
	}

	if (start_cnt == 0) {
		disp_sample_err("camera flow start failed\n");
		return -1;
	}

	return ret;
}

static void camera_vflow_stop_all(disp_sample_camera_param_t *camera)
{
	uint32_t i;

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (camera->param[i] != NULL) {
			hb_vio_stop_pipeline(camera->param[i]->pipe_id);
		}
	}
}

static int32_t camera_vflow_frame_handle(disp_sample_params_t *param)
{
	int32_t ret;
	char dump_name[128];
	uint32_t frame_dump = 0;
	struct timespec get, rel;
	hb_vio_buffer_t vio_buf;

	disp_sample_dbg("try to get cim frame\n");
	ret = hb_cam_get_data(param->loop_flow_id, HB_CAM_YUV_DATA, &vio_buf);
	if (ret < 0) {
		disp_sample_err("failed get vin frame[%d]\n", ret);
		return ret;
	}
	clock_gettime(CLOCK_MONOTONIC, &get);

	if (param->dump) {

		snprintf(dump_name, sizeof(dump_name), "p%d_vin_%dx%d_d%d_f%u.%s",
			param->loop_flow_id, vio_buf.img_addr.width, vio_buf.img_addr.height,
				frame_dump, vio_buf.img_info.frame_id, "yuv");
		cam_save_file(dump_name, &vio_buf);
		frame_dump++;
		param->dump--;
	}

	if (param->check_md5) {

		ret = disp_compare_md5_v3(vio_buf.img_addr.addr,
			 vio_buf.img_info.size[0] + vio_buf.img_info.size[1], param->md5);
		if (ret) {
			disp_sample_err("Compare output md5 failed[%d]\n", ret);
		}
	}

	clock_gettime(CLOCK_MONOTONIC, &rel);
	disp_sample_dbg("try release cim frame, hold time %ldus\n",
						(rel.tv_sec*1000000 + rel.tv_nsec/1000)
						- (get.tv_sec*1000000 + get.tv_nsec/1000));
	hb_cam_free_data(param->loop_flow_id, HB_CAM_YUV_DATA, &vio_buf);

	return ret;
}

static void *camera_vflow_frame_thread(void *arg)
{
	int32_t ret;
	disp_sample_params_t *param = (disp_sample_params_t *)arg;
	char tname[32];
	uint32_t frame_cnt = 0, get_cnt = 0;

	if (param == NULL) {
		return NULL;
	}

	snprintf(tname, sizeof(tname), "idu_cam%d:vflow", param->loop_flow_id);

	disp_sample_dbg("thread %s work\n", tname);
	for (frame_cnt = 0; frame_cnt < param->loop_cnt; frame_cnt++) {
		ret = camera_vflow_frame_handle(param);
		if (ret != 0) {
			disp_sample_err("[P%d]loop back frame handle error\n", param->loop_flow_id);
			param->ret = ret;
			usleep(1*1000);
		} else {
			get_cnt++;
		}
		if (frame_cnt % 100 == 0 && frame_cnt != 0) {
			disp_sample_dbg("thread %s: Loop[%d] GET[%d]\n", tname, frame_cnt, get_cnt - 1);
		}
	}
	hb_vio_stop_pipeline(param->pipe_id);
	param->flow_end = 1;
	disp_sample_dbg("thread %s exit. Loop[%d] GET[%d]\n", tname, frame_cnt, get_cnt);

	return NULL;
}

static void* camera_start_thread(void* data)
{
	int32_t ret = 0;
	uint32_t i = 0;
	disp_sample_camera_param_t *camera = (disp_sample_camera_param_t *)data;

	ret = camera_vflow_start_all(camera);
	if (ret < 0) {
		disp_sample_err("camera_vflow_start_all() error %d\n", ret);
		hb_cam_deinit(0);
		hb_vio_deinit();
		camera->ret = ret;
		for (i = 0; i < MAX_DISP_NUM; i++) {
			if (camera->param[i] == NULL)
				continue;
			camera->param[i]->flow_end = 1;
		}
		return NULL;
	}

	disp_sample_dbg("camera start success\n");

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (camera->param[i] == NULL)
			continue;
		camera->param[i]->loop_flow_id = camera->param[i]->pipe_id;
		pthread_create(&camera->param[i]->loop_thread_id, NULL, camera_vflow_frame_thread,
			(void *)camera->param[i]);
	}


	return NULL;
}

static int32_t camera_loopback_start(disp_sample_camera_param_t *camera)
{
	int32_t ret = 0;

	ret = pthread_create(&camera->camera_start_thread_id, NULL, camera_start_thread,
					(void *)(camera));

	return ret;
}

void* idu_feedback_loopback_work_func(void *data)
{
	channel_base_cfg_t ichn_cfg[IDU_ICHN_NUM] = {0, };
	output_cfg_t output_cfg = {0};
	hbn_vnode_image_t img[IDU_ICHN_NUM] = {0, };
	struct hb_mem_graphic_buf_t out_buf = { 0 };
	uint32_t i, frame_cnt = 0;
	uint32_t bpp, stride, vstride;
	disp_sample_params_t *param = (disp_sample_params_t *)data;
	int32_t ret = 0, disp_done = 0;
	char name[50];
	struct timespec now, get, rel;
	uint64_t now_us = 0;
	param->flow_end = 0;
	param->flow_ready = 0;
	const char *ftype;

	for (i = 0; i < IDU_ICHN_NUM; i++) {
		memset(&ichn_cfg[i], 0, sizeof(channel_base_cfg_t));
		ret = hb_disp_get_channel_cfg_id(i, &ichn_cfg[i], param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_sample_err("failed to get channel%d config[%d]\n", i, ret);
			return NULL;
		}
		if (ichn_cfg[i].enable != 1) {
			continue;
		}
		bpp = hbmem_format_to_bpp(ichn_cfg[i].format);
		stride = bpp * ichn_cfg[i].width;
		vstride = ichn_cfg[i].height;
		ret = hbn_alloc_graphic_buffer(&img[i], ichn_cfg[i].width, ichn_cfg[i].height, 0, ichn_cfg[i].format);
		if (ret) {
			param->ret = ret;
			disp_sample_err("failed to alloc channel%d input buffer[%d]\n", i, ret);
			goto err_idu_loopback;
		}

		ret = hb_disp_check_video_bufaddr_valid_id(stride * vstride, i, param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_sample_err("failed to check channel%d buffer vaild[%d]\n", i, ret);
			goto err_idu_loopback;
		}

		if (param->set_pattern) {
			ret = read_pattern_file(param->pattern, &img[i].buffer);
			disp_sample_dbg("Use set pattern:%s ret=%d\n", param->pattern, ret);
		}
	}

	ret = hb_disp_get_output_cfg_id(&output_cfg, param->idu_id);
	if (ret) {
		param->ret = ret;
		disp_sample_err("failed to get idu%d output config[%d]\n", param->idu_id, ret);
		goto err_idu_loopback;
	}

	if ((output_cfg.csi_tx_cfg.enable || output_cfg.dsi_cfg.enable)) {
		if (output_cfg.enable) {
			while(param->flow_end == 0) {
				for (i = 0; i < IDU_ICHN_NUM; i++){
					if (ichn_cfg[i].enable != 1) {
						continue;
					}
					ret = hb_disp_set_video_bufaddr_id(param->idu_id, i, img[i].buffer.virt_addr[0], img[i].buffer.virt_addr[1]);
					if (ret) {
						param->ret = ret;
						disp_sample_err("failed to set channel%d buffer[%d]\n", i, ret);
						goto err_idu_loopback;
					}
				}

				if (frame_cnt == 0) {
					disp_sample_dbg("[P%d]try start output\n", param->idu_id);
					ret = hb_disp_start_id(param->idu_id);
					if (ret) {
						param->ret = ret;
						disp_sample_err("failed to start idu%d [%d]\n", param->idu_id, ret);
						goto err_idu_loopback;
					}
				}

				if (output_cfg.wb_cfg.enable) {
					disp_sample_dbg("[L%d]try get capture buffer\n", frame_cnt);
					ret = hb_disp_get_capture_buf_id(param->idu_id, 30000, &out_buf);
					if (ret) {
						param->ret = ret;
						disp_sample_err("failed to get idu%d output buffer[%d]\n", param->idu_id, ret);
						goto err_idu_loopback;
					}
					clock_gettime(CLOCK_MONOTONIC, &get);

					if (param->dump) {
						clock_gettime(CLOCK_MONOTONIC, &now);
						now_us = now.tv_sec*1000000 + now.tv_nsec/1000;
						if (out_buf.format < MEM_PIX_FMT_YUV420P)
							ftype = "rgb";
						else if (out_buf.format < MEM_PIX_FMT_RAW8)
							ftype = "yuv";
						else
							ftype = "raw";
						snprintf(name, sizeof(name), "./idu%d_sample_f%d_t%ld.%s", param->idu_id, frame_cnt, now_us, ftype);
						disp_save_file(name, out_buf.virt_addr, out_buf.size, out_buf.plane_cnt);
						param->dump--;
					}

					clock_gettime(CLOCK_MONOTONIC, &rel);
					disp_sample_dbg("[L%d]try release capture buffer, hold time %ldus\n", frame_cnt,
								(rel.tv_sec*1000000 + rel.tv_nsec/1000)
								- (get.tv_sec*1000000 + get.tv_nsec/1000));
					ret = hb_disp_release_capture_buf_id(param->idu_id, &out_buf);
					if (ret) {
						param->ret = ret;
						disp_sample_err("failed to release idu%d output buffer[%d]\n", param->idu_id, ret);
						goto err_idu_loopback;
					}

				} else {
					if (output_cfg.oneshot_en) {
						ret = hb_disp_set_disp_oneshot_trigger_id(param->idu_id);
						if (ret) {
							param->ret = ret;
							disp_sample_err("failed to set idu%d oneshot[%d]\n", i, ret);
							goto err_idu_loopback;
						}
						do {
							disp_done = hb_disp_get_display_done_id(param->idu_id);
						}while (disp_done == 0);

						if (disp_done < 0) {
							param->ret = disp_done;
							disp_sample_err("failed to get idu%d oneshot done[%d]\n", param->idu_id, disp_done);
							goto err_idu_loopback;
						}
						param->flow_ready = 1;
						disp_sample_dbg("get idu%d oneshot done[%d]\n", param->idu_id, disp_done);
					} else {
						ret = hb_disp_get_disp_done_sync_id(param->idu_id, 1);
						if (ret) {
							param->ret = ret;
							disp_sample_err("failed to wait idu%d vsync [%d]\n", param->idu_id, ret);
							goto err_idu_loopback;
						}
						param->flow_ready = 1;	//wait for dphy start
					}
				}
				frame_cnt ++;
			}


		} else {
			ret = hb_disp_start_id(param->idu_id);
			if (ret) {
				param->ret = ret;
				disp_sample_err("failed to start idu%d [%d]\n", param->idu_id, ret);
				goto err_idu_loopback;
			}
			do {
				usleep(1000);
			} while (param->flow_end == 0);
		}
	} else {

		disp_sample_err("loopback case should't disable csi or dsi\n");
	}

	ret = hb_disp_stop_id(param->idu_id);
	if (ret) {
		param->ret = ret;
		disp_sample_err("failed to stop idu%d [%d]\n", param->idu_id, ret);
		goto err_idu_loopback;
	}

err_idu_loopback:
	for (i = 0; i < IDU_ICHN_NUM; i++) {
		if (ichn_cfg[i].enable != 1) {
			continue;
		}
		// hb_mem_invalidate_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0], img[i].buffer.size[0]);
		hb_mem_free_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0]);
	}

	return NULL;
}

void* idu_feedback_work_func(void *data)
{
	channel_base_cfg_t ichn_cfg[IDU_ICHN_NUM] = {0, };
	output_cfg_t output_cfg = {0};
	hbn_vnode_image_t img[IDU_ICHN_NUM] = {0, };
	hb_mem_graphic_buf_t out_buf = { 0 };
	uint32_t i, k;
	uint32_t bpp, stride, vstride;
	disp_sample_params_t *param = (disp_sample_params_t *)data;
	int32_t ret = 0, disp_done = 0;
	char name[300];
	struct timespec now, get, rel;
	uint64_t now_us = 0;
	const char *ftype = NULL;

	for (i = 0; i < IDU_ICHN_NUM; i++) {
		memset(&ichn_cfg[i], 0, sizeof(channel_base_cfg_t));
		ret = hb_disp_get_channel_cfg_id(i, &ichn_cfg[i], param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_sample_err("failed to get channel%d config[%d]\n", i, ret);
			return NULL;
		}
		if (ichn_cfg[i].enable != 1) {
			continue;
		}
		bpp = hbmem_format_to_bpp(ichn_cfg[i].format);
		stride = bpp * ichn_cfg[i].width;
		vstride = ichn_cfg[i].height;
		ret = hbn_alloc_graphic_buffer(&img[i], ichn_cfg[i].width, ichn_cfg[i].height, 0, ichn_cfg[i].format);
		if (ret) {
			param->ret = ret;
			disp_sample_err("failed to alloc channel%d input buffer[%d]\n", i, ret);
			goto err_feedback_idu;
		}

		ret = hb_disp_check_video_bufaddr_valid_id(stride * vstride, i, param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_sample_err("failed to check channel%d buffer vaild[%d]\n", i, ret);
			goto err_feedback_idu;
		}

		if (param->set_pattern) {
			ret = read_pattern_file(param->pattern, &img[i].buffer);
			disp_sample_dbg("Use set pattern:%s ret=%d\n", param->pattern, ret);
		}
	}

	disp_sample_dbg("[Step 1] Get output cfg\n");
	ret = hb_disp_get_output_cfg_id(&output_cfg, param->idu_id);
	if (ret) {
		param->ret = ret;
		disp_sample_err("failed to get idu%d output config[%d]\n", param->idu_id, ret);
		goto err_feedback_idu;
	}

	if ((output_cfg.csi_tx_cfg.enable || output_cfg.dsi_cfg.enable) && !output_cfg.wb_cfg.enable) {
		if (output_cfg.enable) {
			for ( k = 0; k < param->loop_cnt; k++) {
				for (i = 0; i < IDU_ICHN_NUM; i++){
					if (ichn_cfg[i].enable != 1) {
						continue;
					}
					ret = hb_disp_set_video_bufaddr_id(param->idu_id, i, img[i].buffer.virt_addr[0], img[i].buffer.virt_addr[1]);
					if (ret) {
						param->ret = ret;
						disp_sample_err("failed to set channel%d buffer[%d]\n", i, ret);
						goto err_feedback_idu;
					}
				}

				if (k == 0) {
					ret = hb_disp_start_id(param->idu_id);
					if (ret) {
						param->ret = ret;
						disp_sample_err("failed to start idu%d [%d]\n", param->idu_id, ret);
						goto err_feedback_idu;
					}
				}

				if (output_cfg.oneshot_en) {
					ret = hb_disp_set_disp_oneshot_trigger_id(param->idu_id);
					if (ret) {
						param->ret = ret;
						disp_sample_err("failed to set idu%d oneshot[%d]\n", i, ret);
						goto err_feedback_idu;
					}
					do {
						disp_done = hb_disp_get_display_done_id(param->idu_id);
					}while (disp_done == 0);

					if (disp_done < 0) {
						param->ret = disp_done;
						disp_sample_err("failed to get idu%d oneshot done[%d]\n", param->idu_id, disp_done);
						goto err_feedback_idu;
					} else {
						disp_sample_dbg("get idu%d oneshot done[%d]\n", param->idu_id, disp_done);
					}

				} else {
					ret = hb_disp_get_disp_done_sync_id(param->idu_id, 1);
					if (ret) {
						param->ret = ret;
						disp_sample_err("failed to wait idu%d vsync [%d]\n", param->idu_id, ret);
						goto err_feedback_idu;
					}
				}
			}
		} else {
			ret = hb_disp_start_id(param->idu_id);
			if (ret) {
				param->ret = ret;
				disp_sample_err("failed to start idu%d [%d]\n", param->idu_id, ret);
				goto err_feedback_idu;
			}
		}
	}

	if (output_cfg.wb_cfg.enable) {
		for ( k = 0; k < param->loop_cnt; k++) {
			for (i = 0; i < IDU_ICHN_NUM; i++){
				if (ichn_cfg[i].enable != 1) {
					continue;
				}
				disp_sample_dbg("[Step 3] Set Layer%d read addr\n", i);
				ret = hb_disp_set_video_bufaddr_id(param->idu_id, i, img[i].buffer.virt_addr[0], img[i].buffer.virt_addr[1]);
				if (ret) {
					param->ret = ret;
					disp_sample_err("failed to set channel%d buffer[%d]\n", i, ret);
					goto err_feedback_idu;
				}
			}

			if (k == 0) {
				ret = hb_disp_start_id(param->idu_id);
				if (ret) {
					param->ret = ret;
					disp_sample_err("failed to start idu%d [%d]", param->idu_id, ret);
					goto err_feedback_idu;
				}

				if (!output_cfg.oneshot_en) {
					ret = hb_disp_get_capture_buf_id(param->idu_id, 30000, &out_buf);
					if (ret) {
						param->ret = ret;
						disp_sample_err("failed to get idu%d output buffer[%d]", param->idu_id, ret);
						goto err_feedback_idu;
					}
					ret = hb_disp_release_capture_buf_id(param->idu_id, &out_buf);
					if (ret) {
						param->ret = ret;
						disp_sample_err("failed to release idu%d output buffer[%d]", param->idu_id, ret);
						goto err_feedback_idu;
					}
				}
			}

			if (output_cfg.oneshot_en) {
				ret = hb_disp_set_disp_oneshot_trigger_id(param->idu_id);
				if (ret) {
					param->ret = ret;
					disp_sample_err("failed to set idu%d oneshot[%d]", i, ret);
					goto err_feedback_idu;
				}
			}

			disp_sample_dbg("[L%d]try get capture buffer\n", k);
			ret = hb_disp_get_capture_buf_id(param->idu_id, 30000, &out_buf);
			if (ret) {
				param->ret = ret;
				disp_sample_err("failed to get idu%d output buffer[%d]\n", param->idu_id, ret);
				goto err_feedback_idu;
			}
			clock_gettime(CLOCK_MONOTONIC, &get);

			if (param->dump) {
				clock_gettime(CLOCK_MONOTONIC, &now);
				now_us = now.tv_sec*1000000 + now.tv_nsec/1000;
				if (out_buf.format < MEM_PIX_FMT_YUV420P)
					ftype = "rgb";
				else if (out_buf.format < MEM_PIX_FMT_RAW8)
					ftype = "yuv";
				else
					ftype = "raw";
				snprintf(name, sizeof(name), "./idu%d_sample_f%d_t%ld.%s", param->idu_id, k, now_us, ftype);
				disp_save_file(name, out_buf.virt_addr, out_buf.size, out_buf.plane_cnt);
				param->dump--;
			}

			clock_gettime(CLOCK_MONOTONIC, &rel);
			disp_sample_dbg("[L%d]try release capture buffer, hold time %ldus\n", k,
						(rel.tv_sec*1000000 + rel.tv_nsec/1000)
						- (get.tv_sec*1000000 + get.tv_nsec/1000));
			ret = hb_disp_release_capture_buf_id(param->idu_id, &out_buf);
			if (ret) {
				param->ret = ret;
				disp_sample_err("failed to release idu%d output buffer[%d]\n", param->idu_id, ret);
				goto err_feedback_idu;
			}
		}

	}

	ret = hb_disp_stop_id(param->idu_id);
	if (ret) {
		param->ret = ret;
		disp_sample_err("failed to stop idu%d [%d]\n", param->idu_id, ret);
		goto err_feedback_idu;
	}

err_feedback_idu:
	for (i = 0; i < IDU_ICHN_NUM; i++) {
		if (ichn_cfg[i].enable != 1) {
			continue;
		}
		// hb_mem_invalidate_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0], img[i].buffer.size[0]);
		hb_mem_free_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0]);
	}

	return NULL;
}

int feedback_pym_idu_bind_worker_func(disp_sample_params_t *context)
{
	int ret = 0;
	char src_input_file[100] = "/app/sample/S83_Sample/S83E04_Module/display_sample/res/1080p.yuv";

	hb_vio_buffer_t src_vpm_buf;

	const char *src_pic = src_input_file;
	if (context->set_pattern) {
		src_pic = context->pattern;
	}
	VIO_DATA_TYPE_E fb_data_type;

	context->work_cnt++;

	fb_data_type = HB_VIO_PYM_FEEDBACK_SRC_DATA;

	ret = hb_vio_get_data(context->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		disp_sample_dbg("Pipe(%u)can't get fd src buf, retry...\n", context->pipe_id);
		return -1;
	}

	read_yuv420_file(src_pic, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
			 src_vpm_buf.img_info.size[0]);

	ret = hb_vio_run_pym(context->pipe_id, &src_vpm_buf);

	if (ret < 0) {
		hb_vio_free_pymbuf(context->pipe_id, fb_data_type, &src_vpm_buf);
		disp_sample_dbg("pipe(%u)hb_vio_run_pym failed\n", context->pipe_id);
		return -1;
	}

	ret = hb_vio_free_pymbuf(context->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		disp_sample_dbg("pipe(%u)pym frame%d src buf%d free failed.\n", context->pipe_id,
			      src_vpm_buf.img_info.frame_id, src_vpm_buf.img_info.buf_index);
	}
	return ret;
}

int32_t camera_vps_idu_bind_func()
{
	int32_t ret = 0;
	char vio_cfg_file[300];
	char cam_cfg_file[300];

	snprintf(vio_cfg_file, sizeof(vio_cfg_file), "%s/vpm_config.json", vnode_cfg);
	ret = hb_vio_init(vio_cfg_file);
	if (ret < 0) {
		disp_sample_err("hb_vio_init failed(%s) (ret = %d)\n", vio_cfg_file, ret);
		return ret;;
   	}

	snprintf(cam_cfg_file, sizeof(cam_cfg_file), "%s/hb_j6dev.json", vnode_cfg);
	ret = hb_cam_init(0, cam_cfg_file);
	if (ret < 0) {
		hb_vio_deinit();
		disp_sample_err("hb_cam_init(0, %s) failed(ret = %d)\n", cam_cfg_file, ret);
		return ret;;
   	}
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ret = hb_vio_start_pipeline(id);
		if (ret < 0) {
			hb_cam_deinit(0);
			hb_vio_deinit();
			disp_sample_err("hb_vio_start_pipeline\n");
			return ret;
		}
		ret = hb_cam_start(id);
		if (ret < 0) {
			hb_vio_stop_pipeline(id);
			hb_cam_deinit(0);
			hb_vio_deinit();
			disp_sample_err("hb_cam_start\n");
			return ret;
		}

		disp_sample_dbg("pipe(%d)Test vio work thread---running.\n", id);
	}

	sleep(time_s);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ret = hb_cam_stop(id);
		if (ret < 0) {
			hb_vio_stop_pipeline(id);
			hb_cam_deinit(0);
			hb_vio_deinit();
			disp_sample_err("hb_cam_stop\n");
			return ret;
		}
		ret = hb_vio_stop_pipeline(id);
		if (ret < 0) {
			hb_cam_deinit(0);
			hb_vio_deinit();
			disp_sample_err("hb_vio_stop_pipeline\n");
			return ret;
		}

	}

	ret = hb_cam_deinit(0);
	ret |= hb_vio_deinit();

	return ret;
}

int32_t pym_idu_bind_func()
{
	int32_t ret;
	char vio_cfg_file[300];
	disp_sample_params_t param = {0};


	hb_mem_module_open();

	check_display_test_params(&param);
	param.idu_id = 0;
	param.ret = 0;


	snprintf(vio_cfg_file, sizeof(vio_cfg_file), "%s/vpm_config.json", vnode_cfg);
	ret = hb_vio_init(vio_cfg_file);
	if (ret) {
		disp_sample_err("failed to init vio[%d]\n", ret);
		return ret;
	}

	hb_vio_start_pipeline(param.pipe_id);
	if (ret) {
		disp_sample_err("failed to start pipeline[%d]\n", ret);
		hb_vio_deinit();
		return ret;
	}

	while (param.work_cnt < param.loop_cnt) {
		feedback_pym_idu_bind_worker_func(&param);
		disp_sample_dbg("pipe(%d)Test pym gdc bind feedback work loop %d.\n", param.pipe_id,
				param.work_cnt);
	}

	hb_vio_stop_pipeline(param.pipe_id);
	hb_vio_deinit();

	return ret;

}

static void intHandler(int32_t dummy)
{
	int32_t ret = 0;

	disp_sample_dbg("signal %d\n", dummy);
	// TODO: do something here.

	camera_vflow_stop_all(&g_camera_param);

	disp_sample_dbg("hb_cam_deinit(0) ...\n");
	hb_cam_deinit(0);
	hb_vio_deinit();

	exit(ret);
}

int32_t hb_display_sample_work_func()
{
	disp_sample_params_t params[MAX_DISP_NUM] = {0};
	disp_sample_camera_param_t *camera_param = &g_camera_param;
	int32_t ret = 0;
	uint32_t i, j;

	hb_mem_module_open();

	// display test params check
	for (i = 0; i < MAX_DISP_NUM; i++) {
		camera_param->param[i] = NULL;
		if ((idu_idx & (i + 1))) {
			check_display_test_params(&params[i]);
			params[i].idu_id = i;
			params[i].ret = 0;
			ret = hb_disp_init_dev_cfg(i, params[i].vnode_cfg);
			camera_param->param[i] = &params[i];
			for (j = 0; j < MAX_PIPELINE; j++) {
				if (pipe_mask & (1 << j)) {
					params[i].pipe_id = j;
					pipe_mask = pipe_mask & (~(1 << j));
					disp_sample_dbg("pipe %d , mask %ld\n", j, pipe_mask);
					break;
				}
			}
		}
	}

	// initialize camera and vlow for loopback
	if (loop_back) {
		ret = camera_vflow_init_all(camera_param);
		if (ret < 0) {
			disp_sample_err("camera_vflow_init_all() error %d\n", ret);
			return ret;
		}
		camera_loopback_start(camera_param);
	}

	// idu feedback thread
	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (!(idu_idx & (i + 1))) {
			continue;
		}
		if (loop_back) {
			pthread_create(&params[i].thread_id, NULL, idu_feedback_loopback_work_func,
					(void *)(&params[i]));
		} else {
			pthread_create(&params[i].thread_id, NULL, idu_feedback_work_func,
					(void *)(&params[i]));
		}

	}

	if (loop_back) {
		signal(SIGINT, intHandler);

		while (((params[0].flow_end == 0) && (camera_param->param[0] != NULL)) ||
			((params[1].flow_end == 0) && (camera_param->param[1] != NULL))) {
			usleep(100000);
		}
	}


	if (loop_back) {
		pthread_join(camera_param->camera_start_thread_id, NULL);
		for (i = 0; i < MAX_DISP_NUM; i++) {
			if (camera_param->param[i] == NULL) {
				continue;
			}
			pthread_join(camera_param->param[i]->loop_thread_id, NULL);
		}
		hb_cam_deinit(0);
		hb_vio_deinit();
	}

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (!(idu_idx & (i + 1))) {
			continue;
		}
		pthread_join(params[i].thread_id, NULL);
		if (params[i].ret) {
			ret = params[i].ret;
		}
		hb_disp_close_id(params[i].idu_id);
	}

	return ret;
}

