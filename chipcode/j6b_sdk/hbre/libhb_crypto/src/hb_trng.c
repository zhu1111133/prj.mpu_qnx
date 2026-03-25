//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <crypto_ta.h>
#include <hb_crypto.h>
#include <hb_crypto_internal.h>

static TEEC_Result trng_prepare_tee_session(struct hb_crypto_st *context)
{
	TEEC_UUID uuid = PTA_RNG_UUID;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL) {
		Log_Error("trng prepare tee session check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &context->ctx);
	if (res != TEEC_SUCCESS) {
		Log_Error("trng init tee context failed with code 0x%x\n", res);
		return res;
	}

	/* Open a session with the TA */
	res = TEEC_OpenSession(&context->ctx, &context->sess, &uuid,
			       TEEC_LOGIN_PUBLIC, NULL, NULL, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("trng open tee session failed with code 0x%x origin 0x%x\n", res, origin);
	}

	return res;
}

static void trng_terminate_tee_session(struct hb_crypto_st *context)
{
	if (context == NULL)
		return;

	TEEC_CloseSession(&context->sess);
	TEEC_FinalizeContext(&context->ctx);
}

static TEEC_Result trng_read_data(struct hb_crypto_st *context, void *buf, size_t len)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res = TEEC_SUCCESS;
	size_t process_len;
	uint8_t *process_data;

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INOUT,
					 (uint32_t)TEEC_NONE,
					 (uint32_t)TEEC_NONE,
					 (uint32_t)TEEC_NONE);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	process_data = (uint8_t *)buf;

	while (len > 0U) {
		if (len > MAX_PROCRSS_SIZE)
			process_len = MAX_PROCRSS_SIZE;
		else
			process_len = len;

		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		op.params[0].tmpref.buffer = process_data;
		op.params[0].tmpref.size = process_len;

		res = TEEC_InvokeCommand(&context->sess, PTA_CMD_GET_ENTROPY, &op, &origin);
		if (res != TEEC_SUCCESS) {
			Log_Error("read trng fail 0x%x 0x%x\n", res, origin);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err1;
		}

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		process_data += process_len;
		len -= process_len;
	}

err1:
	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int hb_get_hwrng(void *buf, size_t len)
{
	struct hb_crypto_st ctx;
	TEEC_Result res;

	if (buf == NULL && len != 0U) {
		Log_Error("trng check param fail %p %ld\n", buf, len);
		return (int)TEEC_ERROR_BAD_PARAMETERS;
	}

	if (len == 0U) {
		return (int)TEEC_SUCCESS;
	}

	res = trng_prepare_tee_session(&ctx);
	if(res != TEEC_SUCCESS) {
		Log_Error("trng prepare session failed with code 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	res = trng_read_data(&ctx, buf, len);
	if (res != TEEC_SUCCESS) {
		Log_Error("read trng data fail 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

err1:
    //coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
	trng_terminate_tee_session(&ctx);

	return (int)res;
}

