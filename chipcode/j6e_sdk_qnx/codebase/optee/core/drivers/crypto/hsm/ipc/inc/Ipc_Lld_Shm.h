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
 * @file Ipc_Lld_shm.h
 *
 * @NO{S01E29C02}
 * @ASIL{D}
 * @brief For MCU Code Style
 */

#ifndef IPC_LLD_SHM_H
#define IPC_LLD_SHM_H

/*======================================================================================================================
 *                                                   INCLUDE FILES
======================================================================================================================*/
#include "Std_Types.h"
#include "Ipc_Types.h"
#ifdef __cplusplus
extern "C"
{
#endif

/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define IPC_LLD_SHM_VENDOR_ID                (66U)
#define IPC_LLD_SHM_MODULE_ID                (255U)
#define IPC_LLD_SHM_SW_MAJOR_VERSION         (1U)
#define IPC_LLD_SHM_SW_MINOR_VERSION         (0U)
#define IPC_LLD_SHM_SW_PATCH_VERSION         (0U)

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/

/* Check if current file and Ipc Lld Shm header file are of the same vendor */
#if (IPC_TYPES_VENDOR_ID != IPC_LLD_SHM_VENDOR_ID)
     #error "Ipc_Lld.h and Ipc_Lld_Shm.h have different vendor ids"
#endif

/* Check if current file and Ipc Lld header file are of the same Software version */
#if ((IPC_TYPES_SW_MAJOR_VERSION != IPC_LLD_SHM_SW_MAJOR_VERSION) || \
     (IPC_TYPES_SW_MINOR_VERSION != IPC_LLD_SHM_SW_MINOR_VERSION) || \
     (IPC_TYPES_SW_PATCH_VERSION != IPC_LLD_SHM_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Ipc_Lld.h and Ipc_Lld_Shm.h are different"
#endif
/*======================================================================================================================
 *                                                       MACROS
======================================================================================================================*/
/**
 * @def IPC_SOFTIRQ_BUDGET
 *
 * @NO{S01E29C02}
 * @brief  softirq work budget used to prevent CPU starvation
 */
#define IPC_SOFTIRQ_BUDGET 128
/**
 * @def IPC_SHM_INSTANCE_DISABLED
 *
 * @NO{S01E29C02}
 * @brief  Instance disabled
 */
#define IPC_SHM_INSTANCE_DISABLED   0
/**
 * @def IPC_SHM_INSTANCE_ENABLED
 *
 * @NO{S01E29C02}
 * @brief  Instance enabled
 */
#define IPC_SHM_INSTANCE_ENABLED    1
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
void Ipc_Lld_ShmFree(uint32 InstanceIdx);

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief acquire buf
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
void *Ipc_Lld_ShmGetFreeBuf(const uint32 Instance, uint32 ChanId, uint32 Size);
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief release buf
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel id
 * @param[in] *Buf: pointer to the memory that will be released
 * @return 0 on success, -1 otherwise
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_ShmFreeBuf(const uint32 Instance, uint32 ChanId, const void *Buf);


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
void Ipc_Lld_ShmTriggerIrq(const uint32 Instance);
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief send data
 *
 * @param[in] Instance: Instance id
 * @param[in] ChanId: channel id
 * @param[in] *Buf: pointer to the memory that stores data to be sent
 * @param[in] Size: the size of data to be sent
 * @return 0 on success, err code otherwise
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_ShmTx(const uint32 Instance, uint32 ChanId, void *Buf, uint32 Size);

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
Std_ReturnType Ipc_Lld_ShmRecv
(
    const uint32 Instance
);

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Init share memory 
 *
 * @param[in] Instance: Instance id
 * @param[in] *cfg: config data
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
);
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
Std_ReturnType Ipc_Lld_ShmIsRemoteReady(const uint32 Instance);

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
void Ipc_Lld_ShmSetReady(uint32 InstanceId);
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
void Ipc_Lld_ShmSetClear(uint32 InstanceId);

boolean Ipc_Lld_InstanceIsAsync(uint32 InstanceId);
#ifdef __cplusplus
}
#endif

#endif  /* #ifndef IPC_LLD_SHM_H_ */