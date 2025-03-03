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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/eh/mock_ceventhandler.hpp
/// @brief     Mock class for CEventHandler
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_CEVENTHANDLER_HPP_INCLUDED
#define MOCK_CEVENTHANDLER_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "bosch/vrte/stm/eh/eventhandler.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// @brief: Mock implementation of eh::CEventHandler
class MockCEventHandler
{
public:
    MOCK_METHOD0(run, bool());
    MOCK_METHOD0(stop, void());
    MOCK_METHOD2(acceptEvent, void(const uint64_t, const bosch::vrte::stm::String&));
    MOCK_METHOD2(handleEvent, void(uint64_t, const bosch::vrte::stm::String&));
    MOCK_METHOD2(getEventInfo, bosch::vrte::stm::String(uint64_t, const bosch::vrte::stm::String&));
    MOCK_METHOD3(registerClient, void(bosch::vrte::stm::CIEventAcceptor*, const bosch::vrte::stm::String&, bool));
    MOCK_METHOD1(registerClient, void(bosch::vrte::stm::sh::CISupervisionHandler*));
};

MockCEventHandler* mockCEventHandlerPtr = nullptr;

CEventHandler::CEventHandler(CIEventNames& f_eventNames, std::chrono::milliseconds f_eventLoopPushTimeout)
    : m_events(std::bind(&CEventHandler::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::EH,
               "EH",
               f_eventLoopPushTimeout)
    , m_eventNames(f_eventNames)
{
}

CEventHandler::~CEventHandler() = default;

bool CEventHandler::run()
{
    return mockCEventHandlerPtr->run();
}

void CEventHandler::stop()
{
    mockCEventHandlerPtr->stop();
}

void CEventHandler::acceptEvent(const uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    mockCEventHandlerPtr->acceptEvent(f_event, f_data);
}

EStdReturnType CEventHandler::intRegisterAtEventHandler(CIExternalInterface& /*ehClient*/,
                                                        const bosch::vrte::stm::String& /*f_name*/,
                                                        bool /*f_isSupervised*/)
{
    return EStdReturnType::OK;
}

EStdReturnType CEventHandler::intRemoveClientAtEventHandler(CIExternalInterface& /*ehClient*/,
                                                            const bosch::vrte::stm::String& /*f_name*/,
                                                            bool /*f_isSupervised*/)
{
    return EStdReturnType::OK;
}

void CEventHandler::handleEvent(uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    mockCEventHandlerPtr->handleEvent(f_event, f_data);
}

bosch::vrte::stm::String CEventHandler::getEventInfo(const uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    return mockCEventHandlerPtr->getEventInfo(f_event, f_data);
}

void CEventHandler::registerClient(CIEventAcceptor*                f_eventAcceptor,
                                   const bosch::vrte::stm::String& f_name,
                                   bool                            f_isSupervised)
{
    mockCEventHandlerPtr->registerClient(f_eventAcceptor, f_name, f_isSupervised);
}
void CEventHandler::registerClient(sh::CISupervisionHandler* f_ish)
{
    mockCEventHandlerPtr->registerClient(f_ish);
}

CREATE_MOCK_INSTANCE(MockCEventHandler, mockCEventHandlerPtr);

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_CEVENTHANDLER_HPP_INCLUDED
