#ifndef IMPL_TYPE_ARA_SM_APPMSTATETYPE_H
#define IMPL_TYPE_ARA_SM_APPMSTATETYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_appmstatetype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace sm {
        using AppMStateType = enum class AppMStateType:uint8_t {
                                 APPM_INIT = 1U, 
                                 APPM_INIT_DONE = 2U, 
                                 APPM_OPERATIONAL = 4U, 
                                 APPM_DEINIT_PREPARE = 10U, 
                                 APPM_MAX = 14U
                               };
    }
}

#endif

