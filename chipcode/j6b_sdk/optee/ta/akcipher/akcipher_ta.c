// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file akcipher_ta.c
 *
 * @NO{S06E05C02I}
 * @ASIL{B}
 */

#include <inttypes.h>

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>

#include <crypto_ta_api.h>
#include <akcipher_ta.h>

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
	struct akcipher_ctx *ctx;
	TEE_Result res;

	/*
	 * Allocate and init ciphering materials for the session.
	 * The address of the structure is used as session ID for
	 * the client.
	 */
	res = crypto_akcipher_alloc_ctx(&ctx);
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
	struct akcipher_ctx *ctx;

	if (session == NULL)
		return;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct akcipher_ctx *)session;

	return crypto_akcipher_free_ctx(ctx);
}


/**
 * @NO{S06E05C02U}
 * @ASIL{B}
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
static TEE_Result ta2tee_akcipher_param(TEE_Param params[4], uint32_t *algo, TEE_OperationMode *mode)
{
	uint32_t param_algo = params[0].value.a;
	uint32_t param_mode = params[0].value.b;
	int i;

	for (i = 0; i < akcipher_algo_count; i++) {
		if (akcipher_algos[i].ta_algo == param_algo) {
			*algo = akcipher_algos[i].tee_algo;
			break;
		}
	}

	if (i == akcipher_algo_count) {
		EMSG("unsupported akcipher ta algo %u", param_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	switch (param_mode) {
	case EN_MODE_ENCRYPT:
		*mode = TEE_MODE_ENCRYPT;
		return TEE_SUCCESS;
	case EN_MODE_DECRYPT:
		*mode = TEE_MODE_DECRYPT;
		return TEE_SUCCESS;
	case EN_MODE_SIGN:
		*mode = TEE_MODE_SIGN;
		return TEE_SUCCESS;
	case EN_MODE_VERIFY:
		*mode = TEE_MODE_VERIFY;
		return TEE_SUCCESS;
	default:
		EMSG("unsupported akcipher ta mode %u", param_mode);
		return TEE_ERROR_BAD_PARAMETERS;
	}

}

/**
 * @brief Allocate resources required for the akcipher operation
 *
 * @param[in] session: pointer of the struct akcipher_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_AKCIPHER_CMD_INIT
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */ 
static TEE_Result TA_akcipher_init(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct akcipher_ctx *ctx;
	TEE_Result res;
	uint32_t algo = TEE_ALG_RSAES_PKCS1_V1_5;
	TEE_OperationMode mode;
	uint8_t *key;
	uint32_t key_len;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct akcipher_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	ctx->ree_algo = params[0].value.a;

	res = ta2tee_akcipher_param(params, &algo, &mode);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key = (uint8_t *)params[1].memref.buffer;
	key_len = params[1].memref.size;

	res = crypto_akcipher_init(ctx, algo, mode, key, key_len);

	return res;
}


/**
 * @brief set some optional or mandatory params for akcipher algo 
 *
 * @param[in] session: pointer of the struct akcipher_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_AKCIPHER_CMD_SET_PARAMS
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_rsa_oaep_encrypt(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *src;
	uint32_t src_len;
	uint8_t *dst;
	uint32_t *dst_len;
	const uint8_t *label = NULL;
	uint32_t label_len = 0;

	/* have optional label */
	/*if (param_types == TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE)) {
		label = params[0].memref.buffer;
		label_len = params[0].memref.size;
	} else if (param_types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE)) {
		return TEE_ERROR_BAD_PARAMETERS;
	}*/

	if (param_types != TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
										(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
										(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
										(uint32_t)TEE_PARAM_TYPE_NONE)) {
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	label = (const uint8_t *)params[0].memref.buffer;
	label_len = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = (const uint8_t *)params[1].memref.buffer;
	src_len = params[1].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	dst = (uint8_t *)params[2].memref.buffer;
	dst_len = &params[2].memref.size;

	return crypto_rsa_oaep_encrypt(ctx, label, label_len, src, src_len, dst, dst_len);
}

static TEE_Result TA_rsa_pkcsv1_5_encrypt(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *src;
	uint32_t src_len;
	uint8_t *dst;
	uint32_t *dst_len;

	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = (const uint8_t *)params[0].memref.buffer;
	src_len = params[0].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	dst = (uint8_t *)params[1].memref.buffer;
	dst_len = &params[1].memref.size;

	return crypto_rsa_pkcsv1_5_encrypt(ctx, src, src_len, dst, dst_len);
}

static TEE_Result TA_sm2_pke_encrypt(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *src;
	uint32_t src_len;
	uint8_t *dst;
	uint32_t *dst_len;

	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = (const uint8_t *)params[0].memref.buffer;
	src_len = params[0].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	dst = (uint8_t *)params[1].memref.buffer;
	dst_len = &params[1].memref.size;

	return crypto_sm2_pke_encrypt(ctx, src, src_len, dst, dst_len);
}

/**
 * @brief encrypt data
 *
 * @param[in] session: pointer of the struct akcipher_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_AKCIPHER_CMD_ENC
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_akcipher_encrypt(void *session, uint32_t param_types, TEE_Param params[4])
{
	struct akcipher_ctx *ctx;
	TEE_Result res;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct akcipher_ctx *)session;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (ctx->tee_algo == (uint32_t)TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA256 ||
		ctx->tee_algo == (uint32_t)TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA384 ||
		ctx->tee_algo == (uint32_t)TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA512) {
		res = TA_rsa_oaep_encrypt(ctx, param_types, params);
	} else if (ctx->tee_algo == (uint32_t)TEE_ALG_RSAES_PKCS1_V1_5) {
		res = TA_rsa_pkcsv1_5_encrypt(ctx, param_types, params);
	} else if (ctx->tee_algo == (uint32_t)TEE_ALG_SM2_PKE) {
		res = TA_sm2_pke_encrypt(ctx, param_types, params);
	} else {
		res = TEE_ERROR_NOT_SUPPORTED;
	}

	return res;
}

/**
 * @brief set some optional or mandatory params for akcipher algo 
 *
 * @param[in] session: pointer of the struct akcipher_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_AKCIPHER_CMD_SET_PARAMS
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_rsa_oaep_decrypt(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *src;
	uint32_t src_len;
	uint8_t *dst;
	uint32_t *dst_len;
	const uint8_t *label;
	uint32_t label_len;

	/* have optional label */
	/*if (param_types == TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE)) {
		label = params[0].memref.buffer;
		label_len = params[0].memref.size;
	} else if (param_types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE)) {
		return TEE_ERROR_BAD_PARAMETERS;
	}*/

	if (param_types != TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
										(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
										(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
										(uint32_t)TEE_PARAM_TYPE_NONE)) {
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	label = (const uint8_t *)params[0].memref.buffer;
	label_len = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = (const uint8_t *)params[1].memref.buffer;
	src_len = params[1].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	dst = (uint8_t *)params[2].memref.buffer;
	dst_len = &params[2].memref.size;

	return crypto_rsa_oaep_decrypt(ctx, label, label_len, src, src_len, dst, dst_len);
}

static TEE_Result TA_rsa_pkcsv1_5_decrypt(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *src;
	uint32_t src_len;
	uint8_t *dst;
	uint32_t *dst_len;

	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = (const uint8_t *)params[0].memref.buffer;
	src_len = params[0].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	dst = (uint8_t *)params[1].memref.buffer;
	dst_len = &params[1].memref.size;

	return crypto_rsa_pkcsv1_5_decrypt(ctx, src, src_len, dst, dst_len);
}

static TEE_Result TA_sm2_pke_decrypt(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *src;
	uint32_t src_len;
	uint8_t *dst;
	uint32_t *dst_len;

	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = (const uint8_t *)params[0].memref.buffer;
	src_len = params[0].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	dst = (uint8_t *)params[1].memref.buffer;
	dst_len = &params[1].memref.size;

	return crypto_sm2_pke_decrypt(ctx, src, src_len, dst, dst_len);
}

/**
 * @brief descrypt data
 *
 * @param[in] session: pointer of the struct akcipher_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_AKCIPHER_CMD_DEC
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_akcipher_decrypt(void *session, uint32_t param_types, TEE_Param params[4])
{
	struct akcipher_ctx *ctx;
	TEE_Result res;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct akcipher_ctx *)session;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (ctx->tee_algo == (uint32_t)TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA256 ||
		ctx->tee_algo == (uint32_t)TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA384 ||
		ctx->tee_algo == (uint32_t)TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA512) {
		res = TA_rsa_oaep_decrypt(ctx, param_types, params);
	} else if (ctx->tee_algo == (uint32_t)TEE_ALG_RSAES_PKCS1_V1_5) {
		res = TA_rsa_pkcsv1_5_decrypt(ctx, param_types, params);
	} else if (ctx->tee_algo == (uint32_t)TEE_ALG_SM2_PKE) {
		res = TA_sm2_pke_decrypt(ctx, param_types, params);
	} else {
		res = TEE_ERROR_NOT_SUPPORTED;
	}

	return res;
}

static TEE_Result TA_rsa_pkcsv1_5_sign(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *msg;
	uint32_t msg_len;
	uint8_t *sig;
	uint32_t *sig_len;

	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	msg = (const uint8_t *)params[0].memref.buffer;
	msg_len = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sig = (uint8_t *)params[1].memref.buffer;
	sig_len = &params[1].memref.size;

	return crypto_rsa_pkcsv1_5_sign(ctx, msg, msg_len, sig, sig_len);
}

static TEE_Result TA_rsa_pss_sign(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *msg;
	uint32_t msg_len;
	uint8_t *sig;
	uint32_t *sig_len;
	int32_t salt_len;

	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	salt_len = (int32_t)params[0].value.a;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	msg = (const uint8_t *)params[1].memref.buffer;
	msg_len = params[1].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sig = (uint8_t *)params[2].memref.buffer;
	sig_len = &params[2].memref.size;

	return crypto_rsa_pss_sign(ctx, salt_len, msg, msg_len, sig, sig_len);
}

static TEE_Result TA_sm2_dsa_sign(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *msg;
	uint32_t msg_len;
	uint8_t *sig;
	uint32_t *sig_len;
	const uint8_t *id;
	uint32_t id_len;

	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	id = (const uint8_t *)params[0].memref.buffer;
	id_len = params[0].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	msg = (const uint8_t *)params[1].memref.buffer;
	msg_len = params[1].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sig = (uint8_t *)params[2].memref.buffer;
	sig_len = &params[2].memref.size;

	return crypto_sm2_dsa_sign(ctx, id, id_len, msg, msg_len, sig, sig_len);
}

static TEE_Result TA_ecdsa_sign(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *msg;
	uint32_t msg_len;
	uint8_t *sig;
	uint32_t *sig_len;

	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	if (param_types != exp_param_types) {
		EMSG("ecdsa sign param_types not match");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	msg = (const uint8_t *)params[0].memref.buffer;
	msg_len = params[0].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sig = (uint8_t *)params[1].memref.buffer;
	sig_len = &params[1].memref.size;

	return crypto_ecdsa_sign(ctx, msg, msg_len, sig, sig_len);
}

static TEE_Result TA_eddsa_sign(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *msg;
	uint32_t msg_len;
	uint8_t *sig;
	uint32_t *sig_len;
	uint32_t ph_flag;
	const uint8_t *context;
	uint32_t context_len;

	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT);
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	ph_flag = params[0].value.a;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	context = (const uint8_t *)params[1].memref.buffer;
	context_len = params[1].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	msg = (const uint8_t *)params[2].memref.buffer;
	msg_len = params[2].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sig = (uint8_t *)params[3].memref.buffer;
	sig_len = &params[3].memref.size;

	return crypto_eddsa_sign(ctx, ph_flag, context, context_len, msg, msg_len, sig, sig_len);
}

/**
 * @brief generate the signature of the plain data
 *
 * @param[in] session: pointer of the struct akcipher_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_AKCIPHER_CMD_SIGN
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_akcipher_sign(void *session, uint32_t param_types, TEE_Param params[4])
{
	struct akcipher_ctx *ctx;
	TEE_Result res;
	int algo;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct akcipher_ctx *)session;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	algo = (int)ctx->tee_algo;

	if (algo == TEE_ALG_RSASSA_PKCS1_V1_5_SHA256 ||
		algo == TEE_ALG_RSASSA_PKCS1_V1_5_SHA384 ||
		algo == TEE_ALG_RSASSA_PKCS1_V1_5_SHA512) {
		res = TA_rsa_pkcsv1_5_sign(ctx, param_types, params);
	} else if (algo == TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA256 ||
		algo == TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA384 ||
		algo == TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA512) {
		res = TA_rsa_pss_sign(ctx, param_types, params);
	} else if (algo == TEE_ALG_SM2_DSA_SM3) {
		res = TA_sm2_dsa_sign(ctx, param_types, params);
	} else if (algo == TEE_ALG_ECDSA_P256 ||
		algo == TEE_ALG_ECDSA_P384 ||
		algo == TEE_ALG_ECDSA_P521) {
		res = TA_ecdsa_sign(ctx, param_types, params);
	} else if (algo == TEE_ALG_ED25519 ||
		algo == TEE_ALG_ED448) {
		res = TA_eddsa_sign(ctx, param_types, params);
	} else {
		res = TEE_ERROR_NOT_SUPPORTED;
	}

	return res;
}

static TEE_Result TA_rsa_pkcsv1_5_verify(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *msg;
	uint32_t msg_len;
	const uint8_t *sig;
	uint32_t sig_len;

	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	msg = (const uint8_t *)params[0].memref.buffer;
	msg_len = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sig = (const uint8_t *)params[1].memref.buffer;
	sig_len = params[1].memref.size;

	return crypto_rsa_pkcsv1_5_verify(ctx, msg, msg_len, sig, sig_len);
}

static TEE_Result TA_rsa_pss_verify(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *msg;
	uint32_t msg_len;
	const uint8_t *sig;
	uint32_t sig_len;
	uint32_t salt_len;

	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	salt_len = params[0].value.a;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	msg = (const uint8_t *)params[1].memref.buffer;
	msg_len = params[1].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sig = (const uint8_t *)params[2].memref.buffer;
	sig_len = params[2].memref.size;

	return crypto_rsa_pss_verify(ctx, salt_len, msg, msg_len, sig, sig_len);
}

static TEE_Result TA_sm2_dsa_verify(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *msg;
	uint32_t msg_len;
	const uint8_t *sig;
	uint32_t sig_len;
	const uint8_t *id;
	uint32_t id_len;

	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	id = (const uint8_t *)params[0].memref.buffer;
	id_len = params[0].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	msg = (const uint8_t *)params[1].memref.buffer;
	msg_len = params[1].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sig = (const uint8_t *)params[2].memref.buffer;
	sig_len = params[2].memref.size;
	//print_buf_U8(id, id_len, "TA_sm2_dsa_verify id");

	return crypto_sm2_dsa_verify(ctx, id, id_len, msg, msg_len, sig, sig_len);
}

static TEE_Result TA_ecdsa_verify(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *msg;
	uint32_t msg_len;
	const uint8_t *sig;
	uint32_t sig_len;

	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	msg = (const uint8_t *)params[0].memref.buffer;
	msg_len = params[0].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sig = (const uint8_t *)params[1].memref.buffer;
	sig_len = params[1].memref.size;

	return crypto_ecdsa_verify(ctx, msg, msg_len, sig, sig_len);
}

static TEE_Result TA_eddsa_verify(struct akcipher_ctx *ctx, uint32_t param_types, TEE_Param params[4])
{
	const uint8_t *msg;
	uint32_t msg_len;
	const uint8_t *sig;
	uint32_t sig_len;
	uint32_t ph_flag;
	const uint8_t *context;
	uint32_t context_len;

	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT);
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	ph_flag = params[0].value.a;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	context = (const uint8_t *)params[1].memref.buffer;
	context_len = params[1].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	msg = (const uint8_t *)params[2].memref.buffer;
	msg_len = params[2].memref.size;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sig = (const uint8_t *)params[3].memref.buffer;
	sig_len = params[3].memref.size;

	return crypto_eddsa_verify(ctx, ph_flag, context, context_len, msg, msg_len, sig, sig_len);
}

/**
 * @brief verify signature of the plain message is valid or not
 *
 * @param[in] session: pointer of the struct akcipher_ctx
 * @param[in] param_types: types of the four parameters
 * @param[in] params: defined same as TA_AKCIPHER_CMD_VERIFY
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_akcipher_verify(void *session, uint32_t param_types, TEE_Param params[4])
{
	struct akcipher_ctx *ctx;
	TEE_Result res;
	int algo;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct akcipher_ctx *)session;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	algo = (int)ctx->tee_algo;

	if (algo == TEE_ALG_RSASSA_PKCS1_V1_5_SHA256 ||
		algo == TEE_ALG_RSASSA_PKCS1_V1_5_SHA384 ||
		algo == TEE_ALG_RSASSA_PKCS1_V1_5_SHA512) {
		res = TA_rsa_pkcsv1_5_verify(ctx, param_types, params);
	} else if (algo == TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA256 ||
		algo == TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA384 ||
		algo == TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA512) {
		res = TA_rsa_pss_verify(ctx, param_types, params);
	} else if (algo == TEE_ALG_SM2_DSA_SM3) {
		res = TA_sm2_dsa_verify(ctx, param_types, params);
	} else if (algo == TEE_ALG_ECDSA_P256 ||
		algo == TEE_ALG_ECDSA_P384 ||
		algo == TEE_ALG_ECDSA_P521) {
		res = TA_ecdsa_verify(ctx, param_types, params);
	} else if (algo == TEE_ALG_ED25519 ||
		algo == TEE_ALG_ED448) {
		res = TA_eddsa_verify(ctx, param_types, params);
	} else {
		res = TEE_ERROR_NOT_SUPPORTED;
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
TEE_Result TA_InvokeCommandEntryPoint(void *session, uint32_t cmd,
				      uint32_t param_types,
				      TEE_Param params[TEE_NUM_PARAMS])
{
	switch (cmd) {
	case TA_AKCIPHER_CMD_INIT:
		return TA_akcipher_init(session, param_types, params);
	case TA_AKCIPHER_CMD_ENC:
		return TA_akcipher_encrypt(session, param_types, params);
	case TA_AKCIPHER_CMD_DEC:
		return TA_akcipher_decrypt(session, param_types, params);
	case TA_AKCIPHER_CMD_SIGN:
		return TA_akcipher_sign(session, param_types, params);
	case TA_AKCIPHER_CMD_VERIFY:
		return TA_akcipher_verify(session, param_types, params);
	default:
		EMSG("Command ID %#" PRIx32 " is not supported", cmd);
		return TEE_ERROR_NOT_SUPPORTED;
	}
}
