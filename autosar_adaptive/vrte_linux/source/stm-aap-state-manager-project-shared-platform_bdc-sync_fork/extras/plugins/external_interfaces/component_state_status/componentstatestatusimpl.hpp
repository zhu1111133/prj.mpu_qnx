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
/// @file      extras/plugins/external_interfaces/component_state_status/componentstatestatusimpl.hpp
/// @brief     TriggerOut_ComponentStatestatus interface implementation header file
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef COMPONENTSTATESTATUSIMPL_HPP_INCLUDED
#define COMPONENTSTATESTATUSIMPL_HPP_INCLUDED

#include "ara/sm/triggerout_componentstatestatus_proxy.h"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"

#include <atomic>
#include <memory>
#include <mutex>
#include <string>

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

struct CConnection
{
    std::shared_ptr<ara::sm::proxy::TriggerOut_ComponentStateStatusProxy> proxy;
    bool                                                                  subscribed;
    bool                                                                  discovered;
    uint32_t                                                              connectionId;
};

/// @brief      CComponentStatusProxyImpl is the implementation class of the TriggerOut_ComponentStateStatus
///             ara::com interface
///             The getter and notifier are implemented in this class, they follow the guidelines of
///             proxy generated file

class CComponentStatusProxyImpl : public CIExternalInterface
{
public:
    /// @brief          CComponentStatusProxyImpl constructor
    /// @details        Constructor of TriggerOut_ComponentStatestatus interface function implementation
    ///
    /// @param f_eh     Event handler reference
    CComponentStatusProxyImpl(CIEventHandler& f_eh);

    /// @brief          Celled to destroy the CComponentStatusProxyImpl object
    ~CComponentStatusProxyImpl() override;

    // RULECHECKER_comment(5, 1, check_parameter_name_match, "Parameter unused. See PWI #27098", false);
    /// @brief      Method to accept events from internal Stm components e.g cm, fgm,etc via EH
    /// @details    The event message is 64 bit variable which format can be found in src/inc/bosch/vrte/stm/event.hpp
    // This interface doesn't need to accept events, it only sends information about the component status.
    // at the moment ( sprint B 19-11 release), the componentStateStatus interface is only a passive interface.
    void acceptEventFromEh(const uint64_t /* f_event */, const std::string& /*f_data*/) override{};

private:
    CIEventHandler& m_eh;

    // connection status map
    std::map<const ara::com::InstanceIdentifier, CConnection> m_mapConnections;
    std::mutex                                                m_mapConnectionsMutex;
    uint32_t                                                  m_maxConnectionId;
    std::atomic<bool>                                         m_killswitch;

    // ara::com interfaces related variables
    ara::sm::ComponentStateStatusType m_statusFieldData_struct;

    /// @brief      Method to search continuously new component instances
    /// @details    This method calls StartFindService method to search of new instances of  ComponentStateStatus
    ///             interface.  On finding a new instance, it creates a new proxy object and adds it to the map of
    ///             proxies
    void startServiceDiscovery();

    /// @brief      Method to handle the incoming updates from ComponentStateStatus Field
    /// @details    This method will handle the incoming change, map them into events and send the information to STM
    ///             components via EH.
    /// @param[in]  f_connectionId the connection ID for the callback
    void statusUpdateNotifier(uint32_t f_connectionId);

    // Handle returned by StartFindService
    ara::com::FindServiceHandle m_serviceHandle;
};  // class CComponentStatusProxyImpl

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // COMPONENTSTATESTATUSIMPL_HPP_INCLUDED
