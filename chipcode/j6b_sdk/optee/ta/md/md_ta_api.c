// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file md_ta_api.c
 *
 * @NO{S06E05C05U}
 * @ASIL{B}
 */

#include <inttypes.h>
#include <util.h>

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <utee_defines.h>

#include <crypto_ta_api.h>
#include <md_ta.h>

static struct md_algo_table md_algos[] = {
    {TA_ALGO_SHA224,		TEE_ALG_SHA224,		TEE_MODE_DIGEST,	0,	0},
    {TA_ALGO_SHA256,		TEE_ALG_SHA256,		TEE_MODE_DIGEST,	0,	0},
    {TA_ALGO_SHA384,		TEE_ALG_SHA384,		TEE_MODE_DIGEST,	0,	0},
    {TA_ALGO_SHA512,		TEE_ALG_SHA512,		TEE_MODE_DIGEST,	0,	0},
    {TA_ALGO_SHA3_224,		TEE_ALG_SHA3_224,	TEE_MODE_DIGEST,	0,	0},
    {TA_ALGO_SHA3_256,		TEE_ALG_SHA3_256,	TEE_MODE_DIGEST,	0,	0},
    {TA_ALGO_SHA3_384,		TEE_ALG_SHA3_384,	TEE_MODE_DIGEST,	0,	0},
    {TA_ALGO_SHA3_512,		TEE_ALG_SHA3_512,	TEE_MODE_DIGEST,	0,	0},
    {TA_ALGO_SM3,			TEE_ALG_SM3,		TEE_MODE_DIGEST,	0,	0},
    {TA_ALGO_HMAC_SHA224,	TEE_ALG_HMAC_SHA224,	TEE_MODE_MAC,	TEE_TYPE_HMAC_SHA224,	224},
    {TA_ALGO_HMAC_SHA256,	TEE_ALG_HMAC_SHA256,	TEE_MODE_MAC,	TEE_TYPE_HMAC_SHA256,	256},
    {TA_ALGO_HMAC_SHA384,	TEE_ALG_HMAC_SHA384,	TEE_MODE_MAC,	TEE_TYPE_HMAC_SHA384,	384},
    {TA_ALGO_HMAC_SHA512,	TEE_ALG_HMAC_SHA512,	TEE_MODE_MAC,	TEE_TYPE_HMAC_SHA512,	512},
    {TA_ALGO_HMAC_SHA3_224,	TEE_ALG_HMAC_SHA3_224,	TEE_MODE_MAC,	TEE_TYPE_HMAC_SHA3_224,	224},
    {TA_ALGO_HMAC_SHA3_256,	TEE_ALG_HMAC_SHA3_256,	TEE_MODE_MAC,	TEE_TYPE_HMAC_SHA3_256,	256},
    {TA_ALGO_HMAC_SHA3_384,	TEE_ALG_HMAC_SHA3_384,	TEE_MODE_MAC,	TEE_TYPE_HMAC_SHA3_384,	384},
    {TA_ALGO_HMAC_SHA3_512,	TEE_ALG_HMAC_SHA3_512,	TEE_MODE_MAC,	TEE_TYPE_HMAC_SHA3_512,	512},
    {TA_ALGO_HMAC_SM3,		TEE_ALG_HMAC_SM3,		TEE_MODE_MAC,	TEE_TYPE_HMAC_SM3,		256},
    {TA_ALGO_AES_CMAC,		TEE_ALG_AES_CMAC,		TEE_MODE_MAC,	TEE_TYPE_AES,			128},
    {TA_ALGO_SM4_CMAC,		TEE_ALG_SM4_CMAC,		TEE_MODE_MAC,	TEE_TYPE_SM4,			128},
};

/**
 * @NO{S06E05C05U}
 * @ASIL{B}
 * @brief convert algo and mode from TA API into IDs from OP-TEE
 *
 * @param[in] params pointer to an array of four parameters
 * @param[out] algo OP-TEE algorithm
 * @param[out] mode OP-TEE operation mode
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result ta2tee_md_param(uint32_t ta_algo, uint32_t *algo, TEE_OperationMode *mode)
{
	uint32_t i = 0U;

	for (i = 0U; i < ARRAY_SIZE(md_algos); i++) {
		if (ta_algo == md_algos[i].ta_algo) {
			*algo = md_algos[i].tee_algo;
			*mode = md_algos[i].mode;
			return TEE_SUCCESS;
		}
	}

	EMSG("unsupported md ta algo %d", ta_algo);
	return TEE_ERROR_BAD_PARAMETERS;
}

TEE_Result crypto_md_alloc_ctx(struct md_ctx **ctx)
{
	struct md_ctx *sess;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sess = (struct md_ctx *)TEE_Malloc((uint32_t)sizeof(*sess), TEE_MALLOC_FILL_ZERO);
	if (sess == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	*ctx = sess;
	sess->key_handle = (TEE_ObjectHandle)TEE_HANDLE_NULL;
	sess->op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;
	DMSG("aead session %p: newly allocated", *ctx);
	return TEE_SUCCESS;
}

void crypto_md_free_ctx(struct md_ctx *ctx)
{
	TEE_OperationHandle op_handle;
	TEE_ObjectHandle key_handle;

	if (ctx == NULL)
		return;

	key_handle = ctx->key_handle;
	
	/* Release the session resources */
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

TEE_Result crypto_md_hash_init(struct md_ctx *ctx, uint32_t algo)
{
	TEE_Result res;

	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (TEE_ALG_GET_CLASS(algo) != (uint32_t)TEE_OPERATION_DIGEST)
		return TEE_ERROR_BAD_PARAMETERS;

	ctx->algo = algo;
	ctx->mode = (uint32_t)TEE_MODE_DIGEST;
	algo = ctx->algo|TEE_ALG_HSM_TAG;
	/* Allocate operation */
	res = TEE_AllocateOperation(&ctx->op_handle,
				    algo,
				    ctx->mode,
				    0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("hash init failed to allocate operation");
		ctx->op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;
	}

	return res;
}

/**
 * @brief set keyid data, which is provided by key management module
 *
 * @param[in] ctx: pointer of the struct md_ctx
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
static TEE_Result crypto_mac_setkey(struct md_ctx *ctx, const uint8_t *key, uint32_t key_len)
{
	TEE_Attribute attr;
	TEE_Result res;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (TEE_ALG_GET_CLASS(ctx->algo) != (uint32_t)TEE_OPERATION_MAC)
		return TEE_ERROR_BAD_PARAMETERS;

	/* Free potential previous transient object */
	if (ctx->key_handle != (TEE_ObjectHandle)TEE_HANDLE_NULL)
		TEE_FreeTransientObject(ctx->key_handle);

	TEE_InitRefAttribute(&attr, TEE_ATTR_SECRET_VALUE, key, key_len);
	res = TEE_AllocateTransientObject(ctx->obj_type, ctx->obj_key_size, &ctx->key_handle);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("mac alloc key object failed return 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	res = TEE_PopulateTransientObject(ctx->key_handle, &attr, 1);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("mac populate key object failed return 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	/* Set operation of one key */
	res = TEE_SetOperationKey(ctx->op_handle, ctx->key_handle);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("mac set key failed return 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

err:
	return res;
}

static TEE_Result get_mac_obj(struct md_ctx *ctx, uint32_t algo)
{
	uint32_t i = 0U;

	for (i = 0U; i < ARRAY_SIZE(md_algos); i++) {
		if (algo == md_algos[i].tee_algo) {
			ctx->obj_type = md_algos[i].obj_type;
			ctx->obj_key_size = md_algos[i].obj_key_size;
			return TEE_SUCCESS;
		}
	}

	EMSG("unsupported mac algo %d", algo);
	return TEE_ERROR_BAD_PARAMETERS;
}

TEE_Result crypto_md_mac_init(struct md_ctx *ctx, uint32_t algo, 
										const uint8_t *key, uint32_t key_len,
										const uint8_t *iv, uint32_t iv_len)
{
	TEE_Result res;

	if (ctx == NULL || key == NULL || key_len == 0U)
		return TEE_ERROR_BAD_PARAMETERS;

	res = get_mac_obj(ctx, algo);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	ctx->algo = algo;
	ctx->mode = (uint32_t)TEE_MODE_MAC;

	algo = ctx->algo|TEE_ALG_HSM_TAG;
	/* Allocate operation */
	res = TEE_AllocateOperation(&ctx->op_handle,
				    algo,
				    ctx->mode,
				    ctx->obj_key_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("mac init failed to allocate operation errcode 0x%x", res);
		ctx->op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;
		return res;
	}

  	res = crypto_mac_setkey(ctx, key, key_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("mac init failed to set key errcode 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	/* only gmac use iv */
	if (ctx->algo != (uint32_t)TEE_ALG_AES_GMAC && ctx->algo != (uint32_t)TEE_ALG_SM4_GMAC) {
		iv = NULL;
		iv_len = 0;
	}

	TEE_MACInit(ctx->op_handle, iv, iv_len);

err:
	return res;
}

TEE_Result crypto_md_hash_update(struct md_ctx *ctx, const uint8_t *in, uint32_t in_len)
{
	if (ctx == NULL || (in == NULL && in_len != 0U))
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (TEE_ALG_GET_CLASS(ctx->algo) != (uint32_t)TEE_OPERATION_DIGEST)
		return TEE_ERROR_BAD_PARAMETERS;

	TEE_DigestUpdate(ctx->op_handle, in, in_len);

	return TEE_SUCCESS;
}

TEE_Result crypto_md_mac_update(struct md_ctx *ctx, const uint8_t *in, uint32_t in_len)
{
	if (ctx == NULL || (in == NULL && in_len != 0U))
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (TEE_ALG_GET_CLASS(ctx->algo) != (uint32_t)TEE_OPERATION_MAC)
		return TEE_ERROR_BAD_PARAMETERS;

	TEE_MACUpdate(ctx->op_handle, in, in_len);

	return TEE_SUCCESS;
}

TEE_Result crypto_md_hash_final(struct md_ctx *ctx, const uint8_t *in, uint32_t in_len,
 													   uint8_t *out, uint32_t *out_len)
{
	TEE_Result res = 0;

	if (ctx == NULL || out == NULL || out_len == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	/* No data, but size provided isn't valid parameters. */
	if ((in == NULL) && (in_len != 0U))
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (TEE_ALG_GET_CLASS(ctx->algo) != (uint32_t)TEE_OPERATION_DIGEST)
		return TEE_ERROR_BAD_PARAMETERS;

	res = TEE_DigestDoFinal(ctx->op_handle, in, in_len, out, out_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("hash final failed with code 0x%x", res);
		return res;
	}

	return TEE_SUCCESS;
}

TEE_Result crypto_md_mac_final(struct md_ctx *ctx, const uint8_t *in, uint32_t in_len,
 													   uint8_t *out, uint32_t *out_len)
{
	TEE_Result res = 0;

	if (ctx == NULL || out == NULL || out_len == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	/* No data, but size provided isn't valid parameters. */
	if ((in == NULL) && (in_len != 0U))
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (TEE_ALG_GET_CLASS(ctx->algo) != (uint32_t)TEE_OPERATION_MAC)
		return TEE_ERROR_BAD_PARAMETERS;

	res = TEE_MACComputeFinal(ctx->op_handle, in, in_len, out, out_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("mac final failed with code 0x%x", res);
		return res;
	}

	return TEE_SUCCESS;
}

