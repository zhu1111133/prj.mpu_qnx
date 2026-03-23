#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#include <openssl/pem.h>
#include <openssl/evp.h>
#include <openssl/ec.h>
#include <openssl/conf.h>
#include <openssl/err.h>
#include <openssl/rand.h>
#include <openssl/ssl.h>
#include <openssl/bn.h>
#include <openssl/asn1.h>
#include <openssl/asn1t.h>
#include <openssl/evp.h>
#include <openssl/provider.h>
#include <openssl/core_dispatch.h>
#include <openssl/core_names.h>

#include <hb_st_key_manager.h>
#include <hsm_provider.h>

OSSL_LIB_CTX *g_libctx = NULL;
const char *provider_name = "provider=libhsm_provider";

int test_provider_load(OSSL_LIB_CTX **libctx_p)
{
    OSSL_LIB_CTX *libctx = NULL;
    int ret;

    libctx = OSSL_LIB_CTX_new();
    if (libctx == NULL) {
        printf("Failed to create OSSL_LIB_CTX");
        ret = -1;
        goto err;
    }

    if (!OSSL_LIB_CTX_load_config(libctx, "/etc/init.d/openssl.cnf")) {
        printf("Failed to load config");
        ret = -1;
        goto err;
    }

    *libctx_p = libctx;

    ret = 1;

    return ret;
err:

    if (NULL != libctx) {
        OSSL_LIB_CTX_free(libctx);
    }

    return ret;
}

void test_provider_free(OSSL_LIB_CTX **libctx)
{
    if (NULL != *libctx) {
        OSSL_LIB_CTX_free(*libctx);
        *libctx = NULL;
    }
}

int skcipher_encrypt(unsigned char *key, int key_len, unsigned char *plaintext,
		     int plaintext_len, unsigned char *iv, int iv_len,
		     unsigned char *ciphertext, const char *algorithm_name) {
	EVP_CIPHER_CTX *ctx = NULL;
	int len;
	int ciphertext_len = -1;
	EVP_CIPHER *cipher = NULL;
	OSSL_PARAM params[4] = {OSSL_PARAM_END, OSSL_PARAM_END};
	int pad = 1;

	cipher = EVP_CIPHER_fetch(g_libctx, algorithm_name, provider_name);
	if (cipher == NULL) {
		printf("Failed to fetch hsmtest cipher, error: %s\n",
		       ERR_error_string(ERR_get_error(), NULL));
		ciphertext_len = -1;
		goto err;
	}

	if (!(ctx = EVP_CIPHER_CTX_new())) {
		ciphertext_len = -2;
		goto err;
	}

	if (1 != EVP_EncryptInit_ex2(ctx, cipher, key, iv, params)) {
		ciphertext_len = -3;
		goto err;
	}

	if (1 != EVP_CIPHER_CTX_set_params(ctx, params)) {
		printf("%s %d: skcipher set params fail\n", __func__, __LINE__);
		ciphertext_len = -4;
		goto err;
	}

	if (1 != EVP_CIPHER_CTX_set_padding(ctx, pad)) {
		printf("%s %d: skcipher set pad fail\n", __func__, __LINE__);
		ciphertext_len = -5;
		goto err;
	}

	if (1 != EVP_EncryptUpdate(ctx, ciphertext, &len, plaintext,
				   plaintext_len)) {
		ciphertext_len = -6;
		goto err;
	}

	ciphertext_len = len;

	if (1 != EVP_EncryptFinal_ex(ctx, ciphertext + len, &len)) {
		ciphertext_len = -7;
		goto err;
	}

	ciphertext_len += len;

err:
	ERR_print_errors_fp(stderr);
	if (NULL != ctx) {
		EVP_CIPHER_CTX_free(ctx);
	}
	if (NULL != cipher) {
		EVP_CIPHER_free(cipher);
	}

	return ciphertext_len;
}

int skcipher_decrypt(unsigned char *key, int key_len, unsigned char *ciphertext,
		     int ciphertext_len, unsigned char *iv, int iv_len,
		     unsigned char *plaintext, const char *algorithm_name) {
	EVP_CIPHER_CTX *ctx = NULL;
	int len;
	int plaintext_len = -1;
	EVP_CIPHER *cipher = NULL;
	OSSL_PARAM params[4] = {OSSL_PARAM_END, OSSL_PARAM_END};
	int pad = 1;

	cipher = EVP_CIPHER_fetch(g_libctx, algorithm_name, provider_name);
	if (cipher == NULL) {
		printf("Failed to fetch hsmtest cipher, error: %s\n",
		       ERR_error_string(ERR_get_error(), NULL));
		plaintext_len = -1;
		goto err;
	}

	if (!(ctx = EVP_CIPHER_CTX_new())) {
		plaintext_len = -2;
		goto err;
	}

	if (1 != EVP_DecryptInit_ex2(ctx, cipher, key, iv, params)) {
		plaintext_len = -3;
		goto err;
	}

	if (1 != EVP_CIPHER_CTX_set_params(ctx, params)) {
		printf("%s %d: skcipher set params fail\n", __func__, __LINE__);
		plaintext_len = -4;
		goto err;
	}

	if (1 != EVP_CIPHER_CTX_set_padding(ctx, pad)) {
		printf("%s %d: skcipher set pad fail\n", __func__, __LINE__);
		plaintext_len = -5;
		goto err;
	}

	if (1 != EVP_DecryptUpdate(ctx, plaintext, &len, ciphertext,
				   ciphertext_len)) {
		plaintext_len = -6;
		goto err;
	}

	plaintext_len = len;

	if (1 != EVP_DecryptFinal_ex(ctx, plaintext + len, &len)) {
		plaintext_len = -1;
		goto err;
	}

	plaintext_len += len;

err:
	ERR_print_errors_fp(stderr);
	if (NULL != ctx) {
		EVP_CIPHER_CTX_free(ctx);
	}
	if (NULL != cipher) {
		EVP_CIPHER_free(cipher);
	}

	return plaintext_len;
}