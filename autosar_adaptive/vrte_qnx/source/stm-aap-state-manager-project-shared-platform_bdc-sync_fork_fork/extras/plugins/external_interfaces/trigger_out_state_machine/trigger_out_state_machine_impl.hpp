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
/// @file      extras/plugins/external_interfaces/trigger_out_state_machine/trigger_out_state_machine_impl.hpp
/// @brief     TriggerOut State Machine interface header file
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#ifndef TRIGGER_OUT_STATE_MACHINE_IMPL_HPP_INCLUDED
#define TRIGGER_OUT_STATE_MACHINE_IMPL_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "trigger_out_state_machine_interface_impl.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
// Forward declaration of eh interface, header is in cpp
class CIEventHandler;

/// @brief  CTriggerOutStateMachineImpl is the implementation class of the TriggerOut state machine ara::sm interface
///         This class will offer TriggerOut state machine skeletons for each configured state machine
class CTriggerOutStateMachineImpl : public CIExternalInterface
{
public:
    /// @brief          CTriggerOutStateMachineImpl constructor
    ///
    /// @param f_eh     Event handler reference
    /// @param f_ecucfg Reference to ConfigManager
    CTriggerOutStateMachineImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg);

    /// @brief          Called to destroy the CTriggerOutStateMachineImpl object
    ~CTriggerOutStateMachineImpl() override;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CTriggerOutStateMachineImpl);

    /// @brief      Method to accept events from internal Stm components e.g cm, fgm,etc via EH
    /// @details    The event message is 64 bit variable which format can be found in src/inc/bosch/vrte/stm/event.hpp
    /// @param[in] f_event: Received 64-bit event
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const String& f_data) override;

protected:
    CIEventHandler&                                          m_eh;
    const ecucfg::CIConfigManager&                           m_ecucfg;
    CEventLoop                                               m_events;
    Map<String, std::unique_ptr<CTriggerOutServiceSkelImpl>> m_skeletons;
    // In this vector we store the parsed configuration that we receive from config manager
    Vector<ecucfg::StateMachineNotification> m_stmStateMachineNotifications;

    /// @brief Handle received event.
    /// @param f_event : received event
    /// @param f_data  : event payload
    void handleEvent(uint64_t f_event, const String& f_data);

    /// @brief Method used to offer TriggerOut services
    void offerTriggerOutServices();
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // TRIGGER_OUT_STATE_MACHINE_IMPL_HPP_INCLUDED
