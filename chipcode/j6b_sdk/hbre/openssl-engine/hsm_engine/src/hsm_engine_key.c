/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_engine_internal.h"
#include "hsm_engine_pkey.h"

#if 0
EVP_PKEY* hsm_engine_import_openssl_public_key(const uint8_t* pubkey, size_t pubkey_length)
{
	BIO *bio = NULL;
	EVP_PKEY* pkey = NULL;

	bio = BIO_new_mem_buf(pubkey, pubkey_length);	
    if (bio == NULL) {
		Log_Error("new bio fail\n");
        return NULL;
    }

    pkey = PEM_read_bio_PUBKEY(bio, NULL, NULL, NULL);
    if (pkey == NULL) {
		Log_Error("read public key from PEM fail\n");
        return NULL;
    }

	BIO_free(bio);
    return pkey;
}
#endif

static int hsm_engine_export_hsm_public_key_r(key_serial_t keyid, char *buffer, int *len)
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

static int hsm_engine_export_hsm_public_key(key_serial_t keyid, char *buffer, int *len)
{
	return hsm_engine_export_hsm_public_key_r(keyid, buffer, len);
}

static int hsm_engine_set_rsa_pkey(EVP_PKEY* evp_pkey, key_serial_t keyid, uint32_t is_private)
{
	hsm_asym_rsa *hsm_rsa;
	RSA* rsa = NULL;

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    hsm_rsa = (hsm_asym_rsa *)OPENSSL_zalloc(sizeof(hsm_asym_rsa));
    if (hsm_rsa == NULL) {
		Log_Error("malloc len %ld memory fail\n", sizeof(hsm_asym_rsa));
        return 0;
    }

	hsm_rsa->keyid = keyid;
	hsm_rsa->is_private = is_private;

    rsa = EVP_PKEY_get0_RSA(evp_pkey);
    if (rsa == NULL) {
		Log_Error("get rsa from pkey fail\n");
		hsm_engine_print_openssl_errors();
		OPENSSL_free(hsm_rsa);
		hsm_rsa = NULL;
        return 0;
    }

	RSA_set_flags(rsa, RSA_FLAG_EXT_PKEY);
    RSA_set_ex_data(rsa, rsa_ex_index, hsm_rsa);
	//EVP_PKEY_set1_RSA(evp_pkey, rsa); /* Also increments the rsa ref count */
	//RSA_free(rsa); /* Drops our reference to it */

    return 1;
}

static int hsm_engine_set_ec_pkey(EVP_PKEY* evp_pkey, key_serial_t keyid, uint32_t is_private)
{
    EC_KEY* ec;
	hsm_asym_ec *hsm_ecc;

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    hsm_ecc = (hsm_asym_ec *)OPENSSL_zalloc(sizeof(hsm_asym_ec));
    if (hsm_ecc == NULL) {
		Log_Error("malloc len %ld memory fail\n", sizeof(hsm_asym_ec));
        return 0;
    }

	hsm_ecc->keyid = keyid;
	hsm_ecc->is_private = is_private;

    ec = EVP_PKEY_get0_EC_KEY(evp_pkey);
    if (ec == NULL) {
		Log_Error("get ec from pkey fail\n");
		hsm_engine_print_openssl_errors();
		OPENSSL_free(hsm_ecc);
		hsm_ecc = NULL;
        return 0;
    }

	hsm_ecc->nid = EC_GROUP_get_curve_name(EC_KEY_get0_group(ec));
	if (hsm_ecc->nid == EVP_PKEY_SM2) {
	    if (EVP_PKEY_set_alias_type(evp_pkey, EVP_PKEY_SM2) == 0) {
			hsm_engine_print_openssl_errors();
	        Log_Error("set sm2 alias type fail");
			OPENSSL_free(hsm_ecc);
			hsm_ecc = NULL;
	        return -1;
	    }
	}

	EC_KEY_set_ex_data(ec, ec_ex_index, hsm_ecc);
	
	return 1;
}

static int hsm_engine_set_ecx_pkey(EVP_PKEY* evp_pkey, key_serial_t keyid, uint32_t is_private)
{
    ECX_KEY* ecx;
	hsm_asym_ecx *hsm_ecx;

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    hsm_ecx = (hsm_asym_ecx *)OPENSSL_zalloc(sizeof(hsm_asym_ecx));
    if (hsm_ecx == NULL) {
		Log_Error("malloc len %ld memory fail\n", sizeof(hsm_asym_ecx));
        return 0;
    }

	hsm_ecx->keyid = keyid;
	hsm_ecx->is_private = is_private;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ecx = EVP_PKEY_get0(evp_pkey);
    if (ecx == NULL) {
		Log_Error("get ecx from pkey fail\n");
		hsm_engine_print_openssl_errors();
		OPENSSL_free(hsm_ecx);
		hsm_ecx = NULL;
        return 0;
    }

	ecx->privkey = (unsigned char *)hsm_ecx;

	return 1;
}

static key_serial_t hsm_engine_get_keyid(const char *key)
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

static EVP_PKEY *hsm_engine_set_key(EVP_PKEY* pkey, key_serial_t keyid, uint32_t is_private)
{
	int key_type = EVP_PKEY_NONE;
	int ret;

	key_type = EVP_PKEY_id(pkey);

	if (key_type == EVP_PKEY_RSA) {
		ret = hsm_engine_set_rsa_pkey(pkey, keyid, is_private);
	} else if (key_type == EVP_PKEY_EC) {
		ret = hsm_engine_set_ec_pkey(pkey, keyid, is_private);
	} else if (key_type == EVP_PKEY_ED25519 || key_type == EVP_PKEY_X25519 || 
			   key_type == EVP_PKEY_ED448 || key_type == EVP_PKEY_X448) {
		ret = hsm_engine_set_ecx_pkey(pkey, keyid, is_private);
	} else {
		ret = -1;
	}
    if (ret != 1) {
		Log_Error("set type %d pkey fail\n", key_type);
        return NULL;
    }

	return pkey;
}

static EVP_PKEY *hsm_engine_load_key(ENGINE *engine, const char *key, uint32_t is_private)
{
	EVP_PKEY* pkey = NULL;
	key_serial_t keyid;
	int key_type = EVP_PKEY_NONE;
	char public_key[900];
	int public_key_length = 0;
	int ret;

	keyid = hsm_engine_get_keyid(key);
	if (keyid < 0) {
        Log_Error("get key id fail\n");
        return NULL;
    }

	public_key_length = (int)sizeof(public_key);

	ret = hsm_engine_export_hsm_public_key(keyid, public_key, &public_key_length);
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

	return hsm_engine_set_key(pkey, keyid, is_private);
}

EVP_PKEY *hsm_engine_load_pubkey(ENGINE *engine, const char *priv_key,
										UI_METHOD *ui_method, void *callback_data)
{
    (void)ui_method;
    (void)callback_data;

	return hsm_engine_load_key(engine, priv_key, 0);
}

EVP_PKEY *hsm_engine_load_privkey(ENGINE *engine, const char *priv_key,
										UI_METHOD *ui_method, void *callback_data)
{
    (void)ui_method;
    (void)callback_data;

	return hsm_engine_load_key(engine, priv_key, 1);
}

