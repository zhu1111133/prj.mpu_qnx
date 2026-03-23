// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file hb_gmac_pta.h
 *
 * @NO{S06E05C11I}
 * @ASIL{B}
 */

#ifndef _HOBOT_GMAC_PTA_H_
#define _HOBOT_GMAC_PTA_H_

/* UUID of the SM9 trusted application */
#define TA_GMAC_UUID \
		{ 0xf472b3a9, 0xf31f, 0x4df9, \
			{ 0xa7, 0x3a, 0xab, 0x08, 0x55, 0x0a, 0x3e, 0xfd } }

#define GMAC_PTA_NAME "hb_gmac.pta"

#define TA_ALGO_AES_GMAC		0x100U
#define TA_ALGO_SM4_GMAC		0x101U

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

#endif /* _HOBOT_GMAC_PTA_H_ */
