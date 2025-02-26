//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/sh/mock_alivesupervision.hpp
/// @brief     Mock for class "CAliveSupervision"
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_ALIVESUPERVISION_HPP_INCLUDED
#define MOCK_ALIVESUPERVISION_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/sh/alivesupervision.hpp"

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
    MOCK_METHOD3(handleEvent, void(eh::CIEventHandler& f_eh, uint64_t f_event, const bosch::vrte::stm::String& f_data));
};

MockCAliveSupervision* g_mockCAliveSupervision = nullptr;

CREATE_MOCK_INSTANCE(MockCAliveSupervision, g_mockCAliveSupervision);

CAliveSupervision::CAliveSupervision(CISupervisionHandler& f_sh, std::chrono::milliseconds f_heartbeatPeriod)
    : m_sh(f_sh)
    , m_heartbeatTimer("ThreadConfiguration", "HeartbeatTimer")
    , m_heartbeatPeriod(f_heartbeatPeriod)
{
}

void CAliveSupervision::startHeartbeatTimer()
{
    g_mockCAliveSupervision->startHeartbeatTimer();
}

void CAliveSupervision::stopHeartbeatTimer()
{
    g_mockCAliveSupervision->stopHeartbeatTimer();
}

void CAliveSupervision::handleEvent(eh::CIEventHandler& f_eh, uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    g_mockCAliveSupervision->handleEvent(f_eh, f_event, f_data);
}

}  // namespace sh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_ALIVESUPERVISION_HPP_INCLUDED
