#ifndef IMPL_TYPE_ARA_SM_STATEMACHINESTATETYPE_H
#define IMPL_TYPE_ARA_SM_STATEMACHINESTATETYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_statemachinestatetype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_string.h"
#include "ara/sm/impl_type_statemachinestateerrorset.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace sm {
        // RULECHECKER_comment(1, 4, incomplete-data-member-construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
        using StateMachineStateType = struct StateMachineStateType {
                                         string StateMachineStateResult;
                                         ara::sm::StateMachineStateErrorSet SMError;
                                       };
    }
}

#endif

