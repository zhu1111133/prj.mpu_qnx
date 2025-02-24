
#include "check.h"
#include "hash.h"
#include "test_log_utils.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "cJSON.h"

#define MD5_STR_LENGTH  (33)
#define STRCPY_JSON_STRING(n, f, out) \
	((tmp_node = cJSON_GetObjectItem(n, #f)) == NULL) ? 0 : strncpy(out, tmp_node->valuestring, sizeof(out) - 1)

int32_t disp_cal_md5(uint8_t** buf, uint64_t *size, uint32_t plane_num)
{
	int32_t total = 0;
	uint32_t i;
	char md5[MD5_STR_LENGTH] = {0};

	for (i = 0; i < plane_num; i++) {
		total += size[i];
	}
	hash_buffer_md5(md5, MD5_STR_LENGTH, buf[0], total);

	disp_gtest_dbg("check md5 success [result: %s]", md5);
	return 0;
}

int32_t disp_check_md5(char *reasult, char *md5)
{
	struct stat statbuf;
	FILE *fp = NULL;
	char *buf = NULL;

	fp = fopen(reasult, "r");
	if (fp == NULL) {
		disp_gtest_err("open(%s) fail", reasult);
		return -1;
	}

	(void)stat(reasult, &statbuf);
	if (0 == statbuf.st_size) {
		disp_gtest_err("size is zero");
		fclose(fp);
		return -1;
	}

	buf = (char *)malloc(statbuf.st_size);
	if (NULL == buf) {
		disp_gtest_err("Failed to malloc buf.\n");
		fclose(fp);
		return -1;
	}

	memset(buf, 0, statbuf.st_size);
	if (fread(buf, 1, statbuf.st_size, fp) != statbuf.st_size) {
		disp_gtest_err("Failed to read golden file.\n");
	} else {
		hash_buffer_md5(md5, MD5_STR_LENGTH, buf, statbuf.st_size);
	}
	free(buf);
	fclose(fp);
	disp_gtest_dbg(" [%s] md5sum [%s]", reasult, md5);

	return 0;
}

int32_t disp_compare_md5(char* res, char* golden)
{
	char res_md5[33];
	char golden_md5[33];

	disp_check_md5(res, res_md5);
	disp_check_md5(golden, golden_md5);

	if (strcmp(res_md5, golden_md5)) {
		disp_gtest_err("MD5 check failed[result:%s][gloden:%s]", res_md5, golden_md5);
		return -1;
	}

	return 0;
}

int32_t disp_compare_md5_v2(char* res, char* golden_md5)
{
	char res_md5[33];

	disp_check_md5(res, res_md5);

	if (strncmp(res_md5, golden_md5, 33)) {
		disp_gtest_err("MD5 check failed[result:%s][gloden:%s]", res_md5, golden_md5);
		return -1;
	}

	return 0;
}

int32_t disp_compare_md5_v3(void *vaddr, size_t size, char *golden_md5)
{
	char res_md5[33];

	hash_buffer_md5(res_md5, MD5_STR_LENGTH, vaddr, size);

	if (strncmp(res_md5, golden_md5, 33)) {
		disp_gtest_err("MD5 check failed[result:%s][gloden:%s]", res_md5, golden_md5);
		return -1;
	} else {
		disp_gtest_dbg("MD5 check Success[result:%s][gloden:%s]", res_md5, golden_md5);
	}

	return 0;
}

int32_t disp_save_file(char* filename, uint8_t** buf, uint64_t *size, uint32_t plane_num)
{
	FILE *fp = NULL;
	size_t written;
	uint32_t i;

	fp = fopen(filename, "wb");
	if (fp == NULL) {
		disp_gtest_err("open(%s) fail", filename);
		return -1;
	}

	for (i = 0; i < plane_num; i++) {
		written = fwrite(buf[i], 1, size[i], fp);
		if (written != size[i]) {
			disp_gtest_err("Failed to write buf[%d] to file %s, written = %ld, size = %ld", i, filename, written, size[i]);
			perror("fwrite");
			fclose(fp);
			return -1;
		}
	}

	fflush(fp);
	fclose(fp);
	disp_gtest_dbg("Dumpfile(%s) successed", filename);
	return 0;
}

int32_t disp_read_golden(char *reasult, char *md5, char *crc0, char *crc1)
{
	char *buf = NULL;
	struct stat statbuf;
	cJSON *root, *tmp_node = NULL;
	FILE *file = NULL;

	file = fopen(reasult, "r");
	if (NULL == file) {
		disp_gtest_err("%s file open filed.\n", reasult);
		return -1;
	}

	(void)stat(reasult, &statbuf);
	if (0 == statbuf.st_size) {
		disp_gtest_err("reasult size is zero.\n");
		fclose(file);
		return -1;
	}

	buf = (char *)malloc(statbuf.st_size);
	if (NULL == buf) {
		disp_gtest_err("Filed to malloc buf.\n");
		fclose(file);
		return -1;
	}

	memset(buf, 0, statbuf.st_size);
	if (fread(buf, 1, statbuf.st_size, file) != statbuf.st_size) {
		disp_gtest_err("Filed to read golden file.\n");
		fclose(file);
		free(buf);
		return -1;
	}

	root = cJSON_Parse((const char *)buf);
	if (NULL == root) {
		disp_gtest_err("Parse resault file root filed.\n");
		fclose(file);
		free(buf);
		return -1;
	}
	if (md5 != NULL) {
		tmp_node = cJSON_GetObjectItem(root, "md5sum");
		strncpy(md5, tmp_node->valuestring, 33);
		// STRCPY_JSON_STRING(root, md5sum, md5);
		disp_gtest_dbg("Read golden md5:%s", md5);
	}
	if (crc1 != NULL && crc0 != NULL) {
		tmp_node = cJSON_GetObjectItem(root, "crc0");
		if (tmp_node) {
			strncpy(crc0, tmp_node->valuestring, 5);
		}

		tmp_node = cJSON_GetObjectItem(root, "crc1");
		if (tmp_node) {
			strncpy(crc1, tmp_node->valuestring, 5);
		}

		disp_gtest_dbg("Read golden crc: %s or %s", crc0, crc1);
	}

	fclose(file);
	free(buf);

	return 0;
}
