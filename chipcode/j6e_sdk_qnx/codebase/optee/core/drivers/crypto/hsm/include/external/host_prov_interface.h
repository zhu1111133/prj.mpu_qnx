/**
 * @file host_prov_interface.h
 *
 * @NO{S06E08C11}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef _HOST_PROV_INTERFACE_H_
#define _HOST_PROV_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>
/*======================================================================================================================
 *                                                       MACROS
======================================================================================================================*/
/*
 * @def HOST_PROV_IPC_CMD_EFUSEMAP
 * host prov ipc command
 */
#define HOST_PROV_IPC_CMD_EFUSEMAP 0 /**< host prov init command */

/*
 * @def HOST_PROV_IPC_CMD_FINISH
 * host prov ipc command
 */
#define HOST_PROV_IPC_CMD_FINISH 1 /**< host prov auth command */

/*
 * @def HOST_PROV_IPC_CMD_SET_MODE
 * host prov ipc command
 */
#define HOST_PROV_IPC_CMD_SET_MODE 2 /**< host prov set mode command */

/*
 * @def HOST_PROV_IPC_CMD_GET_CHIPMODE
 * host prov ipc command
 */
#define HOST_PROV_IPC_CMD_GET_CHIPMODE 3 /**< host prov get chipmode command */

/*
 * @def HOST_PROV_IPC_CMD_GET_PROVSTA
 * host prov ipc command
 */
#define HOST_PROV_IPC_CMD_GET_PROVSTA 4 /**< host prov get prov status command */

/*
 * @def HOST_UPDATEFW_CMD_REPLY_MASK
 * host prov ipc reply command mask
 */
#define HOST_PROV_CMD_REPLY_MASK 0xff00 /**< host prov cmd reply mask */

/*======================================================================================================================
 *                                        TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/

/**
 * @struct HostProvKeyMap
 * Define the descriptor of host image info.
 * @NO{S06E08C11}
 */
typedef struct
{
    uint64_t KeymapPaddr;  /**< host prov KeymapPaddr */
    uint32_t KeymapBufSize;    /**< host prov KeymapSize */
} HostProvKeyMap;

/**
 * @struct HostProvSrvType
 * Define the descriptor of host prov ipc info.
 * @NO{S06E08C11}
 */
typedef struct
{
    uint32_t Cmd; /**< host prov ipc cmd */
    union {
        HostProvKeyMap HostProvKeyMapReq; /**< host prov keymap req info */
        uint32_t Mode;                      /**< host prov mode req info */
		uint32_t ProvSta;                      /**< host prov mode req info */
    } HostProvSrv;                        /**< host prov ipc cmd */
} HostProvSrvType;

#endif // _HOST_PROV_INTERFACE_H_
