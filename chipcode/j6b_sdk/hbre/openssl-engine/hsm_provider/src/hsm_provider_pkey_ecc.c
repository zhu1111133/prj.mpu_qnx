/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_pkey_ecc.h"
#include "hsm_provider_pkey_kmgmt.h"

static OSSL_FUNC_signature_newctx_fn ecdsa_newctx;
static OSSL_FUNC_signature_sign_init_fn ecdsa_sign_init;
static OSSL_FUNC_signature_verify_init_fn ecdsa_verify_init;
static OSSL_FUNC_signature_sign_fn ecdsa_sign;
static OSSL_FUNC_signature_verify_fn ecdsa_verify;
static OSSL_FUNC_signature_digest_sign_init_fn ecdsa_digest_sign_init;
static OSSL_FUNC_signature_digest_sign_update_fn ecdsa_digest_signverify_update;
static OSSL_FUNC_signature_digest_sign_final_fn ecdsa_digest_sign_final;
static OSSL_FUNC_signature_digest_verify_init_fn ecdsa_digest_verify_init;
static OSSL_FUNC_signature_digest_verify_update_fn ecdsa_digest_signverify_update;
static OSSL_FUNC_signature_digest_verify_final_fn ecdsa_digest_verify_final;
static OSSL_FUNC_signature_freectx_fn ecdsa_freectx;
static OSSL_FUNC_signature_dupctx_fn ecdsa_dupctx;
static OSSL_FUNC_signature_get_ctx_params_fn ecdsa_get_ctx_params;
static OSSL_FUNC_signature_gettable_ctx_params_fn ecdsa_gettable_ctx_params;
static OSSL_FUNC_signature_set_ctx_params_fn ecdsa_set_ctx_params;
static OSSL_FUNC_signature_settable_ctx_params_fn ecdsa_settable_ctx_params;
static OSSL_FUNC_signature_get_ctx_md_params_fn ecdsa_get_ctx_md_params;
static OSSL_FUNC_signature_gettable_ctx_md_params_fn ecdsa_gettable_ctx_md_params;
static OSSL_FUNC_signature_set_ctx_md_params_fn ecdsa_set_ctx_md_params;
static OSSL_FUNC_signature_settable_ctx_md_params_fn ecdsa_settable_ctx_md_params;

static void ecdsa_signverify_final(void* vctx);

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get the nid from gpname object
 *
 * @param[in] gpname: The gpname
 * @param[in] nid: The nid of ecc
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
static int get_nid_from_gpname(const char *gpname, int *nid)
{
    int ret;

    if (memcmp(gpname, HSM_PROVIDER_ECC_ECDSA_P256, strlen(HSM_PROVIDER_ECC_ECDSA_P256)) == 0) {
        *nid = NID_X9_62_prime256v1;
        ret = 1;
    } else if (memcmp(gpname, HSM_PROVIDER_ECC_ECDSA_P384, strlen(HSM_PROVIDER_ECC_ECDSA_P384)) == 0) {
        *nid = NID_secp384r1;
        ret = 1;
    } else if (memcmp(gpname, HSM_PROVIDER_ECC_ECDSA_P521, strlen(HSM_PROVIDER_ECC_ECDSA_P521)) == 0) {
        *nid = NID_secp521r1;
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
  * @brief  Alloc ecc new context
  *
  * @param[in] provctx: The context of new ecc
  * @param[in] propq: The context of new ecc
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
static void *ecdsa_newctx(void *provctx, const char *propq)
{
    PROV_ECDSA_CTX *ctx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ctx = OPENSSL_zalloc(sizeof(PROV_ECDSA_CTX));
    if (ctx == NULL) {
        return NULL;
    }

    return ctx;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get algo from nid
 *
 * @param[in] nid: The nid of ecc
 * @param[in] algo: The algo of ecc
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
static int hsm_provider_pkey_ec_sign_get_hsm_algo(int nid, uint32_t *algo)
{
	int ret = 1;

	switch (nid) {
	case NID_X9_62_prime256v1:
		*algo = TA_ALGO_ECDSA_P256;
		break;
	case NID_secp384r1:
		*algo = TA_ALGO_ECDSA_P384;
		break;
	case NID_secp521r1:
		*algo = TA_ALGO_ECDSA_P521;
		break;
	default:
		Log_Error("[%s:%d] unsupported pkey nid: %d\n", __func__, __LINE__, nid);
		ret = 0;
	}

	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa sign/verify init
 *
 * @param[in] hsm_ec: The context of new ecc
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
static int hsm_provider_pkey_ec_signverify_init(hsm_asym_ec *hsm_ec)
{
	uint32_t ecc_algo;
	hb_akcipher_config akcipher_config;
    key_serial_t keyid;
	int ret;
    int nid = hsm_ec->nid;

	if ((hsm_ec->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
        ret = hsm_provider_pkey_ec_sign_get_hsm_algo(nid, &ecc_algo);
        if (ret == 0) {
            Log_Error("[%s:%d] get hsm sign algo fail, curve %d\n", __func__, __LINE__, nid);
            return -1;
        }

        keyid = hsm_ec->keyid;
        hsm_ec->algo = ecc_algo;
        hsm_ec->nid = nid;

        memset(&akcipher_config, 0, sizeof(akcipher_config));
        akcipher_config.key = (uint8_t *)&keyid;
        akcipher_config.keylen = (uint32_t)sizeof(keyid);
        akcipher_config.mode = hsm_ec->mode;
        akcipher_config.algo = ecc_algo;

        ret = (int)hb_akcipher_init(&hsm_ec->context, &akcipher_config);
        if (ret) {
            Log_Error("[%s:%d] init ec sign fail with error code 0x%x\n", __func__, __LINE__, ret);
            return -1;
        }

        hsm_ec->flag |= HSM_CRYPTO_CTX_FLAG_INIT_DONE;
    }

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa deal params
 *
 * @param[in] ctx: The context of new ecc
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
static int ecdsa_deal_params(PROV_ECDSA_CTX *ctx, const OSSL_PARAM params[])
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
	    memcpy(&ctx->hsm_ec.keyid, vp, sz);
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
        memset(ctx->group_name, 0, sizeof(ctx->group_name));
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	    memcpy(ctx->group_name, vp, sz);
        ctx->gname_set = 1;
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
	    memcpy(ctx->dgst, vp, sz);
        ctx->dgst_set = 1;
        free_vp(&vp);
    }

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa sign init
 *
 * @param[in] vctx: The context of new ecc
 * @param[in] ec: The context of new ecc key
 * @param[in] params: The input params
 * @param[in] operation: The sign operation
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
static int ecdsa_signverify_init(void *vctx, void *ec,
                                 const OSSL_PARAM params[], uint32_t operation)
{
    int ret;
    int nid;
	hsm_asym_ec *hsm_ec;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDSA_CTX *ctx = (PROV_ECDSA_CTX *)vctx;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_ECC_KEY *hsm_ec_key = (HSM_ECC_KEY *)ec;

    if (hsm_ec_key->gname_set) {
        memcpy(ctx->group_name, hsm_ec_key->group_name, sizeof(ctx->group_name));
        ctx->gname_set = 1;
    }

    ret = ecdsa_deal_params(ctx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] cmac deal params failed\n", __func__, __LINE__);
        return 0;
    }

    ret = get_nid_from_gpname((const char *)ctx->group_name, &nid);
    if (ret <= 0) {
        Log_Error("[%s,%d] get nid md failed\n", __func__, __LINE__);
        return 0;
    }

    hsm_ec = &ctx->hsm_ec;
    hsm_ec->nid = nid;
    hsm_ec->keyid = hsm_ec_key->hsm_ec.keyid;
    hsm_ec->mode = operation;

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa signverify pre init
 *
 * @param[in] vctx: The context of new ecc
 * @param[in] ec: The context of new ecc key
 * @param[in] params: The input params
 * @param[in] operation: Ecdsa signverify mode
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
static int ecdsa_signverify_pre_init(void *vctx, void *ec, const OSSL_PARAM params[], uint32_t operation)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDSA_CTX *ctx = (PROV_ECDSA_CTX *)vctx;

    if (ctx == NULL) {
        return 0;
    }
    ctx->hsm_ec.md = NULL;

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    return ecdsa_signverify_init(vctx, ec, params, operation);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa sign init
 *
 * @param[in] vctx: The context of new ecc
 * @param[in] ec: The context of new ecc key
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
static int ecdsa_sign_init(void *vctx, void *ec, const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    return ecdsa_signverify_pre_init(vctx, ec, params, EN_MODE_SIGN);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa verify init
 *
 * @param[in] vctx: The context of new ecdsa
 * @param[in] ec: The context of new ecdsa key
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
static int ecdsa_verify_init(void *vctx, void *ec, const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    return ecdsa_signverify_pre_init(vctx, ec, params, EN_MODE_VERIFY);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa set params
 *
 * @param[in] param: The input params
 * @param[in] hsm_ec: The context of new ecdsa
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
static void hsm_provider_pkey_ec_set_params(struct hb_akcipher_params *param, hsm_asym_ec *hsm_ec)
{
	memset(param, 0, sizeof(struct hb_akcipher_params));
	param->algo = hsm_ec->algo;
	return;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa check length
 *
 * @param[in] nid: The nid of ecdsa
 * @param[in] raw_out_length: The raw out length
 * @param[in] r_len: The length of r
 * @param[in] s_len: The length of s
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
		Log_Error("[%s:%d] null parameter %p %p\n", __func__, __LINE__, r_len, s_len);
		return -1;
	}

	if (nid == NID_X9_62_prime256v1) {
		*r_len = 32;
		*s_len = 32;
	} else if (nid == NID_secp384r1) {
		*r_len = 48;
		*s_len = 48;
	} else if (nid == NID_secp521r1) {
		*r_len = 66;
		*s_len = 66;
	} else {
		Log_Error("[%s:%d] unsupport nid %d\n", __func__, __LINE__, nid);
		return -1;
	}

	/* check out length */
	out_len = *r_len + *s_len;
	if (*raw_out_length < ((size_t)out_len)) {
		Log_Error("[%s:%d] out_length %ld is shorter than %d\n", __func__, __LINE__, *raw_out_length, out_len);
		return -1;
    }

	return 0;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa get der data
 *
 * @param[in] ec_signature: The ecdsa signature
 * @param[in] der_in: The der input
 * @param[in] der_in_length: The der input length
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
		Log_Error("[%s:%d] new ecdsa sig fail\n", __func__, __LINE__);
        return -1;
    }

	*ec_signature = signature;

	if (d2i_ECDSA_SIG(&signature, &der_in, (long)der_in_length) == NULL) {
		Log_Error("[%s:%d] d2i_ECDSA_SIG fail\n", __func__, __LINE__);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	/* Ensure signature uses DER and doesn't have trailing garbage */
	der_length = i2d_ECDSA_SIG(signature, &der);
	if ((size_t)der_length != der_in_length || memcmp(p, der, (size_t)der_length) != 0) {
		Log_Error("[%s:%d] i2d_ECDSA_SIG fail, derlen(%d), sig_len(%ld)\n", __func__, __LINE__, der_length, der_in_length);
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
 * @brief Ecdsa convert rs to bin
 *
 * @param[in] bn_r: The number of bn_r
 * @param[in] bn_s: The number of bn_s
 * @param[in] r_len: The length of r
 * @param[in] s_len: The length of s
 * @param[in] raw_out: The raw outpot data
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
		Log_Error("[%s:%d] check bignum r len error %d %d\n", __func__, __LINE__, r_len, r_num_bytes);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (BN_bn2bin(bn_r, raw_out + pad_len) < 0) {
		Log_Error("[%s:%d] convert bignum r to bin fail\n", __func__, __LINE__);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	/* s: padding zero to satisfy hsm ecdsa length */
	pad_len = s_len - s_num_bytes;
	if (pad_len < 0) {
		Log_Error("[%s:%d] check bignum s len error %d %d\n", __func__, __LINE__, s_len, s_num_bytes);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (BN_bn2bin(bn_s, raw_out + r_len + pad_len) < 0) {
		Log_Error("[%s:%d] convert bignum s to bin fail\n", __func__, __LINE__);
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
 * @brief Ecdsa convert sig to bin
 *
 * @param[in] der_sig: The der signature
 * @param[in] r_len: The length of r
 * @param[in] s_len: The length of s
 * @param[in] raw_out: The raw outpot data
 *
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
static int hsm_provider_pkey_ec_convert_sig_to_bin(const ECDSA_SIG *der_sig, int r_len,
															int s_len, uint8_t *raw_out)
{
	const BIGNUM* bn_r = NULL;
	const BIGNUM* bn_s = NULL;
	int ret;

	if (der_sig == NULL || raw_out == NULL) {
		Log_Error("[%s:%d] null parameter %p %p\n", __func__, __LINE__, der_sig, raw_out);
		return -1;
	}

	bn_r = ECDSA_SIG_get0_r(der_sig);
	if (bn_r == NULL) {
		Log_Error("[%s:%d] failed to get bignum r\n", __func__, __LINE__);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	bn_s = ECDSA_SIG_get0_s(der_sig);
	if (bn_s == NULL) {
		Log_Error("[%s:%d] failed to get bignum s\n", __func__, __LINE__);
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
 * @brief Ecdsa decode signature
 *
 * @param[in] nid: the nid of ecdsa
 * @param[in] der_in: the data of der_in
 * @param[in] der_in_length: The length of der_inh data
 * @param[in] raw_out: the data of raw_out
 * @param[in] raw_out_length: The length of raw_out data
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
		Log_Error("[%s:%d] null parameter %p %ld %p %p\n", __func__, __LINE__, der_in, der_in_length, raw_out, raw_out_length);
		return -1;
	}

	ret = hsm_provider_pkey_ec_check_len(nid, raw_out_length, &r_len, &s_len);
	if (ret) {
		Log_Error("[%s:%d] fail to get r or s len\n", __func__, __LINE__);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	out_len = r_len + s_len;

	ret = hsm_provider_pkey_ec_get_der_data(&ec_signature, der_in, der_in_length);
	if (ret != 1) {
		Log_Error("[%s:%d] d2i_ECDSA_SIG fail\n", __func__, __LINE__);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	OPENSSL_cleanse(raw_out, *raw_out_length);

	ret = hsm_provider_pkey_ec_convert_sig_to_bin(ec_signature, r_len, s_len, raw_out);
	if (ret != 1) {
		Log_Error("[%s:%d] failed to convert r or s bignum to bin\n", __func__, __LINE__);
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
 * @brief Ecdsa get rs
 *
 * @param[in] raw_in: the data of raw_in
 * @param[in] raw_in_length: The length of raw_in data
 * @param[in] ec_signature: The ecdsa signature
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
static int hsm_provider_pkey_ec_get_rs(const uint8_t *raw_in, size_t raw_in_length, ECDSA_SIG* ec_signature)
{
	BIGNUM* bn_r = NULL;
	BIGNUM* bn_s = NULL;
	int ret;

    bn_r = BN_bin2bn(raw_in, (int) raw_in_length / 2, NULL);
    if (bn_r == NULL) {
		Log_Error("[%s:%d] convert r to bignum fail\n", __func__, __LINE__);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err1;
    }

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    bn_s = BN_bin2bn(raw_in + raw_in_length / 2U, (int)raw_in_length / 2, NULL);
    if (bn_s == NULL) {
		Log_Error("[%s:%d] convert s to bignum fail\n", __func__, __LINE__);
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

//in: raw signature
//out: der signature
/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa encode signature
 *
 * @param[in] raw_in: the data of raw_in
 * @param[in] raw_in_length: The length of raw_in data
 * @param[in] der_out: the data of der_out
 * @param[in] der_out_length: The length of der_out data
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
		Log_Error("[%s:%d] null parameter %p %ld %p %p\n", __func__, __LINE__,
                raw_in, raw_in_length, der_out, der_out_length);
		return -1;
	}

    ec_signature = ECDSA_SIG_new();
    if (ec_signature == NULL) {
		Log_Error("[%s:%d] new ecdsa sig fail\n", __func__, __LINE__);
        return -1;
    }

    ret = hsm_provider_pkey_ec_get_rs(raw_in, raw_in_length, ec_signature);
    if (ret != 1) {
		Log_Error("[%s:%d] get ec r or s fail\n", __func__, __LINE__);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err1;
    }

    der_length = i2d_ECDSA_SIG(ec_signature, &der_out);
    if (der_length <= 0) {
		Log_Error("[%s:%d] convert to der fail\n", __func__, __LINE__);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err1;
    }

	if (*der_out_length < (size_t)der_length) {
		Log_Error("[%s:%d] out_length %ld is shorter than %d\n", __func__, __LINE__, *der_out_length, der_length);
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
 * @brief Ecdsa sign
 *
 * @param[in] vctx: The context of new ecdsa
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
static int ecdsa_sign(void *vctx, unsigned char *sig, size_t *siglen,
                      size_t sigsize, const unsigned char *tbs, size_t tbslen)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDSA_CTX *ctx = (PROV_ECDSA_CTX *)vctx;
	hsm_asym_ec *hsm_ec;
	struct hb_akcipher_params akcipher_param;
	int ret;
	uint8_t signature_bin[HSM_EC_MAX_SIGNATURE_LENGTH];
	size_t signature_bin_length = HSM_EC_MAX_SIGNATURE_LENGTH;
    unsigned char digest[64] = {0};
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    unsigned int dLen = sizeof(digest);

	if (ctx == NULL || siglen == NULL) {
		Log_Error("[%s:%d] null parameter %p %p\n", __func__, __LINE__, ctx, siglen);
		return -1;
	}

    if (sig == NULL && siglen != NULL) {
        *siglen = HSM_ECDSA_MAX_SIGNATURE_LENGTH;
        return 1;
    }

	hsm_ec = &ctx->hsm_ec;
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    ret = hsm_provider_pkey_ec_signverify_init(hsm_ec);
    if (ret != 1) {
        Log_Error("[%s:%d] ecdsa sogn init failed\n", __func__, __LINE__);
        return 0;
    }

    if (NULL != hsm_ec->md) {
        ret = EVP_Digest(tbs, tbslen, digest, &dLen, hsm_ec->md, NULL);
        if (ret != 1) {
            Log_Error("[%s:%d] digest final fail 0x%x\n", __func__, __LINE__, ret);
            return -1;
        }
    }

	hsm_provider_pkey_ec_set_params(&akcipher_param, hsm_ec);

    if (NULL != hsm_ec->md) {
	    ret = (int)hb_akcipher_sign(&hsm_ec->context, &akcipher_param, digest, dLen, signature_bin, &signature_bin_length);
    } else {
	    ret = (int)hb_akcipher_sign(&hsm_ec->context, &akcipher_param, tbs, tbslen, signature_bin, &signature_bin_length);
    }
	if (ret != (int)TEEC_SUCCESS && ret != (int)TEEC_ERROR_SHORT_BUFFER) {
		Log_Error("[%s:%d] ecc sign fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	ret = hsm_provider_pkey_ec_encode_signature(signature_bin, signature_bin_length, sig, siglen);
	if (ret != 1) {
		Log_Error("[%s:%d] convert ecc signature to der fail\n", __func__, __LINE__);
		return -1;
	}

    ecdsa_signverify_final(vctx);

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa verify
 *
 * @param[in] vctx: The context of new ecdsa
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
static int ecdsa_verify(void *vctx, const unsigned char *sig, size_t siglen,
                        const unsigned char *tbs, size_t tbslen)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDSA_CTX *ctx = (PROV_ECDSA_CTX *)vctx;
	hsm_asym_ec *hsm_ec;
	struct hb_akcipher_params akcipher_param;
    uint8_t signature_bin[HSM_EC_MAX_SIGNATURE_LENGTH] = { 0 };
    size_t signature_bin_length = HSM_EC_MAX_SIGNATURE_LENGTH;
	int ret;
    unsigned char digest[64] = {0};
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    unsigned int dLen = sizeof(digest);

	if (ctx == NULL || sig == NULL || siglen == 0U) {
		Log_Error("[%s:%d] null parameter %p %p %ld\n", __func__, __LINE__, ctx, sig, siglen);
		return -1;
	}

	hsm_ec = &ctx->hsm_ec;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    ret = hsm_provider_pkey_ec_signverify_init(hsm_ec);
    if (ret != 1) {
        Log_Error("[%s:%d] ecdsa sogn init failed\n", __func__, __LINE__);
        return 0;
    }

    if (NULL != hsm_ec->md) {
        ret = EVP_Digest(tbs, tbslen, digest, &dLen, hsm_ec->md, NULL);
        if (ret != 1) {
            Log_Error("[%s:%d] digest final fail 0x%x\n", __func__, __LINE__, ret);
            return -1;
        }
    }

	hsm_provider_pkey_ec_set_params(&akcipher_param, hsm_ec);

	ret = hsm_provider_pkey_ec_decode_signature(hsm_ec->nid, sig, siglen, signature_bin, &signature_bin_length);
	if (ret != 1) {
		Log_Error("[%s:%d] convert ecc signature to raw fail\n", __func__, __LINE__);
		return -1;
	}

    if (NULL != hsm_ec->md) {
	    ret = (int)hb_akcipher_verify(&hsm_ec->context, &akcipher_param, digest, dLen, signature_bin, signature_bin_length);
    } else {
	    ret = (int)hb_akcipher_verify(&hsm_ec->context, &akcipher_param, tbs, tbslen, signature_bin, signature_bin_length);
    }
	if (ret) {
		Log_Error("[%s:%d] ecc verify fail with error code 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

    ecdsa_signverify_final(vctx);

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa digest signverify pre init
 *
 * @param[in] vctx: The context of new ecdsa
 * @param[in] mdname: the mdname
 * @param[in] ec: the ecdsa key data
 * @param[in] params: The input params
 * @param[in] operation: Ecdsa digest signverify mode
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
static int ecdsa_digest_signverify_pre_init(void *vctx, const char *mdname, void *ec,
                                  const OSSL_PARAM params[], uint32_t operation)
{
    int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDSA_CTX *ctx = (PROV_ECDSA_CTX *)vctx;
    HSM_ECC_KEY *hsm_ec_key = (HSM_ECC_KEY *)ec;
    const char *dgname = "SHA224";

    if (ctx == NULL) {
        return 0;
    }

    ret = ecdsa_deal_params(ctx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] cmac deal params failed\n", __func__, __LINE__);
        return 0;
    }

    if (1 == hsm_ec_key->dgst_set) {
        dgname = (const char *)hsm_ec_key->dgst;
    } else if (1 == ctx->dgst_set) {
        dgname = (const char *)ctx->dgst;
    } else {
        if (mdname != NULL) {
            dgname = mdname;
        }
    }

    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    ctx->hsm_ec.md = EVP_MD_fetch(NULL, dgname, NULL);
	assert(ctx->hsm_ec.md != NULL);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    return ecdsa_signverify_init(vctx, ec, params, operation);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa digest sign init
 *
 * @param[in] vctx: The context of new ecdsa
 * @param[in] mdname: the mdname
 * @param[in] ec: the ecdsa key data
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
static int ecdsa_digest_sign_init(void *vctx, const char *mdname, void *ec,
                                  const OSSL_PARAM params[])
{
    return ecdsa_digest_signverify_pre_init(vctx, mdname, ec, params, EN_MODE_SIGN);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa digest verify init
 *
 * @param[in] vctx: The context of new ecdsa
 * @param[in] mdname: the mdname
 * @param[in] ec: the ecdsa key data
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
static int ecdsa_digest_verify_init(void *vctx, const char *mdname, void *ec,
                                    const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    return ecdsa_digest_signverify_pre_init(vctx, mdname, ec, params, EN_MODE_VERIFY);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa digest sign/verify update
 *
 * @param[in] vctx: The context of new ecdsa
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
static int ecdsa_digest_signverify_update(void *vctx, const unsigned char *data,
                                   size_t datalen)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDSA_CTX *ctx = (PROV_ECDSA_CTX *)vctx;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (data == NULL) {
		Log_Error("[%s:%d] null parameter %p %p\n", __func__, __LINE__, vctx, data);
        return 0;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (datalen > 0) {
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
    } else {
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
        ctx->data = (void *)data;
        ctx->data_len = datalen;
    }

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa sign/verify final
 *
 * @param[in] vctx: The context of new ecdsa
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
static void ecdsa_signverify_final(void* vctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDSA_CTX *ctx = (PROV_ECDSA_CTX *)vctx;
	hsm_asym_ec *hsm_ec;

	hsm_ec = &ctx->hsm_ec;

	if (hsm_ec->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        hb_akcipher_destroy(&hsm_ec->context);
		hsm_ec->flag = 0;
	}

    if (hsm_ec->md != NULL) {
        EVP_MD_free(hsm_ec->md);
        hsm_ec->md = NULL;
    }

	hsm_ec->keyid = -1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa digest sign final
 *
 * @param[in] vctx: The context of new ecdsa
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
static int ecdsa_digest_sign_final(void *vctx, unsigned char *sig, size_t *siglen,
                            size_t sigsize)
{
    int ret = 0;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDSA_CTX *ctx = (PROV_ECDSA_CTX *)vctx;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ret = ecdsa_sign(ctx, sig, siglen, sigsize, ctx->data, ctx->data_len);
    if (ret == 1 && sig == NULL) {
        return ret;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (ctx->data != NULL && ctx->data_len > 0) {
        OPENSSL_free(ctx->data);
        ctx->data = NULL;
        ctx->data_len = 0;
    }

    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa digest verify final
 *
 * @param[in] vctx: The context of new ecdsa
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
static int ecdsa_digest_verify_final(void *vctx, const unsigned char *sig,
                              size_t siglen)
{
    int ret = 0;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDSA_CTX *ctx = (PROV_ECDSA_CTX *)vctx;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ret = ecdsa_verify(ctx, sig, siglen, ctx->data, ctx->data_len);

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (ctx->data != NULL && ctx->data_len > 0) {
        OPENSSL_free(ctx->data);
        ctx->data = NULL;
        ctx->data_len = 0;
    }

    return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free ecdsa context
 *
 * @param[in] vctx: The context of new ecdsa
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
static void ecdsa_freectx(void *vctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDSA_CTX *ctx = (PROV_ECDSA_CTX *)vctx;
    OPENSSL_free(ctx);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief
 *
 * @param[in] vctx: The context of new ecdsa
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
static void *ecdsa_dupctx(void *vctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDSA_CTX *srcctx = (PROV_ECDSA_CTX *)vctx;
    PROV_ECDSA_CTX *dstctx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    dstctx = OPENSSL_zalloc(sizeof(*srcctx));
    if (dstctx == NULL) {
        return NULL;
    }
    memcpy(dstctx, srcctx, sizeof(*srcctx));

    return dstctx;
}

static int ecdsa_get_ctx_params(void *vctx, OSSL_PARAM *params)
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
 * @brief Ecdsa gettable ctx params
 *
 * @param[in] vctx: The context of new ecdsa
 * @param[in] provctx: The context of new ecdsa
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
static const OSSL_PARAM *ecdsa_gettable_ctx_params(ossl_unused void *vctx,
                                                   ossl_unused void *provctx)
{
    return known_gettable_ctx_params;
}

static int ecdsa_set_ctx_params(void *vctx, const OSSL_PARAM params[])
{
    int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_ECDSA_CTX *ctx = (PROV_ECDSA_CTX *)vctx;

    ret = ecdsa_deal_params(ctx, params);
    if (1 != ret) {
        Log_Error("[%s:%d] cmac deal params failed\n", __func__, __LINE__);
        return 0;
    }

    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM settable_ctx_params[] = {
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_PRIV_KEY, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_GROUP_NAME, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_PKEY_PARAM_DIGEST, NULL, 0),
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ecdsa settable ctx params
 *
 * @param[in] vctx: The context of new ecdsa
 * @param[in] provctx: The context of new ecdsa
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
static const OSSL_PARAM *ecdsa_settable_ctx_params(void *vctx,
                                                   ossl_unused void *provctx)
{
    return settable_ctx_params;
}

static int ecdsa_get_ctx_md_params(void *vctx, OSSL_PARAM *params)
{
    /* do nothing*/
    return 1;
}

static const OSSL_PARAM *ecdsa_gettable_ctx_md_params(void *vctx)
{
    /* do nothing*/
    return NULL;
}

static int ecdsa_set_ctx_md_params(void *vctx, const OSSL_PARAM params[])
{
    /* do nothing*/
    return 1;
}

static const OSSL_PARAM *ecdsa_settable_ctx_md_params(void *vctx)
{
    return NULL;
}

const OSSL_DISPATCH ossl_ecdsa_signature_functions[] = {
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_NEWCTX, (void (*)(void))ecdsa_newctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_SIGN_INIT, (void (*)(void))ecdsa_sign_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_SIGN, (void (*)(void))ecdsa_sign },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_VERIFY_INIT, (void (*)(void))ecdsa_verify_init },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_VERIFY, (void (*)(void))ecdsa_verify },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_INIT,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdsa_digest_sign_init },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_UPDATE,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdsa_digest_signverify_update },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdsa_sign },
    { OSSL_FUNC_SIGNATURE_DIGEST_SIGN_FINAL,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdsa_digest_sign_final },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY_INIT,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdsa_digest_verify_init },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY_UPDATE,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdsa_digest_signverify_update },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdsa_verify },
    { OSSL_FUNC_SIGNATURE_DIGEST_VERIFY_FINAL,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdsa_digest_verify_final },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_FREECTX, (void (*)(void))ecdsa_freectx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_DUPCTX, (void (*)(void))ecdsa_dupctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_GET_CTX_PARAMS, (void (*)(void))ecdsa_get_ctx_params },
    { OSSL_FUNC_SIGNATURE_GETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdsa_gettable_ctx_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_SIGNATURE_SET_CTX_PARAMS, (void (*)(void))ecdsa_set_ctx_params },
    { OSSL_FUNC_SIGNATURE_SETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdsa_settable_ctx_params },
    { OSSL_FUNC_SIGNATURE_GET_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdsa_get_ctx_md_params },
    { OSSL_FUNC_SIGNATURE_GETTABLE_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdsa_gettable_ctx_md_params },
    { OSSL_FUNC_SIGNATURE_SET_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdsa_set_ctx_md_params },
    { OSSL_FUNC_SIGNATURE_SETTABLE_CTX_MD_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))ecdsa_settable_ctx_md_params },
    { 0, NULL }
};
