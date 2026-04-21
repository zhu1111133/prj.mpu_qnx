 /* SPDX-License-Identifier: BSD-2-Clause */
 /*
  * Copyright (c) 2023, Horizon.ai - All Rights Reserved
  */

/**
 * @file hsm_hmac_drv.c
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
#include <drvcrypt_mac.h>

#include <hsm_crypto_ipc.h>

#include <hb_km_secure_key.h>
#include "hsm_ipc_service.h"

static const struct crypto_mac_ops hsm_hmac_ops;

/**
 * @struct hsm_hmac_ctx
 * Define the hmac hsm driver context
 * @NO{S06E08C05}
 */
struct hsm_hmac_ctx {
	struct crypto_mac_ctx hmac_ctx;		/**< hmac ctx from OPTEE crypto core */
	uint32_t		HashAlgo;			/**< hmac algorithm, used in HSM */
	size_t 			block_size;			/**< block size */
	uint32_t 		hsm_req_id;			/**< represent the operation process which is from HSM */
	
	bool 			last_update_flag;	/**< represent the operation process which is from HSM */
	const uint8_t 	*last_data;
	size_t 			last_len;
};

static struct hsm_hmac_ctx *to_hsm_hmac_ctx(struct crypto_mac_ctx *ctx)
{
	assert(ctx != NULL);

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	return container_of(ctx, struct hsm_hmac_ctx, hmac_ctx);
}

/**
 * @brief Allocate the HSM HMAC data context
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
static TEE_Result hsm_hmac_allocate(struct crypto_mac_ctx **ctx, uint32_t algo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	struct hsm_hmac_ctx *c = calloc(1, sizeof(*c));

	if (c == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	if (tee_get_hsm_hash_type(algo, &c->HashAlgo)) {
		EMSG("failed to get algo 0x%x hsm algo", algo);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(c);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	if (tee_hash_get_block_size(algo, &c->block_size)) {
		EMSG("failed to get algo 0x%x block size %ld", algo, c->block_size);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(c);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	c->hmac_ctx.ops = &hsm_hmac_ops;
	c->hsm_req_id = HSM_INITIAL_REQ_ID;

	*ctx = &c->hmac_ctx;

	return TEE_SUCCESS;
}

/**
 * @brief Free HSM HMAC data context resource
 *
 * @param[in] ctx HMAC context
 *
 * @return NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_hmac_free(struct crypto_mac_ctx *ctx)
{
	struct hsm_hmac_ctx *c = NULL;
	Hsm_MsgSrvType hmac_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_MacReq *hmac_req = NULL;
	TEE_Result ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_hmac_ctx(ctx);
	if (c == NULL) {
		return;
	}

	if (c->hsm_req_id != HSM_INITIAL_REQ_ID) {
		memset((void*)&hmac_msg, 0, sizeof(Hsm_MsgSrvType));

		hmac_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_MAC;

		hmac_req = &hmac_msg.HsmSrv.CryptoReq.Srv.MacReq;

		hmac_req->MacAlgo = HSM_ALGO_HMAC;
		hmac_req->ReqType = HSM_CRYPTO_REQUEST_DESTROY;
		hmac_req->ReqId = c->hsm_req_id;

		ret = hsm_crypto_ipc(&hmac_msg, &reply_msg);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (ret != TEE_SUCCESS) {
			EMSG("hmac destroy ipc fail with code 0x%x", ret);
		}
	}

	memset(c, 0, sizeof(*c));
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(c);
	c = NULL;

	return;
}

static TEE_Result hsm_hmac_init_prepare(Hsm_MacReq *hmac_req, uint32_t algo, const uint8_t *key, size_t len)
{
	Hsm_HmacInit *InitReq = NULL;

	InitReq = &hmac_req->Req.InitReq.HmacInit;

	hmac_req->MacAlgo = HSM_ALGO_HMAC;
	hmac_req->ReqType = HSM_CRYPTO_REQUEST_INIT;
	InitReq->HashMode = algo;

	if (key != NULL && len == HSM_KEY_ID_LENGTH) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		InitReq->KeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid((uint32_t)*((int64_t *)(void *)key));
	} else {
		EMSG("bad key data, hsm only support key id");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;

}

/**
 * @brief Initialization of the HMAC operation
 *
 * @param[in] ctx HMAC context
 * @param[in] key key data
 * @param[in] len key length
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_hmac_init(struct crypto_mac_ctx *ctx, const uint8_t *key, size_t len)
{
	struct hsm_hmac_ctx *c = NULL;
	Hsm_MsgSrvType hmac_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_MacReq *hmac_req = NULL;
	TEE_Result ret;
	uint32_t algo;

	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_hmac_ctx(ctx);
	if (c == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	algo = c->HashAlgo;

	memset((void*)&hmac_msg, 0, sizeof(Hsm_MsgSrvType));

	hmac_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_MAC;
	hmac_req = &hmac_msg.HsmSrv.CryptoReq.Srv.MacReq;

	ret = hsm_hmac_init_prepare(hmac_req, algo, key, len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		return ret;
	}

	ret = hsm_crypto_ipc(&hmac_msg, &reply_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("hmac init ipc fail with code 0x%x", ret);
		return ret;
	}

	c->hsm_req_id = reply_msg->HsmId;

	return TEE_SUCCESS;
}

static TEE_Result hsm_hmac_update_ipc_request(struct hsm_hmac_ctx *c, const uint8_t *data, size_t len)
{
	Hsm_MsgSrvType hmac_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_MacReq *hmac_req = NULL;
	Hsm_UpdateData *UpdateReq = NULL;
	TEE_Result ret;
	paddr_t data_phys = 0;	
	uint32_t reply_id = HSM_INITIAL_REQ_ID -1U;
	uint32_t req_id;

	req_id = c->hsm_req_id;

	memset((void*)&hmac_msg, 0, sizeof(Hsm_MsgSrvType));

	hmac_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_MAC;

	hmac_req = &hmac_msg.HsmSrv.CryptoReq.Srv.MacReq;
	UpdateReq = &hmac_req->Req.UpdateReq;

	hmac_req->MacAlgo = HSM_ALGO_HMAC;
	hmac_req->ReqType = HSM_CRYPTO_REQUEST_UPDATE;
	hmac_req->ReqId = req_id;

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	data_phys = virt_to_phys((void *)data);
		
	UpdateReq->SrcPhyaddr = data_phys;
	UpdateReq->SrcLength = (uint32_t)len;

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	cache_operation(TEE_CACHECLEAN, (void *)data, len);

	ret = hsm_crypto_ipc(&hmac_msg, &reply_msg);
	if (reply_msg != NULL) {
		reply_id = reply_msg->HsmId;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("hmac update ipc fail with code 0x%x", ret);
		c->hsm_req_id = (reply_id == HSM_INITIAL_REQ_ID) ? HSM_INITIAL_REQ_ID : req_id;
		return ret;
	}

	if (req_id != reply_id) {
		EMSG("hmac update req id check fail %d %d", req_id, reply_id);
		return TEE_ERROR_GENERIC;
	}

	return TEE_SUCCESS;
}


/**
 * @brief update message to be calculated
 *
 * @param[in] ctx HMAC context
 * @param[in] data holding the data to add to the message digest
 * @param[in] len data length
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_hmac_update(struct crypto_mac_ctx *ctx, const uint8_t *data, size_t len)
{
	struct hsm_hmac_ctx *c = NULL;

	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_hmac_ctx(ctx);
	if (c == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//calulate last block in final operation
	if (c->last_update_flag) {
		c->last_data = data;
		c->last_len = len;
		return TEE_SUCCESS;
	}

	if (len % c->block_size) {
		EMSG("hmac update data size %ld must be block size %ld aligned", len, c->block_size);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return hsm_hmac_update_ipc_request(c, data, len);
}

static void hsm_hmac_set_last_flag(struct crypto_mac_ctx *ctx)
{
	struct hsm_hmac_ctx *c = NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_hmac_ctx(ctx);

	assert(c != NULL);

	c->last_update_flag = true;

	return;
}

static void hsm_hmac_final_preapre(Hsm_MacReq *hmac_req, uint32_t req_id, struct hsm_hmac_ctx *c, uint8_t *digest, size_t len)
{
	Hsm_UpdateData *FinalReq = NULL;
	paddr_t digest_phys = 0;
	size_t update_len;

	FinalReq = &hmac_req->Req.FinalReq;

	hmac_req->MacAlgo = HSM_ALGO_HMAC;
	hmac_req->ReqType = HSM_CRYPTO_REQUEST_FINAL;
	hmac_req->ReqId = req_id;

	update_len = c->last_len;

	//update last block
	if (c->last_update_flag && update_len != 0U) {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		FinalReq->SrcPhyaddr = virt_to_phys((void *)c->last_data);
		FinalReq->SrcLength = (uint32_t)update_len;
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		cache_operation(TEE_CACHECLEAN, (void *)c->last_data, update_len);
	}

	digest_phys = virt_to_phys(digest);
		
	FinalReq->DstPhyaddr = digest_phys;
	FinalReq->DstLength = (uint32_t)len;

	return;
}

/**
 * @brief finalize the message digest operation and output the digest
 *
 * @param[in] ctx hmac context
 * @param[out] digest filled with the message digest
 * @param[in] len digest length
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_hmac_final(struct crypto_mac_ctx *ctx, uint8_t *digest, size_t len)
{
	struct hsm_hmac_ctx *c = NULL;
	Hsm_MsgSrvType hmac_msg;
	Hsm_MacReq *hmac_req = NULL;
	Hsm_CryptoReply *reply_msg = NULL;
	TEE_Result ret;
	uint32_t req_id;
	uint32_t reply_id = HSM_INITIAL_REQ_ID -1U;
#ifdef DDR_CACHE_COHERENCY
	uint8_t digest_tmp[64] __attribute__((aligned(64))) = {0};
#else
	void *digest_tmp = NULL;
#endif /* DDR_CACHE_COHERENCY */


	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_hmac_ctx(ctx);
	if (c == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

#ifdef DDR_CACHE_COHERENCY
	memcpy(digest_tmp, digest, len);
#else
	digest_tmp = digest;
#endif /* DDR_CACHE_COHERENCY */

	req_id = c->hsm_req_id;

	memset((void*)&hmac_msg, 0, sizeof(Hsm_MsgSrvType));

	hmac_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_MAC;

	hmac_req = &hmac_msg.HsmSrv.CryptoReq.Srv.MacReq;

	hsm_hmac_final_preapre(hmac_req, req_id, c, digest_tmp, len);

	cache_operation(TEE_CACHEFLUSH, digest_tmp, len);

	ret = hsm_crypto_ipc(&hmac_msg, &reply_msg);
	if (reply_msg != NULL) {
		reply_id = reply_msg->HsmId;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("hmac final ipc fail with code 0x%x", ret);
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
 * @brief Copy HMAC data context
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
static void hsm_hmac_copy_state(struct crypto_mac_ctx *dst_ctx, struct crypto_mac_ctx *src_ctx)
{
	struct hsm_hmac_ctx *src = to_hsm_hmac_ctx(src_ctx);
	struct hsm_hmac_ctx *dst = to_hsm_hmac_ctx(dst_ctx);

	memcpy(dst, src, sizeof(*dst));
}

/*
 * Registration of the HMAC driver
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct crypto_mac_ops hsm_hmac_ops = {
	.init = hsm_hmac_init,
	.update = hsm_hmac_update,
	.set_last_flag = hsm_hmac_set_last_flag,
	.final = hsm_hmac_final,
	.free_ctx = hsm_hmac_free,
	.copy_state = hsm_hmac_copy_state,
};

static TEE_Result hsm_register_hmac(void)
{
	return drvcrypt_register_hmac(&hsm_hmac_allocate);
}

driver_init_late(hsm_register_hmac);

