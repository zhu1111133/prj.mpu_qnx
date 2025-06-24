#ifndef IMPL_TYPE_ARA_UCM_SWCLUSTERINFOTYPE_H
#define IMPL_TYPE_ARA_UCM_SWCLUSTERINFOTYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2025. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/ucm/impl_type_swclusterinfotype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "ara/ucm/impl_type_swclusterstatetype.h"
#include "ara/ucm/impl_type_strongrevisionlabelstring.h"
#include "ara/ucm/impl_type_swnametype.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace ucm {
        // RULECHECKER_comment(1, 5, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
        using SwClusterInfoType = struct SwClusterInfoType {
                                     ara::ucm::SwNameType Name;
                                     ara::ucm::StrongRevisionLabelString Version;
                                     ara::ucm::SwClusterStateType State;
                                   };
    }
}

#endif

