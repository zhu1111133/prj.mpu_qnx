#include "openssl_provider_sample.h"

int ccm_encrypt(unsigned char *plaintext, int plaintext_len,
                unsigned char *aad, int aad_len,
                unsigned char *key, int key_len,
                unsigned char *iv, int iv_len,
                unsigned char *ciphertext,
                unsigned char *tag, int tag_len,
                const char *algorithm_name)
{
	EVP_CIPHER_CTX *ctx = NULL;
	int len;
	int ciphertext_len = -1;
    EVP_CIPHER *cipher = NULL;

	if (!(ctx = EVP_CIPHER_CTX_new())) {
        ciphertext_len = -1;
		goto err;
	}

    /* 获取算法并创建上下文 */
    cipher = EVP_CIPHER_fetch(g_libctx, algorithm_name, provider_name);
    if (cipher == NULL) {
        printf("Failed to fetch hsmtest cipher, error: %s\n", ERR_error_string(ERR_get_error(), NULL));
        ciphertext_len = -2;
        goto err;
    }

    if (1 != EVP_EncryptInit_ex2(ctx, cipher, NULL, NULL, NULL)) {
        ERR_print_errors_fp(stderr);
        printf("%s %d: ccm encrypt init fail\n", __func__, __LINE__);
        ciphertext_len = -3;
        goto err;
    }

    if (1 != EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_CCM_SET_IVLEN, iv_len, NULL)) {
        ERR_print_errors_fp(stderr);
        printf("%s %d: ccm set ivlen fail\n", __func__, __LINE__);
        ciphertext_len = -4;
        goto err;
    }

    if (1 != EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_CCM_SET_TAG, tag_len, tag)) {
        ERR_print_errors_fp(stderr);
        printf("%s %d: ccm set taglen fail\n", __func__, __LINE__);
        ciphertext_len = -5;
        goto err;
    }

    if (1 != EVP_EncryptInit_ex2(ctx, NULL, key, iv, NULL)) {
        ERR_print_errors_fp(stderr);
        printf("%s %d: ccm init fail\n", __func__, __LINE__);
        ciphertext_len = -6;
        goto err;
    }

	/* Provide the total plaintext length */
	if (1 != EVP_EncryptUpdate(ctx, NULL, &len, NULL, plaintext_len)) {
        ciphertext_len = -7;
		goto err;
	}

	/* Provide any AAD data */
	if (1 != EVP_EncryptUpdate(ctx, NULL, &len, aad, aad_len)) {
        ciphertext_len = -8;
		goto err;
	}

	if (1 != EVP_EncryptUpdate(ctx, ciphertext, &len, plaintext, plaintext_len)) {
        ciphertext_len = -9;
		goto err;
	}

	ciphertext_len = len;

	if (1 != EVP_EncryptFinal_ex(ctx, ciphertext + len, &len)) {
        ciphertext_len = -10;
		goto err;
	}

	ciphertext_len += len;

	/* Get the tag */
	if (1 != EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_CCM_GET_TAG, tag_len, tag)) {
        ciphertext_len = -11;
		goto err;
	}

err:
	ERR_print_errors_fp(stderr);
    if (NULL !=  ctx) {
	    EVP_CIPHER_CTX_free(ctx);
    }
    if (NULL != cipher) {
        EVP_CIPHER_free(cipher);
    }

	return ciphertext_len;
}

int ccm_decrypt(unsigned char *ciphertext, int ciphertext_len,
                unsigned char *aad, int aad_len,
                unsigned char *key, int key_len,
                unsigned char *iv, int iv_len,
                unsigned char *plaintext,
                unsigned char *tag, int tag_len,
                const char *algorithm_name)
{
	EVP_CIPHER_CTX *ctx = NULL;
	int len;
	int plaintext_len = -1;
    EVP_CIPHER *cipher = NULL;

	if (!(ctx = EVP_CIPHER_CTX_new())) {
		goto err;
	}

    /* 获取算法并创建上下文 */
    cipher = EVP_CIPHER_fetch(g_libctx, algorithm_name, provider_name);
    if (cipher == NULL) {
        printf("Failed to fetch hsmtest cipher, error: %s\n", ERR_error_string(ERR_get_error(), NULL));
        plaintext_len = -1;
        goto err;
    }

	if (1 != EVP_DecryptInit_ex2(ctx, cipher, NULL, NULL, NULL)) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: ccm decrypt init fail\n", __func__, __LINE__);
        plaintext_len = -2;
		goto err;
	}

    if (1 != EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_CCM_SET_IVLEN, iv_len, NULL)) {
        ERR_print_errors_fp(stderr);
        printf("%s %d: ccm encrypt set ivlen fail\n", __func__, __LINE__);
        plaintext_len = -3;
        goto err;
    }

    if (1 != EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_CCM_SET_TAG, tag_len, tag)) {
        ERR_print_errors_fp(stderr);
        printf("%s %d: ccm set taglen fail\n", __func__, __LINE__);
        plaintext_len = -4;
        goto err;
    }

    if (1 != EVP_DecryptInit_ex2(ctx, NULL, key, iv, NULL)) {
        ERR_print_errors_fp(stderr);
        printf("%s %d: ccm init fail\n", __func__, __LINE__);
        plaintext_len = -5;
        goto err;
    }

	/* Provide the total plaintext length */
	if (1 != EVP_DecryptUpdate(ctx, NULL, &len, NULL, ciphertext_len)) {
        plaintext_len = -6;
		goto err;
	}

	/* Provide any AAD data */
	if (1 != EVP_DecryptUpdate(ctx, NULL, &len, aad, aad_len)) {
        plaintext_len = -7;
		goto err;
	}

	if (1 != EVP_DecryptUpdate(ctx, plaintext, &len, ciphertext, ciphertext_len)) {
        plaintext_len = -8;
		goto err;
	}

	plaintext_len = len;

	if (1 != EVP_DecryptFinal_ex(ctx, plaintext + len, &len)) {
        plaintext_len = -9;
		goto err;
	}

	plaintext_len += len;

err:
	ERR_print_errors_fp(stderr);
    if (NULL !=  ctx) {
	    EVP_CIPHER_CTX_free(ctx);
    }
    if (NULL != cipher) {
        EVP_CIPHER_free(cipher);
    }
	return plaintext_len;
}

