/**
 * @file hsm_ipc_service.c
 *
 * @NO{S06E08C10}
 * @ASIL{B}
 */
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/ 
#include <kernel/delay.h>
#include <kernel/misc.h>
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>
#include <kernel/interrupt.h>
#include <kernel/thread.h>
#include <kernel/thread_private.h>
#include <kernel/spinlock.h>
#include "hsm_ipc_service.h"
#include "hsm_utils_mem.h"
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define IPC_ASYNC_IRQ_CHAN      IpcConf_IpcInstance_0_IpcChannel_0
#define IPC_ASYNC_IRQ_INSTANCE  IpcConf_IpcInstance_IpcInstance_1
#define IPC_ASYNC_POLL_CHAN     IpcConf_IpcInstance_1_IpcChannel_1
#define IPC_ASYNC_POLL_INSTANCE IpcConf_IpcInstance_IpcInstance_1
#define IPC_SYNC_CHAN           IpcConf_IpcInstance_1_IpcChannel_0
#define IPC_SYNC_INSTANCE       IpcConf_IpcInstance_IpcInstance_0
#define IPC_SEND_TIMEOUT        (0U)//(10*1000us)

#define IPC_TIME_INTERNAL_MS    (1U)
#define IPC_TIME_MAX_MS         (5000U)
#define IPC_WAIT_RSP_US_MAX     (10000000U)
#define IPC_WAIT_BUF_MS_MAX     (30000U)
#define IPC_POLL_BUF_MS         (10)
#define IPC_MAX_TASK_NUM        (64U)       
//#define IPC_ASYNC_IRQ_SUPPORT 1
#define DEBUG_OPEN_FLAG 1
/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
static hsm_ipc_ctx_t g_ctx;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hsm_ipc_priv_t g_priv[IPC_MAX_INSTANCE_NUM][IPC_MAX_CHANNEL_NUM][IPC_MAX_BUF_NUM];

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
#ifdef HSM_DEBUG_LOG_OPEN
#include <arm.h>
uint32_t arm_cntpct_get_teeus_time(uint32_t *seconds, uint32_t *us)
{
	uint64_t cntpct = barrier_read_counter_timer();
	uint32_t cntfrq = read_cntfrq();

	*seconds = cntpct / cntfrq;
	*us = (cntpct % cntfrq) / (cntfrq / 1000000);
	//EMSG("cntfrq=%llu;cntpct=0x%llx\r\n",cntfrq, cntpct);
	return 0;
}

void get_interval_time(char *Info, uint32_t StartFlag)
{
	TEE_Result res = TEE_SUCCESS;
	uint64_t interval_us[8] = {0};
	static uint32_t base_seconds[8];
	static uint32_t base_us[8];
	static uint32_t curr_seconds[8];
	static uint32_t curr_us[8];
	uint32_t core_id = thread_get_id();
	if(core_id>=8)
	{
		EMSG("%s:core=%d error\r",Info,core_id);
		return;
	}
    if(StartFlag == 0) {
		res = arm_cntpct_get_teeus_time(&base_seconds[core_id] ,&base_us[core_id]);
		if (res != TEE_SUCCESS)
			return res;
		return;
    }

	res = arm_cntpct_get_teeus_time(&curr_seconds[core_id] ,&curr_us[core_id]);
	if (res != TEE_SUCCESS)
		return res;

	interval_us[core_id] = (curr_seconds[core_id] - base_seconds[core_id]) * 1000000 + curr_us[core_id] - base_us[core_id];
	EMSG("%s:thread(%d) interval %lu us\r",Info,core_id,interval_us[core_id]);
}

static void hsm_get_interval_time(char *info)
{
	get_interval_time("udelay100",0);
	for(uint32_t i =0;i<100;i++)
	{
		udelay(1);
	}
	get_interval_time("udelay",1);
	
	get_interval_time("waittee1",0);
	tee_time_wait(1);
	//11165us
	get_interval_time("waittee1",1);
}
static uint32_t hsm_debug_insert(char *name,uint32 value)
{
	static uint32_t times = 0;

	times++;
	if(times <= 1000)
	{
		//EMSG("%s:thread(%d);times:%d\n",name,thread_get_id(),times);
		return 0;
	}
	get_interval_time(name,0);
	udelay(100000);
	get_interval_time(name,1);
	EMSG("%s:thread(%d);times:%d\n",name,thread_get_id(),times);
	return TEE_ERROR_GENERIC;
}
static uint32_t hsm_ipc_priv_dump(uint16_t instance, uint16_t channel)
{
	uint8_t i = 0;
	
	for(i = 0; i < IPC_MAX_BUF_NUM; i++)
	{
		EMSG("thread(%d):priv(%p)state=%d;priv_data=0x%lx\n",thread_get_id(),
			&g_priv[instance][channel][i],
			g_priv[instance][channel][i].state,
			g_priv[instance][channel][i].priv_data);
	}
	return TEE_SUCCESS;	
}
static void hsm_dump_msg_entry(Hsm_MsgSrvType *MsgEntry,void *PrivData)
{
	IMSG("OPTEE:Hsm_MsgSrvType=0x%llx;priv=0x%llx\r\n",MsgEntry,PrivData);
    IMSG("Magic(0x%x)=0x%x\r\n",&MsgEntry->Magic,MsgEntry->Magic);
    IMSG("SrvType(0x%x)=%d\r\n",&MsgEntry->SrvType,MsgEntry->SrvType);
    IMSG("Session(0x%x)=%d\r\n",&MsgEntry->Session,MsgEntry->Session);
    IMSG("ChanId(0x%x)=%d\r\n",&MsgEntry->ChanId,MsgEntry->ChanId);
    IMSG("Instance(0x%x)=%d\r\n",&MsgEntry->Instance,MsgEntry->Instance);
    IMSG("TimeOut(0x%x)=%d\r\n",&MsgEntry->TimeOut,MsgEntry->TimeOut);
    IMSG("ReplySize(0x%x)=0x%x\r\n",&MsgEntry->ReplySize,MsgEntry->ReplySize);
    IMSG("ReqType(0x%x)=%d\r\n",&MsgEntry->ReqType,MsgEntry->ReqType);
    IMSG("SrcId.MsgOwner(0x%x)=0x%x\r\n",&MsgEntry->SrcId,MsgEntry->SrcId.MsgOwner);
    IMSG("DstId.MsgOwner(0x%x)=0x%x\r\n",&MsgEntry->DstId,MsgEntry->DstId.MsgOwner);
    IMSG("Result(0x%x)=0x%x\r\n",&MsgEntry->Result,MsgEntry->Result);
    IMSG("PollState0x%x=0x%x\r\n",&MsgEntry->PollState,MsgEntry->PollState);
    if(MsgEntry->SrvType == HSM_SRV_KEYM)
    {
        IMSG("[MsgSrv]KmReq.Cmd=0x%x\r\n", MsgEntry->HsmSrv.KmReq.Cmd);
        if(MsgEntry->HsmSrv.KmReq.Cmd == HSM_KM_CMD_GEN_KEY)
        {
            IMSG("[MsgSrv]KmReq.GenKeyReq.KeyId=%d\r\n", MsgEntry->HsmSrv.KmReq.Srv.GenKeyReq.KeyId);
            IMSG("[MsgSrv]KmReq.GenKeyReq.KeyType=%d;bit=%d;curve=%d\r\n", MsgEntry->HsmSrv.KmReq.Srv.GenKeyReq.KeyInfo.KeyProps.KeyType,
                    MsgEntry->HsmSrv.KmReq.Srv.GenKeyReq.KeyInfo.KeyProps.KeyBitLen,
                    MsgEntry->HsmSrv.KmReq.Srv.GenKeyReq.KeyInfo.KeyProps.m.CurveType);      
        }
        if(MsgEntry->HsmSrv.KmReq.Cmd == HSM_KM_CMD_EXPORT_KEY)
        {
            IMSG("[MsgSrv]KmReq.ExportKeyReq.KeyId=%d\r\n", MsgEntry->HsmSrv.KmReq.Srv.ExportKeyReq.KeyId);
        }
        if(MsgEntry->HsmSrv.KmReq.Cmd == HSM_KM_CMD_GET_KEY_INFO)
        {
			IMSG("[MsgSrv]KmReq.GetKeyInfoReq.KeyId=%d\r\n", MsgEntry->HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyId);
            IMSG("[MsgSrv]KmReq.GetKeyInfoReq.KeyType=%d\r\n", MsgEntry->HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps.KeyType);
            IMSG("[MsgSrv]KmReq.GetKeyInfoReq.KeyBitLen=%d\r\n", MsgEntry->HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps.KeyBitLen);
        }
    }
    if(MsgEntry->SrvType == HSM_SRV_CRYPTO)
    {
        IMSG("[MsgSrv]CryptoReq.Cmd=0x%x\r\n", MsgEntry->HsmSrv.CryptoReq.Cmd);
        if(MsgEntry->HsmSrv.CryptoReq.Cmd == HSM_CRYPT_CMD_SYM)
        {
            IMSG("[MsgSrv]SymReq.SkcipherAlgo=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.SymReq.SkcipherAlgo);
            IMSG("[MsgSrv]SymReq.SkcipherMode=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.SymReq.SkcipherMode);
	 		if(HSM_CRYPTO_REQUEST_INIT==MsgEntry->HsmSrv.CryptoReq.Srv.SymReq.ReqType)
			{
				IMSG("[MsgSrv]SymReq.ReqType=0x%x\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.SymReq.ReqType);
				IMSG("[MsgSrv]SymReq.InitReq.KeyId=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.SymReq.Req.InitReq.KeyId);
				IMSG("[MsgSrv]SymReq.InitReq.IvLength=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.SymReq.Req.InitReq.IvLength);
			}
		}
        if(MsgEntry->HsmSrv.CryptoReq.Cmd == HSM_CRYPT_CMD_SIGN)
        {
            IMSG("[MsgSrv]SignReq.SignAlgo=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.SignReq.SignAlgo);
            IMSG("[MsgSrv]SignReq.KeyId=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.SignReq.KeyId);
            IMSG("[MsgSrv]SignReq.SignDir=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.SignReq.SignDir);
            IMSG("[MsgSrv]SignReq.DataLength=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.SignReq.DataLength);
            IMSG("[MsgSrv]SignReq.DataPhyaddr=0x%x\r\n", (uint32_t)MsgEntry->HsmSrv.CryptoReq.Srv.SignReq.DataPhyaddr);
            IMSG("[MsgSrv]SignReq.SignLength=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.SignReq.SignatureLength);
            IMSG("[MsgSrv]SignReq.SignPhyaddr=0x%x\r\n", (uint32_t)MsgEntry->HsmSrv.CryptoReq.Srv.SignReq.SignaturePhyaddr);

	 		if(HSM_ALGO_RSASSA_PSS==MsgEntry->HsmSrv.CryptoReq.Srv.SignReq.SignAlgo)
			{
				IMSG("[MsgSrv]SignReq.RsaSsa.AsymHash=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.SignReq.Ctx.RsaSsa.AsymHash);
				IMSG("[MsgSrv]SignReq.RsaSsa.SaltLength=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.SignReq.Ctx.RsaSsa.SaltLength);
			}
		}
        if(MsgEntry->HsmSrv.CryptoReq.Cmd == HSM_CRYPT_CMD_ASYM_ENC)
        {
            IMSG("[MsgSrv]AcipherReq.AcipherAlgo=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.AcipherReq.AcipherAlgo);
            IMSG("[MsgSrv]AcipherReq.KeyId=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.AcipherReq.KeyId);
            IMSG("[MsgSrv]AcipherReq.EncryptDir=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.AcipherReq.EncryptDir);
            IMSG("[MsgSrv]AcipherReq.SrcLength=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.AcipherReq.SrcLength);
            IMSG("[MsgSrv]AcipherReq.SrcPhyaddr=0x%x\r\n", (uint32_t)MsgEntry->HsmSrv.CryptoReq.Srv.AcipherReq.SrcPhyaddr);
            IMSG("[MsgSrv]AcipherReq.DstLength=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.AcipherReq.DstLength);
            IMSG("[MsgSrv]AcipherReq.DstPhyaddr=0x%x\r\n", (uint32_t)MsgEntry->HsmSrv.CryptoReq.Srv.AcipherReq.DstPhyaddr);

	 		if(HSM_ALGO_RSAES_OAEP==MsgEntry->HsmSrv.CryptoReq.Srv.AcipherReq.AcipherAlgo)
			{
				IMSG("[MsgSrv]AcipherReq.RsaEs.AsymHash=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.AcipherReq.Ctx.RsaEs.AsymHash);
				IMSG("[MsgSrv]AcipherReq.RsaEs.LabelLength=%d\r\n", MsgEntry->HsmSrv.CryptoReq.Srv.AcipherReq.Ctx.RsaEs.LabelLength);
				IMSG("[MsgSrv]AcipherReq.RsaEs.LabelPhyaddr=0x%x\r\n", (uint32_t)MsgEntry->HsmSrv.CryptoReq.Srv.AcipherReq.Ctx.RsaEs.LabelPhyaddr);
			}
		}
    }
}

static void hsm_dump_msgentry_struct(void)
{
	DMSG("sizeof(Hsm_MsgSrvType)=%d\r\n",sizeof(Hsm_MsgSrvType));		
	DMSG("sizeof(uint16_t)=%d\r\n",sizeof(uint16_t));
	DMSG("sizeof(uint32_t)=%d\r\n",sizeof(uint32_t));	
	DMSG("sizeof(uint64_t)=%d\r\n",sizeof(uint64_t));	
	DMSG("sizeof(Hsm_ReqType)=%d\r\n",sizeof(Hsm_ReqType));
	DMSG("sizeof(Hsm_MsgType)=%d\r\n",sizeof(Hsm_MsgType));	
	DMSG("sizeof(Hsm_SrvResponseType)=%d\r\n",sizeof(Hsm_SrvResponseType));
	DMSG("sizeof(Hsm_KmReqType)=%d\r\n",sizeof(Hsm_KmReqType));
	DMSG("sizeof(Hsm_CryproSrv)=%d\r\n",sizeof(Hsm_CryproSrv));
	DMSG("sizeof(Hsm_CryptoReply)=%d\r\n",sizeof(Hsm_CryptoReply));
	DMSG("sizeof(Hsm_FreezeReqType)=%d\r\n",sizeof(Hsm_FreezeReqType));
	DMSG("sizeof(Hsm_GenKeyReqType)=%d\r\n",sizeof(Hsm_GenKeyReqType));
	DMSG("sizeof(Hsm_EraseKeyReqType)=%d\r\n",sizeof(Hsm_EraseKeyReqType));
	DMSG("sizeof(Hsm_GetKeyInfoReqType)=%d\r\n",sizeof(Hsm_GetKeyInfoReqType));
	DMSG("sizeof(Hsm_ImportKeyReqType)=%d\r\n",sizeof(Hsm_ImportKeyReqType));
	DMSG("sizeof(Hsm_ExportKeyReqType)=%d\r\n",sizeof(Hsm_ExportKeyReqType));
	DMSG("sizeof(Hsm_UpdateKeyReqType)=%d\r\n",sizeof(Hsm_UpdateKeyReqType));
	DMSG("sizeof(Hsm_DeriveKeyReqType)=%d\r\n",sizeof(Hsm_DeriveKeyReqType));
	DMSG("sizeof(Hsm_GenKekReqType)=%d\r\n",sizeof(Hsm_GenKekReqType));
	DMSG("sizeof(Hsm_GetKeyIdReqType)=%d\r\n",sizeof(Hsm_GetKeyIdReqType));
	DMSG("sizeof(Hsm_DeriveCopyKeyReqType)=%d\r\n",sizeof(Hsm_DeriveCopyKeyReqType));
	DMSG("sizeof(struct HSM_KeyContType)=%d\r\n",sizeof(struct HSM_KeyContType));
	DMSG("sizeof(Hsm_KeyInfoType)=%d\r\n",sizeof(Hsm_KeyInfoType));
	DMSG("sizeof(Hsm_CipherSchemeType)=%d\r\n",sizeof(Hsm_CipherSchemeType));
	DMSG("sizeof(Hsm_AcipherSchemeType)=%d\r\n",sizeof(Hsm_AcipherSchemeType));
	DMSG("sizeof(Hsm_SignSchemeType)=%d\r\n",sizeof(Hsm_SignSchemeType));
	DMSG("sizeof(Hsm_AuthSchemeType)=%d\r\n",sizeof(Hsm_AuthSchemeType));
}
#endif
#ifdef CFG_QEMU_EMU
hsm_ipc_entry_t g_ipc_entry[IPC_MAX_INSTANCE_NUM][IPC_MAX_CHANNEL_NUM][IPC_MAX_BUF_NUM];
Std_ReturnType Ipc_QemuGetFreeBuffs(uint32_t InstanceId,uint32_t ChanId,uint32_t Size,uint8_t **Buf)
{
	int i = 0;

	for(i = 0; i < IPC_MAX_BUF_NUM; i++)
	{
		if(g_ipc_entry[InstanceId][ChanId][i].PrivData == NULL)
		{
			*Buf = &g_ipc_entry[InstanceId][ChanId][i];
			DMSG("instance_id=%d;chan_id=%d;priv=0x%llx;thr%d\n",InstanceId,ChanId,g_ipc_entry[InstanceId][ChanId][i].PrivData,thread_get_id());
			g_ipc_entry[InstanceId][ChanId][i].PrivData = 0x18;
			break;
		}
	}

	if(i>=IPC_MAX_BUF_NUM)
		return 0x11;
	
	return 0;
}
Std_ReturnType Ipc_QemuReleaseBuffs(uint32_t InstanceId, uint32_t ChanId, uint8_t *Buf)
{
	hsm_ipc_entry_t *pentry = (hsm_ipc_entry_t *)Buf;
	pentry->PrivData = NULL;
	return 0;
}
#endif
// coverity[misra_c_2012_rule_8_7_violation]], ## violation reason SYSSW_V_8.7_02
uint32_t hsm_ipc_get_part(uint16_t *part_type , uint16_t *part_id)
{
	int32_t pos = (int32_t)__get_core_pos();
	TEE_Result res = TEE_SUCCESS;

	DMSG("core %zu \n", pos);

	if (pos >= CFG_TEE_CORE_NB_CORE) {
		return TEE_ERROR_BAD_PARAMETERS;
	}
	if (6 == CFG_TEE_CORE_NB_CORE) {
		*part_type = HSM_CORE_TYPE_MAIN_A78;
		*part_id = HSM_CORE_ID_MAIN_A78;
	} else if ((18 == CFG_TEE_CORE_NB_CORE)) {
		*part_type = HSM_CORE_TYPE_MAIN_A78;
		*part_id = HSM_CORE_ID_MAIN_A78;
	} else {
		EMSG("Invalid core num %d\n", CFG_TEE_CORE_NB_CORE);
		res = TEE_ERROR_NOT_SUPPORTED;
	}

	return res;
}

/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief translate core type to id
 * @param[in] core_type: Hsm_CoreTypeType
 * 
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t hsm_ipc_get_core_id(uint16_t core_type)
{
	switch(core_type) {
		case HSM_CORE_TYPE_HSM_R52:
			return HSM_CORE_ID_HSM_R52;
		case HSM_CORE_TYPE_MCU_R52:
			return HSM_CORE_ID_MCU_R52;
		case HSM_CORE_TYPE_MAIN_A78:
			return HSM_CORE_ID_MAIN_A78;
		case HSM_CORE_TYPE_MAIN_PART0:
			return HSM_CORE_ID_MAIN_PART0;
		case HSM_CORE_TYPE_MAIN_PART1:
			return HSM_CORE_ID_MAIN_PART1;
		case HSM_CORE_TYPE_MAIN_VM0:
			return HSM_CORE_ID_MAIN_VM0;
		case HSM_CORE_TYPE_MAIN_VM1:
			return HSM_CORE_ID_MAIN_VM1;
		case HSM_CORE_TYPE_MAIN_VM2:
			return HSM_CORE_ID_MAIN_VM2;
		case HSM_CORE_TYPE_MAIN_VM3:
			return HSM_CORE_ID_MAIN_VM3;
		default:
		//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
			break;				
	}
	return HSM_CORE_TYPE_COUNT;
}
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief init ipc channel
 * @param[in] p_dev_conf: ipc device config
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t hsm_ipc_channel_init(Ipc_InstanceConfigType *Ipc_Config)
{
	uint32_t j;
	hsm_ipc_channel_t *pchan = NULL;
	uint32_t instance_id = 0;

	instance_id = Ipc_Config->Ipc_InstanceId;
	if(instance_id >= IPC_MAX_INSTANCE_NUM)
	{
		EMSG("%s:invalid instance(%d)\n",__func__,instance_id);
		return TEE_ERROR_GENERIC;
	}

	for(j = 0; j < IPC_MAX_CHANNEL_NUM; j++)
	{
		pchan = &g_ctx.ipc_channel[instance_id][j];
		pchan->instance_id = Ipc_Config->Ipc_InstanceId;
		pchan->channel_id = j;
		pchan->state = HSM_IPC_CHANNEL_FREE;
		pchan->req_type = (uint32_t)HSM_IPC_REQTYPE_INVALID;

		mutex_init(&pchan->channel_mutex);
	}
	
	return 0;	
}

/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief get free ipc channel
 *
 * @param[out] chan_id: point to free ipc channel number
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t hsm_ipc_check_req_channel(uint16_t instance_id  __maybe_unused, uint16_t chan_id, Hsm_ReqType req_type)
{
	uint32_t ret_val = TEE_SUCCESS;

	switch(req_type)
	{
		case HSM_IPC_REQTYPE_SYNC:
		{
			if((uint32_t)chan_id != IPC_SYNC_CHAN)
			{
				ret_val = TEE_ERROR_BAD_PARAMETERS;
			}
			break;
		}
		case HSM_IPC_REQTYPE_ASYNC_IRQ:
		{
			if((uint32_t)chan_id != IPC_ASYNC_IRQ_CHAN)
			{
				ret_val = TEE_ERROR_BAD_PARAMETERS;
			}
			break;
		}
		case HSM_IPC_REQTYPE_ASYNC_POLL:
		{
			if((uint32_t)chan_id != IPC_ASYNC_POLL_CHAN)
			{
				ret_val = TEE_ERROR_BAD_PARAMETERS;
			}
			break;
		}
		default:
		{
			ret_val = TEE_ERROR_BAD_PARAMETERS;
			break;
		}
	}

	return ret_val;	
}
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief get free ipc channel
 *
 * @param[out] chan_id: point to free ipc channel number
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t hsm_ipc_get_req_channel(uint16_t *instance_id, uint16_t *chan_id, Hsm_ReqType req_type)
{
	uint16_t  channel = 0;
	uint16_t  instance = 0;
	uint32_t ret_val = TEE_SUCCESS;

	if(req_type == HSM_IPC_REQTYPE_ASYNC_IRQ)
	{
		instance = (uint16_t)IPC_ASYNC_IRQ_INSTANCE;
		channel = (uint16_t)IPC_ASYNC_IRQ_CHAN;
	}
	else if(req_type == HSM_IPC_REQTYPE_ASYNC_POLL)
	{
		instance = (uint16_t)IPC_ASYNC_POLL_INSTANCE;
		channel = (uint16_t)IPC_ASYNC_POLL_CHAN;
	}		
	else if(req_type == HSM_IPC_REQTYPE_SYNC)
	{
		instance = (uint16_t)IPC_SYNC_INSTANCE;
		channel = (uint16_t)IPC_SYNC_CHAN;
	}
	else 
	{
		return TEE_ERROR_BUSY;
	}
	
	*chan_id = channel;
	*instance_id = instance;

	return ret_val;	
}
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief release ipc channel
 *
 * @param[in] chan_id: point to ipc channel number for release
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_ipc_release_req_channel(uint16_t instance_id, uint16_t chan_id)
{	
	(void)chan_id;
	(void)instance_id;
	return ;
}
#if 0
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief get free ipc channel
 *
 * @param[out] chan_id: point to free ipc channel number
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
__attribute__((unused)) static uint32_t hsm_ipc_get_free_channel(uint32_t *chan_id, uint32_t req_type)
{
	uint32_t  i = 0, j;
	uint32_t ret = TEE_SUCCESS;
	hsm_ipc_channel_t *pchan = NULL;

	mutex_lock(&g_ctx.g_mutex);
	
	for(i = 0; i < IPC_MAX_INSTANCE_NUM; i++)
	{
		for(j = 0; j < IPC_MAX_CHANNEL_NUM; j++)
		{
			pchan = &g_ctx.ipc_channel[i][j];
			if(pchan->state == HSM_IPC_CHANNEL_FREE)
			{
				*chan_id = pchan->channel_id;
				pchan->state = HSM_IPC_CHANNEL_USED;
				break;
			}
		}
	}

	mutex_unlock(&g_ctx.g_mutex);

	if(i >= IPC_MAX_CHANNEL_NUM)
	{
		ret = TEE_ERROR_BUSY;
	}
	(void)req_type;
	return ret;	
}
#endif
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief release ipc channel
 *
 * @param[in] chan_id: point to ipc channel number for release
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
__attribute__((unused)) static void hsm_ipc_release_free_channel(uint16_t instance_id, uint16_t chan_id)
{
	hsm_ipc_channel_t *pchan = NULL;

	if(chan_id >= IPC_MAX_CHANNEL_NUM) {
		EMSG("%s: fail\n",__func__);
		return ;
	}

	mutex_lock(&g_ctx.g_mutex);
	
	pchan = &g_ctx.ipc_channel[instance_id][chan_id];
	if(pchan->state == HSM_IPC_CHANNEL_USED) {
		pchan->state = HSM_IPC_CHANNEL_FREE;
	}

	mutex_unlock(&g_ctx.g_mutex);
	
	return ;	
}

/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief find private data by wait_queue pointer
 *
 * @param[out] priv: pointer to private data
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */

/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief get private data
 *
 * @param[out] priv: pointer to private data
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t hsm_ipc_priv_get(uint16_t instance, uint16_t channel, struct hsm_ipc_priv_t **priv)
{
	uint8_t i = 0;
	
	if(channel >= IPC_MAX_CHANNEL_NUM || 
	   instance >= IPC_MAX_INSTANCE_NUM || (priv == NULL))
	{
		EMSG("%s: fail\n",__func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	for(i = 0; i < IPC_MAX_BUF_NUM; i++)
	{
		if(g_priv[instance][channel][i].state == HSM_IPC_PRIV_FREED)
		{
			//memset(&g_priv[instance][channel][i], 0 ,sizeof(struct hsm_ipc_priv_t));
			g_priv[instance][channel][i].state = HSM_IPC_PRIV_INUSED;
			*priv = &g_priv[instance][channel][i];		
			break;
		}
	}
	if(i >= IPC_MAX_BUF_NUM){
		return TEE_ERROR_GENERIC;
	}

	return TEE_SUCCESS;	
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t hsm_ipc_priv_get_loop(uint16_t instance, uint16_t channel, struct hsm_ipc_priv_t **priv)
{
	uint32_t ret_val = 0;
	uint32_t mytime = 0;
	TEE_Time base_time = { };
	TEE_Time current_time = { };

	if(channel >= IPC_MAX_CHANNEL_NUM || 
	   instance >= IPC_MAX_INSTANCE_NUM || (priv == NULL))
	{
		EMSG("%s: fail\n",__func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	ret_val = tee_time_get_sys_time(&base_time);
	if (ret_val != (uint32_t)TEE_SUCCESS)
	{
		EMSG("thread(%d)(%d,%d)get systime fail\n",thread_get_id(),instance,channel);
		return ret_val;
	}
	mutex_lock(&g_ctx.ipc_channel[instance][channel].channel_mutex);	
	while(true)
	{
		ret_val = hsm_ipc_priv_get(instance, channel, priv);
		if(ret_val == (uint32_t)TEE_SUCCESS){
			break;
		} else {
			DMSG("thread(%d):hsm_ipc_priv_get(%d,%d)\n",thread_get_id(),instance,channel);

			mutex_unlock(&g_ctx.ipc_channel[instance][channel].channel_mutex);
			ret_val = tee_time_get_sys_time(&current_time);
			if (ret_val != (uint32_t)TEE_SUCCESS)
			{
				EMSG("thread(%d)(%d,%d)get systime fail\n",thread_get_id(),instance,channel);
				return ret_val;
			}

			mytime = (current_time.seconds - base_time.seconds) * 1000U +
				current_time.millis - base_time.millis;
			if (mytime >= IPC_WAIT_BUF_MS_MAX)
			{
				EMSG("thread(%d)(%d,%d)get priv buf (%d) timeout\n",thread_get_id(),instance,channel,mytime);
				return TEE_ERROR_NO_DATA;
			}

			tee_time_wait(IPC_POLL_BUF_MS);

			mutex_lock(&g_ctx.ipc_channel[instance][channel].channel_mutex);
			
			DMSG("thread(%d) is awakened(%d,%d)success\n",thread_get_id(),instance,channel);			
			continue;
		}
	}
	mutex_unlock(&g_ctx.ipc_channel[instance][channel].channel_mutex);

	return ret_val;	
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t hsm_ipc_get_free_buf_loop(Hsm_ReqType req_type, uint32_t instance, uint32_t channel, uint32_t size, hsm_ipc_entry_t **entry)
{
	uint32_t ret_val = 0;
	uint32_t mytime = 0;
	TEE_Time base_time = { };
	TEE_Time current_time = { };

	if(channel >= IPC_MAX_CHANNEL_NUM || 
	   instance >= IPC_MAX_INSTANCE_NUM || (entry == NULL))
	{
		EMSG("%s: fail\n",__func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	ret_val = tee_time_get_sys_time(&base_time);
	if (ret_val != (uint32_t)TEE_SUCCESS)
	{
		EMSG("thread(%d)(%d,%d)get systime fail\n",thread_get_id(),instance,channel);
		return ret_val;
	}

	mutex_lock(&g_ctx.ipc_channel[instance][channel].channel_mutex);
	while(true)
	{
#ifndef CFG_QEMU_EMU
		ret_val = Ipc_GetFreeBuffs(instance, channel, size, (uint8 **)entry);
#else
		ret_val = Ipc_QemuGetFreeBuffs(instance, channel, size, entry);
#endif
		if(ret_val == (uint32_t)TEE_SUCCESS){
			break;
		} else {
			//when request from uboot
			if(req_type != HSM_IPC_REQTYPE_ASYNC_POLL)
			{
				DMSG("thread(%d):Ipc_GetFreeBuffs(%d,%d)\n",thread_get_id(),instance,channel);
				mutex_unlock(&g_ctx.ipc_channel[instance][channel].channel_mutex);
				ret_val = tee_time_get_sys_time(&current_time);
				if (ret_val != (uint32_t)TEE_SUCCESS)
				{
					EMSG("thread(%d)(%d,%d)get systime fail\n",thread_get_id(),instance,channel);
					return ret_val;
				}

				mytime = (current_time.seconds - base_time.seconds) * 1000U +
					current_time.millis - base_time.millis;
				if (mytime >= IPC_WAIT_BUF_MS_MAX)
				{
					EMSG("thread(%d)(%d,%d)get ipc buf timeout\n",thread_get_id(),instance,channel);	
					return TEE_ERROR_NO_DATA;
				}

				tee_time_wait(IPC_POLL_BUF_MS);

				mutex_lock(&g_ctx.ipc_channel[instance][channel].channel_mutex);
				DMSG("thread(%d) is awakened(%d,%d);\n",thread_get_id(),instance,req_type);

				continue;
			}
			else
			{
				EMSG("thread(%d) Ipc_GetFreeBuffs(%d,%d)req_type=%d fail\n",
						thread_get_id(),instance,channel,req_type);	
				break;
			}
		}
	}
	mutex_unlock(&g_ctx.ipc_channel[instance][channel].channel_mutex);

	return ret_val;	
}
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief free private data
 *
 * @param[out] priv: pointer to private data
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_ipc_priv_put(uint16_t instance __maybe_unused, uint16_t channel __maybe_unused, struct hsm_ipc_priv_t *priv)
{
	uint32_t exceptions = 0;
	if((void *)priv == NULL) {
		return ;
	}

	exceptions = cpu_spin_lock_xsave(&priv->priv_lock);
	if(priv->state != HSM_IPC_PRIV_TIMEOUT)
	{
		//EMSG("thread(%d):priv=%p state(%d->0)\n",thread_get_id(),priv,priv->state);
		priv->state = HSM_IPC_PRIV_FREED; //infree;freed/inused
	}
	if(priv->state == HSM_IPC_PRIV_TIMEOUT)
	{
		//EMSG("thread(%d):priv=%p state(%d->4)\n",thread_get_id(),priv,priv->state);
		priv->state = HSM_IPC_PRIV_FREE_INIRQ;
	}
	cpu_spin_unlock_xrestore(&priv->priv_lock, exceptions);
}
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief acquire ipc entry from local ipc queue
 *
 * @param[out] pentry: pointer to ipc entry 
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t hsm_ipc_entry_alloc(uint16_t instance_id, uint16_t chan_id, Hsm_ReqType req_type, Hsm_MsgSrvType *reply, hsm_ipc_entry_t **pentry)
{
	uint32_t  ret_val = 0U;
	uint32_t  size = 0;
	hsm_ipc_entry_t *entry = NULL;
	struct hsm_ipc_priv_t  *priv = NULL;

	if (pentry == NULL || reply == NULL) {
		EMSG("%s: fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}
	if(chan_id >= IPC_MAX_CHANNEL_NUM || instance_id >= IPC_MAX_INSTANCE_NUM) {
		EMSG("%s: instance=%d;chan=%d error\n",__func__,instance_id,chan_id);
		return TEE_ERROR_GENERIC;
	}

	//DMSG("instance_id=%d;chan=%d\n",instance_id,chan_id);	
	if (req_type == HSM_IPC_REQTYPE_ASYNC_IRQ && priv == NULL) {
		ret_val = hsm_ipc_priv_get_loop(instance_id, chan_id, &priv);
		if(ret_val != (uint32_t)TEE_SUCCESS) {
			DMSG("thread(%d):hsm_ipc_priv_get_loop(%d,%d) fail(0x%x),wait wakeup\n",thread_get_id(),instance_id,chan_id,ret_val);
			return TEE_ERROR_OUT_OF_MEMORY;
		}
	}

	size = (uint32_t)IPC_MAX_BUF_SIZE;
	ret_val = hsm_ipc_get_free_buf_loop(req_type, instance_id, chan_id, size, &entry);
	if(ret_val == (uint32_t)TEE_SUCCESS) {
		//memset(entry,0,sizeof(hsm_ipc_entry_t));
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		entry->PrivData = (uint64_t)priv;
		reply->Result = HSM_RSP_INIT;
		if(priv != NULL)
		{
			priv->reply_msg = reply;
		}
		entry->MsgEntry.ChanId = chan_id;
		entry->MsgEntry.Instance = instance_id;
		*pentry = entry;
	} else {
		EMSG("thread(%d):(%d,%d) entry=%p fail(0x%x)\n",thread_get_id(),instance_id,chan_id,entry,ret_val);
		if(priv != NULL)
		{
			hsm_ipc_priv_put(instance_id, chan_id, priv);
		}
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	return ret_val;
}
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief free ipc priv to local
 *
 * @param[out] pentry: pointer to ipc entry 
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t hsm_ipc_entry_free(uint16_t instance, uint16_t channel, Hsm_ReqType  req_type, struct hsm_ipc_priv_t  *priv)
{	
	if (instance >= IPC_MAX_INSTANCE_NUM || channel >= IPC_MAX_CHANNEL_NUM) {
		EMSG("%s: fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}

	mutex_lock(&g_ctx.ipc_channel[instance][channel].channel_mutex);

	if (req_type == HSM_IPC_REQTYPE_ASYNC_IRQ) {
		if (priv != NULL)
		{
			hsm_ipc_priv_put(instance, channel, priv);
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			if (priv->priv_data != (uint64_t)priv)
			{
				EMSG("priv(%lu!=%p) fail\n", priv->priv_data, priv);
			} 
		}
	}
	if(g_ctx.ipc_channel[instance][channel].need_wakeup)
	{
		wq_wake_next(&g_ctx.ipc_channel[instance][channel].wq, priv, NULL, -1);
		DMSG("thread%d:wakeup(g_ctx.ipc_channel[%d][%d]) success\n",thread_get_id(),instance,channel);
	}
#ifdef CFG_QEMU_EMU
	Ipc_QemuReleaseBuffs(instance, channel, pentry);
#endif

	mutex_unlock(&g_ctx.ipc_channel[instance][channel].channel_mutex);
	
	hsm_ipc_release_req_channel(instance, channel);
	
	return TEE_SUCCESS;
}
static void hsm_ipc_irq_rx_data(hsm_ipc_entry_t  *p_entry)
{
	uint32_t exceptions;
	struct hsm_ipc_priv_t *priv = NULL;
	
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	priv = (struct hsm_ipc_priv_t *)p_entry->PrivData;
	if (priv == NULL)
	{
		EMSG("%s:PrivData error\n",__func__);
		return;
	}

	if(priv->reply_msg != NULL)
	{
		exceptions = cpu_spin_lock_xsave(&priv->priv_lock);
		if (priv->state == HSM_IPC_PRIV_INUSED)
		{
			memcpy(priv->reply_msg, &p_entry->MsgEntry, sizeof(Hsm_MsgSrvType));
			priv->priv_data = p_entry->PrivData;
		}
		else if (priv->state == HSM_IPC_PRIV_TIMEOUT)
		{
			DMSG("priv(0x%x)->state(%d->3) is timeout\n",priv,priv->state);
			priv->state = HSM_IPC_PRIV_FREE_INTHR;
		}
		else if (priv->state == HSM_IPC_PRIV_FREE_INIRQ)
		{
			DMSG("priv(0x%x)->state(%d->0) is freeinirq\n",priv,priv->state);
			priv->state = HSM_IPC_PRIV_FREED;
		}
		else
		{
			EMSG("priv->state(%d) is error\n",priv->state);
		}
		cpu_spin_unlock_xrestore(&priv->priv_lock, exceptions);

		#ifdef IPC_ASYNC_IRQ_SUPPORT
		DMSG("irq wake up 0x%x;\n",p_entry);
		wq_wake_next(&priv->wq, &p_entry, NULL, -1);
		#endif
	}
	else
	{
		EMSG("%s:priv->reply_msg is NULL\n",__func__);
	}
}
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief ipc rx interrupt handler
 *
 * @param[in] channel: rx channel id
 *
 * @return NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_4_violation]], ## violation reason SYSSW_V_8.4_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void hsm_ipc_rx_irq_cb(void *arg __maybe_unused, uint32_t instance, uint32_t channel, void *buf, uint32_t size)
{	
	uint32_t ret_val  = 0;
	hsm_ipc_entry_t  *p_entry = NULL;	
	Hsm_MsgSrvType   *p_msg = NULL;

	if ((buf == NULL) || (size != (uint32_t)IPC_MAX_BUF_SIZE)) 
	{
		EMSG("%s:invalid input params\n",__func__);
		return ;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p_entry = (hsm_ipc_entry_t *)buf;

	p_msg = &p_entry->MsgEntry;
#ifdef HSM_DEBUG_LOG_OPEN
	hsm_dump_msg_entry(p_msg,p_entry->PrivData);	
#endif
	if  ((p_msg->Magic != HSM_MSG_DATA_MAGIC) ||
		 (p_msg->ReqType != HSM_IPC_REQTYPE_ASYNC_IRQ &&
		 p_msg->ReqType != HSM_IPC_REQTYPE_SYNC &&
		 p_msg->ReqType != HSM_IPC_REQTYPE_ASYNC_POLL)
#ifdef IPC_SHADOW_BUF_TAG
		 || p_msg->DstId.MsgId != 0u
#endif
		 )
	{
		EMSG("invalid params\n");
		p_msg->Result = HSM_RSP_IPC_REQ_INVALID;
		ret_val = Ipc_FreeRemoteBuffs(instance, channel, (void *)buf);
		if(ret_val) {
			EMSG("Ipc_FreeRemoteBuffs fail\n");
		}
		return ;
	}

	hsm_ipc_irq_rx_data(p_entry);

	ret_val = Ipc_FreeRemoteBuffs(instance, channel, (void *)buf);
	if(ret_val) {
		p_entry->MsgEntry.Result = HSM_RSP_IPC_NOBUF;
		EMSG("Ipc_FreeRemoteBuffs fail\n");
		return ;
	}
}

/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief translate hsm response to error number
 *
 * @param[in] response: return value from hsm
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
__attribute__((unused)) static uint32_t hsm_ipc_translate_response(Hsm_SrvResponseType response)
{
    TEE_Result ret_val = 0;

    switch (response)
    {
        case HSM_RSP_OK:
            ret_val = (TEE_Result)TEE_SUCCESS;
            break;
        case HSM_RSP_IPC_TIMEOUT:
			ret_val = (TEE_Result)HSM_RSP_IPC_TIMEOUT;
			break;
        default:
            ret_val = (TEE_Result)TEE_ERROR_GENERIC;
            break;
    }

    return ret_val;
}

/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief check return value from hsm
 *
 * @param[in] p_entry: pointer to ipc entry
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static Hsm_SrvResponseType hsm_ipc_check_response(hsm_ipc_entry_t *p_entry)
{
	Hsm_SrvResponseType     response;

	response = p_entry->MsgEntry.Result;
	
	return response;
}

/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief copy hsm response to upper code
 *
 * @param[in] p_entry: pointer to ipc entry
 *
 * @return 0: NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
__attribute__((unused)) static void hsm_ipc_copy_response(Hsm_MsgSrvType *src,Hsm_MsgSrvType *dst)
{
    if (src->ReplySize == 0U)
    {
        memcpy((uint8_t *)dst, (uint8_t *)src, sizeof(Hsm_MsgSrvType));
    }
    else
    {
		dst->Magic = src->Magic;
		dst->SrvType = src->SrvType;
		dst->Session = src->Session;
		dst->Result = src->Result;
		dst->ReqType = src->ReqType;
		dst->Instance = src->Instance;
		dst->ChanId = src->ChanId;
		dst->SrcId = src->SrcId;
		dst->DstId = src->DstId;
		dst->PollState = src->PollState;
		dst->ReplySize = src->ReplySize;
        memcpy((uint8_t *)&dst->HsmSrv.CryptoReply, (uint8_t *)&src->HsmSrv.CryptoReply,
                      sizeof(Hsm_CryptoReply));
    }	
}

/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief get ipc sync response
 *
 * @param[in] p_entry: pointer to ipc entry
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifndef CFG_QEMU_EMU
static uint32_t hsm_ipc_get_sync_response(uint16_t instance, uint16_t channel, hsm_ipc_entry_t *p_entry, Hsm_MsgSrvType *reply, uint32_t interval, uint32_t max_us)
{
	uint32_t time_us = 0U;
	uint32_t ret_val = 0U;
	Hsm_SrvResponseType response = HSM_RSP_IPC_TIMEOUT;
	
	if(max_us == 0U)
	{
		max_us = HSM_SYNC_TIME_MAX;
	}
	(void)interval;
	while(time_us < (max_us)){
		response = hsm_ipc_check_response(p_entry);
		DMSG("time_us:%d:%d;response(0x%x)\n",time_us,max_us,response);
		if(response != HSM_RSP_INIT) {
			memcpy(reply, &p_entry->MsgEntry, sizeof(Hsm_MsgSrvType));
			reply->ChanId = channel;
			reply->Instance = instance;
			break;
		}
		udelay(10U);
		time_us += 10U;
	}
	if(time_us >= (max_us)){
		reply->Result = HSM_RSP_IPC_TIMEOUT;
		ret_val = TEE_ERROR_NO_DATA;
	}

	return ret_val;
}
#else
static uint32_t hsm_ipc_get_sync_response(uint16_t instance,uint16_t channel, hsm_ipc_entry_t *p_entry, Hsm_MsgSrvType *reply, uint32_t interval, uint32_t max_us)
{
	uint32_t time_us = 0;
	uint32_t ret_val = TEE_SUCCESS;
	Hsm_SrvResponseType response = HSM_RSP_IPC_TIMEOUT;

	if(max_us == 0)
	{
		max_us = HSM_SYNC_TIME_MAX;
	}
	while(time_us < max_us) {
		response = p_entry->MsgEntry.Result;
		DMSG("sync:inst:%d;chan:%d;entry=0x%x;timeout:%d ms;%d;response(0x%x);thr%d;\n",instance,channel,p_entry,time_us,max_us,response,thread_get_id());
		if(response != HSM_RSP_INIT) {
			memcpy(reply, &p_entry->MsgEntry, sizeof(Hsm_MsgSrvType));
			reply->ChanId = channel;
			reply->Instance = instance;
			break;
		}

		mdelay(100);
		time_us += 100;
		if(time_us > 1000) //MS
		{
			p_entry->MsgEntry.Result = HSM_RSP_OK;
			p_entry->MsgEntry.HsmSrv.EfuseReq.HsmEfuseSrv.HsmEfuseInfo.Value=0x20403;
			p_entry->MsgEntry.HsmSrv.EfuseReq.Cmd |= HSM_EFUSE_CMD_REPLY_MASK;
		}
	}
	if(time_us >= max_us) {
		reply->Result = HSM_RSP_IPC_TIMEOUT;
		p_entry->MsgEntry.PollState = HSM_RSP_IPC_TIMEOUT;
		EMSG("%s:time out(%d ms)\n",__func__,time_us);
		ret_val = TEE_ERROR_NO_DATA;
	}

	return ret_val;
}
#endif
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief get ipc irq response
 *
 * @param[in] p_entry: pointer to ipc entry
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */

#ifndef CFG_QEMU_EMU
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t hsm_ipc_get_irq_responsev2(uint16_t instance __unused, uint16_t channel __unused, hsm_ipc_entry_t *p_entry, Hsm_MsgSrvType *reply, uint32_t interval, uint32_t max_us)
{
	uint32_t ret_val = TEE_SUCCESS;
	struct hsm_ipc_priv_t *priv = NULL;
	uint32_t time_us = 0;
	Hsm_SrvResponseType response = HSM_RSP_IPC_TIMEOUT;
	uint32_t exceptions = 0;
	uint32_t mytime = 0;
	TEE_Time base_time = { };
	TEE_Time current_time = { };

	ret_val = tee_time_get_sys_time(&base_time);
	if (ret_val != (uint32_t)TEE_SUCCESS)
	{
		EMSG("thread(%d)(%d,%d)get systime fail\n",thread_get_id(),instance,channel);
		return ret_val;
	}

	if(p_entry == NULL || p_entry->PrivData == (uint64_t)0 || (reply == NULL))
	{
		EMSG("%s:fail\n",__func__);
		return TEE_ERROR_ITEM_NOT_FOUND;
	}
	if(interval == 0U)
	{
		interval = IPC_TIME_INTERNAL_MS;
	}
	if(max_us == 0U)
	{
		max_us = IPC_WAIT_RSP_US_MAX;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	priv = (struct hsm_ipc_priv_t *)p_entry->PrivData;
	if(priv->reply_msg == NULL)
	{
		EMSG("%s:fail\n",__func__);
		return TEE_ERROR_ITEM_NOT_FOUND;
	}

	while(time_us < max_us) {
		ret_val = tee_time_get_sys_time(&current_time);
		if (ret_val != (uint32_t)TEE_SUCCESS)
		{
			EMSG("thread(%d)(%d,%d)get systime fail\n",thread_get_id(),instance,channel);
			return ret_val;
		}
		mytime = (current_time.seconds - base_time.seconds) * 1000U +
			current_time.millis - base_time.millis;
		time_us = mytime*1000U;
		exceptions = cpu_spin_lock_xsave(&priv->priv_lock);
		response = priv->reply_msg->Result;
		if(response != HSM_RSP_INIT) {
			p_entry->MsgEntry.PollState = HSM_RSP_POLL_RECEIVED;
			cpu_spin_unlock_xrestore(&priv->priv_lock, exceptions);
			break;
		}
		
		if(time_us >= max_us) {
			priv->reply_msg->Result = HSM_RSP_IPC_TIMEOUT;
			if (priv->state == HSM_IPC_PRIV_INUSED)
				priv->state = HSM_IPC_PRIV_TIMEOUT;
			p_entry->MsgEntry.PollState = HSM_RSP_IPC_TIMEOUT;
			EMSG("thread(%d):inst:%d;chan:%d;priv=%p:%p;timeout:%d\n",thread_get_id(),instance,channel,p_entry,priv,time_us);
			cpu_spin_unlock_xrestore(&priv->priv_lock, exceptions);
			ret_val = TEE_ERROR_NO_DATA;
			break;
		}
		cpu_spin_unlock_xrestore(&priv->priv_lock, exceptions);

		if(mytime <= 1U)
		{
			udelay(1);
		}
		else
		{
			tee_time_wait(interval);
		}
	}

	return ret_val;
}
#else
static uint32_t hsm_ipc_get_irq_responsev2(uint16_t instance __unused, uint16_t channel __unused, hsm_ipc_entry_t *p_entry, Hsm_MsgSrvType *reply, uint32_t interval, uint32_t max_us)
{
	uint32_t ret_val = TEE_SUCCESS;
	struct wait_queue_elem wqe;
	struct hsm_ipc_priv_t *priv = NULL;
	struct hsm_ipc_priv_t *reply_priv = NULL;
	uint32_t time_us = 0;
	Hsm_SrvResponseType response = HSM_RSP_IPC_TIMEOUT;
	
	if(p_entry == NULL || p_entry->PrivData == NULL)
	{
		EMSG("%s:fail\n",__func__);
		return TEE_ERROR_ITEM_NOT_FOUND;
	}

	if(interval == 0)
	{
		interval = IPC_TIME_INTERNAL_MS;
	}
	if(max_us == 0)
	{
		max_us = IPC_TIME_MAX_MS;
	}

	priv = (struct hsm_ipc_priv_t *)p_entry->PrivData;
	if(priv->reply_msg == NULL)
	{
		EMSG("%s:fail\n",__func__);
		return TEE_ERROR_ITEM_NOT_FOUND;
	}
	
	while(time_us < max_us) {
		response = priv->reply_msg->Result;
		DMSG("irq:inst:%d;chan:%d;priv=0x%x:0x%x;timeout:%d ms;%d;response(0x%x);thr%d;\n",instance,channel,p_entry,priv,time_us,max_us,response,thread_get_id());
		if(response != HSM_RSP_INIT) {
			//memcpy(reply, &priv->ipc_entry.MsgEntry, sizeof(Hsm_MsgSrvType));
			//reply->ChanId = channel;
			//reply->Instance = instance;
			p_entry->MsgEntry.PollState = HSM_RSP_POLL_RECEIVED;		
			break;
		}

		tee_time_wait(interval);
		//mdelay(interval);
		time_us += interval;
		if(time_us > 1000) //MS
		{
			priv->reply_msg->Result = HSM_RSP_OK;
			priv->reply_msg->HsmSrv.AutosenseReq.autosense_srv.hsm_autosense_info.value=0x10301;
			priv->reply_msg->HsmSrv.AutosenseReq.cmd |= HSM_AUTOSENSE_CMD_REPLY_MASK;
		}
	}
	if(time_us >= max_us) {
		reply->Result = HSM_RSP_IPC_TIMEOUT;
		p_entry->MsgEntry.PollState = HSM_RSP_IPC_TIMEOUT;
		EMSG("%s:time out(%d ms)\n",__func__,time_us);
		ret_val = TEE_ERROR_NO_DATA;
	}
	
	return ret_val;
}
#endif
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief get ipc irq response
 *
 * @param[in] p_entry: pointer to ipc entry
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifndef CFG_QEMU_EMU
static uint32_t hsm_ipc_get_poll_response(uint16_t instance,uint16_t channel, hsm_ipc_entry_t *p_entry, Hsm_MsgSrvType *reply, uint32_t interval, uint32_t max_us)
{
	uint32_t time_us = 0;
	uint32_t ret_val = TEE_SUCCESS;
	Hsm_SrvResponseType response = HSM_RSP_IPC_TIMEOUT;

	if(interval == 0U)
	{
		interval = IPC_TIME_INTERNAL_MS;
	}
	if(max_us == 0U)
	{
		max_us = IPC_TIME_MAX_MS;
	}
	while(time_us < max_us) {
		response = hsm_ipc_check_response(p_entry);
		//DMSG("poll:instance:%d;channel:%d;timeout:%d ms;%d;response(0x%x);p_entry(0x%x)\n",instance,channel,time_us,max_us,response,p_entry);
		if(response != HSM_RSP_INIT) {
			memcpy(reply, &p_entry->MsgEntry, sizeof(Hsm_MsgSrvType));
			reply->ChanId = channel;
			reply->Instance = instance;
			p_entry->MsgEntry.PollState = HSM_RSP_POLL_RECEIVED;
			break;
		}

		mdelay(interval);
		time_us += interval;
	}
	if(time_us >= max_us) {
		reply->Result = HSM_RSP_IPC_TIMEOUT;
		p_entry->MsgEntry.PollState = HSM_RSP_IPC_TIMEOUT;
		ret_val = TEE_ERROR_NO_DATA;
	}

	return ret_val;
}
#else
static uint32_t hsm_ipc_get_poll_response(uint16_t instance,uint16_t channel, hsm_ipc_entry_t *p_entry, Hsm_MsgSrvType *reply, uint32_t interval, uint32_t max_us)
{
	uint32_t time_us = 0;
	uint32_t ret_val = TEE_SUCCESS;
	Hsm_SrvResponseType response = HSM_RSP_IPC_TIMEOUT;

	if(interval == 0)
	{
		interval = IPC_TIME_INTERNAL_MS;
	}
	if(max_us == 0)
	{
		max_us = IPC_TIME_MAX_MS;
	}
	while(time_us < max_us) {
		response = hsm_ipc_check_response(p_entry);
		//DMSG("poll:instance:%d;channel:%d;timeout:%d ms;%d;response(0x%x);p_entry(0x%x)\n",instance,channel,time_us,max_us,response,p_entry);
		if(response != HSM_RSP_INIT) {
			memcpy(reply, &p_entry->MsgEntry, sizeof(Hsm_MsgSrvType));
			reply->ChanId = channel;
			reply->Instance = instance;
			p_entry->MsgEntry.PollState = HSM_RSP_POLL_RECEIVED;
			break;
		}
#if 0 //wait in linux
		tee_time_wait(interval);
#else //wait in optee
		mdelay(interval);
#endif
		time_us += interval;
		if(time_us > 1000) //MS
		{
			p_entry->MsgEntry.Result = HSM_RSP_OK;
			p_entry->MsgEntry.HsmSrv.AutosenseReq.autosense_srv.hsm_autosense_info.value=0x10301;
			p_entry->MsgEntry.HsmSrv.AutosenseReq.cmd |= HSM_AUTOSENSE_CMD_REPLY_MASK;
		}
	}
	if(time_us >= max_us) {
		reply->Result = HSM_RSP_IPC_TIMEOUT;
		p_entry->MsgEntry.PollState = HSM_RSP_IPC_TIMEOUT;
		ret_val = TEE_ERROR_NO_DATA;
	}

	return ret_val;
}
#endif
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief receive msg from hsm
 *
 * @param[in] p_entry: pointer to ipc entry
 * @param[in] time_out: time out of response 
 * @param[in] time_max: max time of response
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t hsm_ipc_recv_msg(uint16_t instance,uint16_t channel, hsm_ipc_entry_t *req, Hsm_MsgSrvType *reply, uint32_t interval, uint32_t max_us)
{
	uint32_t ret_val = 0;
	Hsm_ReqType req_type;

	if ((req == NULL) || (reply == NULL)) 
	{
		EMSG("%s:invalid input params\n",__func__);
		return TEE_ERROR_GENERIC;
	}
	if(channel >= IPC_MAX_CHANNEL_NUM) {
		EMSG("%s: fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}

    req_type = req->MsgEntry.ReqType;

	if(HSM_IPC_REQTYPE_SYNC == req_type) {
		ret_val = hsm_ipc_get_sync_response(instance, channel, req ,reply,interval, max_us);
	}

	if(HSM_IPC_REQTYPE_ASYNC_IRQ == req_type) {
		#ifdef IPC_ASYNC_IRQ_SUPPORT
		ret_val = hsm_ipc_get_irq_response(instance, channel, req, reply, interval, max_us);
		#else
		ret_val = hsm_ipc_get_irq_responsev2(instance, channel, req, reply, interval, max_us);
		#endif
	}

	if(HSM_IPC_REQTYPE_ASYNC_POLL == req_type) {
		ret_val = hsm_ipc_get_poll_response(instance, channel, req ,reply,interval, max_us);
	}

	return ret_val;
}
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief send request to hsm
 *
 * @param[in] chan_id: ipc channel for sending req msg to hsm
 * @param[in] pdata: pointer to req msg 
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t hsm_ipc_send_request(uint16_t instance, uint16_t channel, uint8_t *pdata)
{
	uint32_t  ret = 0;
	uint32_t  size = 0;
    uint32_t  timeout = IPC_SEND_TIMEOUT;

	if(instance >= IPC_MAX_INSTANCE_NUM) {
		EMSG("%s: fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}	
	if(channel >= IPC_MAX_CHANNEL_NUM) {
		EMSG("%s: fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}

	size = (uint32_t)IPC_MAX_BUF_SIZE;
#ifdef DDR_CACHE_COHERENCY
	cache_operation(TEE_CACHECLEAN, pdata, size);
#endif /* DDR_CACHE_COHERENCY */
#ifndef CFG_QEMU_EMU
	ret = Ipc_SendMsg(instance, channel, size, pdata, timeout);
	if(ret) {
		EMSG("%s: fail(%d)\n",__func__,ret);
		ret = TEE_ERROR_GENERIC;
	}
#endif
	return ret;
}
static uint32_t hsm_ipc_check_req(Hsm_MsgSrvType *req, Hsm_MsgSrvType *reply, uint32_t addr_type __maybe_unused)
{
	uint32_t  core_id = 0;
	Hsm_ReqType  req_type;

	if ((req== NULL) || (reply == NULL)) {
		EMSG("invalid params fail\n");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	req_type = req->ReqType;
	if ((req->Magic != HSM_MSG_DATA_MAGIC) ||
		 (req_type != HSM_IPC_REQTYPE_ASYNC_IRQ && 
		 req_type != HSM_IPC_REQTYPE_SYNC && 
		 req_type != HSM_IPC_REQTYPE_ASYNC_POLL)) {
		EMSG("invalid params fail\n");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	core_id = hsm_ipc_get_core_id(req->SrcId.MsgOwner);
	if(core_id == HSM_CORE_TYPE_COUNT)
	{
		EMSG("invalid core type\n");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (g_ctx.locked[core_id] != 0U) {
		IMSG("locked(%d)\n",core_id);
		return TEE_ERROR_GENERIC;
	}
	return TEE_SUCCESS;
}

static uint32_t hsm_ipc_check_req_no_lock(Hsm_MsgSrvType *req, Hsm_MsgSrvType *reply, uint32_t addr_type __maybe_unused)
{
       Hsm_ReqType  req_type;

       if ((req== NULL) || (reply == NULL)) {
               EMSG("invalid params fail\n");
               return TEE_ERROR_BAD_PARAMETERS;
       }

       req_type = req->ReqType;
       if ((req->Magic != HSM_MSG_DATA_MAGIC) ||
                (req_type != HSM_IPC_REQTYPE_ASYNC_IRQ &&
                req_type != HSM_IPC_REQTYPE_SYNC &&
                req_type != HSM_IPC_REQTYPE_ASYNC_POLL)) {
               EMSG("invalid params fail\n");
               return TEE_ERROR_BAD_PARAMETERS;
       }

       return TEE_SUCCESS;
}

static uint32_t hsm_ipc_get_shadow_size(enum hsmSrvType ReqType)
{
	size_t length = 0;

	switch (ReqType)
	{
        case HSM_SRV_INIT:
            length = sizeof(Hsm_InitReqType);
            break;
        case HSM_SRV_KEYM:
            length = sizeof(Hsm_KmReqType);
            break;
        case HSM_SRV_CRYPTO:
            length = sizeof(Hsm_CryproSrv);
            break;
        case HSM_SRV_TRNG:
            length = sizeof(Hsm_TrngSrv);
            break;
        case HSM_SRV_EFUSE:
            length = sizeof(HsmEfuseSrvType);
            break;
        case HSM_SRV_LIFECYCLE:
            length = sizeof(HsmLifecycleSrv_t);
            break;
        case HSM_SRV_AUTOSENSE:
            length = sizeof(HsmAutosenseSrv_t);
            break;
        case HSM_SRV_FWUPDATE:
            length = sizeof(HsmFwUpdateSrv_t);
            break;
        case HSM_SRV_HSMPT:
            length = sizeof(HsmProvSrvType);
            break;
        case HSM_SRV_HOSTPT:
            length = sizeof(HostProvSrvType);
            break;
        case HSM_SRV_OTFCRC:
            length = sizeof(HsmOtfCrcSrv_t);
            break;
        case HSM_SRV_FREEZE_REQ:
            length = sizeof(Hsm_FreezeReqType);
            break;
        default:
            return 0;
    }

	length += 56U;
    return (uint32_t)length;
}

static uint32_t hsm_ipc_set_shadow(hsm_ipc_entry_t *p_entry, uint32_t size, uint32_t msgsize)
{
#ifdef IPC_SHADOW_BUF_TAG
	uint32_t length = 0;
	if(size < (msgsize<<1))
	{
	    EMSG("hsm_ipc_set_shadow_buf size fail\n");
	    return TEE_ERROR_GENERIC;
	}
	
	length = hsm_ipc_get_shadow_size(p_entry->MsgEntry.SrvType);
	p_entry->MsgEntry.DstId.Prio = length;

	memcpy((uint8_t *)p_entry+(size>>1), (uint8_t *)p_entry, p_entry->MsgEntry.DstId.Prio);
#else
	(void)p_entry;
	(void)size;
	(void)msgsize;
	(void)hsm_ipc_get_shadow_size;
#endif
	return TEE_SUCCESS;
}
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief handle request to hsm
 *
 * @param[in] req: pointer of request msg to hsm;
 * @param[in] reply: pointer of reply msg from hsm;reply can be equal to req;
 * @return NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
uint32_t hsm_ipc_service_request(Hsm_MsgSrvType *req, Hsm_MsgSrvType *reply, uint32_t addr_type)
{
	uint32_t  ret_val = TEE_SUCCESS;
	uint16_t  chan_id = 0;
	uint16_t  instance_id = 0;
	Hsm_ReqType  req_type;
	hsm_ipc_entry_t  *p_entry = NULL;
	struct hsm_ipc_priv_t  *priv = NULL;

	ret_val = hsm_ipc_check_req(req, reply, addr_type);
	if (ret_val != (uint32_t)TEE_SUCCESS) {
		IMSG("%s:hsm_ipc_get_req_channel fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}

	req_type = req->ReqType;
	ret_val = hsm_ipc_get_req_channel(&instance_id, &chan_id, req_type);
	if (ret_val != (uint32_t)TEE_SUCCESS) {
		EMSG("%s:hsm_ipc_get_req_channel fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}

#ifndef CFG_QEMU_EMU
	ret_val = hsm_ipc_check_remoteready(instance_id);
	if (ret_val)
	{
		 DMSG(" fail(%d)\n",ret_val);
		 return ret_val;
	}
#endif

	req->ChanId = chan_id;
	req->Instance = instance_id;
#ifdef IPC_SHADOW_BUF_TAG
	req->DstId.MsgId = 0;
#endif
	if(IPC_SERVICE_NEED_COPY == addr_type)
	{
		ret_val = hsm_ipc_entry_alloc(instance_id, chan_id, req_type, reply, &p_entry);
		if (ret_val != (uint32_t)0 || p_entry == NULL) {
			EMSG("hsm_ipc_entry_alloc fail\n");
			hsm_ipc_release_req_channel(instance_id, chan_id);
			return TEE_ERROR_OUT_OF_MEMORY;
		}

		memcpy(&p_entry->MsgEntry, req, sizeof(Hsm_MsgSrvType));
	}
	else if(IPC_SERVICE_ZERO_COPY == addr_type)
	{
		ret_val = hsm_ipc_check_req_channel(instance_id, chan_id, req_type);
		if (ret_val != (uint32_t)TEE_SUCCESS) {
			EMSG("Invalid channel fail\n");
			return TEE_ERROR_GENERIC;
		}
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		p_entry = container_of(req ,hsm_ipc_entry_t, MsgEntry);
	}
	else
	{
		EMSG("invalid param fail\n");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	priv = (struct hsm_ipc_priv_t  *)p_entry->PrivData;	
	p_entry->MsgEntry.Result  = HSM_RSP_INIT;
	ret_val = hsm_ipc_set_shadow(p_entry, (uint32_t)IPC_MAX_BUF_SIZE, (uint32_t)sizeof(Hsm_MsgEntryType));
	if (ret_val) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret;
	}
	dsb();
	mutex_lock(&g_ctx.ipc_channel[instance_id][chan_id].channel_mutex);

	ret_val = hsm_ipc_send_request(instance_id, chan_id, (uint8_t *)p_entry);
	if (ret_val) {
		EMSG("hsm_ipc_send_request fail(%d)\n",ret_val);
		mutex_unlock(&g_ctx.ipc_channel[instance_id][chan_id].channel_mutex);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret;
	}

	if(HSM_IPC_REQTYPE_ASYNC_IRQ == req_type)
	{
		mutex_unlock(&g_ctx.ipc_channel[instance_id][chan_id].channel_mutex);
	}

	ret_val = hsm_ipc_recv_msg(instance_id, chan_id, p_entry, reply, 0, 0);
	if (ret_val) {
		DMSG("hsm_ipc_recv_msg fail thread(%d)(%d:%d) req_type=%d;%d\n",thread_get_id(),instance_id,chan_id,req_type,req->SrvType);
		if(HSM_IPC_REQTYPE_ASYNC_IRQ != req_type)
		{
			mutex_unlock(&g_ctx.ipc_channel[instance_id][chan_id].channel_mutex);
		}
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret;
	}

	if(HSM_IPC_REQTYPE_ASYNC_IRQ != req_type)
	{
		mutex_unlock(&g_ctx.ipc_channel[instance_id][chan_id].channel_mutex);
	}

ret:
	if(IPC_SERVICE_NEED_COPY == addr_type)
	{
		ret_val = hsm_ipc_entry_free(instance_id, chan_id, req_type, priv);
		if (ret_val) {
			EMSG("hsm_ipc_entry_free thread(%d)fail\n",thread_get_id());
		}
	}

	return ret_val;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t hsm_ipc_priv_get_loop_nolock(uint16_t instance, uint16_t channel, struct hsm_ipc_priv_t **priv)
{
	uint32_t ret_val = 0;
	static uint32_t loop_cnt = 0;
	struct wait_queue_elem wqe;

	if(channel >= IPC_MAX_CHANNEL_NUM || 
	   instance >= IPC_MAX_INSTANCE_NUM || (priv == NULL))
	{
		EMSG("%s: fail\n",__func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	
	while(loop_cnt < IPC_MAX_TASK_NUM)
	{
		ret_val = hsm_ipc_priv_get(instance, channel, priv);
		if(ret_val == (uint32_t)TEE_SUCCESS){
			break;
		} else {
			DMSG("thread():hsm_ipc_priv_get(%d,%d)loop:%d,wait need_wakeup(%d)\n",
				instance,channel,loop_cnt,
				g_ctx.ipc_channel[instance][channel].need_wakeup);

			g_ctx.ipc_channel[instance][channel].need_wakeup++;
			loop_cnt++;

			wq_wait_init(&g_ctx.ipc_channel[instance][channel].wq, &wqe, false /* wait_read */);
			wq_wait_final(&g_ctx.ipc_channel[instance][channel].wq, &wqe, priv, NULL, -1);

			loop_cnt--;
			g_ctx.ipc_channel[instance][channel].need_wakeup--;

			DMSG("thread() is awakened(%d,%d)loop:%d;need_wakeup%d success\n",
				instance,channel,loop_cnt,
				g_ctx.ipc_channel[instance][channel].need_wakeup);			
			continue;
		}
	}

	return ret_val;	
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t hsm_ipc_get_free_buf_loop_nolock(Hsm_ReqType req_type, uint32_t instance, uint32_t channel, uint32_t size, hsm_ipc_entry_t **entry)
{
	uint32_t ret_val = 0;
	static uint32_t loop_cnt = 0;
	struct wait_queue_elem wqe;

	if(channel >= IPC_MAX_CHANNEL_NUM || 
	   instance >= IPC_MAX_INSTANCE_NUM || (entry == NULL))
	{
		EMSG("%s: fail\n",__func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	while(loop_cnt < IPC_MAX_TASK_NUM)
	{
#ifndef CFG_QEMU_EMU
		ret_val = Ipc_GetFreeBuffs(instance, channel, size, (uint8 **)entry);
#else
		ret_val = Ipc_QemuGetFreeBuffs(instance, channel, size, entry);
#endif
		if(ret_val == (uint32_t)TEE_SUCCESS){
			break;
		} else {
			//when request from uboot
			if(req_type != HSM_IPC_REQTYPE_ASYNC_POLL)
			{
				DMSG("thread():Ipc_GetFreeBuffs(%d,%d) loop:%d,wait need_wakeup(%d)\n",
					instance,channel,loop_cnt,
					g_ctx.ipc_channel[instance][channel].need_wakeup);
				g_ctx.ipc_channel[instance][channel].need_wakeup++;
				loop_cnt++;

				wq_wait_init(&g_ctx.ipc_channel[instance][channel].wq, &wqe, false /* wait_read */);
				wq_wait_final(&g_ctx.ipc_channel[instance][channel].wq, &wqe, entry, NULL, -1);

				loop_cnt--;
				g_ctx.ipc_channel[instance][channel].need_wakeup--;
				DMSG("thread() is awakened(%d,%d)loop:%d;need_wakeup%d\n",
					instance,channel,loop_cnt,
					g_ctx.ipc_channel[instance][channel].need_wakeup);

				continue;
			}
			else
			{
				EMSG("thread(%d) Ipc_GetFreeBuffs(%d,%d)req_type=%d fail\n",
						thread_get_id(),instance,channel,req_type);	
				break;
			}
		}
	}

	return ret_val;
}
static uint32_t hsm_ipc_entry_alloc_nolock(uint16_t instance_id, uint16_t chan_id, Hsm_ReqType req_type, Hsm_MsgSrvType *reply, hsm_ipc_entry_t **pentry)
{
	uint32_t  ret_val = 0U;
	uint32_t  size = 0;
	hsm_ipc_entry_t *entry = NULL;
	struct hsm_ipc_priv_t  *priv = NULL;

	if (pentry == NULL || reply == NULL) {
		EMSG("%s: fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}
	if(chan_id >= IPC_MAX_CHANNEL_NUM || instance_id >= IPC_MAX_INSTANCE_NUM) {
		EMSG("%s: instance=%d;chan=%d error\n",__func__,instance_id,chan_id);
		return TEE_ERROR_GENERIC;
	}

	//DMSG("instance_id=%d;chan=%d\n",instance_id,chan_id);	
	if (req_type == HSM_IPC_REQTYPE_ASYNC_IRQ && priv == NULL) {
		ret_val = hsm_ipc_priv_get_loop_nolock(instance_id, chan_id, &priv);
		if(ret_val != (uint32_t)TEE_SUCCESS) {
			DMSG("thread():hsm_ipc_priv_get_loop_nolock(%d,%d) fail(0x%x),wait wakeup\n",instance_id,chan_id,ret_val);
			return TEE_ERROR_OUT_OF_MEMORY;
		}
	}

	size = (uint32_t)IPC_MAX_BUF_SIZE;
	ret_val = hsm_ipc_get_free_buf_loop_nolock(req_type, instance_id, chan_id, size, &entry);
	if(ret_val == (uint32_t)TEE_SUCCESS) {
		//memset(entry,0,sizeof(hsm_ipc_entry_t));
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		entry->PrivData = (uint64_t)priv;
		reply->Result = HSM_RSP_INIT;
		if(priv != NULL)
		{
			priv->reply_msg = reply;
		}
		entry->MsgEntry.ChanId = chan_id;
		entry->MsgEntry.Instance = instance_id;
		*pentry = entry;
		DMSG("thread()inst:%d;chan:%d;entry=%p;\n",instance_id,chan_id,entry);
	} else {
		EMSG("thread():(%d,%d) entry=%p fail(0x%x)\n",instance_id,chan_id,entry,ret_val);
		if(priv != NULL)
		{
			hsm_ipc_priv_put(instance_id, chan_id, priv);
		}
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	return ret_val;
}

static uint32_t hsm_ipc_entry_free_nolock(uint16_t instance, uint16_t channel, Hsm_ReqType  req_type, struct hsm_ipc_priv_t  *priv)
{	
	if (instance >= IPC_MAX_INSTANCE_NUM || channel >= IPC_MAX_CHANNEL_NUM) {
		EMSG("%s: fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}

	if (req_type == HSM_IPC_REQTYPE_ASYNC_IRQ) {
		if (priv != NULL)
		{
			hsm_ipc_priv_put(instance, channel, priv);
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			if (priv->priv_data != (uint64_t)priv)
			{
				EMSG("priv(%lu!=%p) fail\n", priv->priv_data, priv);
			} 
		}
	}
	if(g_ctx.ipc_channel[instance][channel].need_wakeup)
	{
		wq_wake_next(&g_ctx.ipc_channel[instance][channel].wq, priv, NULL, -1);
		// DMSG("thread%d:wakeup(g_ctx.ipc_channel[%d][%d]) success\n",thread_get_id(),instance,channel);
	}
#ifdef CFG_QEMU_EMU
	Ipc_QemuReleaseBuffs(instance, channel, pentry);
#endif
	
	hsm_ipc_release_req_channel(instance, channel);
	
	return TEE_SUCCESS;
}

uint32_t hsm_ipc_service_request_nolock(Hsm_MsgSrvType *req, Hsm_MsgSrvType *reply, uint32_t addr_type)
{
	uint32_t  ret_val = TEE_SUCCESS;
	uint16_t  chan_id = 0;
	uint16_t  instance_id = 0;
	Hsm_ReqType  req_type;
	hsm_ipc_entry_t  *p_entry = NULL;
	struct hsm_ipc_priv_t  *priv = NULL;

	ret_val = hsm_ipc_check_req_no_lock(req, reply, addr_type);
	if (ret_val != (uint32_t)TEE_SUCCESS) {
		EMSG("%s:hsm_ipc_get_req_channel fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}

	req_type = req->ReqType;
	ret_val = hsm_ipc_get_req_channel(&instance_id, &chan_id, req_type);
	if (ret_val != (uint32_t)TEE_SUCCESS) {
		EMSG("%s:hsm_ipc_get_req_channel fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}

#ifndef CFG_QEMU_EMU
	ret_val = hsm_ipc_check_remoteready(instance_id);
	if (ret_val)
	{
		 DMSG(" fail(%d)\n",ret_val);
		 return ret_val;
	}
#endif
	req->ChanId = chan_id;
	req->Instance = instance_id;
#ifdef IPC_SHADOW_BUF_TAG
	req->DstId.MsgId = 0;
#endif
	if(IPC_SERVICE_NEED_COPY == addr_type)
	{
		ret_val = hsm_ipc_entry_alloc_nolock(instance_id, chan_id, req_type, reply, &p_entry);
		if (ret_val != (uint32_t)0 || p_entry == NULL) {
			EMSG("hsm_ipc_entry_alloc_nolock fail\n");
			hsm_ipc_release_req_channel(instance_id, chan_id);
			return TEE_ERROR_OUT_OF_MEMORY;
		}

		memcpy(&p_entry->MsgEntry, req, sizeof(Hsm_MsgSrvType));
	}
	else if(IPC_SERVICE_ZERO_COPY == addr_type)
	{
		ret_val = hsm_ipc_check_req_channel(instance_id, chan_id, req_type);
		if (ret_val != (uint32_t)TEE_SUCCESS) {
			EMSG("Invalid channel fail\n");
			return TEE_ERROR_GENERIC;
		}
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		p_entry = container_of(req ,hsm_ipc_entry_t, MsgEntry);
	}
	else
	{
		EMSG("invalid param fail\n");
		return TEE_ERROR_BAD_PARAMETERS;
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	priv = (struct hsm_ipc_priv_t  *)p_entry->PrivData;	
	p_entry->MsgEntry.Result  = HSM_RSP_INIT;
	ret_val = hsm_ipc_set_shadow(p_entry, (uint32_t)IPC_MAX_BUF_SIZE, (uint32_t)sizeof(Hsm_MsgEntryType));
	if (ret_val) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret;
	}

	ret_val = hsm_ipc_send_request(instance_id, chan_id, (uint8_t *)p_entry);
	if (ret_val) {
		EMSG("hsm_ipc_send_request fail(%d)\n",ret_val);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret;
	}

	ret_val = hsm_ipc_recv_msg(instance_id, chan_id, p_entry, reply, 0, 0);
	if (ret_val) {
		EMSG("hsm_ipc_recv_msg fail\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret;
	}

ret:
	if(IPC_SERVICE_NEED_COPY == addr_type)
	{
		ret_val |= hsm_ipc_entry_free_nolock(instance_id, chan_id, req_type, priv);
		if (ret_val) {
			EMSG("hsm_ipc_entry_free_nolock fail\n");
		}
	}

	return ret_val;
}

static uint32_t hsm_ipc_connect_instance(void)
{
	uint32_t  ret_val = TEE_ERROR_GENERIC;
	uint32_t  IpcInstance = IpcConf_IpcInstance_IpcInstance_0;

    for(IpcInstance = 0; IpcInstance < IPC_MAX_INSTANCE_NUM; IpcInstance++)
    {
        ret_val = Ipc_OpenInstance(IpcInstance);
        if(ret_val == E_OK)
        {
			DMSG("Instance %d open success\n",IpcInstance);
			ret_val = Ipc_CheckRemoteCoreReady(IpcInstance);
			if(ret_val == E_OK)
			{
				DMSG("Instance %d Remote Core ready\r\n",IpcInstance);
			}
			ret_val = TEE_SUCCESS;
        }
        else
        {
            DMSG(("Instance %d open Failed 0x%x\r\n",IpcInstance,ret_val));
			break;
        }
    }
	return ret_val;
}
// coverity[misra_c_2012_rule_8_7_violation]], ## violation reason SYSSW_V_8.7_02
uint32_t hsm_ipc_check_remoteready(uint32_t IpcInstance)
{
	uint32_t  ret_val = TEE_ERROR_GENERIC;
	uint32_t  connect_time = 0;

    DMSG("(inst:%d)\n",IpcInstance);
	if (IpcInstance >= IPC_MAX_INSTANCE_NUM)
	{
		 EMSG(" fail\n");
		 return ret_val;
	}

	while(connect_time < 100U)
	{
		ret_val = Ipc_CheckRemoteCoreReady(IpcInstance);
		if(ret_val == E_OK)
		{
			DMSG("Instance %d Remote Core ready\r\n",IpcInstance);
			ret_val = TEE_SUCCESS;
			break;
		}
		else
		{
			EMSG("Instance %d Remote Core not ready\r\n",IpcInstance);
		}
		connect_time ++;
		mdelay(10);
	}

	return ret_val;
}

/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief resume ipc service of the core of msg_owner 
 *
 * @param[in] msg_owner: core id
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_7_violation]], ## violation reason SYSSW_V_8.7_02
uint32_t hsm_ipc_pm_setlock(uint16_t part_type, uint32_t state)
{
	uint32_t part_id = 0;
	
	part_id = hsm_ipc_get_core_id(part_type);
	if(part_id == HSM_CORE_TYPE_COUNT)
	{
		EMSG("%s:invalid core type\n",__func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	
	g_ctx.locked[part_id] = state;

	return TEE_SUCCESS;
}

static void hsm_ipc_irq_install(struct itr_handler *handle)
{
	itr_add(handle);
	itr_enable(handle->it);
}
static enum itr_return hsm_ipc_instance0Irq_handler(struct itr_handler *h __maybe_unused)
{
    //DMSG(("Instance0\r\n"));
    Ipc_Irq(HSM_IPC0, IpcConf_IpcInstance_0_SourceIrq_0);
	return ITRR_HANDLED;
}
static enum itr_return hsm_ipc_instance1Irq_handler(struct itr_handler *h __maybe_unused)
{
    //DMSG(("Instance1\r\n"));
    Ipc_Irq(HSM_IPC0, IpcConf_IpcInstance_1_SourceIrq_1);
	return ITRR_HANDLED;
}

static uint32_t hsm_ipc_virt_map(paddr_t phy_addr, size_t len)
{
	uint32_t virt_addr_bit32;
	void *virt_map_addr = NULL;

	virt_map_addr = core_mmu_add_mapping(MEM_AREA_IO_SEC, phy_addr, len);
	if (virt_map_addr == NULL) {
		EMSG("core_mmu_add_mapping failed");
		return 0;
	}

	virt_addr_bit32 = hsm_mem_bit32_trans(virt_map_addr);
	if (virt_addr_bit32 == (uint32_t)0) {
		EMSG("hsm_mem_bit32_trans failed");
		return 0;
	}
	DMSG("LCtlAddr:map 0x%x to 0x%x;size=0x%x", phy_addr, virt_addr_bit32, len);
	return virt_addr_bit32;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t hsm_ipc_buf_map(void)
{
	uint32_t instance = 0;
	paddr_t phy_addr;
	size_t len;
	Ipc_InstanceConfigType *Ipc_Config;

	Ipc_Config = &Ipc_ShmCfgInstance0;
	for(instance = 0; instance < IPC_MAX_INSTANCE_NUM; instance++)
	{
		if(instance == IpcConf_IpcInstance_IpcInstance_1)
		{
			Ipc_Config = &Ipc_ShmCfgInstance1;
		}

		phy_addr = Ipc_Config->LocalCtlAddr;
		len = Ipc_Config->CtlShmSize;
		Ipc_Config->LocalCtlAddr = hsm_ipc_virt_map(phy_addr, len);
		if (Ipc_Config->LocalCtlAddr == 0U) {
			EMSG("core_mmu_add_mapping failed");
			return TEE_ERROR_NOT_IMPLEMENTED;
		}

		phy_addr = Ipc_Config->RemoteCtlAddr;
		len = Ipc_Config->CtlShmSize;
		Ipc_Config->RemoteCtlAddr = hsm_ipc_virt_map(phy_addr, len);
		if (Ipc_Config->RemoteCtlAddr == 0U) {
			EMSG("core_mmu_add_mapping failed");
			return TEE_ERROR_NOT_IMPLEMENTED;
		}

		phy_addr = Ipc_Config->LocalDataAddr;
		len = Ipc_Config->DataShmSize;
		Ipc_Config->LocalDataAddr = hsm_ipc_virt_map(phy_addr, len);
		if (Ipc_Config->LocalDataAddr == 0U) {
			EMSG("core_mmu_add_mapping failed");
			return TEE_ERROR_NOT_IMPLEMENTED;
		}

		phy_addr = Ipc_Config->RemoteDataAddr;
		len = Ipc_Config->DataShmSize;
		Ipc_Config->RemoteDataAddr = hsm_ipc_virt_map(phy_addr, len);
		if (Ipc_Config->RemoteDataAddr == 0U) {
			EMSG("core_mmu_add_mapping failed");
			return TEE_ERROR_NOT_IMPLEMENTED;
		}
	}

	return TEE_SUCCESS;
}

static uint32_t hsm_ipc_regaddr_map(void)
{
	paddr_t phy_addr;
	void *virt_addr;
	size_t len = IPC0_SIZE;
	uint32_t ipc_id = 0;
	uint32_t virt_addr_bit32;

	for(ipc_id = 0; ipc_id < IPC_MAX_IPC_HW_NUM; ipc_id++)
	{
		phy_addr = RegBaseAddressArray[ipc_id];
		DMSG("ipc_id=%d;start=0x%x;size=0x%x",ipc_id,phy_addr,len);
		if(phy_addr == (paddr_t)0){
			continue;
		}
		virt_addr = phys_to_virt_io(phy_addr, len);
		if (virt_addr == NULL) {
			EMSG("phys_to_virt_io failed");
			return TEE_ERROR_NOT_IMPLEMENTED;
		}

		virt_addr_bit32 = hsm_mem_bit32_trans(virt_addr);
		if (virt_addr_bit32 == (uint32_t)0) {
			EMSG("hsm_mem_bit32_trans failed");
			return 0;
		}
		RegBaseAddressArray[ipc_id] = virt_addr_bit32;

		DMSG("ipc_id=%d;RegBaseVirt=0x%x;",ipc_id,RegBaseAddressArray[ipc_id]);
	}

	return TEE_SUCCESS;
}

static uint32_t hsm_ipc_driver_init(void)
{
	uint32_t ret_val;

	static struct itr_handler ipc_instance0_itr = {
		.it = (IpcConf_IpcInstance_0_SourceIrq_0+HSM_IPC_0_IRQ_OFFSET),
		.flags = ITRF_TRIGGER_LEVEL,
		.handler = hsm_ipc_instance0Irq_handler,
	};
	static struct itr_handler ipc_instance1_itr = {
		.it = (IpcConf_IpcInstance_1_SourceIrq_1+HSM_IPC_0_IRQ_OFFSET),
		.flags = ITRF_TRIGGER_LEVEL,
		.handler = hsm_ipc_instance1Irq_handler,
	};

	ret_val = hsm_ipc_buf_map();
	if (ret_val != (uint32_t)TEE_SUCCESS)
	{
		EMSG("hsm_ipc_buf_remap failed");
		return ret_val;
	}

	ret_val = hsm_ipc_regaddr_map();
	if (ret_val != (uint32_t)TEE_SUCCESS)
	{
		EMSG("hsm_ipc_regaddr_remap failed");
		return ret_val;
	}

    Ipc_Init(&Ipc_ShmCfgInstance0, IpcConf_IpcInstance_IpcInstance_0);
	Ipc_Init(&Ipc_ShmCfgInstance1, IpcConf_IpcInstance_IpcInstance_1);
    hsm_ipc_irq_install(&ipc_instance0_itr);
    hsm_ipc_irq_install(&ipc_instance1_itr);

    DMSG("init over\n");

	return TEE_SUCCESS;
}

/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief ipc service init
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t hsm_ipc_service_init(void)
{
	uint32_t   ret_val = 0;

	mutex_init(&g_ctx.taiq_mutex);
	mutex_init(&g_ctx.g_mutex);

	ret_val = hsm_ipc_channel_init(&Ipc_ShmCfgInstance0);
	if(ret_val) {
		EMSG("hsm_ipc_channel_init(0) fail\n");
		return ret_val;
	}
	ret_val = hsm_ipc_channel_init(&Ipc_ShmCfgInstance1);
	if(ret_val) {
		EMSG("hsm_ipc_channel_init(1) fail\n");
		return ret_val;
	}

#ifndef CFG_QEMU_EMU
	ret_val = hsm_ipc_driver_init();
	if(ret_val) {
		EMSG("hsm_ipc_driver_init fail\n");
		return ret_val;
	}
	ret_val = hsm_ipc_connect_instance();
	if(ret_val) {
		EMSG("hsm_ipc_connect_instance fail\n");
		return 0;
	} 
#endif
	DMSG("over\n");

	return ret_val;
}

uint32_t hsm_ipc_service_reinit(void)
{
	uint32_t   ret_val = 0;

	Ipc_Init(&Ipc_ShmCfgInstance0, IpcConf_IpcInstance_IpcInstance_0);
	Ipc_Init(&Ipc_ShmCfgInstance1, IpcConf_IpcInstance_IpcInstance_1);

	ret_val = hsm_ipc_connect_instance();
	if(ret_val) {
		EMSG("hsm_ipc_connect_instance fail\n");
		return 0;
	}
	return ret_val;
}
