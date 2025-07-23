#ifndef IMPL_TYPE_ARA_COM_SECOC_VERIFICATIONSTATUSCONTAINER_H
#define IMPL_TYPE_ARA_COM_SECOC_VERIFICATIONSTATUSCONTAINER_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2025. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/com/secoc/impl_type_verificationstatuscontainer.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>
#include "ara/com/secoc/impl_type_verificationstatusresult.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace com {
        namespace secoc {
            // RULECHECKER_comment(1, 5, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
            using VerificationStatusContainer = struct VerificationStatusContainer {
                                                   uint16_t freshnessValueID;
                                                   ara::com::secoc::VerificationStatusResult verificationStatus;
                                                   uint16_t secOCDataId;
                                                 };
        }
    }
}

#endif

