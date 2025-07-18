/**
 * @file hb_otfcrc_ipc.c
 *
 * @NO{S06E08C08}
 *
 * @ASIL{B}
 *
 */
#include <string.h>
#include <trace.h>
#include <hsm_ipc_service.h>
#include "hb_otfcrc_pta.h"
#include "hb_otfcrc_ipc.h"
#include "hsm_errcode_trans.h"

#define CHECK_RES(res)                                                      \
	do {                                                                \
		if ((res) != TEE_SUCCESS) {                                   \
			EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, \
			     (res));                                          \
			return (res);                                         \
		}                                                           \
	} while (0)

static TEE_Result hsm_ipc_otfcrc_prepare_common(Hsm_MsgSrvType *send_msg)
{
	send_msg->Magic = HSM_MSG_DATA_MAGIC;
	send_msg->SrvType = (uint32_t)HSM_SRV_OTFCRC;
	send_msg->Session = 0;
	send_msg->ChanId  = 0;
	send_msg->ReqType = HSM_IPC_REQTYPE_SYNC;
	send_msg->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	send_msg->Result  = HSM_RSP_INIT;
	return TEE_SUCCESS;
}

static TEE_Result hsm_ipc_otfcrc_prepare_info(Hsm_MsgSrvType *hsm_otfcrc_msg,
						 const uint32_t Cmd,
						 const uint32_t InputReflect,
						 const uint32_t ResultReflect,
						 const uint32_t PolyMode,
						 const uint32_t IniVal,
						 const uint32_t XorOutVal,
						 const uint32_t DataLen)
{
	HsmOtfCrcSrv_t *otfcrc_req;
	otfcrc_req = &(hsm_otfcrc_msg->HsmSrv.OtfCrcReq);
	otfcrc_req->Cmd = Cmd;
	otfcrc_req->OtfcrcProc.InputReflect = InputReflect;
	otfcrc_req->OtfcrcProc.ResultReflect = ResultReflect;
	otfcrc_req->OtfcrcProc.PolyMode = PolyMode;
	otfcrc_req->OtfcrcProc.IniVal = IniVal;
	otfcrc_req->OtfcrcProc.XorOutVal = XorOutVal;
	otfcrc_req->OtfcrcProc.Val = DataLen;
	return TEE_SUCCESS;
}

static TEE_Result
hsm_ipc_otfcrc_check_reply(Hsm_MsgSrvType *hsm_otfcrc_reply, uint32_t cmd)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t cmd_reply;
	uint32_t result;
	cmd_reply = hsm_otfcrc_reply->HsmSrv.OtfCrcReq.Cmd;
	result = hsm_otfcrc_reply->Result;
#ifdef CFG_QEMU_EMU
	cmd_reply = (cmd | HSM_OTFCRC_CMD_REPLY_MASK);
#endif
	if (cmd_reply != (cmd | (uint32_t)HSM_OTFCRC_CMD_REPLY_MASK)) {
		EMSG("%s %d:cmd reply error, cmd_reply 0x%x, cmd 0x%x\n", __func__, __LINE__, cmd_reply, cmd);
		return TEE_ERROR_BAD_PARAMETERS;
	} else if (result != HSM_RSP_OK) {
		EMSG("%s %d:hsm result failed, result 0x%x\n", __func__, __LINE__, result);
		res = hsm_errcode_trans(result);
		return res;
	} else {
		return TEE_SUCCESS;
	}
}

TEE_Result hb_ipc_otfcrc_init(uint32_t input_reflect, uint32_t result_reflect, uint32_t poly_mode, uint32_t ini_val, uint32_t xor_outval, uint32_t data_len)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_otfcrc_req;
	memset((void *)&hsm_otfcrc_req, 0, sizeof(Hsm_MsgSrvType));
	res = hsm_ipc_otfcrc_prepare_common(&hsm_otfcrc_req);
	CHECK_RES(res);
	res = hsm_ipc_otfcrc_prepare_info(&hsm_otfcrc_req,
					     HSM_OTFCRC_CMD_INIT, input_reflect,
					     result_reflect, poly_mode, ini_val,
					     xor_outval, data_len);
	CHECK_RES(res);
	res = hsm_ipc_service_request(&hsm_otfcrc_req, &hsm_otfcrc_req ,IPC_SERVICE_NEED_COPY);
	CHECK_RES(res);
	res = hsm_ipc_otfcrc_check_reply(&hsm_otfcrc_req,
					    HSM_OTFCRC_CMD_INIT);
	return res;
}

TEE_Result hb_ipc_otfcrc_fini_getcrc(uint32_t *otfcrc)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_otfcrc_req;
	memset((void *)&hsm_otfcrc_req, 0, sizeof(Hsm_MsgSrvType));
	res = hsm_ipc_otfcrc_prepare_common(&hsm_otfcrc_req);
	CHECK_RES(res);
	res = hsm_ipc_otfcrc_prepare_info(&hsm_otfcrc_req,
					     HSM_OTFCRC_CMD_GETCRC, 0, 0, 0, 0, 0, 0);
	CHECK_RES(res);
	res = hsm_ipc_service_request(&hsm_otfcrc_req, &hsm_otfcrc_req ,IPC_SERVICE_NEED_COPY);
	CHECK_RES(res);
	res = hsm_ipc_otfcrc_check_reply(&hsm_otfcrc_req,
					    HSM_OTFCRC_CMD_GETCRC);
	*otfcrc = hsm_otfcrc_req.HsmSrv.OtfCrcReq.OtfcrcProc.Val;
	return res;
}

TEE_Result hb_ipc_otfcrc_fini_checkcrc(uint32_t otfcrc)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_otfcrc_req;
	memset((void *)&hsm_otfcrc_req, 0, sizeof(Hsm_MsgSrvType));
	res = hsm_ipc_otfcrc_prepare_common(&hsm_otfcrc_req);
	CHECK_RES(res);
	res = hsm_ipc_otfcrc_prepare_info(&hsm_otfcrc_req,
					     HSM_OTFCRC_CMD_CHECKCRC, 0, 0, 0, 0, 0, otfcrc);
	CHECK_RES(res);
	res = hsm_ipc_service_request(&hsm_otfcrc_req, &hsm_otfcrc_req ,IPC_SERVICE_NEED_COPY);
	CHECK_RES(res);
	res = hsm_ipc_otfcrc_check_reply(&hsm_otfcrc_req,
					    HSM_OTFCRC_CMD_CHECKCRC);
	return res;
}
