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
/// @file      tests/VRTE_CT/statemachineservice_CT/helper/eh_client_receiver.hpp
/// @brief     Header of helper class
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include <iostream>
#include <thread>
#include <unordered_map>

using namespace bosch::vrte::stm::eh;
using namespace bosch::vrte::stm;

class StateMachineServiceProjectHelper : public CIExternalInterface
{
public:
    /// @brief          StateMachineServiceProject constructor
    ///
    /// @param f_eh     Event handler reference
    StateMachineServiceProjectHelper(CIEventHandler& f_eh);

    /// @brief      Method to accept events from internal Stm components e.g cm, fgm,etc via EH
    /// @details    The event message is 64 bit variable which format can be found in src/inc/bosch/vrte/stm/event.hpp
    /// @param[in] f_event: Received 64-bit event
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const String& f_data) override;

    /// @brief Handle received event.
    /// @param f_event : received event
    /// @param f_data  : event payload
    void handleEvent(uint64_t f_event, const String& f_data);

    /// @brief Method used to notify of handling EV_EH_SET_SM_STATE state
    void notifyCondition();

    /// @brief Method used to notify of handling EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS state
    void notifyStarted();

    /// @brief Method used to notify of handling EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS state
    void notifyStopped();

    /// @brief Method used to wait for notification on m_isDone value change
    bool waitForCondition(std::chrono::milliseconds f_timeout);

    /// @brief Method used to wait for notification on m_isStarted value change
    bool waitForStartStateMachine(std::chrono::milliseconds f_timeout);

    /// @brief Method used to wait for notification on m_isStopped value change
    bool waitForStopStateMachine(std::chrono::milliseconds f_timeout);

    /// @brief Method used to register at EH
    void registerToEh();

    /// @brief Method used to trigger the start of a statemachine
    void sendStartEvent(const String& f_data);

    // Mapped error code return values of RequestState method.
    std::unordered_map<uint8_t, uint64_t> m_responseErrorCodes = {{10U, EV_EH_SET_SM_STATE_INVALID_VALUE},
                                                                  {11U, EV_EH_SET_SM_STATE_TRANSITION_NOT_ALLOWED},
                                                                  {12U, EV_EH_SET_SM_STATE_RECOVERY_TRANSITION_ONGOING},
                                                                  {13U, EV_EH_SET_SM_STATE_TRANSITION_FAILED},
                                                                  {14U, EV_EH_SET_SM_STATE_CANCELED}};

    CIEventHandler& m_eh;
    CEventLoop      m_events;
    uint64_t        m_requested_event;
    bool            m_ehRegistration;
    bool            m_sendInvalidEvent;
    String          m_event_data;
    uint8_t         m_requestStateExpectedResponse;
    bool            m_isDone{false};
    bool            m_isStopped{false};
    bool            m_isStarted{false};
    const String    START = "start";
    const String    STOP  = "stop";
};
