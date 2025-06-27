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

//=============================================================================
/// @file  ippc_cfg_mpc.c
//=============================================================================

// #ifdef __QNX__
#include "ippc_shm/ippc_shm.h"
// #else
// #include "ippc_registry/ippc_registry.h"
// #endif

#include "ippc_cfg_mpc_prv.h"


EIppcStatus ippc_cfg_mpc_attach_registry(SIppcRegistry* const f_registry)
{
// #ifdef __QNX__
// #warning "__QNX__ is defined"
    return ippc_shm_attach_registry_physical(f_registry, IPPC_CFG_RMPC_ADDR);
// #else
// #warning "__QNX__ is defined"
//    return ippc_registry_attach_xarch(f_registry, IPPC_CFG_RMPC_ADDR);
// #endif
}
