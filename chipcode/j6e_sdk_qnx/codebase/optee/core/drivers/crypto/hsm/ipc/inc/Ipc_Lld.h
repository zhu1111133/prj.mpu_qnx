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
 * @file Ipc_Lld.h
 *
 * @NO{S01E29C02}
 * @ASIL{D}
 * @brief ipc low level driver header
 */

#ifndef IPC_LLD_H_
#define IPC_LLD_H_

/*======================================================================================================================
 *                                                   INCLUDE FILES
======================================================================================================================*/
#include "Ipc_Types.h"
#ifdef __cplusplus
extern "C"
{
#endif

/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define IPC_LLD_VENDOR_ID                (66U)
#define IPC_LLD_MODULE_ID                (255U)
#define IPC_LLD_SW_MAJOR_VERSION         (1U)
#define IPC_LLD_SW_MINOR_VERSION         (0U)
#define IPC_LLD_SW_PATCH_VERSION         (0U)

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/

/*======================================================================================================================
 *                                                       MACROS
======================================================================================================================*/

/*======================================================================================================================
 *                                        TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/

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
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief init iPC Low level driver
 *
 * @param[in] ConfigPtr: the pointer to the device configuration parameter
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
);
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
Std_ReturnType Ipc_Lld_DeInit(uint32 InstanceId);

/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief check remote status
 * @param[in] InstanceId: Instance Id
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
Std_ReturnType Ipc_Lld_CheckRemoteStatus(uint32 InstanceId);


/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief Acquire buf before sending data
 *
 * @param[in] InstanceId: Instance Id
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
    uint32 InstanceId,
    uint32 ChanId,
    uint32 Size,
    uint8 **Buf
);

/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief: send message
 *
 * @param[in] InstanceId: Instance Id
 * @param[in] ChanId: channel id
 * @param[in] Size: the size of buf to be sent
 * @param[in] Buf: the pointer to the memory that contains the data to be sent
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
    uint32 InstanceId,
    uint32 ChanId,
    uint32 Size,
    uint8 *Buf,
    uint32 Timeout
);
/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief: release buf when send fail
 *
 * @param[in] InstanceId: Instance Id
 * @param[in] ChanId: channel id
 * @param[in] *Buf: pointer to the memory that will be released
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
    uint32 InstanceId,
    uint32 ChanId,
    const void *Buf
);
/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief: poll message If the channel does not receive data using interrupts
 *
 * @param[in] InstanceId: Instance Id
 * @retval E_OK: success
 * @retval E_NOT_OK: no data to be received
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_PollMsg
(
    uint32 InstanceId
);
/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief: open channel
 *
 * @param[in] InstanceId: Instance Id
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
void Ipc_Lld_OpenInstance(uint32 InstanceId);
/** 
 * @NO{S01E29C02I}
 * @ASIL{D}
 * @brief: close channel
 *
 * @param[in] InstanceId: Instance Id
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
void Ipc_Lld_CloseInstance(uint32 InstanceId);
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
Std_ReturnType Ipc_Lld_CheckInstanceState(uint32 InstanceId);
#ifdef __cplusplus
}
#endif

#endif  /* #ifndef IPC_LLD_H_ */
