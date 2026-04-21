#include "openssl_provider_sample.h"

int digest_message(const char *algorithm_name, const unsigned char *message, size_t message_len,
        unsigned char *digest, unsigned int *digest_len)
{
	EVP_MD_CTX *mdctx = NULL;
    const EVP_MD *dgst = NULL;
	int ret;

    /* 获取算法并创建上下文 */
    dgst = EVP_MD_fetch(g_libctx, algorithm_name, provider_name);
    if (dgst == NULL) {
        printf("Failed to fetch hsmtest dgst, error: %s\n", ERR_error_string(ERR_get_error(), NULL));
        ret = -1;
        goto err;
    }

	if ((mdctx = EVP_MD_CTX_new()) == NULL) {
        ret = -2;
        goto err;
	}

	if (1 != EVP_DigestInit_ex2(mdctx, dgst, NULL)) {
		ret = -3;
		goto err;
	}

	if (1 != EVP_DigestUpdate(mdctx, message, message_len)) {
		ret = -4;
		goto err;
	}

	if (1 != EVP_DigestFinal_ex(mdctx, digest, digest_len)) {
		ret = -5;
		goto err;
	}

	ret = 0;

err:
	ERR_print_errors_fp(stderr);
    if (NULL != mdctx) {
	    EVP_MD_CTX_free(mdctx);
    }
    EVP_MD_free((EVP_MD *)dgst);

	return ret;
}



