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

#include "ippc/ippc_error_buffer.h"

#include "ippc_cfg.h"
#include "ippc_cfg_mpc.h"
// #include "ippc_cfg_mpc_registry_init.h"


SIppcRegistry           g_ippc_cfg_registry_mpc;
static SIppcErrorBuffer g_ippc_cfg_error_buffer;


void ippc_cfg_init(void)
{
    //ippc_error_buffer_init(&g_ippc_cfg_error_buffer);
    //ippc_cfg_mpc_init();
    (void) ippc_cfg_mpc_attach_registry(&g_ippc_cfg_registry_mpc);
}


void ippc_error_handler(const EIppcError f_errorid,
                       const void* const f_error_ptr_00,
                       const void* const f_error_ptr_01)
{
    ippc_error_buffer_push(&g_ippc_cfg_error_buffer, f_errorid, f_error_ptr_00, f_error_ptr_01);
}
