// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file hb_crypto_aead.c
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */

#include <hsm_crypto_interface.h>
#include <hsm_crypto_ta.h>
#include "hsm_crypto_internal.h"

static TEEC_Result hb_aead_prepare_tee_session(struct hb_crypto_st *context)
{
	TEEC_UUID uuid = TA_AEAD_UUID;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL) {
		Log_Error("aead prepare tee session check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &context->ctx);
	if (res != TEEC_SUCCESS) {
		Log_Error("aead init tee context failed with code 0x%x\n", res);
		return res;
	}

	/* Open a session with the TA */
	res = TEEC_OpenSession(&context->ctx, &context->sess, &uuid,
			       TEEC_LOGIN_PUBLIC, NULL, NULL, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("aead open tee session failed with code 0x%x origin 0x%x\n",
			res, origin);
		return res;
	}

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hb_aead_destroy(struct hb_crypto_st *context)
{
	if (context == NULL)
		return;

	TEEC_CloseSession(&context->sess);
	TEEC_FinalizeContext(&context->ctx);
}

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEEC_Result aead_set_init_op(const hb_aead_config *aead_config, TEEC_Operation *op)
{
	uint32_t algo;
	uint32_t mode;

	memset(op, 0, sizeof(TEEC_Operation));
	op->paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_VALUE_INPUT);

	algo = aead_config->algo;
	mode = aead_config->mode;

	op->params[0].value.a = (algo << 16U) | mode;
	op->params[0].value.b = aead_config->tag_len;
	op->params[1].tmpref.buffer = (void *)aead_config->key;
	op->params[1].tmpref.size = aead_config->keylen;
	op->params[2].tmpref.buffer = (void *)aead_config->iv;
	op->params[2].tmpref.size = aead_config->ivlen;
	op->params[3].value.a = (uint32_t)aead_config->aad_len;
	op->params[3].value.b = (uint32_t)aead_config->payload_len;

	return TEEC_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_aead_init(struct hb_crypto_st *context, const hb_aead_config *aead_config)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL || aead_config == NULL) {
		Log_Error("aead init check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	res = hb_aead_prepare_tee_session(context);
	if (res != TEEC_SUCCESS) {
		Log_Error("connect to tee failed with error code 0x%x\n", res);
		return res;
	}

	res = aead_set_init_op(aead_config, &op);
	if (res != TEEC_SUCCESS) {
		Log_Error("set aead init operation fail 0x%x\n", res);
		return res;
	}

	res = TEEC_InvokeCommand(&context->sess, TA_AEAD_CMD_INIT, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("aead algo %d init failed 0x%x origin 0x%x\n", aead_config->algo, res, origin);
		hb_aead_destroy(context);
	}

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_aead_set_aad(struct hb_crypto_st *context, const uint8_t *aad, size_t aad_len)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL || ((aad == NULL) && (aad_len != 0U))) {
		Log_Error("aead set mode check param fail %p %ld\n", aad, aad_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (aad_len > SZ_1K) {
		Log_Error("aead aad length %ld should not exceed 1024\n", aad_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	op.params[0].tmpref.buffer = (void *)aad;
	op.params[0].tmpref.size = aad_len;

	res = TEEC_InvokeCommand(&context->sess, TA_AEAD_CMD_SET_AAD, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("aead set aad failed 0x%x origin 0x%x\n", res, origin);
	}

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_aead_set_tag(struct hb_crypto_st *context, const uint8_t *tag, uint32_t tag_len)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL || ((tag == NULL) && (tag_len != 0U))) {
		Log_Error("aead set tag check param fail %p %d\n", tag, tag_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	op.params[0].tmpref.buffer = (void *)tag;
	op.params[0].tmpref.size = tag_len;

	res = TEEC_InvokeCommand(&context->sess, TA_AEAD_CMD_SET_TAG, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("aead set tag failed 0x%x origin 0x%x\n", res, origin);
	}

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_aead_get_tag(struct hb_crypto_st *context, uint8_t *tag, uint32_t tag_len)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL || tag == NULL || tag_len == 0U) {
		Log_Error("aead get tag check param fail %p %d\n", tag, tag_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_OUTPUT,
					 (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	op.params[0].tmpref.buffer = tag;
	op.params[0].tmpref.size = tag_len;

	res = TEEC_InvokeCommand(&context->sess, TA_AEAD_CMD_GET_TAG,
				 &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("aead get tag failed 0x%x origin 0x%x\n", res, origin);
	}

	return res;
}


static TEEC_Result process_data(struct hb_crypto_st *context, const uint8_t *in, size_t inlen, uint8_t *out, size_t *outlen, uint32_t cmd)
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
        Log_Error("aead process data failed 0x%x origin 0x%x\n", res, origin);
        return res;
    }

    *outlen = op.params[1].tmpref.size;
    return TEEC_SUCCESS;
}

static TEEC_Result update_process_data(struct hb_crypto_st *context, const uint8_t *in, size_t inlen, uint8_t *out, size_t *outlen)
{
    TEEC_Result res;
    size_t in_process_len;
	size_t out_process_len;
    size_t total_outlen = 0;
    ssize_t avail_outlen = (ssize_t)*outlen;

    while (inlen) {
		if (avail_outlen < 0) {
			Log_Error("aead update process data failed avail_outlen %ld in_process_len %ld\n", avail_outlen, in_process_len);
			return TEEC_ERROR_SHORT_BUFFER;
		}

		if (inlen > MAX_PROCRSS_SIZE) {
			in_process_len = MAX_PROCRSS_SIZE;
			out_process_len = MAX_PROCRSS_SIZE;
		} else {
			in_process_len = inlen;
			out_process_len = (size_t)avail_outlen;
		}

		res = process_data(context, in, in_process_len, out, &out_process_len, TA_AEAD_CMD_UPDATE_DATA);
        if (res != TEEC_SUCCESS) {
            Log_Error("aead update process data failed 0x%x total_len %ld\n", res, total_outlen);
            return res;
        }

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        in += in_process_len;
        inlen -= in_process_len;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        out += out_process_len;
        avail_outlen -= (ssize_t)out_process_len;
        total_outlen += out_process_len;
    }

    *outlen = total_outlen;
    return TEEC_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_aead_update_data(struct hb_crypto_st *context, const uint8_t *in, size_t inlen, uint8_t *out, size_t *outlen)
{
	TEEC_Result res;

    if (context == NULL || in == NULL || inlen == 0U || out == NULL || outlen == NULL) {
        Log_Error("aead update data check param error %p %ld %p %p\n", in, inlen, out, outlen);
        return TEEC_ERROR_BAD_PARAMETERS;
    }

    if (inlen > (SZ_4G - 1U)) {
        Log_Error("aead inlen %ld is too large\n", inlen);
        return TEEC_ERROR_BAD_PARAMETERS;
    }

    res = update_process_data(context, in, inlen, out, outlen);

	//Log_Debug("out inlen 0x%lx outlen 0x%lx\n", inlen, outlen != NULL ? *outlen : 0U);

	return res;
}

static TEEC_Result check_final_params(struct hb_crypto_st *context, const uint8_t *in, size_t inlen, 
                                            uint8_t *out, size_t *outlen, size_t *avail_outlen)
{
	TEEC_Result res;

	if (context == NULL || ((in == NULL) && (inlen != 0U))) {
		Log_Error("aead encrypt final check params fail context:%p in:%p inlen:%ld\n", context, in, inlen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (inlen > (SZ_4G - 1U)) {
		Log_Error("aead encrypt inlen %ld is too large\n", inlen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (outlen == NULL) {
		*avail_outlen = 0;
	} else {
		*avail_outlen = *outlen;
	}

	if (*avail_outlen < inlen) {
		Log_Error("aead final failed inlen %ld avilable outlen %ld\n", inlen, *avail_outlen);
		res = TEEC_ERROR_SHORT_BUFFER;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	res = TEEC_SUCCESS;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
error:
	return res;
}

static TEEC_Result hb_aead_final_data(struct hb_crypto_st *context, const uint8_t *in, size_t inlen, 
                                                    uint8_t *out, size_t *outlen, uint32_t cmd)
{
	TEEC_Result res;
	size_t update_len = 0;
	size_t final_len = 0;
	size_t total_outlen = 0;
	size_t avail_outlen = 0;

	res = check_final_params(context, in, inlen, out, outlen, &avail_outlen);
	if (res != TEEC_SUCCESS) {
		Log_Error("aead final check final params fail\n");
		return res;
	}

	update_len = (inlen / MAX_PROCRSS_SIZE) * MAX_PROCRSS_SIZE;
	final_len = inlen - update_len;

	if (update_len > 0U) {
		res = hb_aead_update_data(context, in, update_len, out, outlen);
		if (res != TEEC_SUCCESS) {
			Log_Error("aead final update data failed 0x%x\n", res);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto error;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		in += update_len;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		out += *outlen;
		total_outlen += *outlen;
	}

	if (avail_outlen < total_outlen) {
		Log_Error("aead final failed avilable outlen %ld total outlen %ld\n", avail_outlen, total_outlen);
		res = TEEC_ERROR_SHORT_BUFFER;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	avail_outlen -= total_outlen;

	res = process_data(context, in, final_len, out, &avail_outlen, cmd);
	if (res != TEEC_SUCCESS) {
		Log_Error("aead final failed 0x%x\n", res);
	}

	if (res == TEEC_SUCCESS && outlen != NULL) {
		*outlen = total_outlen + avail_outlen;
	}
	//Log_Debug("out inlen 0x%lx outlen 0x%lx\n", inlen, outlen != NULL ? *outlen : 0U);

//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
error:
	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_aead_encrypt_final(struct hb_crypto_st *context, const uint8_t *in, size_t inlen, 
                                                    uint8_t *out, size_t *outlen)
{
	return hb_aead_final_data(context, in, inlen, out, outlen, TA_AEAD_CMD_ENC_FINAL);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_aead_decrypt_final(struct hb_crypto_st *context, const uint8_t *in, size_t inlen, 
                                                    uint8_t *out, size_t *outlen)
{
	return hb_aead_final_data(context, in, inlen, out, outlen, TA_AEAD_CMD_DEC_FINAL);
}


