/*
 *  Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 */

/**
 * @file hb_sm9_pta.c
 *
 * @NO{S06E05C11I}
 * @ASIL{B}
 */

#include <kernel/pseudo_ta.h>
#include <trace.h>
#include <string.h>
#include <hsm_crypto_drv.h>
#include <hsm_interface.h>

#include "hb_sm9_pta.h"

/**
 * @brief open a session with the PTA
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
static TEE_Result pta_sm9_open_session(uint32_t ptypes __unused,
			       TEE_Param par[TEE_NUM_PARAMS] __unused,
			       void **session)
{
	struct sm9_ctx *sess;

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	sess = (struct sm9_ctx *)malloc(sizeof(*sess));
	if (sess == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	memset(sess, 0, sizeof(*sess));
	*session = (void *)sess;
	DMSG("sm9 session %p: newly allocated", *session);

	return TEE_SUCCESS;
}


/**
 * @brief close a client session
 *
 * @param[in] pSessionContext: pointer set by the Trusted Application in the function TA_OpenSessionEntryPoint for this session
 *
 * @retval None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void pta_sm9_close_session(void *pSessionContext)
{
	struct sm9_ctx *sess;
	uint8_t *id;
	uint8_t *peer_id;

	if (pSessionContext == NULL)
		return;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sess = (struct sm9_ctx *)pSessionContext;

	id = sess->id;
	if (id != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(id);
		sess->id = NULL;
	}

	peer_id = sess->peer_id;
	if (peer_id != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(peer_id);
		sess->peer_id = NULL;
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(sess);
}

static TEE_Result pta_sm9_init_check(struct sm9_ctx *ctx)
{
	uint32_t algo = ctx->algo;
	uint32_t mode = ctx->mode;

	if (algo == TA_ALGO_SM9_PKE) {
		if (mode != EN_MODE_ENCRYPT && mode != EN_MODE_DECRYPT) {
			EMSG("unsupport mode %d(algo %d)\n", mode, algo);
			return TEE_ERROR_BAD_PARAMETERS;
		}
	} else if (algo == TA_ALGO_SM9_DSA) {
		if (mode != EN_MODE_SIGN && mode != EN_MODE_VERIFY) {
			EMSG("unsupport mode %d(algo %d)\n", mode, algo);
			return TEE_ERROR_BAD_PARAMETERS;
		}
	} else if (algo == TA_ALGO_SM9_KEP) {
		if (mode != EN_MODE_DERIVE) {
			EMSG("unsupport mode %d(algo %d)\n", mode, algo);
			return TEE_ERROR_BAD_PARAMETERS;
		}
	} else {
		EMSG("unsupport algo %d\n", algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;
}

static TEE_Result pta_sm9_init_key(struct sm9_ctx *ctx, uint8_t *masker_key, uint32_t master_key_len)
{
	if (masker_key == NULL || master_key_len != HSM_KEY_ID_LENGTH) {
		EMSG("check master key fail %p %d\n", masker_key, master_key_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->master_keyid = *((int64_t *)(void *)masker_key);

	return TEE_SUCCESS;
}

static TEE_Result pta_sm9_init_id(struct sm9_ctx *ctx, uint8_t *id, uint32_t idlen)
{
	if (idlen >= SZ_8K || idlen == 0U || id == NULL) {
		EMSG("sm9 id error");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	ctx->id = (uint8_t *)malloc(idlen);
	if (ctx->id == NULL) {
		EMSG("sm9 malloc id data len %d fail", idlen);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	memcpy(ctx->id, id, idlen);
	ctx->idlen = idlen;

	return TEE_SUCCESS;
}

/**
 * @brief init sm9 operation, get algo, mode, key params 
 *
 * @param session pointer of the struct sm9_ctx
 * @param param_types TEE_PARAM_TYPES
 * @param params defined same as TA_SM9_CMD_INIT
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result pta_sm9_init(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct sm9_ctx *ctx;
	uint8_t *masker_key;
	uint32_t master_key_len;
	uint8_t *id;
	uint32_t idlen;
	TEE_Result ret;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct sm9_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	ctx->algo = params[0].value.a;
	ctx->mode = params[0].value.b;

	ret = pta_sm9_init_check(ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		return ret;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	masker_key = (uint8_t *)params[1].memref.buffer;
	master_key_len = params[1].memref.size;

	ret = pta_sm9_init_key(ctx, masker_key, master_key_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		return ret;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	id = (uint8_t *)params[2].memref.buffer;
	idlen = params[2].memref.size;

	ret = pta_sm9_init_id(ctx, id, idlen);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		return ret;
	}

	return TEE_SUCCESS;
}

/**
 * @brief Encrypt data
 *
 * @param session pointer of the struct sm9_ctx
 * @param param_types TEE_PARAM_TYPES
 * @param params defined same as TA_SM9_CMD_ENCRYPT
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result pta_sm9_encrypt(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct sm9_ctx *ctx;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct sm9_ctx *)session;

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->src = (uint8_t *)params[0].memref.buffer;
	ctx->srclen = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->dst = (uint8_t *)params[1].memref.buffer;
	ctx->dstlen = &params[1].memref.size;

	return hsm_sm9_encrypt(ctx);
}


/**
 * @brief Decrypt data
 *
 * @param session pointer of the struct sm9_ctx
 * @param param_types TEE_PARAM_TYPES
 * @param params defined same as TA_SM9_CMD_DECRYPT
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result pta_sm9_decrypt(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct sm9_ctx *ctx;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct sm9_ctx *)session;

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->src = (uint8_t *)params[0].memref.buffer;
	ctx->srclen = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->dst = (uint8_t *)params[1].memref.buffer;
	ctx->dstlen = &params[1].memref.size;

	return hsm_sm9_decrypt(ctx);
}

/**
 * @brief generate the signature of the plain message
 *
 * @param session pointer of the struct sm9_ctx
 * @param param_types TEE_PARAM_TYPES
 * @param params defined same as TA_SM9_CMD_SIGN
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result pta_sm9_sign(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct sm9_ctx *ctx;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct sm9_ctx *)session;

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->src = (uint8_t *)params[0].memref.buffer;
	ctx->srclen = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->dst = (uint8_t *)params[1].memref.buffer;
	ctx->dstlen = &params[1].memref.size;

	return hsm_sm9_sign(ctx);
}

/**
 * @brief verify signature of the plain message is valid or not
 *
 * @param session pointer of the struct sm9_ctx
 * @param param_types TEE_PARAM_TYPES
 * @param params defined same as TA_SM9_CMD_VERIFY
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result pta_sm9_verify(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct sm9_ctx *ctx;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct sm9_ctx *)session;

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->src = (uint8_t *)params[0].memref.buffer;
	ctx->srclen = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->dst = (uint8_t *)params[1].memref.buffer;
	ctx->dstlen = &params[1].memref.size;

	return hsm_sm9_verify(ctx);
}

static TEE_Result pta_sm9_set_peer_id(struct sm9_ctx *ctx, uint8_t *peer_id, uint32_t peer_idlen)
{
	if (peer_idlen >= SZ_8K || peer_idlen == 0U || peer_id == NULL) {
		EMSG("sm9 peer id error");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	ctx->peer_id = (uint8_t *)malloc(peer_idlen);
	if (ctx->peer_id == NULL) {
		EMSG("sm9 malloc peer id data len 0x%x fail", peer_idlen);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	memcpy(ctx->peer_id, peer_id, peer_idlen);
	ctx->peer_idlen = peer_idlen;

	return TEE_SUCCESS;
}

/**
 * @brief set the mecessary params for sm9 kep operation
 *
 * @param session pointer of the struct sm9_ctx
 * @param param_types TEE_PARAM_TYPES
 * @param params defined same as TA_SM9_CMD_SET_KEYEXCHANGE_PARAM
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result pta_sm9_set_kpp_params(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT);
	struct sm9_ctx *ctx;
	uint8_t *peer_id;
	uint32_t peer_idlen;
	void *own_eph_key_data;
	uint32_t own_eph_key_len;
	void *peer_eph_key_data;
	uint32_t peer_eph_key_len;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct sm9_ctx *)session;

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	ctx->role = params[0].value.a;
	if (ctx->role != (uint32_t)ROLE_INITIATOR && ctx->role != (uint32_t)ROLE_RESPONDER) {
		EMSG("sm9 kpp role %d error", ctx->role);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	own_eph_key_data = params[2].memref.buffer;
	own_eph_key_len = params[2].memref.size;
	peer_eph_key_data = params[3].memref.buffer;
	peer_eph_key_len = params[3].memref.size;

	if (own_eph_key_data == NULL || peer_eph_key_data == NULL) {
		EMSG("sm9 eph key id error %p %p", own_eph_key_data, peer_eph_key_data);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if ((own_eph_key_len != HSM_KEY_ID_LENGTH) || (peer_eph_key_len != HSM_KEY_ID_LENGTH)){
		EMSG("sm9 check key len error %d %d", own_eph_key_len, peer_eph_key_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->own_eph_keyid = *((int64_t *)own_eph_key_data);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->peer_eph_keyid = *((int64_t *)peer_eph_key_data);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	peer_id = (uint8_t *)params[1].memref.buffer;
	peer_idlen = params[1].memref.size;

	return pta_sm9_set_peer_id(ctx, peer_id, peer_idlen);
}

/**
 * @brief compute the shared secret as defined by the algorithm
 *
 * @param session pointer of the struct kpp_ctx
 * @param param_types TEE_PARAM_TYPES
 * @param params defined same as TA_KPP_CMD_DERIVE
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result pta_sm9_keyexchange(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct sm9_ctx *ctx;
	TEE_Result res;
	uint8_t *derive_key;
	uint32_t *derive_keylen;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct sm9_ctx *)session;

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	derive_key = (uint8_t *)params[0].memref.buffer;
	derive_keylen = &params[0].memref.size;

	res = hsm_sm9_keyexchange(ctx, derive_key, derive_keylen);
	return res;
}

/**
 * @brief GP API, client invokes a command within the given session
 *
 * @param[in] session: value of the void* opaque data pointer set by the Trusted Application in the function TA_OpenSessionEntryPoint
 * @param[in] cmd: Trusted Application-specific code that identifies the command to be invoked
 * @param[in] ptypes: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result pta_sm9_invoke_cmd(void *session,
				 			uint32_t cmd, uint32_t ptypes,
				 			TEE_Param params[TEE_NUM_PARAMS])
{
	switch (cmd) {
	case TA_SM9_CMD_INIT:
		return pta_sm9_init(session, ptypes, params);
	case TA_SM9_CMD_ENCRYPT:
		return pta_sm9_encrypt(session, ptypes, params);
	case TA_SM9_CMD_DECRYPT:
		return pta_sm9_decrypt(session, ptypes, params);
	case TA_SM9_CMD_SIGN:
		return pta_sm9_sign(session, ptypes, params);
	case TA_SM9_CMD_VERIFY:
		return pta_sm9_verify(session, ptypes, params);
	case TA_SM9_CMD_SET_KEYEXCHANGE_PARAM:
		return pta_sm9_set_kpp_params(session, ptypes, params);
	case TA_SM9_CMD_KEYEXCHANGE:
		return pta_sm9_keyexchange(session, ptypes, params);
	default:
		EMSG("Command ID 0x%x is not supported", cmd);
		return TEE_ERROR_NOT_SUPPORTED;
	}
}

pseudo_ta_register(.uuid = TA_SM9_UUID, .name = SM9_PTA_NAME,
		   .flags = PTA_DEFAULT_FLAGS | TA_FLAG_CONCURRENT,
		   .invoke_command_entry_point = pta_sm9_invoke_cmd,
		   .open_session_entry_point = pta_sm9_open_session,
		   .close_session_entry_point = pta_sm9_close_session);

