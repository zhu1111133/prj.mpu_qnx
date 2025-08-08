/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_engine_internal.h"

#define ALG_AES_IV_LEN 16

static evp_cipher_handles hsm_cipher_handle[CIPHER_MAX] = {
									{NID_aes_128_cbc, 	HSM_KEYID_SIZE, NULL},			/* AES_CBC_128 */
									{NID_aes_192_cbc, 	HSM_KEYID_SIZE, NULL},			/* AES_CBC_192 */
									{NID_aes_256_cbc, 	HSM_KEYID_SIZE, NULL},			/* AES_CBC_256 */
									{NID_aes_128_ecb, 	HSM_KEYID_SIZE, NULL},			/* AES_ECB_128 */
									{NID_aes_192_ecb, 	HSM_KEYID_SIZE, NULL},			/* AES_ECB_192 */
									{NID_aes_256_ecb, 	HSM_KEYID_SIZE, NULL},			/* AES_ECB_256 */
									{NID_aes_128_ctr, 	HSM_KEYID_SIZE, NULL},			/* AES_CTR_128 */
									{NID_aes_192_ctr, 	HSM_KEYID_SIZE, NULL},			/* AES_CTR_192 */
									{NID_aes_256_ctr, 	HSM_KEYID_SIZE, NULL},			/* AES_CTR_256 */
									{NID_aes_128_cfb128,	HSM_KEYID_SIZE, NULL},		/* AES_CFB_128 */
									{NID_aes_192_cfb128,	HSM_KEYID_SIZE, NULL},		/* AES_CFB_192 */
									{NID_aes_256_cfb128, 	HSM_KEYID_SIZE, NULL},		/* AES_CFB_256 */
									{NID_aes_128_ofb128,	HSM_KEYID_SIZE, NULL},		/* AES_OFB_128 */
									{NID_aes_192_ofb128,	HSM_KEYID_SIZE, NULL},		/* AES_OFB_192 */
									{NID_aes_256_ofb128,	HSM_KEYID_SIZE, NULL},		/* AES_OFB_256 */
									{NID_aes_128_xts,		HSM_KEYID_SIZE * 2, NULL},	/* AES_XTS_128 */
									{NID_aes_256_xts,		HSM_KEYID_SIZE * 2, NULL},	/* AES_XTS_256 */
									{NID_sm4_cbc,		HSM_KEYID_SIZE, NULL},			/* SM4_CBC_128 */
									{NID_sm4_ecb,		HSM_KEYID_SIZE, NULL},			/* SM4_ECB_128 */
									{NID_sm4_ctr,		HSM_KEYID_SIZE, NULL},			/* SM4_CTR_128 */
									{NID_sm4_cfb128,	HSM_KEYID_SIZE, NULL},			/* SM4_CFB_128 */
									{NID_sm4_ofb128,	HSM_KEYID_SIZE, NULL},			/* SM4_OFB_128 */
									{NID_sm4_xts,		HSM_KEYID_SIZE * 2, NULL},		/* SM4_XTS_128 */
									};

static int hsm_engine_cipher_init_prepare(hb_skcipher_config *init_config, int ciphertype, uint32_t *keylen)
{

	switch (ciphertype) {
	case NID_aes_128_cbc:
	case NID_aes_192_cbc:
	case NID_aes_256_cbc:
		init_config->algo = TA_ALGO_AES_CBC;
		break;
	case NID_aes_128_ecb:
	case NID_aes_192_ecb:
	case NID_aes_256_ecb:
		init_config->algo = TA_ALGO_AES_ECB;
		break;
	case NID_aes_128_ctr:
	case NID_aes_192_ctr:
	case NID_aes_256_ctr:
		init_config->algo = TA_ALGO_AES_CTR;
		break;
	case NID_aes_128_cfb128:
	case NID_aes_192_cfb128:
	case NID_aes_256_cfb128:
		init_config->algo = TA_ALGO_AES_CFB;
		break;
	case NID_aes_128_ofb128:
	case NID_aes_192_ofb128:
	case NID_aes_256_ofb128:
		init_config->algo = TA_ALGO_AES_OFB;
		break;
	case NID_aes_128_xts:
	case NID_aes_256_xts:
		init_config->algo = TA_ALGO_AES_XTS;
		*keylen = 2 * HSM_KEYID_SIZE;
		break;
	case NID_sm4_cbc:
		init_config->algo = TA_ALGO_SM4_CBC;
		break;
	case NID_sm4_ecb:
		init_config->algo = TA_ALGO_SM4_ECB;
		break;
	case NID_sm4_ctr:
		init_config->algo = TA_ALGO_SM4_CTR;
		break;
	case NID_sm4_cfb128:
		init_config->algo = TA_ALGO_SM4_CFB;
		break;
	case NID_sm4_ofb128:
		init_config->algo = TA_ALGO_SM4_OFB;
		break;
	case NID_sm4_xts:
		init_config->algo = TA_ALGO_SM4_XTS;
		*keylen = 2 * HSM_KEYID_SIZE;
		break;
	default:
		Log_Error("unsupported cipher type %d\n", ciphertype);
		return 0;
	}

	return 1;
}

static int hsm_engine_cipher_init(EVP_CIPHER_CTX *ctx, const unsigned char *key,
							const unsigned char *iv, int enc)
{
	int ciphertype;
	hb_hsm_ctx *actx;
	int	ret;
	hb_skcipher_config init_config;
	uint32_t keylen = HSM_KEYID_SIZE;

	if (ctx == NULL || key == NULL) {
		Log_Error("null parameter %p, %p\n", ctx, key);
		return 0;
	}

	if (EVP_CIPHER_CTX_cipher(ctx) == NULL) {
		Log_Error("cipher object null\n");
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	actx = (hb_hsm_ctx *)EVP_CIPHER_CTX_get_cipher_data(ctx);
	if (actx == NULL) {
		Log_Error("cipher data NULL\n");
		return 0;
	}

	memset(&init_config, 0, sizeof(hb_skcipher_config));

	ciphertype = EVP_CIPHER_CTX_nid(ctx);

	ret = hsm_engine_cipher_init_prepare(&init_config, ciphertype, &keylen);
	if (ret != 1) {
		Log_Error("symmetric cipher init prepare fail\n");
		return 0;
	}

	init_config.iv = iv;
	init_config.ivlen = (uint32_t)EVP_CIPHER_CTX_iv_length(ctx);
	init_config.mode = (enc == 0) ? EN_MODE_DECRYPT : EN_MODE_ENCRYPT;
	init_config.key = key;
	init_config.keylen = keylen;

	ret = (int)hb_skcipher_init(&actx->context, &init_config);
	if (ret) {
		Log_Error("init cipher algo %d failed 0x%x\n", init_config.algo, ret);
		return 0;
	}

	actx->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

static int hsm_engine_do_block_cipher(EVP_CIPHER_CTX *ctx, unsigned char *out,
							const unsigned char *in, size_t inl)
{
	hb_hsm_ctx *actx;
	TEEC_Result ret;
	size_t outl;

	if (ctx == NULL || in == NULL || out == NULL) {
		Log_Error("check null parameter ctx:%p, in:%p, out:%p\n", ctx, in, out);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	actx = (hb_hsm_ctx *) EVP_CIPHER_CTX_get_cipher_data(ctx);
	if (actx == NULL || actx->flag != HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
		Log_Error("check ctx fail(%s)\n", actx == NULL ? "null" : "uninitialised");
		return 0;
	}

	outl = inl;

	ret = hb_skcipher_update(&actx->context, in, inl, out, &outl);
	if (ret)  {
		Log_Error("en/decryption of buffer len %ld failed with 0x%x\n", inl, ret);
		return 0;
	}

	return 1;
}

static int hsm_engine_do_stream_update(hb_hsm_ctx *actx, unsigned char *out,
							const unsigned char *in, size_t inl)
{
	TEEC_Result ret;
	size_t outl = 0U;
	size_t block_size = AES_BLOCK_SIZE;	/* aes/sm4 block size 16 */
	size_t return_len = 0U;
	size_t remain_len = 0U;
	size_t update_block_align_len = 0U;
	unsigned char remain_out[2 * AES_BLOCK_SIZE];

	remain_len = inl % block_size;
	update_block_align_len = inl - remain_len;

	/* first update */
	if (update_block_align_len != 0U) {
		outl = update_block_align_len;
		ret = hb_skcipher_update(&actx->context, in, update_block_align_len, out, &outl);
		if (ret)  {
			Log_Error("en/decryption of buffer len %ld update failed with 0x%x\n", update_block_align_len, ret);
			return -1;
		}

		return_len += outl;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		in += update_block_align_len;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		out += outl;
	}

	/* second update */
	if (remain_len != 0U) {
		outl = remain_len + 16U;
		ret = hb_skcipher_update(&actx->context, in, remain_len, remain_out, &outl);
		if (ret)  {
			Log_Error("en/decryption of buffer second update len %ld failed with 0x%x\n", remain_len, ret);
			return -1;
		}
		memcpy(out, remain_out, outl);
		return_len += outl;
	}

	return (int)return_len;
}

static int hsm_engine_do_stream_cipher(EVP_CIPHER_CTX *ctx, unsigned char *out,
							const unsigned char *in, size_t inl)
{
	hb_hsm_ctx *actx = NULL;
	TEEC_Result ret;
	size_t outl;
	unsigned char final_out[2 * AES_BLOCK_SIZE];

	if (ctx == NULL || out == NULL) {
		Log_Error("check null parameter ctx:%p, out:%p\n", ctx, out);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	actx = (hb_hsm_ctx *) EVP_CIPHER_CTX_get_cipher_data(ctx);
	if (actx == NULL || actx->flag != HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
		Log_Error("check ctx fail(%s)\n", actx == NULL ? "null" : "uninitialised");
		return 0;
	}

	if (in != NULL) {
		return hsm_engine_do_stream_update(actx, out, in, inl);
	} else {
		outl = 2 * AES_BLOCK_SIZE;
		ret = hb_skcipher_final(&actx->context, NULL, 0, final_out, &outl);
		if (ret)  {
			Log_Error("en/decryption final failed with 0x%x\n", ret);
			return -1;
		}
		memcpy(out, final_out, outl);
	}

	/* if flag is EVP_CIPH_FLAG_CUSTOM_CIPHER, the return value means out length */

	return (int)outl;
}

static int hsm_engine_cipher_cleanup(EVP_CIPHER_CTX *ctx)
{
	hb_hsm_ctx *actx;
	TEEC_Result ret;
	const EVP_CIPHER *cipher;

	if (ctx == NULL) {
		Log_Error("null parameter\n");
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	actx = (hb_hsm_ctx *) EVP_CIPHER_CTX_get_cipher_data(ctx);
	if (actx == NULL || actx->flag != HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
		Log_Error("check ctx fail(%s)\n", actx == NULL ? "null" : "uninitialised");
		return 0;
	}

	cipher = EVP_CIPHER_CTX_cipher(ctx);
	if (cipher == NULL) {
		Log_Error("cipher object null\n");
		return 0;
	}

	/* block cipher final operation */
    if ((EVP_CIPHER_flags(cipher) & (uint32_t)EVP_CIPH_FLAG_CUSTOM_CIPHER) == 0U) {
		ret = hb_skcipher_final(&actx->context, NULL, 0, NULL, NULL);
		if (ret)  {
			Log_Error("en/decryption final failed with 0x%x\n", ret);
			return -1;
		}
    }

	hb_skcipher_destroy(&actx->context);

	return 1;
}

static evp_cipher_handles *hsm_enine_get_cipher_handle(int nid)
{
	int i;

	for (i = 0; i < CIPHER_MAX; i++) {
		if (hsm_cipher_handle[i].nid == nid) {
			return &hsm_cipher_handle[i];
		}
	}

	return NULL;
}

/* Flags for AES method. */
#define AES_BLOCK_MODE_FLAGS 		\
		((uint32_t)EVP_CIPH_FLAG_DEFAULT_ASN1 | \
		(uint32_t)EVP_CIPH_RAND_KEY)

#define AES_STREAM_MODE_FLAGS 		\
		((uint32_t)EVP_CIPH_FLAG_DEFAULT_ASN1 | \
		(uint32_t)EVP_CIPH_RAND_KEY			| \
		(uint32_t)EVP_CIPH_FLAG_CUSTOM_CIPHER)

static int hsm_engine_get_skcipher_param(int nid, int *block_size, int *iv_len, unsigned long *flag)
{
	switch(nid) {
	case NID_aes_128_cbc:
	case NID_aes_192_cbc:
	case NID_aes_256_cbc:
	case NID_sm4_cbc:
		*block_size = AES_BLOCK_SIZE;
		*iv_len = AES_IV_LEN;
		*flag = (uint32_t)EVP_CIPH_CBC_MODE | AES_BLOCK_MODE_FLAGS;
		break;
	case NID_aes_128_ecb:
	case NID_aes_192_ecb:
	case NID_aes_256_ecb:
	case NID_sm4_ecb:
		*block_size = AES_BLOCK_SIZE;
		*iv_len = 0;
		*flag = (uint32_t)EVP_CIPH_ECB_MODE | AES_BLOCK_MODE_FLAGS;
		break;
	case NID_aes_128_ctr:
	case NID_aes_192_ctr:
	case NID_aes_256_ctr:
	case NID_sm4_ctr:
		*block_size = 1;
		*iv_len = AES_IV_LEN;
		*flag = (uint32_t)EVP_CIPH_CTR_MODE | AES_STREAM_MODE_FLAGS;
		break;
	case NID_aes_128_cfb128:
	case NID_aes_192_cfb128:
	case NID_aes_256_cfb128:
	case NID_sm4_cfb128:
		*block_size = 1;
		*iv_len = AES_IV_LEN;
		*flag = (uint32_t)EVP_CIPH_CFB_MODE | AES_STREAM_MODE_FLAGS;
		break;
	case NID_aes_128_ofb128:
	case NID_aes_192_ofb128:
	case NID_aes_256_ofb128:
	case NID_sm4_ofb128:
		*block_size = 1;
		*iv_len = AES_IV_LEN;
		*flag = (uint32_t)EVP_CIPH_OFB_MODE | AES_STREAM_MODE_FLAGS;
		break;
	case NID_aes_128_xts:
	case NID_aes_256_xts:
	case NID_sm4_xts:
		*block_size = 1;
		*iv_len = AES_IV_LEN;
		*flag = (uint32_t)EVP_CIPH_XTS_MODE | AES_STREAM_MODE_FLAGS | (uint32_t)EVP_CIPH_CUSTOM_IV;
		break;

	default:
		return 0;
	}

	return 1;
}

static int hsm_engine_set_skcipher_method(evp_cipher_handles *cipher_handle)
{
	int block_size, iv_len;
	unsigned long flag;
	int ret;
	int nid;

	nid = cipher_handle->nid;

	ret = hsm_engine_get_skcipher_param(nid, &block_size, &iv_len, &flag);
	if (ret != 1) {
		return 0;
	}

	if ((cipher_handle->_hidden = EVP_CIPHER_meth_new(nid, block_size, cipher_handle->key_size)) == NULL
			|| (EVP_CIPHER_meth_set_iv_length(cipher_handle->_hidden, iv_len) == 0)
			|| (EVP_CIPHER_meth_set_flags(cipher_handle->_hidden, flag) == 0)
			|| (EVP_CIPHER_meth_set_init(cipher_handle->_hidden, hsm_engine_cipher_init) == 0)
			|| (EVP_CIPHER_meth_set_do_cipher(cipher_handle->_hidden,
				block_size == 1 ? hsm_engine_do_stream_cipher : hsm_engine_do_block_cipher) == 0)
			|| (EVP_CIPHER_meth_set_cleanup(cipher_handle->_hidden, hsm_engine_cipher_cleanup) == 0)
			|| (EVP_CIPHER_meth_set_impl_ctx_size(cipher_handle->_hidden, (int)sizeof(hb_hsm_ctx))) == 0) {
			EVP_CIPHER_meth_free(cipher_handle->_hidden);
			cipher_handle->_hidden= NULL;
			return 0;
	}

	return 1;
}

static int hsm_engine_create_skcipher(void)
{
	int ret;
	int i;
	
	for (i = 0; i < CIPHER_MAX; i++) {
		if (hsm_cipher_handle[i]._hidden == NULL) {
			ret = hsm_engine_set_skcipher_method(&hsm_cipher_handle[i]);
			if (ret != 1) {
				Log_Error("create skcipher method fail\n");
				return -1;
			}
		}
	}

	return 1;
}

int hsm_engine_create_cipher(void)
{
	int ret;

	ret = hsm_engine_create_skcipher();
	if (ret != 1) {
		return -1;
	}

	ret = hsm_engine_create_aead();
	if (ret != 1) {
		return -2;
	}

	return 1;
}

static const EVP_CIPHER *hsm_engine_skciphers(int nid)
{
	evp_cipher_handles *cipher_handle = hsm_enine_get_cipher_handle(nid);
	if (cipher_handle->_hidden == NULL) {
		Log_Error("unsupported cipher_handle\n");
		hsm_engine_create_skcipher();
		cipher_handle = hsm_enine_get_cipher_handle(nid);
	}

	return cipher_handle->_hidden;
}

static int hsm_engine_destroy_skcipher(void)
{
	short unsigned int i;
	for(i = 0; i < ARRAY_SIZE(hsm_cipher_handle); i++) {
		EVP_CIPHER_meth_free(hsm_cipher_handle[i]._hidden);
		hsm_cipher_handle[i]._hidden = NULL;
	}

	return 1;
}

int hsm_engine_destroy_cipher(void)
{
	hsm_engine_destroy_skcipher();
	hsm_engine_destroy_aead();

	return 1;
}

int hsm_engine_ciphers(ENGINE *e, const EVP_CIPHER **cipher,
									const int **nids, int nid)
{
	int ret = 1;
	/** List of supported cipher algorithms as numeric ids. */
	static const int hsm_cipher_nids[] = {
		NID_aes_128_ecb,
		NID_aes_192_ecb,
		NID_aes_256_ecb,
		NID_aes_128_cbc,
		NID_aes_192_cbc,
		NID_aes_256_cbc,
		NID_aes_128_ctr,
		NID_aes_192_ctr,
		NID_aes_256_ctr,
		NID_aes_128_cfb128,
		NID_aes_192_cfb128,
		NID_aes_256_cfb128,
		NID_aes_128_ofb128,
		NID_aes_192_ofb128,
		NID_aes_256_ofb128,
		NID_aes_128_xts,
		NID_aes_256_xts,
		NID_aes_128_gcm,
		NID_aes_192_gcm,
		NID_aes_256_gcm,
		NID_aes_128_ccm,
		NID_aes_192_ccm,
		NID_aes_256_ccm,
		NID_sm4_ecb,
		NID_sm4_cbc,
		NID_sm4_ctr,
		NID_sm4_cfb128,
		NID_sm4_ofb128,
		NID_sm4_xts,
		NID_sm4_ccm,
		NID_sm4_gcm,
	};

	if (cipher == NULL) {
		/* Return a list of supported NIDs (Numerical IDentifiers) */
		*nids = hsm_cipher_nids;
		ret = (int)(sizeof(hsm_cipher_nids) / sizeof(hsm_cipher_nids[0]));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	switch (nid) {
	case NID_aes_128_cbc:
	case NID_aes_192_cbc:
	case NID_aes_256_cbc:
	case NID_aes_128_ecb:
	case NID_aes_192_ecb:
	case NID_aes_256_ecb:
	case NID_aes_128_ctr:
	case NID_aes_192_ctr:
	case NID_aes_256_ctr:
	case NID_aes_128_cfb128:
	case NID_aes_192_cfb128:
	case NID_aes_256_cfb128:
	case NID_aes_128_ofb128:
	case NID_aes_192_ofb128:
	case NID_aes_256_ofb128:
	case NID_aes_128_xts:
	case NID_aes_256_xts:		
	case NID_sm4_cbc:
	case NID_sm4_ecb:
	case NID_sm4_ctr:
	case NID_sm4_cfb128:
	case NID_sm4_ofb128:
	case NID_sm4_xts:
		*cipher = hsm_engine_skciphers(nid);
		break;

	case NID_aes_128_gcm:
	case NID_aes_192_gcm:
	case NID_aes_256_gcm:
	case NID_sm4_gcm:
	case NID_aes_128_ccm:
	case NID_aes_192_ccm:
	case NID_aes_256_ccm:
	case NID_sm4_ccm:
		*cipher = hsm_engine_aeads(nid);
		break;

	default:
		Log_Error("unsupported cipher nid: %d", nid);	
		*cipher = NULL;
		break;
	}

	if (*cipher == NULL) {
		ret = 0;
	}

error:
	return ret;
}

