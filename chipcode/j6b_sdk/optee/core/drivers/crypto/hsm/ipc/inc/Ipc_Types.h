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
 * @file Ipc_Types.h
 *
 * @NO{S01E29C01}
 * @ASIL{D}
 * @brief For MCU Code Style
 */

#ifndef IPC_TYPES_H_
#define IPC_TYPES_H_

/*======================================================================================================================
 *                                                   INCLUDE FILES
======================================================================================================================*/
#include "Std_Types.h"
#ifdef __cplusplus
extern "C"
{
#endif

/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define IPC_TYPES_VENDOR_ID                         (66U)
#define IPC_TYPES_MODULE_ID                         (255U)
#define IPC_TYPES_AR_RELEASE_MAJOR_VERSION          (4U)
#define IPC_TYPES_AR_RELEASE_MINOR_VERSION          (4U)
#define IPC_TYPES_SW_MAJOR_VERSION                  (1U)
#define IPC_TYPES_SW_MINOR_VERSION                  (0U)
#define IPC_TYPES_SW_PATCH_VERSION                  (0U)

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/
/* Check if header file and StandardTypes header file are of the same AutoSar version */
#if ((IPC_TYPES_AR_RELEASE_MAJOR_VERSION != STD_TYPES_AR_RELEASE_MAJOR_VERSION))
    #error "AutoSar Version Numbers of Ipc_Types.h and StandardTypes.h are different"
#endif

/*======================================================================================================================
 *                                                       MACROS
======================================================================================================================*/
/**
 * @def IPC_INTERNAL_E_PARAM_ERROR
 *
 * @NO{S01E29C01}
 * @brief  param error code used inside the driver
 */
#define IPC_INTERNAL_E_PARAM_ERROR (0x2u)
/**
 * @def IPC_INTERNAL_E_NO_BUF_ERROR
 *
 * @NO{S01E29C01}
 * @brief  no buf error code used inside the driver
 */
#define IPC_INTERNAL_E_NO_BUF_ERROR (0x3u)
/**
 * @def IPC_INTERNAL_E_NO_BUF_ERROR
 *
 * @NO{S01E29C01}
 * @brief  no MEM error code used inside the driver
 */
#define IPC_INTERNAL_E_NO_MEM_ERROR (0x4u)
/**
 * @def IPC_INTERNAL_E_DEVICE_NOT_READY_ERROR
 *
 * @NO{S01E29C01}
 * @brief  no MEM error code used inside the driver
 */
#define IPC_INTERNAL_E_DEVICE_NOT_READY_ERROR (0x5u)
/**
 * @def IPC_INTERNAL_E_DEVICE_NOT_READY_ERROR
 *
 * @NO{S01E29C01}
 * @brief  no MEM error code used inside the driver
 */
#define IPC_INTERNAL_E_NO_SUITABLE_DATA_TO_RECEIVE (0x6u)
/**
 * @def IPC_INTERNAL_E_TIMEOUT
 *
 * @NO{S01E29C01}
 * @brief  timeout error
 */
#define IPC_INTERNAL_E_TIMEOUT (0x7u)
/**
 * @def IPC_INTERNAL_E_DEVICE_BUSY
 *
 * @NO{S01E29C01}
 * @brief  Device Busy when send data
 */
#define IPC_INTERNAL_E_DEVICE_BUSY (0x8u)
#define IPC_INVALID_INSTANCE (0xFFFFFFFu)
#define LOCAL_INLINE static inline 

/*======================================================================================================================
 *                                        TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/
/**
 * @enum Ipc_IrqType
 *
 * @NO{S01E29C01}
 * @brief  memory buffer pool parameters
 */
typedef enum
{
    IPC_ACK_IRQ = 0,     /**< ACK Irq */
    IPC_RECV_IRQ = 1,    /**< Recv Irq */
    IPC_INVALID_IRQ = 2, /**< Invalid */
}Ipc_IrqType;
/**
 * @struct Ipc_InstanceIpDataType
 *
 * @NO{S01E29C02}
 * @brief  Instance ip private data
 */
typedef struct
{
    uint8 Ipc_HwId;/**< the id of the Hardware */
    boolean RecvIrqUsed;/**< Whether to use Recv interrupt */
    uint8 SendMboxId;/**< the mailbox id */
    uint8 RecvMboxId;/**< the mailbox id */
    uint8 RemoteIrq;/**< the remote rx irq */
    uint8 LocalIrq;/**< the loacl ack irq */
    boolean UseMDMA;
}Ipc_HwInfoType;
/**
 * @struct Ipc_RingType
 *
 * @NO{S01E29C02}
 * @brief  memory mapped circular buffer ring
 */
typedef struct {
    volatile uint32 Write;/**< write index, position used to store next byte in the buffer */
    volatile uint32 Read;/**< read index, read next byte from this position */
    // uint8 Data[];/**< circular buffer */
}Ipc_RingType;
/**
 * @struct Ipc_QueueType
 *
 * @NO{S01E29C02}
 * @brief  memory mapped circular buffer ring
 */
typedef struct {
    uint16 ElemNum;/**< number of elements in queue */
    uint16 ElemSize;/**< element size in bytes (8-byte multiple) */
    Ipc_RingType *PushRing;/**< push buffer ring mapped in local shared memory */
    Ipc_RingType *PopRing;/**< pop buffer ring mapped in remote shared memory */
}Ipc_QueueType;
/**
 * @enum Ipc_ShmChannelMemoryType
 *
 * @NO{S01E29C02}
 * @brief  channel type
 */
typedef enum {
    IPC_SHM_MANAGED,/**< channel with buffer management enabled*/
    IPC_SHM_UNMANAGED/**< buf mgmt disabled, app owns entire channel memory*/
}Ipc_ShmChannelMemoryType;
/**
 * @struct Ipc_ShmBdType
 *
 * @NO{S01E29C02}
 * @brief  buffer descriptor (store buffer location and data size)
 */
typedef struct {
    sint16 PoolId;/**< index of buffer pool */
    uint16 BufId;/**< index of buffer from buffer pool */
    uint32 DataSize;/**< size of data written in buffer */
}Ipc_ShmBdType;

/**
 * @struct Ipc_ShmPoolType
 *
 * @NO{S01E29C02}
 * @brief  buffer pool private data
 */
typedef struct {
    uint16 NumBufs;/**< number of buffers in pool*/
    uint32 BufSize;/**< size of buffers*/
    uint32 CtlShmSize;/**< size of shared memory mapped by this pool (queue)*/
    uint32 DataShmSize;/**< size of shared memory mapped by this pool (bufs)*/
    uint32 LocalDataAddr;/**< address of local buffer pool*/
    uint32 RemoteDataAddr;/**< address of remote buffer pool*/
    Ipc_QueueType BdQueue;/**< queue containing BDs of free buffers*/
}Ipc_ShmPoolType;

/**
 * @struct Ipc_ManagedChannelType
 *
 * @NO{S01E29C02}
 * @brief  managed channel private data
 */
typedef struct {
    uint32 NumPools;/**< number of buffer Pools*/
    Ipc_QueueType BdQueue;/**< queue containing BDs of sent/received buffers*/
    Ipc_ShmPoolType *Pools;/**< buffer Pools private data*///TODO:EB?
    void (*RxCallback)(void *CallbackArg, uint32 Instance, uint32 ChanId, void *Buf, uint32 Size);/**< receive callback*/
    void *RxCallbackArg;/**< optional receive callback argument*/
    void (*TxErrCallback)(void *CallbackArg, uint32 Instance, uint32 ChanId, void *Buf);/**< TxErr callback*/
    void *TxErrCallbackArg;/**< optional TxErr callback argument*/
}Ipc_ManagedChannelType;

/**
 * @struct Ipc_ShmChannelType
 *
 * @NO{S01E29C02}
 * @brief  ipc channel private data
 */
typedef struct {
    Ipc_ManagedChannelType Manage;/**< managed channel private data*/
}Ipc_ShmChannelType;
/**
 * @struct Ipc_PoolCfgType
 *
 * @NO{S01E29C01}
 * @brief  memory buffer pool parameters
 */
typedef struct
{
    uint16 NumBufs;/**< number of buffers*/
    uint32 BufSize;/**< buffer size*/
} Ipc_PoolCfgType;
/**
 * @struct Ipc_ManageChannelCfgType
 *
 * @NO{S01E29C01}
 * @brief  the configuration of ipc manage channel.
 */
typedef struct 
{
    uint32 NumPools;/**< number of buffer pools*/
    Ipc_PoolCfgType *PoolCfg;/**< memory buffer pools parameters*/
    void (*RxCallback)(void *CallbackArg, uint32 Instance, uint32 ChanId, void *Buf, uint32 Size);/**< receive callback*/
    void *RxCallbackArg;/**< optional receive callback argument*/
    void (*TxErrCallback)(void *CallbackArg, uint32 Instance, uint32 ChanId, void *Buf);/**< TxErr callback*/
    void *TxErrCallbackArg;/**< optional TxErr callback argument*/
} Ipc_ManageChannelCfgType;

/**
 * @struct Ipc_ChannelConfigType
 *
 * @NO{S01E29C01}
 * @brief  the configuration of every channel.
 */
typedef struct
{
    uint32 ChannelId;/**< the channel id */
    Ipc_ManageChannelCfgType Managed;/**< the managed channel cfg data type */
} Ipc_ChannelConfigType;
/**
 * @struct Ipc_DeviceConfigType
 *
 * @NO{S01E29C01}
 * @brief  the configuration of every ipc device.
 */
typedef struct 
{
    boolean ReInit;
    boolean Async;
    uint32 Ipc_InstanceId;
    uint32 Ipc_ChannelNum;/**< the channel num of the device */
    uint32 LocalDataAddr;/**< the local share memory address */
    uint32 RemoteDataAddr;/**< the remote share memory address */
    uint32 DataShmSize;/**< the size of share memory */
    uint32 LocalCtlAddr;/**< the local share memory address */
    uint32 RemoteCtlAddr;/**< the remote share memory address */
    uint32 CtlShmSize;/**< the size of share memory */
    Ipc_HwInfoType HwInfo;
    Ipc_ChannelConfigType *Ipc_ChannelConfigPtr;/**< the channel configuration pointer of the device */
} Ipc_InstanceConfigType;
/**
 * @struct Ipc_ShmGlobalType
 *
 * @NO{S01E29C02}
 * @brief  ipc shm global data shared with remote
 */
typedef struct  {
    uint32 State;/**< state to indicate whether local is initialized*/
    uint32 IpcReserved;
} Ipc_ShmGlobalType;
/**
 * @struct Ipc_ShmPrivType
 *
 * @NO{S01E29C02}
 * @brief  ipc shm private data
 */
typedef struct {
    Ipc_ShmGlobalType *Global;/**< global data shared with remote*/
    Ipc_ShmChannelType *Channels;/**< ipc channels private data*/
    Ipc_InstanceConfigType *InstanceCfg;
} Ipc_ShmPrivType;

/*======================================================================================================================
 *                                                 GLOBAL CONSTANTS
======================================================================================================================*/

/*======================================================================================================================
 *                                                 GLOBAL VARIABLES
======================================================================================================================*/

/*======================================================================================================================
 *                                                FUNCTION DEFINITIONS
======================================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif  /* #ifndef IPC_H_ */









