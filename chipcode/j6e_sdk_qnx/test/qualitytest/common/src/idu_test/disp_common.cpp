#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>

#include "disp_common.h"

int check_end(time_t end_time, time_t run_time)
{
	struct timespec now_time;
	clock_gettime(CLOCK_MONOTONIC, &now_time);
	return !(now_time.tv_sec > end_time && run_time > 0);
}

void parse_input_str(char *cmd_str, char **dst_str)
{
	char   *p = cmd_str;
	char   *f = NULL;
	int32_t i = 0;
	char delim[] = ",";

	if (cmd_str == NULL || dst_str == NULL) {
		test_err(DISPLAY_TAG, "parse cmd_str or dst_str is NULL\n");
		return;
	}

	f = strtok(p, delim);
	while (f != NULL) {
		dst_str[i] = f;
		i++;
		f = strtok(NULL, delim);
	}

	return;
}

void parse_input_num(char *cmd_str, uint32_t *dst_num)
{
	char   *p = cmd_str;
	char   *f = NULL;
	int32_t i = 0;
	char delim[] = ",";

	if (cmd_str == NULL || dst_num == NULL) {
		test_err(DISPLAY_TAG, "parse cmd_str or dst_num is NULL\n");
		return;
	}

	f = strtok(p, delim);
	while (f != NULL) {
		dst_num[i] = atoi(f);
		i++;
		f = strtok(NULL, delim);
	}
	return;
}

int32_t get_yuv_frame_size(mem_pixel_format_t format, uint32_t w, uint32_t h)
{
	float	bytesPerPix = 0;
	int32_t frameSize = 0;

	switch (format) {
	case MEM_PIX_FMT_UYVY422:
		bytesPerPix = 2;
		break;
	case MEM_PIX_FMT_VYUY422:
		bytesPerPix = 2;
		break;
	case MEM_PIX_FMT_YVYU422:
		bytesPerPix = 2;
		break;
	case MEM_PIX_FMT_YUYV422:
		bytesPerPix = 2;
		break;
	case MEM_PIX_FMT_YUV422P:
		bytesPerPix = 2;
		break;
	case MEM_PIX_FMT_NV16:
		bytesPerPix = 2;
		break;
	case MEM_PIX_FMT_NV61:
		bytesPerPix = 2;
		break;
	case MEM_PIX_FMT_YUV420P:
		bytesPerPix = 1.5;
		break;
	case MEM_PIX_FMT_NV12:
		bytesPerPix = 1.5;
		break;
	case MEM_PIX_FMT_NV21:
		bytesPerPix = 1.5;
		break;
	case MEM_PIX_FMT_YUV444:
		bytesPerPix = 3;
		break;
	case MEM_PIX_FMT_YUV444P:
		bytesPerPix = 3;
		break;
	case MEM_PIX_FMT_NV24:
		bytesPerPix = 3;
		break;
	case MEM_PIX_FMT_NV42:
		bytesPerPix = 3;
		break;
	default:
		bytesPerPix = 0;
		break;
	}
	frameSize = w * h * bytesPerPix;
	test_debug(
		DISPLAY_TAG,
		"Frame size = %d, Width = %d, Height = %d, bytesPerPix = %f. "
		"PixFmt = %d.\n",
		frameSize, w, h, bytesPerPix, format);
	return frameSize;
}

int32_t get_rgb_frame_size(mem_pixel_format_t format, uint32_t w, uint32_t h)
{
	float	bytesPerPix = 0;
	int32_t frameSize = 0;

	switch (format) {
	case MEM_PIX_FMT_RGB565:
		bytesPerPix = 2;
		break;
	case MEM_PIX_FMT_RGB24:
		bytesPerPix = 3;
		break;
	case MEM_PIX_FMT_BGR24:
		bytesPerPix = 3;
		break;
	case MEM_PIX_FMT_ARGB:
		bytesPerPix = 4;
		break;
	case MEM_PIX_FMT_RGBA:
		bytesPerPix = 4;
		break;
	case MEM_PIX_FMT_ABGR:
		bytesPerPix = 4;
		break;
	case MEM_PIX_FMT_BGRA:
		bytesPerPix = 4;
		break;
    case MEM_PIX_FMT_RAW8:
        bytesPerPix = 1;
        break;
	default:
		bytesPerPix = 0;
		break;
	}
	frameSize = w * h * bytesPerPix;
	test_debug(
		DISPLAY_TAG,
		"Frame size = %d, Width = %d, Height = %d, bytesPerPix = %f. "
		"PixFmt = %d.\n",
		frameSize, w, h, bytesPerPix, format);
	return frameSize;
}

int32_t read_image_file(char *path, char **buffer)
{
	FILE	   *file = NULL;
	struct stat statbuf;

	stat(path, &statbuf);
	if (0 == statbuf.st_size) {
		test_err(DISPLAY_TAG, "statbuf.st_size=%ld", statbuf.st_size);
		return -1;
	}

	file = fopen(path, "r");
	if (NULL == file) {
		test_err(DISPLAY_TAG, "path is NULL");
		return -1;
	}

	*buffer = (char *)malloc(statbuf.st_size);
	if (NULL == buffer) {
		test_err(DISPLAY_TAG, "buffer is NULL");
		fclose(file);
		return -1;
	}

	fread(*buffer, 1, statbuf.st_size, file);
	test_debug(DISPLAY_TAG, "buffer = %p\n", *buffer);
	test_debug(DISPLAY_TAG, "statbuf.st_size = %ld\n", statbuf.st_size);
	fflush(file);
	if (file)
	fclose(file);
	return 0;
}

int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1,
		     unsigned int size, unsigned int size1)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");
	if (yuvFd == NULL) {
		test_err(DISPLAY_TAG, "open(%s) fail\n", filename);
		return -1;
	}

	buffer = (char *)malloc(size + size1);
	if (buffer == NULL) {
		test_err(DISPLAY_TAG, "ERR:malloc file\n");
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
		buffer = NULL;
	}

	return 0;
}

int read_packed_file(const char *filename, uint8_t *addr0, uint32_t y_size)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		test_err(DISPLAY_TAG, "ERR(%s):null param.", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");

	if (Fd == NULL) {
		test_err(DISPLAY_TAG, "ERR(%s):open(%s) fail", __func__, filename);
		return -1;
	}

	if (fread(addr0, 1, y_size, Fd) != y_size) {
		test_err(DISPLAY_TAG, "read bin(%s) to addr fail #1", filename);
		return -1;
	}

	fflush(Fd);

	if (Fd)
		fclose(Fd);

	test_debug(DISPLAY_TAG, "(%s):file read(%s), size(%d)", __func__, filename, y_size);
	return 0;
}

int read_yuv420sp_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint32_t y_size, uint32_t order)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		test_err(DISPLAY_TAG, "ERR(%s):null param.", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");

	if (Fd == NULL) {
		test_err(DISPLAY_TAG, "ERR(%s):open(%s) fail", __func__, filename);
		return -1;
	}

	if (fread(addr0, 1, y_size, Fd) != y_size) {
		test_err(DISPLAY_TAG, "read bin(%s) to addr fail #1", filename);
		return -1;
	}

	if (fread(addr1, 1, y_size / 2, Fd) != y_size / 2) {
		test_err(DISPLAY_TAG, "read bin(%s) to addr fail #2", filename);
		return -1;
	}

	fflush(Fd);

	if (Fd)
		fclose(Fd);

	test_debug(DISPLAY_TAG, "(%s):file read(%s), size(%d)", __func__, filename, y_size);
	return 0;
}

int read_yuv420p_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint8_t *addr2, uint32_t y_size, uint32_t order)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		test_err(DISPLAY_TAG, "ERR(%s):null param.", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");

	if (Fd == NULL) {
		test_err(DISPLAY_TAG, "ERR(%s):open(%s) fail", __func__, filename);
		return -1;
	}

	if (fread(addr0, 1, y_size, Fd) != y_size) {
		test_err(DISPLAY_TAG, "read bin(%s) to addr fail #1", filename);
		return -1;
	}

	if (fread(addr1, 1, y_size / 4, Fd) != y_size / 4) {
		test_err(DISPLAY_TAG, "read bin(%s) to addr fail #2", filename);
		return -1;
	}

	if (fread(addr2, 1, y_size / 4, Fd) != y_size / 4) {
		test_err(DISPLAY_TAG, "read bin(%s) to addr fail #2", filename);
		return -1;
	}

	fflush(Fd);

	if (Fd)
		fclose(Fd);

	test_debug(DISPLAY_TAG, "(%s):file read(%s), size(%d)", __func__, filename, y_size);
	return 0;
}

int read_yuv422p_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint8_t *addr2, uint32_t y_size, uint32_t order)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		test_err(DISPLAY_TAG, "ERR(%s):null param.", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");

	if (Fd == NULL) {
		test_err(DISPLAY_TAG, "ERR(%s):open(%s) fail", __func__, filename);
		return -1;
	}

	if (fread(addr0, 1, y_size, Fd) != y_size) {
		test_err(DISPLAY_TAG, "read bin(%s) to addr fail #1", filename);
		return -1;
	}

	if (fread(addr1, 1, y_size / 2, Fd) != y_size / 2) {
		test_err(DISPLAY_TAG, "read bin(%s) to addr fail #2", filename);
		return -1;
	}

	if (fread(addr2, 1, y_size / 2, Fd) != y_size / 2) {
		test_err(DISPLAY_TAG, "read bin(%s) to addr fail #2", filename);
		return -1;
	}

	fflush(Fd);

	if (Fd)
		fclose(Fd);

	test_debug(DISPLAY_TAG, "(%s):file read(%s), size(%d)", __func__, filename, y_size);
	return 0;
}

int32_t read_yuv422sp_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint32_t y_size, uint32_t order)
{
	if (filename == NULL || addr0 == NULL || y_size == 0) {
		test_err(DISPLAY_TAG, "ERR(%s):null param.", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");

	if (Fd == NULL) {
		test_err(DISPLAY_TAG, "ERR(%s):open(%s) fail\n", __func__, filename);
		return -1;
	}

	if (fread(addr0, 1, y_size, Fd) != y_size) {
		test_err(DISPLAY_TAG, "read bin(%s) to addr fail #1", filename);
		return -1;
	}

	if (fread(addr1, 1, y_size, Fd) != y_size) {
		test_err(DISPLAY_TAG, "read bin(%s) to addr fail #2", filename);
		return -1;
	}

	fflush(Fd);

	if (Fd)
		fclose(Fd);

	test_debug(DISPLAY_TAG, "(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
	return 0;
}

int32_t read_pattern_file(const char* filename, hb_mem_graphic_buf_t *buf, mem_pixel_format_t format)
{
	int ret;

	switch (format) {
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
		default:
			ret = -1;
			break;
	}

	return ret;
}