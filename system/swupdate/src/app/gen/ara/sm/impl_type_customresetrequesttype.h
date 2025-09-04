#ifndef IMPL_TYPE_ARA_SM_CUSTOMRESETREQUESTTYPE_H
#define IMPL_TYPE_ARA_SM_CUSTOMRESETREQUESTTYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_customresetrequesttype.h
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
        /**********************************************
         * reset request type definition
         */
        using CustomResetRequestType = enum class CustomResetRequestType:uint8_t {
                                          RESET_NOW = 0U, 
                                          RESET_DELAY = 1U
                                        };
    }
}

#endif

