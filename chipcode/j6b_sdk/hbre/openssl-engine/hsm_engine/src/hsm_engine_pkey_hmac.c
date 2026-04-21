/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_engine_internal.h"
#include "hsm_engine_pkey.h"

static int hsm_engine_hmac_init(EVP_PKEY_CTX *ctx)
{
	hb_hsm_mac_ctx *mctx;

    /* Parameter validation. */
    if (ctx == NULL) {
		Log_Error("null parameter\n");
		return 0;
    }

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mctx = (hb_hsm_mac_ctx *)OPENSSL_zalloc(sizeof(hb_hsm_mac_ctx));
	if (mctx == NULL) {
		Log_Error("malloc len %ld memory fail\n", sizeof(hb_hsm_mac_ctx));
		return 0;
    }

	EVP_PKEY_CTX_set_data(ctx, mctx);
	EVP_PKEY_CTX_set0_keygen_info(ctx, NULL, 0);
	mctx->mac_type = HSM_HMAC_ALGO;

    return 1;
}

static void hsm_engine_hmac_cleanup(EVP_PKEY_CTX *ctx)
{
	hb_hsm_mac_ctx *mctx;

	if (ctx == NULL) {
		Log_Error("null parameter\n");
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mctx = (hb_hsm_mac_ctx *) EVP_PKEY_CTX_get_data(ctx);
	if (mctx == NULL) {
		Log_Error("null hamc ctx\n");
		return;
	}

	EVP_PKEY_CTX_set_data(ctx, NULL);

	if (mctx->tee_ctx.flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
		hb_md_destroy(&mctx->tee_ctx.context);
	}

	OPENSSL_free(mctx);
	mctx = NULL;

	return;
}

static int hsm_engine_hmac_keygen(EVP_PKEY_CTX *ctx, EVP_PKEY *pkey)
{
	hb_hsm_mac_ctx *mctx;
	ASN1_OCTET_STRING *asn1_key;

	if (ctx == NULL || pkey == NULL) {
		Log_Error("null parameter %p %p\n", ctx, pkey);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mctx = (hb_hsm_mac_ctx *) EVP_PKEY_CTX_get_data(ctx);
	if (mctx == NULL) {
		Log_Error("null hmac ctx\n");
		return 0;
	}

    asn1_key = ASN1_OCTET_STRING_new();
    if (asn1_key == NULL) {
		Log_Error("new asn1 key fail\n");
        return 0;
    }

    if (ASN1_OCTET_STRING_set(asn1_key, (const unsigned char *)&mctx->keyid, (int)sizeof(mctx->keyid)) == 0) {
        ASN1_OCTET_STRING_free(asn1_key);
		Log_Error("set asn1 key fail\n");
        return 0;
    }

	EVP_PKEY_assign(pkey, EVP_PKEY_HMAC, asn1_key);

    return 1;
}

static int hsm_engine_hmac_update(EVP_MD_CTX *ctx, const void *data, size_t data_len)
{
	hb_hsm_mac_ctx *mctx;	
	int ret;
	size_t total_len;
	size_t remain_len;
	size_t update_len;
	size_t actual_len;

    /* If data length is 0, return success immediately same with OpenSSL */
    if (data_len == 0U) {
        return 1;
    }

	if (ctx == NULL || data == NULL) {
		Log_Error("null parameter %p %p\n", ctx, data);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mctx = hsm_engine_get_mac(ctx);
	if (mctx == NULL) {
		Log_Error("null hmac ctx\n");
		return 0;
	}

	mctx->block_size = (size_t)EVP_MD_block_size(EVP_MD_CTX_md(ctx));

	total_len = mctx->buflen + data_len;
	update_len = total_len - (total_len % mctx->block_size);	//update len this time, block size aligned
	actual_len = 0U;

	if (update_len) {
		ret = hsm_engine_mac_update_block_data(mctx, data, update_len, &actual_len);
		if (ret != 1)  {
			Log_Error("hmac update data failed error code 0x%x\n", ret);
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
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memcpy(mctx->buf + mctx->buflen, (const uint8_t *)data, remain_len);
		mctx->buflen = mctx->buflen + (uint32_t)remain_len;
	}

    return 1;
}

static int hsm_engine_hmac_signctx_init(EVP_PKEY_CTX *ctx, EVP_MD_CTX *mctx)
{
	if (ctx == NULL || mctx == NULL) {
		Log_Error("null parameter %p %p\n", ctx, mctx);
		return 0;
	}

	/* Adjust the MD CTX to use our update function when EVP_DigestUpdate is
	 * called. Set the flag EVP_MD_CTX_FLAG_NO_INIT to avoid 'mdCtx'
	 * overriding mdCtx->update with initialization calls.
	 */
    EVP_MD_CTX_set_flags(mctx, (int)((uint32_t)EVP_MD_CTX_FLAG_NO_INIT | (uint32_t)EVP_MD_CTX_FLAG_FINALISE));
	//EVP_MD_CTX_FLAG_FINALISE : no dup
    EVP_MD_CTX_set_update_fn(mctx, hsm_engine_hmac_update);
    return 1;
}

static int hsm_engine_hmac_signctx(EVP_PKEY_CTX *ctx, unsigned char *sig,
                             size_t *siglen, EVP_MD_CTX *mdctx)
{
	hb_hsm_mac_ctx *mac_ctx;
	TEEC_Result ret;
	size_t hlen;

	if (ctx == NULL || sig == NULL || siglen == NULL || mdctx == NULL) {
		Log_Error("null parameter %p %p %p %p\n", ctx, sig, siglen, mdctx);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mac_ctx = (hb_hsm_mac_ctx *)EVP_PKEY_CTX_get_data(ctx);

	if (mac_ctx == NULL || ((mac_ctx->tee_ctx.flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U)) {
		Log_Error("check hmac ctx fail(%s)\n", mac_ctx == NULL ? "null" : "uninitialised");
		return 0;
	}

	hlen = (size_t)EVP_MD_CTX_size(mdctx);

    ret = hb_md_final(&mac_ctx->tee_ctx.context, mac_ctx->buf, mac_ctx->buflen, sig, &hlen);
	if (ret != 0U) {
		Log_Error("hmac final failed with error code 0x%x\n", ret);
		return 0;
	}

    *siglen = hlen;
    return 1;
}

static int hsm_engine_hmac_ctrl_md(hb_hsm_mac_ctx *mctx, void *ptr)
{
	int hmactype;

	/* set hmac md type */
	if (ptr != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		hmactype = EVP_MD_type((const EVP_MD *)ptr);
		if (hsm_md_to_hmac_type(hmactype, 1, &mctx->algo) == 0)
			return 0;
	} else {
		return 0;
	}

	return 1;
}

static int hsm_engine_hmac_ctrl_digestinit(EVP_PKEY_CTX *ctx, hb_hsm_mac_ctx *mctx, void *ptr)
{
	TEEC_Result ret;
	EVP_PKEY *pkey;
	hb_md_config mac_config;
	ASN1_OCTET_STRING *asn1_key = NULL;
    const unsigned char *keydata;
    int keylen;

	pkey = EVP_PKEY_CTX_get0_pkey(ctx);
	if (pkey == NULL) {
		Log_Error("get pkey fail\n");
		return 0;
	}
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	asn1_key = (ASN1_OCTET_STRING *)EVP_PKEY_get0(pkey);
	if (asn1_key == NULL) {
		Log_Error("get asn1 key fail\n");
		return 0;
	}
	
	keydata = ASN1_STRING_get0_data(asn1_key);
	keylen = ASN1_STRING_length(asn1_key);
	if (keydata == NULL || keylen < 0) {
		Log_Error("get key data fail\n");
		return 0;
	}
	
	memset(&mac_config, 0, sizeof(hb_md_config));
	
	mac_config.algo = mctx->algo;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	mac_config.key = (uint8_t *)keydata;
	mac_config.keylen = (uint32_t)keylen;
	ret = hb_md_init(&mctx->tee_ctx.context, &mac_config);
	if (ret) {
		Log_Error("md init algo %d fail with error code 0x%x\n", mac_config.algo, ret);
		return 0;
	}
	mctx->tee_ctx.flag |= HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

static int hsm_engine_hmac_ctrl(EVP_PKEY_CTX *ctx, int type, int num, void *ptr)
{
	hb_hsm_mac_ctx *mctx;

	if (ctx == NULL) {
		Log_Error("null parameter\n");
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mctx = (hb_hsm_mac_ctx *) EVP_PKEY_CTX_get_data(ctx);
	if (mctx == NULL) {		
		Log_Error("null hmac ctx\n");
		return 0;
	}

    switch (type) {
		case EVP_PKEY_CTRL_SET_MAC_KEY:
			return hsm_engine_mac_ctrl_setkey(mctx, num, ptr);

		case EVP_PKEY_CTRL_MD:
			return hsm_engine_hmac_ctrl_md(mctx, ptr);

		case EVP_PKEY_CTRL_DIGESTINIT:
			return hsm_engine_hmac_ctrl_digestinit(ctx, mctx, ptr);

		default:
			Log_Error("unsupport type %d\n", type);
			return -2;
    }
}

int hsm_pkey_create_hmac(void)
{
	EVP_PKEY_METHOD *pkey_method;
	int nid = EVP_PKEY_HMAC;

    pkey_method = EVP_PKEY_meth_new(nid, 0);
    if (pkey_method == NULL) {
		Log_Error("new %s pkey meth fail\n", OBJ_nid2sn(nid));
		return -1;
	}

	EVP_PKEY_meth_set_init(pkey_method, hsm_engine_hmac_init);
	EVP_PKEY_meth_set_cleanup(pkey_method, hsm_engine_hmac_cleanup);
	EVP_PKEY_meth_set_copy(pkey_method, hsm_engine_mac_copy);
	EVP_PKEY_meth_set_keygen(pkey_method, NULL, hsm_engine_hmac_keygen);
	EVP_PKEY_meth_set_signctx(pkey_method, hsm_engine_hmac_signctx_init, hsm_engine_hmac_signctx);
	EVP_PKEY_meth_set_ctrl(pkey_method, hsm_engine_hmac_ctrl, NULL);

	pkey_meth.hmac = pkey_method;

    return 1;
}

