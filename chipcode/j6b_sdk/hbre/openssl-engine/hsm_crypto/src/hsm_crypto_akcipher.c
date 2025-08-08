// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file hb_crypto_akcipher.c
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */
#include <hsm_crypto_interface.h>
#include <hsm_crypto_ta.h>
#include "hsm_crypto_internal.h"

static TEEC_Result hb_akcipher_prepare_tee_session(struct hb_crypto_st *context)
{
	TEEC_UUID uuid = TA_AKCIPHER_UUID;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL) {
		Log_Error("akcipher prepare tee session check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &context->ctx);
	if (res != TEEC_SUCCESS) {
		Log_Error("akcipher init tee context failed with code 0x%x\n", res);
		return res;
	}

	/* Open a session with the TA */
	res = TEEC_OpenSession(&context->ctx, &context->sess, &uuid,
			       TEEC_LOGIN_PUBLIC, NULL, NULL, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("akcipher open tee session failed with code 0x%x origin 0x%x\n",
			res, origin);
		return res;
	}

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hb_akcipher_destroy(struct hb_crypto_st *context)
{
	if (context == NULL)
		return;

	TEEC_CloseSession(&context->sess);
	TEEC_FinalizeContext(&context->ctx);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_akcipher_init(struct hb_crypto_st *context, const hb_akcipher_config *akcipher_config)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	uint32_t algo;
	uint32_t mode;
	uint8_t *key;
	uint32_t keylen;

	if (context == NULL || akcipher_config == NULL) {
		Log_Error("akcipher init check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	res = hb_akcipher_prepare_tee_session(context);
	if (res != TEEC_SUCCESS) {
		Log_Error("connect to tee failed with error code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_NONE,
					 (uint32_t)TEEC_NONE);
	algo = (uint32_t)akcipher_config->algo;
	mode = (uint32_t)akcipher_config->mode;
	key = akcipher_config->key;
	keylen = akcipher_config->keylen;

	op.params[0].value.a = algo;
	op.params[0].value.b = mode;
	op.params[1].tmpref.buffer = (void *)key;
	op.params[1].tmpref.size = keylen;

	res = TEEC_InvokeCommand(&context->sess, TA_AKCIPHER_CMD_INIT, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("akcipher algo %d init failed 0x%x origin 0x%x\n", algo, res, origin);
		hb_akcipher_destroy(context);
	}

	return res;
}

static TEEC_Result rsa_oaep_set_label(TEEC_Operation *op, uint32_t param_type[TEEC_CONFIG_PAYLOAD_REF_COUNT],
											struct rsa_oaep_param_t *oaep_param)

{
	TEEC_Result res;
	uint8_t *origin_label;
	size_t origin_label_len;
	uint8_t *label;
	size_t label_len;

	if (op == NULL || oaep_param == NULL) {
		Log_Error("rsa set label check NULL param\n");
		res = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	origin_label = oaep_param->label;
	origin_label_len = oaep_param->label_len;

	if (origin_label == NULL && origin_label_len != 0U) {
		Log_Error("rsa set label check label fail %p %ld\n", origin_label, origin_label_len);
		res = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	if (origin_label_len > SZ_1K) {
		Log_Error("label length %ld should not exceed 1024\n", origin_label_len);
		res = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	/* label len can be 0 */
	if (origin_label_len == 0U) {
		label = NULL;
		label_len = 0;
	} else {
		label = origin_label;
		label_len = origin_label_len;
	}

	op->params[0].tmpref.buffer = label;
	op->params[0].tmpref.size = label_len;
	param_type[0] = TEEC_MEMREF_TEMP_INPUT;

	res = TEEC_SUCCESS;

err1:
	return res;
}

static TEEC_Result rsa_pss_set_saltlen(TEEC_Operation *op, uint32_t param_type[TEEC_CONFIG_PAYLOAD_REF_COUNT], int salt_len)

{
	TEEC_Result ret;

	if (op == NULL) {
		Log_Error("check null param\n");
		ret = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	op->params[0].value.a = (uint32_t)salt_len;
	param_type[0] = TEEC_VALUE_INPUT;
	ret = TEEC_SUCCESS;

//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
error:
	return ret;
}

static TEEC_Result sm2_dsa_set_id(TEEC_Operation *op, uint32_t param_type[TEEC_CONFIG_PAYLOAD_REF_COUNT],
										struct sm2_dsa_param_t *sm2_param)

{
	TEEC_Result ret;
	uint8_t *id;
	size_t id_len;
	static char * const sm2_default_id = "1234567812345678";
	static uint32_t sm2_default_id_len = 16;

	if (op == NULL || sm2_param == NULL) {
		Log_Error("check null param\n");
		ret = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	if (sm2_param->id_len >= SZ_8K) {
		Log_Error("sm2 id len %ld should not exceed 8096\n", sm2_param->id_len);
		ret = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	/* use default id */
	if (sm2_param->id == NULL || sm2_param->id_len == 0U) {
		Log_Debug("sm2 id %p idlen %ld, use default id\n", sm2_param->id, sm2_param->id_len);
		id = (uint8_t *)sm2_default_id;
		id_len = sm2_default_id_len;
	} else {
		id = sm2_param->id;
		id_len = sm2_param->id_len;
	}

	param_type[0] = TEEC_MEMREF_TEMP_INPUT;
	op->params[0].tmpref.buffer = id;
	op->params[0].tmpref.size = id_len;

	ret = TEEC_SUCCESS;

//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
error:
	return ret;
}

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEEC_Result eddsa_set_ctx(TEEC_Operation *op, uint32_t param_type[TEEC_CONFIG_PAYLOAD_REF_COUNT],
									 struct eddsa_param_t *eddsa_param)
{
	uint8_t *ctx;
	uint32_t ctx_len;
	uint8_t ph_flag;
	TEEC_Result ret;

	if (op == NULL || eddsa_param == NULL) {
		Log_Error("check null param\n");
		ret = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	ph_flag = eddsa_param->prehash_flag;
	ctx = eddsa_param->ctx;
	ctx_len = eddsa_param->ctx_len;

	/* ED448 only have ED448 and ED448PH */

	/* PH mode, ctx_len：0-255 */
	if (ph_flag == 1U && ((ctx == NULL && ctx_len != 0U) || (ctx_len > 255U))) {
		Log_Error("eddsa ph mode params error ctx %p ctx_len %d\n", ctx, ctx_len);
		ret = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	/* CTX mode, ctx_len：1-255 */
	if (ctx != NULL && (ctx_len < 1U || ctx_len > 255U)) {
		Log_Error("eddsa ctx mode params error ctx %p ctx_len %d\n", ctx, ctx_len);
		ret = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	op->params[0].value.a = ph_flag;
	param_type[0] = TEEC_VALUE_INPUT;
	op->params[1].tmpref.buffer = ctx;
	op->params[1].tmpref.size = ctx_len;
	param_type[1] = TEEC_MEMREF_TEMP_INPUT;

	ret = TEEC_SUCCESS;

//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
error:
	return ret;
}

static TEEC_Result enc_set_op_param(struct hb_akcipher_params *akcipher_param, uint32_t algo,
												TEEC_Operation *op, uint32_t *param_type, uint32_t *count)
{
	TEEC_Result res = TEEC_SUCCESS;

	if (algo == TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA256 ||
		algo == TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA384 ||
		algo == TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA512) {
		res = rsa_oaep_set_label(op, param_type, &akcipher_param->param_type.rsa_oaep);
		*count += 1U;
	}
	if (res) {
		Log_Error("akcipher algo 0x%x set param fail 0x%x\n", algo, res);
		res = TEEC_ERROR_BAD_PARAMETERS;
	}

	return res;
}

static TEEC_Result hb_akcipher_enc_dec_check(struct hb_crypto_st *context,
									   struct hb_akcipher_params *akcipher_param,
									   const uint8_t *in, size_t inlen,
									   uint8_t *out, size_t *outlen)
{
	if (context == NULL || akcipher_param == NULL || in == NULL || inlen == 0U || out == NULL || outlen == NULL) {
		Log_Error("akcipher check param error %p %ld %p %p\n", in, inlen, out, outlen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (inlen > SZ_16K) {
		Log_Error("in length %ld should not exceed 16384\n", inlen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	return TEEC_SUCCESS;
}

static TEEC_Result hb_akcipher_enc_dec(struct hb_crypto_st *context,
									   struct hb_akcipher_params *akcipher_param,
									   const uint8_t *in, size_t inlen,
									   uint8_t *out, size_t *outlen, uint32_t cmd)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res = TEEC_SUCCESS;
	uint32_t count = 0;
	uint32_t algo;
	uint32_t param_type[TEEC_CONFIG_PAYLOAD_REF_COUNT] = {TEEC_NONE};

	res = hb_akcipher_enc_dec_check(context, akcipher_param, in, inlen, out, outlen);
	if (res != TEEC_SUCCESS) {
		return res;
	}

	algo = akcipher_param->algo;

	memset(&op, 0, sizeof(op));

	res = enc_set_op_param(akcipher_param, algo, &op, param_type, &count);
	if (res) {
		Log_Error("set op param fail 0x%x\n", res);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	op.params[count].tmpref.buffer = (void *)in;
	op.params[count].tmpref.size = inlen;
	param_type[count] = TEEC_MEMREF_TEMP_INPUT;
	count++;
	op.params[count].tmpref.buffer = out;
	op.params[count].tmpref.size = *outlen;
	param_type[count] = TEEC_MEMREF_TEMP_OUTPUT;

	op.paramTypes = TEEC_PARAM_TYPES(param_type[0], param_type[1], 
									 param_type[2], param_type[3]);

	res = TEEC_InvokeCommand(&context->sess, cmd, &op, &origin);
	if (res != TEEC_SUCCESS && res != TEEC_ERROR_SHORT_BUFFER) {
		Log_Error("akcipher cmd %d failed 0x%x origin 0x%x\n", cmd, res, origin);
		return res;
	}

	*outlen = op.params[count].tmpref.size;
	//Log_Debug("hb_akcipher_enc_dec src %ld dst %ld\n", inlen, *outlen);

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_akcipher_encrypt(struct hb_crypto_st *context,
									   struct hb_akcipher_params *akcipher_param,
									   const uint8_t *in, size_t inlen,
									   uint8_t *out, size_t *outlen)
{
	return hb_akcipher_enc_dec(context, akcipher_param, in, inlen, out, outlen, TA_AKCIPHER_CMD_ENC);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_akcipher_decrypt(struct hb_crypto_st *context,
									   struct hb_akcipher_params *akcipher_param,
									   const uint8_t *in, size_t inlen,
									   uint8_t *out, size_t *outlen)
{
	return hb_akcipher_enc_dec(context, akcipher_param, in, inlen, out, outlen, TA_AKCIPHER_CMD_DEC);
}

static TEEC_Result sign_check_data_len(uint32_t algo, size_t data_len)
{
	TEEC_Result res = TEEC_SUCCESS;

	if (algo == TA_ALG_SM2_DSA_SM3 ||
		algo == TA_ALGO_ED25519 ||
		algo == TA_ALGO_ED448) {
		if (data_len > SZ_1K) {
			Log_Error("sign message length %ld should not exceed 1024\n", data_len);
			res = TEEC_ERROR_BAD_PARAMETERS;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err1;
		}
	} else {
		/* rsa and ecdsa signature can only be applied to hashed data, and the maximum digest length supported for hash algorithms is 64 */
		if (data_len > SHA512_DIGEST_SIZE) {
			Log_Error("sign message length %ld should not exceed %d\n", data_len, SHA512_DIGEST_SIZE);
			res = TEEC_ERROR_BAD_PARAMETERS;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err1;
		}
	}

err1:
	return res;
}

static TEEC_Result sign_set_op_param(struct hb_akcipher_params *akcipher_param, uint32_t algo,
												TEEC_Operation *op, uint32_t *param_type, uint32_t *count)
{
	TEEC_Result res = TEEC_SUCCESS;

	if (algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256 ||
		algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA384 ||
		algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA512) {
		res = rsa_pss_set_saltlen(op, param_type, akcipher_param->param_type.rsa_pss.saltlen);
		*count += 1U;
	} else if (algo == TA_ALG_SM2_DSA_SM3) {
		res =  sm2_dsa_set_id(op, param_type, &akcipher_param->param_type.sm2_dsa);
		*count += 1U;
	} else if (algo == TA_ALGO_ED25519 ||
		algo == TA_ALGO_ED448) {
		res =  eddsa_set_ctx(op, param_type, &akcipher_param->param_type.eddsa);
		*count += 2U;
	} else {
		*count = 0;
	}

	if (res) {
		Log_Error("akcipher algo 0x%x set param fail 0x%x\n", algo, res);
		res = TEEC_ERROR_BAD_PARAMETERS;
	}

	return res;
}

static TEEC_Result process_sign(struct hb_crypto_st *context, TEEC_Operation *op, uint32_t *param_type, uint32_t count, 
									const uint8_t *data, size_t data_len, uint8_t *sig, size_t *sig_len)
{
	TEEC_Result res = TEEC_SUCCESS;
	uint32_t origin;

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	op->params[count].tmpref.buffer = (void *)data;
	op->params[count].tmpref.size = data_len;
	param_type[count] = TEEC_MEMREF_TEMP_INPUT;
	count++;

	op->params[count].tmpref.buffer = sig;
	op->params[count].tmpref.size = *sig_len;
	param_type[count] = TEEC_MEMREF_TEMP_OUTPUT;

	op->paramTypes = TEEC_PARAM_TYPES(param_type[0], param_type[1], 
									 param_type[2], param_type[3]);

	res = TEEC_InvokeCommand(&context->sess, TA_AKCIPHER_CMD_SIGN, op, &origin);
	if (res != TEEC_SUCCESS && res != TEEC_ERROR_SHORT_BUFFER) {
		Log_Error("akcipher sign failed 0x%x origin 0x%x\n", res, origin);
		return res;
	}

	*sig_len = op->params[count].tmpref.size;

	return res;
}

static TEEC_Result hb_akcipher_sign_check(struct hb_crypto_st *context, 
								  struct hb_akcipher_params *akcipher_param, 
								  const uint8_t *data, size_t data_len, 
								  uint8_t *sig, size_t *sig_len)
{
	if (context == NULL || akcipher_param == NULL || data == NULL || data_len == 0U || sig == NULL || sig_len == NULL) {
		Log_Error("akcipher sign check param error %p %ld %p %p\n", data, data_len, sig, sig_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	return TEEC_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_akcipher_sign(struct hb_crypto_st *context, 
								  struct hb_akcipher_params *akcipher_param, 
								  const uint8_t *data, size_t data_len, 
								  uint8_t *sig, size_t *sig_len)
{
	TEEC_Operation op;
	TEEC_Result res = TEEC_SUCCESS;
	uint32_t count = 0;
	uint32_t algo;
	uint32_t param_type[TEEC_CONFIG_PAYLOAD_REF_COUNT] = {TEEC_NONE, TEEC_NONE, TEEC_NONE, TEEC_NONE};

	res = hb_akcipher_sign_check(context, akcipher_param, data, data_len, sig, sig_len);
	if (res != TEEC_SUCCESS) {
		return res;
	}

	algo = akcipher_param->algo;

	res = sign_check_data_len(algo, data_len);
	if (res != TEEC_SUCCESS) {
		Log_Error("check data len fail\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	memset(&op, 0, sizeof(op));

	res = sign_set_op_param(akcipher_param, algo, &op, param_type, &count);
	if (res) {
		Log_Error("set op param fail 0x%x\n", res);
		res = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	res = process_sign(context, &op, param_type, count, data, data_len, sig, sig_len);
	if (res) {
		Log_Error("process sign fail 0x%x\n", res);
	}

err1:
	return res;
}

static TEEC_Result process_verify(struct hb_crypto_st *context, TEEC_Operation *op, uint32_t *param_type, uint32_t count, 
									const uint8_t *data, size_t data_len, const uint8_t *sig, size_t sig_len)
{
	TEEC_Result res = TEEC_SUCCESS;
	uint32_t origin;

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	op->params[count].tmpref.buffer = (void *)data;
	op->params[count].tmpref.size = data_len;
	param_type[count] = TEEC_MEMREF_TEMP_INPUT;
	count++;

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	op->params[count].tmpref.buffer = (void *)sig;
	op->params[count].tmpref.size = sig_len;
	param_type[count] = TEEC_MEMREF_TEMP_INPUT;

	//print_buf_U8(op.params[0].tmpref.buffer, op.params[0].tmpref.size, "hb_akcipher_verify");

	op->paramTypes = TEEC_PARAM_TYPES(param_type[0], param_type[1], 
									 param_type[2], param_type[3]);

	res = TEEC_InvokeCommand(&context->sess, TA_AKCIPHER_CMD_VERIFY, op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("akcipher verify failed 0x%x origin 0x%x\n", res, origin);
	}

	return res;
}

static TEEC_Result hb_akcipher_verify_check(struct hb_crypto_st *context,
									 struct hb_akcipher_params *akcipher_param, 
									 const uint8_t *data, size_t data_len, 
									 const uint8_t *sig, size_t sig_len)

{
	if (context == NULL || akcipher_param == NULL || data == NULL || data_len == 0U || sig == NULL || sig_len == 0U) {
		Log_Error("akcipher verify check param error %p %ld %p %ld\n", data, data_len, sig, sig_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}
	
	return TEEC_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_akcipher_verify(struct hb_crypto_st *context,
									 struct hb_akcipher_params *akcipher_param, 
									 const uint8_t *data, size_t data_len, 
									 const uint8_t *sig, size_t sig_len)

{
	TEEC_Operation op;
	TEEC_Result res = TEEC_SUCCESS;
	uint32_t count = 0;
	uint32_t algo;
	uint32_t param_type[TEEC_CONFIG_PAYLOAD_REF_COUNT] = {TEEC_NONE, TEEC_NONE, TEEC_NONE, TEEC_NONE};

	res = hb_akcipher_verify_check(context, akcipher_param, data, data_len, sig, sig_len);
	if (res != TEEC_SUCCESS) {
		return res;
	}

	algo = akcipher_param->algo;

	res = sign_check_data_len(algo, data_len);
	if (res) {
		Log_Error("check data len fail\n");
		res = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	memset(&op, 0, sizeof(op));

	res = sign_set_op_param(akcipher_param, algo, &op, param_type, &count);
	if (res) {
		Log_Error("set op param fail 0x%x\n", res);
		res = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	res = process_verify(context, &op, param_type, count, data, data_len, sig, sig_len);
	if (res) {
		Log_Error("process sign fail 0x%x\n", res);
	}

err1:
	return res;
}

