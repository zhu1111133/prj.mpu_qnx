/**
 * @file hb_efuse_ipc.c
 *
 * @NO{S06E08C09}
 *
 * @ASIL{B}
 *
 */
#include <string.h>
#include <trace.h>
#include <kernel/thread.h>
#include <hsm_ipc_service.h>
#include <mm/core_memprot.h>
#include "hb_efuse_pta.h"
#include "hb_efuse_ipc.h"
#include "hsm_errcode_trans.h"

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief Fill efuse hsm msg common part
 *
 * @param[in] send_msg: hsm efuse msg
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
static void hsm_ipc_efuse_prepare_common(Hsm_MsgSrvType *send_msg)
{
	send_msg->Magic = HSM_MSG_DATA_MAGIC;
	send_msg->SrvType = (uint32_t)HSM_SRV_EFUSE;
	send_msg->Session = 0;
	send_msg->ChanId  = 0;
	send_msg->ReqType = HSM_IPC_REQTYPE_SYNC;
	send_msg->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	send_msg->Result  = HSM_RSP_INIT;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief Fill hsm efuse mailbox msg with efuse param
 *
 * @param[inout] hsm_efuse_msg: efuse mailbox message
 * @param[out] cmd: efuse cmd
 * @param[out] block: efuse block num, not used in j6, just compatible with j5
 * @param[out] bank: efuse bank num
 * @param[out] type: efuse region type, used for crc
 * @param[out] value: value, used for write efuse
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
static TEE_Result hsm_ipc_efuse_prepare_info(Hsm_MsgSrvType *hsm_efuse_msg,
	const uint32_t cmd,
	const uint32_t bank,
	const uint32_t value)
{
	HsmEfuseSrvType *efuse_req;
	HsmEfuseInfoType *hsm_efuse_info;
	
	hsm_ipc_efuse_prepare_common(hsm_efuse_msg);
	
	efuse_req = &(hsm_efuse_msg->HsmSrv.EfuseReq);
	hsm_efuse_info = &(efuse_req->HsmEfuseSrv.HsmEfuseInfo);
	efuse_req->Cmd = cmd;
	hsm_efuse_info->Bank = bank;
	hsm_efuse_info->Value = value;
	return TEE_SUCCESS;
}

__attribute__((unused)) static TEE_Result hsm_ipc_efuse_prepare_authinfo(Hsm_MsgSrvType *hsm_efuse_msg,
	const uint32_t value,
	const uint8_t *nouce,
	uint32_t nouce_size,
	const uint8_t *iv,
	uint32_t iv_size,
	const uint8_t *gmac,
	uint32_t gmac_size)
{
	HsmEfuseSrvType *efuse_req;
	HsmEfuseAuthInfoType *efuse_authinfo;

	if(nouce_size != EFUSE_NOUCE_SIZE ||
		iv_size != EFUSE_IV_SIZE ||
		gmac_size != EFUSE_GMAC_SIZE) {
		EMSG("%s %d:input size error, size: %d %d %d\n", __func__, __LINE__,
				nouce_size, iv_size, gmac_size);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	efuse_req = &(hsm_efuse_msg->HsmSrv.EfuseReq);
	efuse_authinfo = &(efuse_req->HsmEfuseSrv.HsmEfuseAuthInfo);
	efuse_authinfo->Value = value;
	memcpy(efuse_authinfo->Nouce, nouce, nouce_size);
	memcpy(efuse_authinfo->Iv, iv, iv_size);
	memcpy(efuse_authinfo->Gmac, gmac, gmac_size);
	return TEE_SUCCESS;
}

static TEE_Result hsm_ipc_efuse_prepare_hsmfw(Hsm_MsgSrvType *hsm_efuse_msg,
	const uint32_t cmd, uint8_t *header, uint32_t length)
{
	HsmEfuseSrvType *efuse_req;
	HsmFwInfoType *efuse_hsmfw;

	hsm_ipc_efuse_prepare_common(hsm_efuse_msg);

	efuse_req = &(hsm_efuse_msg->HsmSrv.EfuseReq);
	efuse_req->Cmd = cmd;

	efuse_hsmfw = &(efuse_req->HsmEfuseSrv.HsmFwInfo);
	efuse_hsmfw->length = length;
	efuse_hsmfw->header_paddr = (uint32_t)virt_to_phys(header);

	if (efuse_hsmfw->header_paddr == (uint32_t)0) {
		EMSG("%s %d:PA convert ERROR, va %p\n", __func__, __LINE__, header);
		return TEE_ERROR_CORRUPT_OBJECT;
	}
	return TEE_SUCCESS;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief Check reply msg param
 *
 * @param[in] hsm_efuse_reply: efuse msg recieved form HSM
 * @param[in] hsm_efuse_req: efuse msg send to HSM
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
static TEE_Result hsm_ipc_efuse_check_reply(
	Hsm_MsgSrvType *hsm_efuse_req,
	uint32_t cmd)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t result;
	uint32_t cmd_reply = hsm_efuse_req->HsmSrv.EfuseReq.Cmd;
	result = hsm_efuse_req->Result;
	if (result != HSM_RSP_OK) {
		EMSG("%s %d:hsm result failed, result 0x%x\n", __func__, __LINE__, result);
		res = hsm_errcode_trans(result);
		return res;
	} else if (cmd_reply != (cmd | HSM_EFUSE_CMD_REPLY_MASK)) {
		EMSG("%s %d:cmd reply error, cmd_reply 0x%x, cmd 0x%x\n", __func__, __LINE__, cmd_reply, cmd);
		return TEE_ERROR_BAD_PARAMETERS;
	} else {
		return TEE_SUCCESS;
	}
}

static uint32_t hsm_ipc_efuse_request(Hsm_MsgSrvType *req, Hsm_MsgSrvType *reply,
								uint32_t addr_type,	const uint32_t cmd,
								const uint32_t bank,
								const uint32_t value)
{
	TEE_Result res;

	res = hsm_ipc_efuse_prepare_info(req, cmd, bank, value);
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
	res = hsm_ipc_efuse_check_reply(req, cmd);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	
	return TEE_SUCCESS;	
}
static TEE_Result hsm_ipc_efuse_fw_request(Hsm_MsgSrvType *req, Hsm_MsgSrvType *reply,
				uint32_t addr_type,	const uint32_t cmd,
				uint8_t *header, uint32_t length)
{
	TEE_Result res;

	res = hsm_ipc_efuse_prepare_hsmfw(req, cmd, header, length);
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
	res = hsm_ipc_efuse_check_reply(req, cmd);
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
 * @brief Read efuse value from HSM
 *
 * @param[in] block: efuse block num, not used in j6, just compatible with j5
 * @param[in] bank: efuse bank num
 * @param[out] value: value read from efuse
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
TEE_Result hsm_ipc_efuse_read(const uint32_t bank, uint32_t *value)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_efuse_req;
	memset((void*)&hsm_efuse_req, 0, sizeof(Hsm_MsgSrvType));

	res = hsm_ipc_efuse_request(&hsm_efuse_req, &hsm_efuse_req, 
								IPC_SERVICE_NEED_COPY, HSM_EFUSE_CMD_READ,
								bank, 0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	*value = hsm_efuse_req.HsmSrv.EfuseReq.HsmEfuseSrv.HsmEfuseInfo.Value;

	return TEE_SUCCESS;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief Write value to efuse
 *
 * @param[in] block: efuse block num, not used in j6, just compatible with j5
 * @param[in] bank: efuse bank num
 * @param[in] value: value write to HSM efuse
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
TEE_Result hsm_ipc_efuse_write(const uint32_t bank, const uint32_t value)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_efuse_req;
	memset((void*)&hsm_efuse_req, 0, sizeof(Hsm_MsgSrvType));

	res = hsm_ipc_efuse_request(&hsm_efuse_req, &hsm_efuse_req, 
								IPC_SERVICE_NEED_COPY, HSM_EFUSE_CMD_WRITE,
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
 * @brief lock efuse bank
 *
 * @param[in] block: efuse block num, not used in j6, just compatible with j5
 * @param[in] bank: efuse bank num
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
TEE_Result hsm_ipc_efuse_lock(const uint32_t bank)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_efuse_req;
	memset((void*)&hsm_efuse_req, 0, sizeof(Hsm_MsgSrvType));

	res = hsm_ipc_efuse_request(&hsm_efuse_req, &hsm_efuse_req, 
								IPC_SERVICE_NEED_COPY, HSM_EFUSE_CMD_LOCK,
								bank, 0);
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
 * @brief Get efuse lock status
 *
 * @param[in] block: efuse block num, not used in j6, just compatible with j5
 * @param[in] bank: efuse bank num
 * @param[out] status: efuse bank lock status, 0 for not lock, 1 for locked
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
TEE_Result hsm_ipc_efuse_get_lock_status(
	const uint32_t bank, uint32_t *islocked)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_efuse_req;
	memset((void*)&hsm_efuse_req, 0, sizeof(Hsm_MsgSrvType));

	res = hsm_ipc_efuse_request(&hsm_efuse_req, &hsm_efuse_req, 
								IPC_SERVICE_NEED_COPY, HSM_EFUSE_CMD_GET_LOCK_STATUS,
								bank, 0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	*islocked = hsm_efuse_req.HsmSrv.EfuseReq.HsmEfuseSrv.HsmEfuseInfo.Value;
	return TEE_SUCCESS;
}


/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief Get efuse lock status
 *
 * @param[in] block: efuse block num, not used in j6, just compatible with j5
 * @param[in] bank: efuse bank num
 * @param[out] status: efuse bank lock status, 0 for not lock, 1 for locked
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
TEE_Result hsm_ipc_efuse_get_perm(
	const uint32_t bank, uint32_t *perm)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_efuse_req;
	memset((void*)&hsm_efuse_req, 0, sizeof(Hsm_MsgSrvType));

	res = hsm_ipc_efuse_request(&hsm_efuse_req, &hsm_efuse_req, 
								IPC_SERVICE_NEED_COPY, HSM_EFUSE_CMD_GET_PERM,
								bank, 0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	*perm = hsm_efuse_req.HsmSrv.EfuseReq.HsmEfuseSrv.HsmEfuseInfo.Value;
	return TEE_SUCCESS;
}

TEE_Result hsm_ipc_efuse_destroy_key(
	const uint8_t *nouce,
	uint32_t nouce_size,
	const uint8_t *iv,
	uint32_t iv_size,
	const uint8_t *gmac,
	uint32_t gmac_size)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_efuse_req;
	HsmEfuseSrvType *efuse_req;
	HsmEfuseAuthInfoType *efuse_authinfo;

	if(nouce_size != EFUSE_NOUCE_SIZE ||
		iv_size != EFUSE_IV_SIZE ||
		gmac_size != EFUSE_GMAC_SIZE) {
		EMSG("Input size error, size: %d %d %d\n",nouce_size, iv_size, gmac_size);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	memset((void*)&hsm_efuse_req, 0, sizeof(Hsm_MsgSrvType));
	hsm_ipc_efuse_prepare_common(&hsm_efuse_req);

	efuse_req = &(hsm_efuse_req.HsmSrv.EfuseReq);
	efuse_authinfo = &(efuse_req->HsmEfuseSrv.HsmEfuseAuthInfo);
	efuse_req->Cmd = HSM_EFUSE_CMD_AUTH_DESTROY_KEYS;
	efuse_authinfo->Value = 0;
	memcpy(efuse_authinfo->Nouce, nouce, nouce_size);
	memcpy(efuse_authinfo->Iv, iv, iv_size);
	memcpy(efuse_authinfo->Gmac, gmac, gmac_size);

	res = hsm_ipc_service_request(&hsm_efuse_req, &hsm_efuse_req, IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	res = hsm_ipc_efuse_check_reply(&hsm_efuse_req, HSM_EFUSE_CMD_AUTH_DESTROY_KEYS);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	return TEE_SUCCESS;
}

TEE_Result hsm_ipc_efuse_host_anti_write(
	const uint32_t anti_num,
	const uint8_t *nouce,
	uint32_t nouce_size,
	const uint8_t *iv,
	uint32_t iv_size,
	const uint8_t *gmac,
	uint32_t gmac_size)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_efuse_req;
	HsmEfuseSrvType *efuse_req;
	HsmEfuseAuthInfoType *efuse_authinfo;

	if(nouce_size != EFUSE_NOUCE_SIZE ||
		iv_size != EFUSE_IV_SIZE ||
		gmac_size != EFUSE_GMAC_SIZE) {
		EMSG("Input size error, size: %d %d %d\n",nouce_size, iv_size, gmac_size);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	memset((void*)&hsm_efuse_req, 0, sizeof(Hsm_MsgSrvType));
	hsm_ipc_efuse_prepare_common(&hsm_efuse_req);

	efuse_req = &(hsm_efuse_req.HsmSrv.EfuseReq);
	efuse_authinfo = &(efuse_req->HsmEfuseSrv.HsmEfuseAuthInfo);
	efuse_req->Cmd = HSM_EFUSE_CMD_HOST_ANTI_AUTH_WRITE;
	efuse_authinfo->Value = anti_num;
	memcpy(efuse_authinfo->Nouce, nouce, nouce_size);
	memcpy(efuse_authinfo->Iv, iv, iv_size);
	memcpy(efuse_authinfo->Gmac, gmac, gmac_size);

	res = hsm_ipc_service_request(&hsm_efuse_req, &hsm_efuse_req, IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	res = hsm_ipc_efuse_check_reply(&hsm_efuse_req, HSM_EFUSE_CMD_HOST_ANTI_AUTH_WRITE);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	return TEE_SUCCESS;
}

TEE_Result hsm_ipc_efuse_host_anti_read(uint32_t *anti_num)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_efuse_req;
	memset((void*)&hsm_efuse_req, 0, sizeof(Hsm_MsgSrvType));

	res = hsm_ipc_efuse_request(&hsm_efuse_req, &hsm_efuse_req, 
								IPC_SERVICE_NEED_COPY, HSM_EFUSE_CMD_HOST_ANTI_READ,
								0, 0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	*anti_num = hsm_efuse_req.HsmSrv.EfuseReq.HsmEfuseSrv.HsmEfuseInfo.Value;
	return TEE_SUCCESS;
}

TEE_Result hsm_ipc_efuse_hsm_anti_update(uint8_t *header, uint32_t length)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_efuse_req;

	memset((void*)&hsm_efuse_req, 0, sizeof(Hsm_MsgSrvType));

	res = hsm_ipc_efuse_fw_request(&hsm_efuse_req, &hsm_efuse_req, 
								IPC_SERVICE_NEED_COPY, HSM_EFUSE_CMD_HSM_ANTI_UPDATE,
								header, length);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	return TEE_SUCCESS;
}

TEE_Result hsm_ipc_efuse_hsm_anti_read(uint32_t *anti_num, uint8_t *header,
			uint32_t length, bool efuse)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_efuse_req;

	memset((void*)&hsm_efuse_req, 0, sizeof(Hsm_MsgSrvType));

	if (efuse) {
		res = hsm_ipc_efuse_request(&hsm_efuse_req, &hsm_efuse_req, 
									IPC_SERVICE_NEED_COPY, HSM_EFUSE_CMD_HSM_ANTI_READ,
									0, 0);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
			return res;
		}
	} else {
		res = hsm_ipc_efuse_fw_request(&hsm_efuse_req, &hsm_efuse_req, 
									IPC_SERVICE_NEED_COPY, HSM_EFUSE_CMD_HSM_ANTI_READ_FW,
									header, length);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
			return res;
		}
	}

	*anti_num = hsm_efuse_req.HsmSrv.EfuseReq.HsmEfuseSrv.HsmFwInfo.anti;

	return TEE_SUCCESS;
}

TEE_Result hsm_ipc_efuse_set_autodebug(void)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_efuse_req;
	memset((void*)&hsm_efuse_req, 0, sizeof(Hsm_MsgSrvType));
	
	res = hsm_ipc_efuse_request(&hsm_efuse_req, &hsm_efuse_req, 
								IPC_SERVICE_NEED_COPY, HSM_EFUSE_CMD_SET_AUTODEBUG,
								0, 0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	return TEE_SUCCESS;
}

TEE_Result hsm_ipc_efuse_set_normal(void)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_efuse_req;
	memset((void*)&hsm_efuse_req, 0, sizeof(Hsm_MsgSrvType));

	res = hsm_ipc_efuse_request(&hsm_efuse_req, &hsm_efuse_req, 
								IPC_SERVICE_NEED_COPY, HSM_EFUSE_CMD_SET_NORMAL,
								0, 0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	return TEE_SUCCESS;
}
