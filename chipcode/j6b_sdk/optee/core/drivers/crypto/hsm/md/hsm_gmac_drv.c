/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2023, Horizon.ai - All Rights Reserved
 */

/**
 * @file hsm_gmac_drv.c
 *
 * @NO{S06E08C05I}
 * @ASIL{B}
 */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <tee_api_types.h>
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>
#include <tee/tee_cryp_utl.h>

#include <hsm_crypto_drv.h>
#include <drvcrypt.h>

#include <hsm_crypto_ipc.h>

#include <hb_km_secure_key.h>
#include "hsm_ipc_service.h"

static TEE_Result hsm_gmac_ipc_request(Hsm_MsgSrvType *gmac_msg, Hsm_OneShot *Req, uint8_t *msg, uint32_t msg_len, uint8_t *mac, uint32_t *mac_len)
{
	TEE_Result ret;
	Hsm_CryptoReply *reply_msg = NULL;
	paddr_t data_phys = 0;
	paddr_t digest_phys = 0;
#ifdef DDR_CACHE_COHERENCY
	uint8_t mac_tmp[64] __attribute__((aligned(64))) = {0};
#else
	void *mac_tmp = NULL;
#endif /* DDR_CACHE_COHERENCY */

#ifdef DDR_CACHE_COHERENCY
	memcpy(mac_tmp, mac, *mac_len);
#else
	mac_tmp = mac;
#endif /* DDR_CACHE_COHERENCY */

	data_phys = virt_to_phys((void *)msg);

	digest_phys = virt_to_phys((void *)mac_tmp);

	Req->SrcPhyaddr = data_phys;
	Req->SrcLength = msg_len;

	Req->DstPhyaddr = digest_phys;
	Req->DstLength = *mac_len;

	Req->KeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid(Req->KeyId);

	cache_operation(TEE_CACHECLEAN, msg, msg_len);
	cache_operation(TEE_CACHEFLUSH, mac_tmp, *mac_len);

	ret = hsm_crypto_ipc(gmac_msg, &reply_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("gmac onshot ipc fail with code 0x%x", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	cache_operation(TEE_CACHEINVALIDATE, mac_tmp, *mac_len);

	*mac_len = reply_msg->OutLen;

#ifdef DDR_CACHE_COHERENCY
	memcpy(mac, mac_tmp, *mac_len);
#endif /* DDR_CACHE_COHERENCY */

out:
	return ret;
}

/**
 * @brief finalize the message digest operation and output the digest
 *
 * @param[in] ctx gmac context
 * @param[out] digest filled with the message digest
 * @param[in] len digest length
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_gmac_generate_oneshot(struct gmac_ctx *ctx, uint8_t *msg, uint32_t pad_msg_len, uint32_t msg_len, uint8_t *mac, uint32_t *mac_len)
{
	Hsm_MsgSrvType gmac_msg;
	Hsm_MacReq *gmac_req = NULL;
	Hsm_OneShot *OneShotReq = NULL;
	uint32_t block_size = 0;

	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	memset((void*)&gmac_msg, 0, sizeof(Hsm_MsgSrvType));

	gmac_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_MAC;

	gmac_req = &gmac_msg.HsmSrv.CryptoReq.Srv.MacReq;
	OneShotReq = &gmac_req->Req.OneShotReq;

	gmac_req->MacAlgo = HSM_ALGO_GMAC;
	gmac_req->ReqType = HSM_CRYPTO_REQUEST_ONESHOT;

	OneShotReq->KeyId = (uint32_t)ctx->keyid;
	memcpy(OneShotReq->Iv, ctx->iv, ctx->ivlen);
	OneShotReq->IvLength = ctx->ivlen;

	switch (ctx->algo) {
	case TEE_ALG_AES_GMAC:
		OneShotReq->CipherAlgo = HSM_MAC_ALGO_AES;
		block_size = 16;
		break;
	case TEE_ALG_SM4_GMAC:
		OneShotReq->CipherAlgo = HSM_MAC_ALGO_SM4;
		block_size = 16;
		break;
	default:
		return TEE_ERROR_BAD_PARAMETERS;
	}

	/* if msg_len is not block aligned */
	if (pad_msg_len % block_size != 0U) {
		EMSG("mseeage len %d is bot block aligned", pad_msg_len);
		return TEE_ERROR_BAD_FORMAT;
	}

	return hsm_gmac_ipc_request(&gmac_msg, OneShotReq, msg, msg_len, mac, mac_len);
}


