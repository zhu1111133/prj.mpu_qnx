// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file aead_ta_api.c
 *
 * @NO{S06E05C03U}
 * @ASIL{B}
 */

#include <inttypes.h>

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>

#include <crypto_ta_api.h>

TEE_Result crypto_aead_alloc_ctx(struct aead_ctx **ctx)
{
	struct aead_ctx *sess;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sess = (struct aead_ctx *)TEE_Malloc((uint32_t)sizeof(*sess), TEE_MALLOC_FILL_ZERO);
	if (sess == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	*ctx = sess;
	sess->key_handle = (TEE_ObjectHandle)TEE_HANDLE_NULL;
	sess->op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;

	return TEE_SUCCESS;
}

void crypto_aead_free_ctx(struct aead_ctx *ctx)
{
	TEE_OperationHandle op_handle;
	TEE_ObjectHandle key_handle;

	if (ctx == NULL)
		return;

	/* Release the session resources */
	key_handle = ctx->key_handle;
	if (key_handle != (TEE_ObjectHandle)TEE_HANDLE_NULL) {
		TEE_FreeTransientObject(key_handle);
		ctx->key_handle = (TEE_ObjectHandle)TEE_HANDLE_NULL;
	}

	op_handle = ctx->op_handle;
	if (op_handle != (TEE_OperationHandle)TEE_HANDLE_NULL) {
		TEE_FreeOperation(op_handle);
		ctx->op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;
	}

	TEE_MemFill(ctx, 0, (uint32_t)sizeof(*ctx));
	TEE_Free(ctx);
	ctx = NULL;
}

/**
 * @brief set keyid data, which is provided by key management module
 *
 * @param[in] ctx: pointer of the struct aead_ctx
 * @param[in] key: pointer of key id
 * @param[in] key_len: length of key id 
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result crypto_aead_setkey(struct aead_ctx *ctx, const uint8_t *key, uint32_t key_len)
{
	TEE_Attribute attr;
	TEE_Result res;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	/* Free potential previous transient object */
	if (ctx->key_handle != (TEE_ObjectHandle)TEE_HANDLE_NULL)
		TEE_FreeTransientObject(ctx->key_handle);

	TEE_InitRefAttribute(&attr, TEE_ATTR_SECRET_VALUE, key, key_len);
	res = TEE_AllocateTransientObject(ctx->obj_type, ctx->obj_key_size, &ctx->key_handle);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("aead alloc key object failed return 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	res = TEE_PopulateTransientObject(ctx->key_handle, &attr, 1);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("aead populate key object failed return 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	/* Set operation of one key */
	res = TEE_SetOperationKey(ctx->op_handle, ctx->key_handle);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("aead set key failed return 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

err:
	return res;
}

static TEE_Result get_aead_obj(struct aead_ctx *ctx, uint32_t algo)
{
	switch (algo) {
	case TEE_ALG_AES_CCM:
		ctx->obj_type = TEE_TYPE_AES;
		ctx->obj_key_size = 128;
		break;
	case TEE_ALG_AES_GCM:
		ctx->obj_type = TEE_TYPE_AES;
		ctx->obj_key_size = 128;
		break;
	case TEE_ALG_SM4_CCM:
		ctx->obj_type = TEE_TYPE_SM4;
		ctx->obj_key_size = 128;
		break;
	case TEE_ALG_SM4_GCM:
		ctx->obj_type = TEE_TYPE_SM4;
		ctx->obj_key_size = 128;
		break;
	default:
		EMSG("invalid tee algo %u", algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;
}

static TEE_Result crypto_aead_gcm_init_check(uint32_t iv_len, uint32_t tag_len)
{
	if (iv_len != 12U) {
		EMSG("gcm init unsupport iv len %d, should be (12)", iv_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	
	if (tag_len > 16U || tag_len < 12U) {
		EMSG("gcm init unsupport tag len %d, should be (12-16)", tag_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;
}

static TEE_Result crypto_aead_ccm_init_check(uint32_t iv_len, uint32_t tag_len)
{
	if (iv_len > 13U || iv_len < 7U) {
		EMSG("ccm init unsupport iv len %d, should be (7-13)", iv_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	
	if (tag_len != 16U && tag_len != 14U && tag_len != 12U &&
		tag_len != 10U && tag_len != 8U && tag_len != 6U &&
		tag_len != 4U) {
		EMSG("ccm init unsupport iv taglen %d, should be (4,6,8,10,12,14,16)", tag_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;
}

static TEE_Result crypto_aead_init_check(uint32_t algo, uint32_t iv_len, uint32_t tag_len)
{
	TEE_Result res;
	int aead_mode;

	if ((algo == (uint32_t)TEE_ALG_AES_GCM || algo == (uint32_t)TEE_ALG_SM4_GCM)) {
		aead_mode = TA_AEAD_GCM_MODE;
	} else {
		aead_mode = TA_AEAD_CCM_MODE;
	}

	//gcm nonce length: 12, taglen: 12,13,14,15,16
	if (aead_mode == TA_AEAD_GCM_MODE) {
		res = crypto_aead_gcm_init_check(iv_len, tag_len);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
	}

	//ccm nonce length: 7-13, taglen: 4,6,8,10,12,14,16
	if (aead_mode == TA_AEAD_CCM_MODE) {
		res = crypto_aead_ccm_init_check(iv_len, tag_len);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
	}

	res = TEE_SUCCESS;

err:
	return res;
}

static TEE_Result crypto_aead_init_alloc(struct aead_ctx *ctx, uint32_t algo)
{
	TEE_Result res;

	res = get_aead_obj(ctx, algo);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	algo = ctx->algo|TEE_ALG_HSM_TAG;
	/* Allocate operation */
	res = TEE_AllocateOperation(&ctx->op_handle,
					algo,
				    ctx->mode,
				    ctx->obj_key_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("aead init failed to allocate operation");
		ctx->op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;
		return res;
	}

	return TEE_SUCCESS;
}

TEE_Result crypto_aead_init(struct aead_ctx *ctx, const uint8_t *key, uint32_t key_len,
										const uint8_t *iv, uint32_t iv_len)
{
	TEE_Result res;
	uint32_t algo;
	uint32_t tag_len;
	uint32_t aad_len;
	uint32_t payload_len;

	if (ctx == NULL || key == NULL || key_len == 0U || iv == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	algo = ctx->algo;
	tag_len = ctx->taglen;
	aad_len = ctx->aadlen;
	payload_len = ctx->payloadlen;

	if (aad_len > SZ_1K) {
		EMSG("aead len %d can not be larger than 1k\n", aad_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = crypto_aead_init_check(algo, iv_len, tag_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	res = crypto_aead_init_alloc(ctx, algo);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	res = crypto_aead_setkey(ctx, key, key_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("aead init failed to set key");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	res = TEE_AEInit(ctx->op_handle, iv, iv_len, tag_len * 8U, aad_len, payload_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("aead tee init failed 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

err:
	return res;
}

TEE_Result crypto_aead_setaad(struct aead_ctx *ctx, uint8_t *aad, uint32_t aad_len)
{
	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if ((aad == NULL) && (aad_len != 0U)) {
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (aad_len != ctx->aadlen) {
		EMSG("aead set aad len %d not equal with init aadlen %d\n", aad_len, ctx->aadlen);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	TEE_AEUpdateAAD(ctx->op_handle, aad, aad_len);

	return TEE_SUCCESS;
}

TEE_Result crypto_aead_settag(struct aead_ctx *ctx, uint8_t *tag, uint32_t tag_len)
{

	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (tag_len != ctx->taglen) {
		EMSG("aead set tag len %d not equal with init taglen %d\n", tag_len, ctx->taglen);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (ctx->mode == (uint32_t)TEE_MODE_DECRYPT && tag == NULL) {
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (ctx->mode == (uint32_t)TEE_MODE_ENCRYPT) {
		ctx->taglen = tag_len;
	} else if (ctx->mode == (uint32_t)TEE_MODE_DECRYPT) {
		TEE_MemMove(ctx->tag, tag, tag_len);
		ctx->taglen = tag_len;
	} else {
		EMSG("aead unsupport mode %d\n", ctx->mode);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	return TEE_SUCCESS;
}

TEE_Result crypto_aead_gettag(struct aead_ctx *ctx, uint8_t *tag, uint32_t tag_len)
{
	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (ctx->mode != (uint32_t)TEE_MODE_ENCRYPT) {
		EMSG("crypto_aead_gettag talen not support decrypt");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (tag_len != ctx->taglen) {
		EMSG("crypto_aead_gettag talen %d error", tag_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if ((tag_len == 0U) || (tag == NULL))
		return TEE_ERROR_BAD_PARAMETERS;

	DMSG("crypto_aead_gettag mode %d tag %p taglen %d", ctx->mode, tag, tag_len);


	TEE_MemMove(tag, ctx->tag, tag_len);
	return TEE_SUCCESS;
}


TEE_Result crypto_aead_update_data(struct aead_ctx *ctx,
									const uint8_t *src, uint32_t src_len,
									uint8_t *dst, uint32_t *dst_len)
{
	TEE_Result res;

	if (ctx == NULL || src == NULL || src_len == 0U)
		return TEE_ERROR_BAD_PARAMETERS;

	if (dst == NULL || dst_len == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (*dst_len < src_len) {
		EMSG("aead update data bad sizes: in %d, out %d", src_len, *dst_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = TEE_AEUpdate(ctx->op_handle, src, src_len, dst, dst_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("aead tee update data failed return 0x%x", res);
	}
	
	return res;
}

static TEE_Result crypto_aead_final_check(struct aead_ctx *ctx,
										const uint8_t *src, uint32_t src_len,
										uint8_t *dst, uint32_t *dst_len)
{
	if (ctx == NULL || (src == NULL && src_len != 0U) || dst_len == NULL) {
		EMSG("aead final null %p %p %d %p", ctx, src, src_len, dst_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (dst == NULL && (*dst_len != 0U)) {
		EMSG("aead final null %p %d", dst, *dst_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (*dst_len < src_len) {
		EMSG("aead final bad sizes: in %d, out %d", src_len, *dst_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;
}

TEE_Result crypto_aead_encrypt_final(struct aead_ctx *ctx,
										const uint8_t *src, uint32_t src_len,
										uint8_t *dst, uint32_t *dst_len)
{
	TEE_Result res;
	uint32_t taglen;

	res = crypto_aead_final_check(ctx, src, src_len, dst, dst_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("aead encrypt final check fail 0x%x", res);
		return res;
	}

	taglen = ctx->taglen;
	res = TEE_AEEncryptFinal(ctx->op_handle,
							src, src_len,
							dst, dst_len,
							ctx->tag, &ctx->taglen);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("aead tee encrypt final failed return 0x%x", res);
	}
	
	if (taglen != ctx->taglen) {
		EMSG("aead taglen not match %d %d", taglen, ctx->taglen);
		return TEE_ERROR_BAD_STATE;
	}
	return res;
}

TEE_Result crypto_aead_decrypt_final(struct aead_ctx *ctx,
										const uint8_t *src, uint32_t src_len,
										uint8_t *dst, uint32_t *dst_len)
{
	TEE_Result res;

	res = crypto_aead_final_check(ctx, src, src_len, dst, dst_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("aead decrypt final check fail 0x%x", res);
		return res;
	}

	res = TEE_AEDecryptFinal(ctx->op_handle,
							src, src_len,
							dst, dst_len,
							ctx->tag, ctx->taglen);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("aead tee decrypt final failed return 0x%x", res);
	}

	return res;
}

