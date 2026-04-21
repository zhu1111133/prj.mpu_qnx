/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_pkey_kmgmt.h"

static OSSL_FUNC_keymgmt_new_fn rsa_new;
static OSSL_FUNC_keymgmt_free_fn rsa_free;
static OSSL_FUNC_keymgmt_gen_init_fn rsa_gen_init;
static OSSL_FUNC_keymgmt_gen_fn rsa_gen;
static OSSL_FUNC_keymgmt_gen_cleanup_fn rsa_gen_cleanup;
static OSSL_FUNC_keymgmt_gen_set_params_fn rsa_gen_set_params;
static OSSL_FUNC_keymgmt_gen_settable_params_fn rsa_gen_settable_params;
static OSSL_FUNC_keymgmt_get_params_fn rsa_get_params;
static OSSL_FUNC_keymgmt_gettable_params_fn rsa_gettable_params;
static OSSL_FUNC_keymgmt_set_params_fn rsa_set_params;
static OSSL_FUNC_keymgmt_settable_params_fn rsa_settable_params;
static OSSL_FUNC_keymgmt_has_fn rsa_has;
static OSSL_FUNC_keymgmt_match_fn rsa_match;
static OSSL_FUNC_keymgmt_import_fn rsa_import;
static OSSL_FUNC_keymgmt_import_types_fn rsa_imexport_types;
static OSSL_FUNC_keymgmt_export_fn rsa_export;
static OSSL_FUNC_keymgmt_export_types_fn rsa_imexport_types;

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc rsa new context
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
static HSM_RSA_KEY *ossl_rsa_key_new(OSSL_LIB_CTX *libctx)
{
    HSM_RSA_KEY *rsakey;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    rsakey = OPENSSL_zalloc(sizeof(*rsakey));
    if (rsakey == NULL)
        return NULL;

    rsakey->libctx = libctx;
    return rsakey;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free rsa key
 *
 * @param[in] rsakey: The context of new rsakey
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
static void ossl_rsa_key_free(HSM_RSA_KEY *rsakey)
{
    OPENSSL_free(rsakey);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc rsa new context
 *
 * @param[in] provctx: The context of new rsakey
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
static void *rsa_new(void *provctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    return ossl_rsa_key_new(PROV_LIBCTX_OF(provctx));
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free rsa new context
 *
 * @param[in] rsakey: The context of new rsakey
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
static void rsa_free(void *rsakey)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_RSA_KEY *key = (HSM_RSA_KEY *)rsakey;

    if (key->rsa_key.label != NULL) {
        OPENSSL_free(key->rsa_key.label);
        key->rsa_key.label = NULL;
        key->rsa_key.label_len = 0;
    }
    ossl_rsa_key_free(key);
}

static int rsa_has(const void *keydata, int selection)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    const HSM_RSA_KEY *key = (const HSM_RSA_KEY *)keydata;
    int ok = 0;

    if (key != NULL) {
        ok = 1;
    }
    return ok;
}

static int rsa_match(const void *keydata1, const void *keydata2, int selection)
{
    int ok = 1;

    return ok;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa import key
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
static int rsa_import(void *keydata, int selection, const OSSL_PARAM params[])
{
    const OSSL_PARAM *p;
    size_t max_len = 1024;
    size_t sz = 0;
    void *vp = NULL;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_RSA_KEY *key = (HSM_RSA_KEY *)keydata;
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
	    memcpy(&key->rsa_key.keyid, vp, sz);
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
	    memcpy(key->dgst, vp, sz);
        key->dgst_set = 1;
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
        key->rsa_key.pad_mode = padmode;
    }
    p = OSSL_PARAM_locate_const(params, OSSL_PKEY_PARAM_RSA_PSS_SALTLEN);
    if (p != NULL) {
        int saltlen;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_int(p, &saltlen)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0    ;
        }
        key->rsa_key.saltlen = saltlen;
    }
    p = OSSL_PARAM_locate_const(params, OSSL_ASYM_CIPHER_PARAM_OAEP_LABEL);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, (void **)&key->rsa_key.label, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
        key->rsa_key.label_len = sz;
    }

    return 1;
}

static int rsa_export(void *keydata, int selection, OSSL_CALLBACK *param_cb,
                      void *cbarg)
{
    if (keydata == NULL)
        return 0;

    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM rsa_key_types[] = {
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_RSA_DIGEST, NULL, 0),
    OSSL_PARAM_int(OSSL_PKEY_PARAM_PAD_MODE, 0),
    OSSL_PARAM_int(OSSL_PKEY_PARAM_RSA_PSS_SALTLEN, 0),
    OSSL_PARAM_octet_string(OSSL_ASYM_CIPHER_PARAM_OAEP_LABEL, NULL, 0),
    OSSL_PARAM_END
};
static const OSSL_PARAM *rsa_imexport_types(int selection)
{
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if ((selection & OSSL_KEYMGMT_SELECT_PRIVATE_KEY) != 0)
        return rsa_key_types;
    return NULL;
}

static int rsa_get_params(void *key, OSSL_PARAM params[])
{
    return 1;
}

static const OSSL_PARAM *rsa_gettable_params(void *provctx)
{
    static const OSSL_PARAM gettable_params[] = {
        OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
        OSSL_PARAM_END
    };
    return gettable_params;
}

static int rsa_set_params(void *keydata, const OSSL_PARAM params[])
{
    return 1;
}

static const OSSL_PARAM *rsa_settable_params(void *provctx)
{
    static const OSSL_PARAM settable_params[] = {
        OSSL_PARAM_END
    };
    return settable_params;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa gen init
 *
 * @param[in] provctx: The context of new rsakey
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
static void *rsa_gen_init(void *provctx, int selection,
                          const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    OSSL_LIB_CTX *libctx = PROV_LIBCTX_OF(provctx);
    struct hsm_rsa_gen_ctx *gctx;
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
 * @brief Rsa gen set params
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
static int rsa_gen_set_params(void *genctx, const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct hsm_rsa_gen_ctx *gctx = (struct hsm_rsa_gen_ctx *)genctx;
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
	    memcpy(&gctx->rsa_ctx.keyid, vp, sz);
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
	    memcpy(gctx->dgst, vp, sz);
        gctx->dgst_set = 1;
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
        gctx->rsa_ctx.pad_mode = padmode;
    }
    p = OSSL_PARAM_locate_const(params, OSSL_PKEY_PARAM_RSA_PSS_SALTLEN);
    if (p != NULL) {
        int saltlen;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_int(p, &saltlen)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0    ;
        }
        gctx->rsa_ctx.saltlen = saltlen;
    }
    p = OSSL_PARAM_locate_const(params, OSSL_ASYM_CIPHER_PARAM_OAEP_LABEL);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, (void **)&gctx->rsa_ctx.label, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
        gctx->rsa_ctx.label_len = sz;
    }

    return 1;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static const OSSL_PARAM *rsa_gen_settable_params(ossl_unused void *genctx,
                                                 ossl_unused void *provctx)
{
    static OSSL_PARAM settable[] = {
        OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
        OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_RSA_DIGEST, NULL, 0),
        OSSL_PARAM_int(OSSL_PKEY_PARAM_PAD_MODE, 0),
        OSSL_PARAM_int(OSSL_PKEY_PARAM_RSA_PSS_SALTLEN, 0),
        OSSL_PARAM_octet_string(OSSL_ASYM_CIPHER_PARAM_OAEP_LABEL, NULL, 0),
        OSSL_PARAM_END
    };
    return settable;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Gen context init
 *
 * @param[in] key: The rsa key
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
static int key_gen_context_init(HSM_RSA_KEY *key, struct hsm_rsa_gen_ctx *gctx)
{
    key->rsa_key.keyid = gctx->rsa_ctx.keyid;

    if (1 == gctx->dgst_set) {
	    memcpy(key->dgst, gctx->dgst, sizeof(gctx->dgst));
        key->dgst_set = 1;
    }

    key->rsa_key.pad_mode = gctx->rsa_ctx.pad_mode;

    key->rsa_key.saltlen = gctx->rsa_ctx.saltlen;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (gctx->rsa_ctx.label_len > 0) {
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        key->rsa_key.label = OPENSSL_malloc(gctx->rsa_ctx.label_len);
        memcpy(key->rsa_key.label, gctx->rsa_ctx.label, gctx->rsa_ctx.label_len);
        key->rsa_key.label_len = gctx->rsa_ctx.label_len;
    }
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Rsa gen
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
static void *rsa_gen(void *genctx, OSSL_CALLBACK *cb, void *cbarg)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct hsm_rsa_gen_ctx *gctx = (struct hsm_rsa_gen_ctx *)genctx;
    HSM_RSA_KEY *key;
    int ret;

    if ((key = ossl_rsa_key_new(gctx->libctx)) == NULL) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        ERR_raise(ERR_LIB_PROV, ERR_R_MALLOC_FAILURE);
        return NULL;
    }

    ret = key_gen_context_init(key, gctx);
	if (ret != 1) {
		Log_Error("[%s:%d] init key gen init fail with error code 0x%x\n", __func__, __LINE__, ret);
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
static void rsa_gen_cleanup(void *genctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct hsm_rsa_gen_ctx *gctx = (struct hsm_rsa_gen_ctx *)genctx;
    if (gctx->rsa_ctx.label != NULL) {
        OPENSSL_free(gctx->rsa_ctx.label);
        gctx->rsa_ctx.label = NULL;
        gctx->rsa_ctx.label_len = 0;
    }
    OPENSSL_free(gctx);
}

const OSSL_DISPATCH ossl_rsa_legacy_keymgmt_functions[] = {
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_NEW, (void (*)(void))rsa_new },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_FREE, (void (*)(void))rsa_free },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GET_PARAMS, (void (*) (void))rsa_get_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GETTABLE_PARAMS, (void (*) (void))rsa_gettable_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_SET_PARAMS, (void (*) (void))rsa_set_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_SETTABLE_PARAMS, (void (*) (void))rsa_settable_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_HAS, (void (*)(void))rsa_has },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_MATCH, (void (*)(void))rsa_match },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_IMPORT, (void (*)(void))rsa_import },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_IMPORT_TYPES, (void (*)(void))rsa_imexport_types },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_EXPORT, (void (*)(void))rsa_export },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_EXPORT_TYPES, (void (*)(void))rsa_imexport_types },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GEN_INIT, (void (*)(void))rsa_gen_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GEN_SET_PARAMS, (void (*)(void))rsa_gen_set_params },
    { OSSL_FUNC_KEYMGMT_GEN_SETTABLE_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
        (void (*)(void))rsa_gen_settable_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GEN, (void (*)(void))rsa_gen },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYMGMT_GEN_CLEANUP, (void (*)(void))rsa_gen_cleanup },
    { 0, NULL }
};
