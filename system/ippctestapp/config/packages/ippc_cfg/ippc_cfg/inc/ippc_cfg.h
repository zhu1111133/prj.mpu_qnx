//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//=============================================================================


#ifndef IPPC_CFG_H
#define IPPC_CFG_H

#define IPPC_ATTR_META_DATA_ASILD  __attribute__((used, section(".ippc_shared")))
#define IPPC_ATTR_META_DATA_ASILB  __attribute__((used, section(".ippc_shared")))
#define IPPC_ATTR_DATA_ASILD       __attribute__((used, section(".ippc_shared"), aligned(IPPC_CACHELINE_SIZE)))
#define IPPC_ATTR_DATA_ASILB       __attribute__((used, section(".ippc_shared"), aligned(IPPC_CACHELINE_SIZE)))
// #include "ippc_registry/ippc_registry.h"

// extern SIppcRegistry           g_ippc_cfg_registry_mpc;


//! Function used to init ippc registries
extern void ippc_cfg_init(void);

#endif
