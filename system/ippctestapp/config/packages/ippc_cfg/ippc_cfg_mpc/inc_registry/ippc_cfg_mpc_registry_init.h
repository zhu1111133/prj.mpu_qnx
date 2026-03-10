//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2024-2025 by Robert Bosch GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//=============================================================================
/// @file  ippc_cfg_mpc_registry_init.h
//=============================================================================
//
// This file is NOT intended for direct inclusion in applications. It is
// used only at the setup of the global registry. Which is must be done
// only once per system and is responsibility of IPPC CSW integration
//
//=============================================================================

#ifndef IPPC_CFG_MPC_REGISTRY_INIT_H
#define IPPC_CFG_MPC_REGISTRY_INIT_H

// #ifdef IPPC_CFG_MPC_REGISTRY_INIT_ENABLED

#ifdef __cplusplus
extern "C" {
#endif

#include "ippc_cfg.h"
#include "ippc_cfg_mpc.h"

#include "ippc/ippc_buffer_debug.h"
#include "ippc_registry/ippc_registry.h"
#include "ippc_hw/ippc_hw.h"


/// @brief Number of ports on mpc registry
#define IPPC_REGISTRY_MPC_SIZE    (2U)

#define IPPC_ATTR_REGISTRY_MPC   __attribute__((used, section(".bss.ippc_registry_mpc.asilD")))

/// @brief mpc registry meta data
static SIppcRegistryMeta g_ippc_cfg_registry_meta_mpc IPPC_ATTR_REGISTRY_MPC;

/// @brief Array of entries in mpc registry
static SIppcRegistryEntry g_ippc_cfg_registry_entries_mpc[IPPC_REGISTRY_MPC_SIZE] IPPC_ATTR_META_DATA_ASILD; /* PRQA S 3678 # Modified via IPPC function calls. */

//=============================================================================
// Variables and macros for mpc_testApp_mcu_to_mpu
#define IPPC_CFG_RMPC_MPC_TESTAPP_MCU_TO_MPU_CHUNKS 3U

#include "rbdytestapptypes.h"
#define IPPC_CFG_RMPC_MPC_TESTAPP_MCU_TO_MPU_TYPE_SIZE sizeof(rbdytestappIppc_Reqbuffer_tst)
#define IPPC_CFG_RMPC_MPC_TESTAPP_MCU_TO_MPU_BUFFER_SIZE IPPC_CALC_BUFFER_SIZE(IPPC_CFG_RMPC_MPC_TESTAPP_MCU_TO_MPU_TYPE_SIZE, IPPC_CFG_RMPC_MPC_TESTAPP_MCU_TO_MPU_CHUNKS)

// buffer where data is stored
static IPPC_DEFINE_BUFFER(g_ippc_cfg_mpc_buffer_mpc_testapp_mcu_to_mpu, IPPC_CFG_RMPC_MPC_TESTAPP_MCU_TO_MPU_TYPE_SIZE, IPPC_CFG_RMPC_MPC_TESTAPP_MCU_TO_MPU_CHUNKS) IPPC_ATTR_DATA_ASILB; /* PRQA S 3678 # Modified via IPPC function calls. */

// metadata that describes the buffer
static SIppcBufferMeta    g_ippc_cfg_mpc_buffer_meta_mpc_testapp_mcu_to_mpu IPPC_ATTR_META_DATA_ASILB;

// metadata describing sender port
static SIppcSenderMeta    g_ippc_cfg_mpc_sender_meta_mpc_testapp_mcu_to_mpu IPPC_ATTR_META_DATA_ASILB;

// metadata describing receiver ports
static SIppcReceiverMeta  g_ippc_cfg_mpc_receiver_meta_mpc_testapp_mcu_to_mpu_rbdympureceiver IPPC_ATTR_META_DATA_ASILB;

// generate debug struct to help debugging via GDB / T32
IPPC_BUFFER_GEN_DEBUG(ippc_cfg_mpc_mpc_testapp_mcu_to_mpu_debug, rbdytestappIppc_Reqbuffer_tst, IPPC_CFG_RMPC_MPC_TESTAPP_MCU_TO_MPU_CHUNKS); /* PRQA S 3229 # This variable is to be read by the debugger. */


//=============================================================================
// Variables and macros for mpc_testApp_mpu_to_mcu
#define IPPC_CFG_RMPC_MPC_TESTAPP_MPU_TO_MCU_CHUNKS 3U

#include "rbdytestapptypes.h"
#define IPPC_CFG_RMPC_MPC_TESTAPP_MPU_TO_MCU_TYPE_SIZE sizeof(rbdytestappIppc_RespBuffer_tst)
#define IPPC_CFG_RMPC_MPC_TESTAPP_MPU_TO_MCU_BUFFER_SIZE IPPC_CALC_BUFFER_SIZE(IPPC_CFG_RMPC_MPC_TESTAPP_MPU_TO_MCU_TYPE_SIZE, IPPC_CFG_RMPC_MPC_TESTAPP_MPU_TO_MCU_CHUNKS)

// buffer where data is stored
static IPPC_DEFINE_BUFFER(g_ippc_cfg_mpc_buffer_mpc_testapp_mpu_to_mcu, IPPC_CFG_RMPC_MPC_TESTAPP_MPU_TO_MCU_TYPE_SIZE, IPPC_CFG_RMPC_MPC_TESTAPP_MPU_TO_MCU_CHUNKS) IPPC_ATTR_DATA_ASILB; /* PRQA S 3678 # Modified via IPPC function calls. */

// metadata that describes the buffer
static SIppcBufferMeta    g_ippc_cfg_mpc_buffer_meta_mpc_testapp_mpu_to_mcu IPPC_ATTR_META_DATA_ASILB;

// metadata describing sender port
static SIppcSenderMeta    g_ippc_cfg_mpc_sender_meta_mpc_testapp_mpu_to_mcu IPPC_ATTR_META_DATA_ASILB;

// metadata describing receiver ports
static SIppcReceiverMeta  g_ippc_cfg_mpc_receiver_meta_mpc_testapp_mpu_to_mcu_rbdymcureceiver IPPC_ATTR_META_DATA_ASILB;

// generate debug struct to help debugging via GDB / T32
IPPC_BUFFER_GEN_DEBUG(ippc_cfg_mpc_mpc_testapp_mpu_to_mcu_debug, rbdytestappIppc_RespBuffer_tst, IPPC_CFG_RMPC_MPC_TESTAPP_MPU_TO_MCU_CHUNKS); /* PRQA S 3229 # This variable is to be read by the debugger. */




//=============================================================================
/// @brief Initialization for port: *mpc_testApp_mcu_to_mpu*
/// @details Port description: test Port to send data from mcu to mpu
/// Port ASIL: ASILB
/// Data type:
///    include: rbdytestapptypes.h
///    type: rbdytestappIppc_Reqbuffer_tst
///    cmake_target: rbdytestapptypes::rbdytestapptypes
///    cmake_package: rbdytestapptypes
/// Chunk count: 3
/// Sender: rbDyMcuSender (RPU)
/// Receivers:
///    - rbDyMpuReceiver (APU, ASILB)
static inline void ippc_cfg_mpc_mpc_testapp_mcu_to_mpu_init(void)
{
    // init buffer meta data
    (void)ippc_buffer_meta_init(&g_ippc_cfg_mpc_buffer_meta_mpc_testapp_mcu_to_mpu, //ptr to meta data struct
        g_ippc_cfg_mpc_buffer_mpc_testapp_mcu_to_mpu, //ptr to buffer
        IPPC_CFG_RMPC_MPC_TESTAPP_MCU_TO_MPU_BUFFER_SIZE,  //size of the buffer
        IPPC_CFG_RMPC_MPC_TESTAPP_MCU_TO_MPU_TYPE_SIZE, //size of the payload
        IPPC_CFG_RMPC_MPC_TESTAPP_MCU_TO_MPU_CHUNKS, //number of chunks in the buffer
        E_IPPC_NON_CACHED);

    // init receiver meta data
    ippc_receiver_meta_init(&g_ippc_cfg_mpc_receiver_meta_mpc_testapp_mcu_to_mpu_rbdympureceiver);
    // init sender metadata
    (void)ippc_sender_meta_init(&g_ippc_cfg_mpc_sender_meta_mpc_testapp_mcu_to_mpu, &g_ippc_cfg_mpc_buffer_meta_mpc_testapp_mcu_to_mpu);

    // connect sender and receiver
    (void)ippc_sender_meta_connect(&g_ippc_cfg_mpc_sender_meta_mpc_testapp_mcu_to_mpu, &g_ippc_cfg_mpc_receiver_meta_mpc_testapp_mcu_to_mpu_rbdympureceiver);
    // add port system into registry
    (void)ippc_registry_add(&g_ippc_cfg_registry_mpc, &g_ippc_cfg_mpc_sender_meta_mpc_testapp_mcu_to_mpu, IPPC_CFG_RMPC_PORTID_MPC_TESTAPP_MCU_TO_MPU);

    // attach debug struct to buffer meta data
    IPPC_BUFFER_DEBUG_ATTACH_BUFFER(ippc_cfg_mpc_mpc_testapp_mcu_to_mpu_debug, rbdytestappIppc_Reqbuffer_tst, IPPC_CFG_RMPC_MPC_TESTAPP_MCU_TO_MPU_CHUNKS, &g_ippc_cfg_mpc_buffer_meta_mpc_testapp_mcu_to_mpu)
}

//=============================================================================
/// @brief Initialization for port: *mpc_testApp_mpu_to_mcu*
/// @details Port description: test Port to send data from mpu to mcu
/// Port ASIL: ASILB
/// Data type:
///    include: rbdytestapptypes.h
///    type: rbdytestappIppc_RespBuffer_tst
///    cmake_target: rbdytestapptypes::rbdytestapptypes
///    cmake_package: rbdytestapptypes
/// Chunk count: 3
/// Sender: rbDyMpuSender (APU)
/// Receivers:
///    - rbDyMcuReceiver (RPU, ASILB)
static inline void ippc_cfg_mpc_mpc_testapp_mpu_to_mcu_init(void)
{
    // init buffer meta data
    (void)ippc_buffer_meta_init(&g_ippc_cfg_mpc_buffer_meta_mpc_testapp_mpu_to_mcu, //ptr to meta data struct
        g_ippc_cfg_mpc_buffer_mpc_testapp_mpu_to_mcu, //ptr to buffer
        IPPC_CFG_RMPC_MPC_TESTAPP_MPU_TO_MCU_BUFFER_SIZE,  //size of the buffer
        IPPC_CFG_RMPC_MPC_TESTAPP_MPU_TO_MCU_TYPE_SIZE, //size of the payload
        IPPC_CFG_RMPC_MPC_TESTAPP_MPU_TO_MCU_CHUNKS, //number of chunks in the buffer
        E_IPPC_NON_CACHED);

    // init receiver meta data
    ippc_receiver_meta_init(&g_ippc_cfg_mpc_receiver_meta_mpc_testapp_mpu_to_mcu_rbdymcureceiver);
    // init sender metadata
    (void)ippc_sender_meta_init(&g_ippc_cfg_mpc_sender_meta_mpc_testapp_mpu_to_mcu, &g_ippc_cfg_mpc_buffer_meta_mpc_testapp_mpu_to_mcu);

    // connect sender and receiver
    (void)ippc_sender_meta_connect(&g_ippc_cfg_mpc_sender_meta_mpc_testapp_mpu_to_mcu, &g_ippc_cfg_mpc_receiver_meta_mpc_testapp_mpu_to_mcu_rbdymcureceiver);
    // add port system into registry
    (void)ippc_registry_add(&g_ippc_cfg_registry_mpc, &g_ippc_cfg_mpc_sender_meta_mpc_testapp_mpu_to_mcu, IPPC_CFG_RMPC_PORTID_MPC_TESTAPP_MPU_TO_MCU);

    // attach debug struct to buffer meta data
    IPPC_BUFFER_DEBUG_ATTACH_BUFFER(ippc_cfg_mpc_mpc_testapp_mpu_to_mcu_debug, rbdytestappIppc_RespBuffer_tst, IPPC_CFG_RMPC_MPC_TESTAPP_MPU_TO_MCU_CHUNKS, &g_ippc_cfg_mpc_buffer_meta_mpc_testapp_mpu_to_mcu)
}


static inline void ippc_cfg_mpc_init(void)
{
    ippc_registry_meta_init(&g_ippc_cfg_registry_meta_mpc, g_ippc_cfg_registry_entries_mpc, IPPC_REGISTRY_MPC_SIZE);
    // attach registry to registry meta data
    (void)ippc_registry_attach(&g_ippc_cfg_registry_mpc, &g_ippc_cfg_registry_meta_mpc);

    ippc_cfg_mpc_mpc_testapp_mcu_to_mpu_init();
    ippc_cfg_mpc_mpc_testapp_mpu_to_mcu_init();
    ippc_registry_finalize(&g_ippc_cfg_registry_mpc);
}


#ifdef __cplusplus
} // extern "C"
#endif


#endif // IPPC_CFG_MPC_REGISTRY_INIT_H
