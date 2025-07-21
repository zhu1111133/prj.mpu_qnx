#ifndef IMPL_TYPE_ARA_UCM_PACKAGEMANAGEMENTSTATUSTYPE_H
#define IMPL_TYPE_ARA_UCM_PACKAGEMANAGEMENTSTATUSTYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2025. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/ucm/impl_type_packagemanagementstatustype.h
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
    namespace ucm {
        using PackageManagementStatusType = enum class PackageManagementStatusType:uint8_t {
                                               kIdle = 0U, 
                                               kReady = 1U, 
                                               kProcessing = 2U, 
                                               kActivating = 3U, 
                                               kActivated = 4U, 
                                               kRollingBack = 5U, 
                                               kRolledBack = 6U, 
                                               kCleaningUp = 7U, 
                                               kVerifying = 8U
                                             };
    }
}

#endif

