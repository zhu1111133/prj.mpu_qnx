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
 * @file Ipc_Lld_Queue.h
 *
 * @NO{S01E29C02}
 * @ASIL{D}
 * @brief ipc queue driver
 */

#ifndef IPC_LLD_QUEUE_H
#define IPC_LLD_QUEUE_H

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
#define IPC_LLD_QUEUE_VENDOR_ID                         (66U)
#define IPC_LLD_QUEUE_MODULE_ID                         (255U)
#define IPC_LLD_QUEUE_AR_RELEASE_MAJOR_VERSION          (4U)
#define IPC_LLD_QUEUE_AR_RELEASE_MINOR_VERSION          (4U)
#define IPC_LLD_QUEUE_SW_MAJOR_VERSION                  (1U)
#define IPC_LLD_QUEUE_SW_MINOR_VERSION                  (0U)
#define IPC_LLD_QUEUE_SW_PATCH_VERSION                  (0U)

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/
#if ((IPC_LLD_QUEUE_AR_RELEASE_MAJOR_VERSION != STD_TYPES_AR_RELEASE_MAJOR_VERSION))
    #error "AutoSar Version Numbers of Ipc_Lld_Queue.h and StandardTypes.h are different"
#endif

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
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief removes element from queue 
 *
 * @param[in] *Queue: Queue pointer
 * @param[out] *Buf: pointer where to copy the removed element
 * @return 0 on success, error code otherwise
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_QueuePop(Ipc_QueueType *Queue, void *Buf);

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief pushes element into the queue
 *
 * @param[in] *Queue: Queue pointer
 * @param[in] *Buf: pointer to element to be pushed into the queue
 * @return 0 on success, error code otherwise
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_QueuePush(Ipc_QueueType *Queue, const void *Buf);

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief initializes Queue and maps push/pop rings in memory 
 *
 * @param[in] *Queue: Queue pointer
 * @param[in] BufHandlerNum: number of elements in queue
 * @param[in] BufHandlerSize: element size in bytes (8-byte multiple)
 * @param[in] LocalRingAddr: local addr where to map the push buffer ring
 * @param[in] RemoteRingAddr: remote addr where to map the pop buffer ring
 * @return 0 on success, error code otherwise
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
Std_ReturnType Ipc_Lld_QueueInit(Ipc_QueueType *Queue,
           uint16 BufHandlerNum, uint16 BufHandlerSize, boolean ReInit,
           uint32 LocalRingAddr, uint32 RemoteRingAddr);


#ifdef __cplusplus
}
#endif
#endif  /* #ifndef IPC_QUEUE_H_ */
