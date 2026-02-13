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
 * @file  Ipc_Lld_Queue.c
 *
 * @NO{S01E29C02}
 * @ASIL{D}
 * @brief Queue driver
 */

/*======================================================================================================================
 *                                                    INCLUDE FILES
======================================================================================================================*/
#include "Ipc_Lld_Queue.h"
#include "Ipc_Types.h"
/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define IPC_LLD_QUEUE_VENDOR_ID_C                (66U)
#define IPC_LLD_QUEUE_MODULE_ID_C                (255U)
#define IPC_LLD_QUEUE_SW_MAJOR_VERSION_C         (1U)
#define IPC_LLD_QUEUE_SW_MINOR_VERSION_C         (0U)
#define IPC_LLD_QUEUE_SW_PATCH_VERSION_C         (0U)

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/
/* Check if current file and Ipc Lld Queue header file are of the same vendor */
#if (IPC_LLD_QUEUE_VENDOR_ID_C != IPC_LLD_QUEUE_VENDOR_ID)
     #error "Ipc_Lld_Queue.c and Ipc_Lld_Queue.h have different vendor ids"
#endif

/* Check if current file and Ipc Lld Queue header file are of the same Software version */
#if ((IPC_LLD_QUEUE_SW_MAJOR_VERSION_C != IPC_LLD_QUEUE_SW_MAJOR_VERSION) || \
     (IPC_LLD_QUEUE_SW_MINOR_VERSION_C != IPC_LLD_QUEUE_SW_MINOR_VERSION) || \
     (IPC_LLD_QUEUE_SW_PATCH_VERSION_C != IPC_LLD_QUEUE_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Ipc_Lld_Queue.c and Ipc_Lld_Queue.h are different"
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
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief memory copy
 *
 * @param[in] *Src: source data
 * @param[in] Size: the data size
 * @param[out] *Dest: dest data memory
 * @return None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: V1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static void Ipc_Lld_QueueMemcpy(void *Dest, const void *Src, uint32 Size)
{
    uint32 Index;
    for(Index = 0u; Index < Size; Index++)
    {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        ((uint8 *)(unsigned long)Dest)[Index] = ((uint8 *)(unsigned long)Src)[Index];
    }
}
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
Std_ReturnType Ipc_Lld_QueuePop(Ipc_QueueType *Queue, void *Buf)
{
    uint32 Write; /* cache Write index for thRead-safety */
    uint32 Read; /* cache Read index for thread-safety */
    void *Src;
    Std_ReturnType RetVal = E_OK;
    if ((Queue == NULL_PTR) || (Buf == NULL_PTR))
    {
        RetVal = IPC_INTERNAL_E_PARAM_ERROR;
    }
    else
    {
        Write = Queue->PopRing->Write;
        /* Read indexes of push/pop rings are swapped (interference freedom) */
        Read = Queue->PushRing->Read;
        /* check if Queue is empty */
        if (Read == Write)
        {
            RetVal = IPC_INTERNAL_E_NO_BUF_ERROR;
        }
        else
        {
            /* copy Queue element in Buffer */
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
            Src = (void *)((unsigned long)(Queue->PopRing) + sizeof(Ipc_RingType) + Read * Queue->ElemSize);
            // Src = &Queue->PopRing->Data[Read * Queue->ElemSize];
            Ipc_Lld_QueueMemcpy(Buf, Src, Queue->ElemSize);
            /* increment Read index with wrap around */
            Queue->PushRing->Read = (Read + 1u) % Queue->ElemNum;
            dsb();
        }
    }
    return RetVal;
}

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
Std_ReturnType Ipc_Lld_QueuePush(Ipc_QueueType *Queue, const void *Buf)
{
    uint32 Write; /* cache Write index for thRead-safety */
    uint32 Read; /* cache Read index for thread-safety */
    void *Dst;
    Std_ReturnType RetVal = E_OK;
    if ((Queue == NULL_PTR) || (Buf == NULL_PTR))
    {
        RetVal = IPC_INTERNAL_E_PARAM_ERROR;
    }
    else
    {
        Write = Queue->PushRing->Write;
        /* Read indexes of push/pop rings are swapped (interference freedom) */
        Read = Queue->PopRing->Read;
        /* check if Queue is full ([Write + 1 == Read] because of sentinel) */
        if (((Write + 1u) % Queue->ElemNum) == Read)
        {
            RetVal = IPC_INTERNAL_E_NO_MEM_ERROR;
        }
        else
        {
            /* copy element from Buffer in Queue */
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
            Dst = (void *)((unsigned long)(Queue->PushRing) + sizeof(Ipc_RingType) + Write * Queue->ElemSize);
            // Dst = &Queue->PushRing->Data[Write * Queue->ElemSize];
            Ipc_Lld_QueueMemcpy(Dst, Buf, Queue->ElemSize);
            /* increment Write index with wrap around */
            Queue->PushRing->Write = (Write + 1u) % Queue->ElemNum;
            dsb();
        }
    }
    return RetVal;
}

/** 
 * @NO{S01E29C02U}
 * @ASIL{D}
 * @brief initializes Queue and maps push/pop rings in memory 
 *
 * @param[in] *Queue: Queue pointer
 * @param[in] ElemNum: number of elements in queue
 * @param[in] ElemSize: element size in bytes (8-byte multiple)
 * @param[in] PushRingAddr: local addr where to map the push Buffer ring
 * @param[in] PopRingAddr: remote addr where to map the pop Buffer ring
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
           uint16 ElemNum, uint16 ElemSize, boolean ReInit,
           uint32 PushRingAddr, uint32 PopRingAddr)
{
    Std_ReturnType RetVal = E_OK;
    if ((Queue == NULL_PTR) || (PushRingAddr == 0x0u) ||
        (PopRingAddr == 0x0u) || (ElemNum == 0u) ||
        (ElemSize == 0u) || ((ElemSize % 8u) != 0u)) {
        RetVal = IPC_INTERNAL_E_PARAM_ERROR;
    }
    else
    {
        /* add 1 sentinel element in Queue for lock-free thread-safety */
        Queue->ElemNum = ElemNum + 1u;
        Queue->ElemSize = ElemSize;
        /* map and init push ring in local memory */
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        Queue->PushRing = (Ipc_RingType*)(unsigned long)PushRingAddr;
        if(ReInit == FALSE)
        {
            Queue->PushRing->Write = 0;
            Queue->PushRing->Read = 0;
            dsb();
        }
        /* map pop ring in remote memory (init is done by remote) */
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        Queue->PopRing = (Ipc_RingType*)(unsigned long)PopRingAddr;
    }
    return RetVal;
}
