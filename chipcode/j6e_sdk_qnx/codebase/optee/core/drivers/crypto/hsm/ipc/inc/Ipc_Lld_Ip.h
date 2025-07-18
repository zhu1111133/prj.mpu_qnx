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
 * @file Ipc_Lld_Ip.h
 *
 * @NO{S01E29C02}
 * @ASIL{D}
 * @brief Ipc low level driver
 */

#ifndef IPC_LLD_IP_H
#define IPC_LLD_IP_H

/*======================================================================================================================
 *                                                   INCLUDE FILES
======================================================================================================================*/
#include "Std_Types.h"
#include "Ipc_Lld_Shm.h"
#ifdef __cplusplus
extern "C"
{
#endif

/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define IPC_LLD_IP_VENDOR_ID                (66U)
#define IPC_LLD_IP_MODULE_ID                (255U)
#define IPC_LLD_IP_SW_MAJOR_VERSION         (1U)
#define IPC_LLD_IP_SW_MINOR_VERSION         (0U)
#define IPC_LLD_IP_SW_PATCH_VERSION         (0U)

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/


/* Check if current file and Ipc Lld Ip header file are of the same vendor */
#if (IPC_LLD_SHM_VENDOR_ID != IPC_LLD_IP_VENDOR_ID)
     #error "Ipc_Lld_Shm.h and Ipc_Lld_Ip.h have different vendor ids"
#endif

/* Check if current file and Ipc Lld Ip header file are of the same Software version */
#if ((IPC_LLD_SHM_SW_MAJOR_VERSION != IPC_LLD_IP_SW_MAJOR_VERSION) || \
     (IPC_LLD_SHM_SW_MINOR_VERSION != IPC_LLD_IP_SW_MINOR_VERSION) || \
     (IPC_LLD_SHM_SW_PATCH_VERSION != IPC_LLD_IP_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Ipc_Lld_Shm.h and Ipc_Lld_Ip.h are different"
#endif
/*======================================================================================================================
 *                                                       MACROS
======================================================================================================================*/
/**
 * @def __I
 *
 * @NO{S01E29C02}
 * @brief  Used to define register read/write directions
 */
#define __I volatile const /*Read only*/
/**
 * @def __O
 *
 * @NO{S01E29C02}
 * @brief  Used to define register read/write directions
 */
#define __O volatile /*Write only*/
/**
 * @def __IO
 *
 * @NO{S01E29C02}
 * @brief  Used to define register read/write directions
 */
#define __IO volatile /*Read & Write only*/
/*======================================================================================================================
 *                                        TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/
/**
 * @struct Ipc_MailboxRegMap
 *
 * @NO{S01E29C02}
 * @brief  mailbox register map
 */
typedef struct {
    __IO uint32 Source;/**< the source channel id of this job */
    __O  uint32 Dest;/**< the source channel id of this job */
    __O  uint32 Dclear;/**< the source channel id of this job */
    __I  uint32 Dstatus;/**< the source channel id of this job */
    __IO uint32 Mode;/**< the source channel id of this job */
    __O  uint32 Mset;/**< the source channel id of this job */
    __O  uint32 Mclear;/**< the source channel id of this job */
    __I  uint32 Mstatus;/**< the source channel id of this job */
    __IO uint32 Send;/**< the source channel id of this job */
    __IO uint32 DR[7];/**< the source channel id of this job */
} Ipc_MailboxRegMap;
/**
 * @struct Ipc_InterruptRegMap
 *
 * @NO{S01E29C02}
 * @brief  interrupt register map
 */
typedef struct {
    __I  uint32 MIS;/**< Masked Interrupt status reg */
    __I  uint32 RIS;/**< Raw Interrupt status reg */
} Ipc_InterruptRegMap;
/**
 * @struct Ipc_RegMap
 *
 * @NO{S01E29C02}
 * @brief  ipc register map.
 */
typedef struct {
    Ipc_MailboxRegMap Ipc_MailboxReg[32];/**< configuration register */
    Ipc_InterruptRegMap Ipc_InterruptReg[32];/**<  Interrupt register */
    __I  uint32 CFGSTAT;/*Configuration Status Register*/
    uint32 Reserved0[383];/**< Reserved */
    __IO uint32 TCR;/*Integration Test Control Register*/
    __IO uint32 TOR;/*Integration Test Output Register*/
    uint32 Reserved1[54];/**< Reserved */
    __I  uint32 PeriphID0;/**< Peripheral Identification Register 0 */
    __I  uint32 PeriphID1;/**< Peripheral Identification Register 1 */
    __I  uint32 PeriphID2;/**< Peripheral Identification Register 2 */
    __I  uint32 PeriphID3;/**< Peripheral Identification Register 3 */
    __I  uint32 PCellID0;/**< PrimeCell Identification Registers 0 */
    __I  uint32 PCellID1;/**< PrimeCell Identification Registers 1 */
    __I  uint32 PCellID2;/**< PrimeCell Identification Registers 2 */
    __I  uint32 PCellID3;/**< PrimeCell Identification Registers 3 */
} Ipc_RegMap;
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
 * @brief free hw resources
 *
 * @param[in] Instance: Instance Id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_HwFree(Ipc_HwInfoType *HwInfo);

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief disable notifications from remote
 *
 * @param[in] Instance: Instance Id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_HwIrqDisable(Ipc_HwInfoType *HwInfo);
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief send ack
 *
 * @param[in] Instance: Instance Id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_HwSendAck(Ipc_HwInfoType *HwInfo);
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief notify remote that data is available
 *
 * @param[in] Instance: Instance Id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_HwIrqNotify(Ipc_HwInfoType *HwInfo);

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief close mailbox
 *
 * @param[in] Instance: Instance Id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_HwOpenMailbox(Ipc_HwInfoType *HwInfo);
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief close mailbox
 *
 * @param[in] Instance: Instance Id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_HwCloseMailbox(Ipc_HwInfoType *HwInfo);
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief close mailbox
 *
 * @param[in] Instance: Instance Id
 * @param[in] ChanIndex: Channel Id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_HwGetIrqMailbox(const uint32 BaseAddress, uint8 IrqId, uint32 *IrqMbox);
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief clear mbox irq
 *
 * @param[in] Instance: Instance Id
 * @param[in] IrqMbox: Mbox Id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_HwClearMboxIrq(const uint32 BaseAddress, uint8 IrqMbox);
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief check whether Mbox is right
 *
 * @param[in] Instance: Instance Id
 * @retval TRUE: Mbox is right
 * @retval FALSE: Mbox is wrong
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
boolean Ipc_Lld_HwMboxIsRight(Ipc_HwInfoType *HwInfo);
#ifdef __cplusplus
}
#endif

#endif  /* #ifndef IPC_LLD_IP_H */

