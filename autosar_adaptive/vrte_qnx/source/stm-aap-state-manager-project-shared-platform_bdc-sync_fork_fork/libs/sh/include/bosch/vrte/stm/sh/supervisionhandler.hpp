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
/// @file      libs/sh/include/bosch/vrte/stm/sh/supervisionhandler.hpp
/// @brief     State Management subcomponent "Supervision Handler"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SH_SUPERVISIONHANDLER_HPP_INCLUDED
#define BOSCH_VRTE_STM_SH_SUPERVISIONHANDLER_HPP_INCLUDED

#include <chrono>
#include <cstdint>

#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/sh/alivesupervision.hpp"
#include "bosch/vrte/stm/sh/isupervisionhandler.hpp"
#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
class CIEventHandler;
}
namespace sh
{

class CSupervisionHandler : public CISupervisionHandler
{
public:
    /// @brief Constructor
    /// @param f_eh                        : Reference to the event handler
    /// @param f_heartbeatTimeoutMs        : Heartbeat timer used for the alive supervision
    /// @param f_eventLoopMaxQueueElements : Maximum number of events in the queue of the eventloop
    /// @param f_eventLoopPushTimeout      : Maximum amount of time to wait for an event queue of the eventloop
    explicit CSupervisionHandler(eh::CIEventHandler&       f_eh,
                                 std::chrono::milliseconds f_heartbeatTimeoutMs,
                                 uint32_t                  f_eventLoopMaxQueueElements,
                                 std::chrono::milliseconds f_eventLoopPushTimeout = std::chrono::seconds(10));

    /// @brief Destructor
    ~CSupervisionHandler() override;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CSupervisionHandler);

    /// @brief Accept an event from the event handler
    /// @param f_event : Received event
    /// @param f_data  : Event payload
    void acceptEvent(const uint64_t f_event, const String& f_data = String()) override;

    /// @brief Start event loop
    virtual void run();

    /// @brief Stop event loop
    virtual void stop();

protected:
    /// @brief Callback to handle events received by the event loop thread
    /// @param f_event : Received event
    /// @param f_data  : Event payload
    virtual void handleEvent(uint64_t f_event, const String& f_data = String());

    eh::CIEventHandler& m_eh;
    CEventLoop          m_events;
    CAliveSupervision   m_alivesupervison;
};

}  // namespace sh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SH_SUPERVISIONHANDLER_HPP_INCLUDED
