#include "openssl_provider_sample.h"

static const char *p = "provider=libhsm_provider";

static int test_mac_provider_load(OSSL_LIB_CTX *libctx, const OSSL_PARAM *params,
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

static void test_mac_provider_free(EVP_PKEY **pkey, EVP_PKEY_CTX **pctx)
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

int hmac_message(key_serial_t keyid, const unsigned char *message, size_t message_len, unsigned char *mac, size_t *mac_len,
                 const char *algorithm_name)
{
	EVP_MD_CTX *mdctx = NULL;
	unsigned char *key;
	int keylen;
	int ret;
    OSSL_PARAM params[2] = {
        OSSL_PARAM_END, OSSL_PARAM_END
    };
    EVP_PKEY_CTX *pctx = NULL;
    EVP_PKEY 	*pkey = NULL;
	key = (unsigned char *)&keyid;
	keylen = sizeof(keyid);

    params[0] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_PRIV_KEY,
                                            (void *)key, keylen);

    ret = test_mac_provider_load(g_libctx, params, &pctx, &pkey, algorithm_name);
    if (ret <= 0) {
        printf("%s %d: provider load failed fail\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

	if ((mdctx = EVP_MD_CTX_new()) == NULL) {
        ret = -2;
        goto err;
	}

	if (1 != EVP_DigestSignInit_ex(mdctx, NULL, EVP_MD_name(EVP_sha256()), g_libctx, p, pkey, NULL)) {
		ret = -3;
		goto err;
	}

	if (1 != EVP_DigestSignUpdate(mdctx, message, message_len)) {
		ret = -4;
		goto err;
	}

	if (1 != EVP_DigestSignFinal(mdctx, mac, mac_len)) {
		ret = -5;
		goto err;
	}

	ret = 0;

err:
    ERR_print_errors_fp(stderr);
    if (NULL != mdctx) {
	    EVP_MD_CTX_free(mdctx);
    };
    test_mac_provider_free(&pkey, &pctx);

	return ret;
}

