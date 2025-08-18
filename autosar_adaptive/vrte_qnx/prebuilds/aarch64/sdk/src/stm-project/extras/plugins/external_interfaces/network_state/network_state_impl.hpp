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
/// @file      extras/plugins/external_interfaces/network_state/network_state_impl.hpp
/// @brief     NetworkState interface implementation header file
/// @copyright DENSO Corporation 2018-2025
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef NETWORK_STATE_IMPL_HPP_INCLUDED
#define NETWORK_STATE_IMPL_HPP_INCLUDED

#include "ara/nm/networkstate_proxy.h"
#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/timeout.hpp"
#include "bosch/vrte/stm/types.hpp"
#include <map>
#include <memory>
#include <mutex>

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

/// @brief  NetworkStateProxyImpl is the implementation class of the NetworkState ara::com interface
///         The getter, setter and notifier are implemented in this class, they follow the guidelines of
///         proxy generated file
// RULECHECKER_comment(1, 1, check_class_inconsistent_definitions, "No others definition", false);
class NetworkStateProxyImpl : public CIExternalInterface
{
public:
    /// @brief          NetworkStateProxy constructor
    /// @details        Constructor of NetworkState interface function implementation
    ///
    /// @param[in] f_eh : Event handler reference
    /// @param[in] f_ecucfg : Reference to ConfigManager
    /// @param[in] f_persistency : Reference to CNetworkPersistency
    NetworkStateProxyImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg);

    /// @brief          Called to destroy the NetworkStateProxyImpl object
    ~NetworkStateProxyImpl() override;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(NetworkStateProxyImpl);

    /// @brief      Method to accept events from SMM via EH
    /// @details    The event message is 64 bit variable which format can be found in src/inc/bosch/vrte/stm/event.hpp
    /// @param[in] f_event: Received 64-bit event
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const String& f_data) override;

protected:
    CIEventHandler&                                                                       m_eh;
    const ecucfg::CIConfigManager&                                                        m_ecucfg;
    Map<ara::com::InstanceIdentifier, std::shared_ptr<CEventLoop>>                        m_events{};
    std::shared_ptr<ecucfg::CNMConfig>                                                    m_configStorage;
    NetworkStateType                                                                      m_statusFieldData_struct{};
    Map<ara::com::InstanceIdentifier, std::shared_ptr<ara::nm::proxy::NetworkStateProxy>> m_proxies{};
    Map<ara::com::InstanceIdentifier, String>                                             m_pipcMappings{};
    std::mutex                                                                            m_proxy_mutex{};
    std::mutex                                                                            m_event_mutex{};
    /// Handle returned by StartFindService, heap only allocated before kRunning
    ara::core::Vector<ara::com::FindServiceHandle> m_findServiceHandles{};
    /// Time to sleep between getNetworkState calls.
    std::chrono::milliseconds m_baseTimeout = std::chrono::milliseconds(500);
    /// Timeout for NM get request
    std::chrono::milliseconds m_nmGetRequestTimeout = std::chrono::milliseconds(2500);

    /// @brief Handle received event.
    /// @param f_event : received event
    /// @param f_data  : event payload
    void handleEvent(uint64_t f_event, const String& f_data);

    /// @brief      Method to search continuously new component instances
    /// @details    This method calls StartFindService method to search of new instances of  NetworkState
    ///             interface.
    void startServiceDiscovery();

    /// @brief      Callback
    /// @details    Used inside startServiceDiscovery upon finding a new instance, which instantiates a new proxy object
    /// @param      handles a list of of matching service instances
    void serviceAvailabilityCallback(
        ara::com::ServiceHandleContainer<ara::nm::proxy::NetworkStateProxy::HandleType> f_handles);

    /// @brief      Method used to subscribe to NetworkState interface fields
    /// @param      f_proxy proxy reference to subscribe
    /// @param      f_instanceId instance Id of the NetworkState that we will subscribe
    void subscribeNetworkStateFields(std::shared_ptr<ara::nm::proxy::NetworkStateProxy>& f_proxy,
                                     ara::com::InstanceIdentifier&                       f_instanceId);

    /// @brief Setter method for NetworkRequestedState field
    /// @param      state that was requested
    /// @param      f_proxy proxy reference of which we will set the state
    void setNetworkState(NetworkStateType f_state, std::shared_ptr<ara::nm::proxy::NetworkStateProxy>& f_proxy) const;

    /// @brief Getter for NetworkRequestedState field
    /// @param      f_proxy proxy reference of which we will get the state
    /// @return  NetworkStateType Return current state of NM
    NetworkStateType getNetworkState(std::shared_ptr<ara::nm::proxy::NetworkStateProxy>& f_proxy) const;

    /// @brief Extract NetworkStateType from event received
    /// @param      f_networkStatus network status represented as a string
    /// @return  NetworkStateType Return current state of NM
    static NetworkStateType extractNetworkStateType(const String& f_networkStatus);

    /// @brief Notification implementation for NetworkCurrentState field
    /// @param f_proxy proxy reference of which we will get the state
    /// @param f_instanceId instance Id of the NetworkState
    void NetworkCurrentStateNotifierHandler(std::shared_ptr<ara::nm::proxy::NetworkStateProxy>& f_proxy,
                                            ara::com::InstanceIdentifier&                       f_instanceId);

private:
    /// @brief Add new finding proxy
    /// @param f_instanceId instance Id of the NetworkState
    /// @param f_proxy proxy reference of which we will set the state
    void addProxy(ara::com::InstanceIdentifier&                       f_instanceId,
                  std::shared_ptr<ara::nm::proxy::NetworkStateProxy>& f_proxy);

    /// @brief Get all current proxies
    /// @return  list of proxies
    Map<ara::com::InstanceIdentifier, std::shared_ptr<ara::nm::proxy::NetworkStateProxy>> getProxies();

    /// @brief Find a proxy base on instance Id
    /// @param f_instanceId instance Id of the NetworkState
    /// @return  proxy pointer if found, else null
    std::shared_ptr<ara::nm::proxy::NetworkStateProxy> findProxy(ara::com::InstanceIdentifier& f_instanceId);

    /// @brief Add new event loop
    /// @param f_instanceId instance Id of the NetworkState
    void addEventLoop(ara::com::InstanceIdentifier& f_instanceId);

    /// @brief Find event loop poiter base on instance Id
    /// @param f_instanceId instance Id of the NetworkState
    /// @return  event loop pointer if found, else null
    std::shared_ptr<CEventLoop> findEventLoop(ara::com::InstanceIdentifier& f_instanceId);

    /// @brief Get all event loops
    /// @return  list of event loops
    Map<ara::com::InstanceIdentifier, std::shared_ptr<CEventLoop>> getEventLoops();

    // RULECHECKER_comment(1,1,check_incomplete_data_member_construction,"false positive - all members are initialized - see PWI #74190",false)
    struct RetryEvent_t
    {
        uint64_t event;
        String   data;
        uint16_t lifetime;
    };

    Map<String, RetryEvent_t> m_retryEvents{};
    CThread                   m_retryFindNMServiceThread;
    std::mutex                m_retryMutex{};

    void handleRetryFindNMService();
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // NETWORK_STATE_IMPL_HPP_INCLUDED
