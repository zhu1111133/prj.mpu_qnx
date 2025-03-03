#include "openssl_engine_test_lib.h"

int test_pkey_ecx_derive(ENGINE *e, EVP_PKEY *local_pkey, EVP_PKEY *peer_pkey, unsigned char *outbuf, size_t *outlen)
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
		Log_Error("%s %d: sm2 digest sign update 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    if (EVP_PKEY_derive_set_peer(pkey_ctx, peer_pkey) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 digest sign update 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    if (EVP_PKEY_derive(pkey_ctx, outbuf, outlen) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 digest sign update 0x%x\n", __func__, __LINE__, ret);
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

char Alice_prikey[] = {
	0x77,0x07,0x6D,0x0A,0x73,0x18,0xA5,0x7D,0x3C,0x16,0xC1,0x72,0x51,0xB2,0x66,0x45,
	0xDF,0x4C,0x2F,0x87,0xEB,0xC0,0x99,0x2A,0xB1,0x77,0xFB,0xA5,0x1D,0xB9,0x2C,0x2A};
char Alice_pubkey[] = {
	0x85,0x20,0xF0,0x09,0x89,0x30,0xA7,0x54,0x74,0x8B,0x7D,0xDC,0xB4,0x3E,0xF7,0x5A,
	0x0D,0xBF,0x3A,0x0D,0x26,0x38,0x1A,0xF4,0xEB,0xA4,0xA9,0x8E,0xAA,0x9B,0x4E,0x6A};
char Bob_prikey[] = {
	0x5D,0xAB,0x08,0x7E,0x62,0x4A,0x8A,0x4B,0x79,0xE1,0x7F,0x8B,0x83,0x80,0x0E,0xE6,
	0x6F,0x3B,0xB1,0x29,0x26,0x18,0xB6,0xFD,0x1C,0x2F,0x8B,0x27,0xFF,0x88,0xE0,0xEB};
char Bob_pubkey[] = {
	0xDE,0x9E,0xDB,0x7D,0x7B,0x7D,0xC1,0xB4,0xD3,0x5B,0x61,0xC2,0xEC,0xE4,0x35,0x37,
	0x3F,0x83,0x43,0xC8,0x5B,0x78,0x67,0x4D,0xAD,0xFC,0x7E,0x14,0x6F,0x88,0x2B,0x4F};
char share_secret[] = {
	0x4A,0x5D,0x9D,0x5B,0xA4,0xCE,0x2D,0xE1,0x72,0x8E,0x3B,0xF4,0x80,0x35,0x0F,0x25,
	0xE0,0x7E,0x21,0xC9,0x47,0xD1,0x9E,0x33,0x76,0xF0,0x9B,0x3C,0x1E,0x16,0x17,0x42};

int test_x25519_derive_std(ENGINE *e)
{
    int ret = 0;
	key_serial_t 	local_keyid = -1;
	key_serial_t 	peer_keyid = -1;
    EVP_PKEY 		*local_pkey = NULL;	
    EVP_PKEY 		*peer_pkey = NULL;
	char 			key_char[16] = {0};
	key_serial_t 	derived_key1 = -1;
	key_serial_t 	derived_key2 = -1;
	size_t			len1;	
	size_t			len2;

	//导入私钥，待修改成PEM
	local_keyid = crypto_import_key(TEE_TYPE_X25519_KEYPAIR, (uint8_t *)Alice_prikey, 256, sizeof(Alice_prikey));
	if (local_keyid < 0) {
		Log_Error("%s %d: import ec25519 priv key len %ld fail\n", __func__, __LINE__, sizeof(Alice_prikey));
		ret = -1;
		goto err;
    }

	sprintf(key_char, "%ld", local_keyid);
	Log_Debug("key id %ld, key char %s\n", local_keyid, key_char);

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

	//导入对方公钥，待修改成PEM
	peer_keyid = crypto_import_key(TEE_TYPE_X25519_PUBLIC_KEY, (uint8_t *)Bob_pubkey, 256, sizeof(Bob_pubkey));
	if (local_keyid < 0) {
		Log_Error("%s %d: import ec25519 priv key len %ld fail\n", __func__, __LINE__, sizeof(Bob_pubkey));
		ret = -1;
		goto err;
    }

	sprintf(key_char, "%ld", peer_keyid);
	Log_Debug("key id %ld, key char %s\n", peer_keyid, key_char);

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

	len1 = sizeof(derived_key1);
	ret = test_pkey_ecx_derive(e, local_pkey, peer_pkey, (uint8_t *)&derived_key1, &len1);
    if (ret) {
		Log_Error("%s %d: ecx derive key fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }


	len2 = sizeof(derived_key2);
	ret = test_pkey_ecx_derive(e, peer_pkey, local_pkey, (uint8_t *)&derived_key2, &len2);
    if (ret) {
		Log_Error("%s %d: ecx derive key fail\n", __func__, __LINE__);
		ret = -4;
		goto err;
    }

    ret = test_share_secret_compare(e, derived_key1, derived_key2, share_secret, sizeof(share_secret));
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
	
	if (local_pkey != NULL) {
		EVP_PKEY_free(local_pkey);
	}
	if (peer_pkey != NULL) {
		EVP_PKEY_free(peer_pkey);
	}
    if (!ret) {
        Log_Debug("test_decrypt_data_in_standard passed.\n");
    } else {
        Log_Error("test_decrypt_data_in_standard failed.\n");
    }
	return ret;
}

char* ecx_string[] = {"X25519", "X448"};

int test_ecx_derive_gen(ENGINE *e, int nid, int keylen)
{
    int ret = 0;
	key_serial_t 	local_keyid = -1;	
	key_serial_t 	peer_keyid = -1;
    EVP_PKEY 	*local_pkey = NULL;	
    EVP_PKEY 	*peer_pkey = NULL;
	char 		key_char[16] = {0};
	key_serial_t 	derived_key1 = -1;
	key_serial_t 	derived_key2 = -1;
	size_t			len1;	
	size_t			len2;
	uint32_t 	key_bitlen;
	uint32_t	key_type;
	unsigned char derived_key[32];

	printf("********************************************************************************\n");
	printf("%s hsm test: keylen %d\n", ecx_string[nid-EVP_PKEY_X25519], keylen);
	printf("********************************************************************************\n");

	if (nid == EVP_PKEY_X25519) {
		key_type = TEE_TYPE_X25519_KEYPAIR;
		key_bitlen = 25519;
		local_keyid = 125519;
		peer_keyid = 125520;
#ifndef QEMU_ENV
		local_keyid = crypto_generate_key(key_type, key_bitlen);
		peer_keyid = crypto_generate_key(key_type, key_bitlen);
#endif

	} else if (nid == EVP_PKEY_X448) {
		key_type = TEE_TYPE_X448_KEYPAIR;
		key_bitlen = 448;
		local_keyid = crypto_generate_key(key_type, key_bitlen);
		peer_keyid = crypto_generate_key(key_type, key_bitlen);
	} else {
		return -1;
	}

	if (local_keyid < 0 || peer_keyid < 0) {
		Log_Error("%s %d: ecx generate key fail\n", __func__, __LINE__);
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

	len1 = keylen;
	ret = test_pkey_ecx_derive(e, local_pkey, peer_pkey, derived_key, &len1);
    if (ret) {
		Log_Error("%s %d: ecx derive key fail\n", __func__, __LINE__);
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

	len2 = keylen;
	ret = test_pkey_ecx_derive(e, local_pkey, peer_pkey, derived_key, &len2);
    if (ret) {
		Log_Error("%s %d: ecx derive key fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }

	if (len2 != sizeof(derived_key2)) {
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
	if (local_keyid > 0)
		crypto_invalidate_key(local_keyid);
	if (peer_keyid > 0)
		crypto_invalidate_key(peer_keyid);
	if (derived_key1 > 0)
		crypto_invalidate_key(derived_key1);
	if (derived_key2 > 0)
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

int test_ecx_derive_openssl(ENGINE *e, int nid, int keylen)
{
    int ret = 0;
	key_serial_t 	local_keyid = -1;	
	key_serial_t 	peer_keyid = -1;
    EVP_PKEY 	*local_pkey = NULL;	
    EVP_PKEY 	*peer_pkey = NULL;
	uint32_t 	key_bitlen;
	key_serial_t 	hsm_dkey = -1;
	char 		openssl_dkey[66] = {0};
	size_t		len1 = keylen;	
	size_t		len2 = keylen;
    EVP_PKEY 	*openssl_pkey_1 = NULL;
    EVP_PKEY 	*openssl_pkey_2 = NULL;	
	char 		key_char[100] = {0};
	char		*key_buffer = NULL;
	int			key_buffer_len;
	uint32_t    privkey_type;
	uint32_t    pubkey_type;
	unsigned char derived_key[32];

	printf("********************************************************************************\n");
	printf("%s compare with openssl test: keylen %d\n", ecx_string[nid-EVP_PKEY_X25519], keylen);
	printf("********************************************************************************\n");

	if (nid == EVP_PKEY_X25519) {
		privkey_type = TEE_TYPE_X25519_KEYPAIR;
		pubkey_type = TEE_TYPE_X25519_PUBLIC_KEY;
		key_bitlen = 256;

	} else if (nid == EVP_PKEY_X448) {
		privkey_type = TEE_TYPE_X448_KEYPAIR;
		pubkey_type = TEE_TYPE_X448_PUBLIC_KEY;
		key_bitlen = 448;
	} else {
		return -1;
	}

	ret = openssl_generate_ecx_pkey_key(nid, &openssl_pkey_1);
    if (ret) {
		Log_Error("%s %d: openssl_generate_pkey_key fail\n", __func__, __LINE__);
		ret = -2;
		goto err;
    }

	ret = openssl_generate_ecx_pkey_key(nid, &openssl_pkey_2);
    if (ret) {
		Log_Error("%s %d: openssl_generate_pkey_key fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }

	printf("%s with OpenSSL\n", ecx_string[nid-EVP_PKEY_X25519]);

	ret = test_pkey_ecx_derive(NULL, openssl_pkey_1, openssl_pkey_2, (uint8_t *)openssl_dkey, &len1);
    if (ret) {
		Log_Error("%s %d: ecdh derive key fail\n", __func__, __LINE__);
		ret = -4;
		goto err;
    }

	/* openssl_pkey_2: local key */
	key_buffer = pkey_private_key_to_pem(openssl_pkey_2, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from ecdsa pkey key fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
	}

	//导入keymaster
	local_keyid = crypto_import_key(privkey_type, (uint8_t *)key_buffer, key_bitlen, key_buffer_len);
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

	printf("%s with Hsm Engine\n", ecx_string[nid-EVP_PKEY_X25519]);

	/* openssl_pkey_1: peer key */

	key_buffer = pkey_public_key_to_pem(openssl_pkey_1, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from ecdsa pkey key fail\n", __func__, __LINE__);
		ret = -7;
		goto err;
	}

	//导入keymaster
	peer_keyid = crypto_import_key(pubkey_type, (uint8_t *)key_buffer, key_bitlen, key_buffer_len);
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

	ret = test_pkey_ecx_derive(e, local_pkey, peer_pkey, derived_key, &len2);
    if (ret) {
		Log_Error("%s %d: ecdh derive key fail\n", __func__, __LINE__);
		ret = -10;
		goto err;
    }

	if (len2 != sizeof(hsm_dkey)) {
		Log_Error("%s %d: ecx derive key len check fail %ld %ld\n", __func__, __LINE__, len2, sizeof(hsm_dkey));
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
	if (local_keyid > 0)
		crypto_invalidate_key(local_keyid);
	if (peer_keyid > 0)
		crypto_invalidate_key(peer_keyid);
	if (hsm_dkey > 0)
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

