/**
 * @file hb_lifecycle_ipc.c
 *
 * @NO{S06E08C08}
 *
 * @ASIL{B}
 *
 */
#include <string.h>
#include <trace.h>
#include <hsm_ipc_service.h>
#include "hb_lifecycle_pta.h"
#include "hb_lifecycle_ipc.h"
#include "hsm_errcode_trans.h"

/**
 * @NO{S06E08C08}
 * @ASIL{B}
 * @brief Fill lifecycle msg common part
 *
 * @param[in] hsm_lifecycle_msg: hsm lifecycle msg
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_ipc_lifecycle_prepare_common(Hsm_MsgSrvType *send_msg)
{
	send_msg->Magic = HSM_MSG_DATA_MAGIC;
	send_msg->SrvType = (uint32_t)HSM_SRV_LIFECYCLE;
	send_msg->Session = 0;
	send_msg->ChanId  = 0;
	send_msg->ReqType = HSM_IPC_REQTYPE_SYNC;
	send_msg->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	send_msg->Result  = HSM_RSP_INIT;
}

/**
 * @NO{S06E08C08}
 * @ASIL{B}
 * @brief Fill lifecycle cmd and state in hsm msg
 *
 * @param[in] hsm_lifecycle_msg: lifecycle message struct
 * @param[in] cmd: lifecycle cmd
 * @param[in] state: lifecycle state, used for write lifecycle
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_ipc_lifecycle_prepare_info(Hsm_MsgSrvType *hsm_lifecycle_msg,
						 const uint32_t cmd,
						 const uint32_t state)
{
	HsmLifecycleSrv_t *lifecycle_req;

	hsm_ipc_lifecycle_prepare_common(hsm_lifecycle_msg);
	lifecycle_req = &(hsm_lifecycle_msg->HsmSrv.LifecycleReq);
	lifecycle_req->Cmd = cmd;
	lifecycle_req->HsmLifecycleState.State = state;
	return TEE_SUCCESS;
}
#if 0
static TEE_Result hsm_ipc_lifecycle_prepare_authinfo(
	Hsm_MsgSrvType *hsm_lifecycle_msg,
	const uint32_t cmd,
	const uint32_t state,
	uint8_t *nouce,
	uint32_t nouce_size,
	const uint8_t *iv,
	uint32_t iv_size,
	uint8_t *gmac,
	uint32_t gmac_size)
{
	HsmLifecycleSrv_t *lifecycle_req;

	if(nouce_size != LIFECYCLE_NOUCE_SIZE ||
		iv_size != LIFECYCLE_IV_SIZE ||
		gmac_size != LIFECYCLE_GMAC_SIZE) {
		EMSG("%s %d:input size error, size: %d %d %d\n", __func__, __LINE__,
				nouce_size, iv_size, gmac_size);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	
	hsm_ipc_lifecycle_prepare_common(hsm_lifecycle_msg);

	lifecycle_req = &(hsm_lifecycle_msg->HsmSrv.LifecycleReq);
	lifecycle_req->Cmd = cmd;
	lifecycle_req->HsmLifecycleState.State = state;
	memcpy(lifecycle_req->HsmLifecycleState.Nouce, nouce, nouce_size);
	memcpy(lifecycle_req->HsmLifecycleState.Iv, iv, iv_size);
	memcpy(lifecycle_req->HsmLifecycleState.Gmac, gmac, gmac_size);
	return TEE_SUCCESS;
}
#endif
/**
 * @NO{S06E08C08}
 * @ASIL{B}
 * @brief Lifecycle reply msg check
 *
 * @param[in] hsm_lifecycle_reply: lifecycle hsm reply msg
 * @param[in] cmd: lifecycle check cmd
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result
hsm_ipc_lifecycle_check_reply(Hsm_MsgSrvType *hsm_lifecycle_reply, uint32_t cmd)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t cmd_reply;
	uint32_t result;
	cmd_reply = hsm_lifecycle_reply->HsmSrv.LifecycleReq.Cmd;
	result = hsm_lifecycle_reply->Result;
	if (result != HSM_RSP_OK) {
		EMSG("%s %d:hsm result failed, result 0x%x\n", __func__, __LINE__, result);
		res = hsm_errcode_trans(result);
		return res;
	} else if (cmd_reply != (cmd | HSM_LIFECYCLE_CMD_REPLY_MASK)) {
		EMSG("%s %d:cmd reply error, cmd_reply 0x%x, cmd 0x%x\n", __func__, __LINE__, cmd_reply, cmd);
		return TEE_ERROR_BAD_PARAMETERS;
	} else {
		return TEE_SUCCESS;
	}
}
static uint32_t hsm_ipc_lifecycle_request(Hsm_MsgSrvType *req, Hsm_MsgSrvType *reply, 
								uint32_t addr_type,	const uint32_t cmd,
								const uint32_t value)
{
	TEE_Result res;

	res = hsm_ipc_lifecycle_prepare_info(req, cmd, value);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	res = hsm_ipc_service_request(req, reply, addr_type);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	res = hsm_ipc_lifecycle_check_reply(req, cmd);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	
	return TEE_SUCCESS;	
}
/**
 * @NO{S06E08C08}
 * @ASIL{B}
 * @brief lifecycle read ipc interface
 *
 * @param[out] state: state value read from hsm
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_ipc_lifecycle_read(uint32_t *state)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_lifecycle_req;
	memset((void *)&hsm_lifecycle_req, 0, sizeof(Hsm_MsgSrvType));

	res = hsm_ipc_lifecycle_request(&hsm_lifecycle_req, &hsm_lifecycle_req, 
								IPC_SERVICE_NEED_COPY,	HSM_LIFECYCLE_CMD_READ,0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	*state =
		hsm_lifecycle_req.HsmSrv.LifecycleReq.HsmLifecycleState.State;
	return TEE_SUCCESS;
}

/**
 * @NO{S06E08C08}
 * @ASIL{B}
 * @brief lifecycle write ipc interface
 *
 * @param[out] state: state value write to hsm
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_ipc_lifecycle_write(const uint32_t state)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_lifecycle_req;
	memset((void *)&hsm_lifecycle_req, 0, sizeof(Hsm_MsgSrvType));

	res = hsm_ipc_lifecycle_request(&hsm_lifecycle_req, &hsm_lifecycle_req, 
								IPC_SERVICE_NEED_COPY,	HSM_LIFECYCLE_CMD_WRITE, state);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	return TEE_SUCCESS;
}


TEE_Result hsm_ipc_lifecycle_auth_write(
	const uint32_t state,
	uint8_t *nouce,
	uint32_t nouce_size,
	const uint8_t *iv,
	uint32_t iv_size,
	uint8_t *gmac,
	uint32_t gmac_size)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_lifecycle_req;
	HsmLifecycleSrv_t *lifecycle_req;

	memset((void *)&hsm_lifecycle_req, 0, sizeof(Hsm_MsgSrvType));
#if 0
	res = hsm_ipc_lifecycle_prepare_authinfo(&hsm_lifecycle_req,
						HSM_LIFECYCLE_CMD_AUTH_WRITE, state,
						nouce, nouce_size,
						iv, iv_size,
						gmac, gmac_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
#endif
	if(nouce_size != LIFECYCLE_NOUCE_SIZE ||
		iv_size != LIFECYCLE_IV_SIZE ||
		gmac_size != LIFECYCLE_GMAC_SIZE) {
		EMSG("%s %d:input size error, size: %d %d %d\n", __func__, __LINE__,
				nouce_size, iv_size, gmac_size);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	
	hsm_ipc_lifecycle_prepare_common(&hsm_lifecycle_req);
	lifecycle_req = &(hsm_lifecycle_req.HsmSrv.LifecycleReq);
	lifecycle_req->Cmd = HSM_LIFECYCLE_CMD_AUTH_WRITE;
	lifecycle_req->HsmLifecycleState.State = state;
	memcpy(lifecycle_req->HsmLifecycleState.Nouce, nouce, nouce_size);
	memcpy(lifecycle_req->HsmLifecycleState.Iv, iv, iv_size);
	memcpy(lifecycle_req->HsmLifecycleState.Gmac, gmac, gmac_size);

	res = hsm_ipc_service_request(&hsm_lifecycle_req, &hsm_lifecycle_req ,IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	res = hsm_ipc_lifecycle_check_reply(&hsm_lifecycle_req,
					    HSM_LIFECYCLE_CMD_AUTH_WRITE);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	return TEE_SUCCESS;
}
