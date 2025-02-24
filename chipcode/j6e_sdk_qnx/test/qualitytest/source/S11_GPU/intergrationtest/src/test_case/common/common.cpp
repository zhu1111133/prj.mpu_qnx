/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <cstdlib>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "gpu_test_errno.hpp"

void do_sys_command(const char *sys_command, char * const buf, size_t &buf_size)
{
	FILE *stream = nullptr;

	memset(buf, '\0', sizeof(buf_size));

	stream = popen(sys_command, "r");
	buf_size = fread(buf, sizeof(char), buf_size,  stream);

	pclose(stream);
}

void split_str(char *str, const char *delimiters, char **splited_strs, uint32_t &sub_str_num)
{
	char *ptr = nullptr;
	uint32_t sub_str_length = 0;
	uint32_t cur_str_index = 0;
	uint32_t max_sub_strs_num = sub_str_num;

	sub_str_num = 0;

	for (uint32_t i = 0; i < max_sub_strs_num; ++i) {
		if (nullptr != splited_strs[i]) {
			free(splited_strs[i]);
			splited_strs[i] = nullptr;
		}
	}

	ptr = strtok(str, delimiters);
	while (nullptr != ptr) {
		sub_str_length = strlen(ptr);
		if (cur_str_index + 1 > max_sub_strs_num) {
			printf("there is too many sub str in \"%s\"! %s, %d\n", str, __FILE__, __LINE__);
			break;
		}

		if (sub_str_length > 0) {
			splited_strs[cur_str_index] = (char *)malloc((sub_str_length + 1) * sizeof(char));
			if (nullptr == splited_strs[cur_str_index]) {
				printf("Failed to alloc space for sub str length. %s, %d", __FILE__, __LINE__);
			}
			strncpy(splited_strs[cur_str_index], ptr, sub_str_length);
			splited_strs[cur_str_index][sub_str_length] = '\0';
			++sub_str_num;
		}
		ptr = strtok(nullptr, delimiters);
		++cur_str_index;
	}
}

int32_t read_packed_file(const char *filename, uint8_t *addr0, uint32_t y_size)
{
	FILE *Fd = NULL;
	uint32_t file_read_size = 0;

	if (filename == NULL || addr0 == NULL || y_size == 0) {
		printf("invalid parameter\n");
		return -INVALIDVAL;
	}

	Fd = fopen(filename, "r");

	if (Fd == NULL) {
		printf("ERR(%s):open(%s) fail\n", __func__, filename);
		return -ERRORFILE;
	}

	file_read_size = fread(addr0, 1, y_size, Fd);
	if (file_read_size != y_size) {
		fclose(Fd);
		printf("read bin(%s) to addr fail, file_read_size: %d, y_size: %d #1\n",
			filename, file_read_size, y_size);
		return -ERRORFILE;
	}

	fflush(Fd);

	if (Fd)
		fclose(Fd);

	return 0;
}

int32_t read_yuv420sp_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint32_t y_size)
{
	FILE *Fd = NULL;

	if (filename == NULL || addr0 == NULL || y_size == 0) {
		printf("ERR(%s):null param.\n", __func__);
		return -INVALIDVAL;
	}

	Fd = fopen(filename, "r");

	if (Fd == NULL) {
		printf("ERR(%s):open(%s) fail\n", __func__, filename);
		return -ERRORFILE;
	}

	if (fread(addr0, 1, y_size, Fd) != y_size) {
		fclose(Fd);
		printf("read bin(%s) to addr fail #1\n", filename);
		return -ERRORFILE;
	}

	if (fread(addr1, 1, y_size / 2, Fd) != y_size / 2) {
		fclose(Fd);
		printf("read bin(%s) to addr fail #2\n", filename);
		return -ERRORFILE;
	}

	fflush(Fd);

	if (Fd)
		fclose(Fd);

	return 0;
}

int32_t disp_save_file(char* filename, uint8_t** buf, uint64_t *size, uint32_t plane_num)
{
	FILE *fp = NULL;
	size_t written;
	uint32_t i;

	fp = fopen(filename, "wb");
	if (fp == NULL) {
		printf("open(%s) fail", filename);
		return -ERRORFILE;
	}

	for (i = 0; i < plane_num; i++) {
		written = fwrite(buf[i], 1, size[i], fp);
		if (written != size[i]) {
			printf("Failed to write buf[%d] to file %s, written = %ld, size = %ld", i, filename, written, size[i]);
			fclose(fp);
			return -ERRORFILE;
		}
	}

	fflush(fp);
	fclose(fp);
	printf("Dumpfile(%s) successed\n", filename);
	return 0;
}