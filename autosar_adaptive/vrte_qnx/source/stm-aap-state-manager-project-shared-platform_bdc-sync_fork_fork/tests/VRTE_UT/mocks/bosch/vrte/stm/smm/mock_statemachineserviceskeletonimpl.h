// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/smm/mock_statemachineserviceskeletonimpl.h
/// @brief     Mock implementation of StateMachineServiceSkelImpl
/// @copyright DENSO Corporation 2018-2023
/// @author    PiNTeam
//
//=============================================================================

#ifndef MOCK_STATEMACHINESERVICESKELETONIMPL_H_INCLUDED
#define MOCK_STATEMACHINESERVICESKELETONIMPL_H_INCLUDED

#include "ara/sm/statemachineservice_skeleton.h"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include "external_interfaces/state_machine_service/state_machine_service_interface_impl.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// @brief: Mock implementation of StateMachineServiceSkelImpl
class Mock_StateMachineServiceSkelImpl
{
public:
    MOCK_METHOD1(RequestState, ara::core::Future<ara::sm::OutputRequestState>(const ara::sm::TransitionRequestType));
    MOCK_METHOD1(setRequestStateStatus, void(const uint8_t));
    MOCK_METHOD1(blockForSota, void(bool));
    MOCK_METHOD0(start, bool(void));
};

Mock_StateMachineServiceSkelImpl* g_mockStateMachineServiceSkelImpl = nullptr;

StateMachineServiceSkelImpl::StateMachineServiceSkelImpl(const String&    f_instanceSpecifier,
                                                         const StateMachineMap& f_smsMap,
                                                         CallbackFunction f_callback)
    : StateMachineServiceSkeleton(ara::core::InstanceSpecifier(f_instanceSpecifier))
    , m_serviceInstanceId(f_smsMap.m_serviceId)
    , m_stateMachineName(f_smsMap.m_stateMachineName)
    , m_callback(f_callback)
{
}

StateMachineServiceSkelImpl::~StateMachineServiceSkelImpl() = default;

ara::core::Future<ara::sm::OutputRequestState>
StateMachineServiceSkelImpl::RequestState(const ara::sm::TransitionRequestType f_inputTransition)
{
    return g_mockStateMachineServiceSkelImpl->RequestState(f_inputTransition);
}

void StateMachineServiceSkelImpl::setRequestStateStatus(const uint8_t f_status)
{
    g_mockStateMachineServiceSkelImpl->setRequestStateStatus(f_status);
}

void StateMachineServiceSkelImpl::blockForSota(bool f_block)
{
    g_mockStateMachineServiceSkelImpl->blockForSota(f_block);
}

bool StateMachineServiceSkelImpl::start()
{
    return g_mockStateMachineServiceSkelImpl->start();
}

CREATE_MOCK_INSTANCE(Mock_StateMachineServiceSkelImpl, g_mockStateMachineServiceSkelImpl);

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif
