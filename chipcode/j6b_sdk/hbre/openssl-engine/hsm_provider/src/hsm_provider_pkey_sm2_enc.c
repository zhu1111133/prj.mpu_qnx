/*
 * Copyright 2019-2023 The OpenSSL Project Authors. All Rights Reserved.
 *
 * Licensed under the Apache License 2.0 (the "License").  You may not use
 * this file except in compliance with the License.  You can obtain a copy
 * in the file LICENSE in the source distribution or at
 * https://www.openssl.org/source/license.html
 */

/*
 * SM2 low level APIs are deprecated for public use, but still ok for
 * internal use.
 */

#include "hsm_provider_pkey_sm2.h"
#include "hsm_provider_pkey_kmgmt.h"
#include <openssl/bn.h>
#include <openssl/asn1.h>
#include <openssl/asn1t.h>

static OSSL_FUNC_asym_cipher_newctx_fn sm2_newctx;
static OSSL_FUNC_asym_cipher_encrypt_init_fn sm2_encrypt_init;
static OSSL_FUNC_asym_cipher_encrypt_fn sm2_encrypt;
static OSSL_FUNC_asym_cipher_decrypt_init_fn sm2_decrypt_init;
static OSSL_FUNC_asym_cipher_decrypt_fn sm2_decrypt;
static OSSL_FUNC_asym_cipher_freectx_fn sm2_freectx;
static OSSL_FUNC_asym_cipher_dupctx_fn sm2_dupctx;
static OSSL_FUNC_asym_cipher_get_ctx_params_fn sm2_get_ctx_params;
static OSSL_FUNC_asym_cipher_gettable_ctx_params_fn sm2_gettable_ctx_params;
static OSSL_FUNC_asym_cipher_set_ctx_params_fn sm2_set_ctx_params;
static OSSL_FUNC_asym_cipher_settable_ctx_params_fn sm2_settable_ctx_params;

struct SM2_Ciphertext_st {
    BIGNUM *C1x;
    BIGNUM *C1y;
    ASN1_OCTET_STRING *C3;
    ASN1_OCTET_STRING *C2;
};

typedef struct SM2_Ciphertext_st SM2_Ciphertext;
DECLARE_ASN1_FUNCTIONS(SM2_Ciphertext)

    //coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
ASN1_SEQUENCE(SM2_Ciphertext) = {
    ASN1_SIMPLE(SM2_Ciphertext, C1x, BIGNUM),
    ASN1_SIMPLE(SM2_Ciphertext, C1y, BIGNUM),
    ASN1_SIMPLE(SM2_Ciphertext, C3, ASN1_OCTET_STRING),
    ASN1_SIMPLE(SM2_Ciphertext, C2, ASN1_OCTET_STRING),
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
} ASN1_SEQUENCE_END(SM2_Ciphertext)

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
IMPLEMENT_ASN1_FUNCTIONS(SM2_Ciphertext)

static void hsm_provider_pkey_sm2_cleanup(void *vpsm2ctx);

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc sm2 new context
 *
 * @param[in] provctx: The context of new sm2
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
static void *sm2_newctx(void *provctx)
{
    PROV_SM2_CTX *actx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    actx = OPENSSL_zalloc(sizeof(PROV_SM2_CTX));
    if (actx == NULL)
        return NULL;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    actx->libctx = PROV_LIBCTX_OF(provctx);

    return actx;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 deal params
 *
 * @param[in] actx: The context of new sm2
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int sm2_deal_params(PROV_SM2_CTX *actx, const OSSL_PARAM params[])
{
    const OSSL_PARAM *p;
    size_t max_len = INT_MAX;
    size_t sz = 0;
    void *vp = NULL;

    p = OSSL_PARAM_locate_const(params, OSSL_PKEY_PARAM_PRIV_KEY);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(&actx->hsm_sm2.keyid, vp, sz);
        free_vp(&vp);
    }
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief sm2 encdec init
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] vsm2: The key of new sm2
 * @param[in] params: The input params
 * @param[in] mode: encrypt/decrypt mode
 *
 * @retval 1: success* @retval others: fail
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_pkey_sm2_encdec_init(void *vpsm2ctx, void *vsm2, const OSSL_PARAM params[], uint32_t mode)
{
	int ret;
	hsm_asym_sm2 *hsm_sm2;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *actx = (PROV_SM2_CTX *)vpsm2ctx;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_SM2_KEY *hsm_sm2_key = (HSM_SM2_KEY *)vsm2;

    hsm_sm2 = &actx->hsm_sm2;
    hsm_sm2->keyid = hsm_sm2_key->sm2_key.keyid;
	hsm_sm2->algo = TA_ALG_SM2_PKE;

    ret = sm2_deal_params(actx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] cmac deal params failed\n", __func__, __LINE__);
        return 0;
    }

    actx->mode = mode;

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 encrypt init
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] vsm2: The context of new sm2 key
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
static int sm2_encrypt_init(void *vpsm2ctx, void *vsm2,
                            const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    return hsm_provider_pkey_sm2_encdec_init(vpsm2ctx, vsm2, params, EN_MODE_ENCRYPT);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 decrypt init
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] vsm2: The context of new sm2 key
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
static int sm2_decrypt_init(void *vpsm2ctx, void *vsm2,
                            const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    return hsm_provider_pkey_sm2_encdec_init(vpsm2ctx, vsm2, params, EN_MODE_DECRYPT);
}

static int check_sm2_ciphertext_size(hsm_asym_sm2 *hsm_sm2, const EVP_MD *digest, size_t msg_len,
                        size_t *ct_size)
{
    const int field_size = 32;
    const int md_size = EVP_MD_size(digest);
    int sz;

    if (ct_size == NULL)
        return 0;

    if (field_size == 0 || md_size < 0)
        return 0;

    /* Integer and string are simple type; set constructed = 0, means primitive and definite length encoding. */
    sz = 2 * ASN1_object_size(0, field_size + 1, V_ASN1_INTEGER)
         + ASN1_object_size(0, md_size, V_ASN1_OCTET_STRING)
         + ASN1_object_size(0, (int)msg_len, V_ASN1_OCTET_STRING);
    /* Sequence is structured type; set constructed = 1, means constructed and definite length encoding. */
    *ct_size = (size_t)ASN1_object_size(1, sz, V_ASN1_SEQUENCE);

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 encrypt prepare
 *
 * @param[in] hsm_sm2: The context of new sm2
 * @param[in] out: the data of output
 * @param[in] outlen: The data legnth of output
 * @param[in] inlen: the data of input
 * @param[in] der_ctlen: The data legnth of input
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
static int hsm_provider_pkey_sm2_encrypt_prepare(hsm_asym_sm2 *hsm_sm2, unsigned char *out, size_t *outlen,
														size_t inlen, size_t *der_ctlen)
{
	const EVP_MD *md = EVP_sm3();
	int ret;

	ret = check_sm2_ciphertext_size(hsm_sm2, md, inlen, der_ctlen);
	if (ret != 1) {
		Log_Error("check sm2 cipher length fail\n");
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	if (out != NULL && (*outlen < *der_ctlen)) {
	   Log_Error("out size %ld is shorter than %ld\n", *outlen, *der_ctlen);
	   *outlen = *der_ctlen;
	   ret = 0;
	   //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	   goto err1;
   }

err1:
	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 encrypt
 *
 * @param[in] hsm_sm2: The context of new sm2
 * @param[in] raw_out: the data of raw
 * @param[in] raw_outlen: The data legnth of raw
 * @param[in] in: the data of outputinput
 * @param[in] inlen: The data legnth of input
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
static int hsm_provider_pkey_sm2_encrypt_r(hsm_asym_sm2 *hsm_sm2,
                                                 unsigned char **raw_out,
                                                 size_t *raw_outlen,
                                                 const unsigned char *in,
                                                 size_t inlen)
{
	struct hb_akcipher_params akcipher_param;
	size_t raw_ct_len;
	unsigned char *raw_ct = NULL;
	int ret;

	raw_ct_len = *raw_outlen;

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	raw_ct = malloc(raw_ct_len);
	if (raw_ct == NULL) {
		Log_Error("malloc len %ld memory fail\n", raw_ct_len);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	memset(&akcipher_param, 0, sizeof(akcipher_param));
	akcipher_param.algo = hsm_sm2->algo;
	ret = (int)hb_akcipher_encrypt(&hsm_sm2->context, &akcipher_param, in, inlen, raw_ct, &raw_ct_len);
	if (ret) {
		Log_Error("sm2 encrypt fail with error code 0x%x\n", ret);
		ret = -1;
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(raw_ct);
		raw_ct = NULL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	*raw_out = raw_ct;
	*raw_outlen = raw_ct_len;
	ret = 1;

err1:
	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 cipher bin to c1
 *
 * @param[in] sm2_cipher: The context of new sm2 cipher
 * @param[in] C1: The data of C1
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
static int hsm_provider_pkey_sm2_cipher_bin_to_c1(struct SM2_Ciphertext_st *sm2_cipher, const uint8_t *C1)
{
	int ret;

	sm2_cipher->C1x = BN_bin2bn(C1, SM2_KEY_BYTE_LEN, NULL);
	if (sm2_cipher->C1x == NULL) {
		Log_Error("convert c1x to bignum fail\n");
		return -1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	sm2_cipher->C1y = BN_bin2bn(C1 + SM2_KEY_BYTE_LEN, SM2_KEY_BYTE_LEN, NULL);
	if (sm2_cipher->C1y == NULL) {
		Log_Error("convert c1y to bignum fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = 1;

err1:
    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 cipher bin to c3
 *
 * @param[in] sm2_cipher: The context of new sm2 cipher
 * @param[in] C3: The data of C3
 * @param[in] C3_size: The data length of C3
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
static int hsm_provider_pkey_sm2_cipher_bin_to_c3(struct SM2_Ciphertext_st *sm2_cipher, const uint8_t *C3, int C3_size)
{
	int ret;

	sm2_cipher->C3 = ASN1_OCTET_STRING_new();
	if (sm2_cipher->C3 == NULL) {
		Log_Error("fail to new C3 asn1 octet string\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = ASN1_OCTET_STRING_set(sm2_cipher->C3, C3, C3_size);
	if (ret == 0) {
		Log_Error("fail to set C3 asn1 octet string\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = 1;

err1:
    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 cipher bin to c2
 *
 * @param[in] sm2_cipher: The context of new sm2 cipher
 * @param[in] C2: The data of C2
 * @param[in] C2_size: The data length of C2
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
static int hsm_provider_pkey_sm2_cipher_bin_to_c2(struct SM2_Ciphertext_st *sm2_cipher, const uint8_t *C2, int C2_size)
{
	int ret;

	sm2_cipher->C2 = ASN1_OCTET_STRING_new();
	if (sm2_cipher->C2 == NULL) {
		Log_Error("fail to new C2 asn1 octet string\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = ASN1_OCTET_STRING_set(sm2_cipher->C2, C2, C2_size);
	if (ret == 0) {
		Log_Error("fail to set C2 asn1 octet string\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = 1;

err1:
    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 cipher bin to der
 *
 * @param[in] sm2_cipher: The context of new sm2 cipher
 * @param[in] md: md type
 * @param[in] raw_in: The data of raw
 * @param[in] raw_in_length: The data length of raw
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
static int hsm_provider_pkey_sm2_cipher_bin_to_der(struct SM2_Ciphertext_st *sm2_cipher,
										const EVP_MD *md, const uint8_t *raw_in, size_t raw_in_length)
{
	const uint8_t *C1;
	const uint8_t *C2;
	const uint8_t *C3;
	int C1_size;
	int C2_size;
	int C3_size;
	int ret;

	if (sm2_cipher == NULL || md == NULL || raw_in == NULL || raw_in_length == 0U) {
		Log_Error("null parameter %p %p %p %ld\n", sm2_cipher, md, raw_in, raw_in_length);
		return -1;
	}

	memset(sm2_cipher, 0, sizeof(struct SM2_Ciphertext_st));

	/* sm2 cipher: C1C3C2 */

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	C1 = raw_in + 1;
	C1_size = 1 + SM2_KEY_BYTE_LEN * 2;

	ret = hsm_provider_pkey_sm2_cipher_bin_to_c1(sm2_cipher, C1);
	if (ret != 1) {
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	C3 = raw_in + C1_size;
    C3_size = EVP_MD_size(md);

	ret = hsm_provider_pkey_sm2_cipher_bin_to_c3(sm2_cipher, C3, C3_size);
	if (ret != 1) {
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	C2 = raw_in + C1_size + C3_size;
	C2_size = (int)raw_in_length - C1_size - C3_size;

	ret = hsm_provider_pkey_sm2_cipher_bin_to_c2(sm2_cipher, C2, C2_size);
	if (ret != 1) {
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = 1;

err1:
    return ret;
}


/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 free res
 *
 * @param[in] sm2_cipher: The context of new sm2 cipher
 *
 *
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void hsm_provider_pkey_sm2_free_res(struct SM2_Ciphertext_st *sm2_cipher)
{
    BIGNUM *C1x = NULL;
    BIGNUM *C1y = NULL;
    ASN1_OCTET_STRING *C3 = NULL;
    ASN1_OCTET_STRING *C2 = NULL;

	C2 = sm2_cipher->C2;
	if (C2 != NULL) {
    	ASN1_OCTET_STRING_free(C2);
		sm2_cipher->C2 = NULL;
	}

	C3 = sm2_cipher->C3;
	if (C3 != NULL) {
    	ASN1_OCTET_STRING_free(C3);
		sm2_cipher->C3 = NULL;
	}

	C1y = sm2_cipher->C1y;
	if (C1y != NULL) {
		BN_free(C1y);
		sm2_cipher->C1y = NULL;
	}

	C1x = sm2_cipher->C1x;
	if (C1x != NULL) {
		BN_free(C1x);
		sm2_cipher->C1x = NULL;
	}

    return;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 encode cipher
 *
 * @param[in] md: md type
 * @param[in] raw_in: The data of raw_in
 * @param[in] raw_in_length: The length of raw_in
 * @param[in] der_out: The data of der_out
 * @param[in] der_out_length: The length of der_out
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
static int hsm_provider_pkey_sm2_encode_cipher(const EVP_MD *md, const uint8_t *raw_in, size_t raw_in_length,
										        	uint8_t *der_out, size_t *der_out_length)
{
	struct SM2_Ciphertext_st sm2_cipher;
	int der_length;
	int ret;

	if (md == NULL || raw_in == NULL || raw_in_length == 0U || der_out == NULL || der_out_length == NULL) {
		Log_Error("null parameter %p %p %ld %p %p\n", md, raw_in, raw_in_length, der_out, der_out_length);
		return -1;
	}

	memset(&sm2_cipher, 0, sizeof(sm2_cipher));

	//print_buf_U8(raw_in, raw_in_length, "sm2 enc raw ct");

    if (raw_in[0] != SM2_POINT_UNCOMPRESSED) {
		Log_Error("cipher is not compatible with hsm %d\n", raw_in[0]);
		return -1;
    }

	ret = hsm_provider_pkey_sm2_cipher_bin_to_der(&sm2_cipher, md, raw_in, raw_in_length);
    if (ret != 1) {
		Log_Error("fail to encode sm2 cipher\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
    }

    der_length = i2d_SM2_Ciphertext(&sm2_cipher, &der_out);
    /* Ensure cast to size_t is safe */
    if (der_length < 0) {
		Log_Error("fail to convert sm2 cipher to der\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
    }

	if (*der_out_length < (size_t)der_length) {
		Log_Error("out_length %ld is shorter than %d\n", *der_out_length, der_length);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
    }

	*der_out_length = (size_t)der_length;
	ret = 1;

err1:
	hsm_provider_pkey_sm2_free_res(&sm2_cipher);
    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 enc/dec pre init
 *
 * @param[in] actx: The context of new sm2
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
static int hsm_sm2_enc_dec_pre_init(PROV_SM2_CTX *actx)
{
    int ret;
	hsm_asym_sm2 *hsm_sm2 = &actx->hsm_sm2;
	hb_akcipher_config akcipher_config;

    if ((hsm_sm2->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
        memset(&akcipher_config, 0, sizeof(akcipher_config));
        akcipher_config.key = (uint8_t *)&hsm_sm2->keyid;
        akcipher_config.keylen = (uint32_t)sizeof(hsm_sm2->keyid);
        akcipher_config.mode = actx->mode;
        akcipher_config.algo = hsm_sm2->algo;

        ret = (int)hb_akcipher_init(&hsm_sm2->context, &akcipher_config);
        if (ret) {
            Log_Error("init sm2 encrypt/decrypt fail with error code 0x%x\n", ret);
            return -1;
        }

        hsm_sm2->flag |= HSM_CRYPTO_CTX_FLAG_INIT_DONE;
    }

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 encrypt
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] out: The data of output
 * @param[in] outlen: The length of output data
 * @param[in] in: The data of input
 * @param[in] inlen: The length of input data
 *
 * @retval 1: success* @retval others: fail
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_pkey_sm2_encrypt(void *vpsm2ctx,
                                                 unsigned char *out,
                                                 size_t *outlen,
                                                 const unsigned char *in,
                                                 size_t inlen)
{
	hsm_asym_sm2 *hsm_sm2;
	const EVP_MD *md = EVP_sm3();
    size_t der_ctlen = 1024;
	unsigned char *raw_ct = NULL;
	size_t raw_ct_len;
	int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *actx = (PROV_SM2_CTX *)vpsm2ctx;

	if (vpsm2ctx == NULL || outlen == NULL || in == NULL || inlen == 0U) {
		Log_Error("null parameter %p %p %p %ld\n", vpsm2ctx, outlen, in, inlen);
		return -1;
	}


    ret = hsm_sm2_enc_dec_pre_init(actx);
    if (1 != ret) {
        Log_Error("[%s:%d] sm2 enc pre init failed\n", __func__, __LINE__);
        return 0;
    }

    hsm_sm2 = &actx->hsm_sm2;
    ret = hsm_provider_pkey_sm2_encrypt_prepare(hsm_sm2, out, outlen, inlen, &der_ctlen);
    if (ret != 1) {
        Log_Error("sm2 encrypt prepare fail\n");
        ret = 0;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err1;
    }

    if (out == NULL) {
        *outlen = der_ctlen;
        ret = 1;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
        goto err1;
    }

    raw_ct_len = der_ctlen;

	ret = hsm_provider_pkey_sm2_encrypt_r(hsm_sm2, &raw_ct, &raw_ct_len, in, inlen);
	if (ret != 1) {
		Log_Error("sm2 encryptfail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = hsm_provider_pkey_sm2_encode_cipher(md, raw_ct, raw_ct_len, out, outlen);
	if (ret != 1) {
		Log_Error("sm2 encode cipher fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(raw_ct);
	raw_ct = NULL;

err1:
	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 encrypt
 *
 * @param[in] vpsm2ctx: The context of new sm2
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
static int sm2_encrypt(void *vpsm2ctx, unsigned char *out, size_t *outlen,
                       size_t outsize, const unsigned char *in, size_t inlen)
{
    int ret = 1;

    ret = hsm_provider_pkey_sm2_encrypt(vpsm2ctx, out, outlen, in, inlen);
    hsm_provider_pkey_sm2_cleanup(vpsm2ctx);

    return ret;
}

static int check_sm2_plaintext_size(const unsigned char *ct, size_t ct_size, size_t *pt_size,
									struct SM2_Ciphertext_st **sm2_cipher)
{
	struct SM2_Ciphertext_st *cipher;

    cipher = d2i_SM2_Ciphertext(NULL, &ct, (long)ct_size);

    if (cipher == NULL) {
        Log_Error("null sm2 cipher\n");
        return 0;
    }

    *pt_size = (size_t)cipher->C2->length;
	*sm2_cipher = cipher;

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 decrypt prepare
 *
 * @param[in] hsm_sm2: The context of new sm2
 * @param[in] sm2_cipher: The context of new sm2 cipher
 * @param[in] out: The data of output
 * @param[in] outlen: The length of output data
 * @param[in] in: The data of input
 * @param[in] inlen: The length of input data
 * @param[in] pt_len: The length of pt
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
static int hsm_provider_pkey_sm2_decrypt_prepare(hsm_asym_sm2 *hsm_sm2, struct SM2_Ciphertext_st **sm2_cipher,
														unsigned char *out, size_t *outlen, const unsigned char *in, size_t inlen, size_t *pt_len)
{
	int ret;

	ret = check_sm2_plaintext_size(in, inlen, pt_len, sm2_cipher);
	if (ret != 1) {
		Log_Error("check sm2 cipher length fail\n");
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	if (out != NULL && (*outlen < *pt_len)) {
	   Log_Error("out size %ld is shorter than %ld\n", *outlen, *pt_len);
	   *outlen = *pt_len;
	   ret = 0;
	   //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	   goto err1;
   }

err1:
	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 decode check param
 *
 * @param[in] sm2_cipher: The context of new sm2 cipher
 * @param[in] raw_out: The data of raw
 * @param[in] raw_out_length: The length of raw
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
static int hsm_provider_pkey_sm2_decode_check_param(struct SM2_Ciphertext_st *sm2_cipher, uint8_t *raw_out, size_t *raw_out_length)
{
	if (sm2_cipher == NULL || raw_out == NULL || raw_out_length == NULL) {
		Log_Error("null parameter %p %p %p\n", sm2_cipher, raw_out, raw_out_length);
		return -1;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 cipher der to c1
 *
 * @param[in] sm2_cipher: The context of new sm2 cipher
 * @param[in] C1: The data of C1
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
static int hsm_provider_pkey_sm2_cipher_der_to_c1(struct SM2_Ciphertext_st *sm2_cipher, uint8_t *C1)
{
	int ret;
	int C1x_size;
	int C1y_size;
	int pad_len;

	/* padding zero to satisfy hsm 32 length */
	C1x_size = BN_num_bytes(sm2_cipher->C1x);
	pad_len = SM2_KEY_BYTE_LEN - C1x_size;
	if (pad_len < 0) {
		Log_Error("check bignum c1x len error %d %d\n", SM2_KEY_BYTE_LEN, C1x_size);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (BN_bn2bin(sm2_cipher->C1x, C1 + pad_len) <= 0) {
		Log_Error("convert bignum c1x to bin fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	C1 = C1 + SM2_KEY_BYTE_LEN;

	/* padding zero to satisfy hsm 32 length */
	C1y_size = BN_num_bytes(sm2_cipher->C1y);
	pad_len = SM2_KEY_BYTE_LEN - C1y_size;
	if (pad_len < 0) {
		Log_Error("check bignum c1y len error %d %d\n", SM2_KEY_BYTE_LEN, C1y_size);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (BN_bn2bin(sm2_cipher->C1y, C1 + pad_len) <= 0) {
		Log_Error("convert bignum c1y to bin fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = 1;

err1:
    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 decode cipher
 *
 * @param[in] sm2_cipher: The context of new sm2 cipher
 * @param[in] raw_out: The data of raw
 * @param[in] raw_out_length: The length of raw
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
static int hsm_provider_pkey_sm2_decode_cipher(struct SM2_Ciphertext_st *sm2_cipher, uint8_t *raw_out, size_t *raw_out_length)
{
	uint8_t *C1;
	uint8_t *C2;
	uint8_t *C3;
	int C1_size;
	int C2_size;
	int C3_size;
	int total_size = 0;
	int ret;

	ret = hsm_provider_pkey_sm2_decode_check_param(sm2_cipher, raw_out, raw_out_length);
	if (ret != 1) {
		Log_Error("sm2 decode check fail\n");
		return -1;
    }

	C1_size = 1 + SM2_KEY_BYTE_LEN * 2;
	C3_size = sm2_cipher->C3->length;
	C2_size = sm2_cipher->C2->length;

	total_size = C1_size + C3_size + C2_size;

	if (*raw_out_length < (size_t)total_size) {
		Log_Error("out length %ld is shorter than %d\n", *raw_out_length, total_size);
		return -1;
    }

	*raw_out_length = (size_t)total_size;

	OPENSSL_cleanse(raw_out, *raw_out_length);

	raw_out[0] = SM2_POINT_UNCOMPRESSED;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	C1 = raw_out + 1;

	ret = hsm_provider_pkey_sm2_cipher_der_to_c1(sm2_cipher, C1);
	if (ret != 1) {
		ret = 0;
		Log_Error("convert der to c1 fail\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	C3 = C1 + SM2_KEY_BYTE_LEN * 2;
	memcpy(C3, sm2_cipher->C3->data, (uint32_t)sm2_cipher->C3->length);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	C2 = raw_out + C1_size + C3_size;
	memcpy(C2, sm2_cipher->C2->data, (uint32_t)sm2_cipher->C2->length);

	ret = 1;

err1:
	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 decrypt
 *
 * @param[in] hsm_sm2:  The context of new sm2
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
static int hsm_provider_pkey_sm2_decrypt_r(hsm_asym_sm2 *hsm_sm2,
                                               unsigned char *out,
                                               size_t *outlen,
                                               const unsigned char *in,
                                               size_t inlen)
{
	int ret;
	struct hb_akcipher_params akcipher_param;

	memset(&akcipher_param, 0, sizeof(akcipher_param));
	akcipher_param.algo = hsm_sm2->algo;
	ret = (int)hb_akcipher_decrypt(&hsm_sm2->context, &akcipher_param, in, inlen, out, outlen);
	if (ret) {
		Log_Error("sm2 decrypt fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;

}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 decrypt free
 *
 * @param[in] sm2_cipher: The context of new sm2 cipher
 * @param[in] raw_ct: The data of raw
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
static void hsm_provider_pkey_sm2_decrypt_free(struct SM2_Ciphertext_st *sm2_cipher, unsigned char *raw_ct)
{
	if (raw_ct != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(raw_ct);
		raw_ct = NULL;
	}
	if (sm2_cipher != NULL) {
		SM2_Ciphertext_free(sm2_cipher);
		sm2_cipher = NULL;
	}

    return;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 decrypt
 *
 * @param[in] vpsm2ctx: The context of new sm2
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
static int hsm_provider_pkey_sm2_decrypt(void *vpsm2ctx,
                                               unsigned char *out,
                                               size_t *outlen,
                                               const unsigned char *in,
                                               size_t inlen)
{
	hsm_asym_sm2 *hsm_sm2;
	struct SM2_Ciphertext_st *sm2_cipher = NULL;
	unsigned char *raw_ct = NULL;
	size_t raw_ct_len;
	size_t pt_len;
	int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *actx = (PROV_SM2_CTX *)vpsm2ctx;

	if (vpsm2ctx == NULL || outlen == NULL || in == NULL || inlen == 0U) {
		Log_Error("null parameter %p %p %p %ld\n", vpsm2ctx, outlen, in, inlen);
		return -1;
	}

    ret = hsm_sm2_enc_dec_pre_init(actx);
    if (1 != ret) {
        Log_Error("[%s:%d] sm2 dec pre init failed\n", __func__, __LINE__);
        return 0;
    }

    hsm_sm2 = &actx->hsm_sm2;
	ret = hsm_provider_pkey_sm2_decrypt_prepare(hsm_sm2, &sm2_cipher, out, outlen, in, inlen, &pt_len);
	if (ret != 1) {
		Log_Error("sm2 encrypt prepare fail\n");
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	if (out == NULL) {
		*outlen = pt_len;
		ret = 1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto err1;
	 }

	/* der in length > raw length */
	raw_ct_len = inlen;
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	raw_ct = malloc(raw_ct_len);
	if (raw_ct == NULL) {
		Log_Error("malloc len %ld memory fail\n", raw_ct_len);
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = hsm_provider_pkey_sm2_decode_cipher(sm2_cipher, raw_ct, &raw_ct_len);
	if (ret != 1) {
		Log_Error("sm2 decode cipher fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = hsm_provider_pkey_sm2_decrypt_r(hsm_sm2, out, outlen, raw_ct, raw_ct_len);

err1:
	hsm_provider_pkey_sm2_decrypt_free(sm2_cipher, raw_ct);

	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 decrypt
 *
 * @param[in] vpsm2ctx: The context of new sm2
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
static int sm2_decrypt(void *vpsm2ctx, unsigned char *out, size_t *outlen,
                       size_t outsize, const unsigned char *in, size_t inlen)
{
    int ret = 1;
    ret = hsm_provider_pkey_sm2_decrypt(vpsm2ctx, out, outlen, in, inlen);
    hsm_provider_pkey_sm2_cleanup(vpsm2ctx);

	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 cleanup
 *
 * @param[in] vpsm2ctx:  The context of new sm2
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
static void hsm_provider_pkey_sm2_cleanup(void *vpsm2ctx)
{
	hsm_asym_sm2 *hsm_sm2;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *actx = (PROV_SM2_CTX *)vpsm2ctx;

    hsm_sm2 = &actx->hsm_sm2;

	if (hsm_sm2->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        hb_akcipher_destroy(&hsm_sm2->context);
		hsm_sm2->flag = 0;
	}

	hsm_sm2->keyid = -1;
	if (hsm_sm2->sm2_ctx.id != NULL) {
    	OPENSSL_free(hsm_sm2->sm2_ctx.id);
        hsm_sm2->sm2_ctx.id = NULL;
	}

	if (hsm_sm2->sm2_ctx.initiator_id != NULL) {
    	OPENSSL_free(hsm_sm2->sm2_ctx.initiator_id);
        hsm_sm2->sm2_ctx.initiator_id = NULL;
	}

	if (hsm_sm2->sm2_ctx.responder_id != NULL) {
    	OPENSSL_free(hsm_sm2->sm2_ctx.responder_id);
        hsm_sm2->sm2_ctx.responder_id = NULL;
	}

	return;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free sm2 context
 *
 * @param[in] vpsm2ctx: The context of new sm2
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
static void sm2_freectx(void *vpsm2ctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *actx = (PROV_SM2_CTX *)vpsm2ctx;
    OPENSSL_free(actx);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Dump sm2 context
 *
 * @param[in] vpsm2ctx: The context of new sm2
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
static void *sm2_dupctx(void *vpsm2ctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *srcctx = (PROV_SM2_CTX *)vpsm2ctx;
    PROV_SM2_CTX *dstctx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    dstctx = OPENSSL_zalloc(sizeof(*srcctx));
    if (dstctx == NULL) {
        return NULL;
    }
    memcpy(dstctx, srcctx, sizeof(*srcctx));

    return dstctx;
}

static int sm2_get_ctx_params(void *vpsm2ctx, OSSL_PARAM *params)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *psm2ctx = (PROV_SM2_CTX *)vpsm2ctx;

    if (psm2ctx == NULL)
        return 0;

    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_gettable_ctx_params[] = {
    OSSL_PARAM_END
};

static const OSSL_PARAM *sm2_gettable_ctx_params(ossl_unused void *vpsm2ctx,
                                                 ossl_unused void *provctx)
{
    return known_gettable_ctx_params;
}

static int sm2_set_ctx_params(void *vpsm2ctx, const OSSL_PARAM params[])
{
    int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *actx = (PROV_SM2_CTX *)vpsm2ctx;

    ret = sm2_deal_params(actx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] cmac deal params failed\n", __func__, __LINE__);
        return 0;
    }

    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_settable_ctx_params[] = {
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
    OSSL_PARAM_END
};

static const OSSL_PARAM *sm2_settable_ctx_params(ossl_unused void *vpsm2ctx,
                                                 ossl_unused void *provctx)
{
    return known_settable_ctx_params;
}

const OSSL_DISPATCH ossl_sm2_asym_cipher_functions[] = {
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_ASYM_CIPHER_NEWCTX, (void (*)(void))sm2_newctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_ASYM_CIPHER_ENCRYPT_INIT, (void (*)(void))sm2_encrypt_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_ASYM_CIPHER_ENCRYPT, (void (*)(void))sm2_encrypt },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_ASYM_CIPHER_DECRYPT_INIT, (void (*)(void))sm2_decrypt_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_ASYM_CIPHER_DECRYPT, (void (*)(void))sm2_decrypt },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_ASYM_CIPHER_FREECTX, (void (*)(void))sm2_freectx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_ASYM_CIPHER_DUPCTX, (void (*)(void))sm2_dupctx },
    { OSSL_FUNC_ASYM_CIPHER_GET_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_get_ctx_params },
    { OSSL_FUNC_ASYM_CIPHER_GETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_gettable_ctx_params },
    { OSSL_FUNC_ASYM_CIPHER_SET_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_set_ctx_params },
    { OSSL_FUNC_ASYM_CIPHER_SETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_settable_ctx_params },
    { 0, NULL }
};
