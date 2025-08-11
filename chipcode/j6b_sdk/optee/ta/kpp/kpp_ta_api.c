// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file kpp_ta_api.c
 *
 * @NO{S06E05C06U}
 * @ASIL{B}
 */

#include <inttypes.h>

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <utee_defines.h>

#include <crypto_ta_api.h>
#include <hb_km_core.h>
#include <hb_km_pta.h>
#include <hb_secure_save_ta.h>
#include <kpp_ta.h>

static const uint8_t private_256[] = {
/* d */
	0x00, 0x2a, 0x10, 0xb1, 0xb5, 0xb9, 0xfa, 0x0b, 0x78, 0xd3, 0x8e, 0xd2,
	0x9c, 0xd9, 0xce, 0xc1, 0x85, 0x20, 0xe0, 0xfe, 0x93, 0x02, 0x3e, 0x35,
	0x50, 0xbb, 0x71, 0x63, 0xab, 0x49, 0x05, 0xc6
};
static const uint8_t public_x_256[] = {
/* Qx */
	0xe9, 0xcd, 0x2e, 0x8f, 0x15, 0xbd, 0x90, 0xcb, 0x07, 0x07, 0xe0, 0x5e,
	0xd3, 0xb6, 0x01, 0xaa, 0xce, 0x7e, 0xf5, 0x71, 0x42, 0xa6, 0x46, 0x61,
	0xea, 0x1d, 0xd7, 0x19, 0x9e, 0xbb, 0xa9, 0xac
};
static const uint8_t public_y_256[] = {
/* Qy */
	0xc9, 0x6b, 0x01, 0x15, 0xbe, 0xd1, 0xc1, 0x34, 0xb6, 0x8f, 0x89, 0x58,
	0x4b, 0x04, 0x0a, 0x19, 0x4b, 0xfa, 0xd9, 0x4a, 0x40, 0x4f, 0xdb, 0x37,
	0xad, 0xad, 0x10, 0x7d, 0x5a, 0x0b, 0x4c, 0x5e
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const uint8_t x448_448[] = {
	0xec, 0x17, 0x2b, 0x93, 0xad, 0x5e, 0x56, 0x3b,
	0xf4, 0x93, 0x2c, 0x70, 0xe1, 0x24, 0x50, 0x34,
	0xc3, 0x54, 0x67, 0xef, 0x2e, 0xfd, 0x4d, 0x64,
	0xeb, 0xf8, 0x19, 0x68, 0x34, 0x67, 0xe2, 0xbf,
	0xec, 0x17, 0x2b, 0x93, 0xad, 0x5e, 0x56, 0x3b,
	0xf4, 0x93, 0x2c, 0x70, 0xe1, 0x24, 0x50, 0x34,
	0xc3, 0x54, 0x67, 0xef, 0x2e, 0xfd, 0x4d, 0x64,
};

TEE_Result crypto_kpp_alloc_ctx(struct kpp_ctx **ctx)
{
	struct kpp_ctx *sess;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sess = (struct kpp_ctx *)TEE_Malloc((uint32_t)sizeof(*sess), TEE_MALLOC_FILL_ZERO);
	if (sess == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	*ctx = sess;
	sess->key_handle = (TEE_ObjectHandle)TEE_HANDLE_NULL;
	sess->key_handle2 = (TEE_ObjectHandle)TEE_HANDLE_NULL;
	sess->op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;
	return TEE_SUCCESS;
}

static void free_key_handle(TEE_ObjectHandle key_handle)
{
	if (key_handle != (TEE_ObjectHandle)TEE_HANDLE_NULL) {
		TEE_FreeTransientObject(key_handle);
	}
}

static void free_op_handle(TEE_OperationHandle op_handle)
{
	if (op_handle != (TEE_OperationHandle)TEE_HANDLE_NULL) {
		TEE_FreeOperation(op_handle);
	}
}

static void free_identity(uint8_t *id)
{
	if (id != NULL) {
		TEE_Free(id);
	}
}

void crypto_kpp_free_ctx(struct kpp_ctx *ctx)
{

	if (ctx == NULL)
		return;
	
	free_key_handle(ctx->key_handle);
	free_key_handle(ctx->key_handle2);
	free_key_handle(ctx->derived_key_handle);
	free_op_handle(ctx->op_handle);
	free_identity(ctx->initiator_identity);
	free_identity(ctx->responder_identity);

	TEE_MemFill(ctx, 0, (uint32_t)sizeof(*ctx));
	TEE_Free(ctx);
	ctx = NULL;
}

static TEE_Result alloc_key_handle(struct kpp_ctx *ctx, uint32_t key_size, TEE_ObjectHandle *object)
{
	TEE_Result res;

	/* Free potential previous transient object */
	if (*object != (TEE_ObjectHandle)TEE_HANDLE_NULL) {
		TEE_FreeTransientObject(*object);
	}

	res = TEE_AllocateTransientObject(ctx->obj_type, key_size, object);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("algo %d alloc key object failed return 0x%x", ctx->algo, res);
		return res;
	}

	return TEE_SUCCESS;
}

static void ecdh_set_dummy_key(TEE_Attribute attr[5], uint32_t curve, uint32_t key_id)
{
	TEE_InitValueAttribute(&attr[0], TEE_ATTR_ECC_CURVE, curve, 0);	
	TEE_InitRefAttribute(&attr[1], TEE_ATTR_ECC_PRIVATE_VALUE, private_256, (uint32_t)sizeof(private_256));
	TEE_InitRefAttribute(&attr[2], TEE_ATTR_ECC_PUBLIC_VALUE_X, public_x_256, (uint32_t)sizeof(public_x_256));
	TEE_InitRefAttribute(&attr[3], TEE_ATTR_ECC_PUBLIC_VALUE_Y, public_y_256, (uint32_t)sizeof(public_y_256));
	TEE_InitValueAttribute(&attr[4], TEE_ATTR_ECC_KEYID, key_id, 0);

	return;
}

/**
 * @brief set ecdh own keyid data, which is provided by key management module
 *
 * @param[in] ctx: pointer of the struct kpp_ctx
 * @param[in] ownkey: pointer of key id
 * @param[in] ownkey_len: length of key id 
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result ecdh_set_ownkey(struct kpp_ctx *ctx, uint8_t *ownkey, uint32_t ownkey_len)
{
	TEE_Attribute attr[5];
	uint32_t count = 0;
	TEE_Result res;
	uint32_t ownkey_id;
	uint32_t curve;

	if (ctx == NULL || ownkey == NULL || ownkey_len != HSM_KEY_ID_LENGTH)//只支持uint32_t key
		return TEE_ERROR_BAD_PARAMETERS;

	if (TEE_ALG_GET_MAIN_ALG(ctx->algo) != (uint32_t)TEE_MAIN_ALGO_ECDH)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->obj_type != TEE_TYPE_ECDH_KEYPAIR)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ownkey_id = (uint32_t)*((int64_t *)(void *)ownkey);

	res = alloc_key_handle(ctx, ctx->obj_key_size, &ctx->key_handle);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	curve = ctx->curve;
	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));
	ecdh_set_dummy_key(attr, curve, ownkey_id);
	count = 5;

	res = TEE_PopulateTransientObject(ctx->key_handle, attr, count);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("populate key object failed return 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	res = TEE_SetOperationKey(ctx->op_handle, ctx->key_handle);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("set key failed return 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

err:
	return res;
}

static void sm2_set_dummy_key(TEE_Attribute attr[4], uint32_t key_id)
{
	TEE_InitRefAttribute(&attr[0], TEE_ATTR_ECC_PRIVATE_VALUE, private_256, (uint32_t)sizeof(private_256));
	TEE_InitRefAttribute(&attr[1], TEE_ATTR_ECC_PUBLIC_VALUE_X, public_x_256, (uint32_t)sizeof(public_x_256));
	TEE_InitRefAttribute(&attr[2], TEE_ATTR_ECC_PUBLIC_VALUE_Y, public_y_256, (uint32_t)sizeof(public_y_256));
	TEE_InitValueAttribute(&attr[3], TEE_ATTR_ECC_KEYID, key_id, 0);

	return;
}

static TEE_Result sm2_prepare_key(struct kpp_ctx *ctx, TEE_ObjectHandle *object, uint32_t key_id)
{
	TEE_Attribute attr[4];
	uint32_t count = 0;
	TEE_Result res;

	// key1
	res = alloc_key_handle(ctx, ctx->obj_key_size/2U, object);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));
	sm2_set_dummy_key(attr, key_id);
	count = 4;

	res = TEE_PopulateTransientObject(*object, attr, count);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("sm2kep populate key object failed return 0x%x", res);
	}

	return res;
}

static TEE_Result sm2kep_set_ownkey_check(struct kpp_ctx *ctx, uint8_t *ownkey, uint32_t ownkey_len,
															   uint8_t *ownkey2, uint32_t ownkey2_len)
{
	if (ctx == NULL || ownkey == NULL || ownkey2 == NULL || ownkey_len != HSM_KEY_ID_LENGTH || ownkey2_len != HSM_KEY_ID_LENGTH) {
		EMSG("check NULL params fail ctx:%p, ownkey:%p, ownkey2:%p ownkey_len:%d, ownkey2_len:%d", ctx, ownkey, ownkey2, ownkey_len, ownkey2_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (TEE_ALG_GET_MAIN_ALG(ctx->algo) != (uint32_t)TEE_MAIN_ALGO_SM2_KEP) {
		EMSG("algo 0x%x error", ctx->algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (ctx->obj_type != TEE_TYPE_SM2_KEP_KEYPAIR) {
		EMSG("obj_type 0x%x error", ctx->obj_type);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;
}

/**
 * @brief set sm2 keyexchange own keyid data, which is provided by key management module
 *
 * @param[in] ctx: pointer of the struct kpp_ctx
 * @param[in] ownkey: pointer of own key id
 * @param[in] ownkey_len: length of own key id 
 * @param[in] ownkey2: pointer of own ephemeral key id
 * @param[in] ownkey2_len: length of own ephemeral key id 
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result sm2kep_set_ownkey(struct kpp_ctx *ctx, uint8_t *ownkey, uint32_t ownkey_len,
															   uint8_t *ownkey2, uint32_t ownkey2_len)
{
	TEE_Result res;
	uint32_t ownkey_id;
	uint32_t ownkey2_id;

	res = sm2kep_set_ownkey_check(ctx, ownkey, ownkey_len, ownkey2, ownkey2_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ownkey_id = (uint32_t)*((int64_t *)(void *)ownkey);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ownkey2_id = (uint32_t)*((int64_t *)(void *)ownkey2);

	// key1
	res = sm2_prepare_key(ctx, &ctx->key_handle, ownkey_id);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	//key2
	res = sm2_prepare_key(ctx, &ctx->key_handle2, ownkey2_id);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	res = TEE_SetOperationKey2(ctx->op_handle, ctx->key_handle, ctx->key_handle2);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("sm2kep set key failed return 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

err:
	return res;
}

static void x25519_set_dummy_key(TEE_Attribute attr[3], uint32_t key_id)
{
	TEE_InitRefAttribute(&attr[0], TEE_ATTR_X25519_PRIVATE_VALUE, private_256, (uint32_t)sizeof(private_256));
	TEE_InitRefAttribute(&attr[1], TEE_ATTR_X25519_PUBLIC_VALUE, public_x_256, (uint32_t)sizeof(public_x_256));
	TEE_InitValueAttribute(&attr[2], TEE_ATTR_X25519_KEYID, key_id, 0);

	return;
}

static TEE_Result crypto_invalidate_keyid(key_serial_t key_id)
{
	TEE_Result res = TEE_SUCCESS;
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	uint32_t ret_orig = 0;
	TEE_TASessionHandle km_session;
	TEE_Param params[TEE_NUM_PARAMS];
	uint32_t param_types;
	hb_key_desc key_info;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &km_session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("open km pta failed! ret 0x%x ret_orig 0x%x\n", res, ret_orig);
		return res;
	}

	TEE_MemFill(&key_info, 0, (uint32_t)sizeof(hb_key_desc));

	key_info.magic = HB_KM_HEAD_MAGIC;
	key_info.srv.revoke_req.key_id = key_id;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					TEE_PARAM_TYPE_MEMREF_INPUT,
					TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params[0].value.a = HSM_CORE_TYPE_MAIN_A78;
	params[1].memref.buffer = &key_info;
	params[1].memref.size = (uint32_t)sizeof(hb_key_desc);

	res = TEE_InvokeTACommand(km_session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_DEL_KEY, param_types, params, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("delete key failed! ret 0x%x ret_orig 0x%x\n", res, ret_orig);
	}

	TEE_CloseTASession(km_session);

	return res;
}

static TEE_Result crypto_get_keyinfo(key_serial_t key_id, hb_key_info_req *keyinfo)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t ret_orig = 0;
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	TEE_TASessionHandle km_session;
	uint32_t params_types_in;
	TEE_Param params_in[4];
	hb_key_desc key_info;

	if (keyinfo == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params_in, &km_session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("open km pta failed! ret 0x%x ret_orig 0x%x\n", res, ret_orig);
		return res;
	}

	TEE_MemFill(&key_info, 0, (uint32_t)sizeof(hb_key_desc));

	key_info.magic = HB_KM_HEAD_MAGIC;
	key_info.srv.info_req.key_id = key_id;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	params_types_in = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					TEE_PARAM_TYPE_MEMREF_INOUT,
					TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params_in[0].value.a = HSM_CORE_TYPE_MAIN_A78;
	params_in[1].memref.buffer = &key_info;
	params_in[1].memref.size = (uint32_t)sizeof(hb_key_desc);

	res = TEE_InvokeTACommand(km_session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_GET_KEY_INFO, params_types_in, params_in, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("get key info failed! ret 0x%x ret_orig 0x%x\n", res, ret_orig);
		TEE_CloseTASession(km_session);
		return res;
	}

	keyinfo->key_curve = key_info.srv.info_req.key_curve;
	keyinfo->key_type = key_info.srv.info_req.key_type;
	keyinfo->key_bit_len = key_info.srv.info_req.key_bit_len;

	TEE_CloseTASession(km_session);

	return res;
}

static TEE_Result crypto_get_keydata(key_serial_t key_id, hb_key_info_req *keyinfo, uint32_t is_public,
											  uint8_t *rawbuf, uint32_t *rawbufsize)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t ret_orig = 0;
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	TEE_TASessionHandle km_session;
	uint32_t params_types_in;
	TEE_Param params_in[4];
	hb_key_desc key_desc;
	hb_key_export_req *export_req = &key_desc.srv.export_req;

	if (keyinfo == NULL || rawbuf == NULL || rawbufsize == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params_in, &km_session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("open km pta failed! ret 0x%x ret_orig 0x%x\n", res, ret_orig);
		return res;
	}

	TEE_MemFill(&key_desc, 0, (uint32_t)sizeof(hb_key_desc));

	key_desc.magic = HB_KM_HEAD_MAGIC;

	export_req->key_curve = keyinfo->key_curve;
	export_req->key_type = keyinfo->key_type;
	export_req->key_bit_len = keyinfo->key_bit_len;
	export_req->key_id = key_id;

	if(is_public) {
		export_req->key_export_flag |= HB_KF_PORT_PUBKEY;
	} else {
		export_req->key_export_flag &= (~HB_KF_PORT_PUBKEY);
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	params_types_in = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					TEE_PARAM_TYPE_MEMREF_INOUT,
					TEE_PARAM_TYPE_MEMREF_OUTPUT, TEE_PARAM_TYPE_NONE);

	params_in[0].value.a = HSM_CORE_TYPE_MAIN_A78;
	params_in[1].memref.buffer = &key_desc;
	params_in[1].memref.size = (uint32_t)sizeof(hb_key_desc);
	params_in[2].memref.buffer = rawbuf;
	params_in[2].memref.size = *rawbufsize;

	res = TEE_InvokeTACommand(km_session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_EXPORT_KEY, params_types_in, params_in, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("export key id 0x%lx failed! ret 0x%x ret_orig 0x%x\n", key_id, res, ret_orig);
		TEE_CloseTASession(km_session);
		return res;
	}

	*rawbufsize = params_in[2].memref.size;
	TEE_CloseTASession(km_session);

	return res;
}

static TEE_Result crypto_get_key(key_serial_t key_id, uint32_t is_public, uint8_t *keydata, uint32_t *keylen)
{
	TEE_Result res;
	hb_key_info_req key_info = { 0 };

	res = crypto_get_keyinfo(key_id, &key_info);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("get keyid 0x%lx info fail ret 0x%x\n", key_id, res);
		return res;
	}

	res = crypto_get_keydata(key_id, &key_info, is_public, keydata, keylen);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("get keyid 0x%lx data fail ret 0x%x\n", key_id, res);
		return res;
	}

	return res;
}

static TEE_Result x25519_set_key(struct kpp_ctx *ctx, TEE_Attribute attr[3], uint32_t key_id, uint8_t *keydata, uint32_t keylen)
{
	TEE_Result res;
	uint8_t *private_key;

	if (ctx->optee_soft_lib_flag) {
		res = crypto_get_key((key_serial_t)key_id, 0, keydata, &keylen);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (TEE_SUCCESS != res) {
			EMSG("get keyid 0x%x data fail ret 0x%x\n", key_id, res);
			return res;
		}

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		private_key = keydata + TA_KPP_X25519_KEYLEN;

		TEE_InitRefAttribute(&attr[0], TEE_ATTR_X25519_PRIVATE_VALUE, private_key, TA_KPP_X25519_KEYLEN);
		TEE_InitRefAttribute(&attr[1], TEE_ATTR_X25519_PUBLIC_VALUE, public_x_256, (uint32_t)sizeof(public_x_256));
		TEE_InitValueAttribute(&attr[2], TEE_ATTR_X25519_KEYID, key_id, 0);
	} else {
		x25519_set_dummy_key(attr, key_id);
	}

	return TEE_SUCCESS;
}

static void x448_set_dummy_key(TEE_Attribute attr[3], uint32_t key_id)
{
	TEE_InitRefAttribute(&attr[0], TEE_ATTR_X448_PRIVATE_VALUE, x448_448, (uint32_t)sizeof(x448_448));
	TEE_InitRefAttribute(&attr[1], TEE_ATTR_X448_PUBLIC_VALUE, x448_448, (uint32_t)sizeof(x448_448));
	TEE_InitValueAttribute(&attr[2], TEE_ATTR_X448_KEYID, key_id, 0);
}

/**
 * @brief set eddh own keyid data, which is provided by key management module
 *
 * @param[in] ctx: pointer of the struct kpp_ctx
 * @param[in] ownkey: pointer of own key id
 * @param[in] ownkey_len: length of own key id 
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result eddh_set_ownkey(struct kpp_ctx *ctx, uint8_t *ownkey, uint32_t ownkey_len)
{
	TEE_Attribute attr[3];
	uint8_t keydata[TA_KPP_X448_KEYLEN << 1U];	/* max key len */
	uint32_t keylen = TA_KPP_X448_KEYLEN << 1U;
	uint32_t count = 0;
	TEE_Result res;
	uint32_t ownkey_id;
	int main_algo;

	if (ctx == NULL || ownkey == NULL || ownkey_len != HSM_KEY_ID_LENGTH)
		return TEE_ERROR_BAD_PARAMETERS;

	main_algo = (int)TEE_ALG_GET_MAIN_ALG(ctx->algo);

	if (main_algo != TEE_MAIN_ALGO_X25519 && main_algo != TEE_MAIN_ALGO_X448)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->obj_type != TEE_TYPE_X25519_KEYPAIR && ctx->obj_type != TEE_TYPE_X448_KEYPAIR)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ownkey_id = (uint32_t)*((int64_t *)(void *)ownkey);

	res = alloc_key_handle(ctx, ctx->obj_key_size, &ctx->key_handle);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));

	if (main_algo == TEE_MAIN_ALGO_X25519) {
		res = x25519_set_key(ctx, attr, ownkey_id, keydata, keylen);
	} else {
		x448_set_dummy_key(attr, ownkey_id);
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	count = 3;

	res = TEE_PopulateTransientObject(ctx->key_handle, attr, count);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("eddh algo %d populate key object failed return 0x%x", ctx->algo, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	/* Set operation of one key */
	res = TEE_SetOperationKey(ctx->op_handle, ctx->key_handle);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("eddh algo %d set key failed return 0x%x", ctx->algo, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

err:
	return res;
}

/**
 * @brief set key exchange algo's own keyid data, which is provided by key management module
 *
 * @param[in] ctx: pointer of the struct kpp_ctx
 * @param[in] ownkey: pointer of own key id
 * @param[in] ownkey_len: length of own key id 
 * @param[in] ownkey2: pointer of own ephemeral key id, only used by sm2
 * @param[in] ownkey2_len: length of own ephemeral key id, only used by sm2
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result crypto_kpp_set_ownkey(struct kpp_ctx *ctx, uint8_t *ownkey, uint32_t ownkey_len,
															uint8_t *ownkey2, uint32_t ownkey2_len)
{
	TEE_Result res;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (TEE_ALG_GET_MAIN_ALG(ctx->algo) == (uint32_t)TEE_MAIN_ALGO_ECDH) {
		res = ecdh_set_ownkey(ctx, ownkey, ownkey_len);
	}
	else if (TEE_ALG_GET_MAIN_ALG(ctx->algo) == (uint32_t)TEE_MAIN_ALGO_SM2_KEP) {
		res = sm2kep_set_ownkey(ctx, ownkey, ownkey_len, ownkey2, ownkey2_len);
	}
	else if (TEE_ALG_GET_MAIN_ALG(ctx->algo) == (uint32_t)TEE_MAIN_ALGO_X25519 ||
			TEE_ALG_GET_MAIN_ALG(ctx->algo) == (uint32_t)TEE_MAIN_ALGO_X448) {
		res = eddh_set_ownkey(ctx, ownkey, ownkey_len);
	} else {
		res = TEE_ERROR_BAD_PARAMETERS;
		EMSG("unsupport algo 0x%x", ctx->algo);
	}

	return res;
}

TEE_Result crypto_kpp_init(struct kpp_ctx *ctx, uint32_t algo, 
								uint8_t *own_key, uint32_t own_keylen,
								uint8_t *own_ephemeral_key, uint32_t own_ephemeral_keylen)
{
	TEE_Result res;
	uint32_t curve = TEE_CRYPTO_ELEMENT_NONE;
	uint32_t type;
	uint32_t key_size;

	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	switch (algo) {
	case TEE_ALG_ECDH_P256:
		type = TEE_TYPE_ECDH_KEYPAIR;
		curve = TEE_ECC_CURVE_NIST_P256;
		key_size = 256;
		break;
	case TEE_ALG_ECDH_P384:
		type = TEE_TYPE_ECDH_KEYPAIR;
		curve = TEE_ECC_CURVE_NIST_P384;
		key_size = 384;
		break;
	case TEE_ALG_ECDH_P521:
		type = TEE_TYPE_ECDH_KEYPAIR;
		curve = TEE_ECC_CURVE_NIST_P521;
		key_size = 521;
		break;
	case TEE_ALG_SM2_KEP:
		type = TEE_TYPE_SM2_KEP_KEYPAIR;
		curve = TEE_ECC_CURVE_SM2;
		key_size = 512;	/* Two 256-bit keys */
		break;
	case TEE_ALG_X25519:
		type = TEE_TYPE_X25519_KEYPAIR;
		key_size = 256;
		break;
	case TEE_ALG_X448:
		type = TEE_TYPE_X448_KEYPAIR;
		key_size = 448;
		break;
	default:
		return TEE_ERROR_BAD_PARAMETERS;
	}

	ctx->obj_type = type;
	ctx->curve = curve;
	ctx->obj_key_size = key_size;

	ctx->algo = algo;
	ctx->mode = (uint32_t)TEE_MODE_DERIVE;

	algo = ctx->algo|TEE_ALG_HSM_TAG;
	/* Allocate operation */
	res = TEE_AllocateOperation(&ctx->op_handle,
				    algo,
				    ctx->mode,
				    ctx->obj_key_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("kpp init failed to allocate operation 0x%x", res);
		ctx->op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;
	}

  	res = crypto_kpp_set_ownkey(ctx, own_key, own_keylen, own_ephemeral_key, own_ephemeral_keylen);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("kpp init failed to set own key");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	return res;

err:
	if (ctx->op_handle != (TEE_OperationHandle)TEE_HANDLE_NULL) {
		TEE_FreeOperation(ctx->op_handle);
		ctx->op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;
	}
	return res;
}

static TEE_Result crypto_kpp_sm2_param_check(struct kpp_ctx *ctx, uint8_t *peer_eph_key, uint32_t peer_eph_key_len, 
											uint8_t *initiatorid, uint32_t initiatorid_len,
											uint8_t *responderid, uint32_t responderid_len, uint32_t role)
{

	if (ctx == NULL || initiatorid == NULL || responderid == NULL) {
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (TEE_ALG_GET_MAIN_ALG(ctx->algo) != (uint32_t)TEE_MAIN_ALGO_SM2_KEP) {
		EMSG("algo 0x%x error", ctx->algo);
		return TEE_ERROR_BAD_PARAMETERS;
 	}

	if (initiatorid_len > SZ_8K || responderid_len > SZ_8K) {
		EMSG("sm2kep id len %d %d cannot be large than 8K", initiatorid_len, responderid_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (role != SM2_INITIATOR && role != SM2_RESPONDER) {
		EMSG("sm2kep role %d err", role);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (peer_eph_key == NULL || peer_eph_key_len != HSM_KEY_ID_LENGTH) {
		EMSG("sm2kep peer key err: key %p key size %d", peer_eph_key, peer_eph_key_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->peer_ephemeral_key_id = (uint32_t)*((int64_t *)(void *)peer_eph_key);

	return TEE_SUCCESS;
}

static TEE_Result crypto_kpp_sm2_set_initiatorid(struct kpp_ctx *ctx, uint8_t *initiatorid, uint32_t initiatorid_len)
{
	if ((initiatorid != NULL) && (initiatorid_len != 0U)) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ctx->initiator_identity = (uint8_t *)TEE_Malloc(initiatorid_len, TEE_MALLOC_FILL_ZERO);
		if (ctx->initiator_identity == NULL) {
			EMSG("malloc initiator id error len %d", initiatorid_len);
			return TEE_ERROR_OUT_OF_MEMORY;
		}

		TEE_MemMove(ctx->initiator_identity, initiatorid, initiatorid_len);
		ctx->initiator_identity_len = initiatorid_len;
	}
	return TEE_SUCCESS;
}

static TEE_Result crypto_kpp_sm2_set_responderid(struct kpp_ctx *ctx, uint8_t *responderid, uint32_t responderid_len)
{
	if ((responderid != NULL) && (responderid_len != 0U)) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ctx->responder_identity = (uint8_t *)TEE_Malloc(responderid_len, TEE_MALLOC_FILL_ZERO);
		if (ctx->responder_identity == NULL) {
			EMSG("malloc responder id error len %d", responderid_len);
			return TEE_ERROR_OUT_OF_MEMORY;
		}

		TEE_MemMove(ctx->responder_identity, responderid, responderid_len);
		ctx->responder_identity_len = responderid_len;
	}
	return TEE_SUCCESS;
}

TEE_Result crypto_kpp_sm2_set_param(struct kpp_ctx *ctx, uint8_t *peer_eph_key, uint32_t peer_eph_key_len, 
											uint8_t *initiatorid, uint32_t initiatorid_len,
											uint8_t *responderid, uint32_t responderid_len, uint32_t role)
{
	TEE_Result res;

	res = crypto_kpp_sm2_param_check(ctx, peer_eph_key, peer_eph_key_len, initiatorid, initiatorid_len,
										responderid, responderid_len, role);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	ctx->role = role;

	res = crypto_kpp_sm2_set_initiatorid(ctx, initiatorid, initiatorid_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	res = crypto_kpp_sm2_set_responderid(ctx, responderid, responderid_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	return TEE_SUCCESS;
}

/**
 * @brief set ecdh's attribute data for derive opeartion
 *
 * @param[in] ctx: pointer of the struct kpp_ctx
 * @param[in] attr: contain the attribute
 * @param[in] count: count of the attribute
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result ecdh_set_derive_attribute(struct kpp_ctx *ctx, TEE_Attribute *attr, uint32_t *count)
{
	if (ctx == NULL || attr == NULL || count == NULL) {
		return TEE_ERROR_BAD_PARAMETERS;
	}
	
	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	TEE_InitValueAttribute(&attr[*count], TEE_ATTR_ECC_KEYID, ctx->peer_key_id, 0);
	(*count)++;

	return TEE_SUCCESS;
}

static void sm2_set_role_attr(TEE_Attribute attr[1], uint32_t role)
{
	attr[0].attributeID = TEE_ATTR_SM2_KEP_USER;
	attr[0].content.value.a = role;
	/* Not used */
	attr[0].content.value.b = 0;
	return;
}

static void sm2_set_public_dummy_key(TEE_Attribute attr[3], uint32_t key_id)
{
	TEE_InitRefAttribute(&attr[0], TEE_ATTR_ECC_PUBLIC_VALUE_X, public_x_256, (uint32_t)sizeof(public_x_256));
	TEE_InitRefAttribute(&attr[1], TEE_ATTR_ECC_PUBLIC_VALUE_Y, public_y_256, (uint32_t)sizeof(public_y_256));
	TEE_InitValueAttribute(&attr[2], TEE_ATTR_ECC_KEYID, key_id, 0);
	return;
}

static void sm2_set_eph_public_dummy_key(TEE_Attribute attr[3], uint32_t key_id)
{
	TEE_InitRefAttribute(&attr[0], TEE_ATTR_ECC_EPHEMERAL_PUBLIC_VALUE_X, public_x_256, (uint32_t)sizeof(public_x_256));
	TEE_InitRefAttribute(&attr[1], TEE_ATTR_ECC_EPHEMERAL_PUBLIC_VALUE_Y, public_y_256, (uint32_t)sizeof(public_y_256));
	TEE_InitValueAttribute(&attr[2], TEE_ATTR_ECC_EPHEMERAL_PUBLIC_KEYID, key_id, 0);
	return;
}

static void sm2_set_identity_attr(TEE_Attribute attr[2], struct kpp_ctx *ctx)
{
	static const char *sm2_default_id = "1234567812345678";
	uint32_t sm2_default_id_len = 16;

	if (ctx->initiator_identity != NULL) {
		TEE_InitRefAttribute(&attr[0], TEE_ATTR_SM2_ID_INITIATOR, ctx->initiator_identity, 
																	ctx->initiator_identity_len);
	} else {
		TEE_InitRefAttribute(&attr[0], TEE_ATTR_SM2_ID_INITIATOR, sm2_default_id, 
																	sm2_default_id_len);
	}

	if (ctx->responder_identity != NULL) {
		TEE_InitRefAttribute(&attr[1], TEE_ATTR_SM2_ID_RESPONDER, ctx->responder_identity, 
																	ctx->responder_identity_len);
	} else {
		TEE_InitRefAttribute(&attr[1], TEE_ATTR_SM2_ID_RESPONDER, sm2_default_id, 
																	sm2_default_id_len);
	}
	return;
}


/**
 * @brief set sm2-kep's attribute data for derive opeartion
 *
 * @param[in] ctx: pointer of the struct kpp_ctx
 * @param[in] attr: contain the attribute
 * @param[in] count: count of the attribute
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result sm2kep_set_derive_attribute(struct kpp_ctx *ctx, TEE_Attribute *attr, uint32_t *count)
{
	uint32_t attr_count;

	if (ctx == NULL || attr == NULL || count == NULL) {
		return TEE_ERROR_BAD_PARAMETERS;
	}
	
	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	attr_count = *count;

	sm2_set_role_attr(&attr[attr_count], ctx->role);
	attr_count++;

	sm2_set_public_dummy_key(&attr[attr_count], ctx->peer_key_id);
	attr_count += 3U;
	sm2_set_eph_public_dummy_key(&attr[attr_count], ctx->peer_ephemeral_key_id);
	attr_count += 3U;

	sm2_set_identity_attr(&attr[attr_count], ctx);
	attr_count += 2U;

	*count = attr_count;

	return TEE_SUCCESS;
}

static TEE_Result x25519_set_peerkey(struct kpp_ctx *ctx, TEE_Attribute *attr, uint32_t *count, uint8_t *keydata, uint32_t keylen)
{
	TEE_Result res;

	if (ctx->optee_soft_lib_flag) {
		res = crypto_get_key((key_serial_t)ctx->peer_key_id, 1, keydata, &keylen);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (TEE_SUCCESS != res) {
			EMSG("get keyid 0x%x data fail ret 0x%x\n", ctx->peer_key_id, res);
			return res;
		}

		TEE_InitRefAttribute(&attr[*count], TEE_ATTR_X25519_PUBLIC_VALUE, keydata, keylen);
		(*count)++;
	} else {
		TEE_InitValueAttribute(&attr[*count], TEE_ATTR_X25519_KEYID, ctx->peer_key_id, 0);
		(*count)++;
	}

	return TEE_SUCCESS;
}


/**
 * @brief set eddh's attribute data for derive opeartion
 *
 * @param[in] ctx: pointer of the struct kpp_ctx
 * @param[in] attr: contain the attribute
 * @param[in] count: count of the attribute
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result eddh_set_derive_attribute(struct kpp_ctx *ctx, TEE_Attribute *attr, uint32_t *count, uint8_t *keydata, uint32_t keylen)
{

	if (ctx == NULL || attr == NULL || count == NULL) {
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (ctx->algo == TEE_ALG_X25519) {
		return x25519_set_peerkey(ctx, attr, count, keydata, keylen);
	} else if (ctx->algo == TEE_ALG_X448) {
		TEE_InitValueAttribute(&attr[*count], TEE_ATTR_X448_KEYID, ctx->peer_key_id, 0);
		(*count)++;
	} else {
		EMSG("unsupport eddh algo 0x%x", ctx->algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;
}

static TEE_Result crypto_kpp_derive_check(struct kpp_ctx *ctx, uint8_t *peer_key, uint32_t peer_keylen,
									uint8_t *out, uint32_t *out_len)
{
	if (ctx == NULL || peer_key == NULL || out == NULL || out_len == NULL) {
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (TEE_ALG_GET_CLASS(ctx->algo) != (uint32_t)TEE_OPERATION_KEY_DERIVATION)
		return TEE_ERROR_BAD_PARAMETERS;

	if (peer_keylen == HSM_KEY_ID_LENGTH) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ctx->peer_key_id = (uint32_t)*((int64_t *)(void *)peer_key);
	} else {
		EMSG("peer_keylen %d is not support", peer_keylen);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;
}

static TEE_Result crypto_kpp_derive_get_and_invalid_share_key(key_serial_t keyid, uint8_t *out, uint32_t *out_len)
{
	TEE_Result res = 0;

	res = crypto_get_key(keyid, 0, out, out_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("get share key data fail, keyid 0x%lx", keyid);
		(void)crypto_invalidate_keyid(keyid);
		return res;
	}

	res = crypto_invalidate_keyid(keyid);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("invalid keyid 0x%lx fail", keyid);
	}

	return res;
}

TEE_Result crypto_kpp_derive(struct kpp_ctx *ctx, uint8_t *peer_key, uint32_t peer_keylen,
									uint8_t *out, uint32_t *out_len)
{
	TEE_Result res = 0;
	uint32_t key_bitlen;
	TEE_Attribute attr[10];
	uint32_t count = 0;
	uint8_t pubkey_data[TA_KPP_X448_KEYLEN];	/* max public key len */
	uint32_t pubkey_len = TA_KPP_X448_KEYLEN;
	key_serial_t derive_keyid;
	uint32_t derive_keyid_len = (uint32_t)sizeof(derive_keyid);

	res = crypto_kpp_derive_check(ctx, peer_key, peer_keylen, out, out_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	key_bitlen = *out_len << 3;

	res = TEE_AllocateTransientObject(TEE_TYPE_GENERIC_SECRET, key_bitlen, &ctx->derived_key_handle);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("alloc generic secret object failed return 0x%x key bitlen %d", res, key_bitlen);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));

	if (ctx->optee_soft_lib_flag == 0U) {
		TEE_InitValueAttribute(&attr[count], TEE_ATTR_HSM_CRYPTO, 1, 0);
		count++;
	} 
	
	if (TEE_ALG_GET_MAIN_ALG(ctx->algo) == (uint32_t)TEE_MAIN_ALGO_ECDH) {
		res = ecdh_set_derive_attribute(ctx, attr, &count);
	}
	else if (TEE_ALG_GET_MAIN_ALG(ctx->algo) == (uint32_t)TEE_MAIN_ALGO_SM2_KEP) {
		res = sm2kep_set_derive_attribute(ctx, attr, &count);
	}
	else if (TEE_ALG_GET_MAIN_ALG(ctx->algo) == (uint32_t)TEE_MAIN_ALGO_X25519 ||
			TEE_ALG_GET_MAIN_ALG(ctx->algo) == (uint32_t)TEE_MAIN_ALGO_X448) {
		res = eddh_set_derive_attribute(ctx, attr, &count, pubkey_data, pubkey_len);
	} else {
		res = TEE_ERROR_BAD_PARAMETERS;
		EMSG("unsupport kpp algo 0x%x", ctx->algo);
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("kpp set attribute failed with code 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	if (ctx->optee_soft_lib_flag != 0U) {
		TEE_InitValueAttribute(&attr[count], TEE_ATTR_OPTEE_KEYID, 1, 0);
		count++;
	}

	TEE_DeriveKey(ctx->op_handle, attr, count, ctx->derived_key_handle);

 	res = TEE_GetObjectBufferAttribute(ctx->derived_key_handle, TEE_ATTR_SECRET_VALUE, &derive_keyid, &derive_keyid_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("get derived key object buffer failed with code 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	if (derive_keyid_len != sizeof(key_serial_t)) {
		EMSG("check share keyid len %d fail", *out_len);
		return TEE_ERROR_BAD_FORMAT;
	}

	if (ctx->optee_soft_lib_flag != 0U) {
		res = crypto_kpp_derive_get_and_invalid_share_key(derive_keyid, out, out_len);
	} else {
		TEE_MemMove(out, &derive_keyid, derive_keyid_len);
		*out_len = derive_keyid_len;
	}

err:
	return res;
}


