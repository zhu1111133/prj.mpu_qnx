/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_cipher.h"

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Cipher init prepare
 *
 * @param[in] init_config: The config of init
 * @param[in] ciphertype: The cipher context
 * @param[in] keylen: The legnth of key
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
static int hsm_provider_cipher_init_prepare(hb_skcipher_config *init_config, int ciphertype, size_t *keylen)
{

    switch (ciphertype) {
    case NID_aes_128_cbc:
    case NID_aes_192_cbc:
    case NID_aes_256_cbc: {
        init_config->algo = TA_ALGO_AES_CBC;
        *keylen = HSM_KEYID_SIZE;
        break;
    }
    case NID_aes_128_ecb:
    case NID_aes_192_ecb:
    case NID_aes_256_ecb: {
        init_config->algo = TA_ALGO_AES_ECB;
        *keylen = HSM_KEYID_SIZE;
        break;
    }
    case NID_aes_128_ctr:
    case NID_aes_192_ctr:
    case NID_aes_256_ctr: {
        init_config->algo = TA_ALGO_AES_CTR;
        *keylen = HSM_KEYID_SIZE;
        break;
    }
    case NID_aes_128_cfb128:
    case NID_aes_192_cfb128:
    case NID_aes_256_cfb128: {
        init_config->algo = TA_ALGO_AES_CFB;
        *keylen = HSM_KEYID_SIZE;
        break;
    }
    case NID_aes_128_ofb128:
    case NID_aes_192_ofb128:
    case NID_aes_256_ofb128: {
        init_config->algo = TA_ALGO_AES_OFB;
        *keylen = HSM_KEYID_SIZE;
        break;
    }
    case NID_aes_128_xts:
    case NID_aes_256_xts: {
        init_config->algo = TA_ALGO_AES_XTS;
        *keylen = 2 * HSM_KEYID_SIZE;
        break;
    }
    case NID_sm4_cbc: {
        init_config->algo = TA_ALGO_SM4_CBC;
        *keylen = HSM_KEYID_SIZE;
        break;
    }
    case NID_sm4_ecb: {
        init_config->algo = TA_ALGO_SM4_ECB;
        *keylen = HSM_KEYID_SIZE;
        break;
    }
    case NID_sm4_ctr: {
        init_config->algo = TA_ALGO_SM4_CTR;
        *keylen = HSM_KEYID_SIZE;
        break;
    }
    case NID_sm4_cfb128: {
        init_config->algo = TA_ALGO_SM4_CFB;
        *keylen = HSM_KEYID_SIZE;
        break;
    }
    case NID_sm4_ofb128: {
        init_config->algo = TA_ALGO_SM4_OFB;
        *keylen = HSM_KEYID_SIZE;
        break;
    }
    case NID_sm4_xts: {
        init_config->algo = TA_ALGO_SM4_XTS;
        *keylen = 2 * HSM_KEYID_SIZE;
        break;
    }
    default:
        Log_Error("[%s:%d] unsupported cipher type %d\n", __func__, __LINE__, ciphertype);
        return 0;
    }

    return 1;
}

#define AES_BLOCK_MODE_FLAGS        \
        ((uint32_t)EVP_CIPH_FLAG_DEFAULT_ASN1 | \
        (uint32_t)EVP_CIPH_RAND_KEY)

#define AES_STREAM_MODE_FLAGS       \
        ((uint32_t)EVP_CIPH_FLAG_DEFAULT_ASN1 | \
        (uint32_t)EVP_CIPH_RAND_KEY         | \
        (uint32_t)EVP_CIPH_FLAG_CUSTOM_CIPHER)

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get skcipher param
 *
 * @param[in] nid: The nid of cipher
 * @param[in] iv_len: The length of iv
 * @param[in] flag: The value of falg
 * @param[in] aes_mode: The cipher mode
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
static int hsm_provider_get_skcipher_param(int nid, size_t *iv_len, unsigned long *flag, unsigned long *aes_mode)
{
    switch(nid) {
    case NID_aes_128_cbc:
    case NID_aes_192_cbc:
    case NID_aes_256_cbc:
    case NID_sm4_cbc: {
        *iv_len = AES_IV_LEN;
        *flag = (uint32_t)EVP_CIPH_CBC_MODE | AES_BLOCK_MODE_FLAGS;
        *aes_mode = (unsigned long)EVP_CIPH_CBC_MODE;
        break;
    }
    case NID_aes_128_ecb:
    case NID_aes_192_ecb:
    case NID_aes_256_ecb:
    case NID_sm4_ecb: {
        *iv_len = 0;
        *flag = (uint32_t)EVP_CIPH_ECB_MODE | AES_BLOCK_MODE_FLAGS;
        *aes_mode = (unsigned long)EVP_CIPH_ECB_MODE;
        break;
    }
    case NID_aes_128_ctr:
    case NID_aes_192_ctr:
    case NID_aes_256_ctr:
    case NID_sm4_ctr: {
        *iv_len = AES_IV_LEN;
        *flag = (uint32_t)EVP_CIPH_CTR_MODE | AES_STREAM_MODE_FLAGS;
        *aes_mode = (unsigned long)EVP_CIPH_CTR_MODE;
        break;
    }
    case NID_aes_128_cfb128:
    case NID_aes_192_cfb128:
    case NID_aes_256_cfb128:
    case NID_sm4_cfb128: {
        *iv_len = AES_IV_LEN;
        *flag = (uint32_t)EVP_CIPH_CFB_MODE | AES_STREAM_MODE_FLAGS;
        *aes_mode = (unsigned long)EVP_CIPH_CFB_MODE;
        break;
    }
    case NID_aes_128_ofb128:
    case NID_aes_192_ofb128:
    case NID_aes_256_ofb128:
    case NID_sm4_ofb128: {
        *iv_len = AES_IV_LEN;
        *flag = (uint32_t)EVP_CIPH_OFB_MODE | AES_STREAM_MODE_FLAGS;
        *aes_mode = (unsigned long)EVP_CIPH_OFB_MODE;
        break;
    }
    case NID_aes_128_xts:
    case NID_aes_256_xts:
    case NID_sm4_xts: {
        *iv_len = AES_IV_LEN;
        *flag = (uint32_t)EVP_CIPH_XTS_MODE | AES_STREAM_MODE_FLAGS | (uint32_t)EVP_CIPH_CUSTOM_IV;
        *aes_mode = (unsigned long)EVP_CIPH_XTS_MODE;
        break;
    }
    default:
        return 0;
    }

    return 1;
}

static OSSL_FUNC_cipher_newctx_fn hsm_cipher_newctx;
/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc cipher new context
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
static void *hsm_cipher_newctx(void *provctx)
{
    void *tmp;
    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    tmp = OPENSSL_zalloc(sizeof(PROV_HSM_CIPHER_CTX));
    if (NULL != tmp) {
        memset(tmp, 0, sizeof(PROV_HSM_CIPHER_CTX));
    }

    return tmp;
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
    PROV_HSM_CIPHER_CTX *srcctx = (PROV_HSM_CIPHER_CTX *)provctx;
    PROV_HSM_CIPHER_CTX* dstctx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    dstctx = OPENSSL_zalloc(sizeof(*srcctx));
    if (dstctx == NULL) {
        return NULL;
    }
    memcpy(dstctx, srcctx, sizeof(*srcctx));

    return dstctx;
}

static OSSL_FUNC_cipher_freectx_fn hsm_cipher_freectx;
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
    OPENSSL_free(vctx);
}

static OSSL_FUNC_cipher_cipher_fn hsm_cipher_cipher;
static int hsm_cipher_cipher(void *vctx, unsigned char *out, size_t *outl,
                       size_t outsize, const unsigned char *in, size_t inl)
{
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Cipher stream update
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
static int hsm_provider_do_stream_update(hb_hsm_ctx *actx, unsigned char *out,
                            const unsigned char *in, size_t inl)
{
    TEEC_Result ret;
    size_t outl = 0U;
    size_t block_size = AES_BLOCK_SIZE; /* aes/sm4 block size 16 */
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
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        outl = remain_len + 16;
        ret = hb_skcipher_update(&actx->context, in, remain_len, remain_out, &outl);
        if (ret)  {
            return -1;
        }
        memcpy(out, remain_out, outl);
        return_len += outl;
    }

    return (int)return_len;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Cipher stream update
 *
 * @param[in] ctx: The context of new cipher
 * @param[out] out: The value of output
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
static int hsm_provider_do_stream_cipher(PROV_HSM_CIPHER_CTX *ctx, unsigned char *out,
                            const unsigned char *in, size_t inl)
{
    TEEC_Result ret;
    size_t outl;
    unsigned char final_out[2 * AES_BLOCK_SIZE];
    hb_hsm_ctx *actx = NULL;

    if (ctx == NULL || out == NULL) {
        Log_Error("[%s:%d] check null parameter ctx:%p, out:%p\n", __func__, __LINE__, actx, out);
        return -1;
    }
    actx = &ctx->actx;

    if (in != NULL) {
        return hsm_provider_do_stream_update(actx, out, in, inl);
    } else {
        outl = 2 * AES_BLOCK_SIZE;
        ret = hb_skcipher_final(&actx->context, NULL, 0, final_out, &outl);
        if (ret)  {
            Log_Error("[%s:%d] en/decryption final failed with 0x%x\n", __func__, __LINE__, ret);
            return -1;
        }
        memcpy(out, final_out, outl);
    }

    /* if flag is EVP_CIPH_FLAG_CUSTOM_CIPHER, the return value means out length */

    return (int)outl;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Cipher block update
 *
 * @param[in] ctx: The context of new cipher
 * @param[out] out: The value of output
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
static int hsm_provider_do_block_cipher(PROV_HSM_CIPHER_CTX *ctx, unsigned char *out,
                            const unsigned char *in, size_t inl)
{
    TEEC_Result ret;
    size_t outl;
    hb_hsm_ctx *actx = NULL;

    if (ctx == NULL || in == NULL || out == NULL) {
        Log_Error("[%s:%d] check null parameter ctx:%p, in:%p, out:%p\n",
                __func__, __LINE__, actx, in, out);
        return -1;
    }

    actx = &ctx->actx;
    outl = inl;

    ret = hb_skcipher_update(&actx->context, in, inl, out, &outl);
    if (ret)  {
        Log_Error("[%s:%d] en/decryption of buffer len %ld failed with 0x%x\n",
                __func__, __LINE__, inl, ret);
        return -1;
    }

    return (int)outl;
}

static OSSL_FUNC_cipher_cipher_fn hsm_cipher_update;
/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Cipher update
 *
 * @param[in] vctx: The context of new cipher
 * @param[in] out: The value of output
 * @param[in] outl: The length of output
 * @param[in] outsize: The length of output
 * @param[in] in: The value of input
 * @param[in] inl: The length of input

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

    if (vctx == NULL || out == NULL) {
        Log_Error("[%s:%d] check null parameter ctx:%p, out:%p\n", __func__, __LINE__, vctx, out);
        return 0;
    }

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_CIPHER_CTX *ctx = (PROV_HSM_CIPHER_CTX *)vctx;

    if (HSM_CRYPTO_CTX_FLAG_INIT_DONE != ctx->actx.flag) {
        ctx->init_config.iv = ctx->iv;
        ctx->init_config.key = ctx->key;
        ret = (int)hb_skcipher_init(&ctx->actx.context, &ctx->init_config);
        if (ret) {
            Log_Error("[%s:%d] init cipher algo %d failed 0x%x\n",
                    __func__, __LINE__, ctx->init_config.algo, ret);
            return -1;
        }
        ctx->actx.flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (1 == ctx->stream) {
        ret = hsm_provider_do_stream_cipher(ctx, out, in, inl);
    } else {
        ret = hsm_provider_do_block_cipher(ctx, out, in, inl);
    }

    if (ret < 0) {
        return -1;
    }

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    *outl = ret;

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Cbc ecb stream update
 *
 * @param[in] ctx: Init cipher context
 * @param[in] out: The length of output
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
static int hsm_provider_cbc_ecb_do_stream_update(PROV_HSM_CIPHER_CTX *ctx, unsigned char *out,
                            const unsigned char *in, size_t inl)
{
    TEEC_Result ret;
    size_t outl = 0U;
    size_t block_size = AES_BLOCK_SIZE; /* aes/sm4 block size 16 */
    size_t return_len = 0U;
    size_t in_remain_len = 0U;
    size_t update_block_align_len = 0U;
    hb_hsm_ctx *actx = NULL;
    size_t total_len = 0;
    size_t process_len = 0;
    unsigned char *buffer = NULL;
    unsigned char *tmpbuffer = NULL;

    actx = &ctx->actx;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (EN_MODE_DECRYPT == ctx->mode) {
        total_len = ctx->remain_len + inl;
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        process_len = (total_len > block_size) ? (total_len - block_size) : 0;
    } else {
        total_len = ctx->remain_len + inl;
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        process_len = (total_len >= block_size) ? total_len : 0;
    }

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    buffer = OPENSSL_malloc(total_len);
    if (NULL == buffer) {
        Log_Error("[%s:%d] update init buffer failed\n", __func__, __LINE__);
        return -1;
    }
    tmpbuffer = buffer;
    memcpy(buffer, ctx->remain, ctx->remain_len);
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    memcpy(buffer + ctx->remain_len, in, inl);

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (process_len == 0) {
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto save_remain;
    }

    in_remain_len = process_len % block_size;
    update_block_align_len = process_len - in_remain_len;

    /* first update */
    if (update_block_align_len != 0U) {
        outl = update_block_align_len;
        ret = hb_skcipher_update(&actx->context, buffer, update_block_align_len, out, &outl);
        if (ret)  {
            return -1;
        }

        return_len += outl;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        buffer += update_block_align_len;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        out += outl;
    }

save_remain: {
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    const unsigned char *last_block = tmpbuffer + return_len;
    size_t remain = total_len - return_len;
    //coverity[misra_c_2012_rule_21_18_violation:SUPPRESS], ## violation reason SYSSW_V_21.18_01
    memcpy(ctx->remain, last_block, remain);
    ctx->remain_len = remain;

    if (NULL != tmpbuffer) {
        OPENSSL_free(tmpbuffer);
        tmpbuffer = NULL;
    }
    return (int)return_len;
}
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Cbc ecb stream update
 *
 * @param[in] ctx: Init cipher context
 * @param[in] out: The length of output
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
static int hsm_provider_cbc_ecb_do_stream_cipher(PROV_HSM_CIPHER_CTX *ctx, unsigned char *out,
                            const unsigned char *in, size_t inl)
{
    TEEC_Result ret;
    size_t outl;
    unsigned char final_out[2 * AES_BLOCK_SIZE];
    hb_hsm_ctx *actx = NULL;

    if (ctx == NULL || out == NULL) {
        Log_Error("[%s:%d] check null parameter ctx:%p, out:%p\n",
                __func__, __LINE__, actx, out);
        return -1;
    }
    actx = &ctx->actx;

    if (in != NULL) {
        return hsm_provider_cbc_ecb_do_stream_update(ctx, out, in, inl);
    } else {
        outl = 2 * AES_BLOCK_SIZE;
        ret = hb_skcipher_final(&actx->context, NULL, 0, final_out, &outl);
        if (ret)  {
            Log_Error("[%s:%d] en/decryption final failed with 0x%x\n", __func__, __LINE__, ret);
            return -1;
        }
        memcpy(out, final_out, outl);
    }

    /* if flag is EVP_CIPH_FLAG_CUSTOM_CIPHER, the return value means out length */

    return (int)outl;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Cbc ecb block update
 *
 * @param[in] ctx: Init cipher context
 * @param[in] out: The length of output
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
static int hsm_provider_cbc_ecb_do_block_cipher(PROV_HSM_CIPHER_CTX *ctx, unsigned char *out,
                            const unsigned char *in, size_t inl)
{
    TEEC_Result ret;
    size_t outl;
    hb_hsm_ctx *actx = NULL;
    unsigned char *in_buffer = NULL;
    size_t inl_buffer = 0;
    int padding = 0;

    if (ctx == NULL || in == NULL || out == NULL) {
        Log_Error("[%s:%d] check null parameter ctx:%p, in:%p, out:%p\n",
                __func__, __LINE__, actx, in, out);
        return -1;
    }

    actx = &ctx->actx;

    if (ctx->pad) {
        if (EN_MODE_ENCRYPT == ctx->mode) {
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            padding = AES_BLOCK_SIZE - (inl % AES_BLOCK_SIZE);
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            inl_buffer = inl + padding;
            //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
            in_buffer = OPENSSL_malloc(inl_buffer);
            memcpy(in_buffer, in, inl);
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            memset(in_buffer + inl, padding, padding);
        } else {
            inl_buffer = inl;
            //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
            in_buffer = OPENSSL_malloc(inl_buffer);
            memcpy(in_buffer, in, inl);
        }
    } else {
        inl_buffer = inl;
        //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        in_buffer = OPENSSL_malloc(inl_buffer);
        memcpy(in_buffer, in, inl);
    }
    outl = inl_buffer;

    ret = hb_skcipher_update(&actx->context, in_buffer, inl_buffer, out, &outl);
    if (ret)  {
        Log_Error("[%s:%d] en/decryption of buffer len %ld failed with 0x%x\n",
                __func__, __LINE__, inl, ret);
        return -1;
    }

    if (ctx->pad) {
        if (EN_MODE_DECRYPT == ctx->mode) {
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            padding = out[outl - 1];
            if (padding > AES_BLOCK_SIZE) {
                Log_Error("[%s:%d] Invalid padding\n", __func__, __LINE__);
                return -1;
            }
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            outl -= padding;
        }
    }

    if (NULL != in_buffer) {
        OPENSSL_free(in_buffer);
    }

    return (int)outl;
}


static OSSL_FUNC_cipher_cipher_fn hsm_cipher_cbc_ecb_update;
/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Cipher cbc/ecb update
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
static int hsm_cipher_cbc_ecb_update(void *vctx, unsigned char *out, size_t *outl,
                       size_t outsize, const unsigned char *in, size_t inl)
{
    int ret;

    if (vctx == NULL || out == NULL) {
        Log_Error("[%s:%d] check null parameter ctx:%p, out:%p\n",
                __func__, __LINE__, vctx, out);
        return 0;
    }

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_CIPHER_CTX *ctx = (PROV_HSM_CIPHER_CTX *)vctx;

    if (HSM_CRYPTO_CTX_FLAG_INIT_DONE != ctx->actx.flag) {
        ctx->init_config.iv = ctx->iv;
        ctx->init_config.key = ctx->key;
        ret = (int)hb_skcipher_init(&ctx->actx.context, &ctx->init_config);
        if (ret) {
            Log_Error("[%s:%d] init cipher algo %d failed 0x%x\n",
                    __func__, __LINE__, ctx->init_config.algo, ret);
            return -1;
        }
        ctx->actx.flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (1 == ctx->stream) {
        ret = hsm_provider_cbc_ecb_do_stream_cipher(ctx, out, in, inl);
    } else {
        ret = hsm_provider_cbc_ecb_do_block_cipher(ctx, out, in, inl);
    }

    if (ret < 0) {
        return -1;
    }

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    *outl = ret;

    return 1;
}

static OSSL_FUNC_cipher_final_fn hsm_cipher_final;
/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Cipher final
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
    hb_hsm_ctx *actx;
    TEEC_Result ret;
    unsigned char final_out[2 * AES_BLOCK_SIZE];

    if (vctx == NULL) {
        Log_Error("[%s:%d] null parameter\n", __func__, __LINE__);
        return 0;
    }

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_CIPHER_CTX *ctx = (PROV_HSM_CIPHER_CTX *)vctx;
    actx = &ctx->actx;

    /* block cipher final operation */
    *outl = 2 * AES_BLOCK_SIZE;
    ret = hb_skcipher_final(&actx->context, NULL, 0, final_out, outl);
    if (ret)  {
        Log_Error("[%s:%d] en/decryption final failed with 0x%x\n",
                __func__, __LINE__, ret);
        return -1;
    }

    memcpy(out, final_out, *outl);

    hb_skcipher_destroy(&actx->context);
    actx->flag = 0;

    return 1;
}

static OSSL_FUNC_cipher_final_fn hsm_cipher_cbc_ecb_final;
/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Cipher ecb/cbc final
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int hsm_cipher_cbc_ecb_final(void *vctx, unsigned char *out, size_t *outl,
                      size_t outsize)
{
    hb_hsm_ctx *actx;
    int ret;
    unsigned char final_out[AES_BLOCK_SIZE];
    size_t tmplen;
    int padding;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_CIPHER_CTX *ctx = (PROV_HSM_CIPHER_CTX *)vctx;

    if (vctx == NULL) {
        Log_Error("[%s:%d] null parameter\n", __func__, __LINE__);
        return 0;
    }

    *outl = 0;
    actx = &ctx->actx;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (1 == ctx->stream) {
        //coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
        if (EN_MODE_DECRYPT == ctx->mode) {
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            if(ctx->remain_len != AES_BLOCK_SIZE) {
                Log_Error("[%s:%d] Error: final called but last block is not full\n", __func__, __LINE__);
                hb_skcipher_destroy(&actx->context);
                actx->flag = 0;
                return -1;
            }

            tmplen = AES_BLOCK_SIZE;
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            ret = hb_skcipher_update(&actx->context, ctx->remain, ctx->remain_len, final_out, &tmplen);
            if (ret)  {
                Log_Error("[%s:%d] decryption of buffer update len %ld failed with 0x%x\n",
                        __func__, __LINE__, ctx->remain_len, ret);
                hb_skcipher_destroy(&actx->context);
                return -1;
            }
            if (ctx->pad) {
                //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
                int pad = final_out[AES_BLOCK_SIZE - 1];
                if (pad < 1 || pad > AES_BLOCK_SIZE) {
                    Log_Error("[%s:%d] Invalid padding value: %d\n", __func__, __LINE__, pad);
					hb_skcipher_destroy(&actx->context);
                    return 0;
                }

                for (int i = 0; i < pad; i++) {
                    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
                    if (final_out[AES_BLOCK_SIZE - 1 - i] != pad) {
                        Log_Error("[%s:%d] Padding check failed\n", __func__, __LINE__);
						hb_skcipher_destroy(&actx->context);
                        return 0;
                    }
                }

                //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
                *outl = tmplen - pad;
            } else {
                *outl = tmplen;
            }
            memcpy(out, final_out, *outl);
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        } else if (EN_MODE_ENCRYPT == ctx->mode && ctx->pad) {
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            padding = AES_BLOCK_SIZE - (ctx->remain_len % AES_BLOCK_SIZE);
            memcpy(final_out, ctx->remain, ctx->remain_len);
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            memset(final_out + ctx->remain_len, padding, padding);
            tmplen = AES_BLOCK_SIZE;
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            ret = hb_skcipher_update(&actx->context, final_out, AES_BLOCK_SIZE, out, &tmplen);
            if (ret)  {
                Log_Error("[%s:%d] decryption of buffer update len %ld failed with 0x%x\n",
                        __func__, __LINE__, ctx->remain_len, ret);
                return -1;
            }
            *outl = tmplen;
        }
    } else {
        /* do nothing */
    }
    /* block cipher final operation */
    tmplen = 2 * AES_BLOCK_SIZE;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    ret = hb_skcipher_final(&actx->context, NULL, 0, final_out, &tmplen);
    if (ret)  {
        Log_Error("[%s:%d] en/decryption final failed with 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }

    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    memcpy(out + *outl, final_out, tmplen);
    *outl += tmplen;

    hb_skcipher_destroy(&actx->context);
    actx->flag = 0;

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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int hsm_get_params(OSSL_PARAM params[], unsigned int md,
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
    return hsm_get_params(params, md, flags, kbits, blkbits, ivbits);                                   \
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM cipher_known_gettable_ctx_params[] = {
    OSSL_PARAM_size_t(OSSL_CIPHER_PARAM_KEYLEN, NULL),
    OSSL_PARAM_size_t(OSSL_CIPHER_PARAM_IVLEN, NULL),
    OSSL_PARAM_uint(OSSL_CIPHER_PARAM_PADDING, NULL),
    OSSL_PARAM_size_t(OSSL_HSM_CIPHER_STREAM, NULL),
    OSSL_PARAM_octet_string(OSSL_CIPHER_PARAM_UPDATED_IV, NULL, 0),
    OSSL_PARAM_END
};

static OSSL_FUNC_cipher_gettable_ctx_params_fn hsm_cipher_gettable_ctx_params;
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

static OSSL_FUNC_cipher_get_ctx_params_fn hsm_cipher_get_ctx_params;
static int hsm_cipher_get_ctx_params(void *vctx, OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_CIPHER_CTX *ctx = (PROV_HSM_CIPHER_CTX *)vctx;
    OSSL_PARAM *p;

    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_IVLEN);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_size_t(p, ctx->ivlen)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_PADDING);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_uint(p, ctx->pad)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_KEYLEN);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_size_t(p, ctx->keylen)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_CIPHER_PARAM_UPDATED_IV);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_octet_string(p, ctx->iv, ctx->ivlen)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
        return 0;
    }

    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM cipher_known_settable_ctx_params[] = {
    OSSL_PARAM_size_t(OSSL_CIPHER_PARAM_KEYLEN, NULL),
    OSSL_PARAM_octet_string(OSSL_CIPHER_PARAM_IV, NULL, 0),
    OSSL_PARAM_uint(OSSL_CIPHER_PARAM_PADDING, NULL),
    OSSL_PARAM_size_t(OSSL_HSM_CIPHER_STREAM, NULL),
    OSSL_PARAM_END
};

static OSSL_FUNC_cipher_settable_ctx_params_fn hsm_cipher_settable_ctx_params;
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


static OSSL_FUNC_cipher_set_ctx_params_fn hsm_cipher_set_ctx_params;
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int hsm_cipher_set_ctx_params(void *vctx, const OSSL_PARAM params[])
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_CIPHER_CTX *ctx = (PROV_HSM_CIPHER_CTX *)vctx;
    const OSSL_PARAM *p;
    size_t max_len = 1024;
    size_t sz = 0;
    void *vp = NULL;

    if (params == NULL) {
        return 1;
    }

    p = OSSL_PARAM_locate_const(params, OSSL_CIPHER_PARAM_PADDING);
    if (p != NULL) {
        unsigned int pad;

        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_uint(p, &pad)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        ctx->pad = pad ? 1 : 0;
    }

    p = OSSL_PARAM_locate_const(params, OSSL_CIPHER_PARAM_KEYLEN);
    if (p != NULL) {
        size_t keylen;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_size_t(p, &keylen)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        ctx->keylen = keylen;
    }
    p = OSSL_PARAM_locate_const(params, OSSL_CIPHER_PARAM_IV);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (p != NULL && p->data != NULL && p->data_size != 0) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_octet_string(p, &vp, max_len, &sz)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0;
        }
        ctx->ivlen = sz;
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
        memcpy(ctx->iv, vp, sz);
        ctx->iv_set = 1;
        free_vp(&vp);
    }
    p = OSSL_PARAM_locate_const(params, OSSL_HSM_CIPHER_STREAM);
    if (p != NULL) {
        size_t stream;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!OSSL_PARAM_get_size_t(p, &stream)) {
            ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_GET_PARAMETER);
            return 0    ;
        }
        ctx->stream = stream;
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
        ctx->ivlen = ivlen;
    }

    return 1;
}

/*-
 * Generic cipher functions for OSSL_PARAM gettables and settables
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM cipher_known_gettable_params[] = {
    OSSL_PARAM_uint(OSSL_CIPHER_PARAM_MODE, NULL),
    OSSL_PARAM_size_t(OSSL_CIPHER_PARAM_KEYLEN, NULL),
    OSSL_PARAM_size_t(OSSL_CIPHER_PARAM_IVLEN, NULL),
    OSSL_PARAM_size_t(OSSL_HSM_CIPHER_STREAM, NULL),
    OSSL_PARAM_END
};

static OSSL_FUNC_cipher_gettable_params_fn hsm_cipher_gettable_params;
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
#define ROV_FUNC_CIPHER_CIPHER(name)                                                    \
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

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Cipher init
 *
 * @param[in] vctx: The context of new cipher
 * @param[in] ciphertype: The cipher context
 * @param[in] key: The value of key
 * @param[in] iv: The value of iv
 * @param[in] encrypt: encrypt/decrypt update
 *
 * @retval 1: success* @retval others: fail
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int hsm_cipher_init(void *vctx, int ciphertype, const unsigned char *key, const unsigned char *iv, uint32_t encrypt)
{
    int ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_CIPHER_CTX *ctx = (PROV_HSM_CIPHER_CTX *)vctx;
    ctx->mode = encrypt;
    ctx->stream = 1;

    ret = hsm_provider_get_skcipher_param(ciphertype, &ctx->ivlen, &ctx->flag, &ctx->aes_mode);
    if (ret != 1) {
        Log_Error("[%s:%d] get skcipher param fail\n", __func__, __LINE__);
        return 0;
    }

    ret = hsm_provider_cipher_init_prepare(&ctx->init_config, ciphertype, &ctx->keylen);
    if (ret != 1) {
        Log_Error("[%s:%d] symmetric cipher init prepare fail\n", __func__, __LINE__);
        return 0;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (NULL != iv && 0 != ctx->ivlen) {
        memcpy(ctx->iv, iv, ctx->ivlen);
    }
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    ctx->init_config.ivlen = ctx->ivlen;
    ctx->init_config.mode = encrypt;
    if (NULL != key) {
        memcpy(ctx->key, key, ctx->keylen);
    }
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    ctx->init_config.keylen = ctx->keylen;

    return 1;
}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ROV_FUNC_CIPHER_CIPHER_EINIT(name, nid)                             \
static OSSL_FUNC_cipher_encrypt_init_fn hsm_cipher_##name##_einit;          \
static int hsm_cipher_##name##_einit(void *vctx, const unsigned char *key,  \
                    size_t keylen, const unsigned char *iv, size_t ivlen,   \
                    const OSSL_PARAM params[])                              \
{                                                                           \
    int ciphertype;                                                         \
    int ret;                                                                \
                                                                            \
    if (vctx == NULL) {                                                     \
        Log_Error("[%s:%d] null parameter %p\n", __func__, __LINE__, vctx); \
        return 0;                                                           \
    }                                                                       \
                                                                            \
    ciphertype = nid;                                                       \
    ret = hsm_cipher_init(vctx, ciphertype, key, iv, EN_MODE_ENCRYPT);      \
    if (ret != 1) {                                                         \
        Log_Error("[%s:%d] cipher init fail\n", __func__, __LINE__);        \
        return 0;                                                           \
    }                                                                       \
                                                                            \
    return 1;                                                               \
}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ROV_FUNC_CIPHER_CIPHER_DINIT(name, nid)                                 \
static OSSL_FUNC_cipher_decrypt_init_fn hsm_cipher_##name##_dinit;              \
static int hsm_cipher_##name##_dinit(void *vctx, const unsigned char *key,      \
                    size_t keylen, const unsigned char *iv, size_t ivlen,       \
                    const OSSL_PARAM params[])                                  \
{                                                                               \
    int ciphertype;                                                             \
    int ret;                                                                    \
                                                                                \
    if (vctx == NULL) {                                                         \
        Log_Error("[%s:%d] null parameter %p\n", __func__, __LINE__, vctx);     \
        return 0;                                                               \
    }                                                                           \
                                                                                \
    ciphertype = nid;                                                           \
    ret = hsm_cipher_init(vctx, ciphertype, key, iv, EN_MODE_DECRYPT);          \
    if (ret != 1) {                                                             \
        Log_Error("[%s:%d] cipher init fail\n", __func__, __LINE__);            \
        return 0;                                                               \
    }                                                                           \
                                                                                \
    return 1;                                                                   \
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_EINIT(cbc, NID_aes_128_cbc)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_DINIT(cbc, NID_aes_128_cbc)
ROV_FUNC_CIPHER_GET_PARAMS(cbc, EVP_CIPH_CBC_MODE, 64, 64, 64,
        (uint32_t)EVP_CIPH_CBC_MODE | AES_BLOCK_MODE_FLAGS)
const OSSL_DISPATCH hsm_cipher_cbc_cipher_functions[] = {
    { OSSL_FUNC_CIPHER_NEWCTX,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void)) hsm_cipher_newctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_FREECTX, (void (*)(void)) hsm_cipher_freectx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_DUPCTX, (void (*)(void)) hsm_cipher_dupctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_ENCRYPT_INIT, (void (*)(void)) hsm_cipher_cbc_einit },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_DECRYPT_INIT, (void (*)(void)) hsm_cipher_cbc_dinit },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_UPDATE, (void (*)(void))hsm_cipher_cbc_ecb_update },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_FINAL, (void (*)(void)) hsm_cipher_cbc_ecb_final },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_CIPHER, (void (*)(void)) hsm_cipher_cipher },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_GET_PARAMS, (void (*)(void)) hsm_cipher_cbc_get_params },
    { OSSL_FUNC_CIPHER_GETTABLE_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
        (void (*)(void)) hsm_cipher_gettable_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_GET_CTX_PARAMS, (void (*)(void))hsm_cipher_get_ctx_params },
    { OSSL_FUNC_CIPHER_GETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void)) hsm_cipher_gettable_ctx_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_SET_CTX_PARAMS, (void (*)(void))hsm_cipher_set_ctx_params },
    { OSSL_FUNC_CIPHER_SETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))hsm_cipher_settable_ctx_params },
    { 0, NULL }
};

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_EINIT(ecb, NID_aes_128_ecb)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_DINIT(ecb, NID_aes_128_ecb)
ROV_FUNC_CIPHER_GET_PARAMS(ecb, EVP_CIPH_ECB_MODE, 64, 64, 64,
        (uint32_t)EVP_CIPH_ECB_MODE | AES_BLOCK_MODE_FLAGS)
const OSSL_DISPATCH hsm_cipher_ecb_cipher_functions[] = {
    { OSSL_FUNC_CIPHER_NEWCTX,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void)) hsm_cipher_newctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_FREECTX, (void (*)(void)) hsm_cipher_freectx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_DUPCTX, (void (*)(void)) hsm_cipher_dupctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_ENCRYPT_INIT, (void (*)(void)) hsm_cipher_ecb_einit },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_DECRYPT_INIT, (void (*)(void)) hsm_cipher_ecb_dinit },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_UPDATE, (void (*)(void))hsm_cipher_cbc_ecb_update },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_FINAL, (void (*)(void)) hsm_cipher_cbc_ecb_final },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_CIPHER, (void (*)(void)) hsm_cipher_cipher },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_GET_PARAMS, (void (*)(void)) hsm_cipher_ecb_get_params },
    { OSSL_FUNC_CIPHER_GETTABLE_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
        (void (*)(void)) hsm_cipher_gettable_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_GET_CTX_PARAMS, (void (*)(void))hsm_cipher_get_ctx_params },
    { OSSL_FUNC_CIPHER_GETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void)) hsm_cipher_gettable_ctx_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_SET_CTX_PARAMS, (void (*)(void))hsm_cipher_set_ctx_params },
    { OSSL_FUNC_CIPHER_SETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))hsm_cipher_settable_ctx_params },
    { 0, NULL }
};

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_EINIT(ctr, NID_aes_128_ctr)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_DINIT(ctr, NID_aes_128_ctr)
ROV_FUNC_CIPHER_GET_PARAMS(ctr, EVP_CIPH_CTR_MODE, 64, 64, 64,
        (uint32_t)EVP_CIPH_CTR_MODE | AES_STREAM_MODE_FLAGS)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_CIPHER(ctr)

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_EINIT(cfb, NID_aes_128_cfb128)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_DINIT(cfb, NID_aes_128_cfb128)
ROV_FUNC_CIPHER_GET_PARAMS(cfb, EVP_CIPH_CFB_MODE, 64, 64, 64,
        (uint32_t)EVP_CIPH_CFB_MODE | AES_STREAM_MODE_FLAGS)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_CIPHER(cfb)

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_EINIT(ofb, NID_aes_128_ofb128)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_DINIT(ofb, NID_aes_128_ofb128)
ROV_FUNC_CIPHER_GET_PARAMS(ofb, EVP_CIPH_OFB_MODE, 64, 64, 64,
        (uint32_t)EVP_CIPH_OFB_MODE | AES_STREAM_MODE_FLAGS)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_CIPHER(ofb)

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_EINIT(xts, NID_aes_128_xts)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_DINIT(xts, NID_aes_128_xts)
ROV_FUNC_CIPHER_GET_PARAMS(xts, EVP_CIPH_XTS_MODE, 64, 64, 64,
        (uint32_t)EVP_CIPH_XTS_MODE | AES_STREAM_MODE_FLAGS | (uint32_t)EVP_CIPH_CUSTOM_IV)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_CIPHER(xts)

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_EINIT(cbcsm4, NID_sm4_cbc)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_DINIT(cbcsm4, NID_sm4_cbc)
ROV_FUNC_CIPHER_GET_PARAMS(cbcsm4, EVP_CIPH_CBC_MODE, 64, 64, 64,
        (uint32_t)EVP_CIPH_CBC_MODE | AES_BLOCK_MODE_FLAGS)
const OSSL_DISPATCH hsm_cipher_cbcsm4_cipher_functions[] = {
    { OSSL_FUNC_CIPHER_NEWCTX,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void)) hsm_cipher_newctx },
    { OSSL_FUNC_CIPHER_FREECTX, (void (*)(void)) hsm_cipher_freectx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_DUPCTX, (void (*)(void)) hsm_cipher_dupctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_ENCRYPT_INIT, (void (*)(void)) hsm_cipher_cbcsm4_einit },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_DECRYPT_INIT, (void (*)(void)) hsm_cipher_cbcsm4_dinit },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_UPDATE, (void (*)(void))hsm_cipher_cbc_ecb_update },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_FINAL, (void (*)(void)) hsm_cipher_cbc_ecb_final },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_CIPHER, (void (*)(void)) hsm_cipher_cipher },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_GET_PARAMS, (void (*)(void)) hsm_cipher_cbcsm4_get_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_GETTABLE_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
        (void (*)(void)) hsm_cipher_gettable_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_GET_CTX_PARAMS, (void (*)(void))hsm_cipher_get_ctx_params },
    { OSSL_FUNC_CIPHER_GETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void)) hsm_cipher_gettable_ctx_params },
    { OSSL_FUNC_CIPHER_SET_CTX_PARAMS, (void (*)(void))hsm_cipher_set_ctx_params },
    { OSSL_FUNC_CIPHER_SETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))hsm_cipher_settable_ctx_params },
    { 0, NULL }
};

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_EINIT(ecbsm4, NID_sm4_ecb)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_DINIT(ecbsm4, NID_sm4_ecb)
ROV_FUNC_CIPHER_GET_PARAMS(ecbsm4, EVP_CIPH_ECB_MODE, 64, 64, 64,
        (uint32_t)EVP_CIPH_ECB_MODE | AES_BLOCK_MODE_FLAGS)
const OSSL_DISPATCH hsm_cipher_ecbsm4_cipher_functions[] = {
    { OSSL_FUNC_CIPHER_NEWCTX,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void)) hsm_cipher_newctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_FREECTX, (void (*)(void)) hsm_cipher_freectx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_DUPCTX, (void (*)(void)) hsm_cipher_dupctx },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_ENCRYPT_INIT, (void (*)(void)) hsm_cipher_ecbsm4_einit },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_DECRYPT_INIT, (void (*)(void)) hsm_cipher_ecbsm4_dinit },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_UPDATE, (void (*)(void))hsm_cipher_cbc_ecb_update },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_FINAL, (void (*)(void)) hsm_cipher_cbc_ecb_final },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_CIPHER, (void (*)(void)) hsm_cipher_cipher },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_GET_PARAMS, (void (*)(void)) hsm_cipher_ecbsm4_get_params },
    { OSSL_FUNC_CIPHER_GETTABLE_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
        (void (*)(void)) hsm_cipher_gettable_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_GET_CTX_PARAMS, (void (*)(void))hsm_cipher_get_ctx_params },
    { OSSL_FUNC_CIPHER_GETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void)) hsm_cipher_gettable_ctx_params },
    { OSSL_FUNC_CIPHER_SET_CTX_PARAMS, (void (*)(void))hsm_cipher_set_ctx_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_CIPHER_SETTABLE_CTX_PARAMS,
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
      (void (*)(void))hsm_cipher_settable_ctx_params },
    { 0, NULL }
};

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_EINIT(ctrsm4, NID_sm4_ctr)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_DINIT(ctrsm4, NID_sm4_ctr)
ROV_FUNC_CIPHER_GET_PARAMS(ctrsm4, EVP_CIPH_CTR_MODE, 64, 64, 64,
        (uint32_t)EVP_CIPH_CTR_MODE | AES_STREAM_MODE_FLAGS)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_CIPHER(ctrsm4)

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_EINIT(cfbsm4, NID_sm4_cfb128)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_DINIT(cfbsm4, NID_sm4_cfb128)
ROV_FUNC_CIPHER_GET_PARAMS(cfbsm4, EVP_CIPH_CFB_MODE, 64, 64, 64,
        (uint32_t)EVP_CIPH_CFB_MODE | AES_STREAM_MODE_FLAGS)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_CIPHER(cfbsm4)

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_EINIT(ofbsm4, NID_sm4_ofb128)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_DINIT(ofbsm4, NID_sm4_ofb128)
ROV_FUNC_CIPHER_GET_PARAMS(ofbsm4, EVP_CIPH_OFB_MODE, 64, 64, 64,
        (uint32_t)EVP_CIPH_OFB_MODE | AES_STREAM_MODE_FLAGS)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_CIPHER(ofbsm4)

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_EINIT(xtssm4, NID_sm4_xts)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
ROV_FUNC_CIPHER_CIPHER_DINIT(xtssm4, NID_sm4_xts)
ROV_FUNC_CIPHER_GET_PARAMS(xtssm4, EVP_CIPH_XTS_MODE, 64, 64, 64,
        (uint32_t)EVP_CIPH_XTS_MODE | AES_STREAM_MODE_FLAGS | (uint32_t)EVP_CIPH_CUSTOM_IV)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
ROV_FUNC_CIPHER_CIPHER(xtssm4)
