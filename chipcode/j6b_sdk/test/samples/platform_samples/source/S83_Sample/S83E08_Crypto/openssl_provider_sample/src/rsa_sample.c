#include "openssl_provider_sample.h"

static int test_rsa_provider_load(OSSL_LIB_CTX *libctx, const OSSL_PARAM *params,
                    EVP_PKEY_CTX **pctx_p, EVP_PKEY **pkey_p, const char *algorithm_name)
{
    EVP_PKEY_CTX *pctx = NULL;
    EVP_PKEY 	*pkey = NULL;
    int ret;

    pctx = EVP_PKEY_CTX_new_from_name(libctx, algorithm_name, "provider=libhsm_provider");
    if (pctx == NULL) {
		printf("%s %d\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

    ret = EVP_PKEY_keygen_init(pctx);
    if (ret <=0 ) {
        printf("%s %d\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

    ret = EVP_PKEY_CTX_set_params(pctx, params);
    if (ret <=0 ) {
        printf("%s %d\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

    ret = EVP_PKEY_generate(pctx, &pkey);
    if (ret <=0 ) {
        printf("%s %d\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

    *pctx_p = pctx;
    *pkey_p = pkey;
    ret = 1;

    return ret;
err:
    ERR_print_errors_fp(stderr);
    if (NULL != pkey) {
	    EVP_PKEY_free(pkey);
    }
    if (NULL != pctx) {
        EVP_PKEY_CTX_free(pctx);
    }

    return ret;
}

static void test_rsa_provider_free(EVP_PKEY **pkey, EVP_PKEY_CTX **pctx)
{
    if (NULL != *pkey) {
	    EVP_PKEY_free(*pkey);
        *pkey = NULL;
    }
    if (NULL != *pctx) {
        EVP_PKEY_CTX_free(*pctx);
        *pctx = NULL;
    }
}

static int rsa_encrypt(const EVP_MD *md, key_serial_t keyid, const unsigned char *plain_text, size_t plain_text_len,
                       unsigned char *cipher_text, size_t *cipher_text_len, int pad_mode, const unsigned char *label, int label_len,
                       const char *algorithm_name)
{
	int ret = 0;
	EVP_PKEY_CTX *pkey_ctx = NULL;
	unsigned char *new_label = NULL;
    OSSL_PARAM params[5] = {
        OSSL_PARAM_END, OSSL_PARAM_END
    };
    EVP_PKEY 	*pkey = NULL;
    EVP_PKEY_CTX *pctx = NULL;

    if (label_len) {
        //coverity[resource_leak], ## violation reason: free in openssl api
        new_label = malloc(label_len);
        if (new_label == NULL) {
            printf("malloc new label len %d fail\n", label_len);
            ret = -6;
            goto err;
        }
        memcpy(new_label, label, label_len);
    }

    /* 构造 OSSL_PARAM 参数数组，传递密钥 */
    params[0] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_PRIV_KEY,
                                            (void *)&keyid, sizeof(keyid));
    params[1] = OSSL_PARAM_construct_int(OSSL_PKEY_PARAM_PAD_MODE,
                                            &pad_mode);
    params[2] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_RSA_DIGEST,
                                            (void *)EVP_MD_name(md), strlen(EVP_MD_name(md)));
    params[3] = OSSL_PARAM_construct_octet_string(OSSL_ASYM_CIPHER_PARAM_OAEP_LABEL,
                                            (void *)new_label, label_len);
    ret = test_rsa_provider_load(g_libctx, params, &pctx, &pkey, algorithm_name);
    if (ret <= 0) {
        printf("%s %d: provider load failed fail\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

	pkey_ctx = EVP_PKEY_CTX_new(pkey, NULL);
	if (!pkey_ctx) {
		EVP_PKEY_free(pkey);
		return -2;
	}

	if (EVP_PKEY_encrypt_init(pkey_ctx) != 1) {
		ret = -3;
		goto err;
	}

	if (EVP_PKEY_encrypt(pkey_ctx, cipher_text, cipher_text_len, plain_text, plain_text_len) != 1) {
		ret = -8;
		goto err;
	}

	ret = 0;

err:
    ERR_print_errors_fp(stderr);
    if (NULL != pkey_ctx) {
	    EVP_PKEY_CTX_free(pkey_ctx);
    }
    test_rsa_provider_free(&pkey, &pctx);
	if (NULL != new_label) {
			free(new_label);
			new_label = NULL;
	}

	return ret;
}

static int rsa_decrypt(const EVP_MD *md, key_serial_t keyid, const unsigned char *cipher_text, size_t cipher_text_len,
                       unsigned char *plain_text, size_t *plain_text_len, int pad_mode, const unsigned char *label, int label_len,
                       const char *algorithm_name)
{
	int ret = 0;
	EVP_PKEY_CTX *pkey_ctx = NULL;
	unsigned char *new_label = NULL;
    OSSL_PARAM params[5] = {
        OSSL_PARAM_END, OSSL_PARAM_END
    };
    EVP_PKEY 	*pkey = NULL;
    EVP_PKEY_CTX *pctx = NULL;

    if (label_len) {
        //coverity[resource_leak], ## violation reason: free in openssl api
        new_label = malloc(label_len);
        if (new_label == NULL) {
            printf("malloc new label len %d fail\n", label_len);
            ret = -6;
            goto err;
        }
        memcpy(new_label, label, label_len);
    }

    /* 构造 OSSL_PARAM 参数数组，传递密钥 */
    params[0] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_PRIV_KEY,
                                            (void *)&keyid, sizeof(keyid));
    params[1] = OSSL_PARAM_construct_int(OSSL_PKEY_PARAM_PAD_MODE,
                                            &pad_mode);
    params[2] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_RSA_DIGEST,
                                            (void *)EVP_MD_name(md), strlen(EVP_MD_name(md)));
    params[3] = OSSL_PARAM_construct_octet_string(OSSL_ASYM_CIPHER_PARAM_OAEP_LABEL,
                                            (void *)new_label, label_len);
    ret = test_rsa_provider_load(g_libctx, params, &pctx, &pkey, algorithm_name);
    if (ret <= 0) {
        printf("%s %d: provider load failed fail\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

	pkey_ctx = EVP_PKEY_CTX_new(pkey, NULL);
	if (!pkey_ctx) {
		EVP_PKEY_free(pkey);
		return -2;
	}

	if (EVP_PKEY_decrypt_init(pkey_ctx) != 1) {
		ret = -3;
		goto err;
	}

	if (EVP_PKEY_decrypt(pkey_ctx, plain_text, plain_text_len, cipher_text, cipher_text_len) != 1) {
		ret = -8;
		goto err;
	}

	ret = 0;

err:
    ERR_print_errors_fp(stderr);
    if (NULL != pkey_ctx) {
	    EVP_PKEY_CTX_free(pkey_ctx);
    }
    test_rsa_provider_free(&pkey, &pctx);
	if (NULL != new_label) {
			free(new_label);
			new_label = NULL;
	}

	return ret;
}

int rsa_enc_test(key_serial_t keyid)
{
	int ret;
	const EVP_MD *md = EVP_sha256();
	const unsigned char plaintext[] = "Testing RSA functions with EVP_PKEY_encrypt and EVP_PKEY_decrypt";
	size_t plain_text_len;
	unsigned char ciphertext[600];
	size_t ciphertext_len;
	unsigned char decryptedtext[512];
	size_t decryptedtext_len;
	const unsigned char label[] = "RSA OAEP label";
	int label_len;
	int pad_mode = RSA_PKCS1_OAEP_PADDING;

	plain_text_len = strlen((char *)plaintext);
	label_len = strlen((char *)label);
	ciphertext_len = sizeof(ciphertext);

	ret = rsa_encrypt(md, keyid, plaintext, plain_text_len, ciphertext, &ciphertext_len, pad_mode,
                      label, label_len, HSM_PROVIDER_RSA);
	if (ret != 0) {
		printf("rsa encrypt failed\n");
		return ret;
	}

	decryptedtext_len = sizeof(decryptedtext);

	ret = rsa_decrypt(md, keyid, ciphertext, ciphertext_len, decryptedtext, &decryptedtext_len, pad_mode,
                      label, label_len, HSM_PROVIDER_RSA);
	if (ret != 0) {
		printf("rsa decrypt failed\n");
		return ret;
	}

	decryptedtext[decryptedtext_len] = '\0';
	printf("Decrypted text is:\n");
	printf("%s\n", decryptedtext);

	return 0;
}

int rsa_pkey_sign(const EVP_MD *md, key_serial_t keyid, const unsigned char *digest, size_t digest_len,
                  unsigned char *signature, size_t *signature_len, int pad_mode, const char *algorithm_name)
{
	int ret = 0;
	EVP_PKEY_CTX *pkey_ctx = NULL;
    OSSL_PARAM params[5] = {
        OSSL_PARAM_END, OSSL_PARAM_END
    };
    EVP_PKEY_CTX *pctx = NULL;
    EVP_PKEY 	*pkey = NULL;
    int salt_len = RSA_PSS_SALTLEN_DIGEST;

    /* 构造 OSSL_PARAM 参数数组，传递密钥 */
    params[0] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_PRIV_KEY,
                                            (void *)&keyid, sizeof(keyid));
    params[1] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_RSA_DIGEST,
                                            (void *)EVP_MD_name(md), strlen(EVP_MD_name(md)));
    params[2] = OSSL_PARAM_construct_int(OSSL_PKEY_PARAM_PAD_MODE,
                                            &pad_mode);
    params[3] = OSSL_PARAM_construct_int(OSSL_PKEY_PARAM_RSA_PSS_SALTLEN,
                                            &salt_len);
    ret = test_rsa_provider_load(g_libctx, params, &pctx, &pkey, algorithm_name);
    if (ret <= 0) {
        printf("%s %d: provider load failed fail\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

	pkey_ctx = EVP_PKEY_CTX_new(pkey, NULL);
	if (pkey_ctx == NULL) {
		EVP_PKEY_free(pkey);
		return -2;
	}

	if (EVP_PKEY_sign_init(pkey_ctx) != 1) {
		ret = -3;
		goto err;
	}

	if (EVP_PKEY_sign(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
		ret = -6;
		goto err;
	}

	ret = 0;

err:
    ERR_print_errors_fp(stderr);
    if (NULL != pkey_ctx) {
	    EVP_PKEY_CTX_free(pkey_ctx);
    }
    test_rsa_provider_free(&pkey, &pctx);

	return ret;
}

int rsa_pkey_verify(const EVP_MD *md, key_serial_t keyid, const unsigned char *digest, size_t digest_len,
                    unsigned char *signature, size_t signature_len, int pad_mode, const char *algorithm_name)
{
	int ret = 0;
	EVP_PKEY_CTX *pkey_ctx = NULL;
    OSSL_PARAM params[5] = {
        OSSL_PARAM_END, OSSL_PARAM_END
    };
    EVP_PKEY_CTX *pctx = NULL;
    EVP_PKEY 	*pkey = NULL;
    int salt_len = RSA_PSS_SALTLEN_DIGEST;

    /* 构造 OSSL_PARAM 参数数组，传递密钥 */
    params[0] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_PRIV_KEY,
                                            (void *)&keyid, sizeof(keyid));
    params[1] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_RSA_DIGEST,
                                            (void *)EVP_MD_name(md), strlen(EVP_MD_name(md)));
    params[2] = OSSL_PARAM_construct_int(OSSL_PKEY_PARAM_PAD_MODE,
                                            &pad_mode);
    params[3] = OSSL_PARAM_construct_int(OSSL_PKEY_PARAM_RSA_PSS_SALTLEN,
                                            &salt_len);
    ret = test_rsa_provider_load(g_libctx, params, &pctx, &pkey, algorithm_name);
    if (ret <= 0) {
        printf("%s %d: provider load failed fail\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

	pkey_ctx = EVP_PKEY_CTX_new(pkey, NULL);
	if (pkey_ctx == NULL) {
		EVP_PKEY_free(pkey);
		return -2;
	}

	if (EVP_PKEY_verify_init(pkey_ctx) != 1) {
		ret = -3;
		goto err;
	}

	if (EVP_PKEY_verify(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
		ret = -6;
		goto err;
	}

	ret = 0;

err:
    ERR_print_errors_fp(stderr);
    if (NULL != pkey_ctx) {
	    EVP_PKEY_CTX_free(pkey_ctx);
    }
    test_rsa_provider_free(&pkey, &pctx);

	return ret;
}

int rsa_sign_test(key_serial_t keyid)
{
	int ret;
	const EVP_MD *md = EVP_sha256();
	unsigned char digest_msg[64];
	size_t digest_msg_len;
	unsigned char signature[600];
	size_t signature_len;
	int pad_mode = RSA_PKCS1_PADDING;

	digest_msg_len = EVP_MD_size(md);
	RAND_bytes(digest_msg, digest_msg_len);
	signature_len = sizeof(signature);

	ret = rsa_pkey_sign(md, keyid, digest_msg, digest_msg_len, signature, &signature_len, pad_mode, HSM_PROVIDER_RSA);
	if (ret != 0) {
		printf("rsa sign failed\n");
		return ret;
	}

	ret = rsa_pkey_verify(md, keyid, digest_msg, digest_msg_len, signature, signature_len, pad_mode, HSM_PROVIDER_RSA);
	if (ret != 0) {
		printf("rsa verify failed\n");
		return ret;
	}

	return 0;
}

