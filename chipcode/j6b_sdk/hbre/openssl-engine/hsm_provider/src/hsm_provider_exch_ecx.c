/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_pkey_kmgmt.h"

static OSSL_FUNC_keyexch_newctx_fn x25519_newctx;
static OSSL_FUNC_keyexch_newctx_fn x448_newctx;
static OSSL_FUNC_keyexch_init_fn ecx_init;
static OSSL_FUNC_keyexch_set_peer_fn ecx_set_peer;
static OSSL_FUNC_keyexch_derive_fn ecx_derive;
static OSSL_FUNC_keyexch_freectx_fn ecx_freectx;
static OSSL_FUNC_keyexch_dupctx_fn ecx_dupctx;
static OSSL_FUNC_keyexch_set_ctx_params_fn ecx_set_ctx_params;
static OSSL_FUNC_keyexch_settable_ctx_params_fn ecx_settable_ctx_params;
static OSSL_FUNC_keyexch_get_ctx_params_fn ecx_get_ctx_params;
static OSSL_FUNC_keyexch_gettable_ctx_params_fn ecx_gettable_ctx_params;

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc ecx new context
 *
 * @param[in] provctx: The context of new ecx
 * @param[in] keylen: The length of key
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
static void *ecx_newctx(void *provctx, size_t keylen)
{
    PROV_ECX_CTX *ctx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ctx = OPENSSL_zalloc(sizeof(PROV_ECX_CTX));
    if (ctx == NULL) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        ERR_raise(ERR_LIB_PROV, ERR_R_MALLOC_FAILURE);
        return NULL;
    }

    return ctx;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc ecx new context
 *
 * @param[in] provctx: The context of new ecx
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
static void *x25519_newctx(void *provctx)
{
    return ecx_newctx(provctx, X25519_KEYLEN);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc ecx new context
 *
 * @param[in] provctx: The context of new ecx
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
static void *x448_newctx(void *provctx)
{
    return ecx_newctx(provctx, X448_KEYLEN);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecx pkey derive init
 *
 * @param[in] ecx: The context of new ecx
 * @param[in] evp_type: The evp type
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
static int hsm_provider_pkey_ecx_derive_init(hsm_asym_ecx *ecx, int evp_type)
{
	hb_kpp_config kpp_config;
    key_serial_t keyid;
	int ret;

    if ((ecx->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
        keyid = ecx->keyid;
        memset(&kpp_config, 0, sizeof(kpp_config));
        kpp_config.own_key = (uint8_t *)&keyid;
        kpp_config.own_keylen = (uint32_t)sizeof(keyid);

        if (evp_type == EVP_PKEY_X25519) {
            kpp_config.algo = TA_ALG_X25519;
        } else if (evp_type == EVP_PKEY_X448) {
            kpp_config.algo = TA_ALGO_X448;
        } else {
            Log_Error("[%s:%d] unsupport ecx type cmd %d\n", __func__, __LINE__, evp_type);
            return -1;
        }

        ret = (int)hb_kpp_init(&ecx->context, &kpp_config);
        if (ret) {
            Log_Error("[%s:%d] init ecx derive fail with error code 0x%x\n", __func__, __LINE__, ret);
            return -1;
        }

        ecx->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;
    }

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get the type from gpname object
 *
 * @param[in] gpname: The gpname object
 * @param[in] evp_type: The evp type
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
static int get_type_from_gpname(const char *gpname, int *evp_type)
{
    int ret;

    if (memcmp(gpname, HSM_PROVIDER_ECX_X25519, strlen(HSM_PROVIDER_ECX_X25519)) == 0) {
        *evp_type = EVP_PKEY_X25519;
        ret = 1;
    } else if (memcmp(gpname, HSM_PROVIDER_ECX_X448, strlen(HSM_PROVIDER_ECX_X448)) == 0) {
        *evp_type = EVP_PKEY_X448;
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
 * @brief Ecx deal params
 *
 * @param[in] pectx: The context of new ecx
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
static int ecx_deal_params(PROV_ECX_CTX *pectx,  const OSSL_PARAM params[])
{
	hsm_asym_ecx *hsm_local_ecx;
    size_t max_len = 1024;
    size_t sz = 0;
    void *vp = NULL;
    const OSSL_PARAM *p;

	hsm_local_ecx = &pectx->hsm_local_ecx;
    p = OSSL_PARAM_locate_const(params, OSSL_PKEY_PARAM_PRIV_KEY);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(&hsm_local_ecx->keyid, vp, sz);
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
        memset(pectx->group_name, 0, sizeof(pectx->group_name));
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(pectx->group_name, vp, sz);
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
	    memcpy(&hsm_local_ecx->peer_keyid, vp, sz);
        free_vp(&vp);
    }

    return 1;
}


/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecx init
 *
 * @param[in] vecxctx: The context of new ecx
 * @param[in] vkey: The ecx key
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
static int ecx_init(void *vecxctx, void *vkey,
                    ossl_unused const OSSL_PARAM params[])
{
	hsm_asym_ecx *hsm_local_ecx;
	int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECX_CTX *pectx = (PROV_ECX_CTX *)vecxctx;
    int evp_type;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_ECX_KEY *ecx_key = (HSM_ECX_KEY *)vkey;

	if (vecxctx == NULL || vkey == NULL) {
		Log_Error("[%s:%d] null parameter %p %p\n", __func__, __LINE__, vecxctx, vkey);
		return 0;
	}

    pectx->hsm_local_ecx.keyid = ecx_key->hsm_ecx.keyid;
    pectx->hsm_local_ecx.peer_keyid = ecx_key->hsm_ecx.peer_keyid;
    if (ecx_key->gname_set == 1) {
        memcpy(pectx->group_name, ecx_key->group_name, sizeof(pectx->group_name));
    }

	hsm_local_ecx = &pectx->hsm_local_ecx;
    ret = ecx_deal_params(pectx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] ecx deal params failed\n", __func__, __LINE__);
        return 0;
    }

    ret = get_type_from_gpname((const char *)pectx->group_name, &evp_type);
    if (ret <= 0) {
        Log_Error("[%s,%d] get type md failed\n", __func__, __LINE__);
        return 0;
    }
    pectx->evp_type = evp_type;

    if (evp_type == EVP_PKEY_X25519) {
        hsm_local_ecx->out_len = HSM_X25519_EXCH_OUT_LENGTH;
    } else if (evp_type == EVP_PKEY_X448) {
        hsm_local_ecx->out_len = HSM_X448_EXCH_OUT_LENGTH;
    } else {
        Log_Error("[%s:%d] unsupport ecx type cmd %d\n", __func__, __LINE__, evp_type);
        return -1;
    }

    return 1;
}

static int ecx_set_peer(void *vecxctx, void *vkey)
{
    /* do nothing*/
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Derive ecx
 *
 * @param[in] vecxctx: The context of new ecx
 * @param[in] secret: The data of input
 * @param[in] secretlen:  The length of input data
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
static int ecx_derive(void *vecxctx, unsigned char *secret, size_t *secretlen,
                      size_t outlen)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECX_CTX *ecxctx = (PROV_ECX_CTX *)vecxctx;
	hsm_asym_ecx *hsm_local_ecx;
	key_serial_t peer_keyid;
    int ret;

	hsm_local_ecx = &ecxctx->hsm_local_ecx;

    if (secret == NULL && secretlen != NULL) {
        *secretlen = hsm_local_ecx->out_len;
        return 1;
    }

	peer_keyid = hsm_local_ecx->peer_keyid;

    ret = hsm_provider_pkey_ecx_derive_init(hsm_local_ecx, ecxctx->evp_type);
	if (ret != 1) {
		Log_Error("[%s:%d] init ecx derive fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

    ret = (int)hb_kpp_derive_key(&hsm_local_ecx->context, (uint8_t *)&peer_keyid, (uint32_t)sizeof(peer_keyid),
                    secret, (uint32_t *)secretlen);
	if (ret) {
		Log_Error("[%s:%d] ecx derive fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

    if ((hsm_local_ecx->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) != 0U) {
		hb_kpp_destroy(&hsm_local_ecx->context);
		hsm_local_ecx->flag = 0;
	}

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free ecx context
 *
 * @param[in] vecxctx: The context of new ecx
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
static void ecx_freectx(void *vecxctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECX_CTX *ecxctx = (PROV_ECX_CTX *)vecxctx;
	hsm_asym_ecx *hsm_local_ecx;

    hsm_local_ecx = &ecxctx->hsm_local_ecx;
	hsm_local_ecx->keyid = -1;

	if (hsm_local_ecx->eddsa_ctx.eddsa_context != NULL) {
    	OPENSSL_free(hsm_local_ecx->eddsa_ctx.eddsa_context);
	}

    OPENSSL_free(ecxctx);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Dupct ecx context
 *
 * @param[in] vecxctx: The context of new ecx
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
static void *ecx_dupctx(void *vecxctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECX_CTX *srcctx = (PROV_ECX_CTX *)vecxctx;
    PROV_ECX_CTX *dstctx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    dstctx = OPENSSL_zalloc(sizeof(*srcctx));
    if (dstctx == NULL) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        ERR_raise(ERR_LIB_PROV, ERR_R_MALLOC_FAILURE);
        return NULL;
    }
    memcpy(dstctx, srcctx, sizeof(*srcctx));

    return dstctx;
}

static int ecx_set_ctx_params(void *vpecxctx, const OSSL_PARAM params[])
{
    int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECX_CTX *pecdhctx = (PROV_ECX_CTX *)vpecxctx;
    ret = ecx_deal_params(pecdhctx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] ecx deal params failed\n", __func__, __LINE__);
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
 * @brief Set ecx table context params
 *
 * @param[in] vpecxctx:  The context of new ecx
 * @param[in] provctx:  The context of new ecx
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
static const OSSL_PARAM *ecx_settable_ctx_params(ossl_unused void *vpecxctx,
                                           ossl_unused void *provctx)
{
    return known_settable_ctx_params;
}

static int ecx_get_ctx_params(void *vpecxctx, OSSL_PARAM params[])
{
    /* do nothing*/
    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_gettable_ctx_params[] = {
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get ecx table context params
 *
 * @param[in] vpecxctx:  The context of new ecx
 * @param[in] provctx:  The context of new ecx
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
static const OSSL_PARAM *ecx_gettable_ctx_params(ossl_unused void *vpecxctx,
                                           ossl_unused void *provctx)
{
    return known_gettable_ctx_params;
}

const OSSL_DISPATCH ossl_x25519_keyexch_functions[] = {
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_NEWCTX, (void (*)(void))x25519_newctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_INIT, (void (*)(void))ecx_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_DERIVE, (void (*)(void))ecx_derive },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_SET_PEER, (void (*)(void))ecx_set_peer },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_FREECTX, (void (*)(void))ecx_freectx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_DUPCTX, (void (*)(void))ecx_dupctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_SET_CTX_PARAMS, (void (*)(void))ecx_set_ctx_params },
    { OSSL_FUNC_KEYEXCH_SETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecx_settable_ctx_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_GET_CTX_PARAMS, (void (*)(void))ecx_get_ctx_params },
    { OSSL_FUNC_KEYEXCH_GETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecx_gettable_ctx_params },
    { 0, NULL }
};

const OSSL_DISPATCH ossl_x448_keyexch_functions[] = {
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_NEWCTX, (void (*)(void))x448_newctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_INIT, (void (*)(void))ecx_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_DERIVE, (void (*)(void))ecx_derive },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_SET_PEER, (void (*)(void))ecx_set_peer },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_FREECTX, (void (*)(void))ecx_freectx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_DUPCTX, (void (*)(void))ecx_dupctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_SET_CTX_PARAMS, (void (*)(void))ecx_set_ctx_params },
    { OSSL_FUNC_KEYEXCH_SETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecx_settable_ctx_params },
    { OSSL_FUNC_KEYEXCH_GET_CTX_PARAMS, (void (*)(void))ecx_get_ctx_params },
    { OSSL_FUNC_KEYEXCH_GETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecx_gettable_ctx_params },
    { 0, NULL }
};
