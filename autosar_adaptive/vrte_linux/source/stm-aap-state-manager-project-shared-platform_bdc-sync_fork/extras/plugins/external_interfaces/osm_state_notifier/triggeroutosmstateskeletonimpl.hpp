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
/// @file      extras/plugins/external_interfaces/osm_state_notifier/triggeroutosmstateskeletonimpl.hpp
/// @brief     Header file of TriggerOut_OsmState interface implementation
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef TRIGGEROUTOSMSTATESKELETONIMPL_HPP_INCLUDED
#define TRIGGEROUTOSMSTATESKELETONIMPL_HPP_INCLUDED

#include "ara/core/string_view.h"
#include "ara/sm/triggerout_osmstate_skeleton.h"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"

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
class CIEventHandler;

/// @brief: Implementation of TriggerOut_OsmState service interface.
///         This interface is used to notify the OSM States via an
///         ara::com service interface (TriggerOut_OsmState)
class CTriggerOutOsmStateImpl : public CIExternalInterface
{
public:
    /// @brief: Constructor
    explicit CTriggerOutOsmStateImpl(CIEventHandler& f_eh);
    /// @brief: Destructor
    ~CTriggerOutOsmStateImpl() override;

    /// @brief:    Function to initialize map of OSM internal events to
    ///            ara::sm::OsmStateType
    void initOsmStateMap();
    /// @brief:    Accept event from other stm components
    /// @param[in] f_event : Event sent by other component
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const std::string& f_data) override;

    /// @brief:    Getter handler of the Notifier field
    /// @details:  This function is registered with ara::com. Ara::com
    ///            clients can call this function via Get() interface
    ///            to retrieve the current value of field
    /// @returns   ara::core::Future<ara::sm::OsmStateType>
    ara::core::Future<ara::sm::OsmStateType> handleGet();

protected:
    /// @brief:    Callback function to handle events from EH
    /// @details:  This function receives events from EH. Events
    ///            reporting OSM state changes are handled and
    ///            osm state is notified via ara::com interface
    /// @param[in] f_event : Event to be handled
    /// @param[in] f_data  : Event payload
    void handleEvent(const uint64_t f_event, const std::string& f_data);

    // Instance of TriggerOut_OsmState Skeleton class
    ara::sm::skeleton::TriggerOut_OsmStateSkeleton m_skelTriggerOutOsmState;

private:
    // Current osm state
    ara::sm::OsmStateType m_currOsmState;
    // Reference to event handler interface
    CIEventHandler& m_eh;
    // Eventloop object to receive events from EH
    CEventLoop m_events;
    // Map of OSM internal events to Osm states
    std::map<uint64_t, ara::sm::OsmStateType> m_mapOsmEventsToState;
};
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // TRIGGEROUTOSMSTATESKELETONIMPL_HPP_INCLUDED
