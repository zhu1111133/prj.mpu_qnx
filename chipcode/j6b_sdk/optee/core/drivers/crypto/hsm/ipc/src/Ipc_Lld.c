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
 * @file  Ipc_Lld.c
 *
 * @NO{S01E29C02}
 * @ASIL{D}
 * @brief Ipc low level driver
 */


/*======================================================================================================================
 *                                                    INCLUDE FILES
======================================================================================================================*/
#include "Ipc_Lld_Shm.h"
#include "Ipc_Lld_Ip.h"
#include "Ipc_Types.h"
#include "Ipc_Lld.h"
#include "Ipc_Cfg.h"
#include <kernel/delay.h>
/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define IPC_LLD_VENDOR_ID_C                (66U)
#define IPC_LLD_MODULE_ID_C                (255U)
#define IPC_LLD_SW_MAJOR_VERSION_C         (1U)
#define IPC_LLD_SW_MINOR_VERSION_C         (0U)
#define IPC_LLD_SW_PATCH_VERSION_C         (0U)

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/
/* Check if current file and Ipc Lld header file are of the same vendor */
#if (IPC_LLD_VENDOR_ID_C != IPC_LLD_VENDOR_ID)
     #error "Ipc_Lld.c and Ipc_Lld.h have different vendor ids"
#endif

/* Check if current file and Ipc Lld header file are of the same Software version */
#if ((IPC_LLD_SW_MAJOR_VERSION_C != IPC_LLD_SW_MAJOR_VERSION) || \
     (IPC_LLD_SW_MINOR_VERSION_C != IPC_LLD_SW_MINOR_VERSION) || \
     (IPC_LLD_SW_PATCH_VERSION_C != IPC_LLD_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Ipc_Lld.c and Ipc_Lld.h are different"
#endif

/*======================================================================================================================
 *                                                    LOCAL MACROS
======================================================================================================================*/
/**
 * @def IPC_MAX_BUDGET
 *
 * @NO{S01E29C02}
 * @brief max budget
 */
#define IPC_MAX_BUDGET (0xFF)
/**
 * @def IPC_DELAY_PERIOD_US
 *
 * @NO{S01E29C02}
 * @brief delay period
 */
#define IPC_DELAY_PERIOD_US (20u)
/*======================================================================================================================
 *                                     LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/
/**
 * @enum Ipc_DeviceStatusType
 *
 * @NO{S01E29C02}
 * @brief device status
 */
typedef enum {
    IPC_DEVICE_UNINIT = 0,    /**< device is not init */
    IPC_DEVICE_INIT,        /**< device is init */
    IPC_DEVICE_READY,/**< device is ready */
    IPC_DEVICE_ERROR,/**< device is error */
 }Ipc_DeviceStatusType;


/*======================================================================================================================
 *                                                 GLOBAL CONSTANTS
======================================================================================================================*/


/*======================================================================================================================
 *                                                 GLOBAL VARIABLES
======================================================================================================================*/

/*======================================================================================================================
 *                                                 PRIVATE CONSTANTS
======================================================================================================================*/

/*======================================================================================================================
 *                                                 PRIVATE VARIABLES
======================================================================================================================*/

/**
 * @brief  the array that saves Instance status
 */
static Ipc_DeviceStatusType Ipc_Lld_DeviceIDStatus[IPC_MAX_INSTANCE_NUM] = {0};

extern volatile boolean Ipc_Lld_InstanceSendCompletion[];

/*======================================================================================================================
 *                                           INTERNAL FUNCTION DECLARATIONS
======================================================================================================================*/
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief handle tx timeout
 *
 * @param[in] Instance: instance idx
 * @param[in] timeout: timeout
 * @retval E_OK: complete send within timeout
 * @retval IPC_INTERNAL_E_TIMEOUT: timeout
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Std_ReturnType Ipc_HandleTxTimeout(uint32 Instance, uint32 Timeout)
{
    Std_ReturnType RetVal = E_NOT_OK;
    uint32 TimeRemain = Timeout;
    uint32 Delay = 0u;
    if(Ipc_Lld_InstanceSendCompletion[Instance] == TRUE || Timeout == 0u)
    {
        RetVal = E_OK;
    }
    else
    {
        while(TimeRemain != 0u)
        {
            Delay = (TimeRemain >= IPC_DELAY_PERIOD_US ? IPC_DELAY_PERIOD_US : TimeRemain);
            udelay(Delay);
            if(Ipc_Lld_InstanceSendCompletion[Instance] == TRUE)
            {
                RetVal = E_OK;
                break;
            }
            TimeRemain -= Delay;
        }
        if(RetVal != E_OK)
        {
            RetVal = IPC_INTERNAL_E_TIMEOUT;
        }
    }
    return RetVal;
}
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief memory set 
 *
 * @param[in] Start: memory start address
 * @param[in] DefaultVal: default value
 * @param[in] Size: memory size
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static void Ipc_MemSet(const uint64 Start, uint8 DefaultVal, uint32 Size)
{
    uint32 Idx = 0;
    for(Idx = 0; Idx < Size; Idx++)
    {
        //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        // coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
        *((uint8 *)(unsigned long)Start + Idx) = (uint8)DefaultVal;
    }
}
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief clear share memory
 *
 * @param[in] pConfigPtr: the pointer to the device configuration parameter
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
__attribute__((unused)) static void Ipc_ClearShm(Ipc_InstanceConfigType *pConfigPtr)
{
    uint32 ShmSize = 0;
    uint32 LocalShmAddr = 0;
    uint32 RemoteShmAddr = 0;
    ShmSize = pConfigPtr->CtlShmSize;
    LocalShmAddr = pConfigPtr->LocalCtlAddr;
    RemoteShmAddr = pConfigPtr->RemoteCtlAddr;

    Ipc_MemSet(LocalShmAddr, 0, ShmSize);
    Ipc_MemSet(RemoteShmAddr, 0, ShmSize);
}
/*======================================================================================================================
 *                                                FUNCTION DEFINITIONS
======================================================================================================================*/
/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief init IPC Low level driver
 *
 * @param[in] pConfigPtr: the pointer to the device configuration parameter
 * @retval E_OK: Success
 * @retval E_NOT_OK: Failure
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_Init
(
    Ipc_InstanceConfigType *ConfigPtr,
    uint32 InstanceIdx,
    Ipc_ShmChannelType *Channel
)
{
    Std_ReturnType Retval = E_OK;
    sint32 Err = 0;
    if (ConfigPtr != NULL_PTR)
    {
        //Ipc_ClearShm(ConfigPtr);
        Err = (sint32)Ipc_Lld_ShmInit(InstanceIdx, ConfigPtr, Channel);

        if (Err != 0)
        {
            Ipc_Lld_ShmFree(InstanceIdx);
            Retval = E_NOT_OK;
        }
        else
        {
            Ipc_Lld_InstanceSendCompletion[InstanceIdx] = TRUE;
        }
    }
    else
    {
        Retval = E_NOT_OK;
    }
    return Retval;
}
/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief IPC Low level driver deinit
 *
 * @retval E_OK: Success
 * @retval E_NOT_OK: Failure
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_DeInit(uint32 InstanceId)
{
    Std_ReturnType Retval = E_OK;
    Ipc_Lld_ShmFree(InstanceId);
    return Retval;
}

/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief check remote status
 * @param[in] Instance: Instance id
 * 
 * @retval E_OK: remote is ready
 * @retval E_NOT_OK: remote is not ready
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_CheckRemoteStatus(uint32 Instance)
{
    Std_ReturnType Retval = E_NOT_OK;
    if(Instance != IPC_INVALID_INSTANCE)
    {
        Retval = Ipc_Lld_ShmIsRemoteReady(Instance);
        if(E_OK == Retval)
        {
            Ipc_Lld_DeviceIDStatus[Instance] = IPC_DEVICE_READY;
        }
    }
    return Retval;
}
/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief get free buf before sending data
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel id
 * @param[in] Size: The buf size that the user needs to apply for 
 * @param[out] Buf: pointer to the memory which will be used to store the address of buf
 * that have been applied for
 * @retval E_OK: success
 * @retval E_NOT_OK: fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_GetFreeBuffs
(
    uint32 Instance,
    uint32 ChanId,
    uint32 Size,
    uint8 **Buf
)
{
    Std_ReturnType RetVal = E_OK;
    if(Instance != IPC_INVALID_INSTANCE
        && Ipc_Lld_DeviceIDStatus[Instance] == IPC_DEVICE_READY)
    {
	    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        *Buf = (uint8 *)(unsigned long)Ipc_Lld_ShmGetFreeBuf(Instance, ChanId, Size);
        if (*Buf == NULL_PTR)
        {
            RetVal = E_NOT_OK;
        }
    }
    else
    {
        RetVal = E_NOT_OK;
    }
    return RetVal;
}

/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief: send message
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel id
 * @param[in] Size: the size of buf to be sent
 * @param[in] Buf: the pointer to the memory that contains the  buf to be sent
 * @param[in] Timeout: timeout(us)
 * @retval E_OK: success
 * @retval E_NOT_OK: fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_SendMsg
(
    uint32 Instance,
    uint32 ChanId,
    uint32 Size,
    uint8 *Buf,
    uint32 Timeout
)
{
    Std_ReturnType RetVal = E_OK;
    if(Ipc_Lld_InstanceIsAsync(Instance) == FALSE)
    {
        if(Ipc_Lld_InstanceSendCompletion[Instance] == FALSE)
        {
            RetVal = IPC_INTERNAL_E_DEVICE_BUSY;
        }
        else
        {
            Ipc_Lld_InstanceSendCompletion[Instance] = FALSE;
        }
    }
    if(RetVal == E_OK)
    {
        RetVal = Ipc_Lld_ShmTx(Instance, ChanId, Buf, Size);
        if(RetVal == E_OK && Ipc_Lld_InstanceIsAsync(Instance) == FALSE)
        {
            RetVal = Ipc_HandleTxTimeout(Instance, Timeout);
        }
    }
    return RetVal;

}
/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief: free buf
 * 
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel id
 * @param[in] *Buf: pointer to the memory that will be free
 * @retval E_OK: success
 * @retval E_NOT_OK: fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_FreeBuffs
(
    uint32 Instance,
    uint32 ChanId,
    const void *Buf
)
{
    Std_ReturnType RetVal = E_OK;
    RetVal = Ipc_Lld_ShmFreeBuf(Instance, ChanId, Buf);
    return (Std_ReturnType)RetVal;
}
/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief: poll message If the channel does not receive data using interrupts
 *
 * @param[in] Instance: Instance id
 * @retval E_OK: success
 * @retval E_NOT_OK: fail
 * @data_updated None
 * @data_read None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_PollMsg
(
    uint32 Instance
)
{
    Std_ReturnType RetVal = E_NOT_OK;
    if (Instance != IPC_INVALID_INSTANCE)
    {
        RetVal = Ipc_Lld_ShmRecv(Instance);
    }
    return RetVal;
}
/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief: open Instance
 *
 * @param[in] Instance: Instance id
 * @retval E_OK: success
 * @retval E_NOT_OK: fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_OpenInstance(uint32 Instance)
{
    if (Instance != IPC_INVALID_INSTANCE)
    {
        Ipc_Lld_ShmSetReady(Instance);
    }
    return;
}
/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief: close Instance
 *
 * @param[in] Instance: Instance id
 * @retval E_OK: success
 * @retval E_NOT_OK: fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_CloseInstance(uint32 Instance)
{
    if (Instance != IPC_INVALID_INSTANCE)
    {
        Ipc_Lld_ShmSetClear(Instance);
    }
    return;
}

/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief: Check Instance state
 *
 * @param[in] InstanceId: Instance id
 * @retval E_OK: success
 * @retval IPC_INTERNAL_E_DEVICE_BUSY: Instance is busy
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_CheckInstanceState(uint32 InstanceId)
{
    Std_ReturnType RetVal = E_OK;
    if(Ipc_Lld_InstanceIsAsync(InstanceId) == FALSE)
    {
        if(Ipc_Lld_InstanceSendCompletion[InstanceId] == FALSE)
        {
            RetVal = IPC_INTERNAL_E_DEVICE_BUSY;
        }
    }
    return RetVal;
}
