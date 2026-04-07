/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2023, Horizon.ai - All Rights Reserved
 */

/**
 * @file hsm_skcipher_drv.c
 *
 * @NO{S06E08C04I}
 * @ASIL{B}
 */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <initcall.h>
#include <tee_api_types.h>
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>
#include <tee/tee_cryp_utl.h>

#include <hsm_crypto_drv.h>
#include <drvcrypt_cipher.h>

#include <hsm_crypto_ipc.h>

#include <hb_km_secure_key.h>
#include "hsm_ipc_service.h"

/**
 * @struct hsm_skcipher_ctx
 * Define the skcipher hsm driver context
 * @NO{S06E08C04}
 */
struct hsm_skcipher_ctx {
	struct crypto_cipher_ctx skcipher_drv_ctx;		/**< skcipher ctx from OPTEE crypto core */
	bool encrypt;		 /* Encrypt or decrypt direction */
	Hsm_AlgoType	skcipher_drv_algo;				/**< skcipher algorithm, used in HSM */
	uint32_t		skcipher_drv_mode;
	size_t 			block_size;					/**< block size */
	uint32_t 		hsm_req_id;					/**< represent the operation process which is from HSM */
};

struct hsm_skcipher_table {
	uint32_t tee_algo;
	Hsm_AlgoType hsm_algo;
	uint32_t hsm_mode;
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hsm_skcipher_table hsm_skicpher_algos[] = {
    {TEE_ALG_AES_ECB_NOPAD,		HSM_ALGO_AES,	HSM_CIPHER_BLOCK_MODE_ECB},
    {TEE_ALG_AES_CBC_NOPAD,		HSM_ALGO_AES,	HSM_CIPHER_BLOCK_MODE_CBC},
    {TEE_ALG_AES_CTR,			HSM_ALGO_AES,	HSM_CIPHER_BLOCK_MODE_CTR},
    {TEE_ALG_AES_XTS,			HSM_ALGO_AES,	HSM_CIPHER_BLOCK_MODE_XTS},
    {TEE_ALG_AES_OFB,			HSM_ALGO_AES,	HSM_CIPHER_BLOCK_MODE_OFB},
    {TEE_ALG_AES_CFB,			HSM_ALGO_AES,	HSM_CIPHER_BLOCK_MODE_CFB},
    {TEE_ALG_SM4_ECB_NOPAD,		HSM_ALGO_SM4,	HSM_CIPHER_BLOCK_MODE_ECB},
    {TEE_ALG_SM4_CBC_NOPAD,		HSM_ALGO_SM4,	HSM_CIPHER_BLOCK_MODE_CBC},
    {TEE_ALG_SM4_CTR,			HSM_ALGO_SM4,	HSM_CIPHER_BLOCK_MODE_CTR},
    {TEE_ALG_SM4_XTS,			HSM_ALGO_SM4,	HSM_CIPHER_BLOCK_MODE_XTS},
    {TEE_ALG_SM4_OFB,			HSM_ALGO_SM4,	HSM_CIPHER_BLOCK_MODE_OFB},
    {TEE_ALG_SM4_CFB,			HSM_ALGO_SM4,	HSM_CIPHER_BLOCK_MODE_CFB},
};

static struct hsm_skcipher_ctx *to_hsm_skcipher_ctx(struct crypto_cipher_ctx *ctx)
{
	assert(ctx != NULL);

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	return container_of(ctx, struct hsm_skcipher_ctx, skcipher_drv_ctx);
}

static TEE_Result hsm_skcipher_get_drv_algo(struct hsm_skcipher_ctx *c, uint32_t algo)
{
	uint32_t i = 0U;

	for (i = 0U; i < ARRAY_SIZE(hsm_skicpher_algos); i++) {
		if (algo == hsm_skicpher_algos[i].tee_algo) {
			c->skcipher_drv_algo = hsm_skicpher_algos[i].hsm_algo;
			c->skcipher_drv_mode = hsm_skicpher_algos[i].hsm_mode;
			return TEE_SUCCESS;
		}
	}

	EMSG("unsupported skcipher tee algo %d", algo);
	return TEE_ERROR_BAD_PARAMETERS;
}

/**
 * @brief Allocate the HSM skcipher data context
 *
 * @param[out] ctx Caller context variable 
 * @param[in] algo Algorithm ID of the context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_skcipher_allocate(void **ctx, uint32_t algo)
{
	TEE_Result ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	struct hsm_skcipher_ctx *c = calloc(1, sizeof(*c));

	if (c == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	ret = hsm_skcipher_get_drv_algo(c, algo);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("fail to get algo 0x%x drv algo", algo);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(c);
		return ret;
	}

	c->hsm_req_id = HSM_INITIAL_REQ_ID;
	*ctx = &c->skcipher_drv_ctx;

	if (tee_cipher_get_block_size(algo, &c->block_size)) {
		EMSG("fail to get algo 0x%x block size %ld", algo, c->block_size);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(c);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	return TEE_SUCCESS;

}

/**
 * @brief Free HSM skcipher data context resource
 *
 * @param[in] ctx Caller context variable 
 *
 * @return NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_skcipher_free(void *ctx)
{
	struct hsm_skcipher_ctx *c = NULL;
	Hsm_MsgSrvType cipher_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_SkcipherReq *cipher_req = NULL;
	TEE_Result ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_skcipher_ctx(ctx);
	if (c == NULL) {
		return;
	}

	if (c->hsm_req_id != HSM_INITIAL_REQ_ID) {
		memset((void*)&cipher_msg, 0, sizeof(Hsm_MsgSrvType));

		cipher_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_SYM;

		cipher_req = &cipher_msg.HsmSrv.CryptoReq.Srv.SymReq;

		cipher_req->ReqType = HSM_CRYPTO_REQUEST_DESTROY;
		cipher_req->ReqId = c->hsm_req_id;
		cipher_req->SkcipherAlgo = HSM_ALGO_AES;

		ret = hsm_crypto_ipc(&cipher_msg, &reply_msg);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (ret != TEE_SUCCESS) {
			EMSG("cipher destroy ipc fail with code 0x%x", ret);
		}
	}

	memset(c, 0, sizeof(*c));
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(c);
	c = NULL;

	return;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void hsm_skcipher_init_prepare(struct drvcrypt_cipher_init *dinit, Hsm_MsgSrvType *msg, struct hsm_skcipher_ctx *c)
{
	Hsm_SkcipherReq *req = NULL;
	Hsm_SkcipherInit *init_req = NULL;

	msg->HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_SYM;

	req = &msg->HsmSrv.CryptoReq.Srv.SymReq;
	init_req = &req->Req.InitReq;

	req->SkcipherAlgo = c->skcipher_drv_algo;
	req->SkcipherMode = c->skcipher_drv_mode;
	req->ReqType = HSM_CRYPTO_REQUEST_INIT;
	init_req->EncryptDir = dinit->encrypt ? HSM_CIPHER_DIR_ENCRYPT : HSM_CIPHER_DIR_DECRYPT;

	return;
}

static TEE_Result hsm_skcipher_init_key(struct drvcrypt_cipher_init *dinit, struct hsm_skcipher_ctx *c, Hsm_SkcipherInit *req)
{
	int64_t keyid;
	if (dinit->key1.data != NULL && dinit->key1.length == HSM_KEY_ID_LENGTH) {	
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		keyid = hobot_km_trans_opteekeyid2hsmkeyidwithmagic((uint32_t)*((int64_t *)(void *)dinit->key1.data));
		req->KeyId = (uint32_t)keyid;
		if (keyid < 0) {
			EMSG("bad key1 data");
			return TEE_ERROR_ACCESS_DENIED;
		}
	} else {
		EMSG("bad key1 data, hsm only support key id");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (c->skcipher_drv_mode == HSM_CIPHER_BLOCK_MODE_XTS) {
		if (dinit->key2.data != NULL && dinit->key2.length == HSM_KEY_ID_LENGTH) {	
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			req->TweakKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid((uint32_t)*((int64_t *)(void *)dinit->key2.data));
		} else {
			EMSG("bad key2 data, hsm only support key id");
			return TEE_ERROR_BAD_PARAMETERS;
		}
	}

	return TEE_SUCCESS;
}

static TEE_Result hsm_skcipher_init_iv(struct drvcrypt_cipher_init *dinit, Hsm_SkcipherInit *req)
{
	if (dinit->iv.length > HSM_MAX_IV_LENGTH)
		return TEE_ERROR_BAD_PARAMETERS;

	memcpy(req->Iv, dinit->iv.data, dinit->iv.length);
	req->IvLength = (uint32_t)dinit->iv.length;

	return TEE_SUCCESS;
}

/**
 * @brief Initialization of the skcipher operation
 *
 * @param[in] dinit Operation init context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_skcipher_init(struct drvcrypt_cipher_init *dinit)
{
	struct hsm_skcipher_ctx *c = NULL;
	Hsm_MsgSrvType skcipher_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_SkcipherInit *init_req = NULL;
	TEE_Result ret;

	if (dinit == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_skcipher_ctx(dinit->ctx);

	if (c == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	memset((void*)&skcipher_msg, 0, sizeof(Hsm_MsgSrvType));

	hsm_skcipher_init_prepare(dinit, &skcipher_msg, c);

	init_req = &skcipher_msg.HsmSrv.CryptoReq.Srv.SymReq.Req.InitReq;

	ret = hsm_skcipher_init_key(dinit, c, init_req);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		return ret;
	}

	ret = hsm_skcipher_init_iv(dinit, init_req);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		return ret;
	}

	c->encrypt = dinit->encrypt;

	ret = hsm_crypto_ipc(&skcipher_msg, &reply_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("skcipher init ipc fail with code 0x%x", ret);
		return ret;
	}

	c->hsm_req_id = reply_msg->HsmId;

	return TEE_SUCCESS;
}

static TEE_Result hsm_skcipher_update_ipc_prepare(Hsm_SkcipherReq *skcipher_req, struct hsm_skcipher_ctx *c, uint8_t last_block,
													uint8_t *src, uint32_t src_len, uint8_t *dst, uint32_t dst_len)
{
	Hsm_UpdateData *update_req = NULL;
	paddr_t src_phys = 0;
	paddr_t dst_phys = 0;
	Hsm_AlgoType drv_algo;
	uint32_t drv_mode;
	uint32_t req_id;

	req_id = c->hsm_req_id;
	drv_algo = c->skcipher_drv_algo;
	drv_mode = c->skcipher_drv_mode;

	update_req = &skcipher_req->Req.UpdateReq;

	skcipher_req->SkcipherAlgo = drv_algo;
	skcipher_req->SkcipherMode = drv_mode;
	skcipher_req->ReqType = HSM_CRYPTO_REQUEST_UPDATE;
	skcipher_req->ReqId = req_id;

	update_req->LastBlock = last_block;

	src_phys = virt_to_phys(src);
	dst_phys = virt_to_phys(dst);
		
	update_req->SrcPhyaddr = src_phys;
	update_req->SrcLength = src_len;

	update_req->DstPhyaddr = dst_phys;
	update_req->DstLength = dst_len;

	return hsm_mem_check_dma_addr(src_phys, dst_phys);
}

static TEE_Result hsm_skcipher_update_ipc_request(struct hsm_skcipher_ctx *c, uint8_t last_block, 
											uint8_t *src, uint32_t src_len, uint8_t *dst, uint32_t dst_len)
{
	Hsm_MsgSrvType skcipher_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_SkcipherReq *skcipher_req = NULL;
	TEE_Result ret;
	uint32_t reply_id = HSM_INITIAL_REQ_ID - 1U;
	uint32_t req_id;
	uint8_t *dst_tmp = NULL;
#ifdef DDR_CACHE_COHERENCY
	uint8_t cache_flag = 0;
#endif /* DDR_CACHE_COHERENCY */

#ifdef DDR_CACHE_COHERENCY
	if ((0 == ((uintptr_t)dst & 0x3F)) && (0 == dst_len % DDR_CACHE_COHERENCY_SIZE)) {
		dst_tmp = dst;
	} else {
		dst_tmp = hsm_mem_alloc(dst_len, HSM_MEM_TYPE_ALIGN | HSM_MEM_TYPE_ZEROED);
		if (NULL == dst_tmp) {
			return TEE_ERROR_OUT_OF_MEMORY;
		}
		memcpy(dst_tmp, dst, dst_len);
		cache_flag = 1;
	}
#else
	dst_tmp = dst;
#endif /* DDR_CACHE_COHERENCY */

	req_id = c->hsm_req_id;

	memset((void*)&skcipher_msg, 0, sizeof(Hsm_MsgSrvType));

	skcipher_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_SYM;

	skcipher_req = &skcipher_msg.HsmSrv.CryptoReq.Srv.SymReq;

	ret = hsm_skcipher_update_ipc_prepare(skcipher_req, c, last_block, src, src_len, dst_tmp, dst_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
#ifdef DDR_CACHE_COHERENCY
		if (cache_flag) {
			hsm_mem_free(dst_tmp);
		}
#endif /* DDR_CACHE_COHERENCY */
		return ret;
	}

	cache_operation(TEE_CACHECLEAN, src, src_len);
	cache_operation(TEE_CACHEFLUSH, dst_tmp, dst_len);

	ret = hsm_crypto_ipc(&skcipher_msg, &reply_msg);
	if (reply_msg != NULL) {
		reply_id = reply_msg->HsmId;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("skcipher update ipc fail with code 0x%x", ret);
		c->hsm_req_id = (reply_id == HSM_INITIAL_REQ_ID) ? HSM_INITIAL_REQ_ID : req_id;
#ifdef DDR_CACHE_COHERENCY
		if (cache_flag) {
			hsm_mem_free(dst_tmp);
		}
#endif /* DDR_CACHE_COHERENCY */
		return ret;
	}

	if (req_id != reply_id) {
		EMSG("skcipher update req id check fail %d %d", req_id, reply_id);
#ifdef DDR_CACHE_COHERENCY
		if (cache_flag) {
			hsm_mem_free(dst_tmp);
		}
#endif /* DDR_CACHE_COHERENCY */
		return TEE_ERROR_GENERIC;
	}

	cache_operation(TEE_CACHEINVALIDATE, dst_tmp, dst_len);

#ifdef DDR_CACHE_COHERENCY
	if (cache_flag) {
		memcpy(dst, dst_tmp, dst_len);
		hsm_mem_free(dst_tmp);
	}
#endif /* DDR_CACHE_COHERENCY */

	return TEE_SUCCESS;
}

static TEE_Result hsm_skcipher_update_blocks(struct hsm_skcipher_ctx *c, struct drvcrypt_cipher_update *dupdate)
{
	TEE_Result res;
	uint8_t last_block;
	uint8_t *aligned_src = NULL;
	uint8_t *src;
	uint8_t *dst;
	uint32_t src_len;
	uint32_t dst_len;
	uint64_t src_addr;

	src_len = (uint32_t)dupdate->src.length;

	if (src_len % c->block_size) {
		EMSG("skcipher update data size %d must be block size aligned", src_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	src = dupdate->src.data;
	dst = dupdate->dst.data;
	dst_len = (uint32_t)dupdate->dst.length;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	src_addr = (uint64_t)dupdate->src.data;

	if (src_addr % 4U) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		aligned_src = calloc(1, src_len);
		if (aligned_src == NULL) {
			EMSG("skcipher update data alloc len %d fail", src_len);
			return TEE_ERROR_OUT_OF_MEMORY;
		}

		memcpy(aligned_src, src, src_len);
	} else {
		aligned_src = src;
	}

	last_block = 0;

	res = hsm_skcipher_update_ipc_request(c, last_block, aligned_src, src_len, dst, dst_len);

	if (src_addr % 4U) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(aligned_src);
	}

	return res;
}

/**
 * @brief Perform encrypt/decrypt operation
 *
 * @param[in] dupdate Operation update context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hsm_skcipher_update(struct drvcrypt_cipher_update *dupdate)
{
	struct hsm_skcipher_ctx *c = NULL;
	uint8_t last_src[32] = { 0 };
#ifdef DDR_CACHE_COHERENCY
	uint8_t last_dst[128] __attribute__((aligned(DDR_CACHE_COHERENCY_SIZE))) = { 0 };	//osr bug
#else
	uint8_t last_dst[80] = { 0 };	//osr bug
#endif /* DDR_CACHE_COHERENCY */
	size_t last_src_len;
	size_t last_dst_len;
	uint8_t last_block = 0;
	uint8_t *src;
	uint8_t *dst;
	uint32_t src_len;
	uint32_t dst_len;
	TEE_Result res;

	if (dupdate == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_skcipher_ctx(dupdate->ctx);

	if (c == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	src_len = (uint32_t)dupdate->src.length;

	/* final operation */
	if (dupdate->last) {
		last_block = 1;

		/* no need update last */
		if (src_len == 0U) {
			return TEE_SUCCESS;
		}
	
		if (src_len > 32U) {
			EMSG("skcipher last update length %d is larger than 32, please update first", src_len);
			return TEE_ERROR_NOT_SUPPORTED;
		}

		last_src_len = sizeof(last_src);
		last_dst_len = sizeof(last_dst);

		/* padding zero */
		memcpy(last_src, dupdate->src.data, src_len);
		cache_operation(TEE_CACHECLEAN, last_src, last_src_len);
		
		src = last_src;
		dst = last_dst;
		dst_len = (uint32_t)last_dst_len;
	} else {	
		return hsm_skcipher_update_blocks(c, dupdate);
	}

	res = hsm_skcipher_update_ipc_request(c, last_block, src, src_len, dst, dst_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	cache_operation(TEE_CACHEINVALIDATE, last_dst, last_dst_len);
	memcpy(dupdate->dst.data, last_dst, src_len);

	return TEE_SUCCESS;
}

/**
 * @brief  complete the skcipher operations
 *
 * @param[in] ctx Operation context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_skcipher_final(void *ctx)
{
	struct hsm_skcipher_ctx *c = NULL;
	Hsm_MsgSrvType skcipher_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_SkcipherReq *skcipher_req = NULL;
	TEE_Result ret;
	uint32_t reply_id = HSM_INITIAL_REQ_ID - 1U;

	if (ctx == NULL)
		return;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_skcipher_ctx(ctx);
	if (c == NULL)
		return;

	memset((void*)&skcipher_msg, 0, sizeof(Hsm_MsgSrvType));

	skcipher_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_SYM;

	skcipher_req = &skcipher_msg.HsmSrv.CryptoReq.Srv.SymReq;

	skcipher_req->SkcipherAlgo = c->skcipher_drv_algo;
	skcipher_req->SkcipherMode = c->skcipher_drv_mode;
	skcipher_req->ReqType = HSM_CRYPTO_REQUEST_FINAL;
	skcipher_req->ReqId = c->hsm_req_id;

	ret = hsm_crypto_ipc(&skcipher_msg, &reply_msg);
	if (reply_msg != NULL) {
		reply_id = reply_msg->HsmId;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("skcipher final ipc fail with code 0x%x", ret);
		c->hsm_req_id = (reply_id == HSM_INITIAL_REQ_ID) ? HSM_INITIAL_REQ_ID : c->hsm_req_id;
		return;
	}

	c->hsm_req_id = HSM_INITIAL_REQ_ID;

	return;
}

/**
 * @brief Copy cipher data context
 *
 * @param[in] dst_ctx destination crypto_cipher_ctx pointer
 * @param[in] src_ctx source crypto_cipher_ctx pointer
 *
 * @return NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_skcipher_copy_state(void *dst_ctx, void *src_ctx)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hsm_skcipher_ctx *src = to_hsm_skcipher_ctx(src_ctx);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hsm_skcipher_ctx *dst = to_hsm_skcipher_ctx(dst_ctx);

	memcpy(dst, src, sizeof(*dst));
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct drvcrypt_cipher hsm_driver_cipher = {
	.alloc_ctx = hsm_skcipher_allocate,
	.free_ctx = hsm_skcipher_free,
	.init = hsm_skcipher_init,
	.update = hsm_skcipher_update,
	.final = hsm_skcipher_final,
	.copy_state = hsm_skcipher_copy_state,
};

static TEE_Result hsm_register_cipher(void)
{
	return drvcrypt_register_cipher(&hsm_driver_cipher);
}
driver_init_late(hsm_register_cipher);

