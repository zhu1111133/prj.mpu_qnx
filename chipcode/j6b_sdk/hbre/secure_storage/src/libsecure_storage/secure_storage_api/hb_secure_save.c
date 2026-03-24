//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hb_secure_save.c
 *
 * @NO{S21E05C02}
 * @ASIL{B}
 */
#include <err.h>
#include <stdio.h>
#include <string.h>

/* OP-TEE TEE client API (built by optee_client) */
#include <tee_client_api.h>

#include "hb_secure_save_ta.h"
#include "hb_secure_save.h"
#include "hb_key_manager.h"

#include <log.h>

/**
 * @NO{S21E05C02U}
 * @brief secure save session open
 *
 * @param[out] ctx: optee context init
 *
 * @retval TEE_SUCCESS: Session open success
 * @retval !=TEE_SUCCESS: Session open fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secsav_prepare_tee_session(struct optee_ctx *ctx)
{
	TEEC_UUID uuid = TA_SECSAV_UUID;
	uint32_t origin;
	TEEC_Result res;

	if (ctx->inited == 1) {
		res = TEEC_SUCCESS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	res = TEEC_InitializeContext(NULL, &ctx->ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("TEEC_InitializeContext failed with code 0x %x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	res = TEEC_OpenSession(&ctx->ctx, &ctx->sess, &uuid,
			TEEC_LOGIN_PUBLIC, NULL, NULL, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("TEEC_Opensession failed with code 0x%x origin 0x%x",
			res, origin);
		TEEC_FinalizeContext(&ctx->ctx);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	ctx->inited = 1;

err_exit:
	return res;
}

/**
 * @NO{S21E05C02U}
 * @brief secure save session close
 *
 * @param[in] ctx: optee context close
 *
 * @return None
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secsav_terminate_tee_session(struct optee_ctx *ctx)
{
	TEEC_Result res = TEEC_SUCCESS;
	if (ctx->inited != 1) {
		res = TEEC_ERROR_ITEM_NOT_FOUND;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	TEEC_CloseSession(&ctx->sess);
	TEEC_FinalizeContext(&ctx->ctx);

	ctx->inited = 0;

err_exit:
	return res;
}

/**
 * @NO{S21E05C02U}
 * @brief secure save update existed key
 *
 * @param[in] ctx: optee context need to use
 * @param[in] keytype: update key type
 * @param[in] keysize: update key size
 * @param[in] src: update key data
 * @param[in] size: update key data size
 * @param[in] id: update key id
 *
 * @retval TEE_SUCCESS: key update success
 * @retval !=TEE_SUCCESS: Key update fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secsav_update_key(uint32_t keytype, uint32_t keysize,
				 uint8_t *src, uint32_t size, key_serial_t id)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	struct optee_ctx ctx = {0};

	res = hb_secsav_prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("init failed\n");
		res = TEEC_ERROR_ITEM_NOT_FOUND;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,
				TEEC_MEMREF_TEMP_INPUT,
				TEEC_VALUE_INPUT,
				TEEC_NONE);
	op.params[0].value.a = keytype;
	op.params[0].value.b = keysize;
	op.params[1].tmpref.buffer = src;
	op.params[1].tmpref.size = size;
	op.params[2].value.a = (uint32_t)id;

	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_SECSAVE_CMD_UPDATE, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res)
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, HOBOT_SECSAVE_CMD_UPDATE);
	hb_secsav_terminate_tee_session(&ctx);

err_exit:
	return res;
}

/**
 * @NO{S21E05C02U}
 * @brief secure save import raw key
 *
 * @param[in] ctx: optee context need to use
 * @param[in] header: raw import key header
 * @param[in] headerlen: raw import key header length
 * @param[in] description: raw import key name
 * @param[out] keyid: key id in hsm
 *
 * @retval TEE_SUCCESS: Key import success
 * @retval !=TEE_SUCCESS: Key import fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secsav_import_raw(hb_key_meta_data *header, uint32_t headerlen,
				 const char *description, int32_t *keyid)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	struct optee_ctx ctx = {0};

	res = hb_secsav_prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("init failed\n");
		res = TEEC_ERROR_ITEM_NOT_FOUND;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	if (strlen(description) >= HB_MAX_PATH_LEN) {
		ALOGE("input parameter error\n");
		res = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_MEMREF_TEMP_INPUT,
				TEEC_MEMREF_TEMP_INPUT,
				TEEC_MEMREF_TEMP_INPUT,
				TEEC_VALUE_OUTPUT);
	op.params[0].tmpref.buffer = header;
	op.params[0].tmpref.size = headerlen;
	op.params[1].tmpref.buffer = header->payload;
	op.params[1].tmpref.size = header->keydata_len + header->digest_len;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	op.params[2].tmpref.buffer = (void *)description;
	op.params[2].tmpref.size = strlen(description);

	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_SECSAVE_CMD_IMPORT_RAW, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res)
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, HOBOT_SECSAVE_CMD_IMPORT_RAW);
	else
		*keyid = (int32_t)op.params[3].value.a;
	hb_secsav_terminate_tee_session(&ctx);

err_exit:
	return res;
}

/**
 * @NO{S21E05C02U}
 * @brief secure save import raw key
 *
 * @param[in] ctx: optee context need to use
 * @param[in] meta_data: import key information
 * @param[in] meta_data_len: import key information length
 * @param[in] description: import key name
 * @param[out] key_type: import key type
 * @param[out] keysize: import key size
 * @param[out] keyid: key id in hsm
 *
 * @retval TEE_SUCCESS: Session open success
 * @retval !=TEE_SUCCESS: Session open fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secsav_import_enc(hb_key_meta_data *meta_data, size_t meta_data_len, const char *description,
				uint32_t *key_type, uint32_t *keysize, int32_t *keyid, hb_key_meta_data *key_data)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	struct optee_ctx ctx = {0};

	res = hb_secsav_prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("init failed\n");
		res = TEEC_ERROR_ITEM_NOT_FOUND;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	if (strlen(description) >= HB_MAX_PATH_LEN) {
		ALOGE("input parameter error\n");
		res = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_MEMREF_TEMP_INPUT,
				TEEC_MEMREF_TEMP_INPUT,
				TEEC_MEMREF_TEMP_INPUT,
				TEEC_VALUE_OUTPUT);
	op.params[0].tmpref.buffer = meta_data;
	op.params[0].tmpref.size = meta_data_len;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	op.params[1].tmpref.buffer = (void *)description;
	op.params[1].tmpref.size = strlen(description);
	op.params[2].tmpref.buffer = (void *)key_data;
	op.params[2].tmpref.size = sizeof(hb_key_meta_data);

	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_SECSAVE_CMD_IMPORT_ENC, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
			res, origin, HOBOT_SECSAVE_CMD_IMPORT_ENC);
	}
	else {
		*key_type = op.params[2].value.a;
		*keysize = op.params[2].value.b;
		*keyid = (int32_t)op.params[3].value.a;
	}
	hb_secsav_terminate_tee_session(&ctx);

err_exit:
	return res;
}

/**
 * @NO{S21E05C02U}
 * @brief secure save inquire information
 *
 * @param[in] ctx: optee context need to use
 * @param[in] meta_data: inquire information data
 * @param[in] meta_data_len: inquire information data length
 * @param[out] meta_data_header: inquire information header
 * @param[out] meta_data_header_len: inquire information header size
 *
 * @retval TEE_SUCCESS: information inquire success
 * @retval !=TEE_SUCCESS: information inquire fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secsav_info_inq(hb_key_meta_data *meta_data, size_t meta_data_len, 
				hb_key_meta_data *meta_data_header, size_t *meta_data_header_len)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	struct optee_ctx ctx = {0};

	res = hb_secsav_prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("init failed\n");
		res = TEEC_ERROR_ITEM_NOT_FOUND;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_MEMREF_TEMP_INPUT,
					TEEC_MEMREF_TEMP_OUTPUT,
					TEEC_NONE,
					TEEC_NONE);
	op.params[0].tmpref.buffer = meta_data;
	op.params[0].tmpref.size = meta_data_len;
	op.params[1].tmpref.buffer = meta_data_header;
	op.params[1].tmpref.size = *meta_data_header_len;

	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_SECSAVE_CMD_INFO_INQ, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res)
		ALOGE("SAVE TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, HOBOT_SECSAVE_CMD_INFO_INQ);
	else
		*meta_data_header_len = op.params[1].tmpref.size;
	hb_secsav_terminate_tee_session(&ctx);

err_exit:
	return res;
}

/**
 * @NO{S21E05C02U}
 * @brief secure save encrypt data
 *
 * @param[in] ctx: optee context need to use
 * @param[in] src: data need to encrypt
 * @param[in] src_len: data length need to encrypt
 * @param[out] dst: data encrypted
 * @param[out] dst_len: data encrypted length
 *
 * @retval TEE_SUCCESS: data encrypt success
 * @retval !=TEE_SUCCESS: data encrypt fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secsav_store(uint8_t *src, uint32_t src_len, 
				uint8_t *dst, uint32_t *dst_len)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	struct optee_ctx ctx = {0};

	res = hb_secsav_prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("init failed\n");
		res = TEEC_ERROR_ITEM_NOT_FOUND;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_MEMREF_TEMP_INPUT,
					TEEC_MEMREF_TEMP_OUTPUT,
					TEEC_NONE,
					TEEC_NONE);
	op.params[0].tmpref.buffer = src;
	op.params[0].tmpref.size = src_len;
	op.params[1].tmpref.buffer = dst;
	op.params[1].tmpref.size = *dst_len;

	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_SECSAVE_CMD_STORE, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res)
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, HOBOT_SECSAVE_CMD_STORE);
	else
		*dst_len = (uint32_t)op.params[1].tmpref.size;
	hb_secsav_terminate_tee_session(&ctx);

err_exit:
	return res;
}

/**
 * @NO{S21E05C02U}
 * @brief secure save special export
 *
 * @param[in] ctx: optee context need to use
 * @param[in] keyid: export key id
 * @param[out] buffer: export buffer
 * @param[out] buflen: export buffer length
 *
 * @retval TEE_SUCCESS: data special export success
 * @retval !=TEE_SUCCESS: data special export fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secsav_export_spec(int32_t keyid, char *buffer, size_t *buflen)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	struct optee_ctx ctx = {0};

	res = hb_secsav_prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("init failed\n");
		res = TEEC_ERROR_ITEM_NOT_FOUND;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,
					TEEC_MEMREF_TEMP_OUTPUT,
					TEEC_NONE,
					TEEC_NONE);
	op.params[0].value.a = (uint32_t)keyid;
	op.params[1].tmpref.buffer = buffer;
	op.params[1].tmpref.size = *buflen;
	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_SECSAVE_CMD_EXPORT_KEY_SPEC, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res)
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, HOBOT_SECSAVE_CMD_EXPORT_KEY_SPEC);
	else
		*buflen = op.params[1].tmpref.size;
	hb_secsav_terminate_tee_session(&ctx);

err_exit:
	return res;
}

/**
 * @NO{S21E05C02U}
 * @brief secure save special export
 *
 * @param[in] ctx: optee context need to use
 * @param[in] keyid: export key id
 * @param[out] buffer: export buffer
 * @param[out] buflen: export buffer length
 *
 * @retval TEE_SUCCESS: data special export success
 * @retval !=TEE_SUCCESS: data special export fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secsav_show_key(uint8_t *key_list, uint32_t *key_list_size)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	struct optee_ctx ctx = {0};

	res = hb_secsav_prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("init failed\n");
		res = TEEC_ERROR_ITEM_NOT_FOUND;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_MEMREF_TEMP_OUTPUT,
					TEEC_NONE,
					TEEC_NONE,
					TEEC_NONE);
	op.params[0].tmpref.buffer = key_list;
	op.params[0].tmpref.size = *key_list_size;
	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_SECSAVE_CMD_SHOW_KEY, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res && TEEC_ERROR_SHORT_BUFFER != res)
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, HOBOT_SECSAVE_CMD_SHOW_KEY);
	else
		*key_list_size = (uint32_t)op.params[0].tmpref.size;
	hb_secsav_terminate_tee_session(&ctx);

err_exit:
	return res;
}
