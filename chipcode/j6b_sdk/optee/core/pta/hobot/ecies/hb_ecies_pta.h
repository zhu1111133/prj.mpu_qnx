// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file hb_sm9_pta.h
 *
 * @NO{S06E05C11I}
 * @ASIL{B}
 */

#ifndef _HOBOT_ECIES_PTA_H_
#define _HOBOT_ECIES_PTA_H_

/* UUID of the ECIES trusted application */
#define TA_ECIES_UUID \
		{ 0xb96a2250, 0x139d, 0x4d3d, \
			{ 0x8e, 0x7e, 0xc3, 0x59, 0x12, 0x2d, 0xee, 0xf3 } }

#define ECIES_PTA_NAME "hb_ecies.pta"

/**
 * Describe message digest algo, must be consistent with the md_ta.h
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

#define TA_ALGO_ECIES_P256		0x100U
#define TA_ALGO_ECIES_P384		0x101U
#define TA_ALGO_ECIES_P521		0x102U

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

#endif /* _HOBOT_ECIES_PTA_H_ */
