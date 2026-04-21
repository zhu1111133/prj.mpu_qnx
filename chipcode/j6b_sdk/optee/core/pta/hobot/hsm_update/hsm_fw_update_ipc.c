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
#include <tee/cache.h>
#include <hb_crc32.h>
#include "hsm_fw_update_pta.h"
#include "hsm_fw_update_ipc.h"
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

/**
 * @NO{S06E08C11}
 * @ASIL{B}
 * @brief Fill first programming msg common part
 *
 * @param[inout] hsm_fw_update_msg: hsm firmware update msg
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
static TEE_Result hsm_ipc_fw_update_prepare_common(Hsm_MsgSrvType *send_msg)
{
	send_msg->Magic = HSM_MSG_DATA_MAGIC;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	send_msg->SrvType = HSM_SRV_FWUPDATE;
	send_msg->Session = 0;
	send_msg->ChanId  = 0;
	send_msg->ReqType = HSM_IPC_REQTYPE_SYNC;
	send_msg->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	send_msg->Result  = HSM_RSP_INIT;
	return TEE_SUCCESS;
}

/**
 * @NO{S06E08C11}
 * @ASIL{B}
 * @brief Firmware update reply msg check
 *
 * @param[in] hsm_fw_update_msg: hsm firmware update reply msg
 * @param[in] cmd: hsm firmware update check cmd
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
static TEE_Result hsm_ipc_fw_update_check_reply(
	Hsm_MsgSrvType *hsm_fw_update_msg,
	uint32_t cmd)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t cmd_reply;
	uint32_t result = TEE_SUCCESS;
	cmd_reply = hsm_fw_update_msg->HsmSrv.FwupdateReq.cmd;
	result = hsm_fw_update_msg->Result;
	if (result != HSM_RSP_OK) {
		EMSG("%s %d:hsm result failed, result 0x%x\n", __func__, __LINE__, result);
		res = hsm_errcode_trans(result);
		return res;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	} else if (cmd_reply != (cmd | HSM_UPDATEFW_CMD_REPLY_MASK)) {
		EMSG("%s %d:cmd reply error, cmd_reply 0x%x, cmd 0x%x\n", __func__, __LINE__, cmd_reply, cmd);
		return TEE_ERROR_BAD_PARAMETERS;
	} else {
		return TEE_SUCCESS;
	}
}

/**
 * @NO{S06E08C11}
 * @ASIL{B}
 * @brief fw update init ipc prepare func
 *
 * @param[inout] hsm_fw_update_msg: update msg
 * @param[in] cert_addr: cert addr
 * @param[in] cert_size: cert size
 * @param[in] hsm_fw_addr: hsm fw addr
 * @param[in] hsm_fw_size: hsm fw size
 * @param[in] nouce_addr: nouce addr
 * @param[in] nouce_size: nouce size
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
static TEE_Result hsm_ipc_fw_update_prepare_init(
	Hsm_MsgSrvType *hsm_fw_update_msg, uint32_t fw_type,
	uint8_t* cert_addr, uint32_t cert_size,
    uint8_t* hsm_fw_addr, uint32_t hsm_fw_size, __maybe_unused uint8_t* nouce_addr, uint32_t nouce_size)
{
	hsmFwUpdate_init_t *fwupdate_init_req;
	HsmFwUpdateSrv_t *FwupdateReq = &hsm_fw_update_msg->HsmSrv.FwupdateReq;
	FwupdateReq->cmd = HSM_UPDATEFW_CMD_INIT;
	fwupdate_init_req = &FwupdateReq->upfwdate_srv.fwupdate_init_req;
	fwupdate_init_req->fw_type = fw_type;

	fwupdate_init_req->cert_paddr = virt_to_phys(cert_addr);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_PA(fwupdate_init_req->cert_paddr, cert_addr);
	fwupdate_init_req->cert_size = cert_size;
	IMSG("%s %d:To Hsm cert_addr cert_paddr 0x%lx, cert_size 0x%x\n",
		__func__, __LINE__, fwupdate_init_req->cert_paddr, fwupdate_init_req->cert_size);

	fwupdate_init_req->hsm_fw_paddr = virt_to_phys(hsm_fw_addr);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_PA(fwupdate_init_req->hsm_fw_paddr, hsm_fw_addr);
	fwupdate_init_req->hsm_fw_size = hsm_fw_size;
	IMSG("%s %d:To Hsm cert_addr hsm_fw_paddr 0x%lx, hsm_fw_size 0x%x\n",
		__func__, __LINE__, fwupdate_init_req->hsm_fw_paddr, fwupdate_init_req->hsm_fw_size);

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(nouce_size < NOUCE_BUF_SIZE) {
		EMSG("Nouce Size too small, size %d should larger than %d\n", nouce_size, NOUCE_BUF_SIZE);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	fwupdate_init_req->nouce_size = NOUCE_BUF_SIZE;
	return TEE_SUCCESS;
}

/**
 * @NO{S06E08C11}
 * @ASIL{B}
 * @brief ipc update func
 *
 * @param[in] cert_addr: cert addr
 * @param[in] cert_size: cert size
 * @param[in] hsm_fw_addr: hsm fw addr
 * @param[in] hsm_fw_size: hsm fw size
 * @param[in] nouce_addr: nouce addr
 * @param[in] nouce_size: nouce size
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
TEE_Result hsm_ipc_fw_update_init(uint32_t fw_type, uint8_t* cert_addr, uint32_t cert_size,
    uint8_t* hsm_fw_addr, uint32_t hsm_fw_size, uint8_t* nouce_addr, uint32_t *nouce_size)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_fw_update_msg;
	uint32_t crc;
	HsmFwUpdateSrv_t *FwupdateReq = &hsm_fw_update_msg.HsmSrv.FwupdateReq;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	PTR_CHECK(cert_addr);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	PTR_CHECK(hsm_fw_addr);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	PTR_CHECK(nouce_addr);
	memset((void*)&hsm_fw_update_msg, 0, sizeof(Hsm_MsgSrvType));
	res = hsm_ipc_fw_update_prepare_common(&hsm_fw_update_msg);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);
	res = hsm_ipc_fw_update_prepare_init(&hsm_fw_update_msg, fw_type, cert_addr, cert_size,
     hsm_fw_addr, hsm_fw_size, nouce_addr, *nouce_size);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);

	cache_operation(TEE_CACHEFLUSH, cert_addr, cert_size);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	crc = hb_crc32(0, cert_addr, cert_size);
	IMSG("%s %d:To Hsm cert_addr crc 0x%x\n", __func__, __LINE__, crc);

	cache_operation(TEE_CACHEFLUSH, hsm_fw_addr, hsm_fw_size);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	crc = hb_crc32(0, hsm_fw_addr, hsm_fw_size);
	IMSG("%s %d:To Hsm hsm_fw_addr crc 0x%x\n", __func__, __LINE__, crc);

	res = hsm_ipc_service_request(&hsm_fw_update_msg, &hsm_fw_update_msg ,IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);
	res = hsm_ipc_fw_update_check_reply(&hsm_fw_update_msg, HSM_UPDATEFW_CMD_INIT);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);
	*nouce_size = FwupdateReq->upfwdate_srv.fwupdate_init_req.nouce_size;
	memcpy(nouce_addr, FwupdateReq->upfwdate_srv.fwupdate_init_req.nouce, *nouce_size);
	return TEE_SUCCESS;
}


/**
 * @NO{S06E08C11}
 * @ASIL{B}
 * @brief auth prepare func
 *
 * @param[inout] hsm_fw_update_msg: update msg
 * @param[in] sig_addr: sig addr
 * @param[in] sig_size: sig size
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
static TEE_Result hsm_ipc_fw_update_prepare_auth(
	Hsm_MsgSrvType *hsm_fw_update_msg, uint32_t fw_type,
	uint8_t* sig_addr, uint32_t sig_size)
{
	hsmFwUpdate_auth_t *fwupdate_auth_req;
	HsmFwUpdateSrv_t *FwupdateReq = &hsm_fw_update_msg->HsmSrv.FwupdateReq;
	FwupdateReq->cmd = HSM_UPDATEFW_CMD_AUTH;
	fwupdate_auth_req = &FwupdateReq->upfwdate_srv.fwupdate_auth_req;
	fwupdate_auth_req->fw_type = fw_type;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	assert(sig_size <= SIG_BUF_SIZE);
	memcpy(fwupdate_auth_req->sig, sig_addr, sig_size);
	return TEE_SUCCESS;
}

/**
 * @NO{S06E11C09}
 * @ASIL{B}
 * @brief ipc auth func
 *
 * @param[in] sig_addr: sig addr
 * @param[in] sig_size: sig size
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
TEE_Result hsm_ipc_fw_update_auth(uint32_t fw_type, uint8_t *sig_addr, uint32_t sig_size)
{
	TEE_Result res;
	Hsm_MsgSrvType hsm_fw_update_msg;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	PTR_CHECK(sig_addr);
	memset((void*)&hsm_fw_update_msg, 0, sizeof(Hsm_MsgSrvType));
	res = hsm_ipc_fw_update_prepare_common(&hsm_fw_update_msg);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);
	res = hsm_ipc_fw_update_prepare_auth(&hsm_fw_update_msg, fw_type, sig_addr, sig_size);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);
	res = hsm_ipc_service_request(&hsm_fw_update_msg, &hsm_fw_update_msg, IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);
	res = hsm_ipc_fw_update_check_reply(&hsm_fw_update_msg, HSM_UPDATEFW_CMD_AUTH);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);

	return TEE_SUCCESS;
}

static TEE_Result hsm_ipc_fw_update_prepare_recrypt(
	Hsm_MsgSrvType *hsm_fw_update_msg,
	uint32_t fw_type, uint8_t *fw_buf, uint32_t fw_size)
{
	hsmFwUpdate_recrypt_t *fwupdate_recrypt_req;
	HsmFwUpdateSrv_t *FwupdateReq = &hsm_fw_update_msg->HsmSrv.FwupdateReq;
	FwupdateReq->cmd = HSM_UPDATEFW_CMD_RECRYPT;
	fwupdate_recrypt_req = &FwupdateReq->upfwdate_srv.fwupdate_recrypt_req;
	fwupdate_recrypt_req->fw_type = fw_type;
	fwupdate_recrypt_req->fw_paddr = virt_to_phys(fw_buf);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_PA(fwupdate_recrypt_req->fw_paddr, fw_buf);
	fwupdate_recrypt_req->fw_size = fw_size;

	IMSG("%s %d:To Hsm fw_paddr 0x%lx, fw_size 0x%x\n",
		__func__, __LINE__, fwupdate_recrypt_req->fw_paddr, fwupdate_recrypt_req->fw_size);

	return TEE_SUCCESS;
}

static TEE_Result hsm_ipc_fw_update_prepare_load_rca2hsm(
	Hsm_MsgSrvType *hsm_fw_update_msg,
	uint8_t *rca_buf, uint32_t rca_size)
{
	hsmFwUpdate_rca_t *fwupdate_rca_req;
	HsmFwUpdateSrv_t *FwupdateReq = &hsm_fw_update_msg->HsmSrv.FwupdateReq;

	FwupdateReq->cmd = TA_FW_UPDATE_CMD_LOAD_RCA;

	fwupdate_rca_req = &FwupdateReq->upfwdate_srv.fwupdate_rca_req;
	fwupdate_rca_req->rca_paddr = virt_to_phys(rca_buf);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_PA(fwupdate_rca_req->rca_paddr, rca_buf);

	fwupdate_rca_req->rca_size = rca_size;

	IMSG("%s %d:To Hsm rca_paddr 0x%lx, rca_size 0x%x\n",
		__func__, __LINE__, fwupdate_rca_req->rca_paddr, fwupdate_rca_req->rca_size);

	return TEE_SUCCESS;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
TEE_Result hsm_ipc_fw_update_recrypt(uint32_t fw_type, uint8_t *fw_buf, uint32_t fw_size)
{
	TEE_Result res;
	uint32_t crc;
	Hsm_MsgSrvType hsm_fw_update_msg;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	PTR_CHECK(fw_buf);
	memset((void*)&hsm_fw_update_msg, 0, sizeof(Hsm_MsgSrvType));
	res = hsm_ipc_fw_update_prepare_common(&hsm_fw_update_msg);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);
	res = hsm_ipc_fw_update_prepare_recrypt(&hsm_fw_update_msg, fw_type, fw_buf, fw_size);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);

	cache_operation(TEE_CACHEFLUSH, fw_buf, fw_size);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	crc = hb_crc32(0, fw_buf, fw_size);
	IMSG("%s %d:To Hsm fw_buf crc 0x%x\n", __func__, __LINE__, crc);

	res = hsm_ipc_service_request(&hsm_fw_update_msg, &hsm_fw_update_msg ,IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);

	cache_operation(TEE_CACHEINVALIDATE, fw_buf, fw_size);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	crc = hb_crc32(0, fw_buf, fw_size);
	IMSG("%s %d:From Hsm fw_buf crc 0x%x\n", __func__, __LINE__, crc);

	res = hsm_ipc_fw_update_check_reply(&hsm_fw_update_msg, HSM_UPDATEFW_CMD_RECRYPT);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);

	return TEE_SUCCESS;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
TEE_Result hsm_ipc_fw_update_load_rca2hsm(uint8_t *rca_buf, uint32_t rca_size)
{
	TEE_Result res;
	uint32_t crc;
	Hsm_MsgSrvType hsm_fw_update_msg;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	PTR_CHECK(rca_buf);
	memset((void*)&hsm_fw_update_msg, 0, sizeof(Hsm_MsgSrvType));
	res = hsm_ipc_fw_update_prepare_common(&hsm_fw_update_msg);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);
	res = hsm_ipc_fw_update_prepare_load_rca2hsm(&hsm_fw_update_msg, rca_buf, rca_size);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);

	cache_operation(TEE_CACHEFLUSH, rca_buf, rca_size);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	crc = hb_crc32(0, rca_buf, rca_size);
	IMSG("%s %d:To Hsm rca_buf crc 0x%x\n", __func__, __LINE__, crc);

	res = hsm_ipc_service_request(&hsm_fw_update_msg, &hsm_fw_update_msg ,IPC_SERVICE_NEED_COPY);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);

	cache_operation(TEE_CACHEINVALIDATE, rca_buf, rca_size);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	crc = hb_crc32(0, rca_buf, rca_size);
	IMSG("%s %d:From Hsm rca_buf crc 0x%x\n", __func__, __LINE__, crc);

	res = hsm_ipc_fw_update_check_reply(&hsm_fw_update_msg, TA_FW_UPDATE_CMD_LOAD_RCA);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	CHECK_RES(res);

	return TEE_SUCCESS;
}
