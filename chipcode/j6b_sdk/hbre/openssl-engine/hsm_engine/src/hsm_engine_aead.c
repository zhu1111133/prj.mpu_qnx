/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_engine_internal.h"

static evp_cipher_handles hsm_aead_handle[AEAD_MAX] = {{NID_aes_128_gcm,	HSM_KEYID_SIZE, NULL},
											{NID_aes_192_gcm,	HSM_KEYID_SIZE, NULL},
											{NID_aes_256_gcm,	HSM_KEYID_SIZE, NULL},
											{NID_sm4_gcm,		HSM_KEYID_SIZE, NULL},
											{NID_aes_128_ccm,	HSM_KEYID_SIZE, NULL},
											{NID_aes_192_ccm,	HSM_KEYID_SIZE, NULL},
											{NID_aes_256_ccm,	HSM_KEYID_SIZE, NULL},
											{NID_sm4_ccm,		HSM_KEYID_SIZE, NULL}};

static evp_cipher_handles *get_aead_handle(int nid)
{
	switch (nid) {
	case NID_aes_128_gcm:
		return &hsm_aead_handle[AES_GCM_128];
	case NID_aes_192_gcm:
		return &hsm_aead_handle[AES_GCM_192];
	case NID_aes_256_gcm:
		return &hsm_aead_handle[AES_GCM_256];
	case NID_aes_128_ccm:
		return &hsm_aead_handle[AES_CCM_128];
	case NID_aes_192_ccm:
		return &hsm_aead_handle[AES_CCM_192];
	case NID_aes_256_ccm:
		return &hsm_aead_handle[AES_CCM_256];
	case NID_sm4_gcm:
		return &hsm_aead_handle[SM4_GCM_128];
	case NID_sm4_ccm:
		return &hsm_aead_handle[SM4_CCM_128];
	default:
		return NULL;
	}
}

static hb_hsm_aead_ctx *get_hsm_aead_ctx(EVP_CIPHER_CTX *ctx)
{
	hb_hsm_aead_ctx *aead_ctx = NULL;

	if (ctx == NULL) {
		Log_Error("null parameter\n");
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	aead_ctx = (hb_hsm_aead_ctx *) EVP_CIPHER_CTX_get_cipher_data(ctx);
	if (aead_ctx == NULL) {
		Log_Error("null aead ctx\n");
		return NULL;
	}

	return aead_ctx;
}

static int hsm_engine_aead_get_algo(EVP_CIPHER_CTX *ctx, hb_hsm_aead_ctx *actx)
{
	int ciphertype;

	ciphertype = EVP_CIPHER_CTX_nid(ctx);
	switch (ciphertype) {
	case NID_aes_128_gcm:
	case NID_aes_192_gcm:
	case NID_aes_256_gcm:
		actx->algo = TA_ALGO_AES_GCM;
		break;
	case NID_sm4_gcm:
		actx->algo = TA_ALGO_SM4_GCM;
		break;
	case NID_aes_128_ccm:
	case NID_aes_192_ccm:
	case NID_aes_256_ccm:
		actx->algo = TA_ALGO_AES_CCM;
		break;
	case NID_sm4_ccm:
		actx->algo = TA_ALGO_SM4_CCM;
		break;
	default:
		Log_Error("unsupported cipher type %d\n", ciphertype);
		return 0;
	}

	return 1;
}

static int hsm_engine_aead_store_key_iv(EVP_CIPHER_CTX *ctx, hb_hsm_aead_ctx *actx, const unsigned char *key,
												const unsigned char *iv)
{
    if (key != NULL) {
		/* check key size */
		if (EVP_CIPHER_CTX_key_length(ctx) != HSM_KEYID_SIZE) {
			Log_Error("aead cipher check key len %d failed\n", EVP_CIPHER_CTX_key_length(ctx));
			return 0;
		}

		/* store key */
		memcpy(actx->key, key, (size_t)EVP_CIPHER_CTX_key_length(ctx));
		actx->key_set = 1;
    }

	if (iv != NULL) {
		/* check key size */
		if (actx->ivlen == 0U) {
			Log_Error("aead cipher check iv len %d failed\n", actx->ivlen);
			return 0;
		} else {
			/* store iv */
	        memcpy(actx->iv, iv, actx->ivlen);
	        actx->iv_set = 1;
		}
    }
	
	return 1;
}

/* store key and iv */
static int hsm_engine_aead_init_key_iv(EVP_CIPHER_CTX *ctx, const unsigned char *key,
							const unsigned char *iv, int enc)
{
	hb_hsm_aead_ctx *actx;
	int ret;

	if (ctx == NULL || EVP_CIPHER_CTX_cipher(ctx) == NULL) {
		Log_Error("null parameter\n");
		return 0;
	}

	if (key == NULL && iv == NULL) {
		//Log_Debug("key and iv are both NULL, do nothing\n");
		return 1;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	actx = (hb_hsm_aead_ctx *)EVP_CIPHER_CTX_get_cipher_data(ctx);
	if (actx == NULL) {
		Log_Error("get null cipher data\n");
		return 0;
	}

	ret = hsm_engine_aead_get_algo(ctx, actx);
	if (ret != 1) {
		Log_Error("get algo fail\n");
		return 0;
	}

	actx->encrypt = enc;

	ret = hsm_engine_aead_store_key_iv(ctx, actx, key, iv);
	if (ret != 1) {
		Log_Error("store key or iv fail\n");
		return 0;
	}

	return 1;
}

/* init opeartion */
static int hsm_engine_aead_init_operation(hb_hsm_aead_ctx *actx)
{
	TEEC_Result ret;
	hb_aead_config init_config;

	memset(&init_config, 0, sizeof(hb_aead_config));

	init_config.algo = actx->algo;
	init_config.iv = actx->iv;
	init_config.ivlen = actx->ivlen;
	init_config.mode = (actx->encrypt == 0) ? EN_MODE_DECRYPT : EN_MODE_ENCRYPT;
	init_config.key = actx->key;
	init_config.keylen = (uint32_t)HSM_KEYID_SIZE;
	init_config.tag_len = actx->taglen;
	init_config.aad_len = actx->aadlen;
	init_config.payload_len = actx->payloadlen;

	ret = hb_aead_init(&actx->tee_ctx.context, &init_config);
	if (ret) {
		Log_Error("init aead algo %d failed 0x%x\n", init_config.algo, ret);
		return 0;
	}

	return 1;
}

static int hsm_engine_aead_init(EVP_CIPHER_CTX *ctx, hb_hsm_aead_ctx *actx)
{
	int ret;
	uint32_t mode;
	uint32_t flag;

	if (actx == NULL) {
		Log_Error("check params fail actx:%p\n", actx);
		return 0;
	}

	flag = actx->tee_ctx.flag;
	if ((flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) != 0U) {
		return 1;
	}

	if (actx->iv_set == 0U || actx->key_set == 0U || actx->aadlen > SZ_1M || actx->taglen > AES_MAX_TAG_SIZE || actx->taglen == 0U) {
		Log_Error("aead init check params fail %d %d %ld %d\n", actx->iv_set, actx->key_set, actx->aadlen, actx->taglen);
		return 0;
	}

	/* Check payload len, 对gcm不强制 */
	mode = (uint32_t)EVP_CIPHER_flags(EVP_CIPHER_CTX_cipher(ctx)) & (uint32_t)EVP_CIPH_MODE;
	if (mode == (uint32_t)EVP_CIPH_CCM_MODE && (actx->payloadlen_set == 0U)) {
		Log_Error("check ccm payload length failed\n");
		return 0;
	}

	ret = hsm_engine_aead_init_operation(actx);
	if (ret != 1) {
		Log_Error("init aead failed 0x%x\n", ret);
		return 0;
	}

	actx->tee_ctx.flag |= HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

static int hsm_engine_aead_update_aad(hb_hsm_aead_ctx *actx, const unsigned char* in,
                                 size_t inl)
{
    unsigned char *tmp;
	int ret;

	if (actx == NULL) {
		Log_Error("check params fail actx:%p\n", actx);
		return -1;
	}

	if (in == NULL || inl == 0U) {
		/* no data, return */
		return 0;
	}

	/* realloc AAD and append new data */
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	tmp = (unsigned char*)OPENSSL_realloc(actx->aad, actx->aadlen + inl);
	if (tmp == NULL) {
		Log_Error("realloc aad memory len %ld fail\n", actx->aadlen + inl);
		ret = -1;
	} else {
		/* copy new data */
		actx->aad = tmp;		
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memcpy(actx->aad + actx->aadlen, in, inl);
		actx->aadlen += inl;
		/* return size of AAD data added */
		ret = (int)inl;
	}

	return ret;
}

static int hsm_engine_aead_set_aad(hb_hsm_aead_ctx *actx)
{
	int ret = 0;
	uint32_t flag;

	flag = actx->tee_ctx.flag;

	if ((flag & HSM_CRYPTO_CTX_FLAG_AEAD_SET_AAD) == 0U) {
		if (actx->aadlen != 0U) {
			ret = (int)hb_aead_set_aad(&actx->tee_ctx.context, actx->aad, actx->aadlen);
			if (ret) {
				Log_Error("set aead aad failed 0x%x\n", ret);
				return -1;
			}
		}

		actx->tee_ctx.flag |= HSM_CRYPTO_CTX_FLAG_AEAD_SET_AAD;
	}

	return 1;
}

static int hsm_engine_aead_update(hb_hsm_aead_ctx *actx, unsigned char *out,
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
 		ret = hb_aead_update_data(&actx->tee_ctx.context, in, update_block_align_len, out, &outl);
 		if (ret)  {
 			Log_Error("aead update %ld len buffer failed with 0x%x\n", update_block_align_len, ret);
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
 		ret = hb_aead_update_data(&actx->tee_ctx.context, in, remain_len, remain_out, &outl);
 		if (ret)  {
 			Log_Error("aead second update %ld len buffer failed with 0x%x\n", remain_len, ret);
 			return -1;
 		}
 		memcpy(out, remain_out, outl);
 		return_len += outl;
 	}

	/* if flag is EVP_CIPH_FLAG_CUSTOM_CIPHER, the return value means out length */

	return (int)return_len;
}

static int hsm_engine_aead_cipher_update(EVP_CIPHER_CTX *ctx, hb_hsm_aead_ctx *actx, unsigned char *out,
										const unsigned char *in, size_t inl)
{
	int ret;

	/* 1: init operation because we know the whole aad length until here */
	ret = hsm_engine_aead_init(ctx, actx);
	if (ret != 1) {
		Log_Error("init aead operation failed 0x%x\n", ret);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	/* 2: set cache aad */
	ret = hsm_engine_aead_set_aad(actx);
	if (ret != 1) {
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	/* 3: encrypt/decrypt update */
	ret = hsm_engine_aead_update(actx, out, in, inl);
	if (ret < 0) {
		Log_Error("update aead data failed 0x%x\n", ret);
		ret = -1;
	}

err1:
	return ret;
}

static int hsm_engine_aead_enc_final(hb_hsm_aead_ctx *actx, unsigned char *out)
{
	int ret;
	size_t outl;
	unsigned char final_out[AES_BLOCK_SIZE];

	/* encrypt and get tag */
	outl = AES_BLOCK_SIZE;
	ret = (int)hb_aead_encrypt_final(&actx->tee_ctx.context, NULL, 0, final_out, &outl);
	if (ret) {
		Log_Error("aead encrypt final failed 0x%x\n", ret);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	memcpy(out, final_out, outl);
	
	ret = (int)hb_aead_get_tag(&actx->tee_ctx.context, actx->tag, actx->taglen);
	if (ret) {
		Log_Error("get aead tag failed 0x%x\n", ret);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	ret = (int)outl;

error:
	return ret;
}

static int hsm_engine_aead_dec_final(hb_hsm_aead_ctx *actx, unsigned char *out)
{
	int ret;
	size_t outl = AES_BLOCK_SIZE;
	unsigned char final_out[AES_BLOCK_SIZE];

	outl = AES_BLOCK_SIZE;

	ret = (int)hb_aead_decrypt_final(&actx->tee_ctx.context, NULL, 0, final_out, &outl);
	if (ret) {
		Log_Error("aead decrypt final failed 0x%x\n", ret);
		return -1;
	}

	memcpy(out, final_out, outl);

	return (int)outl;
}

static int hsm_engine_aead_cipher_final(EVP_CIPHER_CTX *ctx, hb_hsm_aead_ctx *actx, unsigned char *out,
										const unsigned char *in, size_t inl)
{
	TEEC_Result res;
	int ret;
	struct hb_crypto_st *context;
	unsigned char *tag;
	uint32_t taglen;
	uint32_t tag_set;
	int encrypt;

	tag_set = actx->tag_set;

	if (tag_set == 0U) {
		Log_Error("aead need set tag\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	/* if payloadlen = 0, no need to call EVP_EncryptUpdate, just call EVP_EncryptFinal_ex, so sneed to init opeartion */
	ret = hsm_engine_aead_init(ctx, actx);
	if (ret != 1) {
		Log_Error("init aead operation failed 0x%x\n", ret);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	context = &actx->tee_ctx.context;
	tag = actx->tag;
	taglen = actx->taglen;

	/* encrypt: set tag length; decrypt: set tag length and buffer */
	res = hb_aead_set_tag(context, tag, taglen);
	if (res) {
		Log_Error("aead set tag fail 0x%x\n", res);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	encrypt = actx->encrypt;

	if (encrypt) {
		/* encrypt and get tag */		
		ret = hsm_engine_aead_enc_final(actx, out);
		if (ret < 0) {
			Log_Error("aead encrypt final fail 0x%x\n", ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto error;
		}
	} else {
		/* decrypt and verify tag */
		/* encrypt and get tag */		
		ret = hsm_engine_aead_dec_final(actx, out);
		if (ret < 0) {
			Log_Error("aead decrypt final fail 0x%x\n", ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto error;
		}
	}

error:
	return ret;
}

static int hsm_engine_aead_cipher(EVP_CIPHER_CTX *ctx, unsigned char *out,
										const unsigned char *in, size_t inl)
{
	int ret;
	hb_hsm_aead_ctx *actx;

	actx = get_hsm_aead_ctx(ctx);
	if (actx == NULL) {
		Log_Error("null aead ctx\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	/* ccm: set paylaod length */
	if (in == NULL && out == NULL) {
		actx->payloadlen = inl;
		actx->payloadlen_set = 1;
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	if (in != NULL) {
		if (out == NULL) {
			/* update cache aad data */
			ret = hsm_engine_aead_update_aad(actx, in, inl);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto error;
		} else {
			ret = hsm_engine_aead_cipher_update(ctx, actx, out, in, inl);
			if (ret < 0) {
				Log_Error("aead cipher upadte fail\n");
			}
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto error;
		}
	} else {
		/* final */
		ret = hsm_engine_aead_cipher_final(ctx, actx, out, in, inl);
		if (ret < 0) {
			Log_Error("aead cipher final fail\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto error;
		}
	}

error:
	return ret;
}

static int hsm_engine_aead_cleanup(EVP_CIPHER_CTX *ctx)
{
	hb_hsm_aead_ctx *actx;

	actx = get_hsm_aead_ctx(ctx);
	if (actx == NULL) {
		Log_Error("null aead ctx\n");
		return 0;
	}

	if (actx->aad != NULL) {
		OPENSSL_free(actx->aad);
		actx->aad = NULL;
		actx->aadlen = 0;
	}

	if ((actx->tee_ctx.flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) != 0U) {
		hb_aead_destroy(&actx->tee_ctx.context);
	}

	return 1;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void aead_ctrl_init(hb_hsm_aead_ctx *actx, int iv_len)
{
	actx->taglen = 0;
	actx->aad = NULL;
	actx->aadlen = 0;
	actx->payloadlen = 0;
	actx->key_set = 0;
	actx->iv_set = 0;
	actx->ivlen = (uint32_t)iv_len;
	actx->tag_set = 0;
	//actx->iv = EVP_CIPHER_CTX_iv(ctx);

	return;
}

static int aead_ctrl_set_tag(EVP_CIPHER_CTX *ctx, hb_hsm_aead_ctx *actx, int arg, void *ptr)
{
	if ((EVP_CIPHER_CTX_encrypting(ctx) == 0) && (ptr == NULL)) {
		Log_Error("no tag for decrypt\n");
		return 0;
	} else {
		//decrypt, set tag
		if ((EVP_CIPHER_CTX_encrypting(ctx) == 0) && (ptr != NULL)) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			memcpy(actx->tag, (unsigned char *)ptr, (uint32_t)arg);
		}
		//enc/dec, set taglen
		actx->taglen = (uint32_t)arg;
		actx->tag_set = 1;
	}

	return 1;
}

static int aead_ctrl_get_tag(EVP_CIPHER_CTX *ctx, hb_hsm_aead_ctx *actx, int arg, void *ptr)
{
	if ((arg <= 0) || ((uint32_t)arg != actx->taglen) || (EVP_CIPHER_CTX_encrypting(ctx) == 0)) {
		Log_Error("aead get tag fail\n");
		return 0;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	memcpy((unsigned char *)ptr, actx->tag, (uint32_t)arg);
	return 1;
}

static int aead_ctrl_get_ivlen(hb_hsm_aead_ctx *actx, void *ptr)
{
	if (ptr == NULL)
		return 0;
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	*(int *)ptr = (int)actx->ivlen;

	return 1;
}

static int hsm_engine_aead_gcm_ctrl(EVP_CIPHER_CTX *ctx, int type, int arg, void *ptr)
{
	hb_hsm_aead_ctx *gctx;

	gctx = get_hsm_aead_ctx(ctx);
	if (gctx == NULL) {
		Log_Error("null aead ctx\n");
		return 0;
	}

	switch (type) {
	case EVP_CTRL_INIT:		
		aead_ctrl_init(gctx, HSM_GCM_DEFAULT_IV_LEN);
		return 1;

    case EVP_CTRL_GCM_SET_IVLEN:
        if (arg <= 0)
            return 0;

        if (arg > EVP_MAX_IV_LENGTH) {
			Log_Error("invalid iv length %d\n", arg);
			return 0;
        }
        gctx->ivlen = (uint32_t)arg;
        return 1;

	case EVP_CTRL_GET_IVLEN:
		return aead_ctrl_get_ivlen(gctx, ptr);

	case EVP_CTRL_GCM_SET_TAG:
		if ((arg <= 0) || ((uint32_t)arg > AES_MAX_TAG_SIZE)) {
			Log_Error("invalid tag length %d\n", arg);
			return 0;
		}

		return aead_ctrl_set_tag(ctx, gctx, arg, ptr);

	case EVP_CTRL_GCM_GET_TAG:
		return aead_ctrl_get_tag(ctx, gctx, arg, ptr);

	default:
		return -1;
	}

}

static int hsm_engine_aead_ccm_ctrl(EVP_CIPHER_CTX *ctx, int type, int arg, void *ptr)
{
	hb_hsm_aead_ctx *cctx;
	int ret;

	cctx = get_hsm_aead_ctx(ctx);
	if (cctx == NULL) {
		Log_Error("null aead ctx\n");
		return 0;
	}

	switch (type) {
	case EVP_CTRL_INIT:		
		aead_ctrl_init(cctx, HSM_CCM_DEFAULT_IV_LEN);
		return 1;

    case EVP_CTRL_CCM_SET_L:
		/* 2 < L < 8 */
        arg = 15 - arg;
        /* fall through */
    case EVP_CTRL_CCM_SET_IVLEN:
        if (arg < 7 || arg > 13) {
			ret = 0;
			break;
		}

        cctx->ivlen = (uint32_t)arg;
		ret = 1;
		break;

	case EVP_CTRL_GET_IVLEN:
		return aead_ctrl_get_ivlen(cctx, ptr);

	case EVP_CTRL_CCM_SET_TAG:
		/* ccm taglen: 4,6,8,10,12,14,16 */
        if ((((uint32_t)arg & 1U) != 0U)  || arg < 4 || arg > 16) {
			ret = 0;
			break;
		}
		return aead_ctrl_set_tag(ctx, cctx, arg, ptr);

	case EVP_CTRL_CCM_GET_TAG:
		return aead_ctrl_get_tag(ctx, cctx, arg, ptr);

    case EVP_CTRL_CCM_SET_MSGLEN:
        cctx->payloadlen = (size_t)arg;
		cctx->payloadlen_set = 1;
		ret = 1;
		break;

	default:
		return -1;
	}

	return ret;

}

static int hsm_engine_set_gcm_method(evp_cipher_handles *aead_handle)
{
	int nid;
	int block_size;

	nid = aead_handle->nid;

	block_size = AES_GCM_BLOCK_SIZE;

	if ((aead_handle->_hidden = EVP_CIPHER_meth_new(nid, block_size, aead_handle->key_size)) == NULL
		|| (EVP_CIPHER_meth_set_iv_length(aead_handle->_hidden, HSM_GCM_DEFAULT_IV_LEN) == 0)
		|| (EVP_CIPHER_meth_set_flags(aead_handle->_hidden, HSM_AES_GCM_FLAGS) == 0)
		|| (EVP_CIPHER_meth_set_init(aead_handle->_hidden, hsm_engine_aead_init_key_iv) == 0)
		|| (EVP_CIPHER_meth_set_do_cipher(aead_handle->_hidden, hsm_engine_aead_cipher) == 0)
		|| (EVP_CIPHER_meth_set_cleanup(aead_handle->_hidden, hsm_engine_aead_cleanup) == 0)
		|| (EVP_CIPHER_meth_set_ctrl(aead_handle->_hidden, hsm_engine_aead_gcm_ctrl) == 0)
		|| (EVP_CIPHER_meth_set_impl_ctx_size(aead_handle->_hidden, (int)sizeof(hb_hsm_aead_ctx)) == 0)) {
		EVP_CIPHER_meth_free(aead_handle->_hidden);
		aead_handle->_hidden= NULL;
		return 0;
	}

	return 1;
}

static int hsm_engine_set_ccm_method(evp_cipher_handles *aead_handle)
{
	int nid;
	int block_size;

	nid = aead_handle->nid;
	block_size = AES_CCM_BLOCK_SIZE;

	if ((aead_handle->_hidden = EVP_CIPHER_meth_new(nid, block_size, aead_handle->key_size)) == NULL
		|| (EVP_CIPHER_meth_set_iv_length(aead_handle->_hidden, HSM_CCM_DEFAULT_IV_LEN) == 0)
		|| (EVP_CIPHER_meth_set_flags(aead_handle->_hidden, HSM_AES_CCM_FLAGS) == 0)
		|| (EVP_CIPHER_meth_set_init(aead_handle->_hidden, hsm_engine_aead_init_key_iv) == 0)
		|| (EVP_CIPHER_meth_set_do_cipher(aead_handle->_hidden, hsm_engine_aead_cipher) == 0)
		|| (EVP_CIPHER_meth_set_ctrl(aead_handle->_hidden, hsm_engine_aead_ccm_ctrl) == 0)
		|| (EVP_CIPHER_meth_set_cleanup(aead_handle->_hidden, hsm_engine_aead_cleanup) == 0)
		|| (EVP_CIPHER_meth_set_impl_ctx_size(aead_handle->_hidden, (int)sizeof(hb_hsm_aead_ctx)) == 0)) {
		EVP_CIPHER_meth_free(aead_handle->_hidden);
		aead_handle->_hidden= NULL;
		return 0;
	}

	return 1;
}

static int hsm_engine_create_gcm(void)
{
	int ret;
	int i;
	
	for (i = 0; i < AES_CCM_128; i++) {
		if (hsm_aead_handle[i]._hidden == NULL) {
			ret = hsm_engine_set_gcm_method(&hsm_aead_handle[i]);
			if (ret != 1) {
				Log_Error("create gcm method fail\n");
				return -1;
			}
		}
	}

	return 1;
}

static int hsm_engine_create_ccm(void)
{
	int ret;
	int i;
	
	for (i = AES_CCM_128; i < AEAD_MAX; i++) {
		if (hsm_aead_handle[i]._hidden == NULL) {
			ret = hsm_engine_set_ccm_method(&hsm_aead_handle[i]);
			if (ret != 1) {
				Log_Error("create gcm method fail\n");
				return -1;
			}
		}
	}

	return 1;
}

int hsm_engine_create_aead(void)
{
	int ret;

	ret = hsm_engine_create_gcm();
	if (ret != 1) {
		return ret;
	}
	
	ret = hsm_engine_create_ccm();
	if (ret != 1) {
		return ret;
	}

	return 1;
}

int hsm_engine_destroy_aead(void)
{
	short unsigned int i;
	for(i = 0; i < ARRAY_SIZE(hsm_aead_handle); i++) {
		EVP_CIPHER_meth_free(hsm_aead_handle[i]._hidden);
		hsm_aead_handle[i]._hidden = NULL;
	}

	return 1;
}

static const EVP_CIPHER *hsm_engine_gcms(int nid)
{
	evp_cipher_handles *aead_handle = get_aead_handle(nid);

	if (aead_handle->_hidden == NULL) {
		Log_Error("unsupported gcm handle\n");
		hsm_engine_create_gcm();
		aead_handle = get_aead_handle(nid);
	}

	return aead_handle->_hidden;
}

static const EVP_CIPHER *hsm_engine_ccms(int nid)
{
	evp_cipher_handles *aead_handle = get_aead_handle(nid);

	if (aead_handle->_hidden == NULL) {
		Log_Error("unsupported ccm handle\n");
		hsm_engine_create_ccm();
		aead_handle = get_aead_handle(nid);
	}

	return aead_handle->_hidden;
}

const EVP_CIPHER *hsm_engine_aeads(int nid)
{
	const EVP_CIPHER *aead;

	switch (nid) {
	case NID_aes_128_gcm:
	case NID_aes_192_gcm:
	case NID_aes_256_gcm:
	case NID_sm4_gcm:
		aead = hsm_engine_gcms(nid);
		break;

	case NID_aes_128_ccm:
	case NID_aes_192_ccm:
	case NID_aes_256_ccm:
	case NID_sm4_ccm:
		aead = hsm_engine_ccms(nid);
		break;
	default:
		Log_Error("unsupported cipher nid: %d", nid);	
		aead = NULL;
		break;
	}

	return aead;
}

