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

#ifndef _HOBOT_SM9_PTA_H_
#define _HOBOT_SM9_PTA_H_

/* UUID of the SM9 trusted application */
#define TA_SM9_UUID \
	{ 0x220ecb13, 0x18a1, 0x4b32, \
		{ 0x86, 0x7b, 0x03, 0x2b, 0x1d, 0x2f, 0xd7, 0x97 } }

#define SM9_PTA_NAME "hb_sm9.pta"

#define TA_ALGO_SM9_PKE			0x100U
#define TA_ALGO_SM9_DSA			0x101U
#define TA_ALGO_SM9_KEP			0x102U

/**
 * @def TA_SM9_CMD_INIT
 * TA_SM9_CMD_INIT - Allocate resources required for the SM9 operation
 * param[0] (value) a: TA_ALGO_SM9_XX, b: EN_MODE_SIGN、EN_MODE_VERIFY、EN_MODE_ENCRYPT、EN_MODE_DECRYPT
 * param[1] (memref) masterkey handle
 * param[2] (memref) identity
 * param[3] unused
 */
#define TA_SM9_CMD_INIT       0U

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

#endif /* _HOBOT_SM9_PTA_H_ */
