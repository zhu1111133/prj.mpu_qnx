/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_dgst.h"

#define DIGEST_LEN_28   28
#define DIGEST_LEN_32   32
#define DIGEST_LEN_48   48
#define DIGEST_LEN_64   64

#define DIGEST_LEN_SHA224       DIGEST_LEN_28
#define DIGEST_LEN_SHA256       DIGEST_LEN_32
#define DIGEST_LEN_SHA384       DIGEST_LEN_48
#define DIGEST_LEN_SHA512       DIGEST_LEN_64

#define DIGEST_LEN_SHA3_224     DIGEST_LEN_28
#define DIGEST_LEN_SHA3_256     DIGEST_LEN_32
#define DIGEST_LEN_SHA3_384     DIGEST_LEN_48
#define DIGEST_LEN_SHA3_512     DIGEST_LEN_64

#define DIGEST_LEN_SM3          DIGEST_LEN_32

static OSSL_FUNC_digest_newctx_fn hsm_dgst_newctx;
static OSSL_FUNC_digest_final_fn hsm_dgst_final;
static OSSL_FUNC_digest_digest_fn hsm_dgst_digest;
static OSSL_FUNC_digest_freectx_fn hsm_dgst_freectx;
static OSSL_FUNC_digest_dupctx_fn hsm_dgst_dupctx;
static OSSL_FUNC_digest_get_params_fn hsm_dgst_get_params;
static OSSL_FUNC_digest_set_ctx_params_fn hsm_dgst_set_ctx_params;
static OSSL_FUNC_digest_get_ctx_params_fn hsm_dgst_get_ctx_params;
static OSSL_FUNC_digest_gettable_params_fn hsm_dgst_gettable_params;
static OSSL_FUNC_digest_settable_ctx_params_fn hsm_dgst_settable_ctx_params;
static OSSL_FUNC_digest_gettable_ctx_params_fn hsm_dgst_gettable_ctx_params;

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Alloc dgst new context
 *
 * @param[in] provctx: The context of new dgst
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
static void *hsm_dgst_newctx(void *provctx)
{
    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    return OPENSSL_zalloc(sizeof(PROV_HSM_DGST_CTX));
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get hash algo
 *
 * @param[in] md: The nid of dgst
 * @param[in] mac: The value mac
 * @param[out] algo: The algo of dgst
 * @param[out] algo: The algo of dgst len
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
static int hsm_md_to_hash_type(int md, int mac, uint32_t *algo, size_t *digest_len)
{
	uint32_t hsm_algo;
	size_t dlen;

	assert(algo != NULL);

	switch (md) {
		case NID_sha224:
			hsm_algo = TA_ALGO_SHA224;
			dlen = DIGEST_LEN_SHA224;
			break;
		case NID_sha256:
			hsm_algo = TA_ALGO_SHA256;
			dlen = DIGEST_LEN_SHA256;
			break;
		case NID_sha384:
			hsm_algo = TA_ALGO_SHA384;
			dlen = DIGEST_LEN_SHA384;
			break;
		case NID_sha512:
			hsm_algo = TA_ALGO_SHA512;
			dlen = DIGEST_LEN_SHA512;
			break;
		case NID_sha3_224:
			hsm_algo = TA_ALGO_SHA3_224;
			dlen = DIGEST_LEN_SHA3_224;
			break;
		case NID_sha3_256:
			hsm_algo = TA_ALGO_SHA3_256;
			dlen = DIGEST_LEN_SHA3_256;
			break;
		case NID_sha3_384:
			hsm_algo = TA_ALGO_SHA3_384;
			dlen = DIGEST_LEN_SHA3_384;
			break;
		case NID_sha3_512:
			hsm_algo = TA_ALGO_SHA3_512;
			dlen = DIGEST_LEN_SHA3_512;
			break;
		case NID_sm3:
			hsm_algo = TA_ALGO_SM3;
			dlen = DIGEST_LEN_SM3;
			break;
		default:
			Log_Error("[%s:%d] unsupported dgst nid type %d\n", __func__, __LINE__, md);
			return 0;
	}

	*algo = hsm_algo;
	*digest_len = dlen;

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Ggst init
 *
 * @param[in] actx: The context of new dgst
 * @param[in] sha_nid: The nid of hash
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
static int hsm_dgst_init(hb_hsm_dgst_ctx *actx, int sha_nid,const OSSL_PARAM params[])
{
	TEEC_Result ret;
	hb_md_config md_config;

	memset(&md_config, 0, sizeof(hb_md_config));

	if (hsm_md_to_hash_type(sha_nid, 0, &md_config.algo, &actx->digest_len) == 0) {
		Log_Error("[%s:%d] convert md to hsm algo fail\n", __func__, __LINE__);
		return 0;
	}

	ret = hb_md_init(&actx->tee_ctx.context, &md_config);
	if (ret) {
		Log_Error("[%s:%d] init dgst algo %d fail with 0x%x\n", __func__, __LINE__, md_config.algo, ret);
		return 0;
	}

    actx->buflen = 0;
	actx->tee_ctx.flag |= HSM_CRYPTO_CTX_FLAG_INIT_DONE;

    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Dgst update block data
 *
 * @param[in] actx: The context of new dgst
 * @param[in] data: The data of input
 * @param[in] update_len:
 * @param[in] actual_len:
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
static int hsm_provider_dgst_update_block_data(hb_hsm_dgst_ctx *actx, const void *data, size_t update_len, size_t *actual_len)
{
	TEEC_Result ret;
	size_t block_size;

	block_size = actx->block_size;
	*actual_len = 0;

	if (actx->buflen != 0U) {
		/* update first block */
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memcpy(actx->buf + actx->buflen, (const unsigned char *)data, block_size - actx->buflen);
		ret = hb_md_update(&actx->tee_ctx.context, actx->buf, block_size);
		if (ret) {
			Log_Error("[%s:%d] digest update len %ld failed error code 0x%x\n", __func__, __LINE__, block_size, ret);
			return 0;
		}
		update_len -= block_size;
		*actual_len += (block_size - actx->buflen);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		data += *actual_len;
		actx->buflen = 0;
	}
	/* update following block */
	if (update_len) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ret = hb_md_update(&actx->tee_ctx.context, data, update_len);
		if (ret)  {
			Log_Error("[%s:%d] digest update len %ld failed error code 0x%x\n", __func__, __LINE__, update_len, ret);
			return 0;
		}
		*actual_len += update_len;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Dgst update
 *
 * @param[in] actx: The context of new dgst
 * @param[in] inp: The data of input
 * @param[in] len: The length of output
 * @param[in] block_size: The block size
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
static int hsm_dgst_update(hb_hsm_dgst_ctx *actx, const unsigned char *inp, size_t len, int block_size)
{
	int ret;
	size_t total_len;
	size_t remain_len;
	size_t update_len;
	size_t actual_len;

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	actx->block_size = block_size;

	total_len = actx->buflen + len;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	update_len = total_len - (total_len % block_size);	//update len this time, block size aligned
	actual_len = 0;

	if (update_len) {
		ret = hsm_provider_dgst_update_block_data(actx, inp, update_len, &actual_len);
		if (ret != 1)  {
			Log_Error("[%s:%d] digest update inp failed error code 0x%x\n", __func__, __LINE__, ret);
			return 0;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		inp = inp + actual_len;
		remain_len = total_len - update_len;
	} else {
		/* no need update, stash inp */
		remain_len = len;
	}

	/* stash remain inp for next update or final */
	if (remain_len) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memcpy(actx->buf + actx->buflen, (const unsigned char *)inp, remain_len);
		actx->buflen = actx->buflen + remain_len;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Dgst final
 *
 * @param[in] vctx: The context of new dgst
 * @param[in] out: The value of output
 * @param[in] outl: The length of output
 * @param[in] outsz: The length of output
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
static int hsm_dgst_final(void *vctx, unsigned char *out, size_t *outl,
                        size_t outsz)
{
    hb_hsm_dgst_ctx *actx;
	struct hb_crypto_st *context;
	TEEC_Result ret;
	size_t out_len;
	unsigned char *buf;
	size_t buflen;

	if (vctx == NULL || out == NULL) {
		Log_Error("[%s:%d] null parameter %p %p\n", __func__, __LINE__, vctx, out);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_DGST_CTX *ctx = (PROV_HSM_DGST_CTX *)vctx;
	actx = &ctx->actx;

	out_len = actx->digest_len;

	context = &actx->tee_ctx.context;
	buf = actx->buf;
	buflen = actx->buflen;

	if (buflen) {
    	ret = hb_md_final(context, buf, buflen, out, &out_len);
	} else {
		ret = hb_md_final(context, NULL, 0, out, &out_len);
	}
	if (ret != 0U) {
		Log_Error("[%s:%d] dgst final failed with error code 0x%x, outlen %ld, count %d\n",
                __func__, __LINE__, ret, out_len, *out);
		return 0;
	}

	actx->buflen = 0;
    *outl = out_len;

	if (actx->tee_ctx.flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
		hb_md_destroy(&actx->tee_ctx.context);
		actx->tee_ctx.flag = 0;
	}

    return 1;
}

static int hsm_dgst_digest(void *provctx, const unsigned char *in, size_t inl,
                     unsigned char *out, size_t *outl, size_t outsz)
{
    /* do nothing*/
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free cipher context
 *
 * @param[in] vctx: The context of new dgst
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
static void hsm_dgst_freectx(void *vctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_DGST_CTX *ctx = (PROV_HSM_DGST_CTX *)vctx;
    OPENSSL_free(ctx);
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Dgst dupctx
 *
 * @param[in] ctx: The context of new dgst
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
static void *hsm_dgst_dupctx(void *ctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    PROV_HSM_DGST_CTX *srcctx = (PROV_HSM_DGST_CTX *)ctx;
    PROV_HSM_DGST_CTX *dstctx;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    dstctx = OPENSSL_zalloc(sizeof(*srcctx));
    if (dstctx == NULL) {
        return NULL;
    }

    memcpy(dstctx, srcctx, sizeof(*srcctx));

    return dstctx;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Generic get params
 *
 * @param[in] params:  The input params
 * @param[in] blksz: The value of block bits
 * @param[in] paramsz: The input params size
 * @param[in] flags: he value of flags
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
static int ossl_digest_default_get_params(OSSL_PARAM params[], size_t blksz,
                                   size_t paramsz, unsigned long flags)
{
    OSSL_PARAM *p = NULL;

    p = OSSL_PARAM_locate(params, OSSL_DIGEST_PARAM_BLOCK_SIZE);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_size_t(p, blksz)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_DIGEST_PARAM_SIZE);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_size_t(p, paramsz)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_DIGEST_PARAM_XOF);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_int(p, (flags & PROV_DIGEST_FLAG_XOF) != 0)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    p = OSSL_PARAM_locate(params, OSSL_DIGEST_PARAM_ALGID_ABSENT);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_int(p, (flags & PROV_DIGEST_FLAG_ALGID_ABSENT) != 0)) {
        ERR_raise(ERR_LIB_PROV, PROV_R_FAILED_TO_SET_PARAMETER);
        return 0;
    }
    return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Dgst get params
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
static int hsm_dgst_get_params(OSSL_PARAM params[])
{
    return ossl_digest_default_get_params(params, 0, 0, 0);
}

static int hsm_dgst_set_ctx_params(void *vctx, const OSSL_PARAM params[])
{
    /* do nothing*/
    return 1;
}

static int hsm_dgst_get_ctx_params(void *vctx, OSSL_PARAM params[])
{
    /* do nothing*/
    return 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_hsm_dgst_gettableparams[] = {
    OSSL_PARAM_size_t(OSSL_DIGEST_PARAM_BLOCK_SIZE, NULL),
    OSSL_PARAM_size_t(OSSL_DIGEST_PARAM_SIZE, NULL),
    OSSL_PARAM_int(OSSL_DIGEST_PARAM_XOF, NULL),
    OSSL_PARAM_int(OSSL_DIGEST_PARAM_ALGID_ABSENT, NULL),
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Dgst gettable params
 *
 * @param[in] provctx: The context of new dgst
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
static const OSSL_PARAM *hsm_dgst_gettable_params(ossl_unused void *provctx)
{
    return known_hsm_dgst_gettableparams;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_hsm_dgst_settable_ctx_params[] = {
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Dgst settable ctx params
 *
 * @param[in] ctx: The context of new dgst
 * @param[in] provctx: The context of new dgst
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
static const OSSL_PARAM *hsm_dgst_settable_ctx_params(ossl_unused void *ctx,
                                                   ossl_unused void *provctx)
{
    return known_hsm_dgst_settable_ctx_params;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM known_hsm_dgst_gettable_ctx_params[] = {
    OSSL_PARAM_END
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Dgst gettable ctx params
 *
 * @param[in] ctx: The context of new dgst
 * @param[in] provctx: The context of new dgst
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
static const OSSL_PARAM *hsm_dgst_gettable_ctx_params(ossl_unused void *ctx,
                                                   ossl_unused void *provctx)
{
    return known_hsm_dgst_gettable_ctx_params;
}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define PROV_FUNC_SHA_DIGEST(name)                                                          \
const OSSL_DISPATCH hsm_dgest_##name##_functions[] = {                                      \
    { OSSL_FUNC_DIGEST_NEWCTX, (void (*)(void))hsm_dgst_newctx },                           \
    { OSSL_FUNC_DIGEST_INIT, (void (*)(void))hsm_dgst_##name##_init },                      \
    { OSSL_FUNC_DIGEST_UPDATE, (void (*)(void))hsm_dgst_##name##_update },                  \
    { OSSL_FUNC_DIGEST_FINAL, (void (*)(void))hsm_dgst_final },                             \
    { OSSL_FUNC_DIGEST_DIGEST, (void (*)(void))hsm_dgst_digest },                           \
    { OSSL_FUNC_DIGEST_FREECTX, (void (*)(void))hsm_dgst_freectx },                         \
    { OSSL_FUNC_DIGEST_DUPCTX, (void (*)(void))hsm_dgst_dupctx },                           \
    { OSSL_FUNC_DIGEST_GET_PARAMS, (void (*)(void))hsm_dgst_get_params },                   \
    { OSSL_FUNC_DIGEST_SET_CTX_PARAMS, (void (*)(void))hsm_dgst_set_ctx_params },           \
    { OSSL_FUNC_DIGEST_GET_CTX_PARAMS, (void (*)(void))hsm_dgst_get_ctx_params },           \
    { OSSL_FUNC_DIGEST_GETTABLE_PARAMS, (void (*)(void))hsm_dgst_gettable_params },         \
    { OSSL_FUNC_DIGEST_SETTABLE_CTX_PARAMS, (void (*)(void))hsm_dgst_settable_ctx_params }, \
    { OSSL_FUNC_DIGEST_GETTABLE_CTX_PARAMS, (void (*)(void))hsm_dgst_gettable_ctx_params }, \
    { 0, NULL}                                                                              \
};

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define PROV_FUNC_SHA_DIGEST_INIT(name, nid)                                \
static OSSL_FUNC_digest_init_fn hsm_dgst_##name##_init;                     \
static int hsm_dgst_##name##_init(void *vctx, const OSSL_PARAM params[])    \
{                                                                           \
	TEEC_Result ret;                                                        \
                                                                            \
	if (vctx == NULL) {                                                     \
		Log_Error("[%s:%d] null parameter\n", __func__, __LINE__);          \
		return 0;                                                           \
	}                                                                       \
                                                                            \
    PROV_HSM_DGST_CTX *ctx = (PROV_HSM_DGST_CTX *)vctx;                     \
    ret = hsm_dgst_init(&ctx->actx, nid, params);                           \
    if (ret == 0) {                                                         \
        Log_Error("[%s:%d] hsm dgst init failed\n", __func__, __LINE__);    \
        return 0;                                                           \
    }                                                                       \
                                                                            \
    return 1;                                                               \
}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define PROV_FUNC_SHA_DIGEST_UPDATE(name, blocksize)                                    \
static OSSL_FUNC_digest_update_fn hsm_dgst_##name##_update;                             \
static int hsm_dgst_##name##_update(void *vctx, const unsigned char *inp, size_t len)   \
{                                                                                       \
	int ret;                                                                            \
                                                                                        \
	if (vctx == NULL || inp == NULL) {                                                  \
		Log_Error("[%s:%d] null parameter %p %p\n", __func__, __LINE__, vctx, inp);     \
		return 0;                                                                       \
	}                                                                                   \
                                                                                        \
    PROV_HSM_DGST_CTX *ctx = (PROV_HSM_DGST_CTX *)vctx;                                 \
    ret = hsm_dgst_update(&ctx->actx, inp, len, blocksize);                             \
    if (ret == 0) {                                                                     \
        Log_Error("[%s:%d] hsm dgst update failed\n", __func__, __LINE__);              \
        return 0;                                                                       \
    }                                                                                   \
                                                                                        \
	return 1;                                                                           \
}

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
PROV_FUNC_SHA_DIGEST_INIT(sha224, NID_sha224)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
PROV_FUNC_SHA_DIGEST_UPDATE(sha224, HSM_SHA224_BLOCK_SIZE)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
PROV_FUNC_SHA_DIGEST(sha224)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
PROV_FUNC_SHA_DIGEST_INIT(sha256, NID_sha256)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
PROV_FUNC_SHA_DIGEST_UPDATE(sha256, HSM_SHA256_BLOCK_SIZE)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
PROV_FUNC_SHA_DIGEST(sha256)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
PROV_FUNC_SHA_DIGEST_INIT(sha384, NID_sha384)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
PROV_FUNC_SHA_DIGEST_UPDATE(sha384, HSM_SHA384_BLOCK_SIZE)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
PROV_FUNC_SHA_DIGEST(sha384)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
PROV_FUNC_SHA_DIGEST_INIT(sha512, NID_sha512)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
PROV_FUNC_SHA_DIGEST_UPDATE(sha512, HSM_SHA512_BLOCK_SIZE)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
PROV_FUNC_SHA_DIGEST(sha512)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
PROV_FUNC_SHA_DIGEST_INIT(sha3_224, NID_sha3_224)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
PROV_FUNC_SHA_DIGEST_UPDATE(sha3_224, HSM_SHA3_224_BLOCK_SIZE)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
PROV_FUNC_SHA_DIGEST(sha3_224)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
PROV_FUNC_SHA_DIGEST_INIT(sha3_256, NID_sha3_256)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
PROV_FUNC_SHA_DIGEST_UPDATE(sha3_256, HSM_SHA3_256_BLOCK_SIZE)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
PROV_FUNC_SHA_DIGEST(sha3_256)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
PROV_FUNC_SHA_DIGEST_INIT(sha3_384, NID_sha3_384)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
PROV_FUNC_SHA_DIGEST_UPDATE(sha3_384, HSM_SHA3_384_BLOCK_SIZE)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
PROV_FUNC_SHA_DIGEST(sha3_384)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
PROV_FUNC_SHA_DIGEST_INIT(sha3_512, NID_sha3_512)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
PROV_FUNC_SHA_DIGEST_UPDATE(sha3_512, HSM_SHA3_512_BLOCK_SIZE)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
PROV_FUNC_SHA_DIGEST(sha3_512)

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
PROV_FUNC_SHA_DIGEST_INIT(sm3, NID_sm3)
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
PROV_FUNC_SHA_DIGEST_UPDATE(sm3, HSM_SM3_BLOCK_SIZE)
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
PROV_FUNC_SHA_DIGEST(sm3)

static OSSL_FUNC_digest_init_fn hsm_dgst_mac_init;
static int hsm_dgst_mac_init(void *vctx, const OSSL_PARAM params[])
{
    /* do nothing*/
    return 1;
}

static OSSL_FUNC_digest_update_fn hsm_dgst_mac_update;
static int hsm_dgst_mac_update(void *vctx, const unsigned char *inp, size_t len)
{
    /* do nothing*/
	return 1;
}
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
PROV_FUNC_SHA_DIGEST(mac)
