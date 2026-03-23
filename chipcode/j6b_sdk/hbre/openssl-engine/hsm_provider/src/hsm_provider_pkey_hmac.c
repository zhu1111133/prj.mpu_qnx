/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_pkey_hmac.h"
#include "hsm_provider_pkey_kmgmt.h"

static OSSL_FUNC_signature_newctx_fn mac_hmac_newctx;
static OSSL_FUNC_signature_digest_sign_init_fn mac_digest_sign_init;
static OSSL_FUNC_signature_digest_sign_update_fn mac_digest_sign_update;
static OSSL_FUNC_signature_digest_sign_final_fn mac_digest_sign_final;
static OSSL_FUNC_signature_freectx_fn mac_freectx;
static OSSL_FUNC_signature_dupctx_fn mac_dupctx;
static OSSL_FUNC_signature_set_ctx_params_fn mac_set_ctx_params;
static OSSL_FUNC_signature_settable_ctx_params_fn mac_hmac_settable_ctx_params;

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc mac new context
 *
 * @param[in] provctx: The context of new mac
 * @param[in] propq: The context of new mac
 * @param[in] macname: e name of mac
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
static void *mac_newctx(void *provctx, const char *propq, const char *macname)
{
    PROV_MAC_CTX *pmacctx;
    hb_hsm_mac_ctx *mctx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    pmacctx = OPENSSL_zalloc(sizeof(PROV_MAC_CTX));
    if (pmacctx == NULL)
        return NULL;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    pmacctx->libctx = PROV_LIBCTX_OF(provctx);
    mctx = &pmacctx->mctx;
    mctx->algo = HSM_HMAC_ALGO;

    return pmacctx;
}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define MAC_NEWCTX(funcname, macname) \
    static void *mac_##funcname##_newctx(void *provctx, const char *propq) \
    { \
        return mac_newctx(provctx, propq, macname); \
    }

MAC_NEWCTX(hmac, "HMAC")

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get the nid from mdname object
 *
 * @param[in] mdname: The md name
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
 //coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int get_nid_from_mdname(const char *mdname)
{
    int ret;

    if (strcmp(mdname, "SHA224") == 0 || strcmp(mdname, "SHA-224") == 0 || strcmp(mdname, "SHA2-224") == 0) {
        ret =  NID_sha224;
    } else if (strcmp(mdname, "SHA256") == 0 || strcmp(mdname, "SHA-256") == 0 || strcmp(mdname, "SHA2-256") == 0) {
        ret = NID_sha256;
    } else if (strcmp(mdname, "SHA384") == 0 || strcmp(mdname, "SHA-384") == 0 || strcmp(mdname, "SHA2-384") == 0) {
        ret = NID_sha384;
    } else if (strcmp(mdname, "SHA512") == 0 || strcmp(mdname, "SHA-512") == 0 || strcmp(mdname, "SHA2-512") == 0) {
        ret =  NID_sha512;
    } else if (strcmp(mdname, "SHA3-224") == 0) {
        ret =  NID_sha3_224;
    } else if (strcmp(mdname, "SHA3-256") == 0) {
        ret = NID_sha3_256;
    } else if (strcmp(mdname, "SHA3-384") == 0) {
        ret = NID_sha3_384;
    } else if (strcmp(mdname, "SHA3-512") == 0) {
        ret = NID_sha3_512;
    } else if (strcmp(mdname, "SM3") == 0) {
        ret = NID_sm3;
    } else {
        ret = -1;
    }

    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Hmac deal params
 *
 * @param[in] pmacctx: The context of new mac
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
static int hmac_deal_params(PROV_MAC_CTX *pmacctx, const OSSL_PARAM params[])
{
    const OSSL_PARAM *p;
    size_t max_len = 1024;
    size_t sz = 0;
    void *vp = NULL;
    char *vpname = NULL;

    p = OSSL_PARAM_locate_const(params, OSSL_PKEY_PARAM_PRIV_KEY);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(&pmacctx->mctx.keyid, vp, sz);
        pmacctx->mctx.keylen = sz;
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_MAC_PARAM_KEY);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(&pmacctx->mctx.keyid, vp, sz);
        pmacctx->mctx.keylen = sz;
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_MAC_PARAM_DIGEST);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        vpname = pmacctx->digest;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_utf8_string(p, &vpname, max_len)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        pmacctx->digest_set = 1;
    }

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Mac digest sign init
 *
 * @param[in] vpmacctx: The context of new mac
 * @param[in] mdname: The md name
 * @param[in] vkey: The key
 * @param[in] params:The input params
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
static int mac_digest_sign_init(void *vpmacctx, const char *mdname, void *vkey,
                                const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_MAC_CTX *pmacctx = (PROV_MAC_CTX *)vpmacctx;
    int ret;
    HSM_MAC_KEY *mackey;
    hb_hsm_mac_ctx *mctx;
    int hmactype;
    const char *dgname = "SHA224";

	if (vpmacctx == NULL) {
		Log_Error("[%s:%d] null parameter %p\n", __func__, __LINE__, vpmacctx);
		return 0;
	}

    mctx = &pmacctx->mctx;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    mackey = (HSM_MAC_KEY *)vkey;
    mctx->keyid = mackey->keyid;
    mctx->keylen = mackey->keylen;

    ret = hmac_deal_params(pmacctx, params);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (1 != ret) {
        Log_Error("[%s:%d] cmac deal params failed\n", __func__, __LINE__);
        return 0;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (1 == mackey->digest_set) {
        dgname = (const char *)mackey->digest;
    } else if (1UL == pmacctx->digest_set) {
        dgname = (const char *)pmacctx->digest;
    } else {
        if (mdname != NULL) {
            dgname = mdname;
        }
    }

    hmactype = get_nid_from_mdname(dgname);
    if (hmactype == -1) {
        Log_Error("[%s:%d] get nid failed, not support %s\n", __func__, __LINE__, dgname);
        return 0;
    }

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    ret = hsm_md_to_hmac_type(hmactype, &mctx->algo);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (ret != 1) {
		Log_Error("[%s:%d] hmac get algo failed\n", __func__, __LINE__);
		return 0;
    }

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    ret = test_get_hash_block_size(mctx->algo, &mctx->block_size);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (ret != 1) {
		Log_Error("[%s:%d] hmac get algo failed\n", __func__, __LINE__);
		return 0;
    }

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Mac update block data
 *
 * @param[in] mctx: The context of new mac
 * @param[in] data: The data to update
 * @param[in] update_len: update length
 * @param[in] actual_len: actual length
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
static int hsm_provider_mac_update_block_data(hb_hsm_mac_ctx *mctx, const void *data, size_t update_len, size_t *actual_len)
{
	TEEC_Result ret;
	size_t block_size;

	block_size = mctx->block_size;

	*actual_len = 0;

	if (mctx->buflen != 0U) {
		/* update first block */
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memcpy(mctx->buf + mctx->buflen, (const uint8_t *)data, block_size - mctx->buflen);
		ret = hb_md_update(&mctx->tee_ctx.context, mctx->buf, block_size);
		if (ret) {
			Log_Error("[%s:%d] mac update len %ld failed error code 0x%x\n", __func__, __LINE__, block_size, ret);
			return 0;
		}
		update_len -= block_size;
		*actual_len += (block_size - mctx->buflen);
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		data += (block_size - mctx->buflen);
		mctx->buflen = 0;
	}

	/* update following block */
	if (update_len) {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ret = hb_md_update(&mctx->tee_ctx.context, data, update_len);
		if (ret)  {
			Log_Error("[%s:%d] mac update failed error code 0x%x update len %ld\n", __func__, __LINE__, ret, update_len);
			return 0;
		}
		*actual_len += update_len;
	}

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Mac digest sign update
 *
 * @param[in] vpmacctx: The context of new mac
 * @param[in] data: The data to update
 * @param[in] data_len: The data length of data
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
static int mac_digest_sign_update(void *vpmacctx, const unsigned char *data,
                           size_t data_len)
{
    hb_hsm_mac_ctx *mctx;
    TEEC_Result ret;
	size_t total_len;
	size_t remain_len;
	size_t update_len;
	size_t actual_len;
	hb_md_config mac_config;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_MAC_CTX *pmacctx = (PROV_MAC_CTX *)vpmacctx;

	if (vpmacctx == NULL) {
		Log_Error("[%s:%d] null parameter %p\n", __func__, __LINE__, vpmacctx);
		return 0;
	}

	mctx = &pmacctx->mctx;

    if ((mctx->tee_ctx.flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
        memset(&mac_config, 0, sizeof(hb_md_config));
        mac_config.algo = mctx->algo;
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        mac_config.key = (uint8_t *)&mctx->keyid;
        mac_config.keylen = (uint32_t)mctx->keylen;
        ret = hb_md_init(&mctx->tee_ctx.context, &mac_config);
        if (ret) {
            Log_Error("[%s:%d] md init algo %d fail with error code 0x%x\n", __func__, __LINE__, mac_config.algo, ret);
            return 0;
        }
        mctx->tee_ctx.flag |= HSM_CRYPTO_CTX_FLAG_INIT_DONE;

        /* If data length is 0, return success immediately same with OpenSSL */
        if (data_len == 0U) {
            return 1;
        }
    }

	total_len = mctx->buflen + data_len;
	update_len = total_len - (total_len % mctx->block_size);	//update len this time, block size aligned
	actual_len = 0U;

	if (update_len) {
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		ret = hsm_provider_mac_update_block_data(mctx, data, update_len, &actual_len);
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (ret != 1)  {
			Log_Error("[%s:%d] hmac update data failed error code 0x%x\n", __func__, __LINE__, ret);
			return 0;
		}

        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		data = data + actual_len;
		remain_len = total_len - update_len;
	} else {
		/* no need update, stash data */
		remain_len = data_len;
	}

	/* stash remain data for next update or final */
	if (remain_len) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memcpy(mctx->buf + mctx->buflen, (const uint8_t *)data, remain_len);
		mctx->buflen = mctx->buflen + (uint32_t)remain_len;
	}

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Mac digest sign final
 *
 * @param[in] vpmacctx: The context of new mac
 * @param[in] mac: The data of output
 * @param[in] maclen: The length of output data
 * @param[in] macsize: The length of output data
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
static int mac_digest_sign_final(void *vpmacctx, unsigned char *mac, size_t *maclen,
                          size_t macsize)
{
    hb_hsm_mac_ctx *mac_ctx;
	TEEC_Result ret;
	size_t hlen;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_MAC_CTX *pmacctx = (PROV_MAC_CTX *)vpmacctx;

    if (pmacctx == NULL || (mac == NULL && maclen == NULL)) {
		Log_Error("[%s:%d] null parameter %p %p %p\n", __func__, __LINE__, vpmacctx, mac, maclen);
        return 0;
    }

    if (mac == NULL && maclen != NULL) {
        *maclen = HSM_MAC_FIINAL_OUT_LENGTH;
        return 1;
    }

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    mac_ctx = &pmacctx->mctx;
    hlen = *maclen;

    if (mac_ctx->tee_ctx.flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
        ret = hb_md_final(&mac_ctx->tee_ctx.context, mac_ctx->buf, mac_ctx->buflen, (unsigned char *)mac, &hlen);
        if (ret != 0U) {
            Log_Error("[%s:%d] hmac final failed with error code 0x%x\n", __func__, __LINE__, ret);
            return 0;
        }

        *maclen = hlen;
		hb_md_destroy(&mac_ctx->tee_ctx.context);
	}

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free mac context
 *
 * @param[in] vpmacctx: The context of new mac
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
static void mac_freectx(void *vpmacctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_MAC_CTX *ctx = (PROV_MAC_CTX *)vpmacctx;
    OPENSSL_free(ctx);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Dupct mac context
 *
 * @param[in] vpmacctx: The context of new mac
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
static void *mac_dupctx(void *vpmacctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_MAC_CTX *srcctx = (PROV_MAC_CTX *)vpmacctx;
    PROV_MAC_CTX *dstctx;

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
 * @brief Set mac context params
 *
 * @param[in] vpmacctx: The context of new mac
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
static int mac_set_ctx_params(void *vpmacctx, const OSSL_PARAM params[])
{
    int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_MAC_CTX *pmacctx = (PROV_MAC_CTX *)vpmacctx;
    const OSSL_PARAM *p;
    hb_hsm_mac_ctx *mac_ctx;

    mac_ctx = &pmacctx->mctx;
    p = OSSL_PARAM_locate_const(params, OSSL_MAC_PARAM_BLOCK_SIZE);
    if (p != NULL) {
        size_t blocksize;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_size_t(p, &blocksize)) {
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0    ;
        }
        mac_ctx->block_size = blocksize;
    }

    ret = hmac_deal_params(pmacctx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] cmac deal params failed\n", __func__, __LINE__);
        return 0;
    }

    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM mac_known_settable_ctx_params[] = {
    OSSL_PARAM_size_t(OSSL_MAC_PARAM_BLOCK_SIZE, NULL),
    OSSL_PARAM_octet_string(OSSL_MAC_PARAM_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
    OSSL_PARAM_utf8_string(OSSL_MAC_PARAM_DIGEST, NULL, 0),
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Set mac table context params
 *
 * @param[in] ctx:  The context of new mac
 * @param[in] provctx:  The context of new mac
 * @param[in] macname: The name of mac
 *
 * @retval 1: success* @retval others: fail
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
static const OSSL_PARAM *mac_settable_ctx_params(ossl_unused void *ctx,
                                                 void *provctx,
                                                 const char *macname)
{
    return mac_known_settable_ctx_params;
}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define MAC_SETTABLE_CTX_PARAMS(funcname, macname) \
    static const OSSL_PARAM *mac_##funcname##_settable_ctx_params(void *ctx, \
                                                                  void *provctx) \
    { \
        return mac_settable_ctx_params(ctx, provctx, macname); \
    }

MAC_SETTABLE_CTX_PARAMS(hmac, "HMAC")

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define MAC_SIGNATURE_FUNCTIONS(funcname) \
    const OSSL_DISPATCH ossl_mac_legacy_##funcname##_signature_functions[] = { \
        { OSSL_FUNC_SIGNATURE_NEWCTX, (void (*)(void))mac_##funcname##_newctx }, \
        { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_INIT, \
        (void (*)(void))mac_digest_sign_init }, \
        { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_UPDATE, \
        (void (*)(void))mac_digest_sign_update }, \
        { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_FINAL, \
        (void (*)(void))mac_digest_sign_final }, \
        { OSSL_FUNC_SIGNATURE_FREECTX, (void (*)(void))mac_freectx }, \
        { OSSL_FUNC_SIGNATURE_DUPCTX, (void (*)(void))mac_dupctx }, \
        { OSSL_FUNC_SIGNATURE_SET_CTX_PARAMS, \
          (void (*)(void))mac_set_ctx_params }, \
        { OSSL_FUNC_SIGNATURE_SETTABLE_CTX_PARAMS, \
          (void (*)(void))mac_##funcname##_settable_ctx_params }, \
        { 0, NULL } \
    };

//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
MAC_SIGNATURE_FUNCTIONS(hmac)
