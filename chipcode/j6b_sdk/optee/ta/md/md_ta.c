// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file md_ta.c
 *
 * @NO{S06E05C05I}
 * @ASIL{B}
 */

#include <inttypes.h>

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <utee_defines.h>

#include <crypto_ta_api.h>
#include <md_ta.h>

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
	struct md_ctx *ctx;
	TEE_Result res;

	/*
	 * Allocate and init ciphering materials for the session.
	 * The address of the structure is used as session ID for
	 * the client.
	 */
	res = crypto_md_alloc_ctx(&ctx);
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void TA_CloseSessionEntryPoint(void *session)
{
	struct md_ctx *ctx;

	if (session == NULL)
		return;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct md_ctx *)session;

	return crypto_md_free_ctx(ctx);
}

/**
 * @brief Allocate resources required for the md operation nad set key for mac operation
 *
 * @param[in] session pointer of the struct md_ctx
 * @param[in] param_types TEE_PARAM_TYPES
 * @param[in] params defined same as TA_MD_CMD_INIT
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_md_init(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct md_ctx *ctx;
	TEE_Result res;
	uint32_t ta_algo;
	uint32_t algo;
	TEE_OperationMode mode;
	const uint8_t *key;
	uint32_t key_len;
	const uint8_t *iv;
	uint32_t iv_len;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct md_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	ta_algo = params[0].value.a;

	res = ta2tee_md_param(ta_algo, &algo, &mode);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
		return res;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key = params[1].memref.buffer;
	key_len = params[1].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	iv = params[2].memref.buffer;
	iv_len = params[2].memref.size;

	if (mode == TEE_MODE_DIGEST) {
		res = crypto_md_hash_init(ctx, algo);
	} else if (mode == TEE_MODE_MAC) {
		res = crypto_md_mac_init(ctx, algo, key, key_len, iv, iv_len);
	} else {
		EMSG("md init: unsupported mode");
		res = TEE_ERROR_BAD_PARAMETERS;
	}

	return res;
}

/**
 * @brief push the message to be calculated
 *
 * @param[in] session pointer of the struct md_ctx
 * @param[in] param_types TEE_PARAM_TYPES
 * @param[in] params defined same as TA_MD_CMD_UPDATE
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_md_update(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct md_ctx *ctx;
	TEE_Result res;
	const uint8_t *src;
	uint32_t src_len;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct md_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = params[0].memref.buffer;
	src_len = params[0].memref.size;

	if (ctx->mode == (uint32_t)TEE_MODE_DIGEST) {
		res = crypto_md_hash_update(ctx, src, src_len);
	} else if (ctx->mode == (uint32_t)TEE_MODE_MAC) {
		res = crypto_md_mac_update(ctx, src, src_len);
	} else {
		EMSG("md update: unsupported mode");
		res = TEE_ERROR_BAD_PARAMETERS;
	}
	return res;
}


/**
 * @brief retrieve the buffer of the data MAC result of the message
 *
 * @param[in] session pointer of the struct md_ctx
 * @param[in] param_types TEE_PARAM_TYPES
 * @param[in] params defined same as TA_MD_CMD_FINAL
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_md_final(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct md_ctx *ctx;
	TEE_Result res;
	const uint8_t *src;
	uint32_t src_len;
	uint8_t *dst;
	uint32_t *dst_len;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct md_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = params[0].memref.buffer;
	src_len = params[0].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	dst = params[1].memref.buffer;
	dst_len = &params[1].memref.size;

	if (ctx->mode == (uint32_t)TEE_MODE_DIGEST) {
		res = crypto_md_hash_final(ctx, src, src_len, dst, dst_len);
	} else if (ctx->mode == (uint32_t)TEE_MODE_MAC) {
		res = crypto_md_mac_final(ctx, src, src_len, dst, dst_len);
	} else {
		EMSG("md final: unsupported mode");
		res = TEE_ERROR_BAD_PARAMETERS;
	}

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
	case TA_MD_CMD_INIT:
		return TA_md_init(session, param_types, params);
	case TA_MD_CMD_UPDATE:
		return TA_md_update(session, param_types, params);
	case TA_MD_CMD_FINAL:
		return TA_md_final(session, param_types, params);
	default:
		EMSG("Command ID 0x%x is not supported", cmd);
		return TEE_ERROR_NOT_SUPPORTED;
	}
}
