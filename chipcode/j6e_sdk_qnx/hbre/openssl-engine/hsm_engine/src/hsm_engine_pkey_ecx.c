/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_engine_internal.h"
#include "hsm_engine_pkey.h"

static hsm_asym_ecx *hsm_engine_pkey_ecx_get_data_r(EVP_PKEY_CTX* evp_pkey_ctx, EVP_PKEY **pkey)
{
	hsm_asym_ecx *hsm_ecx;
	EVP_PKEY *ecx_pkey;
	ECX_KEY *ecx;

	ecx_pkey = EVP_PKEY_CTX_get0_pkey(evp_pkey_ctx);
	if (ecx_pkey == NULL) {
		Log_Error("null pkey\n");
		return NULL;
	}

	*pkey = ecx_pkey;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ecx = (ECX_KEY *)EVP_PKEY_get0(*pkey);
	if (ecx == NULL) {
		Log_Error("null ecx key\n");
		return NULL;
	}

	hsm_ecx = (hsm_asym_ecx *)ecx->privkey;
	if (hsm_ecx == NULL) {
		Log_Error("null ecx ctx\n");
		return NULL;
	}

	return hsm_ecx;
}

static hsm_asym_ecx *hsm_engine_pkey_ecx_get_data(EVP_MD_CTX *evp_md_ctx, EVP_PKEY **pkey)
{
	EVP_PKEY_CTX* evp_pkey_ctx;

    evp_pkey_ctx = EVP_MD_CTX_pkey_ctx(evp_md_ctx);
    if (evp_pkey_ctx == NULL) {
		Log_Error("null pkey ctx\n");
        return NULL;
    }

	return hsm_engine_pkey_ecx_get_data_r(evp_pkey_ctx, pkey);
}

static hsm_asym_ecx *hsm_engine_pkey_ecx_get_peerdata_r(EVP_PKEY_CTX* evp_pkey_ctx, EVP_PKEY **pkey)
{
	hsm_asym_ecx *hsm_ecx;
	EVP_PKEY *ecx_pkey;
	ECX_KEY *ecx;

	ecx_pkey = EVP_PKEY_CTX_get0_peerkey(evp_pkey_ctx);
	if (ecx_pkey == NULL) {
		Log_Error("null pkey\n");
		return NULL;
	}

	*pkey = ecx_pkey;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ecx = (ECX_KEY *)EVP_PKEY_get0(*pkey);
	if (ecx == NULL) {
		Log_Error("null ecx key\n");
		return NULL;
	}

	hsm_ecx = (hsm_asym_ecx *)ecx->privkey;
	if (hsm_ecx == NULL) {
		Log_Error("null ecx ctx\n");
		return NULL;
	}

	return hsm_ecx;
}

static int hsm_engine_pkey_ecx_init(EVP_PKEY_CTX *ctx)
{
	hsm_asym_ecx *hsm_ecx;
	EVP_PKEY *pkey;
    ECX_KEY* ecx;

	pkey = EVP_PKEY_CTX_get0_pkey(ctx);
	if (pkey == NULL) {
		Log_Error("null pkey\n");
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ecx = (ECX_KEY *)EVP_PKEY_get0(pkey);
	if (ecx == NULL) {
		Log_Error("null ecx key\n");
		return 0;
	}

	hsm_ecx = (hsm_asym_ecx *)ecx->privkey;
	if (hsm_ecx == NULL) {
		Log_Error("null ecx ctx\n");
		return 0;
	}

	/* default config */
	//hsm_rsa->md = EVP_sha256();
	//hsm_ec->keyid = HSM_INVALID_KEY_ID;
	//hsm_ec->peer_keyid = HSM_INVALID_KEY_ID;
	//memset(&hsm_ec->ctx, 0, sizeof(hsm_ec->ctx));

	return 1;
}

static int hsm_engine_pkey_ecx_copy(EVP_PKEY_CTX *dst, const EVP_PKEY_CTX *src)
{
	/* set dst->pkey = NULL to avoid free pkey when EVP_PKEY_CTX_free(dst), since we still need to use in src->pkey */
	//dst->pkey = NULL;
	
	Log_Error("do nothing\n");
	return -1;
}

static void hsm_engine_pkey_ecx_cleanup(EVP_PKEY_CTX *ctx)
{
	hsm_asym_ecx *hsm_ecx;
	EVP_PKEY *pkey;
    ECX_KEY* ecx;

	pkey = EVP_PKEY_CTX_get0_pkey(ctx);
	if (pkey == NULL) {
		Log_Error("null pkey\n");
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ecx = (ECX_KEY *)EVP_PKEY_get0(pkey);
	if (ecx == NULL) {
		Log_Error("null ecx key\n");
		return;
	}

	hsm_ecx = (hsm_asym_ecx *)ecx->privkey;
	if (hsm_ecx == NULL) {
		Log_Error("null ecx ctx\n");
		return;
	}
	
	if ((hsm_ecx->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) != 0U) {
		hb_akcipher_destroy(&hsm_ecx->context);
		hsm_ecx->flag = 0;
	}

	hsm_ecx->keyid = -1;
	
	if (hsm_ecx->eddsa_ctx.eddsa_context != NULL) {
    	OPENSSL_free(hsm_ecx->eddsa_ctx.eddsa_context);
	}

    OPENSSL_free(ecx->privkey);
	ecx->privkey = NULL;
	return;
}

static int hsm_engine_pkey_ecx_digestsignverify_init(hsm_asym_ecx *hsm_ecx, EVP_PKEY *pkey, uint32_t mode, uint32_t *algo)
{
	hb_akcipher_config akcipher_config;
    key_serial_t keyid;
	int ret;
	int type;

	keyid = hsm_ecx->keyid;
	type = EVP_PKEY_base_id(pkey);

	if (type == EVP_PKEY_ED25519) {
		*algo = TA_ALGO_ED25519;
	} else if (type == EVP_PKEY_ED448) {
		*algo = TA_ALGO_ED448;
	} else {
		Log_Error("unsupport pkey type %d\n", type);
		return -1;
	}

	memset(&akcipher_config, 0, sizeof(akcipher_config));
	akcipher_config.key = (uint8_t *)&keyid;
	akcipher_config.keylen = (uint32_t)sizeof(keyid);
	akcipher_config.mode = mode;
	akcipher_config.algo = *algo;

	ret = (int)hb_akcipher_init(&hsm_ecx->context, &akcipher_config);
	if (ret) {
		Log_Error("init ecx sign fail with error code 0x%x\n", ret);
		return -1;
	}

	hsm_ecx->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

static int hsm_engine_pkey_ecx_digestsign_r(hsm_asym_ecx *hsm_ecx, uint32_t algo, unsigned char *sig, 
													size_t *siglen, const unsigned char *tbs, size_t tbslen)
{
	struct hb_akcipher_params akcipher_param;
	struct eddsa_param_t *eddsa_param;
	struct hb_asym_eddsa_ctx *eddsa_ctx;
	int ret;

	eddsa_param = &akcipher_param.param_type.eddsa;
	eddsa_ctx = &hsm_ecx->eddsa_ctx;

	memset(&akcipher_param, 0, sizeof(akcipher_param));
	akcipher_param.algo = algo;
	eddsa_param->prehash_flag = eddsa_ctx->ph_flag;
	eddsa_param->ctx = eddsa_ctx->eddsa_context;
	eddsa_param->ctx_len = eddsa_ctx->eddsa_context_len;

	ret = (int)hb_akcipher_sign(&hsm_ecx->context, &akcipher_param, tbs, (uint32_t)tbslen, sig, siglen);
	if (ret) {
		Log_Error("ecx sign fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static int hsm_engine_pkey_ecx_digestsign(EVP_MD_CTX *evp_md_ctx, unsigned char *sig, size_t *siglen,
                       								const unsigned char *tbs, size_t tbslen)
{
	hsm_asym_ecx *hsm_ecx;
	EVP_PKEY *pkey;   
	uint32_t algo;
	int ret;

	if (evp_md_ctx == NULL || siglen == NULL || tbslen == 0U) {
		Log_Error("null parameter %p %p %ld\n", evp_md_ctx, siglen, tbslen);
		return -1;
	}

	hsm_ecx = hsm_engine_pkey_ecx_get_data(evp_md_ctx, &pkey);
	if (hsm_ecx == NULL) {
		Log_Error("null ecx ctx\n");
		return 0;
	}

	if (*siglen < (size_t)EVP_PKEY_size(pkey)) {
		//Log_Error("siglen %ld is shorter than %d\n", *siglen, EVP_PKEY_size(pkey));
		*siglen = (size_t)EVP_PKEY_size(pkey);
		return 1;
	}

	ret = hsm_engine_pkey_ecx_digestsignverify_init(hsm_ecx, pkey, EN_MODE_SIGN, &algo);
	if (ret != 1) {
		Log_Error("init ecx sign fail with error code 0x%x\n", ret);
		return -1;
	}

	return hsm_engine_pkey_ecx_digestsign_r(hsm_ecx, algo, sig, siglen, tbs, tbslen);
}

static int hsm_engine_pkey_ecx_digestverify_r(hsm_asym_ecx *hsm_ecx, uint32_t algo, const unsigned char *sig,
													size_t siglen, const unsigned char *tbs, size_t tbslen)
{
	struct hb_akcipher_params akcipher_param;
	struct eddsa_param_t *eddsa_param;
	struct hb_asym_eddsa_ctx *eddsa_ctx;
	int ret;

	eddsa_param = &akcipher_param.param_type.eddsa;
	eddsa_ctx = &hsm_ecx->eddsa_ctx;

	memset(&akcipher_param, 0, sizeof(akcipher_param));
	akcipher_param.algo = algo;
	eddsa_param->prehash_flag = eddsa_ctx->ph_flag;
	eddsa_param->ctx = eddsa_ctx->eddsa_context;
	eddsa_param->ctx_len = eddsa_ctx->eddsa_context_len;

	ret = (int)hb_akcipher_verify(&hsm_ecx->context, &akcipher_param, tbs, tbslen, sig, siglen);
	if (ret) {
		Log_Error("ecx verify fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static int hsm_engine_pkey_ecx_digestverify(EVP_MD_CTX *evp_md_ctx, const unsigned char *sig, size_t siglen,
                       								const unsigned char *tbs, size_t tbslen)
{
	hsm_asym_ecx *hsm_ecx;
	EVP_PKEY *pkey;
	uint32_t algo;
	int ret;

	if (evp_md_ctx == NULL || sig == NULL || siglen == 0U || tbs == NULL || tbslen == 0U) {
		Log_Error("null parameter %p %p %ld %p %ld\n", evp_md_ctx, sig, siglen, tbs, tbslen);
		return -1;
	}

	hsm_ecx = hsm_engine_pkey_ecx_get_data(evp_md_ctx, &pkey);
	if (hsm_ecx == NULL) {
		Log_Error("null ecx ctx\n");
		return 0;
	}

	ret = hsm_engine_pkey_ecx_digestsignverify_init(hsm_ecx, pkey, EN_MODE_VERIFY, &algo);
	if (ret != 1) {
		Log_Error("init ecx sign fail with error code 0x%x\n", ret);
		return -1;
	}

	return hsm_engine_pkey_ecx_digestverify_r(hsm_ecx, algo, sig, siglen, tbs, tbslen);
}

static int hsm_engine_pkey_ecx_ctrl_set_context(hsm_asym_ecx *hsm_ecx, int num, void *ptr)
{
	uint8_t *tmp_context;

	if (num > 0) {
		//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		tmp_context = OPENSSL_malloc((size_t)num);
		if (tmp_context == NULL) {
			Log_Error("malloc len %d context buffer fail\n", num);
			return 0;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		memcpy(tmp_context, (uint8_t *)ptr, (size_t)num);
		OPENSSL_free(hsm_ecx->eddsa_ctx.eddsa_context);
		hsm_ecx->eddsa_ctx.eddsa_context = tmp_context;
	} else {
		/* set null-ID */
		OPENSSL_free(hsm_ecx->eddsa_ctx.eddsa_context);
		hsm_ecx->eddsa_ctx.eddsa_context = NULL;
	}
	hsm_ecx->eddsa_ctx.eddsa_context_len = (uint32_t)num;

	return 1;
}

static int hsm_engine_pkey_ecx_ctrl_set_peerkey(hsm_asym_ecx *hsm_ecx, void *ptr)
{
	ECX_KEY* peer_ecx;
	hsm_asym_ecx *hsm_peer_ecx ;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	peer_ecx = EVP_PKEY_get0((EVP_PKEY *)ptr);
	if (peer_ecx == NULL) {
		Log_Error("null peer pkey\n");
		return 0;
	}
	
	hsm_peer_ecx = (hsm_asym_ecx *)peer_ecx->privkey;
	if (hsm_peer_ecx == NULL) {
		Log_Error("null peer ecx ctx\n");
		return 0;
	}

	hsm_ecx->peer_keyid = hsm_peer_ecx->keyid;
	//to do: hsm_peer_ecx?

	return 1;
}

static int hsm_engine_pkey_ecx_ctrl(EVP_PKEY_CTX *ctx, int type, int num, void *ptr)
{
	hsm_asym_ecx *hsm_ecx;
	EVP_PKEY *pkey;

	hsm_ecx = hsm_engine_pkey_ecx_get_data_r(ctx, &pkey);
	if (hsm_ecx == NULL) {
		Log_Error("null ecx ctx\n");
		return 0;
	}

    switch (type) {
    case EVP_PKEY_CTRL_MD:
        /* Only NULL allowed as digest */
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        if (ptr == NULL || (const EVP_MD *)ptr == EVP_md_null())
            return 1;
        Log_Error("Eddsa only allow NULL as digest\n");
        return 0;

    case EVP_PKEY_CTRL_DIGESTINIT:
        return 1;

	case EVP_PKEY_CTRL_SET_EDDSA_PH_FLAG:
        if (num < 0)
            return -2;
        hsm_ecx->eddsa_ctx.ph_flag = (num != 0) ? (uint8_t)1 : (uint8_t)0;
        return 1;

    case EVP_PKEY_CTRL_SET_EDDSA_CONTEXT:
        return hsm_engine_pkey_ecx_ctrl_set_context(hsm_ecx, num, ptr);

	case EVP_PKEY_CTRL_PEER_KEY:
		return hsm_engine_pkey_ecx_ctrl_set_peerkey(hsm_ecx, ptr);

    default:
		Log_Error("unsupport ctl cmd %d\n", type);
        return -2;
    }
}

static int hsm_pkey_set_eddsa_method(int nid)
{
	EVP_PKEY_METHOD *pkey_method = NULL;

    pkey_method = EVP_PKEY_meth_new(nid, (int)((uint32_t)EVP_PKEY_FLAG_AUTOARGLEN | (uint32_t)EVP_PKEY_FLAG_SIGCTX_CUSTOM));
    if (pkey_method == NULL) {
		Log_Error("new %s pkey meth fail\n", OBJ_nid2sn(nid));
		return 0;
	}

	EVP_PKEY_meth_set_init(pkey_method, hsm_engine_pkey_ecx_init);
	EVP_PKEY_meth_set_copy(pkey_method, hsm_engine_pkey_ecx_copy);
	EVP_PKEY_meth_set_cleanup(pkey_method, hsm_engine_pkey_ecx_cleanup);
	EVP_PKEY_meth_set_keygen(pkey_method, NULL, NULL);
	EVP_PKEY_meth_set_digestsign(pkey_method, hsm_engine_pkey_ecx_digestsign);
	EVP_PKEY_meth_set_digestverify(pkey_method, hsm_engine_pkey_ecx_digestverify);
	EVP_PKEY_meth_set_ctrl(pkey_method, hsm_engine_pkey_ecx_ctrl, NULL);

	if (nid == EVP_PKEY_ED25519) {
		pkey_meth.ed25519 = pkey_method;
	} else if (nid == EVP_PKEY_ED448) {
		pkey_meth.ed448 = pkey_method;
	} else {
		Log_Error("unsupport nid is %d, %s\n", nid, OBJ_nid2sn(nid));
		EVP_PKEY_meth_free(pkey_method);
		pkey_method = NULL;
		return 0;
	}

    return 1;
}

int hsm_pkey_create_eddsa(void)
{
	int ret;

	ret = hsm_pkey_set_eddsa_method(EVP_PKEY_ED25519);
	if (ret != 1) {
		Log_Error("create ed25519 method fail\n");
		return -1;
	}

	ret = hsm_pkey_set_eddsa_method(EVP_PKEY_ED448);
	if (ret != 1) {
		Log_Error("create ed448 method fail\n");
		return -2;
	}

    return 1;
}

static int hsm_engine_pkey_ecx_derive_init(hsm_asym_ecx *ecx, EVP_PKEY *pkey, size_t *keylen)
{
	int evp_type;
	hb_kpp_config kpp_config;
    key_serial_t keyid;	
	int ret;

	if (*keylen < sizeof(keyid)) {
		Log_Error("keylen %ld is shorter than %ld\n", *keylen, sizeof(keyid));
		*keylen = sizeof(keyid);
		return 1;
	}

	keyid = ecx->keyid;
	memset(&kpp_config, 0, sizeof(kpp_config));
	kpp_config.own_key = (uint8_t *)&keyid;
	kpp_config.own_keylen = (uint32_t)sizeof(keyid);
	
	evp_type = EVP_PKEY_base_id(pkey);
	if (evp_type == EVP_PKEY_X25519) {
		kpp_config.algo = TA_ALG_X25519;
	} else if (evp_type == EVP_PKEY_X448) {
		kpp_config.algo = TA_ALGO_X448;
	} else {
		Log_Error("unsupport ecx type cmd %d\n", evp_type);
		return -1;
	}

	ret = (int)hb_kpp_init(&ecx->context, &kpp_config);
	if (ret) {
		Log_Error("init ecx derive fail with error code 0x%x\n", ret);
		return -1;
	}

	ecx->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

static int hsm_engine_pkey_ecx_derive(EVP_PKEY_CTX *ctx, unsigned char *key, size_t *keylen)
{
	hsm_asym_ecx *hsm_local_ecx;
	hsm_asym_ecx *hsm_peer_ecx;
	EVP_PKEY *local_pkey;
	EVP_PKEY *peer_pkey;
	key_serial_t peer_keyid;
	int ret;

	if (ctx == NULL || key == NULL || keylen == NULL) {
		Log_Error("null parameter %p %p %p\n", ctx, key, keylen);
		return 0;
	}

	hsm_local_ecx = hsm_engine_pkey_ecx_get_data_r(ctx, &local_pkey);
	if (hsm_local_ecx == NULL) {
		Log_Error("null local ecx ctx\n");
		return 0;
	}

	hsm_peer_ecx = hsm_engine_pkey_ecx_get_peerdata_r(ctx, &peer_pkey);
	if (hsm_peer_ecx == NULL) {
		Log_Error("null peer ecx ctx\n");
		return 0;
	}

	ret = hsm_engine_pkey_ecx_derive_init(hsm_local_ecx, local_pkey, keylen);
	if (ret != 1) {
		Log_Error("init ecx derive fail with error code 0x%x\n", ret);
		return -1;
	}

	peer_keyid = hsm_peer_ecx->keyid;
	ret = (int)hb_kpp_derive_key(&hsm_local_ecx->context, (uint8_t *)&peer_keyid, (uint32_t)sizeof(peer_keyid), key, (uint32_t *)keylen);
	if (ret) {
		Log_Error("ecx derive fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static void hsm_engine_pkey_ecxdh_cleanup(EVP_PKEY_CTX *ctx)
{
	hsm_asym_ecx *hsm_ecx;
	EVP_PKEY *pkey;
    ECX_KEY* ecx;

	pkey = EVP_PKEY_CTX_get0_pkey(ctx);
	if (pkey == NULL) {
		Log_Error("null pkey\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ecx = (ECX_KEY *)EVP_PKEY_get0(pkey);
	if (ecx == NULL) {
		Log_Error("null ecx key\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	hsm_ecx = (hsm_asym_ecx *)ecx->privkey;
	if (hsm_ecx == NULL) {
		Log_Error("null ecx ctx\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}
	
	if ((hsm_ecx->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) != 0U) {
		hb_kpp_destroy(&hsm_ecx->context);
		hsm_ecx->flag = 0;
	}

	hsm_ecx->keyid = -1;
	
	if (hsm_ecx->eddsa_ctx.eddsa_context != NULL) {
    	OPENSSL_free(hsm_ecx->eddsa_ctx.eddsa_context);
	}

    OPENSSL_free(ecx->privkey);
	ecx->privkey = NULL;

err1:
	return;
}

static int hsm_pkey_set_ecxdh_method(int nid)
{
	EVP_PKEY_METHOD *pkey_method = NULL;

    pkey_method = EVP_PKEY_meth_new(nid, 0);
    if (pkey_method == NULL) {
		Log_Error("new %s pkey meth fail\n", OBJ_nid2sn(nid));
		return 0;
	}

	EVP_PKEY_meth_set_init(pkey_method, hsm_engine_pkey_ecx_init);
	EVP_PKEY_meth_set_copy(pkey_method, hsm_engine_pkey_ecx_copy);
	EVP_PKEY_meth_set_cleanup(pkey_method, hsm_engine_pkey_ecxdh_cleanup);
	EVP_PKEY_meth_set_keygen(pkey_method, NULL, NULL);
	EVP_PKEY_meth_set_derive(pkey_method, NULL, hsm_engine_pkey_ecx_derive);
	EVP_PKEY_meth_set_ctrl(pkey_method, hsm_engine_pkey_ecx_ctrl, NULL);

	if (nid == EVP_PKEY_X25519) {
		pkey_meth.x25519 = pkey_method;
	} else if (nid == EVP_PKEY_X448) {
		pkey_meth.x448 = pkey_method;
	} else {
		Log_Error("unsupport nid is %d, %s\n", nid, OBJ_nid2sn(nid));
		EVP_PKEY_meth_free(pkey_method);
		pkey_method = NULL;
		return 0;
	}

    return 1;
}

int hsm_pkey_create_ecxdh(void)
{
	int ret;

	ret = hsm_pkey_set_ecxdh_method(EVP_PKEY_X25519);
	if (ret != 1) {
		Log_Error("create x25519 method fail\n");
		return -1;
	}

	ret = hsm_pkey_set_ecxdh_method(EVP_PKEY_X448);
	if (ret != 1) {
		Log_Error("create x448 method fail\n");
		return -2;
	}

    return 1;
}

