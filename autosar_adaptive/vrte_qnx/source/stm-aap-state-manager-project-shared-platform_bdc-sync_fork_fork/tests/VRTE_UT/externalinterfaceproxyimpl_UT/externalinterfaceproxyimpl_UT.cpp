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
/// @file      tests/VRTE_UT/externalinterfaceproxyimpl_UT/externalinterfaceproxyimpl_UT.cpp
/// @brief     Unit test of CIExternalInterfaceProxy
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CIExternalInterfaceProxy class.</ts_dd>

#define STM_LOG_CONTEXT EH

#include "ara/core/promise.h"

#include "ara/com/mock_ISkeletonField.hpp"
#include "ara/com/mock_instanceidentifier.hpp"
#include "ara/com/types.h"
#include "ara/common/mock_aracomproxybase.hpp"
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
    MockUcmImpl(const ara::core::StringView& f_InstanceId, const bosch::vrte::stm::String& f_ServiceInterfaceName)
        : CIExternalInterfaceProxy<DummyProxy>(f_InstanceId, f_ServiceInterfaceName)
    {
    }
    ~MockUcmImpl()
    {
        m_killswitch = true;
    }
    MOCK_METHOD0(registerCallbacks, bool());
    MOCK_METHOD0(deregisterCallbacks, void());
    MOCK_METHOD2(acceptEventFromEh, void(const uint64_t f_event, const bosch::vrte::stm::String& f_data));
};
}  // namespace eh

namespace test
{
/// @defgroup CIExternalInterfaceProxy_Test CIExternalInterfaceProxy unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CIExternalInterfaceProxy_UT
///     :id: TS_UNIT_CIExternalInterfaceProxy_UT
///     :tags: test_interface
///
///     Test startSubscriptionAndRegisterCallbacks, registerCallbacks and deregisterCallbacks of CIExternalInterfaceProxy class.
///
///     .. doxygengroup:: CIExternalInterfaceProxy_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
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

/// @addtogroup CIExternalInterfaceProxy_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: serviceDiscovery_oneInstanceFound_registered**
/// 
/// Description: 
///       Required service instance is found and registered.
/// Expected Result:
///       Required service instance is discoverd and callbacks are registered.
///
/// @endverbatim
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

/// @addtogroup CIExternalInterfaceProxy_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: serviceDiscovery_sameInstanceFound_ignored**
/// 
/// Description: 
///       Required service instance is found again.
/// Expected Result:
///       Repeated subscription is avoided.
///
/// @endverbatim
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

/// @addtogroup CIExternalInterfaceProxy_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: serviceDiscovery_requiredInstanceNotFound_ignored**
/// 
/// Description: 
///       Required service instance not found.
/// Expected Result:
///       Subscription not done.
///
/// @endverbatim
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

/// @addtogroup CIExternalInterfaceProxy_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: serviceDiscovery_registeredInstanceUnavailable_deregister**
/// 
/// Description: 
///       Registered instance not found again.
/// Expected Result:
///       Callbacks are deregistered.
///
/// @endverbatim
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

/// @addtogroup CIExternalInterfaceProxy_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: serviceDiscovery_noInstanceAvailable**
/// 
/// Description: 
///       No instance available.
/// Expected Result:
///       Subscription not done.
///
/// @endverbatim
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

/// @addtogroup CIExternalInterfaceProxy_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: serviceDiscovery_registerCallbackInTwoAttempts**
/// 
/// Description: 
///       Failed to register callback in first attempt.
/// Expected Result:
///       Callbacks are registered in next round of discovery.
///
/// @endverbatim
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

/// @addtogroup CIExternalInterfaceProxy_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: startFindService_returnsError**
/// 
/// Description: 
///       StartFindService failed .
/// Expected Result:
///       StartFindService yields error.
///
/// @endverbatim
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
