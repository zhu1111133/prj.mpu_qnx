//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file crypto_ta.h
 *
 * @NO{S06E02C02U}
 * @ASIL{B}
 */

#ifndef __CRYPTO_TA_H__
#define __CRYPTO_TA_H__

#ifdef __cplusplus
extern "C"
{
#endif

/**
 * @def TA_GMAC_UUID
 * UUID of the SM9 trusted application
 */
#define TA_GMAC_UUID \
	{ 0xf472b3a9, 0xf31f, 0x4df9, \
		{ 0xa7, 0x3a, 0xab, 0x08, 0x55, 0x0a, 0x3e, 0xfd } }

/**
 * @def TA_MD_CMD_INIT
 * TA_MD_CMD_INIT - allocate TEE resources required for the md operation, set optional key handle for MAC, set iv for GMAC
 * param[0] (value) a: TA_ALGO_xxx, b: unused
 * param[1] (memref) key handle
 * param[2] (memref) iv
 * param[3] unused
 */
#define TA_GMAC_CMD_INIT       0U

/**
 * @def TA_MD_CMD_UPDATE
 * TA_MD_CMD_UPDATE - MD update operation, Push a chunk of data into the OP-TEE for transformation
 * param[0] (memref) in buffer
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_GMAC_CMD_GENERATE    1U

/**
 * @def TA_ECIES_UUID
 * UUID of the SM9 trusted application
 */
#define TA_ECIES_UUID \
	{ 0xb96a2250, 0x139d, 0x4d3d, \
		{ 0x8e, 0x7e, 0xc3, 0x59, 0x12, 0x2d, 0xee, 0xf3 } }

/**
 * @def TA_AKCIPHER_CMD_INIT
 * TA_AKCIPHER_CMD_INIT - Allocate TEE resources required for the akcipher operation
 * param[0] (value) a: TA_ALGO_xxx, b: EN_MODE_SIGN、EN_MODE_VERIFY、EN_MODE_ENCRYPT、EN_MODE_DECRYPT
 * param[1] (memref) key handle
 * param[2] unused
 * param[3] unused
 */
#define TA_ECIES_CMD_INIT       0U

/**
 * @def TA_AKCIPHER_CMD_SET_PARAMS
 * TA_AKCIPHER_CMD_SET_PARAMS - set some optional or mandatory params for akcipher algo 
 * param[0] (memref) struct hb_akcipher_params params
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_ECIES_CMD_SET_MODE    1U

/**
 * @def TA_AKCIPHER_CMD_ENC
 * TA_AKCIPHER_CMD_ENC - encrypt input buffer into output buffer by akcipher
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_ECIES_CMD_ENC        2U

/**
 * @def TA_AKCIPHER_CMD_DEC
 * TA_AKCIPHER_CMD_DEC - decrypt input buffer into output buffer by akcipher
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_ECIES_CMD_DEC        3U

/**
 * @def TA_SM9_UUID
 * UUID of the SM9 trusted application
 */
#define TA_SM9_UUID \
	{ 0x220ecb13, 0x18a1, 0x4b32, \
		{ 0x86, 0x7b, 0x03, 0x2b, 0x1d, 0x2f, 0xd7, 0x97 } }

/**
 * @def TA_SM9_CMD_INIT
 * TA_SM9_CMD_INIT - Allocate resources required for the SM9 operation
 * param[0] (value) a: TA_ALGO_SM9_XX, b: EN_MODE_SIGN、EN_MODE_VERIFY、EN_MODE_ENCRYPT、EN_MODE_DECRYPT
 * param[1] (memref) masterkey handle
 * param[2] (memref) identity
 * param[3] unused
 */
#define TA_SM9_CMD_INIT       	0U

/**
 * @def TA_SM9_CMD_ENCRYPT
 * TA_SM9_CMD_ENCRYPT - encrypt input buffer into output buffer by sm9
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_SM9_CMD_ENCRYPT		1U

/**
 * @def TA_SM9_CMD_DECRYPT
 * TA_SM9_CMD_DECRYPT - decrypt input buffer into output buffer by sm9
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_SM9_CMD_DECRYPT		2U

/**
 * @def TA_SM9_CMD_SIGN
 * TA_SM9_CMD_SIGN - performs a sign operation of the message and retrieve the signature data by sm9
 * param[0] (memref) message data
 * param[1] (memref) signature data
 * param[2] unused
 * param[3] unused
 */
#define TA_SM9_CMD_SIGN			3U

/**
 * @def TA_SM9_CMD_VERIFY
 * TA_SM9_CMD_VERIFY - verify the signature data of sm9 is valid or not
 * param[0] (memref) message data
 * param[1] (memref) signature data
 * param[2] unused
 * param[3] unused
 */
#define TA_SM9_CMD_VERIFY		4U

/**
 * @def TA_SM9_CMD_SET_KEYEXCHANGE_PARAM
 * TA_SM9_CMD_SET_KEYEXCHANGE_PARAM - set necessary params for sm9 keyexchange
 * param[0] (memref) own ephemeral key id
 * param[1] (memref) friend ephemeral key id
 * param[2] (memref) friend identity
 * param[3] (value) a: role, b: unuse
 */
#define TA_SM9_CMD_SET_KEYEXCHANGE_PARAM	5U

/**
 * @def TA_SM9_CMD_KEYEXCHANGE
 * TA_SM9_CMD_KEYEXCHANGE - compute and retrieve the derived key by sm9
 * param[0] (memref) derivedKey id
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_SM9_CMD_KEYEXCHANGE		6U

#define PTA_RNG_UUID { 0xab7a617c, 0xb8e7, 0x4d8f, \
			{ 0x83, 0x01, 0xd0, 0x9b, 0x61, 0x03, 0x6b, 0x64 } }

/*
 * PTA_CMD_GET_ENTROPY - Get Entropy from RNG using Thermal Sensor
 *
 * [in/out]   memref[0] - Entropy buffer memory reference
 * param[1] unused
 * param[2] unused
 * param[3] unused
 *
 * Result:
 * TEE_SUCCESS - Invoke command success
 * TEE_ERROR_BAD_PARAMETERS - Incorrect input param
 * TEE_ERROR_NOT_SUPPORTED - Requested entropy size greater than size of pool
 * TEE_ERROR_HEALTH_TEST_FAIL - Continuous health testing failed
 */
#define PTA_CMD_GET_ENTROPY		0x0

#ifdef __cplusplus
}
#endif

#endif /* __CRYPTO_TA_H__ */
