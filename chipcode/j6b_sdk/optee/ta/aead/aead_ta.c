// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file aead_ta.c
 *
 * @NO{S06E05C03U}
 * @ASIL{B}
 */

#include <inttypes.h>

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>

#include <crypto_ta_api.h>
#include <aead_ta.h>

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
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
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
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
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
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
TEE_Result TA_OpenSessionEntryPoint(uint32_t __unused param_types,
					TEE_Param __unused params[4],
					void **session)
{
	struct aead_ctx *ctx;
	TEE_Result res;

	/*
	 * Allocate and init ciphering materials for the session.
	 * The address of the structure is used as session ID for
	 * the client.
	 */
	res = crypto_aead_alloc_ctx(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}
	*session = (void *)ctx;

	return res;
}


/**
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
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void TA_CloseSessionEntryPoint(void *session)
{
	struct aead_ctx *ctx;

	if (session == NULL)
		return;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct aead_ctx *)session;

	return crypto_aead_free_ctx(ctx);
}


/**
 * @brief convert algo and mode from TA API into OP-TEE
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
static TEE_Result ta2tee_aead_param(TEE_Param params[4], uint32_t *algo, TEE_OperationMode *mode)
{
	uint32_t param_mode = params[0].value.a & 0xFFU;
	uint32_t param_algo = params[0].value.a >> 16;

	switch (param_algo) {
	case TA_ALGO_AES_CCM:
		*algo = TEE_ALG_AES_CCM;
		break;
	case TA_ALGO_AES_GCM:
		*algo = TEE_ALG_AES_GCM;
		break;
	case TA_ALGO_SM4_CCM:
		*algo = TEE_ALG_SM4_CCM;
		break;
	case TA_ALGO_SM4_GCM:
		*algo = TEE_ALG_SM4_GCM;
		break;
	default:
		EMSG("unsupported aead ta algo %u", param_algo);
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
		EMSG("unsupported aead ta mode %u", param_mode);
		return TEE_ERROR_BAD_PARAMETERS;
	}
}

/**
 * @brief Allocate resources required for the aead operation
 *
 * @param[in] session: pointer of the struct aead_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_AEAD_CMD_INIT
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_aead_init(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_VALUE_INPUT);
	struct aead_ctx *ctx;
	TEE_Result res;
	uint32_t algo;
	TEE_OperationMode mode;
	const uint8_t *key;
	uint32_t key_len;
	const uint8_t *iv;
	uint32_t iv_len;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct aead_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	res = ta2tee_aead_param(params, &algo, &mode);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
		return res;

	ctx->taglen = params[0].value.b;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key = (const uint8_t *)params[1].memref.buffer;
	key_len = params[1].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	iv = (const uint8_t *)params[2].memref.buffer;
	iv_len = params[2].memref.size;

	ctx->aadlen = params[3].value.a;
	ctx->payloadlen = params[3].value.b;

	ctx->algo = algo;
	ctx->mode = (uint32_t)mode;

	res = crypto_aead_init(ctx, key, key_len, iv, iv_len);
	return res;
}

/**
 * @brief set associated data
 *
 * @param[in] session: pointer of the struct aead_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_AEAD_CMD_SET_AAD
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_aead_setaad(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct aead_ctx *ctx;
	TEE_Result res;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct aead_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	res = crypto_aead_setaad(ctx, params[0].memref.buffer, params[0].memref.size);
	return res;
}

/**
 * @brief set authentication tag, length of the tag for encryption and buffer of the tag for decryption
 *
 * @param[in] session: pointer of the struct aead_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_AEAD_CMD_SET_TAG
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_aead_settag(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct aead_ctx *ctx;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct aead_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return crypto_aead_settag(ctx, params[0].memref.buffer, params[0].memref.size);
}

/**
 * @brief get authentication tag after encryption
 *
 * @param[in] session: pointer of the struct aead_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_AEAD_CMD_GET_TAG
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_aead_gettag(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct aead_ctx *ctx;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct aead_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return crypto_aead_gettag(ctx, params[0].memref.buffer, params[0].memref.size);
}

/**
 * @brief encrypt or decrypt input data
 *
 * @param[in] session: pointer of the struct aead_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_AEAD_CMD_UPDATE_DATA
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_aead_update_data(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct aead_ctx *ctx;
	TEE_Result res;
	const uint8_t *src;
	uint32_t src_len;
	uint8_t *dst;
	uint32_t *dst_len;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct aead_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = (const uint8_t *)params[0].memref.buffer;
	src_len = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	dst = (uint8_t *)params[1].memref.buffer;
	dst_len = &params[1].memref.size;

	res = crypto_aead_update_data(ctx, src, src_len, dst, dst_len);
	
	return res;
}

/**
 * @brief finalize the encrypt operation
 *
 * @param[in] session: pointer of the struct aead_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_AEAD_CMD_ENC_FINAL
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_aead_encrypt_final(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct aead_ctx *ctx;
	TEE_Result res;
	const uint8_t *src;
	uint32_t src_len;
	uint8_t *dst;
	uint32_t *dst_len;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct aead_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = (const uint8_t *)params[0].memref.buffer;
	src_len = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	dst = (uint8_t *)params[1].memref.buffer;
	dst_len = &params[1].memref.size;

	res = crypto_aead_encrypt_final(ctx, src, src_len, dst, dst_len);
	
	return res;
}

/**
 * @brief finalize the decrypt operation
 *
 * @param[in] session: pointer of the struct aead_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_AEAD_CMD_DEC_FINAL
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_aead_decrypt_final(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct aead_ctx *ctx;
	TEE_Result res;
	const uint8_t *src;
	uint32_t src_len;
	uint8_t *dst;
	uint32_t *dst_len;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct aead_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = (const uint8_t *)params[0].memref.buffer;
	src_len = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	dst = (uint8_t *)params[1].memref.buffer;
	dst_len = &params[1].memref.size;

	res = crypto_aead_decrypt_final(ctx, src, src_len, dst, dst_len);
	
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
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
TEE_Result TA_InvokeCommandEntryPoint(void *session,
					uint32_t cmd,
					uint32_t param_types,
					TEE_Param params[4])
{
	switch (cmd) {
	case TA_AEAD_CMD_INIT:
		return TA_aead_init(session, param_types, params);
	case TA_AEAD_CMD_SET_AAD:
		return TA_aead_setaad(session, param_types, params);
	case TA_AEAD_CMD_SET_TAG:
		return TA_aead_settag(session, param_types, params);
	case TA_AEAD_CMD_GET_TAG:
		return TA_aead_gettag(session, param_types, params);
	case TA_AEAD_CMD_UPDATE_DATA:
		return TA_aead_update_data(session, param_types, params);
	case TA_AEAD_CMD_ENC_FINAL:
		return TA_aead_encrypt_final(session, param_types, params);
	case TA_AEAD_CMD_DEC_FINAL:
		return TA_aead_decrypt_final(session, param_types, params);
	default:
		EMSG("Command ID 0x%x is not supported", cmd);
		return TEE_ERROR_NOT_SUPPORTED;
	}
}
