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
/// @file      extras/plugins/external_interfaces/component_state_request/componentstaterequestimpl.hpp
/// @brief     TriggerOut_ComponentStateRequest interface implementation header file
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef COMPONENTSTATEREQUESTIMPL_HPP_INCLUDED
#define COMPONENTSTATEREQUESTIMPL_HPP_INCLUDED

#include "bosch/vrte/stm/cm/icomponentmanager.hpp"
#include "bosch/vrte/stm/types.hpp"
#include "stdio.h"
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <mutex>
#include <thread>

//**********************Ara com related **************************
// ARA::sm triggerout component Skeleton File
#include "ara/sm/triggerout_componentstaterequest_skeleton.h"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
//*********************STM interfaces *****************************

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eventloop.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace eh
{

class CIEventHandler;

/// @brief      CComponentRequestSkeletonImpl is the implementation class of the TriggerOut_ComponentStateRequest
///             ara::com interface
///             The getter and and notifier are implemented in this class, they follow the guidelines of
///             skeleton generated file

class CComponentRequestSkeletonImpl : public ara::sm::skeleton::TriggerOut_ComponentStateRequestSkeleton,
                                      public CIExternalInterface
{
public:
    /// @brief          CComponentRequestSkeletonImpl constructor
    /// @details        Constructor of TriggerOut_ComponentStateRequest interface function implementation
    CComponentRequestSkeletonImpl(CIEventHandler& eh);

    /// @brief          Celled to destroy the CComponentRequestSkeletonImpl object
    ~CComponentRequestSkeletonImpl() override;

    /// @brief          Function to get the requested state value of ComponentStateRequest Field
    ara::core::Future<ara::sm::ComponentStateRequestType> getStateRequestValue(void);

    /// @brief      Method to accept events from internal Stm components e.g cm, fgm,etc via EH
    /// @details    The event message is 64 bit variable which format can be found in src/inc/bosch/vrte/stm/event.hpp
    /// @param[in] f_event: Received 64-bit event
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const String& f_data) override;

private:
    /// @brief Handle received event.
    /// @param f_event : received event
    /// @param f_data  : event payload
    void handleEvent(uint64_t f_event, const String& f_data);

    /// @brief Set default value to ComponentStateRequest field.
    void setDefault();

    // Reference to event handler object
    CIEventHandler& m_eh;

    // Interface plugin name
    const std::string m_InterfacePluginName;

    // Event loop object
    CEventLoop m_events;

    // Variables for the interaction with CM
    String m_requestedCmpState_c;

    // mutex to make the request interface thread safe
    std::mutex m_requestMutex;

    // ara::com interfaces related variables
    ara::sm::ComponentStateRequestType m_requestedStateFieldData_struct;
};  // class CComponentRequestSkeletonImpl

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // COMPONENTSTATEREQUESTIMPL_HPP_INCLUDED
