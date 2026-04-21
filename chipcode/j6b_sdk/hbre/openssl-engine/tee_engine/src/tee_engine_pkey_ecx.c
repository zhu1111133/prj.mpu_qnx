/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file tee_engine_pkey_ecx.c
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */

#include "tee_engine_internal.h"
#include "tee_engine_pkey.h"

static tee_asym_ecx *tee_engine_pkey_ecx_get_data_r(EVP_PKEY_CTX* evp_pkey_ctx, EVP_PKEY **pkey)
{
	tee_asym_ecx *tee_ecx;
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

	tee_ecx = (tee_asym_ecx *)ecx->privkey;
	if (tee_ecx == NULL) {
		Log_Error("null ecx ctx\n");
		return NULL;
	}

	return tee_ecx;
}

static tee_asym_ecx *tee_engine_pkey_ecx_get_peerdata_r(EVP_PKEY_CTX* evp_pkey_ctx, EVP_PKEY **pkey)
{
	tee_asym_ecx *tee_ecx;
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

	tee_ecx = (tee_asym_ecx *)ecx->privkey;
	if (tee_ecx == NULL) {
		Log_Error("null ecx ctx\n");
		return NULL;
	}

	return tee_ecx;
}

static int tee_engine_pkey_ecx_init(EVP_PKEY_CTX *ctx)
{
	tee_asym_ecx *tee_ecx;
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

	tee_ecx = (tee_asym_ecx *)ecx->privkey;
	if (tee_ecx == NULL) {
		Log_Error("null ecx ctx\n");
		return 0;
	}

	return 1;
}

static int tee_engine_pkey_ecx_copy(EVP_PKEY_CTX *dst, EVP_PKEY_CTX *src)
{
	/* set dst->pkey = NULL to avoid free pkey when EVP_PKEY_CTX_free(dst), since we still need to use in src->pkey */
	//dst->pkey = NULL;
	
	Log_Error("do nothing\n");
	return -1;
}

static int tee_engine_pkey_ecx_derive_init(tee_asym_ecx *ecx, EVP_PKEY *pkey)
{
	int evp_type;
	hb_kpp_config kpp_config;
    key_serial_t keyid;	
	int ret;

	keyid = ecx->keyid;
	memset(&kpp_config, 0, sizeof(kpp_config));
	kpp_config.own_key = (uint8_t *)&keyid;
	kpp_config.own_keylen = (uint32_t)sizeof(keyid);
	kpp_config.no_hsm_flag = OPTEE_SOFT_LIBRARY_FLAG;

	evp_type = EVP_PKEY_base_id(pkey);
	if (evp_type == EVP_PKEY_X25519) {
		kpp_config.algo = TA_ALG_X25519;
	} else {
		Log_Error("unsupport ecx type cmd %d\n", evp_type);
		return -1;
	}

	ret = (int)hb_kpp_init(&ecx->context, &kpp_config);
	if (ret) {
		Log_Error("init ecx derive fail with error code 0x%x\n", ret);
		return -1;
	}

	ecx->flag = TEE_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

static int tee_engine_pkey_ecx_derive(EVP_PKEY_CTX *ctx, unsigned char *key, size_t *keylen)
{
	tee_asym_ecx *local_ecx;
	tee_asym_ecx *peer_ecx;
	EVP_PKEY *local_pkey;
	EVP_PKEY *peer_pkey;
	key_serial_t peer_keyid;
	int ret;

	if (ctx == NULL || key == NULL || keylen == NULL) {
		Log_Error("null parameter %p %p %p\n", ctx, key, keylen);
		return 0;
	}

	local_ecx = tee_engine_pkey_ecx_get_data_r(ctx, &local_pkey);
	if (local_ecx == NULL) {
		Log_Error("null local ecx ctx\n");
		return 0;
	}

	peer_ecx = tee_engine_pkey_ecx_get_peerdata_r(ctx, &peer_pkey);
	if (peer_ecx == NULL) {
		Log_Error("null peer ecx ctx\n");
		return 0;
	}

	ret = tee_engine_pkey_ecx_derive_init(local_ecx, local_pkey);
	if (ret != 1) {
		Log_Error("init ecx derive fail with error code 0x%x\n", ret);
		return -1;
	}

	peer_keyid = peer_ecx->keyid;
	ret = (int)hb_kpp_derive_key(&local_ecx->context, (uint8_t *)&peer_keyid, (uint32_t)sizeof(peer_keyid), key, (uint32_t *)keylen);
	if (ret) {
		Log_Error("ecx derive fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static void tee_engine_pkey_ecxdh_cleanup(EVP_PKEY_CTX *ctx)
{
	tee_asym_ecx *tee_ecx;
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

	tee_ecx = (tee_asym_ecx *)ecx->privkey;
	if (tee_ecx == NULL) {
		Log_Error("null ecx ctx\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	if ((tee_ecx->flag & TEE_CRYPTO_CTX_FLAG_INIT_DONE) != 0U) {
		hb_kpp_destroy(&tee_ecx->context);
		tee_ecx->flag = 0;
	}

	tee_ecx->keyid = -1;

    OPENSSL_free(ecx->privkey);
	ecx->privkey = NULL;

err1:
	return;
}

static int tee_engine_pkey_ecx_ctrl_set_peerkey(tee_asym_ecx *tee_ecx, void *ptr)
{
	ECX_KEY* peer_ecx;
	tee_asym_ecx *tee_peer_ecx ;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	peer_ecx = EVP_PKEY_get0((EVP_PKEY *)ptr);
	if (peer_ecx == NULL) {
		Log_Error("null peer pkey\n");
		return 0;
	}
	
	tee_peer_ecx = (tee_asym_ecx *)peer_ecx->privkey;
	if (tee_peer_ecx == NULL) {
		Log_Error("null peer ecx ctx\n");
		return 0;
	}

	tee_ecx->peer_keyid = tee_peer_ecx->keyid;

	return 1;
}

static int tee_engine_pkey_ecx_ctrl(EVP_PKEY_CTX *ctx, int type, int num, void *ptr)
{
	tee_asym_ecx *tee_ecx;
	EVP_PKEY *pkey;

	tee_ecx = tee_engine_pkey_ecx_get_data_r(ctx, &pkey);
	if (tee_ecx == NULL) {
		Log_Error("null ecx ctx\n");
		return 0;
	}

    switch (type) {

	case EVP_PKEY_CTRL_PEER_KEY:
		return tee_engine_pkey_ecx_ctrl_set_peerkey(tee_ecx, ptr);

    default:
		Log_Error("unsupport ctl cmd %d\n", type);
        return -2;
    }
}

static int tee_pkey_set_ecxdh_method(int nid)
{
	EVP_PKEY_METHOD *pkey_method = NULL;

    pkey_method = EVP_PKEY_meth_new(nid, 0);
    if (pkey_method == NULL) {
		Log_Error("new %s pkey meth fail\n", OBJ_nid2sn(nid));
		return 0;
	}

	EVP_PKEY_meth_set_init(pkey_method, tee_engine_pkey_ecx_init);
	EVP_PKEY_meth_set_copy(pkey_method, tee_engine_pkey_ecx_copy);
	EVP_PKEY_meth_set_cleanup(pkey_method, tee_engine_pkey_ecxdh_cleanup);
	EVP_PKEY_meth_set_keygen(pkey_method, NULL, NULL);
	EVP_PKEY_meth_set_derive(pkey_method, NULL, tee_engine_pkey_ecx_derive);
	EVP_PKEY_meth_set_ctrl(pkey_method, tee_engine_pkey_ecx_ctrl, NULL);

	if (nid == EVP_PKEY_X25519) {
		tee_pkey_method.x25519 = pkey_method;
	} else {
		Log_Error("unsupport nid is %d, %s\n", nid, OBJ_nid2sn(nid));
		EVP_PKEY_meth_free(pkey_method);
		pkey_method = NULL;
		return 0;
	}

    return 1;
}

int tee_pkey_create_ecxdh(void)
{
	int ret;

	ret = tee_pkey_set_ecxdh_method(EVP_PKEY_X25519);
	if (ret != 1) {
		Log_Error("create x25519 method fail\n");
		return -1;
	}

    return 1;
}

