// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file kpp_ta.c
 *
 * @NO{S06E05C06I}
 * @ASIL{B}
 */

#include <inttypes.h>

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>

#include <crypto_ta_api.h>
#include <kpp_ta.h>

/**
 * @brief GP API, creates a new instance of the Trusted Application
 *
 * @return TEE_SUCCESS: success; others: fail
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
 * @return TEE_SUCCESS: success; others: fail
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
	struct kpp_ctx *ctx;
	TEE_Result res;

	/*
	 * Allocate and init ciphering materials for the session.
	 * The address of the structure is used as session ID for
	 * the client.
	 */
	res = crypto_kpp_alloc_ctx(&ctx);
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
	struct kpp_ctx *ctx;

	if (session == NULL)
		return;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct kpp_ctx *)session;

	return crypto_kpp_free_ctx(ctx);
}


/**
 * @NO{S06E05C06U}
 * @ASIL{B}
 * @brief convert IDs from TA API into IDs from OP-TEE
 *
 * @param[in] params pointer to an array of four parameters
 * @param[out] algo OP-TEE ciphering algorithm
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result ta2tee_kpp_param(TEE_Param params[4], uint32_t *algo)
{
	uint32_t param_algo = params[0].value.a;

	switch (param_algo) {
	case TA_ALGO_ECDH_P256:
		*algo = TEE_ALG_ECDH_P256;
		break;
	case TA_ALGO_ECDH_P384:
		*algo = TEE_ALG_ECDH_P384;
		break;
	case TA_ALGO_ECDH_P521:
		*algo = TEE_ALG_ECDH_P521;
		break;
	case TA_ALG_SM2_KEP:
		*algo = TEE_ALG_SM2_KEP;
		break;
	case TA_ALG_X25519:
		*algo = TEE_ALG_X25519;
		break;
	case TA_ALGO_X448:
		*algo = TEE_ALG_X448;
		break;
	default:
		EMSG("kpp invalid ta algo %u", param_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	return TEE_SUCCESS;
}

/**
 * @brief Allocate resources required for the kpp operation
 *
 * @param[in] session pointer of the struct kpp_ctx
 * @param[in] param_types TEE_PARAM_TYPES
 * @param[in] params defined same as TA_KPP_CMD_INIT
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_kpp_init(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct kpp_ctx *ctx;
	TEE_Result res;
	uint32_t algo;
	uint8_t *own_key;
	uint32_t own_keylen;
	uint8_t *own_ephemeral_key;
	uint32_t own_ephemeral_keylen;
	uint32_t optee_flag;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct kpp_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	res = ta2tee_kpp_param(params, &algo);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
		return res;

	optee_flag = params[0].value.b;
	if (optee_flag == OPTEE_SOFT_LIBRARY_FLAG) {
		ctx->optee_soft_lib_flag = 1;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	own_key = params[1].memref.buffer;
	own_keylen = params[1].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	own_ephemeral_key = params[2].memref.buffer;
	own_ephemeral_keylen = params[2].memref.size;

	res = crypto_kpp_init(ctx, algo, own_key, own_keylen, own_ephemeral_key, own_ephemeral_keylen);
	return res;
}

/**
 * @brief Set own identity and friend identity, only for SM2
 *
 * @param[in] session pointer of the struct kpp_ctx
 * @param[in] param_types TEE_PARAM_TYPES
 * @param[in] params defined same as TA_KPP_CMD_SM2_SET_ID
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_kpp_sm2_set_param(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_VALUE_INPUT);
	struct kpp_ctx *ctx;
	TEE_Result res;	
	uint8_t *peer_eph_key;
	uint32_t peer_eph_keylen;
	uint32_t initiatorid_len;
	uint8_t *initiatorid;
	uint32_t responderid_len;
	uint8_t *responderid;
	uint32_t role;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct kpp_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	peer_eph_key = params[0].memref.buffer;
	peer_eph_keylen = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	initiatorid = params[1].memref.buffer;
	initiatorid_len = params[1].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	responderid = params[2].memref.buffer;
	responderid_len = params[2].memref.size;
	role = params[3].value.a;

	res = crypto_kpp_sm2_set_param(ctx, peer_eph_key, peer_eph_keylen, initiatorid, initiatorid_len, responderid, responderid_len, role);
	return res;
}

/**
 * @brief compute the shared secret as defined by the algorithm
 *
 * @param[in] session pointer of the struct kpp_ctx
 * @param[in] param_types TEE_PARAM_TYPES
 * @param[in] params defined same as TA_KPP_CMD_DERIVE
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_kpp_derive(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct kpp_ctx *ctx;
	TEE_Result res;
	uint8_t *peer_key;
	uint32_t peer_keylen;
	uint8_t *derive_key;
	uint32_t *derive_keylen;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct kpp_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	peer_key = params[0].memref.buffer;
	peer_keylen = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	derive_key = params[1].memref.buffer;
	derive_keylen = &params[1].memref.size;

	res = crypto_kpp_derive(ctx, peer_key, peer_keylen, derive_key, derive_keylen);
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
 * @return TEE_SUCCESS: success; others: fail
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
	case TA_KPP_CMD_INIT_KEY:
		return TA_kpp_init(session, param_types, params);
	case TA_KPP_CMD_SM2_SET_PARAM:
		return TA_kpp_sm2_set_param(session, param_types, params);
	case TA_KPP_CMD_DERIVE:
		return TA_kpp_derive(session, param_types, params);
	default:
		EMSG("Command ID 0x%x is not supported", cmd);
		return TEE_ERROR_NOT_SUPPORTED;
	}
}
