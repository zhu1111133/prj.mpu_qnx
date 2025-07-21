//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/trigger_out_state_machine/trigger_out_state_machine_interface_impl.hpp
/// @brief     State machine TriggerOut interface skeleton implementation header file
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#ifndef TRIGGER_OUT_STATE_MACHINE_INTERFACE_IMPL_HPP_INCLUDED
#define TRIGGER_OUT_STATE_MACHINE_INTERFACE_IMPL_HPP_INCLUDED

#include "ara/sm/triggerout_statemachine_skeleton.h"
#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class CIEventHandler;

/// @brief  CTriggerOutServiceSkelImpl is the implementation class of the TriggerOut ara::sm interface
///         The Offer and Notifier are implemented in this class, they follow the guidelines of
///         skeleton generated file
/* RULECHECKER_comment(2, 1, check_class_inconsistent_definitions,
"The class is defined nowhere else", false);*/
class CTriggerOutServiceSkelImpl : public ara::sm::skeleton::TriggerOut_StateMachineSkeleton
{
public:
    /// @brief          CTriggerOutServiceSkelImpl constructor
    ///
    /// @param f_instanceSpecifier Skeleton service instance specifier to be offered
    /// @param f_stateMachineName state machine that is mapped to the triggerOut serviceID
    /// @param f_instanceID Skeleton service instance ID
    CTriggerOutServiceSkelImpl(const String&  f_instanceSpecifier,
                               const String&  f_stateMachineName,
                               const uint32_t f_instanceID);

    /// @brief          Called to destroy the CTriggerOutServiceSkelImpl object
    ~CTriggerOutServiceSkelImpl() override;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CTriggerOutServiceSkelImpl);

    /// @brief      Send Notifier filed update
    /// @details    This function sends the Update notification to ara::sm clients. This function is called whenever
    /// state machine service is transitioning from one state to another
    /// @param[in]  f_state: The next state value or inTransition
    void notifyUpdate(const String& f_state);

    /// @brief Initializes the TriggerOut_StateMachineSkeleton Notifier
    void init();

    /// @brief Function to get the requested state value of TriggerOut_StateMachineSkeleton Field
    ara::core::Future<ara::sm::StateMachineStateType> getStateRequestValue(void);

    // We define an allocator used later to allocate the promise.
    ara::core::pmr::polymorphic_allocator<ara::sm::StateMachineStateType> promiseAllocator_{bosch::vrte::stm::StmMemoryPool::get().get_memory_resource()};

protected:
    String                         m_stateMachineName;
    uint32_t                       m_serviceInstanceId;
    ara::sm::StateMachineStateType m_requestFieldData_struct;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // TRIGGER_OUT_STATE_MACHINE_INTERFACE_IMPL_HPP_INCLUDED
