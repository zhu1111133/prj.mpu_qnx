//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/fsmmanagerosm_CT/helper/eh_client_receiver.hpp
/// @brief     Header of helper class
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "osm/fsmmanagerosm/fsmmanagerosmplugin.hpp"

#include <thread>

using namespace bosch::vrte::stm::eh;
using namespace bosch::vrte::stm;

class EHFsmManagerOsmHelper : public CIExternalInterface
{
public:
    /// @brief          EHFsmManagerOsmHelper constructor
    ///
    /// @param f_eh     Event handler reference
    EHFsmManagerOsmHelper(CIEventHandler& f_eh);

    /// @brief      Method to accept events from internal Stm components e.g cm, fgm, etc via EH
    /// @details    The event message is 64 bit variable which format can be found in src/inc/bosch/vrte/stm/event.hpp
    /// @param[in] f_event: Received 64-bit event
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const std::string& f_data) override;

    /// @brief Handle received event.
    /// @param f_event : received event
    /// @param f_data  : event payload
    void handleEvent(uint64_t f_event, const std::string& f_data);

    void notifyCondition();

    bool waitForCondition(std::chrono::milliseconds f_timeout);
    bool waitForCondition(const osm::CFsmManagerOsmPlugin& f_fsm,
                          std::chrono::milliseconds        f_timeout,
                          std::string                      f_expectedState);

    /// @brief Method used to register at EH
    void registerToEh();

    CIEventHandler&         m_eh;
    CEventLoop              m_events;
    uint64_t                m_requested_event;
    bool                    m_ehRegistration;
    bool                    m_sendInvalidEvent;
    std::string             m_event_data;
    std::condition_variable m_condVar;
    bool                    m_isDone{false};
    std::mutex              m_mut;
};
