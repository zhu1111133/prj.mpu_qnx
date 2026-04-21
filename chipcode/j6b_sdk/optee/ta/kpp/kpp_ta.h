// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file kpp_ta.h
 *
 * @NO{S06E05C06I}
 * @ASIL{B}
 */

#ifndef __KPP_TA_H__
#define __KPP_TA_H__

/* UUID of the kpp trusted application dd9f392e-b49d-450e-bffa-1791764777a5 */
#define TA_KPP_UUID \
	{ 0xdd9f392e, 0xb49d, 0x450e, \
		{ 0xbf, 0xfa, 0x17, 0x91, 0x76, 0x47, 0x77, 0xa5 } }

#define TA_ALGO_ECDH_P256		0U
#define TA_ALGO_ECDH_P384		1U
#define TA_ALGO_ECDH_P521		2U
#define TA_ALG_SM2_KEP			3U
#define TA_ALG_X25519			4U
#define TA_ALGO_X448			5U

/**
 * @def TA_MAX_PATH_LEN
 * max key name length
 */
//#define TA_MAX_PATH_LEN         	128


/**
 * @def TA_KPP_CMD_INIT
 * TA_KPP_CMD_INIT - Allocate TEE resources required for the akcipher operation
 * param[0] (value) a: TA_ALGO_xxx, b: unused
 * param[1] (memref) own key handle
 * param[2] (memref) own ephemeral key handle
 * param[3] (value) a: type of the derived key, b: length of the derived key
 */
#define TA_KPP_CMD_INIT_KEY       1

/**
 * @def TA_KPP_CMD_SM2_SET_ID
 * TA_KPP_CMD_SM2_SET_ID - set own identity and friend identity and API user role for SM2_KEP
 * param[0] (memref) initiator identity
 * param[1] (memref) responser identity
 * param[2] (value) a: role SM2_INITIATOR or SM2_RESPONDER, b: unused
 * param[3] unused
 */
#define TA_KPP_CMD_SM2_SET_PARAM    	2

/**
 * @def TA_KPP_CMD_DERIVE
 * TA_KPP_CMD_DERIVE - compute and retrieve the derived key
 * param[0] (memref) derivedKey id
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_KPP_CMD_DERIVE        3

#define TA_KPP_X25519_KEYLEN        32U
#define TA_KPP_X448_KEYLEN          56U

#endif /* __KPP_TA_H__ */
