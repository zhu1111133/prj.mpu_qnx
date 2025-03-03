//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
//=============================================================================

#ifndef NETWORKSTATE_PROXY_H_INCLUDED
#define NETWORKSTATE_PROXY_H_INCLUDED

#include "ara/com/mock_fieldreceiverdecorator.hpp"
#include "ara/com/mock_instanceidentifier.hpp"
#include "ara/common/mock_aracomproxybase.hpp"
#include "ara/nm/networkstatetype.h"
#include "bosch/vrte/stm/types.hpp"

#include <cassert>
#include <memory>
#include <vector>

using namespace bosch::vrte::stm;

namespace ara
{
namespace nm
{
namespace fields
{
using NetworkRequestedState = ::testing::NiceMock<ara::com::mock::CMockFieldReceiverDecorator<NetworkStateType>>;
using NetworkCurrentState   = ::testing::NiceMock<ara::com::mock::CMockFieldReceiverDecorator<NetworkStateType>>;
}  // namespace fields
namespace proxy
{
class NetworkStateProxy : public ara::common::MockAraComProxyBase
{
public:
    /// @brief : Stub implementation of FindService method. It cannot be mocked as
    ///          it is a static method
    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>>
    FindService(ara::com::InstanceIdentifier f_id = ara::com::InstanceIdentifier("1"))
    {
        static_cast<void>(f_id);
        assert(m_proxyInstance != nullptr);
        return m_proxyInstance->MockFindService();
    }

    /// @brief : Stub implementation of StartFindService method. It cannot be mocked as
    ///          it is a static method
    static ara::core::Result<ara::com::FindServiceHandle>
    StartFindService(ara::com::FindServiceHandler<HandleType> f_handler,
                     ara::com::InstanceIdentifier             f_instance = ara::com::InstanceIdentifier("Any"))
    {
        assert(m_proxyInstance != nullptr);
        m_findServiceHandler = f_handler;
        static_cast<void>(f_instance);
        return m_proxyInstance->MockStartFindService();
    }

    /// @brief : Stub implementation of StopFindService method. It cannot be mocked as
    ///          it is a static method
    static void StopFindService(ara::com::FindServiceHandle f_handle)
    {
        static_cast<void>(f_handle);
    }

    /// @brief : Constructor. We also add here the "ON_CALL" hooks to the field object.´
    ///          Whenever the field object is accessed, the calls are resolved by the
    ///          singleton object.
    NetworkStateProxy(HandleType)
    {
        ON_CALL((*this).NetworkCurrentState, Subscribe)
            .WillByDefault([this](std::size_t f_size) -> ara::core::Result<void> {
                return m_proxyInstance->NetworkCurrentState.Subscribe(f_size);
            });
        ON_CALL((*this).NetworkCurrentState, GetSubscriptionState)
            .WillByDefault([this]() -> ara::com::SubscriptionState {
                return m_proxyInstance->NetworkCurrentState.GetSubscriptionState();
            });
        ON_CALL((*this).NetworkCurrentState, GetNewSamples)
            .WillByDefault([this](std::function<void(ara::com::SamplePtr<NetworkStateType const>)> f_callable)
                               -> ara::core::Result<std::size_t> {
                return m_proxyInstance->NetworkCurrentState.GetNewSamples(f_callable);
            });
        ON_CALL((*this).NetworkCurrentState, Get).WillByDefault([this]() -> ara::core::Future<NetworkStateType> {
            return m_proxyInstance->NetworkCurrentState.Get();
        });
        ON_CALL((*this).NetworkCurrentState, Set)
            .WillByDefault([this](NetworkStateType f_proxy) -> ara::core::Future<NetworkStateType> {
                return m_proxyInstance->NetworkCurrentState.Set(f_proxy);
            });
        ON_CALL((*this).NetworkRequestedState, Subscribe)
            .WillByDefault([this](std::size_t f_size) -> ara::core::Result<void> {
                return m_proxyInstance->NetworkRequestedState.Subscribe(f_size);
            });
        ON_CALL((*this).NetworkRequestedState, GetSubscriptionState)
            .WillByDefault([this]() -> ara::com::SubscriptionState {
                return m_proxyInstance->NetworkRequestedState.GetSubscriptionState();
            });
        ON_CALL((*this).NetworkRequestedState, Get).WillByDefault([this]() -> ara::core::Future<NetworkStateType> {
            return m_proxyInstance->NetworkRequestedState.Get();
        });
        ON_CALL((*this).NetworkRequestedState, Set)
            .WillByDefault([this](NetworkStateType f_proxy) -> ara::core::Future<NetworkStateType> {
                return m_proxyInstance->NetworkRequestedState.Set(f_proxy);
            });
        ON_CALL((*this).NetworkRequestedState, Unsubscribe).WillByDefault([this]() {
            return m_proxyInstance->NetworkRequestedState.Unsubscribe();
        });
        ON_CALL((*this).NetworkCurrentState, Unsubscribe).WillByDefault([this]() {
            return m_proxyInstance->NetworkCurrentState.Unsubscribe();
        });
    }

    /// @brief : Default constructor to create the singleton object
    NetworkStateProxy() {}

    // Fields defined in the service interface
    fields::NetworkCurrentState   NetworkCurrentState;
    fields::NetworkRequestedState NetworkRequestedState;

    static std::vector<HandleType> m_instances;

    static std::shared_ptr<NetworkStateProxy> m_proxyInstance;

    static ara::com::FindServiceHandler<HandleType> m_findServiceHandler;
};

}  // namespace proxy
}  // namespace nm
}  // namespace ara

#endif
