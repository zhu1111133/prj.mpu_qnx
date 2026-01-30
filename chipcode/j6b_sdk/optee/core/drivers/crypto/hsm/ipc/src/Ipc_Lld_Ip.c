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
 * @file  Ipc_Lld_Ip.c
 *
 * @NO{S01E29C02}
 * @ASIL{D}
 * @brief For IPC IP Driver
 */

/*======================================================================================================================
 *                                                    INCLUDE FILES
======================================================================================================================*/
#include "Ipc_Lld_Ip.h"
/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define IPC_LLD_IP_VENDOR_ID_C                (66U)
#define IPC_LLD_IP_MODULE_ID_C                (255U)
#define IPC_LLD_IP_SW_MAJOR_VERSION_C         (1U)
#define IPC_LLD_IP_SW_MINOR_VERSION_C         (0U)
#define IPC_LLD_IP_SW_PATCH_VERSION_C         (0U)

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/
/* Check if current file and Ipc Lld Ip header file are of the same vendor */
#if (IPC_LLD_IP_VENDOR_ID_C != IPC_LLD_IP_VENDOR_ID)
     #error "Ipc_Lld_Ip.c and Ipc_Lld_Ip.h have different vendor ids"
#endif

/* Check if current file and Ipc Lld Ip header file are of the same Software version */
#if ((IPC_LLD_IP_SW_MAJOR_VERSION_C != IPC_LLD_IP_SW_MAJOR_VERSION) || \
     (IPC_LLD_IP_SW_MINOR_VERSION_C != IPC_LLD_IP_SW_MINOR_VERSION) || \
     (IPC_LLD_IP_SW_PATCH_VERSION_C != IPC_LLD_IP_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Ipc_Lld_Ip.c and Ipc_Lld_Ip.h are different"
#endif

/*======================================================================================================================
 *                                                    LOCAL MACROS
======================================================================================================================*/
/**
 * @def IPC_MODE_NO_AUTO_ACK
 *
 * @NO{S01E29C02}
 * @brief  no auto ack mode
 */
#define IPC_MODE_NO_AUTO_ACK (0)
/**
 * @def IPC_MODE_NO_AUTO_LINK
 *
 * @NO{S01E29C02}
 * @brief  no auto link mode
 */
#define IPC_MODE_NO_AUTO_LINK (0)

#define LOCAL_INLINE static inline
/*======================================================================================================================
 *                                     LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/
/**
 * @enum Ipc_IrqSetType
 *
 * @NO{S01E29C02}
 * @brief  Irq status Enable or Disable.
 */
typedef enum
{
    IRQ_DISABLED = 0,/**< IRQ is disabled*/
    IRQ_ENABLED = 1/**< IRQ is enabled*/
}Ipc_IrqSetType;

/*======================================================================================================================
 *                                                 GLOBAL CONSTANTS
======================================================================================================================*/


/*======================================================================================================================
 *                                                 GLOBAL VARIABLES
======================================================================================================================*/
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5
extern const uint32 RegBaseAddressArray[];
/*======================================================================================================================
 *                                           INTERNAL FUNCTION DECLARATIONS
======================================================================================================================*/

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Set Source Register
 *
 * @param[in] RegMapPtr: The pointer ro register map
 * @param[in] MailboxId: Mailbox ID
 * @param[in] SourceChannel: Source Channel ID
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
LOCAL_INLINE void Ipc_Lld_IpSetSource(Ipc_RegMap *RegMapPtr, uint8 MailboxId, uint8 SourceChannel)
{
    //TODO:需要回读确保写入
    Ipc_MailboxRegMap *Ipc_MailboxReg = (Ipc_MailboxRegMap *)&(RegMapPtr->Ipc_MailboxReg[MailboxId]);
    dsb();
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
    Ipc_MailboxReg->Source |= (uint32)(1u << SourceChannel);
    dsb();
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Clear Source Register
 *
 * @param[in] RegMapPtr: The pointer ro register map
 * @param[in] MailboxId: Mailbox ID
 * @param[in] SourceChannel: Source Channel ID
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
LOCAL_INLINE void Ipc_Lld_IpClearSource(Ipc_RegMap *RegMapPtr, uint8 MailboxId, uint8 SourceChannel)
{
    Ipc_MailboxRegMap *Ipc_MailboxReg = (Ipc_MailboxRegMap *)&(RegMapPtr->Ipc_MailboxReg[MailboxId]);
    dsb();
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
    Ipc_MailboxReg->Source &= (uint32)(~(1u << SourceChannel));
    dsb();
}
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Set Destination Register
 *
 * @param[in] RegMapPtr: The pointer ro register map
 * @param[in] MailboxId: Mailbox ID
 * @param[in] DestChannel: Destination Channel ID
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
LOCAL_INLINE void Ipc_Lld_IpSetDest(Ipc_RegMap *RegMapPtr, uint8 MailboxId, uint8 DestChannel)
{
    Ipc_MailboxRegMap *Ipc_MailboxReg = (Ipc_MailboxRegMap *)&(RegMapPtr->Ipc_MailboxReg[MailboxId]);
    volatile uint32 Dstatus;
    Dstatus = Ipc_MailboxReg->Dstatus;
    dsb();
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
    Ipc_MailboxReg->Dest = (Dstatus | (uint32)(1u << DestChannel));
    dsb();
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Set Irq
 *
 * @param[in] RegMapPtr: The pointer ro register map
 * @param[in] MailboxId: Mailbox ID
 * @param[in] IrqId: Irq ID
 * @param[in] Enabled: 1: Enable irq; 0: Disable Irq
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
LOCAL_INLINE void Ipc_Lld_IpEnableIrq(Ipc_RegMap *RegMapPtr, uint8 MailboxId, uint8 IrqId, Ipc_IrqSetType Enabled)
{
    Ipc_MailboxRegMap *Ipc_MailboxReg = (Ipc_MailboxRegMap *)&(RegMapPtr->Ipc_MailboxReg[MailboxId]);
    volatile uint32 Mstatus;
    Mstatus = Ipc_MailboxReg->Mstatus;
    dsb();
    if(Enabled == IRQ_ENABLED)
    {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
        Ipc_MailboxReg->Mset = (Mstatus | (uint32)(1u << IrqId));
    }
    else
    {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
        Ipc_MailboxReg->Mclear = (Mstatus & (uint32)(~(1u << IrqId)));
    }
    dsb();
}


/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Set Mode
 *
 * @param[in] RegMapPtr: The pointer ro register map
 * @param[in] MailboxId: Mailbox Id
 * @param[in] Mode: Mode
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
LOCAL_INLINE void Ipc_Lld_IpSetMode(Ipc_RegMap *RegMapPtr, uint8 MailboxId, uint32 Mode)
{
    Ipc_MailboxRegMap *Ipc_MailboxReg = (Ipc_MailboxRegMap *)&(RegMapPtr->Ipc_MailboxReg[MailboxId]);
    dsb();
    Ipc_MailboxReg->Mode |= Mode;
    dsb();
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief send ack
 *
 * @param[in] RegMapPtr: The pointer ro register map
 * @param[in] MailboxId: Mailbox Id
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
LOCAL_INLINE void Ipc_Lld_IpGetIrqMbox(Ipc_RegMap *RegMapPtr, uint8 IrqId, uint32 *AllMbox)
{
    Ipc_InterruptRegMap *InterruptReg = (Ipc_InterruptRegMap *)&(RegMapPtr->Ipc_InterruptReg[IrqId]);
    dsb();
    *AllMbox = InterruptReg->RIS;
    dsb();
}
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Clear interrupt
 *
 * @param[in] RegMapPtr: The pointer ro register map
 * @param[in] MailboxId: Mailbox Id
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
LOCAL_INLINE void Ipc_Lld_IpCleaIrq(Ipc_RegMap *RegMapPtr, uint8 MailboxId)
{
    Ipc_MailboxRegMap *Ipc_MailboxReg = (Ipc_MailboxRegMap *)&(RegMapPtr->Ipc_MailboxReg[MailboxId]);
    dsb();
    Ipc_MailboxReg->Send = 0u;
    dsb();
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Trigger interrupt
 *
 * @param[in] RegMapPtr: The pointer ro register map
 * @param[in] MailboxId: Mailbox Id
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
LOCAL_INLINE void Ipc_Lld_IpGenerateDestIrq(Ipc_RegMap *RegMapPtr, uint8 MailboxId)
{
    Ipc_MailboxRegMap *Ipc_MailboxReg = (Ipc_MailboxRegMap *)&(RegMapPtr->Ipc_MailboxReg[MailboxId]);
    dsb();
    Ipc_MailboxReg->Send |= 0x1u;
    dsb();
}
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief set send mailbox to data register
 *
 * @param[in] RegMapPtr: The pointer ro register map
 * @param[in] MailboxId: Mailbox id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
LOCAL_INLINE void Ipc_Lld_IpSetMboxIdToDataReg(Ipc_RegMap *RegMapPtr, uint8 MailboxId)
{
    Ipc_MailboxRegMap *Ipc_MailboxReg = (Ipc_MailboxRegMap *)&(RegMapPtr->Ipc_MailboxReg[MailboxId]);
    dsb();
    Ipc_MailboxReg->DR[6] = MailboxId;
    dsb();
}
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Get send mailbox to data register
 *
 * @param[in] RegMapPtr: The pointer ro register map
 * @param[in] MailboxId: Mailbox id
 * @param[out] OutMailboxId: out Mailbox id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
LOCAL_INLINE void Ipc_Lld_IpGetMboxIdFromDataReg(Ipc_RegMap *RegMapPtr, uint8 MailboxId, uint8 *OutMailboxId)
{
    Ipc_MailboxRegMap *Ipc_MailboxReg = (Ipc_MailboxRegMap *)&(RegMapPtr->Ipc_MailboxReg[MailboxId]);
    dsb();
    *OutMailboxId = (uint8)Ipc_MailboxReg->DR[6];
    dsb();
}
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief Init Mailbox
 *
 * @param[in] RegMapPtr: The pointer ro register map
 * @param[in] MailboxId: Mailbox id
 * @param[in] SourceChannel: source channel id
 * @param[in] DestChannel: Destination channel id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static void Ipc_Lld_IpMailboxInit
(
    Ipc_RegMap *RegMapPtr,
    uint8 MailboxId,
    uint8 SourceChannel,
    uint8 DestChannel
)
{
    uint8 Mode = (uint8)IPC_MODE_NO_AUTO_ACK | (uint8)IPC_MODE_NO_AUTO_LINK;//No AutoLink, No Auto ACK
    //source, Dest, Mode,Irq Enable
    Ipc_Lld_IpSetSource(RegMapPtr, MailboxId, SourceChannel);
    Ipc_Lld_IpSetMode(RegMapPtr, MailboxId, Mode);
    Ipc_Lld_IpSetDest(RegMapPtr, MailboxId, DestChannel);
    Ipc_Lld_IpEnableIrq(RegMapPtr, MailboxId, DestChannel, IRQ_ENABLED);
    Ipc_Lld_IpEnableIrq(RegMapPtr, MailboxId, SourceChannel, IRQ_ENABLED);
}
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
void Ipc_Lld_HwFree(Ipc_HwInfoType *HwInfo)
{
    uint8 SendMailboxId = 0;
    uint8 RecvMailboxId = 0;
    uint8 LocalIrq = 0;
    Ipc_RegMap *RegMapPtr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    RegMapPtr = (Ipc_RegMap *)(unsigned long)RegBaseAddressArray[HwInfo->Ipc_HwId];
    SendMailboxId = HwInfo->SendMboxId;
    RecvMailboxId = HwInfo->RecvMboxId;
    LocalIrq = HwInfo->LocalIrq;
    Ipc_Lld_IpCleaIrq(RegMapPtr, SendMailboxId);
    Ipc_Lld_IpCleaIrq(RegMapPtr, RecvMailboxId);
    Ipc_Lld_IpEnableIrq(RegMapPtr, SendMailboxId, LocalIrq, IRQ_DISABLED);
    Ipc_Lld_IpClearSource(RegMapPtr, SendMailboxId, LocalIrq);
}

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
void Ipc_Lld_HwIrqDisable(Ipc_HwInfoType *HwInfo)
{
    uint8 MailboxId;
    uint8 LocalIrq;
    uint8 RemoteIrq;
    Ipc_RegMap *RegMapPtr;
    MailboxId = HwInfo->SendMboxId;
    LocalIrq = HwInfo->LocalIrq;
    RemoteIrq = HwInfo->RemoteIrq;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    RegMapPtr = (Ipc_RegMap *)(unsigned long)RegBaseAddressArray[HwInfo->Ipc_HwId];
    Ipc_Lld_IpEnableIrq(RegMapPtr, MailboxId, LocalIrq, IRQ_DISABLED);
    Ipc_Lld_IpEnableIrq(RegMapPtr, MailboxId, RemoteIrq, IRQ_DISABLED);
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief notify remote that data is available
 *
 * @param[in] Instance: Instance Id
 * @param[in] Channel: Channel Id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_HwIrqNotify(Ipc_HwInfoType *HwInfo)
{
    uint8 MailboxId = HwInfo->SendMboxId;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    Ipc_Lld_IpSetMboxIdToDataReg((Ipc_RegMap *)(unsigned long)RegBaseAddressArray[HwInfo->Ipc_HwId], MailboxId);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    Ipc_Lld_IpGenerateDestIrq((Ipc_RegMap *)(unsigned long)RegBaseAddressArray[HwInfo->Ipc_HwId], MailboxId);
}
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
boolean Ipc_Lld_HwMboxIsRight(Ipc_HwInfoType *HwInfo)
{
    uint8 MailboxId = HwInfo->RecvMboxId;
    uint8 RemoteMbox = 0;
    boolean MboxIsOk = TRUE;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    Ipc_Lld_IpGetMboxIdFromDataReg((Ipc_RegMap *)(unsigned long)RegBaseAddressArray[HwInfo->Ipc_HwId], MailboxId, &RemoteMbox);
    MboxIsOk = (RemoteMbox == MailboxId ? TRUE : FALSE);
    return MboxIsOk;
}
/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief send ack
 *
 * @param[in] Instance: Instance Id
 * @param[in] Channel: Channel Id
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void Ipc_Lld_HwSendAck(Ipc_HwInfoType *HwInfo)
{
    volatile uint8 MailboxId = HwInfo->RecvMboxId;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    volatile Ipc_RegMap *RegMapPtr = (Ipc_RegMap *)(unsigned long)RegBaseAddressArray[HwInfo->Ipc_HwId];
    volatile Ipc_MailboxRegMap *Ipc_MailboxReg = (volatile Ipc_MailboxRegMap *)&(RegMapPtr->Ipc_MailboxReg[MailboxId]);
    dsb();
    Ipc_MailboxReg->Send = 0x2u;
    dsb();
}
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
void Ipc_Lld_HwOpenMailbox(Ipc_HwInfoType *HwInfo)
{
    if(HwInfo != NULL_PTR)
    {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        Ipc_Lld_IpMailboxInit(
            (Ipc_RegMap *)(unsigned long)RegBaseAddressArray[HwInfo->Ipc_HwId],
            HwInfo->SendMboxId,
            HwInfo->LocalIrq,
            HwInfo->RemoteIrq);
    }

}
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
void Ipc_Lld_HwCloseMailbox(Ipc_HwInfoType *HwInfo)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    Ipc_Lld_IpClearSource(
        (Ipc_RegMap *)(unsigned long)RegBaseAddressArray[HwInfo->Ipc_HwId],
        HwInfo->SendMboxId,
        HwInfo->LocalIrq);
}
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
void Ipc_Lld_HwGetIrqMailbox(const uint32 BaseAddress, uint8 IrqId, uint32 *IrqMbox)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    Ipc_Lld_IpGetIrqMbox((Ipc_RegMap *)(unsigned long)BaseAddress, IrqId, IrqMbox);
}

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
void Ipc_Lld_HwClearMboxIrq(const uint32 BaseAddress, uint8 IrqMbox)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    Ipc_Lld_IpCleaIrq((Ipc_RegMap *)(unsigned long)BaseAddress, IrqMbox);
}
