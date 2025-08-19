//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2025 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/state_machine_service/state_machine_service_impl.hpp
/// @brief     StateMachineService interface implementation header file
/// @copyright DENSO Corporation 2018-2025
/// @author    PiNTeam
//
//=============================================================================

#ifndef STATE_MACHINE_SERVICE_IMPL_HPP_INCLUDED
#define STATE_MACHINE_SERVICE_IMPL_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "state_machine_service_interface_impl.hpp"

#include <unordered_map>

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

/// @brief  StateMachineServiceImpl is the implementation class of the StateMachineService ara::sm interface
///         The Offers and RequestState are implemented here with the help of StateMachineServiceSkelImpl
class StateMachineServiceImpl : public CIExternalInterface
{
public:
    /// @brief          StateMachineServiceImpl constructor
    /// @details        Constructor of StateMachineService interface function implementation
    ///
    /// @param f_eh     Event handler reference
    /// @param f_ecucfg Reference to ConfigManager
    StateMachineServiceImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg);

    /// @brief          Called to destroy the StateMachineServiceImpl object
    ~StateMachineServiceImpl() override;

    /// @brief      Method to accept events from SMM via EH
    /// @details    The event message is 64 bit variable which format can be found in src/inc/bosch/vrte/stm/event.hpp
    /// @param[in] f_event: Received 64-bit event
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const String& f_data) override;

    // // Memory to be used bv skeleton
    ara::core::pmr::safe_memory_resource skeletonResource_{15840};

private:
    /// @brief Method to handle EV_EH_SET_SM_SERVICE_INSTANCE event
    ///
    /// @param[in] f_data : Event payload
    void handleSetSmStateInstance(const String& f_data);

    /// @brief Method to handle EV_EH_SET_SM_STATE_SUCCESS event
    ///
    /// @param[in] f_data : Event payload
    void handleSetSmStateSuccess(const String& f_data);

    /// @brief Method to handle SET_SM_STATE failure mode events
    ///
    /// @param f_event : received event
    /// @param[in] f_data : Event payload
    void handleSetSmStateFailureModes(uint64_t f_event, const String& f_data);

protected:
    CIEventHandler&                m_eh;
    const ecucfg::CIConfigManager& m_ecucfg;
    CEventLoop                     m_events;
    // Mapped state machine to skeleton instances
    Map<String, UniquePtr<StateMachineServiceSkelImpl>> m_skeletons;

    // Mapped error code return values of RequestState method.
    Map<uint64_t, uint8_t> m_responseErrorCodes = {{EV_EH_SET_SM_STATE_INVALID_VALUE, 10U},
                                                   {EV_EH_SET_SM_STATE_TRANSITION_NOT_ALLOWED, 11U},
                                                   {EV_EH_SET_SM_STATE_RECOVERY_TRANSITION_ONGOING, 12U},
                                                   {EV_EH_SET_SM_STATE_TRANSITION_FAILED, 13U},
                                                   {EV_EH_SET_SM_STATE_CANCELED, 14U},
                                                   {EV_EH_SET_SM_UPDATE_IN_PROGRESS, 15U},
                                                   {EV_SMM_SET_SM_STATE_DIAGNOSTIC_IN_PROGRESS, 16U}};
    /// @brief Handle received event.
    /// @param f_event : received event
    /// @param f_data  : event payload
    void handleEvent(uint64_t f_event, const String& f_data);

    /// @brief Method called by the callback, whenever we receive a request from a client
    /// @param f_instanceID : the instance id for wich we received the request
    /// @param f_trigger  : the trigger
    void skelRequestState(const String& f_stateMachineName, const uint32_t f_trigger);

    /// @brief Method used to offer a skeleton for specific state machine instance ID configured
    /// @param f_stateMachine : state machine name
    /// @param f_blockedForSota : whether the interface shall be blocked initially
    /// @return                 true on success
    bool offerStateMachineService(const String& f_stateMachine, bool f_blockedForSota = false);
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // STATE_MACHINE_SERVICE_IMPL_HPP_INCLUDED
