#include "openssl_engine_test_lib.h"

int test_rsa_digest_sign(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md, const unsigned char *message, size_t message_len, 
							    unsigned char *signature, size_t *signature_len, int padMode, int salt_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;
    EVP_MD_CTX *md_ctx = NULL;

    if (pkey == NULL || message == NULL || message_len < 1 || signature_len == NULL || md == NULL) {
		Log_Error("%s %d: input parameters error\n", __func__, __LINE__);
        return -1;
    }

    md_ctx = EVP_MD_CTX_new();
    if (md_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_MD_CTX_new fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
    }

    if (EVP_DigestSignInit(md_ctx, &pkey_ctx, md, e, pkey) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa digest sign init 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

    if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, padMode) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa sign set padding %d fail\n", __func__, __LINE__, padMode);
		ret = -1;
		goto err;
    }

    if (EVP_PKEY_CTX_set_signature_md(pkey_ctx, md) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa sign set md fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

    if (padMode == RSA_PKCS1_PSS_PADDING) {
        if (EVP_PKEY_CTX_set_rsa_pss_saltlen(pkey_ctx, salt_len) != 1) {
			ERR_print_errors_fp(stderr);
            Log_Error("%s %d: rsa pss sign set saltlen %d fail\n", __func__, __LINE__, salt_len);
            ret = -1;
            goto err;
        }
    }

    if (EVP_DigestSign(md_ctx, signature, signature_len, message, message_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa digest sign fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = 0;

err:
    EVP_MD_CTX_free(md_ctx);
    return ret;
}

int test_rsa_digest_verify(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md, const unsigned char *message, size_t message_len, 
							    unsigned char *signature, size_t signature_len, int padMode, int salt_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;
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
    
    if (EVP_DigestVerifyInit(md_ctx, &pkey_ctx, md, e, pkey) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa digest verify init 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

    if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, padMode) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa verify set padding %d fail\n", __func__, __LINE__, padMode);
		ret = -1;
		goto err;
    }

    if (EVP_PKEY_CTX_set_signature_md(pkey_ctx, md) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa verify set md fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

    if (padMode == RSA_PKCS1_PSS_PADDING) {
        if (EVP_PKEY_CTX_set_rsa_pss_saltlen(pkey_ctx, salt_len) != 1) {
			ERR_print_errors_fp(stderr);
            Log_Error("%s %d: rsa pss verify set saltlen %d fail\n", __func__, __LINE__, salt_len);
            ret = -1;
            goto err;
        }
    }

    if (EVP_DigestVerify(md_ctx, signature, signature_len, message, message_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa verify fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

    ret = 0;

err:
    EVP_MD_CTX_free(md_ctx);
    return ret;
}

int test_rsa_pkey_sign(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md, const unsigned char *digest, size_t digest_len, 
					    	unsigned char *signature, size_t *signature_len, int padMode, int salt_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;

    if (pkey == NULL || digest == NULL || signature_len == NULL || md == NULL) {
        Log_Error("input parameters error\n");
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
	   Log_Error("%s %d: rsa pkey sign fail\n", __func__, __LINE__);
	   ret = -1;
	   goto err;
   }

   if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, padMode) != 1) {
   		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa sign set padding %d fail\n", __func__, __LINE__, padMode);
		ret = -1;
		goto err;
    }

    if (EVP_PKEY_CTX_set_signature_md(pkey_ctx, md) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa sign set md fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

    if (padMode == RSA_PKCS1_PSS_PADDING) {
        if (EVP_PKEY_CTX_set_rsa_pss_saltlen(pkey_ctx, salt_len) != 1) {
			ERR_print_errors_fp(stderr);
            Log_Error("%s %d: rsa pss sign set saltlen %d fail\n", __func__, __LINE__, salt_len);
            ret = -1;
            goto err;
        }
    }

    if (EVP_PKEY_sign(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa pkey verify fail\n", __func__, __LINE__);
        ret = -1;
		goto err;
    }

    ret = 0;
    
err:
    EVP_PKEY_CTX_free(pkey_ctx);    
    return ret;
}


int test_rsa_pkey_verify(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md, const unsigned char *digest, size_t digest_len, 
					    		const unsigned char *signature, size_t signature_len, int padMode, int salt_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;

    if (pkey == NULL || digest == NULL || signature == NULL || signature_len == 0 || md == NULL) {
        Log_Error("input parameters error\n");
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
		Log_Error("%s %d: rsa pkey verify init fail\n", __func__, __LINE__);
        ret = -1;
		goto err;
    }

    if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, padMode) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa verify set padding %d fail\n", __func__, __LINE__, padMode);
		ret = -1;
		goto err;
    }

    if (EVP_PKEY_CTX_set_signature_md(pkey_ctx, md) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa verify set md fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

    if (padMode == RSA_PKCS1_PSS_PADDING) {
        if (EVP_PKEY_CTX_set_rsa_pss_saltlen(pkey_ctx, salt_len) != 1) {
			ERR_print_errors_fp(stderr);
            Log_Error("%s %d: rsa pss verify set saltlen %d fail\n", __func__, __LINE__, salt_len);
            ret = -1;
            goto err;
        }
    }

    if (EVP_PKEY_verify(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa pkey verify fail\n", __func__, __LINE__);
        ret = -1;
		goto err;
    }

    ret = 0;

err:
    EVP_PKEY_CTX_free(pkey_ctx);
    return ret;
}

int test_rsa_digest_sign_verify_openssl(ENGINE *e, EVP_PKEY *openssl_pkey, int keybitlen, const EVP_MD *md, int padmod, int salt_len,
													unsigned char *msg, int msg_len)
{
	int ret = -1;	
    unsigned char signature[512];
    size_t signature_len = sizeof(signature);
	key_serial_t 	priv_keyid = -1;
	key_serial_t 	pub_keyid = -1;
    EVP_PKEY 	*engine_pkey = NULL;
	char 		key_char[16] = {0};
	char		*key_buffer = NULL;
	int		key_buffer_len;

	printf("********************************************************************************\n");
	printf("rsa-%d digest sign compare with openssl test: padMode %d md: %s message len %d salt len %d\n", 
		keybitlen, padmod, md ? EVP_MD_name(md) : "no md", msg_len, salt_len);
	printf("********************************************************************************\n");

	printf("Digest Sign with OpenSSL\n");
	signature_len = sizeof(signature);
	ret = test_rsa_digest_sign(openssl_pkey, NULL, md, msg, msg_len, signature, &signature_len, padmod, salt_len);
    if (ret) {
		Log_Error("%s %d: rsa digest sign fail\n", __func__, __LINE__);
		ret = -2;
		goto err;
    }

	key_buffer = pkey_public_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from rsa pkey key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

	//printf("rsa public key:\n");
	//printf("%s\n", key_buffer);

	//导入keymaster
	pub_keyid = crypto_import_key(TEE_TYPE_RSA_PUBLIC_KEY, (uint8_t *)key_buffer, keybitlen, key_buffer_len);
	if (pub_keyid < 0 || pub_keyid > 0xffff) {
		Log_Error("%s %d: import rsa pem key fail\n", __func__, __LINE__);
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
		Log_Error("%s %d: rsa engine load public key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	printf("Digest Verify with hsm engine\n");
	ret = test_rsa_digest_verify(engine_pkey, e, md, msg, msg_len, signature, signature_len, padmod, salt_len);
    if (!ret) {
        Log_Debug("%s %d: test_rsa_digest_sign_verify_openssl() success.\n", __func__, __LINE__);
    } else {
        Log_Error("%s %d: test_rsa_digest_sign_verify_openssl() fail.\n", __func__, __LINE__);
		goto err;
    }

	EVP_PKEY_free(engine_pkey);
	engine_pkey = NULL;

	free(key_buffer);
	key_buffer = NULL;

	key_buffer = pkey_private_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from rsa pkey key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	//printf("rsa private key:\n");
	//printf("%s\n", key_buffer);

	//导入keymaster
	priv_keyid = crypto_import_key(TEE_TYPE_RSA_KEYPAIR, (uint8_t *)key_buffer, keybitlen, key_buffer_len);
	if (priv_keyid < 0 || priv_keyid > 0xffff) {
		Log_Error("%s %d: import rsa pem key fail\n", __func__, __LINE__);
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
		Log_Error("%s %d: rsa engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	printf("Digest Sign with hsm engine\n");
	signature_len = sizeof(signature);
	ret = test_rsa_digest_sign(engine_pkey, e, md, msg, msg_len, signature, &signature_len, padmod, salt_len);
	if (ret) {
		Log_Error("%s %d: rsa digest sign fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
	}

	printf("Digest Verify with openssl\n");
	ret = test_rsa_digest_verify(openssl_pkey, NULL, md, msg, msg_len, signature, signature_len, padmod, salt_len);
    if (!ret) {
        Log_Debug("%s %d: test_rsa_digest_sign_verify_openssl() success.\n", __func__, __LINE__);
    } else {
        Log_Error("%s %d: test_rsa_digest_sign_verify_openssl() failed.\n", __func__, __LINE__);
		goto err;
    }

err:
	/* 注销密钥 */
	if (priv_keyid >= 0)
		crypto_invalidate_key(priv_keyid);

	if (pub_keyid >= 0)
		crypto_invalidate_key(pub_keyid);

// free outside
//	if (openssl_pkey != NULL) {
//		EVP_PKEY_free(openssl_pkey);
//		openssl_pkey = NULL;
//	}
	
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


int test_rsa_digest_sign_verify_gen(ENGINE *e, int key_bitlen, key_serial_t	keyid, const EVP_MD *md, int padmod, int salt_len,
													unsigned char *msg, int msg_len)
{
    unsigned char *signature = NULL;
    size_t signature_len = 0;
    int ret = 0;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};

	printf("********************************************************************************\n");
	printf("rsa-%d digest sign hsm test: keyid %ld padMode %d md: %s message len %d salt len %d\n", 
		key_bitlen, keyid, padmod, md ? EVP_MD_name(md) : "no md", msg_len, salt_len);
	printf("********************************************************************************\n");

	sprintf(key_char, "%ld", keyid);
	
	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	ret = test_rsa_digest_sign(pkey, e, md, msg, msg_len, NULL, &signature_len, padmod, salt_len);
    if (ret) {
		Log_Error("%s %d: rsa get max sign len fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }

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
		Log_Error("%s %d: rsa engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	ret = test_rsa_digest_sign(pkey, e, md, msg, msg_len, signature, &signature_len, padmod, salt_len);
    if (ret) {
		Log_Error("%s %d: rsa digest sign fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
    }

	EVP_PKEY_free(pkey);
	pkey = NULL;

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}
	ret = test_rsa_digest_verify(pkey, e, md, msg, msg_len, signature, signature_len, padmod, salt_len);
    if (ret) {
		Log_Error("%s %d: rsa digest verify fail\n", __func__, __LINE__);
		ret = -6;
		goto err;
    }

    ret = 0;

err:

    if (signature != NULL) {
        free(signature);
    }
	
	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
		pkey = NULL;
	}

    if (!ret) {
        Log_Debug("test_rsa_digest_sign_verify_gen() success.\n");
    } else {
        Log_Error("test_rsa_digest_sign_verify_gen() failed.\n");
    }

	return ret;
}

int test_rsa_pkey_sign_verify_openssl(ENGINE *e, EVP_PKEY *openssl_pkey, int keybitlen, const EVP_MD *md, int padmod, int salt_len,
													unsigned char *digest, int digest_len)
{
	int ret = -1;	
    unsigned char signature[512];
    size_t signature_len = sizeof(signature);
	key_serial_t 	priv_keyid = -1;	
	key_serial_t 	pub_keyid = -1;
    EVP_PKEY 	*engine_pkey = NULL;
	char 		key_char[16] = {0};
	char		*key_buffer = NULL;
	int		key_buffer_len;

	printf("********************************************************************************\n");
	printf("rsa-%d pkey sign compare with openssl test: padMode %d md: %s digest len %d salt len %d\n", 
		keybitlen, padmod, md ? EVP_MD_name(md) : "no md", digest_len, salt_len);
	printf("********************************************************************************\n");

	printf("Sign with OpenSSL\n");
	signature_len = sizeof(signature);
	ret = test_rsa_pkey_sign(openssl_pkey, NULL, md, digest, digest_len, signature, &signature_len, padmod, salt_len);
    if (ret) {
		Log_Error("%s %d: rsa pkey sign fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
    }

	key_buffer = pkey_public_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from rsa pkey key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

//	printf("len %d rsa public key:\n", key_buffer_len);
//	printf("%s\n", key_buffer);
//	usleep(30000);

	//导入keymaster
	pub_keyid = crypto_import_key(TEE_TYPE_RSA_PUBLIC_KEY, (uint8_t *)key_buffer, keybitlen, key_buffer_len);
	if (pub_keyid < 0 || pub_keyid > 0xffff) {
		Log_Error("%s %d: import rsa pem key fail\n", __func__, __LINE__);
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
		Log_Error("%s %d: engine load public key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	printf("Verify with hsm engine\n");
	ret = test_rsa_pkey_verify(engine_pkey, e, md, digest, digest_len, signature, signature_len, padmod, salt_len);
    if (!ret) {
        Log_Debug("%s %d: test_rsa_pkey_verify() passed.\n", __func__, __LINE__);
    } else {
        Log_Error("%s %d: test_rsa_pkey_verify() failed.\n", __func__, __LINE__);
		goto err;
    }

	EVP_PKEY_free(engine_pkey);
	engine_pkey = NULL;

	free(key_buffer);
	key_buffer = NULL;


	key_buffer = pkey_private_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from rsa pkey key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

//	printf("rsa private key:\n");
//	printf("%s\n", key_buffer);

	//导入keymaster
	priv_keyid = crypto_import_key(TEE_TYPE_RSA_KEYPAIR, (uint8_t *)key_buffer, keybitlen, key_buffer_len);
	if (priv_keyid < 0 || priv_keyid > 0xffff) {
		Log_Error("%s %d: import rsa pem key fail\n", __func__, __LINE__);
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

	printf("Sign with hsm engine\n");
	signature_len = sizeof(signature);
	ret = test_rsa_pkey_sign(engine_pkey, e, md, digest, digest_len, signature, &signature_len, padmod, salt_len);
	if (ret) {
		Log_Error("%s %d: rsa pkey sign fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
	}

	printf("Verify with Openssl\n");
	ret = test_rsa_pkey_verify(openssl_pkey, NULL, md, digest, digest_len, signature, signature_len, padmod, salt_len);
    if (!ret) {
        Log_Debug("%s %d: test_rsa_pkey_verify() success.\n", __func__, __LINE__);
    } else {
        Log_Error("%s %d: test_rsa_pkey_verify() failed.\n", __func__, __LINE__);
		goto err;
    }

err:
	/* 注销密钥 */
	if (priv_keyid >= 0)
		crypto_invalidate_key(priv_keyid);

	if (pub_keyid >= 0)
		crypto_invalidate_key(pub_keyid);

//	free outside
//	if (openssl_pkey != NULL) {
//		EVP_PKEY_free(openssl_pkey);
//	}
	
	if (engine_pkey != NULL) {
		EVP_PKEY_free(engine_pkey);
	}

	if (key_buffer != NULL) {
		free(key_buffer);
		key_buffer = NULL;
	}
	return ret;
}

int test_rsa_pkey_sign_verify_gen(ENGINE *e, int key_bitlen, key_serial_t	keyid, const EVP_MD *md, int padmod, int salt_len,
													unsigned char *digest, int digest_len)
{
    unsigned char *signature = NULL;
    size_t signature_len = 0;
    int ret = 0;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};

	printf("********************************************************************************\n");
	printf("rsa-%d pkey sign hsm test: keyid %ld padMode %d md: %s digest len %d salt len %d\n", 
		key_bitlen, keyid, padmod, md ? EVP_MD_name(md) : "no md", digest_len, salt_len);
	printf("********************************************************************************\n");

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

	ret = test_rsa_pkey_sign(pkey, e, md, digest, digest_len, NULL, &signature_len, padmod, salt_len);
    if (ret) {
		Log_Error("%s %d: rsa pkey sign get max sig length fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }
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
		Log_Error("%s %d: engine load public key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	ret = test_rsa_pkey_sign(pkey, e, md, digest, digest_len, signature, &signature_len, padmod, salt_len);
    if (ret) {
		Log_Error("%s %d: rsa pkey sign fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
    }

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

	ret = test_rsa_pkey_verify(pkey, e, md, digest, digest_len, signature, signature_len, padmod, salt_len);
    if (ret) {
		Log_Error("%s %d: rsa pkey verify fail\n", __func__, __LINE__);
		ret = -6;
		goto err;
    }

    ret = 0;

err:
    if (signature != NULL) {
        free(signature);
    }
	
	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
		pkey = NULL;
	}

    if (!ret) {
        Log_Debug("test_rsa_pkey_sign_verify_gen() success.\n");
    } else {
        Log_Error("test_rsa_pkey_sign_verify_gen() failed.\n");
    }

	return ret;
}

int test_rsa_key(ENGINE *e, key_serial_t 	keyid, const EVP_MD *md, int padmod, int salt_len,
													unsigned char *digest, int digest_len)
{
    unsigned char signature[512] = {0};
    size_t signature_len = sizeof(signature);
	unsigned char public_key[512] = {0};
	uint32_t public_keylen = sizeof(public_key);
    int ret = 0;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};
	key_serial_t 	keyid2 = -1;

//HSM生成密钥id, keyid

//签名
	sprintf(key_char, "%ld", keyid);
	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load public key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	ret = test_rsa_pkey_sign(pkey, e, md, digest, digest_len, signature, &signature_len, padmod, salt_len);
    if (ret) {
		Log_Error("%s %d: rsa pkey sign fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
    }

	EVP_PKEY_free(pkey);
	pkey = NULL;

//导出公钥
	ret = crypto_export_key(keyid, (char *)public_key, &public_keylen);
    if (ret) {
		Log_Error("%s %d: rsa pkey sign fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
    }

	printf("len %d rsa public key:\n", public_keylen);
	printf("%s\n", public_key);
	usleep(30000);

	printf("convert public pem key to pkey\n");
	pkey = pem_to_pkey_key((char *)public_key);
	print_rsa_key(pkey);

	EVP_PKEY_free(pkey);
	pkey = NULL;

//导入公钥
	keyid2 = crypto_import_key(TEE_TYPE_RSA_PUBLIC_KEY, public_key, 2048, public_keylen);
	if (keyid2 < 0) {
		Log_Error("%s %d: import rsa pem key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

	sprintf(key_char, "%ld", keyid2);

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

	ret = test_rsa_pkey_verify(pkey, e, md, digest, digest_len, signature, signature_len, padmod, salt_len);
    if (ret) {
		Log_Error("%s %d: rsa pkey verify fail\n", __func__, __LINE__);
		ret = -6;
		goto err;
    }

	ret = 0;

err:	
	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
		pkey = NULL;
	}
	if (keyid2 >= 0)
		crypto_invalidate_key(keyid2);

	return ret;
}

int test_rsa_key_2(ENGINE *e, EVP_PKEY *openssl_pkey, int keybitlen, const EVP_MD *md, int padmod, int salt_len,
													unsigned char *digest, int digest_len)
{
	int ret = -1;	
    unsigned char signature[512];
    size_t signature_len = sizeof(signature);
	key_serial_t 	pub_keyid = -1;
    EVP_PKEY 	*engine_pkey = NULL;
	char 		key_char[16] = {0};
	char		*key_buffer = NULL;
	int		key_buffer_len;

	printf("********************************************************************************\n");
	printf("rsa-%d pkey sign compare with openssl test: padMode %d md %s digest len %d salt len %d\n", 
		keybitlen, padmod, md ? EVP_MD_name(md) : "no md", digest_len, salt_len);
	printf("********************************************************************************\n");

	printf("Sign with OpenSSL\n");
	signature_len = sizeof(signature);
	ret = test_rsa_pkey_sign(openssl_pkey, NULL, md, digest, digest_len, signature, &signature_len, padmod, salt_len);
    if (ret) {
		Log_Error("%s %d: rsa pkey sign fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
    }

	print_rsa_key(openssl_pkey);

	key_buffer = pkey_public_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from rsa pkey key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }
	printf("len %d rsa public key:\n", key_buffer_len);
	printf("%s\n", key_buffer);
	usleep(30000);

	//导入公钥
	pub_keyid = crypto_import_key(TEE_TYPE_RSA_PUBLIC_KEY, (uint8_t *)key_buffer, keybitlen, key_buffer_len);
	if (pub_keyid < 0 || pub_keyid > 0xffff) {
		Log_Error("%s %d: import rsa pem key fail\n", __func__, __LINE__);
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
		Log_Error("%s %d: engine load public key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	Log_Debug("Verify with hsm engine\n");
	ret = test_rsa_pkey_verify(engine_pkey, e, md, digest, digest_len, signature, signature_len, padmod, salt_len);
    if (!ret) {
        Log_Debug("%s %d: test_rsa_pkey_verify() passed.\n", __func__, __LINE__);
    } else {
        Log_Error("%s %d: test_rsa_pkey_verify() failed.\n", __func__, __LINE__);
		goto err;
    }

	EVP_PKEY_free(engine_pkey);
	engine_pkey = NULL;

	free(key_buffer);
	key_buffer = NULL;

err:
	/* 注销密钥 */
	if (pub_keyid >= 0)
		crypto_invalidate_key(pub_keyid);

//	free outside
//	if (openssl_pkey != NULL) {
//		EVP_PKEY_free(openssl_pkey);
//	}
	
	if (engine_pkey != NULL) {
		EVP_PKEY_free(engine_pkey);
	}

	if (key_buffer != NULL) {
		free(key_buffer);
		key_buffer = NULL;
	}
	return ret;
}

