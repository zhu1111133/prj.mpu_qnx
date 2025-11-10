/**
 * @file hb_autosense_ipc.c
 *
 * @NO{S06E08C09}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#include <string.h>
#include <trace.h>
#include <kernel/thread.h>
#include "hsm_ipc_service.h"
#include "hb_autosense_pta.h"
#include "hb_autosense_ipc.h"
#include "hsm_errcode_trans.h"

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief Fill autosense hsm msg common part
 *
 * @param[in] hsm_autosense_msg: hsm autosense msg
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
static void hsm_ipc_autosense_prepare_common(Hsm_MsgSrvType *send_msg)
{
	send_msg->Magic = HSM_MSG_DATA_MAGIC;
	send_msg->SrvType = (uint32_t)HSM_SRV_AUTOSENSE;
	send_msg->Session = 0;
	send_msg->ChanId  = 0;
	send_msg->ReqType = HSM_IPC_REQTYPE_SYNC;
	send_msg->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	send_msg->Result  = HSM_RSP_INIT;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief Fill hsm autosense mailbox msg with autosense param
 *
 * @param[inout] hsm_autosense_msg: autosense mailbox message
 * @param[out] cmd: autosense cmd
 * @param[out] block: autosense block num, not used in j6, just compatible with j5
 * @param[out] bank: autosense bank num
 * @param[out] value: value, used for write autosense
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
static TEE_Result hsm_ipc_autosense_prepare_info(Hsm_MsgSrvType *hsm_autosense_msg,
	const uint32_t cmd,
	const uint32_t bank,
	const uint32_t value)
{
	HsmAutosenseSrv_t *autosense_req;
	hsmAutosenseInfo_t *autosense_info;
	
	hsm_ipc_autosense_prepare_common(hsm_autosense_msg);
	autosense_req = &(hsm_autosense_msg->HsmSrv.AutosenseReq);
	autosense_info = &(autosense_req->autosense_srv.hsm_autosense_info);
	autosense_req->cmd = cmd;
	autosense_info->bank = bank;
	autosense_info->value = value;
	return TEE_SUCCESS;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief Check reply msg param
 *
 * @param[in] hsm_autosense_reply: autosense msg recieved form HSM
 * @param[in] hsm_autosense_req: autosense msg send to HSM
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
static TEE_Result hsm_ipc_autosense_check_reply(
	Hsm_MsgSrvType *hsm_autosense_reply,
	uint32_t cmd)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t cmd_reply;
	uint32_t result;
	cmd_reply = hsm_autosense_reply->HsmSrv.AutosenseReq.cmd;
	result = hsm_autosense_reply->Result;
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
static uint32_t hsm_ipc_autosense_request(Hsm_MsgSrvType *req, Hsm_MsgSrvType *reply, 
								uint32_t addr_type,	const uint32_t cmd,
								const uint32_t bank,
								const uint32_t value)
{
	TEE_Result res;

	res = hsm_ipc_autosense_prepare_info(req, cmd, bank, value);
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
	res = hsm_ipc_autosense_check_reply(req, cmd);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	
	return TEE_SUCCESS;	
}
/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief Read autosense value from HSM
 *
 * @param[in] bank: autosense bank num
 * @param[out] value: value read from autosense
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
TEE_Result hsm_ipc_autosense_read(const uint32_t bank, uint32_t *value)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_autosense_req;
	memset((void*)&hsm_autosense_req, 0, sizeof(Hsm_MsgSrvType));

	res = hsm_ipc_autosense_request(&hsm_autosense_req, &hsm_autosense_req, 
								IPC_SERVICE_NEED_COPY,	HSM_AUTOSENSE_CMD_READ,
								bank,0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	*value = hsm_autosense_req.HsmSrv.AutosenseReq.autosense_srv.hsm_autosense_info.value;

	return TEE_SUCCESS;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief Write value to autosense
 *
 * @param[in] bank: autosense bank num
 * @param[in] value: value write to HSM autosense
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
TEE_Result hsm_ipc_autosense_write(const uint32_t bank, const uint32_t value)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_autosense_req;
	memset((void*)&hsm_autosense_req, 0, sizeof(Hsm_MsgSrvType));
	res = hsm_ipc_autosense_request(&hsm_autosense_req, &hsm_autosense_req, 
								IPC_SERVICE_NEED_COPY,	HSM_AUTOSENSE_CMD_WRITE,
								bank, value);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	return TEE_SUCCESS;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief lock autosense bank interface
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
TEE_Result hsm_ipc_autosense_keep_reset(void)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_autosense_req;
	memset((void*)&hsm_autosense_req, 0, sizeof(Hsm_MsgSrvType));

	res = hsm_ipc_autosense_request(&hsm_autosense_req, &hsm_autosense_req, 
								IPC_SERVICE_NEED_COPY,	HSM_AUTOSENSE_CMD_KEEP_RESET,
								0, 0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	return TEE_SUCCESS;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief lock autosense bank interface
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
TEE_Result hsm_ipc_autosense_flush_reset(void)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_autosense_req;
	memset((void*)&hsm_autosense_req, 0, sizeof(Hsm_MsgSrvType));

	res = hsm_ipc_autosense_request(&hsm_autosense_req, &hsm_autosense_req, 
								IPC_SERVICE_NEED_COPY,	HSM_AUTOSENSE_CMD_FLUSH_RESET,
								0, 0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	return TEE_SUCCESS;
}

TEE_Result hsm_ipc_autosense_clear(void)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_autosense_req;
	memset((void*)&hsm_autosense_req, 0, sizeof(Hsm_MsgSrvType));

	res = hsm_ipc_autosense_request(&hsm_autosense_req, &hsm_autosense_req, 
								IPC_SERVICE_NEED_COPY,	HSM_AUTOSENSE_CMD_CLEAR,
								0, 0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	return TEE_SUCCESS;
}
