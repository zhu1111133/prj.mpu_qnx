//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file hb_crypto_sm9.c
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */
#include <crypto_ta.h>
#include <hb_crypto.h>
#include <hb_crypto_internal.h>

static TEEC_Result gmac_prepare_tee_session(struct hb_crypto_st *context)
{
	TEEC_UUID uuid = TA_GMAC_UUID;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL) {
		Log_Error("gmac prepare tee session check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &context->ctx);
	if (res != TEEC_SUCCESS) {
		Log_Error("gmac init tee context failed with code 0x%x\n", res);
		return res;
	}

	/* Open a session with the TA */
	res = TEEC_OpenSession(&context->ctx, &context->sess, &uuid,
			       TEEC_LOGIN_PUBLIC, NULL, NULL, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("gmac open tee session failed with code 0x%x origin 0x%x\n", res, origin);
		return res;
	}

	return res;
}

static void gmac_terminate_tee_session(struct hb_crypto_st *context)
{
	if (context == NULL)
		return;

	TEEC_CloseSession(&context->sess);
	TEEC_FinalizeContext(&context->ctx);
}

static TEEC_Result gmac_init(struct hb_crypto_st *context, hb_gmac_config *config)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL || config == NULL) {
		Log_Error("gmac init check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT, (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 				(uint32_t)TEEC_MEMREF_TEMP_INPUT, (uint32_t)TEEC_NONE);

	op.params[0].value.a = config->algo;
	op.params[1].tmpref.buffer = (void *)config->key;
	op.params[1].tmpref.size = config->keylen;
	op.params[2].tmpref.buffer = (void *)config->iv;
	op.params[2].tmpref.size = config->ivlen;

	res = TEEC_InvokeCommand(&context->sess, TA_GMAC_CMD_INIT, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("gmac init failed 0x%x origin 0x%x\n", res, origin);
	}

	return res;
}

static TEEC_Result gmac_request(struct hb_crypto_st *context, uint8_t *message, size_t message_size, size_t actual_size,
									uint8_t *mac, size_t *mac_len)
{
	TEEC_Result res;
	TEEC_Operation op;
	uint32_t err_origin;

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT, (uint32_t)TEEC_VALUE_INPUT, 
									(uint32_t)TEEC_MEMREF_TEMP_OUTPUT, (uint32_t)TEEC_NONE);

	op.params[0].tmpref.buffer = (void *)message;
	op.params[0].tmpref.size = message_size;
	op.params[1].value.a = (uint32_t)actual_size;
	op.params[2].tmpref.buffer = mac;
	op.params[2].tmpref.size = *mac_len;

	res = TEEC_InvokeCommand(&context->sess, TA_GMAC_CMD_GENERATE, &op, &err_origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("gmac failed 0x%x origin 0x%x\n", res, err_origin);
		return res;
	}

	*mac_len = op.params[2].tmpref.size;

	return TEEC_SUCCESS;
}

static TEEC_Result gmac_one_shot(struct hb_crypto_st *context,
									 uint8_t *message, size_t msg_len,
									 uint8_t *mac, size_t *mac_len)
{
	TEEC_Result res;
	size_t gmac_len;
	size_t pad_size;
	uint8_t *pad_message = NULL;

	if (*mac_len >= HSM_GMAC_LENGTH) {
		gmac_len = HSM_GMAC_LENGTH;
	} else {
		Log_Error("gmac len 0x%lx is too short\n", *mac_len);
		*mac_len = HSM_GMAC_LENGTH;
		return TEEC_ERROR_SHORT_BUFFER;
	}

	pad_size = ROUNDUP(msg_len, HSM_AES_BLOCK_SIZE);

	if (msg_len != pad_size) {
		/* 0 padding */
		//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		pad_message = malloc(pad_size);
		if (pad_message == NULL) {
			Log_Error("alloc %ld memory failed\n", pad_size);
			res = TEEC_ERROR_OUT_OF_MEMORY;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto error;
		}
		memcpy(pad_message, message, msg_len);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memset(pad_message + msg_len, 0, pad_size - msg_len);
	} else {
		pad_message = message;
	}

	res = gmac_request(context, pad_message, pad_size, msg_len, mac, &gmac_len);
	if (res == TEEC_SUCCESS) {
		*mac_len = gmac_len;
	}

//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
error:
	if (msg_len != pad_size && pad_message != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(pad_message);
	}
	return res;
}

static TEEC_Result hb_crypto_gmac_generate_check(hb_gmac_config *gmac_config,
											uint8_t *message, size_t msg_len,
											uint8_t *mac, size_t *mac_len)
{
	if (gmac_config == NULL || mac == NULL || mac_len == NULL || (message == NULL && msg_len != 0U) || msg_len > SZ_16K) {
		Log_Error("gmac generate check param fail %p %p %p %p %ld\n", gmac_config, mac, mac_len, message, msg_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	return TEEC_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_crypto_gmac_generate(hb_gmac_config *gmac_config,
											uint8_t *message, size_t msg_len,
											uint8_t *mac, size_t *mac_len)
{
	TEEC_Result res;
	struct hb_crypto_st ctx;

	res = hb_crypto_gmac_generate_check(gmac_config, message, msg_len, mac, mac_len);
	if(res != TEEC_SUCCESS) {
		return res;
	}

	res = gmac_prepare_tee_session(&ctx);
	if(res != TEEC_SUCCESS) {
		Log_Error("gmac prepare session failed with code 0x%x\n", res);
		return res;
	}

	res = gmac_init(&ctx, gmac_config);
	if (res) {
		Log_Error("gmac init fail 0x%x\n", res);
		gmac_terminate_tee_session(&ctx);
		return res;
	}

	res = gmac_one_shot(&ctx, message, msg_len, mac, mac_len);
	if (res) {
		Log_Error("gmac one shot fail 0x%x\n", res);
	}

	gmac_terminate_tee_session(&ctx);
	return res;
}

