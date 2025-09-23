/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_pkey_kmgmt.h"

static OSSL_FUNC_keymgmt_new_fn ecx_new;
static OSSL_FUNC_keymgmt_free_fn ecx_free;
static OSSL_FUNC_keymgmt_gen_init_fn ecx_gen_init;
static OSSL_FUNC_keymgmt_gen_fn ecx_gen;
static OSSL_FUNC_keymgmt_gen_cleanup_fn ecx_gen_cleanup;
static OSSL_FUNC_keymgmt_gen_set_params_fn ecx_gen_set_params;
static OSSL_FUNC_keymgmt_gen_settable_params_fn ecx_gen_settable_params;
static OSSL_FUNC_keymgmt_get_params_fn ecx_get_params;
static OSSL_FUNC_keymgmt_gettable_params_fn ecx_gettable_params;
static OSSL_FUNC_keymgmt_set_params_fn ecx_set_params;
static OSSL_FUNC_keymgmt_settable_params_fn ecx_settable_params;
static OSSL_FUNC_keymgmt_has_fn ecx_has;
static OSSL_FUNC_keymgmt_match_fn ecx_match;
static OSSL_FUNC_keymgmt_import_fn ecx_import;
static OSSL_FUNC_keymgmt_import_types_fn ecx_imexport_types;
static OSSL_FUNC_keymgmt_export_fn ecx_export;
static OSSL_FUNC_keymgmt_export_types_fn ecx_imexport_types;

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc ecx new context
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
static HSM_ECX_KEY *ossl_ecx_key_new(OSSL_LIB_CTX *libctx)
{
    HSM_ECX_KEY *ecxkey;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ecxkey = OPENSSL_zalloc(sizeof(*ecxkey));
    if (ecxkey == NULL)
        return NULL;

    ecxkey->libctx = libctx;
    return ecxkey;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free ecx key
 *
 * @param[in] ecxkey: The context of new ecxkey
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
static void ossl_ecx_key_free(HSM_ECX_KEY *ecxkey)
{
    OPENSSL_free(ecxkey);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc ecx new context
 *
 * @param[in] provctx: The context of new ecxkey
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
static void *ecx_new(void *provctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    return ossl_ecx_key_new(PROV_LIBCTX_OF(provctx));
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free ecx new context
 *
 * @param[in] ecxkey: The context of new ecxkey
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
static void ecx_free(void *ecxkey)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_ECX_KEY *key = (HSM_ECX_KEY *)ecxkey;
    if (NULL != key->hsm_ecx.eddsa_ctx.eddsa_context) {
        OPENSSL_free(key->hsm_ecx.eddsa_ctx.eddsa_context);
        key->hsm_ecx.eddsa_ctx.eddsa_context = NULL;
        key->hsm_ecx.eddsa_ctx.eddsa_context_len = 0;
    }
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ossl_ecx_key_free(ecxkey);
}

static int ecx_has(const void *keydata, int selection)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    const HSM_ECX_KEY *key = (const HSM_ECX_KEY *)keydata;
    int ok = 0;

    if (key != NULL) {
        ok = 1;
    }
    return ok;
}

static int ecx_match(const void *keydata1, const void *keydata2, int selection)
{
    int ok = 1;

    return ok;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecx import key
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
static int ecx_import(void *keydata, int selection, const OSSL_PARAM params[])
{
    const OSSL_PARAM *p;
    size_t max_len = 1024;
    size_t sz = 0;
    void *vp = NULL;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_ECX_KEY *key = (HSM_ECX_KEY *)keydata;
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
	    memcpy(&key->hsm_ecx.keyid, vp, sz);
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
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(key->group_name, vp, sz);
        key->gname_set = 1;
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
	    memcpy(key->dgst, vp, sz);
        key->dgst_set = 1;
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_EDDSA_CONTEXT);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, (void **)&key->hsm_ecx.eddsa_ctx.eddsa_context, max_len,
                    (size_t *)&key->hsm_ecx.eddsa_ctx.eddsa_context_len)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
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
        key->hsm_ecx.eddsa_ctx.ph_flag = ph_flag;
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
	    memcpy(&key->hsm_ecx.peer_keyid, vp, sz);
        free_vp(&vp);
    }

    return 1;
}

static int ecx_export(void *keydata, int selection, OSSL_CALLBACK *param_cb,
                      void *cbarg)
{
    if (keydata == NULL)
        return 0;

    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM ecx_key_types[] = {
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_GROUP_NAME, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_DIGEST, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_HSM_EDDSA_CONTEXT, NULL, 0),
    OSSL_PARAM_size_t(OSSL_HSM_EDDSA_PHFLAG, NULL),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PUB_KEY, NULL, 0),
    OSSL_PARAM_END
};
/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecx imexport types
 *
 * @param[in] selection: The key selection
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
static const OSSL_PARAM *ecx_imexport_types(int selection)
{
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if ((selection & OSSL_KEYMGMT_SELECT_PRIVATE_KEY) != 0)
        return ecx_key_types;
    return NULL;
}

static int ecx_get_params(void *key, OSSL_PARAM params[])
{
    return 1;
}
/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get ecx table context params
 *
 * @param[in] provctx: The context of new ecxkey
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
static const OSSL_PARAM *ecx_gettable_params(void *provctx)
{
    static const OSSL_PARAM gettable_params[] = {
        OSSL_PARAM_END
    };
    return gettable_params;
}

static int ecx_set_params(void *keydata, const OSSL_PARAM params[])
{
    return 1;
}

static const OSSL_PARAM *ecx_settable_params(void *provctx)
{
    static const OSSL_PARAM settable_params[] = {
        OSSL_PARAM_END
    };
    return settable_params;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecx gen init
 *
 * @param[in] provctx: The context of new ecxkey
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
static void *ecx_gen_init(void *provctx, int selection,
                          const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    OSSL_LIB_CTX *libctx = PROV_LIBCTX_OF(provctx);
    struct hsm_ecx_gen_ctx *gctx;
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
 * @brief Ecx gen set params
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
static int ecx_gen_set_params(void *genctx, const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct hsm_ecx_gen_ctx *gctx = (struct hsm_ecx_gen_ctx *)genctx;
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
	    memcpy(&gctx->keyid, vp, sz);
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
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(gctx->group_name, vp, sz);
        gctx->gname_set = 1;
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
	    memcpy(gctx->dgst, vp, sz);
        gctx->dgst_set = 1;
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_EDDSA_CONTEXT);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, (void **)&gctx->eddsa_ctx.eddsa_context, max_len,
                    (size_t *)&gctx->eddsa_ctx.eddsa_context_len)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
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
        gctx->eddsa_ctx.ph_flag = ph_flag;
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
	    memcpy(&gctx->peer_keyid, vp, sz);
        free_vp(&vp);
    }

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Set ecx table context params
 *
 * @param[in] genctx: The context of gen key
 * @param[in] provctx: The context of gen key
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
static const OSSL_PARAM *ecx_gen_settable_params(ossl_unused void *genctx,
                                                 ossl_unused void *provctx)
{
    static OSSL_PARAM settable[] = {
        OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
        OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_GROUP_NAME, NULL, 0),
        OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_DIGEST, NULL, 0),
        OSSL_PARAM_octet_string(OSSL_HSM_EDDSA_CONTEXT, NULL, 0),
        OSSL_PARAM_size_t(OSSL_HSM_EDDSA_PHFLAG, NULL),
        OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PUB_KEY, NULL, 0),
        OSSL_PARAM_END
    };
    return settable;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Gen context init
 *
 * @param[in] key: The ecx key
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
static int key_gen_context_init(HSM_ECX_KEY *key, struct hsm_ecx_gen_ctx *gctx)
{
    key->hsm_ecx.keyid = gctx->keyid;
    key->hsm_ecx.peer_keyid = gctx->peer_keyid;

    if (gctx->gname_set) {
        key->gname_set = 1;
	    memcpy(key->group_name, gctx->group_name, sizeof(gctx->group_name));
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (gctx->eddsa_ctx.eddsa_context_len > 0) {
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        key->hsm_ecx.eddsa_ctx.eddsa_context = OPENSSL_malloc((size_t)gctx->eddsa_ctx.eddsa_context_len);
		if (key->hsm_ecx.eddsa_ctx.eddsa_context == NULL) {
			Log_Error("[%s:%d] malloc len %d context buffer fail\n",
                    __func__, __LINE__, gctx->eddsa_ctx.eddsa_context_len);
			return 0;
		}

        memcpy(key->hsm_ecx.eddsa_ctx.eddsa_context, gctx->eddsa_ctx.eddsa_context,
              gctx->eddsa_ctx.eddsa_context_len);
        key->hsm_ecx.eddsa_ctx.eddsa_context_len = gctx->eddsa_ctx.eddsa_context_len;
    }

    key->hsm_ecx.eddsa_ctx.ph_flag = gctx->eddsa_ctx.ph_flag;
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecx gen
 *
 * @param[in] genctx:  The context of gen key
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
static void *ecx_gen(void *genctx, OSSL_CALLBACK *cb, void *cbarg)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct hsm_ecx_gen_ctx *gctx = (struct hsm_ecx_gen_ctx *)genctx;
    HSM_ECX_KEY *key;
    int ret;

    if ((key = ossl_ecx_key_new(gctx->libctx)) == NULL) {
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
 * @param[in] genctx:  The context of gen key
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
static void ecx_gen_cleanup(void *genctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct hsm_ecx_gen_ctx *gctx = (struct hsm_ecx_gen_ctx *)genctx;
    if (NULL != gctx->eddsa_ctx.eddsa_context) {
        OPENSSL_free(gctx->eddsa_ctx.eddsa_context);
        gctx->eddsa_ctx.eddsa_context = NULL;
        gctx->eddsa_ctx.eddsa_context_len = 0;
    }
    OPENSSL_free(gctx);
}

const OSSL_DISPATCH ossl_ecx_legacy_keymgmt_functions[] = {
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_NEW, (void (*)(void))ecx_new },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_FREE, (void (*)(void))ecx_free },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GET_PARAMS, (void (*) (void))ecx_get_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GETTABLE_PARAMS, (void (*) (void))ecx_gettable_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_SET_PARAMS, (void (*) (void))ecx_set_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_SETTABLE_PARAMS, (void (*) (void))ecx_settable_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_HAS, (void (*)(void))ecx_has },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_MATCH, (void (*)(void))ecx_match },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_IMPORT, (void (*)(void))ecx_import },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_IMPORT_TYPES, (void (*)(void))ecx_imexport_types },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_EXPORT, (void (*)(void))ecx_export },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_EXPORT_TYPES, (void (*)(void))ecx_imexport_types },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GEN_INIT, (void (*)(void))ecx_gen_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GEN_SET_PARAMS, (void (*)(void))ecx_gen_set_params },
    { OSSL_FUNC_KEYMGMT_GEN_SETTABLE_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
        (void (*)(void))ecx_gen_settable_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GEN, (void (*)(void))ecx_gen },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GEN_CLEANUP, (void (*)(void))ecx_gen_cleanup },
    { 0, NULL }
};
