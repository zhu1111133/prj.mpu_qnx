/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_pkey_kmgmt.h"

static OSSL_FUNC_keymgmt_new_fn sm2_new;
static OSSL_FUNC_keymgmt_free_fn sm2_free;
static OSSL_FUNC_keymgmt_gen_init_fn sm2_gen_init;
static OSSL_FUNC_keymgmt_gen_fn sm2_gen;
static OSSL_FUNC_keymgmt_gen_cleanup_fn sm2_gen_cleanup;
static OSSL_FUNC_keymgmt_gen_set_params_fn sm2_gen_set_params;
static OSSL_FUNC_keymgmt_gen_settable_params_fn sm2_gen_settable_params;
static OSSL_FUNC_keymgmt_get_params_fn sm2_get_params;
static OSSL_FUNC_keymgmt_gettable_params_fn sm2_gettable_params;
static OSSL_FUNC_keymgmt_set_params_fn sm2_set_params;
static OSSL_FUNC_keymgmt_settable_params_fn sm2_settable_params;
static OSSL_FUNC_keymgmt_has_fn sm2_has;
static OSSL_FUNC_keymgmt_match_fn sm2_match;
static OSSL_FUNC_keymgmt_import_fn sm2_import;
static OSSL_FUNC_keymgmt_import_types_fn sm2_imexport_types;
static OSSL_FUNC_keymgmt_export_fn sm2_export;
static OSSL_FUNC_keymgmt_export_types_fn sm2_imexport_types;

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc sm2 new context
 *
 * @param[in] libctx: The provider libctx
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
static HSM_SM2_KEY *ossl_sm2_key_new(OSSL_LIB_CTX *libctx)
{
    HSM_SM2_KEY *sm2key;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    sm2key = OPENSSL_zalloc(sizeof(*sm2key));
    if (sm2key == NULL)
        return NULL;

    sm2key->libctx = libctx;
    return sm2key;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free sm2 key
 *
 * @param[in] sm2key: The context of new sm2key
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
static void ossl_sm2_key_free(HSM_SM2_KEY *sm2key)
{
    OPENSSL_free(sm2key);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc sm2 new context
 *
 * @param[in] provctx: The context of new sm2key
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
static void *sm2_new(void *provctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    return ossl_sm2_key_new(PROV_LIBCTX_OF(provctx));
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free sm2 new context
 *
 * @param[in] sm2key: The context of new sm2key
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void sm2_free(void *sm2key)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_SM2_KEY *key = (HSM_SM2_KEY *)sm2key;
    if (key->sm2_key.sm2_ctx.id != NULL) {
        OPENSSL_free(key->sm2_key.sm2_ctx.id);
        key->sm2_key.sm2_ctx.id = NULL;
        key->sm2_key.sm2_ctx.id_len  = 0;
        key->sm2_key.sm2_ctx.id_set = 0;
    }
    if (key->sm2_key.sm2_ctx.initiator_id != NULL) {
        OPENSSL_free(key->sm2_key.sm2_ctx.initiator_id);
        key->sm2_key.sm2_ctx.initiator_id = NULL;
        key->sm2_key.sm2_ctx.initiator_id_len  = 0;
    }
    if (key->sm2_key.sm2_ctx.responder_id != NULL) {
        OPENSSL_free(key->sm2_key.sm2_ctx.responder_id);
        key->sm2_key.sm2_ctx.responder_id = NULL;
        key->sm2_key.sm2_ctx.responder_id_len  = 0;
    }

    ossl_sm2_key_free(key);
}

static int sm2_has(const void *keydata, int selection)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    const HSM_SM2_KEY *key = (const HSM_SM2_KEY *)keydata;
    int ok = 0;

    if (key != NULL) {
        ok = 1;
    }
    return ok;
}

static int sm2_match(const void *keydata1, const void *keydata2, int selection)
{
    int ok = 1;

    return ok;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 import key
 *
 * @param[in] keydata: The data of ley
 * @param[in] selection: The key selection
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
static int sm2_import(void *keydata, int selection, const OSSL_PARAM params[])
{
    const OSSL_PARAM *p;
    size_t max_len = INT_MAX;
    size_t sz = 0;
    void *vp = NULL;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_SM2_KEY *key = (HSM_SM2_KEY *)keydata;
    if (keydata == NULL) {
        return 0;
    }

    p = OSSL_PARAM_locate_const(params, OSSL_PKEY_PARAM_PRIV_KEY);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(&key->sm2_key.keyid, vp, sz);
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
            //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
            key->sm2_key.sm2_ctx.id = OPENSSL_malloc(sz);
            if (key->sm2_key.sm2_ctx.id == NULL) {
                Log_Error("[%s:%d] malloc sm2 id failed\n", __func__, __LINE__);
                return 0;
            }
            //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
            memcpy(key->sm2_key.sm2_ctx.id, vp, sz);
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            key->sm2_key.sm2_ctx.id_len = sz;
            key->sm2_key.sm2_ctx.id_set = 1;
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
	    memcpy(key->dgst, vp, sz);
        key->dgst_set = 1;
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
	    memcpy(&key->sm2_key.peer_keyid, vp, sz);
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_ECC_SM2_LOCAL_EPH_KEY);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(&key->sm2_key.sm2_ctx.local_eph_keyid, vp, sz);
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_ECC_SM2_PEER_EPH_KEY);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(&key->sm2_key.sm2_ctx.peer_eph_keyid, vp, sz);
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_ECC_SM2_INITIATOR_ID);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (sz > 0) {
            //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
            key->sm2_key.sm2_ctx.initiator_id = OPENSSL_malloc(sz);
            if (key->sm2_key.sm2_ctx.initiator_id == NULL) {
                Log_Error("[%s:%d] malloc sm2 initiator_id failed\n", __func__, __LINE__);
                return 0;
            }
            //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
            memcpy(key->sm2_key.sm2_ctx.initiator_id, vp, sz);
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            key->sm2_key.sm2_ctx.initiator_id_len = sz;
            free_vp(&vp);
        }
    }
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_ECC_SM2_RESPONDER_ID);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (sz > 0) {
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
            //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
            key->sm2_key.sm2_ctx.responder_id = OPENSSL_malloc(sz);
            if (key->sm2_key.sm2_ctx.responder_id == NULL) {
                Log_Error("[%s:%d] malloc sm2 responder_id failed\n", __func__, __LINE__);
                return 0;
            }
            //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
            memcpy(key->sm2_key.sm2_ctx.responder_id, vp, sz);
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            key->sm2_key.sm2_ctx.responder_id_len = sz;
            free_vp(&vp);
        }
    }
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_ECC_SM2_ROLE);
    if (p != NULL) {
        int role;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_int(p, &role)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0    ;
        }
        key->sm2_key.sm2_ctx.role = role;
    }

    return 1;
}

static int sm2_export(void *keydata, int selection, OSSL_CALLBACK *param_cb,
                      void *cbarg)
{
    if (keydata == NULL)
        return 0;

    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM sm2_key_types[] = {
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_UID, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_DIGEST, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PUB_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_LOCAL_EPH_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_PEER_EPH_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_INITIATOR_ID, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_RESPONDER_ID, NULL, 0),
    OSSL_PARAM_int(OSSL_HSM_ECC_SM2_ROLE, NULL),
    OSSL_PARAM_END
};
static const OSSL_PARAM *sm2_imexport_types(int selection)
{
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if ((selection & OSSL_KEYMGMT_SELECT_PRIVATE_KEY) != 0)
        return sm2_key_types;
    return NULL;
}

static int sm2_get_params(void *key, OSSL_PARAM params[])
{
    return 1;
}

static const OSSL_PARAM *sm2_gettable_params(void *provctx)
{
    static const OSSL_PARAM gettable_params[] = {
        OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
        OSSL_PARAM_END
    };
    return gettable_params;
}

static int sm2_set_params(void *keydata, const OSSL_PARAM params[])
{
    return 1;
}

static const OSSL_PARAM *sm2_settable_params(void *provctx)
{
    static const OSSL_PARAM settable_params[] = {
        OSSL_PARAM_END
    };
    return settable_params;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 gen init
 *
 * @param[in] provctx: The context of new sm2key
 * @param[in] selection: The key selection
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
static void *sm2_gen_init(void *provctx, int selection,
                          const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    OSSL_LIB_CTX *libctx = PROV_LIBCTX_OF(provctx);
    struct hsm_sm2_gen_ctx *gctx;
    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    gctx = OPENSSL_zalloc(sizeof(*gctx));
    if (NULL != gctx) {
        gctx->libctx = libctx;
    }

    return gctx;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 gen set params
 *
 * @param[in] genctx: The context of gen key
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
static int sm2_gen_set_params(void *genctx, const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct hsm_sm2_gen_ctx *gctx = (struct hsm_sm2_gen_ctx *)genctx;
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
	    memcpy(&gctx->sm2_ctx.keyid, vp, sz);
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
            //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
            gctx->sm2_ctx.sm2_ctx.id = OPENSSL_malloc(sz);
            if (gctx->sm2_ctx.sm2_ctx.id == NULL) {
                Log_Error("[%s:%d] malloc sm2 id failed\n", __func__, __LINE__);
                return 0;
            }
            //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
            memcpy(gctx->sm2_ctx.sm2_ctx.id, vp, sz);
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            gctx->sm2_ctx.sm2_ctx.id_len = sz;
            gctx->sm2_ctx.sm2_ctx.id_set = 1;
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
	    memcpy(gctx->dgst, vp, sz);
        gctx->dgst_set = 1;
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
	    memcpy(&gctx->sm2_ctx.peer_keyid, vp, sz);
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_ECC_SM2_LOCAL_EPH_KEY);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(&gctx->sm2_ctx.sm2_ctx.local_eph_keyid, vp, sz);
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_ECC_SM2_PEER_EPH_KEY);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(&gctx->sm2_ctx.sm2_ctx.peer_eph_keyid, vp, sz);
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_ECC_SM2_INITIATOR_ID);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (sz > 0) {
            //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
            gctx->sm2_ctx.sm2_ctx.initiator_id = OPENSSL_malloc(sz);
            if (gctx->sm2_ctx.sm2_ctx.initiator_id == NULL) {
                Log_Error("[%s:%d] malloc sm2 initiator_id failed\n", __func__, __LINE__);
                return 0;
            }
            //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
            memcpy(gctx->sm2_ctx.sm2_ctx.initiator_id, vp, sz);
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            gctx->sm2_ctx.sm2_ctx.initiator_id_len = sz;
            free_vp(&vp);
        }
    }
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_ECC_SM2_RESPONDER_ID);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (sz > 0) {
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
            //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
            gctx->sm2_ctx.sm2_ctx.responder_id = OPENSSL_malloc(sz);
            if (gctx->sm2_ctx.sm2_ctx.responder_id == NULL) {
                Log_Error("[%s:%d] malloc sm2 responder_id failed\n", __func__, __LINE__);
                return 0;
            }
            //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
            memcpy(gctx->sm2_ctx.sm2_ctx.responder_id, vp, sz);
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            gctx->sm2_ctx.sm2_ctx.responder_id_len = sz;
            free_vp(&vp);
        }
    }
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_ECC_SM2_ROLE);
    if (p != NULL) {
        int role;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_int(p, &role)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0    ;
        }
        gctx->sm2_ctx.sm2_ctx.role = role;
    }

    return 1;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static const OSSL_PARAM *sm2_gen_settable_params(ossl_unused void *genctx,
                                                 ossl_unused void *provctx)
{
    static OSSL_PARAM settable[] = {
        OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
        OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_UID, NULL, 0),
        OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_DIGEST, NULL, 0),
        OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PUB_KEY, NULL, 0),
        OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_LOCAL_EPH_KEY, NULL, 0),
        OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_PEER_EPH_KEY, NULL, 0),
        OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_INITIATOR_ID, NULL, 0),
        OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_RESPONDER_ID, NULL, 0),
        OSSL_PARAM_int(OSSL_HSM_ECC_SM2_ROLE, NULL),
        OSSL_PARAM_END
    };
    return settable;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Gen context init
 *
 * @param[in] key: The sm2 key
 * @param[in] gctx: The context of gen key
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
static int key_gen_context_init(HSM_SM2_KEY *key, struct hsm_sm2_gen_ctx *gctx)
{
    key->sm2_key.keyid = gctx->sm2_ctx.keyid;
    key->sm2_key.peer_keyid = gctx->sm2_ctx.peer_keyid;
    key->sm2_key.sm2_ctx.local_eph_keyid = gctx->sm2_ctx.sm2_ctx.local_eph_keyid;
    key->sm2_key.sm2_ctx.peer_eph_keyid = gctx->sm2_ctx.sm2_ctx.peer_eph_keyid;

    if (1 == gctx->dgst_set) {
	    memcpy(key->dgst, gctx->dgst, sizeof(gctx->dgst));
        key->dgst_set = 1;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (gctx->sm2_ctx.sm2_ctx.id_len > 0) {
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        key->sm2_key.sm2_ctx.id = OPENSSL_malloc(gctx->sm2_ctx.sm2_ctx.id_len);
        if (key->sm2_key.sm2_ctx.id == NULL) {
            Log_Error("[%s:%d] malloc sm2 id failed\n", __func__, __LINE__);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(key->sm2_key.sm2_ctx.id, gctx->sm2_ctx.sm2_ctx.id, gctx->sm2_ctx.sm2_ctx.id_len);
        key->sm2_key.sm2_ctx.id_len = gctx->sm2_ctx.sm2_ctx.id_len;
        key->sm2_key.sm2_ctx.id_set = gctx->sm2_ctx.sm2_ctx.id_set;
    }
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (gctx->sm2_ctx.sm2_ctx.initiator_id_len > 0) {
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        key->sm2_key.sm2_ctx.initiator_id = OPENSSL_malloc(gctx->sm2_ctx.sm2_ctx.initiator_id_len);
        if (key->sm2_key.sm2_ctx.initiator_id == NULL) {
            Log_Error("[%s:%d] malloc sm2 id failed\n", __func__, __LINE__);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(key->sm2_key.sm2_ctx.initiator_id, gctx->sm2_ctx.sm2_ctx.initiator_id,
                gctx->sm2_ctx.sm2_ctx.initiator_id_len);
        key->sm2_key.sm2_ctx.initiator_id_len = gctx->sm2_ctx.sm2_ctx.initiator_id_len;
    }
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (gctx->sm2_ctx.sm2_ctx.responder_id_len > 0) {
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        key->sm2_key.sm2_ctx.responder_id = OPENSSL_malloc(gctx->sm2_ctx.sm2_ctx.responder_id_len);
        if (key->sm2_key.sm2_ctx.responder_id == NULL) {
            Log_Error("[%s:%d] malloc sm2 id failed\n", __func__, __LINE__);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(key->sm2_key.sm2_ctx.responder_id, gctx->sm2_ctx.sm2_ctx.responder_id,
                gctx->sm2_ctx.sm2_ctx.responder_id_len);
        key->sm2_key.sm2_ctx.responder_id_len = gctx->sm2_ctx.sm2_ctx.responder_id_len;
    }

    key->sm2_key.sm2_ctx.role = gctx->sm2_ctx.sm2_ctx.role;

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 gen
 *
 * @param[in] genctx: The context of gen key
 * @param[in] cb: The callcack point
 * @param[in] cbarg: The value of cbarg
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
static void *sm2_gen(void *genctx, OSSL_CALLBACK *cb, void *cbarg)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct hsm_sm2_gen_ctx *gctx = (struct hsm_sm2_gen_ctx *)genctx;
    HSM_SM2_KEY *key;
    int ret;

    if ((key = ossl_sm2_key_new(gctx->libctx)) == NULL) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        ERR_raise(ERR_LIB_PROV, ERR_R_MALLOC_FAILURE);
        return NULL;
    }

    ret = key_gen_context_init(key, gctx);
	if (ret != 1) {
        OPENSSL_free(key);
		Log_Error("[%s:%d] init key gen init fail with error code 0x%x\n", __func__, __LINE__, ret);
        //coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
		return NULL;
	}

    return key;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free gen context
 *
 * @param[in] genctx: The context of gen key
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void sm2_gen_cleanup(void *genctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct hsm_sm2_gen_ctx *gctx = (struct hsm_sm2_gen_ctx *)genctx;
    if (gctx->sm2_ctx.sm2_ctx.id != NULL) {
        OPENSSL_free(gctx->sm2_ctx.sm2_ctx.id);
        gctx->sm2_ctx.sm2_ctx.id = NULL;
        gctx->sm2_ctx.sm2_ctx.id_len  = 0;
        gctx->sm2_ctx.sm2_ctx.id_set = 0;
    }
    if (gctx->sm2_ctx.sm2_ctx.initiator_id != NULL) {
        OPENSSL_free(gctx->sm2_ctx.sm2_ctx.initiator_id);
        gctx->sm2_ctx.sm2_ctx.initiator_id = NULL;
        gctx->sm2_ctx.sm2_ctx.initiator_id_len  = 0;
    }
    if (gctx->sm2_ctx.sm2_ctx.responder_id != NULL) {
        OPENSSL_free(gctx->sm2_ctx.sm2_ctx.responder_id);
        gctx->sm2_ctx.sm2_ctx.responder_id = NULL;
        gctx->sm2_ctx.sm2_ctx.responder_id_len  = 0;
    }

    OPENSSL_free(gctx);
}

const OSSL_DISPATCH ossl_sm2_legacy_keymgmt_functions[] = {
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_NEW, (void (*)(void))sm2_new },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_FREE, (void (*)(void))sm2_free },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GET_PARAMS, (void (*) (void))sm2_get_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GETTABLE_PARAMS, (void (*) (void))sm2_gettable_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_SET_PARAMS, (void (*) (void))sm2_set_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_SETTABLE_PARAMS, (void (*) (void))sm2_settable_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_HAS, (void (*)(void))sm2_has },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_MATCH, (void (*)(void))sm2_match },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_IMPORT, (void (*)(void))sm2_import },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_IMPORT_TYPES, (void (*)(void))sm2_imexport_types },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_EXPORT, (void (*)(void))sm2_export },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_EXPORT_TYPES, (void (*)(void))sm2_imexport_types },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GEN_INIT, (void (*)(void))sm2_gen_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GEN_SET_PARAMS, (void (*)(void))sm2_gen_set_params },
    { OSSL_FUNC_KEYMGMT_GEN_SETTABLE_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
        (void (*)(void))sm2_gen_settable_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GEN, (void (*)(void))sm2_gen },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GEN_CLEANUP, (void (*)(void))sm2_gen_cleanup },
    { 0, NULL }
};
