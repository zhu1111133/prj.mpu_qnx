//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hb_secure_storage_host.h
 *
 * @NO{S06E03C05}
 * @ASIL{B}
 */
/* OP-TEE TEE client API (built by optee_client) */
#ifndef HB_SECURE_STORAGE_HOST_H
#define HB_SECURE_STORAGE_HOST_H

#include <tee_client_api.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @enum DataFlag
 * Define data use flag
 */
#define DATA_FLAG_ACCESS_READ         0x00000001u  /**< data read flag */
#define DATA_FLAG_ACCESS_WRITE        0x00000002u  /**< data write flag */
#define DATA_FLAG_ACCESS_WRITE_META   0x00000004u  /**< data write exclusive flag */
#define DATA_FLAG_SHARE_READ          0x00000010u  /**< data read share flag */
#define DATA_FLAG_SHARE_WRITE         0x00000020u  /**< data write share flag */
#define DATA_FLAG_OVERWRITE           0x00000400u  /**< data over write flag */
#define DATA_FLAG_CREATE              0x80000000u  /**< data create flag */

/**
 * @enum Data_Whence
 * Define data position
 */
typedef enum {
	DATA_SEEK_SET = 0,   /**< start at data's begin */
	DATA_SEEK_CUR = 1,   /**< start at data's present position */
	DATA_SEEK_END = 2    /**< start at data's end */
} Data_Whence;

TEEC_Result hb_secstor_prepare_tee_session();

TEEC_Result hb_secstor_terminate_tee_session();

TEEC_Result hb_secstor_create(uint32_t storage_type, const char *filename, uint32_t len, 
				uint8_t *data, size_t data_size,
				uint32_t flag, uint32_t *obj);

TEEC_Result hb_secstor_open(uint32_t storage_type, const char *filename, uint32_t len, uint32_t flag, uint32_t *obj);

TEEC_Result hb_secstor_close(uint32_t obj);

TEEC_Result hb_secstor_read(uint32_t obj, void *data, size_t datalen, size_t *count);

TEEC_Result hb_secstor_write(uint32_t obj, void *data, size_t datalen);

TEEC_Result hb_secstor_seek(uint32_t obj, ssize_t offset, int32_t origin);

TEEC_Result hb_secstor_delete(uint32_t obj);

TEEC_Result hb_secstor_rename(uint32_t obj, const char *filename, uint32_t len);

TEEC_Result hb_secstor_truncate(uint32_t obj, size_t len);

#ifdef __cplusplus
}
#endif

#endif //HB_SECURE_STORAGE_HOST_H
