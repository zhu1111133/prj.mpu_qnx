/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_pkey_sm2.h"
#include "hsm_provider_pkey_kmgmt.h"

static OSSL_FUNC_keyexch_newctx_fn sm2_newctx;
static OSSL_FUNC_keyexch_init_fn sm2_init;
static OSSL_FUNC_keyexch_set_peer_fn sm2_set_peer;
static OSSL_FUNC_keyexch_derive_fn sm2_derive;
static OSSL_FUNC_keyexch_freectx_fn sm2_freectx;
static OSSL_FUNC_keyexch_dupctx_fn sm2_dupctx;
static OSSL_FUNC_keyexch_set_ctx_params_fn sm2_set_ctx_params;
static OSSL_FUNC_keyexch_settable_ctx_params_fn sm2_settable_ctx_params;
static OSSL_FUNC_keyexch_get_ctx_params_fn sm2_get_ctx_params;
static OSSL_FUNC_keyexch_gettable_ctx_params_fn sm2_gettable_ctx_params;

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
    PROV_SM2_CTX *pectx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    pectx = OPENSSL_zalloc(sizeof(*pectx));
    if (pectx == NULL)
        return NULL;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    pectx->libctx = PROV_LIBCTX_OF(provctx);
    return (void *)pectx;
}

static int hsm_provider_pkey_sm2_derive_init(hsm_asym_sm2 *hsm_sm2)
{
	uint32_t algo;
	hb_kpp_config kpp_config;
    key_serial_t local_keyid;
    key_serial_t local_eph_keyid;
	int ret;

	algo = TA_ALG_SM2_KEP;

	local_keyid = hsm_sm2->keyid;
	local_eph_keyid = hsm_sm2->sm2_ctx.local_eph_keyid;

	memset(&kpp_config, 0, sizeof(kpp_config));
	kpp_config.own_key = (uint8_t *)&local_keyid;
	kpp_config.own_keylen = (uint32_t)sizeof(local_keyid);
	kpp_config.own_eph_key = (uint8_t *)&local_eph_keyid;
	kpp_config.own_eph_keylen = (uint32_t)sizeof(local_eph_keyid);
	kpp_config.algo = algo;

	ret = (int)hb_kpp_init(&hsm_sm2->context, &kpp_config);
	if (ret) {
		Log_Error("init sm2 derive fail with error code 0x%x\n", ret);
		return -1;
	}

	hsm_sm2->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

static int hsm_provider_pkey_sm2_derive_setparam(hsm_asym_sm2 *hsm_sm2)
{
	struct hb_sm2_kep_param params;
	struct hb_asym_sm2_ctx *sm2_ctx;
    key_serial_t peer_eph_keyid;
	int ret;

	memset(&params, 0, sizeof(struct hb_sm2_kep_param));

	sm2_ctx = &hsm_sm2->sm2_ctx;

	peer_eph_keyid = sm2_ctx->peer_eph_keyid;

	params.peer_eph_key = (uint8_t *)&peer_eph_keyid;
	params.peer_eph_keylen = (uint32_t)sizeof(peer_eph_keyid);
	params.role = sm2_ctx->role;
	params.initiatorid = sm2_ctx->initiator_id;
	params.initiatoridlen = sm2_ctx->initiator_id_len;
	params.responderid = sm2_ctx->responder_id;
	params.responderidlen = sm2_ctx->responder_id_len;
	ret = (int)hb_kpp_sm2_set_param(&hsm_sm2->context, &params);
	if (ret) {
		Log_Error("sm2 derive set params fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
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
    size_t max_len = INT_MAX;
    size_t sz = 0;
    void *vp = NULL;
    hsm_asym_sm2 *hsm_sm2;
    const OSSL_PARAM *p;

    hsm_sm2 = &actx->hsm_sm2;
    p = OSSL_PARAM_locate_const(params, OSSL_PKEY_PARAM_PRIV_KEY);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(&hsm_sm2->keyid, vp, sz);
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
	    memcpy(&hsm_sm2->peer_keyid, vp, sz);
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
	    memcpy(&hsm_sm2->sm2_ctx.local_eph_keyid, vp, sz);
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
	    memcpy(&hsm_sm2->sm2_ctx.peer_eph_keyid, vp, sz);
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
            if (hsm_sm2->sm2_ctx.initiator_id != NULL) {
                OPENSSL_free(hsm_sm2->sm2_ctx.initiator_id);
                hsm_sm2->sm2_ctx.initiator_id = NULL;
                hsm_sm2->sm2_ctx.initiator_id_len = 0;
	        }
            //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
            hsm_sm2->sm2_ctx.initiator_id = OPENSSL_malloc(sz);
            if (hsm_sm2->sm2_ctx.initiator_id == NULL) {
                Log_Error("[%s:%d] malloc sm2 initiator_id failed\n", __func__, __LINE__);
                return 0;
            }
            //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
            memcpy(hsm_sm2->sm2_ctx.initiator_id, vp, sz);
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            hsm_sm2->sm2_ctx.initiator_id_len = sz;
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
            if (hsm_sm2->sm2_ctx.responder_id != NULL) {
                OPENSSL_free(hsm_sm2->sm2_ctx.responder_id);
                hsm_sm2->sm2_ctx.responder_id = NULL;
                hsm_sm2->sm2_ctx.responder_id_len = 0;
            }
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
            //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
            hsm_sm2->sm2_ctx.responder_id = OPENSSL_malloc(sz);
            if (hsm_sm2->sm2_ctx.responder_id == NULL) {
                Log_Error("[%s:%d] malloc sm2 responder_id failed\n", __func__, __LINE__);
                return 0;
            }
            //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
            memcpy(hsm_sm2->sm2_ctx.responder_id, vp, sz);
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            hsm_sm2->sm2_ctx.responder_id_len = sz;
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
        hsm_sm2->sm2_ctx.role = role;
    }

    return 1;
}


/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Sm2 init
 *
 * @param[in] vpsm2ctx: The context of new sm2
 * @param[in] vsm2: The context of new sm2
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
static int sm2_init(void *vpsm2ctx, void *vsm2, const OSSL_PARAM params[])
{
	int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *actx = (PROV_SM2_CTX *)vpsm2ctx;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_SM2_KEY *skey = (HSM_SM2_KEY *)vsm2;

	if (vpsm2ctx == NULL) {
		Log_Error("null parameter %p\n", vpsm2ctx);
		return 0;
	}


    actx->hsm_sm2.keyid = skey->sm2_key.keyid;
    actx->hsm_sm2.peer_keyid = skey->sm2_key.peer_keyid;
    actx->hsm_sm2.sm2_ctx.local_eph_keyid = skey->sm2_key.sm2_ctx.local_eph_keyid;
    actx->hsm_sm2.sm2_ctx.peer_eph_keyid = skey->sm2_key.sm2_ctx.peer_eph_keyid;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (skey->sm2_key.sm2_ctx.initiator_id_len > 0) {
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        actx->hsm_sm2.sm2_ctx.initiator_id = OPENSSL_malloc(skey->sm2_key.sm2_ctx.initiator_id_len);
        if (actx->hsm_sm2.sm2_ctx.initiator_id == NULL) {
            Log_Error("[%s:%d] malloc sm2 id failed\n", __func__, __LINE__);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(actx->hsm_sm2.sm2_ctx.initiator_id, skey->sm2_key.sm2_ctx.initiator_id,
                skey->sm2_key.sm2_ctx.initiator_id_len);
        actx->hsm_sm2.sm2_ctx.initiator_id_len = skey->sm2_key.sm2_ctx.initiator_id_len;
    }
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (skey->sm2_key.sm2_ctx.responder_id_len > 0) {
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        actx->hsm_sm2.sm2_ctx.responder_id = OPENSSL_malloc(skey->sm2_key.sm2_ctx.responder_id_len);
        if (actx->hsm_sm2.sm2_ctx.responder_id == NULL) {
            Log_Error("[%s:%d] malloc sm2 id failed\n", __func__, __LINE__);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(actx->hsm_sm2.sm2_ctx.responder_id, skey->sm2_key.sm2_ctx.responder_id,
                skey->sm2_key.sm2_ctx.responder_id_len);
        actx->hsm_sm2.sm2_ctx.responder_id_len = skey->sm2_key.sm2_ctx.responder_id_len;
    }
    actx->hsm_sm2.sm2_ctx.role =skey->sm2_key.sm2_ctx.role;

    ret = sm2_deal_params(actx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] sm2 deal params failed\n", __func__, __LINE__);
        return 0;
    }

    return 1;
}

static int sm2_set_peer(void *vpsm2ctx, void *vsm2)
{
    return 1;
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
	hsm_asym_sm2 *hsm_sm2;
    hsm_sm2 = &actx->hsm_sm2;

	hsm_sm2->keyid = -1;

    if (hsm_sm2->sm2_ctx.initiator_id != NULL) {
    	OPENSSL_free(hsm_sm2->sm2_ctx.initiator_id);
        hsm_sm2->sm2_ctx.initiator_id = NULL;
        hsm_sm2->sm2_ctx.initiator_id_len = 0;
	}

	if (hsm_sm2->sm2_ctx.responder_id != NULL) {
    	OPENSSL_free(hsm_sm2->sm2_ctx.responder_id);
        hsm_sm2->sm2_ctx.responder_id = NULL;
        hsm_sm2->sm2_ctx.responder_id_len = 0;
	}

    OPENSSL_free(actx);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Dupct sm2 context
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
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
    if (srcctx->hsm_sm2.sm2_ctx.initiator_id_len > 0) {
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        dstctx->hsm_sm2.sm2_ctx.initiator_id = OPENSSL_malloc(srcctx->hsm_sm2.sm2_ctx.initiator_id_len);
        if (dstctx->hsm_sm2.sm2_ctx.initiator_id == NULL) {
            OPENSSL_free(dstctx);
            Log_Error("[%s:%d] malloc sm2 initiator_id failed\n", __func__, __LINE__);
            //coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
            return NULL;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
        memcpy(dstctx->hsm_sm2.sm2_ctx.initiator_id, srcctx->hsm_sm2.sm2_ctx.initiator_id,
                srcctx->hsm_sm2.sm2_ctx.initiator_id_len);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
        dstctx->hsm_sm2.sm2_ctx.initiator_id_len = srcctx->hsm_sm2.sm2_ctx.initiator_id_len;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (srcctx->hsm_sm2.sm2_ctx.responder_id_len > 0) {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        dstctx->hsm_sm2.sm2_ctx.responder_id = OPENSSL_malloc(srcctx->hsm_sm2.sm2_ctx.responder_id_len);
        if (dstctx->hsm_sm2.sm2_ctx.responder_id == NULL) {
            if (dstctx->hsm_sm2.sm2_ctx.initiator_id != NULL) {
                OPENSSL_free(dstctx->hsm_sm2.sm2_ctx.initiator_id);
            }
            OPENSSL_free(dstctx);
            Log_Error("[%s:%d] malloc sm2 responder_id failed\n", __func__, __LINE__);
            //coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
            return NULL;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
        memcpy(dstctx->hsm_sm2.sm2_ctx.responder_id, srcctx->hsm_sm2.sm2_ctx.responder_id,
                srcctx->hsm_sm2.sm2_ctx.responder_id_len);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
        dstctx->hsm_sm2.sm2_ctx.responder_id_len = srcctx->hsm_sm2.sm2_ctx.responder_id_len;
    }

    return dstctx;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Set sm2 context params
 *
 * @param[in] vpsm2ctx: The context of new sm2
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
static int sm2_set_ctx_params(void *vpsm2ctx, const OSSL_PARAM params[])
{
    int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *pectx = (PROV_SM2_CTX *)vpsm2ctx;

    ret = sm2_deal_params(pectx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] sm2 deal params failed\n", __func__, __LINE__);
        return 0;
    }

    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_settable_ctx_params[] = {

    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PUB_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_LOCAL_EPH_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_PEER_EPH_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_INITIATOR_ID, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_HSM_ECC_SM2_RESPONDER_ID, NULL, 0),
    OSSL_PARAM_int(OSSL_HSM_ECC_SM2_ROLE, NULL),
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Set sm2 table context params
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
static const OSSL_PARAM *sm2_settable_ctx_params(ossl_unused void *vpsm2ctx,
                                           ossl_unused void *provctx)
{
    return known_settable_ctx_params;
}

static int sm2_get_ctx_params(void *vpsm2ctx, OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *pectx = (PROV_SM2_CTX *)vpsm2ctx;

    if (pectx == NULL)
        return 0;

    return 1;
}

 //coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_gettable_ctx_params[] = {
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get sm2 table context params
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

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Derive sm2
 *
 * @param[in] vpsm2ctx: The context of new sm2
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
 * @callgraphqq
 * @callergraph
 * @design
 */
static int sm2_derive(void *vpsm2ctx, unsigned char *secret,
                size_t *psecretlen, size_t outlen)
{
    int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_SM2_CTX *actx = (PROV_SM2_CTX *)vpsm2ctx;
    hsm_asym_sm2 *hsm_sm2;
	key_serial_t peer_keyid;

    if (secret == NULL && psecretlen != NULL) {
        *psecretlen = HSM_SM2_EXCH_MAX_OUTLENGTH;
        return 1;
    }

    hsm_sm2 = &actx->hsm_sm2;
    peer_keyid = hsm_sm2->peer_keyid;

    if ((hsm_sm2->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
        ret = hsm_provider_pkey_sm2_derive_init(hsm_sm2);
        if (ret != 1) {
            Log_Error("init sm2 derive fail with error code 0x%x\n", ret);
            return -1;
        }

        ret = hsm_provider_pkey_sm2_derive_setparam(hsm_sm2);
        if (ret != 1) {
            Log_Error("sm2 derive set params fail with error code 0x%x\n", ret);
            return -1;
        }

        hsm_sm2->flag |= HSM_CRYPTO_CTX_FLAG_INIT_DONE;
    }

	ret = (int)hb_kpp_derive_key(&hsm_sm2->context, (uint8_t *)&peer_keyid, (uint32_t)sizeof(peer_keyid),
                                 secret, (uint32_t *)psecretlen);
	if (ret) {
		Log_Error("ec derive fail with error code 0x%x\n", ret);
		return -1;
	}

	if (hsm_sm2->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
		hb_kpp_destroy(&hsm_sm2->context);
		hsm_sm2->flag = 0;
	}

    return 1;
}

const OSSL_DISPATCH ossl_sm2_keyexch_functions[] = {
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_NEWCTX, (void (*)(void))sm2_newctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_INIT, (void (*)(void))sm2_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_DERIVE, (void (*)(void))sm2_derive },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_SET_PEER, (void (*)(void))sm2_set_peer },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_FREECTX, (void (*)(void))sm2_freectx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_DUPCTX, (void (*)(void))sm2_dupctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_SET_CTX_PARAMS, (void (*)(void))sm2_set_ctx_params },
    { OSSL_FUNC_KEYEXCH_SETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_settable_ctx_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_KEYEXCH_GET_CTX_PARAMS, (void (*)(void))sm2_get_ctx_params },
    { OSSL_FUNC_KEYEXCH_GETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))sm2_gettable_ctx_params },
    { 0, NULL }
};
