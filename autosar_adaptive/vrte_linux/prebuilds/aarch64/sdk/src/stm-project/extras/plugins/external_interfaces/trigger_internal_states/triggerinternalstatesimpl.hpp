//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/trigger_internal_states/triggerinternalstatesimpl.hpp
/// @brief     Header for implementation of TriggerInOut_Generic Service interface
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef TRIGGERINTERNALSTATESIMPL_HPP_INCLUDED
#define TRIGGERINTERNALSTATESIMPL_HPP_INCLUDED

#include "ara/core/string.h"
#include "bosch/vrte/sm/triggerin_generic_skeleton.h"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"

#include <cstdint>
#include <map>
#include <string>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

// Forward declaration
class CIEventHandler;

class CTriggerInternalStates : public CIExternalInterface
{
public:
    /// @brief      : Constructor
    /// @param[in]  : f_eh -> reference to Event Handler object
    explicit CTriggerInternalStates(CIEventHandler& f_eh);

    ///@brief       : Default destructor
    ~CTriggerInternalStates() override = default;

    // Deleted copy constructor
    CTriggerInternalStates(const CTriggerInternalStates&) = delete;
    // Deleted move-constructor
    CTriggerInternalStates(const CTriggerInternalStates&&) = delete;
    // Delete copy assignement
    CTriggerInternalStates& operator=(const CTriggerInternalStates&) = delete;
    // Delete move assignement
    CTriggerInternalStates&& operator=(const CTriggerInternalStates&&) = delete;

    /// @brief      : Overridden function to receive events from Event Handler
    /// @param[in] f_event: Received 64-bit event
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const std::string& f_data) override
    {
        static_cast<void>(f_event);
        static_cast<void>(f_data);
    }

    /// @brief     : Set handler of Trigger field.
    /// @details   : This callback function is registered with ara::com and is called when Set()
    ///              function is called on the Trigger field.
    /// @param[in] : f_stateRequest -> Paramter containig the state change request information
    /// @returns   : ara::core::Future<bosch::vrte::sm::GenericStateRequestType>
    ara::core::Future<bosch::vrte::sm::GenericStateRequestType>
    handleSet(bosch::vrte::sm::GenericStateRequestType const f_stateRequest);

protected:
    // Object of TriggerIn_Generic Skeleon class
    bosch::vrte::sm::skeleton::TriggerIn_GenericSkeleton m_triggerInGenericSkeleton;

private:
    /// @brief     : Initialize event config
    /// @details   : This function is used to fill the maps with event configuration
    void initConfiguration();

    // Reference to Event Handler Object
    CIEventHandler& m_eh;
    // Osm state to internal event map
    std::map<bosch::vrte::sm::RequestedOsmStateType, uint64_t> m_osmEventMap;
    // Component name to component state to internal event map
    std::map<ara::core::String, std::map<ara::core::String, uint64_t>> m_cmEventMap;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // TRIGGERINTERNALSTATESIMPL_HPP_INCLUDED
