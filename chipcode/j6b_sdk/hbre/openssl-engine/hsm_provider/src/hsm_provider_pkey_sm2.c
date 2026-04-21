/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_pkey_sm2.h"
#include "hsm_provider_pkey_kmgmt.h"

#define SM2_DEFAULT_DIGEST_NAME OSSL_DIGEST_NAME_SHA1

static OSSL_FUNC_signature_newctx_fn sm2_newctx;
static OSSL_FUNC_signature_sign_init_fn sm2_sign_init;
static OSSL_FUNC_signature_verify_init_fn sm2_verify_init;
static OSSL_FUNC_signature_verify_recover_init_fn sm2_verify_recover_init;
static OSSL_FUNC_signature_sign_fn sm2_sign;
static OSSL_FUNC_signature_verify_fn sm2_verify;
static OSSL_FUNC_signature_verify_recover_fn sm2_verify_recover;
static OSSL_FUNC_signature_digest_sign_init_fn sm2_digest_sign_init;
static OSSL_FUNC_signature_digest_sign_fn sm2_digest_sign;
static OSSL_FUNC_signature_digest_sign_update_fn sm2_digest_signverify_update;
static OSSL_FUNC_signature_digest_sign_final_fn sm2_digest_sign_final;
static OSSL_FUNC_signature_digest_verify_init_fn sm2_digest_verify_init;
static OSSL_FUNC_signature_digest_verify_fn sm2_digest_verify;
static OSSL_FUNC_signature_digest_verify_update_fn sm2_digest_signverify_update;
static OSSL_FUNC_signature_digest_verify_final_fn sm2_digest_verify_final;
static OSSL_FUNC_signature_freectx_fn sm2_freectx;
static OSSL_FUNC_signature_dupctx_fn sm2_dupctx;
static OSSL_FUNC_signature_get_ctx_params_fn sm2_get_ctx_params;
static OSSL_FUNC_signature_gettable_ctx_params_fn sm2_gettable_ctx_params;
static OSSL_FUNC_signature_set_ctx_params_fn sm2_set_ctx_params;
static OSSL_FUNC_signature_settable_ctx_params_fn sm2_settable_ctx_params;
static OSSL_FUNC_signature_get_ctx_md_params_fn sm2_get_ctx_md_params;
static OSSL_FUNC_signature_gettable_ctx_md_params_fn sm2_gettable_ctx_md_params;
static OSSL_FUNC_signature_set_ctx_md_params_fn sm2_set_ctx_md_params;
static OSSL_FUNC_signature_settable_ctx_md_params_fn sm2_settable_ctx_md_params;

static void hsm_provider_pkey_sm2_cleanup(void *vpsm2ctx);

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc sm2 new context
 *
 * @param[in] provctx: The context of new sm2
 * @param[in] propq: The context of new sm2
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
static void *sm2_newctx(void *provctx, const char *propq)
{
    PROV_SM2_CTX *actx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    actx = OPENSSL_zalloc(sizeof(PROV_SM2_CTX));
    if (actx == NULL) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        ERR_raise(ERR_LIB_PROV, ERR_R_MALLOC_FAILURE);
        return NULL;
    }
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
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_ECC_SM2_UID);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (sz > 0) {
            if (actx->hsm_sm2.sm2_ctx.id != NULL) {
                OPENSSL_free(actx->hsm_sm2.sm2_ctx.id);
                actx->hsm_sm2.sm2_ctx.id = NULL;
                actx->hsm_sm2.sm2_ctx.id_len = 0;
                actx->hsm_sm2.sm2_ctx.id_set = 0;
            }
            //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
            actx->hsm_sm2.sm2_ctx.id = OPENSSL_malloc(sz);
            if (actx->hsm_sm2.sm2_ctx.id == NULL) {
                Log_Error("[%s:%d] malloc sm2 id failed\n", __func__, __LINE__);
                return 0;
            }
            //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
            memcpy(actx->hsm_sm2.sm2_ctx.id, vp, sz);
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            actx->hsm_sm2.sm2_ctx.id_len = sz;
            actx->hsm_sm2.sm2_ctx.id_set = 1;
            free_vp(&vp);
        }
    }
    p = OSSL_PARAM_locate_const(params, OSSL_PKEY_PARAM_DIGEST);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(actx->dgst, vp, sz);
        actx->dgst_set = 1;
        free_vp(&vp);
    }

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 signverify init
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] mdname: The dgname object
 * @param[in] vsm2: The key of new sm2
 * @param[in] params: The input params
 * @param[in] mode: sign/verfy mode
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
static int hsm_provider_pkey_ec_signverify_init(void *vpsm2ctx, const char *mdname, void *vsm2,
                                                const OSSL_PARAM params[], uint32_t mode)
{
	hsm_asym_sm2 *hsm_sm2;
	int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *actx = (PROV_SM2_CTX *)vpsm2ctx;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_SM2_KEY *hsm_sm2_key = (HSM_SM2_KEY *)vsm2;
    const char *dgname = "SM3";

    if (NULL == actx) {
        Log_Error("[%s:%d] rsa sign init failed\n", __func__, __LINE__);
        return 0;
    }

    hsm_sm2 = &actx->hsm_sm2;
    hsm_sm2->keyid = hsm_sm2_key->sm2_key.keyid;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (hsm_sm2_key->sm2_key.sm2_ctx.id_len > 0) {
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        hsm_sm2->sm2_ctx.id = OPENSSL_malloc(hsm_sm2_key->sm2_key.sm2_ctx.id_len);
        if (hsm_sm2->sm2_ctx.id == NULL) {
            Log_Error("[%s:%d] malloc sm2 id failed\n", __func__, __LINE__);
            return 0;
        }
        memcpy(hsm_sm2->sm2_ctx.id, hsm_sm2_key->sm2_key.sm2_ctx.id, hsm_sm2_key->sm2_key.sm2_ctx.id_len);
        hsm_sm2->sm2_ctx.id_len = hsm_sm2_key->sm2_key.sm2_ctx.id_len;
        hsm_sm2->sm2_ctx.id_set = 1;
    }
	hsm_sm2->algo = TA_ALG_SM2_DSA_SM3;
    hsm_sm2->nid = NID_sm2;
    actx->mode = mode;

    ret = sm2_deal_params(actx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] cmac deal params failed\n", __func__, __LINE__);
        return 0;
    }

    if (1 == hsm_sm2_key->dgst_set) {
        dgname = (const char *)hsm_sm2_key->dgst;
    } else if (1 == actx->dgst_set) {
        dgname = (const char *)actx->dgst;
    } else {
        if (mdname != NULL) {
            dgname = mdname;
        }
    }

    hsm_sm2->md = EVP_MD_fetch(NULL, dgname, NULL);
	assert(hsm_sm2->md != NULL);

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 sign init
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] vsm2: The key of new sm2 key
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
static int sm2_sign_init(void *vpsm2ctx, void *vsm2, const OSSL_PARAM params[])
{
    int ret = 0;

    ret = hsm_provider_pkey_ec_signverify_init(vpsm2ctx, NULL, vsm2, params, EN_MODE_SIGN);
    if (0 == ret) {
        Log_Error("[%s:%d] sm2 sign init fail\n", __func__, __LINE__);
        return 0;
    }
   	return 1;
}

static int hsm_provider_pkey_ec_get_rs(const uint8_t *raw_in, size_t raw_in_length, ECDSA_SIG* ec_signature)
{
	BIGNUM* bn_r = NULL;
	BIGNUM* bn_s = NULL;
	int ret;

    bn_r = BN_bin2bn(raw_in, (int) raw_in_length / 2, NULL);
    if (bn_r == NULL) {
		Log_Error("convert r to bignum fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err1;
    }

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    bn_s = BN_bin2bn(raw_in + raw_in_length / 2U, (int)raw_in_length / 2, NULL);
    if (bn_s == NULL) {
		Log_Error("convert s to bignum fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err1;
    }

    ECDSA_SIG_set0(ec_signature, bn_r, bn_s);
	/* free bignum in ECDSA_SIG_free(ec_signature) */
	bn_r = NULL;
	bn_s = NULL;

	ret = 1;

err1:
    BN_free(bn_r);
    BN_free(bn_s);
    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 encode signature
 *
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
static int hsm_provider_pkey_ec_encode_signature(const uint8_t *raw_in, size_t raw_in_length,
										        	uint8_t *der_out, size_t *der_out_length)
{
	ECDSA_SIG* ec_signature = NULL;
	int der_length;
	int ret;

	if (raw_in == NULL || raw_in_length == 0U || der_out == NULL || der_out_length == NULL) {
		Log_Error("null parameter %p %ld %p %p\n", raw_in, raw_in_length, der_out, der_out_length);
		return -1;
	}

    ec_signature = ECDSA_SIG_new();
    if (ec_signature == NULL) {
		Log_Error("new ecdsa sig fail\n");
        return -1;
    }

    ret = hsm_provider_pkey_ec_get_rs(raw_in, raw_in_length, ec_signature);
    if (ret != 1) {
		Log_Error("get ec r or s fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err1;
    }

    der_length = i2d_ECDSA_SIG(ec_signature, &der_out);
    if (der_length <= 0) {
		Log_Error("convert to der fail\n");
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
    ECDSA_SIG_free(ec_signature);
    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 set params
 *
 * @param[in] param: The input params
 * @param[in] hsm_sm2:  The context of new sm2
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
static void hsm_provider_pkey_ec_set_params(struct hb_akcipher_params *param, hsm_asym_sm2 *hsm_sm2)
{
	memset(param, 0, sizeof(struct hb_akcipher_params));
	param->algo = hsm_sm2->algo;
	if (hsm_sm2->algo == TA_ALG_SM2_DSA_SM3) {
		if (hsm_sm2->sm2_ctx.id_set == 0) {
			hsm_sm2->sm2_ctx.id_set = 1;
			//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			hsm_sm2->sm2_ctx.id = (uint8_t *)OPENSSL_memdup(SM2_DEFAULT_USERID, SM2_DEFAULT_USERID_LEN);
			hsm_sm2->sm2_ctx.id_len = SM2_DEFAULT_USERID_LEN;
		} else {
			param->param_type.sm2_dsa.id = hsm_sm2->sm2_ctx.id;
			param->param_type.sm2_dsa.id_len = hsm_sm2->sm2_ctx.id_len;
		}
	}

	return;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 sign verify pre init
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
static int hsm_sm2_signverify_pre_init(PROV_SM2_CTX *actx)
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
            Log_Error("init ec sign fail with error code 0x%x\n", ret);
            return 0;
        }

        hsm_sm2->flag |= HSM_CRYPTO_CTX_FLAG_INIT_DONE;
    }

    return 1;

}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 sign
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] sig: The data of sign
 * @param[in] siglen: The data length of sign
 * @param[in] tbs: The data of tbs
 * @param[in] tbslen: The data length of tbs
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
static int hsm_provider_pkey_ec_sign(void *vpsm2ctx,
                                   unsigned char *sig, size_t *siglen,
                                   const unsigned char *tbs, size_t tbslen)
{
	hsm_asym_sm2 *hsm_sm2;
	struct hb_akcipher_params akcipher_param;
	int ret;
	uint8_t signature_bin[HSM_SM2_MAX_SIGNATURE_LENGTH];
	size_t signature_bin_length = HSM_SM2_MAX_SIGNATURE_LENGTH;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *actx = (PROV_SM2_CTX *)vpsm2ctx;

    ret = hsm_sm2_signverify_pre_init(actx);
    if (1 != ret) {
        Log_Error("[%s:%d] sm2 sign pre init failed\n", __func__, __LINE__);
        return 0;
    }

    hsm_sm2 = &actx->hsm_sm2;
	hsm_provider_pkey_ec_set_params(&akcipher_param, hsm_sm2);
	ret = (int)hb_akcipher_sign(&hsm_sm2->context, &akcipher_param, tbs, tbslen, signature_bin, &signature_bin_length);
	if (ret != (int)TEEC_SUCCESS && ret != (int)TEEC_ERROR_SHORT_BUFFER) {
		Log_Error("ecc sign fail with error code 0x%x\n", ret);
		return -1;
	}

	ret = hsm_provider_pkey_ec_encode_signature(signature_bin, signature_bin_length, sig, siglen);
	if (ret != 1) {
		Log_Error("convert ecc signature to der fail\n");
		return -1;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 sign
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] sig: The data of sig
 * @param[in] siglen: The length of sig data
 * @param[in] sigsize: The length of sig data
 * @param[in] tbs: The data of tbs
 * @param[in] tbslen: The length of tbs data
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
static int sm2_sign(void *vpsm2ctx, unsigned char *sig, size_t *siglen,
                    size_t sigsize, const unsigned char *tbs, size_t tbslen)
{
    int ret = 0;

    if (vpsm2ctx == NULL || siglen == NULL || tbslen == 0U) {
		Log_Error("null parameter %p %p %ld\n", vpsm2ctx, siglen, tbslen);
		return -1;
	}

    if (sig == NULL && siglen != NULL) {
        *siglen = HSM_SM2_MAX_SIGNATURE_LENGTH;
        return 1;
    }

    ret = hsm_provider_pkey_ec_sign(vpsm2ctx, sig, siglen, tbs, tbslen);
    if (0 == ret) {
        Log_Error("[%s:%d] sm2 sign  fail\n", __func__, __LINE__);
        return 0;
    }
    hsm_provider_pkey_sm2_cleanup(vpsm2ctx);
	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 digest sign
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] sig: The data of sig
 * @param[in] siglen: The length of sig data
 * @param[in] sigsize: The length of sig data
 * @param[in] tbs: The data of tbs
 * @param[in] tbslen: The length of tbs data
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
static int sm2_digest_sign(void *vpsm2ctx, unsigned char *sig,
                        size_t *siglen, size_t sigsize,
                        const unsigned char *tbs, size_t tbslen)
{
#if 0
    return sm2_sign(vpsm2ctx, sig, siglen, sigsize, tbs, tbslen);
#else
    int ret;
    unsigned char digest[64] = {0};
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    unsigned int dLen = sizeof(digest);
	hsm_asym_sm2 *hsm_sm2;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *actx = (PROV_SM2_CTX *)vpsm2ctx;

    if (vpsm2ctx == NULL || siglen == NULL || tbslen == 0U) {
		Log_Error("null parameter %p %p %ld\n", vpsm2ctx, siglen, tbslen);
		return 0;
	}

    if (sig == NULL && siglen != NULL) {
        *siglen = HSM_SM2_MAX_SIGNATURE_LENGTH;
        return 1;
    }

    hsm_sm2 = &actx->hsm_sm2;
    ret = EVP_Digest(tbs, tbslen, digest, &dLen, hsm_sm2->md, NULL);
    if (ret != 1) {
        Log_Error("[%s:%d] digest final fail 0x%x\n", __func__, __LINE__, ret);
        return 0;
    }

    ret = hsm_provider_pkey_ec_sign(vpsm2ctx, sig, siglen, digest, dLen);
    if (0 == ret) {
        Log_Error("[%s:%d] sm2 digest sign  fail\n", __func__, __LINE__);
        return 0;
    }

    hsm_provider_pkey_sm2_cleanup(vpsm2ctx);

    return 1;
#endif
}

static int sm2_verify_recover_init(void *vpsm2ctx, void *vsm2,
                                   const OSSL_PARAM params[])
{
    return 1;
}

static int sm2_verify_recover(void *vpsm2ctx,
                              unsigned char *rout,
                              size_t *routlen,
                              size_t routsize,
                              const unsigned char *sig,
                              size_t siglen)
{
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 verify init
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
static int sm2_verify_init(void *vpsm2ctx, void *vsm2,
                           const OSSL_PARAM params[])
{
    int ret = 0;

    ret = hsm_provider_pkey_ec_signverify_init(vpsm2ctx, NULL, vsm2, params, EN_MODE_VERIFY);
    if (0 == ret) {
        Log_Error("[%s:%d] sm2 sign init fail\n", __func__, __LINE__);
        return 0;
    }
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 check len
 *
 * @param[in] nid: The nid od sm2
 * @param[in] raw_out_length: The data length of raw
 * @param[in] r_len: The length of r_len
 * @param[in] s_len: The length ofs_len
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
static int hsm_provider_pkey_ec_check_len(int nid, size_t *raw_out_length, int *r_len, int *s_len)
{
	int out_len;

	if (r_len == NULL || s_len == NULL) {
		Log_Error("null parameter %p %p\n", r_len, s_len);
		return -1;
	}

	if (nid == NID_X9_62_prime256v1 || nid == EVP_PKEY_SM2) {
		*r_len = 32;
		*s_len = 32;
	} else if (nid == NID_secp384r1) {
		*r_len = 48;
		*s_len = 48;
	} else if (nid == NID_secp521r1) {
		*r_len = 66;
		*s_len = 66;
	} else {
		Log_Error("unsupport nid %d\n", nid);
		return -1;
	}

	/* check out length */
	out_len = *r_len + *s_len;
	if (*raw_out_length < ((size_t)out_len)) {
		Log_Error("out_length %ld is shorter than %d\n", *raw_out_length, out_len);
		return -1;
    }

	return 0;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 get der data
 *
 * @param[in] ec_signature: ecc signature
 * @param[in] der_in: The data of der
 * @param[in] der_in_length: The data length ofder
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
static int hsm_provider_pkey_ec_get_der_data(ECDSA_SIG** ec_signature, const uint8_t *der_in, size_t der_in_length)
{
	ECDSA_SIG* signature;
	const uint8_t *p = der_in;
    unsigned char *der = NULL;
	int der_length = -1;
	int ret;

    signature = ECDSA_SIG_new();
    if (signature == NULL) {
		Log_Error("new ecdsa sig fail\n");
        return -1;
    }

	*ec_signature = signature;

	if (d2i_ECDSA_SIG(&signature, &der_in, (long)der_in_length) == NULL) {
		Log_Error("d2i_ECDSA_SIG fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	/* Ensure signature uses DER and doesn't have trailing garbage */
	der_length = i2d_ECDSA_SIG(signature, &der);
	if ((size_t)der_length != der_in_length || memcmp(p, der, (size_t)der_length) != 0) {
		Log_Error("i2d_ECDSA_SIG fail, derlen(%d), sig_len(%ld)\n", der_length, der_in_length);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = 1;

err1:
    if (der_length > 0) {
        OPENSSL_clear_free(der, (size_t)der_length);
    }

	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 convert rs to_bin
 *
 * @param[in] bn_r: big number bn_r
 * @param[in] bn_s: big number bn_s
 * @param[in] r_len: The length of r_len
 * @param[in] s_len: The length of s_len
 * @param[in] raw_out: The output data of raw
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
static int hsm_provider_pkey_ec_convert_rs_to_bin(const BIGNUM* bn_r, const BIGNUM* bn_s,
															int r_len, int s_len, uint8_t *raw_out)
{
	int pad_len;
	int r_num_bytes;
	int s_num_bytes;
	int ret;

	r_num_bytes = BN_num_bytes(bn_r);
	s_num_bytes = BN_num_bytes(bn_s);

	/* r: padding zero to satisfy hsm ecdsa length */
	pad_len = r_len - r_num_bytes;
	if (pad_len < 0) {
		Log_Error("check bignum r len error %d %d\n", r_len, r_num_bytes);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (BN_bn2bin(bn_r, raw_out + pad_len) < 0) {
		Log_Error("convert bignum r to bin fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	/* s: padding zero to satisfy hsm ecdsa length */
	pad_len = s_len - s_num_bytes;
	if (pad_len < 0) {
		Log_Error("check bignum s len error %d %d\n", s_len, s_num_bytes);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (BN_bn2bin(bn_s, raw_out + r_len + pad_len) < 0) {
		Log_Error("convert bignum s to bin fail\n");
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
 * @brief Sm2 convert sig to_bin
 *
 * @param[in] der_sig: der signature
 * @param[in] r_len: The length of r_len
 * @param[in] s_len: The length of s_len
 * @param[in] raw_out: The output data of raw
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
static int hsm_provider_pkey_ec_convert_sig_to_bin(const ECDSA_SIG *der_sig, int r_len,
															int s_len, uint8_t *raw_out)
{
	const BIGNUM* bn_r = NULL;
	const BIGNUM* bn_s = NULL;
	int ret;

	if (der_sig == NULL || raw_out == NULL) {
		Log_Error("null parameter %p %p\n", der_sig, raw_out);
		return -1;
	}

	bn_r = ECDSA_SIG_get0_r(der_sig);
	if (bn_r == NULL) {
		Log_Error("failed to get bignum r\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	bn_s = ECDSA_SIG_get0_s(der_sig);
	if (bn_s == NULL) {
		Log_Error("failed to get bignum s\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = hsm_provider_pkey_ec_convert_rs_to_bin(bn_r, bn_s, r_len, s_len, raw_out);

err1:
	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 decode signature
 *
 * @param[in] nid: The nid of sm2
 * @param[in] der_in: The data of der_in
 * @param[in] der_in_length: The length of der_in
 * @param[in] raw_out: The data of raw_out
 * @param[in] raw_out_length: The length of raw_out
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
static int hsm_provider_pkey_ec_decode_signature(int nid, const uint8_t *der_in, size_t der_in_length,
			  								   uint8_t *raw_out, size_t *raw_out_length)
{
	ECDSA_SIG* ec_signature = NULL;
	int r_len;
	int s_len;
	int out_len;
	int ret;

	if (der_in == NULL || der_in_length == 0U || raw_out == NULL || raw_out_length == NULL) {
		Log_Error("null parameter %p %ld %p %p\n", der_in, der_in_length, raw_out, raw_out_length);
		return -1;
	}

	ret = hsm_provider_pkey_ec_check_len(nid, raw_out_length, &r_len, &s_len);
	if (ret) {
		Log_Error("fail to get r or s len\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	out_len = r_len + s_len;

	ret = hsm_provider_pkey_ec_get_der_data(&ec_signature, der_in, der_in_length);
	if (ret != 1) {
		Log_Error("d2i_ECDSA_SIG fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	OPENSSL_cleanse(raw_out, *raw_out_length);

	ret = hsm_provider_pkey_ec_convert_sig_to_bin(ec_signature, r_len, s_len, raw_out);
	if (ret != 1) {
		Log_Error("failed to convert r or s bignum to bin\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	*raw_out_length = (size_t)out_len;
	ret = 1;

err1:
	if (ec_signature != NULL) {
		ECDSA_SIG_free(ec_signature);
		ec_signature = NULL;
	}

	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 verify
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] sig: The data of sig
 * @param[in] siglen: The length of sig data
 * @param[in] tbs: The data of tbs
 * @param[in] tbslen: The length of tbs data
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
static int hsm_provider_pkey_ec_verify(void *vpsm2ctx,
                                      const unsigned char *sig, size_t siglen,
                                      const unsigned char *tbs, size_t tbslen)
{
	hsm_asym_sm2 *hsm_sm2;
	struct hb_akcipher_params akcipher_param;
    uint8_t signature_bin[HSM_SM2_MAX_SIGNATURE_LENGTH] = { 0 };
    size_t signature_bin_length = HSM_SM2_MAX_SIGNATURE_LENGTH;
	int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *actx = (PROV_SM2_CTX *)vpsm2ctx;

    ret = hsm_sm2_signverify_pre_init(actx);
    if (1 != ret) {
        Log_Error("[%s:%d] sm2 verify pre init failed\n", __func__, __LINE__);
        return 0;
    }

    hsm_sm2 = &actx->hsm_sm2;
	hsm_provider_pkey_ec_set_params(&akcipher_param, hsm_sm2);
	ret = hsm_provider_pkey_ec_decode_signature(hsm_sm2->nid, sig, siglen, signature_bin, &signature_bin_length);
	if (ret != 1) {
		Log_Error("convert ecc signature to raw fail\n");
		return 0;
	}

	ret = (int)hb_akcipher_verify(&hsm_sm2->context, &akcipher_param, tbs, tbslen, signature_bin, signature_bin_length);
	if (ret) {
		Log_Error("ecc verify fail with error code 0x%x\n", ret);
		return 0;
	}
	ret = 1;

	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 verify
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] sig: The data of sig
 * @param[in] siglen: The length of sig data
 * @param[in] tbs: The data of tbs
 * @param[in] tbslen: The length of tbs data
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
static int sm2_verify(void *vpsm2ctx, const unsigned char *sig, size_t siglen,
                      const unsigned char *tbs, size_t tbslen)
{
    int ret = 0;

    if (vpsm2ctx == NULL || sig == NULL || siglen == 0U || tbs == NULL || tbslen == 0U) {
		Log_Error("null parameter %p %p %ld %p %ld\n", vpsm2ctx, sig, siglen, tbs, tbslen);
		return 0;
	}

    ret = hsm_provider_pkey_ec_verify(vpsm2ctx, sig, siglen, tbs, tbslen);
    if (0 == ret) {
        Log_Error("[%s:%d] sm2 verify fail\n", __func__, __LINE__);
        return 0;
    }
    hsm_provider_pkey_sm2_cleanup(vpsm2ctx);

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 digest verify
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] sig: The data of sig
 * @param[in] siglen: The length of sig data
 * @param[in] tbs: The data of tbs
 * @param[in] tbslen: The length of tbs data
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
static int sm2_digest_verify(void *vpsm2ctx, const unsigned char *sig, size_t siglen,
                      const unsigned char *tbs, size_t tbslen)
{
#if 0
    return sm2_verify(vpsm2ctx, sig, siglen, tbs, tbslen);
#else
    int ret;
    unsigned char digest[64] = {0};
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    unsigned int dLen = sizeof(digest);
	hsm_asym_sm2 *hsm_sm2;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *actx = (PROV_SM2_CTX *)vpsm2ctx;

    if (vpsm2ctx == NULL || sig == NULL || siglen == 0U || tbs == NULL || tbslen == 0U) {
		Log_Error("null parameter %p %p %ld %p %ld\n", vpsm2ctx, sig, siglen, tbs, tbslen);
		return 0;
	}

    hsm_sm2 = &actx->hsm_sm2;
    ret = EVP_Digest(tbs, tbslen, digest, &dLen, hsm_sm2->md, NULL);
    if (ret != 1) {
        Log_Error("[%s:%d] digest final fail 0x%x\n", __func__, __LINE__, ret);
        return 0;
    }

    ret = hsm_provider_pkey_ec_verify(vpsm2ctx, sig, siglen, digest, dLen);
    if (0 == ret) {
        Log_Error("[%s:%d] sm2 digest verify fail\n", __func__, __LINE__);
        return 0;
    }

    hsm_provider_pkey_sm2_cleanup(vpsm2ctx);

    return 1;
#endif
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 digest sign/verify update
 *
 * @param[in] vpsm2ctx: The context of new ecdsa
 * @param[in] data: The update data
 * @param[in] datalen: The Update length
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
static int sm2_digest_signverify_update(void *vpsm2ctx,
                                        const unsigned char *data,
                                        size_t datalen)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *ctx = (PROV_SM2_CTX *)vpsm2ctx;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (data == NULL || datalen == 0) {
		Log_Error("[%s:%d] null parameter %p %p %ld\n", __func__, __LINE__, vpsm2ctx, data, datalen);
        return 0;
    }

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ctx->data = OPENSSL_malloc(datalen);
    if (NULL == ctx->data) {
		Log_Error("[%s:%d] malloc ctx data failed\n", __func__, __LINE__);
        return 0;
    }
    //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
    memcpy(ctx->data, data, datalen);
    ctx->data_len = datalen;

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 digest sign init
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] mdname: The dgname object
 * @param[in] vsm2: he context of new sm2 key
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
static int sm2_digest_sign_init(void *vpsm2ctx, const char *mdname,
                                void *vsm2, const OSSL_PARAM params[])
{
    int ret = 0;

    ret = hsm_provider_pkey_ec_signverify_init(vpsm2ctx, mdname, vsm2, params, EN_MODE_SIGN);
    if (0 == ret) {
        Log_Error("[%s:%d] sm2 sign init fail\n" ,__func__, __LINE__);
        return 0;
    }
   	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 cleanup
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

	if (hsm_sm2->sm2_ctx.id != NULL) {
    	OPENSSL_free(hsm_sm2->sm2_ctx.id);
        hsm_sm2->sm2_ctx.id = NULL;
	}

    if (hsm_sm2->md != NULL) {
        EVP_MD_free(hsm_sm2->md);
        hsm_sm2->md = NULL;
    }

	hsm_sm2->keyid = -1;

	return;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 digest sign final
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] sig: The data of output
 * @param[in] siglen: The length of output data
 * @param[in] sigsize: The length of output data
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
static int sm2_digest_sign_final(void *vpsm2ctx, unsigned char *sig,
                                 size_t *siglen, size_t sigsize)
{
    int ret = 0;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *ctx = (PROV_SM2_CTX *)vpsm2ctx;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ret = sm2_digest_sign(ctx, sig, siglen, sigsize, ctx->data, ctx->data_len);
    if (ret == 1 && sig == NULL) {
        return ret;
    }

    if (ctx->data != NULL) {
        OPENSSL_free(ctx->data);
        ctx->data = NULL;
        ctx->data_len = 0;
    }

    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 digest verify init
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] mdname: The dgname object
 * @param[in] vsm2: he context of new sm2 key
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
static int sm2_digest_verify_init(void *vpsm2ctx, const char *mdname,
                                  void *vsm2, const OSSL_PARAM params[])
{
    int ret = 0;

    ret = hsm_provider_pkey_ec_signverify_init(vpsm2ctx, mdname, vsm2, params, EN_MODE_VERIFY);
    if (0 == ret) {
        Log_Error("[%s:%d] sm2 sign init fail\n" ,__func__, __LINE__);
        return 0;
    }
   	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 digest verify final
 *
 * @param[in] vpsm2ctx: The context of new sm2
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
static int sm2_digest_verify_final(void *vpsm2ctx, const unsigned char *sig,
                            size_t siglen)
{
    int ret = 0;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *ctx = (PROV_SM2_CTX *)vpsm2ctx;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ret = sm2_digest_verify(ctx, sig, siglen, ctx->data, ctx->data_len);

    if (ctx->data != NULL) {
        OPENSSL_free(ctx->data);
        ctx->data = NULL;
        ctx->data_len = 0;
    }

    return ret;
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
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (srcctx->hsm_sm2.sm2_ctx.id_len > 0) {
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        dstctx->hsm_sm2.sm2_ctx.id = OPENSSL_malloc(srcctx->hsm_sm2.sm2_ctx.id_len);
        if (dstctx->hsm_sm2.sm2_ctx.id == NULL) {
            OPENSSL_free(dstctx);
            Log_Error("[%s:%d] malloc sm2 id failed\n", __func__, __LINE__);
            //coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
            return NULL;
        }
        memcpy(dstctx->hsm_sm2.sm2_ctx.id, srcctx->hsm_sm2.sm2_ctx.id, srcctx->hsm_sm2.sm2_ctx.id_len);
        dstctx->hsm_sm2.sm2_ctx.id_len = srcctx->hsm_sm2.sm2_ctx.id_len;
    }


    return dstctx;
}

static int sm2_get_ctx_params(void *vpsm2ctx, OSSL_PARAM *params)
{
    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_gettable_ctx_params[] = {
    OSSL_PARAM_octet_string(OSSL_SIGNATURE_PARAM_ALGORITHM_ID, NULL, 0),
    OSSL_PARAM_utf8_string(OSSL_SIGNATURE_PARAM_DIGEST, NULL, 0),
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 gettable ctx params
 *
 * @param[in] vpsm2ctx: The context of new sm2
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
static const OSSL_PARAM settable_ctx_params[] = {
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_UID, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_DIGEST, NULL, 0),
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 settable ctx params
 *
 * @param[in] vpsm2ctx: The context of new sm2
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
static const OSSL_PARAM *sm2_settable_ctx_params(void *vpsm2ctx,
                                                 ossl_unused void *provctx)
{
    return settable_ctx_params;
}

static int sm2_get_ctx_md_params(void *vpsm2ctx, OSSL_PARAM *params)
{
    return 1;
}

static const OSSL_PARAM *sm2_gettable_ctx_md_params(void *vpsm2ctx)
{
    return NULL;
}

static int sm2_set_ctx_md_params(void *vpsm2ctx, const OSSL_PARAM params[])
{
    return 1;
}

static const OSSL_PARAM *sm2_settable_ctx_md_params(void *vpsm2ctx)
{
    return NULL;
}

const OSSL_DISPATCH ossl_sm2_signature_functions[] = {
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_NEWCTX, (void (*)(void))sm2_newctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_SIGN_INIT, (void (*)(void))sm2_sign_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_SIGN, (void (*)(void))sm2_sign },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_VERIFY_INIT, (void (*)(void))sm2_verify_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_VERIFY, (void (*)(void))sm2_verify },
    { OSSL_FUNC_SIGNATURE_VERIFY_RECOVER_INIT,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_verify_recover_init },
    { OSSL_FUNC_SIGNATURE_VERIFY_RECOVER,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_verify_recover },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_INIT,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_digest_sign_init },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_UPDATE,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_digest_signverify_update },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_FINAL,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_digest_sign_final },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_digest_sign },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY_INIT,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_digest_verify_init },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY_UPDATE,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_digest_signverify_update },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY_FINAL,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_digest_verify_final },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_digest_verify },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_FREECTX, (void (*)(void))sm2_freectx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_DUPCTX, (void (*)(void))sm2_dupctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_GET_CTX_PARAMS, (void (*)(void))sm2_get_ctx_params },
    { OSSL_FUNC_SIGNATURE_GETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_gettable_ctx_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_SET_CTX_PARAMS, (void (*)(void))sm2_set_ctx_params },
    { OSSL_FUNC_SIGNATURE_SETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_settable_ctx_params },
    { OSSL_FUNC_SIGNATURE_GET_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_get_ctx_md_params },
    { OSSL_FUNC_SIGNATURE_GETTABLE_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_gettable_ctx_md_params },
    { OSSL_FUNC_SIGNATURE_SET_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_set_ctx_md_params },
    { OSSL_FUNC_SIGNATURE_SETTABLE_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_settable_ctx_md_params },
    { 0, NULL }
};
