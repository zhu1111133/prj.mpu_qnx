#ifndef IMPL_TYPE_ARA_SM_SYSMODEERRORSET_H
#define IMPL_TYPE_ARA_SM_SYSMODEERRORSET_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_sysmodeerrorset.h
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
         * sysmode set error define
         */
        using SysModeErrorSet = enum class SysModeErrorSet:uint8_t {
                                   kSuccess = 0U, 
                                   /**********************************************
                                    * SysMode request was executed successfully
                                    */
                                   kInvalid = 1U
                                 };
    }
}

#endif

