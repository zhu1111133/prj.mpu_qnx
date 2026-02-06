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
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>
#include <tee/cache.h>
#include <hsm_ipc_service.h>
#include <hb_crc32.h>
#include "host_prov_pta.h"
#include "host_prov_ipc.h"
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

static TEE_Result host_ipc_prov_prepare_common(Hsm_MsgSrvType *send_msg)
{
	send_msg->Magic = HSM_MSG_DATA_MAGIC;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	send_msg->SrvType = HSM_SRV_HOSTPT;
	send_msg->Session = 0;
	send_msg->ChanId  = 0;
	send_msg->ReqType = HSM_IPC_REQTYPE_SYNC;
	send_msg->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	send_msg->Result  = HSM_RSP_INIT;
	return TEE_SUCCESS;
}

static TEE_Result host_ipc_fw_update_check_reply(
	Hsm_MsgSrvType *host_prov_msg,
	uint32_t cmd)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t cmd_reply;
	uint32_t result = TEE_SUCCESS;
	cmd_reply = host_prov_msg->HsmSrv.HostprovReq.Cmd;
	result = host_prov_msg->Result;
	if (cmd_reply != (cmd | HSM_AUTOSENSE_CMD_REPLY_MASK)) {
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

TEE_Result host_ipc_prov_efusemap(uint8_t *efusemap_buf, uint32_t efusemap_bufsize)
{
	TEE_Result res;
	uint32_t crc;
	Hsm_MsgSrvType host_prov_msg;
	HostProvKeyMap *hostProv_img_req;
	memset((void*)&host_prov_msg, 0, sizeof(Hsm_MsgSrvType));
	res = host_ipc_prov_prepare_common(&host_prov_msg);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	host_prov_msg.HsmSrv.HostprovReq.Cmd = HOST_PROV_IPC_CMD_EFUSEMAP;
	hostProv_img_req = &host_prov_msg.HsmSrv.HostprovReq.HostProvSrv.HostProvKeyMapReq;
	hostProv_img_req->KeymapPaddr =  virt_to_phys(efusemap_buf);
	hostProv_img_req->KeymapBufSize = efusemap_bufsize;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_PA(hostProv_img_req->KeymapPaddr, efusemap_buf);

	cache_operation(TEE_CACHEFLUSH, efusemap_buf, efusemap_bufsize);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	crc = hb_crc32(0, efusemap_buf, efusemap_bufsize);
	IMSG("%s %d:KeymapPaddr 0x%lx, KeymapBufSize 0x%x, crc 0x%x\n",
		__func__, __LINE__, hostProv_img_req->KeymapPaddr, hostProv_img_req->KeymapBufSize, crc);

	res = hsm_ipc_service_request(&host_prov_msg, &host_prov_msg ,IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	res = host_ipc_fw_update_check_reply(&host_prov_msg, HOST_PROV_IPC_CMD_EFUSEMAP);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	return TEE_SUCCESS;
}

TEE_Result host_ipc_prov_finish(uint8_t *efusemap_buf, uint32_t efusemap_bufsize)
{
	TEE_Result res;
	uint32_t crc;
	Hsm_MsgSrvType host_prov_msg;
	HostProvKeyMap *hostProv_img_req;
	memset((void*)&host_prov_msg, 0, sizeof(Hsm_MsgSrvType));
	res = host_ipc_prov_prepare_common(&host_prov_msg);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	host_prov_msg.HsmSrv.HostprovReq.Cmd = HOST_PROV_IPC_CMD_FINISH;
	hostProv_img_req = &host_prov_msg.HsmSrv.HostprovReq.HostProvSrv.HostProvKeyMapReq;
	hostProv_img_req->KeymapPaddr =  virt_to_phys(efusemap_buf);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_PA(hostProv_img_req->KeymapPaddr, efusemap_buf);
	hostProv_img_req->KeymapBufSize = efusemap_bufsize;

	cache_operation(TEE_CACHEFLUSH, efusemap_buf, efusemap_bufsize);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	crc = hb_crc32(0, efusemap_buf, efusemap_bufsize);
	IMSG("%s %d:KeymapPaddr 0x%lx, KeymapBufSize 0x%x, crc 0x%x\n",
		__func__, __LINE__, hostProv_img_req->KeymapPaddr, hostProv_img_req->KeymapBufSize, crc);

	res = hsm_ipc_service_request(&host_prov_msg, &host_prov_msg ,IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	res = host_ipc_fw_update_check_reply(&host_prov_msg, HOST_PROV_IPC_CMD_FINISH);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	return TEE_SUCCESS;
}

TEE_Result host_ipc_prov_set_mode(uint32_t mode)
{
	TEE_Result res;
	Hsm_MsgSrvType host_prov_msg;
	memset((void*)&host_prov_msg, 0, sizeof(Hsm_MsgSrvType));
	res = host_ipc_prov_prepare_common(&host_prov_msg);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	host_prov_msg.HsmSrv.HostprovReq.Cmd = HOST_PROV_IPC_CMD_SET_MODE;
	host_prov_msg.HsmSrv.HostprovReq.HostProvSrv.Mode = mode;
	res = hsm_ipc_service_request(&host_prov_msg, &host_prov_msg ,IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	res = host_ipc_fw_update_check_reply(&host_prov_msg, HOST_PROV_IPC_CMD_SET_MODE);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	return TEE_SUCCESS;
}

TEE_Result host_ipc_prov_get_chipmode(uint32_t *mode)
{
	TEE_Result res;
	Hsm_MsgSrvType host_prov_msg;
	memset((void*)&host_prov_msg, 0, sizeof(Hsm_MsgSrvType));
	res = host_ipc_prov_prepare_common(&host_prov_msg);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	host_prov_msg.HsmSrv.HostprovReq.Cmd = HOST_PROV_IPC_CMD_GET_CHIPMODE;
	res = hsm_ipc_service_request(&host_prov_msg, &host_prov_msg, IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	res = host_ipc_fw_update_check_reply(&host_prov_msg, HOST_PROV_IPC_CMD_GET_CHIPMODE);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	*mode = host_prov_msg.HsmSrv.HostprovReq.HostProvSrv.Mode;
	IMSG("[DBG]Mode is %d\n", *mode);
	return TEE_SUCCESS;
}


TEE_Result host_ipc_prov_get_provsta(uint32_t *provsta)
{
	TEE_Result res;
	Hsm_MsgSrvType host_prov_msg;
	memset((void*)&host_prov_msg, 0, sizeof(Hsm_MsgSrvType));
	res = host_ipc_prov_prepare_common(&host_prov_msg);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	host_prov_msg.HsmSrv.HostprovReq.Cmd = HOST_PROV_IPC_CMD_GET_PROVSTA;
	res = hsm_ipc_service_request(&host_prov_msg, &host_prov_msg, IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	res = host_ipc_fw_update_check_reply(&host_prov_msg, HOST_PROV_IPC_CMD_GET_PROVSTA);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	CHECK_RES(res);
	*provsta = host_prov_msg.HsmSrv.HostprovReq.HostProvSrv.ProvSta;
	return TEE_SUCCESS;
}
