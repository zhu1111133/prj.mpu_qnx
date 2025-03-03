
#include "openssl_engine_test_lib.h"

int test_cmac_steps(const EVP_CIPHER *c, ENGINE *e, uint8_t *key, uint32_t keylen,
						 unsigned char *msg, size_t len, unsigned char *prev, unsigned int *prevLen)
{
    int ret = -1;
    EVP_MD_CTX *ctx;
	EVP_PKEY   *pkey = NULL;	
    EVP_PKEY_CTX* pkey_ctx = NULL;
    unsigned char mac[16] = {0};
    size_t mac_len = sizeof(mac);
	size_t update_len;

    ctx = EVP_MD_CTX_new();
	if (ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: new md ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	pkey_ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_CMAC, e);
	if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: new cmac pkeyctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_PKEY_keygen_init(pkey_ctx);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: cmac pkey keygen init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_PKEY_CTX_ctrl(pkey_ctx, -1, EVP_PKEY_OP_KEYGEN, EVP_PKEY_CTRL_CIPHER, 0, (void*)c);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: cmac set cipher fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_PKEY_CTX_ctrl(pkey_ctx, -1, EVP_PKEY_OP_KEYGEN, EVP_PKEY_CTRL_SET_MAC_KEY, keylen, key);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: cmac set key fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_PKEY_keygen(pkey_ctx, &pkey);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: cmac pkey gen fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_DigestSignInit(ctx, NULL, NULL, e, pkey);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: hmac init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	if (len > 3) {
		update_len = get_random_number(1, len - 2);
	    ret = EVP_DigestSignUpdate(ctx, msg, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: hmac update first half fail 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}

		msg += update_len;
		len -= update_len;
		update_len = get_random_number(1, len);

	    ret = EVP_DigestSignUpdate(ctx, msg, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: hmac update the left fail 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}

		msg += update_len;
		len -= update_len;
		update_len = len;
		
		if (update_len > 0) {
			ret = EVP_DigestSignUpdate(ctx, msg, update_len);
			if (ret != 1) {
				ERR_print_errors_fp(stderr);
				Log_Error("%s %d: hmac update the left fail 0x%x\n", __func__, __LINE__, ret);
				ret = -1;
				goto err;
			}
		}
	}else {
		ret = EVP_DigestSignUpdate(ctx, msg, len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: hmac update the left fail 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}
	}

	ret = EVP_DigestSignFinal(ctx, mac, &mac_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: digest final fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    //PRINT_BUFFER("CMAC", mac, mac_len);

    if (*prevLen == 0) {
		/* store the result */
        memcpy(prev, mac, mac_len);
        *prevLen = mac_len;
		ret = 0;
    }
    else {
		/* compare the result */
        if (memcmp(mac, prev, *prevLen) != 0) {
			Log_Error("%s %d:cmac result mismatch\n", __func__, __LINE__);
			PRINT_BUFFER("expect", prev, *prevLen);
			PRINT_BUFFER("actual", mac, mac_len);
            ret = -1;
        }
        else {
			ret = 0;
        }
    }

err:
    EVP_MD_CTX_free(ctx);
    EVP_PKEY_free(pkey);
    EVP_PKEY_CTX_free(pkey_ctx);
    return ret;
}

int test_cmac_oneshot(const EVP_CIPHER *c, ENGINE *e, uint8_t *key, uint32_t keylen,
						 unsigned char *msg, size_t len, unsigned char *prev, unsigned int *prevLen)
{
    int ret;
    EVP_MD_CTX *ctx;
	EVP_PKEY   *pkey = NULL;
    EVP_PKEY_CTX* pkey_ctx = NULL;
    unsigned char mac[16] = {0};
    size_t mac_len = sizeof(mac);

    ctx = EVP_MD_CTX_new();
	if (ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: new md ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	pkey_ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_CMAC, e);
	if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: new cmac pkeyctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_PKEY_keygen_init(pkey_ctx);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: cmac pkey keygen init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_PKEY_CTX_ctrl(pkey_ctx, -1, EVP_PKEY_OP_KEYGEN, EVP_PKEY_CTRL_CIPHER, 0, (void*)c);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: cmac set cipher fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_PKEY_CTX_ctrl(pkey_ctx, -1, EVP_PKEY_OP_KEYGEN, EVP_PKEY_CTRL_SET_MAC_KEY, keylen, key);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: cmac set key fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_PKEY_keygen(pkey_ctx, &pkey);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: cmac pkey gen fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	ret = EVP_DigestSignInit(ctx, NULL, NULL, e, pkey);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: digest final fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	ret = EVP_DigestSign(ctx, mac, &mac_len, msg, len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: digest final fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

    //PRINT_BUFFER("CMAC", mac, mac_len);

    if (*prevLen == 0) {
		/* store the result */
        memcpy(prev, mac, mac_len);
        *prevLen = mac_len;
		ret = 0;
    }
    else {
		/* compare the result */
        if (memcmp(mac, prev, *prevLen) != 0) {
			Log_Error("%s %d:cmac result mismatch\n", __func__, __LINE__);
			PRINT_BUFFER("expect", prev, *prevLen);
			PRINT_BUFFER("actual", mac, mac_len);
            ret = -1;
        }
        else {
			ret = 0;
        }
    }

err:
    EVP_MD_CTX_free(ctx);
    EVP_PKEY_free(pkey);
    EVP_PKEY_CTX_free(pkey_ctx);
	return ret;
}

/******************************************************************************/
int test_cmac(const EVP_CIPHER *c, ENGINE *e, uint32_t len, uint8_t *key, uint32_t keylen)
{
    int ret = 0;
    unsigned char digest[64];
    unsigned int dLen;
	uint8_t *msg = NULL;
	key_serial_t keyid = -1;
	uint32_t	keytype;

	printf("********************************************************************************\n");
	printf("%s-cmac test: src len %d\n", EVP_CIPHER_name(c), len);
	printf("********************************************************************************\n");

	if (c == EVP_aes_128_cbc() || c == EVP_aes_192_cbc() || c == EVP_aes_256_cbc()) {
		keytype = TEE_TYPE_AES;
	} else if (c == EVP_sm4_cbc()) {
		keytype = TEE_TYPE_SM4;
	} else {
		Log_Error("%s %d: unsupport key type\n", __func__, __LINE__);
		return -2;
	}

	if (len) {
	    msg = (uint8_t *)malloc(len);
		if (msg == NULL) {
			Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, len);
			return -1;
		}

	    RAND_bytes(msg, len);
	}

//	if (len > 128) {
//		PRINT_BUFFER("message", msg, 128);
//	} else {
//		PRINT_BUFFER("message", msg, len);
//	}

    dLen = 0;
#ifdef COMPARE_WITH_OPENSSL_TEST
	//PRINT_BUFFER("key", key, keylen);

	printf("cmac with openssl\n");

    ret = test_cmac_steps(c, NULL, key, keylen, msg, len, digest, &dLen);
    if (ret != 0) {
		Log_Error("%s %d: steps cmac with openssl fail\n", __func__, __LINE__);
		goto err;
    }

	keyid = crypto_import_key(keytype, key, (keylen * 8), keylen);
	if (keyid < 0) {
		Log_Error("%s %d: import key type %d len %d fail\n", __func__, __LINE__, keytype, keylen);
		goto err;
    }

#ifdef QEMU_ENV
	dLen = 0;
#endif

#else
	dLen = 0;

	keyid = crypto_generate_key(keytype, keylen * 8);
	if (keyid < 0) {
		Log_Error("%s %d: generate key type %d len %d fail\n", __func__, __LINE__, keytype, keylen);
		goto err;
    }
#endif

	printf("cmac with hsm engine key %ld\n", keyid);

	if(len < SZ_1M) {
		ret = test_cmac_steps(c, e, (uint8_t *)&keyid, sizeof(keyid), msg, len, digest, &dLen);
	    if (ret != 0) {
			Log_Error("%s %d: steps cmac with hsm engine fail\n", __func__, __LINE__);
			goto err;
	    }
	}

	ret = test_cmac_oneshot(c, e, (uint8_t *)&keyid, sizeof(keyid), msg, len, digest, &dLen);
    if (ret != 0) {
		Log_Error("%s %d: one shot cmac with hsm engine fail\n", __func__, __LINE__);
		goto err;
    }

	/* 注销密钥 */
	crypto_invalidate_key(keyid);
	if (ret) {
		Log_Error("%s %d: crypto_invalidate_key fail\n", __func__, __LINE__);
		free(msg);
		return -2;
	}

	free(msg);
    return 0;

err:
	/* 注销密钥 */
	if (keyid >= 0)
		crypto_invalidate_key(keyid);

	free(msg);
	return -1;
}

int test_cmac_openssl(const EVP_CIPHER *c, ENGINE *e, uint32_t len, uint8_t *key, uint32_t keylen)
{
    int ret = 0;
    unsigned char digest[64];
    unsigned int dLen;
	uint8_t *msg;

	printf("********************************************************************************\n");
	printf("%s-cmac test: src len %d\n", EVP_CIPHER_name(c), len);
	printf("********************************************************************************\n");

    msg = (uint8_t *)malloc(len);
	if (msg == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, len);
		return -1;
	}

    RAND_bytes(msg, len);
	
	//PRINT_BUFFER("message", msg, len);
	//PRINT_BUFFER("key", key, keylen);

    dLen = 0;

	printf("cmac with openssl\n");

    ret = test_cmac_steps(c, NULL, key, keylen, msg, len, digest, &dLen);
    if (ret != 0) {
		Log_Error("%s %d: steps cmac with openssl fail\n", __func__, __LINE__);
		goto err;
    }


	free(msg);
    return 0;

err:

	free(msg);
	return -1;
}

int test_cmac_with_keyid(const EVP_CIPHER *c, ENGINE *e, uint32_t len, key_serial_t keyid)
{
    int ret = 0;
    unsigned char digest[64];
    unsigned int dLen;
	uint8_t *msg = NULL;

	printf("********************************************************************************\n");
	printf("%s-cmac test: src len %d keyid %ld\n", EVP_CIPHER_name(c), len, keyid);
	printf("********************************************************************************\n");

	if (len) {
	    msg = (uint8_t *)malloc(len);
		if (msg == NULL) {
			Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, len);
			return -1;
		}

	    RAND_bytes(msg, len);
	}

    dLen = 0;

	if(len < SZ_1M) {
		printf("step cmac with hsm engine\n");
		ret = test_cmac_steps(c, e, (uint8_t *)&keyid, sizeof(keyid), msg, len, digest, &dLen);
	    if (ret != 0) {
			Log_Error("%s %d: steps cmac with hsm engine fail\n", __func__, __LINE__);
			ret = -1;
			goto err;
	    }
	}

	printf("oneshot cmac with hsm engine\n");
	ret = test_cmac_oneshot(c, e, (uint8_t *)&keyid, sizeof(keyid), msg, len, digest, &dLen);
    if (ret != 0) {
		Log_Error("%s %d: one shot cmac with hsm engine fail\n", __func__, __LINE__);
		ret = -2;
		goto err;
    }

    ret = 0;

err:
	free(msg);
	return ret;
}

