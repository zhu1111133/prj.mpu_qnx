// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file skcipher_ta_api.c
 *
 * @NO{S06E05C04U}
 * @ASIL{B}
 */

#include <inttypes.h>
#include <util.h>

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>

#include <crypto_ta_api.h>
#include <skcipher_ta.h>

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct skcipher_algo_table skcipher_algos[] = {
    {TEE_ALG_AES_ECB_NOPAD,		TEE_TYPE_AES,	128},
    {TEE_ALG_AES_CBC_NOPAD,		TEE_TYPE_AES,	128},
    {TEE_ALG_AES_CFB,			TEE_TYPE_AES,	128},
    {TEE_ALG_AES_OFB,			TEE_TYPE_AES,	128},
    {TEE_ALG_AES_CTR,			TEE_TYPE_AES,	128},
    {TEE_ALG_AES_XTS,			TEE_TYPE_AES,	128},
    {TEE_ALG_SM4_ECB_NOPAD,		TEE_TYPE_SM4,	128},
    {TEE_ALG_SM4_CBC_NOPAD,		TEE_TYPE_SM4,	128},
    {TEE_ALG_SM4_CFB,			TEE_TYPE_SM4,	128},
    {TEE_ALG_SM4_OFB,			TEE_TYPE_SM4,	128},
    {TEE_ALG_SM4_CTR,			TEE_TYPE_SM4,	128},
    {TEE_ALG_SM4_XTS,			TEE_TYPE_SM4,	128},
};

TEE_Result crypto_skcipher_alloc_ctx(struct skcipher_ctx **ctx)
{
	struct skcipher_ctx *sess;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sess = (struct skcipher_ctx *)TEE_Malloc((uint32_t)sizeof(*sess), TEE_MALLOC_FILL_ZERO);
	if (sess == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	*ctx = sess;
	sess->key_handle = (TEE_ObjectHandle)TEE_HANDLE_NULL;
	sess->key_handle2 = (TEE_ObjectHandle)TEE_HANDLE_NULL;
	sess->op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;
	DMSG("skcipher session %p: newly allocated", *ctx);
	return TEE_SUCCESS;
}

void crypto_skcipher_free_ctx(struct skcipher_ctx *ctx)
{
	TEE_OperationHandle op_handle;
	TEE_OperationHandle null_op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;
	TEE_ObjectHandle key_handle1;
	TEE_ObjectHandle key_handle2;
	TEE_ObjectHandle null_key_handle = (TEE_ObjectHandle)TEE_HANDLE_NULL;

	if (ctx == NULL)
		return;

	key_handle1 = ctx->key_handle;

	/* Release the session resources */
	if (key_handle1 != null_key_handle) {
		TEE_FreeTransientObject(key_handle1);
		ctx->key_handle = null_key_handle;
	}

	key_handle2 = ctx->key_handle2;
	if (key_handle2 != null_key_handle) {
		TEE_FreeTransientObject(key_handle2);
		ctx->key_handle2 = null_key_handle;
	}

	op_handle = ctx->op_handle;
	if (op_handle != null_op_handle) {
		TEE_FreeOperation(op_handle);
		ctx->op_handle = null_op_handle;
	}

	TEE_MemFill(ctx, 0, (uint32_t)sizeof(*ctx));
	TEE_Free(ctx);
	ctx = NULL;
}

static TEE_Result crypto_skcipher_set_xtskey(struct skcipher_ctx *ctx, const uint8_t *key2, uint32_t key2_len)
{
	TEE_Attribute attr;
	TEE_Result res;

	/* Free potential previous transient object */
	if (ctx->key_handle2 != (TEE_ObjectHandle)TEE_HANDLE_NULL)
		TEE_FreeTransientObject(ctx->key_handle2);

	/* key 2 */
	TEE_InitRefAttribute(&attr, TEE_ATTR_SECRET_VALUE, key2, key2_len);
	res = TEE_AllocateTransientObject(ctx->obj_type, ctx->obj_key_size, &ctx->key_handle2);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("skcipher alloc object for key2 failed return 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	res = TEE_PopulateTransientObject(ctx->key_handle2, &attr, 1);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("skcipher populate object for key2 failed return 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	
	/* Set operation of two keys */
	res = TEE_SetOperationKey2(ctx->op_handle, ctx->key_handle, ctx->key_handle2);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("skcipher set 2 keys failed return 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

err:
	return res;
}

/**
 * @brief set keyid data, which is provided by key management module
 *
 * @param[in] ctx: pointer of the struct skcipher_ctx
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
static TEE_Result crypto_skcipher_setkey(struct skcipher_ctx *ctx, const uint8_t *key, uint32_t key_len)
{
	TEE_Attribute attr;
	TEE_Result res;
	uint32_t key1_sz;
	const uint8_t *key1;
	uint32_t key2_sz = 0U;
	const uint8_t *key2 = NULL;
	uint32_t algo;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	algo = ctx->algo;

	if (algo == (uint32_t)TEE_ALG_AES_XTS || algo == TEE_ALG_SM4_XTS) {
		key_len = key_len / 2U;
	
		key1 = key;
		key1_sz = key_len;

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		key2 = key + key1_sz;
		key2_sz = key_len;
	} else {
		key1 = key;
		key1_sz = key_len;
	}

	//ctx->key_size = key_len;

	//print_buf_U8(key1, key1_sz, "crypto_skcipher_setkey key1");

	/* key 1 */
	/* Free potential previous transient object */
	if (ctx->key_handle != (TEE_ObjectHandle)TEE_HANDLE_NULL)
		TEE_FreeTransientObject(ctx->key_handle);

	TEE_InitRefAttribute(&attr, TEE_ATTR_SECRET_VALUE, key1, key1_sz);
	res = TEE_AllocateTransientObject(ctx->obj_type, ctx->obj_key_size, &ctx->key_handle);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("skcipher alloc object for key1 failed return 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	res = TEE_PopulateTransientObject(ctx->key_handle, &attr, 1);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("skcipher populate object for key1 failed return 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	if (algo == (uint32_t)TEE_ALG_AES_XTS || algo == TEE_ALG_SM4_XTS) {
		res = crypto_skcipher_set_xtskey(ctx, key2, key2_sz);
	} else {
		/* Set operation of one key */
		res = TEE_SetOperationKey(ctx->op_handle, ctx->key_handle);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("skcipher set key failed return 0x%x", res);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
	}

err:
	return res;
}

static TEE_Result get_skcipher_obj(struct skcipher_ctx *ctx, uint32_t algo)
{
	uint32_t i = 0U;

	for (i = 0U; i < ARRAY_SIZE(skcipher_algos); i++) {
		if (algo == skcipher_algos[i].tee_algo) {
			ctx->obj_type = skcipher_algos[i].obj_type;
			ctx->obj_key_size = skcipher_algos[i].obj_key_size;
			return TEE_SUCCESS;
		}
	}

	EMSG("unsupported skcipher algo %d", algo);
	return TEE_ERROR_BAD_PARAMETERS;
}

static TEE_Result crypto_skcipher_init_check(struct skcipher_ctx *ctx, uint32_t algo, TEE_OperationMode mode,
										const uint8_t *key, uint32_t key_len,
										const uint8_t *iv, uint32_t iv_len)
{
	if (ctx == NULL || key == NULL || key_len == 0U) {
		EMSG("check params fail ctx:%p key:%p key_len:%d", ctx, key, key_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (algo != (uint32_t)TEE_ALG_AES_ECB_NOPAD && algo != (uint32_t)TEE_ALG_SM4_ECB_NOPAD &&
		(iv == NULL || iv_len != AES_BLOCK_SIZE)) {
		EMSG("check iv fail iv:%p ivlen:%d", iv, iv_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	ctx->algo = algo;
	ctx->mode = (uint32_t)mode;

	return TEE_SUCCESS;
}

TEE_Result crypto_skcipher_init(struct skcipher_ctx *ctx, uint32_t algo, TEE_OperationMode mode, 
										const uint8_t *key, uint32_t key_len,
										const uint8_t *iv, uint32_t iv_len)
{
	TEE_Result res;

	res = crypto_skcipher_init_check(ctx, algo, mode, key, key_len, iv, iv_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	res = get_skcipher_obj(ctx, algo);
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
		EMSG("skcipher init failed to allocate operation");
		return res;
	}

  	res = crypto_skcipher_setkey(ctx, key, key_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("skcipher init failed to set key");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	/*
	 * Init cipher operation with the initialization vector.
	 */
	TEE_CipherInit(ctx->op_handle, iv, iv_len);

	return res;

err:
	if (ctx->op_handle != (TEE_OperationHandle)TEE_HANDLE_NULL) {
		TEE_FreeOperation(ctx->op_handle);
		ctx->op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;
	}
	return res;
}

TEE_Result crypto_skcipher_update(struct skcipher_ctx *ctx, 
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len)
{
	if (ctx == NULL || src == NULL || src_len == 0U)
		return TEE_ERROR_BAD_PARAMETERS;

	if (dst == NULL || dst_len == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (*dst_len < src_len) {
		EMSG("skcipher update bad sizes: in %d, out %d", src_len, *dst_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	/*
	 * Process ciphering operation on provided buffers
	 */
	return TEE_CipherUpdate(ctx->op_handle, src, src_len, dst, dst_len);
}

TEE_Result crypto_skcipher_final(struct skcipher_ctx *ctx, 
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len)
{
	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (src == NULL && src_len != 0U)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	return TEE_CipherDoFinal(ctx->op_handle, src, src_len, dst, dst_len);
}

