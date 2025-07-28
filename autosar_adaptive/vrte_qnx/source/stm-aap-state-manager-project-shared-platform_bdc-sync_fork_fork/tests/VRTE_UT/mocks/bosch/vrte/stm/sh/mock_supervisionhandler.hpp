//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/sh/mock_supervisionhandler.hpp
/// @brief     Mock for class "CSupervisionHandler"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_SUPERVISIONHANDLER_HPP_INCLUDED
#define MOCK_SUPERVISIONHANDLER_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "bosch/vrte/stm/sh/supervisionhandler.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace sh
{

class MockCSupervisionHandler
{
public:
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const bosch::vrte::stm::String& f_data));
    MOCK_METHOD0(run, void());
    MOCK_METHOD0(stop, void());
    MOCK_METHOD2(handleEvent, void(uint64_t, const bosch::vrte::stm::String&));
};

MockCSupervisionHandler* mockCSupervisionHandlerPtr = nullptr;

CSupervisionHandler::CSupervisionHandler(eh::CIEventHandler&       f_eh,
                                         std::chrono::milliseconds f_heartbeatPeriod,
                                         uint32_t                  f_eventLoopMaxQueueElements,
                                         std::chrono::milliseconds f_eventLoopPushTimeout)
    : m_eh(f_eh)
    , m_events(std::bind(&CSupervisionHandler::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::SH,
               "SH",
               f_eventLoopPushTimeout,
               f_eventLoopMaxQueueElements)
    , m_alivesupervison(*this, f_heartbeatPeriod)
{
}

CSupervisionHandler::~CSupervisionHandler() = default;

void CSupervisionHandler::acceptEvent(const uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    mockCSupervisionHandlerPtr->acceptEvent(f_event, f_data);
}

void CSupervisionHandler::run()
{
    mockCSupervisionHandlerPtr->run();
}

void CSupervisionHandler::stop()
{
    mockCSupervisionHandlerPtr->stop();
}

void CSupervisionHandler::handleEvent(uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    mockCSupervisionHandlerPtr->handleEvent(f_event, f_data);
}

CREATE_MOCK_INSTANCE(MockCSupervisionHandler, mockCSupervisionHandlerPtr);

}  // namespace sh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_SUPERVISIONHANDLER_HPP_INCLUDED
