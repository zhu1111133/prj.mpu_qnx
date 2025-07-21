#ifndef IMPL_TYPE_ARA_UCM_SWPACKAGEINFOTYPE_H
#define IMPL_TYPE_ARA_UCM_SWPACKAGEINFOTYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2025. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/ucm/impl_type_swpackageinfotype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>
#include "ara/ucm/impl_type_swpackagestatetype.h"
#include "ara/ucm/impl_type_transferidtype.h"
#include "ara/ucm/impl_type_strongrevisionlabelstring.h"
#include "ara/ucm/impl_type_swnametype.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace ucm {
        // RULECHECKER_comment(1, 8, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
        using SwPackageInfoType = struct SwPackageInfoType {
                                     ara::ucm::SwNameType Name;
                                     ara::ucm::StrongRevisionLabelString Version;
                                     ara::ucm::TransferIdType TransferID;
                                     uint64_t ConsecutiveBytesReceived;
                                     uint64_t ConsecutiveBlocksReceived;
                                     ara::ucm::SwPackageStateType State;
                                   };
    }
}

#endif

