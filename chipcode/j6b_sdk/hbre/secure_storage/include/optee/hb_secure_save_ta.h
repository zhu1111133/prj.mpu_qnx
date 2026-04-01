//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hb_secure_save_ta.h
 *
 * @NO{S21E05C03}
 * @ASIL{B}
 */

#ifndef __HB_SECURE_SAVE_TA_H__
#define __HB_SECURE_SAVE_TA_H__

/* UUID of the SM9 trusted application */
/**
 * @def TA_SECSAV_UUID
 * secure save TA UUID
 */
#define TA_SECSAV_UUID \
	{ 0xdcc75b9c, 0x4af2, 0x4067, \
		{ 0xad, 0x6f, 0xb6, 0x57, 0x7b, 0xe8, 0x24, 0xae } }
/**
 * @def HOBOT_SECSAVE_CMD_UPDATE
 * in	params[0].value a:keytype b:keysize
 * in	params[1].memref source key
 * in	params[2].value a:update keyid
 */
#define HOBOT_SECSAVE_CMD_UPDATE		0x01
/**
 * @def HOBOT_SECSAVE_CMD_IMPORT_RAW
 * in   params[0].memref hb_key_meta_data header
 * in   params[1].memref hb_key_meta_data payload
 * in	params[2].memref key name
 * out	params[3].value a:keyid
 */
#define HOBOT_SECSAVE_CMD_IMPORT_RAW		0x02

/**
 * @def HOBOT_SECSAVE_CMD_IMPORT_ENC
 * in   params[0].memref hb_key_meta_data in ciphertext
 * in	params[1].memref key name
 * out	params[2].value a:key type b:key size
 * out	params[3].value a:keyid
 */
#define HOBOT_SECSAVE_CMD_IMPORT_ENC		0x03

/**
 * @def HOBOT_SECSAVE_CMD_INFO_INQ
 * in   params[0].memref hb_key_meta_data in ciphertext
 * out  params[1].memref hb_key_meta_data header
 */
#define HOBOT_SECSAVE_CMD_INFO_INQ		0x04

/**
 * @def HOBOT_SECSAVE_CMD_STORE
 * in   params[0].memref src_shm
 * out  params[1].memref dst_shm
 */
#define HOBOT_SECSAVE_CMD_STORE			0x05

/**
 * @def HOBOT_SECSAVE_CMD_EXPORT_KEY_SPEC
 * in	params[0].value a:keyid
 * out	params[1].memref output key data
 */
#define HOBOT_SECSAVE_CMD_EXPORT_KEY_SPEC	0x06

#define HOBOT_KM_CMD_GEN_KEY	  0x07

#define HOBOT_KM_CMD_EXPORT_KEY	  0x08

#define HOBOT_KM_CMD_GET_INFO     0x09

#define HOBOT_KM_CMD_DEL_KEY	  0x0a

#define HOBOT_KM_CMD_SEARCH_KEY	  0x0b

#define HOBOT_KM_CMD_DERIVE_KEY	  0x0c

#define HOBOT_KM_CMD_CLEAR_ALL	  0x0d

#define HOBOT_SECSAVE_CMD_SHOW_KEY 0x0f

#define HOBOT_KM_CMD_RESET   	  0x20

#define EXPORT_KEY_MAGIC 0xe477cea9
#define IMP_ENCKEY_MAGIC 0x0a94b3d6

typedef uint16_t Hsm_CoreTypeType;
#define HSM_CORE_ID_MAIN_A78     (2)
#define HSM_CORE_TYPE_MAIN_A78     ((Hsm_CoreTypeType)0x1<<HSM_CORE_ID_MAIN_A78)

#endif /* __HB_SECURE_SAVE_TA_H__ */
