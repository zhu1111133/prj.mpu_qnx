// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file akcipher_ta.h
 *
 * @NO{S06E05C02I}
 * @ASIL{B}
 */

#ifndef __AKCIPHER_TA_H__
#define __AKCIPHER_TA_H__

/**
 * @def TA_AKCIPHER_UUID
 * UUID of the acipher example trusted application ff96edcf-bf0b-4422-90bd-a7221864fcc2
 */
#define TA_AKCIPHER_UUID \
	{ 0xff96edcf, 0xbf0b, 0x4422, { \
		0x90, 0xbd, 0xa7, 0x22, 0x18, 0x64, 0xfc, 0xc2 } }

/**
 * Describe akcipher algo
 */
#define TA_ALGO_RSASSA_PKCS1_V1_5_SHA256		0U
#define TA_ALGO_RSASSA_PKCS1_V1_5_SHA384		1U
#define TA_ALGO_RSASSA_PKCS1_V1_5_SHA512		2U
#define TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256	3U
#define TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA384	4U
#define TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA512	5U
#define TA_ALGO_RSAES_PKCS1_V1_5				6U
#define TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA256	7U
#define TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA384	8U
#define TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA512	9U
#define TA_ALGO_ECDSA_P256						10U
#define TA_ALGO_ECDSA_P384						11U
#define TA_ALGO_ECDSA_P521						12U
#define TA_ALG_SM2_PKE							13U
#define TA_ALG_SM2_DSA_SM3						14U
#define TA_ALGO_ED25519							15U
#define TA_ALGO_ED448							16U

/**
 * @def TA_AKCIPHER_CMD_INIT
 * TA_AKCIPHER_CMD_INIT - Allocate TEE resources required for the akcipher operation
 * param[0] (value) a: TA_ALGO_xxx, b: EN_MODE_SIGN、EN_MODE_VERIFY、EN_MODE_ENCRYPT、EN_MODE_DECRYPT
 * param[1] (memref) key handle
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_INIT       0


/**
 * @def TA_AKCIPHER_CMD_ENC
 * TA_AKCIPHER_CMD_ENC - encrypt input buffer into output buffer by akcipher
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_ENC        1

/**
 * @def TA_AKCIPHER_CMD_DEC
 * TA_AKCIPHER_CMD_DEC - decrypt input buffer into output buffer by akcipher
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_DEC        2

/**
 * @def TA_AKCIPHER_CMD_SIGN
 * TA_AKCIPHER_CMD_SIGN - performs a sign operation of the message and retrieve the signature data
 * param[0] (memref) message data
 * param[1] (memref) signature data
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_SIGN        3

/**
 * @def TA_AKCIPHER_CMD_VERIFY
 * TA_AKCIPHER_CMD_VERIFY - verify the signature data is valid or not
 * param[0] (memref) message data, not hashed
 * param[1] (memref) signature data
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_VERIFY      4

void print_buf_U8(uint8_t *buf, uint32_t byteLen, char *name);

#endif /* __AKCIPHER_TA_H__ */
