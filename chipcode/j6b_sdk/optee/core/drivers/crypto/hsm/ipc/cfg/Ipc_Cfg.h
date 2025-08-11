/*======================================================================================================================
 *  Copyright (C) Horizon Robotics (2023)
 *
 *  All Rights Reserved.
 *
 *  This program contains proprietary information belonging to Horizon Robotics. Passing on and copying of this 
 *  document, use and communication of its contents is not permitted without prior written authorization.
========================================================================================================================
 *  Project              : J6
 *  Platform             : CORTEXR
 *  Peripheral           : ModuleName
 *  Dependencies         : MCU
 *
 *  SW Version           :
 *  Build Version        : 
 *  Author               : 
 *  Vendor               : Horizon Robotics
 *  Traceability         : [cover parentID= ]
 *
 *  Autosar Version      : 4.4.0
 *  Autosar Revision     : ASR_REL_4_4_REV_0000
 *  Autosar Conf.Variant :
======================================================================================================================*/

/**
 *  \file     Ipc_Cfg.h
 *
 *  \brief    For MCU Code Style
 */

#ifndef IPC_CFG_H_
#define IPC_CFG_H_

/*======================================================================================================================
 *                                                   INCLUDE FILES
======================================================================================================================*/
#include "Std_Types.h"
#include "hsm_interface.h"
#include "Ipc_Types.h"
#include <trace.h>
#ifdef __cplusplus
extern "C"
{
#endif

/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define IPC_VENDOR_ID_CFG                       66
#define IPC_MODULE_ID_CFG                       255
#define IPC_AR_RELEASE_MAJOR_VERSION_CFG        4
#define IPC_AR_RELEASE_MINOR_VERSION_CFG        4
#define IPC_AR_RELEASE_REVISION_VERSION_CFG     0
#define IPC_SW_MAJOR_VERSION_CFG                1
#define IPC_SW_MINOR_VERSION_CFG                0
#define IPC_SW_PATCH_VERSION_CFG                0

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/



/*======================================================================================================================
 *                                                       MACROS
======================================================================================================================*/
/**
* @brief            Pre-processor switch for enabling the default error detection and reporting to the DET.
*                   The detection of default errors is configurable (ON / OFF) at pre-compile time.
*/
#define IPC_DEV_ERROR_DETECT (STD_OFF)/**
* @brief          Support for version info API.
* @details        Switches the Ipc_GetVersionInfo() API ON or OFF.
*/
#define IPCF_VERSION_INFO_API	(STD_ON)
/*
* @brief			IPC Channels IDs
*/
#define IpcConf_IpcInstance_0_IpcChannel_0       (0U)
#define IpcConf_IpcInstance_0_IpcChannel_1       (1U)
#define IpcConf_IpcInstance_1_IpcChannel_0       (0U)
#define IpcConf_IpcInstance_1_IpcChannel_1       (1U)
#define IpcConf_IpcInstance_2_IpcChannel_0       (0U)
#define IpcConf_IpcInstance_2_IpcChannel_1       (1U)
#define IpcConf_IpcInstance_3_IpcChannel_0       (0U)
#define IpcConf_IpcInstance_3_IpcChannel_1       (1U)

/**
 * @def IPC_MAX_INSTANCE_NUM
 *
 * @NO{S01E29C01}
 * @brief  Ipc max num of intances
 */
#define IPC_MAX_INSTANCE_NUM (2U)

/**
 * @def IPC_MAX_CHANNEL_NUM
 *
 * @NO{S01E29C01}
 * @brief  Ipc max num of intances
 */
#define IPC_MAX_CHANNEL_NUM          (2U)
/**
 * @def IPC_MAX_POOL_NUM
 *
 * @NO{S01E29C01}
 * @brief  Ipc max num of intances
 */
#define IPC_MAX_POOL_NUM          (1U)
/*
* @brief			IPC instances names
*/
#define IpcConf_IpcInstance_IpcInstance_0          (0U)
#define IpcConf_IpcInstance_IpcInstance_1          (1U)
#define IpcConf_IpcInstance_IpcInstance_2          (2U)
#define IpcConf_IpcInstance_IpcInstance_3          (3U)
/*
* @brief			IPC instances Source Irq Id
*/
#define IpcConf_IpcInstance_0_SourceIrq_0          (4U)
#define IpcConf_IpcInstance_1_SourceIrq_1          (5U)
#define IpcConf_IpcInstance_2_SourceIrq_2          (4U)
#define IpcConf_IpcInstance_3_SourceIrq_3          (5U)
/*
* @brief			IPC instances Dest Irq Id
*/
#define IpcConf_IpcInstance_0_DestIrq_0          (0U)
#define IpcConf_IpcInstance_1_DestIrq_1          (1U)
#define IpcConf_IpcInstance_2_DestIrq_2          (0U)
#define IpcConf_IpcInstance_3_DestIrq_3          (1U)
/**
 * @def HSM_IPC0
 *
 * @NO{S01E29C02}
 * @brief Hsm IPC0 ID
 */
#define HSM_IPC0 (0)
/**
 * @def HSM_IPC1
 *
 * @NO{S01E29C02}
 * @brief Hsm IPC1 ID
 */
#define HSM_IPC1 (1)
#if defined(PLATFORM_FLAVOR_j6p)
#define HSM_IPC_1_IRQ_OFFSET (932U)//(209 + 32 - 4)
#define HSM_IPC_0_IRQ_OFFSET (922U)//(230 - 4 + 1)
#else
#define HSM_IPC_1_IRQ_OFFSET (237U)//(209 + 32 - 4)
#define HSM_IPC_0_IRQ_OFFSET (227U)//(230 - 4 + 1)
#endif

#define IPC_MAX_IPC_HW_NUM   (1U)

#define IPC_MAX_BUF_NUM         (4U)
#define IPC_MAX_BUF_SIZE        (sizeof(Hsm_MsgEntryType))
/*======================================================================================================================
 *                                        TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/



/*======================================================================================================================
 *                                                 GLOBAL CONSTANTS
======================================================================================================================*/



/*======================================================================================================================
 *                                                 GLOBAL VARIABLES
======================================================================================================================*/
extern uint32 RegBaseAddressArray[IPC_MAX_IPC_HW_NUM];
extern Ipc_ShmChannelType *Ipc_InstanceChanPtrArray[];
extern Ipc_InstanceConfigType Ipc_ShmCfgInstance0;
extern Ipc_InstanceConfigType Ipc_ShmCfgInstance1;
/*======================================================================================================================
 *                                                FUNCTION DEFINITIONS
======================================================================================================================*/
void hsm_ipc_rx_irq_cb(void *arg __maybe_unused, uint32_t instance, uint32_t channel, void *buf, uint32_t size);

#ifdef __cplusplus
}
#endif

#endif  /* #ifndef IPC_CFG_H_ */
