/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_pkey_ecx.h"
#include "hsm_provider_pkey_kmgmt.h"

#define eddsa_DEFAULT_DIGEST_NAME OSSL_DIGEST_NAME_SHA1

static OSSL_FUNC_signature_newctx_fn eddsa_newctx;
static OSSL_FUNC_signature_sign_init_fn eddsa_sign_init;
static OSSL_FUNC_signature_verify_init_fn eddsa_verify_init;
static OSSL_FUNC_signature_verify_recover_init_fn eddsa_verify_recover_init;
static OSSL_FUNC_signature_sign_fn eddsa_sign;
static OSSL_FUNC_signature_verify_fn eddsa_verify;
static OSSL_FUNC_signature_verify_recover_fn eddsa_verify_recover;
static OSSL_FUNC_signature_digest_sign_init_fn eddsa_digest_sign_init;
static OSSL_FUNC_signature_digest_sign_update_fn eddsa_digest_sign_update;
static OSSL_FUNC_signature_digest_sign_final_fn eddsa_digest_sign_final;
static OSSL_FUNC_signature_digest_sign_fn eddsa_digest_sign;
static OSSL_FUNC_signature_digest_verify_init_fn eddsa_digest_verify_init;
static OSSL_FUNC_signature_digest_verify_update_fn eddsa_digest_verify_update;
static OSSL_FUNC_signature_digest_verify_final_fn eddsa_digest_verify_final;
static OSSL_FUNC_signature_digest_verify_fn eddsa_digest_verify;
static OSSL_FUNC_signature_freectx_fn eddsa_freectx;
static OSSL_FUNC_signature_dupctx_fn eddsa_dupctx;
static OSSL_FUNC_signature_get_ctx_params_fn eddsa_get_ctx_params;
static OSSL_FUNC_signature_gettable_ctx_params_fn eddsa_gettable_ctx_params;
static OSSL_FUNC_signature_set_ctx_params_fn eddsa_set_ctx_params;
static OSSL_FUNC_signature_settable_ctx_params_fn eddsa_settable_ctx_params;
static OSSL_FUNC_signature_get_ctx_md_params_fn eddsa_get_ctx_md_params;
static OSSL_FUNC_signature_gettable_ctx_md_params_fn eddsa_gettable_ctx_md_params;
static OSSL_FUNC_signature_set_ctx_md_params_fn eddsa_set_ctx_md_params;
static OSSL_FUNC_signature_settable_ctx_md_params_fn eddsa_settable_ctx_md_params;

static void eddsa_digest_signverify_final(void *vctx);

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc eddsa new context
 *
 * @param[in] provctx: The context of new eddsa
 * @param[in] propq:  The context of new eddsa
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
static void *eddsa_newctx(void *provctx, const char *propq)
{
    PROV_EDDSA_CTX *peddsactx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    peddsactx = OPENSSL_zalloc(sizeof(PROV_EDDSA_CTX));
    if (peddsactx == NULL) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        ERR_raise(ERR_LIB_PROV, ERR_R_MALLOC_FAILURE);
        return NULL;
    }

    return peddsactx;
}

static int eddsa_sign_init(void *vctx, void *veddsa, const OSSL_PARAM params[])
{
    Log_Error("[%s:%d] eddsa sign init do nothing\n", __func__, __LINE__);
    return 1;
}

static int eddsa_sign(void *vctx, unsigned char *sig, size_t *siglen,
                    size_t sigsize, const unsigned char *tbs, size_t tbslen)
{
    Log_Error("[%s:%d] eddas sign do nothing\n", __func__, __LINE__);
    return 1;
}

static int eddsa_verify_recover_init(void *vctx, void *veddsa,
                                   const OSSL_PARAM params[])
{
    Log_Error("[%s:%d] eddsa verify recover init do nothing\n", __func__, __LINE__);
    return 1;
}

static int eddsa_verify_recover(void *vctx,
                              unsigned char *rout,
                              size_t *routlen,
                              size_t routsize,
                              const unsigned char *sig,
                              size_t siglen)
{
    Log_Error("[%s:%d] eddsa verify recover do nothing\n", __func__, __LINE__);
    return 1;
}

static int eddsa_verify_init(void *vctx, void *veddsa,
                           const OSSL_PARAM params[])
{
    Log_Error("[%s:%d] eddsa verify init do nothing\n", __func__, __LINE__);
    return 1;
}

static int eddsa_verify(void *vctx, const unsigned char *sig, size_t siglen,
                      const unsigned char *tbs, size_t tbslen)
{
    Log_Error("[%s:%d] eddsa verify do nothing\n", __func__, __LINE__);
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Eddsa digest sign/verify init
 *
 * @param[in] hsm_ecx: The context of new eddsa
 * @param[in] mode: sign/verify mode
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
static int hsm_provider_pkey_ecx_digestsignverify_init(hsm_asym_ecx *hsm_ecx, uint32_t mode)
{
	hb_akcipher_config akcipher_config;
    key_serial_t keyid;
	int ret;
    uint32_t algo;

    if ((hsm_ecx->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
        keyid = hsm_ecx->keyid;
        algo = hsm_ecx->algo;

        memset(&akcipher_config, 0, sizeof(akcipher_config));
        akcipher_config.key = (uint8_t *)&keyid;
        akcipher_config.keylen = (uint32_t)sizeof(keyid);
        akcipher_config.mode = mode;
        akcipher_config.algo = algo;

        ret = (int)hb_akcipher_init(&hsm_ecx->context, &akcipher_config);
        if (ret) {
            Log_Error("[%s:%d] init ecx sign fail with error code 0x%x\n", __func__, __LINE__, ret);
            return -1;
        }
    }

	hsm_ecx->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Eddsa digest sign
 *
 * @param[in] hsm_ecx:  The context of new eddsa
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
static int hsm_provider_pkey_ecx_digestsign_r(hsm_asym_ecx *hsm_ecx, unsigned char *sig,
													size_t *siglen, const unsigned char *tbs, size_t tbslen)
{
	struct hb_akcipher_params akcipher_param;
	struct eddsa_param_t *eddsa_param;
	struct hb_asym_eddsa_ctx *eddsa_ctx;
	int ret;

	eddsa_param = &akcipher_param.param_type.eddsa;
	eddsa_ctx = &hsm_ecx->eddsa_ctx;

	memset(&akcipher_param, 0, sizeof(akcipher_param));
	akcipher_param.algo = hsm_ecx->algo;
	eddsa_param->prehash_flag = eddsa_ctx->ph_flag;
	eddsa_param->ctx = eddsa_ctx->eddsa_context;
	eddsa_param->ctx_len = eddsa_ctx->eddsa_context_len;

	ret = (int)hb_akcipher_sign(&hsm_ecx->context, &akcipher_param, tbs, (uint32_t)tbslen, sig, siglen);
	if (ret) {
		Log_Error("[%s:%d] ecx sign fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Eddsa digest sign
 *
 * @param[in] vctx: The context of new eddsa
 * @param[in] sigret: The data of sig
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
static int eddsa_digest_sign(void *vctx, unsigned char *sigret,
                        size_t *siglen, size_t sigsize,
                        const unsigned char *tbs, size_t tbslen)
{
    int ret = 0;
    hsm_asym_ecx *hsm_ecx;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_EDDSA_CTX *actx = (PROV_EDDSA_CTX *)vctx;

	if (vctx == NULL || siglen == NULL || tbslen == 0U) {
		Log_Error("[%s:%d] null parameter %p %p %ld\n", __func__, __LINE__, vctx, siglen, tbslen);
		return -1;
	}

    if (sigret == NULL && siglen != NULL) {
        *siglen = actx->sigmax;
        return 1;
    }

    hsm_ecx = &actx->hsm_ecx;
    ret = hsm_provider_pkey_ecx_digestsignverify_init(hsm_ecx, actx->mode);
	if (ret != 1) {
		Log_Error("[%s:%d] init ecx sign fail with error code 0x%x\n", __func__, __LINE__, ret);
		return 0;
	}

	ret = hsm_provider_pkey_ecx_digestsign_r(hsm_ecx, sigret, siglen, tbs, tbslen);
    if (1 != ret) {
        Log_Error("[%s:%d] eddsa digest sign final failed\n", __func__, __LINE__);
        return 0;
    }
    eddsa_digest_signverify_final(vctx);

    return ret;
}

static int eddsa_digest_sign_update(void *vctx,
                                        const unsigned char *data,
                                        size_t datalen)
{
    Log_Error("[%s:%d] eddsa digest sign update do nothing\n", __func__, __LINE__);
    return 0;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Eddsa digest verify
 *
 * @param[in] hsm_ecx:  The context of new eddsa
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
static int hsm_provider_pkey_ecx_digestverify_r(hsm_asym_ecx *hsm_ecx, const unsigned char *sig,
													size_t siglen, const unsigned char *tbs, size_t tbslen)
{
	struct hb_akcipher_params akcipher_param;
	struct eddsa_param_t *eddsa_param;
	struct hb_asym_eddsa_ctx *eddsa_ctx;
	int ret;

	eddsa_param = &akcipher_param.param_type.eddsa;
	eddsa_ctx = &hsm_ecx->eddsa_ctx;

	memset(&akcipher_param, 0, sizeof(akcipher_param));
	akcipher_param.algo = hsm_ecx->algo;
	eddsa_param->prehash_flag = eddsa_ctx->ph_flag;
	eddsa_param->ctx = eddsa_ctx->eddsa_context;
	eddsa_param->ctx_len = eddsa_ctx->eddsa_context_len;

	ret = (int)hb_akcipher_verify(&hsm_ecx->context, &akcipher_param, tbs, tbslen, sig, siglen);
	if (ret) {
		Log_Error("[%s:%d] ecx verify fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Eddsa digest verify
 *
 * @param[in] vctx: The context of new eddsa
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
static int eddsa_digest_verify(void *vctx, const unsigned char *sig,
                          size_t siglen, const unsigned char *tbs,
                          size_t tbslen)
{
    int ret = 0;
    hsm_asym_ecx *hsm_ecx;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_EDDSA_CTX *actx = (PROV_EDDSA_CTX *)vctx;

	if (actx == NULL || sig == NULL || siglen == 0U || tbs == NULL || tbslen == 0U) {
		Log_Error("[%s:%d] null parameter %p %p %ld %p %ld\n",
                __func__, __LINE__, actx, sig, siglen, tbs, tbslen);
		return -1;
	}

    hsm_ecx = &actx->hsm_ecx;
    ret = hsm_provider_pkey_ecx_digestsignverify_init(hsm_ecx, actx->mode);
	if (ret != 1) {
		Log_Error("[%s:%d] init ecx sign fail with error code 0x%x\n", __func__, __LINE__, ret);
		return 0;
	}

	ret = hsm_provider_pkey_ecx_digestverify_r(hsm_ecx, sig, siglen, tbs, tbslen);
    if (1 != ret) {
        Log_Error("[%s:%d] eddsa digest sign final failed\n", __func__, __LINE__);
        return 0;
    }
    eddsa_digest_signverify_final(vctx);

    return ret;

}

static int eddsa_digest_verify_update(void *vctx,
                                        const unsigned char *data,
                                        size_t datalen)
{
    Log_Error("[%s:%d] eddsa digest verify update do nothing\n", __func__, __LINE__);
    return 0;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get the algo from gpname object
 *
 * @param[in] gpname: The gpname object
 * @param[in] algo: The algo of eddsa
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
static int get_algo_from_gpname(const char *gpname, uint32_t *algo, size_t *sigmax)
{
    int ret;

    if (memcmp(gpname, HSM_PROVIDER_EDDSA_ED25519, strlen(HSM_PROVIDER_EDDSA_ED25519)) == 0) {
        *algo = TA_ALGO_ED25519;
        *sigmax = HSM_ED25519_MAX_SIGNATURE_LENGTH;
        ret = 1;
    } else if (memcmp(gpname, HSM_PROVIDER_EDDSA_ED448, strlen(HSM_PROVIDER_EDDSA_ED448)) == 0) {
        *algo = TA_ALGO_ED448;
        *sigmax = HSM_ED448_MAX_SIGNATURE_LENGTH;
        ret = 1;
    } else {
        Log_Error("[%s:%d] Not support %s\n", __func__, __LINE__, gpname);
        ret = 0;
    }

    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Eddsa context init
 *
 * @param[in] hsm_ecx: The context of new eddsa
 * @param[in] key: The eddsa key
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
static int hsm_ecx_context_init(hsm_asym_ecx *hsm_ecx, HSM_ECX_KEY *key)
{
    hsm_ecx->keyid = key->hsm_ecx.keyid;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (key->hsm_ecx.eddsa_ctx.eddsa_context_len > 0) {
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        hsm_ecx->eddsa_ctx.eddsa_context = OPENSSL_malloc((size_t)key->hsm_ecx.eddsa_ctx.eddsa_context_len);
		if (hsm_ecx->eddsa_ctx.eddsa_context == NULL) {
			Log_Error("[%s:%d] malloc len %d context buffer fail\n",
                    __func__, __LINE__, key->hsm_ecx.eddsa_ctx.eddsa_context_len);
			return 0;
		}
	    memcpy(hsm_ecx->eddsa_ctx.eddsa_context, key->hsm_ecx.eddsa_ctx.eddsa_context,
            key->hsm_ecx.eddsa_ctx.eddsa_context_len);
        hsm_ecx->eddsa_ctx.eddsa_context_len = key->hsm_ecx.eddsa_ctx.eddsa_context_len;
    }
    hsm_ecx->eddsa_ctx.ph_flag = key->hsm_ecx.eddsa_ctx.ph_flag;
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecx deal params
 *
 * @param[in] actx: The context of new eddsa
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
static int ecx_deal_params(PROV_EDDSA_CTX *actx, const OSSL_PARAM params[])
{
    const OSSL_PARAM *p;
    size_t max_len = 1024;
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
	    memcpy(&actx->hsm_ecx.keyid, vp, sz);
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_PKEY_PARAM_GROUP_NAME);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        memset(actx->group_name, 0, sizeof(actx->group_name));
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(actx->group_name, vp, sz);
        free_vp(&vp);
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
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_EDDSA_CONTEXT);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (sz > 0) {
            if (actx->hsm_ecx.eddsa_ctx.eddsa_context != NULL) {
                OPENSSL_free(actx->hsm_ecx.eddsa_ctx.eddsa_context);
                actx->hsm_ecx.eddsa_ctx.eddsa_context = NULL;
                actx->hsm_ecx.eddsa_ctx.eddsa_context_len = 0;
	        }
            //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
            actx->hsm_ecx.eddsa_ctx.eddsa_context = OPENSSL_malloc(sz);
            if (actx->hsm_ecx.eddsa_ctx.eddsa_context == NULL) {
                Log_Error("[%s:%d] malloc sm2 initiator_id failed\n", __func__, __LINE__);
                return 0;
            }
            //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
            memcpy(actx->hsm_ecx.eddsa_ctx.eddsa_context, vp, sz);
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            actx->hsm_ecx.eddsa_ctx.eddsa_context_len = sz;
            free_vp(&vp);
        }
    }
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_EDDSA_PHFLAG);
    if (p != NULL) {
        size_t ph_flag;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_size_t(p, &ph_flag)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0    ;
        }
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
        actx->hsm_ecx.eddsa_ctx.ph_flag = ph_flag;
    }

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Eddsa digest sign pre init
 *
 * @param[in] vctx: The context of new eddsa
 * @param[in] mdname: The dgname object
 * @param[in] vedkey: the eddsa key
 * @param[in] params: The input params
 * @param[in] mode: eddsa digest sign mode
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
static int eddsa_digest_sign_pre_init(void *vctx, const char *mdname,
                                void *vedkey, const OSSL_PARAM params[],
                                uint32_t mode)
{
    int ret;
	uint32_t algo;
    hsm_asym_ecx *hsm_ecx;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_EDDSA_CTX *actx = (PROV_EDDSA_CTX *)vctx;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_ECX_KEY *hsm_ecx_key = (HSM_ECX_KEY *)vedkey;

    if (1 == hsm_ecx_key->gname_set) {
        memcpy(actx->group_name, hsm_ecx_key->group_name, sizeof(actx->group_name));
    }

    hsm_ecx = &actx->hsm_ecx;
    ret = hsm_ecx_context_init(hsm_ecx, hsm_ecx_key);
	if (ret != 1) {
		Log_Error("[%s:%d] init hsm ecx init fail with error code 0x%x\n", __func__, __LINE__, ret);
		return 0;
	}

    ret = ecx_deal_params(actx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] ecx deal params failed\n", __func__, __LINE__);
        return 0;
    }

    ret = get_algo_from_gpname((const char *)actx->group_name, &algo, &actx->sigmax);
    if (ret <= 0) {
        Log_Error("[%s,%d] get algo failed\n", __func__, __LINE__);
        return 0;
    }
    hsm_ecx->algo = algo;
    actx->mode = mode;

    return 1;
}


/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Eddsa digest sign init
 *
 * @param[in] vctx: The context of new eddsa
 * @param[in] mdname: The dgname object
 * @param[in] vedkey: the eddsa key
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
static int eddsa_digest_sign_init(void *vctx, const char *mdname,
                                void *vedkey, const OSSL_PARAM params[])
{
    return eddsa_digest_sign_pre_init(vctx, mdname, vedkey, params, EN_MODE_SIGN);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Eddsa digest sign/verify final
 *
 * @param[in] vctx: The context of new eddsa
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
static void eddsa_digest_signverify_final(void *vctx)
{
    hsm_asym_ecx *hsm_ecx;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_EDDSA_CTX *actx = (PROV_EDDSA_CTX *)vctx;

    hsm_ecx = &actx->hsm_ecx;

	if ((hsm_ecx->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) != 0U) {
		hb_akcipher_destroy(&hsm_ecx->context);
		hsm_ecx->flag = 0;
	}

	hsm_ecx->keyid = -1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Eddsa digest sign final
 *
 * @param[in] vctx: The context of new eddsa
 * @param[in] sig: The data of sig
 * @param[in] siglen: The length of sig data
 * @param[in] sigsize: The length of sig data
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
static int eddsa_digest_sign_final(void *vctx, unsigned char *sig,
                                 size_t *siglen, size_t sigsize)
{
    eddsa_digest_signverify_final(vctx);
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Eddsa digest verify init
 *
 * @param[in] vctx: The context of new eddsa
 * @param[in] mdname: The dgname object
 * @param[in] vedkey: the eddsa key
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
static int eddsa_digest_verify_init(void *vctx, const char *mdname,
                                  void *vedkey, const OSSL_PARAM params[])
{
    return eddsa_digest_sign_pre_init(vctx, mdname, vedkey, params, EN_MODE_VERIFY);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Eddsa digest verify final
 *
 * @param[in] vctx: The context of new eddsa
 * @param[in] sig: The data of sig
 * @param[in] siglen: The length of sig data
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
static int eddsa_digest_verify_final(void *vctx, const unsigned char *sig,
                            size_t siglen)
{
    eddsa_digest_signverify_final(vctx);
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free eddsa context
 *
 * @param[in] vctx: The context of new eddsa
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
static void eddsa_freectx(void *vctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_EDDSA_CTX *actx = (PROV_EDDSA_CTX *)vctx;

    if (NULL != actx->hsm_ecx.eddsa_ctx.eddsa_context) {
        OPENSSL_free(actx->hsm_ecx.eddsa_ctx.eddsa_context);
        actx->hsm_ecx.eddsa_ctx.eddsa_context = NULL;
    }

    OPENSSL_free(actx);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Eddsa context dupctx
 *
 * @param[in] vctx: The context of new eddsa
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
static void *eddsa_dupctx(void *vctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_EDDSA_CTX *srcctx = (PROV_EDDSA_CTX *)vctx;
    PROV_EDDSA_CTX *dstctx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    dstctx = OPENSSL_zalloc(sizeof(*srcctx));
    if (dstctx == NULL) {
        return NULL;
    }
    memcpy(dstctx, srcctx, sizeof(*srcctx));

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (srcctx->hsm_ecx.eddsa_ctx.eddsa_context_len > 0) {
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        dstctx->hsm_ecx.eddsa_ctx.eddsa_context = OPENSSL_malloc((size_t)srcctx->hsm_ecx.eddsa_ctx.eddsa_context_len);
        if (dstctx->hsm_ecx.eddsa_ctx.eddsa_context == NULL) {
            OPENSSL_free(dstctx);
            Log_Error("[%s:%d] malloc len %d context buffer fail\n",
                    __func__, __LINE__, srcctx->hsm_ecx.eddsa_ctx.eddsa_context_len);
            //coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
            return NULL;
        }
        memcpy(dstctx->hsm_ecx.eddsa_ctx.eddsa_context, srcctx->hsm_ecx.eddsa_ctx.eddsa_context,
            srcctx->hsm_ecx.eddsa_ctx.eddsa_context_len);
        dstctx->hsm_ecx.eddsa_ctx.eddsa_context_len = srcctx->hsm_ecx.eddsa_ctx.eddsa_context_len;
    }

    return dstctx;
}

static int eddsa_get_ctx_params(void *vctx, OSSL_PARAM *params)
{
    /* do nothing*/
    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_gettable_ctx_params[] = {
    OSSL_PARAM_END
};

static const OSSL_PARAM *eddsa_gettable_ctx_params(ossl_unused void *vctx,
                                                 ossl_unused void *provctx)
{
    return known_gettable_ctx_params;
}

static int eddsa_set_ctx_params(void *vctx, const OSSL_PARAM params[])
{
    int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_EDDSA_CTX *actx = (PROV_EDDSA_CTX *)vctx;

    ret = ecx_deal_params(actx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] ecx deal params failed\n", __func__, __LINE__);
        return 0;
    }

    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM settable_ctx_params[] = {
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_GROUP_NAME, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_DIGEST, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_HSM_EDDSA_CONTEXT, NULL, 0),
    OSSL_PARAM_size_t(OSSL_HSM_EDDSA_PHFLAG, NULL),
    OSSL_PARAM_END
};

static const OSSL_PARAM *eddsa_settable_ctx_params(void *vctx,
                                                 ossl_unused void *provctx)
{
    return settable_ctx_params;
}

static int eddsa_get_ctx_md_params(void *vctx, OSSL_PARAM *params)
{
    Log_Error("[%s:%d] eddsa set ctx md params do nothing\n", __func__, __LINE__);
    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM gettable_ctx_md_params[] = {
    OSSL_PARAM_END
};

static const OSSL_PARAM *eddsa_gettable_ctx_md_params(void *vctx)
{
    Log_Error("[%s:%d] eddsa gettable ctx md params do nothing\n", __func__, __LINE__);
    return gettable_ctx_md_params;
}

static int eddsa_set_ctx_md_params(void *vctx, const OSSL_PARAM params[])
{
    Log_Error("[%s:%d] eddsa set ctx md params do nothing\n", __func__, __LINE__);
    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM settable_ctx_md_params[] = {
    OSSL_PARAM_END
};

static const OSSL_PARAM *eddsa_settable_ctx_md_params(void *vctx)
{
    Log_Error("[%s:%d] eddsa settable ctx md params do nothing\n", __func__, __LINE__);
    return settable_ctx_md_params;
}

const OSSL_DISPATCH ossl_eddsa_signature_functions[] = {
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_NEWCTX, (void (*)(void))eddsa_newctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_SIGN_INIT, (void (*)(void))eddsa_sign_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_SIGN, (void (*)(void))eddsa_sign },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_VERIFY_INIT, (void (*)(void))eddsa_verify_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_VERIFY, (void (*)(void))eddsa_verify },
    { OSSL_FUNC_SIGNATURE_VERIFY_RECOVER_INIT,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_verify_recover_init },
    { OSSL_FUNC_SIGNATURE_VERIFY_RECOVER,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_verify_recover },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_INIT,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_digest_sign_init },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_UPDATE,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_digest_sign_update },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_FINAL,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_digest_sign_final },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_digest_sign },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY_INIT,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_digest_verify_init },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY_UPDATE,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_digest_verify_update },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY_FINAL,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_digest_verify_final },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_digest_verify },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_FREECTX, (void (*)(void))eddsa_freectx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_DUPCTX, (void (*)(void))eddsa_dupctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_GET_CTX_PARAMS, (void (*)(void))eddsa_get_ctx_params },
    { OSSL_FUNC_SIGNATURE_GETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_gettable_ctx_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_SET_CTX_PARAMS, (void (*)(void))eddsa_set_ctx_params },
    { OSSL_FUNC_SIGNATURE_SETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_settable_ctx_params },
    { OSSL_FUNC_SIGNATURE_GET_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_get_ctx_md_params },
    { OSSL_FUNC_SIGNATURE_GETTABLE_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_gettable_ctx_md_params },
    { OSSL_FUNC_SIGNATURE_SET_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_set_ctx_md_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_SETTABLE_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))eddsa_settable_ctx_md_params },
    { 0, NULL }
};
