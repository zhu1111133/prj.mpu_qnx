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

static TEEC_Result hb_crypto_sm9_prepare_tee_session(struct hb_crypto_st *context)
{
	TEEC_UUID uuid = TA_SM9_UUID;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL) {
		Log_Error("sm9 prepare tee session check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &context->ctx);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 init tee context failed with code 0x%x\n", res);
		return res;
	}

	/* Open a session with the TA */
	res = TEEC_OpenSession(&context->ctx, &context->sess, &uuid,
			       TEEC_LOGIN_PUBLIC, NULL, NULL, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 open session failed with code 0x%x origin 0x%x\n", res, origin);
		return res;
	}

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hb_crypto_sm9_destroy(struct hb_crypto_st *context)
{
	if (context == NULL)
		return;

	TEEC_CloseSession(&context->sess);
	TEEC_FinalizeContext(&context->ctx);
}

static TEEC_Result sm9_check_init_param(hb_sm9_config *sm9_config)
{
	if ((sm9_config->master_key == NULL) || (sm9_config->master_keylen != HSM_KEY_ID_LENGTH)) {
		Log_Error("sm9 check master key fail %p %d\n", sm9_config->master_key, sm9_config->master_keylen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if ((sm9_config->id == NULL) || (sm9_config->id_len == 0U) || (sm9_config->id_len >= SZ_8K)) {
		Log_Error("sm9 check id fail %p %ld\n", sm9_config->id, sm9_config->id_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	return TEEC_SUCCESS;
}

static TEEC_Result sm9_init(struct hb_crypto_st *context, hb_sm9_config *sm9_config)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (sm9_check_init_param(sm9_config)) {
		Log_Error("sm9 check init param fail\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT, (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 				(uint32_t)TEEC_MEMREF_TEMP_INPUT, (uint32_t)TEEC_NONE);

	op.params[0].value.a = sm9_config->algo;
	op.params[0].value.b = (uint32_t)sm9_config->mode;
	op.params[1].tmpref.buffer = (void *)sm9_config->master_key;
	op.params[1].tmpref.size = sm9_config->master_keylen;
	op.params[2].tmpref.buffer = (void *)sm9_config->id;
	op.params[2].tmpref.size = sm9_config->id_len;

	res = TEEC_InvokeCommand(&context->sess, TA_SM9_CMD_INIT, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 init algo %d failed 0x%x origin 0x%x\n", sm9_config->algo, res, origin);
	}

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_crypto_sm9_init(struct hb_crypto_st *context, hb_sm9_config *sm9_config)
{
	TEEC_Result res;

	if (context == NULL || sm9_config == NULL) {
		Log_Error("sm9 init check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	res = hb_crypto_sm9_prepare_tee_session(context);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 prepare session failed with error code 0x%x\n", res);
		return res;
	}

	res = sm9_init(context, sm9_config);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 init algo %d failed\n", sm9_config->algo);
		hb_crypto_sm9_destroy(context);
	}

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
static TEEC_Result sm9_encrypt(struct hb_crypto_st *context, uint8_t *in, size_t inlen, 
                            		uint8_t *out, size_t *outlen)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	size_t cipher_len;

	if (*outlen >= (inlen + SM9_ENC_PADDING_SIZE)) {
		cipher_len = inlen + SM9_ENC_PADDING_SIZE;
	} else {
		Log_Error("outlen length %ld is too short(%ld)\n", *outlen, inlen + SM9_ENC_PADDING_SIZE);
		*outlen = inlen + SM9_ENC_PADDING_SIZE;
		return TEEC_ERROR_SHORT_BUFFER;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT, (uint32_t)TEEC_MEMREF_TEMP_OUTPUT,
					 				(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);
	
	op.params[0].tmpref.buffer = (void *)in;
	op.params[0].tmpref.size = inlen;
	op.params[1].tmpref.buffer = out;
	op.params[1].tmpref.size = cipher_len;

	res = TEEC_InvokeCommand(&context->sess, TA_SM9_CMD_ENCRYPT, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 encrypt failed 0x%x origin 0x%x\n", res, origin);
	}

	if (res == TEEC_SUCCESS) {
		*outlen = op.params[1].tmpref.size;
	}

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_crypto_sm9_encrypt(struct hb_crypto_st *context, uint8_t *in, size_t inlen, 
                                          uint8_t *out, size_t *outlen)
{
	TEEC_Result res;

	if (context == NULL || in == NULL || inlen == 0U || out == NULL || outlen == NULL) {
		Log_Error("sm9 encrypt check param error %p %ld %p %p\n", in, inlen, out, outlen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (inlen > SZ_16K) {
		Log_Error("input length %ld should not exceed 16K\n", inlen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	res = sm9_encrypt(context, in, inlen, out, outlen);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 encrypt failed 0x%x\n", res);
	}

	return res;
}

static TEEC_Result sm9_decrypt(struct hb_crypto_st *context, uint8_t *in, size_t inlen, 
                                   uint8_t *out, size_t *outlen)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	size_t plain_len;

	if (*outlen >= (inlen - SM9_ENC_PADDING_SIZE)) {
		plain_len = inlen - SM9_ENC_PADDING_SIZE;
	} else {
		Log_Error("outlen length %ld is too short(%ld)\n", *outlen, inlen - SM9_ENC_PADDING_SIZE);
		*outlen = inlen - SM9_ENC_PADDING_SIZE;
		return TEEC_ERROR_SHORT_BUFFER;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT, (uint32_t)TEEC_MEMREF_TEMP_OUTPUT,
					 				(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);
	
	op.params[0].tmpref.buffer = (void *)in;
	op.params[0].tmpref.size = inlen;
	op.params[1].tmpref.buffer = out;
	op.params[1].tmpref.size = plain_len;

	res = TEEC_InvokeCommand(&context->sess, TA_SM9_CMD_DECRYPT, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 decrypt failed 0x%x origin 0x%x\n", res, origin);
	}

	if (res == TEEC_SUCCESS) {
		*outlen = op.params[1].tmpref.size;
	}

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_crypto_sm9_decrypt(struct hb_crypto_st *context, uint8_t *in, size_t inlen, 
                                                			uint8_t *out, size_t *outlen)
{
	TEEC_Result res;

	if (context == NULL || in == NULL || inlen == 0U || out == NULL || outlen == NULL) {
		Log_Error("sm9 decrypt check param error %p %ld %p %p\n", in, inlen, out, outlen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	/* cipherlen = plainlen + 96 */
	if (inlen > (SZ_16K + SM9_ENC_PADDING_SIZE)) {
		Log_Error("input length %ld should not exceed 16480\n", inlen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	res = sm9_decrypt(context, in, inlen, out, outlen);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 decrypt failed 0x%x\n", res);
	}

	return res;
}

static TEEC_Result sm9_sign(struct hb_crypto_st *context, uint8_t *data, size_t data_len, 
                              uint8_t *sig, size_t *sig_len)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	size_t signature_len;

	if (*sig_len >= SM9_SIGNATURE_SIZE) {
		signature_len = SM9_SIGNATURE_SIZE;
	} else {
		Log_Error("siglen length %ld is too short(%d)\n", *sig_len, SM9_SIGNATURE_SIZE);
		*sig_len = SM9_SIGNATURE_SIZE;
		return TEEC_ERROR_SHORT_BUFFER;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT, (uint32_t)TEEC_MEMREF_TEMP_OUTPUT,
					 				(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);
	
	op.params[0].tmpref.buffer = (void *)data;
	op.params[0].tmpref.size = data_len;
	op.params[1].tmpref.buffer = sig;
	op.params[1].tmpref.size = signature_len;

	res = TEEC_InvokeCommand(&context->sess, TA_SM9_CMD_SIGN, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 sign failed 0x%x origin 0x%x\n", res, origin);
	}

	if (res == TEEC_SUCCESS) {
		*sig_len = op.params[1].tmpref.size;
	}

	return res;
}
												
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_crypto_sm9_sign(struct hb_crypto_st *context, uint8_t *data, size_t data_len, 
                                                uint8_t *sig, size_t *sig_len)
{
	TEEC_Result res;

	if (context == NULL || data == NULL || data_len == 0U || sig == NULL || sig_len == NULL) {
		Log_Error("sm9 sign check param error %p %ld %p %p\n", data, data_len, sig, sig_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (data_len > SZ_1K) {
		Log_Error("sm9 sign length %ld should not exceed 1K\n", data_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	res = sm9_sign(context, data, data_len, sig, sig_len);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 sign failed 0x%x\n", res);
	}

	return res;
}

static TEEC_Result hb_crypto_sm9_verify_check(struct hb_crypto_st *context, uint8_t *data, size_t data_len, 
                                        uint8_t *sig, size_t sig_len, uint8_t *result)
{
	if (context == NULL || data == NULL || data_len == 0U || sig == NULL || result == NULL) {
		Log_Error("sm9 verify check param error %p %ld %p %ld %p\n", data, data_len, sig, sig_len, result);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (data_len > SZ_1K || sig_len != SM9_SIGNATURE_SIZE) {
		Log_Error("sm9 verify check len fail %ld %ld\n", data_len, sig_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	return TEEC_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_crypto_sm9_verify(struct hb_crypto_st *context, uint8_t *data, size_t data_len, 
                                        uint8_t *sig, size_t sig_len, uint8_t *result)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	res = hb_crypto_sm9_verify_check(context, data, data_len, sig, sig_len, result);
	if(res != TEEC_SUCCESS) {
		return res;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT, (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 				(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);
	
	op.params[0].tmpref.buffer = (void *)data;
	op.params[0].tmpref.size = data_len;
	op.params[1].tmpref.buffer = (void *)sig;
	op.params[1].tmpref.size = sig_len;

	res = TEEC_InvokeCommand(&context->sess, TA_SM9_CMD_VERIFY, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 verify failed 0x%x origin 0x%x\n", res, origin);
		*result = 1;
	} else {
		*result = 0;
	}

	return res;
}

static TEEC_Result sm9_check_keyexchange_param(sm9_kep_param *params)
{
	uint8_t *own_eph_key;
	uint8_t *peer_eph_key;
	uint32_t own_eph_keylen;
	uint32_t peer_eph_keylen;
	uint8_t *peer_id;
	size_t peer_idlen;

	own_eph_key = params->own_eph_key;
	peer_eph_key = params->peer_eph_key;
	own_eph_keylen = params->own_eph_keylen;
	peer_eph_keylen = params->peer_eph_keylen;
	peer_id = params->peer_id;
	peer_idlen = params->peer_idlen;

	if (own_eph_key == NULL || peer_eph_key == NULL || 
		own_eph_keylen != HSM_KEY_ID_LENGTH || peer_eph_keylen != HSM_KEY_ID_LENGTH ||
		peer_id == NULL || peer_idlen >= SZ_8K || peer_idlen == 0U) {
		Log_Error("sm9 key exchange check param error %p %d %p %d %p %ld\n", 
				own_eph_key, own_eph_keylen, peer_eph_key, peer_eph_keylen,
				peer_id, peer_idlen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	return TEEC_SUCCESS;
}

static TEEC_Result sm9_set_keyexchange_param(struct hb_crypto_st *context, sm9_kep_param *params)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (sm9_check_keyexchange_param(params)) {
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT, (uint32_t)TEEC_MEMREF_TEMP_INPUT, 
									(uint32_t)TEEC_MEMREF_TEMP_INPUT, (uint32_t)TEEC_MEMREF_TEMP_INPUT);

	op.params[0].value.a = (uint32_t)params->role;
	op.params[1].tmpref.buffer = (void *)params->peer_id;
	op.params[1].tmpref.size = params->peer_idlen;
	op.params[2].tmpref.buffer = (void *)params->own_eph_key;
	op.params[2].tmpref.size = params->own_eph_keylen;
	op.params[3].tmpref.buffer = (void *)params->peer_eph_key;
	op.params[3].tmpref.size = params->peer_eph_keylen;

	res = TEEC_InvokeCommand(&context->sess, TA_SM9_CMD_SET_KEYEXCHANGE_PARAM, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 key exchange set param failed 0x%x origin 0x%x\n", res, origin);
	}

	return res;
}

static TEEC_Result sm9_keyexchange(struct hb_crypto_st *context, sm9_kep_param *params,
									 	uint8_t *out_keyid_data, uint32_t *out_keyid_len)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_OUTPUT,
					 				(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	op.params[0].tmpref.buffer = out_keyid_data;
	op.params[0].tmpref.size = *out_keyid_len;

	res = TEEC_InvokeCommand(&context->sess, TA_SM9_CMD_KEYEXCHANGE, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 key exchange failed 0x%x origin 0x%x\n", res, origin);
	}

	*out_keyid_len = (uint32_t)op.params[0].tmpref.size;

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_crypto_sm9_keyexchange(struct hb_crypto_st *context, sm9_kep_param *params,
									 			uint8_t *out_keyid_data, uint32_t *out_keyid_len)
{
	TEEC_Result res;

	if (context == NULL || params == NULL || out_keyid_data == NULL || out_keyid_len == NULL) {
		Log_Error("sm9 key exchange check param error %p %p %p\n", params, out_keyid_data, out_keyid_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	res = sm9_set_keyexchange_param(context, params);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 set key exchange param failed 0x%x\n", res);
		return res;
	}

	res = sm9_keyexchange(context, params, out_keyid_data, out_keyid_len);
	if (res != TEEC_SUCCESS) {
		Log_Error("sm9 key exchange failed 0x%x\n", res);
	}

	return res;
}


