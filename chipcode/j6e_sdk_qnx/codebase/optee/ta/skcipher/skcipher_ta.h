// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file skcipher_ta.h
 *
 * @NO{S06E05C04I}
 * @ASIL{B}
 */

#ifndef __SKCIPHER_TA_H__
#define __SKCIPHER_TA_H__

/**
 * @def TA_SKCIPHER_UUID
 * UUID of the skcipher trusted application
 */
#define TA_SKCIPHER_UUID \
	{ 0xe5cbaf39, 0xf1a3, 0x4761, \
		{ 0xac, 0x0f, 0x02, 0xa3, 0xf1, 0xcd, 0x33, 0x04 } }

/**
 * Describe skcipher algo
 */
#define TA_ALGO_AES_ECB		0U
#define TA_ALGO_AES_CBC		1U
#define TA_ALGO_AES_CFB		2U
#define TA_ALGO_AES_OFB		3U
#define TA_ALGO_AES_CTR		4U
#define TA_ALGO_AES_XTS		5U
#define TA_ALGO_SM4_ECB		6U
#define TA_ALGO_SM4_CBC		7U
#define TA_ALGO_SM4_CFB		8U
#define TA_ALGO_SM4_OFB		9U
#define TA_ALGO_SM4_CTR		10U
#define TA_ALGO_SM4_XTS		11U

/**
 * @def TA_SKCIPHER_CMD_INIT
 * TA_SKCIPHER_CMD_INIT - allocate TEE resources required, set key handle and iv
 * param[0] (value) a: TA_ALGO_xxx, b: EN_MODE_ENCRYPT/EN_MODE_DECRYPT
 * param[1] (memref) key handle
 * param[2] (memref) initial vector, size shall equal block length
 * param[3] unused
 */
#define TA_SKCIPHER_CMD_INIT		0

/**
 * @def TA_SKCIPHER_CMD_UPDATE
 * TA_SKCIPHER_CMD_UPDATE - send data for encrypt/decrypt
 * param[0] (memref) input buffer
 * param[1] output buffer (shall be bigger than input buffer)
 * param[2] unused
 * param[3] unused
 */
#define TA_SKCIPHER_CMD_UPDATE		1

/**
 * @def TA_SKCIPHER_CMD_FINAL
 * TA_SKCIPHER_CMD_FINAL - end skcipher process
 * param[0] unused
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_SKCIPHER_CMD_FINAL		2

struct skcipher_algo_table {
	uint32_t tee_algo;
	uint32_t obj_type;
	uint32_t obj_key_size;
};

#endif /* __SKCIPHER_TA_H__ */
