#include "openssl_engine_test_lib.h"

int test_pkey_sm2_derive(ENGINE *e, EVP_PKEY *local_pkey, EVP_PKEY *peer_pkey, 
								key_serial_t local_eph_key, key_serial_t peer_eph_key, int role,
								unsigned char *initiator_id, size_t initiator_id_len, 
								unsigned char *responder_id, size_t responder_id_len,
								unsigned char *outbuf, size_t *outlen)
{
    EVP_PKEY_CTX *pkey_ctx = NULL;
    int ret = 0;

    pkey_ctx = EVP_PKEY_CTX_new(local_pkey, e);
    if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail 0x%x\n", __func__, __LINE__, ret);		
		return -1;
    }
	
    /* 设置SM2参数 */
	ret = EVP_PKEY_CTX_set_sm2_derive_role(pkey_ctx, role);
    if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 set role fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

	ret = EVP_PKEY_CTX_set_sm2_derive_own_eph_keyid(pkey_ctx, &local_eph_key, sizeof(local_eph_key));
    if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 set own eph key fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

	ret = EVP_PKEY_CTX_set_sm2_derive_peer_eph_keyid(pkey_ctx, &peer_eph_key, sizeof(peer_eph_key));
    if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 set peer eph key fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

	ret = EVP_PKEY_CTX_set_sm2_derive_initiator_id(pkey_ctx, initiator_id, initiator_id_len);
    if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 set initiator id fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

	ret = EVP_PKEY_CTX_set_sm2_derive_responder_id(pkey_ctx, responder_id, responder_id_len);
    if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 set responder id fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

	ret = EVP_PKEY_derive_init(pkey_ctx);
    if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 derive init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	ret = EVP_PKEY_derive_set_peer(pkey_ctx, peer_pkey);
    if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 derive set peer fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	ret = EVP_PKEY_derive(pkey_ctx, outbuf, outlen);
    if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 feribe fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	ret = 0;

err:

    if (pkey_ctx != NULL) {
        EVP_PKEY_CTX_free(pkey_ctx);
        pkey_ctx = NULL;
    }

    return ret;
}

int test_sm2_derive_gen(ENGINE *e, unsigned char *initiator_id, int initiator_id_len,
								unsigned char *responder_id, int responder_id_len, int keylen)
{
    int ret = 0;
	key_serial_t 	local_keyid = -1;	
	key_serial_t 	peer_keyid = -1;	
	key_serial_t 	local_eph_keyid = -1;	
	key_serial_t 	peer_eph_keyid = -1;
    EVP_PKEY 	*local_pkey = NULL;	
    EVP_PKEY 	*peer_pkey = NULL;
	char 		key_char[16] = {0};
	key_serial_t 	derived_key1 = -1;
	key_serial_t 	derived_key2 = -1;
	size_t			len1;	
	size_t			len2;
	int role;
	unsigned char derived_key[32];

	printf("********************************************************************************\n");
	printf("SM2 kpp hsm test: keylen %d initiator id len %d responder id len %d\n", keylen, initiator_id_len, responder_id_len);
	printf("********************************************************************************\n");

#ifndef QEMU_ENV
	local_keyid = crypto_generate_key(TEE_TYPE_SM2_KEP_KEYPAIR, 256);
#else
	local_keyid = 2;
#endif
	if (local_keyid < 0) {
		Log_Error("%s %d: sm2 generate key fail\n", __func__, __LINE__);
		return -1;
    }

	sprintf(key_char, "%ld", local_keyid);
	if (ENGINE_init(e)) {
		local_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (local_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

#ifndef QEMU_ENV
	peer_keyid = crypto_generate_key(TEE_TYPE_SM2_KEP_KEYPAIR, 256);
#else
	peer_keyid = 3;
#endif
	if (peer_keyid < 0) {
		Log_Error("%s %d: sm2 generate key fail\n", __func__, __LINE__);
		return -1;
    }

	sprintf(key_char, "%ld", peer_keyid);
	if (ENGINE_init(e)) {
		peer_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (peer_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

#ifndef QEMU_ENV
	local_eph_keyid = crypto_generate_key(TEE_TYPE_SM2_KEP_KEYPAIR, 256);
#else
	local_eph_keyid = 888;
#endif
	if (local_eph_keyid < 0) {
		Log_Error("%s %d: sm2 generate key fail\n", __func__, __LINE__);
		return -1;
    }

#ifndef QEMU_ENV
	peer_eph_keyid = crypto_generate_key(TEE_TYPE_SM2_KEP_KEYPAIR, 256);
#else
	peer_eph_keyid = 999;
#endif
	if (peer_eph_keyid < 0) {
		Log_Error("%s %d: sm2 generate key fail\n", __func__, __LINE__);
		return -1;
    }

	role = SM2_INITIATOR;
	len1 = keylen;
	ret = test_pkey_sm2_derive(e, local_pkey, peer_pkey, local_eph_keyid, peer_eph_keyid, role,
								initiator_id, initiator_id_len, responder_id, responder_id_len, derived_key, &len1);
    if (ret) {
		Log_Error("%s %d: sm2 derive key fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }

	if (len1 != sizeof(derived_key1)) {
		Log_Error("%s %d: ecx derive key len check fail %ld %ld\n", __func__, __LINE__, len1, sizeof(derived_key1));
		ret = -6;
		goto err;
	}

	derived_key1 = *(key_serial_t *)derived_key;

	EVP_PKEY_free(local_pkey);
	local_pkey = NULL;
	EVP_PKEY_free(peer_pkey);
	peer_pkey = NULL;

	sprintf(key_char, "%ld", peer_keyid);
	if (ENGINE_init(e)) {
		local_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (local_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	sprintf(key_char, "%ld", local_keyid);
	if (ENGINE_init(e)) {
		peer_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (peer_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	role = SM2_RESPONDER;
	len2 = keylen;
	ret = test_pkey_sm2_derive(e, local_pkey, peer_pkey, peer_eph_keyid, local_eph_keyid, role,
								initiator_id, initiator_id_len, responder_id, responder_id_len, derived_key, &len2);
    if (ret) {
		Log_Error("%s %d: sm2 derive key fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }

	if (len2 != sizeof(derived_key1)) {
		Log_Error("%s %d: ecx derive key len check fail %ld %ld\n", __func__, __LINE__, len2, sizeof(derived_key1));
		ret = -6;
		goto err;
	}

	derived_key2 = *(key_serial_t *)derived_key;

    ret = test_share_secret_compare(e, derived_key1, derived_key2, NULL, 0);
    if (ret) {
		Log_Error("%s %d: test_export_share_secret_and_compare fail\n", __func__, __LINE__);
		ret = -5;
    }

err:
	/* 注销密钥 */
	if (local_keyid >= 0)
		crypto_invalidate_key(local_keyid);
	if (peer_keyid >= 0)
		crypto_invalidate_key(peer_keyid);
	if (local_eph_keyid >= 0)
		crypto_invalidate_key(local_eph_keyid);
	if (peer_eph_keyid >= 0)
		crypto_invalidate_key(peer_eph_keyid);

	if (derived_key1 >= 0)
		crypto_invalidate_key(derived_key1);
	if (derived_key2 >= 0)
		crypto_invalidate_key(derived_key2);

	if (local_pkey != NULL) {
		EVP_PKEY_free(local_pkey);
		local_pkey = NULL;
	}
	
	if (peer_pkey != NULL) {
		EVP_PKEY_free(peer_pkey);
		peer_pkey = NULL;
	}

//删除密钥
	return ret;
}

