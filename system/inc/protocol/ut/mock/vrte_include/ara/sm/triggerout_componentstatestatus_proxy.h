//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/sm/triggerout_componentstatestatus_proxy.h
/// @brief     Mock implementation of TriggerOut_ComponentStateStatus Service interface
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef TRIGGEROUT_COMPONENTSTATESTATUS_PROXY_H_INCLUDED
#define TRIGGEROUT_COMPONENTSTATESTATUS_PROXY_H_INCLUDED

// Include the ara::com mocked types
#include "ara/com/mock_fieldreceiverdecorator.h"
#include "ara/com/mock_instanceidentifier.h"
#include "ara/common/mock_aracomproxybase.h"

// Include the impl_types as-is
#include "impl_type_componentstatestatustype.h"

#include <cassert>
#include <vector>

namespace ara
{
namespace sm
{
namespace proxy
{
namespace fields
{
// We use here ::testing::NiceMock to suppress the "uninteresting calls" warning from gmock. The actual expectation
// are set and verified by the singleton object. We only suppress the warning issued by the intermediate mock
// object which delegates the call to the singleton object.
using ComponentStateStatus = ::testing::NiceMock<ara::com::mock::CMockFieldReceiverDecorator<ComponentStateStatusType>>;
}  // namespace fields
class TriggerOut_ComponentStateStatusProxy : public ara::common::MockAraComProxyBase
{
public:
    /// @brief : Stub implementation of FindService method. It cannot be mocked as
    ///          it is a static method
    static ara::core::Result<std::vector<HandleType>>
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
    TriggerOut_ComponentStateStatusProxy(HandleType /*h*/)
    {
        assert(m_proxyInstance != nullptr);
        ON_CALL((*this).ComponentStateStatus, Subscribe).WillByDefault([this](std::size_t f_size) {
            return m_proxyInstance->ComponentStateStatus.Subscribe(f_size);
        });
        ON_CALL((*this).ComponentStateStatus, GetSubscriptionState)
            .WillByDefault([this]() -> ara::com::SubscriptionState {
                return m_proxyInstance->ComponentStateStatus.GetSubscriptionState();
            });
        ON_CALL((*this).ComponentStateStatus, GetNewSamples)
            .WillByDefault([this](std::function<void(ara::com::SamplePtr<ComponentStateStatusType const>)> f_callable)
                               -> ara::core::Result<std::size_t> {
                return m_proxyInstance->ComponentStateStatus.GetNewSamples(f_callable);
            });
        ON_CALL((*this).ComponentStateStatus, SetReceiveHandler)
            .WillByDefault([this](std::function<void(void)> f_handler) {
                return m_proxyInstance->ComponentStateStatus.SetReceiveHandler(f_handler);
            });
        ON_CALL((*this).ComponentStateStatus, Get)
            .WillByDefault([this]() -> ara::core::Future<ComponentStateStatusType> {
                return m_proxyInstance->ComponentStateStatus.Get();
            });
        ON_CALL((*this).ComponentStateStatus, Unsubscribe).WillByDefault([this]() {
            return m_proxyInstance->ComponentStateStatus.Unsubscribe();
        });
        ON_CALL((*this).ComponentStateStatus, UnsetSubscriptionStateChangeHandler).WillByDefault([this]() {
            return m_proxyInstance->ComponentStateStatus.UnsetSubscriptionStateChangeHandler();
        });
    }
    /// @brief : Default constructor to create the singleton object
    TriggerOut_ComponentStateStatusProxy() {}

    // Fields defined in the service interface
    fields::ComponentStateStatus ComponentStateStatus;

    // Static instance of the vector of Handle type returned by FindService().
    // This instance is initialized in the test cases to control the behavior
    // of FindService() method
    static std::vector<HandleType> m_instances;

    // This instance is used to register expect calls. Calls on the
    // object created in subscribe phase will be delegated to this
    // object.
    static std::shared_ptr<TriggerOut_ComponentStateStatusProxy> m_proxyInstance;

    // Function pointer to store the FindServiceHandler
    static ara::com::FindServiceHandler<HandleType> m_findServiceHandler;
};
}  // namespace proxy
}  // namespace sm
}  // namespace ara

#endif  // TRIGGEROUT_COMPONENTSTATESTATUS_PROXY_H_INCLUDED
