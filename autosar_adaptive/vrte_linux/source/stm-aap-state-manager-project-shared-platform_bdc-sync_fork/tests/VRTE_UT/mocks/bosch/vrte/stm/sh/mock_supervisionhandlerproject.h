//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/sh/mock_supervisionhandlerproject.h
/// @brief     Mock for class "CSupervisionHandlerProject"
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_SUPERVISIONHANDLERPROJECT_H_INCLUDED
#define MOCK_SUPERVISIONHANDLERPROJECT_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/sh/supervisionhandlerproject.hpp"

#include "mock_base.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace sh
{

class MockCSupervisionHandlerProject
{
public:
    MOCK_METHOD0(reportAliveSupervisionHeartbeat, void());
};

MockCSupervisionHandlerProject* mockCSupervisionHandlerProjectPtr = nullptr;

CSupervisionHandlerProject::CSupervisionHandlerProject(
    eh::CIEventHandler&                                                                   f_eh,
    std::chrono::milliseconds                                                             f_heartbeatPeriod,
    uint32_t                                                                              f_eventLoopMaxQueueElements,
    ara::phm::SupervisedEntity<ara::phm::supervised_entities::se0_stm_main::Checkpoints>& f_supervisedEntity,
    std::chrono::milliseconds                                                             f_eventLoopPushTimeout)
    : CSupervisionHandler(f_eh, f_heartbeatPeriod, f_eventLoopMaxQueueElements, f_eventLoopPushTimeout)
    , m_supervisedEntityStm(f_supervisedEntity)
{
}

CSupervisionHandlerProject::~CSupervisionHandlerProject() = default;

void CSupervisionHandlerProject::reportAliveSupervisionHeartbeat()
{
    mockCSupervisionHandlerProjectPtr->reportAliveSupervisionHeartbeat();
}

CREATE_MOCK_INSTANCE(MockCSupervisionHandlerProject, mockCSupervisionHandlerProjectPtr);

}  // namespace sh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_SUPERVISIONHANDLERPROJECT_H_INCLUDED
