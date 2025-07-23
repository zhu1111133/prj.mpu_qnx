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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/mock_eventloop.hpp
/// @brief     Mock for class "CEventLoop"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_EVENTLOOP_HPP_INCLUDED
#define MOCK_EVENTLOOP_HPP_INCLUDED

#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_thread.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

class Mock_CEventLoop
{
public:
    MOCK_METHOD0(start, void());
    MOCK_METHOD0(stop, void());
    MOCK_METHOD0(ignoreEvents, void());
    MOCK_METHOD2(push, void(uint64_t, const bosch::vrte::stm::String&));
    CEventLoop::callback_t m_callback;
};

Mock_CEventLoop* g_mockCEventLoop = nullptr;

CREATE_MOCK_INSTANCE(Mock_CEventLoop, g_mockCEventLoop);

CEventLoop::CEventLoop(callback_t                      f_callback,
                       CLogger::Context                f_logContext,
                       const bosch::vrte::stm::String& f_name,
                       std::chrono::milliseconds       f_pushTimeout,
                       uint32_t                        f_maxQueueElements)
    : m_callback(f_callback)
    , m_logContext(f_logContext)
    , m_name(f_name)
    , m_thread(f_name + "_Events_Ref", f_name + "_Events")
    , m_pushTimeout(f_pushTimeout)
    , m_queueMaxSize(f_maxQueueElements)
{
    g_mockCEventLoop->m_callback = f_callback;
}

CEventLoop::~CEventLoop() {}

void CEventLoop::start()
{
    g_mockCEventLoop->start();
}

void CEventLoop::stop()
{
    g_mockCEventLoop->stop();
}

void CEventLoop::ignoreEvents()
{
    g_mockCEventLoop->ignoreEvents();
}

void CEventLoop::push(uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    g_mockCEventLoop->push(f_event, f_data);
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_EVENTLOOP_HPP_INCLUDED
