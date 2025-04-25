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

#include "hb_ecies_pta.h"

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
static TEE_Result pta_ecies_open_session(uint32_t ptypes __unused,
			       TEE_Param par[TEE_NUM_PARAMS] __unused,
			       void **session)
{
	struct ecies_ctx *sess;

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	sess = (struct ecies_ctx *)malloc(sizeof(*sess));
	if (sess == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	memset(sess, 0, sizeof(*sess));
	*session = (void *)sess;
	DMSG("ecies session %p: newly allocated", *session);

	return TEE_SUCCESS;
}

/**
 * @brief close a client session
 *
 * @param[in] session: pointer set by the Trusted Application in the function TA_OpenSessionEntryPoint for this session
 *
 * @retval None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void pta_ecies_close_session(void *session)
{
	struct ecies_ctx *sess;
	uint8_t *kdf_share_info_data;
	uint8_t *hmac_share_info_data;

	if (session == NULL)
		return;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sess = (struct ecies_ctx *)session;

	kdf_share_info_data = sess->kdf_share_info_data;

	if (kdf_share_info_data != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(kdf_share_info_data);
		sess->kdf_share_info_data = NULL;
	}

	hmac_share_info_data = sess->hmac_share_info_data;

	if (hmac_share_info_data != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(hmac_share_info_data);
		sess->hmac_share_info_data = NULL;
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(sess);
}

/**
 * @brief init ecies operation, get algo, mode, key params 
 *
 * @param session pointer of the struct ecies_ctx
 * @param param_types TEE_PARAM_TYPES
 * @param params defined same as TA_SM9_CMD_INIT
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result pta_ecies_init(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct ecies_ctx *ctx;
	uint32_t ta_algo;
	uint32_t tee_algo;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct ecies_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	ta_algo = params[0].value.a;

	if (ta_algo == TA_ALGO_ECIES_P256) {
		tee_algo = TEE_ALG_ECIES_P256;
	} else if (ta_algo == TA_ALGO_ECIES_P384) {
		tee_algo = TEE_ALG_ECIES_P384;		
	} else if (ta_algo == TA_ALGO_ECIES_P521) {
		tee_algo = TEE_ALG_ECIES_P521;
	} else {
		EMSG("unsupport algo %d\n", params[0].value.a);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	ctx->algo = tee_algo;

	if (params[1].memref.buffer == NULL || params[1].memref.size != HSM_KEY_ID_LENGTH) {
		EMSG("check key fail %p %d\n", params[1].memref.buffer, params[1].memref.size);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->keyid = *((int64_t *)params[1].memref.buffer);
	ctx->flag = HSM_ECIES_INIT_DONE;

	return TEE_SUCCESS;
}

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
static TEE_Result pta_ecies_get_hash_type(uint32_t ta_hash_algo, uint32_t *tee_hash_algo)
{
	assert(tee_hash_algo != NULL);

	switch (ta_hash_algo) {
	case TA_ALGO_SHA224:
		*tee_hash_algo = TEE_ALG_SHA224;
		break;
	case TA_ALGO_SHA256:
		*tee_hash_algo = TEE_ALG_SHA256;
		break;
	case TA_ALGO_SHA384:
		*tee_hash_algo = TEE_ALG_SHA384;
		break;
	case TA_ALGO_SHA512:
		*tee_hash_algo = TEE_ALG_SHA512;
		break;
	case TA_ALGO_SM3:
		*tee_hash_algo = TEE_ALG_SM3;
		break;
	case TA_ALGO_SHA3_224:
		*tee_hash_algo = TEE_ALG_SHA3_224;
		break;
	case TA_ALGO_SHA3_256:
		*tee_hash_algo = TEE_ALG_SHA3_256;
		break;
	case TA_ALGO_SHA3_384:
		*tee_hash_algo = TEE_ALG_SHA3_384;
		break;
	case TA_ALGO_SHA3_512:
		*tee_hash_algo = TEE_ALG_SHA3_512;
		break;
	default:
		EMSG("unsupported ta hash algo %u", ta_hash_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	return TEE_SUCCESS;
}

static TEE_Result pta_ecies_check_shareinfo(uint8_t *kdf_share_info_data, uint32_t kdf_share_info_size,
													uint8_t *hmac_share_info_data, uint32_t hmac_share_info_size)
{
	if (((kdf_share_info_data == NULL) && (kdf_share_info_size != 0U)) || 
		((hmac_share_info_data == NULL) && (hmac_share_info_size != 0U))) {
		EMSG("ecies checck share info data fail");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (kdf_share_info_size > SZ_1K || hmac_share_info_size > SZ_1K) {
		EMSG("ecies share info data len is too large");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;
}

static TEE_Result pta_ecies_save_hash_mode(struct ecies_ctx *ctx, TEE_Param *params)
{
	TEE_Result ret;
	uint32_t kdf_hash_mode;
	uint32_t hmac_hash_mode;

	ret = pta_ecies_get_hash_type(params->value.a, &kdf_hash_mode);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("ecise get kdf hash type fail");
		return ret;
	}

	ctx->kdf_hash_mode = kdf_hash_mode;

	ret = pta_ecies_get_hash_type(params->value.b, &hmac_hash_mode);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("ecies get hmac hash type fail");
		return ret;
	}

	ctx->hmac_hash_mode = hmac_hash_mode;

	return TEE_SUCCESS;
}

static TEE_Result pta_ecies_save_shareinfo(struct ecies_ctx *ctx, uint8_t *kdf_share_info_data, uint32_t kdf_share_info_size,
													uint8_t *hmac_share_info_data, uint32_t hmac_share_info_size)
{
	if (kdf_share_info_size) {
		//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		ctx->kdf_share_info_data = (uint8_t *)malloc(kdf_share_info_size);
		if (ctx->kdf_share_info_data == NULL) {
			EMSG("malloc kdf share info data fail");
			return TEE_ERROR_OUT_OF_MEMORY;
		}
		memcpy(ctx->kdf_share_info_data, kdf_share_info_data, kdf_share_info_size);
		ctx->kdf_share_info_len = kdf_share_info_size;
	}

	if (hmac_share_info_size) {
		//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		ctx->hmac_share_info_data = (uint8_t *)malloc(hmac_share_info_size);
		if (ctx->hmac_share_info_data == NULL) {
			EMSG("malloc hmac share info data fail");
			return TEE_ERROR_OUT_OF_MEMORY;
		}
		memcpy(ctx->hmac_share_info_data, hmac_share_info_data, hmac_share_info_size);
		ctx->hmac_share_info_len = hmac_share_info_size;
	}

	return TEE_SUCCESS;
}

static TEE_Result pta_ecies_set_mode(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT);
	struct ecies_ctx *ctx;
	TEE_Result ret;
	uint8_t *kdf_share_info_data;
	uint8_t *hmac_share_info_data;
	uint32_t kdf_share_info_size;
	uint32_t hmac_share_info_size;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct ecies_ctx *)session;

	if (ctx->flag != HSM_ECIES_INIT_DONE) {
		EMSG("ecies should init first");
		return TEE_ERROR_BAD_STATE;
	}

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	kdf_share_info_data = (uint8_t *)params[2].memref.buffer;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	hmac_share_info_data = (uint8_t *)params[3].memref.buffer;
	kdf_share_info_size = params[2].memref.size;
	hmac_share_info_size = params[3].memref.size;

	ret = pta_ecies_check_shareinfo(kdf_share_info_data, kdf_share_info_size, hmac_share_info_data, hmac_share_info_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("ecies check share info fail");
		return ret;
	}

	ret = pta_ecies_save_hash_mode(ctx, &params[0]);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("ecies save hash type fail");
		return ret;
	}

	ctx->hmac_key_len = params[1].value.a;

	ret = pta_ecies_save_shareinfo(ctx, kdf_share_info_data, kdf_share_info_size, hmac_share_info_data, hmac_share_info_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("ecies save share info fail");
		return ret;
	}

	ctx->flag = HSM_ECIES_SET_MODE_DONE;

	return TEE_SUCCESS;
}

/**
 * @brief Encrypt data
 *
 * @param session pointer of the struct ecies_ctx
 * @param param_types TEE_PARAM_TYPES
 * @param params defined same as TA_SM9_CMD_ENCRYPT
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result pta_ecies_encrypt(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct ecies_ctx *ctx;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct ecies_ctx *)session;

	if (ctx->flag != HSM_ECIES_SET_MODE_DONE) {
		EMSG("ecies should set mode");
		return TEE_ERROR_BAD_STATE;
	}

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->src = (uint8_t *)params[0].memref.buffer;
	ctx->srclen = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->dst = (uint8_t *)params[1].memref.buffer;
	ctx->dstlen = &params[1].memref.size;

	return hsm_ecies_encrypt(ctx);
}


/**
 * @brief Decrypt data
 *
 * @param session pointer of the struct ecies_ctx
 * @param param_types TEE_PARAM_TYPES
 * @param params defined same as TA_SM9_CMD_DECRYPT
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result pta_ecies_decrypt(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct ecies_ctx *ctx;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct ecies_ctx *)session;

	if (ctx->flag != HSM_ECIES_SET_MODE_DONE) {
		EMSG("ecies should set mode");
		return TEE_ERROR_BAD_STATE;
	}

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->src = (uint8_t *)params[0].memref.buffer;
	ctx->srclen = params[0].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->dst = (uint8_t *)params[1].memref.buffer;
	ctx->dstlen = &params[1].memref.size;

	return hsm_ecies_decrypt(ctx);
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
static TEE_Result pta_ecies_invoke_cmd(void *session,
				 			uint32_t cmd, uint32_t ptypes,
				 			TEE_Param params[TEE_NUM_PARAMS])
{
	switch (cmd) {
	case TA_ECIES_CMD_INIT:
		return pta_ecies_init(session, ptypes, params);
	case TA_ECIES_CMD_SET_MODE:
		return pta_ecies_set_mode(session, ptypes, params);
	case TA_ECIES_CMD_ENC:
		return pta_ecies_encrypt(session, ptypes, params);
	case TA_ECIES_CMD_DEC:
		return pta_ecies_decrypt(session, ptypes, params);
	default:
		EMSG("Command ID 0x%x is not supported", cmd);
		return TEE_ERROR_NOT_SUPPORTED;
	}
}

pseudo_ta_register(.uuid = TA_ECIES_UUID, .name = ECIES_PTA_NAME,
		   .flags = PTA_DEFAULT_FLAGS | TA_FLAG_CONCURRENT |
			    TA_FLAG_DEVICE_ENUM,
		   .invoke_command_entry_point = pta_ecies_invoke_cmd,
		   .open_session_entry_point = pta_ecies_open_session,
		   .close_session_entry_point = pta_ecies_close_session);

