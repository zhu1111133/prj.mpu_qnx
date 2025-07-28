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
/// @file      extras/plugins/external_interfaces/state_machine_service/state_machine_service_interface_impl.cpp
/// @brief     StateMachineService skeleton implementation file
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#define STM_LOG_CONTEXT EH

#include "state_machine_service_interface_impl.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

using ara::sm::skeleton::StateMachineServiceSkeleton;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

const ara::sm::stmStateManagementErrorType StateMachineServiceSkelImpl::STATUS_UPDATE_IN_PROGRESS{15U};

StateMachineServiceSkelImpl::StateMachineServiceSkelImpl(const String&          f_instanceSpecifier,
                                                         const StateMachineMap& f_smsMap,
                                                         CallbackFunction       f_callback)
    : StateMachineServiceSkeleton(ara::core::InstanceSpecifier(f_instanceSpecifier))
    , m_serviceInstanceId(f_smsMap.m_serviceId)
    , m_stateMachineName(f_smsMap.m_stateMachineName)
    , m_callback(f_callback)
    , m_promises{}
    , m_mutexPromise{} // HEAP_DOCUMENTATION: https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-Communication/com-communication-manager/latest/docs/product_documentation/howTos/user_interaction/proxy_skeleton_heapfree_methods.html
{
    static_cast<void>(LOG_DEBUG());
}

StateMachineServiceSkelImpl::~StateMachineServiceSkelImpl()
{
    static_cast<void>(LOG_DEBUG());
    StopOfferService();
    std::lock_guard<std::mutex> lock{m_mutexPromise};
    // Clean up allocated promises
    m_promises.clear();
}

bool StateMachineServiceSkelImpl::start()
{
    // Start offering the ara::com service
    LOG_INFO() << "Starting service for StateMachineService interface with Instance ID " << static_cast<unsigned>(m_serviceInstanceId);
    auto res{OfferService()}; // HEAP_DOCUMENTATION: https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-StateManagement/stm-project-daemon/latest/docs/architecture/Concepts/StateMachine/sms_concept.html#handling-of-statemachineservice-instances-lifecycle
    if (res)
    {
        LOG_DEBUG() << "OfferService successful for " << static_cast<unsigned>(m_serviceInstanceId);
        return true;
    }
    else
    {
        ara::core::ErrorCode error{res.Error()};
        LOG_ERROR() << "OfferService failed for " << static_cast<unsigned>(m_serviceInstanceId) << ": " << error.Message() << " ["
                    << error.SupportData() << "]";
        return false;
    }
}

void StateMachineServiceSkelImpl::setRequestStateStatus(const uint8_t f_status)
{
    LOG_DEBUG() << "RequestState response from SMM is " << static_cast<int>(f_status);
    std::lock_guard<std::mutex> lock{m_mutexPromise};
    // Set first unset promise
    for (auto& entry : m_promises)
    {
        if (!entry.second)
        {
            entry.first->set_value(ara::sm::OutputRequestState{f_status});
            entry.second = true;
            break;
        }
    }
}

PromisePtr StateMachineServiceSkelImpl::addPromise()
{
    std::lock_guard<std::mutex> lock{m_mutexPromise};
    // Create promise pointer by passing the allocator as an argument to be used by contructor of promise.
    auto promise_ptr{stm_make_shared<PromisePtr::element_type>(promiseAllocator_)};

    if (nullptr != promise_ptr)
    {
        m_promises.emplace_back(promise_ptr, false);
    }
    return promise_ptr;
}

void StateMachineServiceSkelImpl::removeSetPromises()
{
    std::lock_guard<std::mutex> lock{m_mutexPromise};
    for (auto it{m_promises.begin()}; it != m_promises.end();)
    {
        if (it->second)
        {
            // coverity[autosar_cpp14_a23_0_1_violation:FALSE] #54112: 'it' is explicitly cast to const_iterator.
            it = m_promises.erase(it);  // Remove the promise from the map
        }
        else
        {
            ++it;
        }
    }
}

ara::core::Future<ara::sm::OutputRequestState>
StateMachineServiceSkelImpl::RequestState(const ara::sm::TransitionRequestType f_input)
{
    LOG_DEBUG() << "Skeleton RequestState called for instanceID: " << static_cast<unsigned>(m_serviceInstanceId)
                << " with trigger: " << f_input;

    removeSetPromises();

    if (m_blockedForSota)
    {
        LOG_DEBUG() << quote(m_stateMachineName) << " is blocked during this SOTA update.";
        ara::core::Promise<ara::sm::OutputRequestState> promise{};
        promise.set_value(ara::sm::OutputRequestState{STATUS_UPDATE_IN_PROGRESS});
        return promise.get_future();
    }
    else
    {
        // Invoke the callback function including the mapped state machine name and the requested state
        auto promise{addPromise()};
        m_callback(m_stateMachineName, f_input);
        return promise->get_future();
    }
}

void StateMachineServiceSkelImpl::blockForSota(bool f_block)
{
    m_blockedForSota = f_block;
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
