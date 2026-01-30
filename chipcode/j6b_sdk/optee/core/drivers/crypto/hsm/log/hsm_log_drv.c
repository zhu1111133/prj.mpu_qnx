#include "hsm_interface.h"
#include "hsm_common_interface.h"
#include "hsm_log_interface.h"
#include "hsm_ipc_service.h"
#include "hsm_log.h"

#define HSM_LOG_INIT 0

uint32_t hsm_log_init(void)
{
        uint32_t ret_val;

	Hsm_MsgSrvType req_msg = {0};

        req_msg.Magic = HSM_MSG_DATA_MAGIC;
        req_msg.SrvType = HSM_SRV_LOG;
        req_msg.ReqType = HSM_IPC_REQTYPE_ASYNC_IRQ;
        req_msg.SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
        req_msg.Result  = HSM_RSP_INIT;

        req_msg.HsmSrv.logReq.logStartPtr = HSM_LOG_START_PTR;
        req_msg.HsmSrv.logReq.logSize = HSM_LOG_SIZE;
        req_msg.HsmSrv.logReq.cmd = HSM_LOG_INIT;

        ret_val = hsm_ipc_service_request(&req_msg, &req_msg, IPC_SERVICE_NEED_COPY);
	if(ret_val) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		return ret_val;
	}

	return ret_val;
}