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
/// @file      extras/plugins/external_interfaces/state_machine_service/state_machine_service_interface_impl.hpp
/// @brief     StateMachineService interface skeleton implementation header file
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#ifndef STATE_MACHINE_SERVICE_INTERFACE_IMPL_HPP_INCLUDED
#define STATE_MACHINE_SERVICE_INTERFACE_IMPL_HPP_INCLUDED

#include "ara/sm/statemachineservice_skeleton.h"
#include "bosch/vrte/stm/types.hpp"
#include "ara/core/pmr/safe_memory_resource.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

// Define a type for promise pointer
using PromisePtr = std::shared_ptr<ara::core::Promise<ara::sm::OutputRequestState>>;
// Define a type for the list items
using PromiseListItem = std::pair<PromisePtr, bool>;

/// @brief  StateMachineServiceSkelImpl is the implementation class of the StateMachineService ara::sm interface
///         The Offer and RequestState are implemented in this class, they follow the guidelines of
///         skeleton generated file
class StateMachineServiceSkelImpl : public ara::sm::skeleton::StateMachineServiceSkeleton
{
public:
    /// @brief      Callback function that is invoked whenever a RequestState is received the first parameter represents
    /// the state machine name and the second represents the trigger that we received from the proxy
    using CallbackFunction = std::function<void(String, uint32_t)>;

    /// @brief          StateMachineServiceSkelImpl constructor
    /// @details        Constructor of StateMachineService interface implementation
    ///
    /// @param f_instanceSpecifier Skeleton service instance specifier to be offered
    /// @param f_smsMap A map between state machine name and the service instace ID
    /// @param f_callback callback function
    StateMachineServiceSkelImpl(const String&          f_instanceSpecifier,
                                const StateMachineMap& f_smsMap,
                                CallbackFunction       f_callback);

    /// @brief          Called to destroy the StateMachineServiceSkelImpl object
    ~StateMachineServiceSkelImpl() override;

    /// @brief Start offering the interface
    /// @return             true on success
    bool start();

    /// @brief StateMachineServiceSkeleton RequestState method
    /// @param f_input trigger received from client
    ara::core::Future<ara::sm::OutputRequestState> RequestState(const ara::sm::TransitionRequestType f_input) override;

    /// @brief Setter for RequestState promise
    /// @param f_status status received from state machine manager
    void setRequestStateStatus(const uint8_t f_status);

    // @brief  Function adds a new promise to the map and returns a pointer to it
    /// @return promise pointer
    PromisePtr addPromise();

    // @brief  Function removes satisfied promises
    void removeSetPromises();

    /// @brief Set a flag, so that every request to this interface is returned with
    ///        a STATUS_UPDATE_IN_PROGRESS error message.
    /// @param f_block          true ... interface returns UpdateInProgress error
    ///                         false ... interface accepts requests again
    void blockForSota(bool f_block = true);

protected:
    uint32_t              m_serviceInstanceId;
    String                m_stateMachineName;
    CallbackFunction      m_callback;
    List<PromiseListItem> m_promises;
    std::mutex            m_mutexPromise;

    /// Whether the interface is currently blocked due to an ongoing SOTA step.
    bool m_blockedForSota{false};

    static const ara::sm::stmStateManagementErrorType STATUS_UPDATE_IN_PROGRESS;

    // Memory resource used by the allocator. It has to be made sure that it outlives both promise and future
    ara::core::pmr::safe_memory_resource promiseResource_{ara::core::pmr::get_storage_requirement_of_promise<PromisePtr::element_type,5>()};
    // Allocator used to allocate promise. It has to be made sure that it outlives both promise and future
    ara::core::pmr::polymorphic_allocator<PromisePtr::element_type> promiseAllocator_{&promiseResource_};

};


}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // STATE_MACHINE_SERVICE_INTERFACE_IMPL_HPP_INCLUDED
