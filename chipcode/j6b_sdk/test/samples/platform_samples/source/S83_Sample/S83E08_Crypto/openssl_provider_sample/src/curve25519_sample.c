#include "openssl_provider_sample.h"

static const char *p = "provider=libhsm_provider";

static int test_eddsa_provider_load(OSSL_LIB_CTX *libctx, const OSSL_PARAM *params,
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

static void test_eddsa_provider_free(EVP_PKEY **pkey, EVP_PKEY_CTX **pctx)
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

int ed25519_sign(key_serial_t keyid, int ph_flag,
                 const unsigned char *context, size_t context_len,
                 const unsigned char *message, size_t message_len,
                 unsigned char *signature, size_t *signature_len,
                 const char *algorithm_name)
{
	int ret = 0;
	EVP_MD_CTX *md_ctx = NULL;
	OSSL_PARAM params[5] = {
        OSSL_PARAM_END, OSSL_PARAM_END
    };
    EVP_PKEY_CTX *pctx = NULL;
    EVP_PKEY 	*pkey = NULL;
    size_t phflag = ph_flag;

    /* 构造 OSSL_PARAM 参数数组，传递密钥 */
    params[0] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_PRIV_KEY,
                                            (void *)&keyid, sizeof(keyid));
    params[1] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_GROUP_NAME,
                                            (void *)algorithm_name, strlen(algorithm_name));
    params[2] = OSSL_PARAM_construct_octet_string(OSSL_HSM_EDDSA_CONTEXT,
                                            (void *)context, context_len);
    params[3] = OSSL_PARAM_construct_size_t(OSSL_HSM_EDDSA_PHFLAG,
                                                &phflag);

    ret = test_eddsa_provider_load(g_libctx, params, &pctx, &pkey, algorithm_name);
	if (ret <= 0) {
		printf("%s %d: provider load failed fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	md_ctx = EVP_MD_CTX_new();
	if (!md_ctx) {
		EVP_PKEY_free(pkey);
		ret = -2;
        goto err;
	}

	if (EVP_DigestSignInit_ex(md_ctx, NULL, algorithm_name, g_libctx, p, pkey, NULL) != 1) {
		ret = -3;
		goto err;
	}

	if (EVP_DigestSign(md_ctx, signature, signature_len, message, message_len) != 1) {
		ret = -4;
		goto err;
	}

	ret = 0;

err:
    ERR_print_errors_fp(stderr);
    if (NULL != md_ctx) {
	    EVP_MD_CTX_free(md_ctx);
    }
    test_eddsa_provider_free(&pkey, &pctx);

	return ret;
}

int ed25519_verify(key_serial_t keyid, int ph_flag,
                   const unsigned char *context, size_t context_len,
                   const unsigned char *message, size_t message_len,
                   unsigned char *signature, size_t signature_len,
                   const char *algorithm_name)
{
	int ret = 0;
	EVP_MD_CTX *md_ctx = NULL;
	OSSL_PARAM params[5] = {
        OSSL_PARAM_END, OSSL_PARAM_END
    };
    EVP_PKEY_CTX *pctx = NULL;
    EVP_PKEY 	*pkey = NULL;
    size_t phflag = ph_flag;

    /* 构造 OSSL_PARAM 参数数组，传递密钥 */
    params[0] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_PRIV_KEY,
                                            (void *)&keyid, sizeof(keyid));
    params[1] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_GROUP_NAME,
                                            (void *)algorithm_name, strlen(algorithm_name));
    params[2] = OSSL_PARAM_construct_octet_string(OSSL_HSM_EDDSA_CONTEXT,
                                            (void *)context, context_len);
    params[3] = OSSL_PARAM_construct_size_t(OSSL_HSM_EDDSA_PHFLAG,
                                                &phflag);

    ret = test_eddsa_provider_load(g_libctx, params, &pctx, &pkey, algorithm_name);
	if (ret <= 0) {
		printf("%s %d: provider load failed fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	md_ctx = EVP_MD_CTX_new();
	if (!md_ctx) {
		EVP_PKEY_free(pkey);
        ret = -2;
		goto err;
	}

    if (EVP_DigestVerifyInit_ex(md_ctx, NULL, algorithm_name, g_libctx,  p, pkey, NULL) != 1) {
		ret = -3;
		goto err;
	}

	if (EVP_DigestVerify(md_ctx, signature, signature_len, message, message_len) != 1) {
		ret = -4;
		goto err;
	}

	ret = 0;

err:
    ERR_print_errors_fp(stderr);
    if (NULL != md_ctx) {
	    EVP_MD_CTX_free(md_ctx);
    }
    test_eddsa_provider_free(&pkey, &pctx);

	return ret;
}

int ed25519_sign_test(key_serial_t keyid)
{
	int ret;
	unsigned char message[64];
	size_t message_len;
	unsigned char signature[200];
	size_t signature_len;

	message_len = sizeof(message);
	RAND_bytes(message, message_len);
	signature_len = sizeof(signature);

	ret = ed25519_sign(keyid, 0, NULL, 0, message, message_len, signature, &signature_len, HSM_PROVIDER_EDDSA_ED25519);
	if (ret != 0) {
		printf("ed25519 sign failed\n");
		return ret;
	}

	ret = ed25519_verify(keyid, 0, NULL, 0, message, message_len, signature, signature_len, HSM_PROVIDER_EDDSA_ED25519);
	if (ret != 0) {
		printf("ed25519 verify failed\n");
		return ret;
	}

	return 0;
}

static int test_ecx_provider_load(OSSL_LIB_CTX *libctx, EVP_PKEY_CTX **pctx_p,
                                EVP_PKEY **pkey0_p, EVP_PKEY **pkey1_p, const char *algorithm_name)
{
    EVP_PKEY_CTX *pctx = NULL;
    EVP_PKEY 	*pkey0 = NULL;
    EVP_PKEY 	*pkey1 = NULL;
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

    ret = EVP_PKEY_generate(pctx, &pkey0);
    if (ret <=0 ) {
        printf("%s %d\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

    ret = EVP_PKEY_generate(pctx, &pkey1);
    if (ret <=0 ) {
        printf("%s %d\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

    *pctx_p = pctx;
    *pkey0_p = pkey0;
    *pkey1_p = pkey1;
    ret = 1;

    return ret;
err:
    ERR_print_errors_fp(stderr);
    if (NULL != pkey0) {
	    EVP_PKEY_free(pkey0);
    }
    if (NULL != pkey1) {
	    EVP_PKEY_free(pkey1);
    }
    if (NULL != pctx) {
        EVP_PKEY_CTX_free(pctx);
    }
    return ret;
}

static void test_ecx_provider_free(EVP_PKEY **pkey0,
                                  EVP_PKEY **pkey1, EVP_PKEY_CTX **pctx)
{
    if (NULL != *pkey0) {
	    EVP_PKEY_free(*pkey0);
        *pkey0 = NULL;
    }
    if (NULL != *pkey1) {
	    EVP_PKEY_free(*pkey1);
        *pkey1 = NULL;
    }
    if (NULL != *pctx) {
        EVP_PKEY_CTX_free(*pctx);
        *pctx = NULL;
    }
}

int x25519_test(key_serial_t local_keyid, key_serial_t peer_keyid, key_serial_t *derived_keyid, const char *algorithm_name)
{
	int ret = 0;
	EVP_PKEY *local_pkey = NULL;
	EVP_PKEY *peer_pkey = NULL;
	EVP_PKEY_CTX *pkey_ctx = NULL;
	size_t derive_keylen = 32;
	unsigned char derive_key[32] = { 0 };
    EVP_PKEY_CTX *pctx = NULL;
    OSSL_PARAM params[5] = {
        OSSL_PARAM_END, OSSL_PARAM_END
    };

    params[0] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_PRIV_KEY,
                                            (void *)&local_keyid, sizeof(local_keyid));
    params[1] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_GROUP_NAME,
                                            (void *)algorithm_name, strlen(algorithm_name));
    params[2] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_PUB_KEY,
                                            (void *)&peer_keyid, sizeof(peer_keyid));
    ret = test_ecx_provider_load(g_libctx, &pctx, &local_pkey, &peer_pkey, algorithm_name);
    if (ret <= 0) {
        printf("%s %d: provider load failed fail\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

	pkey_ctx = EVP_PKEY_CTX_new(local_pkey, NULL);
	if (!pkey_ctx) {
		ret = -2;
		goto err;
	}

	if (EVP_PKEY_derive_init_ex(pkey_ctx, params) != 1) {
		ret = -3;
		goto err;
	}

	derive_keylen = 32;
	if (EVP_PKEY_derive(pkey_ctx, derive_key, &derive_keylen) != 1) {
		ret = -4;
		goto err;
	}

	if (derive_keylen != sizeof(key_serial_t)) {
		ret = -5;
		goto err;
	}

	*derived_keyid = *(key_serial_t *)derive_key;
	ret = 0;

err:
    ERR_print_errors_fp(stderr);
    if (NULL != pkey_ctx) {
	    EVP_PKEY_CTX_free(pkey_ctx);
    }
    test_ecx_provider_free(&local_pkey, &peer_pkey, &pctx);

	return ret;
}
