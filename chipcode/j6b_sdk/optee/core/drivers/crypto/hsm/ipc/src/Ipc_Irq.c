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
 * @file  Ipc_Irq.c
 *
 * @NO{S01E29C02}
 * @ASIL{D}
 * @brief For IPC irq Driver
 */

/*======================================================================================================================
 *                                                    INCLUDE FILES
======================================================================================================================*/
#include "Ipc_Lld_Ip.h"
#include "Ipc_Types.h"
#include "Ipc.h"
#include "Ipc_Cfg.h"
#include <arm.h>
/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define IPC_IRQ_VENDOR_ID_C                (66U)
#define IPC_IRQ_MODULE_ID_C                (255U)
#define IPC_IRQ_SW_MAJOR_VERSION_C         (1U)
#define IPC_IRQ_SW_MINOR_VERSION_C         (0U)
#define IPC_IRQ_SW_PATCH_VERSION_C         (0U)

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/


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
extern Ipc_ShmPrivType Ipc_Lld_ShmPrivData[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5
extern volatile boolean Ipc_Lld_InstanceSendCompletion[];
/*======================================================================================================================
 *                                           INTERNAL FUNCTION DECLARATIONS
======================================================================================================================*/
static void Ipc_DataBarrier(void)
{
    dsb();
}
/** 
 * @NO{S01E29C01U}
 * @ASIL{D}
 * @brief driver ACK interrupt service routine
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
static void Ipc_Lld_HandleIrq(uint8 HwId, uint8 Mbox, uint8 IrqId)
{
    uint32 Idx = 0;
    while(Idx < (uint32)IPC_MAX_INSTANCE_NUM)
    {
        if(Ipc_Lld_ShmPrivData[Idx].Global == NULL_PTR)
        {
            Idx++;
            continue;
        }
        if (Ipc_Lld_ShmPrivData[Idx].InstanceCfg->HwInfo.Ipc_HwId == HwId)
        {
            Ipc_Lld_HwClearMboxIrq(RegBaseAddressArray[HwId], Mbox);
            Ipc_DataBarrier();
            if(Ipc_Lld_ShmPrivData[Idx].InstanceCfg->HwInfo.SendMboxId == Mbox &&
            Ipc_Lld_ShmPrivData[Idx].InstanceCfg->HwInfo.LocalIrq == IrqId)
            {
                Ipc_Lld_InstanceSendCompletion[Idx] = TRUE;
                break;
            }
            else if(Ipc_Lld_ShmPrivData[Idx].InstanceCfg->HwInfo.RecvMboxId == Mbox &&
                Ipc_Lld_ShmPrivData[Idx].InstanceCfg->HwInfo.RecvIrqUsed == TRUE
                && Ipc_Lld_ShmPrivData[Idx].InstanceCfg->HwInfo.LocalIrq == IrqId)
            {
                if(!Ipc_Lld_HwMboxIsRight(&(Ipc_Lld_ShmPrivData[Idx].InstanceCfg->HwInfo)))
                {
                    IMSG("Remote Mailbox Wrong, should be %d\r\n", Ipc_Lld_ShmPrivData[Idx].InstanceCfg->HwInfo.RecvMboxId);
                }
                (void)Ipc_Lld_ShmRecv(Idx);
                break;
            }
            else
            {
                /*should never get here*/
            }
        }
        Idx++;
    }
}
/** 
 * @NO{S01E29C01U}
 * @ASIL{D}
 * @brief: recv irq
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
static void Ipc_Lld_Irq(uint8 IpcHwId, uint8 IrqId)
{
    uint32 IrqMbox;
    uint8 Mbox = 0;
    uint32 BaseAddress = RegBaseAddressArray[IpcHwId];
    Ipc_Lld_HwGetIrqMailbox(BaseAddress, IrqId, &IrqMbox);
    while(IrqMbox)
    {
        while(((IrqMbox >> Mbox) & 0x01U) == 0u)
        {
            Mbox++;
        }
        IrqMbox &= (uint32)(~(uint32)((uint32)1u << (uint32)Mbox));
        Ipc_Lld_HandleIrq(IpcHwId, Mbox, IrqId);
    }
    return;
}

/*======================================================================================================================
 *                                                FUNCTION DEFINITIONS
======================================================================================================================*/
/** 
 * @NO{S01E29C01U}
 * @ASIL{D}
 * @brief: recv irq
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
void Ipc_Irq(uint8 IpcHwId, uint8 IrqId)
{
    Ipc_Lld_Irq(IpcHwId, IrqId);
}

