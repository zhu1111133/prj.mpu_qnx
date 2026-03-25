//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hb_keymanager.c
 *
 * @NO{S06E02C01}
 * @ASIL{B}
 */
#include <err.h>
#include <stdio.h>
#include <string.h>

/* OP-TEE TEE client API (built by optee_client) */
#include <tee_client_api.h>

#include "hb_secure_save_ta.h"
#include "hb_km_pta.h"
#include "hb_secure_save.h"
#include "hb_key_manager.h"

#include <log.h>

/**
 * @NO{S06E02C01I}
 * @brief generate a key
 *
 * @param[in] payload: key description for generating,hb_key_desc type.
 * @param[in] plen: payload length
 *
 * @retval > 0: success,key id.
 * @retval < 0: fail to generate
 * @callgraph
 * @callergraph
 * @design
 */
key_serial_t hb_km_key_add(void *payload, size_t plen)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	uint32_t part_id = HSM_CORE_TYPE_MAIN_A78;
	key_serial_t ret;
	struct optee_ctx ctx = {0};
	hb_key_gen_req *p_req = NULL;
	hb_key_desc *pdesc = NULL;

	res = hb_secsav_prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("init failed\n");
		ret = HB_INVALID_KEY_ID;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	pdesc = (hb_key_desc *)payload;
	p_req = &pdesc->srv.gen_req;

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INOUT,
					 TEEC_MEMREF_TEMP_INOUT, TEEC_MEMREF_TEMP_INPUT, TEEC_NONE);
	//WAITTODO get partition id
	op.params[0].value.a = part_id;

	op.params[1].tmpref.buffer = payload;
	op.params[1].tmpref.size = plen;
	op.params[2].tmpref.buffer = p_req->id_addr;
	op.params[2].tmpref.size = p_req->id_len;

	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_KM_CMD_GEN_KEY,
				 &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("TEEC_InvokeCommand(SET_KEY) failed 0x%x origin 0x%x",
			res, origin);
		ret = HB_INVALID_KEY_ID;
	} else {
		ret = (key_serial_t)op.params[0].value.a;
	}
	hb_secsav_terminate_tee_session(&ctx);

err_exit:
	return ret;
}
/**
 * @NO{S06E02C01I}
 * @brief delete a key
 *
 * @param[in] payload: key description for deleting,hb_key_desc type.
 * @param[in] plen: payload length
 *
 * @retval = 0: success
 * @retval < 0: fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_km_key_invalidate(void *payload, size_t plen)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	uint32_t part_id = HSM_CORE_TYPE_MAIN_A78;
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
					 TEEC_MEMREF_TEMP_INPUT, TEEC_NONE, TEEC_NONE);
	//WAITTODO get partition id
	op.params[0].value.a = part_id;
	op.params[1].tmpref.buffer = payload;
	op.params[1].tmpref.size = plen;

	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_KM_CMD_DEL_KEY,
				 &op, &origin);
	hb_secsav_terminate_tee_session(&ctx);

err_exit:
	return res;
}
/**
 * @NO{S06E02C01I}
 * @brief delete a key
 *
 * @param[in] payload: key description for deleting,hb_key_desc type.
 * @param[in] plen: payload length
 *
 * @retval = 0: success
 * @retval < 0: fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_km_clear_all_key(void *payload, size_t plen)
{
	TEEC_Operation op;
	uint32_t origin;
	uint32_t part_id = HSM_CORE_TYPE_MAIN_A78;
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
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,TEEC_NONE,TEEC_NONE,TEEC_NONE);
	op.params[0].value.a = part_id;
	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_KM_CMD_CLEAR_ALL, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res)
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, HOBOT_SECSAVE_CMD_EXPORT_KEY_SPEC);
	hb_secsav_terminate_tee_session(&ctx);

err_exit:
	return res;
}
/**
 * @NO{S06E02C01I}
 * @brief read material of a key
 *
 * @param[in] payload: key description for read,hb_key_desc type.
 * @param[in] plen: payload length
 * @param[out] payload->srv.export_req.key_data_addr:key material addr
 * @retval = 0: success
 * @retval < 0: fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_km_key_read(hb_key_desc *payload, size_t plen)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	uint32_t part_id = HSM_CORE_TYPE_MAIN_A78;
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
					 TEEC_MEMREF_TEMP_INOUT, TEEC_MEMREF_TEMP_OUTPUT, TEEC_NONE);
	//WAITTODO get partition id
	op.params[0].value.a = part_id;

	op.params[1].tmpref.buffer = payload;
	op.params[1].tmpref.size = plen;
	op.params[2].tmpref.buffer = payload->srv.export_req.key_data_addr;
	op.params[2].tmpref.size = payload->srv.export_req.key_data_len;

	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_KM_CMD_EXPORT_KEY,
				 &op, &origin);
	// payload->srv.export_req.key_data_addr = op.params[2].tmpref.buffer;
	payload->srv.export_req.key_data_len = (uint32_t)op.params[2].tmpref.size;
	hb_secsav_terminate_tee_session(&ctx);

err_exit:
	return res;
}

/**
 * @NO{S06E02C01I}
 * @brief import key data to tee
 *
 * @param[in] payload: key description for read,hb_key_desc type.
 * @param[in] plen: payload length
 *
 * @retval > 0: key id
 * @retval < 0: fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
key_serial_t hb_km_key_import(void *payload, size_t plen)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	hb_key_meta_data key_meta_data = {0};
    hb_key_import_req *p_req = NULL;
	hb_key_desc *pdesc = NULL;
	key_serial_t ret;
	struct optee_ctx ctx = {0};

	res = hb_secsav_prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("init failed\n");
		ret = HB_INVALID_KEY_ID;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	pdesc = (hb_key_desc *)payload;
	p_req = &pdesc->srv.import_req;

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_MEMREF_TEMP_INPUT,
				TEEC_MEMREF_TEMP_INPUT,
				TEEC_MEMREF_TEMP_INPUT,
				TEEC_VALUE_OUTPUT);

	key_meta_data.version	  = 0xbadbeef;
	key_meta_data.key_src	  = 0;
	key_meta_data.export_type = 0;
	key_meta_data.key_st_type = 0;
	key_meta_data.key_type    = p_req->key_type;
	key_meta_data.keysize	  = p_req->key_bit_len;
	key_meta_data.keydata_len = p_req->key_data_len;
	key_meta_data.digest_len  = 0;

	op.params[0].tmpref.buffer = &key_meta_data;
	op.params[0].tmpref.size = sizeof(hb_key_meta_data);
	op.params[1].tmpref.buffer = p_req->key_data_addr;
	op.params[1].tmpref.size = p_req->key_data_len;
	op.params[2].tmpref.buffer = p_req->key_name;
	op.params[2].tmpref.size = strlen(p_req->key_name);

	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_SECSAVE_CMD_IMPORT_RAW,
				 &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ret = HB_INVALID_KEY_ID;
	}
	else {
		ret = (key_serial_t)op.params[3].value.a;
	}
	hb_secsav_terminate_tee_session(&ctx);

err_exit:
	return ret;
}

/**
 * @NO{S06E02C01I}
 * @brief search a key by name.
 *
 * @param[in] payload: key description for read,hb_key_desc type.
 * @param[in] plen: payload length
 *
 * @retval > 0: key id
 * @retval < 0: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
key_serial_t hb_km_key_search(void *payload, size_t plen)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	uint32_t part_id = HSM_CORE_TYPE_MAIN_A78;
	key_serial_t ret;
	struct optee_ctx ctx = {0};

	res = hb_secsav_prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("init failed\n");
		ret = HB_INVALID_KEY_ID;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INOUT,
					 TEEC_MEMREF_TEMP_INPUT, TEEC_NONE, TEEC_NONE);
	//WAITTODO get partition id
	op.params[0].value.a = part_id;

	op.params[1].tmpref.buffer = payload;
	op.params[1].tmpref.size = plen;

	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_KM_CMD_SEARCH_KEY,
				 &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ret = HB_INVALID_KEY_ID;
	}
	else {
		ret = (key_serial_t)op.params[0].value.a;
	}
	hb_secsav_terminate_tee_session(&ctx);
err_exit:
	return ret;
}

/**
 * @NO{S06E02C01I}
 * @brief import key data to tee
 *
 * @param[in] payload: key description for read,hb_key_desc type.
 * @param[in] plen: payload length
 *
 * @retval > 0: key id
 * @retval < 0: fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_km_key_update(void *payload, size_t plen)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
    hb_key_update_req *p_req = NULL;
	hb_key_desc *pdesc = NULL;
	struct optee_ctx ctx = {0};

	res = hb_secsav_prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("init failed\n");
		res = TEEC_ERROR_ITEM_NOT_FOUND;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	pdesc = (hb_key_desc *)payload;
	p_req = &pdesc->srv.update_req;

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,
				TEEC_MEMREF_TEMP_INPUT,
				TEEC_VALUE_INPUT,
				TEEC_NONE);

	op.params[0].value.a = p_req->key_type;
	op.params[0].value.b = p_req->key_bit_len;
	op.params[1].tmpref.buffer = p_req->key_data_addr;
	op.params[1].tmpref.size = p_req->key_data_len;
	op.params[2].value.a = (uint32_t)p_req->key_id;

	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_SECSAVE_CMD_UPDATE,
				 &op, &origin);
	hb_secsav_terminate_tee_session(&ctx);

err_exit:
	return res;
}

static TEEC_Result hb_keymanager_prepare_tee_session(struct optee_ctx *ctx)
{
	TEEC_UUID uuid = HB_KM_PTA_UUID;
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

static TEEC_Result hb_keymanager_terminate_tee_session(struct optee_ctx *ctx)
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
 * @NO{S06E02C01I}
 * @brief derive a key.
 *
 * @param[in] payload: key description for read,hb_key_desc type.
 * @param[in] plen: payload length
 *
 * @retval > 0: key id
 * @retval < 0: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
key_serial_t hb_km_key_derive(void *payload, size_t plen, void *data_addr, size_t data_len)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	uint32_t part_id = HSM_CORE_TYPE_MAIN_A78;
	key_serial_t ret;
	struct optee_ctx ctx = {0};

	res = hb_keymanager_prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("init failed\n");
		ret = HB_INVALID_KEY_ID;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INOUT,
					 TEEC_MEMREF_TEMP_INOUT, TEEC_MEMREF_TEMP_INPUT, TEEC_NONE);
	op.params[0].value.a = part_id;
	op.params[1].tmpref.buffer = payload;
	op.params[1].tmpref.size = plen;
	op.params[2].tmpref.buffer = data_addr;
	op.params[2].tmpref.size = data_len;

	res = TEEC_InvokeCommand(&ctx.sess, HB_KM_PTA_CMD_DERIVE_KEY,
				 &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ret = HB_INVALID_KEY_ID;
	}
	else {
		ret = (key_serial_t)op.params[0].value.a;
	}
	hb_keymanager_terminate_tee_session(&ctx);

err_exit:
	return ret;
}

/**
 * @NO{S06E02C01I}
 * @brief Get key id.
 *
 * @param[in] key_flag: key flag.
 * @param[in] key_usage: key usage
 *
 * @retval > 0: key id
 * @retval < 0: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
key_serial_t hb_km_get_keyid_by_usage(uint32_t key_flag, uint32_t key_usage)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	key_serial_t ret;
	struct optee_ctx ctx = {0};

	res = hb_keymanager_prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("init failed\n");
		ret = HB_INVALID_KEY_ID;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_OUTPUT,
					 TEEC_VALUE_INPUT, TEEC_NONE, TEEC_NONE);
	op.params[1].value.a = key_flag;
	op.params[1].value.b = key_usage;

	res = TEEC_InvokeCommand(&ctx.sess, HB_KM_PTA_GET_KEYID_BY_USAGE,
				 &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ret = HB_INVALID_KEY_ID;
	}
	else {
		ret = (key_serial_t)op.params[0].value.a;
	}
	hb_keymanager_terminate_tee_session(&ctx);

err_exit:
	return ret;
}

/**
 * @NO{S06E02C01I}
 * @brief read material of a key
 *
 * @param[in] payload: key description for read,hb_key_desc type.
 * @param[in] plen: payload length
 * @param[out] payload->srv.export_req.key_data_addr:key material addr
 * @retval = 0: success
 * @retval < 0: fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_km_get_key_info(void *payload, size_t plen)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	uint32_t part_id = HSM_CORE_TYPE_MAIN_A78;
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
					 TEEC_MEMREF_TEMP_INOUT, TEEC_NONE, TEEC_NONE);
	//WAITTODO get partition id
	op.params[0].value.a = part_id;

	op.params[1].tmpref.buffer = payload;
	op.params[1].tmpref.size = plen;

	res = TEEC_InvokeCommand(&ctx.sess, HOBOT_KM_CMD_GET_INFO,
				 &op, &origin);
	hb_secsav_terminate_tee_session(&ctx);

err_exit:
	return res;
}
