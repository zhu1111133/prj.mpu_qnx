#include "openssl_engine_test_lib.h"

int test_pkey_ecdh_derive(ENGINE *e, EVP_PKEY *local_pkey, EVP_PKEY *peer_pkey, unsigned char *outbuf, size_t *outlen)
{
    EVP_PKEY_CTX *pkey_ctx = NULL;
    int ret = 0;

    pkey_ctx = EVP_PKEY_CTX_new(local_pkey, e);
    if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail 0x%x\n", __func__, __LINE__, ret);		
		return -1;
    }

    if (EVP_PKEY_derive_init(pkey_ctx) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ecdh derive init 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    if (EVP_PKEY_derive_set_peer(pkey_ctx, peer_pkey) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ecdh derive set peer key 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    if (EVP_PKEY_derive(pkey_ctx, outbuf, outlen) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ecdh derive 0x%x\n", __func__, __LINE__, ret);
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


int test_ecdh_derive_gen(ENGINE *e, curve_name curve, int keylen)
{
    int ret = 0;
	key_serial_t 	local_keyid = -1;	
	key_serial_t 	peer_keyid = -1;
    EVP_PKEY 	*local_pkey = NULL;	
    EVP_PKEY 	*peer_pkey = NULL;
	char 		key_char[16] = {0};
	key_serial_t 	derived_key1 = -1;
	key_serial_t 	derived_key2 = -1;
	uint32_t 	key_bitlen;
	size_t			len1 = keylen;	
	size_t			len2 = keylen;
	unsigned char derived_key[66];

	printf("********************************************************************************\n");
	printf("ECDH-%s hsm test: keylen %d\n", curve_string[curve], keylen);
	printf("********************************************************************************\n");

	if (curve == P_CURVE_256) {
		key_bitlen = 256;
	} else if (curve == P_CURVE_384) {
		key_bitlen = 384;
	} else if (curve == P_CURVE_521) {
		key_bitlen = 521;
	} else {
		Log_Error("unsupported curve %d\n", curve);
		return -1;
	}

#ifndef QEMU_ENV
	local_keyid = crypto_generate_key(TEE_TYPE_ECDSA_KEYPAIR, key_bitlen);
#else
	local_keyid = key_bitlen;
#endif
	if (local_keyid < 0) {
		Log_Error("%s %d: ecdh generate key fail\n", __func__, __LINE__);
		return -1;
    }

#ifndef QEMU_ENV
	peer_keyid = crypto_generate_key(TEE_TYPE_ECDSA_KEYPAIR, key_bitlen);
#else
	peer_keyid = key_bitlen + 1;
#endif
	if (peer_keyid < 0) {
		Log_Error("%s %d: ecdh generate key fail\n", __func__, __LINE__);
		return -2;
	}

	sprintf(key_char, "%ld", local_keyid);
	if (ENGINE_init(e)) {
		local_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (local_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -3;
		goto err;
	}

	sprintf(key_char, "%ld", peer_keyid);
	if (ENGINE_init(e)) {
		peer_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (peer_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -4;
		goto err;
	}

	ret = test_pkey_ecdh_derive(e, local_pkey, peer_pkey, derived_key, &len1);
    if (ret) {
		Log_Error("%s %d: ecdh derive key fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
    }

	if (len1 != sizeof(derived_key1)) {
		Log_Error("%s %d: ecdh derive key len check fail %ld %ld\n", __func__, __LINE__, len1, sizeof(derived_key1));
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
		ret = -7;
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
		ret = -8;
		goto err;
	}

	ret = test_pkey_ecdh_derive(e, local_pkey, peer_pkey, derived_key, &len2);
    if (ret) {
		Log_Error("%s %d: ecdh derive key fail\n", __func__, __LINE__);
		ret = -8;
		goto err;
    }

	if (len2 != sizeof(derived_key2)) {
		Log_Error("%s %d: ecdh derive key len check fail %ld %ld\n", __func__, __LINE__, len2, sizeof(derived_key2));
		ret = -6;
		goto err;
	}

	derived_key2 = *(key_serial_t *)derived_key;

	printf("%s %d: test_ecdh_derive_gen %ld %ld\n", __func__, __LINE__, derived_key1, derived_key2);

    ret = test_share_secret_compare(e, derived_key1, derived_key2, NULL, 0);
    if (ret) {
		Log_Error("%s %d: test_export_share_secret_and_compare fail\n", __func__, __LINE__);
		ret = -9;
    }

err:
	/* 注销密钥 */
	if (local_keyid >= 0)
		crypto_invalidate_key(local_keyid);
	if (peer_keyid >= 0)
		crypto_invalidate_key(peer_keyid);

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
	return ret;
}

int test_ecdh_derive_openssl(ENGINE *e, curve_name curve, int keylen)
{
    int ret = 0;
	key_serial_t 	local_keyid = -1;	
	key_serial_t 	peer_keyid = -1;
    EVP_PKEY 	*local_pkey = NULL;	
    EVP_PKEY 	*peer_pkey = NULL;
	uint32_t 	key_bitlen = 0;
	key_serial_t 	hsm_dkey = -1;
	char 		openssl_dkey[66] = {0};
	size_t		len1 = keylen;	
	size_t		len2 = keylen;
	int 		nid = 0;
    EVP_PKEY 	*openssl_pkey_1 = NULL;
    EVP_PKEY 	*openssl_pkey_2 = NULL;	
	char 		key_char[100] = {0};
	char		*key_buffer = NULL;
	int			key_buffer_len;
	unsigned char derived_key[66];

	printf("********************************************************************************\n");
	printf("ECDH-%s hsm compare with openssl test: keylen %d\n", curve_string[curve], keylen);
	printf("********************************************************************************\n");

	if (curve == P_CURVE_256) {
		nid = NID_X9_62_prime256v1;
		key_bitlen = 256;
	} else if (curve == P_CURVE_384) {
		nid = NID_secp384r1;
		key_bitlen = 384;
	} else if (curve == P_CURVE_521) {
		nid = NID_secp521r1;
		key_bitlen = 521;
	}

	ret = openssl_generate_ec_pkey_key(nid, &openssl_pkey_1);
    if (ret) {
		Log_Error("%s %d: openssl_generate_pkey_key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

	ret = openssl_generate_ec_pkey_key(nid, &openssl_pkey_2);
    if (ret) {
		Log_Error("%s %d: openssl_generate_pkey_key fail\n", __func__, __LINE__);
		ret = -2;
		goto err;
    }

	printf("Ecdh with OpenSSL\n");

	ret = test_pkey_ecdh_derive(NULL, openssl_pkey_1, openssl_pkey_2, (uint8_t *)openssl_dkey, &len1);
    if (ret) {
		Log_Error("%s %d: ecdh derive key fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }

	/* openssl_pkey_2: local key */
	key_buffer = pkey_private_key_to_pem(openssl_pkey_2, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from ecdsa pkey key fail\n", __func__, __LINE__);
		ret = -4;
		goto err;
	}

	//导入keymaster
	local_keyid = crypto_import_key(TEE_TYPE_ECDSA_KEYPAIR, (uint8_t *)key_buffer, key_bitlen, key_buffer_len);
	if (local_keyid < 0) {
		Log_Error("%s %d: import ecdsa pem key fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
	}

	sprintf(key_char, "%ld", local_keyid);
	Log_Debug("key id %ld, key char %s\n", local_keyid, key_char);

	sprintf(key_char, "%ld", local_keyid);
	if (ENGINE_init(e)) {
		local_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (local_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -6;
		goto err;
	}

	free(key_buffer);
	key_buffer = NULL;

	printf("Ecdh with Hsm Engine\n");

	/* openssl_pkey_1: peer key */

	key_buffer = pkey_public_key_to_pem(openssl_pkey_1, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from ecdsa pkey key fail\n", __func__, __LINE__);
		ret = -7;
		goto err;
	}

	//导入keymaster
	peer_keyid = crypto_import_key(TEE_TYPE_ECDSA_PUBLIC_KEY, (uint8_t *)key_buffer, key_bitlen, key_buffer_len);
	if (peer_keyid < 0) {
		Log_Error("%s %d: import ecdsa pem key fail\n", __func__, __LINE__);
		ret = -8;
		goto err;
	}

	sprintf(key_char, "%ld", peer_keyid);	
	if (ENGINE_init(e)) {
		peer_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (peer_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -9;
		goto err;
	}

	ret = test_pkey_ecdh_derive(e, local_pkey, peer_pkey, derived_key, &len2);
    if (ret) {
		Log_Error("%s %d: ecdh derive key fail\n", __func__, __LINE__);
		ret = -10;
		goto err;
    }

	if (len2 != sizeof(hsm_dkey)) {
		Log_Error("%s %d: ecdh derive key len check fail %ld %ld\n", __func__, __LINE__, len2, sizeof(hsm_dkey));
		ret = -6;
		goto err;
	}

	hsm_dkey = *(key_serial_t *)derived_key;

    ret = test_share_secret_compare(e, hsm_dkey, 0, openssl_dkey, len1);
    if (ret) {
		Log_Error("%s %d: test_export_share_secret_and_compare fail\n", __func__, __LINE__);
		ret = -11;
    }

err:
	/* 注销密钥 */
	if (local_keyid >= 0)
		crypto_invalidate_key(local_keyid);
	if (peer_keyid >= 0)
		crypto_invalidate_key(peer_keyid);

	if (hsm_dkey >= 0)
		crypto_invalidate_key(hsm_dkey);
	if (local_pkey != NULL) {
		EVP_PKEY_free(local_pkey);
		local_pkey = NULL;
	}
	
	if (peer_pkey != NULL) {
		EVP_PKEY_free(peer_pkey);
		peer_pkey = NULL;
	}
	if (key_buffer != NULL) {
		free(key_buffer);
		key_buffer = NULL;
	}
	return ret;
}

