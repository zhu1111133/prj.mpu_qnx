/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_aead.h"
#include "hsm_provider_cipher.h"

static OSSL_FUNC_cipher_newctx_fn hsm_cipher_newctx;
static OSSL_FUNC_cipher_freectx_fn hsm_cipher_freectx;
static OSSL_FUNC_cipher_cipher_fn hsm_cipher_cipher;
static OSSL_FUNC_cipher_cipher_fn hsm_cipher_update;
static OSSL_FUNC_cipher_final_fn hsm_cipher_final;
static OSSL_FUNC_cipher_gettable_ctx_params_fn hsm_cipher_gettable_ctx_params;
static OSSL_FUNC_cipher_get_ctx_params_fn hsm_cipher_get_ctx_params;
static OSSL_FUNC_cipher_settable_ctx_params_fn hsm_cipher_settable_ctx_params;
static OSSL_FUNC_cipher_set_ctx_params_fn hsm_cipher_set_ctx_params;
static OSSL_FUNC_cipher_gettable_params_fn hsm_cipher_gettable_params;

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc cipher new context
 *
 * @param[in] provctx: The context of new cipher
 *
 * @retval TEE_SUCCESS: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void *hsm_cipher_newctx(void *provctx)
{
    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    return OPENSSL_zalloc(sizeof(PROV_HSM_AEAD_CTX));
}

static OSSL_FUNC_cipher_dupctx_fn hsm_cipher_dupctx;
/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc cipher dup context
 *
 * @param[in] provctx: The context of new cipher
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void *hsm_cipher_dupctx(void *provctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_AEAD_CTX *srcctx = (PROV_HSM_AEAD_CTX *)provctx;
    PROV_HSM_AEAD_CTX* dstctx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    dstctx = OPENSSL_zalloc(sizeof(*srcctx));
    if (dstctx == NULL) {
        return NULL;
    }
    memcpy(dstctx, srcctx, sizeof(*srcctx));
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (srcctx->aead_ctx.aadlen > 0) {
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        dstctx->aead_ctx.aad = OPENSSL_zalloc(srcctx->aead_ctx.aadlen);
        if (dstctx->aead_ctx.aad == NULL) {
            OPENSSL_free(dstctx);
            //coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
            return NULL;
        }
        memcpy(dstctx->aead_ctx.aad, srcctx->aead_ctx.aad, srcctx->aead_ctx.aadlen);
        dstctx->aead_ctx.aadlen = srcctx->aead_ctx.aadlen;
    }

    return dstctx;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free cipher context
 *
 * @param[in] vctx: The context of new cipher
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_cipher_freectx(void *vctx)
{
    hb_hsm_aead_ctx *actx;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_AEAD_CTX *ctx = (PROV_HSM_AEAD_CTX *)vctx;
    actx = &ctx->aead_ctx;

    if (actx->aad != NULL) {
		OPENSSL_free(actx->aad);
		actx->aad = NULL;
		actx->aadlen = 0;
	}

	if ((actx->tee_ctx.flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) != 0U) {
		hb_aead_destroy(&actx->tee_ctx.context);
	}

    OPENSSL_free(vctx);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get aead algo
 *
 * @param[in] ciphertype: the cipher type
 * @param[in] actx:  The context of new cipher
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_aead_get_algo(int ciphertype, hb_hsm_aead_ctx *actx)
{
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
		Log_Error("[%s:%d] unsupported cipher type %d\n", __func__, __LINE__, ciphertype);
		return 0;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Store iv key
 *
 * @param[in] actx: The context of new cipher
 * @param[in] key: The iv key
 * @param[in] keylen: The legnth of key
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_aead_store_key_iv(hb_hsm_aead_ctx *actx, const unsigned char *key, int keylen,
                                          const unsigned char *iv)
{
    if (key != NULL) {
		/* check key size */
		if (keylen != HSM_KEYID_SIZE) {
			Log_Error("[%s:%d] aead cipher check key len %d failed\n", __func__, __LINE__, keylen);
			return 0;
		}

		/* store key */
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		memcpy(actx->key, key, keylen);
		actx->key_set = 1;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (NULL != iv && actx->ivlen > 0) {
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (actx->ivlen > AES_BLOCK_SIZE) {
            Log_Error("[%s:%d] gcm init unsupport iv len %d\n", __func__, __LINE__, actx->ivlen);
            return 0;
        }
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
        memcpy(actx->iv, iv, actx->ivlen);
        actx->iv_set = 1;
    }

	return 1;
}

 /**
  * @NO{S06EXXCXXU}
  * @ASIL{QM}
  * @brief
  *
  * @param[in] actx: Init cipher context
  * @param[in] ciphertype: The cipher type
  * @param[in] key: The key
  * @param[in] keylen: The length of key
  * @param[in] iv: The data of iv
  * @param[in] encrypt: Encrypt/Decrypt mode
  *
  * @retval 1: success* @retval others: fail
  *
  * @data_read None
  * @data_updated None
  * @compatibility None
  *
  * @callgraph
  * @callergraph
  * @design
  */
static int hsm_cipher_init(hb_hsm_aead_ctx *actx, int ciphertype, const unsigned char *key, int keylen,
                           const unsigned char *iv, uint32_t encrypt)
{
	int	ret;

	ret = hsm_provider_aead_get_algo(ciphertype, actx);
	if (ret != 1) {
		Log_Error("[%s:%d] get algo fail\n", __func__, __LINE__);
		return 0;
	}

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    actx->encrypt = encrypt;

    ret = hsm_provider_aead_store_key_iv(actx, key, keylen, iv);
	if (ret != 1) {
		Log_Error("[%s:%d] store key or iv fail\n", __func__, __LINE__);
		return 0;
	}

	return 1;
}

static int hsm_cipher_cipher(void *vctx, unsigned char *out, size_t *outl,
                       size_t outsize, const unsigned char *in, size_t inl)
{
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Update aead aad
 *
 * @param[in] actx: The context of new cipher
 * @param[in] in: The value if input
 * @param[in] inl: The length of input
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_aead_update_aad(hb_hsm_aead_ctx *actx, const unsigned char* in,
                                 size_t inl)
{
    unsigned char *tmp;
	int ret;

	if (actx == NULL) {
		Log_Error("[%s:%d] check params fail actx:%p\n", __func__, __LINE__, actx);
		return -1;
	}

	if (in == NULL || inl == 0U) {
		/* no data, return */
		Log_Error("[%s:%d] In is no data\n", __func__, __LINE__);
		return -1;
	}

	/* realloc AAD and append new data */
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	tmp = (unsigned char*)OPENSSL_realloc(actx->aad, actx->aadlen + inl);
	if (tmp == NULL) {
		Log_Error("[%s:%d] realloc aad memory len %ld fail\n", __func__, __LINE__, actx->aadlen + inl);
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

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Init aead operation
 *
 * @param[in] actx: The context of new cipher
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_aead_init_operation(hb_hsm_aead_ctx *actx)
{
	TEEC_Result ret;
	hb_aead_config init_config;

	memset(&init_config, 0, sizeof(hb_aead_config));

	init_config.algo = actx->algo;
	init_config.iv = actx->iv;
	init_config.ivlen = actx->ivlen;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	init_config.mode = actx->encrypt;
	init_config.key = actx->key;
	init_config.keylen = (uint32_t)HSM_KEYID_SIZE;
	init_config.tag_len = actx->taglen;
	init_config.aad_len = actx->aadlen;
	init_config.payload_len = actx->payloadlen;

	ret = hb_aead_init(&actx->tee_ctx.context, &init_config);
	if (ret) {
		Log_Error("[%s:%d] init aead algo %d failed 0x%x\n", __func__, __LINE__, init_config.algo, ret);
		return 0;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Init aead
 *
 * @param[in] actx: The context of new cipher
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_aead_init(hb_hsm_aead_ctx *actx)
{
	int ret;
	uint32_t flag;

	if (actx == NULL) {
		Log_Error("[%s:%d] check params fail actx:%p\n", __func__, __LINE__, actx);
		return 0;
	}

	flag = actx->tee_ctx.flag;
	if ((flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) != 0U) {
		return 1;
	}

	if (actx->iv_set == 0U || actx->key_set == 0U || actx->aadlen > SZ_1M || actx->taglen > AES_MAX_TAG_SIZE || actx->taglen == 0U) {
		Log_Error("[%s:%d] aead init check params fail %d %d %ld %d\n", __func__, __LINE__,
                actx->iv_set, actx->key_set, actx->aadlen, actx->taglen);
		return 0;
	}

	ret = hsm_provider_aead_init_operation(actx);
	if (ret != 1) {
		Log_Error("[%s:%d] init aead failed 0x%x\n", __func__, __LINE__, ret);
		return 0;
	}

	actx->tee_ctx.flag |= HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Set aead aad
 *
 * @param[in] actx: The context of new cipher
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_aead_set_aad(hb_hsm_aead_ctx *actx)
{
	int ret = 0;
	uint32_t flag;

	flag = actx->tee_ctx.flag;

	if ((flag & HSM_CRYPTO_CTX_FLAG_AEAD_SET_AAD) == 0U) {
		if (actx->aadlen != 0U) {
			ret = (int)hb_aead_set_aad(&actx->tee_ctx.context, actx->aad, actx->aadlen);
			if (ret) {
				Log_Error("[%s:%d] set aead aad failed 0x%x\n", __func__, __LINE__, ret);
				return -1;
			}
		}

		actx->tee_ctx.flag |= HSM_CRYPTO_CTX_FLAG_AEAD_SET_AAD;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Aead update
 *
 * @param[in] actx: The context of new cipher
 * @param[in] out: The value of output
 * @param[in] in: The value of input
 * @param[in] inl: The length of input
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_aead_update(hb_hsm_aead_ctx *actx, unsigned char *out,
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
 			Log_Error("[%s:%d] aead update %ld len buffer failed with 0x%x\n", __func__, __LINE__,
                    update_block_align_len, ret);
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
 			Log_Error("[%s:%d] aead second update %ld len buffer failed with 0x%x\n", __func__, __LINE__,
                    remain_len, ret);
 			return -1;
 		}
 		memcpy(out, remain_out, outl);
 		return_len += outl;
 	}

	/* if flag is EVP_CIPH_FLAG_CUSTOM_CIPHER, the return value means out length */

	return (int)return_len;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Aead Update
 *
 * @param[in] actx: The context of new cipher
 * @param[in] out: The value of output
 * @param[in] in: The value of input
 * @param[in] inl: The length of input
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_aead_cipher_update(hb_hsm_aead_ctx *actx, unsigned char *out,
										const unsigned char *in, size_t inl)
{
	int ret;

	/* 1: init operation because we know the whole aad length until here */
	ret = hsm_provider_aead_init(actx);
	if (ret != 1) {
		Log_Error("[%s:%d] init aead operation failed 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	/* 2: set cache aad */
	ret = hsm_provider_aead_set_aad(actx);
	if (ret != 1) {
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	/* 3: encrypt/decrypt update */
	ret = hsm_provider_aead_update(actx, out, in, inl);
	if (ret < 0) {
		Log_Error("[%s:%d] update aead data failed 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
	}

err1:
	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Aead encrypt final
 *
 * @param[in] actx: The context of new cipher
 * @param[in] out: The value of output
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_aead_enc_final(hb_hsm_aead_ctx *actx, unsigned char *out)
{
	int ret;
	size_t outl;
	unsigned char final_out[AES_BLOCK_SIZE];

	/* encrypt and get tag */
	outl = AES_BLOCK_SIZE;
	ret = (int)hb_aead_encrypt_final(&actx->tee_ctx.context, NULL, 0, final_out, &outl);
	if (ret) {
		Log_Error("[%s:%d] aead encrypt final failed 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto aead_err;
	}

	memcpy(out, final_out, outl);

	ret = (int)hb_aead_get_tag(&actx->tee_ctx.context, actx->tag, actx->taglen);
	if (ret) {
		Log_Error("[%s:%d] get aead tag failed 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto aead_err;
	}

	ret = (int)outl;

aead_err:
	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Aead decrypt final
 *
 * @param[in] actx: The context of new cipher
 * @param[in] out: The value of output
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_aead_dec_final(hb_hsm_aead_ctx *actx, unsigned char *out)
{
	int ret;
	size_t outl = AES_BLOCK_SIZE;
	unsigned char final_out[AES_BLOCK_SIZE];

	outl = AES_BLOCK_SIZE;

	ret = (int)hb_aead_decrypt_final(&actx->tee_ctx.context, NULL, 0, final_out, &outl);
	if (ret) {
		Log_Error("[%s:%d] aead decrypt final failed 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	memcpy(out, final_out, outl);

	return (int)outl;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Aead final
 *
 * @param[in] actx: The context of new cipher
 * @param[in] out: The value of output
 * @param[in] in: The value of input
 * @param[in] inl: The length of input
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_aead_cipher_final(hb_hsm_aead_ctx *actx, unsigned char *out,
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
		Log_Error("[%s:%d] aead need set tag\n", __func__, __LINE__);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto aead_err;
	}

	/* if payloadlen = 0, no need to call EVP_EncryptUpdate, just call EVP_EncryptFinal_ex, so sneed to init opeartion */
	ret = hsm_provider_aead_init(actx);
	if (ret != 1) {
		Log_Error("[%s:%d] init aead operation failed 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto aead_err;
	}

	context = &actx->tee_ctx.context;
	tag = actx->tag;
	taglen = actx->taglen;

	/* encrypt: set tag length; decrypt: set tag length and buffer */
	res = hb_aead_set_tag(context, tag, taglen);
	if (res) {
		Log_Error("[%s:%d] aead set tag fail 0x%x\n", __func__, __LINE__, res);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto aead_err;
	}

	encrypt = actx->encrypt;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (!encrypt) {
		/* encrypt and get tag */
		ret = hsm_provider_aead_enc_final(actx, out);
		if (ret < 0) {
			Log_Error("[%s:%d] aead encrypt final fail 0x%x\n", __func__, __LINE__, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto aead_err;
		}
	} else {
		/* decrypt and verify tag */
		/* encrypt and get tag */
		ret = hsm_provider_aead_dec_final(actx, out);
		if (ret < 0) {
			Log_Error("[%s:%d] aead decrypt final fail 0x%x\n", __func__, __LINE__, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto aead_err;
		}
	}

aead_err:
	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Aead encrypt/decrypt update
 *
 * @param[in] vctx: The context of new cipher
 * @param[in] out: The value of output
 * @param[in] outl: The length of output
 * @param[in] outsize: The length of output
 * @param[in] in: The value of input
 * @param[in] inl: The length of input
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_cipher_update(void *vctx, unsigned char *out, size_t *outl,
                       size_t outsize, const unsigned char *in, size_t inl)
{
	int ret;
	hb_hsm_aead_ctx *actx;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_AEAD_CTX *ctx = (PROV_HSM_AEAD_CTX *)vctx;
    actx = &ctx->aead_ctx;

    /* ccm: set paylaod length */
	if (in == NULL && out == NULL) {
		actx->payloadlen = inl;
		actx->payloadlen_set = 1;
		ret = 1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto aead_err;
	}

	if (in != NULL) {
		if (out == NULL) {
			/* update cache aad data */
			ret = hsm_provider_aead_update_aad(actx, in, inl);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto aead_err;
		} else {
			ret = hsm_provider_aead_cipher_update(actx, out, in, inl);
			if (ret < 0) {
				Log_Error("[%s:%d] aead cipher upadte fail\n", __func__, __LINE__);
			}
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto aead_err;
		}
	} else {
		/* final */
		ret = hsm_provider_aead_cipher_final(actx, out, in, inl);
		if (ret < 0) {
			Log_Error("[%s:%d] aead cipher final fail\n", __func__, __LINE__);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto aead_err;
		}
	}

aead_err:
    if (ret < 0) {
        return 0;
    }
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    *outl = ret;

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Aead encrypt/decrypt final
 *
 * @param[in] actx:
 * @param[in] out: The value of output
 * @param[in] outl: The length of output
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_aead_cipher_final(hb_hsm_aead_ctx *actx, unsigned char *out, size_t *outl)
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
		Log_Error("[%s:%d] aead need set tag\n", __func__, __LINE__);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto aead_err;
	}

	/* if payloadlen = 0, no need to call EVP_EncryptUpdate, just call EVP_EncryptFinal_ex, so sneed to init opeartion */
	ret = hsm_provider_aead_init(actx);
	if (ret != 1) {
		Log_Error("[%s:%d] init aead operation failed 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto aead_err;
	}

	context = &actx->tee_ctx.context;
	tag = actx->tag;
	taglen = actx->taglen;

	/* encrypt: set tag length; decrypt: set tag length and buffer */
	res = hb_aead_set_tag(context, tag, taglen);
	if (res) {
		Log_Error("[%s:%d] aead set tag fail 0x%x\n", __func__, __LINE__, res);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto aead_err;
	}

	encrypt = actx->encrypt;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (!encrypt) {
		/* encrypt and get tag */
		ret = hsm_provider_aead_enc_final(actx, out);
		if (ret < 0) {
			Log_Error("[%s:%d] aead encrypt final fail 0x%x\n", __func__, __LINE__, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto aead_err;
		}
	} else {
		/* decrypt and verify tag */
		/* encrypt and get tag */
		ret = hsm_provider_aead_dec_final(actx, out);
		if (ret < 0) {
			Log_Error("[%s:%d] aead decrypt final fail 0x%x\n", __func__, __LINE__, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto aead_err;
		}
	}

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    *outl = ret;
aead_err:
	return ret;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Aead encrypt/decrypt final
 *
 * @param[in] vctx: The context of new cipher
 * @param[in] out: The value of output
 * @param[in] outl: The length of output
 * @param[in] outsize: The length of output
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_cipher_final(void *vctx, unsigned char *out, size_t *outl,
                      size_t outsize)
{
    hb_hsm_aead_ctx *actx;
    int ret;
    /* unsigned char final_out[AES_BLOCK_SIZE]; */
	/* int encrypt; */

	if (vctx == NULL) {
        Log_Error("[%s:%d] null parameter\n", __func__, __LINE__);
		return 0;
	}

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_AEAD_CTX *ctx = (PROV_HSM_AEAD_CTX *)vctx;
    actx = &ctx->aead_ctx;
    ret = hsm_aead_cipher_final(actx, out, outl);
    if (ret < 0) {
        Log_Error("[%s:%d] hsm aead cipher final failed\n", __func__, __LINE__);
        return 0;
    }
	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Generic get params
 *
 * @param[in] params: The input params
 * @param[in] md: The value of md
 * @param[in] flags: The value of flags
 * @param[in] kbits:The value of key bits
 * @param[in] blkbits: The value of block bits
 * @param[in] ivbits: The value of iv bits
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int ossl_cipher_generic_get_params(OSSL_PARAM params[], unsigned int md,
                                   uint64_t flags,
                                   size_t kbits, size_t blkbits, size_t ivbits)
{
    OSSL_PARAM *p;

    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_MODE);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_uint(p, md)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_AEAD);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    if (p != NULL && !OSSL_PARAM_set_int(p, (flags & PROV_CIPHER_FLAG_AEAD) != 0)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_CUSTOM_IV);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    if (p != NULL && !OSSL_PARAM_set_int(p, (flags & PROV_CIPHER_FLAG_CUSTOM_IV) != 0)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_CTS);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    if (p != NULL && !OSSL_PARAM_set_int(p, (flags & PROV_CIPHER_FLAG_CTS) != 0)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_TLS1_MULTIBLOCK);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    if (p != NULL && !OSSL_PARAM_set_int(p, (flags & PROV_CIPHER_FLAG_TLS1_MULTIBLOCK) != 0)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_HAS_RAND_KEY);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    if (p != NULL && !OSSL_PARAM_set_int(p, (flags & PROV_CIPHER_FLAG_RAND_KEY) != 0)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_KEYLEN);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_size_t(p, kbits / 8)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_BLOCK_SIZE);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_size_t(p, blkbits / 8)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_IVLEN);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_size_t(p, ivbits / 8)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get params
 *
 * @param[in] params: The input params
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ROV_FUNC_CIPHER_GET_PARAMS(name, md, kbits, blkbits, ivbits, flags)                             \
static OSSL_FUNC_cipher_get_params_fn hsm_cipher_##name##_get_params;                                   \
static int hsm_cipher_##name##_get_params(OSSL_PARAM params[])                                          \
{                                                                                                       \
    return ossl_cipher_generic_get_params(params, md, flags, kbits, blkbits, ivbits);                   \
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM cipher_known_gettable_ctx_params[] = {
    OSSL_PARAM_octet_string(OSSL_CIPHER_PARAM_AEAD_TLS1_AAD, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_CIPHER_PARAM_AEAD_TAG, NULL, 0),
    OSSL_PARAM_size_t(OSSL_CIPHER_PARAM_AEAD_TAGLEN, NULL),
    OSSL_PARAM_octet_string(OSSL_CIPHER_PARAM_UPDATED_IV, NULL, 0),
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ggettable ctx params
 *
 * @param[in] cctx: The context of new cipher
 * @param[in] provctx: The context of new cipher
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static const OSSL_PARAM *hsm_cipher_gettable_ctx_params(ossl_unused void *cctx,
                                                  ossl_unused void *provctx)
{
    return cipher_known_gettable_ctx_params;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get context params
 *
 * @param[in] vctx: The context of new cipher
 * @param[in] params: The output params
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int hsm_cipher_get_ctx_params(void *vctx, OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_AEAD_CTX *ctx = (PROV_HSM_AEAD_CTX *)vctx;
    hb_hsm_aead_ctx *actx;
    OSSL_PARAM *p;
    size_t sz;
    void *vp;

    actx = &ctx->aead_ctx;
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_AEAD_TLS1_AAD);
    if (p != NULL) {
        vp = actx->aad;
        sz = actx->aadlen;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_set_octet_ptr(p, &vp, sz)
            && !OSSL_PARAM_set_octet_string(p, &vp, sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
            return 0;
        }
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_AEAD_TAGLEN);
    if (p != NULL) {
        sz = actx->taglen;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_set_size_t(p, sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
            return 0;
        }
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_AEAD_TAG);
    if (p != NULL) {
        vp = actx->tag;
        sz = actx->taglen;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_set_octet_ptr(p, &vp, sz) && !OSSL_PARAM_set_octet_string(p, vp, sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
            return 0;
        }
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_UPDATED_IV);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_octet_string(p, actx->iv, actx->ivlen)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_IVLEN);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_size_t(p, actx->ivlen)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }

    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM cipher_known_settable_ctx_params[] = {
    OSSL_PARAM_size_t(OSSL_CIPHER_PARAM_KEYLEN, NULL),
    OSSL_PARAM_octet_string(OSSL_CIPHER_PARAM_IV, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_CIPHER_PARAM_AEAD_TAG, NULL, 0),
    OSSL_PARAM_octet_string(OSSL_CIPHER_PARAM_AEAD_TLS1_AAD, NULL, 0),
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Set table params
 *
 * @param[in] cctx: The context of new cipher
 * @param[in] provctx: The context of new cipher
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static const OSSL_PARAM *hsm_cipher_settable_ctx_params(ossl_unused void *cctx,
                                                  ossl_unused void *provctx)
{
    return cipher_known_settable_ctx_params;
}


/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Set context params
 *
 * @param[in] vctx: The context of new cipher
 * @param[in] params: The input params
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int hsm_cipher_set_ctx_params(void *vctx, const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_AEAD_CTX *ctx = (PROV_HSM_AEAD_CTX *)vctx;
    const OSSL_PARAM *p;
    hb_hsm_aead_ctx *actx;
    size_t max_len = 1024;
    void *vp = NULL;
    size_t sz = 0;

    if (params == NULL) {
        return 1;
    }

    actx = &ctx->aead_ctx;
    p = OSSL_PARAM_locate_const(params, OSSL_CIPHER_PARAM_KEYLEN);
    if (p != NULL) {
        size_t keylen;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_size_t(p, &keylen)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        ctx->keylen = keylen;
        actx->key_set = 1;
    }
    p = OSSL_PARAM_locate_const(params, OSSL_CIPHER_PARAM_IV);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
        memcpy(actx->iv, vp, sz);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
        actx->ivlen = sz;
        actx->iv_set = 1;
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_CIPHER_PARAM_AEAD_TAG);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
        memcpy(actx->tag, vp, sz);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
        actx->taglen = sz;
        actx->tag_set = 1;
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_CIPHER_PARAM_IVLEN);
    if (p != NULL) {
        size_t ivlen;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_size_t(p, &ivlen)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
        actx->ivlen = ivlen;
    }

    return 1;
}

/*-
 * Generic cipher functions for OSSL_PARAM gettables and settables
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM cipher_known_gettable_params[] = {
    OSSL_PARAM_size_t(OSSL_CIPHER_PARAM_KEYLEN, NULL),
    OSSL_PARAM_size_t(OSSL_CIPHER_PARAM_IVLEN, NULL),
    OSSL_PARAM_size_t(OSSL_CIPHER_PARAM_BLOCK_SIZE, NULL),
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get table params
 *
 * @param[in] provctx: The context of new cipher
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static const OSSL_PARAM *hsm_cipher_gettable_params(ossl_unused void *provctx)
{
    return cipher_known_gettable_params;
}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ROV_FUNC_CIPHER_AEAD(name)                                                      \
const OSSL_DISPATCH hsm_cipher_##name##_cipher_functions[] = {                          \
    { OSSL_FUNC_CIPHER_NEWCTX,                                                          \
      (void (*)(void)) hsm_cipher_newctx },                                             \
    { OSSL_FUNC_CIPHER_FREECTX, (void (*)(void)) hsm_cipher_freectx },                  \
    { OSSL_FUNC_CIPHER_DUPCTX, (void (*)(void)) hsm_cipher_dupctx },                    \
    { OSSL_FUNC_CIPHER_ENCRYPT_INIT, (void (*)(void)) hsm_cipher_##name##_einit },      \
    { OSSL_FUNC_CIPHER_DECRYPT_INIT, (void (*)(void)) hsm_cipher_##name##_dinit },      \
    { OSSL_FUNC_CIPHER_UPDATE, (void (*)(void))hsm_cipher_update },                     \
    { OSSL_FUNC_CIPHER_FINAL, (void (*)(void)) hsm_cipher_final },                      \
    { OSSL_FUNC_CIPHER_CIPHER, (void (*)(void)) hsm_cipher_cipher },                    \
    { OSSL_FUNC_CIPHER_GET_PARAMS, (void (*)(void)) hsm_cipher_##name##_get_params },   \
    { OSSL_FUNC_CIPHER_GETTABLE_PARAMS,                                                 \
        (void (*)(void)) hsm_cipher_gettable_params },                                  \
    { OSSL_FUNC_CIPHER_GET_CTX_PARAMS, (void (*)(void))hsm_cipher_get_ctx_params },     \
    { OSSL_FUNC_CIPHER_GETTABLE_CTX_PARAMS,                                             \
      (void (*)(void)) hsm_cipher_gettable_ctx_params },                                \
    { OSSL_FUNC_CIPHER_SET_CTX_PARAMS, (void (*)(void))hsm_cipher_set_ctx_params },     \
    { OSSL_FUNC_CIPHER_SETTABLE_CTX_PARAMS,                                             \
      (void (*)(void))hsm_cipher_settable_ctx_params },                                 \
    { 0, NULL }                                                                         \
};

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ROV_FUNC_CIPHER_AEAD_EINIT(name, nid)                                           \
static OSSL_FUNC_cipher_encrypt_init_fn hsm_cipher_##name##_einit;                      \
static int hsm_cipher_##name##_einit(void *vctx, const unsigned char *key,              \
                    size_t keylen, const unsigned char *iv, size_t ivlen,               \
                    const OSSL_PARAM params[])                                          \
{                                                                                       \
	hb_hsm_aead_ctx *actx;                                                              \
	int	ret;                                                                            \
                                                                                        \
	if (vctx == NULL) {                                                                 \
		Log_Error("[%s:%d] null parameter %p\n", __func__, __LINE__, vctx);             \
		return 0;                                                                       \
	}                                                                                   \
                                                                                        \
    keylen = HSM_KEYID_SIZE;                                                            \
    PROV_HSM_AEAD_CTX *ctx = (PROV_HSM_AEAD_CTX *)vctx;                                 \
    actx = &ctx->aead_ctx;                                                              \
                                                                                        \
    ret = hsm_cipher_init(actx, nid, key, keylen, iv, EN_MODE_ENCRYPT);                 \
	if (ret != 1) {                                                                     \
		Log_Error("[%s:%d] store key or iv fail\n", __func__, __LINE__);                \
		return 0;                                                                       \
	}                                                                                   \
                                                                                        \
	return 1;                                                                           \
}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ROV_FUNC_CIPHER_AEAD_DINIT(name, nid)                                           \
static OSSL_FUNC_cipher_decrypt_init_fn hsm_cipher_##name##_dinit;                      \
static int hsm_cipher_##name##_dinit(void *vctx, const unsigned char *key,              \
                    size_t keylen, const unsigned char *iv, size_t ivlen,               \
                    const OSSL_PARAM params[])                                          \
{                                                                                       \
	hb_hsm_aead_ctx *actx;                                                              \
	int	ret;                                                                            \
                                                                                        \
	if (vctx == NULL) {                                                                 \
		Log_Error("[%s:%d] null parameter %p\n", __func__, __LINE__, vctx);             \
		return 0;                                                                       \
	}                                                                                   \
                                                                                        \
    keylen = HSM_KEYID_SIZE;                                                            \
    PROV_HSM_AEAD_CTX *ctx = (PROV_HSM_AEAD_CTX *)vctx;                                 \
    actx = &ctx->aead_ctx;                                                              \
                                                                                        \
    ret = hsm_cipher_init(actx, nid, key, keylen, iv, EN_MODE_DECRYPT);                 \
	if (ret != 1) {                                                                     \
		Log_Error("[%s:%d] store key or iv fail\n", __func__, __LINE__);                \
		return 0;                                                                       \
	}                                                                                   \
                                                                                        \
	return 1;                                                                           \
}
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_EINIT(gcm128, NID_aes_128_gcm)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_DINIT(gcm128, NID_aes_128_gcm)
ROV_FUNC_CIPHER_GET_PARAMS(gcm128, EVP_CIPH_GCM_MODE, 64, 64, 64, HSM_AES_GCM_FLAGS)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_AEAD(gcm128)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_EINIT(gcm192, NID_aes_192_gcm)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_DINIT(gcm192, NID_aes_192_gcm)
ROV_FUNC_CIPHER_GET_PARAMS(gcm192, EVP_CIPH_GCM_MODE, 64, 64, 64, HSM_AES_GCM_FLAGS)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_AEAD(gcm192)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_EINIT(gcm256, NID_aes_256_gcm)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_DINIT(gcm256, NID_aes_256_gcm)
ROV_FUNC_CIPHER_GET_PARAMS(gcm256, EVP_CIPH_GCM_MODE, 64, 64, 64, HSM_AES_GCM_FLAGS)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_AEAD(gcm256)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_EINIT(ccm128, NID_aes_128_ccm)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_DINIT(ccm128, NID_aes_128_ccm)
ROV_FUNC_CIPHER_GET_PARAMS(ccm128, EVP_CIPH_CCM_MODE, 64, 64, 64, HSM_AES_CCM_FLAGS)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_AEAD(ccm128)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_EINIT(ccm192, NID_aes_192_ccm)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_DINIT(ccm192, NID_aes_192_ccm)
ROV_FUNC_CIPHER_GET_PARAMS(ccm192, EVP_CIPH_CCM_MODE, 64, 64, 64, HSM_AES_CCM_FLAGS)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_AEAD(ccm192)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_EINIT(ccm256, NID_aes_256_ccm)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_DINIT(ccm256, NID_aes_256_ccm)
ROV_FUNC_CIPHER_GET_PARAMS(ccm256, EVP_CIPH_CCM_MODE, 64, 64, 64, HSM_AES_CCM_FLAGS)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_AEAD(ccm256)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_EINIT(gcmsm4, NID_sm4_gcm)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_DINIT(gcmsm4, NID_sm4_gcm)
ROV_FUNC_CIPHER_GET_PARAMS(gcmsm4, EVP_CIPH_GCM_MODE, 64, 64, 64, HSM_AES_GCM_FLAGS)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_AEAD(gcmsm4)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_EINIT(ccmsm4, NID_sm4_ccm)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
ROV_FUNC_CIPHER_AEAD_DINIT(ccmsm4, NID_sm4_ccm)
ROV_FUNC_CIPHER_GET_PARAMS(ccmsm4, EVP_CIPH_CCM_MODE, 64, 64, 64, HSM_AES_CCM_FLAGS)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_AEAD(ccmsm4)
