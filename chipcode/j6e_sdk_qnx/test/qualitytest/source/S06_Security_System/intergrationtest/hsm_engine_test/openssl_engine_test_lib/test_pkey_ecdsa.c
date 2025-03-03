#include "openssl_engine_test_lib.h"

char secp256r1_private[] = "-----BEGIN PRIVATE KEY-----\n"
"MIGEAgEAMBAGByqGSM49AgEGBSuBBAAKBG0wawIBAQQgKEZT1xwUcJHJuLvUOxUW"
"46B9lM8DYvIT9wfYKGK94EChRANCAATzHbNBYgytj26p8Qlq9E0pVvr+1outfaOG"
"4FRP1I4mEWZQPiLfEgaSER0rjPgrasKWmP2lXrKUetn0/ixnzsoA"
"-----END PRIVATE KEY-----";

char secp256r1_public[] = "-----BEGIN PUBLIC KEY-----\n"
"MFYwEAYHKoZIzj0CAQYFK4EEAAoDQgAE8x2zQWIMrY9uqfEJavRNKVb6/taLrX2j"
"huBUT9SOJhFmUD4i3xIGkhEdK4z4K2rClpj9pV6ylHrZ9P4sZ87KAA=="
"-----END PUBLIC KEY-----";

int test_ecdsa_digest_sign(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md, const unsigned char *message, size_t message_len, 
							    unsigned char *signature, size_t *signature_len)
{
    int ret = 0;
    EVP_MD_CTX *md_ctx = NULL;

    if (pkey == NULL || message == NULL || message_len < 1 || signature_len == NULL || md == NULL) {
		Log_Error("%s %d: input parameters error\n", __func__, __LINE__);
        return -1;
    }

    md_ctx = EVP_MD_CTX_new();
    if (md_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_MD_CTX_new fail 0x%x\n", __func__, __LINE__, ret);
		return -2;
    }

    if (EVP_DigestSignInit(md_ctx, NULL, md, e, pkey) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ecdsa digest sign init 0x%x\n", __func__, __LINE__, ret);
		ret = -3;
		goto err;
    }

    if (EVP_DigestSignUpdate(md_ctx, message, message_len) != 1){
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ecdsa digest sign update 0x%x\n", __func__, __LINE__, ret);
		ret = -4;
		goto err;
	}

    /* EVP_DigestSignFinal内部会判断signature_len是否足够存放ASN.1编码后的签名值 */
    if (EVP_DigestSignFinal(md_ctx, signature, signature_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ecdsa digest sign final 0x%x\n", __func__, __LINE__, ret);
		ret = -5;
		goto err;
    }

    ret = 0;

err:
    EVP_MD_CTX_free(md_ctx);
	md_ctx = NULL;
    return ret;
}

int test_ecdsa_digest_verify(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md, const unsigned char *message, size_t message_len, 
							    unsigned char *signature, size_t signature_len)
{
    int ret = 0;
    EVP_MD_CTX *md_ctx = NULL;

    if (pkey == NULL || message == NULL || message_len == 0 || signature == NULL || signature_len == 0 || md == NULL) {
		Log_Error("%s %d: input parameters error\n", __func__, __LINE__);
        return -1;
    }

    /*if (!EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2)) {
        Log_Error("EVP_PKEY_set_alias_type to EVP_PKEY_SM2 error");
        return -1;
    }*/

    md_ctx = EVP_MD_CTX_new();
    if (md_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_MD_CTX_new fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
    }
    
    if (EVP_DigestVerifyInit(md_ctx, NULL, md, e, pkey) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 digest sign init 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

    if (EVP_DigestVerifyUpdate(md_ctx, message, message_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 digest verify init 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

    if (EVP_DigestVerifyFinal(md_ctx, signature, signature_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 digest verify init 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }
    ret = 0;

err:
    EVP_MD_CTX_free(md_ctx);
	md_ctx = NULL;
    return ret;
}

int test_ecdsa_pkey_sign(EVP_PKEY *pkey, ENGINE *e, const unsigned char *digest, size_t digest_len, 
					    unsigned char *signature, size_t *signature_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;

    if (pkey == NULL || digest == NULL || signature_len == NULL) {
        Log_Error("input parameters %p %p %p error\n", pkey, digest, signature_len);
        return ret;
    }
  
    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail\n", __func__, __LINE__);
        return -1;
    }

    if (EVP_PKEY_sign_init(pkey_ctx) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey sign fail\n", __func__, __LINE__);
        ret = -1;
		goto err;
    }

    if (EVP_PKEY_sign(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey sign fail\n", __func__, __LINE__);
        ret = -1;
		goto err;
    }

    ret = 0;
    
err:
    EVP_PKEY_CTX_free(pkey_ctx);
	pkey_ctx = NULL;
	pkey = NULL;
    return ret;
}


int test_ecdsa_pkey_verify(EVP_PKEY *pkey, ENGINE *e, const unsigned char *digest, size_t digest_len, 
					    const unsigned char *signature, size_t signature_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;

    if (pkey == NULL || digest == NULL || signature == NULL || signature_len == 0) {
        Log_Error("input parameters %p %p %p %ld error\n", pkey, digest, signature, signature_len);
        return ret;
    }

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail\n", __func__, __LINE__);
        return -1;
    }

    if (EVP_PKEY_verify_init(pkey_ctx) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey verify init fail\n", __func__, __LINE__);
        ret = -1;
		goto err;
    }

    if (EVP_PKEY_verify(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey verify fail\n", __func__, __LINE__);
        ret = -1;
		goto err;
    }

    ret = 0;

err:
    EVP_PKEY_CTX_free(pkey_ctx);
	pkey_ctx = NULL;
	pkey = NULL;
    return ret;
}

int test_ecdsa_digest_sign_verify_openssl(ENGINE *e, curve_name curve, const EVP_MD *md, const unsigned char *msg, size_t msg_len)
{
	int ret = -1;	
    unsigned char signature[200];
    size_t signature_len = sizeof(signature);
	key_serial_t 	priv_keyid = -1;	
	key_serial_t 	pub_keyid = -1;
    EVP_PKEY 	*openssl_pkey = NULL;	
    EVP_PKEY 	*engine_pkey = NULL;
	char 		key_char[16] = {0};
	char		*key_buffer = NULL;
	int		key_buffer_len;
	uint32_t	key_bitlen;
	int 		nid;

	printf("********************************************************************************\n");
	printf("ECDSA-%s digest sign compare with openssl test: md: %s msg len %ld\n", 
		curve_string[curve], EVP_MD_name(md), msg_len);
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
	} else {
		Log_Error("unsupported curve %d\n", curve);
		return -1;
	}

	ret = openssl_generate_ec_pkey_key(nid, &openssl_pkey);
    if (ret) {
		Log_Error("%s %d: openssl_generate_pkey_key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

	printf("Digest Sign with OpenSSL\n");
	signature_len = sizeof(signature);
	ret = test_ecdsa_digest_sign(openssl_pkey, NULL, md, msg, msg_len, signature, &signature_len);
    if (ret) {
		Log_Error("%s %d: ecdsa curve %d sign fail\n", __func__, __LINE__, curve);
		ret = -5;
		goto err;
    }

	key_buffer = pkey_public_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from ecdsa pkey key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }
	//printf("pem key:\n");
	//printf("%s\n", key_buffer);

	//导入keymaster
	pub_keyid = crypto_import_key(TEE_TYPE_ECDSA_PUBLIC_KEY, (uint8_t *)key_buffer, key_bitlen, key_buffer_len);
	if (pub_keyid < 0) {
		Log_Error("%s %d: import ecdsa pem key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

	sprintf(key_char, "%ld", pub_keyid);
	Log_Debug("key id %ld, key char %s\n", pub_keyid, key_char);

	if (ENGINE_init(e)) {
		engine_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (engine_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	printf("Digest Verify with hsm engine\n");
	ret = test_ecdsa_digest_verify(engine_pkey, e, md, msg, msg_len, signature, signature_len);
    if (!ret) {
        Log_Debug("%s %d: test_ecdsa_pkey_verify() passed.\n", __func__, __LINE__);
    } else {
        Log_Error("%s %d: test_ecdsa_pkey_verify() failed.\n", __func__, __LINE__);
		goto err;
    }

	EVP_PKEY_free(engine_pkey);
	engine_pkey = NULL;

	free(key_buffer);
	key_buffer = NULL;

	key_buffer = pkey_private_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from ecdsa pkey key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	//导入keymaster
	priv_keyid = crypto_import_key(TEE_TYPE_ECDSA_KEYPAIR, (uint8_t *)key_buffer, key_bitlen, key_buffer_len);
	if (priv_keyid < 0) {
		Log_Error("%s %d: import ecdsa pem key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	sprintf(key_char, "%ld", priv_keyid);
	Log_Debug("key id %ld, key char %s\n", priv_keyid, key_char);

	if (ENGINE_init(e)) {
		engine_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (engine_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	printf("Digest Sign with hsm engine\n");
	signature_len = sizeof(signature);
	ret = test_ecdsa_digest_sign(engine_pkey, e, md, msg, msg_len, signature, &signature_len);
	if (ret) {
		Log_Error("%s %d: ecdsa curve %d sign fail\n", __func__, __LINE__, curve);
		ret = -5;
		goto err;
	}

	printf("Digest Verify with openssl\n");
	ret = test_ecdsa_digest_verify(openssl_pkey, NULL, md, msg, msg_len, signature, signature_len);
    if (!ret) {
        Log_Debug("%s %d: test_ecdsa_pkey_verify() passed.\n", __func__, __LINE__);
    } else {
        Log_Error("%s %d: test_ecdsa_pkey_verify() failed.\n", __func__, __LINE__);
		goto err;
    }

err:
	/* 注销密钥 */
	if (priv_keyid >= 0)
		crypto_invalidate_key(priv_keyid);

	if (pub_keyid >= 0)
		crypto_invalidate_key(pub_keyid);

	if (key_buffer != NULL) {
		free(key_buffer);
		key_buffer = NULL;
	}

	if (openssl_pkey != NULL) {
		EVP_PKEY_free(openssl_pkey);
		openssl_pkey = NULL;
	}
	
	if (engine_pkey != NULL) {
		EVP_PKEY_free(engine_pkey);
		engine_pkey = NULL;
	}
	return ret;
}

int test_ecdsa_digest_sign_verify_gen_test(ENGINE *e, curve_name curve, key_serial_t keyid, const EVP_MD *md, const unsigned char *msg, size_t msg_len)
{
    unsigned char *signature = NULL;
    size_t signature_len;
    int ret = 0;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};

	sprintf(key_char, "%ld", keyid);

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	signature_len = 0;

	printf("Sign with hsm engine\n");

	ret = test_ecdsa_digest_sign(pkey, e, md, msg, msg_len, NULL, &signature_len);
    if (ret) {
		Log_Error("%s %d: ecdsa get max sign len fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }
	Log_Debug("%s %d: test_ecdsa_digest_sign get data %ld\n", __func__, __LINE__, signature_len);

	EVP_PKEY_free(pkey);
	pkey = NULL;

    signature = malloc(signature_len);
	if (signature == NULL) {
		Log_Error("%s %d: malloc len %ld fail\n", __func__, __LINE__, signature_len);
		ret = -4;
		goto err;
	}

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	ret = test_ecdsa_digest_sign(pkey, e, md, msg, msg_len, signature, &signature_len);
    if (ret) {
		Log_Error("%s %d: ecdsa digest sign fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
    }
	Log_Debug("%s %d: test_ecdsa_digest_sign sign data %ld\n", __func__, __LINE__, signature_len);

	EVP_PKEY_free(pkey);
	pkey = NULL;

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load public key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	printf("Verify with hsm engine\n");

	ret = test_ecdsa_digest_verify(pkey, e, md, msg, msg_len, signature, signature_len);
    if (ret) {
		Log_Error("%s %d: ecdsa digest verify fail\n", __func__, __LINE__);
		ret = -6;
		goto err;
    }

    ret = 0;

err:
	
    if (signature != NULL) {
        free(signature);
		signature = NULL;
    }
	
	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
		pkey = NULL;
	}
    if (!ret) {
        Log_Debug("test_ecdsa_digest_sign_verify_gen() passed.\n");
    } else {
        Log_Error("test_ecdsa_digest_sign_verify_gen() failed.\n");
    }

	return ret;
}

int test_ecdsa_digest_sign_verify_gen(ENGINE *e, curve_name curve, const EVP_MD *md, const unsigned char *msg, size_t msg_len)
{
    int ret = 0;
	key_serial_t 	keyid = -1;
	uint32_t	key_bitlen;

	printf("********************************************************************************\n");
	printf("ECDSA-%s digest sign hsm test: md: %s msg len %ld\n", curve_string[curve], EVP_MD_name(md), msg_len);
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

	keyid = crypto_generate_key(TEE_TYPE_ECDSA_KEYPAIR, key_bitlen);
	if (keyid < 0) {
		Log_Error("%s %d: ecdsa generate key fail\n", __func__, __LINE__);
		return -1;
    }

	ret = test_ecdsa_digest_sign_verify_gen_test(e, curve, keyid, md, msg, msg_len);
	
	/* 注销密钥 */
	if (keyid >= 0)
		crypto_invalidate_key(keyid);

	return ret;
}

int test_ecdsa_digest_sign_verify_gen_bykeyid(ENGINE *e, curve_name curve, key_serial_t keyid, const EVP_MD *md, const unsigned char *msg, size_t msg_len)
{

	printf("********************************************************************************\n");
	printf("ECDSA-%s digest sign hsm test by keyid: md: %s msg len %ld keyid %ld\n", curve_string[curve], EVP_MD_name(md), msg_len, keyid);
	printf("********************************************************************************\n");

	return test_ecdsa_digest_sign_verify_gen_test(e, curve, keyid, md, msg, msg_len);
}

int test_ecdsa_pkey_sign_verify_openssl(ENGINE *e, curve_name curve, const unsigned char *digest, size_t digest_len)
{
	int ret = -1;	
    unsigned char signature[200];
    size_t signature_len = sizeof(signature);
	key_serial_t 	priv_keyid = -1;	
	key_serial_t 	pub_keyid = -1;
    EVP_PKEY 	*openssl_pkey = NULL;	
    EVP_PKEY 	*engine_pkey = NULL;
	char 		key_char[16] = {0};
	char		*key_buffer = NULL;
	int		key_buffer_len;
	uint32_t	key_bitlen;
	int 		nid;

	printf("********************************************************************************\n");
	printf("ECDSA-%s pkey sign compare with openssl test: digest len %ld\n", curve_string[curve], digest_len);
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
	} else {
		Log_Error("unsupported curve %d\n", curve);
		return -1;
	}

	ret = openssl_generate_ec_pkey_key(nid, &openssl_pkey);
    if (ret) {
		Log_Error("%s %d: openssl_generate_pkey_key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

	printf("Sign with OpenSSL\n");
	signature_len = sizeof(signature);
	ret = test_ecdsa_pkey_sign(openssl_pkey, NULL, digest, digest_len, signature, &signature_len);
    if (ret) {
		Log_Error("%s %d: ecdsa curve %d sign fail\n", __func__, __LINE__, curve);
		ret = -2;
		goto err;
    }

	key_buffer = pkey_public_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from ecdsa pkey key fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }
	//printf("public pem key:\n");
	//printf("%s\n", key_buffer);

	//导入keymaster
	pub_keyid = crypto_import_key(TEE_TYPE_ECDSA_PUBLIC_KEY, (uint8_t *)key_buffer, key_bitlen, key_buffer_len);
	if (pub_keyid < 0 || pub_keyid > 0xffff) {
		Log_Error("%s %d: import ecdsa pem key fail\n", __func__, __LINE__);
		ret = -4;
		goto err;
    }

	sprintf(key_char, "%ld", pub_keyid);
	Log_Debug("key id %ld, key char %s\n", pub_keyid, key_char);

	if (ENGINE_init(e)) {
		engine_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (engine_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -5;
		goto err;
	}

	printf("Verify with hsm engine\n");
	ret = test_ecdsa_pkey_verify(engine_pkey, e, digest, digest_len, signature, signature_len);
    if (!ret) {
        Log_Debug("%s %d: test_ecdsa_pkey_verify() success.\n", __func__, __LINE__);
    } else {
        Log_Error("%s %d: test_ecdsa_pkey_verify() failed.\n", __func__, __LINE__);
		goto err;
    }

	free(key_buffer);
	key_buffer = NULL;

	EVP_PKEY_free(engine_pkey);
	engine_pkey = NULL;

	key_buffer = pkey_private_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from ecdsa pkey key fail\n", __func__, __LINE__);
		ret = -6;
		goto err;
	}

	//printf("private pem key:\n");
	//printf("%s\n", key_buffer);

	//导入keymaster
	priv_keyid = crypto_import_key(TEE_TYPE_ECDSA_KEYPAIR, (uint8_t *)key_buffer, key_bitlen, key_buffer_len);
	if (priv_keyid < 0 || priv_keyid > 0xffff) {
		Log_Error("%s %d: import ecdsa pem key fail\n", __func__, __LINE__);
		ret = -7;
		goto err;
	}

	sprintf(key_char, "%ld", priv_keyid);
	Log_Debug("key id %ld, key char %s\n", priv_keyid, key_char);

	if (ENGINE_init(e)) {
		engine_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (engine_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -8;
		goto err;
	}

	printf("Sign with hsm engine\n");
	memset(signature, 0, sizeof(signature));
	signature_len = sizeof(signature);
	ret = test_ecdsa_pkey_sign(engine_pkey, e, digest, digest_len, signature, &signature_len);
	if (ret) {
		Log_Error("%s %d: ecdsa curve %d sign fail\n", __func__, __LINE__, curve);
		ret = -9;
		goto err;
	}

	printf("Verify with hsm engine\n");
	ret = test_ecdsa_pkey_verify(openssl_pkey, NULL, digest, digest_len, signature, signature_len);
    if (!ret) {
        Log_Debug("%s %d: test_ecdsa_pkey_verify() success.\n", __func__, __LINE__);
    } else {
        Log_Error("%s %d: test_ecdsa_pkey_verify() failed.\n", __func__, __LINE__);
		goto err;
    }

err:
	/* 注销密钥 */
	if (priv_keyid >= 0 && priv_keyid < 0xffff) {
		crypto_invalidate_key(priv_keyid);
	}

	if (pub_keyid >= 0 && priv_keyid < 0xffff) {
		crypto_invalidate_key(pub_keyid);
	}

	if (openssl_pkey != NULL) {
		EVP_PKEY_free(openssl_pkey);
		openssl_pkey = NULL;
	}
	
	if (engine_pkey != NULL) {
		EVP_PKEY_free(engine_pkey);
		engine_pkey = NULL;
	}
	
	if (key_buffer != NULL) {
		free(key_buffer);
		key_buffer = NULL;
	}
	return ret;
}

#if 0
static void bn_hex_printf(BIGNUM * a)  
{  
    char *p = BN_bn2hex(a);  
    printf("0x%s\n", p);
    OPENSSL_free(p);  
}

static int hsm_engine_pkey_ec_decode_signature_2(const uint8_t *in, size_t in_length, uint8_t *out, size_t *out_length, uint32_t curve)
{
	ECDSA_SIG* ec_signature = NULL;	
	const uint8_t *p = in;
	BIGNUM* bn_r = NULL;
	BIGNUM* bn_s = NULL;	
    unsigned char *der = NULL;
	int der_length = -1;
	int r_len, s_len;
	int pad_offset;
	int ret;

	Log_Error("%s(%d): enter\n\n", __func__, __LINE__);

	if (in == NULL || in_length == 0 || out == NULL || out_length == NULL) {
		Log_Error("%s(%d): Check NULL pointer\n", __func__, __LINE__);
		return -1;
	}

	if (curve == P_CURVE_256) {
		r_len = 32;
		s_len = 32;
	} else if (curve == P_CURVE_384) {
		r_len = 48;
		s_len = 48;
	} else if (curve == P_CURVE_521) {
		r_len = 66;
		s_len = 66;
	}

	if (*out_length < (r_len + s_len)) {
		Log_Error("%s(%d): out_length %ld is shorter than %d\n", __func__, __LINE__, *out_length, r_len + s_len);
		ret = -1;
        goto err;
    }

    ec_signature = ECDSA_SIG_new();
    if (ec_signature == NULL) {
		Log_Error("%s(%d): New ecdsa sig fail\n", __func__, __LINE__);
        return -1;
    }

	if (d2i_ECDSA_SIG(&ec_signature, &in, in_length) == NULL) {
		Log_Error("%s(%d): d2i_ECDSA_SIG fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	/* Ensure signature uses DER and doesn't have trailing garbage */
	der_length = i2d_ECDSA_SIG(ec_signature, &der);
	if (der_length != in_length || memcmp(p, der, der_length) != 0) {
		Log_Error("%s(%d): i2d_ECDSA_SIG fail, derlen(%d), sig_len(%ld)\n\n", __func__, __LINE__, der_length, in_length);
		ret = -1;
		goto err;
	}

	bn_r = (void *)ECDSA_SIG_get0_r((const ECDSA_SIG *)ec_signature);
	if (bn_r == NULL) {
		Log_Error("%s(%d): failed to get r\n\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}
	
	printf("bn_r\n");
	bn_hex_printf(bn_r);

	bn_s = (void *)ECDSA_SIG_get0_s((const ECDSA_SIG *)ec_signature);
	if (bn_s == NULL) {
		Log_Error("%s(%d): failed to get s\n\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}
	printf("bn_s\n");
	bn_hex_printf(bn_s);

	Log_Error("%s(%d): r or s bytes = (%d, %d) success\n", __func__, __LINE__, BN_num_bytes(bn_r), BN_num_bytes(bn_s));

	pad_offset = r_len - BN_num_bytes(bn_r);

	OPENSSL_cleanse(out, pad_offset);

	if (BN_bn2bin(bn_r, out + pad_offset) < 0) {
		Log_Error("%s(%d): bignum r to bin fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}
	PRINT_BUFFER("r", out, r_len);

	pad_offset = s_len - BN_num_bytes(bn_s);
	OPENSSL_cleanse(out + r_len, pad_offset);

	if (BN_bn2bin(bn_s, out + r_len + pad_offset) < 0) {
		Log_Error("%s(%d): bignum r to bin fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}
	PRINT_BUFFER("s", out+r_len, s_len);

	*out_length = r_len + s_len;
	ret = 1;

err:
    if (der_length > 0) {
        OPENSSL_clear_free(der, der_length);
    }

	ECDSA_SIG_free(ec_signature);

	return ret;
}

//in: raw signature
//out: der signature
static int hsm_engine_pkey_ec_encode_signature_2(const             uint8_t *in, size_t in_length,
										        	uint8_t *out, size_t *out_length)
{
	ECDSA_SIG* ec_signature = NULL;
	BIGNUM* bn_r = NULL;
	BIGNUM* bn_s = NULL;
	int der_length;
	int ret;

	Log_Error("%s(%d): enter\n\n", __func__, __LINE__);

	if (in == NULL || in_length == 0 || out == NULL || out_length == NULL) {
		Log_Error("%s(%d): Check NULL pointer\n", __func__, __LINE__);
		return -1;
	}

    ec_signature = ECDSA_SIG_new();
    if (ec_signature == NULL) {
		Log_Error("%s(%d): New ecdsa sig fail\n", __func__, __LINE__);
        return -1;
    }

    bn_r = BN_bin2bn(in, (int) in_length / 2, NULL);
    if (bn_r == NULL) {
		Log_Error("%s(%d): convert r to bignum fail\n", __func__, __LINE__);
		ret = -1;
        goto out;
    }

	printf("bn_r\n");
	bn_hex_printf(bn_r);

    bn_s = BN_bin2bn(in + in_length / 2, (int) in_length / 2, NULL);
    if (bn_s == NULL) {
		Log_Error("%s(%d): convert s to bignum fail\n", __func__, __LINE__);
		ret = -1;
        goto out;
    }

	printf("bn_s\n");
	bn_hex_printf(bn_s);

    ECDSA_SIG_set0(ec_signature, bn_r, bn_s);
	/* free bignum in ec_signature */
	bn_r = NULL;
	bn_s = NULL;

    der_length = i2d_ECDSA_SIG(ec_signature, &out);
    if (der_length <= 0) {
		Log_Error("%s(%d): convert to der fail\n", __func__, __LINE__);
		ret = -1;
        goto out;
    }

	if (*out_length < der_length) {
		Log_Error("%s(%d): out_length %ld is shorter than %d\n", __func__, __LINE__, *out_length, der_length);
		ret = -1;
        goto out;
    }

	*out_length = der_length;
	ret = 1;

out:
    BN_free(bn_r);
    BN_free(bn_s);
    ECDSA_SIG_free(ec_signature);
    return ret;
}

int test_ecdsa_pkey_sign_verify_openssl_2(ENGINE *e, curve_name curve, const unsigned char *digest, size_t digest_len)
{
	int ret = -1;	
    unsigned char signature[200];
    size_t signature_len = sizeof(signature);
	key_serial_t 	priv_keyid = -1;	
	key_serial_t 	pub_keyid = -1;
    EVP_PKEY 	*openssl_pkey = NULL;	
    EVP_PKEY 	*engine_pkey = NULL;
	char 		key_char[16] = {0};
	char		*key_buffer = NULL;
	long		key_buffer_len;
	uint32_t	key_bitlen;
	int 		nid;
    uint8_t signature_bin[132] = {
        0x00,0x0A,0xFE,0x85,0x11,0xD6,0x0C,0x27,0x0B,0x6C,0xF8,0x05,0xFC,0x16,0x4B,0x1A,
        0x95,0x32,0x3A,0x3C,0xAC,0xDE,0x41,0x23,0x8D,0x4A,0x63,0xF1,0x0E,0x64,0x5C,0xBF,
        0xB7,0x22,0x50,0x0A,0xE7,0xAC,0x0D,0xC9,0x31,0xB9,0xEE,0xDD,0x1D,0xFA,0x28,0xFE,
        0xF3,0x2D,0xD6,0x5E,0xD2,0x39,0xF3,0x6B,0x0E,0x68,0x94,0xAE,0x17,0x55,0x56,0x7E,
        0x3A,0x10, 0x00,0x00,0x80,0xA2,0x30,0x28,0x19,0x34,0xF3,0x25,0xB7,0x05,0xA4,0x9B,0x50,0x51,
        0x26,0x8A,0xE9,0x91,0x07,0xFE,0xA5,0x6C,0x04,0x54,0x28,0x57,0xEB,0xB8,0x31,0x77,
        0xF6,0xFF,0xBC,0x24,0x00,0x91,0xA0,0x4C,0x56,0x67,0xAE,0x12,0x4C,0xE1,0x70,0x18,
        0xF9,0x13,0xEC,0x58,0xE3,0x1E,0x2D,0xA1,0x8F,0xD3,0x46,0xEE,0x7C,0x4C,0xBE,0xCB,
        0xFE,0x4D,};
    size_t signature_bin_length = 132;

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

	ret = openssl_generate_ec_pkey_key(nid, &openssl_pkey);
    if (ret) {
		Log_Error("%s %d: openssl_generate_pkey_key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

//	printf("Sign with OpenSSL\n");
//	signature_len = sizeof(signature);
//	ret = test_ecdsa_pkey_sign(openssl_pkey, NULL, digest, digest_len, signature, &signature_len);
//    if (ret) {
//		Log_Error("%s %d: ecdsa curve %d sign fail\n", __func__, __LINE__, curve);
//		ret = -5;
//		goto err;
//    }

	ret = hsm_engine_pkey_ec_encode_signature_2(signature_bin, signature_bin_length, signature, &signature_len);
	if (ret != 1) {
		Log_Error("%s(%d): Convert Ec sign t der fail\n", __func__, __LINE__);
		return -1;
	}

	print_buf_U8(signature, signature_len, "test_ecdsa_pkey_sign_verify_openssl_2 sig1");

	ret = hsm_engine_pkey_ec_decode_signature_2(signature, signature_len, signature_bin, &signature_bin_length, curve);
	if (ret != 1) {
		Log_Error("%s(%d): Convert Ec sign t der fail\n", __func__, __LINE__);
		return -1;
	}

	print_buf_U8(signature, signature_len, "test_ecdsa_pkey_sign_verify_openssl_2 sig2");

//	printf("Verify with OpenSSL\n");
//	ret = test_ecdsa_pkey_verify(openssl_pkey, NULL, digest, digest_len, signature, signature_len);
//    if (!ret) {
//        printf("%s %d: test_ecdsa_pkey_verify() success.\n", __func__, __LINE__);
//    } else {
//        printf("%s %d: test_ecdsa_pkey_verify() failed.\n", __func__, __LINE__);
//		goto err;
//    }

err:
	if (openssl_pkey != NULL) {
		EVP_PKEY_free(openssl_pkey);
	}
	return ret;
}
#endif

int test_ecdsa_pkey_sign_verify_gen_test(ENGINE *e, curve_name curve, key_serial_t keyid, const unsigned char *digest, size_t digest_len)
{
    unsigned char *signature = NULL;
    size_t signature_len = 0;
    int ret = 0;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};

	sprintf(key_char, "%ld", keyid);

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	printf("Sign with hsm engine\n");

	ret = test_ecdsa_pkey_sign(pkey, e, digest, digest_len, NULL, &signature_len);
    if (ret) {
		Log_Error("%s %d: ecdsa curve %d get sign len fail\n", __func__, __LINE__, curve);
		ret = -3;
		goto err;
    }

	EVP_PKEY_free(pkey);
	pkey = NULL;

	Log_Debug("%s %d: test_ecdsa_pkey_sign_verify_gen get data %ld\n", __func__, __LINE__, signature_len);

    signature = malloc(signature_len);
	if (signature == NULL) {
		Log_Error("%s %d: malloc len %ld fail\n", __func__, __LINE__, signature_len);
		ret = -4;
		goto err;
	}

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	ret = test_ecdsa_pkey_sign(pkey, e, digest, digest_len, signature, &signature_len);
    if (ret) {
		Log_Error("%s %d: ecdsa curve %d sign fail\n", __func__, __LINE__, curve);
		ret = -5;
		goto err;
    }

	EVP_PKEY_free(pkey);
	pkey = NULL;

	Log_Error("%s %d: test_ecdsa_pkey_sign_verify_gen sign data %ld\n", __func__, __LINE__, signature_len);

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load public key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	printf("Verify with hsm engine\n");

	ret = test_ecdsa_pkey_verify(pkey, e, digest, digest_len, signature, signature_len);
    if (ret) {
		Log_Error("%s %d: ecdsa curve %d verify fail\n", __func__, __LINE__, curve);
		ret = -6;
		goto err;
    }

    ret = 0;

err:
	
    if (signature != NULL) {
        free(signature);
		signature = NULL;
    }
	
	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
		pkey = NULL;
	}

    if (!ret) {
        Log_Debug("test_ecdsa_pkey_sign_verify_gen() success.\n");
    } else {
        Log_Error("test_ecdsa_pkey_sign_verify_gen() failed.\n");
    }

	return ret;
}

int test_ecdsa_pkey_sign_verify_gen(ENGINE *e, curve_name curve, const unsigned char *digest, size_t digest_len)
{
    int ret = 0;
	key_serial_t 	keyid = -1;
	uint32_t	key_bitlen;

	printf("********************************************************************************\n");
	printf("ECDSA-%s pkey sign hsm test: digest len %ld\n", curve_string[curve], digest_len);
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

	keyid = crypto_generate_key(TEE_TYPE_ECDSA_KEYPAIR, key_bitlen);
	if (keyid < 0) {
		Log_Error("%s %d: ecdsa generate key fail\n", __func__, __LINE__);
		return -1;
    }

    ret = test_ecdsa_pkey_sign_verify_gen_test(e, curve, keyid, digest, digest_len);
	
	/* 注销密钥 */
	if (keyid >= 0)
		crypto_invalidate_key(keyid);
	return ret;
}

int test_ecdsa_pkey_sign_verify_gen_bykeyid(ENGINE *e, curve_name curve, key_serial_t keyid, const unsigned char *digest, size_t digest_len)
{

	printf("********************************************************************************\n");
	printf("ECDSA-%s pkey sign hsm test by keyid: digest len %ld keyid %ld\n", curve_string[curve], digest_len, keyid);
	printf("********************************************************************************\n");

	return test_ecdsa_pkey_sign_verify_gen_test(e, curve, keyid, digest, digest_len);
}

