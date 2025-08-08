/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file tee_engine_key.c
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */

#include "tee_engine_internal.h"
#include "tee_engine_pkey.h"

static int tee_engine_export_hsm_public_key(key_serial_t keyid, char *buffer, int *len)
{
	int read_len;
	size_t buflen = 0;
	int ret = 0;

	if (buffer == NULL || len == NULL) {
		Log_Error("null parameter\n");
		return -1;
	}

	buflen = (size_t)*len;

	read_len = (int)hb_st_pubkey_read(keyid, buffer, buflen);
	if (read_len == HBST_LOAD_ERR_GENERIC) {
		Log_Error("read public key fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	*len = read_len;
	ret = 0;

err1:
	return ret;
}

static int tee_engine_set_ecx_pkey(EVP_PKEY* evp_pkey, key_serial_t keyid, uint32_t is_private)
{
    ECX_KEY* ecx;
	tee_asym_ecx *tee_ecx;

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    tee_ecx = (tee_asym_ecx *)OPENSSL_zalloc(sizeof(tee_asym_ecx));
    if (tee_ecx == NULL) {
		Log_Error("malloc len %ld memory fail\n", sizeof(tee_asym_ecx));
        return 0;
    }

	tee_ecx->keyid = keyid;
	tee_ecx->is_private = is_private;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ecx = EVP_PKEY_get0(evp_pkey);
    if (ecx == NULL) {
		Log_Error("get ecx from pkey fail\n");
		tee_engine_print_openssl_errors();
		OPENSSL_free(tee_ecx);
		tee_ecx = NULL;
        return 0;
    }

	ecx->privkey = (unsigned char *)tee_ecx;

	return 1;
}

static key_serial_t tee_engine_get_keyid(const char *key)
{
	key_serial_t keyid;
	char *end = NULL;

    if (key == NULL) {
		Log_Error("null parameter\n");
        return -1;
    }

	errno = 0;
	keyid = strtol(key, &end, 10);
	if (errno != 0 || *end != '\0') {
		Log_Error("invalid key\n");
		return -1;
    }

	return keyid;
}

static EVP_PKEY *tee_engine_set_key(EVP_PKEY* pkey, key_serial_t keyid, uint32_t is_private)
{
	int key_type = EVP_PKEY_NONE;
	int ret;

	key_type = EVP_PKEY_id(pkey);

	if (key_type == EVP_PKEY_X25519) {
		ret = tee_engine_set_ecx_pkey(pkey, keyid, is_private);
	} else {
		ret = -1;
	}
    if (ret != 1) {
		Log_Error("set type %d pkey fail\n", key_type);
        return NULL;
    }

	return pkey;
}

static EVP_PKEY *tee_engine_load_key(ENGINE *engine, const char *key, uint32_t is_private)
{
	EVP_PKEY* pkey = NULL;
	key_serial_t keyid;
	int key_type = EVP_PKEY_NONE;
	char public_key[900];
	int public_key_length = 0;
	int ret;

	keyid = tee_engine_get_keyid(key);
	if (keyid < 0) {
        Log_Error("get key id fail\n");
        return NULL;
    }

	public_key_length = (int)sizeof(public_key);

	ret = tee_engine_export_hsm_public_key(keyid, public_key, &public_key_length);
	if (ret) {
        Log_Error("export public key data fail %d\n", ret);
        return NULL;
    }

	BIO *bio = BIO_new_mem_buf(public_key, public_key_length);
    if (bio == NULL) {
		Log_Error("new bio fail\n");
        return NULL;
    }

    pkey = PEM_read_bio_PUBKEY(bio, NULL, NULL, NULL);
    if (pkey == NULL) {
		Log_Error("get type %d pkey fail\n", key_type);
		BIO_free(bio);
        return NULL;
    }

	BIO_free(bio);

	return tee_engine_set_key(pkey, keyid, is_private);
}

EVP_PKEY *tee_engine_load_pubkey(ENGINE *engine, const char *priv_key,
										UI_METHOD *ui_method, void *callback_data)
{
    (void)ui_method;
    (void)callback_data;

	return tee_engine_load_key(engine, priv_key, 0);
}

EVP_PKEY *tee_engine_load_privkey(ENGINE *engine, const char *priv_key,
										UI_METHOD *ui_method, void *callback_data)
{
    (void)ui_method;
    (void)callback_data;

	return tee_engine_load_key(engine, priv_key, 1);
}

