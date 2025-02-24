#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#include "vio_test_utilities.h"
#include "hb_vio_interface.h"
#include "gdc_json_parser.h"
#include "hb_mem_mgr.h"
#include "vpm_test.h"
#include "cjson/cJSON.h"
#include "pr_comp.h"
#include "buf_info_convert.h"

#include "md5.h"

#ifdef ENABLE_HBPLAYER
#include "viomontor.h"
#define HBPLAYER_TEST_CFG_PATH "/app/bin/vps/vpm/cfg/vio_tool_cfg/vio_tool_server_lite.json"
#endif
#ifdef ENABLE_DISPLAY
#include "idu_interface.h"
#endif

static int act_height_custom = 0;
static int act_witdh_custom = 0;
static int pingpong_flag[MAX_PIPE] = { 0 };
#define MAX_ENCODER_INSTANCE 4

#ifdef ENABLE_CAMDIAG
extern int32_t hb_vin_get_status(uint32_t port, struct cam_statinfo *statinfo);
#endif

#define CUSTOM_CYLINDER 40

static inline unsigned long BITFIELD(const size_t x)
{
	return (x >= sizeof(unsigned long) * 8) ? (unsigned long)-1 : (BIT(x)) - 1;
}
#define BF_GET(y, start, len) (((y) >> (start)) & BITFIELD(len))

#define BF_PREP(x, start, len) (((x)&BITFIELD(len)) << (start))

int fb_exit[16] = { 0 };

#ifdef ENABLE_DISPLAY
int startIDU()
{
	int ret = 0;
	//    if (need_display == 1) {
	test_vio_info("display 0 init %s\n", idu_cfg_file);
	ret = hb_disp_init_dev_cfg(0, idu_cfg_file);
	if (ret) {
		test_vio_info("display 0 init fail\n");
		return -1;
	}
	//    }
	//    else
	//    {
	//        ret = hb_disp_init_dev_cfg(1, idu_cfg_file);
	//        if (ret) {
	//            test_vio_info("display 1 init fail\n");
	//            return -1;
	//        }
	//    }

	ret = hb_disp_layer_off(2);
	ret = hb_disp_layer_off(3);

	ret = hb_disp_layer_on(0);
	if (ret < 0) {
		test_vio_info("display layer on 0 fail, do display deinit.\n");
		hb_disp_close();
		return -1;
	}
	ret = hb_disp_layer_on(1);
	if (ret < 0) {
		test_vio_info("display layer on 1 fail, do display deinit.\n");
		hb_disp_close();
		return -1;
	}

	ret = hb_disp_start();
	if (ret < 0) {
		test_vio_info("display start fail, do display deinit.\n");
		hb_disp_close();
		return -1;
	}

	//ret = hb_disp_set_timing(&timing_1080p30);
	//if (ret < 0) {
	//    test_isp_info("set_timing failed, do display deinit.\n");
	//    hb_disp_close();
	//    return -1;
	//}

	test_vio_info("Success to start IDU.\n");
	return 0;
}

#endif

int display_frame_yuv(char *addr0_y, char *addr0_c, uint32_t addr0_y_size, uint32_t addr0_c_size)
{
	int32_t ret = 0;
	if (addr0_y == NULL || addr0_c == NULL) {
		test_vio_info("Null farme set.\n");
		return -1;
	}
#ifdef ENABLE_DISPLAY
	/* display */
	ret = hb_disp_check_video_bufaddr_valid(addr0_y_size + addr0_c_size, 0);
	if (ret) {
		test_vio_info(
			"The size of the image you want to display is inconsistent with the size of the layer channel buffer layer (%d) ret = %d\n",
			0, ret);
		return ret;
	}
	ret = hb_disp_set_video_bufaddr(addr0_y, addr0_c, NULL, NULL);
	if (ret < 0) {
		test_vio_info("set_video_bufaddr fail\n");
		return ret;
	}
	if (hb_disp_get_display_done() != 1) {
		test_vio_info("Warning:display isn't finished!\n");
		return ret;
	} else {
		test_vio_info("Send to IDU addr0_y %p size %u addr0_c %p size %u\n", addr0_y, addr0_y_size, addr0_c,
			      addr0_c_size);
	}
#endif
	return ret;
}

static uint32_t random_number_creator(uint32_t start, uint32_t end)
{
	struct timeval time_now = { 0 };
	gettimeofday(&time_now, NULL);
	srand(time_now.tv_usec);
	uint32_t result = 0;
	result = (rand() % (end - start + 1)) + start;

	return result;
}

static uint64_t vio_test_gettime_us(void)
{
	struct timespec tp;
	uint64_t timeTmp;

	(void)clock_gettime(CLOCK_MONOTONIC, &tp);
	timeTmp = (((uint64_t)tp.tv_sec * (uint64_t)TIME_CALCULATE_UNIT_1000000) +
		   ((uint64_t)tp.tv_nsec / (uint64_t)TIME_CALCULATE_UNIT_1000));

	return timeTmp;
}

static void vio_get_timeval(struct timeval *tv)
{
	struct timespec tp;
	uint64_t timeTmp;

	(void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp);
	tv->tv_sec = tp.tv_sec;
	tv->tv_usec = tp.tv_nsec / 1000l;

	return;
}

static void vpm_test_calculate_fps(int32_t startFlag, int32_t stopFlag, uint32_t pipe_id)
{
	static struct timeval startTime[HB_VIO_PIPELINE_MAX];
	static struct timeval endTime[HB_VIO_PIPELINE_MAX];
	static float frameCount[HB_VIO_PIPELINE_MAX] = { 0 };

	if (1 == startFlag) {
		(void)vio_get_timeval(&(startTime[pipe_id]));
		frameCount[pipe_id] = 0.0;
		test_vio_info("Pipe(%u)Time cost fps measure start\n", pipe_id); /*PRQA S 1035,1036*/
	} else if (1 == stopFlag) {
		(void)vio_get_timeval(&(endTime[pipe_id]));
		int64_t time_measure_gap = time_cost_ms(&(startTime[pipe_id]), &endTime[pipe_id]);
		float real_fps = 0.0;
		float real_gap = (float)time_measure_gap / 1000.0;

		real_fps = frameCount[pipe_id] / real_gap;
		test_vio_info(
			"Pipe(%u)Total time(%ld)ms Average fps %0.3f = frame count %0.1f in %0.3fs.\n", /*PRQA S 1035,1036*/
			pipe_id, time_measure_gap, real_fps, frameCount[pipe_id], real_gap);
		frameCount[pipe_id] = 0;
	} else {
		frameCount[pipe_id]++;
		//test_vio_info("Pipe(%u)fps measure ing %0.1f\n", pipe_id, frameCount[pipe_id]);/*PRQA S 1035,1036*/
	}
}

static uint32_t hist_sum(uint32_t *stats, uint32_t *f_stats)
{
	uint32_t full_sum = 0;
	uint32_t i = 0;
	for (i = 0; i < 1024; i++) {
		full_sum += stats[i];
		f_stats[i] = full_sum;
	}

	return full_sum;
}

static uint32_t hist_mean(uint32_t *stats)
{
	uint32_t full_mean = 0;
	uint32_t full_sum = 0;
	uint32_t i = 0;
	for (i = 0; i < 1024; i++) {
		full_mean += stats[i] * (i + 1);
		full_sum += stats[i];
	}
	if (full_sum) {
		full_mean = full_mean / full_sum;
	}

	return full_mean;
}

static uint32_t hist_get_index(uint32_t *stats, uint32_t cutoff, uint32_t *f_stats)
{
	uint32_t index = 0;
	uint32_t chist = 0;
	uint32_t i;
	for (i = 0; i < 1024; i++) {
		chist += f_stats[i];
		if (cutoff <= chist) {
			index = i;
			break;
		}
	}
	return index;
}

static uint32_t histogram_decode_bin(const uint16_t bin)
{
	const size_t shift = BF_GET(bin, 12, 4);
	const uint32_t data = BF_GET(bin, 0, 12);
	return shift ? (data | 0x1000) << (shift - 1) : data;
}

int32_t check_awb_statistics(uint32_t pipe_id, uint32_t frameid, void *awb_ptr, const char *func_mode)
{
	int32_t i = 0;
	uint32_t rg_mean = 0;
	uint32_t bg_mean = 0;
	uint32_t count = 0;
	struct _awb_stats_info_s awb_s;

	uint32_t *p = (uint32_t *)awb_ptr;
	for (i = 0; i < 225; i++) {
		awb_s.stats[i].u16Rg = ((p[i * 2] & 0xfff));
		awb_s.stats[i].u16Bg = (((p[i * 2] >> 16) & 0xfff));
		awb_s.stats[i].u32Sum = p[i * 2 + 1];
	}

	for (i = 0; i < 225; i++) {
		if (awb_s.stats[i].u32Sum) {
			rg_mean += awb_s.stats[i].u16Rg;
			bg_mean += awb_s.stats[i].u16Bg;
			count = count + 1;
		}
	}

	if (count) {
		rg_mean = rg_mean / count;
		bg_mean = bg_mean / count;
	}
	test_vio_info("pipe(%d) frameid(%d) func_mode %s rg_mean=%d\n", pipe_id, frameid, func_mode, rg_mean);
	test_vio_info("pipe(%d) frameid(%d) func_mode %s bg_mean=%d\n", pipe_id, frameid, func_mode, bg_mean);
	return 0;
}

int32_t check_ae_statistics(uint32_t pipe_id, uint32_t frameid, void *ae_ptr, const char *func_mode)
{
	int32_t ret = 0;
	uint32_t *p = NULL;
	uint32_t i = 0;
	uint32_t index = 0;
	uint32_t full_sum = 0;
	uint32_t full_mean = 0;
	uint32_t f_stats[1024];
	struct _ae_stats_info_s ae_s;

	p = (uint32_t *)ae_ptr;
	for (i = 0; i < 512; i++) {
		const uint32_t data = p[i];
		ae_s.stats[i * 2] = histogram_decode_bin(BF_GET(data, 0, 16));
		ae_s.stats[i * 2 + 1] = histogram_decode_bin(BF_GET(data, 16, 16));
	}
	full_sum = hist_sum(ae_s.stats, f_stats);
	full_mean = hist_mean(ae_s.stats);

	test_vio_info("pipe(%d) frameid(%d) func_mode %s full_sum=%d\n", pipe_id, frameid, func_mode, full_sum);
	test_vio_info("pipe(%d) frameid(%d) func_mode %s full_mean=%d\n", pipe_id, frameid, func_mode, full_mean);
	return 0;
}

int32_t check_ae_info(uint32_t pipe_id, uint32_t frameid, ae_info_t *info1)
{
	int32_t ret = 0;
	if (info1->again > 255 || info1->dgain > 255 || info1->ispgain > 255 || info1->sys_exposure > 0x7FFFFFF) {
		test_vio_info("pipe(%d) frameid(%d) fail again=%u dgain=%u ispgain=%u sys_exposure=%u\n", pipe_id,
			      frameid, info1->again, info1->dgain, info1->ispgain, info1->sys_exposure);
		ret = -1;
		return ret;
	}
	if (info1->ae_exposure < 1 || info1->status_info_exp_log2 < 1 || info1->cur_lux < 1) {
		test_vio_info("pipe(%d) frameid(%d) warning ae_exposure=%u status_info_exp_log2=%u cur_lux=%u\n",
			      pipe_id, frameid, info1->ae_exposure, info1->status_info_exp_log2, info1->cur_lux);
	}
	test_vio_info(
		"pipe(%d) frameid(%d) ae_exposure=%u again=%u dgain=%u ispgain=%u sys_exposure=%u status_info_exp_log2=%u cur_lux=%u\n",
		pipe_id, frameid, info1->ae_exposure, info1->again, info1->dgain, info1->ispgain, info1->sys_exposure,
		info1->status_info_exp_log2, info1->cur_lux);

	return ret;
}

int32_t check_awb_info(uint32_t pipe_id, uint32_t frameid, awb_info_t *info1)
{
	int32_t ret = 0;
	if (info1->rgain > 65535 || info1->bgain > 65535 || info1->cct > 65535) {
		test_vio_info("pipe(%d) fail rgain=%u bgain=%u cct=%u\n", pipe_id, info1->rgain, info1->bgain,
			      info1->cct);
		ret = -1;
		return ret;
	}
	test_vio_info("pipe(%d) frameid(%d) rgain=%u bgain=%u cct=%u\n", pipe_id, frameid, info1->rgain, info1->bgain,
		      info1->cct);
	return ret;
}

int32_t calc_md5(void *data_src, char *data_dest, uint32_t read_len)
{
	int i;
	unsigned char decrypt[16] = { 0 };
	char decrypt32[32] = { 0 };
	char temp[16] = { 0 };
	MD5_CTX md5;

	MD5Init(&md5);
	MD5Update(&md5, (unsigned char *)data_src, read_len);

	MD5Final(&md5, decrypt);

	for (i = 0; i < 16; i++) {
		sprintf(temp, "%02x", decrypt[i]);
		strcat(decrypt32, temp);
	}
	strcpy(data_dest, decrypt32);

	return 0;
}

void vio_test_utils_log_warpper(vio_test_log_level_e level, const char *format, ...)
{
	va_list ptr;
	char logBuf[MAX_VIO_TEST_LARGE_PRINT_LENGTH] = { 0 };
	char secPrefix[MAX_VIO_TEST_PRINT_LENGTH] = { 0 };

	if (level >= MAX_VIO_TESTLOG_LEVEL)
		return;

	(void)snprintf(secPrefix, MAX_VIO_TEST_PRINT_LENGTH, "[%.6lf]",
		       (float)vio_test_gettime_us() / TIME_CALCULATE_UNIT_FLOAT_1000000); /*PRQA S 5209*/

	va_start(ptr, format); /*PRQA S 0315*/
	(void)vsnprintf(logBuf, MAX_VIO_TEST_LARGE_PRINT_LENGTH, format, ptr);
	va_end(ptr);

	switch (level) {
	case VIO_TEST_INFO:
		(void)ALOGI("%s [VIO_TEST] [pid=%u] INFO %s\n", secPrefix, getpid(), logBuf);
		//		(void)printf("%s [VIO_TEST] [pid=%u] INFO %s\n", secPrefix, getpid(), logBuf);
		break;
	case VIO_TEST_DEBUG:
		(void)ALOGD("%s [VIO_TEST] [pid=%u] FUNC %s\n", secPrefix, getpid(), logBuf);
		(void)printf("%s [VIO_TEST] [pid=%u] FUNC %s\n", secPrefix, getpid(), logBuf);
		break;
	case VIO_TEST_BAD:
		(void)ALOGE("%s [VIO_TEST] [pid=%u] BAD %s\n", secPrefix, getpid(), logBuf);
		//bad 双打，控制台也输出，警示错误
		(void)printf("%s [VIO_TEST] [pid=%u] BAD %s\n", secPrefix, getpid(), logBuf);
		break;

	default:
		(void)ALOGD("\n%s[%d] [TESTCASE] info: %s%s\n", __func__, __LINE__, secPrefix, logBuf);
		break;
	}
}

int64_t vio_test_utils_get_cost_time_ms(const struct timeval *start, const struct timeval *end)
{
	int64_t time_ms;
	time_ms = (int64_t)(((end->tv_sec * TIME_CALCULATE_UNIT_1000) + (end->tv_usec / TIME_CALCULATE_UNIT_1000)) -
			    ((start->tv_sec * TIME_CALCULATE_UNIT_1000) + (start->tv_usec / TIME_CALCULATE_UNIT_1000)));
	return time_ms;
}

int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		test_vio_info("open(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size + size1);
	test_vio_info("malloc buffer %s.\n", "dumpToFile2plane");
	if (buffer == NULL) {
		test_vio_info("ERR:malloc file");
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
	if (buffer) {
		free(buffer);
		test_vio_info("free buffer %s.\n", "dumpToFile2plane");
	}
	test_vio_info("DEBUG:filedump(%s, size(%d) is successed!!\n", filename, size);

	return 0;
}

static int vio_buf_dump(char *filename, hb_vio_buffer_t *buf)
{
	FILE *fd;
	image_info_t *img;
	address_info_t *addr;
	uint64_t size = 0U;
	char *buffer;
	uint32_t i;

	if (!buf || !filename)
		return -1;

	img = &buf->img_info;
	addr = &buf->img_addr;

	for (i = 0; i < img->planeCount; i++) {
		size += img->size[i];
	}
	if (size == 0U) {
		return 0;
	}

	buffer = (char *)malloc(size);
	if (buffer == NULL) {
		test_vio_bad("**** dump %s malloc fialed", filename);
		return -1;
	}

	fd = fopen(filename, "w+");
	if (fd == NULL) {
		test_vio_bad("**** dump %s open fialed", filename);
		free(buffer);
		return -1;
	}

	size = 0;
	for (i = 0; i < img->planeCount; i++) {
		memcpy(&buffer[size], addr->addr[i], img->size[i]);
		size += img->size[i];
	}

	fflush(stdout);
	fwrite(buffer, 1, size, fd);
	fflush(fd);

	fclose(fd);
	free(buffer);

	test_vio_info("#### dump %s size %ld done\n", filename, size);
	return 0;
}

int dumpToFile(char *filename, char *srcBuf, unsigned int size)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		test_vio_info("ERRopen(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size);
	test_vio_info("malloc buffer %s.\n", "dumpToFile");
	if (buffer == NULL) {
		test_vio_info(":malloc file");
		fclose(yuvFd);
		return -1;
	}

	memcpy(buffer, srcBuf, size);

	fflush(stdout);

	fwrite(buffer, 1, size, yuvFd);

	fflush(yuvFd);

	if (yuvFd)
		fclose(yuvFd);
	if (buffer) {
		free(buffer);
		test_vio_info("free buffer %s.\n", "dumpToFile");
	}
	test_vio_info("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}

int PymDumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1, int width,
			int height, int stride)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;
	int i = 0;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		test_vio_bad("open(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size + size1);
	test_vio_info("malloc buffer %s.\n", "PymDumpToFile2plane");
	if (buffer == NULL) {
		test_vio_bad("ERR:malloc file");
		fclose(yuvFd);
		return -1;
	}

	if (stride == width) {
		memcpy(buffer, srcBuf, size);
		memcpy(buffer + size, srcBuf1, size1);
	} else {
		//jump over stride - width Y
		for (i = 0; i < height; i++) {
			memcpy(buffer + i * width, srcBuf + i * stride, width);
		}

		//jump over stride - width UV
		for (i = 0; i < height / 2; i++) {
			memcpy(buffer + size + i * width, srcBuf1 + i * stride, width);
		}
	}

	fflush(stdout);

	fwrite(buffer, 1, size + size1, yuvFd);

	fflush(yuvFd);

	if (yuvFd)
		fclose(yuvFd);
	if (buffer) {
		free(buffer);
		test_vio_info("free buffer %s.\n", "PymDumpToFile2plane");
	}

	test_vio_info("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}

int read_yuv420_file(const char *filename, char *addr0, char *addr1, uint32_t y_size)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		test_vio_bad("ERR(%s):null param.\n", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");
	char *buffer = NULL;

	if (Fd == NULL) {
		test_vio_bad("ERR(%s):open(%s) fail\n", __func__, filename);
		return -1;
	}

	buffer = (char *)malloc(y_size + y_size / 2);
	test_vio_info("malloc buffer %s.\n", "read_yuv420_file");
	if (fread(buffer, 1, y_size, Fd) != y_size) {
		test_vio_bad("read bin(%s) to addr fail\n", filename);
		return -1;
	}

	if (fread(buffer + y_size, 1, y_size / 2, Fd) != y_size / 2) {
		test_vio_bad("read bin(%s) to addr fail\n", filename);
		return -1;
	}

	memcpy(addr0, buffer, y_size);
	memcpy(addr1, buffer + y_size, y_size / 2);

	fflush(Fd);

	if (Fd)
		fclose(Fd);
	if (buffer) {
		free(buffer);
		test_vio_info("free buffer %s.\n", "read_yuv420_file");
	}

	test_vio_info("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
	return 0;
}

int adv_user_gdc_cfg_bin_gen(const char *layout_file, char *config_file, void **cfg_buf, uint64_t *config_size)
{
	int ret = 0;
	window_t *windows = NULL;
	uint32_t wnd_num = 0;
	param_t gdc_param;

	FILE *f = fopen(layout_file, "r");
	if (!f) {
		test_vio_bad("Can't open transfo para file %s\n", layout_file);
		return -1;
	}

	fseek(f, 0, SEEK_END);
	size_t json_sz = ftell(f);
	char *json = (char *)malloc(json_sz + 1);
	rewind(f);
	json[fread(json, sizeof(char), json_sz, f)] = 0;
	fclose(f);

	memset(&gdc_param, 0, sizeof(gdc_param));

	if (gdc_parse_json(json, &gdc_param, &windows, &wnd_num)) {
		test_vio_bad("ERROR: Can't process json\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	free(json);
	json = NULL;

	if (gdc_param.format == FMT_UNKNOWN) {
		test_vio_bad("Can't process json: unknown frame format.\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	if (wnd_num == 0) {
		test_vio_bad("Warning: no windows are specified.\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	ret = hb_vio_gen_gdc_cfg(&gdc_param, windows, wnd_num, cfg_buf, config_size);

	if (ret == 0 && config_file != NULL) {
		FILE *f = fopen(config_file, "wb");
		if (f != NULL) {
			fwrite(*cfg_buf, sizeof(char), *config_size, f);
			fclose(f);
		}
	}
	test_vio_info("gdc gen cfg_buf %p, size %lu \n", *cfg_buf, *config_size);
	gdc_parse_json_clean(&windows, wnd_num);
	return ret;
}

int gdc_cfg_bin_gen(char *layout_file, char *config_file, uint64_t *config_size)
{
	int ret = 0;
	window_t *windows = NULL;
	uint32_t wnd_num = 0;
	param_t gdc_param;

	// Open input configuration file
	FILE *f = fopen(layout_file, "r");
	if (!f) {
		test_vio_bad("Can't open transfer para file %s\n", layout_file);
		return -1;
	}

	fseek(f, 0, SEEK_END);
	size_t json_sz = ftell(f);
	char *json = (char *)malloc(json_sz + 1);
	test_vio_info("malloc buffer %s.\n", "gdc_cfg_bin_gen");
	rewind(f);
	json[fread(json, sizeof(char), json_sz, f)] = 0;
	fclose(f);

	// Parse input configuration and extract transformation
	// and input/output window information
	memset(&gdc_param, 0, sizeof(gdc_param));

	if (gdc_parse_json(json, &gdc_param, &windows, &wnd_num)) {
		test_vio_bad("ERROR: Can't process json\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	act_height_custom = gdc_param.out.h;
	act_witdh_custom = gdc_param.out.w;
	free(json);
	test_vio_info("free buffer %s.\n", "gdc_cfg_bin_gen");
	json = NULL;

	if (gdc_param.format == FMT_UNKNOWN) {
		test_vio_bad("Can't process json: unknown frame format.\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	if (wnd_num == 0) {
		test_vio_bad("Warning: no windows are specified.\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	ret = hb_vio_gen_gdc_cfg(&gdc_param, windows, wnd_num, &g_config_buffer, config_size);

	if (ret == 0 && config_file != NULL) {
		// Write binary sequence to output file
		FILE *f = fopen(config_file, "wb");
		if (f != NULL) {
			fwrite(g_config_buffer, sizeof(char), *config_size, f);
			fclose(f);
		}
	}
	test_vio_info("gdc gen cfg_buf %p, size %lu \n", g_config_buffer, *config_size);
	gdc_parse_json_clean(&windows, wnd_num);
	return ret;
}

static int gdc_cfg_bin_update(uint32_t pipe_id, char *layout_file, int is_gdc_opt)
{
	int ret = 0;
	uint64_t config_size = 0;
	char gdc_bin_name[256] = { 0 };
	// snprintf(gdc_bin_name, sizeof(gdc_bin_name), "./pipe%u_gdc.bin", pipe_id);
	snprintf(gdc_bin_name, sizeof(gdc_bin_name), "./gdc.bin");
	ret = gdc_cfg_bin_gen(layout_file, gdc_bin_name, &config_size);

	if (ret == 0) {
		test_vio_info("pipe(%u) cfg_buf(%p) size(%lu)\n", pipe_id, g_config_buffer, config_size);
		if (is_gdc_opt == 1) {
			ret = hb_vio_set_gdc_cfg_opt(pipe_id, 0, g_config_buffer, config_size);
		} else {
			ret = hb_vio_set_gdc_cfg(pipe_id, g_config_buffer, config_size);
		}
		if (g_config_buffer) {
			hb_vio_free_gdc_cfg(g_config_buffer);
			test_vio_info("free config_buf %p size(%lu)\n", g_config_buffer, config_size);
			g_config_buffer = NULL;
		}
		if (ret < 0) {
			test_vio_bad("gdc cfg bin set failed.\n");
			return -1;
		}
	} else {
		test_vio_bad("gdc cfg bin gen failed.\n");
		return -1;
	}
	test_vio_info("pipe(%u)gdc bin update done.File %s size %lu\n", pipe_id, layout_file, config_size);
	return ret;
}

void init_src_buf(int pipe_id, int src_width, int src_height, hb_vio_buffer_t *src_buf)
{
	int src_size = src_width * src_height;
	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	char src_pic_file[256];
	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_DMA | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

	hb_mem_alloc_com_buf(src_size, alloc_flags, &hb_common_buf);
	src_buf->img_info.pipeline_id = pipe_id;
	src_buf->img_addr.width = src_width;
	src_buf->img_addr.stride_size = src_width;
	src_buf->img_addr.height = src_height;
	src_buf->img_info.planeCount = 2;
	src_buf->img_addr.addr[0] = (char *)hb_common_buf.virt_addr;
	src_buf->img_addr.paddr[0] = hb_common_buf.phys_addr;
	src_buf->img_info.size[0] = src_size;

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
	hb_mem_alloc_com_buf(src_size / 2, alloc_flags, &hb_common_buf);
	src_buf->img_addr.addr[1] = (char *)hb_common_buf.virt_addr;
	src_buf->img_addr.paddr[1] = hb_common_buf.phys_addr;
	src_buf->img_info.size[1] = src_size / 2;
	src_size = src_buf->img_addr.stride_size * src_buf->img_addr.height;

	snprintf(src_pic_file, sizeof(src_pic_file), "fb_adv_user_%dp_0.yuv", src_height);

	read_yuv420_file(src_pic_file, src_buf->img_addr.addr[0], src_buf->img_addr.addr[1], src_size);
}

void init_dst_gdc_buf(int pipe_id, char *layout_cfg_file, gdc_config_t *gdc_cfg, hb_vio_buffer_t *dst_buf,
		      void **gdc_cfg_vaddr)
{
	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	int dst_size = gdc_cfg->output_height * gdc_cfg->output_width;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;

	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_DMA | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
	hb_mem_alloc_com_buf(dst_size, alloc_flags, &hb_common_buf);
	dst_buf->img_info.pipeline_id = pipe_id;
	dst_buf->img_addr.width = gdc_cfg->output_width;
	dst_buf->img_addr.stride_size = gdc_cfg->output_stride;
	dst_buf->img_addr.height = gdc_cfg->output_height;
	dst_buf->img_info.planeCount = 2;
	dst_buf->img_addr.addr[0] = (char *)hb_common_buf.virt_addr;
	dst_buf->img_addr.paddr[0] = hb_common_buf.phys_addr;
	dst_buf->img_info.size[0] = dst_size;

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
	hb_mem_alloc_com_buf(dst_size / 2, alloc_flags, &hb_common_buf);
	dst_buf->img_addr.addr[1] = (char *)hb_common_buf.virt_addr;
	dst_buf->img_addr.paddr[1] = hb_common_buf.phys_addr;
	dst_buf->img_info.size[1] = dst_size / 2;
	adv_user_gdc_cfg_bin_gen(layout_cfg_file, NULL, (void **)&cfg_buf, &config_size);
	gdc_cfg->config_size = config_size;

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
	hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf);
	*gdc_cfg_vaddr = hb_common_buf.virt_addr;
	gdc_cfg->config_addr = hb_common_buf.phys_addr;
	memcpy(*gdc_cfg_vaddr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size);
	hb_vio_free_gdc_cfg(cfg_buf);
}

int vio_cam_start(int vio_pipe_mask, int cam_port_mask, uint cam_index, char *vio_cfg, char *cam_cfg, int need_codec)
{
	int ret = 0;
	if (cam_start_all == 1) {
		ret = hb_cam_start_all();
		if (ret != 0) {
			test_vio_bad("hb_cam_start_all() failed... ret=%d", ret);
			goto api_err;
		}
		test_vio_info("hb_cam_start_all() ok... ret=%d", ret);
	} else {
		for (int i = 0; i < MAX_PIPE; i++) {
			if (cam_port_mask & BIT(i)) {
				ret = hb_cam_start(i);
				if (ret != 0) {
					test_vio_bad("hb_cam_start(%d) failed... ret=%d", i, ret);
					goto api_err;
				}
				test_vio_info("hb_cam_start(%d) ok... ret=%d", i, ret);
			}
		}
	}
	test_vio_info("vio & cam init & start ok...");
//    if (need_codec > 0) {
//        for (uint32_t encIdx = 0; encIdx < MAX_PIPE; encIdx++) {
//            if (!(need_codec & BIT(encIdx))) {
//                    continue;
//                }
//            test_vio_info("startEncoder ... pipe=%d", encIdx);
//            memset(&mEncoderMRTestCtx[encIdx], 0x00, sizeof(mEncoderMRTestCtx[encIdx]));
//            memset(&mEncoderCtx[encIdx], 0x00, sizeof(mEncoderCtx[encIdx]));
//            mEncoderMRTestCtx[encIdx].encCtx = &mEncoderCtx[encIdx];
//            mEncoderMRTestCtx[encIdx].terminate = 0;
//            mEncoderMRTestCtx[encIdx].error = 0;
//            mEncoderMRTestCtx[encIdx].video_output_prefix = "./";
//            mEncoderMRTestCtx[encIdx].duration = -1 * 1000;
//            mEncoderMRTestCtx[encIdx].pipeline = encIdx; //mEncoderPipeline[encIdx];
//            mEncoderMRTestCtx[encIdx].channel_id = HB_VIO_PYM_DATA_V2;
//            mEncoderMRTestCtx[encIdx].testCameraRotate = 0;
//            mEncoderMRTestCtx[encIdx].layer_idx = 0;
//            mEncoderMRTestCtx[encIdx].testCodec = 0;
//            mEncoderMRTestCtx[encIdx].debugWriteEncoderFile = 0;
//            ret = hb_cam_get_fps(0, &mEncoderMRTestCtx[encIdx].fps);
//            if (ret < 0) {
//                mEncoderMRTestCtx[encIdx].fps = 30;
//                test_vio_bad("Failed to get camera fps. Using %u fps.\n",
//                    mEncoderMRTestCtx[encIdx].fps);
//            }
//            ret = startEncodec(&mEncoderMRTestCtx[encIdx]);
//            if (ret < 0) {
//                test_vio_bad("Failed to start encordec[%d].\n", encIdx);
//                mEncoderMRTestCtx[encIdx].terminate = 1;
//                mEncoderMRTestCtx[encIdx].error = 1;
//                goto api_err;
//            }
//            if (startVideoProcess(&mEncoderMRTestCtx[encIdx]) < 0) {
//                test_vio_bad("Failed to start video process[%d].\n", encIdx);
//                mEncoderMRTestCtx[encIdx].error = 1;
//                mEncoderMRTestCtx[encIdx].terminate = 1;
//            }
//            usleep(10 * 1000);
//        }
//    }
#ifdef ENABLE_DISPLAY
	ret = startIDU();
	if (ret) {
		goto api_err;
	}
#endif
	return 0;
api_err:
	for (int i = 0; i < MAX_PIPE; i++) {
		if (cam_port_mask & BIT(i)) {
			hb_cam_stop(i);
		}
	}
	return ret;
}

int vio_pipe_start(int vio_pipe_mask, int cam_port_mask, uint cam_index, char *vio_cfg, char *cam_cfg)
{
	int ret = 0;
	if (cam_vio_init == 0) {
		if (need_start_vio) {
			ret = hb_vio_init(vio_cfg);
			if (ret != 0) {
				test_vio_bad("hb_vio_init(%s) failed... ret=%d", vio_cfg, ret);
				goto api_err;
			}
			test_vio_info("hb_vio_init(%s) ok... ret=%d", vio_cfg, ret);
		}

		if (cam_port_mask > 0) {
			ret = hb_cam_init(cam_index, cam_cfg);
			if (ret != 0) {
				test_vio_bad("hb_cam_init(%d, %s) failed... ret=%d", cam_index, cam_cfg, ret);
				goto api_err;
			}
			test_vio_info("hb_cam_init(%d, %s) ok... ret=%d", cam_index, cam_cfg, ret);
		}
	} else {
		if (cam_port_mask > 0) {
			ret = hb_cam_init(cam_index, cam_cfg);
			if (ret != 0) {
				test_vio_bad("hb_cam_init(%d, %s) failed... ret=%d", cam_index, cam_cfg, ret);
				goto api_err;
			}
			test_vio_info("hb_cam_init(%d, %s) ok... ret=%d", cam_index, cam_cfg, ret);
		}

		if (need_start_vio) {
			ret = hb_vio_init(vio_cfg);
			if (ret != 0) {
				test_vio_bad("hb_vio_init(%s) failed... ret=%d", vio_cfg, ret);
				goto api_err;
			}
			test_vio_info("hb_vio_init(%s) ok... ret=%d", vio_cfg, ret);
		}
	}

	if (get_frame_num) {
		get_pym_expected_buf_num(vio_cfg);
	}

	char gdc_cfg_file[512] = { 0 };
	char gdc_mode[256] = { 0 };

	if ((gdc_pipe_mask > 0) && (gdc_api_test < 2)) {
		if (gdc_pipe_id >= 0) {
			test_vio_info("begin to gdc_cfg_bin_update");
			memset(gdc_mode, 0, sizeof(gdc_mode));
			switch (gdc_cfg[gdc_pipe_id]) {
			case PANORAMIC:
				memcpy(gdc_mode, "panoramic", sizeof(gdc_mode));
				break;
			case STEREOGRAPHIC:
				memcpy(gdc_mode, "stereographic", sizeof(gdc_mode));
				break;
			case UNIVERSAL:
				memcpy(gdc_mode, "universal", sizeof(gdc_mode));
				break;
			case CUSTOM:
				memcpy(gdc_mode, "custom", sizeof(gdc_mode));
				break;
			case AFFINE:
				memcpy(gdc_mode, "affine", sizeof(gdc_mode));
				break;
			case DEWARP_KEYSTONE:
				memcpy(gdc_mode, "dewarp_keystone", sizeof(gdc_mode));
				break;
			case CUSTOM_CYLINDER:
				memcpy(gdc_mode, "custom_cylinder", sizeof(gdc_mode));
				break;
			default:
				test_vio_bad("pipe %d Unsupport gdc_mode %d , use affine instead", gdc_pipe_id,
					     gdc_cfg[gdc_pipe_id]);
				memcpy(gdc_mode, "affine", sizeof(gdc_mode));
				break;
			}
			snprintf(gdc_cfg_file, sizeof(gdc_cfg_file), "%dp_%d_%s.json", pipe_width[gdc_pipe_id],
				 gdc_rotate[gdc_pipe_id], gdc_mode);

			test_vio_info("gdc_rotate=%d, gdc_cfg=%s", gdc_rotate[gdc_pipe_id], gdc_cfg_file);
			ret = gdc_cfg_bin_update(gdc_pipe_id, gdc_cfg_file, is_gdc_opt[gdc_pipe_id]);
			if (ret < 0) {
				test_vio_bad("gdc_cfg_bin_update failed\n");
				return -1;
			} else {
				test_vio_info("gdc_cfg_bin_update success");
			}
		} else {
			for (int i = 0; i < MAX_PIPE; i++) {
				if (gdc_pipe_mask & BIT(i)) {
					test_vio_info("begin to gdc_cfg_bin_update");
					memset(gdc_mode, 0, sizeof(gdc_mode));
					switch (gdc_cfg[i]) {
					case PANORAMIC:
						memcpy(gdc_mode, "panoramic", sizeof(gdc_mode));
						break;
					case STEREOGRAPHIC:
						memcpy(gdc_mode, "stereographic", sizeof(gdc_mode));
						break;
					case UNIVERSAL:
						memcpy(gdc_mode, "universal", sizeof(gdc_mode));
						break;
					case CUSTOM:
						memcpy(gdc_mode, "custom", sizeof(gdc_mode));
						break;
					case AFFINE:
						memcpy(gdc_mode, "affine", sizeof(gdc_mode));
						break;
					case DEWARP_KEYSTONE:
						memcpy(gdc_mode, "dewarp_keystone", sizeof(gdc_mode));
						break;
					case CUSTOM_CYLINDER:
						memcpy(gdc_mode, "custom_cylinder", sizeof(gdc_mode));
						break;
					default:
						test_vio_bad("pipe %d Unsupport gdc_mode %d , use affine instead", i,
							     gdc_cfg[i]);
						memcpy(gdc_mode, "affine", sizeof(gdc_mode));
						break;
					}
					snprintf(gdc_cfg_file, sizeof(gdc_cfg_file), "%dp_%d_%s.json", pipe_width[i],
						 gdc_rotate[i], gdc_mode);

					test_vio_info("gdc_rotate=%d, gdc_cfg=%s", gdc_rotate[i], gdc_cfg_file);
					ret = gdc_cfg_bin_update(i, gdc_cfg_file, is_gdc_opt[i]);
					if (ret < 0) {
						test_vio_bad("gdc_cfg_bin_update failed\n");
						return -1;
					} else {
						test_vio_info("gdc_cfg_bin_update success");
					}
				}
			}
		}
	}

	int temp1 = 0;
	int temp2 = 0;
	if (need_start_vio) {
		for (int i = 0; i < MAX_PIPE; i++) {
			if (vio_pipe_mask & BIT(i)) {
				ret = hb_vio_start_pipeline(i);
				if (ret != 0) {
					test_vio_bad("hb_vio_start_pipeline(%d) failed... ret=%d", i, ret);
					goto api_err;
				}
				if (get_param == 1) {
					print_img_info(i, HB_VIO_ISP_IMG_INFO);
					print_img_info(i, HB_VIO_PYM_V3_IMG_INFO);
				}

				test_vio_info("hb_vio_start_pipeline(%d) ok... ret=%d", i, ret);
				if (set_fps_ctrl_num[temp1] != -1) {
					ret = hb_cam_set_fps_ctrl(set_fps_ctrl_num[temp1] - 1, 1,
								  set_fps_ctrl_in[temp2], set_fps_ctrl_out[temp2]);
					temp1++;
					temp2++;
					if (ret != 0) {
						test_vio_bad("hb_cam_set_fps_ctrl(%d)@@@@@@@@@@ failed... ret=%d", i,
							     ret);
						goto api_err;
					}
				}
			}
		}
	}

#ifdef ENABLE_CAMDIAG
	if (enable_diag_inject == 1) {
		ret = cam_diag_inject_start();
		if (ret != 0) {
			test_vio_bad("Cam diag thread create failed! ret = %d", ret);
		}
	}
#endif

#ifdef ENABLE_HBPLAYER
	if (hb_player_enable) {
		vio_montor_start_lite(HBPLAYER_TEST_CFG_PATH);
	}
#endif

	return ret;

api_err:
	for (int i = 0; i < MAX_PIPE; i++) {
		if (vio_pipe_mask & BIT(i)) {
			hb_vio_stop_pipeline(i);
		}
	}
	if (cam_port_mask != 0) {
		hb_cam_deinit(cam_index);
	}
	if (need_start_vio) {
		hb_vio_deinit();
	}

	return ret;
}

int vio_cam_stop(int vio_pipe_mask, int cam_port_mask, uint cam_index, int need_codec)
{
	int ret = 0;
	//    if (need_codec > 0) {
	//        for (uint32_t encIdx = 0; encIdx < MAX_PIPE; encIdx++) {
	//            if (need_codec & BIT(encIdx)) {
	//                mEncoderMRTestCtx[encIdx].terminate = 1;
	//                ret = stopVideoProcess(&mEncoderMRTestCtx[encIdx]);
	//                if (ret < 0) {
	//                    test_vio_bad("Failed to stop video process[%d].\n", encIdx);
	//                    mMRTestCtx.error = 1;
	//                }
	//                ret = stopEncoder(&mEncoderMRTestCtx[encIdx]);
	//                if (ret < 0) {
	//                    test_vio_bad("Failed to stop encoder[%d].\n", encIdx);
	//                    mMRTestCtx.error = 1;
	//                }
	//            }

	//        }
	//    }
	if (cam_start_all == 1) {
		ret = hb_cam_stop_all();
		if (ret != 0) {
			test_vio_bad("hb_cam_stop_all failed... ret=%d", ret);
		}
	} else {
		for (int i = 0; i < MAX_PIPE; i++) {
			if (cam_port_mask & BIT(i)) {
				ret += hb_cam_stop(i);
				if (ret != 0) {
					test_vio_bad("hb_cam_stop(%d) failed... ret=%d", i, ret);
				} else {
					test_vio_info("hb_cam_stop(%d) success", i);
				}
			}
		}
	}
	//    if (cam_port_mask != 0) {
	//        ret += hb_cam_deinit(cam_index);
	//        if (ret != 0) {
	//            test_vio_bad("hb_cam_deinit failed... ret=%d", ret);
	//        }
	//    }
#ifdef ENABLE_DISPLAY
	hb_disp_close();
	test_vio_info("display stop success");
#endif

	return ret;
}

int vio_pipe_stop(int vio_pipe_mask, int cam_port_mask, uint cam_index)
{
	int ret = 0;
#ifdef ENABLE_CAMDIAG
	if (enable_diag_inject == 1) {
		cam_diag_inject_stop();
	}
#endif

	for (int i = 0; i < MAX_PIPE; i++) {
		if (vio_pipe_mask & BIT(i)) {
			ret += hb_vio_stop_pipeline(i);
			if (ret != 0) {
				test_vio_bad("hb_vio_stop_pipeline(%d) failed... ret=%d", i, ret);
			} else {
				test_vio_info("hb_vio_stop_pipeline(%d) success", i);
			}
		}
	}

	ret += hb_vio_deinit();
	if (ret != 0) {
		test_vio_bad("hb_vio_deinit failed... ret=%d", ret);
	}

#ifdef ENABLE_HBPLAYER
	if (hb_player_enable) {
		vio_montor_stop_lite();
	}
#endif

	return ret;
}

static void prepare_gdc_config(int pipe_id, gdc_config_t *gdc_user_config, char *layout_config_file)
{
	int gdc_src_width = 0;
	int gdc_src_height = 0;
	char gdc_mode[256] = { 0 };
	if ((gdc_input_width[pipe_id] == 0) || (gdc_input_height[pipe_id] == 0)) {
		switch (pipe_width[pipe_id]) {
		case 720:
			gdc_src_width = 1280;
			gdc_src_height = 720;
			break;
		case 1080:
			gdc_src_width = 1920;
			gdc_src_height = 1080;
			break;
		case 1280:
			gdc_src_width = 2048;
			gdc_src_height = 1280;
			break;
		case 2160:
			gdc_src_width = 3840;
			gdc_src_height = 2160;
			break;
		default:
			break;
		}
	} else {
		gdc_src_width = gdc_input_width[pipe_id];
		gdc_src_height = gdc_input_height[pipe_id];
	}

	gdc_user_config->input_width = gdc_src_width;
	gdc_user_config->input_height = gdc_src_height;
	gdc_user_config->input_stride = gdc_src_width;
	gdc_user_config->div_width = 0;
	gdc_user_config->div_height = 0;
	gdc_user_config->sequential_mode = 0;
	gdc_user_config->total_planes = 2;
	if ((gdc_output_width[pipe_id] == 0) || (gdc_output_height[pipe_id] == 0)) {
		if ((gdc_rotate[pipe_id] == 0) || (gdc_rotate[pipe_id] == 180)) {
			gdc_user_config->output_width = gdc_src_width;
			gdc_user_config->output_height = gdc_src_height;
			gdc_user_config->output_stride = gdc_src_width;
		} else {
			if (gdc_src_height == 1080) {
				gdc_user_config->output_width = 1088;
				gdc_user_config->output_height = 1920;
				gdc_user_config->output_stride = 1088;
			} else {
				gdc_user_config->output_width = gdc_src_height;
				gdc_user_config->output_height = gdc_src_width;
				gdc_user_config->output_stride = gdc_src_height;
			}
		}

	} else {
		gdc_user_config->output_width = gdc_output_width[pipe_id];
		gdc_user_config->output_height = gdc_output_height[pipe_id];
		gdc_user_config->output_stride = gdc_output_width[pipe_id];
	}

	memset(gdc_mode, 0, sizeof(gdc_mode));
	memset(layout_config_file, 0, 300);
	switch (gdc_cfg[pipe_id]) {
	case CUSTOM:
		memcpy(gdc_mode, "custom", sizeof(gdc_mode));
		break;
	case AFFINE:
		memcpy(gdc_mode, "affine", sizeof(gdc_mode));
		break;
	default:
		test_vio_bad("pipe %d Unsupport gdc_mode %d , use affine instead", pipe_id, gdc_cfg);
		memcpy(gdc_mode, "affine", sizeof(gdc_mode));
		break;
	}
	snprintf(layout_config_file, 300, "%dp_%d_%s.json", gdc_src_height, gdc_rotate[pipe_id], gdc_mode);
	if (access(layout_config_file, F_OK) != 0) {
		test_vio_info("file %s not exists, try to generate in affine mode...", layout_config_file);
		cJSON *layout_json = cJSON_CreateObject();
		int input_arr[2] = { gdc_user_config->input_width, gdc_user_config->input_height };
		int output_arr[2] = { gdc_user_config->output_width, gdc_user_config->output_height };
		int position_arr[4] = { 0, 0, gdc_user_config->output_width, gdc_user_config->output_height };
		float ptz_arr[3] = { 0, 0, 1.03 };
		cJSON *input_res = cJSON_CreateIntArray(input_arr, 2);
		cJSON *output_res = cJSON_CreateIntArray(output_arr, 2);
		cJSON *param = cJSON_CreateObject();
		cJSON_AddNumberToObject(param, "fov", 180);
		cJSON_AddNumberToObject(param, "diameter", gdc_user_config->input_height);
		cJSON_AddNumberToObject(param, "offsetX", 0);
		cJSON_AddNumberToObject(param, "offsetY", 0);
		cJSON *transformation = cJSON_CreateArray();
		cJSON *transformation_obj = cJSON_CreateObject();
		cJSON_AddStringToObject(transformation_obj, "transformation", "Affine");
		cJSON *position = cJSON_CreateIntArray(position_arr, 4);
		cJSON *ptz = cJSON_CreateFloatArray(ptz_arr, 3);
		cJSON *trans_param = cJSON_CreateObject();
		cJSON_AddNumberToObject(trans_param, "rotation", gdc_rotate[pipe_id]);
		cJSON *roi = cJSON_CreateObject();
		cJSON_AddNumberToObject(roi, "x", 0);
		cJSON_AddNumberToObject(roi, "y", 0);
		cJSON_AddNumberToObject(roi, "w", gdc_user_config->input_width);
		cJSON_AddNumberToObject(roi, "h", gdc_user_config->input_height);
		cJSON_AddItemToObject(transformation_obj, "position", position);
		cJSON_AddItemToObject(transformation_obj, "param", trans_param);
		cJSON_AddItemToObject(transformation_obj, "ptz", ptz);
		cJSON_AddItemToObject(transformation_obj, "roi", roi);
		cJSON_AddItemToArray(transformation, transformation_obj);

		cJSON_AddItemToObject(layout_json, "inputRes", input_res);
		cJSON_AddItemToObject(layout_json, "param", param);
		cJSON_AddItemToObject(layout_json, "outputRes", output_res);
		cJSON_AddItemToObject(layout_json, "transformations", transformation);
		cJSON_AddStringToObject(layout_json, "mode", "semiplanar420");
		cJSON_AddStringToObject(layout_json, "eccMode", "eccDisabled");
		cJSON_AddStringToObject(layout_json, "colourspace", "yuv");
		char *buf = cJSON_Print(layout_json);
		int i = 0;
		while (buf[i] != '\0') {
			if (buf[i] == '\t') {
				buf[i] = ' ';
			}
			i++;
		}
		FILE *fptr;
		fptr = fopen(layout_config_file, "w");
		if (fptr == NULL) {
			test_vio_bad("Json Create failed");
		}
		fprintf(fptr, "%s", buf);
		fclose(fptr);
		cJSON_free(buf);
		cJSON_Delete(layout_json);
		sleep(3);
	}
}

void check_ts(uint8_t flag, const uint64_t timestamp, const struct timeval tv, const int pipe_id,
	      const uint32_t frame_id, const int dump)
{
	static uint64_t last_timestamp[MAX_PIPE] = { 0 };
	static uint64_t last_tv[MAX_PIPE] = { 0 };
	uint64_t this_tv = tv.tv_sec * 1000 * 1000 + tv.tv_usec;
	int64_t ts_diff = 0;
	int64_t tv_diff = 0;

	if (flag == 1) { //first frame
		last_timestamp[pipe_id] = timestamp;
		last_tv[pipe_id] = this_tv;
	} else {
		ts_diff = timestamp - last_timestamp[pipe_id];
		tv_diff = this_tv - last_tv[pipe_id];
		if (print_log == 0) {
			test_vio_info("pipe(%d) frame id (%d) ts diff is %llu, tv diff is %llu", pipe_id, frame_id,
				      ts_diff, tv_diff);
		}
		if (ts_diff <= 0) {
			test_vio_debug(
				"Need caution!!!! pipe(%d) frame id (%d) timestamp is not increasing, last timestamp is %lu, this timestamp is %lu",
				pipe_id, frame_id, last_timestamp[pipe_id], timestamp);
		} else if ((ts_diff > 3300000000l) && (dump == 0)) {
			test_vio_debug(
				"Need caution!!!! pipe(%d) frame id (%d) timestamp mutate, last timestamp is %lu, this timestamp is %lu",
				pipe_id, frame_id, last_timestamp[pipe_id], timestamp);
		}
		if (tv_diff <= 0) {
			test_vio_debug(
				"Need caution!!!! pipe(%d) frame id (%d) tv is not increasing, last tv is %lu, this tv is %lu",
				pipe_id, frame_id, last_tv[pipe_id], this_tv);
		}
		last_timestamp[pipe_id] = timestamp;
		last_tv[pipe_id] = this_tv;
	}
}

int get_data(int pipeline_id, int data_type, int vio_mode, int get_data_loops, int need_dump,
	     int open_get_ae_awb_stat_2a)
{
	int ret = 0;
	hb_vio_buffer_t isp_buf = { 0 };
	hb_vio_buffer_t gdc_buf_in = { 0 };
	hb_vio_buffer_t gdc_buf_out = { 0 };
	hb_vio_buffer_t emb_buf = { 0 };
	hb_vio_buffer_t cim_raw_buf = { 0 };
	hb_vio_buffer_t isp_raw_buf = { 0 };
	hb_vio_buffer_t cim_yuv_buf = { 0 };
	char file_name[100];
	pym_buffer_v2_t pym_img_info_v2 = { 0 };
	pym_buffer_v2_t previous_pym_img_info_v2 = { 0 };
	pym_buffer_common_t pym_img_info_common = { 0 };
	int i = pipeline_id;
	int pid = getpid();
	test_vio_info("pipe(%d) pid=%d", i, pid);
	uint32_t pym_frameid = 0;
	int32_t frame_diff = 0;
	uint32_t total_frame_diff = 0;
	uint32_t frame_diff_cnt[11] = {
		0,
	};
	int frame_diff_index = 0;
	uint8_t increase_loop_flag = 0;
	int core_dump_index = -1;
	uint8_t get_fail_flag = 0;
	int first_2_byte = 0;
	double ssim_value = 0;
	double ssim_value_rb = 0;

	int run_gdc_pipe_id = 0;
	gdc_config_t gdc_user_config = { 0 };
	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	uint64_t config_size = 0;
	void *gdc_cfg_vaddr = NULL;
	uint32_t *cfg_buf = NULL;
	char layout_config_file[300] = { 0 };

	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_DMA | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

#ifdef ENABLE_CAMDIAG
	struct cam_statinfo cam_recov_stat = { 0 };
#endif

	pym_buffer_v2_t *pym_buf_2a_ptr = NULL;
	pym_buffer_v2_t *previous_pym_buf_2a_ptr = NULL;

	struct timeval time_last = { 0 };
	struct timeval time_start_fps = { 0 };
	int fps_cnt = 0;

	struct timeval cur_time_tv = { 0 };
	struct timeval gap_end_time_tv = { 0 };
	struct timeval gap_start_run_tv = { 0 };
	struct timeval gap_end_run_tv = { 0 };
	struct timeval gap_start_free_tv = { 0 };
	struct timeval gap_end_free_tv = { 0 };
	char md5_statistic[64] = { 0 };

	if (wait_time > 0)
		sleep(wait_time);

	vio_get_timeval(&time_last);
	vio_get_timeval(&time_start_fps);
	vio_get_timeval(&cur_time_tv);

	if (random_core_dump == i) {
		core_dump_index = random_number_creator(0, get_data_loops - 1);
		test_vio_info("This test would core dump at pipe %d get data loop %d", i, core_dump_index);
	}

	if (gdc_pipe_id != -1) {
		run_gdc_pipe_id = gdc_pipe_id;
	} else {
		run_gdc_pipe_id = i;
	}

	if ((gdc_api_test >= 2) && (gdc_pipe_mask & BIT(i))) {
		prepare_gdc_config(i, &gdc_user_config, layout_config_file);

		if (gdc_api_test == 2) {
			adv_user_gdc_cfg_bin_gen(layout_config_file, NULL, (void **)&cfg_buf, &config_size);
			gdc_user_config.config_size = config_size;
			memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
			hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf);
			gdc_cfg_vaddr = hb_common_buf.virt_addr;
			gdc_user_config.config_addr = hb_common_buf.phys_addr;
			memcpy(gdc_cfg_vaddr, cfg_buf, config_size);
			hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size);
			hb_vio_free_gdc_cfg(cfg_buf);
		} else if (gdc_api_test == 3) {
			init_dst_gdc_buf(run_gdc_pipe_id, layout_config_file, &gdc_user_config, &gdc_buf_out,
					 &gdc_cfg_vaddr);
		}
	}

	for (int j = 0; j < get_data_loops; j++) {
		if (print_log == 0) {
			test_vio_info("pipe(%d) loop j=%d, pid=%d", i, j, pid);
		}
		memset(&pym_img_info_v2, 0, sizeof(pym_img_info_v2));
		memset(&pym_img_info_common, 0, sizeof(pym_img_info_common));
		memset(&emb_buf, 0, sizeof(emb_buf));
		memset(&cim_raw_buf, 0, sizeof(cim_raw_buf));
		//for isp data: isp-ddr-pym
		if (vio_mode == 0) { //isp-ddr-pym
			ret = hb_vio_get_data(i, HB_VIO_ISP_YUV_DATA, &isp_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) date_type(HB_VIO_ISP_YUV_DATA) get failed..., pid: %d", i, pid);
				fail_cnt[i]++;
				if (((get_data_loops - j) < get_retry_num) && (increase_loop_flag == 0)) {
					get_data_loops += get_retry_num;
					increase_loop_flag = 1;
				}
				if (fail_cnt[i] >= get_retry_num) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
			} else {
				if (print_log == 0) {
					print_debug_info(pid, i, HB_VIO_ISP_YUV_DATA, &isp_buf, &cur_time_tv);
					vio_get_timeval(&gap_start_run_tv);
					//                    if (j == 0) {
					//                        vpm_test_calculate_fps(1, 0, pipeline_id);
					//                    }
					//                    else if (j == (get_data_loops - 1)) {
					//                        vpm_test_calculate_fps(0, 1, pipeline_id);
					//                    }
					//                    else {
					//                        vpm_test_calculate_fps(0, 0, pipeline_id);
					//                    };
				}
				ret = hb_vio_run_pym(i, &isp_buf);
				if (ret != 0) {
					test_vio_bad("pipe(%d) run pym failed..., ret=%d, pid: %d", i, ret, pid);
				}
				if (print_log == 0) {
					vio_get_timeval(&gap_end_run_tv);
				}
				hb_vio_free_ispbuf(i, &isp_buf);
				if (print_log == 0) {
					vio_get_timeval(&gap_end_time_tv);
					test_vio_info(
						"pipe(%d) pid: %d gap %llu ms (run pym(%llu)ms + free isp(%llu)\n) ", i,
						pid, vio_test_utils_get_cost_time_ms(&cur_time_tv, &gap_end_time_tv),
						vio_test_utils_get_cost_time_ms(&gap_start_run_tv, &gap_end_run_tv),
						vio_test_utils_get_cost_time_ms(&gap_end_run_tv, &gap_end_time_tv));
				}
			}
		}

		if (cimdma_ddr_pym_mask & BIT(i)) {
			ret = hb_cam_get_data(i, HB_CAM_YUV_DATA, &cim_yuv_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_cam_get_data(HB_CAM_YUV_DATA) failed...ret=%d, pid=%d", i,
					     ret, pid);
				fail_cnt[i]++;
				if (fail_cnt[i] >= get_retry_num) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
			} else {
				if (print_log == 0) {
					print_debug_info(pid, i, HB_VIO_CIM_YUV_DATA, &cim_yuv_buf, &cur_time_tv);
				}
			}
			ret = hb_vio_run_pym(i, &cim_yuv_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) run pym failed..., ret=%d, pid: %d", i, ret, pid);
			}
			ret = hb_cam_free_data(i, HB_CAM_YUV_DATA, &cim_yuv_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_cam_free_data failed...ret=%d, pid=%d", i, ret, pid);
			}
		}

		if (data_type & BIT(HB_VIO_ISP_RAW_DATA)) {
			ret = hb_vio_get_data(i, HB_VIO_ISP_RAW_DATA, &isp_raw_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_vio_get_data(%d) failed...ret=%d, pid=%d", i,
					     HB_VIO_ISP_RAW_DATA, ret, pid);
				fail_cnt[i]++;
				if (fail_cnt[i] >= MAX_GET_FAIL_COUNT) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
			} else {
				if (print_log == 0) {
					print_debug_info(pid, i, HB_VIO_ISP_RAW_DATA, &isp_raw_buf, &cur_time_tv);
				}
			}
			if (need_dump && (j % need_dump == 0)) {
				snprintf(file_name, sizeof(file_name), "pid%04d_pipe%02d_loop%06d_type%d_%d.raw", pid,
					 i, j, HB_VIO_ISP_RAW_DATA, isp_raw_buf.img_info.frame_id);
				dumpToFile(file_name, isp_raw_buf.img_addr.addr[0],
					   isp_raw_buf.img_addr.stride_size * isp_raw_buf.img_addr.height);
			}
			ret = hb_vio_free_ispbuf(i, &isp_raw_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_vio_free_ispbuf failed...ret=%d, pid=%d", i, ret, pid);
			}
		}

		if (data_type & BIT(HB_VIO_PYM_COMMON_DATA)) {
			if (get_data_api == 1) {
				for (int k = 0; k < 100; k++) {
					ret = hb_vio_get_data_conditional(i, HB_VIO_PYM_COMMON_DATA,
									  &pym_img_info_common, cond_time);
					if (ret == -24) {
						test_vio_info(
							"pipe(%d) get data conditional failed error code 24 pid:%d", i,
							pid);
						usleep(20 * 1000);
						continue;
					}
					break;
				}
			} else {
				for (int k = 0; k < 100; k++) {
					ret = hb_vio_get_data(i, HB_VIO_PYM_COMMON_DATA, &pym_img_info_common);
					if (ret == -24) {
						test_vio_info("pipe(%d) get data failed error code 24 pid:%d", i, pid);
						usleep(20 * 1000);
						continue;
					}
					break;
				}
			}
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_vio_get_data(%d) failed...ret=%d, pid=%d", i,
					     HB_VIO_PYM_COMMON_DATA, ret, pid);
				fail_cnt[i]++;
				if (((get_data_loops - j) < get_retry_num) && (increase_loop_flag == 0)) {
					get_data_loops += get_retry_num;
					increase_loop_flag = 1;
				}
				if (fail_cnt[i] >= get_retry_num) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
				// return -1;
			} else {
				if (print_log == 0) {
					print_debug_info(pid, i, HB_VIO_PYM_COMMON_DATA, &pym_img_info_common,
							 &cur_time_tv);
					if (j == 0) {
						vpm_test_calculate_fps(1, 0, pipeline_id);
					} else if (j == (get_data_loops - 1)) {
						vpm_test_calculate_fps(0, 1, pipeline_id);
					} else {
						vpm_test_calculate_fps(0, 0, pipeline_id);
					};
				}

				if ((j == 0) && (first_frame_id[i] > 0)) {
					if (pym_img_info_common.pym_img_info.frame_id != first_frame_id[i]) {
						test_vio_bad(
							"ERROR! Pipe %d cim jump frame failed! Expected first frame id is %d, actual is %d",
							i, first_frame_id[i],
							pym_img_info_common.pym_img_info.frame_id);
					} else {
						test_vio_info("Pipe %d jump frame success, first frame id is %d", i,
							      pym_img_info_common.pym_img_info.frame_id);
					}
				}

				if (frame_id_check_mode != 2) {
					if (j == 0) {
						pym_frameid = pym_img_info_common.pym_img_info.frame_id;
						check_ts(1, pym_img_info_common.pym_img_info.time_stamp,
							 pym_img_info_common.pym_img_info.tv, i,
							 pym_img_info_common.pym_img_info.frame_id, need_dump);
					} else if (j == get_data_loops - 1) {
						check_ts(0, pym_img_info_common.pym_img_info.time_stamp,
							 pym_img_info_common.pym_img_info.tv, i,
							 pym_img_info_common.pym_img_info.frame_id, need_dump);
						test_vio_info("pipe (%d) Average frame_diff is %f", i,
							      ((float)total_frame_diff) / (get_data_loops - 2));
						for (frame_diff_index = 0; frame_diff_index < 10; frame_diff_index++) {
							test_vio_info("pipe (%d) frame_diff %d count %d", i,
								      frame_diff_index,
								      frame_diff_cnt[frame_diff_index]);
						}
						test_vio_info("pipe (%d) frame_diff <0 or >10 count %d", i,
							      frame_diff_cnt[10]);
					} else {
						check_ts(0, pym_img_info_common.pym_img_info.time_stamp,
							 pym_img_info_common.pym_img_info.tv, i,
							 pym_img_info_common.pym_img_info.frame_id, need_dump);
						frame_diff = pym_img_info_common.pym_img_info.frame_id - pym_frameid;
						total_frame_diff += frame_diff;

						if (frame_diff == 1) {
							frame_diff_cnt[frame_diff]++;
							pym_frameid++;
						} else {
							if ((frame_diff > 3) && (need_dump == 0)) {
								test_vio_debug(
									"pipe(%d) consecutively lost %d frame, last frame id is %d, this frame id is %d\n",
									i, frame_diff - 1, pym_frameid,
									pym_img_info_common.pym_img_info.frame_id);
							}
							if (frame_diff == 0) {
								frame_diff_cnt[frame_diff]++;
								test_vio_debug(
									"pipe(%d) frame diff is abnormal, frame diff = %d, problem frame id is %d...",
									i, frame_diff, pym_frameid);
							} else if ((frame_diff > 1) && (frame_diff < 10)) {
								frame_diff_cnt[frame_diff]++;
								pym_frameid++;
								while (pym_frameid <
								       pym_img_info_common.pym_img_info.frame_id) {
									test_vio_info(
										"pipe(%d) frame diff is %d, problem frame id is %d...",
										i, frame_diff, pym_frameid);
									pym_frameid++;
								}
							} else {
								frame_diff_cnt[10]++;
								if (need_dump == 0) {
									test_vio_debug(
										"pipe(%d) frame diff frame_diff(%d) is abnormal, j=(%d), last frame id is (%d), this frame id is(%d)",
										i, frame_diff, j, pym_frameid,
										pym_img_info_common.pym_img_info
											.frame_id);
								} else {
									test_vio_info(
										"pipe(%d) frame diff frame_diff(%d) is abnormal, j=(%d), last frame id is (%d), this frame id is(%d)",
										i, frame_diff, j, pym_frameid,
										pym_img_info_common.pym_img_info
											.frame_id);
								}

								pym_frameid = pym_img_info_common.pym_img_info.frame_id;
							}
						}
					}
				}
			}
			if (need_dump && (j % need_dump == 0)) {
				dump_pym_common(i, pym_img_info_common, j, pid);
			}
			if (pym_img_info_common.pym_img_info.water_mark_line == 8) {
				if (print_log == 0) {
					vio_get_timeval(&gap_start_free_tv);
				}
				ret = hb_vio_free_pymbuf(i, HB_VIO_PYM_COMMON_DATA, &pym_img_info_common);
				if (ret != 0) {
					test_vio_bad("pipe(%d) hb_vio_free_pymbuf failed...ret=%d, pid=%d", i, ret,
						     pid);
					// return -1;
				}
				if (print_log == 0) {
					vio_get_timeval(&gap_end_free_tv);
					test_vio_info(
						"pipe(%d) pid: %d get HB_VIO_PYM_COMMON_DATA gap %llu ms (run pym(%llu)ms + free pym(%llu)ms\n) ",
						i, pid, vio_test_utils_get_cost_time_ms(&cur_time_tv, &gap_end_free_tv),
						vio_test_utils_get_cost_time_ms(&cur_time_tv, &gap_start_free_tv),
						vio_test_utils_get_cost_time_ms(&gap_start_free_tv, &gap_end_free_tv));
				}
			}
		}
		if (data_type & BIT(HB_VIO_PYM_DATA_V2)) {
			if (get_data_api == 1) {
				for (int k = 0; k < 100; k++) {
					ret = hb_vio_get_data_conditional(i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2,
									  cond_time);
					if (ret == -24) {
						test_vio_info(
							"pipe(%d) get data conditional failed error code 24 pid:%d", i,
							pid);
						usleep(20 * 1000);
						continue;
					}
					break;
				}
			} else {
				for (int k = 0; k < 100; k++) {
					ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2);
					if (ret == -24) {
						test_vio_info("pipe(%d) get data failed error code 24 pid:%d", i, pid);
						usleep(20 * 1000);
						continue;
					}
					break;
				}
			}
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_vio_get_data(%d) failed...ret=%d, pid=%d", i,
					     HB_VIO_PYM_DATA_V2, ret, pid);

				get_fail_flag = 1;
#ifdef ENABLE_CAMDIAG
				ret = hb_vin_get_status(i, &cam_recov_stat);
				if (ret != 0) {
					test_vio_bad("pipe %d hb_vin_get_status failed. ret=%d", i, ret);
				} else {
					if (cam_recov_stat.recoving == 0) {
						if (BIT(i) & recov_pipe_mask) {
							test_vio_info("pipe %d is not recoving, try reset", i);
							ret = hb_vin_reset(i);
							if (ret != 0) {
								test_vio_bad("pipe %d hb_vin_reset failed. ret=%d", i,
									     ret);
							}
						} else {
							test_vio_info("pipe %d is not recoving", i);
						}
					} else {
						test_vio_info("pipe %d recoving, try to get data", i);
					}
				}

#endif
				fail_cnt[i]++;
				if (((get_data_loops - j) < get_retry_num) && (increase_loop_flag == 0)) {
					get_data_loops += get_retry_num;
					increase_loop_flag = 1;
				}
				if (fail_cnt[i] >= get_retry_num) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
				// return -1;
			} else {
				if (BIT(i) & check_first2byte) {
					first_2_byte = ((int)*pym_img_info_v2.src_out.addr[0] << 8) +
						       (int)*(pym_img_info_v2.src_out.addr[0] + 1);
					test_vio_info("pipe(%d) frame_id %d first 2 byte %d", i,
						      pym_img_info_v2.pym_img_info.frame_id, first_2_byte);
					if ((wait_time > 0) && (get_data_api == 1) &&
					    (cond_time == 0)) { // Check if getting newest data and wait_time>0
						if ((first_2_byte < (30 * wait_time) - 1) ||
						    (first_2_byte < pym_img_info_v2.pym_img_info.frame_id)) {
							test_vio_bad(
								"pipe(%d) frame is not the newest! frame_id %d first 2 byte %d",
								i, pym_img_info_v2.pym_img_info.frame_id, first_2_byte);
						}
					}
				}

				if (get_fail_flag == 1) {
					test_vio_debug("Pipe %d recov success !", i);
					get_fail_flag = 0;
				}
				if (print_log == 0) {
					print_debug_info(pid, i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2, &cur_time_tv);
					if (j == 0) {
						vpm_test_calculate_fps(1, 0, pipeline_id);
					} else if (j == (get_data_loops - 1)) {
						vpm_test_calculate_fps(0, 1, pipeline_id);
					} else {
						vpm_test_calculate_fps(0, 0, pipeline_id);
					};
				}

				if ((j == 0) && (first_frame_id[i] > 0)) {
					if (pym_img_info_v2.pym_img_info.frame_id != first_frame_id[i]) {
						test_vio_bad(
							"ERROR! Pipe %d cim jump frame failed! Expected first frame id is %d, actual is %d",
							i, first_frame_id[i], pym_img_info_v2.pym_img_info.frame_id);
					} else {
						test_vio_info("Pipe %d jump frame success, first frame id is %d", i,
							      pym_img_info_v2.pym_img_info.frame_id);
					}
				}

				if (frame_id_check_mode != 2) {
					if (j == 0) {
						pym_frameid = pym_img_info_v2.pym_img_info.frame_id;
						check_ts(1, pym_img_info_v2.pym_img_info.time_stamp,
							 pym_img_info_v2.pym_img_info.tv, i,
							 pym_img_info_v2.pym_img_info.frame_id, need_dump);
					} else if (j == get_data_loops - 1) {
						check_ts(0, pym_img_info_v2.pym_img_info.time_stamp,
							 pym_img_info_v2.pym_img_info.tv, i,
							 pym_img_info_v2.pym_img_info.frame_id, need_dump);
						test_vio_info("pipe (%d) Average frame_diff is %f", i,
							      ((float)total_frame_diff) / (get_data_loops - 2));
						for (frame_diff_index = 0; frame_diff_index < 10; frame_diff_index++) {
							test_vio_info("pipe (%d) frame_diff %d count %d", i,
								      frame_diff_index,
								      frame_diff_cnt[frame_diff_index]);
						}
						test_vio_info("pipe (%d) frame_diff <0 or >10 count %d", i,
							      frame_diff_cnt[10]);
					} else {
						check_ts(0, pym_img_info_v2.pym_img_info.time_stamp,
							 pym_img_info_v2.pym_img_info.tv, i,
							 pym_img_info_v2.pym_img_info.frame_id, need_dump);
						frame_diff = pym_img_info_v2.pym_img_info.frame_id - pym_frameid;
						total_frame_diff += frame_diff;

						if (frame_diff == 1) {
							frame_diff_cnt[frame_diff]++;
							pym_frameid++;
						} else {
							if ((frame_diff > 3) && (need_dump == 0) && (image_ssim == 0)) {
								test_vio_debug(
									"pipe(%d) consecutively lost %d frame, last frame id is %d, this frame id is %d\n",
									i, frame_diff - 1, pym_frameid,
									pym_img_info_v2.pym_img_info.frame_id);
							}
							if (frame_diff == 0) {
								frame_diff_cnt[frame_diff]++;
								test_vio_debug(
									"pipe(%d) frame diff is abnormal, frame diff = %d, problem frame id is %d...",
									i, frame_diff, pym_frameid);
							} else if ((frame_diff > 1) && (frame_diff < 10)) {
								frame_diff_cnt[frame_diff]++;
								pym_frameid++;
								while (pym_frameid <
								       pym_img_info_v2.pym_img_info.frame_id) {
									test_vio_info(
										"pipe(%d) frame diff is %d, problem frame id is %d...",
										i, frame_diff, pym_frameid);
									pym_frameid++;
								}
							} else {
								frame_diff_cnt[10]++;
								if ((need_dump == 0) && (image_ssim == 0)) {
									test_vio_debug(
										"pipe(%d) frame diff frame_diff(%d) is abnormal, j=(%d), last frame id is (%d), this frame id is(%d)",
										i, frame_diff, j, pym_frameid,
										pym_img_info_v2.pym_img_info.frame_id);
								} else {
									test_vio_info(
										"pipe(%d) frame diff frame_diff(%d) is abnormal, j=(%d), last frame id is (%d), this frame id is(%d)",
										i, frame_diff, j, pym_frameid,
										pym_img_info_v2.pym_img_info.frame_id);
								}

								pym_frameid = pym_img_info_v2.pym_img_info.frame_id;
							}

							if (frame_id_check_mode == 1) {
								test_vio_bad(
									"Because of frame loss, exiting test process...");
								exit(1);
							}
						}
					}
				}
			}

			if (modify_paddr != 0) {
				if (modify_paddr == 1) {
					pym_img_info_v2.src_out.paddr[0] += 0x20000000;
				} else if (modify_paddr == 2) {
					pym_img_info_v2.src_out.paddr[0] -= 0xc0000000;
				} else if (modify_paddr == 3) {
					pym_img_info_v2.src_out.paddr[0] += 0xc0000000;
				} else {
					test_vio_bad("Because of modify paddr set error, exiting test process...");
					exit(1);
				}
			}

#ifdef ENABLE_DISPLAY
			test_vio_info("send Pipe(%u) data type(%d) to idu\n", pipeline_id,
				      pym_img_info_v2.pym_img_info.img_format);
			int size = pym_img_info_v2.src_out.height * pym_img_info_v2.src_out.stride_size;
			test_vio_info("size = %d", size);
			display_frame_yuv(pym_img_info_v2.src_out.addr[0], pym_img_info_v2.src_out.addr[1], size,
					  size / 2);
#endif

#ifdef ENABLE_HBPLAYER
			if (hb_player_enable) {
				pym_img_hbplayer_show(&pym_img_info_v2, pym_enable_layer);
			}
#endif

#ifdef ENABLE_COREDUMP
			if ((core_dump_index == j) && (random_core_dump == i)) {
				int *npointer = NULL;
				j = *npointer;
			}
#endif

			if (need_dump && (j % need_dump == 0)) {
				ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)pym_img_info_v2.src_out.addr[0],
								       pym_img_info_v2.pym_img_info.size[0]);
				if (ret != 0) {
					test_vio_bad(
						"get_data pipe(%d) hb_mem_invalidate_buf_with_vaddr failed...ret=%d, pid=%d",
						i, ret, pid);
					// return -1;
				}
				dump_pym_v2(i, pym_img_info_v2, j, pid);
			}
			if (image_ssim > 0) {
				if (j > 0) {
					ret = hb_mem_invalidate_buf_with_vaddr(
						(uint64_t)pym_img_info_v2.src_out.addr[0],
						pym_img_info_v2.pym_img_info.size[0]);
					ssim_value = ssim_pic(pym_img_info_v2.src_out.width,
							      pym_img_info_v2.src_out.height,
							      pym_img_info_v2.src_out.stride_size,
							      (uint8_t *)(previous_pym_img_info_v2.src_out.addr[0]),
							      (uint8_t *)(pym_img_info_v2.src_out.addr[0]));
					ssim_value_rb = ssim_pic_rb(
						pym_img_info_v2.src_out.width, pym_img_info_v2.src_out.height,
						pym_img_info_v2.src_out.stride_size,
						(uint8_t *)(previous_pym_img_info_v2.src_out.addr[0]),
						(uint8_t *)(pym_img_info_v2.src_out.addr[0]));
					if ((ssim_value < 0.75 || ssim_value_rb < 0.75) &&
					    (pym_img_info_v2.pym_img_info.frame_id > 15)) {
						test_vio_info(
							"Pipe %d frame id %d and %d ssim value %lf ssim_rb value %lf",
							i, previous_pym_img_info_v2.pym_img_info.frame_id,
							pym_img_info_v2.pym_img_info.frame_id, ssim_value,
							ssim_value_rb);
						dump_pym_v2(i, pym_img_info_v2, j, pid);
					}
					ret = hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V2, &previous_pym_img_info_v2);
					if (ret != 0) {
						test_vio_bad("pipe(%d) hb_vio_free_pymbuf failed...ret=%d, pid=%d", i,
							     ret, pid);
					}
				}
				memset(&previous_pym_img_info_v2, 0, sizeof(previous_pym_img_info_v2));
				memcpy(&previous_pym_img_info_v2, &pym_img_info_v2, sizeof(previous_pym_img_info_v2));
				if (j == get_data_loops - 1) {
					ret = hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2);
					if (ret != 0) {
						test_vio_bad("pipe(%d) hb_vio_free_pymbuf failed...ret=%d, pid=%d", i,
							     ret, pid);
					}
				}
			} else {
				if (pym_img_info_v2.pym_img_info.water_mark_line == 8) {
					if (print_log == 0) {
						vio_get_timeval(&gap_start_free_tv);
					}
					ret = hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2);
					if (ret != 0) {
						test_vio_bad("pipe(%d) hb_vio_free_pymbuf failed...ret=%d, pid=%d", i,
							     ret, pid);
						// return -1;
					}
					if (print_log == 0) {
						vio_get_timeval(&gap_end_free_tv);
						test_vio_info(
							"pipe(%d) pid: %d get HB_VIO_PYM_DATA_V2 gap %llu ms (run pym(%llu)ms + free pym(%llu)ms\n) ",
							i, pid,
							vio_test_utils_get_cost_time_ms(&cur_time_tv, &gap_end_free_tv),
							vio_test_utils_get_cost_time_ms(&cur_time_tv,
											&gap_start_free_tv),
							vio_test_utils_get_cost_time_ms(&gap_start_free_tv,
											&gap_end_free_tv));
					}
				}
			}
		}
		if (data_type & BIT(HB_VIO_ISP_YUV_DATA)) {
			ret = hb_vio_get_data(i, HB_VIO_ISP_YUV_DATA, &isp_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) date_type(HB_VIO_ISP_YUV_DATA) get failed..., pid: %d", i, pid);
				fail_cnt[i]++;
				if (fail_cnt[i] >= MAX_GET_FAIL_COUNT) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
			} else {
				if (print_log == 0) {
					print_debug_info(pid, i, HB_VIO_ISP_YUV_DATA, &isp_buf, &cur_time_tv);
					//                    if (j == 0) {
					//                        vpm_test_calculate_fps(1, 0, pipeline_id);
					//                    }
					//                    else if (j == (get_data_loops - 1)) {
					//                        vpm_test_calculate_fps(0, 1, pipeline_id);
					//                    }
					//                    else {
					//                        vpm_test_calculate_fps(0, 0, pipeline_id);
					//                    };
				}
				if (need_dump && (j % need_dump == 0)) {
					ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)isp_buf.img_addr.addr[0],
									       isp_buf.img_info.size[0]);
					if (ret != 0) {
						test_vio_bad(
							"get_data hb_mem_invalidate_buf_with_vaddr isp_buf(%d) fail %d",
							i, ret);
						break;
					}
					if (isp_yuv_type == 0) { //yuv420sp
						dump_yuv(i, isp_buf, HB_VIO_ISP_YUV_DATA, j, pid);
					} else if (isp_yuv_type == 1) { //yuv422
						dump_yuv_nv16(i, isp_buf, HB_VIO_ISP_YUV_DATA, j, pid);
					}
				}
				ret = hb_vio_free_ispbuf(i, &isp_buf);
				if (ret != 0) {
					test_vio_bad("pipe(%d) free ispbuf failed..., pid: %d", i, pid);
				}
			}
		}
		if (data_type & BIT(HB_VIO_GDC_DATA)) {
			if (get_data_api == 1) {
				ret = hb_vio_get_data_conditional(i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2, cond_time);
			} else {
				if (!vio_service_get_2a) {
					for (int k = 0; k < 100; k++) {
						ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2);
						if (ret == -24) {
							test_vio_info("pipe(%d) get data failed error code 24 pid:%d",
								      i, pid);
							usleep(20 * 1000);
							continue;
						}
						break;
					}
				}
			}
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_vio_get_data(%d) failed...ret=%d, pid=%d", i,
					     HB_VIO_PYM_DATA_V2, ret, pid);
				fail_cnt[i]++;
				if (fail_cnt[i] >= MAX_GET_FAIL_COUNT) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
			} else {
				if (j == 0) {
					vpm_test_calculate_fps(1, 0, pipeline_id);
				} else if (j == (get_data_loops - 1)) {
					vpm_test_calculate_fps(0, 1, pipeline_id);
				} else {
					vpm_test_calculate_fps(0, 0, pipeline_id);
				};
				// gdc_buf_in.img_info = pym_img_info_v2.pym_img_info;
				// gdc_buf_in.img_addr = pym_img_info_v2.src_out;

				get_img_info_from_pym(pym_layer_to_gdc[i], &pym_img_info_v2, &gdc_buf_in);
				if (gdc_api_test < 3) {
					memset(&gdc_buf_out, 0, sizeof(gdc_buf_out));
				}

				// if(need_dump && (j % need_dump == 0)){
				// 	dump_yuv(i, gdc_buf_in, HB_VIO_GDC1_DATA, j, pid);
				// }

				vio_get_timeval(&gap_start_run_tv);

				if (gdc_pipe_mask & BIT(i)) {
					switch (gdc_api_test) {
					case 0:
						ret = hb_vio_run_gdc(run_gdc_pipe_id, &gdc_buf_in, &gdc_buf_out,
								     gdc_rotate[run_gdc_pipe_id]);
						if (ret != 0) {
							test_vio_bad("pipe(%d) hb_vio_run_gdc failed...ret=%d, pid=%d",
								     run_gdc_pipe_id, ret, pid);
						}
						break;
					case 1:
						ret = hb_vio_run_gdc_opt(run_gdc_pipe_id, 0, &gdc_buf_in, &gdc_buf_out,
									 gdc_rotate[run_gdc_pipe_id]);
						if (ret != 0) {
							test_vio_bad(
								"pipe(%d) hb_vio_run_gdc_opt failed...ret=%d, pid=%d",
								run_gdc_pipe_id, ret, pid);
						}
						break;
					case 2:
						test_vio_info(
							"pipe %d user config input width %d height %d stride %d, output width %d height %d stride %d",
							i, gdc_user_config.input_width, gdc_user_config.input_height,
							gdc_user_config.input_stride, gdc_user_config.output_width,
							gdc_user_config.output_height, gdc_user_config.output_stride);
						ret = hb_vio_run_gdc_adv(run_gdc_pipe_id, 0, &gdc_user_config,
									 &gdc_buf_in, &gdc_buf_out,
									 gdc_rotate[pipeline_id]);
						test_vio_info(
							"pipe %d hb_vio_run_gdc_adv result width %d height %d stride %d",
							i, gdc_buf_out.img_addr.width, gdc_buf_out.img_addr.height,
							gdc_buf_out.img_addr.stride_size);
						if (ret != 0) {
							test_vio_bad(
								"pipe(%d) hb_vio_run_gdc_adv failed...ret=%d, pid=%d",
								run_gdc_pipe_id, ret, pid);
						}
						break;
					case 3:
						ret = hb_vio_run_gdc_adv_user(run_gdc_pipe_id, 0, &gdc_user_config,
									      &gdc_buf_in, &gdc_buf_out,
									      gdc_rotate[pipeline_id]);
						if (ret != 0) {
							test_vio_bad(
								"pipe(%d) hb_vio_run_gdc_adv_user failed...ret=%d, pid=%d",
								run_gdc_pipe_id, ret, pid);
						}
						break;
					default:
						test_vio_bad("Unsupport gdc api test");
						break;
					}
					vio_get_timeval(&gap_end_run_tv);
				}
			}
			if (gdc_pipe_mask & BIT(i)) {
				if (need_dump && (j % need_dump == 0)) {
					ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)gdc_buf_out.img_addr.addr[0],
									       gdc_buf_out.img_info.size[0]);
					if (ret != 0) {
						test_vio_bad(
							"get_data hb_mem_invalidate_buf_with_vaddr gdc_buf_out(%d) fail %d",
							i, ret);
						break;
					}
					dump_yuv(i, gdc_buf_out, HB_VIO_GDC_DATA, j, pid);
				}
				vio_get_timeval(&gap_start_free_tv);
			}
			if (!vio_service_get_2a) {
				ret = hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2);
			}
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_vio_free_pymbuf failed...ret=%d, pid=%d", i, ret, pid);
				// return -1;
			}
			if ((gdc_pipe_mask & BIT(i)) && (gdc_api_test != 3)) {
				ret = hb_vio_free_gdcbuf(run_gdc_pipe_id, &gdc_buf_out);
				if (ret != 0) {
					test_vio_bad("pipe(%d) hb_vio_free_gdcbuf failed...ret=%d, pid=%d",
						     run_gdc_pipe_id, ret, pid);
					// return -1;
				}
			}
			if (j == get_data_loops - 1) {
				if (gdc_api_test >= 2) {
					if (gdc_cfg_vaddr != 0) {
						ret = hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr);
						if (ret != 0) {
							test_vio_bad("free gdc_cfg_vaddr failed");
						}
					}
					if (gdc_api_test == 3) {
						ret = hb_mem_free_buf_with_vaddr(
							(uint64_t)gdc_buf_out.img_addr.addr[0]);
						ret = hb_mem_free_buf_with_vaddr(
							(uint64_t)gdc_buf_out.img_addr.addr[1]);
					}
				}
			}
			if (print_log == 0) {
				vio_get_timeval(&gap_end_free_tv);
				test_vio_info(
					"pipe(%d) pid: %d gap %llu ms (get pym(%llu)ms + run gdc(%llu)ms + dump gdc(%llu)ms + free pym+gdc(%llu)\n) ",
					i, pid, vio_test_utils_get_cost_time_ms(&cur_time_tv, &gap_end_free_tv),
					vio_test_utils_get_cost_time_ms(&cur_time_tv, &gap_start_run_tv),
					vio_test_utils_get_cost_time_ms(&gap_start_run_tv, &gap_end_run_tv),
					vio_test_utils_get_cost_time_ms(&gap_end_run_tv, &gap_start_free_tv),
					vio_test_utils_get_cost_time_ms(&gap_start_free_tv, &gap_end_free_tv));
			}
		}
		if (data_type & BIT(HB_VIO_EMBED_DATA)) {
			ret = hb_cam_get_data(i, HB_CAM_EMB_DATA, &emb_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_cam_get_data(HB_CAM_EMB_DATA) failed...ret=%d, pid=%d", i,
					     ret, pid);
				fail_cnt[i]++;
				if (fail_cnt[i] >= MAX_GET_FAIL_COUNT) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
			} else {
				if (print_log == 0) {
					print_debug_info(pid, i, HB_VIO_EMBED_DATA, &emb_buf, &cur_time_tv);
				}
			}
			if (need_dump && (j % need_dump == 0)) {
				snprintf(file_name, sizeof(file_name), "pid%04d_pipe%02d_loop%06d_type%d_%d.emb", pid,
					 i, j, HB_VIO_EMBED_DATA, emb_buf.img_info.frame_id);
				dumpToFile(file_name, emb_buf.img_addr.addr[0], emb_buf.img_info.size[0]);
			}
			ret = hb_cam_free_data(i, HB_CAM_EMB_DATA, &emb_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_cam_free_data failed...ret=%d, pid=%d", i, ret, pid);
			}
		}
		if (data_type & BIT(HB_VIO_CIM_RAW_DATA)) {
			ret = hb_cam_get_data(i, HB_CAM_RAW_DATA, &cim_raw_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_cam_get_data(HB_CAM_EMB_DATA) failed...ret=%d, pid=%d", i,
					     ret, pid);
				fail_cnt[i]++;
				if (fail_cnt[i] >= MAX_GET_FAIL_COUNT) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
			} else {
				if (print_log == 0) {
					print_debug_info(pid, i, HB_VIO_CIM_RAW_DATA, &cim_raw_buf, &cur_time_tv);
				}
			}
			if (need_dump && (j % need_dump == 0)) {
				ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)cim_raw_buf.img_addr.addr[0],
								       cim_raw_buf.img_info.size[0]);
				if (ret != 0) {
					test_vio_bad(
						"get_data hb_mem_invalidate_buf_with_vaddr cim_raw_buf(%d) fail %d", i,
						ret);
					break;
				}
				snprintf(file_name, sizeof(file_name), "pid%04d_pipe%02d_loop%06d_type%d_%d.emb", pid,
					 i, j, HB_VIO_CIM_RAW_DATA, cim_raw_buf.img_info.frame_id);
				dumpToFile(file_name, cim_raw_buf.img_addr.addr[0], cim_raw_buf.img_info.size[0]);
			}
			ret = hb_cam_free_data(i, HB_CAM_RAW_DATA, &cim_raw_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_cam_free_data failed...ret=%d, pid=%d", i, ret, pid);
			}
		}
		if (data_type & BIT(HB_VIO_CIM_YUV_DATA)) {
			ret = hb_cam_get_data(i, HB_CAM_YUV_DATA, &cim_yuv_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_cam_get_data(HB_CAM_YUV_DATA) failed...ret=%d, pid=%d", i,
					     ret, pid);
				fail_cnt[i]++;
				if (fail_cnt[i] >= MAX_GET_FAIL_COUNT) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
			} else {
				if (print_log == 0) {
					print_debug_info(pid, i, HB_VIO_CIM_YUV_DATA, &cim_yuv_buf, &cur_time_tv);
				}
			}

			if (need_dump && (j % need_dump == 0)) {
				ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)cim_yuv_buf.img_addr.addr[0],
								       cim_yuv_buf.img_info.size[0]);
				if (ret != 0) {
					test_vio_bad(
						"get_data hb_mem_invalidate_buf_with_vaddr cim_yuv_buf(%d) fail %d", i,
						ret);
					break;
				}
				snprintf(file_name, sizeof(file_name),
					 "pid%04d_pipe%02d_loop%06d_type%d_frameid%06d_%d_%d.yuv", pid, i, j,
					 HB_VIO_CIM_YUV_DATA, cim_yuv_buf.img_info.frame_id, cim_yuv_buf.img_addr.width,
					 cim_yuv_buf.img_addr.height);
				vio_buf_dump(file_name, &cim_yuv_buf);
			}
			ret = hb_cam_free_data(i, HB_CAM_YUV_DATA, &cim_yuv_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_cam_free_data failed...ret=%d, pid=%d", i, ret, pid);
			}
		}
		if (print_log == 0) {
			print_fps_info(pid, i, data_type, &time_last, &time_start_fps, &fps_cnt);
			vio_get_timeval(&cur_time_tv);
			if (open_get_ae_awb_stat_2a != 0) {
				//get_ae_awb_stat_2a(pipeline_id);
			}
		}
	}
	return 0;
}

int32_t pym_bpu_post_process_func(work_info_t *info)
{
	return 0;
}

void *pym_bpu_post_process_worker_thread(void *arg)
{
	int32_t ret;
	work_info_t *info = (work_info_t *)arg;

	ret = pym_bpu_post_process_func(info);
	if (ret < 0) {
		test_vio_info("pipe(%u)Test pym_bpu_post_process_worker faild\n", info->pipe_id);
	}

	return NULL;
}

int get_data_to_bpu(work_info_t *info)
{
	int ret = 0;
	hb_vio_buffer_t isp_buf = { 0 };
	hb_vio_buffer_t gdc_buf_in = { 0 };
	hb_vio_buffer_t gdc_buf_out = { 0 };
	pym_buffer_v2_t pym_img_info_v2 = { 0 };
	pym_buffer_common_t pym_img_info_common = { 0 };
	pthread_t bpu_thread;
	void *bpu_retval;
	int pipeline_id = info->pipe_id;
	int i = info->pipe_id;
	int data_type = info->data_type;
	int vio_mode = info->vio_mode;
	int get_data_loops = info->get_data_loops;
	int need_dump = info->need_dump;
	int open_get_ae_awb_stat_2a = info->open_get_ae_awb_stat_2a;
	uint32_t core_mask = info->core_mask;
	info->work_count = 0;

	int pid = getpid();

	test_vio_info("pipe(%d) pid=%d", i, pid);

	struct timeval time_last = { 0 };
	struct timeval time_start_fps = { 0 };
	int fps_cnt = 0;

	struct timeval cur_time_tv = { 0 };
	struct timeval gap_end_time_tv = { 0 };
	struct timeval gap_start_run_tv = { 0 };
	struct timeval gap_end_run_tv = { 0 };
	struct timeval gap_start_free_tv = { 0 };
	struct timeval gap_end_free_tv = { 0 };

	vio_get_timeval(&time_last);
	vio_get_timeval(&time_start_fps);

	for (int j = 0; j < get_data_loops; j++) {
		if (print_log == 0) {
			test_vio_info("pipe(%d) loop j=%d, pid=%d", i, j, pid);
		}
		memset(&pym_img_info_v2, 0, sizeof(pym_img_info_v2));
		memset(&pym_img_info_common, 0, sizeof(pym_img_info_common));
		//for isp data: isp-ddr-pym
		if (vio_mode == 0) { //isp-ddr-pym
			ret = hb_vio_get_data(i, HB_VIO_ISP_YUV_DATA, &isp_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) date_type(HB_VIO_ISP_YUV_DATA) get failed..., pid: %d", i, pid);
				fail_cnt[i]++;
				if (fail_cnt[i] >= MAX_GET_FAIL_COUNT) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
			} else {
				if (print_log == 0) {
					print_debug_info(pid, i, HB_VIO_ISP_YUV_DATA, &isp_buf, &cur_time_tv);
					vio_get_timeval(&gap_start_run_tv);
					if (j == 0) {
						vpm_test_calculate_fps(1, 0, pipeline_id);
					} else if (j == (get_data_loops - 1)) {
						vpm_test_calculate_fps(0, 1, pipeline_id);
					} else {
						vpm_test_calculate_fps(0, 0, pipeline_id);
					};
				}
				ret = hb_vio_run_pym(i, &isp_buf);
				if (ret != 0) {
					test_vio_bad("pipe(%d) run pym failed..., ret=%d, pid: %d", i, ret, pid);
				}
				if (print_log == 0) {
					vio_get_timeval(&gap_end_run_tv);
				}
				hb_vio_free_ispbuf(i, &isp_buf);
				if (print_log == 0) {
					vio_get_timeval(&gap_end_time_tv);
					test_vio_info(
						"pipe(%d) pid: %d gap %llu ms (run pym(%llu)ms + free isp(%llu)\n) ", i,
						pid, vio_test_utils_get_cost_time_ms(&cur_time_tv, &gap_end_time_tv),
						vio_test_utils_get_cost_time_ms(&gap_start_run_tv, &gap_end_run_tv),
						vio_test_utils_get_cost_time_ms(&gap_end_run_tv, &gap_end_time_tv));
				}
			}
		}

		if (data_type & BIT(HB_VIO_PYM_COMMON_DATA)) {
			if (get_data_api == 1) {
				ret = hb_vio_get_data_conditional(i, HB_VIO_PYM_COMMON_DATA, &pym_img_info_common,
								  cond_time);
			} else {
				ret = hb_vio_get_data(i, HB_VIO_PYM_COMMON_DATA, &pym_img_info_common);
			}
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_vio_get_data(%d) failed...ret=%d, pid=%d", i,
					     HB_VIO_PYM_COMMON_DATA, ret, pid);
				fail_cnt[i]++;
				if (fail_cnt[i] >= MAX_GET_FAIL_COUNT) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
				// return -1;
			} else {
				if (print_log == 0) {
					print_debug_info(pid, i, HB_VIO_PYM_COMMON_DATA, &pym_img_info_common,
							 &cur_time_tv);
					if (j == 0) {
						vpm_test_calculate_fps(1, 0, pipeline_id);
					} else if (j == (get_data_loops - 1)) {
						vpm_test_calculate_fps(0, 1, pipeline_id);
					} else {
						vpm_test_calculate_fps(0, 0, pipeline_id);
					};
				}
			}
			if (need_dump && (j % need_dump == 0)) {
				dump_pym_common(i, pym_img_info_common, j, pid);
			}
			if (pym_img_info_common.pym_img_info.water_mark_line == 8) {
				if (print_log == 0) {
					vio_get_timeval(&gap_start_free_tv);
				}
				ret = hb_vio_free_pymbuf(i, HB_VIO_PYM_COMMON_DATA, &pym_img_info_common);
				if (ret != 0) {
					test_vio_bad("pipe(%d) hb_vio_free_pymbuf failed...ret=%d, pid=%d", i, ret,
						     pid);
					// return -1;
				}
				if (print_log == 0) {
					vio_get_timeval(&gap_end_free_tv);
					test_vio_info(
						"pipe(%d) pid: %d get HB_VIO_PYM_COMMON_DATA gap %llu ms (run pym(%llu)ms + free pym(%llu)ms\n) ",
						i, pid, vio_test_utils_get_cost_time_ms(&cur_time_tv, &gap_end_free_tv),
						vio_test_utils_get_cost_time_ms(&cur_time_tv, &gap_start_free_tv),
						vio_test_utils_get_cost_time_ms(&gap_start_free_tv, &gap_end_free_tv));
				}
			}
		}
		if (data_type & BIT(HB_VIO_PYM_DATA_V2)) {
			if (get_data_api == 1) {
				ret = hb_vio_get_data_conditional(i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2, cond_time);
			} else {
				ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2);
			}
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_vio_get_data(%d) failed...ret=%d, pid=%d", i,
					     HB_VIO_PYM_DATA_V2, ret, pid);
				fail_cnt[i]++;
				if (fail_cnt[i] >= MAX_GET_FAIL_COUNT) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
				// return -1;
			} else {
				if (print_log == 0) {
					print_debug_info(pid, i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2, &cur_time_tv);
					if (j == 0) {
						vpm_test_calculate_fps(1, 0, pipeline_id);
					} else if (j == (get_data_loops - 1)) {
						vpm_test_calculate_fps(0, 1, pipeline_id);
					} else {
						vpm_test_calculate_fps(0, 0, pipeline_id);
					};
				}
			}
			if (need_dump && (j % need_dump == 0)) {
				dump_pym_v2(i, pym_img_info_v2, j, pid);
			}
			if (pym_img_info_v2.pym_img_info.water_mark_line == 8) {
				if (print_log == 0) {
					vio_get_timeval(&gap_start_free_tv);
				}
#ifdef ENABLE_BPU
				info->pym_img_info_v2 = &pym_img_info_v2;
				PYM_LAYER_TYPE enable_layer = (PYM_LAYER_TYPE)info->enable_layer;
				info->work_count++;
				ret = bpu_module_process(info->pipe_id, info->core_mask, info->work_count,
							 HB_VIO_PYM_DATA_V2, info->pym_img_info_v2, enable_layer, NULL,
							 g_hbm_type);
				if (ret != 0) {
					test_vio_bad("pipe(%d) bpu_module_process failed...ret=%d", info->pipe_id, ret);
					return -1;
				}
#endif // ENABLE_BPU

#ifdef ENABLE_HBPLAYER
				if (hb_player_enable) {
					PYM_LAYER_TYPE enable_layer = (PYM_LAYER_TYPE)info->enable_layer;
					pym_img_hbplayer_show(&pym_img_info_v2, enable_layer);
				}
#endif

				ret = hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2);
				if (ret != 0) {
					test_vio_bad("pipe(%d) hb_vio_free_pymbuf failed...ret=%d, pid=%d", i, ret,
						     pid);
					// return -1;
				}
				if (print_log == 0) {
					vio_get_timeval(&gap_end_free_tv);
					test_vio_info(
						"pipe(%d) pid: %d get HB_VIO_PYM_DATA_V2 gap %llu ms (run pym(%llu)ms + free pym(%llu)ms\n) ",
						i, pid, vio_test_utils_get_cost_time_ms(&cur_time_tv, &gap_end_free_tv),
						vio_test_utils_get_cost_time_ms(&cur_time_tv, &gap_start_free_tv),
						vio_test_utils_get_cost_time_ms(&gap_start_free_tv, &gap_end_free_tv));
				}
			}
		}
		if (data_type & BIT(HB_VIO_ISP_YUV_DATA)) {
			ret = hb_vio_get_data(i, HB_VIO_ISP_YUV_DATA, &isp_buf);
			if (ret != 0) {
				test_vio_bad("pipe(%d) date_type(HB_VIO_ISP_YUV_DATA) get failed..., pid: %d", i, pid);
				fail_cnt[i]++;
				if (fail_cnt[i] >= MAX_GET_FAIL_COUNT) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
			} else {
				if (print_log == 0) {
					print_debug_info(pid, i, HB_VIO_ISP_YUV_DATA, &isp_buf, &cur_time_tv);
					if (j == 0) {
						vpm_test_calculate_fps(1, 0, pipeline_id);
					} else if (j == (get_data_loops - 1)) {
						vpm_test_calculate_fps(0, 1, pipeline_id);
					} else {
						vpm_test_calculate_fps(0, 0, pipeline_id);
					};
				}
				if (need_dump && (j % need_dump == 0)) {
					if (isp_yuv_type == 0) { //yuv420sp
						dump_yuv(i, isp_buf, HB_VIO_ISP_YUV_DATA, j, pid);
					} else if (isp_yuv_type == 1) { //yuv422
						dump_yuv_nv16(i, isp_buf, HB_VIO_ISP_YUV_DATA, j, pid);
					}
				}
				ret = hb_vio_free_ispbuf(i, &isp_buf);
				if (ret != 0) {
					test_vio_bad("pipe(%d) free ispbuf failed..., pid: %d", i, pid);
				}
			}
		}
		if (data_type & BIT(HB_VIO_GDC_DATA)) {
			if (get_data_api == 1) {
				ret = hb_vio_get_data_conditional(i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2, cond_time);
			} else {
				ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2);
			}
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_vio_get_data(%d) failed...ret=%d, pid=%d", i,
					     HB_VIO_PYM_DATA_V2, ret, pid);
				fail_cnt[i]++;
				if (fail_cnt[i] >= MAX_GET_FAIL_COUNT) {
					test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
					break;
				}
			} else {
				if (j == 0) {
					vpm_test_calculate_fps(1, 0, pipeline_id);
				} else if (j == (get_data_loops - 1)) {
					vpm_test_calculate_fps(0, 1, pipeline_id);
				} else {
					vpm_test_calculate_fps(0, 0, pipeline_id);
				};

#ifdef ENABLE_BPU
				info->pym_img_info_v2 = &pym_img_info_v2;
				PYM_LAYER_TYPE enable_layer = (PYM_LAYER_TYPE)info->enable_layer;
				info->work_count++;
				ret = bpu_module_process(info->pipe_id, info->core_mask, info->work_count,
							 HB_VIO_PYM_DATA_V2, info->pym_img_info_v2, enable_layer, NULL,
							 g_hbm_type);
				if (ret != 0) {
					test_vio_bad("pipe(%d) bpu_module_process failed...ret=%d", info->pipe_id, ret);
				}
#endif // ENABLE_BPU

#ifdef ENABLE_HBPLAYER
				if (hb_player_enable) {
					PYM_LAYER_TYPE enable_layer = (PYM_LAYER_TYPE)info->enable_layer;
					pym_img_hbplayer_show(&pym_img_info_v2, enable_layer);
				}
#endif

				gdc_buf_in.img_info = pym_img_info_v2.pym_img_info;
				gdc_buf_in.img_addr = pym_img_info_v2.src_out;
				memset(&gdc_buf_out, 0, sizeof(gdc_buf_out));

				// if(need_dump && (j % need_dump == 0)){
				// 	dump_yuv(i, gdc_buf_in, HB_VIO_GDC1_DATA, j, pid);
				// }

				vio_get_timeval(&gap_start_run_tv);

				if (gdc_pipe_mask & BIT(i)) {
					ret = hb_vio_run_gdc(i, &gdc_buf_in, &gdc_buf_out, gdc_rotate[pipeline_id]);
					if (ret != 0) {
						test_vio_bad("pipe(%d) hb_vio_run_gdc failed...ret=%d, pid=%d", i, ret,
							     pid);
					}
					vio_get_timeval(&gap_end_run_tv);
				}
			}
			if (gdc_pipe_mask & BIT(i)) {
				if (need_dump && (j % need_dump == 0)) {
					dump_yuv(i, gdc_buf_out, HB_VIO_GDC_DATA, j, pid);
				}
				vio_get_timeval(&gap_start_free_tv);
			}
			ret = hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V2, &pym_img_info_v2);
			if (ret != 0) {
				test_vio_bad("pipe(%d) hb_vio_free_pymbuf failed...ret=%d, pid=%d", i, ret, pid);
				// return -1;
			}
			if (gdc_pipe_mask & BIT(i)) {
				ret = hb_vio_free_gdcbuf(i, &gdc_buf_out);
				if (ret != 0) {
					test_vio_bad("pipe(%d) hb_vio_free_gdcbuf failed...ret=%d, pid=%d", i, ret,
						     pid);
					// return -1;
				}
			}
			if (print_log == 0) {
				vio_get_timeval(&gap_end_free_tv);
				test_vio_info(
					"pipe(%d) pid: %d gap %llu ms (get pym(%llu)ms + run gdc(%llu)ms + dump gdc(%llu)ms + free pym+gdc(%llu)\n) ",
					i, pid, vio_test_utils_get_cost_time_ms(&cur_time_tv, &gap_end_free_tv),
					vio_test_utils_get_cost_time_ms(&cur_time_tv, &gap_start_run_tv),
					vio_test_utils_get_cost_time_ms(&gap_start_run_tv, &gap_end_run_tv),
					vio_test_utils_get_cost_time_ms(&gap_end_run_tv, &gap_start_free_tv),
					vio_test_utils_get_cost_time_ms(&gap_start_free_tv, &gap_end_free_tv));
			}
		}
		if (print_log == 0) {
			print_fps_info(pid, i, data_type, &time_last, &time_start_fps, &fps_cnt);
			vio_get_timeval(&cur_time_tv);
			if (open_get_ae_awb_stat_2a != 0) {
				//get_ae_awb_stat_2a(pipeline_id);
			}
		}
	}
	return 0;
}

int isp_ddr_run_pym(int pipe_id, int pid, struct timeval cur_time)
{
	hb_vio_buffer_t isp_buf = { 0 };
	int ret = 0;
	int result = 0;

	ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &isp_buf);
	if (ret != 0) {
		test_vio_bad("pipe(%d) date_type(HB_VIO_ISP_YUV_DATA) get failed..., pid: %d", pipe_id, pid);
		fail_cnt[pipe_id]++;
		result = -1;
	} else {
		if (print_log == 0) {
			print_debug_info(pid, pipe_id, HB_VIO_ISP_YUV_DATA, &isp_buf, &cur_time);
		}
		ret = hb_vio_run_pym(pipe_id, &isp_buf);
		if (ret != 0) {
			test_vio_bad("pipe(%d) run pym failed..., ret=%d, pid: %d", pipe_id, ret, pid);
			result = -1;
		}
		hb_vio_free_ispbuf(pipe_id, &isp_buf);
	}
	return result;
}

static int cimdma_run_pym(int pipe_id, int pid, struct timeval cur_time)
{
	hb_vio_buffer_t cim_yuv_buf = { 0 };
	int ret = 0;
	ret = hb_cam_get_data(pipe_id, HB_CAM_YUV_DATA, &cim_yuv_buf);
	if (ret != 0) {
		test_vio_bad("pipe(%d) hb_cam_get_data(HB_CAM_YUV_DATA) failed...ret=%d, pid=%d", pipe_id, ret, pid);
		fail_cnt[pipe_id]++;
	} else {
		if (print_log == 0) {
			print_debug_info(pid, pipe_id, HB_VIO_CIM_YUV_DATA, &cim_yuv_buf, &cur_time);
		}
	}
	ret = hb_vio_run_pym(pipe_id, &cim_yuv_buf);
	if (ret != 0) {
		test_vio_bad("pipe(%d) run pym failed..., ret=%d, pid: %d", pipe_id, ret, pid);
	}
	ret = hb_cam_free_data(pipe_id, HB_CAM_YUV_DATA, &cim_yuv_buf);
	if (ret != 0) {
		test_vio_bad("pipe(%d) hb_cam_free_data failed...ret=%d, pid=%d", pipe_id, ret, pid);
	}
	return ret;
}

int get_data_consecutively(work_info_t *info)
{
	pym_buffer_v2_t pym_buf_v2[21] = {
		{ 0 },
	};
	pym_buffer_common_t pym_buf_common[21] = {
		{ 0 },
	};
	int data_type = info->data_type;
	int i = info->pipe_id;
	int need_dump = info->need_dump;
	int pid = getpid();
	int ret = 0;
	int k = 0;
	int buf_num = 0;

	struct timeval time_last = { 0 };
	struct timeval time_start_fps = { 0 };
	int fps_cnt = 0;

	struct timeval cur_time_tv = { 0 };
	struct timeval gap_end_time_tv = { 0 };
	struct timeval gap_start_run_tv = { 0 };
	struct timeval gap_end_run_tv = { 0 };
	struct timeval gap_start_free_tv = { 0 };
	struct timeval gap_end_free_tv = { 0 };

	struct timeval getdata_start_time = { 0 };
	struct timeval getdata_end_time = { 0 };

	vio_get_timeval(&time_last);
	vio_get_timeval(&time_start_fps);
	vio_get_timeval(&cur_time_tv);

	if (get_frame_num > 20) {
		test_vio_bad("get_frame_num cannot larger than 20");
		return -1;
	}

	for (int j = 0; j < get_data_loops; j++) {
		if (print_log == 0) {
			test_vio_info("pipe(%d) loop j=%d, pid=%d", i, j, pid);
		}
		memset(&pym_buf_v2, 0, sizeof(pym_buf_v2));
		memset(&pym_buf_common, 0, sizeof(pym_buf_common));
		buf_num = 0;

		if (data_type & BIT(HB_VIO_PYM_COMMON_DATA)) {
			for (k = 0; k < get_frame_num; k++) {
				vio_get_timeval(&getdata_start_time);
				vio_get_timeval(&cur_time_tv);
				if (info->vio_mode == 0) {
					ret = isp_ddr_run_pym(i, pid, cur_time_tv);
				}
				if (cimdma_ddr_pym_mask & BIT(i)) {
					ret = cimdma_run_pym(i, pid, cur_time_tv);
				}
				for (int l = 0; l < 100; l++) {
					ret = hb_vio_get_data(i, HB_VIO_PYM_COMMON_DATA, &pym_buf_common[k]);
					if (ret == -24) {
						test_vio_info("pipe(%d) get data failed error code 24 pid:%d", i, pid);
						usleep(20 * 1000);
						continue;
					}
					break;
				}
				vio_get_timeval(&getdata_end_time);

				if ((ret == -6504) || (ret == -6505)) {
					test_vio_info("pipe(%d) hb_vio_get_data(%d) failed...ret=%d, pid=%d", i,
						      HB_VIO_PYM_COMMON_DATA, ret, pid);
					test_vio_info("pipe(%d) maximum buf num (%d), j=(%d)", i, buf_num, j);
					if ((expected_buf_num[i] > 0) && (buf_num != expected_buf_num[i])) {
						test_vio_bad(
							"pipe(%d) get buf num (%d) is different from expected (%d), j=(%d)",
							i, buf_num, expected_buf_num[i], j);
					}
					if (((info->vio_mode == 0) || (cimdma_ddr_pym_mask & BIT(i))) &&
					    (1000 < time_cost_ms(&getdata_start_time, &getdata_end_time)) &&
					    (pingpong_flag[i] == 0)) {
						test_vio_bad(
							"pipe(%d) feedback pym didn't return at once, get data cost time %d ms, j=(%d)",
							i, time_cost_ms(&getdata_start_time, &getdata_end_time), j);
					}
					break;
				} else if (ret != 0) {
					test_vio_bad("pipe(%d) hb_vio_get_data(%d) failed...ret=%d, pid=%d", i,
						     HB_VIO_PYM_COMMON_DATA, ret, pid);
					fail_cnt[i]++;
				} else {
					if (pym_buf_common[k].pym_img_info.water_mark_line == 8) {
						buf_num += 1;
					}
					if (print_log == 0) {
						print_debug_info(pid, i, HB_VIO_PYM_COMMON_DATA, &pym_buf_common[k],
								 &cur_time_tv);
						if ((j == 0) && (k == 0)) {
							vpm_test_calculate_fps(1, 0, i);
						} else if ((j == (get_data_loops - 1)) && (k == get_frame_num - 1)) {
							vpm_test_calculate_fps(0, 1, i);
						} else {
							vpm_test_calculate_fps(0, 0, i);
						};
					}
				}
				if (need_dump && (j % need_dump == 0)) {
					dump_pym_common(i, pym_buf_common[k], j, pid);
				}
			}
			if (fail_cnt[i] >= MAX_GET_FAIL_COUNT) {
				test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
				break;
			}
			for (k = 0; k < get_frame_num; k++) {
				if (pym_buf_common[k].pym_img_info.water_mark_line == 8) {
					if (print_log == 0) {
						vio_get_timeval(&gap_start_free_tv);
					}
					ret = hb_vio_free_pymbuf(i, HB_VIO_PYM_COMMON_DATA, &pym_buf_common[k]);
					if (ret != 0) {
						test_vio_bad("pipe(%d) hb_vio_free_pymbuf failed...ret=%d, pid=%d", i,
							     ret, pid);
						// return -1;
					}
					if (print_log == 0) {
						vio_get_timeval(&gap_end_free_tv);
						test_vio_info("pipe(%d) pid: %d free pym(%llu)ms\n ", i, pid,
							      vio_test_utils_get_cost_time_ms(&gap_start_free_tv,
											      &gap_end_free_tv));
					}
				}
			}
		}

		if (data_type & BIT(HB_VIO_PYM_DATA_V2)) {
			for (k = 0; k < get_frame_num; k++) {
				vio_get_timeval(&getdata_start_time);
				vio_get_timeval(&cur_time_tv);
				if (info->vio_mode == 0) {
					ret = isp_ddr_run_pym(i, pid, cur_time_tv);
				}
				if (cimdma_ddr_pym_mask & BIT(i)) {
					ret = cimdma_run_pym(i, pid, cur_time_tv);
				}
				for (int l = 0; l < 100; l++) {
					ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V2, &pym_buf_v2[k]);
					if (ret == -24) {
						test_vio_info("pipe(%d) get data failed error code 24 pid:%d", i, pid);
						usleep(20 * 1000);
						continue;
					}
					break;
				}
				vio_get_timeval(&getdata_end_time);

				if ((ret == -6504) || (ret == -6505)) {
					test_vio_info("pipe(%d) hb_vio_get_data(%d) failed...ret=%d, pid=%d", i,
						      HB_VIO_PYM_DATA_V2, ret, pid);
					test_vio_info("pipe(%d) maximum buf num (%d), j=(%d)", i, buf_num, j);
					if ((expected_buf_num[i] > 0) && (buf_num != expected_buf_num[i])) {
						test_vio_bad(
							"pipe(%d) get buf num (%d) is different from expected (%d), j=(%d)",
							i, buf_num, expected_buf_num[i], j);
					}
					if (((info->vio_mode == 0) || (cimdma_ddr_pym_mask & BIT(i))) &&
					    (1000 < time_cost_ms(&getdata_start_time, &getdata_end_time)) &&
					    (pingpong_flag[i] == 0)) {
						test_vio_bad(
							"pipe(%d) feedback pym didn't return at once, get data cost time %d ms, j=(%d)",
							i, time_cost_ms(&getdata_start_time, &getdata_end_time), j);
					}
					break;
				} else if (ret != 0) {
					test_vio_bad("pipe(%d) hb_vio_get_data(%d) failed...ret=%d, pid=%d", i,
						     HB_VIO_PYM_DATA_V2, ret, pid);
					fail_cnt[i]++;
				} else {
					//test_vio_info("pipe(%d) hb_vio_get_data(%d) success, k=(%d)...pid=%d", i, HB_VIO_PYM_DATA_V2, k, pid);
					if (pym_buf_v2[k].pym_img_info.water_mark_line == 8) {
						buf_num += 1;
					}
					if (print_log == 0) {
						print_debug_info(pid, i, HB_VIO_PYM_DATA_V2, &pym_buf_v2[k],
								 &cur_time_tv);
						if ((j == 0) && (k == 0)) {
							vpm_test_calculate_fps(1, 0, i);
						} else if ((j == (get_data_loops - 1)) && (k == get_frame_num - 1)) {
							vpm_test_calculate_fps(0, 1, i);
						} else {
							vpm_test_calculate_fps(0, 0, i);
						};
					}
				}
				if (need_dump && (j % need_dump == 0)) {
					ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)pym_buf_v2[k].src_out.addr[0],
									       pym_buf_v2[k].pym_img_info.size[0]);
					if (ret != 0) {
						test_vio_bad(
							"get_data pipe(%d) hb_mem_invalidate_buf_with_vaddr failed...ret=%d, pid=%d",
							i, ret, pid);
						// return -1;
					}
					dump_pym_v2(i, pym_buf_v2[k], j, pid);
				}
			}

			if (fail_cnt[i] >= MAX_GET_FAIL_COUNT) {
				test_vio_bad("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
				break;
			}

			for (k = 0; k < get_frame_num; k++) {
				if (pym_buf_v2[k].pym_img_info.water_mark_line == 8) {
					if (print_log == 0) {
						vio_get_timeval(&gap_start_free_tv);
					}
					ret = hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V2, &pym_buf_v2[k]);
					if (ret != 0) {
						test_vio_bad("pipe(%d) hb_vio_free_pymbuf failed...ret=%d, pid=%d", i,
							     ret, pid);
						// return -1;
					}
					if (print_log == 0) {
						vio_get_timeval(&gap_end_free_tv);
						test_vio_info("pipe(%d) pid: %d free pym(%llu)ms\n ", i, pid,
							      vio_test_utils_get_cost_time_ms(&gap_start_free_tv,
											      &gap_end_free_tv));
					}
				}
			}
		}
		if (print_log == 0) {
			print_fps_info(pid, i, data_type, &time_last, &time_start_fps, &fps_cnt);
			vio_get_timeval(&cur_time_tv);
		}
	}
	return 0;
}

void *pym_data_worker(void *arg)
{
	work_info_t *info = (work_info_t *)arg;
	test_vio_info(
		"pym_data_worker:thid=%u, pipeline_id=%d, data_types=%d, get_data_loops=%d, vio_mode=%d, need_dump",
		(uint)info->thid, info->pipe_id, info->data_type, info->get_data_loops, info->vio_mode,
		info->need_dump);
	if (need_bpu_codec) {
		// get_data_to_bpu_codec(info);
	} else if (bpu_func_test) {
		get_data_to_bpu(info);
	} else if (get_frame_num) {
		get_data_consecutively(info);
	} else if (need_codec) {
		//get_codec_data(info);
	} else {
		get_data(info->pipe_id, info->data_type, info->vio_mode, info->get_data_loops, info->need_dump,
			 info->open_get_ae_awb_stat_2a);
	}
	test_vio_info("pipe(%d) pym_data_worker done!!!", info->pipe_id);
	fb_exit[info->pipe_id] = 1;
	return NULL;
}

void dump_pym_common(int pipeline_id, pym_buffer_common_t pym_buf, int k, int pid)
{
	test_vio_info("dump pym common...");
	char file_name[256] = { 0 };
	int size = -1;
	for (int i = 0; i < 6; i++) {
		snprintf(file_name, sizeof(file_name),
			 "./pid%05d_pym_j3_pipe%02d_loop%06d_frameid%012d_timestamp%015lu_basic_layer_DS%d_%d_%d.yuv",
			 pid, pipeline_id, k, pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.time_stamp, i,
			 pym_buf.pym[i].width, pym_buf.pym[i].height);
		size = pym_buf.pym[i].width * pym_buf.pym[i].height;
		if (size == 0) {
			continue;
		}
		PymDumpToFile2plane(file_name, pym_buf.pym[i].addr[0], pym_buf.pym[i].addr[1],
				    pym_buf.pym[i].width * pym_buf.pym[i].height,
				    pym_buf.pym[i].width * pym_buf.pym[i].height / 2, pym_buf.pym[i].width,
				    pym_buf.pym[i].height, pym_buf.pym[i].stride_size);
	}
}

void dump_pym_v2(int pipeline_id, pym_buffer_v2_t pym_buf, int k, int pid)
{
	test_vio_info("dump dump_pym_v2 ...");
	char file_name[256] = { 0 };
	int size = -1;
	for (int i = 0; i < 5; i++) {
		snprintf(file_name, sizeof(file_name),
			 "./pid%05d_pym_v2_pipe%02d_loop%06d_frameid%012d_timestamp%015lu_ds%d_%d_%d.yuv", pid,
			 pipeline_id, k, pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.time_stamp, i,
			 pym_buf.ds_roi[i].width, pym_buf.ds_roi[i].height);
		size = pym_buf.ds_roi[i].width * pym_buf.ds_roi[i].height;
		if (size == 0) {
			test_vio_info("pym_buf.ds_roi[%d].width=%d, height=%d", i, pym_buf.ds_roi[i].width,
				      pym_buf.ds_roi[i].height);
		} else {
			PymDumpToFile2plane(file_name, pym_buf.ds_roi[i].addr[0], pym_buf.ds_roi[i].addr[1], size,
					    size / 2, pym_buf.ds_roi[i].width, pym_buf.ds_roi[i].height,
					    pym_buf.ds_roi[i].stride_size);
		}

		snprintf(file_name, sizeof(file_name),
			 "./pid%05d_pym_v2_pipe%02d_loop%06d_frameid%012d_timestamp%015lu_gs%d_%d_%d.yuv", pid,
			 pipeline_id, k, pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.time_stamp, i,
			 pym_buf.gs[i].width, pym_buf.gs[i].height);
		size = pym_buf.gs[i].width * pym_buf.gs[i].height;
		if (size == 0) {
			test_vio_info("pym_buf.gs[%d].width=%d, height=%d", i, pym_buf.gs[i].width,
				      pym_buf.gs[i].height);
		} else {
			PymDumpToFile2plane(file_name, pym_buf.gs[i].addr[0], pym_buf.gs[i].addr[1], size, size / 2,
					    pym_buf.gs[i].width, pym_buf.gs[i].height, pym_buf.gs[i].stride_size);
		}

		snprintf(file_name, sizeof(file_name),
			 "./pid%05d_pym_v2_pipe%02d_loop%06d_frameid%012d_timestamp%015lu_bl%d_%d_%d.yuv", pid,
			 pipeline_id, k, pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.time_stamp, i,
			 pym_buf.bl[i].width, pym_buf.bl[i].height);
		size = pym_buf.bl[i].width * pym_buf.bl[i].height;
		if (size == 0) {
			test_vio_info("pym_buf.bl[%d].width=%d, height=%d", i, pym_buf.bl[i].width,
				      pym_buf.bl[i].height);
		} else {
			PymDumpToFile2plane(file_name, pym_buf.bl[i].addr[0], pym_buf.bl[i].addr[1], size, size / 2,
					    pym_buf.bl[i].width, pym_buf.bl[i].height, pym_buf.bl[i].stride_size);
		}
	}

	snprintf(file_name, sizeof(file_name),
		 "./pid%05d_pym_v2_pipe%02d_loop%06d_frameid%012d_timestamp%015lu_ds%d_%d_%d.yuv", pid, pipeline_id, k,
		 pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.time_stamp, 5, pym_buf.ds_roi[5].width,
		 pym_buf.ds_roi[5].height);
	size = pym_buf.ds_roi[5].width * pym_buf.ds_roi[5].height;
	if (size != 0) {
		PymDumpToFile2plane(file_name, pym_buf.ds_roi[5].addr[0], pym_buf.ds_roi[5].addr[1], size, size / 2,
				    pym_buf.ds_roi[5].width, pym_buf.ds_roi[5].height, pym_buf.ds_roi[5].stride_size);
	}

	snprintf(file_name, sizeof(file_name),
		 "./pid%05d_pym_v2_pipe%02d_loop%06d_frameid%012d_timestamp%015lu_src_%d_%d.yuv", pid, pipeline_id, k,
		 pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.time_stamp, pym_buf.src_out.width,
		 pym_buf.src_out.height);
	size = pym_buf.src_out.width * pym_buf.src_out.height;
	if (size != 0) {
		PymDumpToFile2plane(file_name, pym_buf.src_out.addr[0], pym_buf.src_out.addr[1], size, size / 2,
				    pym_buf.src_out.width, pym_buf.src_out.height, pym_buf.src_out.stride_size);
	}

	snprintf(file_name, sizeof(file_name),
		 "./pid%05d_pym_v2_pipe%02d_loop%06d_frameid%012d_timestamp%015lu_us_%d_%d.yuv", pid, pipeline_id, k,
		 pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.time_stamp, pym_buf.us_roi.width,
		 pym_buf.us_roi.height);
	size = pym_buf.us_roi.width * pym_buf.us_roi.height;
	if (size != 0) {
		PymDumpToFile2plane(file_name, pym_buf.us_roi.addr[0], pym_buf.us_roi.addr[1], size, size / 2,
				    pym_buf.us_roi.width, pym_buf.us_roi.height, pym_buf.us_roi.stride_size);
	}
}

int dumpToFile2plane_custom(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1,
			    unsigned int src_witdh, unsigned int act_witdh, unsigned int act_height)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		test_vio_info("open(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size + size1);

	if (buffer == NULL) {
		test_vio_info("ERR:malloc file");
		fclose(yuvFd);
		return -1;
	}

	//act buf size 256*512            need    write  256 one times , 512 times
	//origin buf size src_witdh * 720      need    write  1280 one times , 720 times
	//so act need skip with width(256)

	//printf(" dump yuv stride_size > need size \r\n");
	//printf("size : %d \n",size );
	//printf("size1 : %d \n",size1 );

	unsigned int i = 0;
	int j = 0;
	int j1 = 0;

	unsigned int cnt_skip = 0;

	for (i = 0; i < size; i++) {
		if (i % src_witdh == 0) {
			cnt_skip++;
			if (cnt_skip > act_height)
				break;
		}
		if (i % src_witdh < act_witdh) {
			*(buffer + j) = srcBuf[i];
			j++;
		}
	}

	cnt_skip = 0;

	for (i = 0; i < size1; i++) {
		if (i % src_witdh == 0) {
			cnt_skip++;
			if (cnt_skip > act_height / 2)
				break;
		}

		if (i % src_witdh < act_witdh) {
			*(buffer + j + j1) = srcBuf1[i];
			j1++;
		}
	}
	fflush(stdout);
	fwrite(buffer, 1, j + j1, yuvFd);
	fflush(yuvFd);

	if (yuvFd)
		fclose(yuvFd);
	if (buffer)
		free(buffer);

	test_vio_info("DEBUG:filedump(%s, size(%d) is successed!!\n", filename, size);

	return 0;
}

void dump_yuv_custom(int pipeline_id, hb_vio_buffer_t yuv_buf, int data_type, int k, int pid, int act_witdh,
		     int act_height)
{
	test_vio_info("dump dump_yuv_custom...");
	char file_name[256] = { 0 };

	// yuv_buf.img_addr.width=256;
	// yuv_buf.img_addr.height=512;
	// yuv_buf.img_addr.stride_size=256;

	snprintf(file_name, sizeof(file_name), "./dump_yuv_custom_pid%04d_pipe%02d_loop%06d_type%d_yuv420_%d_%d.yuv",
		 pid, pipeline_id, k, data_type, act_witdh, act_height);
	int size = yuv_buf.img_addr.stride_size * yuv_buf.img_addr.height;
	test_vio_info("dump yuv stride size: %d", yuv_buf.img_addr.stride_size);
	test_vio_info("dump yuv size: %d", size * 3 / 2);
	//dumpToFile2plane_custom(file_name, yuv_buf.img_addr.addr[0], yuv_buf.img_addr.addr[1], size, size/2);
	dumpToFile2plane_custom(file_name, yuv_buf.img_addr.addr[0], yuv_buf.img_addr.addr[1], size, size / 2,
				yuv_buf.img_addr.stride_size, act_witdh, act_height);
}

void dump_yuv(int pipeline_id, hb_vio_buffer_t yuv_buf, int data_type, int k, int pid)
{
	test_vio_info("dump dump_yuv...");
	char file_name[256] = { 0 };
	snprintf(file_name, sizeof(file_name), "./pid%04d_pipe%02d_loop%06d_type%d_yuv420_%d_%d.yuv", pid, pipeline_id,
		 k, data_type, yuv_buf.img_addr.width, yuv_buf.img_addr.height);
	int size = yuv_buf.img_addr.stride_size * yuv_buf.img_addr.height;
	test_vio_info("dump yuv stride size: %d", yuv_buf.img_addr.stride_size);
	test_vio_info("dump yuv size: %d", size * 3 / 2);
	dumpToFile2plane(file_name, yuv_buf.img_addr.addr[0], yuv_buf.img_addr.addr[1], size, size / 2);
}

void dump_yuv_nv16(int pipeline_id, hb_vio_buffer_t yuv_buf, int data_type, int k, int pid)
{
	test_vio_info("dump dump_yuv_yuv422...");
	char file_name[256] = { 0 };
	snprintf(file_name, sizeof(file_name), "./pid%04d_pipe%02d_loop%06d_type%d_yuv422_%d_%d.yuv", pid, pipeline_id,
		 k, data_type, yuv_buf.img_addr.width, yuv_buf.img_addr.height);
	int size = yuv_buf.img_addr.stride_size * yuv_buf.img_addr.height;
	test_vio_info("dump yuv stride size: %d", yuv_buf.img_addr.stride_size);
	test_vio_info("dump yuv size: %d", size * 2);
	dumpToFile2plane(file_name, yuv_buf.img_addr.addr[0], yuv_buf.img_addr.addr[1], size, size);
}

void *fb_raw_worker(void *arg)
{
	pid_t pid = getpid();
	fb_info_t *info = (fb_info_t *)arg;
	test_vio_info("fb_raw_worker start!");
	test_vio_info("thid=%u, pipeline_id=%d, data_type=%d,need_dump=%d", (uint)info->thid, info->pipe_id,
		      info->data_type, info->need_dump);
	int ret;
	int count = 0;
	hb_vio_buffer_t src_buf;
	hb_vio_buffer_t isp_buf;

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, &src_buf);
	char fb_src_file[256] = { 0 };
	snprintf(fb_src_file, sizeof(fb_src_file), "fb_%dp_%d.raw", src_buf.img_addr.height, info->pipe_id);
	char *fb_buf = read_file_to_buf(fb_src_file);
	if (fb_buf == NULL) {
		return NULL;
	}

	while (count < get_data_loops) {
		//to do
		// src_buf.img_addr.stride_size = src_buf.img_addr.width;
		// y_size = src_buf.img_addr.stride_size * src_buf.img_addr.height;
		// uv_size = y_size / 2;
		// memcpy(src_buf.img_addr.addr[0], fb_buf, y_size);
		// memcpy(src_buf.img_addr.addr[1], fb_buf+y_size, uv_size);
		// src_buf.img_info.size[0] = y_size;
		src_buf.img_addr.addr[0] = fb_buf;

		ret = hb_mem_flush_buf_with_vaddr((uint64_t)src_buf.img_addr.addr[0], src_buf.img_info.size[0]);
		if (ret != 0) {
			test_vio_bad("fb_raw_worker hb_mem_flush_buf_with_vaddr(%d) fail %d", info->pipe_id, ret);
			break;
		}
		usleep(30 * 1000);

		ret = hb_vio_run_raw(info->pipe_id, &src_buf, 30000);
		if (ret != 0) {
			test_vio_bad("hb_vio_run_raw(%d) fail %d", info->pipe_id, ret);
			break;
		}
		ret = hb_vio_get_data(info->pipe_id, HB_VIO_ISP_YUV_DATA, &isp_buf);
		if (ret != 0) {
			test_vio_bad("hb_vio_get_data HB_VIO_ISP_YUV_DATA, pipe_id:%d fail %d", info->pipe_id, ret);
			break;
		}
		if ((info->need_dump) && (count % info->need_dump == 0)) {
			ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)isp_buf.img_addr.addr[0],
							       isp_buf.img_info.size[0]);
			if (ret != 0) {
				test_vio_bad("fb_raw_worker hb_mem_invalidate_buf_with_vaddr((uint64_t)%d) fail %d",
					     info->pipe_id, ret);
				break;
			}
			dump_yuv(info->pipe_id, isp_buf, HB_VIO_ISP_YUV_DATA, count, pid);
		}
		ret = hb_vio_free_ispbuf(info->pipe_id, &isp_buf);
		test_vio_info("pipe(%d) date_type(HB_VIO_ISP_YUV_DATA) get ok..., pid: %d", info->pipe_id, pid);
	}

	free(fb_buf);
	test_vio_info("fb_raw_worker done!!!");
	return NULL;
}

char *read_file_to_buf(const char *file_name)
{
	struct stat statbuf;
	stat(file_name, &statbuf);
	int size = statbuf.st_size;
	test_vio_info("fb yuv size:%s  %d", file_name, size);

	char *buf = (char *)malloc(size);
	test_vio_info("malloc buffer %s.\n", "read_file_to_buf");
	memset(buf, 0, size);
	int img_in_fd = open(file_name, O_RDWR);
	int ret = read(img_in_fd, buf, size);
	if (ret != size) {
		test_vio_bad("read file failed... read size:%d, actual:%d", ret, size);
		free(buf);
		buf = NULL;
	}
	close(img_in_fd);
	return buf;
}

void *fb_yuv_worker(void *arg)
{
	pid_t pid = getpid();
	int count = 0;
	fb_info_t *info = (fb_info_t *)arg;
	test_vio_info("fb_yuv_worker start!");
	test_vio_info("thid=%u, pipeline_id=%d, data_type=%d,need_dump=%d, gdc_rotate=%d", (uint)info->thid,
		      info->pipe_id, info->data_type, info->need_dump, info->gdc_rotate);

	int ret;
	hb_vio_buffer_t src_buf;
	hb_vio_buffer_t dst_buf;
	pym_buffer_v2_t pym_buf;

	ret = hb_vio_get_data(info->pipe_id, info->data_type, &src_buf);
	if (ret != 0) {
		test_vio_info("pipeline_id=%d hb_vio_get_data type:%d failed, ret=%d", info->pipe_id, info->data_type,
			      ret);
		return NULL;
	}

	char fb_src_file[256] = { 0 };
	test_vio_info("src_buf.img_addr.height:", src_buf.img_addr.height);
	snprintf(fb_src_file, sizeof(fb_src_file), "fb_%dp_%d.yuv", src_buf.img_addr.height, info->pipe_id);
	char *fb_buf = read_file_to_buf(fb_src_file);
	if (fb_buf == NULL) {
		return NULL;
	}

	int y_size, uv_size;

	if (info->data_type == HB_VIO_GDC_FEEDBACK_SRC_DATA) {
		ret += hb_vio_free_gdcbuf(info->pipe_id, &src_buf);
		test_vio_info("hb_vio_free_gdcbuf pipe_id:%d, ret=%d", info->pipe_id, ret);
	} else if (info->data_type == HB_VIO_PYM_FEEDBACK_SRC_DATA) {
		ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
		test_vio_info("hb_vio_free_pymbuf pipe_id:%d, ret=%d", info->pipe_id, ret);
	}
	if (ret != 0) {
		test_vio_bad("get&free fb src type: %d fail %d", info->data_type, ret);
		return NULL;
	}

	// while(count < 10){
	while (count < get_data_loops) {
		// while(fb_exit[info->pipe_id] == 0){
		test_vio_info("yuv fb : %lu", count + 1);

		ret = hb_vio_get_data(info->pipe_id, info->data_type, &src_buf);
		if (ret != 0) {
			test_vio_bad("get fb src type: %d, pipe_id:%d fail... ret=%d", info->data_type, info->pipe_id,
				     ret);
			break;
		}
		if (count == 0) {
			vpm_test_calculate_fps(1, 0, info->pipe_id);
		} else if (count == (get_data_loops - 1)) {
			vpm_test_calculate_fps(0, 1, info->pipe_id);
		} else {
			vpm_test_calculate_fps(0, 0, info->pipe_id);
		};
		count++;
		test_vio_info("get fb src type: %d, pipe_id:%d ok... ret=%d", info->data_type, info->pipe_id, ret);
		test_vio_info("src buf stride size: %d", src_buf.img_addr.stride_size);
		test_vio_info("src buf width: %d, height: %d", src_buf.img_addr.width, src_buf.img_addr.height);
		src_buf.img_addr.stride_size = src_buf.img_addr.width;
		y_size = src_buf.img_addr.stride_size * src_buf.img_addr.height;
		uv_size = y_size / 2;
		memcpy(src_buf.img_addr.addr[0], fb_buf, y_size);
		memcpy(src_buf.img_addr.addr[1], fb_buf + y_size, uv_size);
		ret = hb_mem_flush_buf_with_vaddr((uint64_t)src_buf.img_addr.addr[0], y_size + uv_size);
		src_buf.img_info.size[0] = y_size;
		usleep(30 * 1000);

		if (info->data_type == HB_VIO_GDC_FEEDBACK_SRC_DATA) {
			if (gdc_cfg[info->pipe_id] == STEREOGRAPHIC) {
				info->gdc_rotate = 0;
			}
			ret = hb_vio_run_gdc(info->pipe_id, &src_buf, &dst_buf, info->gdc_rotate);
			if (ret != 0) {
				test_vio_bad("hb_vio_run_gdc(%d) failed... ret=%d", info->pipe_id, ret);
				break;
			}
			if (info->need_dump) {
				ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_buf.img_addr.addr[0],
								       dst_buf.img_info.size[0]);
				if (ret != 0) {
					test_vio_bad(
						"fb_yuv_worker hb_mem_invalidate_buf_with_vaddr((uint64_t)%d) fail %d",
						info->pipe_id, ret);
					break;
				}
				if ((gdc_cfg[info->pipe_id] == CUSTOM) || (gdc_cfg[info->pipe_id] == CUSTOM_CYLINDER) ||
				    (gdc_cfg[info->pipe_id] == STEREOGRAPHIC))
					dump_yuv_custom(info->pipe_id, dst_buf, HB_VIO_GDC_DATA, count, pid,
							act_witdh_custom, act_height_custom);
				else
					dump_yuv(info->pipe_id, dst_buf, HB_VIO_GDC_DATA, count, pid);
			}
			ret = hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
			ret += hb_vio_free_gdcbuf(info->pipe_id, &src_buf);
			if (ret != 0) {
				test_vio_bad("hb_vio_free_gdcbuf pipe_id:%d fail %d", info->pipe_id, ret);
				break;
			}
		} else if (info->data_type == HB_VIO_PYM_FEEDBACK_SRC_DATA) {
			ret = hb_vio_run_pym(info->pipe_id, &src_buf);
			if (ret != 0) {
				test_vio_bad("hb_vio_run_pym(%d) fail %d", info->pipe_id, ret);
				break;
			}
			// if(info->need_dump){
			// 	dump_yuv(info->pipe_id, src_buf, HB_VIO_PYM_FEEDBACK_SRC_DATA, count, pid);
			// }
			ret = hb_vio_get_data(info->pipe_id, HB_VIO_PYM_DATA_V2, &pym_buf);
			if (ret != 0) {
				test_vio_bad("hb_vio_get_data HB_VIO_PYM_DATA_V2, pipe_id:%d fail %d", info->pipe_id,
					     ret);
				break;
			}
			if ((info->need_dump) && (count % info->need_dump == 0)) {
				ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)pym_buf.src_out.addr[0],
								       pym_buf.pym_img_info.size[0]);
				if (ret != 0) {
					test_vio_bad(
						"fb_yuv hb_mem_invalidate_buf_with_vaddr HB_VIO_PYM_DATA_V2/HB_VIO_PYM_FEEDBACK_SRC_DATA, pipe_id:%d fail %d",
						info->pipe_id, ret);
					break;
				}
				dump_pym_v2(info->pipe_id, pym_buf, count, pid);
			}
			ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
			ret += hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V2, &pym_buf);
			if (ret != 0) {
				test_vio_bad(
					"hb_vio_free_pymbuf HB_VIO_PYM_DATA_V2/HB_VIO_PYM_FEEDBACK_SRC_DATA, pipe_id:%d fail %d",
					info->pipe_id, ret);
				break;
			}
		}
	}
	free(fb_buf);
	test_vio_info("free buffer %s.\n", "read_file_to_buf");
	test_vio_info("fb_yuv_worker done!!!");
	return NULL;
}

int time_cost_ms(struct timeval *start, struct timeval *end)
{
	int time_ms = -1;
	time_ms = (end->tv_sec - start->tv_sec) * 1000 + (end->tv_usec - start->tv_usec) / 1000;
	// test_vio_info("time cost %d ms", time_ms);
	return time_ms;
}

void parse_arr_args(char *optarg, int *ret)
{
	char *p = optarg, *d;
	int i = 0;
	test_vio_info("optarg %s", optarg);
	while (p && *p && i < MAX_PIPE) {
		d = strchr(p, ',');
		if (d)
			*d = '\0';
		ret[i] = atoi(p);
		test_vio_info("===========i %d ret[i] %d===========", i, ret[i]);
		i++;
		p = (d) ? (d + 1) : NULL;
	}
}

void *isp_data_worker(void *arg)
{
	work_info_t *info = (work_info_t *)arg;
	test_vio_info(
		"isp_data_worker:thid=%u, pipeline_id=%d, data_types=%d, get_data_loops=%d, vio_mode=%d, need_dump",
		(uint)info->thid, info->pipe_id, info->data_type, info->get_data_loops, info->vio_mode,
		info->need_dump);
	get_data(info->pipe_id, info->data_type, info->vio_mode, info->get_data_loops, info->need_dump, 0);
	test_vio_info("pipe(%d) isp_data_worker done!!!", info->pipe_id);
	fb_exit[info->pipe_id] = 1;
	return NULL;
}

void print_fps_info(int pid, int pipeline_id, VIO_DATA_TYPE_E data_type, struct timeval *time_last,
		    struct timeval *time_start_fps, int *fps_cnt)
{
	struct timeval time_now = { 0 };
	float fps = 0;
	int timecost = 0;

	vio_get_timeval(&time_now);
	timecost = time_cost_ms(time_last, &time_now);
	fps = 1000 / timecost;
	if (time_cost_ms(time_start_fps, &time_now) > 1000) {
		test_vio_info("pipe(%d) date_type(%d) time cost: %d ms, fps: %2f, fps_cnt: %d, pid: %d", pipeline_id,
			      data_type, timecost, fps, *fps_cnt, pid);

		int64_t time_measure_gap = time_cost_ms(time_start_fps, &time_now);
		float real_fps = 0.0;
		float real_gap = (float)time_measure_gap / 1000.0;
		real_fps = *fps_cnt / real_gap;
		test_vio_info("pipe(%d) , second average fps: %2f", pipeline_id, real_fps);
		*time_start_fps = time_now;
		*fps_cnt = 0;
	} else {
		test_vio_info("pipe(%d) date_type(%d) time cost: %d ms, fps: %2f, fps_cnt_1: %d, pid: %d", pipeline_id,
			      data_type, timecost, fps, *fps_cnt, pid);
	}
	*time_last = time_now;
	(*fps_cnt)++;
}

void print_debug_info(int pid, int pipeline_id, VIO_DATA_TYPE_E data_type, void *buf, struct timeval *frame_start)
{
	hb_vio_buffer_t *isp_buf = NULL;
	hb_vio_buffer_t *emb_buf = NULL;
	pym_buffer_common_t *pym_img_info_common = NULL;
	pym_buffer_v2_t *pym_img_info_v2 = NULL;

	uint64_t sys_tv_ms = 0, sys_now_ms = 0;

	struct timeval time_now = { 0 };
	int timecost_start = 0;
	int timecost_now = 0;

	vio_get_timeval(&time_now);
	sys_now_ms = time_now.tv_sec * 1000 * 1000 + time_now.tv_usec;
	timecost_start = vio_test_utils_get_cost_time_ms(frame_start, &time_now);

	if (data_type == HB_VIO_ISP_YUV_DATA) {
		isp_buf = (hb_vio_buffer_t *)buf;
		sys_tv_ms = isp_buf->img_info.tv.tv_sec * 1000 * 1000 + isp_buf->img_info.tv.tv_usec;

		test_vio_info(
			"pipe(%d) hb_vio_get_data(HB_VIO_ISP_YUV_DATA) ok...get cost %llu ms, frameid=%u, timestamp=%llu, tv=%llu, pid=%d",
			pipeline_id, timecost_start, isp_buf->img_info.frame_id, isp_buf->img_info.time_stamp,
			sys_tv_ms, pid);
	} else if (data_type == HB_VIO_PYM_COMMON_DATA) {
		pym_img_info_common = (pym_buffer_common_t *)buf;
		sys_tv_ms = pym_img_info_common->pym_img_info.tv.tv_sec * 1000 * 1000 +
			    pym_img_info_common->pym_img_info.tv.tv_usec;

		timecost_now = vio_test_utils_get_cost_time_ms(&(pym_img_info_common->pym_img_info.tv), &time_now);
		test_vio_info(
			"pipe(%d) hb_vio_get_data(HB_VIO_PYM_COMMON_DATA) ok...get cost %llu ms, frameid=%u, water_mark_line=%u, timestamp=%llu, tv=%llu, curtime=%llu, systime_imgtv_diff=%d ms, pid=%d",
			pipeline_id, timecost_start, pym_img_info_common->pym_img_info.frame_id,
			pym_img_info_common->pym_img_info.water_mark_line, pym_img_info_common->pym_img_info.time_stamp,
			sys_tv_ms, sys_now_ms, timecost_now, pid);
	} else if (data_type == HB_VIO_PYM_DATA_V2) {
		pym_img_info_v2 = (pym_buffer_v2_t *)buf;
		sys_tv_ms = pym_img_info_v2->pym_img_info.tv.tv_sec * 1000 * 1000 +
			    pym_img_info_v2->pym_img_info.tv.tv_usec;

		timecost_now = vio_test_utils_get_cost_time_ms(&(pym_img_info_v2->pym_img_info.tv), &time_now);
		test_vio_info(
			"pipe(%d) hb_vio_get_data(HB_VIO_PYM_DATA_V2) ok...get cost %llu ms, frameid=%u, water_mark_line=%u, timestamp=%llu, tv=%llu, curtime=%llu, systime_imgtv_diff=%d ms, pid=%d",
			pipeline_id, timecost_start, pym_img_info_v2->pym_img_info.frame_id,
			pym_img_info_v2->pym_img_info.water_mark_line, pym_img_info_v2->pym_img_info.time_stamp,
			sys_tv_ms, sys_now_ms, timecost_now, pid);
	} else if (data_type == HB_VIO_EMBED_DATA) {
		emb_buf = (hb_vio_buffer_t *)buf;
		sys_tv_ms = emb_buf->img_info.tv.tv_sec * 1000 * 1000 + emb_buf->img_info.tv.tv_usec;

		test_vio_info(
			"pipe(%d) hb_vio_get_data(HB_VIO_EMBED_DATA) ok...get cost %llu ms, frameid=%u, timestamp=%llu, tv=%llu, pid=%d",
			pipeline_id, timecost_start, emb_buf->img_info.frame_id, emb_buf->img_info.time_stamp,
			sys_tv_ms, pid);
	} else if (data_type == HB_VIO_ISP_RAW_DATA) {
		isp_buf = (hb_vio_buffer_t *)buf;
		sys_tv_ms = isp_buf->img_info.tv.tv_sec * 1000 * 1000 + isp_buf->img_info.tv.tv_usec;

		test_vio_info(
			"pipe(%d) hb_vio_get_data(HB_VIO_ISP_RAW_DATA) ok...get cost %llu ms, frameid=%u, timestamp=%llu, tv=%llu, pid=%d",
			pipeline_id, timecost_start, isp_buf->img_info.frame_id, isp_buf->img_info.time_stamp,
			sys_tv_ms, pid);
	} else if (data_type == HB_VIO_CIM_RAW_DATA) {
		isp_buf = (hb_vio_buffer_t *)buf;
		sys_tv_ms = isp_buf->img_info.tv.tv_sec * 1000 * 1000 + isp_buf->img_info.tv.tv_usec;

		test_vio_info(
			"pipe(%d) hb_vio_get_data(HB_VIO_CIM_RAW_DATA) ok...get cost %llu ms, frameid=%u, timestamp=%llu, tv=%llu, pid=%d",
			pipeline_id, timecost_start, isp_buf->img_info.frame_id, isp_buf->img_info.time_stamp,
			sys_tv_ms, pid);
	} else if (data_type == HB_VIO_CIM_YUV_DATA) {
		isp_buf = (hb_vio_buffer_t *)buf;
		sys_tv_ms = isp_buf->img_info.tv.tv_sec * 1000 * 1000 + isp_buf->img_info.tv.tv_usec;

		test_vio_info(
			"pipe(%d) hb_vio_get_data(HB_VIO_CIM_YUV_DATA) ok...get cost %llu ms, frameid=%u, timestamp=%llu, tv=%llu, pid=%d",
			pipeline_id, timecost_start, isp_buf->img_info.frame_id, isp_buf->img_info.time_stamp,
			sys_tv_ms, pid);

	} else {
		test_vio_info("not support data_type");
	}
}

int32_t test_vcs_set_sched_policy(int32_t priority)
{
	struct sched_param param;
	int32_t ret;
	param.sched_priority = priority;
	ret = sched_setscheduler(getpid(), SCHED_FIFO, &param);
	if (ret < 0) {
		test_vio_bad("set priority failed, ret:%d", ret);
		return -1;
	}
	return 0;
}

int get_pym_expected_buf_num(char *vio_cfg)
{
	char *content;
	long len;
	FILE *fp_json = NULL;
	cJSON *json_input = NULL;
	FILE *f_vioservice = NULL;
	int is_service_enabled = 0;

	f_vioservice = fopen("/sys/module/hobot_cim/parameters/vio_mp_en", "r");
	int is_service_enabled_ascii = fgetc(f_vioservice);
	if (is_service_enabled_ascii == 49) { // 49: ASCII 1
		is_service_enabled = 1;
	}

	fp_json = fopen(vio_cfg, "r");
	fseek(fp_json, 0, SEEK_END);
	len = ftell(fp_json);
	fseek(fp_json, 0, SEEK_SET);
	content = (char *)malloc(len + 1);
	fread(content, 1, len, fp_json);
	fclose(fp_json);

	json_input = cJSON_Parse(content);
	free(content);

	cJSON *pipeline_cJSON_Object = NULL;
	char pipeline_name[100] = { 0 };
	cJSON *pym_cJSON_Object = NULL;
	cJSON *pym_config_cJSON_Object = NULL;
	int pym_hw_id = 0;
	int pym_mode = 0;
	int pym_ouput_buf = 0;

	int tdmf_buf_num[3] = { 0 };
	int pym_hw_pipe_num[3] = { 0 };

	for (int i = 0; i < 16; i++) {
		snprintf(pipeline_name, sizeof(pipeline_name), "pipeline%d", i);
		pipeline_cJSON_Object = cJSON_GetObjectItem(json_input, pipeline_name);
		if (pipeline_cJSON_Object != NULL) {
			pym_cJSON_Object = cJSON_GetObjectItem(pipeline_cJSON_Object, "pym");
			pym_config_cJSON_Object = cJSON_GetObjectItem(pym_cJSON_Object, "pym_config");
			pym_hw_id = cJSON_GetObjectItem(pym_config_cJSON_Object, "pym_hw_id")->valueint;
			pym_mode = cJSON_GetObjectItem(pym_config_cJSON_Object, "pym_mode")->valueint;
			pym_ouput_buf = cJSON_GetObjectItem(pym_config_cJSON_Object, "output_buf_num")->valueint;
			if (cJSON_GetObjectItem(pym_config_cJSON_Object, "pingpong_ring") != NULL) {
				pingpong_flag[i] =
					cJSON_GetObjectItem(pym_config_cJSON_Object, "pingpong_ring")->valueint;
			} else {
				pingpong_flag[i] = 0;
			}
			test_vio_info("pipe %d pym_hw_id %d pym_mode %d pym_output_buf %d", i, pym_hw_id, pym_mode,
				      pym_ouput_buf);
			if (pym_mode != 3) {
				if (pingpong_flag[i] == 0) {
					expected_buf_num[i] = pym_ouput_buf;
				} else {
					expected_buf_num[i] = pym_ouput_buf - 2;
				}
			} else {
				expected_buf_num[i] = pym_hw_id - 3; //pym0: -3 , pym1: -2 , pym2: -1
				tdmf_buf_num[pym_hw_id] = pym_ouput_buf;
				pym_hw_pipe_num[pym_hw_id]++;
			}
		}
	}
	cJSON_Delete(json_input);

	for (int i = 0; i < 16; i++) {
		if (expected_buf_num[i] < 0) {
			expected_buf_num[i] =
				tdmf_buf_num[expected_buf_num[i] + 3] / pym_hw_pipe_num[expected_buf_num[i] + 3] - 2;
		}
		if ((is_service_enabled) && (expected_buf_num[i] > 0)) {
			expected_buf_num[i] -= 1;
		}
		test_vio_info("pipe(%d) expected_buf_num is %d", i, expected_buf_num[i]);
	}

	return 0;
}

void vcs_print_sns_info(cam_parameter_t *sp)
{
	test_vio_info("sns_param frame_length:%d line_length:%d width:%d height:%d fps:%f\n",
		      sp->sns_param.frame_length, sp->sns_param.line_length, sp->sns_param.width, sp->sns_param.height,
		      sp->sns_param.fps, sp->sns_param.pclk, sp->sns_param.exp_num, sp->sns_param.lines_per_second,
		      sp->sns_param.version);
	test_vio_info("sns_param pclk:%d exp_num:%d lines_per_second:%d version:%s\n", sp->sns_param.pclk,
		      sp->sns_param.exp_num, sp->sns_param.lines_per_second, sp->sns_param.version);
#ifdef ENABLE_RR2
	test_vio_info(
		"sns_param vendor:%s sensor_name:%s fov:%s bayer_pattern:%s calb_name:%s sensor_hw_version:%s reserved:%s\n",
		sp->sns_param.vendor, sp->sns_param.sensor_name, sp->sns_param.fov, sp->sns_param.bayer_pattern,
		sp->sns_param.calb_name, sp->sns_param.sensor_hw_version, sp->sns_param.reserved);
#endif
	test_vio_info(
		"sns_intrinsic_param major_version:%d minor_version:%d vendor_id:%d module_id:%d module_serial:0x%x\n",
		sp->sns_intrinsic_param.major_version, sp->sns_intrinsic_param.minor_version,
		sp->sns_intrinsic_param.vendor_id, sp->sns_intrinsic_param.module_id,
		sp->sns_intrinsic_param.module_serial);
	test_vio_info(
		"sns_intrinsic_param module_falg:0x%x efl_flag:0x%x cod_flag:0x%x pp_flag:0x%x distortion_flag:0x%x\n",
		sp->sns_intrinsic_param.module_falg, sp->sns_intrinsic_param.efl_flag, sp->sns_intrinsic_param.cod_flag,
		sp->sns_intrinsic_param.pp_flag, sp->sns_intrinsic_param.distortion_flag);
	test_vio_info(
		"sns_intrinsic_param image_height:%d image_width:%d crc32_1:0x%x crc_group1:0x%x distort_params:0x%x distort_model_type:%d\n",
		sp->sns_intrinsic_param.image_height, sp->sns_intrinsic_param.image_width,
		sp->sns_intrinsic_param.crc32_1, sp->sns_intrinsic_param.crc_group1,
		sp->sns_intrinsic_param.distort_params, sp->sns_intrinsic_param.distort_model_type);
	test_vio_info("sns_intrinsic_param serial_num:%s\n", sp->sns_intrinsic_param.serial_num);
	test_vio_info("sns_intrinsic_param pp_x:%f pp_y:%f cam_skew:%f\n", sp->sns_intrinsic_param.pp_x,
		      sp->sns_intrinsic_param.pp_y, sp->sns_intrinsic_param.cam_skew);
	test_vio_info("sns_intrinsic_param focal_u:%f focal_v:%f center_u:%f center_v=%f hfov=%f\n",
		      sp->sns_intrinsic_param.focal_u, sp->sns_intrinsic_param.focal_v,
		      sp->sns_intrinsic_param.center_u, sp->sns_intrinsic_param.center_v, sp->sns_intrinsic_param.hfov);
	test_vio_info("sns_intrinsic_param k1:%f k2:%f p1:%f p2:%f k3:%f k4:%f k5:%f k6:%f\n",
		      sp->sns_intrinsic_param.k1, sp->sns_intrinsic_param.k2, sp->sns_intrinsic_param.p1,
		      sp->sns_intrinsic_param.p2, sp->sns_intrinsic_param.k3, sp->sns_intrinsic_param.k4,
		      sp->sns_intrinsic_param.k5, sp->sns_intrinsic_param.k6);
	test_vio_info("sns_intrinsic_param k7:%f k8:%f k9:%f k10:%f k11:%f k12:%f k13:%f k14:%f\n",
		      sp->sns_intrinsic_param.k7, sp->sns_intrinsic_param.k8, sp->sns_intrinsic_param.k9,
		      sp->sns_intrinsic_param.k10, sp->sns_intrinsic_param.k11, sp->sns_intrinsic_param.k12,
		      sp->sns_intrinsic_param.k13, sp->sns_intrinsic_param.k14);
	test_vio_info("sns_intrinsic_param focal_u:%f focal_v_2:%f center_u_2:%f center_v_2:%f\n",
		      sp->sns_intrinsic_param.focal_u_2, sp->sns_intrinsic_param.focal_v_2,
		      sp->sns_intrinsic_param.center_u_2, sp->sns_intrinsic_param.center_v_2);
	test_vio_info("sns_intrinsic_param k1_2:%f k2_2:%f k3_2:%f k4_2:%f\n", sp->sns_intrinsic_param.k1_2,
		      sp->sns_intrinsic_param.k2_2, sp->sns_intrinsic_param.k3_2, sp->sns_intrinsic_param.k4_2);
}

void print_img_info(uint32_t pipe_id, VIO_INFO_TYPE_E info_type)
{
	chn_img_info_t *img_info;
	hb_mem_common_buf_t common_buf;
	int64_t buf_flags = HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN |
			    HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
	uint32_t i = 0;
	int ret = 0;

	if (info_type == HB_VIO_PYM_V3_IMG_INFO) {
		ret = hb_mem_alloc_com_buf(sizeof(chn_img_info_t) * HB_VIO_PYM_MAX_LAYER, buf_flags, &common_buf);
	} else if (info_type == HB_VIO_ISP_IMG_INFO) {
		ret = hb_mem_alloc_com_buf(sizeof(chn_img_info_t), buf_flags, &common_buf);
	} else {
		test_vio_bad("Unsupported info type !");
		return;
	}

	if (ret != 0) {
		test_vio_bad("Img info buf alloc failed. ret  = %d", ret);
	}

	img_info = (chn_img_info_t *)common_buf.virt_addr;
	memset(img_info, 0, common_buf.size);

	ret = hb_vio_get_param(pipe_id, info_type, img_info);
	if (ret != 0) {
		test_vio_bad("hb_vio_get_param failed. ret  = %d", ret);
	} else {
		if (info_type == HB_VIO_PYM_V3_IMG_INFO) {
			for (i = 0; i < HB_VIO_PYM_MAX_LAYER; i++) {
				test_vio_debug(
					"=====================================PYM INFO======================================");
				test_vio_debug("pipe %d pym layer %d buffer count %d", pipe_id, i,
					       (img_info + i)->buf_count);
				test_vio_debug("pipe %d pym layer %d format %d", pipe_id, i, (img_info + i)->format);
				test_vio_debug("pipe %d pym layer %d width %d", pipe_id, i, (img_info + i)->width);
				test_vio_debug("pipe %d pym layer %d height %d", pipe_id, i, (img_info + i)->height);
			}
		} else if (info_type == HB_VIO_ISP_IMG_INFO) {
			test_vio_debug(
				"=====================================ISP INFO======================================");
			test_vio_debug("pipe %d isp buffer count %d", pipe_id, img_info->buf_count);
			test_vio_debug("pipe %d isp format %d", pipe_id, img_info->format);
			test_vio_debug("pipe %d isp width %d", pipe_id, img_info->width);
			test_vio_debug("pipe %d isp height %d", pipe_id, img_info->height);
		}
	}
	hb_mem_free_buf(common_buf.fd);
}

void dump_adv_user(int pid, int pipe_id, int count, int need_dump, hb_vio_buffer_t dst_buf)
{
	if (need_dump && (count % need_dump == 0)) {
		char file_name[100];
		snprintf(file_name, sizeof(file_name), "./pid%d_pipe%d_loop%d_gdc_%d_%d.yuv", pid, pipe_id, count,
			 dst_buf.img_addr.width, dst_buf.img_addr.height);
		dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
				 dst_buf.img_addr.width * dst_buf.img_addr.height,
				 dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
	}
}

void *fb_gdc_adv_user_worker(void *arg)
{
	int count = 0;
	fb_info_t *info = (fb_info_t *)arg;
	hb_vio_buffer_t src_buf[4];
	hb_vio_buffer_t dst_buf[4];
	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int rotate = info->gdc_rotate;
	uint8_t loop_flag = 0;
	char gdc_src_pic[4][256];
	char layout_config_file[4][300];
	char gdc_mode[4][256] = { 0 };
	void *gdc_cfg_vaddr[4] = { NULL, NULL, NULL, NULL };
	int src_width[4] = { 0 };
	int src_height[4] = { 0 };
	gdc_config_t gdc_user_cfg[4] = { 0 };
	int pid = getpid();

	for (int i = 0; i < 4; i++) {
		snprintf(gdc_src_pic[i], sizeof(gdc_src_pic[i]), "fb_adv_user_%dp_0.yuv", pipe_width[i]);
		switch (pipe_width[i]) {
		case 720:
			src_width[i] = 1280;
			src_height[i] = 720;
			break;
		case 1080:
			src_width[i] = 1920;
			src_height[i] = 1080;
			break;
		case 1280:
			src_width[i] = 2048;
			src_height[i] = 1280;
			break;
		case 2160:
			src_width[i] = 3840;
			src_height[i] = 2160;
			break;
		default:
			break;
		}

		gdc_user_cfg[i].input_width = src_width[i];
		gdc_user_cfg[i].input_height = src_height[i];
		gdc_user_cfg[i].input_stride = src_width[i];
		gdc_user_cfg[i].div_width = 0;
		gdc_user_cfg[i].div_height = 0;
		gdc_user_cfg[i].sequential_mode = 0;
		gdc_user_cfg[i].total_planes = 2;
		if ((gdc_rotate[i] == 0) || (gdc_rotate[i] == 180)) {
			gdc_user_cfg[i].output_width = src_width[i];
			gdc_user_cfg[i].output_height = src_height[i];
			gdc_user_cfg[i].output_stride = src_width[i];
		} else {
			if (src_height[i] == 1080) {
				gdc_user_cfg[i].output_width = 1088;
				gdc_user_cfg[i].output_height = 1920;
				gdc_user_cfg[i].output_stride = 1088;
			} else {
				gdc_user_cfg[i].output_width = src_height[i];
				gdc_user_cfg[i].output_height = src_width[i];
				gdc_user_cfg[i].output_stride = src_height[i];
			}
		}

		memset(gdc_mode[i], 0, sizeof(gdc_mode[i]));
		memset(layout_config_file[i], 0, sizeof(layout_config_file[i]));
		switch (gdc_cfg[i]) {
		case CUSTOM:
			memcpy(gdc_mode[i], "custom", sizeof(gdc_mode[i]));
			break;
		case AFFINE:
			memcpy(gdc_mode[i], "affine", sizeof(gdc_mode[i]));
			break;
		default:
			test_vio_bad("pipe %d Unsupport gdc_mode %d , use affine instead", i, gdc_cfg[i]);
			memcpy(gdc_mode[i], "affine", sizeof(gdc_mode[i]));
			break;
		}
		//test_vio_debug("%d gdc rotate%d gdc cfg %d gdc mode%s", i, gdc_rotate[i], gdc_cfg[i], gdc_mode[i]);
		snprintf(layout_config_file[i], sizeof(layout_config_file[i]), "%dp_%d_%s.json", pipe_width[i],
			 gdc_rotate[i], gdc_mode[i]);
		//test_vio_debug("%s",layout_config_file[i]);
	}

	if (gdc_adv_user_test != 2) {
		if (gdc_adv_user_test == 3) {
			for (int i = 0; i < 4; i++) {
				memset(layout_config_file[i], 0, sizeof(layout_config_file[i]));
				if ((i == 0) || (i == 2)) {
					snprintf(layout_config_file[i], sizeof(layout_config_file[i]),
						 "%dp_0_custom.json", pipe_width[i]);
				} else {
					snprintf(layout_config_file[i], sizeof(layout_config_file[i]),
						 "%dp_0_custom_2.json", pipe_width[i]);
					gdc_user_cfg[i].output_width = 896;
					gdc_user_cfg[i].output_height = 298;
					gdc_user_cfg[i].output_stride = 896;
				}
			}
		}
		for (int i = 0; i < 4; i++) {
			//hb_vio_get_data(info->pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf[i]);
			init_src_buf(info->pipe_id, src_width[i], src_height[i], &src_buf[i]);
			init_dst_gdc_buf(info->pipe_id, layout_config_file[i], &gdc_user_cfg[i], &dst_buf[i],
					 &gdc_cfg_vaddr[i]);
		}

		for (int j = 0; j < get_data_loops; j++) {
			ret = hb_vio_run_gdc_adv_user(info->pipe_id, 0, &gdc_user_cfg[loop_flag], &src_buf[loop_flag],
						      &dst_buf[loop_flag], gdc_rotate[loop_flag]);
			if (ret == 0) {
				dump_adv_user(pid, info->pipe_id, j, info->need_dump, dst_buf[loop_flag]);
			}
			loop_flag++;
			if (loop_flag >= 4)
				loop_flag = 0;
			if (ret != 0) {
				test_vio_bad("pipe %d hb_vio_run_gdc_adv_user failed, ret= %d", info->pipe_id, ret);
			} else {
				test_vio_info("pipe %d hb_vio_run_gdc_adv_user success, loop j = %d", info->pipe_id, j);
			}
		}
		for (int i = 0; i < 4; i++) {
			hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr[i]);
			hb_mem_free_buf_with_vaddr((uint64_t)src_buf[i].img_addr.addr[0]);
			hb_mem_free_buf_with_vaddr((uint64_t)src_buf[i].img_addr.addr[1]);
			hb_mem_free_buf_with_vaddr((uint64_t)dst_buf[i].img_addr.addr[0]);
			hb_mem_free_buf_with_vaddr((uint64_t)dst_buf[i].img_addr.addr[1]);
		}

	} else if (gdc_adv_user_test == 2) {
		hb_vio_get_data(info->pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf[0]);
		for (int i = 0; i < 4; i++) {
			//hb_vio_get_data(info->pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf[i]);
			if (i != 0) {
				init_src_buf(info->pipe_id, src_width[i], src_height[i], &src_buf[i]);
			}
			init_dst_gdc_buf(info->pipe_id, layout_config_file[i], &gdc_user_cfg[i], &dst_buf[i],
					 &gdc_cfg_vaddr[i]);
		}

		for (int j = 0; j < get_data_loops; j++) {
			ret = hb_vio_run_gdc_adv_user(info->pipe_id, 0, &gdc_user_cfg[loop_flag], &src_buf[loop_flag],
						      &dst_buf[loop_flag], gdc_rotate[loop_flag]);
			if (ret == 0) {
				dump_adv_user(pid, info->pipe_id, j, info->need_dump, dst_buf[loop_flag]);
			}
			loop_flag++;
			if (loop_flag >= 4)
				loop_flag = 0;
			if (ret != 0) {
				test_vio_bad("pipe %d hb_vio_run_gdc_adv_user failed, ret= %d", info->pipe_id, ret);
			} else {
				test_vio_info("pipe %d hb_vio_run_gdc_adv_user success, loop j = %d", info->pipe_id, j);
			}
		}

		for (int i = 0; i < 4; i++) {
			hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr[i]);
			if (i != 0) {
				hb_mem_free_buf_with_vaddr((uint64_t)src_buf[i].img_addr.addr[0]);
				hb_mem_free_buf_with_vaddr((uint64_t)src_buf[i].img_addr.addr[1]);
			} else {
				hb_vio_free_gdcbuf(info->pipe_id, &src_buf[0]);
			}
			hb_mem_free_buf_with_vaddr((uint64_t)dst_buf[i].img_addr.addr[0]);
			hb_mem_free_buf_with_vaddr((uint64_t)dst_buf[i].img_addr.addr[1]);
		}
	}
}
