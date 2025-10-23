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

#include <stdio.h>
#include <stdint.h>

#include "ippc_cfg_mpc.h"

//function to handler errors (need to be implemented by the user)
void ippc_error_handler(const EIppcError f_errorid,
                              const void* const f_error_ptr_00,
                              const void* const f_error_ptr_01)
{
    printf("IPPC error! Error ID: %u Ptr: 0x%zx 0x%zx\n", f_errorid, (size_t)f_error_ptr_00, (size_t)f_error_ptr_01);
}

// int main(void) {
//     printf("IPPC_CFG_RMPC_PORTID_MPC_TESTAPP_MCU_TO_MPU_RECEIVER_RBDYMPURECEIVER: %d\n", IPPC_CFG_RMPC_PORTID_MPC_TESTAPP_MCU_TO_MPU_RECEIVER_RBDYMPURECEIVER);

// #if (defined(__clang__) || defined(__QNX__))
//     SIppcRegistry registry;
//     ippc_cfg_mpc_attach_registry(&registry);
// #endif

//     return 0;
// }
