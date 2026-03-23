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
 * @file  Ipc.c
 *
 * @NO{S01E29C01}
 * @ASIL{D}
 * @brief ipc driver
 */

/*======================================================================================================================
 *                                                    INCLUDE FILES
======================================================================================================================*/
#include "Ipc.h"
#include "Ipc_Lld.h"
//#include "Log.h"
#include "Ipc_Types.h"
/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define IPC_VENDOR_ID_C                (66U)
#define IPC_MODULE_ID_C                (255U)
#define IPC_SW_MAJOR_VERSION_C         (1U)
#define IPC_SW_MINOR_VERSION_C         (0U)
#define IPC_SW_PATCH_VERSION_C         (0U)

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/
/* Check if current file and IPC header file are of the same vendor */
#if (IPC_VENDOR_ID_C != IPC_VENDOR_ID)
     #error "IPC.c and IPC.h have different vendor ids"
#endif

/* Check if current file and IPC header file are of the same Software version */
#if ((IPC_SW_MAJOR_VERSION_C != IPC_SW_MAJOR_VERSION) || \
     (IPC_SW_MINOR_VERSION_C != IPC_SW_MINOR_VERSION) || \
     (IPC_SW_PATCH_VERSION_C != IPC_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of IPC.c and IPC.h are different"
#endif

/*======================================================================================================================
 *                                                    LOCAL MACROS
======================================================================================================================*/


/*======================================================================================================================
 *                                     LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/

/*======================================================================================================================
 *                                                 GLOBAL CONSTANTS
======================================================================================================================*/

/*======================================================================================================================
 *                                                 GLOBAL VARIABLES
======================================================================================================================*/
/**
 * @brief  channel status
 */
// coverity[misra_c_2012_rule_8_4_violation]], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
volatile Ipc_InstanceStatusType Ipc_InstanceStatus[IPC_MAX_INSTANCE_NUM];
// coverity[misra_c_2012_rule_8_4_violation]], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
volatile Ipc_InstanceConfigType *Ipc_InstanceCfgArray[IPC_MAX_INSTANCE_NUM];
/*======================================================================================================================
 *                                                 PRIVATE CONSTANTS
======================================================================================================================*/

/*======================================================================================================================
 *                                                 PRIVATE VARIABLES
======================================================================================================================*/

/*======================================================================================================================
 *                                           INTERNAL FUNCTION DECLARATIONS
======================================================================================================================*/
/** 
 * @NO{S01E29C01U}
 * @ASIL{D}
 * @brief check Instance and channel id
 *
 * @param[in] Instance: Instance Id
 * @param[in] ChanId: channel id
 * @retval E_OK: channel id is legal
 * @retval E_NOT_OK: channel id is illegal
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Std_ReturnType Ipc_TranslateErrorCode(uint8 InternalErr)
{
    Std_ReturnType RetVal = E_NOT_OK;
    switch (InternalErr)
    {
    case IPC_INTERNAL_E_PARAM_ERROR:
        RetVal = IPC_E_PARAM_ERROR;
        break;
    case IPC_INTERNAL_E_NO_BUF_ERROR:
        RetVal = IPC_E_NO_BUF_ERROR;
        break;
    case IPC_INTERNAL_E_NO_MEM_ERROR:
        RetVal = IPC_E_NO_MEMORY_ERROR;
        break;
    case IPC_INTERNAL_E_DEVICE_NOT_READY_ERROR:
        RetVal = IPC_E_INSTANCE_NOT_READY_ERROR;
        break;
    case IPC_INTERNAL_E_NO_SUITABLE_DATA_TO_RECEIVE:
        RetVal = IPC_E_NO_DATA_TO_RECEIVE_ERROR;
        break;
    case IPC_INTERNAL_E_TIMEOUT:
        RetVal = IPC_E_TIMEOUT_ERROR;
        break;
    case IPC_INTERNAL_E_DEVICE_BUSY:
        RetVal = IPC_E_DEVICE_BUSY;
        break;
    default:
        RetVal = InternalErr;
        break;
    }
    return RetVal;
}
#if(STD_ON == IPC_DEV_ERROR_DETECT)

/** 
 * @NO{S01E29C01U}
 * @ASIL{D}
 * @brief check Instance and channel id
 *
 * @param[in] Instance: Instance Id
 * @param[in] ChanId: channel id
 * @retval E_OK: channel id is legal
 * @retval E_NOT_OK: channel id is illegal
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Std_ReturnType Ipc_CheckInstanceChanId(uint32 Instance, uint32 ChanId)
{
    //TODO:Check param
    Std_ReturnType RetVal = E_NOT_OK;
    if (Instance < Ipc_Config->Ipc_InstanceNum)
    {
        if(ChanId < Ipc_Config->Ipc_InstanceConfigPtr[Instance].Ipc_ChannelNum)
        {
            RetVal = E_OK;
        }
    } 
    return RetVal;
}

/** 
 * @NO{S01E29C01U}
 * @ASIL{D}
 * @brief check the input parameter of aquire buf api
 *
 * @param[in] InstanceId: Instance Id
 * @retval E_OK: param is legal
 * @retval E_NOT_OK: Driver state is error
 * @retval IPC_E_PARAM_ERROR: parameter illegal
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Std_ReturnType Ipc_CheckCheckReadyParam
(
    uint32 InstanceId
)
{
    //TODO:Check param
    Std_ReturnType RetVal = E_OK;
    if(Ipc_CheckInstanceChanId(InstanceId, 0) != E_OK)
    {
        RetVal = IPC_E_PARAM_ERROR;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_ACQUIREBUF_ID,
            (uint8)IPC_E_PARAM_ERROR);
    }
    else if(Ipc_InstanceStatus[InstanceId] == IPC_INSTANCE_CLOSE)
    {
        RetVal = IPC_E_CHANNEL_NOT_OPEN;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_ACQUIREBUF_ID,
            (uint8)IPC_E_CHANNEL_NOT_OPEN);
    }
    
    return RetVal;
}
/** 
 * @NO{S01E29C01U}
 * @ASIL{D}
 * @brief check the input parameter of aquire buf api
 *
 * @param[in] InstanceId: Instance Id
 * @param[in] ChanId: channel id
 * @param[in] Size: The buf size that the user needs to apply for 
 * @param[in] Buf: pointer to the memory which will be used to store the address of buf
 * that have been applied for
 * @retval E_OK: param is legal
 * @retval E_NOT_OK: Driver state is error
 * @retval IPC_E_PARAM_ERROR: parameter illegal
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Std_ReturnType Ipc_CheckGetFreeBufParam
(
    uint32 InstanceId,
    uint32 ChanId,
    uint32 Size,
    uint8 **Buf
)
{
    //TODO:Check param
    Std_ReturnType RetVal = E_OK;
    if(Size == 0 || Buf == NULL_PTR || Ipc_CheckInstanceChanId(InstanceId, ChanId) != E_OK)
    {
        RetVal = IPC_E_PARAM_ERROR;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_ACQUIREBUF_ID,
            (uint8)IPC_E_PARAM_ERROR);
    }
    else if(Ipc_InstanceStatus[InstanceId] == IPC_INSTANCE_CLOSE)
    {
        RetVal = IPC_E_CHANNEL_NOT_OPEN;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_ACQUIREBUF_ID,
            (uint8)IPC_E_CHANNEL_NOT_OPEN);
    }
    
    return RetVal;
}

/** 
 * @NO{S01E29C01U}
 * @ASIL{D}
 * @brief check the input parameter of send message api
 *
 * @param[in] InstanceId: Instance Id
 * @param[in] ChanId: channel id
 * @param[in] *Size: the pointer to the memory that contains the size of buf to be sent
 * @param[in] Buf: the pointer to the memory that contains the buf to be sent
 * @retval E_OK: param is legal
 * @retval E_NOT_OK: Driver state is error
 * @retval IPC_E_PARAM_ERROR: parameter illegal
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Std_ReturnType Ipc_CheckSendMsgParam
(
    uint32 InstanceId,
    uint32 ChanId,
    uint32 Size,
    uint8 *Buf
)
{
    //TODO:Check param
    Std_ReturnType RetVal = E_OK;
    if(Size == 0 || Buf == NULL_PTR || Ipc_CheckInstanceChanId(InstanceId, ChanId) != E_OK)
    {
        RetVal = IPC_E_PARAM_ERROR;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_SENDMSG_ID,
            (uint8)IPC_E_PARAM_ERROR);
    }
    else if (Ipc_InstanceStatus[InstanceId] == IPC_INSTANCE_CLOSE)
    {
        RetVal = IPC_E_CHANNEL_NOT_OPEN;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_SENDMSG_ID,
            (uint8)IPC_E_CHANNEL_NOT_OPEN);
    }
    return RetVal;
}
/** 
 * @NO{S01E29C01U}
 * @ASIL{D}
 * @brief check the input parameter of release buf api
 *
 * @param[in] InstanceId: Instance Id
 * @param[in] ChanId: channel id
 * @param[in] *Buf: pointer to the memory that will be released
 * @retval E_OK: param is legal
 * @retval E_NOT_OK: Driver state is error
 * @retval IPC_E_PARAM_ERROR: parameter illegal 
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Std_ReturnType Ipc_CheckFreeBufParam
(
    uint32 InstanceId,
    uint32 ChanId,
    uint8 *Buf
)
{
    //TODO:Check param 
    Std_ReturnType RetVal = E_OK;
    if(Ipc_CheckInstanceChanId(InstanceId, ChanId) != E_OK || Buf == NULL_PTR)
    {
        RetVal = IPC_E_PARAM_ERROR;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_RELEASEBUF_ID,
            (uint8)IPC_E_PARAM_ERROR);
    }
    else if(Ipc_InstanceStatus[InstanceId] == IPC_INSTANCE_CLOSE)
    {
        RetVal = IPC_E_CHANNEL_NOT_OPEN;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_RELEASEBUF_ID,
            (uint8)IPC_E_CHANNEL_NOT_OPEN);
    }
    return RetVal;
}
/** 
 * @NO{S01E29C01U}
 * @ASIL{D}
 * @brief check the input parameter of poll message api
 *
 * @param[in] InstanceId: Instance id
 * @retval E_OK: param is legal
 * @retval E_NOT_OK: Driver state is error
 * @retval IPC_E_PARAM_ERROR: parameter illegal 
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Std_ReturnType Ipc_CheckReceiveMsgParam
(
    uint32 InstanceId
)
{
    //TODO:Check param
    Std_ReturnType RetVal = E_OK;
    if (Ipc_CheckInstanceChanId(InstanceId, 0) != E_OK)
    {
        RetVal = IPC_E_PARAM_ERROR;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_RECEIVEMSG_ID,
            (uint8)IPC_E_PARAM_ERROR);
    }
    else if(Ipc_InstanceStatus[InstanceId] == IPC_INSTANCE_CLOSE)
    {
        RetVal = IPC_E_CHANNEL_NOT_OPEN;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_RECEIVEMSG_ID,
            (uint8)IPC_E_CHANNEL_NOT_OPEN);
    }
    return RetVal;
}
/** 
 * @NO{S01E29C01U}
 * @ASIL{D}
 * @brief check the input parameter of open channel api
 *
 * @param[in] ChanId: channel id
 * @retval E_OK: param is legal
 * @retval E_NOT_OK: Driver state is error
 * @retval IPC_E_PARAM_ERROR: parameter illegal 
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Std_ReturnType Ipc_CheckOpenInstanceParam(uint32 InstanceId)
{
    //TODO:Check param
    Std_ReturnType RetVal = E_OK;
    if(Ipc_CheckInstanceChanId(InstanceId, 0) != E_OK)
    {
        RetVal = IPC_E_PARAM_ERROR;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_OPENCHANNEL_ID,
            (uint8)IPC_E_PARAM_ERROR);
    }
    else if(Ipc_InstanceStatus[InstanceId] != IPC_INSTANCE_CLOSE)
    {
        RetVal = IPC_E_CHANNEL_NOT_CLOSE;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_CLOSECHANNEL_ID,
            (uint8)IPC_E_CHANNEL_NOT_CLOSE);
    }
    return RetVal;
}
/** 
 * @NO{S01E29C01U}
 * @ASIL{D}
 * @brief check the input parameter of close Instance api
 *
 * @param[in] InstanceId: Instance id
 * @retval E_OK: param is legal
 * @retval E_NOT_OK: param id is illegal
 * @retval IPC_E_PARAM_ERROR: parameter illegal 
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Std_ReturnType Ipc_CheckCloseInstanceParam(uint32 InstanceId)
{
    //TODO:Check param
    Std_ReturnType RetVal = E_OK;
    if(Ipc_CheckInstanceChanId(InstanceId, 0) != E_OK)
    {
        RetVal = IPC_E_PARAM_ERROR;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_CLOSECHANNEL_ID,
            (uint8)IPC_E_PARAM_ERROR);
    }
    else if(Ipc_InstanceStatus[InstanceId] != IPC_INSTANCE_OPEN)
    {
        RetVal = IPC_E_CHANNEL_NOT_OPEN;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_CLOSECHANNEL_ID,
            (uint8)IPC_E_CHANNEL_NOT_OPEN);
    }
    return RetVal;
}
/** 
 * @NO{S01E29C01U}
 * @ASIL{D}
 * @brief check the input parameter of open channel api
 *
 * @param[in] ChanId: channel id
 * @retval E_OK: param is legal
 * @retval E_NOT_OK: Driver state is error
 * @retval IPC_E_PARAM_ERROR: parameter illegal 
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static Std_ReturnType Ipc_CheckInstanceParam(uint32 InstanceId)
{
    //TODO:Check param
    Std_ReturnType RetVal = E_OK;
    if(Ipc_CheckInstanceChanId(InstanceId, 0) != E_OK)
    {
        RetVal = IPC_E_PARAM_ERROR;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_CHECKSTATE_ID,
            (uint8)IPC_E_PARAM_ERROR);
    }
    else if(Ipc_InstanceStatus[InstanceId] != IPC_INSTANCE_CLOSE)
    {
        RetVal = IPC_E_CHANNEL_NOT_CLOSE;
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_CHECKSTATE_ID,
            (uint8)IPC_E_CHANNEL_NOT_CLOSE);
    }
    return RetVal;
}
#endif
/*======================================================================================================================
 *                                                FUNCTION DEFINITIONS
======================================================================================================================*/
/** 
 * @NO{S01E29C01I}
 * @ASIL{D}
 * @brief Ipc Init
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
void Ipc_Init(Ipc_InstanceConfigType *ConfigPtr, uint32 InstanceId)
{
    Std_ReturnType RetVal = E_OK;
    Ipc_ShmChannelType *Channel;
    if(ConfigPtr->Ipc_InstanceId == InstanceId &&(InstanceId < IPC_MAX_INSTANCE_NUM))
    {
        Channel = Ipc_InstanceChanPtrArray[InstanceId];

#if(STD_ON == IPC_DEV_ERROR_DETECT)
        if (IPC_INSTANCE_UNINIT == Ipc_InstanceStatus[InstanceId])
#endif
        {
            if(RetVal == E_OK)
            {
                RetVal = Ipc_Lld_Init(ConfigPtr, InstanceId, Channel);
                if(RetVal == E_OK)
                {
                    Ipc_InstanceCfgArray[InstanceId] = ConfigPtr;
                    Ipc_InstanceStatus[InstanceId] = IPC_INSTANCE_INIT;
                }                
            }
        }
#if(STD_ON == IPC_DEV_ERROR_DETECT)
        else
        {
            //TODO:初始化失败报错
            (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_INIT_ID,
            (uint8)IPC_E_PARAM_ERROR);
        }
#endif
    }

#if(STD_ON == IPC_DEV_ERROR_DETECT)
    else
    {
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_INIT_ID,
            (uint8)IPC_E_DRIVER_INITTED);
    }
#endif
    return;
}
/** 
 * @NO{S01E29C01I}
 * @ASIL{D}
 * @brief Ipc Deinit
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void Ipc_DeInit(uint32 InstanceId)
{
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    if (IPC_INSTANCE_INIT == Ipc_InstanceStatus[InstanceId])
#endif
    {
        Ipc_Lld_DeInit(InstanceId);
        Ipc_InstanceStatus[InstanceId] = IPC_INSTANCE_UNINIT;
    }
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    else
    {
        (void)Det_ReportError(
            (uint16)IPC_MODULE_ID,
            (uint8)IPC_INSTANCE_ID,
            (uint8)IPC_DEINIT_ID,
            (uint8)IPC_E_DRIVER_NOT_INIT);
    }
#endif
}
#if defined(IPC_VERSION_INFO_API)&&(STD_ON == IPC_VERSION_INFO_API)
/** 
 * @NO{S01E29C01I}
 * @ASIL{D}
 * @brief Get version info
 *
 * @param[out] versioninfo: the pointer to Version Info
 * @return None
 * @data_read versioninfo: Version Info
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_GetVersionInfo
(
    Std_VersionInfoType * versioninfo
)
{
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    if (NULL_PTR == versioninfo)
    {
        (void)Det_ReportError((uint16)IPC_MODULE_ID, (uint8)IPC_INSTANCE_ID, (uint8)IPC_GETVERSIONINFO_ID, (uint8)IPC_E_PARAM_ERROR);
    }
    else
#endif /* STD_ON == IPC_DEV_ERROR_DETECT */
    {
        versioninfo->moduleID           = (uint16)IPC_MODULE_ID;
        versioninfo->vendorID           = (uint16)IPC_VENDOR_ID;
        versioninfo->sw_major_version   = (uint8)IPC_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version   = (uint8)IPC_SW_MINOR_VERSION;
        versioninfo->sw_patch_version   = (uint8)IPC_SW_PATCH_VERSION;
    }
}
#endif /* (STD_ON == IPC_VERSION_INFO_API) */


/** 
 * @NO{S01E29C01I}
 * @ASIL{D}
 * @brief check whether remote core is ready
 *
 * @param[in] InstanceId: Instance id
 * @retval E_OK: remote core is ready
 * @retval IPC_E_PARAM_ERROR: param illegal
 * @retval IPC_E_DRIVER_NOT_INIT: Driver is not init
 * @retval IPC_E_INSTANCE_NOT_READY_ERROR: remote core is Not ready
 * @retval IPC_E_CHANNEL_NOT_OPEN: Instance is not open
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_CheckRemoteCoreReady(uint32 InstanceId)
{
//TODO:1,Check Driver Init 2,call lld
    Std_ReturnType RetVal = E_NOT_OK;
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    RetVal = Ipc_CheckCheckReadyParam(InstanceId);
    if (E_OK == RetVal)
#endif
    {
        RetVal = Ipc_Lld_CheckRemoteStatus(InstanceId);
        if(RetVal != E_OK)
        {
            RetVal = Ipc_TranslateErrorCode(RetVal);
        }
    }
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    else
    {
    }
#endif
    return RetVal;
}


/** 
 * @NO{S01E29C01I}
 * @ASIL{D}
 * @brief Acquire buf before sending data
 *
 * @param[in] InstanceId: Instance id
 * @param[in] ChanId: channel id
 * @param[in] Size: The buf size that the user needs to apply for 
 * @param[out] Buf: pointer to the memory which will be used to store the address of buf
 * that have been applied for
 * @retval E_OK: Acquire success
 * @retval E_NOT_OK: Acquire fail
 * @retval IPC_E_PARAM_ERROR: param is illegal
 * @retval IPC_E_DRIVER_NOT_INIT: Driver is not init
 * @retval IPC_E_CHANNEL_NOT_OPEN: Instance is not open
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_GetFreeBuffs
(
    uint32 InstanceId,
    uint32 ChanId,
    uint32 Size,
    uint8 **Buf
)
{
    Std_ReturnType RetVal = E_OK;
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    RetVal = Ipc_CheckGetFreeBufParam(InstanceId, ChanId, Size, Buf);
    if (E_OK == RetVal)
#endif
    {
        RetVal = Ipc_Lld_GetFreeBuffs(InstanceId, ChanId, Size, Buf);
        if(RetVal != E_OK)
        {
            RetVal = Ipc_TranslateErrorCode(RetVal);
        }
    }
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    else
    {

    }
#endif
    return RetVal;
}

/** 
 * @NO{S01E29C01I}
 * @ASIL{D}
 * @brief: send message
 *
 * @param[in] InstanceId: Instance id
 * @param[in] ChanId: channel id
 * @param[in] Size: the size of buf to be sent
 * @param[in] Buf: the pointer to the memory that contains the buf to be sent
 * @param[in] Timeout: timeout(us)
 * @retval E_OK: success
 * @retval IPC_E_PARAM_ERROR: param is illegal
 * @retval IPC_E_DRIVER_NOT_INIT: Driver is not init
 * @retval IPC_E_CHANNEL_NOT_OPEN: Instance is not open
 * @retval IPC_E_TIMEOUT_ERROR: send timeout
 * @retval IPC_E_NO_MEMORY_ERROR: no memory to send buf
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_SendMsg
(
    uint32 InstanceId,
    uint32 ChanId,
    uint32 Size,
    uint8 *Buf,
    uint32 Timeout
)
{
    Std_ReturnType RetVal = E_OK;
    #if(STD_ON == IPC_DEV_ERROR_DETECT)
    RetVal = Ipc_CheckSendMsgParam(InstanceId, ChanId, Size, Buf);
    if (E_OK == RetVal)
#endif
    {
        RetVal = Ipc_Lld_SendMsg(InstanceId, ChanId, Size, Buf, Timeout);
        if(RetVal != E_OK)
        {
            RetVal = Ipc_TranslateErrorCode(RetVal);
        }
    }
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    else
    {

    }
#endif
    return RetVal;
}
/** 
 * @NO{S01E29C01I}
 * @ASIL{D}
 * @brief: release remote buf when recv done
 *
 * @param[in] InstanceId: Instance id
 * @param[in] ChanId: channel id
 * @param[in] *Buf: pointer to the memory that will be released
 * @retval E_OK: success
 * @retval IPC_E_PARAM_ERROR: param is illegal
 * @retval IPC_E_DRIVER_NOT_INIT: Driver is not init
 * @retval IPC_E_CHANNEL_NOT_OPEN: Instance is not open
 * @retval IPC_E_NO_MEMORY_ERROR: no memory to release buf
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_FreeRemoteBuffs(uint32 InstanceId, uint32 ChanId, const void *Buf)
{
    Std_ReturnType RetVal = E_OK;
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    RetVal = Ipc_CheckFreeBufParam(InstanceId, ChanId, (uint8 *)Buf);
    if (E_OK == RetVal)
#endif
    {
        RetVal = Ipc_Lld_FreeBuffs(InstanceId, ChanId, Buf);
        if(RetVal != E_OK)
        {
            RetVal = Ipc_TranslateErrorCode(RetVal);
        }
    }
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    else
    {

    }
#endif
    return RetVal;
}
/** 
 * @NO{S01E29C01I}
 * @ASIL{D}
 * @brief: poll message If the Instance does not receive data using interrupts
 *
 * @param[in] InstanceId: Instance id
 * @retval E_OK: success
 * @retval IPC_E_PARAM_ERROR: param is illegal
 * @retval IPC_E_DRIVER_NOT_INIT: Driver is not init
 * @retval IPC_E_CHANNEL_NOT_OPEN: Instance is not open
 * @retval IPC_E_NO_DATA_TO_RECEIVE_ERROR: No data to be recvived
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
Std_ReturnType Ipc_PollMsg
(
    uint32 InstanceId
)
{
    Std_ReturnType RetVal = E_OK;
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    RetVal = Ipc_CheckReceiveMsgParam(InstanceId);
    if (E_OK == RetVal)
#endif
    {
        if(Ipc_InstanceCfgArray[InstanceId]->HwInfo.RecvIrqUsed == FALSE)
        {
            RetVal = Ipc_Lld_PollMsg(InstanceId);
            if(RetVal != E_OK)
            {
                RetVal = Ipc_TranslateErrorCode(RetVal);
            }
        }
        else
        {
            RetVal = E_NOT_OK;
        }
    }
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    else
    {

    }
#endif
    return RetVal;
}
/** 
 * @NO{S01E29C01I}
 * @ASIL{D}
 * @brief Open a Instance pointed to by ID 
 *
 * @param[in] InstanceId: Instance ID
 * @retval E_OK: Success
 * @retval IPC_E_DRIVER_NOT_INIT: Driver is not init
 * @retval IPC_E_CHANNEL_NOT_CLOSE: Instance has been opened
 * @retval IPC_E_PARAM_ERROR: param is illegal
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_OpenInstance(uint32 InstanceId)
{
    Std_ReturnType RetVal = E_OK;
    #if(STD_ON == IPC_DEV_ERROR_DETECT)
    RetVal = Ipc_CheckOpenInstanceParam(InstanceId);
    if (E_OK == RetVal)
#endif
    {
        Ipc_InstanceStatus[InstanceId] = IPC_INSTANCE_OPEN;
        Ipc_Lld_OpenInstance(InstanceId);
    }
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    else
    {

    }
#endif
    return RetVal;
}
/** 
 * @NO{S01E29C01I}
 * @ASIL{D}
 * @brief close a Instance pointed to by ID 
 *
 * @param[in] InstanceId:  Instance ID
 * @retval E_OK: Success
 * @retval IPC_E_DRIVER_NOT_INIT: Driver is not init
 * @retval IPC_E_CHANNEL_NOT_OPEN: Instance has been closed
 * @retval IPC_E_PARAM_ERROR: param is illegal
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Std_ReturnType Ipc_CloseInstance(uint32 InstanceId)
{
    Std_ReturnType RetVal = E_OK;
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    RetVal = Ipc_CheckCloseInstanceParam(InstanceId);
    if (E_OK == RetVal)
#endif
    {
        Ipc_InstanceStatus[InstanceId] = IPC_INSTANCE_CLOSE;
        Ipc_Lld_CloseInstance(InstanceId);
    }
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    else
    {
    }
#endif
    return RetVal;
}

/** 
 * @NO{S01E29C01I}
 * @ASIL{D}
 * @brief: Check Instance state
 *
 * @param[in] InstanceId: Instance id
 * @retval E_OK: success
 * @retval IPC_E_DEVICE_BUSY: Instance is busy
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
Std_ReturnType Ipc_CheckInstanceState(uint32 InstanceId)
{
    Std_ReturnType RetVal = E_NOT_OK;

#if(STD_ON == IPC_DEV_ERROR_DETECT)
    RetVal = Ipc_CheckInstanceParam(InstanceId);
    if (E_OK == RetVal)
#else
    if(InstanceId != IPC_INVALID_INSTANCE)
#endif
    {
        RetVal = Ipc_Lld_CheckInstanceState(InstanceId);
        if(RetVal != E_OK)
        {
            RetVal = Ipc_TranslateErrorCode(RetVal);
        }
    }
#if(STD_ON == IPC_DEV_ERROR_DETECT)
    else
    {

    }
#endif
    return RetVal;    
}
