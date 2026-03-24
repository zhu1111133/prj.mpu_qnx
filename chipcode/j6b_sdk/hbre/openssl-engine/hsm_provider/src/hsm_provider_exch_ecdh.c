/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_pkey_kmgmt.h"

static OSSL_FUNC_keyexch_newctx_fn ecdh_newctx;
static OSSL_FUNC_keyexch_init_fn ecdh_init;
static OSSL_FUNC_keyexch_set_peer_fn ecdh_set_peer;
static OSSL_FUNC_keyexch_derive_fn ecdh_derive;
static OSSL_FUNC_keyexch_freectx_fn ecdh_freectx;
static OSSL_FUNC_keyexch_dupctx_fn ecdh_dupctx;
static OSSL_FUNC_keyexch_set_ctx_params_fn ecdh_set_ctx_params;
static OSSL_FUNC_keyexch_settable_ctx_params_fn ecdh_settable_ctx_params;
static OSSL_FUNC_keyexch_get_ctx_params_fn ecdh_get_ctx_params;
static OSSL_FUNC_keyexch_gettable_ctx_params_fn ecdh_gettable_ctx_params;

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc ecdh new context
 *
 * @param[in] provctx: The context of new ecdh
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
static void *ecdh_newctx(void *provctx)
{
    PROV_ECDH_CTX *pectx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    pectx = OPENSSL_zalloc(sizeof(*pectx));
    if (pectx == NULL)
        return NULL;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    pectx->libctx = PROV_LIBCTX_OF(provctx);
    return (void *)pectx;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Pkey ecdh derive init
 *
 * @param[in] hsm_ecdh: The context of new ecdh
 * @param[out] config: The init config of ecdh
 * @param[in] algo: The algo of ecdh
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
static int hsm_provider_pkey_ec_derive_init(hsm_asym_ec *hsm_ecdh, hb_kpp_config *config, uint32_t algo)
{
	key_serial_t keyid;
	int ret;

	keyid = hsm_ecdh->keyid;

    if ((hsm_ecdh->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
        memset(config, 0, sizeof(hb_kpp_config));
        config->own_key = (uint8_t *)&keyid;
        config->own_keylen = (uint32_t)sizeof(keyid);
        config->algo = algo;

        ret = (int)hb_kpp_init(&hsm_ecdh->context, config);
        if (ret) {
            Log_Error("[%s:%d] init ec derive fail with error code 0x%x\n", __func__, __LINE__, ret);
            return -1;
        }

        hsm_ecdh->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;
    }

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get the algo from gpname object
 *
 * @param[in] gpname: The gpname object
 * @param[out] algo: The algo of ecdh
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
static int get_algo_from_gpname(const char *gpname, uint32_t *algo)
{
    int ret;

    if (memcmp(gpname, HSM_PROVIDER_ECC_ECDH_P256, strlen(HSM_PROVIDER_ECC_ECDH_P256)) == 0) {
		*algo = TA_ALGO_ECDH_P256;
        ret = 1;
    } else if (memcmp(gpname, HSM_PROVIDER_ECC_ECDH_P384, strlen(HSM_PROVIDER_ECC_ECDH_P384)) == 0) {
		*algo = TA_ALGO_ECDH_P384;
        ret = 1;
    } else if (memcmp(gpname, HSM_PROVIDER_ECC_ECDH_P521, strlen(HSM_PROVIDER_ECC_ECDH_P521)) == 0) {
		*algo = TA_ALGO_ECDH_P521;
        ret = 1;
    } else {
        Log_Error("[%s,%d] Not support %s\n", __func__, __LINE__, gpname);
        ret = 0;
    }

    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdh deal params
 *
 * @param[in] pecdhctx: The context of new ecdh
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
static int ecdh_deal_params(PROV_ECDH_CTX *pecdhctx, const OSSL_PARAM params[])
{
    size_t max_len = INT_MAX;
    size_t sz = 0;
    void *vp = NULL;
    const OSSL_PARAM *p;
	hsm_asym_ec *hsm_ecdh;

    hsm_ecdh = &pecdhctx->hsm_ecdh;
    p = OSSL_PARAM_locate_const(params, OSSL_PKEY_PARAM_PRIV_KEY);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(&hsm_ecdh->keyid, vp, sz);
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
        memset(pecdhctx->group_name, 0, sizeof(pecdhctx->group_name));
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(pecdhctx->group_name, vp, sz);
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_PKEY_PARAM_PUB_KEY);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(&hsm_ecdh->peer_keyid, vp, sz);
        free_vp(&vp);
    }

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdh init
 *
 * @param[in] vpecdhctx: The context of new ecdh
 * @param[in] vecdh: The context of new ecdh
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
static int ecdh_init(void *vpecdhctx, void *vecdh, const OSSL_PARAM params[])
{
	int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDH_CTX *pecdhctx = (PROV_ECDH_CTX *)vpecdhctx;
	uint32_t ecc_algo;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_ECC_KEY *ecdh_key = (HSM_ECC_KEY *)vecdh;

    if (vpecdhctx == NULL || vecdh == NULL) {
		Log_Error("[%s:%d] null parameter %p %p\n", __func__, __LINE__, vpecdhctx, vecdh);
		return 0;
	}

    pecdhctx->hsm_ecdh.keyid = ecdh_key->hsm_ec.keyid;
    pecdhctx->hsm_ecdh.peer_keyid = ecdh_key->hsm_ec.peer_keyid;
    if (ecdh_key->gname_set == 1) {
        memcpy(pecdhctx->group_name, ecdh_key->group_name, sizeof(pecdhctx->group_name));
    }

    ret = ecdh_deal_params(pecdhctx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] ecdh deal params failed\n", __func__, __LINE__);
        return 0;
    }

    ret = get_algo_from_gpname((const char *)pecdhctx->group_name, &ecc_algo);
    if (ret <= 0) {
        Log_Error("[%s,%d] get type md failed\n", __func__, __LINE__);
        return 0;
    }
    pecdhctx->ecc_algo = ecc_algo;

    return 1;
}

static int ecdh_set_peer(void *vpecdhctx, void *vecdh)
{
    /* PROV_ECDH_CTX *pecdhctx = (PROV_ECDH_CTX *)vpecdhctx; */
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free ecdh context
 *
 * @param[in] vpecdhctx: The context of new ecdh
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
static void ecdh_freectx(void *vpecdhctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDH_CTX *pecdhctx = (PROV_ECDH_CTX *)vpecdhctx;

    OPENSSL_free(pecdhctx);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Dupct ecdh context
 *
 * @param[in] vpecdhctx: The context of new ecdh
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
static void *ecdh_dupctx(void *vpecdhctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDH_CTX *srcctx = (PROV_ECDH_CTX *)vpecdhctx;
    PROV_ECDH_CTX *dstctx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    dstctx = OPENSSL_zalloc(sizeof(*srcctx));
    if (dstctx == NULL) {
        return NULL;
    }
    memcpy(dstctx, srcctx, sizeof(*srcctx));

    return dstctx;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Set ecdh context params
 *
 * @param[in] vpecdhctx: The context of new ecdh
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
static int ecdh_set_ctx_params(void *vpecdhctx, const OSSL_PARAM params[])
{
    int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDH_CTX *pecdhctx = (PROV_ECDH_CTX *)vpecdhctx;

    ret = ecdh_deal_params(pecdhctx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] ecdh deal params failed\n", __func__, __LINE__);
        return 0;
    }

    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_settable_ctx_params[] = {
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_GROUP_NAME, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PUB_KEY, NULL, 0),
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Set ecdh table context params
 *
 * @param[in] vpecdhctx: The context of new ecdh
 * @param[in] provctx: The context of new ecdh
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
static const OSSL_PARAM *ecdh_settable_ctx_params(ossl_unused void *vpecdhctx,
                                           ossl_unused void *provctx)
{
    return known_settable_ctx_params;
}

static int ecdh_get_ctx_params(void *vpecdhctx, OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDH_CTX *pectx = (PROV_ECDH_CTX *)vpecdhctx;

    if (pectx == NULL)
        return 0;

    return 1;
}

 //coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_gettable_ctx_params[] = {
    OSSL_PARAM_int(OSSL_EXCHANGE_PARAM_EC_ECDH_COFACTOR_MODE, NULL),
    OSSL_PARAM_utf8_string(OSSL_EXCHANGE_PARAM_KDF_TYPE, NULL, 0),
    OSSL_PARAM_utf8_string(OSSL_EXCHANGE_PARAM_KDF_DIGEST, NULL, 0),
    OSSL_PARAM_size_t(OSSL_EXCHANGE_PARAM_KDF_OUTLEN, NULL),
    OSSL_PARAM_DEFN(OSSL_EXCHANGE_PARAM_KDF_UKM, OSSL_PARAM_OCTET_PTR,
                    NULL, 0),
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get ecdh table context params
 *
 * @param[in] vpecdhctx: The context of new ecdh
 * @param[in] provctx: The context of new ecdh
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
static const OSSL_PARAM *ecdh_gettable_ctx_params(ossl_unused void *vpecdhctx,
                                           ossl_unused void *provctx)
{
    return known_gettable_ctx_params;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Derive ecdh
 *
 * @param[in] vpecdhctx: The context of new ecdh
 * @param[in] secret: The data of input
 * @param[in] psecretlen: The length of input data
 * @param[in] outlen: The length of output data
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
static int ecdh_derive(void *vpecdhctx, unsigned char *secret,
                size_t *psecretlen, size_t outlen)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    int ret;
    PROV_ECDH_CTX *pecdhctx = (PROV_ECDH_CTX *)vpecdhctx;
	key_serial_t peer_keyid;
	hsm_asym_ec *hsm_ecdh;
	hb_kpp_config kpp_config;

    if (secret == NULL && psecretlen != NULL) {
        *psecretlen = HSM_ECDH_EXCH_OUT_LENGTH;
        return 1;
    }

    hsm_ecdh = &pecdhctx->hsm_ecdh;
    peer_keyid = hsm_ecdh->peer_keyid;

    ret = (int)hsm_provider_pkey_ec_derive_init(hsm_ecdh, &kpp_config, pecdhctx->ecc_algo);
	if (ret != 1) {
		Log_Error("[%s:%d] init ec derive fail with error code 0x%x\n", __func__, __LINE__, ret);
		return 0;
	}

	ret = (int)hb_kpp_derive_key(&hsm_ecdh->context, (uint8_t *)&peer_keyid, (uint32_t)sizeof(peer_keyid),
                                 secret, (uint32_t *)psecretlen);
	if (ret) {
		Log_Error("[%s:%d] ec derive fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

    if (hsm_ecdh->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
        hb_kpp_destroy(&hsm_ecdh->context);
        hsm_ecdh->flag = 0;
	}

    return 1;
}

const OSSL_DISPATCH ossl_ecdh_keyexch_functions[] = {
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_NEWCTX, (void (*)(void))ecdh_newctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_INIT, (void (*)(void))ecdh_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_DERIVE, (void (*)(void))ecdh_derive },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_SET_PEER, (void (*)(void))ecdh_set_peer },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_FREECTX, (void (*)(void))ecdh_freectx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_DUPCTX, (void (*)(void))ecdh_dupctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_SET_CTX_PARAMS, (void (*)(void))ecdh_set_ctx_params },
    { OSSL_FUNC_KEYEXCH_SETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdh_settable_ctx_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_GET_CTX_PARAMS, (void (*)(void))ecdh_get_ctx_params },
    { OSSL_FUNC_KEYEXCH_GETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdh_gettable_ctx_params },
    { 0, NULL }
};
