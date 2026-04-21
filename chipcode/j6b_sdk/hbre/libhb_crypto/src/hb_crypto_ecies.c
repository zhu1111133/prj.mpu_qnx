//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file hb_crypto_akcipher.c
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */
#include <crypto_ta.h>
#include <hb_crypto.h>
#include <hb_crypto_internal.h>

static TEEC_Result ecies_prepare_tee_session(struct hb_crypto_st *context)
{
	TEEC_UUID uuid = TA_ECIES_UUID;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL) {
		Log_Error("ecies prepare tee session check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &context->ctx);
	if (res != TEEC_SUCCESS) {
		Log_Error("ecies init tee context failed with code 0x%x\n", res);
		return res;
	}

	/* Open a session with the TA */
	res = TEEC_OpenSession(&context->ctx, &context->sess, &uuid,
			       TEEC_LOGIN_PUBLIC, NULL, NULL, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("ecies open tee session failed with code 0x%x origin 0x%x\n", res, origin);
	}

	return res;
}

static void ecies_terminate_tee_session(struct hb_crypto_st *context)
{
	if (context == NULL)
		return;

	TEEC_CloseSession(&context->sess);
	TEEC_FinalizeContext(&context->ctx);
}

static TEEC_Result ecies_check_mode_param(struct ecies_param_t *ecies_params)
{
	enum hash_algo 	kdf_hash_mode;
	enum hash_algo 	hmac_hash_mode;
	uint8_t *kdf_share_info_data;
	uint8_t *hmac_share_info_data;
	size_t kdf_share_info_len;
	size_t hmac_share_info_len;
	size_t hmac_key_len;

	kdf_hash_mode = ecies_params->kdf_hash_mode;
	hmac_hash_mode = ecies_params->hmac_hash_mode;
	kdf_share_info_data = ecies_params->kdf_share_info_data;
	hmac_share_info_data = ecies_params->hmac_share_info_data;
	kdf_share_info_len = ecies_params->kdf_share_info_len;
	hmac_share_info_len = ecies_params->hmac_share_info_len;
	hmac_key_len = ecies_params->hmac_key_len;

	if ((kdf_share_info_data == NULL && kdf_share_info_len != 0U) ||
		(hmac_share_info_data == NULL && hmac_share_info_len != 0U) ||
		kdf_share_info_len > SZ_1K || hmac_share_info_len > SZ_1K ||
		kdf_hash_mode > TA_ALGO_SM3 || hmac_hash_mode > TA_ALGO_SM3 ||
		hmac_key_len > ECIES_MAX_HMAC_KEY_SIZE || hmac_key_len < ECIES_MIN_HMAC_KEY_SIZE) {
		Log_Error("ecies check mode param fail %p %ld %p %ld %d %d %ld\n", kdf_share_info_data, 
			kdf_share_info_len, hmac_share_info_data, hmac_share_info_len,
			kdf_hash_mode, hmac_hash_mode, hmac_key_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	return TEEC_SUCCESS;
}

static TEEC_Result ecies_check_key(hb_ecies_config *ecies_config)
{
	if (ecies_config->key == NULL || ecies_config->keylen != HSM_KEY_ID_LENGTH) {
		Log_Error("ecies check keyid fail %p %d\n", ecies_config->key, ecies_config->keylen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	return TEEC_SUCCESS;
}

static TEEC_Result ecies_set_mode(struct hb_crypto_st *context, struct ecies_param_t *ecies_params)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL || ecies_params == NULL) {
		Log_Error("ecies set mode check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (ecies_check_mode_param(ecies_params)) {
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT, (uint32_t)TEEC_VALUE_INPUT, 
								(uint32_t)TEEC_MEMREF_TEMP_INPUT, (uint32_t)TEEC_MEMREF_TEMP_INPUT);

	op.params[0].value.a = (uint32_t)ecies_params->kdf_hash_mode;
	op.params[0].value.b = (uint32_t)ecies_params->hmac_hash_mode;
	op.params[1].value.a = (uint32_t)ecies_params->hmac_key_len;
	op.params[2].tmpref.buffer = (void *)ecies_params->kdf_share_info_data;
	op.params[2].tmpref.size = ecies_params->kdf_share_info_len;
	op.params[3].tmpref.buffer = (void *)ecies_params->hmac_share_info_data;
	op.params[3].tmpref.size = ecies_params->hmac_share_info_len;

	res = TEEC_InvokeCommand(&context->sess, TA_ECIES_CMD_SET_MODE, &op, &origin);
	if (res != TEEC_SUCCESS)
		Log_Error("ecies set mode failed 0x%x origin 0x%x\n", res, origin);

	return res;
}

static TEEC_Result ecies_init(struct hb_crypto_st *context, hb_ecies_config *ecies_config)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	uint32_t algo;

	if (context == NULL || ecies_config == NULL) {
		Log_Error("ecies init check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (ecies_check_key(ecies_config)) {
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT, (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 				(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	algo = ecies_config->algo;

	op.params[0].value.a = algo;
	op.params[1].tmpref.buffer = (void *)ecies_config->key;
	op.params[1].tmpref.size = ecies_config->keylen;

	res = TEEC_InvokeCommand(&context->sess, TA_ECIES_CMD_INIT, &op, &origin);
	if (res) {
		Log_Error("ecies init algo %d failed 0x%x origin 0x%x\n", algo, res, origin);
		return res;
	}

	res = ecies_set_mode(context, &ecies_config->ecies_param);
	if (res) {
		Log_Error("ecies algo 0x%x set mode fail 0x%x\n", algo, res);
		return res;
	}

	return res;
}

static TEEC_Result ecies_op(struct hb_crypto_st *context, uint32_t op_cmd,
								uint8_t *in, size_t inlen, uint8_t *out, size_t *outlen)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (context == NULL) {
		Log_Error("ecies op check NULL param\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	memset(&op, 0, sizeof(op));
	
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT, (uint32_t)TEEC_MEMREF_TEMP_OUTPUT,
									 (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	op.params[0].tmpref.buffer = (void *)in;
	op.params[0].tmpref.size = inlen;
	op.params[1].tmpref.buffer = out;
	op.params[1].tmpref.size = *outlen;
	
	res = TEEC_InvokeCommand(&context->sess, op_cmd, &op, &origin);
	if (res != TEEC_SUCCESS) {
		Log_Error("ecies cmd %d failed 0x%x origin 0x%x\n", op_cmd, res, origin);	
		return res;
	}

	*outlen = op.params[1].tmpref.size;

	return res;
}

static TEEC_Result ecies_enc_dec(bool is_encrypt, hb_ecies_config *ecies_config,
									 uint8_t *in, size_t inlen, uint8_t *out, size_t *outlen)
{
	struct hb_crypto_st ctx;
	TEEC_Result res;
	uint32_t cmd;

	if (ecies_config == NULL || in == NULL || inlen == 0U || out == NULL || outlen == NULL) {
		Log_Error("ecies check param error %p %ld %p %p\n", in, inlen, out, outlen);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	res = ecies_prepare_tee_session(&ctx);
	if(res != TEEC_SUCCESS) {
		Log_Error("ecies prepare session failed with code 0x%x\n",res);
		return res;
	}

	res = ecies_init(&ctx, ecies_config);
	if (res) {
		Log_Error("ecies algo 0x%x init fail 0x%x\n", ecies_config->algo, res);
		ecies_terminate_tee_session(&ctx);
		return res;
	}

	cmd = is_encrypt ? TA_ECIES_CMD_ENC : TA_ECIES_CMD_DEC;

	res = ecies_op(&ctx, cmd, in, inlen, out, outlen);
	if (res) {
		Log_Error("ecies algo 0x%x op fail 0x%x\n", ecies_config->algo, res);
	}

	ecies_terminate_tee_session(&ctx);
	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_crypto_ecies_encrypt(hb_ecies_config *ecies_config,
									   		uint8_t *in, size_t inlen,
									   		uint8_t *out, size_t *outlen)
{
	if (ecies_config == NULL) {
		Log_Error("ecies encrypt check config error\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (ecies_config->mode != EN_MODE_ENCRYPT) {
		Log_Error("ecies encrypt check mode %d error\n", ecies_config->mode);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (inlen > SZ_16K) {
		Log_Error("ecies plain length %ld should not exceed %d\n", inlen, SZ_16K);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	return ecies_enc_dec(1, ecies_config, in, inlen, out, outlen);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_crypto_ecies_decrypt(hb_ecies_config *ecies_config,
									   		uint8_t *in, size_t inlen,
									   		uint8_t *out, size_t *outlen)
{
	size_t max_cipher_len = SZ_16K + ECIES_MAX_PADDING_SIZE;

	if (ecies_config == NULL) {
		Log_Error("ecies decrypt check config error\n");
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (ecies_config->mode != EN_MODE_DECRYPT) {
		Log_Error("ecies encrypt check mode %d error\n", ecies_config->mode);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (inlen > max_cipher_len) {
		Log_Error("ecies cipher length %ld should not exceed %ld\n", inlen, max_cipher_len);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	return ecies_enc_dec(0, ecies_config, in, inlen, out, outlen);
}

