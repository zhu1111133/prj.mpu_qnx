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
/// @file      extras/plugins/external_interfaces/trigger_internal_states/triggerinternalstatesimpl.hpp
/// @brief     Header for implementation of TriggerInOut_Generic Service interface
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef TRIGGERINTERNALSTATESIMPL_HPP_INCLUDED
#define TRIGGERINTERNALSTATESIMPL_HPP_INCLUDED

#include "ara/core/string.h"
#include "bosch/vrte/sm/triggerin_generic_skeleton.h"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

#include <cstdint>
#include <map>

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

/* RULECHECKER_comment(2, 1, check_class_inconsistent_definitions,
"The class is defined nowhere else", false);*/
class CTriggerInternalStates : public CIExternalInterface
{
public:
    /// @brief Constructor
    /// @param[in] f_eh reference to Event Handler object
    explicit CTriggerInternalStates(CIEventHandler& f_eh);

    ///@brief Default destructor
    ~CTriggerInternalStates() override = default;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CTriggerInternalStates);

    /// @brief     Overridden function to receive events from Event Handler
    /// @param[in] f_event: Received 64-bit event
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const String& f_data) override
    {
        static_cast<void>(f_event);
        static_cast<void>(f_data);
    }

    /// @brief Set handler of Trigger field.
    /// @details This callback function is registered with ara::com and is called when Set()
    ///          function is called on the Trigger field.
    /// @param[in] f_stateRequest Paramter containig the state change request information
    /// @returns   ara::core::Future<bosch::vrte::sm::GenericStateRequestType>
    ara::core::Future<bosch::vrte::sm::GenericStateRequestType>
    handleSet(bosch::vrte::sm::GenericStateRequestType const f_stateRequest);

protected:
    // Object of TriggerIn_Generic Skeleon class
    bosch::vrte::sm::skeleton::TriggerIn_GenericSkeleton m_triggerInGenericSkeleton;

private:
    /// @brief    Initialize event config
    /// @details  This function is used to fill the maps with event configuration
    void initConfiguration();

    // Reference to Event Handler Object
    CIEventHandler& m_eh;
    // Component name to component state to internal event map
    Map<ara::core::String, Map<ara::core::String, uint64_t>> m_cmEventMap;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // TRIGGERINTERNALSTATESIMPL_HPP_INCLUDED
