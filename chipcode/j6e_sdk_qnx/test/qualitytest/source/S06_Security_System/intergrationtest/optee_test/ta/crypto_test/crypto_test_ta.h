// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */


#ifndef __CRYPTO_TEST_TA_H__
#define __CRYPTO_TEST_TA_H__

/* UUID of the trusted application 80d67ba5-49ed-465f-9db9-6e1379da278a */
#define TA_CRYPTO_TEST_UUID \
	{ 0x80d67ba5, 0x49ed, 0x465f, \
		{ 0x9b, 0xb9, 0x6e, 0x13, 0x79, 0xda, 0x27, 0x8a } }

/**
 * @def TA_MD_CMD_INIT
 * TA_MD_CMD_INIT - allocate TEE resources required for the md operation, set optional key handle for MAC, set iv for GMAC
 * param[0] (value) a: TA_ALGO_xxx, b: unused
 * param[1] (memref) key handle
 * param[2] (memref) iv
 * param[3] unused
 */
#define TA_CRYPTO_TEST_HASH     	0

/**
 * @def TA_MD_CMD_UPDATE
 * TA_MD_CMD_UPDATE - MD update operation, Push a chunk of data into the OP-TEE for transformation
 * param[0] (memref) in buffer
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_CRYPTO_TEST_HMAC    		1

/**
 * @def TA_MD_CMD_FINAL
 * TA_MD_CMD_FINAL - finalize the MD operation with a last chunk of message
 * param[0] (memref) in buffer
 * param[0] (memref) out buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_CRYPTO_TEST_CMAC     	2

#define TA_CRYPTO_TEST_GMAC     	3

#define TA_CRYPTO_TEST_AEAD     	4

#define TA_CRYPTO_TEST_SKCIPHER     5

#define TA_CRYPTO_TEST_RSA_SIGN     6

#define TA_CRYPTO_TEST_RSA_ENC     	7

#define TA_CRYPTO_TEST_ECDSA     	8

#define TA_CRYPTO_TEST_ECDH     	9

#define TA_CRYPTO_TEST_SM2_SIGN     10

#define TA_CRYPTO_TEST_SM2_ENC     	11

#define TA_CRYPTO_TEST_SM2_KPP     	12

#define EN_MODE_ENCRYPT		0U
#define EN_MODE_DECRYPT		1U
#define EN_MODE_SIGN		2U
#define EN_MODE_VERIFY		3U
#define EN_MODE_MAC			4U
#define EN_MODE_DIGEST		5U
#define EN_MODE_DERIVE		6U

#define SZ_256K			0x40000U
#define HASH_SIZE		254592U

#endif /* __CRYPTO_TEST_TA_H__ */

