#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <assert.h>

#include "cert_sample.h"

#ifdef __QNX__
int rsa_sign_hsm_crypto(uint32_t algo, uint32_t mode,
								const unsigned char *src, size_t src_len,
								unsigned char *key, uint32_t keylen,
								unsigned char *out, size_t *out_len, int saltlen)
{
    TEEC_Result result;
	struct hb_crypto_st context;
	hb_akcipher_config config;
	struct hb_akcipher_params akcipher_param;

	memset(&config, 0, sizeof(config));

	config.algo = algo;
	config.mode = mode;
	config.key = key;
	config.keylen = keylen;

    result = hb_akcipher_init(&context, &config);
    if (result != TEEC_SUCCESS) {
        printf("Failed to initialize rsa sign context: 0x%x\n", result);
        return result;
    }

	memset(&akcipher_param, 0, sizeof(akcipher_param));

	akcipher_param.algo = algo;

	if (saltlen == RSA_PSS_SALTLEN_DIGEST) {
		akcipher_param.param_type.rsa_pss.saltlen = src_len;
	} else if (saltlen == RSA_PSS_SALTLEN_MAX_SIGN || saltlen == RSA_PSS_SALTLEN_MAX) {
		akcipher_param.param_type.rsa_pss.saltlen = -1;
	} else {
		akcipher_param.param_type.rsa_pss.saltlen = saltlen;
	}

	if (mode == EN_MODE_SIGN) {
    	result = hb_akcipher_sign(&context, &akcipher_param, src, src_len, out, out_len);
	} else {
		result = hb_akcipher_verify(&context, &akcipher_param, src, src_len, out, *out_len);
	}
    if (result != TEEC_SUCCESS) {
	if (mode == EN_MODE_SIGN) {
        printf("Failed to rsa sign: 0x%x\n", result);
    } else {
        printf("Failed to rsa verify: 0x%x\n", result);
    }
		hb_akcipher_destroy(&context);
        return result;
    }

	hb_akcipher_destroy(&context);

    return TEEC_SUCCESS;
}
#endif

int rsa_digest_sign(ENGINE *e, const EVP_MD *md, key_serial_t keyid, const unsigned char *message, size_t message_len, unsigned char *signature, size_t *signature_len, int pad_mode)
{
	int ret = 0;
	EVP_PKEY *pkey = NULL;
	EVP_PKEY_CTX *pkey_ctx = NULL;
	EVP_MD_CTX *md_ctx = NULL;
	char key_char[16] = {0};

	sprintf(key_char, "%ld", keyid);
	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (!pkey) {
		ERR_print_errors_fp(stderr);
		return -1;
	}

	md_ctx = EVP_MD_CTX_new();
	if (md_ctx == NULL) {
		EVP_PKEY_free(pkey);
		ERR_print_errors_fp(stderr);
		return -2;
	}

	if (EVP_DigestSignInit(md_ctx, &pkey_ctx, md, e, pkey) != 1) {
		ret = -3;
		goto err;
	}

	if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, pad_mode) != 1) {
		ret = -4;
		goto err;
	}

	if (EVP_PKEY_CTX_set_signature_md(pkey_ctx, md) != 1) {
		ret = -5;
		goto err;
	}

	if (EVP_DigestSign(md_ctx, signature, signature_len, message, message_len) != 1) {
		ret = -6;
		goto err;
	}

	ret = 0;

err:
	ERR_print_errors_fp(stderr);
	EVP_PKEY_free(pkey);
	EVP_MD_CTX_free(md_ctx);
	return ret;
}

int rsa_digest_verify(ENGINE *e, EVP_PKEY *pkey, const EVP_MD *md, key_serial_t keyid, const unsigned char *message, size_t message_len, unsigned char *signature, size_t signature_len, int pad_mode)
{
#ifdef __QNX__
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;

    if (pkey == NULL || message == NULL || signature == NULL || signature_len == 0 || md == NULL) {
        printf("input parameters error\n");
        return ret;
    }

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: EVP_PKEY_CTX_new fail\n", __func__, __LINE__);
        return -1;
    }

    if (EVP_PKEY_verify_init(pkey_ctx) != 1) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: rsa pkey verify init fail\n", __func__, __LINE__);
        ret = -1;
		goto err;
    }

    if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, pad_mode) != 1) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: rsa verify set padding %d fail\n", __func__, __LINE__, pad_mode);
		ret = -1;
		goto err;
    }

    if (EVP_PKEY_CTX_set_signature_md(pkey_ctx, md) != 1) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: rsa verify set md fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

    if (EVP_PKEY_verify(pkey_ctx, signature, signature_len, message, message_len) != 1) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: rsa pkey verify fail\n", __func__, __LINE__);
        ret = -1;
		goto err;
    }

    ret = 0;

err:
    EVP_PKEY_CTX_free(pkey_ctx);
    return ret;
#endif

#ifdef __linux__
	int ret = 0;
	EVP_PKEY_CTX *pkey_ctx = NULL;
	EVP_MD_CTX *md_ctx = NULL;
	char key_char[16] = {0};

	/* use hsm engine */
	if (e != NULL) {
		sprintf(key_char, "%ld", keyid);
		if (ENGINE_init(e)) {
			pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
			ENGINE_finish(e);
		}
	}

	if (!pkey) {
		ERR_print_errors_fp(stderr);
		return -1;
	}

	md_ctx = EVP_MD_CTX_new();
	if (md_ctx == NULL) {
		EVP_PKEY_free(pkey);
		ERR_print_errors_fp(stderr);
		return -2;
	}

	if (EVP_DigestVerifyInit(md_ctx, &pkey_ctx, md, e, pkey) != 1) {
		ret = -3;
		goto err;
	}

	if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, pad_mode) != 1) {
		ret = -4;
		goto err;
	}

	if (EVP_PKEY_CTX_set_signature_md(pkey_ctx, md) != 1) {
		ret = -5;
		goto err;
	}

	if (EVP_DigestVerify(md_ctx, signature, signature_len, message, message_len) != 1) {
		ret = -6;
		goto err;
	}

	ret = 0;

err:
	ERR_print_errors_fp(stderr);
	/* use hsm engine */
	if (e != NULL) {
		EVP_PKEY_free(pkey);
	}
	EVP_MD_CTX_free(md_ctx);
	return ret;
#endif
}

//int rsa_sign_test(ENGINE *e, key_serial_t keyid)
//{
//  int ret;
//  const EVP_MD *md = EVP_sha256();
//  unsigned char digest_msg[64];
//  size_t digest_msg_len;
//  unsigned char signature[600];
//  size_t signature_len;
//  int pad_mode = RSA_PKCS1_PADDING;

//  digest_msg_len = EVP_MD_size(md);
//  RAND_bytes(digest_msg, digest_msg_len);
//  signature_len = sizeof(signature);

//  ret = rsa_pkey_sign(e, md, keyid, digest_msg, digest_msg_len, signature, &signature_len, pad_mode);
//  if (ret != 0) {
//      printf("rsa sign failed\n");
//      return ret;
//  }

//  ret = rsa_pkey_verify(e, md, keyid, digest_msg, digest_msg_len, signature, signature_len, pad_mode);
//  if (ret != 0) {
//      printf("rsa verify failed\n");
//      return ret;
//  }

//  return 0;
//}
