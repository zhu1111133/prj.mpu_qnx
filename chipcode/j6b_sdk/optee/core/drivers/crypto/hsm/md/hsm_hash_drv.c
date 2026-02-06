/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2023, Horizon.ai - All Rights Reserved
 */

/**
 * @file hsm_hash_drv.c
 *
 * @NO{S06E08C05I}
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
#include <drvcrypt_hash.h>

#include <hsm_crypto_ipc.h>
#include "hsm_ipc_service.h"

/**
 * @struct hsm_cmac_ctx
 * Define the cmac hsm driver context
 * @NO{S06E08C05}
 */
struct hsm_hash_ctx {
	struct crypto_hash_ctx hash_ctx;	/**< hash ctx from OPTEE crypto core */
	uint32_t		HashAlgo;			/**< hash algorithm, used in HSM */
	uint32_t 		flag;
	size_t 			block_size;			/**< block size */
	uint32_t 		hsm_req_id;			/**< represent the operation process which is from HSM */
	
	bool 			last_update_flag;	/**< represent the operation process which is from HSM */
	const uint8_t 	*last_data;
	size_t 			last_len;
	size_t 			total_len;
};

static const struct crypto_hash_ops hsm_hash_ops;


static struct hsm_hash_ctx *to_hsm_hash_ctx(struct crypto_hash_ctx *ctx)
{
	assert(ctx != NULL);

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	return container_of(ctx, struct hsm_hash_ctx, hash_ctx);
}

TEE_Result tee_get_hsm_hash_type(uint32_t tee_hash_algo, uint32_t *hsm_hash_algo)
{
	assert(hsm_hash_algo != NULL);
	
	switch (tee_hash_algo) {
	case TEE_ALG_SHA224:
	case TEE_ALG_HMAC_SHA224:
		*hsm_hash_algo = HSM_HASH_SHA224;
		break;
	case TEE_ALG_SHA256:
	case TEE_ALG_HMAC_SHA256:
		*hsm_hash_algo = HSM_HASH_SHA256;
		break;
	case TEE_ALG_SHA384:
	case TEE_ALG_HMAC_SHA384:
		*hsm_hash_algo = HSM_HASH_SHA384;
		break;
	case TEE_ALG_SHA512:
	case TEE_ALG_HMAC_SHA512:
		*hsm_hash_algo = HSM_HASH_SHA512;
		break;
	case TEE_ALG_SHA3_224:
	case TEE_ALG_HMAC_SHA3_224:
		*hsm_hash_algo = HSM_HASH_SHA3_224;
		break;
	case TEE_ALG_SHA3_256:
	case TEE_ALG_HMAC_SHA3_256:
		*hsm_hash_algo = HSM_HASH_SHA3_256;
		break;
	case TEE_ALG_SHA3_384:
	case TEE_ALG_HMAC_SHA3_384:
		*hsm_hash_algo = HSM_HASH_SHA3_384;
		break;
	case TEE_ALG_SHA3_512:
	case TEE_ALG_HMAC_SHA3_512:
		*hsm_hash_algo = HSM_HASH_SHA3_512;
		break;
	case TEE_ALG_SM3:
	case TEE_ALG_HMAC_SM3:
		*hsm_hash_algo = HSM_HASH_SM3_256;
		break;
	default:
		return TEE_ERROR_NOT_IMPLEMENTED;
	}

	return TEE_SUCCESS;
}

/**
 * @brief Allocate the HSM HASH data context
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
static TEE_Result hsm_hash_allocate(struct crypto_hash_ctx **ctx, uint32_t algo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	struct hsm_hash_ctx *c = calloc(1, sizeof(*c));

	if (c == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;
	
	if (tee_get_hsm_hash_type(algo, &c->HashAlgo)) {
		EMSG("fail to get algo 0x%x hsm algo", algo);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(c);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	if (tee_hash_get_block_size(algo, &c->block_size)) {
		EMSG("fail to get algo 0x%x block size %ld", algo, c->block_size);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(c);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	c->hash_ctx.ops = &hsm_hash_ops;
	c->hsm_req_id = HSM_INITIAL_REQ_ID;

	*ctx = &c->hash_ctx;

	return TEE_SUCCESS;
}

/**
 * @brief Free HSM HASH data context resource
 *
 * @param[in] ctx HASH context
 *
 * @return NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_hash_free(struct crypto_hash_ctx *ctx)
{
	struct hsm_hash_ctx *c = NULL;
	Hsm_MsgSrvType hash_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_HashReq *hash_req = NULL;
	TEE_Result ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_hash_ctx(ctx);
	if (c == NULL) {
		return;
	}

	if (c->hsm_req_id != HSM_INITIAL_REQ_ID) {
		memset((void*)&hash_msg, 0, sizeof(Hsm_MsgSrvType));

		hash_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_HASH;

		hash_req = &hash_msg.HsmSrv.CryptoReq.Srv.HashReq;

		hash_req->HashAlgo = HSM_ALGO_HASH;
		hash_req->ReqType = HSM_CRYPTO_REQUEST_DESTROY;
		hash_req->ReqId = c->hsm_req_id;

		ret = hsm_crypto_ipc(&hash_msg, &reply_msg);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (ret != TEE_SUCCESS) {
			EMSG("hash destroy ipc fail with code 0x%x", ret);
		}
	}

	memset(c, 0, sizeof(*c));
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(c);
	c = NULL;

	return;
}


/**
 * @brief Initialization of the hash operation
 *
 * @param[in] ctx HASH context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_hash_primary_init(struct crypto_hash_ctx *ctx)
{
	struct hsm_hash_ctx *c = NULL;

	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_hash_ctx(ctx);
	if (c == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	c->flag |= HSM_HASH_PRIMARY_INIT;

	return TEE_SUCCESS;
}

/**
 * @brief update message to be calculated
 *
 * @param[in] ctx hash context
 * @param[in] data holding the data to add to the message digest
 * @param[in] len data length
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_hash_secondary_init(struct hsm_hash_ctx *c)
{
	Hsm_MsgSrvType hash_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_HashReq *hash_req = NULL;
	Hsm_HashInit *InitReq = NULL;
	TEE_Result ret;

	if (c == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if ((c->flag & HSM_HASH_PRIMARY_INIT) == 0U) {
		EMSG("hash primary init not set");
		return TEE_ERROR_BAD_STATE;
	}

	memset((void*)&hash_msg, 0, sizeof(Hsm_MsgSrvType));

	hash_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_HASH;

	hash_req = &hash_msg.HsmSrv.CryptoReq.Srv.HashReq;
	InitReq = &hash_req->Req.InitReq;

	hash_req->HashAlgo = HSM_ALGO_HASH;
	hash_req->ReqType = HSM_CRYPTO_REQUEST_INIT;
	InitReq->HashMode = c->HashAlgo;

	ret = hsm_crypto_ipc(&hash_msg, &reply_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("hash init ipc fail with code 0x%x", ret);
		return ret;
	}

	c->hsm_req_id = reply_msg->HsmId;

	c->flag |= HSM_HASH_SECONDARY_INIT;

	return TEE_SUCCESS;
}


static TEE_Result hsm_hash_update_ipc_request(struct hsm_hash_ctx *c, const uint8_t *data, size_t len)
{
	Hsm_MsgSrvType hash_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_HashReq *hash_req = NULL;
	Hsm_UpdateData *UpdateReq = NULL;
	TEE_Result ret;
	paddr_t data_phys = 0;	
	uint32_t reply_id = HSM_INITIAL_REQ_ID - 1U;
	uint32_t req_id;

	req_id = c->hsm_req_id;

	memset((void*)&hash_msg, 0, sizeof(Hsm_MsgSrvType));

	hash_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_HASH;

	hash_req = &hash_msg.HsmSrv.CryptoReq.Srv.HashReq;
	UpdateReq = &hash_req->Req.UpdateReq;

	hash_req->HashAlgo = HSM_ALGO_HASH;
	hash_req->ReqType = HSM_CRYPTO_REQUEST_UPDATE;
	hash_req->ReqId = req_id;

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	data_phys = virt_to_phys((void *)data);
		
	UpdateReq->SrcPhyaddr = data_phys;
	UpdateReq->SrcLength = (uint32_t)len;

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	cache_operation(TEE_CACHECLEAN, (void *)data, len);

	ret = hsm_crypto_ipc(&hash_msg, &reply_msg);
	if (reply_msg != NULL) {
		reply_id = reply_msg->HsmId;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("hash update ipc fail with code 0x%x", ret);
		c->hsm_req_id = (reply_id == HSM_INITIAL_REQ_ID) ? HSM_INITIAL_REQ_ID : req_id;
		return ret;
	}

	c->total_len += len;

	if (req_id != reply_id) {
		EMSG("hash update req id check fail %d %d", req_id, reply_id);
		return TEE_ERROR_GENERIC;
	}

	return TEE_SUCCESS;
}

/**
 * @brief update message to be calculated
 *
 * @param[in] ctx hash context
 * @param[in] data holding the data to add to the message digest
 * @param[in] len data length
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_hash_update(struct crypto_hash_ctx *ctx, const uint8_t *data, size_t len)
{
	struct hsm_hash_ctx *c = NULL;
	TEE_Result ret;

	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_hash_ctx(ctx);
	if (c == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if ((c->flag & HSM_HASH_SECONDARY_INIT) == 0U) {
		ret = hsm_hash_secondary_init(c);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (ret != TEE_SUCCESS) {
			EMSG("hash secondary init fail with code 0x%x", ret);
			return ret;
		}
	}

	if (c->flag != HSM_HASH_INIT_DONE) {
		EMSG("hash update check flag %d fail", c->flag);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//calulate last block in final operation
	if (c->last_update_flag) {
		c->last_data = data;
		c->last_len = len;
		return TEE_SUCCESS;
	}

	if (len % c->block_size) {
		EMSG("hash update data size %ld must be block size %ld aligned", len, c->block_size);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return hsm_hash_update_ipc_request(c, data, len);
}

static void hsm_hash_set_last_flag(struct crypto_hash_ctx *ctx)
{
	struct hsm_hash_ctx *c = NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_hash_ctx(ctx);

	assert(c != NULL);

	c->last_update_flag = true;

	return;
}

static void hsm_hash_final_preapre(Hsm_HashReq *hash_req, uint32_t req_id, struct hsm_hash_ctx *c, uint8_t *digest, size_t len)
{
	Hsm_UpdateData *FinalReq = NULL;
	paddr_t digest_phys = 0;

	FinalReq = &hash_req->Req.FinalReq;

	hash_req->HashAlgo = HSM_ALGO_HASH;
	hash_req->ReqType = HSM_CRYPTO_REQUEST_FINAL;
	hash_req->ReqId = req_id;

	//update last block
	if (c->last_update_flag && c->last_len != 0U) {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		FinalReq->SrcPhyaddr = virt_to_phys((void *)c->last_data);
		FinalReq->SrcLength = (uint32_t)c->last_len;
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		cache_operation(TEE_CACHECLEAN, (void *)c->last_data, c->last_len);
	}

	digest_phys = virt_to_phys(digest);
		
	FinalReq->DstPhyaddr = digest_phys;
	FinalReq->DstLength = (uint32_t)len;

	return;
}


/**
 * @brief finalize the message digest operation and output the digest
 *
 * @param[in] ctx hash context
 * @param[out] digest filled with the message digest
 * @param[in] len digest length
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_hash_final(struct crypto_hash_ctx *ctx, uint8_t *digest, size_t len)
{
	struct hsm_hash_ctx *c = NULL;
	Hsm_MsgSrvType hash_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_HashReq *hash_req = NULL;
	TEE_Result ret;
	uint32_t req_id;
	uint32_t reply_id = HSM_INITIAL_REQ_ID - 1U;
#ifdef DDR_CACHE_COHERENCY
	uint8_t digest_tmp[64] __attribute__((aligned(64))) = {0};
#else
	void *digest_tmp = NULL;
#endif /* DDR_CACHE_COHERENCY */

	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_hash_ctx(ctx);
	if (c == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if ((c->total_len == 0U) && (c->flag & HSM_HASH_SECONDARY_INIT) == 0U) {
		ret = hsm_hash_secondary_init(c);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (ret != TEE_SUCCESS) {
			EMSG("hash secondary init fail with code 0x%x", ret);
			return ret;
		}
	}

	if (c->flag != HSM_HASH_INIT_DONE) {
		EMSG("hash final check flag %d fail", c->flag);
		return TEE_ERROR_BAD_PARAMETERS;
	}

#ifdef DDR_CACHE_COHERENCY
	memcpy(digest_tmp, digest, len);
#else
	digest_tmp = digest;
#endif /* DDR_CACHE_COHERENCY */

	req_id = c->hsm_req_id;

	memset((void*)&hash_msg, 0, sizeof(Hsm_MsgSrvType));

	hash_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_HASH;

	hash_req = &hash_msg.HsmSrv.CryptoReq.Srv.HashReq;

	hsm_hash_final_preapre(hash_req, req_id, c, digest_tmp, len);

	cache_operation(TEE_CACHEFLUSH, digest_tmp, len);

	ret = hsm_crypto_ipc(&hash_msg, &reply_msg);
	if (reply_msg != NULL) {
		reply_id = reply_msg->HsmId;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("hash final ipc fail with code 0x%x", ret);
		c->hsm_req_id = (reply_id == HSM_INITIAL_REQ_ID) ? HSM_INITIAL_REQ_ID : c->hsm_req_id;
		return ret;
	}

	c->hsm_req_id = HSM_INITIAL_REQ_ID;

	cache_operation(TEE_CACHEINVALIDATE, digest_tmp, len);

#ifdef DDR_CACHE_COHERENCY
	memcpy(digest, digest_tmp, len);
#endif /* DDR_CACHE_COHERENCY */

	return ret;
}

/**
 * @brief Copy hash data context
 *
 * @param[in] dst_ctx destination crypto_mac_ctx pointer
 * @param[in] src_ctx source crypto_mac_ctx pointer
 *
 * @return NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_hash_copy_state(struct crypto_hash_ctx *dst_ctx, struct crypto_hash_ctx *src_ctx)
{
	struct hsm_hash_ctx *src = to_hsm_hash_ctx(src_ctx);
	struct hsm_hash_ctx *dst = to_hsm_hash_ctx(dst_ctx);

	memcpy(dst, src, sizeof(*dst));
}

/*
 * Registration of the HASH driver
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct crypto_hash_ops hsm_hash_ops = {
	.init = hsm_hash_primary_init,
	.update = hsm_hash_update,
	.set_last_flag = hsm_hash_set_last_flag,
	.final = hsm_hash_final,
	.free_ctx = hsm_hash_free,
	.copy_state = hsm_hash_copy_state,
};

static TEE_Result hsm_register_hash(void)
{
	return drvcrypt_register_hash(&hsm_hash_allocate);
}

driver_init_late(hsm_register_hash);

