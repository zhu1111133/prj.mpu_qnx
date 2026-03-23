// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file skcipher_ta.c
 *
 * @NO{S06E05C04I}
 * @ASIL{B}
 */

#include <inttypes.h>

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>

#include <crypto_ta_api.h>
#include <skcipher_ta.h>

/**
 * @brief GP API, creates a new instance of the Trusted Application
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
TEE_Result TA_CreateEntryPoint(void)
{
	/* Nothing to do */
	return TEE_SUCCESS;
}

/**
 * @brief GP API, destroy the instance
 *
 * @retval None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void TA_DestroyEntryPoint(void)
{
	/* Nothing to do */
}

/**
 * @brief GP API, open a session with the Trusted Application
 *
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 * @param[in] session: pointer to a variable that can be filled by the Trusted Application instance
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
TEE_Result TA_OpenSessionEntryPoint(uint32_t __unused param_types,
					TEE_Param __unused params[4],
					void **session)
{
	struct skcipher_ctx *ctx;
	TEE_Result res;

	/*
	 * Allocate and init ciphering materials for the session.
	 * The address of the structure is used as session ID for
	 * the client.
	 */
	res = crypto_skcipher_alloc_ctx(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}
	*session = (void *)ctx;

	return res;
}

/**
 * @NO{S06E05C04U}
 * @brief GP API, close a client session
 *
 * @param[in] session: pointer set by the Trusted Application in the function TA_OpenSessionEntryPoint for this session
 *
 * @retval None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void TA_CloseSessionEntryPoint(void *session)
{
	struct skcipher_ctx *ctx;

	if (session == NULL)
		return;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct skcipher_ctx *)session;

	return crypto_skcipher_free_ctx(ctx);
}

/**
 * @NO{S06E05C04U}
 * @ASIL{B}
 * @brief convert algo amd mode from TA API into OP-TEE
 *
 * @param[in] params pointer to an array of four parameters
 * @param[out] algo OP-TEE ciphering algorithm
 * @param[out] mode OP-TEE operation mode
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result ta2tee_skcipher_param(TEE_Param params[4], uint32_t *algo, TEE_OperationMode *mode)
{
	uint32_t param_algo = params[0].value.a;
	uint32_t param_mode = params[0].value.b;

	switch (param_algo) {
	case TA_ALGO_AES_ECB:
		*algo = TEE_ALG_AES_ECB_NOPAD;
		break;
	case TA_ALGO_AES_CBC:
		*algo = TEE_ALG_AES_CBC_NOPAD;
		break;
	case TA_ALGO_AES_CFB:
		*algo = TEE_ALG_AES_CFB;
		break;
	case TA_ALGO_AES_OFB:
		*algo = TEE_ALG_AES_OFB;
		break;
	case TA_ALGO_AES_CTR:
		*algo = TEE_ALG_AES_CTR;
		break;
	case TA_ALGO_AES_XTS:
		*algo = TEE_ALG_AES_XTS;
		break;
	case TA_ALGO_SM4_ECB:
		*algo = TEE_ALG_SM4_ECB_NOPAD;
		break;
	case TA_ALGO_SM4_CBC:
		*algo = TEE_ALG_SM4_CBC_NOPAD;
		break;
	case TA_ALGO_SM4_CFB:
		*algo = TEE_ALG_SM4_CFB;
		break;
	case TA_ALGO_SM4_OFB:
		*algo = TEE_ALG_SM4_OFB;
		break;
	case TA_ALGO_SM4_CTR:
		*algo = TEE_ALG_SM4_CTR;
		break;
	case TA_ALGO_SM4_XTS:
		*algo = TEE_ALG_SM4_XTS;
		break;
	default:
		EMSG("unsupported skcipher ta algo %u", param_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	switch (param_mode) {
	case EN_MODE_ENCRYPT:
		*mode = TEE_MODE_ENCRYPT;
		return TEE_SUCCESS;
	case EN_MODE_DECRYPT:
		*mode = TEE_MODE_DECRYPT;
		return TEE_SUCCESS;
	default:
		EMSG("unsupported skcipher ta mode %u", param_mode);
		return TEE_ERROR_BAD_PARAMETERS;
	}
}

#define MAX_KEYID_SLOT 200u

/**
 * @NO{S06E05C04U}
 * @brief Change keyid info
 *
 * @param[inout] key: pointer of the keyid
 * @param[in] key_len: keyid lenth
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result crypto_add_magic_to_keyid(uint8_t *key, uint32_t __unused key_len)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	TEE_PropSetHandle h = TEE_HANDLE_NULL;
	TEE_Identity id = { };

	res = TEE_AllocatePropertyEnumerator(&h);
	if (res)
		return TEE_ERROR_STORAGE_NO_SPACE;

	TEE_StartPropertyEnumerator(h, TEE_PROPSET_CURRENT_CLIENT);

	res = TEE_GetPropertyAsIdentity(h, NULL, &id);
	if (res) {
		TEE_FreePropertyEnumerator(h);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (id.login != TEE_LOGIN_TRUSTED_APP) {
		if (*(int64_t *)(void *)key < MAX_KEYID_SLOT) {
			*(int64_t *)(void *)key = *(int64_t *)(void *)key + 2 * MAX_KEYID_SLOT;
		}
	}

	TEE_FreePropertyEnumerator(h);

	return res;
}

/**
 * @brief Allocate resources required for the skcipher operation
 *
 * @param[in] session: pointer of the struct skcipher_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_SKCIPHER_CMD_INIT
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_skcipher_init(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct skcipher_ctx *ctx;
	TEE_Result res;
	uint32_t algo;
	TEE_OperationMode mode;
	uint8_t *key;
	uint32_t key_len;
	const uint8_t *iv;
	uint32_t iv_len;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct skcipher_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	res = ta2tee_skcipher_param(params, &algo, &mode);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
		return res;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key = params[1].memref.buffer;
	key_len = params[1].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	iv = params[2].memref.buffer;
	iv_len = params[2].memref.size;

	res = crypto_add_magic_to_keyid(key, key_len);
	if (res != TEE_SUCCESS) {
		return res;
	}

	res = crypto_skcipher_init(ctx, algo, mode, key, key_len, iv, iv_len);
	return res;
}

/**
 * @brief encrypt or decrypt input data
 *
 * @param[in] session pointer of the struct skcipher_ctx
 * @param[in] param_types TEE_PARAM_TYPES
 * @param[in] params defined same as TA_SKCIPHER_CMD_UPDATE
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_skcipher_update(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct skcipher_ctx *ctx;
	TEE_Result res;
	const uint8_t *src;
	uint32_t src_len;
	uint8_t *dst;
	uint32_t *dst_len;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct skcipher_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = params[0].memref.buffer;
	src_len = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	dst = params[1].memref.buffer;
	dst_len = &params[1].memref.size;

	res = crypto_skcipher_update(ctx, src, src_len, dst, dst_len);
	
	return res;
}

/**
 * @brief finalize the cipher operation
 *
 * @param[in] session pointer of the struct skcipher_ctx
 * @param[in] param_types TEE_PARAM_TYPES
 * @param[in] params defined same as TA_SKCIPHER_CMD_FINAL
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_skcipher_final(void *session, uint32_t param_types, TEE_Param __unused params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct skcipher_ctx *ctx;
	TEE_Result res;
	const uint8_t *src;
	uint32_t src_len;
	uint8_t *dst;
	uint32_t *dst_len;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct skcipher_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = params[0].memref.buffer;
	src_len = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	dst = params[1].memref.buffer;
	dst_len = &params[1].memref.size;

	res = crypto_skcipher_final(ctx, src, src_len, dst, dst_len);
	
	return res;
}

/**
 * @brief GP API, client invokes a command within the given session
 *
 * @param[in] session: value of the void* opaque data pointer set by the Trusted Application in the function TA_OpenSessionEntryPoint
 * @param[in] cmd: Trusted Application-specific code that identifies the command to be invoked
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
TEE_Result TA_InvokeCommandEntryPoint(void *session,
					uint32_t cmd,
					uint32_t param_types,
					TEE_Param params[4])
{
	switch (cmd) {
	case TA_SKCIPHER_CMD_INIT:
		return TA_skcipher_init(session, param_types, params);
	case TA_SKCIPHER_CMD_UPDATE:
		return TA_skcipher_update(session, param_types, params);
	case TA_SKCIPHER_CMD_FINAL:
		return TA_skcipher_final(session, param_types, params);
	default:
		EMSG("Command ID 0x%x is not supported", cmd);
		return TEE_ERROR_NOT_SUPPORTED;
	}
}
