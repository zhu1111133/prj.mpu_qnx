/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_pkey_rsa.h"
#include "hsm_provider_pkey_kmgmt.h"

#define RSA_DEFAULT_DIGEST_NAME OSSL_DIGEST_NAME_SHA1

static OSSL_FUNC_signature_newctx_fn rsa_newctx;
static OSSL_FUNC_signature_sign_init_fn rsa_sign_init;
static OSSL_FUNC_signature_verify_init_fn rsa_verify_init;
static OSSL_FUNC_signature_verify_recover_init_fn rsa_verify_recover_init;
static OSSL_FUNC_signature_sign_fn rsa_sign;
static OSSL_FUNC_signature_verify_fn rsa_verify;
static OSSL_FUNC_signature_verify_recover_fn rsa_verify_recover;
static OSSL_FUNC_signature_digest_sign_init_fn rsa_digest_sign_init;
static OSSL_FUNC_signature_digest_sign_fn rsa_digest_sign;
static OSSL_FUNC_signature_digest_sign_update_fn rsa_digest_signverify_update;
static OSSL_FUNC_signature_digest_sign_final_fn rsa_digest_sign_final;
static OSSL_FUNC_signature_digest_verify_init_fn rsa_digest_verify_init;
static OSSL_FUNC_signature_digest_verify_fn rsa_digest_verify;
static OSSL_FUNC_signature_digest_verify_update_fn rsa_digest_signverify_update;
static OSSL_FUNC_signature_digest_verify_final_fn rsa_digest_verify_final;
static OSSL_FUNC_signature_freectx_fn rsa_freectx;
static OSSL_FUNC_signature_dupctx_fn rsa_dupctx;
static OSSL_FUNC_signature_get_ctx_params_fn rsa_get_ctx_params;
static OSSL_FUNC_signature_gettable_ctx_params_fn rsa_gettable_ctx_params;
static OSSL_FUNC_signature_set_ctx_params_fn rsa_set_ctx_params;
static OSSL_FUNC_signature_settable_ctx_params_fn rsa_settable_ctx_params;
static OSSL_FUNC_signature_get_ctx_md_params_fn rsa_get_ctx_md_params;
static OSSL_FUNC_signature_gettable_ctx_md_params_fn rsa_gettable_ctx_md_params;
static OSSL_FUNC_signature_set_ctx_md_params_fn rsa_set_ctx_md_params;
static OSSL_FUNC_signature_settable_ctx_md_params_fn rsa_settable_ctx_md_params;

static int hsm_provider_rsa_finish(void *vprsactx, unsigned char *sig,
                                 size_t *siglen);

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
struct hsm_rsa_algo_st rsa_algos[] = {
	{EVP_PKEY_OP_TYPE_CRYPT,	TA_ALGO_SHA256, RSA_PKCS1_PADDING,			TA_ALGO_RSAES_PKCS1_V1_5},
	{EVP_PKEY_OP_TYPE_CRYPT,	TA_ALGO_SHA256, RSA_PKCS1_OAEP_PADDING, 	TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA256},
	{EVP_PKEY_OP_TYPE_CRYPT,	TA_ALGO_SHA384, RSA_PKCS1_OAEP_PADDING, 	TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA384},
	{EVP_PKEY_OP_TYPE_CRYPT,	TA_ALGO_SHA512, RSA_PKCS1_OAEP_PADDING, 	TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA512},
	{EVP_PKEY_OP_TYPE_SIG,		TA_ALGO_SHA256, RSA_PKCS1_PADDING,			TA_ALGO_RSASSA_PKCS1_V1_5_SHA256},
	{EVP_PKEY_OP_TYPE_SIG,		TA_ALGO_SHA384, RSA_PKCS1_PADDING,			TA_ALGO_RSASSA_PKCS1_V1_5_SHA384},
	{EVP_PKEY_OP_TYPE_SIG,		TA_ALGO_SHA512, RSA_PKCS1_PADDING,			TA_ALGO_RSASSA_PKCS1_V1_5_SHA512},
	{EVP_PKEY_OP_TYPE_SIG,		TA_ALGO_SHA256, RSA_PKCS1_PSS_PADDING,		TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256},
	{EVP_PKEY_OP_TYPE_SIG,		TA_ALGO_SHA384, RSA_PKCS1_PSS_PADDING,		TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA384},
	{EVP_PKEY_OP_TYPE_SIG,		TA_ALGO_SHA512, RSA_PKCS1_PSS_PADDING,		TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA512},
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc rsa new context
 *
 * @param[in] provctx: The context of new rsa
 * @param[in] propq: The context of new rsa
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
static void *rsa_newctx(void *provctx, const char *propq)
{
    PROV_RSA_CTX *actx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    actx = OPENSSL_zalloc(sizeof(PROV_RSA_CTX));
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
 * @brief Get rsa algo type
 *
 * @param[in] op: The value of op
 * @param[in] md: evp hash
 * @param[in] padding: The value of padding
 * @param[in] hsm_algo: The algo of rsa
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
static int hsm_rsa_get_algo_type(int op, const EVP_MD *md, int padding, uint32_t *hsm_algo)
{
	int ret = -1;
	uint32_t hash_algo = 0;
	uint32_t i;
    const char *dgname;

	assert(md != NULL);
	assert(hsm_algo != NULL);

    dgname = EVP_MD_name(md);
	if (strcmp(dgname, "SHA2-256") == 0) {
		hash_algo = TA_ALGO_SHA256;
	} else if (strcmp(dgname, "SHA2-384") == 0) {
		hash_algo = TA_ALGO_SHA384;
	} else if (strcmp(dgname, "SHA2-512") == 0) {
		hash_algo = TA_ALGO_SHA512;
	} else {
		Log_Error("[%s:%d] unsupport md\n", __func__, __LINE__);
		return -1;
	}

    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for (i = 0; i < ARRAY_SIZE(rsa_algos); i++) {
		if ((((uint32_t)rsa_algos[i].opeartion & (uint32_t)op) != 0U) &&
			(rsa_algos[i].hash_algo == hash_algo) &&
			(rsa_algos[i].padding == padding)) {
			*hsm_algo = rsa_algos[i].hsm_algo;
			ret = 1;
			break;
		}
	}

	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa prepare operation
 *
 * @param[in] operation: the rsa operation
 * @param[in] hsm_rsa: The context of new rsa
 * @param[in] rsa_algo: The algo of rsa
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
int pkey_rsa_prepare(int operation, hsm_asym_rsa *hsm_rsa, uint32_t *rsa_algo)
{
	int ret;

	assert(hsm_rsa != NULL);
	assert(rsa_algo != NULL);

	if (hsm_rsa->md == NULL || hsm_rsa->pad_mode == 0) {
		Log_Error("[%s:%d] rsa md or pad mode not set %p %d\n",
                __func__, __LINE__, hsm_rsa->md, hsm_rsa->pad_mode);
		return 0;
	}

	ret = hsm_rsa_get_algo_type(operation, hsm_rsa->md, hsm_rsa->pad_mode, rsa_algo);
	if (ret != 1) {
		Log_Error("[%s:%d] get rsa hsm algo fail op %d pad_mode %d\n",
                __func__, __LINE__, operation, hsm_rsa->pad_mode);
		return 0;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa deal params
 *
 * @param[in] ctx: The context of new rsa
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int rsa_deal_params(PROV_RSA_CTX *ctx, const OSSL_PARAM params[])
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
	    memcpy(&ctx->hsm_rsa.keyid, vp, sz);
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_PKEY_PARAM_RSA_DIGEST);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(ctx->dgst, vp, sz);
        ctx->dgst_set = 1;
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_PKEY_PARAM_PAD_MODE);
    if (p != NULL) {
        int padmode;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_int(p, &padmode)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0    ;
        }
        ctx->hsm_rsa.pad_mode = padmode;
    }
    p = OSSL_PARAM_locate_const(params, OSSL_PKEY_PARAM_RSA_PSS_SALTLEN);
    if (p != NULL) {
        int saltlen;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_int(p, &saltlen)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0    ;
        }
        ctx->hsm_rsa.saltlen = saltlen;
    }

    return 1;
}



/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa sign/verify init
 *
 * @param[in] vprsactx: The context of new rsa
 * @param[in] mdname: hash name
 * @param[in] vrsa: The context of new rsa key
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
static int hsm_rsa_signverify_init(void *vprsactx, const char *mdname, void *vrsa, const OSSL_PARAM params[], int mode)
{
	uint32_t rsa_algo;
    int operation;
	int ret;
	hsm_asym_rsa *hsm_rsa;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *actx = (PROV_RSA_CTX *)vprsactx;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_RSA_KEY *hsm_rsa_key = (HSM_RSA_KEY *)vrsa;
    const char *dgname = "SHA256";

    if (NULL == actx) {
        Log_Error("[%s:%d] rsa sign init failed\n", __func__, __LINE__);
        return 0;
    }

    hsm_rsa = &actx->hsm_rsa;
    hsm_rsa->label = NULL;
    hsm_rsa->label_len = 0;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    operation = EVP_PKEY_OP_TYPE_SIG;
	hsm_rsa->pad_mode = hsm_rsa_key->rsa_key.pad_mode;
	hsm_rsa->saltlen = hsm_rsa_key->rsa_key.saltlen;
    hsm_rsa->keyid = hsm_rsa_key->rsa_key.keyid;

    ret = rsa_deal_params(actx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] cmac deal params failed\n", __func__, __LINE__);
        return 0;
    }

    if (1 == hsm_rsa_key->dgst_set) {
        dgname = (const char *)hsm_rsa_key->dgst;
    } else if (1 == actx->dgst_set) {
        dgname = (const char *)actx->dgst;
    } else {
        if (mdname != NULL) {
            dgname = mdname;
        }
    }

    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    hsm_rsa->md = EVP_MD_fetch(NULL, dgname, NULL);
    assert(hsm_rsa->md != NULL);

    if (pkey_rsa_prepare(operation, hsm_rsa, &rsa_algo) != 1) {
		Log_Error("[%s:%d] pkey rsa check fail\n", __func__, __LINE__);
		return 0;
	}
    actx->rsa_algo = rsa_algo;
    actx->mode = mode;

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa sign init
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
static int rsa_sign_init(void *vprsactx, void *vrsa, const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    int ret = hsm_rsa_signverify_init(vprsactx, NULL, vrsa, params, EN_MODE_SIGN);
    if (1 != ret) {
        Log_Error("[%s:%d] rsa sign init failed\n", __func__, __LINE__);
        return 0;
    }

   	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa pkcs1 sign
 *
 * @param[in] hsm_rsa: The context of new rsa
 * @param[in] akcipher_param: The input akcipher params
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
static int hsm_provider_pkey_rsa_pkcs1_sign(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
                                         unsigned char *sig, size_t *siglen,
                                         const unsigned char *tbs,
                                         size_t tbslen)
{
	int ret;

	ret = (int)hb_akcipher_sign(&hsm_rsa->context, akcipher_param, tbs, tbslen, sig, siglen);
	if (ret) {
		Log_Error("[%s:%d] pkcs1 rsa sign fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa pss sign
 *
 * @param[in] hsm_rsa: The context of new rsa
 * @param[in] akcipher_param: The input akcipher params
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
static int hsm_provider_pkey_rsa_pss_sign(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
                                         unsigned char *sig, size_t *siglen,
                                         const unsigned char *tbs,
                                         size_t tbslen)
{
	int ret;

	/*-
	 * Negative sLen has special meanings:
	 *		-1		sLen == hLen
	 *		-2		salt length is maximized
	 *		-3		same as above (on signing)
	 *		-N		reserved
	 */
	if (hsm_rsa->saltlen == RSA_PSS_SALTLEN_DIGEST) {
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		akcipher_param->param_type.rsa_pss.saltlen = tbslen;
	} else if (hsm_rsa->saltlen == RSA_PSS_SALTLEN_MAX_SIGN || hsm_rsa->saltlen == RSA_PSS_SALTLEN_MAX) {
		akcipher_param->param_type.rsa_pss.saltlen = HSM_RSA_PSS_SALTLEN_MAX;
	} else if (hsm_rsa->saltlen < RSA_PSS_SALTLEN_MAX) {
		Log_Error("[%s:%d] set saltlen %d fail\n", __func__, __LINE__, hsm_rsa->saltlen);
		return -1;
	} else {
		akcipher_param->param_type.rsa_pss.saltlen = hsm_rsa->saltlen;
	}

	ret = (int)hb_akcipher_sign(&hsm_rsa->context, akcipher_param, tbs, tbslen, sig, siglen);
	if (ret) {
		Log_Error("[%s:%d] pss rsa sign fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa signverify pre init
 *
 * @param[in] actx: The context of new rsa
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
static int hsm_rsa_signverify_pre_init(PROV_RSA_CTX *actx)
{
    int ret = 0;
	hb_akcipher_config akcipher_config;
	hsm_asym_rsa *hsm_rsa = &actx->hsm_rsa;
    if ((hsm_rsa->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
        memset(&akcipher_config, 0, sizeof(hb_akcipher_config));

        akcipher_config.key = (uint8_t *)&hsm_rsa->keyid;
        akcipher_config.keylen = (uint32_t)sizeof(hsm_rsa->keyid);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
        akcipher_config.mode = actx->mode;
        akcipher_config.algo = actx->rsa_algo;

		ret = (int)hb_akcipher_init(&hsm_rsa->context, &akcipher_config);
		if (ret) {
			Log_Error("[%s:%d] init rsa pss fail with error code 0x%x\n", __func__, __LINE__, ret);
			return 0;
		}

		hsm_rsa->flag |= HSM_CRYPTO_CTX_FLAG_INIT_DONE;
	}

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa sign
 *
 * @param[in] vprsactx: The context of new rsa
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
static int hsm_rsa_sign(void *vprsactx, unsigned char *sig, size_t *siglen,
                    size_t sigsize, const unsigned char *tbs, size_t tbslen)
{
    int ret = 1;
	hsm_asym_rsa *hsm_rsa;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *actx = (PROV_RSA_CTX *)vprsactx;
	struct hb_akcipher_params akcipher_param;

    ret = hsm_rsa_signverify_pre_init(actx);
    if (1 != ret) {
        Log_Error("[%s:%d] sign pre init failed\n", __func__, __LINE__);
        return 0;
    }

    hsm_rsa = &actx->hsm_rsa;
    memset(&akcipher_param, 0, sizeof(struct hb_akcipher_params));
    akcipher_param.algo = actx->rsa_algo;
    switch (hsm_rsa->pad_mode) {
		case RSA_NO_PADDING:
			Log_Error("[%s:%d] hsm provider rsa do not support no padding\n", __func__, __LINE__);
			ret = 0;
		break;
		case RSA_PKCS1_PADDING:
            return hsm_provider_pkey_rsa_pkcs1_sign(hsm_rsa, &akcipher_param, sig, siglen, tbs, tbslen);
		case RSA_PKCS1_PSS_PADDING:
			return hsm_provider_pkey_rsa_pss_sign(hsm_rsa, &akcipher_param, sig, siglen, tbs, tbslen);
		default:
			Log_Error("[%s:%d] unsupport padding mode 0x%x\n", __func__, __LINE__, hsm_rsa->pad_mode);
			ret = 0;
			break;
	}

	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa sign
 *
 * @param[in] vprsactx: The context of new rsa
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
static int rsa_sign(void *vprsactx, unsigned char *sig, size_t *siglen,
                    size_t sigsize, const unsigned char *tbs, size_t tbslen)
{
    int ret = 0;

    if (vprsactx == NULL || siglen == NULL || tbslen == 0U) {
		Log_Error("null parameter %p %p %ld\n", vprsactx, siglen, tbslen);
		return -1;
	}

    if (sig == NULL && siglen != NULL) {
        *siglen = HSM_RSA_MAX_SIGNATURE_LENGTH;
        return 1;
    }

	ret = hsm_rsa_sign(vprsactx, sig, siglen, sigsize, tbs, tbslen);
    if (1 != ret) {
        Log_Error("[%s:%d] rsa sign failed\n", __func__, __LINE__);
        return 0;
    }

    ret = hsm_provider_rsa_finish(vprsactx, NULL, NULL);
    if (1 != ret) {
        Log_Error("[%s:%d] rsa sign final failed\n", __func__, __LINE__);
        return 0;
    }

    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa digest sign
 *
 * @param[in] vprsactx: The context of new rsa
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
static int rsa_digest_sign(void *vprsactx, unsigned char *sig,
                        size_t *siglen, size_t sigsize,
                        const unsigned char *tbs, size_t tbslen)
{
    int ret;
    unsigned char digest[64] = {0};
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    unsigned int dLen = sizeof(digest);
	hsm_asym_rsa *hsm_rsa;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *actx = (PROV_RSA_CTX *)vprsactx;

    if (vprsactx == NULL || siglen == NULL || tbslen == 0U) {
		Log_Error("null parameter %p %p %ld\n", vprsactx, siglen, tbslen);
		return -1;
	}

    if (sig == NULL && siglen != NULL) {
        *siglen = HSM_RSA_MAX_SIGNATURE_LENGTH;
        return 1;
    }

    hsm_rsa = &actx->hsm_rsa;
    ret = EVP_Digest(tbs, tbslen, digest, &dLen, hsm_rsa->md, NULL);
    if (ret != 1) {
        Log_Error("[%s:%d] digest final fail 0x%x\n", __func__, __LINE__, ret);
        return 0;
    }

	ret = hsm_rsa_sign(vprsactx, sig, siglen, sigsize, digest, dLen);
    if (1 != ret) {
        Log_Error("[%s:%d] rsa digest sign failed\n", __func__, __LINE__);
        return 0;
    }

    ret = hsm_provider_rsa_finish(vprsactx, NULL, NULL);
    if (1 != ret) {
        Log_Error("[%s:%d] rsa digest sign final failed\n", __func__, __LINE__);
        return 0;
    }

    return ret;
}

static int rsa_verify_recover_init(void *vprsactx, void *vrsa,
                                   const OSSL_PARAM params[])
{
    return 1;
}

static int rsa_verify_recover(void *vprsactx,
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
 * @brief Rsa verify init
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
static int rsa_verify_init(void *vprsactx, void *vrsa,
                           const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    int ret = hsm_rsa_signverify_init(vprsactx, NULL, vrsa, params, EN_MODE_VERIFY);
    if (1 != ret) {
        Log_Error("[%s:%d] rsa verify init failed\n", __func__, __LINE__);
        return 0;
    }

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa pkcs1 verify
 *
 * @param[in] hsm_rsa: The context of new rsa
 * @param[in] akcipher_param: The input akcipher params
 * @param[in] sig: The data of sig
 * @param[in] siglen: The length of sig data
 * @param[in] tbs: The data of tbs
 * @param[in] tbslen: The length of tbs data
 *
 * @retval 1: success* @retval others: faill
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_pkey_rsa_pkcs1_verify(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
                                          const unsigned char *sig, size_t siglen,
                                         const unsigned char *tbs, size_t tbslen)
{
	int ret;

	ret = (int)hb_akcipher_verify(&hsm_rsa->context, akcipher_param, tbs, tbslen, sig, siglen);
	if (ret) {
		Log_Error("[%s:%d] pkcs1 rsa verify fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa pss verify
 *
 * @param[in] hsm_rsa: The context of new rsa
 * @param[in] akcipher_param: The input akcipher params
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
static int hsm_provider_pkey_rsa_pss_verify(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
                                         const unsigned char *sig, size_t siglen,
                                         const unsigned char *tbs, size_t tbslen)
{
	int ret;

	/*-
	 * Negative sLen has special meanings:
	 *		-1		sLen == hLen
	 *		-2		salt length is autorecovered from signature
	 *		-3		salt length is maximized
	 *		-N		reserved
	 */
	if (hsm_rsa->saltlen == RSA_PSS_SALTLEN_DIGEST) {
		akcipher_param->param_type.rsa_pss.saltlen = EVP_MD_size(hsm_rsa->md);
	} else if (hsm_rsa->saltlen == RSA_PSS_SALTLEN_AUTO || hsm_rsa->saltlen == RSA_PSS_SALTLEN_MAX) {
		akcipher_param->param_type.rsa_pss.saltlen = HSM_RSA_PSS_SALTLEN_MAX;
	} else if (hsm_rsa->saltlen < RSA_PSS_SALTLEN_MAX) {
		Log_Error("[%s:%d] set saltlen %d fail\n", __func__, __LINE__, hsm_rsa->saltlen);
		return -1;
	} else {
		akcipher_param->param_type.rsa_pss.saltlen = hsm_rsa->saltlen;
	}
	ret = (int)hb_akcipher_verify(&hsm_rsa->context, akcipher_param, tbs, tbslen, sig, siglen);
	if (ret) {
		Log_Error("[%s:%d] pss rsa verify fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa verify
 *
 * @param[in] vprsactx: The context of new rsa
 * @param[in] sig: The data of sig
 * @param[in] siglen: The length of sig data
 * @param[in] tbs: The data of tbs
 * @param[in] tbslen: The length of tbs data
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None1
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_rsa_verify(void *vprsactx, const unsigned char *sig, size_t siglen,
                      const unsigned char *tbs, size_t tbslen)
{
    int ret = 1;
	hsm_asym_rsa *hsm_rsa;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *actx = (PROV_RSA_CTX *)vprsactx;
	struct hb_akcipher_params akcipher_param;

    ret = hsm_rsa_signverify_pre_init(actx);
    if (1 != ret) {
        Log_Error("[%s:%d] verify pre init failed\n", __func__, __LINE__);
        return 0;
    }

    hsm_rsa = &actx->hsm_rsa;
    memset(&akcipher_param, 0, sizeof(struct hb_akcipher_params));
    akcipher_param.algo = actx->rsa_algo;

    switch (hsm_rsa->pad_mode) {
		case RSA_NO_PADDING:
			Log_Error("[%s:%d] hsm provider rsa do not support no padding\n", __func__, __LINE__);
			ret = -1;
		break;
		case RSA_PKCS1_PADDING:
			return hsm_provider_pkey_rsa_pkcs1_verify(hsm_rsa, &akcipher_param, sig, siglen, tbs, tbslen);
		case RSA_PKCS1_PSS_PADDING:
			return hsm_provider_pkey_rsa_pss_verify(hsm_rsa, &akcipher_param, sig, siglen, tbs, tbslen);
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
 * @brief Rsa verify
 *
 * @param[in] vprsactx: The context of new rsa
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
static int rsa_verify(void *vprsactx, const unsigned char *sig, size_t siglen,
                      const unsigned char *tbs, size_t tbslen)
{
    int ret = 0;

    if (vprsactx == NULL || sig == NULL || tbs == NULL) {
		Log_Error("null parameter %p %p %ld %p %ld\n", vprsactx, sig, siglen, tbs, tbslen);
		return 0;
	}

    ret = hsm_rsa_verify(vprsactx, sig, siglen, tbs, tbslen);
    if (1 != ret) {
        Log_Error("[%s:%d] rsa verify failed\n", __func__, __LINE__);
        return 0;
    }

    ret = hsm_provider_rsa_finish(vprsactx, NULL, NULL);
    if (1 != ret) {
        Log_Error("[%s:%d] rsa verify final failed\n", __func__, __LINE__);
        return 0;
    }

    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa digest verify
 *
 * @param[in] vprsactx: The context of new rsa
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
static int rsa_digest_verify(void *vprsactx, const unsigned char *sig, size_t siglen,
                      const unsigned char *tbs, size_t tbslen)
{
    int ret;
    unsigned char digest[64] = {0};
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    unsigned int dLen = sizeof(digest);
	hsm_asym_rsa *hsm_rsa;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *actx = (PROV_RSA_CTX *)vprsactx;

    if (vprsactx == NULL || sig == NULL || tbs == NULL) {
		Log_Error("null parameter %p %p %ld %p %ld\n", vprsactx, sig, siglen, tbs, tbslen);
		return 0;
	}

    hsm_rsa = &actx->hsm_rsa;
    ret = EVP_Digest(tbs, tbslen, digest, &dLen, hsm_rsa->md, NULL);
    if (ret != 1) {
        Log_Error("[%s:%d] digest final fail 0x%x\n", __func__, __LINE__, ret);
        return 0;
    }

    ret = hsm_rsa_verify(vprsactx, sig, siglen, digest, dLen);
    if (1 != ret) {
        Log_Error("[%s:%d] rsa digest verify failed\n", __func__, __LINE__);
        return 0;
    }

    ret = hsm_provider_rsa_finish(vprsactx, NULL, NULL);
    if (1 != ret) {
        Log_Error("[%s:%d] rsa digest verify final failed\n", __func__, __LINE__);
        return 0;
    }

    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa digest sign/verify update
 *
 * @param[in] vprsactx: The context of new ecdsa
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
static int rsa_digest_signverify_update(void *vprsactx,
                                        const unsigned char *data,
                                        size_t datalen)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *ctx = (PROV_RSA_CTX *)vprsactx;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (data == NULL || datalen == 0) {
		Log_Error("[%s:%d] null parameter %p %p %ld\n", __func__, __LINE__, vprsactx, data, datalen);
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
 * @brief Rsa digest sign init
 *
 * @param[in] vprsactx: The context of new rsa
 * @param[in] mdname: The dgname object
 * @param[in] vrsa: he context of new rsa key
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
static int rsa_digest_sign_init(void *vprsactx, const char *mdname,
                                void *vrsa, const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    int ret = hsm_rsa_signverify_init(vprsactx, mdname, vrsa, params, EN_MODE_SIGN);
    if (1 != ret) {
        Log_Error("[%s:%d] rsa sign init failed\n", __func__, __LINE__);
        return 0;
    }

   	return 1;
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
 * @brief Rsa digest sign final
 *
 * @param[in] vprsactx: The context of new rsa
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
static int rsa_digest_sign_final(void *vprsactx, unsigned char *sig,
                                 size_t *siglen, size_t sigsize)
{
    int ret = 0;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *ctx = (PROV_RSA_CTX *)vprsactx;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ret = rsa_digest_sign(ctx, sig, siglen, sigsize, ctx->data, ctx->data_len);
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
 * @brief Rsa digest verify init
 *
 * @param[in] vprsactx: The context of new rsa
 * @param[in] mdname: The dgname object
 * @param[in] vrsa: he context of new rsa key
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
static int rsa_digest_verify_init(void *vprsactx, const char *mdname,
                                  void *vrsa, const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    int ret = hsm_rsa_signverify_init(vprsactx, mdname, vrsa, params, EN_MODE_VERIFY);
    if (1 != ret) {
        Log_Error("[%s:%d] rsa sign init failed\n", __func__, __LINE__);
        return 0;
    }

   	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa digest verify final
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
static int rsa_digest_verify_final(void *vprsactx, const unsigned char *sig,
                            size_t siglen)
{
    int ret = 0;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *ctx = (PROV_RSA_CTX *)vprsactx;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ret = rsa_digest_verify(ctx, sig, siglen, ctx->data, ctx->data_len);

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
    if (dstctx == NULL) {
        return NULL;
    }
    memcpy(dstctx, srcctx, sizeof(*srcctx));

    return dstctx;
}

static int rsa_get_ctx_params(void *vprsactx, OSSL_PARAM *params)
{
    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_gettable_ctx_params[] = {
    OSSL_PARAM_octet_string(OSSL_SIGNATURE_PARAM_ALGORITHM_ID, NULL, 0),
    OSSL_PARAM_utf8_string(OSSL_SIGNATURE_PARAM_PAD_MODE, NULL, 0),
    OSSL_PARAM_utf8_string(OSSL_SIGNATURE_PARAM_DIGEST, NULL, 0),
    OSSL_PARAM_utf8_string(OSSL_SIGNATURE_PARAM_MGF1_DIGEST, NULL, 0),
    OSSL_PARAM_utf8_string(OSSL_SIGNATURE_PARAM_PSS_SALTLEN, NULL, 0),
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa gettable ctx params
 *
 * @param[in] vprsactx: The context of new rsa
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
static const OSSL_PARAM *rsa_gettable_ctx_params(ossl_unused void *vprsactx,
                                                 ossl_unused void *provctx)
{
    return known_gettable_ctx_params;
}

static int rsa_set_ctx_params(void *vprsactx, const OSSL_PARAM params[])
{
    int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_RSA_CTX *actx = (PROV_RSA_CTX *)vprsactx;

    ret = rsa_deal_params(actx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] cmac deal params failed\n", __func__, __LINE__);
        return 0;
    }

    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM settable_ctx_params[] = {
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_RSA_DIGEST, NULL, 0),
    OSSL_PARAM_int(OSSL_PKEY_PARAM_PAD_MODE, 0),
    OSSL_PARAM_int(OSSL_PKEY_PARAM_RSA_PSS_SALTLEN, 0),
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa settable ctx params
 *
 * @param[in] vprsactx: The context of new rsa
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
static const OSSL_PARAM *rsa_settable_ctx_params(void *vprsactx,
                                                 ossl_unused void *provctx)
{
    return settable_ctx_params;
}

static int rsa_get_ctx_md_params(void *vprsactx, OSSL_PARAM *params)
{
    return 1;
}

static const OSSL_PARAM *rsa_gettable_ctx_md_params(void *vprsactx)
{
    return NULL;
}

static int rsa_set_ctx_md_params(void *vprsactx, const OSSL_PARAM params[])
{
    return 1;
}

static const OSSL_PARAM *rsa_settable_ctx_md_params(void *vprsactx)
{
    return NULL;
}

const OSSL_DISPATCH ossl_rsa_signature_functions[] = {
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_NEWCTX, (void (*)(void))rsa_newctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_SIGN_INIT, (void (*)(void))rsa_sign_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_SIGN, (void (*)(void))rsa_sign },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_VERIFY_INIT, (void (*)(void))rsa_verify_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_VERIFY, (void (*)(void))rsa_verify },
    { OSSL_FUNC_SIGNATURE_VERIFY_RECOVER_INIT,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_verify_recover_init },
    { OSSL_FUNC_SIGNATURE_VERIFY_RECOVER,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_verify_recover },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_INIT,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_digest_sign_init },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_UPDATE,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_digest_signverify_update },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_FINAL,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_digest_sign_final },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_digest_sign },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY_INIT,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_digest_verify_init },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY_UPDATE,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_digest_signverify_update },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY_FINAL,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_digest_verify_final },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_digest_verify },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_FREECTX, (void (*)(void))rsa_freectx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_DUPCTX, (void (*)(void))rsa_dupctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_GET_CTX_PARAMS, (void (*)(void))rsa_get_ctx_params },
    { OSSL_FUNC_SIGNATURE_GETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_gettable_ctx_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_SET_CTX_PARAMS, (void (*)(void))rsa_set_ctx_params },
    { OSSL_FUNC_SIGNATURE_SETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_settable_ctx_params },
    { OSSL_FUNC_SIGNATURE_GET_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_get_ctx_md_params },
    { OSSL_FUNC_SIGNATURE_GETTABLE_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_gettable_ctx_md_params },
    { OSSL_FUNC_SIGNATURE_SET_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_set_ctx_md_params },
    { OSSL_FUNC_SIGNATURE_SETTABLE_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))rsa_settable_ctx_md_params },
    { 0, NULL }
};
