// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file md_ta.h
 *
 * @NO{S06E05C05I}
 * @ASIL{B}
 */

#ifndef __MD_TA_H__
#define __MD_TA_H__

/* UUID of the md trusted application f1ea903b-847e-4a10-9eb5-ec87a4cf5280 */
#define TA_MD_UUID \
	{ 0xf1ea903b, 0x847e, 0x4a10, \
		{ 0x9e, 0xb5, 0xec, 0x87, 0xa4, 0xcf, 0x52, 0x80 } }

/**
 * Describe message digest algo
 */

#define TA_ALGO_SHA224			0U
#define TA_ALGO_SHA256			1U
#define TA_ALGO_SHA384			2U
#define TA_ALGO_SHA512			3U
#define TA_ALGO_SHA3_224		4U
#define TA_ALGO_SHA3_256		5U
#define TA_ALGO_SHA3_384		6U
#define TA_ALGO_SHA3_512		7U
#define TA_ALGO_SM3				8U
#define TA_ALGO_HMAC_SHA224		9U
#define TA_ALGO_HMAC_SHA256		10U
#define TA_ALGO_HMAC_SHA384		11U
#define TA_ALGO_HMAC_SHA512		12U
#define TA_ALGO_HMAC_SHA3_224	13U
#define TA_ALGO_HMAC_SHA3_256	14U
#define TA_ALGO_HMAC_SHA3_384	15U
#define TA_ALGO_HMAC_SHA3_512	16U
#define TA_ALGO_HMAC_SM3		17U
#define TA_ALGO_AES_CMAC		18U
#define TA_ALGO_SM4_CMAC		19U

/**
 * @def TA_MD_CMD_INIT
 * TA_MD_CMD_INIT - allocate TEE resources required for the md operation, set optional key handle for MAC, set iv for GMAC
 * param[0] (value) a: TA_ALGO_xxx, b: unused
 * param[1] (memref) key handle
 * param[2] (memref) iv
 * param[3] unused
 */
#define TA_MD_CMD_INIT       0

/**
 * @def TA_MD_CMD_UPDATE
 * TA_MD_CMD_UPDATE - MD update operation, Push a chunk of data into the OP-TEE for transformation
 * param[0] (memref) in buffer
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_MD_CMD_UPDATE    1

/**
 * @def TA_MD_CMD_FINAL
 * TA_MD_CMD_FINAL - finalize the MD operation with a last chunk of message
 * param[0] (memref) in buffer
 * param[0] (memref) out buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_MD_CMD_FINAL     2

struct md_algo_table {
	uint32_t ta_algo;
	uint32_t tee_algo;
	TEE_OperationMode mode;
	uint32_t obj_type;
	uint32_t obj_key_size;
};

TEE_Result ta2tee_md_param(uint32_t ta_algo, uint32_t *algo, TEE_OperationMode *mode);

#endif /* __MD_TA_H__ */
