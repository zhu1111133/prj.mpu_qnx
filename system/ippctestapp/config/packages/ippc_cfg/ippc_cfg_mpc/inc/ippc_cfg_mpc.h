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
/// @brief *ippc_cfg_mpc.h* provides interface definition for all ports configured
/// in the mpc IPPC registry.
///
/// @details To be used by all IPPC senders and receivers on this registry.
//=============================================================================
/// @file  ippc_cfg_mpc.h
//=============================================================================

#ifndef IPPC_CFG_MPC_H
#define IPPC_CFG_MPC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "ippc_registry/ippc_registry.h"

#if defined(__ghs__) || defined(__clang__) || defined(RBA_VECU_ENABLED)
// only accessible from RTAOS R5
extern SIppcRegistry g_ippc_cfg_registry_mpc;
#endif

#ifdef __cplusplus
} // extern "C"
#endif


// Ports configuration

//=============================================================================
/// @brief Port ID for *mpc_testApp_mcu_to_mpu*
///
/// @details Port description: test Port to send data from mcu to mpu

// Port ASIL: ASILB
// Data type:
//    include: rbdytestapptypes.h
//    type: rbdytestappIppc_Reqbuffer_tst
//    cmake_target: rbdytestapptypes::rbdytestapptypes
//    cmake_package: rbdytestapptypes
// Chunk count: 3
// Sender: rbDyMcuSender (RPU)
// Receivers:
//    - rbDyMpuReceiver (APU, ASILB)
#define IPPC_CFG_RMPC_PORTID_MPC_TESTAPP_MCU_TO_MPU 0xBB9E4330U

/// @brief Receiver ID for application *rbDyMpuReceiver* on port *mpc_testApp_mcu_to_mpu*
#define IPPC_CFG_RMPC_PORTID_MPC_TESTAPP_MCU_TO_MPU_RECEIVER_RBDYMPURECEIVER 0U

//=============================================================================
/// @brief Port ID for *mpc_testApp_mpu_to_mcu*
///
/// @details Port description: test Port to send data from mpu to mcu

// Port ASIL: ASILB
// Data type:
//    include: rbdytestapptypes.h
//    type: rbdytestappIppc_RespBuffer_tst
//    cmake_target: rbdytestapptypes::rbdytestapptypes
//    cmake_package: rbdytestapptypes
// Chunk count: 3
// Sender: rbDyMpuSender (APU)
// Receivers:
//    - rbDyMcuReceiver (RPU, ASILB)
#define IPPC_CFG_RMPC_PORTID_MPC_TESTAPP_MPU_TO_MCU 0xED7E33FDU

/// @brief Receiver ID for application *rbDyMcuReceiver* on port *mpc_testApp_mpu_to_mcu*
#define IPPC_CFG_RMPC_PORTID_MPC_TESTAPP_MPU_TO_MCU_RECEIVER_RBDYMCURECEIVER 0U


//=============================================================================
// Function prototypes

/// @brief Attach to global **mpc** registry.
///
/// @details This function attaches the local registry struct to the global registry,
/// abstracting its fixed address. This reduces impacts to pre-built software components
/// even in the case the registry address changes.
///
/// @note Only available on QNX and FreeRTOS.
///
/// On QNX it must be called once per process, before the registry can be used.
///
/// On FreeRTOS only once during startup, therefore this is taken care by
/// integration and must not be called from applications.
///
/// @param f_registry Pointer to the local registry struct.
///

#ifdef __cplusplus
extern "C" {
#endif

EIppcStatus ippc_cfg_mpc_attach_registry(SIppcRegistry* const f_registry);

#ifdef __cplusplus
} // extern "C"
#endif


#endif //IPPC_CFG_MPC_H
