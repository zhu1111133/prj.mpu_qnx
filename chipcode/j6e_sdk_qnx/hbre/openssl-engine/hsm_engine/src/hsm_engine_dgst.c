/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_engine_internal.h"


static evp_dgst_handles hsm_dgst_handle[DGST_MAX] = {
													{NID_sha224,	0},
													{NID_sha256,	0},
													{NID_sha384,	0},
													{NID_sha512,	0},
													{NID_sha3_224,	0},
													{NID_sha3_256,	0},
													{NID_sha3_384,	0},
													{NID_sha3_512,	0},
													{NID_sm3,		0},
													};

static evp_dgst_handles *get_dgst_handle(int nid)
{
	int i;
	
	for (i = 0; i < DGST_MAX; i++) {
		if (hsm_dgst_handle[i].nid == nid) {
			return &hsm_dgst_handle[i];
		}
	}

	return NULL;
}

static int get_dgst_size(int nid, int *result_size, int *block_size)
{
	switch(nid) {
        case NID_sha224:
            *result_size = HSM_SHA224_DIGEST_LENGTH;
            *block_size = HSM_SHA224_BLOCK_SIZE;
            break;
        case NID_sha256:
            *result_size = HSM_SHA256_DIGEST_LENGTH;
            *block_size = HSM_SHA256_BLOCK_SIZE;
            break;
        case NID_sha384:
            *result_size = HSM_SHA384_DIGEST_LENGTH;
            *block_size = HSM_SHA384_BLOCK_SIZE;
            break;
        case NID_sha512:
            *result_size = HSM_SHA512_DIGEST_LENGTH;
            *block_size = HSM_SHA512_BLOCK_SIZE;
            break;
        case NID_sha3_224:
            *result_size = HSM_SHA3_224_DIGEST_LENGTH;
            *block_size = HSM_SHA3_224_BLOCK_SIZE;
            break;
        case NID_sha3_256:
            *result_size = HSM_SHA3_256_DIGEST_LENGTH;
            *block_size = HSM_SHA3_256_BLOCK_SIZE;
            break;
        case NID_sha3_384:
            *result_size = HSM_SHA3_384_DIGEST_LENGTH;
            *block_size = HSM_SHA3_384_BLOCK_SIZE;
            break;
        case NID_sha3_512:
            *result_size = HSM_SHA3_512_DIGEST_LENGTH;
            *block_size = HSM_SHA3_512_BLOCK_SIZE;
            break;
        case NID_sm3:
            *result_size = HSM_SM3_DIGEST_LENGTH;
            *block_size = HSM_SM3_BLOCK_SIZE;
            break;
        default:
            return 0;
	}

	return 1;
}

static int hsm_engine_dgst_init(EVP_MD_CTX *ctx)
{
	int dgsttype;
	TEEC_Result ret;
	hb_hsm_dgst_ctx *actx;
	hb_md_config md_config;

	if (ctx == NULL) {
		Log_Error("null parameter\n");
		return 0;
	}

	memset(&md_config, 0, sizeof(hb_md_config));

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	actx = (hb_hsm_dgst_ctx *)EVP_MD_CTX_md_data(ctx);
	if (actx == NULL) {
		Log_Error("null dgst ctx\n");
		return 0;
	}

	dgsttype = EVP_MD_type(EVP_MD_CTX_md(ctx));
	if (hsm_md_to_hash_type(dgsttype, 0, &md_config.algo) == 0) {
		Log_Error("convert md to hsm algo fail\n");
		return 0;
	}

	ret = hb_md_init(&actx->tee_ctx.context, &md_config);
	if (ret) {
		Log_Error("init dgst algo %d fail with 0x%x\n", md_config.algo, ret);
		return 0;
	}

	actx->tee_ctx.flag |= HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

static int hsm_engine_dgst_copy(EVP_MD_CTX *dst, const EVP_MD_CTX *src)
{
	hb_hsm_dgst_ctx *actx;

	(void)dst;

	if (src == NULL) {
		Log_Error("null parameter\n");
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	actx = (hb_hsm_dgst_ctx *) EVP_MD_CTX_md_data(src);
	if (actx == NULL) {
		Log_Error("null dgst ctx\n");
		return 0;
	}

	/* clear src flag to avoid double call hb_md_destroy */
	actx->tee_ctx.flag = 0;

	return 1;
}

static int hsm_engine_dgst_update_block_data(hb_hsm_dgst_ctx *actx, const void *data, size_t update_len, size_t *actual_len)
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
			Log_Error("digest update len %ld failed error code 0x%x\n", block_size, ret);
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
			Log_Error("digest update len %ld failed error code 0x%x\n", update_len, ret);
			return 0;
		}
		*actual_len += update_len;
	}

	return 1;
}

static int hsm_engine_dgst_update(EVP_MD_CTX *ctx, const void *data, size_t len)
{
	hb_hsm_dgst_ctx *actx;
	int ret;
	size_t block_size;	
	size_t total_len;
	size_t remain_len;
	size_t update_len;
	size_t actual_len;

	if (ctx == NULL || data == NULL) {
		Log_Error("null parameter %p %p\n", ctx, data);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	actx = (hb_hsm_dgst_ctx *) EVP_MD_CTX_md_data(ctx);
	if (actx == NULL || ((actx->tee_ctx.flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U)) {
		Log_Error("check digest ctx fail(%s)\n", actx == NULL ? "null" : "uninitialised");
		return 0;
	}

	block_size = (size_t)EVP_MD_block_size(EVP_MD_CTX_md(ctx));
	actx->block_size = block_size;

	total_len = actx->buflen + len;
	update_len = total_len - (total_len % block_size);	//update len this time, block size aligned
	actual_len = 0;

	if (update_len) {
		ret = hsm_engine_dgst_update_block_data(actx, data, update_len, &actual_len);
		if (ret != 1)  {
			Log_Error("digest update data failed error code 0x%x\n", ret);
			return 0;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		data = data + actual_len;
		remain_len = total_len - update_len;
	} else {
		/* no need update, stash data */
		remain_len = len;
	}

	/* stash remain data for next update or final */
	if (remain_len) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memcpy(actx->buf + actx->buflen, (const unsigned char *)data, remain_len);
		actx->buflen = actx->buflen + remain_len;
	}

	return 1;
}

static int hsm_engine_dgst_final(EVP_MD_CTX *ctx, unsigned char *md) 
{
	hb_hsm_dgst_ctx *actx;
	struct hb_crypto_st *context;
	TEEC_Result ret;
	int digest_len;
	size_t out_len;
	unsigned char *buf;
	size_t buflen;

	if (ctx == NULL || md == NULL) {
		Log_Error("null parameter %p %p\n", ctx, md);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	actx = (hb_hsm_dgst_ctx *) EVP_MD_CTX_md_data(ctx);
	if (actx == NULL || ((actx->tee_ctx.flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) == 0U)) {
		Log_Error("check digest ctx fail(%s)\n", actx == NULL ? "null" : "uninitialised");
		return 0;
	}

    digest_len = EVP_MD_size(EVP_MD_CTX_md(ctx));
	out_len = (size_t)digest_len;

	//print_buf_U8(actx->buf, actx->buflen, "hsm_engine_dgst_final");

	context = &actx->tee_ctx.context;
	buf = actx->buf;
	buflen = actx->buflen;

	if (buflen) {
    	ret = hb_md_final(context, buf, buflen, md, &out_len);
	} else {
		ret = hb_md_final(context, NULL, 0, md, &out_len);
	}
	if (ret != 0U || (out_len != (size_t)digest_len)) {
		Log_Error("dgst final failed with error code 0x%x, outlen %ld, count %d\n", ret, out_len, digest_len);
		return 0;
	}

	actx->buflen = 0;

    return 1;
}

static int hsm_engine_dgst_cleanup(EVP_MD_CTX *ctx)
{
	hb_hsm_dgst_ctx *actx;

	if (ctx == NULL) {
		Log_Error("null parameter\n");
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	actx = (hb_hsm_dgst_ctx *) EVP_MD_CTX_md_data(ctx);
	if (actx == NULL) {
		//Log_Debug("null hsm dgst ctx\n");
		return 0;
	}

	if (actx->tee_ctx.flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
		hb_md_destroy(&actx->tee_ctx.context);
		actx->tee_ctx.flag = 0;
	}

	return 1;
}

static int hsm_engine_set_md_meth(EVP_MD *md, int result_size, int block_size)
{
	if ((EVP_MD_meth_set_result_size(md, result_size) == 0)
		|| (EVP_MD_meth_set_input_blocksize(md, block_size) == 0)
		|| (EVP_MD_meth_set_app_datasize(md, (int)sizeof(hb_hsm_dgst_ctx)) == 0)
		|| (EVP_MD_meth_set_flags(md, 0) == 0)
		|| (EVP_MD_meth_set_init(md, hsm_engine_dgst_init) == 0)
		|| (EVP_MD_meth_set_copy(md, hsm_engine_dgst_copy) == 0)
		|| (EVP_MD_meth_set_update(md, hsm_engine_dgst_update) == 0)
        || (EVP_MD_meth_set_final(md,	hsm_engine_dgst_final) == 0)
        || (EVP_MD_meth_set_cleanup(md, hsm_engine_dgst_cleanup)) == 0) {
		EVP_MD_meth_free(md);
        Log_Error("digest meth set failed!\n");
		md = NULL;
		return 0;
	}

	return 1;
}

static int hsm_engine_set_digest_method(evp_dgst_handles *dgst_handle)
{
	int ret, result_size, block_size;
	int nid;

	nid = dgst_handle->nid;

	ret = get_dgst_size(nid, &result_size, &block_size);
	if (ret != 1) {
		Log_Error("get result size or block size fail\n");
		return -1;
	}

	dgst_handle->_hidden = EVP_MD_meth_new(nid, EVP_PKEY_NONE);
	if (dgst_handle->_hidden == NULL) {
		Log_Error("new md method fail\n");
		return -2;
	}

	ret = hsm_engine_set_md_meth(dgst_handle->_hidden, result_size, block_size);
	if (ret != 1) {
		Log_Error("set md method fail\n");
		return -3;
	}

	return 1;
}

int hsm_engine_create_digest(void)
{
	int ret;
	int i;
	
	for (i = 0; i < DGST_MAX; i++) {
		if (hsm_dgst_handle[i]._hidden == NULL) {
			ret = hsm_engine_set_digest_method(&hsm_dgst_handle[i]);
			if (ret != 1) {
				Log_Error("create digest method fail\n");
				return -1;
			}
		}
	}

	return 1;
}

int hsm_engine_destroy_digest(void)
{
	short unsigned int i;
	for(i = 0; i < ARRAY_SIZE(hsm_dgst_handle); i++) {
		EVP_MD_meth_free(hsm_dgst_handle[i]._hidden);
		hsm_dgst_handle[i]._hidden = NULL;
	}

	return 1;
}

static const EVP_MD *hsm_engine_get_dgst(int nid)
{
	evp_dgst_handles *dgst_handle = get_dgst_handle(nid);
	
	if (dgst_handle->_hidden == NULL) {
		Log_Error("unsupported digest handle\n");
		hsm_engine_create_digest();
		dgst_handle = get_dgst_handle(nid);
	}

	return dgst_handle->_hidden;
}

int hsm_engine_digests(ENGINE *e, const EVP_MD **digest, const int **nids, int nid)
{
	int ret = 1;
	static int hsm_dgst_nids[DGST_MAX] = {
		NID_sha224,
		NID_sha256,
		NID_sha384,
		NID_sha512,
		NID_sha3_224,
		NID_sha3_256,
		NID_sha3_384,
		NID_sha3_512,
		NID_sm3,
	};

	if (digest == NULL) {
		*nids = hsm_dgst_nids;
		ret = (int)(sizeof(hsm_dgst_nids) / sizeof(hsm_dgst_nids[0]));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	switch (nid) {
	case NID_sha224:
	case NID_sha256:
	case NID_sha384:
	case NID_sha512:
	case NID_sha3_224:
	case NID_sha3_256:
	case NID_sha3_384:
	case NID_sha3_512:
	case NID_sm3:
		*digest = hsm_engine_get_dgst(nid);
		break;
	default:
		*digest = NULL;
		ret = 0;
	}

error:
	return ret;
}

