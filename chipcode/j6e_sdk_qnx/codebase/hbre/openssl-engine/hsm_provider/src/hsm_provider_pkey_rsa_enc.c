/*
 * Copyright 2019-2023 The OpenSSL Project Authors. All Rights Reserved.
 *
 * Licensed under the Apache License 2.0 (the "License").  You may not use
 * this file except in compliance with the License.  You can obtain a copy
 * in the file LICENSE in the source distribution or at
 * https://www.openssl.org/source/license.html
 */

/*
 * RSA low level APIs are deprecated for public use, but still ok for
 * internal use.
 */

#include "hsm_provider_pkey_rsa.h"
#include "hsm_provider_pkey_kmgmt.h"

static OSSL_FUNC_asym_cipher_newctx_fn rsa_newctx;
static OSSL_FUNC_asym_cipher_encrypt_init_fn rsa_encrypt_init;
static OSSL_FUNC_asym_cipher_encrypt_fn rsa_encrypt;
static OSSL_FUNC_asym_cipher_decrypt_init_fn rsa_decrypt_init;
static OSSL_FUNC_asym_cipher_decrypt_fn rsa_decrypt;
static OSSL_FUNC_asym_cipher_freectx_fn rsa_freectx;
static OSSL_FUNC_asym_cipher_dupctx_fn rsa_dupctx;
static OSSL_FUNC_asym_cipher_get_ctx_params_fn rsa_get_ctx_params;
static OSSL_FUNC_asym_cipher_gettable_ctx_params_fn rsa_gettable_ctx_params;
static OSSL_FUNC_asym_cipher_set_ctx_params_fn rsa_set_ctx_params;
static OSSL_FUNC_asym_cipher_settable_ctx_params_fn rsa_settable_ctx_params;

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc rsa new context
 *
 * @param[in] provctx: The context of new rsa
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void *rsa_newctx(void *provctx)
{
    PROV_RSA_CTX *actx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    actx = OPENSSL_zalloc(sizeof(PROV_RSA_CTX));
    if (actx == NULL)
        return NULL;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    actx->libctx = PROV_LIBCTX_OF(provctx);

    return actx;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa init
 *
 * @param[in] vprsactx: The context of new rsa
 * @param[in] vrsa: The context of new rsa key
 * @param[in] params: The input params
 * @param[in] mode: encrypt/decrypt mode
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None

 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int rsa_init(void *vprsactx, void *vrsa, const OSSL_PARAM params[],
                    int mode)
{
	hsm_asym_rsa *hsm_rsa;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *actx = (PROV_RSA_CTX *)vprsactx;
	uint32_t rsa_algo;
    int operation;
	hb_akcipher_config akcipher_config;
    key_serial_t keyid;
	int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_RSA_KEY *hsm_rsa_key = (HSM_RSA_KEY *)vrsa;
    const char *dgname = "SHA256";
    if (1 == hsm_rsa_key->dgst_set) {
        dgname = (const char *)hsm_rsa_key->dgst;
    }

    if (actx == NULL || vrsa == NULL)
        return 0;

    hsm_rsa = &actx->hsm_rsa;
	/* default config */
	hsm_rsa->pad_mode = RSA_PKCS1_PADDING;
	hsm_rsa->label = NULL;
	hsm_rsa->label_len = 0;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    operation = EVP_PKEY_OP_TYPE_CRYPT;
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    hsm_rsa->md = EVP_MD_fetch(NULL, dgname, NULL);
    assert(hsm_rsa->md != NULL);
	hsm_rsa->pad_mode = hsm_rsa_key->rsa_key.pad_mode;
    hsm_rsa->keyid = hsm_rsa_key->rsa_key.keyid;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (hsm_rsa_key->rsa_key.label_len > 0) {
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        hsm_rsa->label = OPENSSL_malloc(hsm_rsa_key->rsa_key.label_len);
        memcpy(hsm_rsa->label, hsm_rsa_key->rsa_key.label, hsm_rsa_key->rsa_key.label_len);
        hsm_rsa->label_len = hsm_rsa_key->rsa_key.label_len;
    }

    if (pkey_rsa_prepare(operation, hsm_rsa, &rsa_algo) != 1) {
		Log_Error("[%s:%d] pkey rsa check fail\n", __func__, __LINE__);
		return 0;
	}

	memset(&akcipher_config, 0, sizeof(hb_akcipher_config));

	keyid = hsm_rsa->keyid;
	akcipher_config.key = (uint8_t *)&keyid;
	akcipher_config.keylen = (uint32_t)sizeof(keyid);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	akcipher_config.mode = mode;
	akcipher_config.algo = rsa_algo;
	actx->rsa_algo = rsa_algo;

    if ((hsm_rsa->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
		ret = (int)hb_akcipher_init(&hsm_rsa->context, &akcipher_config);
		if (ret) {
			Log_Error("[%s:%d] init rsa pss fail with error code 0x%x\n", __func__, __LINE__, ret);
			return 0;
		}

		hsm_rsa->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;
	}

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa encrypt init
 *
 * @param[in] vprsactx: The context of new rsa
 * @param[in] vrsa: The context of new rsa key
 * @param[in] params: The input params
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int rsa_encrypt_init(void *vprsactx, void *vrsa,
                            const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    return rsa_init(vprsactx, vrsa, params, EN_MODE_ENCRYPT);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa decrypt init
 *
 * @param[in] vprsactx: The context of new rsa
 * @param[in] vrsa: The context of new rsa key
 * @param[in] params: The input params
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int rsa_decrypt_init(void *vprsactx, void *vrsa,
                            const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    return rsa_init(vprsactx, vrsa, params, EN_MODE_DECRYPT);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa pkcs1 encrypt
 *
 * @param[in] hsm_rsa: The context of new rsa
 * @param[in] akcipher_param: The input akcipher params
 * @param[in] out: The data of output
 * @param[in] outlen: The length of output data
 * @param[in] in: The data of input
 * @param[in] inlen:  The length of input data
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_pkey_rsa_pkcs1_encrypt(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
                                                 unsigned char *out,
                                                 size_t *outlen,
                                                 const unsigned char *in,
                                                 size_t inlen)
{
	int ret;

	ret = (int)hb_akcipher_encrypt(&hsm_rsa->context, akcipher_param, in, inlen, out, outlen);
	if (ret) {
		Log_Error("[%s:%d] pkcs1 rsa encrypt fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa oaep encrypt
 *
 * @param[in] hsm_rsa: The context of new rsa
 * @param[in] akcipher_param: The input akcipher params
 * @param[in] out: The data of output
 * @param[in] outlen: The length of output data
 * @param[in] in: The data of input
 * @param[in] inlen: The length of input data
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_pkey_rsa_oaep_encrypt(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
                                                 unsigned char *out,
                                                 size_t *outlen,
                                                 const unsigned char *in,
                                                 size_t inlen)
{
	int ret;

	akcipher_param->param_type.rsa_oaep.label = hsm_rsa->label;
	akcipher_param->param_type.rsa_oaep.label_len = hsm_rsa->label_len;
	ret = (int)hb_akcipher_encrypt(&hsm_rsa->context, akcipher_param, in, inlen, out, outlen);
	if (ret) {
		Log_Error("[%s:%d] oaep rsa encrypt fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa encrypt
 *
 * @param[in] vprsactx: The context of new rsa
 * @param[in] out: The data of output
 * @param[in] outlen: The length of output data
 * @param[in] outsize: The length of output data
 * @param[in] in: The data of input
 * @param[in] inlen: The length of input data
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int rsa_encrypt(void *vprsactx, unsigned char *out, size_t *outlen,
                       size_t outsize, const unsigned char *in, size_t inlen)
{
    int ret = 1;
	hsm_asym_rsa *hsm_rsa;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *actx = (PROV_RSA_CTX *)vprsactx;
	struct hb_akcipher_params akcipher_param;

    hsm_rsa = &actx->hsm_rsa;
    memset(&akcipher_param, 0, sizeof(struct hb_akcipher_params));
    akcipher_param.algo = actx->rsa_algo;

	switch (hsm_rsa->pad_mode) {
		case RSA_NO_PADDING:
			Log_Error("[%s:%d] hsm provider rsa do not support no padding\n", __func__, __LINE__);
			ret = -1;
		break;
		case RSA_PKCS1_PADDING:
			return hsm_provider_pkey_rsa_pkcs1_encrypt(hsm_rsa, &akcipher_param, out, outlen, in, inlen);
		case RSA_PKCS1_OAEP_PADDING:
			return hsm_provider_pkey_rsa_oaep_encrypt(hsm_rsa, &akcipher_param, out, outlen, in, inlen);
		default:
			Log_Error("[%s:%d] unsupport padding mode 0x%x\n", __func__, __LINE__, hsm_rsa->pad_mode);
			ret = -1;
			break;
	}

    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa pkcs1 decrypt
 *
 * @param[in] hsm_rsa: The context of new rsa
 * @param[in] akcipher_param: The input akcipher params
 * @param[in] out: The data of output
 * @param[in] outlen: The length of output data
 * @param[in] in: The data of input
 * @param[in] inlen: The length of input data
 *
 * @retval 1: success* @retval others: fail
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_pkey_rsa_pkcs1_decrypt(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
                                                 unsigned char *out,
                                                 size_t *outlen,
                                                 const unsigned char *in,
                                                 size_t inlen)
{
	int ret;

	ret = (int)hb_akcipher_decrypt(&hsm_rsa->context, akcipher_param, in, inlen, out, outlen);
	if (ret) {
		Log_Error("[%s:%d] pkcs1 rsa decrypt fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa oaep decrypt
 *
 * @param[in] hsm_rsa: The context of new rsa
 * @param[in] akcipher_param: The input akcipher params
 * @param[in] out: The data of output
 * @param[in] outlen: The length of output data
 * @param[in] in: The data of input
 * @param[in] inlen: The length of input data
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_pkey_rsa_oaep_decrypt(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
                                                 unsigned char *out,
                                                 size_t *outlen,
                                                 const unsigned char *in,
                                                 size_t inlen)
{
	int ret;

	akcipher_param->param_type.rsa_oaep.label = hsm_rsa->label;
	akcipher_param->param_type.rsa_oaep.label_len = hsm_rsa->label_len;
	ret = (int)hb_akcipher_decrypt(&hsm_rsa->context, akcipher_param, in, inlen, out, outlen);
	if (ret) {
		Log_Error("[%s:%d] oaep rsa encrypt fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa decrypt
 *
 * @param[in] vprsactx: The context of new rsa
 * @param[in] out: The data of output
 * @param[in] outlen: The length of output data
 * @param[in] outsize: The length of output data
 * @param[in] in: The data of input
 * @param[in] inlen: The length of input data
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int rsa_decrypt(void *vprsactx, unsigned char *out, size_t *outlen,
                       size_t outsize, const unsigned char *in, size_t inlen)
{
    int ret = 1;
	hsm_asym_rsa *hsm_rsa;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *actx = (PROV_RSA_CTX *)vprsactx;
	struct hb_akcipher_params akcipher_param;

    hsm_rsa = &actx->hsm_rsa;
    memset(&akcipher_param, 0, sizeof(struct hb_akcipher_params));
    akcipher_param.algo = actx->rsa_algo;

    switch (hsm_rsa->pad_mode) {
		case RSA_NO_PADDING:
			Log_Error("[%s:%d] hsm provider rsa do not support no padding\n", __func__, __LINE__);
			ret = -1;
		break;
		case RSA_PKCS1_PADDING:
			return hsm_provider_pkey_rsa_pkcs1_decrypt(hsm_rsa, &akcipher_param, out, outlen, in, inlen);
		case RSA_PKCS1_OAEP_PADDING:
			return hsm_provider_pkey_rsa_oaep_decrypt(hsm_rsa, &akcipher_param, out, outlen, in, inlen);
		default:
			Log_Error("[%s:%d] unsupport padding mode 0x%x\n", __func__, __LINE__, hsm_rsa->pad_mode);
			ret = -1;
			break;
	}

	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa finish
 *
 * @param[in] vprsactx: The context of new rsa
 * @param[in] sig: The data of output
 * @param[in] siglen: The length of output data
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_rsa_finish(void *vprsactx, unsigned char *sig,
                                 size_t *siglen)
{
	hsm_asym_rsa *hsm_rsa;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *actx = (PROV_RSA_CTX *)vprsactx;
    hsm_rsa = &actx->hsm_rsa;

	if (hsm_rsa->flag == HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
		hb_akcipher_destroy(&hsm_rsa->context);
		hsm_rsa->flag = 0;
	}

	if (hsm_rsa->label != NULL) {
		OPENSSL_free(hsm_rsa->label);
        hsm_rsa->label = NULL;
	}

    if (hsm_rsa->md != NULL) {
        EVP_MD_free(hsm_rsa->md);
        hsm_rsa->md = NULL;
    }
	hsm_rsa->keyid = -1;

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free rsa context
 *
 * @param[in] vprsactx: The context of new rsa
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void rsa_freectx(void *vprsactx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *actx = (PROV_RSA_CTX *)vprsactx;
    int ret = 1;

    ret = hsm_provider_rsa_finish(vprsactx, NULL, NULL);
    if (1 != ret) {
        Log_Error("[%s:%d] rsa sign final failed\n", __func__, __LINE__);
    }

    OPENSSL_free(actx);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Dump rsa context
 *
 * @param[in] vprsactx: The context of new rsa
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void *rsa_dupctx(void *vprsactx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *srcctx = (PROV_RSA_CTX *)vprsactx;
    PROV_RSA_CTX *dstctx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    dstctx = OPENSSL_zalloc(sizeof(*srcctx));
    if (dstctx == NULL)
        return NULL;

    return dstctx;
}

static int rsa_get_ctx_params(void *vprsactx, OSSL_PARAM *params)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *prsactx = (PROV_RSA_CTX *)vprsactx;

    if (prsactx == NULL)
        return 0;

    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_gettable_ctx_params[] = {
    OSSL_PARAM_END
};

static const OSSL_PARAM *rsa_gettable_ctx_params(ossl_unused void *vprsactx,
                                                 ossl_unused void *provctx)
{
    return known_gettable_ctx_params;
}

static int rsa_set_ctx_params(void *vprsactx, const OSSL_PARAM params[])
{
    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_settable_ctx_params[] = {
    OSSL_PARAM_END
};

static const OSSL_PARAM *rsa_settable_ctx_params(ossl_unused void *vprsactx,
                                                 ossl_unused void *provctx)
{
    return known_settable_ctx_params;
}

const OSSL_DISPATCH ossl_rsa_asym_cipher_functions[] = {
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_ASYM_CIPHER_NEWCTX, (void (*)(void))rsa_newctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_ASYM_CIPHER_ENCRYPT_INIT, (void (*)(void))rsa_encrypt_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_ASYM_CIPHER_ENCRYPT, (void (*)(void))rsa_encrypt },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_ASYM_CIPHER_DECRYPT_INIT, (void (*)(void))rsa_decrypt_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_ASYM_CIPHER_DECRYPT, (void (*)(void))rsa_decrypt },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_ASYM_CIPHER_FREECTX, (void (*)(void))rsa_freectx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_ASYM_CIPHER_DUPCTX, (void (*)(void))rsa_dupctx },
    { OSSL_FUNC_ASYM_CIPHER_GET_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_get_ctx_params },
    { OSSL_FUNC_ASYM_CIPHER_GETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_gettable_ctx_params },
    { OSSL_FUNC_ASYM_CIPHER_SET_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_set_ctx_params },
    { OSSL_FUNC_ASYM_CIPHER_SETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_settable_ctx_params },
    { 0, NULL }
};
