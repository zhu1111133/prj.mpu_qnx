/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2023, Horizon.ai - All Rights Reserved
 */

/**
 * @file hsm_cmac_drv.c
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

static const struct crypto_mac_ops hsm_cmac_ops;

/**
 * @struct hsm_cmac_ctx
 * Define the cmac hsm driver context
 * @NO{S06E08C05}
 */
struct hsm_cmac_ctx {
	struct crypto_mac_ctx cmac_ctx;			/**< cmac ctx from OPTEE crypto core */
	uint32_t			cipher_algo;		/**< cmac algorithm, used in HSM */
	size_t 				block_size;			/**< block size */
	uint32_t 			hsm_req_id;			/**< represent the operation process which is from HSM */
	bool 				last_update_flag;	/**< represent the operation process which is from HSM */
	size_t 				last_len;
	size_t 				total_len;
	uint8_t 			last_block[16];
}__attribute__((aligned(4)));

static struct hsm_cmac_ctx *to_hsm_cmac_ctx(struct crypto_mac_ctx *ctx)
{
	assert(ctx != NULL);

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	return container_of(ctx, struct hsm_cmac_ctx, cmac_ctx);
}

/**
 * @brief Allocate the HSM CMAC data context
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
static TEE_Result hsm_cmac_allocate(struct crypto_mac_ctx **ctx, uint32_t algo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	struct hsm_cmac_ctx *c = calloc(1, sizeof(*c));

	if (c == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	switch (algo) {
	case TEE_ALG_AES_CMAC:
		c->cipher_algo = HSM_MAC_ALGO_AES;
		break;
	case TEE_ALG_SM4_CMAC:
		c->cipher_algo = HSM_MAC_ALGO_SM4;
		break;
	default:
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(c);
		return TEE_ERROR_NOT_IMPLEMENTED;
	}

	if (tee_cipher_get_block_size(algo, &c->block_size)) {
		EMSG("fail to get algo 0x%x block size %ld", algo, c->block_size);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(c);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	c->cmac_ctx.ops = &hsm_cmac_ops;
	c->hsm_req_id = HSM_INITIAL_REQ_ID;
	*ctx = &c->cmac_ctx;
	return TEE_SUCCESS;
}


/**
 * @brief Free HSM CMAC data context resource
 *
 * @param[in] ctx CMAC context
 *
 * @return NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_cmac_free(struct crypto_mac_ctx *ctx)
{
	struct hsm_cmac_ctx *c = NULL;
	Hsm_MsgSrvType cmac_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_MacReq *cmac_req = NULL;
	TEE_Result ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_cmac_ctx(ctx);
	if (c == NULL) {
		return;
	}

	if (c->hsm_req_id != HSM_INITIAL_REQ_ID) {
		memset((void*)&cmac_msg, 0, sizeof(Hsm_MsgSrvType));

		cmac_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_MAC;

		cmac_req = &cmac_msg.HsmSrv.CryptoReq.Srv.MacReq;

		cmac_req->MacAlgo = HSM_ALGO_CMAC;
		cmac_req->ReqType = HSM_CRYPTO_REQUEST_DESTROY;
		cmac_req->ReqId = c->hsm_req_id;

		ret = hsm_crypto_ipc(&cmac_msg, &reply_msg);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (ret != TEE_SUCCESS) {
			EMSG("cmac destroy ipc fail with code 0x%x", ret);
		}
	}

	memset(c, 0, sizeof(*c));
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(c);
	c = NULL;

	return;
}


/**
 * @brief Initialization of the CMAC operation
 *
 * @param[in] ctx CMAC context
 * @param[in] key key data
 * @param[in] len key length
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_cmac_init(struct crypto_mac_ctx *ctx, const uint8_t *key, size_t len)
{
	struct hsm_cmac_ctx *c = NULL;
	Hsm_MsgSrvType cmac_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_MacReq *cmac_req = NULL;
	Hsm_CmacInit *InitReq = NULL;
	TEE_Result ret;

	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_cmac_ctx(ctx);
	if (c == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	memset((void*)&cmac_msg, 0, sizeof(Hsm_MsgSrvType));

	cmac_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_MAC;

	cmac_req = &cmac_msg.HsmSrv.CryptoReq.Srv.MacReq;
	InitReq = &cmac_req->Req.InitReq.CmacInit;

	cmac_req->MacAlgo = HSM_ALGO_CMAC;
	cmac_req->ReqType = HSM_CRYPTO_REQUEST_INIT;
	InitReq->CipherAlgo = c->cipher_algo;

	if (key != NULL && len == HSM_KEY_ID_LENGTH) {	
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		InitReq->KeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid((uint32_t)*((int64_t *)(void *)key));
	} else {
		EMSG("bad key data, hsm only support key id");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	ret = hsm_crypto_ipc(&cmac_msg, &reply_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("cmac init ipc fail with code 0x%x", ret);
		return ret;
	}

	c->hsm_req_id = reply_msg->HsmId;

	return TEE_SUCCESS;
}

static void hsm_cmac_set_last_flag(struct crypto_mac_ctx *ctx)
{
	struct hsm_cmac_ctx *c = NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_cmac_ctx(ctx);

	assert(c != NULL);

	c->last_update_flag = true;

	return;
}

static TEE_Result hsm_cmac_update_ipc_request(struct hsm_cmac_ctx *c, const uint8_t *update_data, size_t update_len)
{
	Hsm_MsgSrvType cmac_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_MacReq *cmac_req = NULL;
	Hsm_UpdateData *UpdateReq = NULL;
	TEE_Result ret;
	paddr_t data_phys = 0;	
	uint32_t reply_id = HSM_INITIAL_REQ_ID - 1U;
	uint32_t req_id;

	req_id = c->hsm_req_id;

	memset((void*)&cmac_msg, 0, sizeof(Hsm_MsgSrvType));

	cmac_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_MAC;

	cmac_req = &cmac_msg.HsmSrv.CryptoReq.Srv.MacReq;
	UpdateReq = &cmac_req->Req.UpdateReq;

	cmac_req->MacAlgo = HSM_ALGO_CMAC;
	cmac_req->ReqType = HSM_CRYPTO_REQUEST_UPDATE;
	cmac_req->ReqId = req_id;

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	data_phys = virt_to_phys((void *)update_data);
		
	UpdateReq->SrcPhyaddr = data_phys;
	UpdateReq->SrcLength = (uint32_t)update_len;

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	cache_operation(TEE_CACHECLEAN, (void *)update_data, update_len);

	ret = hsm_crypto_ipc(&cmac_msg, &reply_msg);
	if (reply_msg != NULL) {
		reply_id = reply_msg->HsmId;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("cmac update ipc fail with code 0x%x", ret);
		c->hsm_req_id = (reply_id== HSM_INITIAL_REQ_ID) ? HSM_INITIAL_REQ_ID : req_id;
		return ret;
	}

	if (req_id != reply_id) {
		EMSG("cmac update req id check fail %d %d", req_id, reply_id);
		return TEE_ERROR_GENERIC;
	}

	c->total_len += update_len;

	return ret;
}

/**
 * @brief update message to be calculated
 *
 * @param[in] ctx CMAC context
 * @param[in] data holding the data to add to the message digest
 * @param[in] len data length
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_cmac_update(struct crypto_mac_ctx *ctx, const uint8_t *data, size_t len)
{
	struct hsm_cmac_ctx *c = NULL;
	const uint8_t *update_data = NULL;
	size_t update_len = 0;
	size_t remain_len = 0;

	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_cmac_ctx(ctx);

	if (c == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	/* final operation */
	if (c->last_update_flag) {
		remain_len = len % c->block_size;
		/* remian length is less than one block */
		if (remain_len) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			memcpy(c->last_block, data + len - remain_len, remain_len);
			c->last_len = remain_len;
		}
		
		update_len = len - remain_len;
		/* final data len is larger than one block, update first */
		if (update_len) {
			update_data = data;
		} else {
			return TEE_SUCCESS;
		}
	} else {
		/* update blocks */
		update_data = data;
		update_len = len;
	}

	if (update_len == 0U) {
		return TEE_SUCCESS;
	}

	if (update_len % c->block_size) {
		EMSG("cmac update data size %ld must be block size aligned", len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return hsm_cmac_update_ipc_request(c, update_data, update_len);
}

static void hsm_cmac_final_preapre(Hsm_MacReq *cmac_req, uint32_t req_id, struct hsm_cmac_ctx *c, uint8_t *digest, size_t len)
{
	Hsm_UpdateData *FinalReq = NULL;
	paddr_t digest_phys = 0;

	FinalReq = &cmac_req->Req.FinalReq;

	cmac_req->MacAlgo = HSM_ALGO_CMAC;
	cmac_req->ReqType = HSM_CRYPTO_REQUEST_FINAL;
	cmac_req->ReqId = req_id;

	//update last block
	if (c->last_update_flag && c->last_len != 0U) {
		FinalReq->SrcPhyaddr = virt_to_phys((void *)c->last_block);
		FinalReq->SrcLength = (uint32_t)c->last_len;
		cache_operation(TEE_CACHECLEAN, c->last_block, c->last_len);
	}

	digest_phys = virt_to_phys(digest);
		
	FinalReq->DstPhyaddr = digest_phys;
	FinalReq->DstLength = (uint32_t)len;

	return;
}

/**
 * @brief finalize the message digest operation and output the digest
 *
 * @param[in] ctx cmac context
 * @param[out] digest filled with the message digest
 * @param[in] len digest length
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_cmac_final(struct crypto_mac_ctx *ctx, uint8_t *digest, size_t len)
{
	struct hsm_cmac_ctx *c = NULL;
	Hsm_MsgSrvType cmac_msg;
	Hsm_MacReq *cmac_req = NULL;
	Hsm_CryptoReply *reply_msg = NULL;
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
	c = to_hsm_cmac_ctx(ctx);

	if (c == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

#ifdef DDR_CACHE_COHERENCY
	memcpy(digest_tmp, digest, len);
#else
	digest_tmp = digest;
#endif /* DDR_CACHE_COHERENCY */

	req_id = c->hsm_req_id;

	memset((void*)&cmac_msg, 0, sizeof(Hsm_MsgSrvType));

	cmac_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_MAC;
	cmac_req = &cmac_msg.HsmSrv.CryptoReq.Srv.MacReq;

	hsm_cmac_final_preapre(cmac_req, req_id, c, digest_tmp, len);

	cache_operation(TEE_CACHEFLUSH, digest_tmp, len);

	ret = hsm_crypto_ipc(&cmac_msg, &reply_msg);
	if (reply_msg != NULL) {
		reply_id = reply_msg->HsmId;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("cmac final ipc fail with code 0x%x", ret);
		c->hsm_req_id = (reply_id == HSM_INITIAL_REQ_ID) ? HSM_INITIAL_REQ_ID : req_id;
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
 * @brief Copy CMAC data context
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
static void hsm_cmac_copy_state(struct crypto_mac_ctx *dst_ctx, struct crypto_mac_ctx *src_ctx)
{
	struct hsm_cmac_ctx *src = to_hsm_cmac_ctx(src_ctx);
	struct hsm_cmac_ctx *dst = to_hsm_cmac_ctx(dst_ctx);

	memcpy(dst, src, sizeof(*dst));
}

/*
 * Registration of the CMAC driver
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct crypto_mac_ops hsm_cmac_ops = {
	.init = hsm_cmac_init,
	.update = hsm_cmac_update,
	.set_last_flag = hsm_cmac_set_last_flag,
	.final = hsm_cmac_final,
	.free_ctx = hsm_cmac_free,
	.copy_state = hsm_cmac_copy_state,
};

static TEE_Result hsm_register_cmac(void)
{
	TEE_Result res;

	res =  drvcrypt_register_cmac(&hsm_cmac_allocate);
	return res;
}

driver_init_late(hsm_register_cmac);

