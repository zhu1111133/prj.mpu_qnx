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
/// @file      tests/VRTE_UT/externalinterfaceproxyimpl_UT/externalinterfaceproxyimpl_UT.cpp
/// @brief     Unit test of CIExternalInterfaceProxy
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CIExternalInterfaceProxy class.</ts_dd>

#define STM_LOG_CONTEXT EH

#include "ara/core/promise.h"

#include "ara/com/Mock_ISkeletonField.hpp"
#include "ara/com/mock_instanceidentifier.h"
#include "ara/com/types.h"
#include "ara/common/mock_aracomproxybase.h"
#include "ara/core/core_error_domain.h"
#include "bosch/vrte/stm/eh/externalinterfaceproxyimpl.hpp"

using ::testing::Return;

// Since no ara::com proxy interface is being used at the moment, DummyProx class is used to instantiate the template
// class

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class DummyProxy : public ara::common::MockAraComProxyBase
{
public:
    /// @brief : Stub implementation of StartFindService method. It cannot be mocked as
    ///          it is a static method
    static ara::core::Result<ara::com::FindServiceHandle>
    StartFindService(ara::com::FindServiceHandler<HandleType> f_handler, ara::com::InstanceIdentifier f_instance)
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
    DummyProxy(HandleType /*h*/){};

    /// @brief : Default constructor to create the singleton object
    DummyProxy() {}

    // This instance is used to register expect calls. Calls on the
    // object created in subscribe phase will be delegated to this
    // object
    static std::shared_ptr<DummyProxy> m_proxyInstance;

    // Function pointer to store the FindServiceHandler
    static ara::com::FindServiceHandler<HandleType> m_findServiceHandler;
};

std::shared_ptr<DummyProxy>                          DummyProxy::m_proxyInstance      = nullptr;
ara::com::FindServiceHandler<DummyProxy::HandleType> DummyProxy::m_findServiceHandler = nullptr;

/// @brief : Implementation of a mock external interface to test the template class
class MockUcmImpl : public CIExternalInterfaceProxy<DummyProxy>
{
public:
    MockUcmImpl(const ara::core::StringView& f_InstanceId, const std::string& f_ServiceInterfaceName)
        : CIExternalInterfaceProxy<DummyProxy>(f_InstanceId, f_ServiceInterfaceName)
    {
    }
    ~MockUcmImpl()
    {
        m_killswitch = true;
    }
    MOCK_METHOD0(registerCallbacks, bool());
    MOCK_METHOD0(deregisterCallbacks, void());
    MOCK_METHOD2(acceptEventFromEh, void(const uint64_t f_event, const std::string& f_data));
};
}  // namespace eh

namespace test
{
/// @brief: Test fixture for CIExternalInterfaceProxy class
class CIExternalInterfaceProxy_UT : public ::testing::Test
{
public:
    // We use the MockProxy to instantiate the template class
    using ProxyType = bosch::vrte::stm::eh::DummyProxy;

    void SetUp() override
    {
        ProxyType::m_proxyInstance = std::make_shared<ProxyType>();

        m_MockUcmImpl = std::make_shared<eh::MockUcmImpl>("1", "Mock Proxy Test");
    }

    void TearDown() override
    {
        ProxyType::m_proxyInstance = nullptr;
    }

protected:
    std::shared_ptr<eh::MockUcmImpl>   m_MockUcmImpl;
    std::vector<ProxyType::HandleType> m_serviceInstances;
};

/// <dt>Description</dt><dd>Required service instance is found and registered</dd>
/// <dt>Expected result</dt><dd> Required service instance is discoverd and callbacks are registered</dd>
TEST_F(CIExternalInterfaceProxy_UT, serviceDiscovery_oneInstanceFound_registered)
{
    ASSERT_NE(m_MockUcmImpl, nullptr);
    m_serviceInstances.push_back(ProxyType::HandleType(ara::com::InstanceIdentifier("1")));

    // set expectation on StartFindService
    ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{0};
    EXPECT_CALL((*ProxyType::m_proxyInstance), MockStartFindService())
        .Times(1)
        .WillOnce(Return(startFindServiceResult));

    m_MockUcmImpl->startSubscriptionAndRegisterCallbacks();  // Register StartFindService Handle

    ASSERT_NE(nullptr, ProxyType::m_findServiceHandler);
    EXPECT_CALL(*m_MockUcmImpl, registerCallbacks).Times(1).WillOnce(Return(true));

    ProxyType::m_findServiceHandler(m_serviceInstances, 0x0);
    m_MockUcmImpl = nullptr;
}

/// <dt>Description</dt><dd>Required service instance is found again</dd>
/// <dt>Expected result</dt><dd> Repeated subscription is avoided</dd>
TEST_F(CIExternalInterfaceProxy_UT, serviceDiscovery_sameInstanceFound_ignored)
{
    ASSERT_NE(m_MockUcmImpl, nullptr);
    m_serviceInstances.push_back(ProxyType::HandleType(ara::com::InstanceIdentifier("1")));

    // set expectation on StartFindService
    ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{0};
    EXPECT_CALL((*ProxyType::m_proxyInstance), MockStartFindService())
        .Times(1)
        .WillOnce(Return(startFindServiceResult));

    m_MockUcmImpl->startSubscriptionAndRegisterCallbacks();  // Register StartFindService Handle

    ASSERT_NE(nullptr, ProxyType::m_findServiceHandler);
    EXPECT_CALL(*m_MockUcmImpl, registerCallbacks).Times(1).WillOnce(Return(true));  // This is done only once

    ProxyType::m_findServiceHandler(m_serviceInstances,
                                    0x0);                      // First round
    ProxyType::m_findServiceHandler(m_serviceInstances, 0x0);  // Second round
    m_MockUcmImpl = nullptr;
}

/// <dt>Description</dt><dd>Required service instance not found </dd>
/// <dt>Expected result</dt><dd> Subscription not done</dd>
TEST_F(CIExternalInterfaceProxy_UT, serviceDiscovery_requiredInstanceNotFound_ignored)
{
    ASSERT_NE(m_MockUcmImpl, nullptr);

    m_serviceInstances.push_back(ProxyType::HandleType(ara::com::InstanceIdentifier("2")));

    // set expectation on StartFindService
    ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{0};
    EXPECT_CALL((*ProxyType::m_proxyInstance), MockStartFindService())
        .Times(1)
        .WillOnce(Return(startFindServiceResult));

    m_MockUcmImpl->startSubscriptionAndRegisterCallbacks();  // Register StartFindService Handle

    ASSERT_NE(nullptr, ProxyType::m_findServiceHandler);
    EXPECT_CALL(*m_MockUcmImpl, registerCallbacks).Times(0);

    ProxyType::m_findServiceHandler(m_serviceInstances, 0x0);

    m_MockUcmImpl = nullptr;
}

/// <dt>Description</dt><dd>Registered instance not found again</dd>
/// <dt>Expected result</dt><dd> Callbacks are deregistered</dd>
TEST_F(CIExternalInterfaceProxy_UT, serviceDiscovery_registeredInstanceUnavailable_deregister)
{
    ASSERT_NE(m_MockUcmImpl, nullptr);

    m_serviceInstances.push_back(ProxyType::HandleType(ara::com::InstanceIdentifier("1")));

    // set expectation on StartFindService
    ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{0};
    EXPECT_CALL((*ProxyType::m_proxyInstance), MockStartFindService())
        .Times(1)
        .WillOnce(Return(startFindServiceResult));

    m_MockUcmImpl->startSubscriptionAndRegisterCallbacks();  // Register StartFindService Handle

    ASSERT_NE(nullptr, ProxyType::m_findServiceHandler);
    EXPECT_CALL(*m_MockUcmImpl, registerCallbacks).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*m_MockUcmImpl, deregisterCallbacks).Times(1);

    ProxyType::m_findServiceHandler(m_serviceInstances,
                                    0x0);  // First round

    m_serviceInstances.clear();  // no instances available

    ProxyType::m_findServiceHandler(m_serviceInstances,
                                    0x0);  // second round

    m_MockUcmImpl = nullptr;
}

/// <dt>Description</dt><dd>No instance available </dd>
/// <dt>Expected result</dt><dd> Subscription not done</dd>
TEST_F(CIExternalInterfaceProxy_UT, serviceDiscovery_noInstanceAvailable)
{
    ASSERT_NE(m_MockUcmImpl, nullptr);

    // set expectation on StartFindService
    ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{0};
    EXPECT_CALL((*ProxyType::m_proxyInstance), MockStartFindService())
        .Times(1)
        .WillOnce(Return(startFindServiceResult));

    m_MockUcmImpl->startSubscriptionAndRegisterCallbacks();  // Register StartFindService Handle

    ASSERT_NE(nullptr, ProxyType::m_findServiceHandler);
    EXPECT_CALL(*m_MockUcmImpl, registerCallbacks).Times(0);

    ProxyType::m_findServiceHandler(m_serviceInstances, 0x0);
    m_MockUcmImpl = nullptr;
}

/// <dt>Description</dt><dd>Failed to register callback in first attempt</dd>
/// <dt>Expected result</dt><dd> Callbacks are registered in next round of discovery</dd>
TEST_F(CIExternalInterfaceProxy_UT, serviceDiscovery_registerCallbackInTwoAttempts)
{
    ASSERT_NE(m_MockUcmImpl, nullptr);

    m_serviceInstances.push_back(ProxyType::HandleType(ara::com::InstanceIdentifier("1")));

    // set expectation on StartFindService
    ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{0};
    EXPECT_CALL((*ProxyType::m_proxyInstance), MockStartFindService())
        .Times(1)
        .WillOnce(Return(startFindServiceResult));

    m_MockUcmImpl->startSubscriptionAndRegisterCallbacks();  // Register StartFindService Handle

    ASSERT_NE(nullptr, ProxyType::m_findServiceHandler);
    EXPECT_CALL(*m_MockUcmImpl, registerCallbacks).Times(2).WillOnce(Return(false)).WillOnce(Return(true));

    ProxyType::m_findServiceHandler(m_serviceInstances,
                                    0x0);  // First round

    ProxyType::m_findServiceHandler(m_serviceInstances,
                                    0x0);  // second round

    m_MockUcmImpl = nullptr;
}

/// <dt>Description</dt><dd>StartFindService failed </dd>
/// <dt>Expected result</dt><dd> StartFindService yields error</dd>
TEST_F(CIExternalInterfaceProxy_UT, startFindService_returnsError)
{
    ASSERT_NE(m_MockUcmImpl, nullptr);

    // set expectation on StartFindService
    ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{
        ara::core::Result<ara::com::FindServiceHandle>::FromError(
            ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))};
    EXPECT_CALL((*ProxyType::m_proxyInstance), MockStartFindService())
        .Times(1)
        .WillOnce(Return(startFindServiceResult));

    m_MockUcmImpl->startSubscriptionAndRegisterCallbacks();  // Register StartFindService Handle

    ASSERT_NE(nullptr, ProxyType::m_findServiceHandler);
    m_MockUcmImpl = nullptr;
}

}  // namespace test
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
