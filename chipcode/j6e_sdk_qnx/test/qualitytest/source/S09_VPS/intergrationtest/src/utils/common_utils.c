// Copyright 2022, Inc.
// All rights reserved.

#include "hb_mem_mgr.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>

#include "common_utils.h"
#include "md5.h"
#include "isp_test.h"
#include "vpm_test.h"

#define HW_TIMER 24000

#define vio_test_pr_fmt(fmt) "[VIO TEST UIIL COMM]:[%s][%d]" fmt, __func__, __LINE__

uint64_t vio_test_gettime_us(void)
{
	struct timespec tp;
	uint64_t timeTmp;
#ifdef __linux__
	(void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp);
#else
	(void)clock_gettime(CLOCK_MONOTONIC, &tp);
#endif
	timeTmp = (((uint64_t)tp.tv_sec * (uint64_t)VIO_TEST_TIME_CALCULATE_UNIT_1000000) +
		   ((uint64_t)tp.tv_nsec / (uint64_t)VIO_TEST_TIME_CALCULATE_UNIT_1000));

	return timeTmp;
}

static inline int32_t vio_test_get_loglevel(void)
{
	char *loglevel_env = NULL;
	int32_t loglevel_value = ALOG_INFO_LEVEL;

	loglevel_env = getenv(LOGLEVEL_ENV);

	if (loglevel_env != NULL) {
		loglevel_value = atoi(loglevel_env);
		/* loglevel value should in the configuration area */
		if (((loglevel_value >= ALOG_ERROR_LEVEL) && (loglevel_value <= ALOG_DEBUG_LEVEL)))
			return loglevel_value;
	}

	/* default log level */
	loglevel_value = ALOG_INFO_LEVEL;

	return loglevel_value;
}

static inline int32_t vio_test_loglevel_check(vio_test_log_level_e level)
{
	int32_t loglevel = vio_test_get_loglevel();

	//print only in alog rang
	if (((int32_t)level <= loglevel) && (loglevel >= VIO_TEST_ERR) && (loglevel <= VIO_TEST_DEBUG)) {
		return 0;
	} else {
		return -1;
	}
}

void vio_test_utils_log_warpper(vio_test_log_level_e level, const char *format, ...)
{
	va_list ptr;
	char logBuf[MAX_VIO_TEST_LARGE_PRINT_LENGTH] = { 0 };
	char secPrefix[MAX_VIO_TEST_PRINT_LENGTH] = { 0 };

	if (level >= MAX_VIO_TEST_LOG_LEVEL || (vio_test_loglevel_check(level) == -1))
		return;

	(void)snprintf(secPrefix, MAX_VIO_TEST_PRINT_LENGTH, "[%.6lf]",
		       (float)vio_test_gettime_us() / VIO_TEST_TIME_CALCULATE_UNIT_FLOAT_1000000); /*PRQA S 5209*/

	va_start(ptr, format); /*PRQA S 0315*/
	(void)vsnprintf(logBuf, MAX_VIO_TEST_LARGE_PRINT_LENGTH, format, ptr);
	va_end(ptr);

	switch (level) {
	case VIO_TEST_INFO:
		(void)android_printLog_info("%s%s", secPrefix, logBuf);
		break;
	case VIO_TEST_ERR:
		(void)android_printLog_err("%s%s", secPrefix, logBuf);
		break;
	case VIO_TEST_DEBUG:
		(void)android_printLog_dbg("%s%s", secPrefix, logBuf);
		break;
	case VIO_TEST_WARN:
		(void)android_printLog_warn("%s%s", secPrefix, logBuf);
		break;
	default:
		(void)android_printLog_dbg("%s%s", secPrefix, logBuf);
		break;
	}
}

void context_info_check(vpm_test_context *context)
{
	if (context == NULL) {
		return;
	}

	context->condition_time = condition_time;
	context->iar_display = iar_display;
	context->pym_show_layer = pym_show_layer;
	context->isp_show = isp_show;
	context->hbplayer_show = hbplayer_show;
	if (need_dump > 0) {
		context->need_dump = need_dump;
	}
	if (run_time > 0) {
		context->run_time = run_time;
	}
	if (loop > 0) {
		context->loop_cnt = loop;
	}
	if (need_gdc_process >= 0) {
		context->need_gdc_process = need_gdc_process;
	}
	if (need_pym_process > 0) {
		context->need_pym_process = need_pym_process;
	}
	if (need_pym_fb > 0) {
		context->need_pym_fb = need_pym_fb;
	}
	if (need_cim_fb > 0) {
		context->need_cim_fb = need_cim_fb;
	}
	if (need_isp_fb > 0) {
		context->need_isp_fb = need_isp_fb;
	}
	if (need_pause > 0) {
		context->need_pause = need_pause;
	}
	if (vio_cfg_file != NULL) {
		context->vpm_cfg = vio_cfg_file;
	}
	if (iar_cfg_file != NULL) {
		context->iar_display_cfg = iar_cfg_file;
	}
	if (gdc_cfg != NULL) {
		context->gdc_cfg = gdc_cfg;
	}
	if (stitch_cfg != NULL) {
		context->stitch_cfg = stitch_cfg;
	}

	if (data_type != -1) {
		context->work_info.data_type = data_type;
	}
	data_type = context->work_info.data_type; //save data type if not set from user, using in check frame info

	if (isp_fb_pic != NULL) {
		context->isp_src_pic = isp_fb_pic;
	}
	if (pym_fb_pic != NULL) {
		context->pym_src_pic = pym_fb_pic;
	}
	if (gdc_fb_pic != NULL) {
		context->gdc_src_pic = gdc_fb_pic;
	}
	if (cim_fb_pic != NULL) {
		context->cim_src_pic = cim_fb_pic;
	}
	if (hbm_type != -1) {
		context->hbm_type = hbm_type;
	}
	if (isp_static_param != 0) {
		context->isp_static_param = isp_static_param;
	}
	if (isp_dynamic_param != 0) {
		context->isp_dynamic_param = isp_dynamic_param;
	}
	if (isp_freeze_firmware != 0) {
		context->isp_freeze_firmware = isp_freeze_firmware;
	}
	if (isp_get_context != 0) {
		context->isp_get_context = isp_get_context;
	}
	if (md5_check != 0) {
		context->md5_check = md5_check;
		context->md5_data = (uint8_t *)malloc(HB_VIO_PYM_MAX_LAYER * MD5_LEN);
	}
	if (md5_str != NULL) {
		context->md5_str = md5_str;
	}
	context->isp_cfg_index = isp_cfg_index;
	context->isp_cfg_file = isp_cfg_file;
	context->cam_start_stop = cam_start_stop;
	context->vio_start_stop = vio_start_stop;
	context->use_gpu = use_gpu;
	context->timeout_period = timeout_period;
	context->vin_dynamic = vin_dynamic;
	context->sleep_time = sleep_time;
	//isp_test_prepare(isp_cfg_file, isp_static_param, isp_dynamic_param, pipe_mask);
	context_info_print(context);
}

void context_info_print(vpm_test_context *context)
{
	if (context == NULL) {
		return;
	}
	vio_gtest_dbg("Text context data_type(%d)\n", context->work_info.data_type);
	vio_gtest_dbg("Text context run_time(%d)\n", context->run_time);
	vio_gtest_dbg("Text context pym_cond_time(%d)\n", context->condition_time);
	vio_gtest_dbg("Text context need_dump(%d)\n", context->need_dump);
	vio_gtest_dbg("Text context loop_cnt(%d)\n", context->loop_cnt);
	vio_gtest_dbg("Text context need_gdc_process(%d)\n", context->need_gdc_process);
	vio_gtest_dbg("Text context need_pym_process(%d)\n", context->need_pym_process);
	vio_gtest_dbg("Text context need_pym_fb(%d)\n", context->need_pym_fb);
	vio_gtest_dbg("Text context hbm_type(%d)\n", context->hbm_type);
	vio_gtest_dbg("Text context pym_show_layer(%d)\n", context->pym_show_layer);
	vio_gtest_dbg("Text context isp_show(%d)\n", context->isp_show);
	vio_gtest_dbg("Text context iar_display(%d)\n", context->iar_display);
	vio_gtest_dbg("Text context hbplayer_show(%d)\n", context->hbplayer_show);
	vio_gtest_dbg("Text context isp_static_param(%d)\n", context->isp_static_param);
	vio_gtest_dbg("Text context isp_dynamic_param(%d)\n", context->isp_dynamic_param);
	vio_gtest_dbg("Text context md5_check(%d)\n", context->md5_check);
	vio_gtest_dbg("Text context cam_start_stop(%d)\n", context->cam_start_stop);
	vio_gtest_dbg("Text context vio_start_stop(%d)\n", context->vio_start_stop);
}

void normal_buf_info_print(const hb_vio_buffer_t *buf)
{
	if (buf != NULL) {
		vio_gtest_info("normal pipe(%d)type(%d)frame(%d)time_stamp(%lums)plane(%d)buf_idx(%d)"
			       "water_mark_line %d w x h(%dx%d) add0 %p size %u add1 %p size %u,add2 %p size %u\n",
			       buf->img_info.pipeline_id, buf->img_info.data_type, buf->img_info.frame_id,
			       buf->img_info.time_stamp / HW_TIMER, buf->img_info.planeCount, buf->img_info.buf_index,
			       buf->img_info.water_mark_line, buf->img_addr.width, buf->img_addr.height,
			       buf->img_addr.addr[0], buf->img_info.size[0], buf->img_addr.addr[1],
			       buf->img_info.size[1], buf->img_addr.addr[2], buf->img_info.size[2]);
	} else {
		vio_gtest_err("buffer is null\n");
	}
	return;
}

void pym_buf_info_print(const pym_buffer_v3_t *buf)
{
	if (buf != NULL) {
		vio_gtest_info("Pym pipe(%d)type(%s)frame(%d) buf_idx:%d water_mark_line:%d Time: %llu\n",
			       buf->pym_img_info.pipeline_id, buf_name[buf->pym_img_info.data_type],
			       buf->pym_img_info.frame_id, buf->pym_img_info.buf_index,
			       buf->pym_img_info.water_mark_line, buf->pym_img_info.time_stamp);
	}
	return;
}

void pym_common_buf_info_print(const pym_buffer_common_t *common_buf)
{
	if (common_buf != NULL) {
		vio_gtest_info("Common pipe(%d)type(%s)frame(%d) buf_idx:%d water_mark_line:%d Time: %llu\n",
			       common_buf->pym_img_info.pipeline_id, buf_name[common_buf->pym_img_info.data_type],
			       common_buf->pym_img_info.frame_id, common_buf->pym_img_info.buf_index,
			       common_buf->pym_img_info.water_mark_line, common_buf->pym_img_info.time_stamp);
	}
	return;
}

int64_t time_cost_ms(struct timeval *start, struct timeval *end)
{
	int64_t time_ms = -1;
	time_ms =
		(int64_t)((end->tv_sec * 1000 + end->tv_usec / 1000) - (start->tv_sec * 1000 + start->tv_usec / 1000));
	return time_ms;
}

int64_t time_cost_us(struct timeval *start, struct timeval *end)
{
	int64_t time_us = -1;
	time_us = (int64_t)((end->tv_sec * 1000000 + end->tv_usec) - (start->tv_sec * 1000000 + start->tv_usec));
	return time_us;
}

int32_t load_file_2_buff(const char *path, char *filebuff, int32_t size)
{
	FILE *file = NULL;
	struct stat statbuf;
	uint32_t size_read = 0;

	file = fopen(path, "r");
	if (NULL == file) {
		vio_gtest_dbg("file %s open failed\n", path);
		return -1;
	}
	(void)stat(path, &statbuf);
	if (0 == statbuf.st_size) {
		vio_gtest_dbg("read file size is zero:%s, %ld, %d\n", path, statbuf.st_size, size);
		fclose(file);
		return -1;
	}
	size_read = fread(filebuff, 1, size, file);
	fclose(file);
	vio_gtest_dbg("file %s read size %u\n", path, size_read);
	return size_read;
}

int32_t load_file_2_buff_nosize(const char *path, char *filebuff)
{
	FILE *file = NULL;
	struct stat statbuf;
	uint32_t size_read = 0;

	file = fopen(path, "r");
	if (NULL == file) {
		vio_gtest_dbg("file %s open failed\n", path);
		return -1;
	}
	(void)stat(path, &statbuf);
	if (0 == statbuf.st_size) {
		vio_gtest_dbg("read file size is zero:%s, %ld\n", path, statbuf.st_size);
		fclose(file);
		return -1;
	}
	size_read = fread(filebuff, 1, statbuf.st_size, file);
	fclose(file);
	vio_gtest_dbg("file %s read size %u\n", path, size_read);
	return size_read;
}
int read_yuv420_file(const char *filename, char *addr0, char *addr1, uint32_t y_size)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		vio_gtest_dbg("ERR(%s):null param.\n", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");
	char *buffer = NULL;

	if (Fd == NULL) {
		vio_gtest_dbg("ERR(%s):open(%s) fail\n", __func__, filename);
		return -1;
	}

	buffer = (char *)malloc(y_size + y_size / 2);

	if (buffer == NULL) {
		fclose(Fd);
		return -1;
	}
	
	if (fread(buffer, 1, y_size, Fd) != y_size) {
		vio_gtest_dbg("read bin(%s) to addr fail #1\n", filename);
		free(buffer);
		fclose(Fd);
		return -1;
	}

	if (fread(buffer + y_size, 1, y_size / 2, Fd) != y_size / 2) {
		vio_gtest_dbg("read bin(%s) to addr fail #2\n", filename);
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

	vio_gtest_dbg("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
	return 0;
}

int dumpToFile(char *filename, char *srcBuf, unsigned int size)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		vio_gtest_dbg("ERRopen(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size);

	if (buffer == NULL) {
		vio_gtest_dbg(":malloc file");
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

	vio_gtest_dbg("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}

int dumpToFileAppend(char *filename, char *srcBuf, unsigned int size)
{
	FILE *fp = NULL;
	size_t written;

	fp = fopen(filename, "ab");
	if (fp == NULL) {
		vio_gtest_err("open(%s) fail", filename);
		return -1;
	}

	written = fwrite(srcBuf, 1, size, fp);
	if (written != size) {
		vio_gtest_err("Failed to write srcBuf to file %s.", filename);
		fclose(fp);
		return -1;
	}

	fflush(fp);
	fclose(fp);
	vio_gtest_err("Filedump(%s, size(%d) is successed", filename, size);
	return 0;
}

int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		vio_gtest_dbg("open(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size + size1);

	if (buffer == NULL) {
		vio_gtest_dbg("ERR:malloc file");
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

	vio_gtest_dbg("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}

void dump_pym_buf(uint32_t pipe_id, uint32_t pym_id, pym_buffer_v3_t *pym_buf, int count)
{
	if (pym_buf == NULL) {
		vio_gtest_dbg("dump_pym_buf buf null.\n");
		return;
	}
	char file_name[MAX_VIO_FILE_NAME];
	int size;
	int32_t loop_count = count;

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
			vio_gtest_dbg("ds%d w%dxh%d %s\n", i, pym_buf->ds_out[i].stride_size, pym_buf->ds_out[i].height,
				      file_name);
		}
	}
}

void dump_pym_common_buf(uint32_t pipe_id, pym_buffer_common_t *pym_common_buf, int count)
{
	if (pym_common_buf == NULL) {
		vio_gtest_dbg("pym_common_buf buf null.\n");
		return;
	}

	char file_name[MAX_VIO_FILE_NAME];
	int size;
	address_info_t *common_layer_info;
	uint32_t frame_id = pym_common_buf->pym_img_info.frame_id;
	int32_t buf_index = pym_common_buf->pym_img_info.buf_index;

	for (uint32_t i = 0; i < HB_VIO_PYM_MAX_BASE_LAYER; i++) {
		common_layer_info = &(pym_common_buf->pym[i]);
		if (common_layer_info->addr[0] != NULL) {
			size = common_layer_info->height * common_layer_info->width;
			snprintf(file_name, sizeof(file_name), "s%u_pym_common%d_%dx%d_f%u_out_%d.yuv", pipe_id, i,
				 common_layer_info->width, common_layer_info->height, frame_id, count);

			vio_gtest_dbg("pym common layer%d size: w x h = %d x %d File %s\n", i, common_layer_info->width,
				      common_layer_info->height, file_name);

			if (common_layer_info->addr[1] != NULL) {
				dumpToFile2plane(file_name, common_layer_info->addr[0], common_layer_info->addr[1],
						 size, size / 2);
			} else {
				dumpToFile(file_name, common_layer_info->addr[0], size);
			}
		}
	}
}

int PymDumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1, int width,
			int height, int stride)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;
	int i = 0;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		vio_gtest_dbg("open(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size + size1);

	if (buffer == NULL) {
		vio_gtest_dbg("ERR:malloc file");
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
	if (buffer)
		free(buffer);

	vio_gtest_dbg("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}

void img_md5_sum(address_info_t *img, uint8_t *result)
{
	uint32_t size = 0;
	MD5Context ctx;

	if (img->addr[0] != NULL) {
		size = img->height * img->stride_size;
		md5Init(&ctx);
		if (img->addr[1] != NULL) {
			md5Update(&ctx, img->addr[0], size);
			md5Update(&ctx, img->addr[1], size / 2);
		} else {
			md5Update(&ctx, img->addr[0], size * 1.5);
		}
		md5Finalize(&ctx);
		memcpy(result, ctx.digest, MD5_LEN);
		/*printf("pym src md5:\n");*/
		/*print_hash((uint8_t *)(result + 0 * MD5_LEN));*/
	}

	return;
}

void buf_md5_sum(void *buf, VIO_DATA_TYPE_E data_type, uint8_t *result)
{
	uint32_t size = 0;
	MD5Context ctx;

	if (data_type == HB_VIO_PYM_DATA_V3) {
		pym_buffer_v3_t *pym_buf = (pym_buffer_v3_t *)buf;

		for (int32_t i = 0; i < HB_VIO_PYM_MAX_LAYER; i++) {
			if (pym_buf->ds_out[i].addr[0] != NULL) {
				size = pym_buf->ds_out[i].height * pym_buf->ds_out[i].stride_size;
				md5Init(&ctx);
				if (pym_buf->ds_out[i].addr[1] != NULL) {
					md5Update(&ctx, pym_buf->ds_out[i].addr[0], size);
					md5Update(&ctx, pym_buf->ds_out[i].addr[1], size / 2);
				} else {
					md5Update(&ctx, pym_buf->ds_out[i].addr[0], size);
				}
				md5Finalize(&ctx);
				memcpy((uint8_t *)(result + (i)*MD5_LEN), ctx.digest, MD5_LEN);
				/*printf("pym ds%d md5:\n", i);*/
				/*print_hash((uint8_t *)(result + (i + HB_VIO_PYM_LAYER_Index_2) * MD5_LEN));*/
			}
		}
	}

	if (data_type == HB_VIO_GDC_DATA) {
		hb_vio_buffer_t *buffer = (hb_vio_buffer_t *)buf;
		md5Init(&ctx);
		if (buffer->img_addr.addr[0] != NULL && buffer->img_addr.addr[1] != NULL) {
			size = buffer->img_addr.stride_size * buffer->img_addr.height;
			md5Update(&ctx, buffer->img_addr.addr[0], size);
			md5Update(&ctx, buffer->img_addr.addr[1], size / 2);
		}
		md5Finalize(&ctx);
		memcpy((uint8_t *)(result), ctx.digest, MD5_LEN);
		/*printf("gdc md5:\n");*/
		/*print_hash((uint8_t *)(result));*/
	}

	if (data_type == HB_VIO_ISP_YUV_DATA) {
		/* TODO */
	}

	return;
}

void vnode_imge_md5_sum(hbn_vnode_image_t *frame, uint8_t *result)
{
	uint32_t size = 0;
	MD5Context ctx;

	md5Init(&ctx);
	for (int i = 0; i < frame->buffer.plane_cnt; i++) {
		md5Update(&ctx, frame->buffer.virt_addr[i], frame->buffer.size[i]);
	}
	md5Finalize(&ctx);
	memcpy((uint8_t *)(result), ctx.digest, MD5_LEN);

	return;
}

void vpm_test_calculate_fps(int32_t startFlag, int32_t stopFlag, uint32_t pipe_id)
{
	static struct timeval startTime[HB_VIO_PIPELINE_MAX];
	static struct timeval endTime[HB_VIO_PIPELINE_MAX];
	static float frameCount[HB_VIO_PIPELINE_MAX] = { 0 };

	if (1 == startFlag) {
		(void)gettimeofday(&(startTime[pipe_id]), NULL);
		frameCount[pipe_id] = 0.0;
		vio_gtest_info("Pipe(%u)Time cost fps measure start\n", pipe_id); /*PRQA S 1035,1036*/
	} else if (1 == stopFlag) {
		(void)gettimeofday(&(endTime[pipe_id]), NULL);
		int64_t time_measure_gap = time_cost_ms(&(startTime[pipe_id]), &endTime[pipe_id]);
		float real_fps = 0.0;
		float real_gap = (float)time_measure_gap / 1000.0;

		real_fps = frameCount[pipe_id] / real_gap;
		vio_gtest_info(
			"Pipe(%u)Total time(%ld)ms Average fps %0.3f = frame count %0.1f in %0.3fs.\n", /*PRQA S 1035,1036*/
			pipe_id, time_measure_gap, real_fps, frameCount[pipe_id], real_gap);
		frameCount[pipe_id] = 0;
	} else {
		frameCount[pipe_id]++;
	}
}

uint32_t soc_ver_check(void)
{
	int32_t ret = 0;
	uint32_t soc_ver = 0;

	ret = system("grep 'hobot.socver=5.2.0' /proc/cmdline >/dev/null 2>&1");
	if (ret == 0) {
		soc_ver = 2;
	} else {
		soc_ver = 1;
	}
	vio_gtest_info("Vps running on soc J5 ver%d.0 \n", soc_ver);
	return soc_ver;
}

static pthread_mutex_t ion_lock = PTHREAD_MUTEX_INITIALIZER; /*PRQA S 3004*/
static uint32_t g_ion_opened = 0;
static int32_t m_ionClient = -1;

int32_t vpm_hb_mem_init(void)
{
	uint32_t v_major, V_minor, v_patch;

	pthread_mutex_lock(&ion_lock);
	if (g_ion_opened == 0u) {
		m_ionClient = hb_mem_module_open();
		if (m_ionClient < 0) {
			vio_gtest_err("hb_mem_module_open failed ret %d\n", m_ionClient);
			m_ionClient = -1;
			g_ion_opened = 0;
			pthread_mutex_unlock(&ion_lock);
			return -1;
		}
		hb_mem_get_version(&v_major, &V_minor, &v_patch);
		vio_gtest_dbg("hb_mem_module_open success version: %u.%u.%u\n", v_major, V_minor, v_patch);
		g_ion_opened = 1;
	} else {
		g_ion_opened++;
		vio_gtest_dbg("skip hb mem open count %d.\n", g_ion_opened);
	}
	pthread_mutex_unlock(&ion_lock);
	return 0;
}

void vpm_hb_mem_deinit(void)
{
	int32_t ret;

	pthread_mutex_lock(&ion_lock);
	if (g_ion_opened > 0u) {
		g_ion_opened--;
		vio_gtest_dbg("Try release hb mem  open count %d.\n", g_ion_opened);
	}

	if ((g_ion_opened == 0u) && (m_ionClient == 0)) {
		ret = hb_mem_module_close();
		if (ret < 0) {
			vio_gtest_dbg("hb_mem_module_close failed ret %d\n", ret);
		} else {
			vio_gtest_dbg("vpm release hb mem done.\n");
		}
		m_ionClient = -1;
		g_ion_opened = 0;
	}
	pthread_mutex_unlock(&ion_lock);
	return;
}

int32_t alloc_com_buffer(hb_mem_common_buf_t *buf, uint32_t size, uint32_t cached)
{
	int32_t ret;
	int64_t alloc_flags = 0;

	vpm_hb_mem_init();

	alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
		      HB_MEM_USAGE_CPU_WRITE_OFTEN;

	memset(buf, 0, sizeof(hb_mem_common_buf_t));
	if (cached == 1)
		alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;

	ret = hb_mem_alloc_com_buf(size, alloc_flags, buf);
	if (ret < 0) {
		vio_gtest_err("hb_mem_alloc_com_buf size %u failed \n", size);
		return ret;
	}

	vio_gtest_info("vpm_hb_mem_alloc_phy alloc cached buffer 0x%llx\n", buf->phys_addr);

	return ret;
}

int32_t alloc_graphic_buffer(hbn_vnode_image_t *img, uint32_t width, uint32_t height, uint32_t cached, int32_t format)
{
	int32_t ret;
	int64_t alloc_flags = 0;
	int32_t stride;
	/* int32_t format = MEM_PIX_FMT_NV12; */

	vpm_hb_mem_init();

	alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
		      HB_MEM_USAGE_CPU_WRITE_OFTEN;

	memset(img, 0, sizeof(hbn_vnode_image_t));
	if (cached == 1)
		alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;

	switch (format) {
	case MEM_PIX_FMT_RAW24:
		stride = width * 3;
		break;
	case MEM_PIX_FMT_RAW16:
		stride = width * 2;
		break;
	case MEM_PIX_FMT_RAW12:
		stride = width * 3 / 2;
		break;
	case MEM_PIX_FMT_RAW8:
		stride = width;
		break;
	default:
		stride = width;
		break;
	}
	ret = hb_mem_alloc_graph_buf(width, height, format, alloc_flags, stride, height, &img->buffer);
	if (ret < 0) {
		vio_gtest_err("hb_mem_alloc_graph_buf ret %d failed \n", ret);
		return ret;
	}

	return ret;
}

int read_raw_file(const char *filename, char *addr0, uint32_t size)
{
	if (filename == NULL || addr0 == NULL || size == 0) {
		vio_gtest_dbg("ERR(%s):null param.\n", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");
	char *buffer = NULL;

	if (Fd == NULL) {
		vio_gtest_dbg("ERR(%s):open(%s) fail\n", __func__, filename);
		return -1;
	}

	buffer = (char *)malloc(size);
	if (buffer == NULL) {
		vio_gtest_dbg("ERR: malloc buffer fail\n");
		fclose(Fd);
		return -1;
	}
	if (fread(buffer, 1, size, Fd) != size) {
		vio_gtest_dbg("read bin(%s) to addr fail\n", filename);
		free(buffer);
		fclose(Fd);
		return -1;
	}

	memcpy(addr0, buffer, size);
	fflush(Fd);

	if (Fd)
		fclose(Fd);
	if (buffer)
		free(buffer);

	vio_gtest_dbg("(%s):file read(%s), size(%d)\n", __func__, filename, size);
	return 0;
}
