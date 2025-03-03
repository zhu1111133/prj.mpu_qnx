/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 */
#include <unistd.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "test_log_utils.h"
#include "logging.h"
#include "md5_sha1.h"
#include "hash.h"

/* The polynomial number of hobot frame crc32 is fixed to 0xedb88320 */
#define HASH_FRAME_CRC32_POLYNOMIAL 0xedb88320u

/* CRC module for data[255:0], crc[15:0]=1+x^5+x^12+x^16, left-shift */
#define HASH_FRAME_CRC16_256_POLYNOMIAL 0x1021u

/** MD5 value has 16 bytes generally */
#define HASH_MD5_DIGEST_BYTE_NUM    16

uint32_t hash_frame_crc32(const void *buf, uint32_t bx, uint32_t by, uint32_t bw, uint32_t bh,
			  uint32_t stride, uint32_t init_val, uint32_t xor_val)
{
	const uint8_t *line = NULL;
	uint32_t       crc = init_val;
	uint32_t       i, j, k;
	uint32_t       tw = ((bw + 15) >> 4) << 4;

	/* Check input arguments */
	if (!buf || ((bx + bw) > stride))
		return init_val;

	/* Calculate crc32 value for the valid image area, more detailed description can be referred to:
	 * https://horizonrobotics.feishu.cn/docs/doccnD5IJJo7meQQ45lFmdIbvMc
	 */
	for (i = 0; i < bh; i++) {
		line = buf + (i + by) * stride + bx;
		for (j = 0; j < tw; j++) {
			if (j >= bw)
				crc ^= 0;
			else
				crc ^= line[j];
			for (k = 0; k < 8; k++)
				crc = (crc & 0x1) ? ((crc >> 1) ^ HASH_FRAME_CRC32_POLYNOMIAL) : (crc >> 1);
		}
	}

	return (crc ^ xor_val);
}

uint32_t hash_buffer_crc32(const void *buf, size_t buf_size, uint32_t init_val, uint32_t xor_val)
{
	const uint8_t *p = buf;
	uint32_t       crc = init_val;
	size_t         i, j;

	if (!buf || !buf_size)
		return init_val;

	/* Calculate crc32 value for the valid image area, more detailed description can be referred to:
	 * https://horizonrobotics.feishu.cn/docs/doccnD5IJJo7meQQ45lFmdIbvMc
	 */
	for (i = 0; i < buf_size; i++) {
		crc ^= p[i];
		for (j = 0; j < 8; j++)
			crc = (crc & 0x1) ? ((crc >> 1) ^ HASH_FRAME_CRC32_POLYNOMIAL) : (crc >> 1);
	}
	return (crc ^ xor_val);
}

/* 256-bit data width, left-shift, polynomial number 0x1021 */
uint16_t hash_buffer_crc16_256(const void *buf, size_t buf_size, uint16_t init_val, uint16_t xor_val)
{
	const uint8_t *p = buf;
	uint16_t       crc = init_val;
	size_t         i, j, k;

	if (!buf || !buf_size)
		return init_val;

	for (i = 0; i < buf_size / 32; i++) {
		for (k = 0; k < 32; k++) {
			crc ^= (p[32 * i + (31 - k)] << 8);
			for (j = 0; j < 8; j++)
				crc = (crc & 0x8000) ? ((crc << 1) ^ HASH_FRAME_CRC16_256_POLYNOMIAL) : (crc << 1);
		}
	}
	return (crc ^ xor_val);
}

char *hash_frame_md5(char *result, size_t result_size, const void *buf, uint32_t bx, uint32_t by, uint32_t bw,
		     uint32_t bh, uint32_t stride)
{
	void       *raw_buf = NULL;
	void       *dst_line = NULL;
	const void *src_line = NULL;
	uint8_t     digest[HASH_MD5_DIGEST_BYTE_NUM] = {0};
	size_t      raw_size;
	size_t      md5_len = (HASH_MD5_DIGEST_BYTE_NUM << 1) + 1;
	size_t      i, j;

	if (!result || (result_size < md5_len) || !buf)
		return NULL;

	/* Check width, height and stride */
	if (!bw || !bh || !stride) {
		disp_gtest_err("Invalid width(%u), height(%u) or stride(%u)", bw, bh, stride);
		return NULL;
	}

	/* Check stride */
	if (stride < bx + bw) {
		disp_gtest_err("stride(%u) should be at less %u", stride, bx + bw);
		return NULL;
	}

	/* Calculate actual size of the valid raw area */
	raw_size = bw * bh;

	/* Calculate md5 value for only the valid content */
	if (bx || by || (bw != stride)) {
		raw_buf = malloc(raw_size);
		if (!raw_buf) {
			disp_gtest_err("Allocate memory for raw buffer failed");
			return NULL;
		}

		for (i = 0; i < bh; i++) {
			dst_line = raw_buf + i * bw;
			src_line = buf + (i + by) * stride + bx;
			memcpy(dst_line, src_line, bw);
		}

		md5(raw_buf, raw_size, digest);
		free(raw_buf);
		raw_buf = NULL;
	} else {
		md5(buf, raw_size, digest);
	}

	/* Convert md5 digest to string */
	for (i = 0, j = 0; i < HASH_MD5_DIGEST_BYTE_NUM; i++)
		j += (size_t)snprintf(result + j, result_size - j, "%02x", digest[i]);

	return result;
}

char *hash_buffer_md5(char *result, size_t result_size, const void *buf, size_t buf_size)
{
	uint8_t digest[HASH_MD5_DIGEST_BYTE_NUM] = {0};
	size_t  md5_len = (HASH_MD5_DIGEST_BYTE_NUM << 1) + 1;
	size_t  i, j;

	if (!result || (result_size < md5_len) || !buf || !buf_size)
		return NULL;

	/* Calculate md5 value */
	md5(buf, buf_size, digest);

	/* Convert md5 digest to string */
	for (i = 0, j = 0; i < HASH_MD5_DIGEST_BYTE_NUM; i++)
		j += (size_t)snprintf(result + j, result_size - j, "%02x", digest[i]);

	return result;
}
