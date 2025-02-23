/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_engine_internal.h"
#include "hsm_engine_pkey.h"

int ec_ex_index = 0;

void hsm_alloc_ec_ex_index(void)
{
	if (ec_ex_index == 0) {
		while (ec_ex_index == 0) /* Workaround for OpenSSL RT3710 */
			ec_ex_index = EC_KEY_get_ex_new_index(0, "hsm ecc", NULL, NULL, NULL);
		if (ec_ex_index < 0)
			ec_ex_index = 0; /* Fallback to app_data */
	}
}

hsm_asym_ec *hsm_engine_pkey_ec_get_data(EVP_PKEY_CTX *ctx, EVP_PKEY **pkey, EC_KEY **ec)
{
	hsm_asym_ec *hsm_ec;
	EVP_PKEY *get_pkey = NULL;
	EC_KEY *get_ec = NULL;

	get_pkey = EVP_PKEY_CTX_get0_pkey(ctx);
	if (get_pkey == NULL) {
		//Log_Debug("null pkey\n");
		return NULL;
	}

	get_ec = (EC_KEY *)EVP_PKEY_get0_EC_KEY(get_pkey);
	if (get_ec == NULL) {
		Log_Error("null ecc key\n");
		return NULL;
	}

	*pkey = get_pkey;
	*ec = get_ec;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	hsm_ec = (hsm_asym_ec *)EC_KEY_get_ex_data(get_ec, ec_ex_index);
	if (hsm_ec == NULL) {
		Log_Error("null ecc ctx\n");
		return NULL;
	}

	return hsm_ec;
}

static int hsm_engine_pkey_ec_sign_get_hsm_algo(const EC_GROUP *group, uint32_t *algo)
{
	int nid;
	int ret = 1;

	nid = EC_GROUP_get_curve_name(group);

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

	case NID_sm2:
		*algo = TA_ALG_SM2_DSA_SM3;
		break;
	
	default:
		Log_Error("unsupported pkey nid: %d", nid);
		ret = 0;
	}

	return ret;
}

static int hsm_engine_pkey_ec_derive_get_hsm_algo(const EC_GROUP *group, uint32_t *algo)
{
	int nid;
	int ret = 1;

	nid = EC_GROUP_get_curve_name(group);

	switch (nid) {
	case NID_X9_62_prime256v1:
		*algo = TA_ALGO_ECDH_P256;
		break;

	case NID_secp384r1:
		*algo = TA_ALGO_ECDH_P384;
		break;

	case NID_secp521r1:
		*algo = TA_ALGO_ECDH_P521;		
		break;
	
	default:
		Log_Error("unsupported pkey nid: %d", nid);
		ret = 0;
	}

	return ret;
}

int hsm_engine_pkey_ec_init(EVP_PKEY_CTX *ctx)
{
	hsm_asym_ec *hsm_ec;
	EVP_PKEY *pkey;
	EC_KEY* ec;

	hsm_ec = hsm_engine_pkey_ec_get_data(ctx, &pkey, &ec);
	if (hsm_ec == NULL) {
		Log_Error("null ecc ctx\n");
		return 0;
	}

	/* default config */
	//hsm_rsa->md = EVP_sha256();
	//hsm_ec->keyid = HSM_INVALID_KEY_ID;
	//hsm_ec->peer_keyid = HSM_INVALID_KEY_ID;
	//memset(&hsm_ec->ctx, 0, sizeof(hsm_ec->ctx));

	return 1;
}

int hsm_engine_pkey_ec_copy(EVP_PKEY_CTX *dst, const EVP_PKEY_CTX *src)
{
	/* set dst->pkey = NULL to avoid free pkey when EVP_PKEY_CTX_free(dst), since we still need to use in src->pkey */
	EVP_PKEY_free(dst->pkey);
	dst->pkey = NULL;

	return 1;
}

static void hsm_engine_pkey_ec_cleanup(EVP_PKEY_CTX *ctx)
{
	hsm_asym_ec *hsm_ec;
	EVP_PKEY *pkey;
	EC_KEY* ec;
	int operation;

	hsm_ec = hsm_engine_pkey_ec_get_data(ctx, &pkey, &ec);
	if (hsm_ec == NULL) {
		//Log_Debug("ecc clean up null ctx\n");
		return;
	}

	operation = EVP_PKEY_CTX_get_operation(ctx);

	if (hsm_ec->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (operation == EVP_PKEY_OP_DERIVE) {
			hb_kpp_destroy(&hsm_ec->context);
		} else {
			hb_akcipher_destroy(&hsm_ec->context);
		}
		hsm_ec->flag = 0;
	}

	hsm_ec->keyid = -1;
	if (hsm_ec->sm2_ctx.id != NULL) {
    	OPENSSL_free(hsm_ec->sm2_ctx.id);
	}

    OPENSSL_free(hsm_ec);
	hsm_ec = NULL;
	return;
}

static int hsm_engine_pkey_ec_get_rs(const uint8_t *raw_in, size_t raw_in_length, ECDSA_SIG* ec_signature)
{
	BIGNUM* bn_r = NULL;
	BIGNUM* bn_s = NULL;
	int ret;

    bn_r = BN_bin2bn(raw_in, (int) raw_in_length / 2, NULL);
    if (bn_r == NULL) {
		Log_Error("convert r to bignum fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err1;
    }

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    bn_s = BN_bin2bn(raw_in + raw_in_length / 2U, (int)raw_in_length / 2, NULL);
    if (bn_s == NULL) {
		Log_Error("convert s to bignum fail\n");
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
static int hsm_engine_pkey_ec_encode_signature(const uint8_t *raw_in, size_t raw_in_length,
										        	uint8_t *der_out, size_t *der_out_length)
{
	ECDSA_SIG* ec_signature = NULL;
	int der_length;
	int ret;

	if (raw_in == NULL || raw_in_length == 0U || der_out == NULL || der_out_length == NULL) {
		Log_Error("null parameter %p %ld %p %p\n", raw_in, raw_in_length, der_out, der_out_length);
		return -1;
	}

    ec_signature = ECDSA_SIG_new();
    if (ec_signature == NULL) {
		Log_Error("new ecdsa sig fail\n");
        return -1;
    }

    ret = hsm_engine_pkey_ec_get_rs(raw_in, raw_in_length, ec_signature);
    if (ret != 1) {
		Log_Error("get ec r or s fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err1;
    }

    der_length = i2d_ECDSA_SIG(ec_signature, &der_out);
    if (der_length <= 0) {
		Log_Error("convert to der fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err1;
    }

	if (*der_out_length < (size_t)der_length) {
		Log_Error("out_length %ld is shorter than %d\n", *der_out_length, der_length);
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

static int hsm_engine_pkey_ec_check_len(int nid, size_t *raw_out_length, int *r_len, int *s_len)  
{
	int out_len;

	if (r_len == NULL || s_len == NULL) {
		Log_Error("null parameter %p %p\n", r_len, s_len);
		return -1;
	}

	if (nid == NID_X9_62_prime256v1 || nid == EVP_PKEY_SM2) {
		*r_len = 32;
		*s_len = 32;
	} else if (nid == NID_secp384r1) {
		*r_len = 48;
		*s_len = 48;
	} else if (nid == NID_secp521r1) {
		*r_len = 66;
		*s_len = 66;
	} else {
		Log_Error("unsupport nid %d\n", nid);
		return -1;
	}

	/* check out length */
	out_len = *r_len + *s_len;
	if (*raw_out_length < ((size_t)out_len)) {
		Log_Error("out_length %ld is shorter than %d\n", *raw_out_length, out_len);
		return -1;
    }

	return 0;
}

static int hsm_engine_pkey_ec_convert_rs_to_bin(const BIGNUM* bn_r, const BIGNUM* bn_s,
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
		Log_Error("check bignum r len error %d %d\n", r_len, r_num_bytes);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (BN_bn2bin(bn_r, raw_out + pad_len) < 0) {
		Log_Error("convert bignum r to bin fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	/* s: padding zero to satisfy hsm ecdsa length */
	pad_len = s_len - s_num_bytes;
	if (pad_len < 0) {
		Log_Error("check bignum s len error %d %d\n", s_len, s_num_bytes);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (BN_bn2bin(bn_s, raw_out + r_len + pad_len) < 0) {
		Log_Error("convert bignum s to bin fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = 1;

err1:
	return ret;
}

static int hsm_engine_pkey_ec_convert_sig_to_bin(const ECDSA_SIG *der_sig, int r_len, 
															int s_len, uint8_t *raw_out)
{
	const BIGNUM* bn_r = NULL;
	const BIGNUM* bn_s = NULL;	
	int ret;

	if (der_sig == NULL || raw_out == NULL) {
		Log_Error("null parameter %p %p\n", der_sig, raw_out);
		return -1;
	}

	bn_r = ECDSA_SIG_get0_r(der_sig);
	if (bn_r == NULL) {
		Log_Error("failed to get bignum r\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}
	
	bn_s = ECDSA_SIG_get0_s(der_sig);
	if (bn_s == NULL) {
		Log_Error("failed to get bignum s\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = hsm_engine_pkey_ec_convert_rs_to_bin(bn_r, bn_s, r_len, s_len, raw_out);

err1:
	return ret;
}

static int hsm_engine_pkey_ec_get_der_data(ECDSA_SIG** ec_signature, const uint8_t *der_in, size_t der_in_length)
{
	ECDSA_SIG* signature;
	const uint8_t *p = der_in;
    unsigned char *der = NULL;
	int der_length = -1;
	int ret;

    signature = ECDSA_SIG_new();
    if (signature == NULL) {
		Log_Error("new ecdsa sig fail\n");
        return -1;
    }

	*ec_signature = signature;

	if (d2i_ECDSA_SIG(&signature, &der_in, (long)der_in_length) == NULL) {
		Log_Error("d2i_ECDSA_SIG fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	/* Ensure signature uses DER and doesn't have trailing garbage */
	der_length = i2d_ECDSA_SIG(signature, &der);
	if ((size_t)der_length != der_in_length || memcmp(p, der, (size_t)der_length) != 0) {
		Log_Error("i2d_ECDSA_SIG fail, derlen(%d), sig_len(%ld)\n", der_length, der_in_length);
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

//in: der signature
//out: raw signature
static int hsm_engine_pkey_ec_decode_signature(int nid, const uint8_t *der_in, size_t der_in_length,
			  								   uint8_t *raw_out, size_t *raw_out_length)
{
	ECDSA_SIG* ec_signature = NULL;	
	int r_len;
	int s_len;
	int out_len;
	int ret;

	if (der_in == NULL || der_in_length == 0U || raw_out == NULL || raw_out_length == NULL) {
		Log_Error("null parameter %p %ld %p %p\n", der_in, der_in_length, raw_out, raw_out_length);
		return -1;
	}

	ret = hsm_engine_pkey_ec_check_len(nid, raw_out_length, &r_len, &s_len);
	if (ret) {
		Log_Error("fail to get r or s len\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	out_len = r_len + s_len;

	ret = hsm_engine_pkey_ec_get_der_data(&ec_signature, der_in, der_in_length);
	if (ret != 1) {
		Log_Error("d2i_ECDSA_SIG fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	OPENSSL_cleanse(raw_out, *raw_out_length);

	ret = hsm_engine_pkey_ec_convert_sig_to_bin(ec_signature, r_len, s_len, raw_out);
	if (ret != 1) {
		Log_Error("failed to convert r or s bignum to bin\n");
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

static int hsm_engine_pkey_ec_signverify_init(EVP_PKEY_CTX *ctx, uint32_t mode)
{
	hsm_asym_ec *hsm_ec;
	EVP_PKEY *pkey;
    EC_KEY* ec;
	uint32_t ecc_algo;
	hb_akcipher_config akcipher_config;
    key_serial_t keyid;
	int ret;

	hsm_ec = hsm_engine_pkey_ec_get_data(ctx, &pkey, &ec);
	if (hsm_ec == NULL) {
		Log_Error("null ecc ctx\n");
		return -1;
	}

	ret = hsm_engine_pkey_ec_sign_get_hsm_algo(EC_KEY_get0_group(ec), &ecc_algo);
	if (ret == 0) {
		Log_Error("get hsm sign algo fail, curve %d\n", EC_GROUP_get_curve_name(EC_KEY_get0_group(ec)));
		return -1;
	}

	keyid = hsm_ec->keyid;
	hsm_ec->algo = ecc_algo;

	memset(&akcipher_config, 0, sizeof(akcipher_config));
	akcipher_config.key = (uint8_t *)&keyid;
	akcipher_config.keylen = (uint32_t)sizeof(keyid);
	akcipher_config.mode = mode;
	akcipher_config.algo = ecc_algo;

	ret = (int)hb_akcipher_init(&hsm_ec->context, &akcipher_config);
	if (ret) {
		Log_Error("init ec sign fail with error code 0x%x\n", ret);
		return -1;
	}

	hsm_ec->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

int hsm_engine_pkey_ec_sign_init(EVP_PKEY_CTX *ctx)
{
	return hsm_engine_pkey_ec_signverify_init(ctx, EN_MODE_SIGN);
}

int hsm_engine_pkey_ec_verify_init(EVP_PKEY_CTX *ctx)
{
	return hsm_engine_pkey_ec_signverify_init(ctx, EN_MODE_VERIFY);
}

static void hsm_engine_pkey_ec_set_params(struct hb_akcipher_params *param, hsm_asym_ec *hsm_ec)
{
	memset(param, 0, sizeof(struct hb_akcipher_params));
	param->algo = hsm_ec->algo;
	if (hsm_ec->algo == TA_ALG_SM2_DSA_SM3) {
		if (hsm_ec->sm2_ctx.id_set == 0) {
			hsm_ec->sm2_ctx.id_set = 1;
			//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			hsm_ec->sm2_ctx.id = (uint8_t *)OPENSSL_memdup(SM2_DEFAULT_USERID, SM2_DEFAULT_USERID_LEN);
			hsm_ec->sm2_ctx.id_len = SM2_DEFAULT_USERID_LEN;
		} else {
			param->param_type.sm2_dsa.id = hsm_ec->sm2_ctx.id;
			param->param_type.sm2_dsa.id_len = hsm_ec->sm2_ctx.id_len;
		}
	}

	return;
}

int hsm_engine_pkey_ec_sign(EVP_PKEY_CTX *ctx,
                                   unsigned char *sig, size_t *siglen,
                                   const unsigned char *tbs, size_t tbslen)
{
	hsm_asym_ec *hsm_ec;
	EVP_PKEY *pkey;
	EC_KEY* ec;
	struct hb_akcipher_params akcipher_param;
	int ret;
	uint8_t signature_bin[HSM_EC_MAX_SIGNATURE_LENGTH];
	size_t signature_bin_length = HSM_EC_MAX_SIGNATURE_LENGTH;

	if (ctx == NULL || siglen == NULL || tbslen == 0U) {
		Log_Error("null parameter %p %p %ld\n", ctx, siglen, tbslen);
		return -1;
	}

	hsm_ec = hsm_engine_pkey_ec_get_data(ctx, &pkey, &ec);
	if (hsm_ec == NULL) {
		Log_Error("null ecc ctx\n");
		return -1;
	}

	if (*siglen < (size_t)EVP_PKEY_size(pkey)) {
		*siglen = (size_t)EVP_PKEY_size(pkey);
		return 1;
	}

	hsm_engine_pkey_ec_set_params(&akcipher_param, hsm_ec);

	ret = (int)hb_akcipher_sign(&hsm_ec->context, &akcipher_param, tbs, tbslen, signature_bin, &signature_bin_length);
	if (ret != (int)TEEC_SUCCESS && ret != (int)TEEC_ERROR_SHORT_BUFFER) {
		Log_Error("ecc sign fail with error code 0x%x\n", ret);
		return -1;
	}

	ret = hsm_engine_pkey_ec_encode_signature(signature_bin, signature_bin_length, sig, siglen);
	if (ret != 1) {
		Log_Error("convert ecc signature to der fail\n");
		return -1;
	}

	return 1;
}

int hsm_engine_pkey_ec_verify(EVP_PKEY_CTX *ctx,
                                      const unsigned char *sig, size_t siglen,
                                      const unsigned char *tbs, size_t tbslen)
{
	hsm_asym_ec *hsm_ec;
	EVP_PKEY *pkey;
	EC_KEY* ec;
	struct hb_akcipher_params akcipher_param;
    uint8_t signature_bin[HSM_EC_MAX_SIGNATURE_LENGTH] = { 0 };
    size_t signature_bin_length = HSM_EC_MAX_SIGNATURE_LENGTH;
	int ret;

	if (ctx == NULL || sig == NULL || siglen == 0U || tbs == NULL || tbslen == 0U) {
		Log_Error("null parameter %p %p %ld %p %ld\n", ctx, sig, siglen, tbs, tbslen);
		return -1;
	}

	hsm_ec = hsm_engine_pkey_ec_get_data(ctx, &pkey, &ec);
	if (hsm_ec == NULL) {
		Log_Error("null ecc ctx\n");
		return 0;
	}

	hsm_engine_pkey_ec_set_params(&akcipher_param, hsm_ec);

	ret = hsm_engine_pkey_ec_decode_signature(hsm_ec->nid, sig, siglen, signature_bin, &signature_bin_length);
	if (ret != 1) {
		Log_Error("convert ecc signature to raw fail\n");
		return -1;
	}

	ret = (int)hb_akcipher_verify(&hsm_ec->context, &akcipher_param, tbs, tbslen, signature_bin, signature_bin_length);
	if (ret) {
		Log_Error("ecc verify fail with error code 0x%x\n", ret);
		return -1;
	}
	ret = 1;

	return ret;
}

static int hsm_engine_pkey_ec_derive_init(hsm_asym_ec *hsm_ec, hb_kpp_config *config, uint32_t algo, unsigned char *key, size_t *keylen)
{
	key_serial_t keyid;
	int ret;

	if (*keylen < sizeof(keyid)) {
		Log_Error("keylen %ld is shorter than %ld\n", *keylen, sizeof(keyid));
		*keylen = sizeof(keyid);
		return 0;
	}

	keyid = hsm_ec->keyid;

	memset(config, 0, sizeof(hb_kpp_config));
	config->own_key = (uint8_t *)&keyid;
	config->own_keylen = (uint32_t)sizeof(keyid);
	config->algo = algo;

	ret = (int)hb_kpp_init(&hsm_ec->context, config);
	if (ret) {
		Log_Error("init ec derive fail with error code 0x%x\n", ret);
		return -1;
	}

	hsm_ec->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

static int hsm_engine_pkey_ec_derive(EVP_PKEY_CTX *ctx, unsigned char *key, size_t *keylen)
{
	hsm_asym_ec *hsm_ec;
	EVP_PKEY *pkey;
	EC_KEY* ec;
	const EC_GROUP *group;
	uint32_t ecc_algo;
	hb_kpp_config kpp_config;
	key_serial_t peer_keyid;
	int ret;

	if (ctx == NULL || key == NULL || keylen == NULL) {
		Log_Error("null parameter %p %p %p\n", ctx, key, keylen);
		return 0;
	}

	hsm_ec = hsm_engine_pkey_ec_get_data(ctx, &pkey, &ec);
	if (hsm_ec == NULL) {
		Log_Error("null ecc ctx\n");
		return 0;
	}

	group = EC_KEY_get0_group(ec);

	ret = hsm_engine_pkey_ec_derive_get_hsm_algo(group, &ecc_algo);
	if (ret == 0) {
		Log_Error("get hsm derive algo fail, curve %d\n", EC_GROUP_get_curve_name(group));
		return 0;
	}

	ret = (int)hsm_engine_pkey_ec_derive_init(hsm_ec, &kpp_config, ecc_algo, key, keylen);
	if (ret != 1) {
		Log_Error("init ec derive fail with error code 0x%x\n", ret);
		return -1;
	}

	hsm_ec->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	peer_keyid = hsm_ec->peer_keyid;
	ret = (int)hb_kpp_derive_key(&hsm_ec->context, (uint8_t *)&peer_keyid, (uint32_t)sizeof(peer_keyid), key, (uint32_t *)keylen);
	if (ret) {
		Log_Error("ec derive fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static int hsm_engine_pkey_ec_ctrl_set_peerkey(hsm_asym_ec *hsm_ec, int num, void *ptr)
{
	hsm_asym_ec *peer_hsm_ec;
	EC_KEY* peer_ec;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	peer_ec = EVP_PKEY_get0_EC_KEY((EVP_PKEY *)ptr);
	if (peer_ec == NULL) {
		Log_Error("null peer ecc key\n");
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	peer_hsm_ec = (hsm_asym_ec *)EC_KEY_get_ex_data(peer_ec, ec_ex_index);
	if (peer_hsm_ec == NULL) {
		Log_Error("null peer ecc ctx\n");
		return 0;
	}

	hsm_ec->peer_keyid = peer_hsm_ec->keyid;

	if (num == 1) {
	    OPENSSL_free(peer_hsm_ec);
		peer_hsm_ec = NULL;
	}

	return 1;
}

static int hsm_engine_pkey_ec_ctrl_md(hsm_asym_ec *hsm_ec, void *ptr)
{
	int md_nid;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	md_nid = EVP_MD_type((const EVP_MD *)ptr);
	if (md_nid != NID_sha1 && md_nid != NID_ecdsa_with_SHA1 &&
		md_nid != NID_sha224 && md_nid != NID_sha256 &&
		md_nid != NID_sha384 && md_nid != NID_sha512 &&
		md_nid != NID_sha3_224 && md_nid != NID_sha3_256 &&
		md_nid != NID_sha3_384 && md_nid != NID_sha3_512) {
		Log_Error("invalid digest: %d\n", md_nid);
		return 0;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	hsm_ec->md = ptr;

	return 1;
}

static int hsm_engine_pkey_ec_ctrl(EVP_PKEY_CTX *ctx, int type, int num, void *ptr)
{
	hsm_asym_ec *hsm_ec;
	EVP_PKEY *pkey;	
	EC_KEY* ec;

	hsm_ec = hsm_engine_pkey_ec_get_data(ctx, &pkey, &ec);
	if (hsm_ec == NULL) {
		Log_Error("null ecc ctx\n");
		return 0;
	}

    switch (type) {
	case EVP_PKEY_CTRL_PEER_KEY:
		return hsm_engine_pkey_ec_ctrl_set_peerkey(hsm_ec, num, ptr);

    case EVP_PKEY_CTRL_MD:
        return hsm_engine_pkey_ec_ctrl_md(hsm_ec, ptr);

    case EVP_PKEY_CTRL_DIGESTINIT:
		 return 1;

    default:
		Log_Error("unsupport ctl cmd %d\n", type);
        return -2;
    }
}

static int hsm_engine_pkey_ec_ctrl_str(EVP_PKEY_CTX *ctx, const char *type, const char *value)
{
	Log_Error("unsupport ecc ctrl str %s\n", type);
    return -2;
}

int hsm_pkey_create_ecc(void)
{
	EVP_PKEY_METHOD *pkey_method;
	int nid = EVP_PKEY_EC;

    pkey_method = EVP_PKEY_meth_new(nid, 0);
    if (pkey_method == NULL) {
		Log_Error("new %s pkey meth fail\n", OBJ_nid2sn(nid));
		return 0;
	}

	EVP_PKEY_meth_set_init(pkey_method, hsm_engine_pkey_ec_init);
	EVP_PKEY_meth_set_copy(pkey_method, hsm_engine_pkey_ec_copy);
	EVP_PKEY_meth_set_cleanup(pkey_method, hsm_engine_pkey_ec_cleanup);
	EVP_PKEY_meth_set_keygen(pkey_method, NULL, NULL);
	EVP_PKEY_meth_set_sign(pkey_method, hsm_engine_pkey_ec_sign_init, hsm_engine_pkey_ec_sign);
	EVP_PKEY_meth_set_verify(pkey_method, hsm_engine_pkey_ec_verify_init, hsm_engine_pkey_ec_verify);
	EVP_PKEY_meth_set_derive(pkey_method, NULL, hsm_engine_pkey_ec_derive);
	EVP_PKEY_meth_set_encrypt(pkey_method, NULL, NULL);
	EVP_PKEY_meth_set_decrypt(pkey_method, NULL, NULL);
	EVP_PKEY_meth_set_ctrl(pkey_method, hsm_engine_pkey_ec_ctrl, hsm_engine_pkey_ec_ctrl_str);

	pkey_meth.ecc = pkey_method;

    return 1;
}

