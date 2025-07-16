#ifndef IMPL_TYPE_ARA_SM_STATEMACHINESTATEERRORSET_H
#define IMPL_TYPE_ARA_SM_STATEMACHINESTATEERRORSET_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_statemachinestateerrorset.h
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
         * The potential errors values returned by exm when changing a StateMachine state
         */
        using StateMachineStateErrorSet = enum class StateMachineStateErrorSet:uint8_t {
                                             kSuccess = 0U, 
                                             /**********************************************
                                              * State Machine State change request succeeded
                                              */
                                             kInTransition = 1U, 
                                             /**********************************************
                                              * State Machine State change is undergoing
                                              */
                                             kFailed = 2U
                                           };
    }
}

#endif

