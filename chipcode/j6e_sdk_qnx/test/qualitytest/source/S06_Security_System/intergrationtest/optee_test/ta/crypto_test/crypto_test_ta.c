// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

#include <inttypes.h>

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <utee_defines.h>

#include <crypto_test_ta.h>
#include <aead_ta.h>
#include <akcipher_ta.h>
#include <md_ta.h>
#include <skcipher_ta.h>
#include <hb_gmac_pta.h>

uint8_t label[100];
uint32_t label_len = sizeof(label);

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
TEE_Result TA_CreateEntryPoint(void)
{
	/* Nothing to do */
	return TEE_SUCCESS;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void TA_DestroyEntryPoint(void)
{
	/* Nothing to do */
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
TEE_Result TA_OpenSessionEntryPoint(uint32_t __unused param_types,
					TEE_Param __unused params[4],
					void __unused **session)
{
	TEE_GenerateRandom(label, label_len);

	return TEE_SUCCESS;
}


//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void TA_CloseSessionEntryPoint(void __unused *session)
{
	return;
}

static TEE_Result open_session(TEE_UUID uuid, TEE_TASessionHandle *session)
{
	TEE_Result res;
	TEE_Param params[4];
	uint32_t ret_orig = 0;

	res = TEE_OpenTASession(&uuid, TEE_TIMEOUT_INFINITE, 0, params, session, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
	}

	return res;
}

static void close_session(TEE_TASessionHandle session)
{
	TEE_CloseTASession(session);
	return;
}

static TEE_Result md_test(uint32_t algo, uint8_t *keyid_buf, uint32_t keyid_size, uint32_t buffer_len)
{
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	TEE_UUID uuid = TA_MD_UUID;
	uint32_t param_types;
	uint32_t ret_orig = 0;
	uint8_t *buffer = NULL;
	uint8_t digest[64];
	uint32_t digest_len;

	res = open_session(uuid, &session);
	if (TEE_SUCCESS != res) {
		EMSG("open session failed! ret 0x%x\n", res);
		return res;
	}

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params[0].value.a = algo;
	params[1].memref.buffer = keyid_buf;
	params[1].memref.size = keyid_size;
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_MD_CMD_INIT, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_MD_CMD_INIT failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	buffer = TEE_Malloc(buffer_len, TEE_USER_MEM_HINT_NO_FILL_ZERO);
	if (buffer == NULL) {
		EMSG("malloc len 0x%x buffer failed\n", buffer_len);
		goto _exit;
	}
	TEE_GenerateRandom(buffer, buffer_len);

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params[0].memref.buffer = buffer;
	params[0].memref.size = buffer_len;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_MD_CMD_UPDATE, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_MD_CMD_UPDATE failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	digest_len = sizeof(digest);

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params[0].memref.buffer = NULL;
	params[0].memref.size = 0;
	params[1].memref.buffer = digest;
	params[1].memref.size = digest_len;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_MD_CMD_FINAL, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_MD_CMD_FINAL failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	digest_len = params[1].memref.size;

_exit:
	close_session(session);
	if (buffer != NULL) {
		TEE_Free(buffer);
	}

	return res;
}

static TEE_Result gmac_test(uint32_t algo, uint8_t *keyid_buf, uint32_t keyid_size, uint32_t buffer_len)
{
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	TEE_UUID uuid = TA_GMAC_UUID;
	uint32_t param_types;
	uint32_t ret_orig = 0;
	uint8_t *buffer = NULL;
	uint8_t mac[16];
	uint32_t mac_len;
	uint8_t iv[16];
	uint32_t iv_len;

	res = open_session(uuid, &session);
	if (TEE_SUCCESS != res) {
		EMSG("open session failed! ret 0x%x\n", res);
		return res;
	}

	iv_len = 12;
	TEE_GenerateRandom(iv, iv_len);

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_NONE);

	params[0].value.a = algo;
	params[1].memref.buffer = keyid_buf;
	params[1].memref.size = keyid_size;
	params[2].memref.buffer = iv;
	params[2].memref.size = iv_len;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_GMAC_CMD_INIT, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_MD_CMD_INIT failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	buffer = TEE_Malloc(buffer_len, TEE_USER_MEM_HINT_NO_FILL_ZERO);
	if (buffer == NULL) {
		EMSG("malloc len 0x%x buffer failed\n", buffer_len);
		goto _exit;
	}
	TEE_GenerateRandom(buffer, buffer_len);

	mac_len = sizeof(mac);

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT, TEE_PARAM_TYPE_NONE);

	params[0].memref.buffer = buffer;
	params[0].memref.size = buffer_len;
	params[1].value.a = buffer_len;
	params[2].memref.buffer = mac;
	params[2].memref.size = mac_len;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_GMAC_CMD_GENERATE, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_GMAC_CMD_GENERATE failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	mac_len = params[2].memref.size;

_exit:
	close_session(session);
	if (buffer != NULL) {
		TEE_Free(buffer);
	}

	return res;
}

static TEE_Result aead_encrypt(uint32_t algo, uint8_t *keyid_buf, uint32_t keyid_size, 
								uint8_t *iv, uint32_t iv_len, uint8_t *aad, uint32_t aad_len, 
								uint8_t *tag, uint32_t tag_len,
								uint8_t *in, uint32_t in_len, uint8_t *out, uint32_t *out_len)
{
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	TEE_UUID uuid = TA_AEAD_UUID;
	uint32_t param_types;
	uint32_t ret_orig = 0;
	uint32_t return_size;

	res = open_session(uuid, &session);
	if (TEE_SUCCESS != res) {
		EMSG("open session failed! ret 0x%x\n", res);
		return res;
	}

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_VALUE_INPUT);
	
	params[0].value.a = (algo << 16U) | EN_MODE_ENCRYPT;
	params[0].value.b = tag_len;
	params[1].memref.buffer = keyid_buf;
	params[1].memref.size = keyid_size;
	params[2].memref.buffer = iv;
	params[2].memref.size = iv_len;
	params[3].value.a = aad_len;
	params[3].value.b = in_len;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_INIT, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_AEAD_CMD_INIT failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	if (aad_len != 0) {
		param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

		params[0].memref.buffer = aad;
		params[0].memref.size = aad_len;

		res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_SET_AAD, param_types, params, &ret_orig);
		if (TEE_SUCCESS != res) {
			EMSG("TA_AEAD_CMD_SET_AAD failed! ret 0x%x origin 0x%x\n", res, ret_orig);
			goto _exit;
		}
	}

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params[0].memref.buffer = tag;
	params[0].memref.size = tag_len;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_SET_TAG, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_AEAD_CMD_SET_TAG failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params[0].memref.buffer = in;
	params[0].memref.size = in_len;
	params[1].memref.buffer = out;
	params[1].memref.size = *out_len;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_UPDATE_DATA, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_AEAD_CMD_UPDATE_DATA failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	return_size = params[1].memref.size;

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params[0].memref.buffer = NULL;
	params[0].memref.size = 0;
	params[1].memref.buffer = NULL;
	params[1].memref.size = 0;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_ENC_FINAL, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_AEAD_CMD_ENC_FINAL failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}
	return_size += params[1].memref.size;

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params[0].memref.buffer = tag;
	params[0].memref.size = tag_len;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_GET_TAG, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_AEAD_CMD_GET_TAG failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	*out_len = return_size;

_exit:
	close_session(session);

	return res;
}

static TEE_Result aead_decrypt(uint32_t algo, uint8_t *keyid_buf, uint32_t keyid_size, 
								uint8_t *iv, uint32_t iv_len, uint8_t *aad, uint32_t aad_len, 
								uint8_t *tag, uint32_t tag_len,
								uint8_t *in, uint32_t in_len, uint8_t *out, uint32_t *out_len)
{
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	TEE_UUID uuid = TA_AEAD_UUID;
	uint32_t param_types;
	uint32_t ret_orig = 0;
	uint32_t return_size;

	res = open_session(uuid, &session);
	if (TEE_SUCCESS != res) {
		EMSG("open session failed! ret 0x%x\n", res);
		return res;
	}

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_VALUE_INPUT);
	
	params[0].value.a = (algo << 16U) | EN_MODE_DECRYPT;
	params[0].value.b = tag_len;
	params[1].memref.buffer = keyid_buf;
	params[1].memref.size = keyid_size;
	params[2].memref.buffer = iv;
	params[2].memref.size = iv_len;
	params[3].value.a = aad_len;
	params[3].value.b = in_len;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_INIT, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_AEAD_CMD_INIT failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	if (aad_len != 0) {
		param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

		params[0].memref.buffer = aad;
		params[0].memref.size = aad_len;

		res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_SET_AAD, param_types, params, &ret_orig);
		if (TEE_SUCCESS != res) {
			EMSG("TA_AEAD_CMD_SET_AAD failed! ret 0x%x origin 0x%x\n", res, ret_orig);
			goto _exit;
		}
	}

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params[0].memref.buffer = tag;
	params[0].memref.size = tag_len;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_SET_TAG, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_AEAD_CMD_SET_TAG failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params[0].memref.buffer = in;
	params[0].memref.size = in_len;
	params[1].memref.buffer = out;
	params[1].memref.size = *out_len;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_UPDATE_DATA, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_AEAD_CMD_UPDATE_DATA failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	return_size = params[1].memref.size;

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params[0].memref.buffer = NULL;
	params[0].memref.size = 0;
	params[1].memref.buffer = NULL;
	params[1].memref.size = 0;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_DEC_FINAL, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_AEAD_CMD_DEC_FINAL failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	return_size += params[1].memref.size;
	*out_len = return_size;

_exit:
	close_session(session);

	return res;
}

static TEE_Result aead_test(uint32_t algo, uint8_t *keyid_buf, uint32_t keyid_size, uint32_t buffer_len)
{
	TEE_Result res;
	uint8_t *pt = NULL;
	uint8_t *ct = NULL;
	uint8_t *re_pt = NULL;
	uint32_t ct_len;
	uint32_t re_pt_len;
	uint8_t iv[16];
	uint32_t iv_len;
	uint8_t aad[128];
	uint32_t aad_len;
	uint8_t tag[16];
	uint32_t tag_len;

	iv_len = 12;
	TEE_GenerateRandom(iv, iv_len);
	aad_len = 128;
	TEE_GenerateRandom(aad, aad_len);
	tag_len = 16;

	pt = TEE_Malloc(buffer_len, TEE_USER_MEM_HINT_NO_FILL_ZERO);
	if (pt == NULL) {
		EMSG("malloc len 0x%x buffer failed\n", buffer_len);
		goto _exit;
	}
	TEE_GenerateRandom(pt, buffer_len);

	ct_len = buffer_len;
	ct = TEE_Malloc(ct_len, TEE_USER_MEM_HINT_NO_FILL_ZERO);
	if (ct == NULL) {
		EMSG("malloc len 0x%x buffer failed\n", ct_len);
		goto _exit;
	}

	res = aead_encrypt(algo, keyid_buf, keyid_size, iv, iv_len, aad, aad_len, tag, tag_len, pt, buffer_len, ct, &ct_len);
	if (res != 0) {
		EMSG("aead encrypt fail 0x%x\n", res);
		goto _exit;
	}

	re_pt_len = buffer_len;
	re_pt = TEE_Malloc(re_pt_len, TEE_USER_MEM_HINT_NO_FILL_ZERO);
	if (re_pt == NULL) {
		EMSG("malloc len 0x%x buffer failed\n", re_pt_len);
		goto _exit;
	}

	res = aead_decrypt(algo, keyid_buf, keyid_size, iv, iv_len, aad, aad_len, tag, tag_len, ct, ct_len, re_pt, &re_pt_len);
	if (res != 0) {
		EMSG("aead decrypt fail 0x%x\n", res);
		goto _exit;
	}

	if (buffer_len != re_pt_len) {
		EMSG("aead test check len fail 0x%x 0x%x\n", buffer_len, re_pt_len);
		res = TEE_ERROR_BAD_STATE;
		goto _exit;
	}

	res = TEE_MemCompare(pt, re_pt, buffer_len);
	if (res != 0) {
		EMSG("aead test fail\n");
		goto _exit;
	}

_exit:
	if (pt != NULL) {
		TEE_Free(pt);
	}
	if (ct != NULL) {
		TEE_Free(ct);
	}
	if (re_pt != NULL) {
		TEE_Free(re_pt);
	}

	return res;
}

static TEE_Result skcipher_process(uint32_t algo, uint32_t mode, uint8_t *keyid_buf, uint32_t keyid_size, 
								uint8_t *iv, uint32_t iv_len,
								uint8_t *in, uint32_t in_len, uint8_t *out, uint32_t *out_len)
{
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	TEE_UUID uuid = TA_SKCIPHER_UUID;
	uint32_t param_types;
	uint32_t ret_orig = 0;
	uint32_t return_size;
	uint32_t remain_size;
	uint8_t *remain_out = NULL;

	res = open_session(uuid, &session);
	if (TEE_SUCCESS != res) {
		EMSG("open session failed! ret 0x%x\n", res);
		return res;
	}

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_NONE);
	
	params[0].value.a = algo;
	params[0].value.b = mode;
	params[1].memref.buffer = keyid_buf;
	params[1].memref.size = keyid_size;
	params[2].memref.buffer = iv;
	params[2].memref.size = iv_len;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_SKCIPHER_CMD_INIT, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_SKCIPHER_CMD_INIT failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params[0].memref.buffer = in;
	params[0].memref.size = in_len;
	params[1].memref.buffer = out;
	params[1].memref.size = *out_len;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_SKCIPHER_CMD_UPDATE, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_SKCIPHER_CMD_UPDATE failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	return_size = params[1].memref.size;
	remain_size = *out_len - return_size;
	if (remain_size != 0) {
		remain_out = out + return_size;
	}

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params[0].memref.buffer = NULL;
	params[0].memref.size = 0;
	params[1].memref.buffer = remain_out;
	params[1].memref.size = remain_size;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_SKCIPHER_CMD_FINAL, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_SKCIPHER_CMD_FINAL failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	return_size += params[1].memref.size;
	*out_len = return_size;

_exit:
	close_session(session);

	return res;
}

static TEE_Result skcipher_test(uint32_t algo, int64_t keyid1, int64_t keyid2, uint32_t buffer_len)
{
	TEE_Result res;
	uint8_t *pt = NULL;
	uint8_t *ct = NULL;
	uint8_t *re_pt = NULL;
	uint32_t ct_len;
	uint32_t re_pt_len;
	uint8_t iv[16];
	uint32_t iv_len;
	uint8_t keyid_buf[16];
	uint32_t keyid_size;
	uint8_t *iv_buf;

	TEE_MemFill(keyid_buf, 0, sizeof(keyid_buf));

	if (algo == TA_ALGO_AES_XTS || algo == TA_ALGO_SM4_XTS) {
		TEE_MemMove(keyid_buf, &keyid1, sizeof(keyid1));
		TEE_MemMove(keyid_buf + sizeof(keyid1), &keyid2, sizeof(keyid2));
		keyid_size = sizeof(keyid1) + sizeof(keyid2);
	} else {
		TEE_MemMove(keyid_buf, &keyid1, sizeof(keyid1));
		keyid_size = sizeof(keyid1);
	}

	iv_len = sizeof(iv);
	TEE_GenerateRandom(iv, iv_len);

	if (algo == TA_ALGO_AES_ECB || algo == TA_ALGO_SM4_ECB) {
		iv_buf = NULL;
		iv_len = 0;
	} else {
		iv_buf = iv;
		iv_len = sizeof(iv);
	}

	pt = TEE_Malloc(buffer_len, TEE_USER_MEM_HINT_NO_FILL_ZERO);
	if (pt == NULL) {
		EMSG("malloc len 0x%x buffer failed\n", buffer_len);
		goto _exit;
	}
	TEE_GenerateRandom(pt, buffer_len);

	ct_len = buffer_len;
	ct = TEE_Malloc(ct_len, TEE_USER_MEM_HINT_NO_FILL_ZERO);
	if (ct == NULL) {
		EMSG("malloc len 0x%x buffer failed\n", ct_len);
		goto _exit;
	}

	res = skcipher_process(algo, EN_MODE_ENCRYPT, keyid_buf, keyid_size, iv_buf, iv_len, pt, buffer_len, ct, &ct_len);
	if (res != 0) {
		EMSG("skcipher encrypt fail 0x%x\n", res);
		goto _exit;
	}

	re_pt_len = buffer_len;
	re_pt = TEE_Malloc(re_pt_len, TEE_USER_MEM_HINT_NO_FILL_ZERO);
	if (re_pt == NULL) {
		EMSG("malloc len 0x%x buffer failed\n", re_pt_len);
		goto _exit;
	}

	res = skcipher_process(algo, EN_MODE_DECRYPT, keyid_buf, keyid_size, iv_buf, iv_len, ct, ct_len, re_pt, &re_pt_len);
	if (res != 0) {
		EMSG("skcipher decrypt fail 0x%x\n", res);
		goto _exit;
	}

	if (buffer_len != re_pt_len) {
		EMSG("skcipher test check len fail 0x%x 0x%x\n", buffer_len, re_pt_len);
		res = TEE_ERROR_BAD_STATE;
		goto _exit;
	}

	res = TEE_MemCompare(pt, re_pt, buffer_len);
	if (res != 0) {
		EMSG("skcipher test fail\n");
		goto _exit;
	}

_exit:
	if (pt != NULL) {
		TEE_Free(pt);
	}
	if (ct != NULL) {
		TEE_Free(ct);
	}
	if (re_pt != NULL) {
		TEE_Free(re_pt);
	}

	return res;
}

static TEE_Result TA_hash_test(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	TEE_Result res;
	uint32_t algo;
	uint32_t buffer_len;

//	if (session == NULL)
//		return TEE_ERROR_BAD_PARAMETERS;
	EMSG("param_types 0x%x 0x%x\n", param_types, exp_param_types);
	if (param_types != exp_param_types) {
		EMSG("param_types 0x%x 0x%x\n", param_types, exp_param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	algo = params[0].value.a;
	buffer_len = HASH_SIZE;

	res = md_test(algo, NULL, 0, buffer_len);

	return res;
}

static TEE_Result TA_hmac_test(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	TEE_Result res;
	uint32_t algo;
	uint32_t buffer_len;
	int64_t keyid;
	
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	algo = params[0].value.a;
	buffer_len = HASH_SIZE;
	keyid = (int64_t)params[0].value.b;

	res = md_test(algo, (uint8_t *)&keyid, sizeof(keyid), buffer_len);

	return res;
}

static TEE_Result TA_cmac_test(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	TEE_Result res;
	uint32_t algo;
	uint32_t buffer_len;
	int64_t keyid;
	
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	algo = params[0].value.a;
	buffer_len = SZ_256K;
	keyid = (int64_t)params[0].value.b;

	res = md_test(algo, (uint8_t *)&keyid, sizeof(keyid), buffer_len);

	return res;
}

static TEE_Result TA_gmac_test(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	TEE_Result res;
	uint32_t algo;
	uint32_t buffer_len;
	int64_t keyid;
	
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	algo = params[0].value.a;
	buffer_len = SZ_256K;
	keyid = (int64_t)params[0].value.b;

	res = gmac_test(algo, (uint8_t *)&keyid, sizeof(keyid), buffer_len);

	return res;
}

static TEE_Result TA_aead_test(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	TEE_Result res;
	uint32_t algo;
	uint32_t buffer_len;
	int64_t keyid;

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	algo = params[0].value.a;
	buffer_len = SZ_256K;
	keyid = (int64_t)params[0].value.b;

	res = aead_test(algo, (uint8_t *)&keyid, sizeof(keyid), buffer_len);

	return res;
}

static TEE_Result TA_skcipher_test(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	TEE_Result res;
	uint32_t algo;
	uint32_t buffer_len;
	int64_t keyid1;
	int64_t keyid2;

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	algo = params[0].value.a;
	buffer_len = SZ_256K;
	keyid1 = (int64_t)params[1].value.a;
	keyid2 = (int64_t)params[1].value.b;

	res = skcipher_test(algo, keyid1, keyid2, buffer_len);

	return res;
}

static TEE_Result akcipher_sign(uint32_t algo, uint8_t *keyid_buf, uint32_t keyid_size, 
								uint8_t *msg, uint32_t msg_len, uint8_t *sig, uint32_t *sig_len)
{
	TEE_Param params[4];
	uint32_t type[4] = {TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE};
	TEE_Result res;
	TEE_TASessionHandle session;
	TEE_UUID uuid = TA_AKCIPHER_UUID;
	uint32_t param_types;
	uint32_t ret_orig = 0;
	int count;

	res = open_session(uuid, &session);
	if (TEE_SUCCESS != res) {
		EMSG("open session failed! ret 0x%x\n", res);
		return res;
	}

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	
	params[0].value.a = algo;
	params[0].value.b = EN_MODE_SIGN;
	params[1].memref.buffer = keyid_buf;
	params[1].memref.size = keyid_size;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AKCIPHER_CMD_INIT, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_AKCIPHER_CMD_INIT failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	if (algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256 ||
		algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA384 ||
		algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA512) {
		params[0].value.a = (uint32_t)-1;
		type[0] = TEE_PARAM_TYPE_VALUE_INPUT;
		count = 1;
	} else if (algo == TA_ALG_SM2_DSA_SM3) {
		//res =  sm2_dsa_set_id(op, param_type, &akcipher_param->param_type.sm2_dsa);
		count = 1;
	} else if (algo == TA_ALGO_ED25519 || algo == TA_ALGO_ED448) {
		//res =  eddsa_set_ctx(op, param_type, &akcipher_param->param_type.eddsa);
		count = 2;
	} else {
		count = 0;
	}

	params[count].memref.buffer = msg;
	params[count].memref.size = msg_len;
	type[count] = TEE_PARAM_TYPE_MEMREF_INPUT;
	count++;
	params[count].memref.buffer = sig;
	params[count].memref.size = *sig_len;
	type[count] = TEE_PARAM_TYPE_MEMREF_OUTPUT;

	param_types = TEE_PARAM_TYPES(type[0], type[1], type[2], type[3]);

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AKCIPHER_CMD_SIGN, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_AKCIPHER_CMD_SIGN failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	*sig_len = params[count].memref.size;

_exit:
	close_session(session);

	return res;
}

static TEE_Result akcipher_verify(uint32_t algo, uint8_t *keyid_buf, uint32_t keyid_size, 
								uint8_t *msg, uint32_t msg_len, uint8_t *sig, uint32_t sig_len)
{
	TEE_Param params[4];
	uint32_t type[4] = {TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE};
	TEE_Result res;
	TEE_TASessionHandle session;
	TEE_UUID uuid = TA_AKCIPHER_UUID;
	uint32_t param_types;
	uint32_t ret_orig = 0;
	int count;

	res = open_session(uuid, &session);
	if (TEE_SUCCESS != res) {
		EMSG("open session failed! ret 0x%x\n", res);
		return res;
	}

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	
	params[0].value.a = algo;
	params[0].value.b = EN_MODE_VERIFY;
	params[1].memref.buffer = keyid_buf;
	params[1].memref.size = keyid_size;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AKCIPHER_CMD_INIT, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_AKCIPHER_CMD_INIT failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	if (algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256 ||
		algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA384 ||
		algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA512) {
		params[0].value.a = (uint32_t)-1;
		type[0] = TEE_PARAM_TYPE_VALUE_INPUT;
		count = 1;
	} else if (algo == TA_ALG_SM2_DSA_SM3) {
		//res =  sm2_dsa_set_id(op, param_type, &akcipher_param->param_type.sm2_dsa);
		count = 1;
	} else if (algo == TA_ALGO_ED25519 || algo == TA_ALGO_ED448) {
		//res =  eddsa_set_ctx(op, param_type, &akcipher_param->param_type.eddsa);
		count = 2;
	} else {
		count = 0;
	}

	params[count].memref.buffer = msg;
	params[count].memref.size = msg_len;
	type[count] = TEE_PARAM_TYPE_MEMREF_INPUT;
	count++;
	params[count].memref.buffer = sig;
	params[count].memref.size = sig_len;
	type[count] = TEE_PARAM_TYPE_MEMREF_INPUT;

	param_types = TEE_PARAM_TYPES(type[0], type[1], type[2], type[3]);

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AKCIPHER_CMD_VERIFY, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_AKCIPHER_CMD_VERIFY failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

_exit:
	close_session(session);

	return res;
}

static TEE_Result rsa_sign_test(uint32_t algo, uint8_t *keyid_buf, uint32_t keyid_size, uint32_t buffer_len)
{
	TEE_Result res;
	uint8_t msg[64];
	uint8_t *sig = NULL;
	uint32_t sig_len;

	TEE_GenerateRandom(msg, buffer_len);

	sig_len = 512;
	sig = TEE_Malloc(sig_len, TEE_USER_MEM_HINT_NO_FILL_ZERO);
	if (sig == NULL) {
		EMSG("malloc len 0x%x buffer failed\n", sig_len);
		goto _exit;
	}

	res = akcipher_sign(algo, keyid_buf, keyid_size, msg, buffer_len, sig, &sig_len);
	if (res != 0) {
		EMSG("rsa sign fail 0x%x\n", res);
		goto _exit;
	}

	res = akcipher_verify(algo, keyid_buf, keyid_size, msg, buffer_len, sig, sig_len);
	if (res != 0) {
		EMSG("rsa verify fail 0x%x\n", res);
		goto _exit;
	}

_exit:
	if (sig != NULL) {
		TEE_Free(sig);
	}
	return res;
}

static TEE_Result TA_rsa_sign_test(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	TEE_Result res;
	uint32_t algo;
	uint32_t buffer_len;
	int64_t keyid;
	
	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	algo = params[0].value.a;
	keyid = (int64_t)params[0].value.b;

	if (algo == TA_ALGO_RSASSA_PKCS1_V1_5_SHA256 || algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256) {
		buffer_len = 32;
	} else if (algo == TA_ALGO_RSASSA_PKCS1_V1_5_SHA384 || algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA384) {
		buffer_len = 48;
	} else if (algo == TA_ALGO_RSASSA_PKCS1_V1_5_SHA512 || algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA512) {
		buffer_len = 64;
	} else {
		EMSG("unsupport rsa sign algo %d\n", algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = rsa_sign_test(algo, (uint8_t *)&keyid, sizeof(keyid), buffer_len);

	return res;
}


static TEE_Result akcipher_encrypt_process(uint32_t algo, uint32_t cmd, uint8_t *keyid_buf, uint32_t keyid_size, 
								uint8_t *in, uint32_t in_len, uint8_t *out, uint32_t *out_len)
{
	TEE_Param params[4];
	uint32_t type[4] = {TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE};
	TEE_Result res;
	TEE_TASessionHandle session;
	TEE_UUID uuid = TA_AKCIPHER_UUID;
	uint32_t param_types;
	uint32_t ret_orig = 0;
	int count;
	uint32_t mode;

	res = open_session(uuid, &session);
	if (TEE_SUCCESS != res) {
		EMSG("open session failed! ret 0x%x\n", res);
		return res;
	}

	if (cmd == TA_AKCIPHER_CMD_ENC) {
		mode = EN_MODE_ENCRYPT;
	} else {
		mode = EN_MODE_DECRYPT;
	}

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	
	params[0].value.a = algo;
	params[0].value.b = mode;
	params[1].memref.buffer = keyid_buf;
	params[1].memref.size = keyid_size;

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AKCIPHER_CMD_INIT, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("TA_AKCIPHER_CMD_INIT failed! ret 0x%x origin 0x%x\n", res, ret_orig);
		goto _exit;
	}

	if (algo == TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA256 ||
		algo == TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA384 ||
		algo == TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA512) {
		params[0].memref.buffer = label;
		params[0].memref.size = label_len;
		type[0] = TEE_PARAM_TYPE_MEMREF_INPUT;
		count = 1;
	} else {
		count = 0;
	}

	params[count].memref.buffer = in;
	params[count].memref.size = in_len;
	type[count] = TEE_PARAM_TYPE_MEMREF_INPUT;
	count++;
	params[count].memref.buffer = out;
	params[count].memref.size = *out_len;
	type[count] = TEE_PARAM_TYPE_MEMREF_OUTPUT;

	param_types = TEE_PARAM_TYPES(type[0], type[1], type[2], type[3]);

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, cmd, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("cmd %d failed! ret 0x%x origin 0x%x\n", cmd, res, ret_orig);
		goto _exit;
	}

	*out_len = params[1].memref.size;

_exit:
	close_session(session);

	return res;
}

static TEE_Result rsa_enc_test(uint32_t algo, uint8_t *keyid_buf, uint32_t keyid_size, uint32_t buffer_len)
{
	TEE_Result res;
	uint8_t *pt = NULL;
	uint8_t *ct = NULL;
	uint8_t *re_pt = NULL;
	uint32_t ct_len;
	uint32_t re_pt_len;

	pt = TEE_Malloc(buffer_len, TEE_USER_MEM_HINT_NO_FILL_ZERO);
	if (pt == NULL) {
		EMSG("malloc len 0x%x buffer failed\n", buffer_len);
		goto _exit;
	}
	TEE_GenerateRandom(pt, buffer_len);

	ct_len = 512;
	ct = TEE_Malloc(ct_len, TEE_USER_MEM_HINT_NO_FILL_ZERO);
	if (ct == NULL) {
		EMSG("malloc len 0x%x buffer failed\n", ct_len);
		goto _exit;
	}

	res = akcipher_encrypt_process(algo, TA_AKCIPHER_CMD_ENC, keyid_buf, keyid_size, pt, buffer_len, ct, &ct_len);
	if (res != 0) {
		EMSG("rsa encrypt fail 0x%x\n", res);
		goto _exit;
	}

	re_pt_len = buffer_len;
	re_pt = TEE_Malloc(re_pt_len, TEE_USER_MEM_HINT_NO_FILL_ZERO);
	if (re_pt == NULL) {
		EMSG("malloc len 0x%x buffer failed\n", re_pt_len);
		goto _exit;
	}

	res = akcipher_encrypt_process(algo, TA_AKCIPHER_CMD_DEC, keyid_buf, keyid_size, ct, ct_len, re_pt, &re_pt_len);
	if (res != 0) {
		EMSG("rsa decrypt fail 0x%x\n", res);
		goto _exit;
	}

	if (buffer_len != re_pt_len) {
		EMSG("rsa test check len fail 0x%x 0x%x\n", buffer_len, re_pt_len);
		res = TEE_ERROR_BAD_STATE;
		goto _exit;
	}

	res = TEE_MemCompare(pt, re_pt, buffer_len);
	if (res != 0) {
		EMSG("skcipher test fail\n");
		goto _exit;
	}

_exit:
	if (pt != NULL) {
		TEE_Free(pt);
	}
	if (ct != NULL) {
		TEE_Free(ct);
	}
	if (re_pt != NULL) {
		TEE_Free(re_pt);
	}

	return res;
}

static TEE_Result TA_rsa_enc_test(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE,
						(uint32_t)TEE_PARAM_TYPE_NONE);
	TEE_Result res;
	uint32_t algo;
	uint32_t buffer_len;
	int64_t keyid;

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	algo = params[0].value.a;
	keyid = (int64_t)params[0].value.b;
	buffer_len = 190;

	res = rsa_enc_test(algo, (uint8_t *)&keyid, sizeof(keyid), buffer_len);

	return res;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
TEE_Result TA_InvokeCommandEntryPoint(void *session,
					uint32_t cmd,
					uint32_t param_types,
					TEE_Param params[4])
{
	switch (cmd) {
	case TA_CRYPTO_TEST_HASH:
		return TA_hash_test(session, param_types, params);
	case TA_CRYPTO_TEST_HMAC:
		return TA_hmac_test(session, param_types, params);
	case TA_CRYPTO_TEST_CMAC:
		return TA_cmac_test(session, param_types, params);
	case TA_CRYPTO_TEST_GMAC:
		return TA_gmac_test(session, param_types, params);
	case TA_CRYPTO_TEST_AEAD:
		return TA_aead_test(session, param_types, params);
	case TA_CRYPTO_TEST_SKCIPHER:
		return TA_skcipher_test(session, param_types, params);
	case TA_CRYPTO_TEST_RSA_SIGN:
		return TA_rsa_sign_test(session, param_types, params);
	case TA_CRYPTO_TEST_RSA_ENC:
		return TA_rsa_enc_test(session, param_types, params);
	case TA_CRYPTO_TEST_ECDSA:
		return TA_rsa_sign_test(session, param_types, params);
	default:
		EMSG("Command ID 0x%x is not supported", cmd);
		return TEE_ERROR_NOT_SUPPORTED;
	}
}
