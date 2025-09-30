#ifndef IMPL_TYPE_ARA_SM_SYSMODETYPE_H
#define IMPL_TYPE_ARA_SM_SYSMODETYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_sysmodetype.h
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
         * sysmode define
         */
        using SysModeType = enum class SysModeType:uint8_t {
                               kSysModeNormal = 0U, 
                               /**********************************************
                                * SysMode Normal
                                */
                               kSysModeHOL = 1U, 
                               /**********************************************
                                * SysMode HOL
                                */
                               kSysModeHIL = 2U, 
                               /**********************************************
                                * SysMode HIL
                                */
                               kSysModeSWUpdate = 3U, 
                               /**********************************************
                                * SysMode SWUpdate
                                */
                               kSysModeDV = 4U, 
                               /**********************************************
                                * SysMode DV
                                */
                               kSysModeCF = 5U, 
                               /**********************************************
                                * SysMode CF
                                */
                               kSysModeEOL = 6U, 
                               /**********************************************
                                * SysMode EOL
                                */
                               kSysModeRCM = 7U, 
                               /**********************************************
                                * SysMode RCM
                                */
                               kSysModeInvalid = 0xFEU, 
                               /**********************************************
                                * SysMode InValid
                                */
                               kSysModeReserved = 0xFFU
                             };
    }
}

#endif

