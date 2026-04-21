// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file hb_crypto_md.c
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */
#include <hsm_crypto_interface.h>
#include <hsm_crypto_ta.h>
#include "hsm_crypto_internal.h"

static TEEC_Result hb_md_prepare_tee_session(struct hb_crypto_st *context)
{
	TEEC_UUID uuid = TA_MD_UUID;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL) {
		Log_Error("md prepare tee session check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &context->ctx);
	if (res != TEEC_SUCCESS) {
		Log_Error("md init tee context failed with code 0x%x\n", res);
		return res;
	}

	/* Open a session with the TA */
	res = TEEC_OpenSession(&context->ctx, &context->sess, &uuid,
			       TEEC_LOGIN_PUBLIC, NULL, NULL, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("md open tee session failed with code 0x%x origin 0x%x\n",
			res, origin);
		return res;
	}

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hb_md_destroy(struct hb_crypto_st *context)
{
	if (context == NULL)
		return;

	TEEC_CloseSession(&context->sess);
	TEEC_FinalizeContext(&context->ctx);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_md_init(struct hb_crypto_st *context, const hb_md_config *md_config)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	uint32_t algo;

	if (context == NULL || md_config == NULL) {
		Log_Error("md init check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	res = hb_md_prepare_tee_session(context);
	if (res != TEEC_SUCCESS) {
		Log_Error("connect to tee failed with error code 0x%x", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_NONE,
					 (uint32_t)TEEC_NONE);

	algo = (uint32_t)md_config->algo;

	op.params[0].value.a = algo;
	op.params[1].tmpref.buffer = (void *)md_config->key;
	op.params[1].tmpref.size = md_config->keylen;

	res = TEEC_InvokeCommand(&context->sess, TA_MD_CMD_INIT, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("md algo %d init failed 0x%x origin 0x%x\n", algo, res, origin);
		hb_md_destroy(context);
	}

	context->algo = algo;

	return res;
}

static TEEC_Result hb_md_get_block_size(uint32_t algo, uint32_t *block_size)
{
	TEEC_Result ret;

	if (block_size == NULL) {
		Log_Error("check NULL pointer fail\n");
		ret = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

    switch (algo)
    {
        case (uint32_t)TA_ALGO_AES_CMAC:
        case (uint32_t)TA_ALGO_SM4_CMAC:
            *block_size = 16;
        break;

        case (uint32_t)TA_ALGO_SHA224:
        case (uint32_t)TA_ALGO_SHA256:
		case (uint32_t)TA_ALGO_SM3:
        case (uint32_t)TA_ALGO_HMAC_SHA224:
		case (uint32_t)TA_ALGO_HMAC_SHA256:
		case (uint32_t)TA_ALGO_HMAC_SM3:
            *block_size = 64;
        break;

        case (uint32_t)TA_ALGO_SHA384:
        case (uint32_t)TA_ALGO_SHA512:
		case (uint32_t)TA_ALGO_HMAC_SHA384:
		case (uint32_t)TA_ALGO_HMAC_SHA512:
            *block_size = 128;
        break;

        case (uint32_t)TA_ALGO_SHA3_224:
		case (uint32_t)TA_ALGO_HMAC_SHA3_224:
            *block_size = 144;
        break;

		case (uint32_t)TA_ALGO_SHA3_256:
        case (uint32_t)TA_ALGO_HMAC_SHA3_256:
            *block_size = 136;
        break;

        case (uint32_t)TA_ALGO_SHA3_384:
		case (uint32_t)TA_ALGO_HMAC_SHA3_384:
            *block_size = 104;
        break;

        case (uint32_t)TA_ALGO_SHA3_512:
		case (uint32_t)TA_ALGO_HMAC_SHA3_512:
            *block_size = 72;
        break;

        default:
			ret = TEEC_ERROR_NOT_SUPPORTED;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto error;
    }

	ret = TEEC_SUCCESS;

//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
error:
	return ret;
}

static TEEC_Result hb_md_get_max_process_size(uint32_t algo, size_t *max_process_size)
{
	TEEC_Result ret;
	uint32_t block_size;

	ret = hb_md_get_block_size(algo, &block_size);
	if (ret != TEEC_SUCCESS) {
		Log_Error("md update get algo %d block size fail\n", algo);
		return ret;
	}

	/* block algined */
	*max_process_size = ROUNDDOWN(MAX_PROCRSS_SIZE, (size_t)block_size);

	return TEEC_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_md_update(struct hb_crypto_st *context, const uint8_t *message, size_t msg_len)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res = TEEC_SUCCESS;
	size_t process_len;
	size_t max_process_len;

	if (context == NULL || message == NULL || msg_len == 0U) {
		Log_Error("md update data check param error %p %ld\n", message, msg_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (msg_len > (SZ_4G - 1U)) {
		Log_Error("md inlen %ld is too large\n", msg_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	res = hb_md_get_max_process_size(context->algo, &max_process_len);
	if (res != TEEC_SUCCESS) {
		Log_Error("md update get algo %d max process size fail\n", context->algo);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	while (msg_len) {
		if (msg_len > max_process_len)
			process_len = max_process_len;
		else
			process_len = msg_len;

		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		op.params[0].tmpref.buffer = (void *)message;
		op.params[0].tmpref.size = process_len;
		
		res = TEEC_InvokeCommand(&context->sess, TA_MD_CMD_UPDATE, &op, &origin);
		if (res != TEEC_SUCCESS) {
			Log_Error("md update failed 0x%x origin 0x%x msg_len 0x%lx\n", res, origin, msg_len);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err1;
		}

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		message += process_len;
		msg_len -= process_len;
	}

	res = TEEC_SUCCESS;

err1:
	return res;
}

static TEEC_Result final_update_data(struct hb_crypto_st *context, const uint8_t *message, size_t msg_len,
															size_t *update_length)
{
    TEEC_Result res;
	size_t max_process_len = 0;

	res = hb_md_get_max_process_size(context->algo, &max_process_len);
	if (res != TEEC_SUCCESS) {
		Log_Error("md final get algo %d max process size fail\n", context->algo);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	*update_length = ROUNDDOWN(msg_len, max_process_len);

	/* if len > max_process_len, update first */
	if (*update_length) {
		res = hb_md_update(context, message, *update_length);
		if (res != TEEC_SUCCESS) {
			Log_Error("md final update data len %ld failed 0x%x\n", *update_length, res);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err1;
		}
	}

	res = TEEC_SUCCESS;
err1:
	return res;
}

static TEEC_Result final_process_data(struct hb_crypto_st *context, const uint8_t *message, size_t msg_len,
														  uint8_t *digest, size_t *digest_len)
{
    TEEC_Result res;
	TEEC_Operation op;
	uint32_t origin;

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_OUTPUT, (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	op.params[0].tmpref.buffer = (void *)message;
	op.params[0].tmpref.size = msg_len;
	op.params[1].tmpref.buffer = digest;
	op.params[1].tmpref.size = *digest_len;

	res = TEEC_InvokeCommand(&context->sess, TA_MD_CMD_FINAL, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("md final failed 0x%x origin 0x%x\n", res, origin);
		return res;
	}

	*digest_len = op.params[1].tmpref.size;

	return TEEC_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_md_final(struct hb_crypto_st *context, const uint8_t *message, size_t msg_len,
														  uint8_t *digest, size_t *digest_len)
{
	TEEC_Result res;
	size_t update_length = 0;

	if (context == NULL || (message == NULL && msg_len != 0U) || digest == NULL || digest_len == NULL) {
		Log_Error("md final check param error %p %ld %p %p\n", message, msg_len, digest, digest_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (msg_len > (SZ_4G - 1U)) {
		Log_Error("md inlen %ld is too large\n", msg_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	res = final_update_data(context, message, msg_len, &update_length);
	if (res != TEEC_SUCCESS) {
		Log_Error("md final update data failed 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	message += update_length;
	msg_len -= update_length;

	res = final_process_data(context, message, msg_len, digest, digest_len);
	if (res != TEEC_SUCCESS) {
		Log_Error("md final process data failed 0x%x\n", res);
	}

err1:
	return res;
}

