/*======================================================================================================================
 *  COPYRIGHT NOTICE
 *
 *  Copyright (C) 2023-2025 Horizon Robotics, Inc.
 *
 *  All rights reserved.
 *
 *  This program contains proprietary information belonging to Horizon Robotics. Passing on and copying of this 
 *  document, use and communication of its contents is not permitted without prior written authorization.
========================================================================================================================
 *  Project              : J6
 *  Platform             : CORTEXR
 *  Peripheral           : IPC
 *  Dependencies         : MCU
 *
 *  SW Version           :
 *  Build Version        : 
 *  Author               : 
 *  Vendor               : Horizon Robotics
 *
 *  Autosar Version      : 4.4.0
 *  Autosar Revision     : ASR_REL_4_4_REV_0000
 *  Autosar Conf.Variant :
======================================================================================================================*/

/**
 * @file  Ipc_Lld_Shm.c
 *
 * @NO{S01E29C02}
 * @ASIL{D}
 * @brief Ipc low level share memory driver
 */


/*======================================================================================================================
 *                                                    INCLUDE FILES
======================================================================================================================*/
#include "Ipc_Lld_Queue.h"
#include "Ipc_Lld_Shm.h"
#include "Ipc_Lld_Ip.h"
#include "Ipc_Types.h"
#include "Ipc_Cfg.h"
/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define IPC_LLD_SHM_VENDOR_ID_C                (66U)
#define IPC_LLD_SHM_MODULE_ID_C                (255U)
#define IPC_LLD_SHM_SW_MAJOR_VERSION_C         (1U)
#define IPC_LLD_SHM_SW_MINOR_VERSION_C         (0U)
#define IPC_LLD_SHM_SW_PATCH_VERSION_C         (0U)

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/
/* Check if current file and Ipc Lld Shm header file are of the same vendor */
#if (IPC_LLD_SHM_VENDOR_ID_C != IPC_LLD_SHM_VENDOR_ID)
     #error "Ipc_Lld_Shm.c and Ipc_Lld_Shm.h have different vendor ids"
#endif

/* Check if current file and Ipc Lld Shm header file are of the same Software version */
#if ((IPC_LLD_SHM_SW_MAJOR_VERSION_C != IPC_LLD_SHM_SW_MAJOR_VERSION) || \
     (IPC_LLD_SHM_SW_MINOR_VERSION_C != IPC_LLD_SHM_SW_MINOR_VERSION) || \
     (IPC_LLD_SHM_SW_PATCH_VERSION_C != IPC_LLD_SHM_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Ipc_Lld_Shm.c and Ipc_Lld_Shm.h are different"
#endif

/*======================================================================================================================
 *                                                    LOCAL MACROS
======================================================================================================================*/
/**
 * @def IPC_SHM_STATE_READY
 *
 * @NO{S01E29C02}
 * @brief  magic number to indicate the driver is initialized
 */
#define IPC_SHM_STATE_READY 0x49504346U
/**
 * @def IPC_SHM_STATE_CLEAR
 *
 * @NO{S01E29C02}
 * @brief  magic number to indicate the driver is CLEAR
 */
#define IPC_SHM_STATE_CLEAR 0u
/**
 * @def IPC_SHM_DESC_UNUSED
 *
 * @NO{S01E29C02}
 * @brief  magic number to indicate the buf descriptor is unused
 */
#define IPC_SHM_DESC_UNUSED (-1)
/**
 * @def IPC_INVALID_POOL_ID
 *
 * @NO{S01E29C02}
 * @brief  magic number to indicate the invalid pool id
 */
#define IPC_INVALID_POOL_ID (0xFFFF)
/*======================================================================================================================
 *                                     LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/

/**
 * @enum Ipc_ChanStatusType
 *
 * @NO{S01E29C02}
 * @brief  channel status
 */
typedef enum {
    CHAN_IDLE = 0u,/**< channel is idle */
    CHAN_BUSY,/**< channel is busy */
    CHAN_ERROR,/**< channel is error */
}Ipc_ChanStatusType;

/**
 * @enum Ipc_ShmInstanceStateType
 *
 * @NO{S01E29C02}
 * @brief used for IPC Instance status
 */
typedef enum{
    IPC_SHM_INSTANCE_USED = 0u,/**< Instance is used */
    IPC_SHM_INSTANCE_FREE = 1u,/**< Instance is free and can be used */
    IPC_SHM_INSTANCE_ERROR = 2u,/**< there are some errors */
} Ipc_ShmInstanceStateType;

typedef uint32 Ipc_RecvedBufNumType;

typedef uint32 Ipc_PoolIdType;

/*======================================================================================================================
 *                                                 GLOBAL CONSTANTS
======================================================================================================================*/


/*======================================================================================================================
 *                                                 GLOBAL VARIABLES
======================================================================================================================*/
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
volatile boolean Ipc_Lld_InstanceSendCompletion[IPC_MAX_INSTANCE_NUM];
/*======================================================================================================================
 *                                                 PRIVATE CONSTANTS
======================================================================================================================*/

/*======================================================================================================================
 *                                                 PRIVATE VARIABLES
======================================================================================================================*/
/**
 * @brief  share memory private data array
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
Ipc_ShmPrivType Ipc_Lld_ShmPrivData[IPC_MAX_INSTANCE_NUM];
/*======================================================================================================================
 *                                           INTERNAL FUNCTION DECLARATIONS
======================================================================================================================*/

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief get channel private data
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel id
 * @retval Ipc_ShmChannelType: channel private data
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
LOCAL_INLINE Ipc_ShmChannelType *Ipc_Lld_GetChannelPriv(const uint32 Instance,
        uint32 ChanId)
{
    return &Ipc_Lld_ShmPrivData[Instance].Channels[ChanId];
}
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief return queue footprint in local mapped memory
 *
 * @param[in] *Queue: Queue pointer
 * @return size of local mapped memory occupied by queue
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static uint32 Ipc_Lld_QueueMemSize(Ipc_QueueType *Queue)
{
    /* local ring control room + ring size */
    return (uint32)sizeof(Ipc_RingType)
        + ((uint32)Queue->ElemNum * (uint32)Queue->ElemSize);
}
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief get channel with validation (can be used in API functions)
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel id
 * @retval Ipc_ShmChannelType: channel private data
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
LOCAL_INLINE Ipc_ShmChannelType *Ipc_Lld_GetChannel(const uint32 Instance,
        uint32 ChanId)
{
    Ipc_ShmChannelType *RetVal = NULL_PTR;
    if (ChanId >= Ipc_Lld_ShmPrivData[Instance].InstanceCfg->Ipc_ChannelNum) {
        RetVal = NULL_PTR;
    }
    else
    {
        RetVal = Ipc_Lld_GetChannelPriv(Instance, ChanId);
    }
    return RetVal;
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief get managed channel with validation
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel id
 * @retval Ipc_ManagedChannelType: Managed channel private data
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
LOCAL_INLINE Ipc_ManagedChannelType *Ipc_Lld_GetManagedChan(
        const uint32 Instance, uint32 ChanId)
{
    Ipc_ShmChannelType *Chan = Ipc_Lld_GetChannel(Instance, ChanId);
    Ipc_ManagedChannelType *RetVal = NULL_PTR;
    if (Chan != NULL_PTR)
    {
        RetVal = &Chan->Manage;
    }
    return RetVal;
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Get channel local mapped memory size
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel id
 * @retval uint32: the memory size of the channel
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static uint32 Ipc_Lld_GetChanMemmapSize(const uint32 Instance, uint32 ChanId)
{
	Ipc_ManagedChannelType *Mchan;
	uint32 Size = 0;
	uint32 Idx;
	/* managed channels: size of BD queue + size of buf pools */
	Mchan = Ipc_Lld_GetManagedChan(Instance, ChanId);
	Size = Ipc_Lld_QueueMemSize(&Mchan->BdQueue);
	for (Idx = 0; Idx < Mchan->NumPools; Idx++) {
		Size += Mchan->Pools[Idx].CtlShmSize;
	}
	return Size;
}
static uint32 Ipc_Lld_GetChanDataSize(const uint32 Instance, uint32 ChanId)
{
	Ipc_ManagedChannelType *Mchan;
	uint32 Size = 0;
	uint32 Idx;
	Mchan = Ipc_Lld_GetManagedChan(Instance, ChanId);
	for (Idx = 0; Idx < Mchan->NumPools; Idx++) {
		Size += Mchan->Pools[Idx].DataShmSize;
	}
	return Size;
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief handle Rx for a single channel
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel id
 * @param[in] budget: available work budget (number of messages to be processed)
 * @retval 0: Nothing to receive
 * @retval '>0': the num of buf received
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Ipc_RecvedBufNumType Ipc_Lld_ChannelRx(const uint32 Instance, uint32 ChanId, uint32 Budget)
{
    Ipc_ShmChannelType *Chan = Ipc_Lld_GetChannel(Instance, ChanId);
    Ipc_ManagedChannelType *Mchan = &Chan->Manage;
    Ipc_ShmPoolType *Pool;
    Ipc_ShmBdType Bd;
    uint32 BufAddr;
    uint32 NumRecv = 0u; 
    /* managed channels: process incoming BDs in the limit of budget */
    while ((NumRecv < Budget) &&
            (Ipc_Lld_QueuePop(&Mchan->BdQueue, &Bd) == 0u)) {
        
        Pool = &Mchan->Pools[Bd.PoolId];
        BufAddr = Pool->RemoteDataAddr + (Bd.BufId * Pool->BufSize);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
        Mchan->RxCallback(Mchan->RxCallbackArg, Instance, ChanId, (void *)(unsigned long)BufAddr, Bd.DataSize); 
        NumRecv++;
    }
    
    return NumRecv;
}


/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief determine if the Instance is used or not
 *
 * @param[in] Instance: Instance id
 * @retval IPC_SHM_INSTANCE_FREE: Instance is free
 * @retval IPC_SHM_INSTANCE_USED: Instance is used
 * @retval IPC_SHM_INSTANCE_ERROR: if there is errors
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Ipc_ShmInstanceStateType Ipc_Lld_InstanceIsFree(const uint32 Instance)
{
    Ipc_ShmInstanceStateType InstanceState = IPC_SHM_INSTANCE_USED;
    if (Instance >= IPC_MAX_INSTANCE_NUM)
    {
        InstanceState = IPC_SHM_INSTANCE_ERROR;
    }
    else
    {
        if (Ipc_Lld_ShmPrivData[Instance].Global == NULL_PTR)
        {
            InstanceState = IPC_SHM_INSTANCE_FREE;
        }
        else if (Ipc_Lld_ShmPrivData[Instance].Global->State == IPC_SHM_STATE_CLEAR)
        {
            InstanceState = IPC_SHM_INSTANCE_FREE;
        }
        else
        {
            /*should never get here*/
        }
    }
    return InstanceState;
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief init buffer pool
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel index
 * @param[in] PoolId: pool index in channel
 * @param[in] LocalShm: local pool shared memory address
 * @param[in] RemoteShm: remote pool shared memory address
 * @param[in] *Cfg: channel configuration parameters
 * @return 0 for success, error code otherwise
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
/* coverity[HIS_PARAM:SUPPRESS], ## violation*/
static Std_ReturnType Ipc_Lld_IpcBufPoolInit
(
    const uint32 Instance,
    uint32 ChanId,
    sint32 PoolId,
    uint32 LocalCtlShm,
    uint32 RemoteCtlShm,
    uint32 LocalDataShm,
    uint32 RemoteDataShm,
    boolean ReInit,
    const Ipc_PoolCfgType *Cfg
)
{
    Ipc_ManagedChannelType *Chan = Ipc_Lld_GetManagedChan(Instance, ChanId);
    Ipc_ShmPoolType *Pool = &Chan->Pools[PoolId];
    Ipc_ShmBdType Bd;
    uint32 QueueMemSize;
    uint16 Index;
    Std_ReturnType RetVal = E_OK;

    Pool->NumBufs = Cfg->NumBufs;
    Pool->BufSize = Cfg->BufSize;
    /* init pool BdQueue with push ring mapped at the start of local
     * pool shm and pop ring mapped at start of remote pool shm
     */
    RetVal = Ipc_Lld_QueueInit(&Pool->BdQueue, Pool->NumBufs,
        (uint16)sizeof(Ipc_ShmBdType), ReInit, LocalCtlShm, RemoteCtlShm);
    if (RetVal == E_OK)
    {
        /* init local/remote buffer pool addrs */
        QueueMemSize = Ipc_Lld_QueueMemSize(&Pool->BdQueue);
        /* init actual local buffer pool addr */
        Pool->LocalDataAddr = LocalDataShm;
        /* init actual remote buffer pool addr */
        Pool->RemoteDataAddr = RemoteDataShm;
        Pool->CtlShmSize = QueueMemSize;
        Pool->DataShmSize = Cfg->BufSize * Cfg->NumBufs;
        /* check if pool fits into shared memory */
        if (((LocalCtlShm + Pool->CtlShmSize)
                > (Ipc_Lld_ShmPrivData[Instance].InstanceCfg->LocalCtlAddr
                    + Ipc_Lld_ShmPrivData[Instance].InstanceCfg->CtlShmSize))
            || (LocalDataShm + Pool->DataShmSize)
                > (Ipc_Lld_ShmPrivData[Instance].InstanceCfg->LocalDataAddr
                    + Ipc_Lld_ShmPrivData[Instance].InstanceCfg->DataShmSize))
        {
           RetVal = IPC_INTERNAL_E_NO_MEM_ERROR;
        }
        else
        {
            if (ReInit == FALSE)
            {
                for (Index = 0; Index < Pool->NumBufs; Index++)
                {
                    Bd.PoolId = (sint16) PoolId;
                    Bd.BufId = Index;
                    Bd.DataSize = 0;
                    RetVal = Ipc_Lld_QueuePush(&Pool->BdQueue, &Bd);
                    if (RetVal != E_OK)
                    {
                        break;
                    }
                }
            }
        }
    }
    return RetVal;
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Init managed channel
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel index
 * @param[in] PoolId: pool index in channel
 * @param[in] LocalShm: local pool shared memory address
 * @param[in] RemoteShm: remote pool shared memory address
 * @param[in] *Cfg: channel configuration parameters
 * @return 0 for success, error code otherwise
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
/* coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01 */
static Std_ReturnType Ipc_Lld_ManagedChannelInit(const uint32 Instance, uint32 ChanId,
        uint32 LocalShm, uint32 RemoteShm, uint32 LDataShm, uint32 RDataShm, boolean ReInit,
        const Ipc_ManageChannelCfgType *Cfg)
{
    Ipc_ManagedChannelType *Chan = Ipc_Lld_GetManagedChan(Instance, ChanId);
    const Ipc_PoolCfgType *PoolCfg;
    uint32 LocalCtlShm;
    uint32 RemoteCtlShm;
    uint32 LocalDataShm;
    uint32 RemoteDataShm;
    uint32 QueueMemSize;
    uint32 PrevBufSize = 0u;
    uint16 TotalBufs = 0u;
    uint32 Index;
    Std_ReturnType RetVal = E_OK;
    if (Cfg == NULL_PTR ||
        Cfg->PoolCfg == NULL_PTR ||
        (Cfg->NumPools < 1u))
    {
        RetVal = IPC_INTERNAL_E_PARAM_ERROR;
    }
    else
    {
        /* save managed channel parameters */
        Chan->RxCallback = Cfg->RxCallback;
        Chan->RxCallbackArg = Cfg->RxCallbackArg;
        Chan->TxErrCallback = Cfg->TxErrCallback;
        Chan->TxErrCallbackArg = Cfg->TxErrCallbackArg;
        Chan->NumPools = Cfg->NumPools;

        /* check that Pools are sorted in ascending order by buf size
        * and count total number of buffers from all Pools
        */
        for (Index = 0u; Index < Chan->NumPools; Index++)
        {
            PoolCfg = &Cfg->PoolCfg[Index];

            if (PoolCfg->BufSize < PrevBufSize)
            {
                RetVal = IPC_INTERNAL_E_PARAM_ERROR;
                break;
            }
            else
            {
                PrevBufSize = PoolCfg->BufSize;
                TotalBufs += PoolCfg->NumBufs;               
            }
        }
        if(RetVal == E_OK)
        {
            /* init channel BdQueue with push ring mapped at the start of local
            * channel shm and pop ring mapped at start of remote channel shm
            */
            LocalCtlShm = LocalShm;
            RemoteCtlShm = RemoteShm;
            RetVal = Ipc_Lld_QueueInit(&Chan->BdQueue, TotalBufs,
                        (uint16)sizeof(Ipc_ShmBdType), ReInit,
                        LocalCtlShm, RemoteCtlShm);
            if (RetVal == E_OK)
            {
                /* init&map buffer Pools after channel BdQueue */
                QueueMemSize = Ipc_Lld_QueueMemSize(&Chan->BdQueue);
                LocalCtlShm = LocalCtlShm + QueueMemSize;
                RemoteCtlShm = RemoteCtlShm + QueueMemSize;
                LocalDataShm = LDataShm;
                RemoteDataShm = RDataShm;
                for (Index = 0u; Index < Chan->NumPools; Index++)
                {
                    RetVal = Ipc_Lld_IpcBufPoolInit(Instance, ChanId, (sint32)Index, LocalCtlShm,
                            RemoteCtlShm, LocalDataShm, RemoteDataShm, ReInit, &Cfg->PoolCfg[Index]);
                    if (RetVal == E_OK)
                    {
                        /* compute next pool local/remote shm base address */
                        LocalCtlShm += Chan->Pools[Index].CtlShmSize;
                        RemoteCtlShm += Chan->Pools[Index].CtlShmSize;
                        LocalDataShm += Chan->Pools[Index].DataShmSize;
                        RemoteDataShm += Chan->Pools[Index].DataShmSize;
                    }
                    else
                    {
                        break;
                    }
                }
            }
        }
    }
    return (Std_ReturnType)RetVal;
}


/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief initialize shared memory IPC channel
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel index
 * @param[in] LocalChanShm: local channel shared memory address
 * @param[in] RemoteChanShm: remote channel shared memory address
 * @param[in] *Cfg: channel configuration parameters
 * @return 0 for success, error code otherwise
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Std_ReturnType Ipc_Lld_ShmChannelInit
(
    const uint32 Instance,
    uint32 ChanId,
    uint32 LocalChanShm,
	uint32 RemoteChanShm,
    uint32 LocalDataShm,
	uint32 RemoteDataShm,
    boolean ReInit,
    const Ipc_ChannelConfigType *Cfg
)
{
    Std_ReturnType RetVal = E_OK;
    if (Cfg == NULL_PTR
        ||(LocalChanShm == 0x0u)
        || (RemoteChanShm == 0x0u)) {
        RetVal = IPC_INTERNAL_E_PARAM_ERROR;
    }
    else
    {
        /* save common channel parameters */
        if(Cfg->Managed.RxCallback == NULL_PTR)
        {
            RetVal = IPC_INTERNAL_E_PARAM_ERROR;
        }
        else
        {
            RetVal = Ipc_Lld_ManagedChannelInit(Instance, ChanId, LocalChanShm,
                    RemoteChanShm, LocalDataShm, RemoteDataShm, ReInit, &Cfg->Managed);
            
        }
    }
    return RetVal;
}


/*======================================================================================================================
 *                                                FUNCTION DEFINITIONS
======================================================================================================================*/

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief share memory free
 *
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_ShmFree(uint32 InstanceIdx)
{
    if (Ipc_Lld_InstanceIsFree(InstanceIdx) == IPC_SHM_INSTANCE_USED) {
        /* reset state */
        Ipc_Lld_ShmPrivData[InstanceIdx].Global->State = IPC_SHM_STATE_CLEAR;
        /* disable hardirq */
        Ipc_Lld_HwIrqDisable(&(Ipc_Lld_ShmPrivData[InstanceIdx].InstanceCfg->HwInfo));
        Ipc_Lld_HwFree(&(Ipc_Lld_ShmPrivData[InstanceIdx].InstanceCfg->HwInfo));
    }
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief get free buf
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel id
 * @param[in] Size: The buf size that the user needs to apply for 
 * @return buf address
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void *Ipc_Lld_ShmGetFreeBuf(const uint32 Instance, uint32 ChanId, uint32 Size)
{
    Ipc_ManagedChannelType *Chan;
    Ipc_ShmPoolType *Pool = NULL_PTR;
    Ipc_ShmBdType Bd = {0};
    uint32 BufAddr;
    uint32 PoolId;
    void *RetVal = NULL_PTR;
    /* check if Instance is valid */
    if (Ipc_Lld_InstanceIsFree(Instance) != IPC_SHM_INSTANCE_USED)
    {
        RetVal = NULL_PTR;
    }
    else
    {
        Chan = Ipc_Lld_GetManagedChan(Instance, ChanId);
        if ((Chan == NULL_PTR) || (Size == 0u))
        {
            RetVal = NULL_PTR;
        }
        else
        {
            /* find first non-empty pool that accommodates the requested size */
            for (PoolId = 0; PoolId < Chan->NumPools; PoolId++)
            {
                Pool = &Chan->Pools[PoolId];
                /* check if pool buf size covers the requested size */
                if (Size > Pool->BufSize)
                {
                    continue;
                }
                /* check if pool has any free buffers left */
                if (Ipc_Lld_QueuePop(&Pool->BdQueue, &Bd) == 0u)
                {
                    break;
                }
            }

            if (PoolId == Chan->NumPools)
            {
                RetVal = NULL_PTR;
            }
            else
            {
                BufAddr = Pool->LocalDataAddr + (uint32)(Bd.BufId * Pool->BufSize);
				//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
                RetVal = (void *) (unsigned long)BufAddr;
            }
        }
    }

    return RetVal;
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Find the pool that owns the specified buffer.
 *
 * @param[in] *Chan: managed channel pointer
 * @param[in] Buf: buffer pointer
 * @param[in] Remote: flag telling if buffer is from remote OS
 * @return pool index on success, 0xFFFF on fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Ipc_PoolIdType Ipc_Lld_FindPoolForBuf(Ipc_ManagedChannelType *Chan,
        uint32 Buf, sint32 Remote)
{
    Ipc_ShmPoolType *Pool;
    uint32 Addr;
    uint32 PoolId;
    uint32 PoolSize;
    Ipc_PoolIdType RetVal = IPC_INVALID_POOL_ID;
    for (PoolId = 0; PoolId < Chan->NumPools; PoolId++)
    {
        Pool = &Chan->Pools[PoolId];
        Addr = (Remote == 1) ?
                Pool->RemoteDataAddr : Pool->LocalDataAddr;
        PoolSize = Pool->NumBufs * Pool->BufSize;
        if ((Buf >= Addr) && (Buf < (Addr + PoolSize)))
        {
            RetVal = PoolId;
            break;
        }
    }
    return RetVal;
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief free buf
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel id
 * @param[in] *Buf: pointer to the memory that will be free
 * @return 0 on success, otherwise fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_ShmFreeBuf(const uint32 Instance, uint32 ChanId, const void *Buf)
{
    Ipc_ManagedChannelType *Chan;
    Ipc_ShmPoolType *Pool;
    Ipc_ShmBdType Bd;
    Std_ReturnType RetVal = E_OK;

    /* check if Instance is valid */
    if (Ipc_Lld_InstanceIsFree(Instance) != IPC_SHM_INSTANCE_USED)
    {
        RetVal = IPC_INTERNAL_E_PARAM_ERROR;
    }
    Chan = Ipc_Lld_GetManagedChan(Instance, ChanId);
    if ((Chan == NULL_PTR) || (Buf == NULL_PTR))
    {
        RetVal = IPC_INTERNAL_E_PARAM_ERROR;
    }
    if (RetVal == E_OK)
    {
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
        Bd.PoolId = (sint16)Ipc_Lld_FindPoolForBuf(Chan, (uint32)(unsigned long)Buf, 1);
        if (Bd.PoolId == -1) {
            RetVal = IPC_INTERNAL_E_PARAM_ERROR;
        }
        else
        {
            Pool = &Chan->Pools[Bd.PoolId];
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            Bd.BufId = (uint16)(((uint32)(unsigned long)Buf - Pool->RemoteDataAddr) /
                    Pool->BufSize);
            Bd.DataSize = 0; /* reset size of written data in buffer */
            RetVal = Ipc_Lld_QueuePush(&Pool->BdQueue, &Bd);
        }
    }
    return RetVal;
}
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief: trigger remote recv irq
 *
 * @param[in] Instance: Instance id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
void Ipc_Lld_ShmTriggerIrq(const uint32 Instance)
{
    Ipc_Lld_HwIrqNotify(&(Ipc_Lld_ShmPrivData[Instance].InstanceCfg->HwInfo));//TODO:modify this api
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief send data
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel id
 * @param[in] *Buf: pointer to the memory that stores data to be sent
 * @param[in] Size: the size of data to be sent
 * @return 0 on success, ERR code otherwise
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_ShmTx(const uint32 Instance, uint32 ChanId, void *Buf, uint32 Size)
{
	Ipc_ManagedChannelType *Chan;
	Ipc_ShmPoolType *Pool;
	Ipc_ShmBdType Bd;
	Std_ReturnType RetVal = E_OK;
	
	if (Ipc_Lld_InstanceIsFree(Instance) != IPC_SHM_INSTANCE_USED) {
		RetVal = IPC_INTERNAL_E_PARAM_ERROR;
	}
    Chan = Ipc_Lld_GetManagedChan(Instance, ChanId);
    if ((Chan == NULL_PTR) || (Buf == NULL_PTR) || (Size == 0u))
    {
        RetVal = IPC_INTERNAL_E_PARAM_ERROR;
    }
    if (RetVal == E_OK)
    {
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
        Bd.PoolId = (sint16)Ipc_Lld_FindPoolForBuf(Chan, (uint32)(unsigned long)Buf, 0);
        if (Bd.PoolId == -1) {
            RetVal = IPC_INTERNAL_E_PARAM_ERROR;
        }
        else
        {
            Pool = &Chan->Pools[Bd.PoolId];
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            Bd.BufId = (uint16) (((uint32)(unsigned long)Buf - Pool->LocalDataAddr) / Pool->BufSize);
            Bd.DataSize = (uint32) Size;
            /* push buffer descriptor in queue */
            RetVal = Ipc_Lld_QueuePush(&Chan->BdQueue, &Bd);
            if (RetVal == E_OK) {
                Ipc_Lld_ShmTriggerIrq(Instance);
            }
        }
    }
	return RetVal;
}
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief recv data
 *
 * @param[in] Instance: Instance id
 * @return  0 on success, ERR code otherwise
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_ShmRecv(const uint32 Instance)
{
    uint32 NumRecvd = 0u;
    uint32 Num = 0u;
    Std_ReturnType RetVal = E_NOT_OK;
    uint32 Idx = 0u;
    RetVal = Ipc_Lld_ShmIsRemoteReady(Instance);
    if(RetVal == E_OK)
    {
        while(Idx < Ipc_Lld_ShmPrivData[Instance].InstanceCfg->Ipc_ChannelNum)
        {
            Num = Ipc_Lld_ChannelRx(Instance, Idx, IPC_SOFTIRQ_BUDGET);
            NumRecvd += Num;
            Idx++;
        }
        if(Ipc_Lld_ShmPrivData[Instance].InstanceCfg->Async == FALSE)
        {
            Ipc_Lld_HwSendAck(&(Ipc_Lld_ShmPrivData[Instance].InstanceCfg->HwInfo));
        }
        if(NumRecvd == 0u)
        {
            RetVal = IPC_INTERNAL_E_NO_SUITABLE_DATA_TO_RECEIVE;
        }
    }
    else
    {
        RetVal = IPC_INTERNAL_E_PARAM_ERROR;
    }
    return RetVal;
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Init share memory 
 *
 * @param[in] Instance: Instance id
 * @param[in] *Cfg: config data
 * @return 0 for success, error code otherwise
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_ShmInit
(
    uint32 Instance,
    Ipc_InstanceConfigType *Cfg,
    Ipc_ShmChannelType *Channel
)
{
    uint32 Index;
    uint32 LocalChanShm;
	uint32 RemoteChanShm;
    uint32 LocalDataShm;
	uint32 RemoteDataShm;
	uint32 ChanSize;
    uint32 ChanDataSize;
	uint32 ChanOffset;
    Std_ReturnType RetVal = E_OK;
    Ipc_ShmPrivType *Priv = NULL_PTR;
    if ((Cfg == NULL_PTR) || (Cfg->Ipc_ChannelNum < 1u))
    {
        RetVal = IPC_INTERNAL_E_PARAM_ERROR;
    }
    else if ((Cfg->LocalDataAddr == 0u)
			|| (Cfg->RemoteDataAddr == 0u)
            || (Cfg->LocalCtlAddr == 0u)
            || (Cfg->RemoteCtlAddr == 0u)) {
		RetVal = IPC_INTERNAL_E_PARAM_ERROR;
	}
    else
    {
        Priv = &Ipc_Lld_ShmPrivData[Instance];
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        Priv->Global = (Ipc_ShmGlobalType *)(unsigned long)Cfg->LocalCtlAddr;
        Priv->InstanceCfg = Cfg;
        Priv->Channels = Channel;
        ChanOffset = (uint32)sizeof(Ipc_ShmGlobalType);
        LocalChanShm = Cfg->LocalCtlAddr + ChanOffset;
        RemoteChanShm = Cfg->RemoteCtlAddr + ChanOffset;
        LocalDataShm = Cfg->LocalDataAddr;
        RemoteDataShm = Cfg->RemoteDataAddr;
        for (Index = 0; Index < Cfg->Ipc_ChannelNum; Index++) {

            RetVal = Ipc_Lld_ShmChannelInit(
                Instance, Index, LocalChanShm, RemoteChanShm,
                LocalDataShm, RemoteDataShm, Cfg->ReInit,
                &Cfg->Ipc_ChannelConfigPtr[Index]);
            if (RetVal != 0u)
            {
                break;
            }
            ChanSize = Ipc_Lld_GetChanMemmapSize(Instance, Index);
            ChanDataSize = Ipc_Lld_GetChanDataSize(Instance, Index);
            LocalChanShm += ChanSize;
            RemoteChanShm += ChanSize;
            LocalDataShm += ChanDataSize;
            RemoteDataShm += ChanDataSize;
        }

    }
    return RetVal;
}
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief check whether remote is ready
 *
 * @param[in] Instance: Instance id
 * @return 0 for success, error code otherwise
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_ShmIsRemoteReady(const uint32 Instance)
{
    volatile Ipc_ShmGlobalType *RemoteGlobal;
    Std_ReturnType RetVal = E_OK;
    /* check if Instance is used */
    if (Ipc_Lld_InstanceIsFree(Instance) != IPC_SHM_INSTANCE_USED) {
        RetVal = IPC_INTERNAL_E_PARAM_ERROR;
    }
    else
    {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        RemoteGlobal = (Ipc_ShmGlobalType *)(unsigned long)(Ipc_Lld_ShmPrivData[Instance].InstanceCfg->RemoteCtlAddr);
        if (RemoteGlobal->State != IPC_SHM_STATE_READY)
        {
            RetVal = IPC_INTERNAL_E_DEVICE_NOT_READY_ERROR;
        }
    }
    return RetVal;
}


/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Set Instance ready
 * 
 * @param[in] Instance: Instance id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_ShmSetReady(uint32 InstanceId)
{
    Ipc_Lld_ShmPrivData[InstanceId].Global->State = IPC_SHM_STATE_READY;
    Ipc_Lld_HwOpenMailbox(&(Ipc_Lld_ShmPrivData[InstanceId].InstanceCfg->HwInfo));
}
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Set Instance clear
 * 
 * @param[in] Instance: Instance id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_ShmSetClear(uint32 InstanceId)
{
    Ipc_Lld_ShmPrivData[InstanceId].Global->State = IPC_SHM_STATE_CLEAR;
    Ipc_Lld_HwCloseMailbox(&(Ipc_Lld_ShmPrivData[InstanceId].InstanceCfg->HwInfo));
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Check Instance async or sync
 * 
 * @param[in] Instance: Instance id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
boolean Ipc_Lld_InstanceIsAsync(uint32 InstanceId)
{
    return Ipc_Lld_ShmPrivData[InstanceId].InstanceCfg->Async;
}
