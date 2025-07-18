// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file aead_ta.h
 *
 * @NO{S06E05C03I}
 * @ASIL{B}
 */

#ifndef __AEAD_TA_H__
#define __AEAD_TA_H__

/**
 * @def TA_AEAD_UUID
 * UUID of the aead trusted application
 */
#define TA_AEAD_UUID \
	{ 0x7949bc6d, 0x5955, 0x4316, \
		{ 0xbf, 0xe3, 0x73, 0x9f, 0x69, 0xc0, 0x4b, 0x0f } }

/**
 * Describe aead algo
 */
#define TA_ALGO_AES_CCM		0
#define TA_ALGO_AES_GCM		1
#define TA_ALGO_SM4_CCM		2
#define TA_ALGO_SM4_GCM		3

/**
 * @def TA_AEAD_CMD_INIT
 * TA_AEAD_CMD_INIT - Allocate TEE resources required for the aead operation
 * param[0] (value) a: fisrt 8 bit is algo, last 8 bit id mode, b: taglen
 * param[1] (memref) key handle
 * param[2] (memref) initial vector, size shall equal block length
 * param[3] (value) a: payload_len, b: aad_len
 */
#define TA_AEAD_CMD_INIT       0

/**
 * @def TA_AEAD_CMD_SET_AAD
 * TA_AEAD_CMD_SET_AAD - set associated data
 * param[0] (memref) associated data
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_SET_AAD    1

/**
 * @def TA_AEAD_CMD_SET_TAG
 * TA_AEAD_CMD_SET_TAG - set authentication tag, length of the tag for encryption and buffer of the tag for decryption
 * param[0] (memref) buffer: NULL for encryption, tag data pointer for decryption; size: length of tag length for encryption and decryption
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_SET_TAG    2

/**
 * @def TA_AEAD_CMD_GET_TAG
 * TA_AEAD_CMD_GET_TAG - get authentication tag after encryption
 * param[0] (memref) authentication tag data
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_GET_TAG    3

/**
 * @def TA_AEAD_CMD_UPDATE_DATA
 * TA_AEAD_CMD_UPDATE_DATA - send data for encrypt/decrypt
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer (shall be bigger than input buffer)
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_UPDATE_DATA       4

/**
 * @def TA_AEAD_CMD_ENC_FINAL
 * TA_AEAD_CMD_ENC_FINAL - end aead encrypt process
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer (shall be bigger than input buffer)
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_ENC_FINAL        5

/**
 * @def TA_AEAD_CMD_DEC_FINAL
 * TA_AEAD_CMD_DEC_FINAL - end aead decrypt process
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer (shall be bigger than input buffer)
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_DEC_FINAL        6

#endif /* __AEAD_TA_H__ */
