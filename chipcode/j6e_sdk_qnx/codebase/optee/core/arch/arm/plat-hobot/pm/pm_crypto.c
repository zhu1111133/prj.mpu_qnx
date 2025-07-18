// SPDX-License-Identifier: BSD-2-Clause
/*
* Copyright (c) 2024, Horizon
*/
/**
 * @file pm_crypto.c
 *
 * @NO{S06E07C02}
 * @ASIL{B}
 */

#include <stdint.h>
#include <trace.h>
#include <compiler.h>
#include <types_ext.h>
#include <mm/core_memprot.h>
#include <mm/core_mmu.h>
#include <tee/cache.h>

#include "hsm_interface.h"
#include "hsm_ipc_service.h"
#include "pm_crypto.h"
#include "hsm_errcode_trans.h"

static Hsm_CryptoPmContext crypto_pm = { 0 };

/**
 * @NO{S06E07C02U}
 * @brief crypto suspend stash
 *
 * @param[in] Req: crypto req
 * @param[in] crypto_ctx: crypto ctx
 *
 * @data_updated crypto_pm: crypto pm
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_crypto_suspend_stash_pm(Hsm_CryptoPmReq *Req, uint8_t *crypto_ctx)
{
	uint32_t	CtxLength = Req->CtxLength;
	uint32_t	SkeCtxNum = Req->SkeCtxNum;
	uint32_t	SkeCtxSize = Req->SkeCtxSize;
	uint32_t	HfeCtxNum = Req->HfeCtxNum;
	uint32_t	HfeCtxSize = Req->HfeCtxSize;

	crypto_pm.ctx = crypto_ctx;
	crypto_pm.ctx_length = CtxLength;
	crypto_pm.ske_num = SkeCtxNum;
	crypto_pm.ske_size = SkeCtxSize;
	crypto_pm.hfe_num = HfeCtxNum;
	crypto_pm.hfe_size = HfeCtxSize;
}

/**
 * @NO{S06E07C02U}
 * @brief crypto suspend
 *
 * @retval 0: suspend success
 * @retval !=0: suspend failed
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hobot_crypto_suspend(void)
{
	TEE_Result ret = TEE_SUCCESS;
	Hsm_MsgSrvType *crypto_msg;
	uint8_t *crypto_ctx;
	uint32_t ctx_length;
	Hsm_CryptoPmReq *Req;

	ctx_length = 1024*16;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	crypto_ctx = calloc(1, ctx_length);
	if (crypto_ctx == NULL) {
		EMSG("malloc %d size memory fail\n", ctx_length);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	crypto_msg = calloc(1, sizeof(Hsm_MsgSrvType));
	if (crypto_msg == NULL) {
		EMSG("malloc %ld size memory fail\n", sizeof(Hsm_MsgSrvType));
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(crypto_ctx);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	crypto_msg->HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_SUSPEND;
	Req = &crypto_msg->HsmSrv.CryptoReq.Srv.PmReq;

	Req->CtxPhyaddr = virt_to_phys((void *)crypto_ctx);
	Req->CtxLength = ctx_length;

	cache_operation(TEE_CACHEFLUSH, crypto_ctx, ctx_length);

	crypto_msg->Magic = HSM_MSG_DATA_MAGIC;
	crypto_msg->SrvType = (uint32_t)HSM_SRV_CRYPTO;
	crypto_msg->ChanId  = 0;
	crypto_msg->ReqType = HSM_IPC_REQTYPE_SYNC;
	crypto_msg->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	crypto_msg->Result  = HSM_RSP_INIT;

	ret = hsm_ipc_service_request_nolock(crypto_msg, crypto_msg, IPC_SERVICE_NEED_COPY);
	if(ret) {
		EMSG("suspend ipc request fail\n");
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(crypto_msg);
	    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(crypto_ctx);
		return ret;
	}

	cache_operation(TEE_CACHEINVALIDATE, crypto_ctx, ctx_length);

	if(crypto_msg->Result == HSM_RSP_OK) {
		DMSG("success to handle in hsm\n");
	} else {
		EMSG("fail to handle in hsm (0x%x)\n", crypto_msg->Result);
		ret = hsm_errcode_trans(crypto_msg->Result);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(crypto_msg);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(crypto_ctx);
		return ret;
	}

	hobot_crypto_suspend_stash_pm(Req, crypto_ctx);

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(crypto_msg);

	return TEE_SUCCESS;
}

/**
 * @NO{S06E07C02U}
 * @brief crypto resume prepare
 *
 * @param[out] Req: Hsm_CryptoPmReq to fill
 * @param[in] crypto_ctx: crypto ctx
 * @param[in] ctx_length: crypto length
 *
 * @data_read crypto_pm: crypto pm
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_crypto_resume_prepare(Hsm_CryptoPmReq *Req, uint8_t *crypto_ctx, uint32_t ctx_length)
{
	Req->CtxPhyaddr = virt_to_phys((void *)crypto_ctx);
	Req->CtxLength = ctx_length;
	Req->SkeCtxNum = crypto_pm.ske_num;
	Req->SkeCtxSize = crypto_pm.ske_size;
	Req->HfeCtxNum = crypto_pm.hfe_num;
	Req->HfeCtxSize = crypto_pm.hfe_size;
}

/**
 * @NO{S06E07C02U}
 * @brief crypto resume
 *
 * @data_updated crypto_pm: crypto pm
 *
 * @retval 0: resume success
 * @retval !=0: resume failed
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hobot_crypto_resume(void)
{
	TEE_Result ret = TEE_SUCCESS;
	Hsm_MsgSrvType *crypto_msg;
	uint8_t *crypto_ctx;
	uint32_t ctx_length;
	Hsm_CryptoPmReq *Req;
	uint32_t result;

	crypto_ctx = crypto_pm.ctx;
	ctx_length = crypto_pm.ctx_length;

	if (crypto_ctx == NULL) {
		EMSG("contex null\n");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	crypto_msg = calloc(1, sizeof(Hsm_MsgSrvType));
	if (crypto_msg == NULL) {
		EMSG("malloc %ld size memory fail\n", sizeof(Hsm_MsgSrvType));
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(crypto_ctx);
		crypto_pm.ctx = NULL;
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	crypto_msg->HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_RESUME;
	Req = &crypto_msg->HsmSrv.CryptoReq.Srv.PmReq;

	hobot_crypto_resume_prepare(Req, crypto_ctx, ctx_length);
	cache_operation(TEE_CACHECLEAN, (void *)crypto_ctx, ctx_length);

	crypto_msg->Magic = HSM_MSG_DATA_MAGIC;
	crypto_msg->SrvType = (uint32_t)HSM_SRV_CRYPTO;
	crypto_msg->ChanId  = 0;
	crypto_msg->ReqType = HSM_IPC_REQTYPE_SYNC;
	crypto_msg->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	crypto_msg->Result  = HSM_RSP_INIT;

	ret = hsm_ipc_service_request_nolock(crypto_msg, crypto_msg, IPC_SERVICE_NEED_COPY);
	if(ret) {
		EMSG("resume ipc request fail\n");
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(crypto_ctx);
		crypto_pm.ctx = NULL;
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(crypto_msg);
		return ret;
	}

	result = crypto_msg->Result;

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(crypto_ctx);
	crypto_pm.ctx = NULL;
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(crypto_msg);

	if(result == HSM_RSP_OK) {
		DMSG("success to handle in hsm\n");
	} else {
		EMSG("fail to handle in hsm (0x%x)\n", result);
		ret = hsm_errcode_trans(result);
		return ret;
	}

	return TEE_SUCCESS;
}

