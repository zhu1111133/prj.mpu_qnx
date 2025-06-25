/**
 * @file hsm_fw_update_ipc.c
 *
 * @NO{S06E08C11}
 *
 * @ASIL{B}
 *
 */
#include <string.h>
#include <trace.h>
#include <crypto/crypto.h>
#include <crypto/crypto_impl.h>
#include <mm/core_memprot.h>
#include <hsm_ipc_service.h>
#include "hsm_prov_pta.h"
#include "hsm_prov_ipc.h"
#include "hsm_errcode_trans.h"
/**
 * @def PTR_CHECK
 * @brief check pointer is NULL
 */
#define PTR_CHECK(ptr) { \
	if(ptr == NULL) { \
		EMSG("%s %d:input ptr is NULL\n", __func__, __LINE__); \
		return TEE_ERROR_BAD_PARAMETERS; \
	} \
}

#define CHECK_RES(res)  do{ \
		if (res != TEE_SUCCESS) { \
			EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res); \
			return res; \
		} \
	}while(0)

#define CHECK_PA(pa, va)  do{ \
		if (pa == 0) { \
			EMSG("%s %d:PA convert ERROR, va %p\n", __func__, __LINE__, va); \
			return TEE_ERROR_CORRUPT_OBJECT; \
		} \
	}while(0)

static TEE_Result hsm_ipc_prov_prepare_common(Hsm_MsgSrvType *send_msg)
{
	send_msg->Magic = HSM_MSG_DATA_MAGIC;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS]
	send_msg->SrvType = HSM_SRV_HSMPT;
	send_msg->Session = 0;
	send_msg->ChanId  = 0;
	send_msg->ReqType = HSM_IPC_REQTYPE_SYNC;
	send_msg->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	send_msg->Result  = HSM_RSP_INIT;
	return TEE_SUCCESS;
}

static TEE_Result hsm_ipc_fw_update_check_reply(
	Hsm_MsgSrvType *hsm_prov_msg,
	uint32_t cmd)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t cmd_reply;
	uint32_t result = TEE_SUCCESS;
	cmd_reply = hsm_prov_msg->HsmSrv.HsmprovReq.Cmd;
	result = hsm_prov_msg->Result;
	if (result != HSM_RSP_OK) {
		EMSG("%s %d:hsm result failed, result 0x%x\n", __func__, __LINE__, result);
		res = hsm_errcode_trans(result);
		return res;
	} else if (cmd_reply != (cmd | HSM_AUTOSENSE_CMD_REPLY_MASK)) {
		EMSG("%s %d:cmd reply error, cmd_reply 0x%x, cmd 0x%x\n", __func__, __LINE__, cmd_reply, cmd);
		return TEE_ERROR_BAD_PARAMETERS;
	} else {
		return TEE_SUCCESS;
	}
}

TEE_Result hsm_ipc_prov_key(void)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_prov_msg;
	memset((void*)&hsm_prov_msg, 0, sizeof(Hsm_MsgSrvType));
	res = hsm_ipc_prov_prepare_common(&hsm_prov_msg);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]
	CHECK_RES(res);
	hsm_prov_msg.HsmSrv.HsmprovReq.Cmd = HSM_PROV_CMD_KEY;
	res = hsm_ipc_service_request(&hsm_prov_msg, &hsm_prov_msg ,IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]
	CHECK_RES(res);
	res = hsm_ipc_fw_update_check_reply(&hsm_prov_msg, HSM_PROV_CMD_KEY);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]
	CHECK_RES(res);
	return TEE_SUCCESS;
}

TEE_Result hsm_ipc_prov_fw_finish(void)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_prov_msg;
	memset((void*)&hsm_prov_msg, 0, sizeof(Hsm_MsgSrvType));
	res = hsm_ipc_prov_prepare_common(&hsm_prov_msg);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]
	CHECK_RES(res);
	hsm_prov_msg.HsmSrv.HsmprovReq.Cmd = HSM_PROV_CMD_FW_FINISH;
	res = hsm_ipc_service_request(&hsm_prov_msg, &hsm_prov_msg ,IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]
	CHECK_RES(res);
	res = hsm_ipc_fw_update_check_reply(&hsm_prov_msg, HSM_PROV_CMD_FW_FINISH);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]
	CHECK_RES(res);
	return TEE_SUCCESS;
}

TEE_Result hsm_ipc_prov_set_mode(uint32_t mode)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_prov_msg;
	memset((void*)&hsm_prov_msg, 0, sizeof(Hsm_MsgSrvType));
	res = hsm_ipc_prov_prepare_common(&hsm_prov_msg);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]
	CHECK_RES(res);
	hsm_prov_msg.HsmSrv.HsmprovReq.Cmd = HSM_PROV_CMD_SET_MODE;
	hsm_prov_msg.HsmSrv.HsmprovReq.HsmProvSrv.ProvMode = mode;
	res = hsm_ipc_service_request(&hsm_prov_msg, &hsm_prov_msg ,IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]
	CHECK_RES(res);
	res = hsm_ipc_fw_update_check_reply(&hsm_prov_msg, HSM_PROV_CMD_SET_MODE);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]
	CHECK_RES(res);
	return TEE_SUCCESS;
}

TEE_Result hsm_ipc_prov_disable_fakemode(void)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_prov_msg;
	memset((void*)&hsm_prov_msg, 0, sizeof(Hsm_MsgSrvType));
	res = hsm_ipc_prov_prepare_common(&hsm_prov_msg);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]
	CHECK_RES(res);
	hsm_prov_msg.HsmSrv.HsmprovReq.Cmd = HSM_PROV_CMD_DIS_FAKEMODE;
	res = hsm_ipc_service_request(&hsm_prov_msg, &hsm_prov_msg ,IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]
	CHECK_RES(res);
	res = hsm_ipc_fw_update_check_reply(&hsm_prov_msg, HSM_PROV_CMD_DIS_FAKEMODE);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]
	CHECK_RES(res);
	return TEE_SUCCESS;
}
