/*
 * Copyright (c) 2021 Horizon Robotics.All Rights Reserved.
 *  \file   crypto_proc.c
 *  \brief  crypto ta implementation
 *  \author yinling.he
 *  \date   2024.02.01
 */

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <string.h>
#include <tee_api_defines.h>

#include <crypto_ta.h>
#include <crypto_proc.h>
#include <crypto_test_ta.h>

#define ta_assert(cond, val) if (!(cond)) TEE_Panic(val)

static TEE_Result create_key(uint32_t key_type, uint32_t key_len, const char* key_prefix, uint32_t key_suffix, key_serial_t *key_id)
{
	const TEE_UUID km_uuid = TA_SECSAV_UUID;
	TEE_Result res;
	TEE_TASessionHandle session;
	TEE_Param params[4] = {0};
	hb_key_desc desc = {0};
	uint32_t param_types;
	uint32_t ret_orig = 0;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		return res;
	}
	desc.magic = HB_KM_HEAD_MAGIC;
	desc.srv.gen_req.key_type = key_type;
	desc.srv.gen_req.key_bit_len = key_len;
	snprintf(desc.srv.gen_req.key_name, HB_MAX_PATH_LEN, "%s_%u", key_prefix, key_suffix);

	params[0].value.a = HSM_CORE_TYPE_MAIN_A78;
	params[1].memref.buffer = (void *) &desc;
	params[1].memref.size = sizeof(hb_key_desc);
	params[2].memref.buffer = desc.srv.gen_req.id_addr;
	params[2].memref.size = desc.srv.gen_req.id_len;

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT,
				TEE_PARAM_TYPE_MEMREF_INOUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, HOBOT_KM_CMD_GEN_KEY, param_types, params, NULL);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HOBOT_KM_CMD_GEN_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
	*key_id = params[0].value.a;

_exit:
	TEE_CloseTASession(session);
	return res;
}

static TEE_Result delete_key(key_serial_t key_id)
{
	const TEE_UUID km_uuid = TA_SECSAV_UUID;
	TEE_Result res;
	TEE_TASessionHandle session;
	TEE_Param params[4] = {0};
	hb_key_desc desc = {0};
	uint32_t param_types;
	uint32_t ret_orig = 0;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		return res;
	}
	desc.magic = HB_KM_HEAD_MAGIC;
	desc.srv.revoke_req.key_id = key_id;

	params[0].value.a = HSM_CORE_TYPE_MAIN_A78;
	params[1].memref.buffer = &desc;
	params[1].memref.size = sizeof(hb_key_desc);
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, HOBOT_KM_CMD_DEL_KEY, param_types, params, NULL);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HOBOT_KM_CMD_DEL_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}

_exit:
	TEE_CloseTASession(session);
	return res;
}

const char preset_data_pattern[] = "abcdefgh12345678";

static char* create_buffer(uint32_t len, bool require_init)
{
    char *buffer;

    buffer = TEE_Malloc(len, TEE_MALLOC_FILL_ZERO);
    ta_assert(buffer != NULL, 2);

    if (buffer && require_init) {
    	ta_assert((len & 0b1111) == 0, 3);
        for (uint32_t i = 0; i < (len >> 4); i++) {
            TEE_MemMove(&buffer[i * 16], preset_data_pattern, 16);
        }
    }
    return buffer;
}

static void delete_buffer(char *buffer)
{
    TEE_Free(buffer);
}

static TEE_Result check_buffer_pattern(char *buffer, uint32_t len)
{
    uint32_t res = TEE_SUCCESS;
    ta_assert((len & 0b1111) == 0, 3);
    for (uint32_t i = 0; i < (len >> 4); i++) {
        res = TEE_MemCompare(&buffer[i * 16], preset_data_pattern, 16);
        if (res != 0) {
            break;
        }
    }
    return res;
}

TEE_Result test_md_digest(void)
{
	const TEE_UUID md_uuid = TA_MD_UUID;
	TEE_Param params[4] = {0};
	TEE_Result res;
	TEE_TASessionHandle session;
	uint32_t param_types;
	uint32_t ret_orig = 0;

    uint32_t algo = TA_ALGO_SHA512;
    uint32_t buffer_len = 8192;
    uint32_t digest_len = 64;
    char *buffer = NULL;
    char *digest = NULL;

	IMSG("test_md_digest enter\n");
	res = TEE_OpenTASession(&md_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	IMSG("test_md_digest open session succeeded\n");
	params[0].value.a = algo;
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_MD_CMD_INIT, param_types, params, NULL);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_MD_CMD_INIT failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
	IMSG("test_md_digest init succeeded\n");

    buffer = create_buffer(buffer_len, true);
    digest = create_buffer(digest_len, false);

	params[0].memref.buffer = buffer;
	params[0].memref.size = buffer_len;
	params[1].memref.buffer = digest;
	params[1].memref.size = digest_len;
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_MD_CMD_FINAL, param_types, params, NULL);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_MD_CMD_FINAL failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
	digest_len = params[1].memref.size;
	IMSG("test_md_digest final succeeded, dest len %u\n", digest_len);

    if (digest_len != 64) {
        EMSG("digest size of SHA512 is not 64 bytes");
        res = CRYPTO_TA_PARAM_ERROR;
    }

_exit:
	TEE_CloseTASession(session);
    delete_buffer(buffer);
    delete_buffer(digest);

	return res;
}

#define SK_DATA_LEN	(64 * 1024)
#define SK_IV_LEN	16

static TEE_Result skcipher_crypt(uint32_t mode, uint8_t *key, char *iv, char *src_buffer, char *dest_buffer)
{
	const TEE_UUID sk_uuid = TA_SKCIPHER_UUID;
	TEE_Param params[4] = {0};
	TEE_Result res;
	TEE_TASessionHandle session;
	uint32_t param_types;
	uint32_t ret_orig = 0;
    uint32_t algo = TA_ALGO_AES_CBC;
    uint32_t iv_len = 16;

	IMSG("skcipher_crypt enter\n");

	res = TEE_OpenTASession(&sk_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		return res;
	}
	IMSG("skcipher_crypt open session succeeded\n");

	params[0].value.a = algo;
	params[0].value.b = mode;
	params[1].memref.buffer = key;
	params[1].memref.size = KEY_ID_LENGTH;
	params[2].memref.buffer = iv;
	params[2].memref.size = iv_len;
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_SKCIPHER_CMD_INIT, param_types, params, NULL);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_SKCIPHER_CMD_INIT failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
	IMSG("skcipher_crypt init succeeded\n");
	params[0].memref.buffer = src_buffer;
	params[0].memref.size = SK_DATA_LEN;
	params[1].memref.buffer = dest_buffer;
	params[1].memref.size = SK_DATA_LEN;
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_SKCIPHER_CMD_UPDATE, param_types, params, NULL);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_SKCIPHER_CMD_INIT failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
	IMSG("skcipher_crypt update succeeded\n");

	params[0].memref.buffer = NULL;
	params[0].memref.size = 0;
	params[1].memref.buffer = dest_buffer;
	params[1].memref.size = SK_DATA_LEN;
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_SKCIPHER_CMD_FINAL, param_types, params, NULL);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_SKCIPHER_CMD_INIT failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
	IMSG("skcipher_crypt final succeeded\n");
_exit:
	TEE_CloseTASession(session);

	return res;
}

TEE_Result test_skcipher_crypt(uint32_t task_id)
{
	TEE_Result res;
    char *iv = create_buffer(SK_IV_LEN, true);
    char *src_buffer = create_buffer(SK_DATA_LEN, true);
    char *dest_buffer = create_buffer(SK_DATA_LEN, false);
	key_serial_t sk_key;

	res = create_key(TEE_TYPE_AES, 256, "sk_key", task_id, &sk_key);
	ta_assert(res == TEE_SUCCESS, 1);
	IMSG("create sk_key succeeded\n");

    /* mode 0: encrypt src buffer data to dest buffer */
    res = skcipher_crypt(TEE_MODE_ENCRYPT, (uint8_t *) &sk_key, iv, src_buffer, dest_buffer);
	if (res != TEE_SUCCESS) {
		goto _exit;
	}
    /* mode 1: decrypt encrypted dest buffer data to src buffer
       src buffer data should be same as original data */
    res = skcipher_crypt(TEE_MODE_DECRYPT, (uint8_t *) &sk_key, iv, dest_buffer, src_buffer);
	if (res != TEE_SUCCESS) {
		goto _exit;
	}

    res = check_buffer_pattern(src_buffer, SK_DATA_LEN);

_exit:
    delete_buffer(iv);
    delete_buffer(src_buffer);
    delete_buffer(dest_buffer);
	delete_key(sk_key);

	return res;
}

uint8_t gcm_iv[16] = {0xca,0xfe,0xba,0xbe,0xfa,0xce,0xdb,0xad,0xde,0xca,0xf8,0x88,0xfe,0xff,0xe9,0x92};

static TEE_Result aead_encrypt(uint64_t keyid, uint8_t tag[16], uint32_t taglen, char *src, uint32_t src_len,
						char *dst, uint32_t *dst_len)
{
	const TEE_UUID sk_uuid = TA_AEAD_UUID;
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	uint32_t param_types;
	uint32_t ret_orig = 0;

	res = TEE_OpenTASession(&sk_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		return res;
	}

	memset(&params, 0, sizeof(params));
	params[0].value.a = (TA_ALGO_AES_GCM << 16U) | (uint32_t)EN_MODE_ENCRYPT;
	params[0].value.b = taglen;
	params[1].memref.buffer = &keyid;
	params[1].memref.size = sizeof(keyid);
	params[2].memref.buffer = gcm_iv;
	params[2].memref.size = 12;
	params[3].value.a = 0;
	params[3].value.b = (uint32_t)src_len;

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_VALUE_INPUT);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_INIT, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_AEAD_CMD_INIT failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		goto _exit;
	}

	memset(&params, 0, sizeof(params));
	params[0].memref.buffer = tag;
	params[0].memref.size = taglen;

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_SET_TAG, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_AEAD_CMD_SET_TAG failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		goto _exit;
	}

	memset(&params, 0, sizeof(params));
	params[0].memref.buffer = src;
	params[0].memref.size = src_len;
	params[1].memref.buffer = dst;
	params[1].memref.size = *dst_len;
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_UPDATE_DATA, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_AEAD_CMD_UPDATE_DATA failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		goto _exit;
	}

	*dst_len = params[1].memref.size;

	memset(&params, 0, sizeof(params));
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	params[0].memref.buffer = NULL;
	params[0].memref.size = 0;
	params[1].memref.buffer = NULL;
	params[1].memref.size = 0;
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_ENC_FINAL, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_AEAD_CMD_ENC_FINAL failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		goto _exit;
	}

	*dst_len += params[1].memref.size;

	memset(&params, 0, sizeof(params));
	params[0].memref.buffer = tag;
	params[0].memref.size = taglen;

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_GET_TAG, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_AEAD_CMD_GET_TAG failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		goto _exit;
	}

_exit:
	TEE_CloseTASession(session);
	return res;
}

static TEE_Result aead_decrypt(uint64_t keyid, uint8_t tag[16], uint32_t taglen, char *src, uint32_t src_len,
						char *dst, uint32_t *dst_len)
{
	const TEE_UUID sk_uuid = TA_AEAD_UUID;
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	uint32_t param_types;
	uint32_t ret_orig = 0;

	res = TEE_OpenTASession(&sk_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		return res;
	}

	memset(&params, 0, sizeof(params));
	params[0].value.a = (TA_ALGO_AES_GCM << 16U) | (uint32_t)EN_MODE_DECRYPT;
	params[0].value.b = taglen;
	params[1].memref.buffer = &keyid;
	params[1].memref.size = sizeof(keyid);
	params[2].memref.buffer = gcm_iv;
	params[2].memref.size = 12;
	params[3].value.a = 0;
	params[3].value.b = (uint32_t)src_len;

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_VALUE_INPUT);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_INIT, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_AEAD_CMD_INIT failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		goto _exit;
	}

	memset(&params, 0, sizeof(params));
	params[0].memref.buffer = tag;
	params[0].memref.size = taglen;

	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_SET_TAG, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_AEAD_CMD_SET_TAG failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		goto _exit;
	}

	memset(&params, 0, sizeof(params));
	params[0].memref.buffer = src;
	params[0].memref.size = src_len;
	params[1].memref.buffer = dst;
	params[1].memref.size = *dst_len;
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_UPDATE_DATA, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_AEAD_CMD_UPDATE_DATA failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		goto _exit;
	}

	*dst_len = params[1].memref.size;

	memset(&params, 0, sizeof(params));
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	params[0].memref.buffer = NULL;
	params[0].memref.size = 0;
	params[1].memref.buffer = NULL;
	params[1].memref.size = 0;
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AEAD_CMD_DEC_FINAL, param_types, params, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_AEAD_CMD_DEC_FINAL failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		goto _exit;
	}

	*dst_len += params[1].memref.size;

_exit:
	TEE_CloseTASession(session);
	return res;
}

#define AEAD_DATA_LEN	(64 * 1024)
TEE_Result test_aead_crypt(uint32_t task_id)
{
	TEE_Result res;
	key_serial_t sk_key;
	uint8_t gcm_tag[16]= { 0 };
	uint32_t tag_len = 16;
	char *pt = create_buffer(AEAD_DATA_LEN, true);
	uint32_t pt_len = AEAD_DATA_LEN;
    char *ct = create_buffer(AEAD_DATA_LEN, false);
	uint32_t ct_len = AEAD_DATA_LEN;
    char *re_pt = create_buffer(AEAD_DATA_LEN, false);
	uint32_t re_pt_len = AEAD_DATA_LEN;

	res = create_key(TEE_TYPE_AES, 256, "sk_key", task_id, &sk_key);
	ta_assert(res == TEE_SUCCESS, 1);
	IMSG("create sk_key succeeded\n");

	res = aead_encrypt(sk_key, gcm_tag, tag_len, pt, pt_len, ct, &ct_len);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:aead_encrypt failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
	IMSG("ct len is %d\n", ct_len);

	res = aead_decrypt(sk_key, gcm_tag, tag_len, ct, ct_len, re_pt, &re_pt_len);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:aead_encrypt failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
	IMSG("re pt len is %d\n", re_pt_len);

	res = check_buffer_pattern(re_pt, re_pt_len);
	ta_assert(res == TEE_SUCCESS, 1);

_exit:
	delete_key(sk_key);
	delete_buffer(pt);
	delete_buffer(ct);
	delete_buffer(re_pt);

	return res;
}

#define AK_DATA_LEN	512

static TEE_Result akcipher_crypt(uint32_t mode, uint8_t *key, char *src, char *dst)
{
	const TEE_UUID ak_uuid = TA_AKCIPHER_UUID;
	TEE_Param params[4] = {0};
	TEE_Result res;
	TEE_TASessionHandle session;
	uint32_t param_types;
	uint32_t ret_orig = 0;

	res = TEE_OpenTASession(&ak_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	params[0].value.a = TA_ALGO_RSAES_PKCS1_V1_5;
	params[0].value.b = mode;
	params[1].memref.buffer = key;
	params[1].memref.size = KEY_ID_LENGTH;
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					 TEE_PARAM_TYPE_MEMREF_INPUT,
					 TEE_PARAM_TYPE_NONE,
					 TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AKCIPHER_CMD_INIT, param_types, params, NULL);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_AKCIPHER_CMD_INIT failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
	switch (mode) {
	case EN_MODE_ENCRYPT:
		params[0].memref.buffer = src;
		params[0].memref.size = AK_DATA_LEN - 11;
		params[1].memref.buffer = dst;
		params[1].memref.size = AK_DATA_LEN;
		param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
					 TEE_PARAM_TYPE_MEMREF_OUTPUT,
					 TEE_PARAM_TYPE_NONE,
					 TEE_PARAM_TYPE_NONE);
		res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AKCIPHER_CMD_ENC, param_types, params, NULL);
		break;
	case EN_MODE_DECRYPT:
		params[0].memref.buffer = src;
		params[0].memref.size = AK_DATA_LEN;
		params[1].memref.buffer = dst;
		params[1].memref.size = AK_DATA_LEN;
		param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
					 TEE_PARAM_TYPE_MEMREF_OUTPUT,
					 TEE_PARAM_TYPE_NONE,
					 TEE_PARAM_TYPE_NONE);
		res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AKCIPHER_CMD_DEC, param_types, params, NULL);
		break;
	default:
		EMSG("Invalid mode %u", mode);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:crypt failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
_exit:
	TEE_CloseTASession(session);

	return res;
}

TEE_Result test_akcipher_crypt(uint32_t task_id)
{
	TEE_Result res;
	key_serial_t ak_key;

	res = create_key(TEE_TYPE_RSA_KEYPAIR, 4096, "ak_key", task_id, &ak_key);
	ta_assert(res == TEE_SUCCESS, 1);
	IMSG("create ak_key succeeded\n");

    char *src_buffer = create_buffer(AK_DATA_LEN, true);
    char *dest_buffer = create_buffer(AK_DATA_LEN, false);

	res = akcipher_crypt(TEE_MODE_ENCRYPT, (uint8_t *) &ak_key, src_buffer, dest_buffer);
	if (res != TEE_SUCCESS) {
		goto _exit;
	}

	res = akcipher_crypt(TEE_MODE_DECRYPT, (uint8_t *) &ak_key, dest_buffer, src_buffer);
	if (res != TEE_SUCCESS) {
		goto _exit;
	}

    res = check_buffer_pattern(src_buffer, AK_DATA_LEN - 16);

_exit:
    delete_buffer(src_buffer);
    delete_buffer(dest_buffer);
	delete_key(ak_key);
	return res;
}

#define SM9_DATA_LEN	8192
#define SM9_PEER_ID_LEN	32
#define TA_ALGO_SM9_PKE	0x100

TEE_Result test_sm9(uint32_t task_id)
{
	const TEE_UUID sm9_uuid = TA_SM9_UUID;
	TEE_Result res;
	TEE_TASessionHandle session;
	TEE_Param params[4] = {0};
	uint32_t param_types;
	uint32_t ret_orig = 0;
	char peer_id[SM9_PEER_ID_LEN] = {0x31};
	char *src_buffer = create_buffer(SM9_DATA_LEN, true);
	char *dest_buffer = create_buffer(SM9_DATA_LEN + 96, false);
	key_serial_t sm9_key;

	res = create_key(TEE_TYPE_TYPE_SM9_PKE_KEYPAIR, 256, "sm9_key", task_id, &sm9_key);
	ta_assert(res == TEE_SUCCESS, 1);
	IMSG("create sm9_key succeeded\n");

	IMSG("test_sm9 enter\n");
	res = TEE_OpenTASession(&sm9_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		goto _exit;
	}
	IMSG("test_sm9 open session succeeded\n");

	params[0].value.a = TA_ALGO_SM9_PKE;
	params[0].value.b = TEE_MODE_ENCRYPT;
	params[1].memref.buffer = &sm9_key;
	params[1].memref.size = KEY_ID_LENGTH;
	params[2].memref.buffer = peer_id;
	params[2].memref.size = SM9_PEER_ID_LEN;
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_SM9_CMD_INIT, param_types, params, NULL);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_SM9_CMD_INIT failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
	IMSG("test_sm9 init succeeded\n");

	params[0].memref.buffer = src_buffer;
	params[0].memref.size = SM9_DATA_LEN;
	params[1].memref.buffer = dest_buffer;
	params[1].memref.size = SM9_DATA_LEN + 96;
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_SM9_CMD_ENCRYPT, param_types, params, NULL);

	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_SM9_CMD_ENCRYPT / DECRYPT failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
	IMSG("test_sm9 encrypt succeeded\n");

_exit:
	TEE_CloseTASession(session);
	delete_buffer(src_buffer);
	delete_buffer(dest_buffer);
	delete_key(sm9_key);
	return res;
}

TEE_Result test_kpp(uint32_t task_id)
{
	const TEE_UUID kpp_uuid = TA_KPP_UUID;
	TEE_Param params[4] = {0};
	TEE_Result res;
	TEE_TASessionHandle session;
	uint32_t param_types;
	uint32_t ret_orig = 0;
	key_serial_t out_keyid_data;
	key_serial_t kpp_own_key;
	key_serial_t kpp_peer_key;

	res = create_key(TEE_TYPE_ED25519_KEYPAIR, 256, "kpp_own_key", task_id, &kpp_own_key);
	ta_assert(res == TEE_SUCCESS, 1);
	IMSG("create kpp_own_key succeeded\n");

	res = create_key(TEE_TYPE_ED25519_KEYPAIR, 256, "kpp_peer_key", task_id, &kpp_peer_key);
	ta_assert(res == TEE_SUCCESS, 1);
	IMSG("create kpp_peer_key succeeded\n");

	IMSG("test_kpp enter\n");
	res = TEE_OpenTASession(&kpp_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
	IMSG("test_kpp open session succeeded\n");

	params[0].value.a = TA_ALG_X25519;
	params[1].memref.buffer = (void *) &kpp_own_key;
	params[1].memref.size = KEY_ID_LENGTH;
	params[2].memref.buffer = NULL;
	params[2].memref.size = 0;
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					 TEE_PARAM_TYPE_MEMREF_INPUT,
					 TEE_PARAM_TYPE_MEMREF_INPUT,
					 TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_KPP_CMD_INIT_KEY, param_types, params, NULL);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_KPP_CMD_INIT_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
	IMSG("test_kpp init key succeeded\n");

	params[0].memref.buffer = (void *) &kpp_peer_key;
	params[0].memref.size = KEY_ID_LENGTH;
	params[1].memref.buffer = &out_keyid_data;
	params[1].memref.size = KEY_ID_LENGTH;
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
					 TEE_PARAM_TYPE_MEMREF_OUTPUT,
					 TEE_PARAM_TYPE_NONE,
					 TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_KPP_CMD_DERIVE, param_types, params, NULL);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_KPP_CMD_DERIVE failed! ret 0x%x\n", __func__, __LINE__, res);
		goto _exit;
	}
	IMSG("test_kpp derive key succeeded\n");

	delete_key(out_keyid_data);

_exit:
	TEE_CloseTASession(session);
	delete_key(kpp_own_key);
	delete_key(kpp_peer_key);

	return res;
}
