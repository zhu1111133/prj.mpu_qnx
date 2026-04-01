//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
#ifndef HB_SECURE_SAVE_H
#define HB_SECURE_SAVE_H

#include <string.h>

#include "tee_client_api.h"
#include "hb_st_key_manager.h"

#ifdef __cplusplus
extern "C" {
#endif
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
struct optee_ctx {
	int32_t inited;
	TEEC_Context ctx;    /**< TEE context */
	TEEC_Session sess;   /**< TEE session */
};

#define HB_MAX_PATH_LEN         128u

TEEC_Result hb_secsav_prepare_tee_session(struct optee_ctx *ctx);

TEEC_Result hb_secsav_terminate_tee_session(struct optee_ctx *ctx);

TEEC_Result hb_secsav_update_key(uint32_t keytype, uint32_t keysize,
				 uint8_t *src, uint32_t size, key_serial_t id);

TEEC_Result hb_secsav_import_raw(hb_key_meta_data *header, uint32_t headerlen,
				 const char *description, int32_t *keyid);

TEEC_Result hb_secsav_import_enc(hb_key_meta_data *meta_data, size_t meta_data_len, const char *description,
				uint32_t *key_type, uint32_t *keysize, int32_t *keyid, hb_key_meta_data *key_data);

TEEC_Result hb_secsav_info_inq(hb_key_meta_data *meta_data, size_t meta_data_len, 
				hb_key_meta_data *meta_data_header, size_t *meta_data_header_len);

TEEC_Result hb_secsav_store(uint8_t *src, uint32_t src_len, 
				uint8_t *dst, uint32_t *dst_len);

TEEC_Result hb_secsav_export_spec(int32_t keyid, char *buffer, size_t *buflen);

TEEC_Result hb_secsav_show_key(uint8_t *key_list, uint32_t *key_list_size);

#ifdef __cplusplus
}
#endif

#endif //HB_SECURE_SAVE_H
