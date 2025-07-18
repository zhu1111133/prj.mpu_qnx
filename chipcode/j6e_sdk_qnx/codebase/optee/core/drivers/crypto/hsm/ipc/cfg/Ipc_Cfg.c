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
 *  Peripheral           : Mailbox
 *  Dependencies         : 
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
 *  \file     Ipc_Cfg.c
 *
 *  \brief    Ipc Driver Configurations
 */

/*======================================================================================================================
 *                                                    INCLUDE FILES
======================================================================================================================*/
#include "Ipc_Cfg.h"
#include "Ipc.h"
#include "Ipc_Types.h"
#include <platform_config.h>
/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
/* Inclusion of incompatible header files shall be avoided */
#define IPC_CFG_VENDOR_ID_C                    66
#define IPC_CFG_MODULE_ID_C                    255
#define IPC_CFG_AR_RELEASE_MAJOR_VERSION_C     4
#define IPC_CFG_AR_RELEASE_MINOR_VERSION_C     4
#define IPC_CFG_AR_RELEASE_REVISION_VERSION_C  0
#define IPC_CFG_SW_MAJOR_VERSION_C             1
#define IPC_CFG_SW_MINOR_VERSION_C             0
#define IPC_CFG_SW_PATCH_VERSION_C             0
/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/
/* Check if current file and Ipcf header file are of the same vendor */
#if (IPC_CFG_VENDOR_ID_C != IPC_VENDOR_ID_CFG)
    #error "Ipc_Cfg.c and Ipc_Cfg.h have different vendor ids"
#endif

/* Check if current file and Ipcf header file are of the same Autosar version */
#if ((IPC_CFG_AR_RELEASE_MAJOR_VERSION_C != IPC_AR_RELEASE_MAJOR_VERSION_CFG) ||    \
     (IPC_CFG_AR_RELEASE_MINOR_VERSION_C != IPC_AR_RELEASE_MINOR_VERSION_CFG) ||    \
     (IPC_CFG_AR_RELEASE_REVISION_VERSION_C != IPC_AR_RELEASE_REVISION_VERSION_CFG) \
    )
    #error "AutoSar Version Numbers of Ipc_Cfg.c and Ipc_Cfg.h are different"
#endif

/* Check if current file and Ipcf header file are of the same Software version */
#if ((IPC_CFG_SW_MAJOR_VERSION_C != IPC_SW_MAJOR_VERSION_CFG) || \
     (IPC_CFG_SW_MINOR_VERSION_C != IPC_SW_MINOR_VERSION_CFG) || \
     (IPC_CFG_SW_PATCH_VERSION_C != IPC_SW_PATCH_VERSION_CFG)    \
    )
    #error "Software Version Numbers of Ipc_Cfg.c and Ipc_Cfg.h are different"
#endif



/*======================================================================================================================
 *                                                       MACROS
======================================================================================================================*/

/*======================================================================================================================
 *                                        TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/
/*  Buffer pools are sorted in ascending order according to buffer size.	*/

/* IpcInstance_0  IpcChannel_0 buffers configuration */
static Ipc_PoolCfgType Ipc_ShmIpcInstance_0CfgIpcChannel_0BufPool[1] = {

/* ChannelPool_0 configuration */
{
	.NumBufs = IPC_MAX_BUF_NUM,
	.BufSize = (uint32_t)IPC_MAX_BUF_SIZE,
},

};

/* IpcInstance_0  IpcChannel_1 buffers configuration */
static Ipc_PoolCfgType Ipc_ShmIpcInstance_0CfgIpcChannel_1BufPool[1] = {

/* ChannelPool_0 configuration */
{
	.NumBufs = IPC_MAX_BUF_NUM,
	.BufSize = (uint32_t)IPC_MAX_BUF_SIZE,
},

};

/* IpcInstance_1  IpcChannel_0 buffers configuration */
static Ipc_PoolCfgType Ipc_ShmIpcInstance_1CfgIpcChannel_0BufPool[1] = {

/* ChannelPool_0 configuration */
{
	.NumBufs = IPC_MAX_BUF_NUM,
	.BufSize = (uint32_t)IPC_MAX_BUF_SIZE,
},

};

/* IpcInstance_1  IpcChannel_1 buffers configuration */
static Ipc_PoolCfgType Ipc_ShmIpcInstance_1CfgIpcChannel_1BufPool[1] = {

/* ChannelPool_0 configuration */
{
	.NumBufs = IPC_MAX_BUF_NUM,
	.BufSize = (uint32_t)IPC_MAX_BUF_SIZE,
},

};
#if 0
/* IpcInstance_0  IpcChannel_0 buffers configuration */
static Ipc_PoolCfgType Ipc_ShmIpcInstance_2CfgIpcChannel_0BufPool[1] = {

/* ChannelPool_0 configuration */
{
	.NumBufs = IPC_MAX_BUF_NUM,
	.BufSize = IPC_MAX_BUF_SIZE,
},

};

/* IpcInstance_0  IpcChannel_1 buffers configuration */
static Ipc_PoolCfgType Ipc_ShmIpcInstance_2CfgIpcChannel_1BufPool[1] = {

/* ChannelPool_0 configuration */
{
	.NumBufs = IPC_MAX_BUF_NUM,
	.BufSize = IPC_MAX_BUF_SIZE,
},

};

/* IpcInstance_0  IpcChannel_0 buffers configuration */
static Ipc_PoolCfgType Ipc_ShmIpcInstance_3CfgIpcChannel_0BufPool[1] = {

/* ChannelPool_0 configuration */
{
	.NumBufs = IPC_MAX_BUF_NUM,
	.BufSize = IPC_MAX_BUF_SIZE,
},

};

/* IpcInstance_0  IpcChannel_1 buffers configuration */
static Ipc_PoolCfgType Ipc_ShmIpcInstance_3CfgIpcChannel_1BufPool[1] = {

/* ChannelPool_0 configuration */
{
	.NumBufs = IPC_MAX_BUF_NUM,
	.BufSize = IPC_MAX_BUF_SIZE,
},

};
#endif
static Ipc_ChannelConfigType Ipc_ShmCfgChannel0[2] = {
{
	.ChannelId = 0,
	.Managed   = {
		.NumPools = 1,
        .PoolCfg        = Ipc_ShmIpcInstance_0CfgIpcChannel_0BufPool,
        .RxCallback     = hsm_ipc_rx_irq_cb,
        .RxCallbackArg  = NULL_PTR,
        .TxErrCallback    = NULL_PTR,
        .TxErrCallbackArg = NULL_PTR,
	},
},
{
	.ChannelId = 1,
	.Managed   = {
		.NumPools = 1,
        .PoolCfg        = Ipc_ShmIpcInstance_0CfgIpcChannel_1BufPool,
        .RxCallback     = hsm_ipc_rx_irq_cb,
        .RxCallbackArg  = NULL_PTR,
        .TxErrCallback    = NULL_PTR,
        .TxErrCallbackArg = NULL_PTR,
	},
},
};

static Ipc_ChannelConfigType Ipc_ShmCfgChannel1[2] = {
{
	.ChannelId = 0,
	.Managed   = {
		.NumPools = 1,
        .PoolCfg        = Ipc_ShmIpcInstance_1CfgIpcChannel_0BufPool,
        .RxCallback     = hsm_ipc_rx_irq_cb,
        .RxCallbackArg  = NULL_PTR,
        .TxErrCallback    = NULL_PTR,
        .TxErrCallbackArg = NULL_PTR,
	},
},
{
	.ChannelId = 1,
	.Managed   = {
		.NumPools = 1,
        .PoolCfg        = Ipc_ShmIpcInstance_1CfgIpcChannel_1BufPool,
        .RxCallback     = hsm_ipc_rx_irq_cb,
        .RxCallbackArg  = NULL_PTR,
        .TxErrCallback    = NULL_PTR,
        .TxErrCallbackArg = NULL_PTR,
	},
},
};
#if 0
static Ipc_ChannelConfigType Ipcf_ShmCfgChannel2[2] = {
{
	.ChannelId = 0,
	.Managed   = {
		.NumPools = 1,
        .PoolCfg        = Ipc_ShmIpcInstance_2CfgIpcChannel_0BufPool,
        .RxCallback     = hsm_ipc_rx_irq_cb,
        .RxCallbackArg  = NULL_PTR,
        .TxErrCallback    = NULL_PTR,
        .TxErrCallbackArg = NULL_PTR,
	},
},
{
	.ChannelId = 1,
	.Managed   = {
		.NumPools = 1,
        .PoolCfg        = Ipc_ShmIpcInstance_2CfgIpcChannel_1BufPool,
        .RxCallback     = hsm_ipc_rx_irq_cb,
        .RxCallbackArg  = NULL_PTR,
        .TxErrCallback    = NULL_PTR,
        .TxErrCallbackArg = NULL_PTR,
	},
},
};

static Ipc_ChannelConfigType Ipcf_ShmCfgChannel3[2] = {
{
	.ChannelId = 0,
	.Managed   = {
		.NumPools = 1,
        .PoolCfg        = Ipc_ShmIpcInstance_3CfgIpcChannel_0BufPool,
        .RxCallback     = hsm_ipc_rx_irq_cb,
        .RxCallbackArg  = NULL_PTR,
        .TxErrCallback    = NULL_PTR,
        .TxErrCallbackArg = NULL_PTR,
	},
},
{
	.ChannelId = 1,
	.Managed   = {
		.NumPools = 1,
        .PoolCfg        = Ipc_ShmIpcInstance_3CfgIpcChannel_1BufPool,
        .RxCallback     = hsm_ipc_rx_irq_cb,
        .RxCallbackArg  = NULL_PTR,
        .TxErrCallback    = NULL_PTR,
        .TxErrCallbackArg = NULL_PTR,
	},
},
};
#endif
Ipc_InstanceConfigType Ipc_ShmCfgInstance0 = {
    .Ipc_InstanceId       = 0,
    .Ipc_ChannelNum       = 2U,
    .LocalCtlAddr         = 0xCDF9100,//0xC9F5800,0xC9F58C8
    .RemoteCtlAddr        = 0xCDF9000,//0xC9F6200,0xC9F5800
    .CtlShmSize           = 0xC8,
    .LocalDataAddr        = 0xA9E01000,//0xC9F58c8,//0xA4000938
    .RemoteDataAddr       = 0xA9E00000,//0xC9F62c8,//0xA4000000
    .DataShmSize          = 0x938,
    .Async                = (boolean)TRUE,
    .ReInit               = (boolean)FALSE,
    .HwInfo               = {
        .Ipc_HwId         = HSM_IPC0,/**< the id of the Hardware */
        .RecvIrqUsed      = ((boolean)TRUE),/**< Whether to use Recv interrupt */
        .SendMboxId       = 0,/**< the mailbox id */
        .RecvMboxId       = 1,/**< the mailbox id */
        .RemoteIrq        = 0,
        .LocalIrq         = 4,
        .UseMDMA          = (boolean)FALSE,
    },
	.Ipc_ChannelConfigPtr = Ipc_ShmCfgChannel0,
};

Ipc_InstanceConfigType Ipc_ShmCfgInstance1 = {
    .Ipc_InstanceId       = 1,
    .Ipc_ChannelNum       = 2U,
    .LocalCtlAddr         = 0xCDF9300,//0xC9F6C00,//0xC9F6C00, //0xC9F5A58
    .RemoteCtlAddr        = 0xCDF9200,//0xC9F7600,//0xC9F7600, //0xC9F5990
    .CtlShmSize           = 0xC8,
    .LocalDataAddr        = 0xA9E03000,//0xC9F6CC8,
    .RemoteDataAddr       = 0xA9E02000,//0xC9F76C8,
    .DataShmSize          = 0x938,
    .Async                = (boolean)TRUE,
    .ReInit               = (boolean)FALSE,
    .HwInfo               = {
        .Ipc_HwId         = HSM_IPC0,/**< the id of the Hardware */
        .RecvIrqUsed      = ((boolean)TRUE),/**< Whether to use Recv interrupt */
        .SendMboxId       = 2,/**< the mailbox id */
        .RecvMboxId       = 3,/**< the mailbox id */
        .RemoteIrq        = 1,
        .LocalIrq         = 5,
        .UseMDMA          = (boolean)FALSE,
    },
	.Ipc_ChannelConfigPtr = Ipc_ShmCfgChannel1,
};

static Ipc_ShmPoolType Ipc_PrivInstance0Chan0Pool0;
static Ipc_ShmPoolType Ipc_PrivInstance0Chan1Pool0;
static Ipc_ShmPoolType Ipc_PrivInstance1Chan0Pool0;
static Ipc_ShmPoolType Ipc_PrivInstance1Chan1Pool0;
#if 0
Ipc_ShmPoolType Ipc_PrivInstance2Chan0Pool0;
Ipc_ShmPoolType Ipc_PrivInstance2Chan1Pool0;
Ipc_ShmPoolType Ipc_PrivInstance3Chan0Pool0;
Ipc_ShmPoolType Ipc_PrivInstance3Chan1Pool0;
#endif
static Ipc_ShmChannelType Ipc_PrivInstance0ChanArray[] = {
    {
        .Manage = {
            .Pools = &Ipc_PrivInstance0Chan0Pool0,
        },
    },
    {
        .Manage = {
            .Pools = &Ipc_PrivInstance0Chan1Pool0,
        },
    },
};
static Ipc_ShmChannelType Ipc_PrivInstance1ChanArray[] = {
    {
        .Manage = {
            .Pools = &Ipc_PrivInstance1Chan0Pool0,
        },
    },
    {
        .Manage = {
            .Pools = &Ipc_PrivInstance1Chan1Pool0,
        },
    },
};
#if 0
Ipc_ShmChannelType Ipc_PrivInstance2ChanArray[] = {
    {
        .Manage = {
            .Pools = &Ipc_PrivInstance2Chan0Pool0,
        },
    },
    {
        .Manage = {
            .Pools = &Ipc_PrivInstance2Chan1Pool0,
        },
    },
};
Ipc_ShmChannelType Ipc_PrivInstance3ChanArray[] = {
    {
        .Manage = {
            .Pools = &Ipc_PrivInstance3Chan0Pool0,

        },
    },
    {
        .Manage = {
            .Pools = &Ipc_PrivInstance3Chan1Pool0,
        }
    },
};
#endif
Ipc_ShmChannelType* Ipc_InstanceChanPtrArray[IPC_MAX_INSTANCE_NUM] = {
    Ipc_PrivInstance0ChanArray,
    Ipc_PrivInstance1ChanArray,
    //Ipc_PrivInstance2ChanArray,
    //Ipc_PrivInstance3ChanArray,
};

/*======================================================================================================================
 *                                                 GLOBAL CONSTANTS
======================================================================================================================*/



/*======================================================================================================================
 *                                                 GLOBAL VARIABLES
======================================================================================================================*/
/**
 * @brief  the array that holds the base address of each ipc hardware
 */
uint32 RegBaseAddressArray[IPC_MAX_IPC_HW_NUM] = 
{
    IPC0_BASE,
    //IPC1_BASE,
};
/*======================================================================================================================
 *                                                FUNCTION DEFINITIONS
======================================================================================================================*/




