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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/sh/mock_alivesupervision.h
/// @brief     Mock for class "CAliveSupervision"
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_ALIVESUPERVISION_H_INCLUDED
#define MOCK_ALIVESUPERVISION_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/sh/alivesupervision.hpp"

#include "mock_base.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace sh
{

class MockCAliveSupervision
{
public:
    MOCK_METHOD0(startHeartbeatTimer, void());
    MOCK_METHOD0(stopHeartbeatTimer, void());
    MOCK_METHOD3(handleEvent, void(eh::CIEventHandler& f_eh, uint64_t f_event, const std::string& f_data));
};

MockCAliveSupervision* mockCAliveSupervisionPtr = nullptr;

CAliveSupervision::CAliveSupervision(CISupervisionHandler& f_sh, std::chrono::milliseconds f_heartbeatPeriod)
    : m_sh(f_sh)
    , m_heartbeatTimer("ThreadConfiguration", "HeartbeatTimer")
    , m_heartbeatPeriod(f_heartbeatPeriod)
{
}

// CAliveSupervision::~CAliveSupervision() = default;

void CAliveSupervision::startHeartbeatTimer()
{
    mockCAliveSupervisionPtr->startHeartbeatTimer();
}

void CAliveSupervision::stopHeartbeatTimer()
{
    mockCAliveSupervisionPtr->stopHeartbeatTimer();
}

void CAliveSupervision::handleEvent(eh::CIEventHandler& f_eh, uint64_t f_event, const std::string& f_data)
{
    mockCAliveSupervisionPtr->handleEvent(f_eh, f_event, f_data);
}

CREATE_MOCK_INSTANCE(MockCAliveSupervision, mockCAliveSupervisionPtr);

}  // namespace sh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_ALIVESUPERVISION_H_INCLUDED
