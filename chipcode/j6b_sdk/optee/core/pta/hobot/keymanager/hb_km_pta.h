// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2018, Linaro Limited
 */
/**
 * @file hb_km_pta.h
 *
 * @NO{S06E05C01}
 * @ASIL{B}
 */

#ifndef __HB_KM_PTA_H__
#define __HB_KM_PTA_H__

/**
 * @def HB_KM_PTA_UUID
 * UUID of the km pseudo trusted application
 */
#define HB_KM_PTA_UUID \
	{ \
		0x20734bc5, 0x50d2, 0x4725, \
		{ \
			0x9a, 0x02, 0xbd, 0x12, 0xd6, 0xbe, 0xe3, 0x1c \
		} \
	}

/**
 * @def HB_KM_PTA_CMD_GEN_KEY
 * Generate a key cmd
 */
#define HB_KM_PTA_CMD_GEN_KEY       (0x03)

/**
 * @def HB_KM_PTA_CMD_EXPORT_KEY
 * Read key material cmd
 */
#define HB_KM_PTA_CMD_EXPORT_KEY    (0x04)

/**
 * @def HB_KM_PTA_CMD_IMPORT_KEY
 * Import key material cmd
 */
#define HB_KM_PTA_CMD_IMPORT_KEY    (0x05)

/**
 * @def HB_KM_PTA_CMD_UPDATE_KEY
 * Update key material cmd
 */ 
#define HB_KM_PTA_CMD_UPDATE_KEY    (0x06)

/**
 * @def HB_KM_PTA_CMD_DEL_KEY
 * Delete key material cmd
 */
#define HB_KM_PTA_CMD_DEL_KEY       (0x07)

/**
 * @def HB_KM_PTA_CMD_EXPORT_PUBKEY
 * Read public key material cmd
 */
#define HB_KM_PTA_CMD_EXPORT_PUBKEY (0x08)

/**
 * @def HB_KM_PTA_CMD_DERIVE_KEY
 * Derive key cmd
 */
#define HB_KM_PTA_CMD_DERIVE_KEY    (0x09)

/**
 * @def HB_KM_PTA_CMD_SEARCH_KEY
 * Search key cmd
 */
#define HB_KM_PTA_CMD_SEARCH_KEY    (0x0C)

/**
 * @def HB_KM_PTA_CMD_GET_KEY_INFO
 * get key properties of a key
 */
#define HB_KM_PTA_CMD_GET_KEY_INFO  (0x0D)
/**
 * @def HB_KM_PTA_CLEAR_ALL_KEY
 * Clear ALL keys
 */
#define HB_KM_PTA_CLEAR_ALL_KEY     (0x0E)
/**
 * @def HB_KM_PTA_CMD_SEARCH_KEY_BY_PERM
 * Search key by perm
 */
#define HB_KM_PTA_CMD_SEARCH_KEY_BY_PERM     (0x0F)
/**
 * @def HB_KM_PTA_CMD_SHOW_KEY
 * Show key list
 */
#define HB_KM_PTA_CMD_SHOW_KEY      (0x10)
/**
 * @def HB_KM_PTA_CMD_GET_KEK_ID
 * get key id of kek
 */
#define HB_KM_PTA_CMD_GET_KEK_ID    (0x20)

/**
 * @def HB_KM_PTA_CMD_RESET
 * Clear keys when reset partition
 */
#define HB_KM_PTA_CMD_RESET         (0x30)

#define HB_KM_PTA_GET_CUSTOM_SEC_PRIKEY      (0x40)

/**
 * @def HB_KM_PTA_GET_KEYID_BY_USAGE
 * Get keyid by usage from hsm
 */
#define HB_KM_PTA_GET_KEYID_BY_USAGE      (0x50)

#endif /* __HB_KM_PTA_H__ */
