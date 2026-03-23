// Copyright 2022, Inc.
// All rights reserved.
#include "inc/main_gdc_feedback.h"
#include "./hb_mem_mgr.h"

#define HW_TIMER 24000
#define HBPLAYER_TEST_CFG_PATH "/app/bin/vps/vpm/cfg/vio_tool_cfg/vio_tool_server_lite.json"

static int hbplayer_err_flag = 0;

static uint64_t vio_test_gettime_us(void) {
	struct timespec tp;
	uint64_t timeTmp;

	(void)clock_gettime(CLOCK_MONOTONIC, &tp);
	timeTmp = (((uint64_t)tp.tv_sec * (uint64_t)VIO_TEST_TIME_CALCULATE_UNIT_1000000)
		+ ((uint64_t)tp.tv_nsec / (uint64_t)VIO_TEST_TIME_CALCULATE_UNIT_1000));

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

	// print only in alog rang
	if (((int32_t)level <= loglevel) &&
		(loglevel >= VIO_TEST_ERR) &&
		(loglevel <= VIO_TEST_DEBUG)) {
		return 0;
	} else {
		return -1;
	}
}

void vio_test_utils_log_warpper(vio_test_log_level_e level, const char *format, ...) {
	va_list ptr;
	char logBuf[MAX_VIO_TEST_LARGE_PRINT_LENGTH] = {0};
	char secPrefix[MAX_VIO_TEST_PRINT_LENGTH] = {0};

	if (level >= MAX_VIO_TEST_LOG_LEVEL || (vio_test_loglevel_check(level) == -1))
		return;

	(void)snprintf(secPrefix, MAX_VIO_TEST_PRINT_LENGTH, "[%.6lf]",
		(float)vio_test_gettime_us()/VIO_TEST_TIME_CALCULATE_UNIT_FLOAT_1000000);  // NOLINT

	va_start(ptr, format);/*PRQA S 0315*/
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

void normal_buf_info_print(const hb_vio_buffer_t *buf)
{
	if (buf != NULL) {
		vio_dbg("normal pipe(%d)type(%d)frame(%d)time_stamp(%lums)plane(%d)buf_idx(%d)"
		"water_mark_line %d w x h(%dx%d) add0 %p size %u add1 %p size %u\n",
		buf->img_info.pipeline_id,
		buf->img_info.data_type,
		buf->img_info.frame_id,
		buf->img_info.time_stamp/HW_TIMER,
		buf->img_info.planeCount,
		buf->img_info.buf_index,
		buf->img_info.water_mark_line,
		buf->img_addr.width,
		buf->img_addr.height,
		buf->img_addr.addr[0],
		buf->img_info.size[0],
		buf->img_addr.addr[1],
		buf->img_info.size[1]);
	}
	return;
}

int read_yuv420_file(const char *filename, char *addr0, char *addr1, uint32_t y_size)
{
    int ret = 0;
    uint32_t uv_size = y_size / 2;
    char *buffer = NULL;
    FILE *file_fd = NULL;

    if (filename == NULL || addr0 == NULL || y_size == 0) {
        vio_err("ERR(%s):null param.\n", __func__);
        return -1;
    }

    file_fd = fopen(filename, "r");
    if (file_fd == NULL) {
        vio_err("ERR(%s):open(%s) fail\n", __func__, filename);
        ret = -1;
        goto clean;
    }

    buffer = (char *)malloc(y_size + uv_size);
    if (buffer == NULL) {
        vio_err("ERR:malloc file");
        ret = -1;
        goto clean;
    }

    if (fread(buffer, 1, y_size, file_fd) != y_size) {
        vio_err("read bin(%s) to addr fail\n", filename);
        ret = -1;
        goto clean;
    }

    if (fread(buffer + y_size, sizeof(char), uv_size, file_fd) != uv_size) {
        vio_err("read bin(%s) to addr fail\n", filename);
        ret = -1;
        goto clean;
    }

    memcpy(addr0, buffer, y_size);
    memcpy(addr1, buffer + y_size, uv_size);

    if (fflush(file_fd)) {
        vio_err("read bin(%s) to addr fail\n", filename);
        ret = -1;
        goto clean;
    }

    vio_dbg("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);

clean:
    if (file_fd)
        fclose(file_fd);
    if (buffer)
        free(buffer);

    return ret;
}

int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1,
		     unsigned int size, unsigned int size1)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		vio_dbg("open(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size + size1);  // NOLINT

	if (buffer == NULL) {
		vio_dbg("ERR:malloc file");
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

	vio_dbg("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}

int normal_img_hbplayer_show(const hb_vio_buffer_t *normal_buf, int pipeline)
{
	return 0;
}

int hbplayer_show_gdc_buf(hb_vio_buffer_t* src_buf, hb_vio_buffer_t* dst_buf)
{
	static int index;
	int ret = OK;

	src_buf->img_info.frame_id = index;
	ret = normal_img_hbplayer_show(src_buf, HBPLAYER_SRC_PIPE);
	if (ret < 0) {
		gdc_print_info("send src error!\n");
	}

	dst_buf->img_info.frame_id = index;
	ret = normal_img_hbplayer_show(dst_buf, HBPLAYER_DST_PIPE);
	if (ret < 0) {
		gdc_print_info("send dts error!\n");
	}
	if (hbplayer_err_flag == 1) {
		printf("[HBPLAERR]waiting connect...\r");
		fflush(stdout);
	} else {
		printf("[HBPLAYER]send to hbplayer index = %d\r", index - 1);
		fflush(stdout);
		index++;
	}
	return 0;
}

int gdc_dst_show_and_save(hb_vio_buffer_t* src_buf, hb_vio_buffer_t* dst_buf)
{
	int ret = OK;
	static int save_index = 0;
	char file_name[100];
	if (g_gdc_show == 1) {
		hbplayer_show_gdc_buf(src_buf, dst_buf);
	}

	if (save_index < g_gdc_save) {
		hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_buf->img_addr.addr[0], dst_buf->img_info.size[0]);
		hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_buf->img_addr.addr[1], dst_buf->img_info.size[1]);
		snprintf(file_name, sizeof(file_name),
			"./gdc_out_%dx%d_%d.yuv",
			dst_buf->img_addr.width,
			dst_buf->img_addr.height, save_index);
		dumpToFile2plane(file_name,
				dst_buf->img_addr.addr[0],
				dst_buf->img_addr.addr[1],
				dst_buf->img_addr.width * dst_buf->img_addr.height,
				dst_buf->img_addr.width * dst_buf->img_addr.height / 2);
		save_index++;
	}

	return ret;
}
