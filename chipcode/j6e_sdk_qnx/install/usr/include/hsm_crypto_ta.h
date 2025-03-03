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

/**
 * @def TA_SKCIPHER_UUID
 * UUID of the skcipher trusted application
 */
#define TA_SKCIPHER_UUID \
	{ 0xe5cbaf39, 0xf1a3, 0x4761, \
		{ 0xac, 0x0f, 0x02, 0xa3, 0xf1, 0xcd, 0x33, 0x04 } }

/**
 * @def TA_SKCIPHER_CMD_INIT
 * TA_SKCIPHER_CMD_INIT - allocate TEE resources required, set key handle and iv
 * param[0] (value) a: TA_ALGO_xxx, b: EN_MODE_ENCRYPT/EN_MODE_DECRYPT
 * param[1] (memref) key handle
 * param[2] (memref) initial vector, size shall equal block length
 * param[3] unused
 */
#define TA_SKCIPHER_CMD_INIT		0U

/**
 * @def TA_SKCIPHER_CMD_UPDATE
 * TA_SKCIPHER_CMD_UPDATE - send data for encrypt/decrypt
 * param[0] (memref) input buffer
 * param[1] output buffer (shall be bigger than input buffer)
 * param[2] unused
 * param[3] unused
 */
#define TA_SKCIPHER_CMD_UPDATE		1U

/**
 * @def TA_SKCIPHER_CMD_FINAL
 * TA_SKCIPHER_CMD_FINAL - end skcipher process
 * param[0] unused
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_SKCIPHER_CMD_FINAL		2U

/**
 * @def TA_AEAD_UUID
 * UUID of the aead trusted application
 */
#define TA_AEAD_UUID \
	{ 0x7949bc6d, 0x5955, 0x4316, \
		{ 0xbf, 0xe3, 0x73, 0x9f, 0x69, 0xc0, 0x4b, 0x0f } }

/**
 * @def TA_AEAD_CMD_INIT
 * TA_AEAD_CMD_INIT - Allocate TEE resources required for the aead operation
 * param[0] (value) a: fisrt 8 bit is algo, last 8 bit id mode, b: taglen
 * param[1] (memref) key handle
 * param[2] (memref) initial vector, size shall equal block length
 * param[3] (value) a: payload_len, b: aad_len
 */
#define TA_AEAD_CMD_INIT       0U

/**
 * @def TA_AEAD_CMD_SET_AAD
 * TA_AEAD_CMD_SET_AAD - set associated data
 * param[0] (memref) associated data
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_SET_AAD    1U

/**
 * @def TA_AEAD_CMD_SET_TAG
 * TA_AEAD_CMD_SET_TAG - set authentication tag, length of the tag for encryption and buffer of the tag for decryption
 * param[0] (memref) buffer: NULL for encryption, tag data pointer for decryption; size: length of tag length for encryption and decryption
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_SET_TAG    2U

/**
 * @def TA_AEAD_CMD_GET_TAG
 * TA_AEAD_CMD_GET_TAG - get authentication tag after encryption
 * param[0] (memref) authentication tag data
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_GET_TAG    3U

/**
 * @def TA_AEAD_CMD_UPDATE_DATA
 * TA_AEAD_CMD_UPDATE_DATA - send data for encrypt/decrypt
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer (shall be bigger than input buffer)
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_UPDATE_DATA       4U

/**
 * @def TA_AEAD_CMD_ENC_FINAL
 * TA_AEAD_CMD_ENC_FINAL - end aead encrypt process
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer (shall be bigger than input buffer)
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_ENC_FINAL        5U

/**
 * @def TA_AEAD_CMD_DEC_FINAL
 * TA_AEAD_CMD_DEC_FINAL - end aead decrypt process
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer (shall be bigger than input buffer)
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_DEC_FINAL        6U

/**
 * @def TA_MD_UUID
 * UUID of the md trusted application f1ea903b-847e-4a10-9eb5-ec87a4cf5280
 */
#define TA_MD_UUID \
	{ 0xf1ea903b, 0x847e, 0x4a10, \
		{ 0x9e, 0xb5, 0xec, 0x87, 0xa4, 0xcf, 0x52, 0x80 } }

/**
 * @def TA_MD_CMD_INIT
 * TA_MD_CMD_INIT - allocate TEE resources required for the md operation, set optional key handle for MAC, set iv for GMAC
 * param[0] (value) a: TA_ALGO_xxx, b: unused
 * param[1] (memref) key handle
 * param[2] (memref) iv
 * param[3] unused
 */
#define TA_MD_CMD_INIT       0U

/**
 * @def TA_MD_CMD_UPDATE
 * TA_MD_CMD_UPDATE - MD update operation, Push a chunk of data into the OP-TEE for transformation
 * param[0] (memref) in buffer
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_MD_CMD_UPDATE    1U

/**
 * @def TA_MD_CMD_FINAL
 * TA_MD_CMD_FINAL - finalize the MD operation with a last chunk of message
 * param[0] (memref) in buffer
 * param[0] (memref) out buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_MD_CMD_FINAL     2U

/**
 * @def TA_AKCIPHER_UUID
 * UUID of the acipher example trusted application ff96edcf-bf0b-4422-90bd-a7221864fcc2
 */
#define TA_AKCIPHER_UUID \
	{ 0xff96edcf, 0xbf0b, 0x4422, { \
		0x90, 0xbd, 0xa7, 0x22, 0x18, 0x64, 0xfc, 0xc2 } }

/**
 * @def TA_AKCIPHER_CMD_INIT
 * TA_AKCIPHER_CMD_INIT - Allocate TEE resources required for the akcipher operation
 * param[0] (value) a: TA_ALGO_xxx, b: EN_MODE_SIGN、EN_MODE_VERIFY、EN_MODE_ENCRYPT、EN_MODE_DECRYPT
 * param[1] (memref) key handle
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_INIT       0U

/**
 * @def TA_AKCIPHER_CMD_ENC
 * TA_AKCIPHER_CMD_ENC - encrypt input buffer into output buffer by akcipher
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_ENC        1U

/**
 * @def TA_AKCIPHER_CMD_DEC
 * TA_AKCIPHER_CMD_DEC - decrypt input buffer into output buffer by akcipher
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_DEC        2U

/**
 * @def TA_AKCIPHER_CMD_SIGN
 * TA_AKCIPHER_CMD_SIGN - performs a sign operation of the message and retrieve the signature data
 * param[0] (memref) message data
 * param[1] (memref) signature data
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_SIGN        3U

/**
 * @def TA_AKCIPHER_CMD_VERIFY
 * TA_AKCIPHER_CMD_VERIFY - verify the signature data is valid or not
 * param[0] (memref) message data, not hashed
 * param[1] (memref) signature data
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_VERIFY      4U


/**
 * @def TA_KPP_UUID
 * UUID of the kpp trusted application dd9f392e-b49d-450e-bffa-1791764777a5
 */
#define TA_KPP_UUID \
	{ 0xdd9f392e, 0xb49d, 0x450e, \
		{ 0xbf, 0xfa, 0x17, 0x91, 0x76, 0x47, 0x77, 0xa5 } }

/**
 * @def TA_KPP_CMD_INIT
 * TA_KPP_CMD_INIT - Allocate TEE resources required for the akcipher operation
 * param[0] (value) a: TA_ALGO_xxx, b: no hsm flag
 * param[1] (memref) own key handle
 * param[2] (memref) own ephemeral key handle
 * param[3] (value) a: type of the derived key, b: length of the derived key
 */
#define TA_KPP_CMD_INIT_KEY       1U

/**
 * @def TA_KPP_CMD_SM2_SET_ID
 * TA_KPP_CMD_SM2_SET_ID - set own identity and friend identity and API user role for SM2_KEP
 * param[0] (memref) initiator identity
 * param[1] (memref) responser identity
 * param[2] (value) a: role SM2_INITIATOR or SM2_RESPONDER, b: unused
 * param[3] unused
 */
#define TA_KPP_CMD_SM2_SET_PARAM    	2U

/**
 * @def TA_KPP_CMD_DERIVE
 * TA_KPP_CMD_DERIVE - compute and retrieve the derived key
 * param[0] (memref) derivedKey id
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_KPP_CMD_DERIVE        3U

#endif /* __CRYPTO_TA_H__ */
