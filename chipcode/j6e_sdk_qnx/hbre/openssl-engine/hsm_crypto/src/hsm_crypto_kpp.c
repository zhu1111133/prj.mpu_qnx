// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file hb_crypto_kpp.c
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */
#include <hsm_crypto_interface.h>
#include <hsm_crypto_ta.h>
#include "hsm_crypto_internal.h"

static TEEC_Result hb_kpp_prepare_tee_session(struct hb_crypto_st *context)
{
	TEEC_UUID uuid = TA_KPP_UUID;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL) {
		Log_Error("kpp prepare tee session check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &context->ctx);
	if (res != TEEC_SUCCESS) {
		Log_Error("kpp init tee context failed with code 0x%x\n", res);
		return res;
	}

	/* Open a session with the TA */
	res = TEEC_OpenSession(&context->ctx, &context->sess, &uuid,
			       TEEC_LOGIN_PUBLIC, NULL, NULL, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("kpp open tee session failed with code 0x%x origin 0x%x\n",
			res, origin);
		return res;
	}

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hb_kpp_destroy(struct hb_crypto_st *context)
{
	if (context == NULL)
		return;

	TEEC_CloseSession(&context->sess);
	TEEC_FinalizeContext(&context->ctx);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_kpp_init(struct hb_crypto_st *context, const hb_kpp_config *kpp_config)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	uint32_t algo;

	if (context == NULL || kpp_config == NULL) {
		Log_Error("kpp init check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	res = hb_kpp_prepare_tee_session(context);
	if (res != TEEC_SUCCESS) {
		Log_Error("connect to tee failed with error code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_NONE);

	algo = (uint32_t)kpp_config->algo;

	op.params[0].value.a = algo;
	op.params[0].value.b = kpp_config->no_hsm_flag;
	op.params[1].tmpref.buffer = (void *)kpp_config->own_key;
	op.params[1].tmpref.size = kpp_config->own_keylen;
	op.params[2].tmpref.buffer = (void *)kpp_config->own_eph_key;
	op.params[2].tmpref.size = kpp_config->own_eph_keylen;

	res = TEEC_InvokeCommand(&context->sess, TA_KPP_CMD_INIT_KEY, &op, &origin);
	if (res != TEEC_SUCCESS) {
 		Log_Error("kpp init algo %d failed 0x%x origin 0x%x\n", algo, res, origin);
		hb_kpp_destroy(context);
	}

	return res;
}

static TEEC_Result sm2_set_param(struct hb_crypto_st *context, uint8_t *peer_eph_key, uint32_t peer_eph_keylen, uint8_t *initiator_id,
							uint32_t initiator_id_len, uint8_t *responder_id, uint32_t responder_id_len, uint32_t role)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_INPUT, (uint32_t)TEEC_MEMREF_TEMP_INPUT, (uint32_t)TEEC_VALUE_INPUT);

	op.params[0].tmpref.buffer = (void *)peer_eph_key;
	op.params[0].tmpref.size = peer_eph_keylen;
	op.params[1].tmpref.buffer = initiator_id;
	op.params[1].tmpref.size = initiator_id_len;
	op.params[2].tmpref.buffer = responder_id;
	op.params[2].tmpref.size = responder_id_len;
	op.params[3].value.a = role;

	res = TEEC_InvokeCommand(&context->sess, TA_KPP_CMD_SM2_SET_PARAM, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("kpp sm2 set param failed 0x%x origin 0x%x\n", res, origin);
		return res;
	}

	return TEEC_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_kpp_sm2_set_param(struct hb_crypto_st *context, const struct hb_sm2_kep_param *param)
{
	TEEC_Result res;
	uint8_t *initiator_id;
	uint32_t initiator_id_len;
	uint8_t *responder_id;
	uint32_t responder_id_len;
	uint8_t *sm2_initiator_id;
	uint32_t sm2_initiator_id_len;
	uint8_t *sm2_responder_id;
	uint32_t sm2_responder_id_len;
	char * const sm2_default_id = "1234567812345678";
	uint32_t sm2_default_id_len = 16U;
	uint8_t *peer_eph_key;
	uint32_t peer_eph_keylen;
	uint32_t role;

	if (context == NULL || param == NULL) {
		Log_Error("kpp sm2 check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	sm2_initiator_id = param->initiatorid;
	sm2_initiator_id_len = (uint32_t)param->initiatoridlen;
	sm2_responder_id = param->responderid;
	sm2_responder_id_len = (uint32_t)param->responderidlen;

	if (sm2_initiator_id_len >= SZ_8K || sm2_responder_id_len >= SZ_8K) {
		Log_Error("sm2 id len %d %d should not exceed 8096\n", sm2_initiator_id_len, sm2_responder_id_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	/* use default id */
	if (sm2_initiator_id == NULL || sm2_initiator_id_len == 0U) {
		initiator_id = (uint8_t *)sm2_default_id;
		initiator_id_len = sm2_default_id_len;
	} else {
		initiator_id = sm2_initiator_id;
		initiator_id_len = sm2_initiator_id_len;
	}
	if (sm2_responder_id == NULL || sm2_responder_id_len == 0U) {
		responder_id = (uint8_t *)sm2_default_id;
		responder_id_len = sm2_default_id_len;
	} else {
		responder_id = (uint8_t *)sm2_responder_id;
		responder_id_len = sm2_responder_id_len;
	}

	peer_eph_key = param->peer_eph_key;
	peer_eph_keylen = param->peer_eph_keylen;
	role = (uint32_t)param->role;

	res = sm2_set_param(context, peer_eph_key, peer_eph_keylen, initiator_id, initiator_id_len, responder_id, 
						responder_id_len, role);

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_kpp_derive_key(struct hb_crypto_st *context, const uint8_t *peer_key, uint32_t peer_keylen,
									uint8_t *derive_key, uint32_t *derive_key_len)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL || peer_key == NULL || peer_keylen == 0U || derive_key == NULL || derive_key_len == NULL) {
		Log_Error("kpp derive key check NULL param %p %d %p %p\n", peer_key, peer_keylen, derive_key, derive_key_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 				(uint32_t)TEEC_MEMREF_TEMP_OUTPUT,
					 				(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	op.params[0].tmpref.buffer = (void *)peer_key;
	op.params[0].tmpref.size = peer_keylen;
	op.params[1].tmpref.buffer = derive_key;
	op.params[1].tmpref.size = *derive_key_len;

	res = TEEC_InvokeCommand(&context->sess, TA_KPP_CMD_DERIVE, &op, &origin);
	if (res != TEEC_SUCCESS && res != TEEC_ERROR_SHORT_BUFFER) {
		Log_Error("kpp derive failed 0x%x origin 0x%x\n", res, origin);
		return res;
	}

	*derive_key_len = (uint32_t)op.params[1].tmpref.size;

	return TEEC_SUCCESS;
}

