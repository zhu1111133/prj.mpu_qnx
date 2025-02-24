#include "openssl_engine_test_lib.h"

int test_rsa_encrypt(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md, const unsigned char *plain_text, size_t plain_text_len, 
						  unsigned char *cipher_text, size_t *cipher_text_len, int padMode, const unsigned char *label, int label_len) 
{
	int ret = 0;
	EVP_PKEY_CTX *pkey_ctx;

	if ((plain_text == NULL) || (plain_text_len < 1) || (cipher_text_len == NULL)) {
		Log_Error("%s %d: check NULL\n", __func__, __LINE__);
		return -1;
	}

	pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
	if (!pkey_ctx) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	ret = EVP_PKEY_encrypt_init(pkey_ctx);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa pkey encrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, padMode) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa encrypt set padding %d fail\n", __func__, __LINE__, padMode);
		ret = -1;
		goto err;
    }

    if (padMode == RSA_PKCS1_OAEP_PADDING) {
        if (EVP_PKEY_CTX_set_rsa_oaep_md(pkey_ctx, md) != 1) {
			ERR_print_errors_fp(stderr);
            Log_Error("%s %d: rsa oaep encrypt set md fail\n", __func__, __LINE__);
            ret = -1;
            goto err;
        }
		
		if (EVP_PKEY_CTX_set0_rsa_oaep_label(pkey_ctx, label, label_len) != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: rsa oaep encrypt set label fail\n", __func__, __LINE__);
			ret = -1;
			goto err;
		}
//		if (label) {
//			if (label_len > 128) {
//				PRINT_BUFFER("test_rsa_encrypt oaep label", label, 128);
//			} else {
//				PRINT_BUFFER("test_rsa_encrypt oaep label", label, label_len);
//			}
//		}
    }

	ret = EVP_PKEY_encrypt(pkey_ctx, cipher_text, cipher_text_len, plain_text, plain_text_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa pkey encrypt fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = 0;

err:
    EVP_PKEY_CTX_free(pkey_ctx);
    return ret;
}

int test_rsa_decrypt(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md, const unsigned char *cipher_text, size_t cipher_text_len,
				    	unsigned char *plain_text, size_t *plain_text_len, int padMode, const unsigned char *label, int label_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx;

    if ((cipher_text == NULL) || (cipher_text_len < 1) || (plain_text_len == NULL)) {
			Log_Error("%s %d: check NULL\n", __func__, __LINE__);
			return -1;
		}

    /*if (!EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2)) {
        goto end;
    }*/

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (!pkey_ctx) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
    }

	ret = EVP_PKEY_decrypt_init(pkey_ctx);
    if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey decrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

    if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, padMode) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: rsa decrypt set padding %d fail\n", __func__, __LINE__, padMode);
		ret = -1;
		goto err;
    }

    if (padMode == RSA_PKCS1_OAEP_PADDING) {
        if (EVP_PKEY_CTX_set_rsa_oaep_md(pkey_ctx, md) != 1) {
			ERR_print_errors_fp(stderr);
            Log_Error("%s %d: rsa oaep decrypt set md fail\n", __func__, __LINE__);
            ret = -1;
            goto err;
        }
		
		if (EVP_PKEY_CTX_set0_rsa_oaep_label(pkey_ctx, label, label_len) != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: rsa oaep decrypt set label fail\n", __func__, __LINE__);
			ret = -1;
			goto err;
		}
		
//		if (label) {
//			if (label_len > 128) {
//				PRINT_BUFFER("test_rsa_decrypt oaep label", label, 128);
//			} else {
//				PRINT_BUFFER("test_rsa_decrypt oaep label", label, label_len);
//			}
//		}
    }

	ret = EVP_PKEY_decrypt(pkey_ctx, plain_text, plain_text_len, cipher_text, cipher_text_len);
    if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey decrypt fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

    ret = 0;

err:
    EVP_PKEY_CTX_free(pkey_ctx);
    return ret;
}

#if 0
int test_rsa_decrypt_data_std(ENGINE *e)
{
    int ret = 0;
    size_t plain_text_len = sizeof(s_plain_text);
    unsigned char *plain_text = malloc(sizeof(plain_text_len));
	key_serial_t 	priv_keyid = -1;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};

	priv_keyid = crypto_import_key(TEE_TYPE_AES, s_prikey_buff, (sizeof(s_prikey_buff) * 8), sizeof(s_prikey_buff));
	if (priv_keyid < 0) {
		Log_Error("%s %d: import sm2 priv key len %d fail\n", __func__, __LINE__, pem_prikey_len);
		ret = -1;
		goto err;
    }

	sprintf(key_char,"%d",priv_keyid);
	Log_Debug("key id %ld, key char %d\n", priv_keyid, key_char);
	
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

	ret = test_sm2_decrypt(pkey, s_cipher_text, sizeof(s_cipher_text), plain_text, &plain_text_len);
    if (ret) {
		Log_Error("%s %d: sm2 decrypt fail\n", __func__, __LINE__, key_char);
		ret = -3;
		goto err;
    }

    if ((plain_text_len != sizeof(s_plain_text))
        || (memcmp(plain_text, s_plain_text, plain_text_len) != 0)) {
		Log_Error("%s %d: sm2 plain text check fail %d\n", __func__, __LINE__, plain_text_len, sizeof(s_plain_text));
		ret = -4;
		goto err;
    }
    ret = 0;
    
err:
	
	/* 注销密钥 */
	if (priv_keyid >= 0)
		ret = crypto_invalidate_key(priv_keyid);
    if (plain_text) {
        free(plain_text);
    }
	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
	}
    if (!ret) {
        printf("test_decrypt_data_in_standard passed.\n");
    } else {
        printf("test_decrypt_data_in_standard failed.\n");
    }
	return ret;
}
#endif

int test_rsa_encrypt_decrypt_openssl(ENGINE *e, EVP_PKEY *openssl_pkey, int keybitlen, const EVP_MD *md, 
						const unsigned char *plain_text, size_t plain_text_len, int padMode, const unsigned char *label, int label_len)
{
    int ret = 0;
    unsigned char dec_plain_text[512];
    unsigned char enc_text[512];
	unsigned char *new_label = NULL;
    size_t enc_text_len = 0;
	size_t dec_plain_text_len = 0;
	key_serial_t 	priv_keyid = -1;
	key_serial_t 	pub_keyid = -1;
	char 		key_char[16] = {0};
	char		*key_buffer = NULL;
	int		key_buffer_len;
    EVP_PKEY 	*engine_pkey = NULL;

	printf("********************************************************************************\n");
	printf("rsa-%d encrypt compare with openssl test: padMode %d md: %s plain len %ld label len %d\n", 
		keybitlen, padMode, md ? EVP_MD_name(md) : "no md", plain_text_len, label_len);
	printf("********************************************************************************\n");

	printf("Encrypt with OpenSSL\n");

	if (label_len) {
		//coverity[resource_leak], ## violation reason: free in openssl api
	    new_label = malloc(label_len);
		if (new_label == NULL) {
			Log_Error("%s %d: malloc new label len %d fail\n", __func__, __LINE__, label_len);
			return -1;
		}
		memcpy(new_label, label, label_len);
	}

	enc_text_len = sizeof(enc_text);
	ret = test_rsa_encrypt(openssl_pkey, NULL, md, plain_text, plain_text_len, enc_text, &enc_text_len, padMode, new_label, label_len);
    if (ret) {
		Log_Error("%s %d: rsa encrypt fail\n", __func__, __LINE__);
		ret = -2;
		goto err;
    }

	printf("Decrypt with Hsm engine\n");
	key_buffer = pkey_private_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem private key from rsa pkey key fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }

	//printf("rsa private key:\n");
	//printf("%s\n", key_buffer);

	//导入keymaster
	priv_keyid = crypto_import_key(TEE_TYPE_RSA_KEYPAIR, (uint8_t *)key_buffer, keybitlen, key_buffer_len);
	if (priv_keyid < 0) {
		Log_Error("%s %d: import rsa private pem key fail\n", __func__, __LINE__);
		ret = -4;
		goto err;
    }

	sprintf(key_char, "%ld" ,priv_keyid);
	Log_Debug("key id %ld, key char %s\n", priv_keyid, key_char);

	if (ENGINE_init(e)) {
		engine_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (engine_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -5;
		goto err;
	}

	if (label_len) {
		//coverity[resource_leak], ## violation reason: free in openssl api
		new_label = malloc(label_len);
		if (new_label == NULL) {
			Log_Error("%s %d: malloc new label len %d fail\n", __func__, __LINE__, label_len);
			ret = -6;
			goto err;
		}
		memcpy(new_label, label, label_len);
	}

	dec_plain_text_len = sizeof(dec_plain_text);

	ret = test_rsa_decrypt(engine_pkey, e, md, enc_text, enc_text_len, dec_plain_text, &dec_plain_text_len, padMode, new_label, label_len);
    if (ret) {
		Log_Error("%s %d: rsa decrypt fail\n", __func__, __LINE__);
		ret = -7;
		goto err;
    }

	EVP_PKEY_free(engine_pkey);
	engine_pkey = NULL;

	free(key_buffer);
	key_buffer = NULL;

    if ((plain_text_len != dec_plain_text_len) || (memcmp(plain_text, dec_plain_text, plain_text_len) != 0)) {
		Log_Error("%s %d: rsa plain text check fail %ld %ld\n", __func__, __LINE__, plain_text_len, dec_plain_text_len);
		ret = -8;
		goto err;
    }

	printf("Encrypt with Hsm engine\n");
	
	key_buffer = pkey_public_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem public key from rsa pkey key fail\n", __func__, __LINE__);
		ret = -9;
		goto err;
    }

	//printf("rsa public key:\n");
	//printf("%s\n", key_buffer);

	pub_keyid = crypto_import_key(TEE_TYPE_RSA_PUBLIC_KEY, (uint8_t *)key_buffer, keybitlen, key_buffer_len);
	if (pub_keyid < 0) {
		Log_Error("%s %d: import rsa public key len %d fail\n", __func__, __LINE__, key_buffer_len);
		ret = -10;
		goto err;
    }

	memset(key_char, 0, sizeof(key_char));
	sprintf(key_char, "%ld", pub_keyid);
	Log_Debug("key id %ld, key char %s\n", pub_keyid, key_char);

	if (ENGINE_init(e)) {
		engine_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (engine_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load public key %s fail\n", __func__, __LINE__, key_char);
		ret = -11;
		goto err;
	}

	if (label_len) {
		//coverity[resource_leak], ## violation reason: free in openssl api
		new_label = malloc(label_len);
		if (new_label == NULL) {
			Log_Error("%s %d: malloc new label len %d fail\n", __func__, __LINE__, label_len);
			ret = -12;
			goto err;
		}
		memcpy(new_label, label, label_len);
	}

	enc_text_len = sizeof(enc_text);
	ret = test_rsa_encrypt(engine_pkey, e, md, plain_text, plain_text_len, enc_text, &enc_text_len, padMode, new_label, label_len);
    if (ret) {
		Log_Error("%s %d: rsa encrypt fail\n", __func__, __LINE__);
		ret = -13;
		goto err;
    }

	printf("Decrypt with OpenSSL\n");

	if (label_len) {
		//coverity[resource_leak], ## violation reason: free in openssl api
	    new_label = malloc(label_len);
		if (new_label == NULL) {
			Log_Error("%s %d: malloc new label len %d fail\n", __func__, __LINE__, label_len);
			ret = -14;
			goto err;
		}
		memcpy(new_label, label, label_len);
	}

	dec_plain_text_len = sizeof(dec_plain_text);
	ret = test_rsa_decrypt(openssl_pkey, NULL, md, enc_text, enc_text_len, dec_plain_text, &dec_plain_text_len, padMode, new_label, label_len);
    if (ret) {
		Log_Error("%s %d: rsa decrypt fail\n", __func__, __LINE__);
		ret = -15;
		goto err;
    }

    if ((plain_text_len != dec_plain_text_len) || (memcmp(plain_text, dec_plain_text, plain_text_len) != 0)) {
		Log_Error("%s %d: rsa plain text check fail %ld, %ld\n", __func__, __LINE__, plain_text_len, dec_plain_text_len);
		ret = -16;
		goto err;
    }

    ret = 0;

err:
	
	/* 注销密钥 */
	if (pub_keyid >= 0)
		crypto_invalidate_key(pub_keyid);
	
	if (priv_keyid >= 0)
		crypto_invalidate_key(priv_keyid);

    if (key_buffer != NULL) {
        free(key_buffer);
		key_buffer = NULL;
    }
	
	if (engine_pkey != NULL) {
		EVP_PKEY_free(engine_pkey);
		engine_pkey = NULL;
	}

	return ret;
}

int test_rsa_encrypt_decrypt_gen(ENGINE *e, int key_bitlen, key_serial_t	keyid, const EVP_MD *md, 
						const unsigned char *plain_text, size_t plain_text_len, int padMode, const unsigned char *label, int label_len)
{
    int ret = 0;
    unsigned char *enc_text = NULL;
	unsigned char *dec_plain_text = NULL;
    size_t enc_text_len = 0;
	size_t dec_plain_text_len = 0;
    EVP_PKEY 	*pkey = NULL;
	unsigned char *new_label = NULL;
	char 		key_char[16] = {0};

	printf("********************************************************************************\n");
	printf("rsa-%d encrypt hsm test: keyid %ld padMode %d md: %s plain len %ld label len %d\n", 
		key_bitlen, keyid, padMode, md ? EVP_MD_name(md) : "no md", plain_text_len, label_len);
	printf("********************************************************************************\n");

	printf("Encrypt with Hsm engine\n");

	sprintf(key_char, "%ld", keyid);
	if (ENGINE_init(e)) {
		pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load public key %s fail\n", __func__, __LINE__, key_char);
		return -1;
	}

    /* get maximum size of the output buffer */
	ret = test_rsa_encrypt(pkey, e, md, plain_text, plain_text_len, NULL, &enc_text_len, padMode, NULL, 0);
    if (ret) {
		Log_Error("%s %d: get max cipher len fail\n", __func__, __LINE__);
		ret = -2;
		goto err;
    }

	EVP_PKEY_free(pkey);
	pkey = NULL;

	sprintf(key_char, "%ld", keyid);
	if (ENGINE_init(e)) {
		pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load public key %s fail\n", __func__, __LINE__, key_char);
		ret = -3;
		goto err;
	}

	if (label_len) {
		//coverity[resource_leak], ## violation reason: free in openssl api
	    new_label = malloc(label_len);
		if (new_label == NULL) {
			Log_Error("%s %d: malloc new label len %d fail\n", __func__, __LINE__, label_len);
			ret = -4;
			goto err;
		}
		memcpy(new_label, label, label_len);
	}

    enc_text = malloc(enc_text_len);
	if (enc_text == NULL) {
		Log_Error("%s %d: malloc len %ld fail\n", __func__, __LINE__, enc_text_len);
		ret = -5;
		goto err;
	}

	ret = test_rsa_encrypt(pkey, e, md, plain_text, plain_text_len, enc_text, &enc_text_len, padMode, new_label, label_len);
    if (ret) {
		Log_Error("%s %d: rsa encrypt fail\n", __func__, __LINE__);
		ret = -6;
		goto err;
    }

	EVP_PKEY_free(pkey);
	pkey = NULL;

	printf("Decrypt with Hsm engine\n");

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -7;
		goto err;
	}

	ret = test_rsa_decrypt(pkey, e, md, enc_text, enc_text_len, NULL, &dec_plain_text_len, padMode, NULL, 0);
    if (ret) {
		Log_Error("%s %d: get max replain len fail\n", __func__, __LINE__);
		ret = -8;
		goto err;
    }

	EVP_PKEY_free(pkey);
	pkey = NULL;

	if (label_len) {
		//coverity[resource_leak], ## violation reason: free in openssl api
	    new_label = malloc(label_len);
		if (new_label == NULL) {
			Log_Error("%s %d: malloc new label len %d fail\n", __func__, __LINE__, label_len);
			ret = -9;
			goto err;
		}
		memcpy(new_label, label, label_len);
	}

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -10;
		goto err;
	}

    dec_plain_text = malloc(dec_plain_text_len);
	if (dec_plain_text == NULL) {
		Log_Error("%s %d: malloc len %ld fail\n", __func__, __LINE__, dec_plain_text_len);
		ret = -11;
		goto err;
	}

	ret = test_rsa_decrypt(pkey, e, md, enc_text, enc_text_len, dec_plain_text, &dec_plain_text_len, padMode, new_label, label_len);
    if (ret) {
		Log_Error("%s %d: rsa decrypt fail\n", __func__, __LINE__);
		ret = -12;
		goto err;
    }

    if ((plain_text_len != dec_plain_text_len) || (memcmp(plain_text, dec_plain_text, plain_text_len) != 0)) {
		Log_Error("%s %d: rsa plain text check fail %ld %ld\n", __func__, __LINE__, plain_text_len, dec_plain_text_len);
		ret = -13;
		goto err;
    }

    ret = 0;

err:

	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
		pkey = NULL;
	}

    if (enc_text != NULL) {
        free(enc_text);
		enc_text = NULL;
    }
    if (dec_plain_text != NULL) {
        free(dec_plain_text);
		dec_plain_text = NULL;
    }

	return ret;
}


