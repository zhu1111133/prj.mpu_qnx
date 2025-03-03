// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file hb_crypto_sm9.c
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */

#include <stdio.h>
#include <string.h>

#include "crypto_ta_test_lib.h"

static TEEC_Result prepare_tee_session(struct hb_crypto_st *context)
{
	TEEC_Result res;
	uint32_t origin;
	TEEC_UUID uuid = TA_CRYPTO_TEST_UUID;

	if (context == NULL) {
		res = TEEC_ERROR_GENERIC;
		goto err;
	}

	res = TEEC_InitializeContext(NULL, &context->ctx);
	if (res != TEEC_SUCCESS) {
		Log_Error("init tee context failed with code 0x%x\n", res);
		goto err;
	}

	res = TEEC_OpenSession(&context->ctx, &context->sess, &uuid,
			       TEEC_LOGIN_PUBLIC, NULL, NULL, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("open tee sesssion failed with code 0x%x origin 0x%x\n", res, origin);
		goto err;
	}

err:
	return res;
}


static void terminate_tee_session(struct hb_crypto_st *context)
{
	if (context == NULL)
		goto err;

	TEEC_CloseSession(&context->sess);
	TEEC_FinalizeContext(&context->ctx);

err:
	return;
}

TEEC_Result hash_test(uint32_t algo)
{
	struct hb_crypto_st context;
	uint32_t origin;
	TEEC_Result res;
	TEEC_Operation op;

	res = prepare_tee_session(&context);
	if (res != TEEC_SUCCESS) {
		Log_Error("prepare tee session failed with code 0x%x\n", res);
		goto err;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT, (uint32_t)TEEC_NONE, 
									(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	op.params[0].value.a = algo;

	res = TEEC_InvokeCommand(&context.sess, TA_CRYPTO_TEST_HASH, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("hsm test failed 0x%x origin 0x%x\n", res, origin);
	}

	terminate_tee_session(&context);

err:
	return res;
}

TEEC_Result hmac_test(uint32_t algo, uint32_t keyid)
{
	struct hb_crypto_st context;
	uint32_t origin;
	TEEC_Result res;
	TEEC_Operation op;

	res = prepare_tee_session(&context);
	if (res != TEEC_SUCCESS) {
		Log_Error("prepare tee session failed with code 0x%x\n", res);
		goto err;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT, (uint32_t)TEEC_NONE, 
									(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	op.params[0].value.a = algo;
	op.params[0].value.b = keyid;

	res = TEEC_InvokeCommand(&context.sess, TA_CRYPTO_TEST_HMAC, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("hsm test failed 0x%x origin 0x%x\n", res, origin);
	}

	terminate_tee_session(&context);

err:
	return res;
}

TEEC_Result cmac_test(uint32_t algo, uint32_t keyid)
{
	struct hb_crypto_st context;
	uint32_t origin;
	TEEC_Result res;
	TEEC_Operation op;

	res = prepare_tee_session(&context);
	if (res != TEEC_SUCCESS) {
		Log_Error("prepare tee session failed with code 0x%x\n", res);
		goto err;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT, (uint32_t)TEEC_NONE, 
									(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	op.params[0].value.a = algo;
	op.params[0].value.b = keyid;

	res = TEEC_InvokeCommand(&context.sess, TA_CRYPTO_TEST_CMAC, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("hsm test failed 0x%x origin 0x%x\n", res, origin);
	}

	terminate_tee_session(&context);

err:
	return res;
}

TEEC_Result gmac_test(uint32_t algo, uint32_t keyid)
{
	struct hb_crypto_st context;
	uint32_t origin;
	TEEC_Result res;
	TEEC_Operation op;

	res = prepare_tee_session(&context);
	if (res != TEEC_SUCCESS) {
		Log_Error("prepare tee session failed with code 0x%x\n", res);
		goto err;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT, (uint32_t)TEEC_NONE, 
									(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	op.params[0].value.a = algo;
	op.params[0].value.b = keyid;

	res = TEEC_InvokeCommand(&context.sess, TA_CRYPTO_TEST_GMAC, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("hsm test failed 0x%x origin 0x%x\n", res, origin);
	}

	terminate_tee_session(&context);

err:
	return res;
}

TEEC_Result aead_test(uint32_t algo, uint32_t keyid)
{
	struct hb_crypto_st context;
	uint32_t origin;
	TEEC_Result res;
	TEEC_Operation op;

	res = prepare_tee_session(&context);
	if (res != TEEC_SUCCESS) {
		Log_Error("prepare tee session failed with code 0x%x\n", res);
		goto err;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT, (uint32_t)TEEC_NONE, 
									(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	op.params[0].value.a = algo;
	op.params[0].value.b = keyid;

	res = TEEC_InvokeCommand(&context.sess, TA_CRYPTO_TEST_AEAD, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("hsm test failed 0x%x origin 0x%x\n", res, origin);
	}

	terminate_tee_session(&context);

err:
	return res;
}

TEEC_Result skcipher_test(uint32_t algo, uint32_t keyid1, uint32_t keyid2)
{
	struct hb_crypto_st context;
	uint32_t origin;
	TEEC_Result res;
	TEEC_Operation op;

	res = prepare_tee_session(&context);
	if (res != TEEC_SUCCESS) {
		Log_Error("prepare tee session failed with code 0x%x\n", res);
		goto err;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT, (uint32_t)TEEC_VALUE_INPUT, 
									(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	op.params[0].value.a = algo;
	op.params[1].value.a = keyid1;
	op.params[1].value.b = keyid2;

	res = TEEC_InvokeCommand(&context.sess, TA_CRYPTO_TEST_SKCIPHER, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("hsm test failed 0x%x origin 0x%x\n", res, origin);
	}

	terminate_tee_session(&context);

err:
	return res;
}

TEEC_Result rsa_sign_test(uint32_t algo, uint32_t keyid)
{
	struct hb_crypto_st context;
	uint32_t origin;
	TEEC_Result res;
	TEEC_Operation op;

	res = prepare_tee_session(&context);
	if (res != TEEC_SUCCESS) {
		Log_Error("prepare tee session failed with code 0x%x\n", res);
		goto err;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT, (uint32_t)TEEC_NONE, 
									(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	op.params[0].value.a = algo;
	op.params[0].value.b = keyid;

	res = TEEC_InvokeCommand(&context.sess, TA_CRYPTO_TEST_RSA_SIGN, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("hsm test failed 0x%x origin 0x%x\n", res, origin);
	}

	terminate_tee_session(&context);

err:
	return res;
}

