// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file hb_crypto_skcipher.c
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */
#include <hsm_crypto_interface.h>
#include <hsm_crypto_ta.h>
#include "hsm_crypto_internal.h"

static TEEC_Result hb_skcipher_prepare_tee_session(struct hb_crypto_st *context)
{
	TEEC_UUID uuid = TA_SKCIPHER_UUID;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL) {
		Log_Error("skcipher prepare tee session check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &context->ctx);
	if (res != TEEC_SUCCESS) {
		Log_Error("skcipher init tee context failed with code 0x%x\n", res);
		return res;
	}

	/* Open a session with the TA */
	res = TEEC_OpenSession(&context->ctx, &context->sess, &uuid,
			       TEEC_LOGIN_PUBLIC, NULL, NULL, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("skcipher open tee session failed with code 0x%x origin 0x%x\n",
			res, origin);
		return res;
	}

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hb_skcipher_destroy(struct hb_crypto_st *context)
{
	if (context == NULL)
		return;

	TEEC_CloseSession(&context->sess);
	TEEC_FinalizeContext(&context->ctx);
}

static TEEC_Result hb_skcipher_init_prepare(struct hb_crypto_st *context, const hb_skcipher_config *cipher_config)
{
	TEEC_Result res;

	if (context == NULL || cipher_config == NULL) {
		Log_Error("skcipher init check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	res = hb_skcipher_prepare_tee_session(context);
	if (res != TEEC_SUCCESS) {
		Log_Error("connect to tee failed with error code 0x%x\n", res);
		return res;
	}
	return TEEC_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_skcipher_init(struct hb_crypto_st *context, const hb_skcipher_config *cipher_config)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	uint32_t algo;
	uint32_t mode;
	void * key;
	uint32_t keylen;
	void * iv;
	uint32_t ivlen;

	res = hb_skcipher_init_prepare(context, cipher_config);
	if (res != TEEC_SUCCESS) {
		return res;
	}

	algo = cipher_config->algo;
	mode = cipher_config->mode;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	key = (void *)cipher_config->key;
	keylen = cipher_config->keylen;
	if (algo == TA_ALGO_AES_ECB || algo == TA_ALGO_SM4_ECB) {
		iv = NULL;
		ivlen = 0U;
	} else {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		iv = (void *)cipher_config->iv;
		ivlen = cipher_config->ivlen;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_NONE);

	op.params[0].value.a = algo;
	op.params[0].value.b = (uint32_t)mode;
	op.params[1].tmpref.buffer = key;
	op.params[1].tmpref.size = keylen;
	op.params[2].tmpref.buffer = iv;
	op.params[2].tmpref.size = ivlen;

	res = TEEC_InvokeCommand(&context->sess, TA_SKCIPHER_CMD_INIT, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("skcipher algo %d init failed 0x%x origin 0x%x\n", algo, res, origin);
		hb_skcipher_destroy(context);
	}

	return res;
}

static TEEC_Result skcipher_process_data(struct hb_crypto_st *context, uint32_t cmd, const uint8_t *in, size_t inlen, uint8_t *out, size_t *outlen)
{
    TEEC_Operation op;
    uint32_t origin;
    TEEC_Result res;

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_OUTPUT,
					 (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	op.params[0].tmpref.buffer = (void *)in;
	op.params[0].tmpref.size = inlen;
	op.params[1].tmpref.buffer = out;
	op.params[1].tmpref.size = *outlen;

	res = TEEC_InvokeCommand(&context->sess, cmd, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("skcipher process data failed 0x%x origin 0x%x len %ld %ld\n", res, origin, inlen, op.params[1].tmpref.size);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

    *outlen = op.params[1].tmpref.size;

err1:
    return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_skcipher_update(struct hb_crypto_st *context, const uint8_t *in, size_t inlen, 
                                                    			uint8_t *out, size_t *outlen)
{
	TEEC_Result res;
	size_t process_inlen;
	size_t process_outlen;
	size_t total_outlen = 0;
	size_t avail_outlen = 0;

	if (context == NULL || in == NULL || inlen == 0U || out == NULL || outlen == NULL) {
		Log_Error("skcipher update data check param error %p %ld %p %p\n", in, inlen, out, outlen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (inlen > (SZ_4G - 1U)) {
		Log_Error("skcipher inlen %ld is too large\n", inlen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	avail_outlen = *outlen;

	while (inlen) {
		if (inlen > MAX_PROCRSS_SIZE) {
			process_inlen = MAX_PROCRSS_SIZE;
			process_outlen = MAX_PROCRSS_SIZE;
		} else {
			process_inlen = inlen;
			process_outlen = avail_outlen;
		}

		res = skcipher_process_data(context, TA_SKCIPHER_CMD_UPDATE, in, process_inlen, out, &process_outlen);
		if (res != TEEC_SUCCESS) {
			Log_Error("skcipher update failed 0x%x %ld %ld\n", res, process_inlen, process_outlen);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err1;
		}

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		in += process_inlen;
		inlen -= process_inlen;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		out += process_outlen;

		total_outlen += process_outlen;
		avail_outlen -= process_outlen;
	}

	*outlen = total_outlen;

err1:
	return res;
}

static TEEC_Result hb_skcipher_final_check(struct hb_crypto_st *context, const uint8_t *in, size_t inlen, 
                                           size_t *outlen, size_t *avail_outlen)
{
	if (context == NULL || (in == NULL && inlen != 0U)) {
		Log_Error("skcipher final check param error %p %p %ld\n", context, in, inlen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (outlen == NULL) {
		*avail_outlen = 0;
	} else {
		*avail_outlen = *outlen;
	}

	if (*avail_outlen < inlen) {
		Log_Error("skcipher final failed inlen %ld avilable outlen %ld\n", inlen, *avail_outlen);
		return TEEC_ERROR_SHORT_BUFFER;
	}

	return TEEC_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_skcipher_final(struct hb_crypto_st *context, const uint8_t *in, size_t inlen, 
                                                    			uint8_t *out, size_t *outlen)
{
	TEEC_Result res;
	size_t update_len = 0;
	size_t final_len = 0;
	size_t total_outlen = 0;
	size_t avail_outlen = 0;

	res = hb_skcipher_final_check(context, in, inlen, outlen, &avail_outlen);
	if (res != TEEC_SUCCESS) {
		return res;
	}

	update_len = (inlen / MAX_PROCRSS_SIZE) * MAX_PROCRSS_SIZE;
	final_len = inlen - update_len;

	if (update_len > 0U) {
		res = hb_skcipher_update(context, in, update_len, out, outlen);
		if (res != TEEC_SUCCESS) {
			Log_Error("skcipher final update data failed 0x%x\n", res);
			return res;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		in += update_len;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		out += *outlen;
		total_outlen += *outlen;
	}

	if (avail_outlen < total_outlen) {
		Log_Error("skcipher final failed avilable outlen %ld total outlen %ld\n", avail_outlen, total_outlen);
		res = TEEC_ERROR_SHORT_BUFFER;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	avail_outlen -= total_outlen;

	res = skcipher_process_data(context, TA_SKCIPHER_CMD_FINAL, in, final_len, out, &avail_outlen);
	if (res != TEEC_SUCCESS) {
		Log_Error("skcipher final failed 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	if (outlen != NULL) {
		*outlen = total_outlen + avail_outlen;
	}

	res = TEEC_SUCCESS;
err1:
	return res;
}

