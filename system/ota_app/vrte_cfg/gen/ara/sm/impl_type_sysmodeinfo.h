#ifndef IMPL_TYPE_ARA_SM_SYSMODEINFO_H
#define IMPL_TYPE_ARA_SM_SYSMODEINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_sysmodeinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "ara/sm/impl_type_sysmodeerrorset.h"
#include "ara/sm/impl_type_sysmodetype.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace sm {
        /**********************************************
         * sysmode set result and error define
         */
        // RULECHECKER_comment(1, 5, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
        using SysModeInfo = struct SysModeInfo {
                               ara::sm::SysModeType SysModeSetCurVal;
                               ara::sm::SysModeType SysModeSetPerVal;
                               ara::sm::SysModeErrorSet SysModeSetError;
                             };
    }
}

#endif

