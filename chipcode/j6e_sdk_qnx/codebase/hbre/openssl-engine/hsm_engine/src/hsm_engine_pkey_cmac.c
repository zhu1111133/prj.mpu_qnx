/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_engine_internal.h"
#include "hsm_engine_pkey.h"

static int hsm_engine_cmac_init(EVP_PKEY_CTX *ctx)
{
	hb_hsm_mac_ctx *mctx;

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
	mctx->mac_type = HSM_CMAC_ALGO;

    return 1;
}

static void hsm_engine_cmac_cleanup(EVP_PKEY_CTX *ctx)
{
	hb_hsm_mac_ctx *mctx;

	if (ctx == NULL) {
		Log_Error("null parameter\n");
		return;
    }

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mctx = (hb_hsm_mac_ctx *)EVP_PKEY_CTX_get_data(ctx);
	if (mctx == NULL) {
		Log_Error("null cmac ctx\n");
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

static int hsm_engine_cmac_keygen(EVP_PKEY_CTX *ctx, EVP_PKEY *pkey)
{
	hb_hsm_mac_ctx *mctx;
	ASN1_OCTET_STRING *asn1_ctx;
	hb_hsm_cmac_ans1_ctx ans1_cmac_ctx;
	int ret;

	if (ctx == NULL || pkey == NULL) {
		Log_Error("null parameter %p %p\n", ctx, pkey);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mctx = (hb_hsm_mac_ctx *) EVP_PKEY_CTX_get_data(ctx);
	if (mctx == NULL) {
		Log_Error("null cmac ctx\n");
		return 0;
	}

	ans1_cmac_ctx.algo = mctx->algo;
	ans1_cmac_ctx.keyid = mctx->keyid;

    asn1_ctx = ASN1_OCTET_STRING_new();
    if (asn1_ctx == NULL) {
		Log_Error("new asn1 key fail\n");
        return 0;
    }

    if (ASN1_OCTET_STRING_set(asn1_ctx, (const unsigned char *)&ans1_cmac_ctx, (int)sizeof(ans1_cmac_ctx)) == 0) {
        ASN1_OCTET_STRING_free(asn1_ctx);
		Log_Error("set asn1 key fail\n");
        return 0;
    }

	EVP_PKEY_assign(pkey, EVP_PKEY_CMAC, asn1_ctx);

	/* set EVP_PKEY_HSM_ENGINE_CMAC alias to distinguish OpenSSL and hsmengine cmac. */
	ret = EVP_PKEY_set_alias_type(pkey, EVP_PKEY_HSM_ENGINE_CMAC);

    return ret;
}

static int hsm_engine_cmac_update(EVP_MD_CTX *ctx, const void *data, size_t data_len)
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
		Log_Error("null cmac ctx\n");
		return 0;
	}

	mctx->block_size = AES_BLOCK_SIZE;

	total_len = mctx->buflen + data_len;
	update_len = total_len - (total_len % mctx->block_size);	//update len this time, block size aligned
	actual_len = 0U;

	if (update_len) {
		ret = hsm_engine_mac_update_block_data(mctx, data, update_len, &actual_len);
		if (ret != 1)  {
			Log_Error("cmac update data failed error code 0x%x\n", ret);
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

static int hsm_engine_cmac_signctx_init(EVP_PKEY_CTX *ctx, EVP_MD_CTX *mctx)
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
    EVP_MD_CTX_set_update_fn(mctx, hsm_engine_cmac_update);
    return 1;
}

static int hsm_engine_cmac_signctx(EVP_PKEY_CTX *ctx, unsigned char *sig,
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
		Log_Error("check cmac ctx fail(%s)\n", mac_ctx == NULL ? "null" : "uninitialised");
		return 0;
	}

	hlen = 16;

    ret = hb_md_final(&mac_ctx->tee_ctx.context, mac_ctx->buf, mac_ctx->buflen, sig, &hlen);
	if (ret != 0U) {
		Log_Error("cmac final failed with error code 0x%x\n", ret);
		return 0;
	}

    *siglen = hlen;
    return 1;
}

static int hsm_engine_cmac_ctrl_md(EVP_PKEY_CTX *ctx, hb_hsm_mac_ctx *mctx, int num, void *ptr)
{
	TEEC_Result ret;
	EVP_PKEY *pkey;
	hb_md_config mac_config;
	ASN1_OCTET_STRING *asn1_data = NULL;
	const hb_hsm_cmac_ans1_ctx *ans1_cmac_ctx = NULL;
	key_serial_t keyid;

	pkey = EVP_PKEY_CTX_get0_pkey(ctx);
	if (pkey == NULL) {
		Log_Error("get pkey fail\n");
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	asn1_data = (ASN1_OCTET_STRING *)EVP_PKEY_get0(pkey);
	if (asn1_data == NULL) {
		Log_Error("get asn1 ctx fail\n");
		return 0;
	}
	
	ans1_cmac_ctx = (const hb_hsm_cmac_ans1_ctx *)ASN1_STRING_get0_data(asn1_data);
	
	memset(&mac_config, 0, sizeof(hb_md_config));
	
	keyid = ans1_cmac_ctx->keyid;
	
	mac_config.algo = ans1_cmac_ctx->algo;
	mac_config.key = (uint8_t *)&keyid;
	mac_config.keylen = (uint32_t)sizeof(keyid);
	ret = hb_md_init(&mctx->tee_ctx.context, &mac_config);
	if (ret) {
		Log_Error("init algo %d fail with error code 0x%x\n", mac_config.algo, ret);
		return 0;
	}
	mctx->tee_ctx.flag |= HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

static int hsm_engine_cmac_ctrl_setcipher(hb_hsm_mac_ctx *mctx, void *ptr)
{
	/* set cmac cipher type */
	if (ptr == EVP_aes_128_ecb() || ptr == EVP_aes_192_ecb() || ptr == EVP_aes_256_ecb() ||
		ptr == EVP_aes_128_cbc() || ptr == EVP_aes_192_cbc() || ptr == EVP_aes_256_cbc()) {
		mctx->algo = TA_ALGO_AES_CMAC;
	} else if (ptr == EVP_sm4_ecb() || ptr == EVP_sm4_cbc()) {
		mctx->algo = TA_ALGO_SM4_CMAC;
	} else {
		Log_Error("unsupport cipher\n");
		return 0;
	}

	return 1;
}

static int hsm_engine_cmac_ctrl(EVP_PKEY_CTX *ctx, int type, int num, void *ptr)
{
	hb_hsm_mac_ctx *mctx;

	if (ctx == NULL) {
		Log_Error("null parameter\n");
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mctx = (hb_hsm_mac_ctx *) EVP_PKEY_CTX_get_data(ctx);
	if (mctx == NULL) {		
		Log_Error("null cmac ctx\n");
		return 0;
	}

    switch (type) {
		case EVP_PKEY_CTRL_SET_MAC_KEY:
			return hsm_engine_mac_ctrl_setkey(mctx, num, ptr);

		case EVP_PKEY_CTRL_MD:
			return hsm_engine_cmac_ctrl_md(ctx, mctx, num, ptr);

		case EVP_PKEY_CTRL_CIPHER:
			return hsm_engine_cmac_ctrl_setcipher(mctx, ptr);

		default:
			Log_Error("unsupport type %d\n", type);
			return -2;
    }
}

int hsm_pkey_create_cmac(void)
{
    pkey_meth.cmac = EVP_PKEY_meth_new(EVP_PKEY_CMAC, EVP_PKEY_FLAG_SIGCTX_CUSTOM);
    if (pkey_meth.cmac == NULL) {
		Log_Error("new cmac pkey meth fail\n");
		return 0;
	}

	EVP_PKEY_meth_set_init(pkey_meth.cmac, hsm_engine_cmac_init);
	EVP_PKEY_meth_set_cleanup(pkey_meth.cmac, hsm_engine_cmac_cleanup);
	EVP_PKEY_meth_set_copy(pkey_meth.cmac, hsm_engine_mac_copy);
	EVP_PKEY_meth_set_keygen(pkey_meth.cmac, NULL, hsm_engine_cmac_keygen);
	EVP_PKEY_meth_set_signctx(pkey_meth.cmac, hsm_engine_cmac_signctx_init, hsm_engine_cmac_signctx);
	EVP_PKEY_meth_set_ctrl(pkey_meth.cmac, hsm_engine_cmac_ctrl, NULL);

    pkey_meth.hsm_engine_cmac = EVP_PKEY_meth_new(EVP_PKEY_HSM_ENGINE_CMAC, EVP_PKEY_FLAG_SIGCTX_CUSTOM);
    if (pkey_meth.hsm_engine_cmac == NULL) {
		Log_Error("new cmac pkey meth fail\n");
		EVP_PKEY_meth_free(pkey_meth.cmac);
		pkey_meth.cmac = NULL;
		return 0;
	}

	EVP_PKEY_meth_copy(pkey_meth.hsm_engine_cmac, pkey_meth.cmac);

    return 1;
}

static int hsm_engine_cmac_pkey_asn1_size(const EVP_PKEY *pkey)
{
    return EVP_MAX_BLOCK_LENGTH;
}

static void  hsm_engine_cmac_pkey_free(EVP_PKEY *pkey)
{
	ASN1_OCTET_STRING *asn1_key;

	if (EVP_PKEY_id(pkey) == EVP_PKEY_HSM_ENGINE_CMAC) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		asn1_key = (ASN1_OCTET_STRING *)EVP_PKEY_get0(pkey);
		if (asn1_key == NULL) {
			Log_Error("get asn1 key fail\n");
			return;
		}

        if (asn1_key->data != NULL) {
            OPENSSL_cleanse(asn1_key->data, (size_t)asn1_key->length);
        }

		ASN1_OCTET_STRING_free(asn1_key);
	} else {
		CMAC_CTX *cmctx = EVP_PKEY_get0(pkey);
		CMAC_CTX_free(cmctx);
    }

	return;
}

int hsm_pkey_create_cmac_ans1_meth(void)
{
	int ret;
	EVP_PKEY_ASN1_METHOD *ans1_cmac;

    pkey_ans1_meth.ans1_cmac = EVP_PKEY_asn1_new(EVP_PKEY_CMAC, 0, "CMAC", "hsmengine ASN1 CMAC method");
	ans1_cmac = pkey_ans1_meth.ans1_cmac;
    if (ans1_cmac == NULL) {
		Log_Error("new cmac ans1 meth fail\n");
		return 0;
	}

	EVP_PKEY_asn1_set_free(ans1_cmac, hsm_engine_cmac_pkey_free);
	EVP_PKEY_asn1_set_public(ans1_cmac, NULL, NULL, NULL, NULL, hsm_engine_cmac_pkey_asn1_size, NULL);

	ret = EVP_PKEY_asn1_add0(ans1_cmac);
	if (ret != 1) {
		Log_Error("add cmac asn1 failed %p\n", ans1_cmac);
		hsm_engine_print_openssl_errors();
		EVP_PKEY_asn1_free(ans1_cmac);
		return 0;
	}

    ret = EVP_PKEY_asn1_add_alias(EVP_PKEY_CMAC, EVP_PKEY_HSM_ENGINE_CMAC);
	if (ret != 1) {
		Log_Error("add cmac asn1 alias failed %p\n", ans1_cmac);
		hsm_engine_print_openssl_errors();
		EVP_PKEY_asn1_free(ans1_cmac);
		return 0;
	}

    pkey_ans1_meth.hsm_engine_ans1_cmac = EVP_PKEY_asn1_new(EVP_PKEY_HSM_ENGINE_CMAC, 0, "CMAC", "hsmengine ASN1 CMAC method");
    if (pkey_ans1_meth.hsm_engine_ans1_cmac == NULL) {
		Log_Error("new cmac ans1 meth fail\n");
		return 0;
	}

    EVP_PKEY_asn1_copy(pkey_ans1_meth.hsm_engine_ans1_cmac, ans1_cmac);

    return 1;
}

