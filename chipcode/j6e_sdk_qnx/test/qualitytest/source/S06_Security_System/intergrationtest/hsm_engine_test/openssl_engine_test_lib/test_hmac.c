
#include "openssl_engine_test_lib.h"

int test_hmac_steps(const EVP_MD *md, ENGINE *e, uint8_t *key, uint32_t keylen,
						 unsigned char *msg, size_t len, unsigned char *prev, unsigned int *prevLen)
{
    int ret = -1;
    EVP_MD_CTX *ctx;
	EVP_PKEY   *pkey = NULL;
    unsigned char mac[64] = {0};
    size_t mac_len = sizeof(mac);
	size_t update_len;

    ctx = EVP_MD_CTX_new();
	if (ctx == NULL) {
		Log_Error("%s %d: new md ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	pkey = EVP_PKEY_new_mac_key(EVP_PKEY_HMAC, e, key, keylen);
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: new hmac pkey ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_DigestSignInit(ctx, NULL, md, e, pkey);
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
			Log_Error("%s %d: hmac update the second fail 0x%x\n", __func__, __LINE__, ret);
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

	//Log_Debug("EVP_DigestSignFinal enter\n");

    ret = EVP_DigestSignFinal(ctx, mac, &mac_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: digest final fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    //PRINT_BUFFER("HMAC", mac, mac_len);

    if (*prevLen == 0) {
		/* store the result */
        memcpy(prev, mac, mac_len);
        *prevLen = mac_len;
		ret = 0;
    }
    else {
		/* compare the result */
        if (memcmp(mac, prev, *prevLen) != 0) {
			Log_Error("%s %d:digest result mismatch\n", __func__, __LINE__);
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
    return ret;
}

int test_hmac_oneshot(const EVP_MD *md, ENGINE *e, uint8_t *key, uint32_t keylen,
						 unsigned char *msg, size_t len, unsigned char *prev, unsigned int *prevLen)
{
    int ret;
    EVP_MD_CTX *ctx;
	EVP_PKEY   *pkey = NULL;
    unsigned char mac[64] = {0};
    size_t mac_len = sizeof(mac);

    ctx = EVP_MD_CTX_new();
	if (ctx == NULL) {
		Log_Error("%s %d: new md ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	pkey = EVP_PKEY_new_mac_key(EVP_PKEY_HMAC, e, key, keylen);
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: new hmac pkey ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	ret = EVP_DigestSignInit(ctx, NULL, md, e, pkey);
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

    //PRINT_BUFFER("HMAC", mac, mac_len);

    if (*prevLen == 0) {
		/* store the result */
        memcpy(prev, mac, mac_len);
        *prevLen = mac_len;
		ret = 0;
    }
    else {
		/* compare the result */
        if (memcmp(mac, prev, *prevLen) != 0) {
			Log_Error("%s %d:hmac result mismatch\n", __func__, __LINE__);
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
	return ret;
}

/******************************************************************************/
int test_hmac(const EVP_MD *md, ENGINE *e, uint32_t len, uint8_t *key, uint32_t keylen)
{
    int ret = 0;
    unsigned char digest[64];
    unsigned int dLen;
	uint8_t *msg = NULL;
	key_serial_t keyid = -1;
	uint32_t	keytype;

	printf("********************************************************************************\n");
	printf("%s-hmac test: src len %d key len %d\n", EVP_MD_name(md), len, keylen);
	printf("********************************************************************************\n");

	if (len > 0) {
	    msg = (uint8_t *)malloc(len);
		if (msg == NULL) {
			Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, len);
			return -1;
		}

	    RAND_bytes(msg, len);
	}

	if (md == EVP_sha224()) {
		keytype = 0xA0000003;
	} else if (md == EVP_sha256()) {
		keytype = 0xA0000004;
	} else if (md == EVP_sha384()) {
		keytype = 0xA0000005;
	} else if (md == EVP_sha512()) {
		keytype = 0xA0000006;
	} else if (md == EVP_sm3()) {
		keytype = 0xA0000007;
	} else if (md == EVP_sha3_224()) {
		keytype = 0xA0000008;
	} else if (md == EVP_sha3_256()) {
		keytype = 0xA0000009;
	} else if (md == EVP_sha3_384()) {
		keytype = 0xA000000A;
	} else if (md == EVP_sha3_512()) {
		keytype = 0xA000000B;
	} else {
		Log_Error("%s %d: Unknown md\n", __func__, __LINE__);
		return -1;
	}

    dLen = 0;

#ifdef COMPARE_WITH_OPENSSL_TEST
	printf("hmac with openssl\n");
    ret = test_hmac_steps(md, NULL, key, keylen, msg, len, digest, &dLen);
    if (ret != 0) {
		Log_Error("%s %d: steps hmac with openssl fail\n", __func__, __LINE__);
		goto err;
    }

	keyid = crypto_import_key(keytype, key, (keylen * 8), keylen);
	if (keyid < 0) {
		Log_Error("%s %d: import key type %d len %d fail\n", __func__, __LINE__, keytype, keylen);
		goto err;
    }

#ifndef QEMU_ENV
#else
	dLen = 0;
	//keyid = 3210;
#endif

#else
	dLen = 0;

	keyid = crypto_generate_key(keytype, keylen * 8);
	//keyid = 14;
	if (keyid < 0) {
		Log_Error("%s %d: generate key type 0x%x len %d fail\n", __func__, __LINE__, keytype, keylen);
		goto err;
    }

#endif

	printf("hmac with hsm engine key %ld\n", keyid);

	if(len < SZ_1M) {
		ret = test_hmac_steps(md, e, (uint8_t *)&keyid, sizeof(keyid), msg, len, digest, &dLen);
	    if (ret != 0) {
			Log_Error("%s %d: steps hmac with hsm engine fail\n", __func__, __LINE__);
			goto err;
	    }
	}

	ret = test_hmac_oneshot(md, e, (uint8_t *)&keyid, sizeof(keyid), msg, len, digest, &dLen);
    if (ret != 0) {
		Log_Error("%s %d: one shot hmac with hsm engine fail\n", __func__, __LINE__);
		goto err;
    }

	ret = 0;

err:
	
	/* 注销密钥 */
	if (keyid >= 0) {
		crypto_invalidate_key(keyid);
	}
	if (msg != NULL) {
		free(msg);
	}
	return ret;
}

int test_hmac_bykeyid(const EVP_MD *md, ENGINE *e, uint32_t len, key_serial_t keyid)
{
    int ret = 0;
    unsigned char digest[64];
    unsigned int dLen;
	uint8_t *msg = NULL;

	printf("********************************************************************************\n");
	printf("%s-hmac test: src len %d keyid %ld\n", EVP_MD_name(md), len, keyid);
	printf("********************************************************************************\n");

	if (len > 0) {
	    msg = (uint8_t *)malloc(len);
		if (msg == NULL) {
			Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, len);
			return -1;
		}

	    RAND_bytes(msg, len);
	}

    dLen = 0;

	printf("hmac with hsm engine key %ld\n", keyid);

	if(len < SZ_1M) {
		ret = test_hmac_steps(md, e, (uint8_t *)&keyid, sizeof(keyid), msg, len, digest, &dLen);
	    if (ret != 0) {
			Log_Error("%s %d: steps hmac with hsm engine fail\n", __func__, __LINE__);
			goto err;
	    }
	}

	ret = test_hmac_oneshot(md, e, (uint8_t *)&keyid, sizeof(keyid), msg, len, digest, &dLen);
    if (ret != 0) {
		Log_Error("%s %d: one shot hmac with hsm engine fail\n", __func__, __LINE__);
		goto err;
    }


	ret = 0;

err:
	
	if (msg != NULL) {
		free(msg);
	}
	return ret;
}

