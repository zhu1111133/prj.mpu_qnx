/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_engine_internal.h"
#include "hsm_engine_pkey.h"

int rsa_ex_index = 0;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hsm_rsa_algo_st rsa_algos[] = {
	{EVP_PKEY_OP_TYPE_CRYPT,	TA_ALGO_SHA256, RSA_PKCS1_PADDING,			TA_ALGO_RSAES_PKCS1_V1_5},
	{EVP_PKEY_OP_TYPE_CRYPT,	TA_ALGO_SHA256, RSA_PKCS1_OAEP_PADDING, 	TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA256},
	{EVP_PKEY_OP_TYPE_CRYPT,	TA_ALGO_SHA384, RSA_PKCS1_OAEP_PADDING, 	TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA384},
	{EVP_PKEY_OP_TYPE_CRYPT,	TA_ALGO_SHA512, RSA_PKCS1_OAEP_PADDING, 	TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA512},
	{EVP_PKEY_OP_TYPE_SIG,		TA_ALGO_SHA256, RSA_PKCS1_PADDING,			TA_ALGO_RSASSA_PKCS1_V1_5_SHA256},
	{EVP_PKEY_OP_TYPE_SIG,		TA_ALGO_SHA384, RSA_PKCS1_PADDING,			TA_ALGO_RSASSA_PKCS1_V1_5_SHA384},
	{EVP_PKEY_OP_TYPE_SIG,		TA_ALGO_SHA512, RSA_PKCS1_PADDING,			TA_ALGO_RSASSA_PKCS1_V1_5_SHA512},
	{EVP_PKEY_OP_TYPE_SIG,		TA_ALGO_SHA256, RSA_PKCS1_PSS_PADDING,		TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256},
	{EVP_PKEY_OP_TYPE_SIG,		TA_ALGO_SHA384, RSA_PKCS1_PSS_PADDING,		TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA384},
	{EVP_PKEY_OP_TYPE_SIG,		TA_ALGO_SHA512, RSA_PKCS1_PSS_PADDING,		TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA512},
};

void hsm_alloc_rsa_ex_index(void)
{
	if (rsa_ex_index == 0) {
		while (rsa_ex_index == 0) /* Workaround for OpenSSL RT3710 */
			rsa_ex_index = RSA_get_ex_new_index(0, "hsm rsa", NULL, NULL, NULL);
		if (rsa_ex_index < 0)
			rsa_ex_index = 0; /* Fallback to app_data */
	}
}

static int hsm_rsa_get_algo_type(int op, const EVP_MD *md, int padding, uint32_t *hsm_algo)
{
	int ret = -1;
	uint32_t hash_algo = 0;
	uint32_t i;

	assert(md != NULL);
	assert(hsm_algo != NULL);

	if (md == EVP_sha256()) {
		hash_algo = TA_ALGO_SHA256;
	} else if (md == EVP_sha384()) {
		hash_algo = TA_ALGO_SHA384;
	} else if (md == EVP_sha512()) {
		hash_algo = TA_ALGO_SHA512;
	} else {
		Log_Error("unsupport md\n");
		return -1;
	}

	for (i = 0; i < ARRAY_SIZE(rsa_algos); i++) {
		if ((((uint32_t)rsa_algos[i].opeartion & (uint32_t)op) != 0U) &&
			(rsa_algos[i].hash_algo == hash_algo) && 
			(rsa_algos[i].padding == padding)) {
			*hsm_algo = rsa_algos[i].hsm_algo;
			ret = 1;
			break;
		}
	}

	return ret;
}

static int hsm_rsa_check_md_type(const EVP_MD *md)
{
	if (md == EVP_sha256() ||
		md == EVP_sha384() ||
		md == EVP_sha512()) {
		return 1;
	}
	return 0;
}

static hsm_asym_rsa *hsm_engine_pkey_rsa_get_data(EVP_PKEY_CTX *ctx)
{
	hsm_asym_rsa *hsm_rsa;
	EVP_PKEY *pkey;
	RSA *rsa;

	pkey = EVP_PKEY_CTX_get0_pkey(ctx);
	if (pkey == NULL) {
		Log_Error("null pkey\n");
		return NULL;
	}

	rsa = (RSA *)EVP_PKEY_get0_RSA(pkey);
	if (rsa == NULL) {
		Log_Error("null rsa\n");
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	hsm_rsa = (hsm_asym_rsa *)RSA_get_ex_data(rsa, rsa_ex_index);
	if (hsm_rsa == NULL) {
		Log_Error("null rsa ctx\n");
		return NULL;
	}

	return hsm_rsa;
}

static int hsm_engine_pkey_rsa_init(EVP_PKEY_CTX *ctx)
{
	hsm_asym_rsa *hsm_rsa;

	hsm_rsa = hsm_engine_pkey_rsa_get_data(ctx);
	if (hsm_rsa == NULL) {
		Log_Error("null rsa ctx\n");
		return 0;
	}

	/* default config */
	hsm_rsa->md = EVP_sha256();
	hsm_rsa->pad_mode = RSA_PKCS1_PADDING;
	hsm_rsa->label = NULL;
	hsm_rsa->label_len = 0;
	hsm_rsa->saltlen = -1;

	return 1;
}

static int pkey_rsa_prepare(EVP_PKEY_CTX *ctx, hsm_asym_rsa **hsm_rsa, uint32_t *rsa_algo)
{
	int ret;
	hsm_asym_rsa *tmp_hsm_rsa = NULL;
	int operation;

	assert(hsm_rsa != NULL);	
	assert(rsa_algo != NULL);

	tmp_hsm_rsa = hsm_engine_pkey_rsa_get_data(ctx);
	if (tmp_hsm_rsa == NULL) {
		Log_Error("null rsa ctx\n");
		return 0;
	}

	operation = EVP_PKEY_CTX_get_operation(ctx);

	if (tmp_hsm_rsa->md == NULL || tmp_hsm_rsa->pad_mode == 0) {
		Log_Error("rsa md or pad mode not set %p %d\n", tmp_hsm_rsa->md, tmp_hsm_rsa->pad_mode);
		return 0;
	}

	ret = hsm_rsa_get_algo_type(operation, tmp_hsm_rsa->md, tmp_hsm_rsa->pad_mode, rsa_algo);
	if (ret != 1) {
		Log_Error("get rsa hsm algo fail op %d pad_mode %d\n", operation, tmp_hsm_rsa->pad_mode);
		return 0;
	}

	*hsm_rsa = tmp_hsm_rsa;		
	return 1;
}

static int hsm_engine_pkey_rsa_pkcs1_sign(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
										hb_akcipher_config *akcipher_config,
                                         unsigned char *sig, size_t *siglen,
                                         const unsigned char *tbs,
                                         size_t tbslen)
{
	int ret;

	if ((hsm_rsa->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
		ret = (int)hb_akcipher_init(&hsm_rsa->context, akcipher_config);
		if (ret) {
			Log_Error("init rsa pkcs1 fail with error code 0x%x\n", ret);
			return -1;
		}
		
		hsm_rsa->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;
	}

	ret = (int)hb_akcipher_sign(&hsm_rsa->context, akcipher_param, tbs, tbslen, sig, siglen);
	if (ret) {
		Log_Error("pkcs1 rsa sign fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static int hsm_engine_pkey_rsa_pss_sign(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
										hb_akcipher_config *akcipher_config,
                                         unsigned char *sig, size_t *siglen,
                                         const unsigned char *tbs,
                                         size_t tbslen)
{
	int ret;

	if ((hsm_rsa->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
		ret = (int)hb_akcipher_init(&hsm_rsa->context, akcipher_config);
		if (ret) {
			Log_Error("init rsa pss fail with error code 0x%x\n", ret);
			return -1;
		}
		
		hsm_rsa->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;
	}

	/*-
	 * Negative sLen has special meanings:
	 *		-1		sLen == hLen
	 *		-2		salt length is maximized
	 *		-3		same as above (on signing)
	 *		-N		reserved
	 */
	if (hsm_rsa->saltlen == RSA_PSS_SALTLEN_DIGEST) {
		akcipher_param->param_type.rsa_pss.saltlen = EVP_MD_size(hsm_rsa->md);
	} else if (hsm_rsa->saltlen == RSA_PSS_SALTLEN_MAX_SIGN || hsm_rsa->saltlen == RSA_PSS_SALTLEN_MAX) {
		akcipher_param->param_type.rsa_pss.saltlen = HSM_RSA_PSS_SALTLEN_MAX;
	} else if (hsm_rsa->saltlen < RSA_PSS_SALTLEN_MAX) {
		Log_Error("set saltlen %d fail\n", hsm_rsa->saltlen);
		return -1;
	} else {
		akcipher_param->param_type.rsa_pss.saltlen = hsm_rsa->saltlen;
	}

	ret = (int)hb_akcipher_sign(&hsm_rsa->context, akcipher_param, tbs, tbslen, sig, siglen);
	if (ret) {
		Log_Error("pss rsa sign fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static int hsm_engine_pkey_rsa_sign(EVP_PKEY_CTX *ctx,
                                         unsigned char *sig, size_t *siglen,
                                         const unsigned char *tbs,
                                         size_t tbslen)
{
	hsm_asym_rsa *hsm_rsa;
	uint32_t rsa_algo;
	struct hb_akcipher_params akcipher_param;
	hb_akcipher_config akcipher_config;
    key_serial_t keyid;
	int ret;

	if (ctx == NULL || siglen == NULL || tbslen == 0U) {
		Log_Error("null parameter %p %p %ld\n", ctx, siglen, tbslen);
		return -1;
	}

	if (pkey_rsa_prepare(ctx, &hsm_rsa, &rsa_algo) != 1) {
		Log_Error("pkey rsa check fail\n");
		return 0;
	}

	if (tbslen != (size_t)EVP_MD_size(hsm_rsa->md)) {
		Log_Error("rsa sign data len %ld is not equal with md size %d\n", tbslen, EVP_MD_size(hsm_rsa->md));
		return 0;
	}

	memset(&akcipher_param, 0, sizeof(struct hb_akcipher_params));
	memset(&akcipher_config, 0, sizeof(hb_akcipher_config));

	keyid = hsm_rsa->keyid;
	akcipher_config.key = (uint8_t *)&keyid;
	akcipher_config.keylen = (uint32_t)sizeof(keyid);
	akcipher_config.mode = EN_MODE_SIGN;
	akcipher_config.algo = rsa_algo;
	akcipher_param.algo = rsa_algo;

	switch (hsm_rsa->pad_mode) {
		case RSA_NO_PADDING:
			Log_Error("hsm engine rsa do not support no padding\n");
			ret = -1;
		break;
		case RSA_PKCS1_PADDING:
			return hsm_engine_pkey_rsa_pkcs1_sign(hsm_rsa, &akcipher_param, &akcipher_config, sig, siglen, tbs, tbslen);
		case RSA_PKCS1_PSS_PADDING:
			return hsm_engine_pkey_rsa_pss_sign(hsm_rsa, &akcipher_param, &akcipher_config, sig, siglen, tbs, tbslen);
		default:
			Log_Error("unsupport padding mode 0x%x\n", hsm_rsa->pad_mode);
			ret = -1;
			break;
	}

	return ret;
}

static int hsm_engine_pkey_rsa_pkcs1_verify(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
										hb_akcipher_config *akcipher_config,
                                          const unsigned char *sig, size_t siglen,
                                         const unsigned char *tbs, size_t tbslen)
{
	int ret;

	if ((hsm_rsa->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
		ret = (int)hb_akcipher_init(&hsm_rsa->context, akcipher_config);
		if (ret) {
			Log_Error("init rsa pkcs1 fail with error code 0x%x\n", ret);
			return -1;
		}
		
		hsm_rsa->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;
	}

	ret = (int)hb_akcipher_verify(&hsm_rsa->context, akcipher_param, tbs, tbslen, sig, siglen);
	if (ret) {
		Log_Error("pkcs1 rsa verify fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static int hsm_engine_pkey_rsa_pss_verify(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
										hb_akcipher_config *akcipher_config,
                                         const unsigned char *sig, size_t siglen,
                                         const unsigned char *tbs, size_t tbslen)
{
	int ret;

	if ((hsm_rsa->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
		ret = (int)hb_akcipher_init(&hsm_rsa->context, akcipher_config);
		if (ret) {
			Log_Error("init rsa pss fail with error code 0x%x\n", ret);
			return -1;
		}

		hsm_rsa->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;
	}
	
	/*-
	 * Negative sLen has special meanings:
	 *		-1		sLen == hLen
	 *		-2		salt length is autorecovered from signature
	 *		-3		salt length is maximized
	 *		-N		reserved
	 */
	if (hsm_rsa->saltlen == RSA_PSS_SALTLEN_DIGEST) {
		akcipher_param->param_type.rsa_pss.saltlen = EVP_MD_size(hsm_rsa->md);				
	} else if (hsm_rsa->saltlen == RSA_PSS_SALTLEN_AUTO || hsm_rsa->saltlen == RSA_PSS_SALTLEN_MAX) {
		akcipher_param->param_type.rsa_pss.saltlen = HSM_RSA_PSS_SALTLEN_MAX;
	} else if (hsm_rsa->saltlen < RSA_PSS_SALTLEN_MAX) {
		Log_Error("set saltlen %d fail\n", hsm_rsa->saltlen);
		return -1;
	} else {
		akcipher_param->param_type.rsa_pss.saltlen = hsm_rsa->saltlen;
	}
	ret = (int)hb_akcipher_verify(&hsm_rsa->context, akcipher_param, tbs, tbslen, sig, siglen);
	if (ret) {
		Log_Error("pss rsa verify fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static int hsm_engine_pkey_rsa_verify(EVP_PKEY_CTX *ctx,
                                             const unsigned char *sig,
                                             size_t siglen,
                                             const unsigned char *tbs,
                                             size_t tbslen)
{
	hsm_asym_rsa *hsm_rsa;
	uint32_t rsa_algo;
	struct hb_akcipher_params akcipher_param;
	hb_akcipher_config akcipher_config;
	key_serial_t keyid;
	int ret;

	if (ctx == NULL || sig == NULL || tbs == NULL) {
		Log_Error("null parameter %p %p %ld %p %ld\n", ctx, sig, siglen, tbs, tbslen);
		return -1;
	}

	if (pkey_rsa_prepare(ctx, &hsm_rsa, &rsa_algo) != 1) {
		Log_Error("pkey rsa check fail\n");
		return 0;
	}

	if (tbslen != (size_t)EVP_MD_size(hsm_rsa->md)) {
		Log_Error("rsa sign data len %ld is not equal with md size %d\n", tbslen, EVP_MD_size(hsm_rsa->md));
		return 0;
	}

	memset(&akcipher_param, 0, sizeof(struct hb_akcipher_params));
	memset(&akcipher_config, 0, sizeof(hb_akcipher_config));

	keyid = hsm_rsa->keyid;
	akcipher_config.key = (uint8_t *)&keyid;
	akcipher_config.keylen = (uint32_t)sizeof(keyid);
	akcipher_config.mode = EN_MODE_VERIFY;
	akcipher_config.algo = rsa_algo;
	akcipher_param.algo = rsa_algo;

	switch (hsm_rsa->pad_mode) {
		case RSA_NO_PADDING:
			Log_Error("hsm engine rsa do not support no padding\n");
			ret = -1;
		break;
		case RSA_PKCS1_PADDING:
			return hsm_engine_pkey_rsa_pkcs1_verify(hsm_rsa, &akcipher_param, &akcipher_config, sig, siglen, tbs, tbslen);
		case RSA_PKCS1_PSS_PADDING:
			return hsm_engine_pkey_rsa_pss_verify(hsm_rsa, &akcipher_param, &akcipher_config, sig, siglen, tbs, tbslen);
		default:
			Log_Error("unsupport padding mode 0x%x\n", hsm_rsa->pad_mode);
			ret = -1;
			break;
	}

	return ret;
}

static int hsm_engine_pkey_rsa_pkcs1_encrypt(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
												hb_akcipher_config *akcipher_config,
                                                 unsigned char *out,
                                                 size_t *outlen,
                                                 const unsigned char *in,
                                                 size_t inlen)
{
	int ret;

	if ((hsm_rsa->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
		ret = (int)hb_akcipher_init(&hsm_rsa->context, akcipher_config);
		if (ret) {
			Log_Error("init pkcs1 rsa fail with error code 0x%x\n", ret);
			return -1;
		}
		
		hsm_rsa->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;
	}

	ret = (int)hb_akcipher_encrypt(&hsm_rsa->context, akcipher_param, in, inlen, out, outlen);
	if (ret) {
		Log_Error("pkcs1 rsa encrypt fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static int hsm_engine_pkey_rsa_oaep_encrypt(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
												hb_akcipher_config *akcipher_config,
                                                 unsigned char *out,
                                                 size_t *outlen,
                                                 const unsigned char *in,
                                                 size_t inlen)
{
	int ret;

	if ((hsm_rsa->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
		ret = (int)hb_akcipher_init(&hsm_rsa->context, akcipher_config);
		if (ret) {
			Log_Error("init oaep rsa fail with error code 0x%x\n", ret);
			return -1;
		}
		
		hsm_rsa->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;
	}

	akcipher_param->param_type.rsa_oaep.label = hsm_rsa->label;			
	akcipher_param->param_type.rsa_oaep.label_len = hsm_rsa->label_len;
	ret = (int)hb_akcipher_encrypt(&hsm_rsa->context, akcipher_param, in, inlen, out, outlen);
	if (ret) {
		Log_Error("oaep rsa encrypt fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static int hsm_engine_pkey_rsa_encrypt(EVP_PKEY_CTX *ctx,
                                                 unsigned char *out,
                                                 size_t *outlen,
                                                 const unsigned char *in,
                                                 size_t inlen)
{
	hsm_asym_rsa *hsm_rsa;
	uint32_t rsa_algo;
	struct hb_akcipher_params akcipher_param;
	hb_akcipher_config akcipher_config;
    key_serial_t keyid;
	int ret;

	if (ctx == NULL || outlen == NULL || in == NULL || inlen == 0U) {
		Log_Error("null parameter %p %p %p %ld\n", ctx, outlen, in, inlen);
		return -1;
	}

	if (pkey_rsa_prepare(ctx, &hsm_rsa, &rsa_algo) != 1) {
		Log_Error("pkey rsa check fail\n");
		return 0;
	}

	memset(&akcipher_param, 0, sizeof(struct hb_akcipher_params));
	memset(&akcipher_config, 0, sizeof(hb_akcipher_config));

	keyid = hsm_rsa->keyid;
	akcipher_config.key = (uint8_t *)&keyid;
	akcipher_config.keylen = (uint32_t)sizeof(keyid);
	akcipher_config.mode = EN_MODE_ENCRYPT;
	akcipher_config.algo = rsa_algo;
	akcipher_param.algo = rsa_algo;

	switch (hsm_rsa->pad_mode) {
		case RSA_NO_PADDING:
			Log_Error("hsm engine rsa do not support no padding\n");
			ret = -1;
		break;
		case RSA_PKCS1_PADDING:
			return hsm_engine_pkey_rsa_pkcs1_encrypt(hsm_rsa, &akcipher_param, &akcipher_config, out, outlen, in, inlen);
		case RSA_PKCS1_OAEP_PADDING:
			return hsm_engine_pkey_rsa_oaep_encrypt(hsm_rsa, &akcipher_param, &akcipher_config, out, outlen, in, inlen);
		default:
			Log_Error("unsupport padding mode 0x%x\n", hsm_rsa->pad_mode);
			ret = -1;
			break;
	}

	return ret;
}

static int hsm_engine_pkey_rsa_pkcs1_decrypt(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
												hb_akcipher_config *akcipher_config,
                                                 unsigned char *out,
                                                 size_t *outlen,
                                                 const unsigned char *in,
                                                 size_t inlen)
{
	int ret;

	if ((hsm_rsa->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
		ret = (int)hb_akcipher_init(&hsm_rsa->context, akcipher_config);
		if (ret) {
			Log_Error("init pkcs1 rsa fail with error code 0x%x\n", ret);
			return -1;
		}
		
		hsm_rsa->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;
	}

	ret = (int)hb_akcipher_decrypt(&hsm_rsa->context, akcipher_param, in, inlen, out, outlen);
	if (ret) {
		Log_Error("pkcs1 rsa decrypt fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static int hsm_engine_pkey_rsa_oaep_decrypt(hsm_asym_rsa *hsm_rsa, struct hb_akcipher_params *akcipher_param,
												hb_akcipher_config *akcipher_config,
                                                 unsigned char *out,
                                                 size_t *outlen,
                                                 const unsigned char *in,
                                                 size_t inlen)
{
	int ret;

	if ((hsm_rsa->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U) {
		ret = (int)hb_akcipher_init(&hsm_rsa->context, akcipher_config);
		if (ret) {
			Log_Error("init oaep rsa fail with error code 0x%x\n", ret);
			return -1;
		}
		
		hsm_rsa->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;
	}

	akcipher_param->param_type.rsa_oaep.label = hsm_rsa->label;			
	akcipher_param->param_type.rsa_oaep.label_len = hsm_rsa->label_len;
	ret = (int)hb_akcipher_decrypt(&hsm_rsa->context, akcipher_param, in, inlen, out, outlen);
	if (ret) {
		Log_Error("oaep rsa encrypt fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static int hsm_engine_pkey_rsa_decrypt(EVP_PKEY_CTX *ctx,
                                               unsigned char *out,
                                               size_t *outlen,
                                               const unsigned char *in,
                                               size_t inlen)
{
	hsm_asym_rsa *hsm_rsa;
	uint32_t rsa_algo;
	struct hb_akcipher_params akcipher_param;
	hb_akcipher_config akcipher_config;
    key_serial_t keyid;
	int ret;

	if (ctx == NULL || outlen == NULL || in == NULL || inlen == 0U) {
		Log_Error("null parameter %p %p %p %ld\n", ctx, outlen, in, inlen);
		return -1;
	}

	if (pkey_rsa_prepare(ctx, &hsm_rsa, &rsa_algo) != 1) {
		Log_Error("pkey rsa check fail\n");
		return 0;
	}

	memset(&akcipher_param, 0, sizeof(struct hb_akcipher_params));
	memset(&akcipher_config, 0, sizeof(hb_akcipher_config));

	keyid = hsm_rsa->keyid;
	akcipher_config.key = (uint8_t *)&keyid;
	akcipher_config.keylen = (uint32_t)sizeof(keyid);
	akcipher_config.mode = EN_MODE_DECRYPT;
	akcipher_config.algo = rsa_algo;
	akcipher_param.algo = rsa_algo;

	switch (hsm_rsa->pad_mode) {
		case RSA_NO_PADDING:
			Log_Error("hsm engine rsa do not support no padding\n");
			ret = -1;
		break;
		case RSA_PKCS1_PADDING:
			return hsm_engine_pkey_rsa_pkcs1_decrypt(hsm_rsa, &akcipher_param, &akcipher_config, out, outlen, in, inlen);
		case RSA_PKCS1_OAEP_PADDING:
			return hsm_engine_pkey_rsa_oaep_decrypt(hsm_rsa, &akcipher_param, &akcipher_config, out, outlen, in, inlen);
		default:
			Log_Error("unsupport padding mode 0x%x\n", hsm_rsa->pad_mode);
			ret = -1;
			break;
	}

	return ret;
}

static int hsm_engine_pkey_rsa_ctrl_set_padding(EVP_PKEY_CTX *ctx, hsm_asym_rsa *hsm_rsa, int num)
{
	int ret;

	if (num != RSA_PKCS1_PADDING &&
		num != RSA_PKCS1_OAEP_PADDING &&
		num != RSA_PKCS1_PSS_PADDING) {
		Log_Error("hsm engine do not support rsa pad %d\n", num);
		ret = -2;
	} else if (num == RSA_PKCS1_OAEP_PADDING &&
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		(((uint32_t)EVP_PKEY_CTX_get_operation(ctx) & (uint32_t)EVP_PKEY_OP_TYPE_CRYPT) == 0U)) {
		Log_Error("oaep padding only support crypt opeartion %d\n", EVP_PKEY_CTX_get_operation(ctx));
		ret = -2;
	} else if (num == RSA_PKCS1_PSS_PADDING &&
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		(((uint32_t)EVP_PKEY_CTX_get_operation(ctx) & (uint32_t)(EVP_PKEY_OP_SIGN | EVP_PKEY_OP_VERIFY)) == 0U)) {
		Log_Error("pss paading only support sign opeartion %d\n", EVP_PKEY_CTX_get_operation(ctx));
		ret = -2;
	} else {
		hsm_rsa->pad_mode = num;
		/* hsm default md:sha256 */
		hsm_rsa->md = EVP_sha256();
		ret = 1;
	}

	return ret;
}

static int hsm_engine_pkey_rsa_ctrl_get_padding(hsm_asym_rsa *hsm_rsa, void *ptr)
{
	if (ptr == NULL) {
		Log_Error("get padding fail ptr %p\n", ptr);
		return -2;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	*(int *)ptr = hsm_rsa->pad_mode;

	return 1;
}

static int hsm_engine_pkey_rsa_ctrl_set_saltlen(hsm_asym_rsa *hsm_rsa, int num)
{
	if (hsm_rsa->pad_mode != RSA_PKCS1_PSS_PADDING) {
		Log_Error("only pss rsa support saltlen\n");
		return -2;
	}
	if (num < RSA_PSS_SALTLEN_MAX) {			
		Log_Error("saltlen %d error\n", num);
		return -2;
	}

	hsm_rsa->saltlen = num;

	return 1;
}

static int hsm_engine_pkey_rsa_ctrl_get_saltlen(hsm_asym_rsa *hsm_rsa, void *ptr)
{
	if (ptr == NULL) {
		Log_Error("get saltlen fail ptr %p\n", ptr);
		return -2;
	}

	if (hsm_rsa->pad_mode != RSA_PKCS1_PSS_PADDING) {
		Log_Error("only pss rsa support saltlen\n");
		return -2;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	*(int *)ptr = hsm_rsa->saltlen;

	return 1;
}

static int hsm_engine_pkey_rsa_ctrl_set_oaepmd(hsm_asym_rsa *hsm_rsa, void *ptr)
{
	if (hsm_rsa->pad_mode != RSA_PKCS1_OAEP_PADDING) {
		Log_Error("only oaep rsa support oaep md\n");
		return -2;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if (hsm_rsa_check_md_type((const EVP_MD *)ptr) == 0) {
		return -2;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	hsm_rsa->md = (const EVP_MD *)ptr;
	hsm_rsa->md_set = 1;

	return 1;
}

static int hsm_engine_pkey_rsa_ctrl_get_oaepmd(hsm_asym_rsa *hsm_rsa, void *ptr)
{
	if (ptr == NULL) {
		Log_Error("get oaep md fail ptr %p\n", ptr);
		return -2;
	}

	if (hsm_rsa->pad_mode != RSA_PKCS1_OAEP_PADDING) {
		Log_Error("only oaep rsa support oaep md\n");
		return -2;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	*(const EVP_MD **)ptr = hsm_rsa->md;

	return 1;
}

static int hsm_engine_pkey_rsa_ctrl_set_md(hsm_asym_rsa *hsm_rsa, void *ptr)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if (hsm_rsa_check_md_type((EVP_MD *)ptr) == 0) {
		return -2;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	hsm_rsa->md = (const EVP_MD *)ptr;
	hsm_rsa->md_set = 1;

	return 1;
}

static int hsm_engine_pkey_rsa_ctrl_get_md(hsm_asym_rsa *hsm_rsa, void *ptr)
{
	if (ptr == NULL) {
		Log_Error("get md fail ptr %p\n", ptr);
		return -2;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	*(const EVP_MD **)ptr = hsm_rsa->md;

	return 1;
}

static int hsm_engine_pkey_rsa_ctrl_set_mgf1md(hsm_asym_rsa *hsm_rsa, void *ptr)
{
	if (hsm_rsa->pad_mode != RSA_PKCS1_PSS_PADDING
		&& hsm_rsa->pad_mode != RSA_PKCS1_OAEP_PADDING) {
		Log_Error("only oaep or pss rsa support mgf1 md\n");
		return -2;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if (hsm_rsa_check_md_type((EVP_MD *)ptr) == 0) {
		return -2;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if ((hsm_rsa->md_set != 0) && hsm_rsa->md != (EVP_MD *)ptr) {
		Log_Error("hsm engine only support mgf1 md is the same with rsa md\n");
		return -2;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	hsm_rsa->mgf1md = (const EVP_MD *)ptr;
	hsm_rsa->mgf1md_set = 1;

	return 1;
}

static int hsm_engine_pkey_rsa_ctrl_get_mgf1md(hsm_asym_rsa *hsm_rsa, void *ptr)
{
	if (ptr == NULL) {
		Log_Error("get padding mgf1 md ptr %p\n", ptr);
		return -2;
	}

	if (hsm_rsa->pad_mode != RSA_PKCS1_PSS_PADDING
		&& hsm_rsa->pad_mode != RSA_PKCS1_OAEP_PADDING) {
		Log_Error("only oaep or pss rsa support mgf1 md\n");
		return -2;
	}

	if (hsm_rsa->mgf1md_set) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(const EVP_MD **)ptr = hsm_rsa->mgf1md;
	} else {
		ptr = NULL;
	}

	return 1;
}

static int hsm_engine_pkey_rsa_ctrl_set_oaeplabel(hsm_asym_rsa *hsm_rsa, int num, void *ptr)
{
	if (hsm_rsa->pad_mode != RSA_PKCS1_OAEP_PADDING) {
		Log_Error("only oaep rsa support label\n");
		return -2;
	}

	OPENSSL_free(hsm_rsa->label);

	if ((ptr != NULL) && (num > 0)) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		hsm_rsa->label = (uint8_t *)ptr;
		hsm_rsa->label_len = (uint32_t)num;
	} else {
		/* set null-label */
		hsm_rsa->label = NULL;
		hsm_rsa->label_len = 0;
	}

	return 1;
}

static int hsm_engine_pkey_rsa_ctrl_get_oaeplabel(hsm_asym_rsa *hsm_rsa, void *ptr)
{
	int ret;

	if (hsm_rsa->pad_mode != RSA_PKCS1_OAEP_PADDING) {
		Log_Error("only oaep rsa support label\n");
		return -2;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	*(unsigned char **)ptr = hsm_rsa->label;
	ret = (int)hsm_rsa->label_len;

	return ret;
}

static int hsm_engine_pkey_rsa_ctrl_get(hsm_asym_rsa *hsm_rsa, int type, void *ptr)
{
	int ret;

    switch (type) {
    case EVP_PKEY_CTRL_GET_RSA_PADDING:
		return hsm_engine_pkey_rsa_ctrl_get_padding(hsm_rsa, ptr);

    case EVP_PKEY_CTRL_GET_RSA_PSS_SALTLEN:
		return hsm_engine_pkey_rsa_ctrl_get_saltlen(hsm_rsa, ptr);

    case EVP_PKEY_CTRL_GET_RSA_OAEP_MD:
		return hsm_engine_pkey_rsa_ctrl_get_oaepmd(hsm_rsa, ptr);

    case EVP_PKEY_CTRL_GET_MD:
		return hsm_engine_pkey_rsa_ctrl_get_md(hsm_rsa, ptr);

    case EVP_PKEY_CTRL_GET_RSA_MGF1_MD:
		return hsm_engine_pkey_rsa_ctrl_get_mgf1md(hsm_rsa, ptr);

    case EVP_PKEY_CTRL_GET_RSA_OAEP_LABEL:
		return hsm_engine_pkey_rsa_ctrl_get_oaeplabel(hsm_rsa, ptr);

    default:
		Log_Error("hsm rsa unsupport type %d\n", type);
		ret = -2;
		break;
    }

	return ret;
}

static int hsm_engine_pkey_rsa_ctrl_set(EVP_PKEY_CTX *ctx, hsm_asym_rsa *hsm_rsa, int type, int num, void *ptr)
{
	int ret;

    switch (type) {
    case EVP_PKEY_CTRL_RSA_PADDING:
		return hsm_engine_pkey_rsa_ctrl_set_padding(ctx, hsm_rsa, num);

    case EVP_PKEY_CTRL_RSA_PSS_SALTLEN:
		return hsm_engine_pkey_rsa_ctrl_set_saltlen(hsm_rsa, num);

    case EVP_PKEY_CTRL_RSA_OAEP_MD:
		return hsm_engine_pkey_rsa_ctrl_set_oaepmd(hsm_rsa, ptr);

    case EVP_PKEY_CTRL_MD:
		return hsm_engine_pkey_rsa_ctrl_set_md(hsm_rsa, ptr);

    case EVP_PKEY_CTRL_RSA_MGF1_MD:
		return hsm_engine_pkey_rsa_ctrl_set_mgf1md(hsm_rsa, ptr);

    case EVP_PKEY_CTRL_RSA_OAEP_LABEL:
		return hsm_engine_pkey_rsa_ctrl_set_oaeplabel(hsm_rsa, num, ptr);

    default:
		Log_Error("hsm rsa unsupport type %d\n", type);
		ret = -2;
		break;
    }

	return ret;
}

static int hsm_engine_pkey_rsa_ctrl(EVP_PKEY_CTX *ctx, int type, int num, void *ptr)
{
	hsm_asym_rsa *hsm_rsa;
	int ret;

	hsm_rsa = hsm_engine_pkey_rsa_get_data(ctx);
	if (hsm_rsa == NULL) {
		Log_Error("null rsa ctx\n");
		return 0;
	}

    switch (type) {

    case EVP_PKEY_CTRL_GET_RSA_PADDING:
    case EVP_PKEY_CTRL_GET_RSA_PSS_SALTLEN:
    case EVP_PKEY_CTRL_GET_RSA_OAEP_MD:
    case EVP_PKEY_CTRL_GET_MD:
    case EVP_PKEY_CTRL_GET_RSA_MGF1_MD:
    case EVP_PKEY_CTRL_GET_RSA_OAEP_LABEL:
		return hsm_engine_pkey_rsa_ctrl_get(hsm_rsa, type, ptr);

    case EVP_PKEY_CTRL_RSA_PADDING:
    case EVP_PKEY_CTRL_RSA_PSS_SALTLEN:
    case EVP_PKEY_CTRL_RSA_OAEP_MD:
    case EVP_PKEY_CTRL_MD:
    case EVP_PKEY_CTRL_RSA_MGF1_MD:
    case EVP_PKEY_CTRL_RSA_OAEP_LABEL:
		return hsm_engine_pkey_rsa_ctrl_set(ctx, hsm_rsa, type, num, ptr);

	case EVP_PKEY_CTRL_DIGESTINIT:
	case EVP_PKEY_CTRL_PKCS7_SIGN:
	case EVP_PKEY_CTRL_CMS_SIGN:
		/* do nothing */
		ret = 1;
		break;

	case EVP_PKEY_CTRL_PKCS7_ENCRYPT:
	case EVP_PKEY_CTRL_PKCS7_DECRYPT:
	case EVP_PKEY_CTRL_CMS_DECRYPT:
	case EVP_PKEY_CTRL_CMS_ENCRYPT:
		if (hsm_rsa->pad_mode == RSA_PKCS1_PSS_PADDING) {
			Log_Error("pkcs7 or cms do not support rsa pss\n");
			ret = -2;
			break;
		}
		ret = 1;
		break;

    default:
		Log_Error("hsm rsa unsupport type %d\n", type);
		ret = -2;
		break;
    }

	return ret;
}

static int hsm_engine_pkey_rsa_ctrl_str_padding(EVP_PKEY_CTX *ctx, const char *value)
{
	int pm;

	if (strcmp(value, "pkcs1") == 0) {
		pm = RSA_PKCS1_PADDING;
	} else if (strcmp(value, "oaep") == 0) {
		pm = RSA_PKCS1_OAEP_PADDING;
	} else if (strcmp(value, "pss") == 0) {
		pm = RSA_PKCS1_PSS_PADDING;
	} else {
		Log_Error("unsupport padding mode %s\n", value);
		return -2;
	}

	return EVP_PKEY_CTX_set_rsa_padding(ctx, pm);
}

static int rsa_get_saltlen(EVP_PKEY_CTX *ctx, const char *value)
{
	int saltlen;

	errno = 0;
	saltlen = (int)strtol(value, NULL, 10);
	if (errno != 0) {
		Log_Error("get saltlen fail %s\n", value);
		return -4;
	}

	return saltlen;
}

static int hsm_engine_pkey_rsa_ctrl_str_saltlen(EVP_PKEY_CTX *ctx, const char *value)
{
	int saltlen;

	if (strcmp(value, "digest") == 0) {
		saltlen = RSA_PSS_SALTLEN_DIGEST;
	} else if (strcmp(value, "max") == 0) {
		saltlen = RSA_PSS_SALTLEN_MAX;
	} else if (strcmp(value, "auto") == 0) {
		saltlen = RSA_PSS_SALTLEN_AUTO;
	} else {
		saltlen = rsa_get_saltlen(ctx, value);
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	return EVP_PKEY_CTX_set_rsa_pss_saltlen(ctx, saltlen);
}

static int hsm_engine_pkey_rsa_ctrl_str_mgf1md(EVP_PKEY_CTX *ctx, const char *value)
{
	int type;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	type = EVP_PKEY_OP_TYPE_SIG | EVP_PKEY_OP_TYPE_CRYPT;

	return EVP_PKEY_CTX_md(ctx, type, EVP_PKEY_CTRL_RSA_MGF1_MD, value);
}

static int hsm_engine_pkey_rsa_ctrl_str_label(EVP_PKEY_CTX *ctx, const char *value)
{
	int ret;
	unsigned char *lab = NULL;
	long lablen = 0;

	lab = OPENSSL_hexstr2buf(value, &lablen);
	if (lab == NULL) {
		return 0;
	}
	
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = EVP_PKEY_CTX_set0_rsa_oaep_label(ctx, lab, (int)lablen);
	if (ret <= 0) {
		OPENSSL_free(lab);
	}

	return ret;
}

static int hsm_engine_pkey_rsa_ctrl_str(EVP_PKEY_CTX *ctx, const char *type, const char *value)
{
    if (value == NULL) {
		Log_Error("null rsa ctl str value\n");
        return 0;
    }

    if (strcmp(type, "rsa_padding_mode") == 0) {
        return hsm_engine_pkey_rsa_ctrl_str_padding(ctx, value);
    }

    if (strcmp(type, "rsa_pss_saltlen") == 0) {
        return hsm_engine_pkey_rsa_ctrl_str_saltlen(ctx, value);
    }

    if (strcmp(type, "rsa_mgf1_md") == 0){
        return hsm_engine_pkey_rsa_ctrl_str_mgf1md(ctx, value);
    }

    if (strcmp(type, "rsa_oaep_md") == 0)
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        return EVP_PKEY_CTX_md(ctx, EVP_PKEY_OP_TYPE_CRYPT, EVP_PKEY_CTRL_RSA_OAEP_MD, value);

    if (strcmp(type, "rsa_oaep_label") == 0) {
        return hsm_engine_pkey_rsa_ctrl_str_label(ctx, value);
    }

	Log_Error("unsupport ctl str %s\n", type);
    return -2;
}

static int hsm_engine_pkey_rsa_copy(EVP_PKEY_CTX *dst, const EVP_PKEY_CTX *src)
{
	EVP_PKEY_free(dst->pkey);
	dst->pkey = NULL;
	return 1;
}

static int hsm_engine_rsa_finish(RSA *rsa)
{
	hsm_asym_rsa *hsm_rsa;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	hsm_rsa = (hsm_asym_rsa *)RSA_get_ex_data(rsa, rsa_ex_index);
	if (hsm_rsa == NULL) {
		Log_Error("null rsa ctx\n");
		return 0;
	}

	if (hsm_rsa->flag == HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
		hb_akcipher_destroy(&hsm_rsa->context);
		hsm_rsa->flag = 0;
	}

	if (hsm_rsa->label != NULL) {
		OPENSSL_free(hsm_rsa->label);
	}

	hsm_rsa->keyid = -1;
    OPENSSL_free(hsm_rsa);
    RSA_set_ex_data(rsa, rsa_ex_index, NULL);
    return 1;
}

static void hsm_engine_pkey_rsa_cleanup(EVP_PKEY_CTX *ctx)
{
	EVP_PKEY *pkey;
	RSA *rsa;

	pkey = EVP_PKEY_CTX_get0_pkey(ctx);
	if (pkey == NULL) {
		return;
	}
	rsa = (RSA *)EVP_PKEY_get0_RSA(pkey);
	if (rsa == NULL) {
		Log_Error("null rsa\n");
		return;
	}

	(void)hsm_engine_rsa_finish(rsa);
	return;
}

int hsm_pkey_create_rsa(void)
{
	EVP_PKEY_METHOD *pkey_method = NULL;
	int nid = EVP_PKEY_RSA;

    pkey_method = EVP_PKEY_meth_new(nid, EVP_PKEY_FLAG_AUTOARGLEN);
    if (pkey_method == NULL) {
		Log_Error("new %s pkey meth fail\n", OBJ_nid2sn(nid));
		return 0;
	}

	EVP_PKEY_meth_set_init(pkey_method, hsm_engine_pkey_rsa_init);
	EVP_PKEY_meth_set_copy(pkey_method, hsm_engine_pkey_rsa_copy);
	EVP_PKEY_meth_set_cleanup(pkey_method, hsm_engine_pkey_rsa_cleanup);
	EVP_PKEY_meth_set_keygen(pkey_method, NULL, NULL);
	EVP_PKEY_meth_set_sign(pkey_method, NULL, hsm_engine_pkey_rsa_sign);
	EVP_PKEY_meth_set_verify(pkey_method, NULL, hsm_engine_pkey_rsa_verify);
	EVP_PKEY_meth_set_encrypt(pkey_method, NULL, hsm_engine_pkey_rsa_encrypt);
	EVP_PKEY_meth_set_decrypt(pkey_method, NULL, hsm_engine_pkey_rsa_decrypt);
	EVP_PKEY_meth_set_ctrl(pkey_method, hsm_engine_pkey_rsa_ctrl, hsm_engine_pkey_rsa_ctrl_str);

	pkey_meth.rsa = pkey_method;

    return 1;
}

