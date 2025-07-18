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
 * @file Ipc.h
 *
 * @NO{S01E29C01}
 * @ASIL{D}
 * @brief For MCU Code Style
 */

#ifndef IPC_H_
#define IPC_H_

/*======================================================================================================================
 *                                                   INCLUDE FILES
======================================================================================================================*/
#include "Std_Types.h"
#include "Ipc_Lld.h"
#include "Ipc_Cfg.h"
#ifdef __cplusplus
extern "C"
{
#endif

/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define IPC_VENDOR_ID                (66U)
#define IPC_MODULE_ID                (255U)
#define IPC_SW_MAJOR_VERSION         (1U)
#define IPC_SW_MINOR_VERSION         (0U)
#define IPC_SW_PATCH_VERSION         (0U)

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/
/* Check if current file and Ipc lld header file are of the same vendor */
#if (IPC_VENDOR_ID != IPC_VENDOR_ID_CFG)
     #error "IPC.h and IPC_Lld.h have different vendor ids"
#endif

/* Check if current file and Ipc lld header file are of the same Software version */
#if ((IPC_SW_MAJOR_VERSION != IPC_SW_MAJOR_VERSION_CFG) || \
     (IPC_SW_MINOR_VERSION != IPC_SW_MINOR_VERSION_CFG) || \
     (IPC_SW_PATCH_VERSION != IPC_SW_PATCH_VERSION_CFG)    \
    )
    #error "Software Version Numbers of IPC.h and Ipc_Lld.h are different"
#endif


/*======================================================================================================================
 *                                                       MACROS
======================================================================================================================*/
/**
 * @def IPC_INSTANCE_ID
 *
 * @NO{S01E29C01}
 * @brief  driver instance id
 */
#define IPC_INSTANCE_ID ((uint8)0x0u)
/**
 * @def IPC_E_DRIVER_NOT_INIT
 *
 * @NO{S01E29C01}
 * @brief  driver is not init.
 */
#define IPC_E_DRIVER_NOT_INIT   ((uint8)0x2u)
/**
 * @def IPC_E_PARAM_ERROR
 *
 * @NO{S01E29C01}
 * @brief  param is error.
 */
#define IPC_E_PARAM_ERROR   ((uint8)0x3u)

/**
 * @def IPC_E_DRIVER_INITTED
 *
 * @NO{S01E29C01}
 * @brief  The driver has been initialized
 */
#define IPC_E_DRIVER_INITTED   ((uint8)0x4u)
/**
 * @def IPC_E_CHANNEL_NOT_OPEN
 *
 * @NO{S01E29C01}
 * @brief  The channel is not opened
 */
#define IPC_E_CHANNEL_NOT_OPEN   ((uint8)0x5u)
/**
 * @def IPC_E_CHANNEL_NOT_CLOSE
 *
 * @NO{S01E29C01}
 * @brief  The channel is not closed
 */
#define IPC_E_CHANNEL_NOT_CLOSE   ((uint8)0x6u)
/**
 * @def IPC_E_NO_BUF_ERROR
 *
 * @NO{S01E29C01}
 * @brief  no buf to use or no buf need to read
 */
#define IPC_E_NO_BUF_ERROR   ((uint8)0x7u)
/**
 * @def IPC_E_NO_MEMORY_ERROR
 *
 * @NO{S01E29C01}
 * @brief  no memory to use in init, tx, releasebuf service
 */
#define IPC_E_NO_MEMORY_ERROR   ((uint8)0x8u)
/**
 * @def IPC_E_INSTANCE_NOT_READY_ERROR
 *
 * @NO{S01E29C01}
 * @brief  Instance is not ready
 */
#define IPC_E_INSTANCE_NOT_READY_ERROR   ((uint8)0x9u)
/**
 * @def IPC_E_NO_DATA_TO_RECEIVE_ERROR
 *
 * @NO{S01E29C01}
 * @brief  there is no data to be received
 */
#define IPC_E_NO_DATA_TO_RECEIVE_ERROR   ((uint8)0xAu)
/**
 * @def IPC_E_TIMEOUT_ERROR
 *
 * @NO{S01E29C01}
 * @brief  Timeout error
 */
#define IPC_E_TIMEOUT_ERROR   ((uint8)0xBu)
/**
 * @def IPC_E_DEVICE_BUSY
 *
 * @NO{S01E29C01}
 * @brief  device busy when send data
 */
#define IPC_E_DEVICE_BUSY   ((uint8)0xCu)
/**
 * @def IPC_E_MDMA_BUSY
 *
 * @NO{S01E29C01}
 * @brief  mdma busy when get resource
 */
#define IPC_E_MDMA_BUSY   ((uint8)0xDu)
/**
 * @def IPC_INIT_ID
 *
 * @NO{S01E29C01}
 * @brief  init service id
 */
#define IPC_INIT_ID   ((uint8)0x0u)
/**
 * @def IPC_DEINIT_ID
 *
 * @NO{S01E29C01}
 * @brief  deinit service id
 */
#define IPC_DEINIT_ID   ((uint8)0x1u)

/**
 * @def IPC_GETVERSIONINFO_ID
 *
 * @NO{S01E29C01}
 * @brief  get versioninfo service id
 */
#define IPC_GETVERSIONINFO_ID   ((uint8)0x2u)
/**
 * @def IPC_CHECKREMOTEISREADY_ID
 *
 * @NO{S01E29C01}
 * @brief  check remote service id
 */
#define IPC_CHECKREMOTEISREADY_ID   ((uint8)0x3u)
/**
 * @def IPC_ACQUIREBUF_ID
 *
 * @NO{S01E29C01}
 * @brief  acquire buf service id
 */
#define IPC_ACQUIREBUF_ID   ((uint8)0x4u)
/**
 * @def IPC_SENDMSG_ID
 *
 * @NO{S01E29C01}
 * @brief  send msg service id
 */
#define IPC_SENDMSG_ID   ((uint8)0x5u)
/**
 * @def IPC_RELEASEBUF_ID
 *
 * @NO{S01E29C01}
 * @brief  release buf service id
 */
#define IPC_RELEASEBUF_ID   ((uint8)0x6u)
/**
 * @def IPC_RECEIVEMSG_ID
 *
 * @NO{S01E29C01}
 * @brief  receive msg service id
 */
#define IPC_RECEIVEMSG_ID   ((uint8)0x7u)
/**
 * @def IPC_OPENCHANNEL_ID
 *
 * @NO{S01E29C01}
 * @brief  open channel service id
 */
#define IPC_OPENCHANNEL_ID   ((uint8)0x8u)
/**
 * @def IPC_CLOSECHANNEL_ID
 *
 * @NO{S01E29C01}
 * @brief  open channel service id
 */
#define IPC_CLOSECHANNEL_ID   ((uint8)0x9u)
/**
 * @def IPC_CHECKSTATE_ID
 *
 * @NO{S01E29C01}
 * @brief  Check Instance State service id
 */
#define IPC_CHECKSTATE_ID   ((uint8)0xAu)
/*======================================================================================================================
 *                                        TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/

/**
 * @struct Ipc_ConfigType
 *
 * @NO{S01E29C01}
 * @brief  the configuration of ipc.
 */
typedef struct 
{
    uint32 Ipc_InstanceNum;/**< the num of Instance */
    Ipc_InstanceConfigType *Ipc_InstanceConfigPtr;/**< the configuration pointer of the Instance */
} Ipc_ConfigType;
/**
 * @enum Ipc_ChannelStatusType
 *
 * @NO{S01E29C01}
 * @brief Channel status
 */
typedef enum {
    IPC_INSTANCE_UNINIT = 0u,
    IPC_INSTANCE_INIT,
    IPC_INSTANCE_CLOSE,/**< channel is closed */
    IPC_INSTANCE_OPEN,/**< channel is open */
 }Ipc_InstanceStatusType;

/*======================================================================================================================
 *                                                 GLOBAL CONSTANTS
======================================================================================================================*/

/*======================================================================================================================
 *                                                 GLOBAL VARIABLES
======================================================================================================================*/

/*======================================================================================================================
 *                                                FUNCTION DEFINITIONS
======================================================================================================================*/
/** 
 * @NO{S01E29C01I}
 * @ASIL{D}
 * @brief Ipc Init
 *
 * @param[in] ConfigPtr: the pointer to the device configuration parameter
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Init(Ipc_InstanceConfigType *pConfigPtr, uint32 InstanceId);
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
void Ipc_DeInit(uint32 InstanceId);
#if defined(IPC_VERSION_INFO_API)&&(STD_ON == IPC_VERSION_INFO_API)
/** 
 * @NO{S01E29C01I}
 * @ASIL{D}
 * @brief Get version info
 *
 * @param[out] Versioninfo: the pointer to Version Info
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
    Std_VersionInfoType * Versioninfo
);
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
Std_ReturnType Ipc_CheckRemoteCoreReady(uint32 InstanceId);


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
);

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
);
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
Std_ReturnType Ipc_FreeRemoteBuffs(uint32 InstanceId, uint32 ChanId, const void *Buf);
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
Std_ReturnType Ipc_PollMsg
(
    uint32 InstanceId
);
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
Std_ReturnType Ipc_OpenInstance(uint32 InstanceId);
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
Std_ReturnType Ipc_CloseInstance(uint32 InstanceId);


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
Std_ReturnType Ipc_CheckInstanceState(uint32 InstanceId);
void Ipc_Irq(uint8 IpcHwId, uint8 IrqId);
#ifdef __cplusplus
}
#endif

#endif  /* #ifndef IPC_H_ */









