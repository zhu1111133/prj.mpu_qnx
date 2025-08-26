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
/// @file      extras/plugins/external_interfaces/trigger_out_state_machine/trigger_out_state_machine_interface_impl.cpp
/// @brief     State machine TriggerOut interface skeleton implementation file
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#define STM_LOG_CONTEXT EH

#include "trigger_out_state_machine_interface_impl.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/simple_stringstream.hpp"

using ara::sm::skeleton::TriggerOut_StateMachineSkeleton;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CTriggerOutServiceSkelImpl::CTriggerOutServiceSkelImpl(const String&  f_instanceSpecifier,
                                                       const String&  f_stateMachineName,
                                                       const uint32_t f_instanceID)
    : TriggerOut_StateMachineSkeleton(ara::core::InstanceSpecifier(f_instanceSpecifier))
    , m_stateMachineName(f_stateMachineName)
    , m_serviceInstanceId(f_instanceID)
    , m_requestFieldData_struct{}
{
    static_cast<void>(LOG_DEBUG());

    init();

    auto res{Notifier.RegisterGetHandler(
        [this]() -> ara::core::Future<ara::sm::StateMachineStateType> { return getStateRequestValue(); })};
    if (!res)
    {
        ara::core::ErrorCode error{res.Error()};
        LOG_ERROR() << "TriggerOut RegisterGetHandler failed: " << error.Message() << " [" << error.SupportData()
                    << "]";
    }

    // Start offering the ara::com service
    LOG_INFO() << "Starting service for TriggerOut interface with Instance ID: " << m_serviceInstanceId
               << " for state machine: " << m_stateMachineName;
    res = OfferService();
    if (res)
    {
        LOG_DEBUG() << "OfferService successful for " << m_serviceInstanceId;
    }
    else
    {
        ara::core::ErrorCode error{res.Error()};
        LOG_ERROR() << "OfferService failed for " << m_serviceInstanceId << ": " << error.Message() << " ["
                    << error.SupportData() << "]";
    }
}

CTriggerOutServiceSkelImpl::~CTriggerOutServiceSkelImpl()
{
    static_cast<void>(LOG_DEBUG());
    StopOfferService();
}

void CTriggerOutServiceSkelImpl::init()
{
    // Assign default values before starting the service
    static constexpr uint32_t MAX_SM_STATE_RESULT_LENGTH{100U};
    m_requestFieldData_struct.StateMachineStateResult.reserve(
        MAX_SM_STATE_RESULT_LENGTH);  // reserve mem. to avoid dynamic allocation
    m_requestFieldData_struct.StateMachineStateResult = "kInit";
    m_requestFieldData_struct.SMError                 = ara::sm::StateMachineStateErrorSet::kInTransition;

    auto res{Notifier.Update({})};
    if (!res)
    {
        ara::core::ErrorCode error{res.Error()};
        LOG_WARN() << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
}

ara::core::Future<ara::sm::StateMachineStateType> CTriggerOutServiceSkelImpl::getStateRequestValue(void)
{
    static_cast<void>(LOG_DEBUG());
    ara::core::Promise<ara::sm::StateMachineStateType> requestPromise{};
    ara::sm::StateMachineStateType                     requestFieldValue{};
    requestFieldValue = m_requestFieldData_struct;
    requestPromise.set_value(requestFieldValue);
    return requestPromise.get_future();
}

void CTriggerOutServiceSkelImpl::notifyUpdate(const String& f_state)
{
    LOG_DEBUG() << m_stateMachineName << ".TriggerOut set m_requestFieldData_struct.SMError to "
                << (f_state == ecucfg::INTRANSITION ? "kInTransition" : "kSuccess");
    if (f_state == ecucfg::INTRANSITION)
    {
        m_requestFieldData_struct.SMError = ara::sm::StateMachineStateErrorSet::kInTransition;
    }
    else
    {
        m_requestFieldData_struct.StateMachineStateResult = f_state;
        m_requestFieldData_struct.SMError                 = ara::sm::StateMachineStateErrorSet::kSuccess;
    }
    LOG_INFO() << m_stateMachineName << ".TriggerOut.Update(" << m_requestFieldData_struct.StateMachineStateResult
               << ", inTransition = "
               << (m_requestFieldData_struct.SMError == ara::sm::StateMachineStateErrorSet::kInTransition ? "true"
                                                                                                          : "false")
               << ")";
    auto res{Notifier.Update(m_requestFieldData_struct)};
    if (!res)
    {
        ara::core::ErrorCode error{res.Error()};
        LOG_ERROR() << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
