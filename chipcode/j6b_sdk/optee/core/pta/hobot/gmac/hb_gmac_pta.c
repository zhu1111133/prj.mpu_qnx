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

#include "hb_gmac_pta.h"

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
static TEE_Result pta_gmac_open_session(uint32_t ptypes __unused,
			       TEE_Param par[TEE_NUM_PARAMS] __unused,
			       void **session)
{
	struct gmac_ctx *sess;

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	sess = (struct gmac_ctx *)malloc(sizeof(*sess));
	if (sess == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	memset(sess, 0, sizeof(*sess));
	*session = (void *)sess;
	DMSG("gmac session %p: newly allocated", *session);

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
static void pta_gmac_close_session(void *session)
{
	struct gmac_ctx *sess;

	if (session == NULL)
		return;

	DMSG("gmac session %p: release session", session);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sess = (struct gmac_ctx *)session;

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(sess);
}

/**
 * @brief init sm9 operation, get algo, mode, key params 
 *
 * @param session pointer of the struct gmac_ctx
 * @param param_types TEE_PARAM_TYPES
 * @param params defined same as TA_SM9_CMD_INIT
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result pta_gmac_init(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct gmac_ctx *ctx;
	uint32_t tee_algo;
	uint32_t iv_len;
	uint32_t key_len;

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct gmac_ctx *)session;

	/* Safely get the invocation parameters */
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;
	
	if (params[0].value.a == TA_ALGO_AES_GMAC) {
		tee_algo = TEE_ALG_AES_GMAC;
	} else if (params[0].value.a == TA_ALGO_SM4_GMAC) {
		tee_algo = TEE_ALG_SM4_GMAC;
	} else {		
		EMSG("unsupport algo %d\n", params[0].value.a);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	ctx->algo = tee_algo;
	key_len = params[1].memref.size;
	iv_len = params[2].memref.size;

	//只支持keyid
	if (key_len != HSM_KEY_ID_LENGTH) {
		EMSG("gmac key len %d is not equal with key id len %ld\n", key_len, HSM_KEY_ID_LENGTH);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->keyid = *((int64_t *)params[1].memref.buffer);

	if (iv_len != HSM_GCM_IV_LENGTH) {
		EMSG("gmac iv len %d not support\n", iv_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	memcpy((void *)ctx->iv, params[2].memref.buffer, iv_len);
	ctx->ivlen = iv_len;

	return TEE_SUCCESS;
}

/**
 * @brief Encrypt data
 *
 * @param session pointer of the struct gmac_ctx
 * @param param_types TEE_PARAM_TYPES
 * @param params defined same as TA_SM9_CMD_ENCRYPT
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result pta_gmac_generate(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_MEMREF_INPUT,
						(uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_MEMREF_OUTPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	struct gmac_ctx *ctx;
	TEE_Result ret;
	uint8_t 	*msg;   			/**< pointer to input data */
	uint32_t  	msglen;       		/**< length of input data */
	uint32_t  	pad_msglen;       		/**< length of input data */
	uint8_t 	*mac;         		/**< pointer to ouput data */
	uint32_t  	maclen;      		/**< length of ouput data */

	if (session == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (struct gmac_ctx *)session;

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	msg = (uint8_t *)params[0].memref.buffer;
	pad_msglen = params[0].memref.size;
	msglen = params[1].value.a;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mac = (uint8_t *)params[2].memref.buffer;
	maclen = params[2].memref.size;

	if (msglen > SZ_1M)
		return TEE_ERROR_BAD_PARAMETERS;

	ret = hsm_gmac_generate_oneshot(ctx, msg, pad_msglen, msglen, mac, &maclen);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret == TEE_SUCCESS) {
		params[2].memref.size = maclen;
	}

	return ret;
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
static TEE_Result pta_gmac_invoke_cmd(void *session,
				 			uint32_t cmd, uint32_t ptypes,
				 			TEE_Param params[TEE_NUM_PARAMS])
{
	//DMSG(GMAC_PTA_NAME" command %#"PRIx32" ptypes %#"PRIx32"\n", cmd, ptypes);

	switch (cmd) {
	case TA_GMAC_CMD_INIT:
		return pta_gmac_init(session, ptypes, params);
	case TA_GMAC_CMD_GENERATE:
		return pta_gmac_generate(session, ptypes, params);
	default:
		EMSG("Command ID 0x%x is not supported", cmd);
		return TEE_ERROR_NOT_SUPPORTED;
	}
}

pseudo_ta_register(.uuid = TA_GMAC_UUID, .name = GMAC_PTA_NAME,
		   .flags = PTA_DEFAULT_FLAGS | TA_FLAG_CONCURRENT |
			    TA_FLAG_DEVICE_ENUM,
		   .invoke_command_entry_point = pta_gmac_invoke_cmd,
		   .open_session_entry_point = pta_gmac_open_session,
		   .close_session_entry_point = pta_gmac_close_session);

