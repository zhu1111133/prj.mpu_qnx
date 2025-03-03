// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */


#ifndef __CRYPTO_TEST_TA_H__
#define __CRYPTO_TEST_TA_H__

/* UUID of the trusted application 80d67ba5-49ed-465f-9db9-6e1379da278a */
#define TA_CRYPTO_TEST_UUID \
	{ 0x80d67ba5, 0x49ed, 0x465f, \
		{ 0x9d, 0xb9, 0x6e, 0x13, 0x79, 0xda, 0x27, 0x8a } }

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

//#define TA_ALGO_SHA224			0U
//#define TA_ALGO_SHA256			1U
//#define TA_ALGO_SHA384			2U
//#define TA_ALGO_SHA512			3U
//#define TA_ALGO_SHA3_224		4U
//#define TA_ALGO_SHA3_256		5U
//#define TA_ALGO_SHA3_384		6U
//#define TA_ALGO_SHA3_512		7U
//#define TA_ALGO_SM3				8U
//#define TA_ALGO_HMAC_SHA224		9U
//#define TA_ALGO_HMAC_SHA256		10U
//#define TA_ALGO_HMAC_SHA384		11U
//#define TA_ALGO_HMAC_SHA512		12U
//#define TA_ALGO_HMAC_SHA3_224	13U
//#define TA_ALGO_HMAC_SHA3_256	14U
//#define TA_ALGO_HMAC_SHA3_384	15U
//#define TA_ALGO_HMAC_SHA3_512	16U
//#define TA_ALGO_HMAC_SM3		17U
//#define TA_ALGO_AES_CMAC		18U
//#define TA_ALGO_SM4_CMAC		19U

//#define TA_ALGO_AES_GMAC		0x100U
//#define TA_ALGO_SM4_GMAC		0x101U

//#define TA_ALGO_AES_ECB		0U
//#define TA_ALGO_AES_CBC		1U
//#define TA_ALGO_AES_CFB		2U
//#define TA_ALGO_AES_OFB		3U
//#define TA_ALGO_AES_CTR		4U
//#define TA_ALGO_AES_XTS		5U
//#define TA_ALGO_SM4_ECB		6U
//#define TA_ALGO_SM4_CBC		7U
//#define TA_ALGO_SM4_CFB		8U
//#define TA_ALGO_SM4_OFB		9U
//#define TA_ALGO_SM4_CTR		10U
//#define TA_ALGO_SM4_XTS		11U

//#define TA_ALGO_AES_CCM		0
//#define TA_ALGO_AES_GCM		1
//#define TA_ALGO_SM4_CCM		2
//#define TA_ALGO_SM4_GCM		3

//#define TA_ALGO_RSASSA_PKCS1_V1_5_SHA256		0U
//#define TA_ALGO_RSASSA_PKCS1_V1_5_SHA384		1U
//#define TA_ALGO_RSASSA_PKCS1_V1_5_SHA512		2U
//#define TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256	3U
//#define TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA384	4U
//#define TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA512	5U
//#define TA_ALGO_RSAES_PKCS1_V1_5				6U
//#define TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA256	7U
//#define TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA384	8U
//#define TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA512	9U
//#define TA_ALGO_ECDSA_P256						10U
//#define TA_ALGO_ECDSA_P384						11U
//#define TA_ALGO_ECDSA_P521						12U
//#define TA_ALG_SM2_PKE							13U
//#define TA_ALG_SM2_DSA_SM3						14U
//#define TA_ALGO_ED25519							15U
//#define TA_ALGO_ED448							16U

//#define TA_ALGO_ECDH_P256		0U
//#define TA_ALGO_ECDH_P384		1U
//#define TA_ALGO_ECDH_P521		2U
//#define TA_ALG_SM2_KEP			3U
//#define TA_ALG_X25519			4U
//#define TA_ALGO_X448			5U

#endif /* __CRYPTO_TEST_TA_H__ */
