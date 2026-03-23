/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2023, Horizon.ai - All Rights Reserved
 */


#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <tee_api_types.h>
#include <kernel/delay.h>

#include <hsm_interface.h>
#include <hsm_crypto_ipc.h>
#include <hsm_crypto_drv.h>
#include <hsm_ipc_service.h>
#include <hsm_errcode_trans.h>

TEE_Result hsm_check_ipc_ready(void)
{
	TEE_Result  ret_val = TEE_ERROR_GENERIC;
	uint32_t  connect_time = 0;
	uint32_t IpcInstance = IpcConf_IpcInstance_IpcInstance_1;
	static int ipc_ready = 0;

	if (ipc_ready != 0) {
		return TEE_SUCCESS;
	}

	while(connect_time < 10U) {
		ret_val = (TEE_Result)Ipc_CheckRemoteCoreReady(IpcInstance);
		if(ret_val == E_OK) {
			DMSG("Instance %d Remote Core ready\r\n",IpcInstance);
			ipc_ready = 1;
			ret_val = TEE_SUCCESS;
			break;
		} else {
			connect_time ++;
			mdelay(10);
		}
	}

	return ret_val;
}

TEE_Result hsm_crypto_ipc(Hsm_MsgSrvType *crypto_msg, Hsm_CryptoReply **reply_msg)
{
	uint32_t ret_val = TEE_SUCCESS;

	if (crypto_msg == NULL || reply_msg == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	crypto_msg->Magic = HSM_MSG_DATA_MAGIC;
	crypto_msg->SrvType = (uint32_t)HSM_SRV_CRYPTO;
	//crypto_msg.Session = param->session;
	crypto_msg->ChanId  = 0;
	crypto_msg->ReqType = HSM_IPC_REQTYPE_ASYNC_IRQ;
	crypto_msg->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	crypto_msg->Result  = HSM_RSP_INIT;

	*reply_msg = &crypto_msg->HsmSrv.CryptoReply;

	ret_val = hsm_ipc_service_request(crypto_msg, crypto_msg, IPC_SERVICE_NEED_COPY);
	if(ret_val) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		return ret_val;
	}

	if(crypto_msg->Result == HSM_RSP_OK) {
		DMSG("%s:success to handle in hsm\n",__func__);
		//TODO
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__, crypto_msg->Result);
		ret_val = hsm_errcode_trans(crypto_msg->Result);
		return ret_val;
	}

	return ret_val;
}

TEE_Result hsm_trng_ipc(Hsm_MsgSrvType *trng_msg)
{
	uint32_t ret_val = TEE_SUCCESS;

	if (trng_msg == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	trng_msg->Magic = HSM_MSG_DATA_MAGIC;
	trng_msg->SrvType = (uint32_t)HSM_SRV_TRNG;
	trng_msg->ChanId  = 0;
	trng_msg->ReqType = HSM_IPC_REQTYPE_ASYNC_IRQ;
	trng_msg->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	trng_msg->Result  = HSM_RSP_INIT;

	ret_val = hsm_ipc_service_request(trng_msg, trng_msg, IPC_SERVICE_NEED_COPY);
	if(ret_val) {
		IMSG("%s:hsm_ipc_service_request fail\n",__func__);
		return ret_val;
	}

	if(trng_msg->Result == HSM_RSP_OK) {
		//DMSG("%s:success to handle in hsm\n",__func__);
		ret_val = TEE_SUCCESS;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__, trng_msg->Result);
		ret_val = TEE_ERROR_GENERIC;
	}

	return ret_val;
}

