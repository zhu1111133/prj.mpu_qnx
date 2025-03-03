/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Common header for all service_deployment tests
#include "Common.hpp"

// Mocks
#include "mocks/ara/com/Mock_IProxyEvent.hpp"
#include "mocks/ara/com/Mock_IProxyField.hpp"
#include "mocks/ara/com/Mock_IProxyMethod.hpp"

// Unit Under Test
#define private public
#define protected public
#include "service_deployment/Proxy.hpp"
#undef private
#undef protected

// Other includes
#include "Config.hpp"
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace testing
{
using namespace ::testing;
using namespace ara::com;
using namespace ara::com::testing;
using namespace com::service_deployment;

/**
 * @brief Unit tests for Proxy.
 */
class Proxy_UT : public Test
{
public:
    /** @brief Unit under Test. */
    Proxy proxy;
};

/** @test Component initialization. */
TEST_F(Proxy_UT, init)
{
    ProxyEvent<int> event;
    event.pImpl                      = std::make_unique<Mock_IProxyEvent<int>>();
    Mock_IProxyEvent<int>& mockEvent = *reinterpret_cast<Mock_IProxyEvent<int>*>(event.pImpl.get());
    EXPECT_CALL(mockEvent, init);
    proxy.init(event);
}

/** @test Component deinitialization. */
TEST_F(Proxy_UT, deinit)
{
    // Deinit with one component
    {
        // Respect the call order of components & threadsync
        InSequence s;

        ProxyEvent<int> event;
        event.pImpl                      = std::make_unique<Mock_IProxyEvent<int>>();
        Mock_IProxyEvent<int>& mockEvent = *reinterpret_cast<Mock_IProxyEvent<int>*>(event.pImpl.get());
        EXPECT_CALL(mockEvent, deinit);
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync);
        proxy.deinit(event);
    }

    // Deinit without components
    {
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(0);
        proxy.deinit();
    }
}

/** @test Component creation. */
TEST_F(Proxy_UT, createProxy)
{
    // IPC deployment
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillOnce(Return("foo"));
    proxy.createProxy(ServiceHandle{DeploymentType::IPC, 1U, 0U}, MyServiceCfg);

    // Not configured SOME/IP deployment
    EXPECT_THROW(proxy.createProxy(ServiceHandle{DeploymentType::SOME_IP, 1U, 0U}, MyServiceCfg),
                 ara::com::ComException);

    // Configured SOME/IP deployment
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillOnce(Return("foo"));
    proxy.createProxy(ServiceHandle{DeploymentType::SOME_IP, 2U, 0U}, MyServiceCfg);

    // UNKNOWN/Error deployment
    EXPECT_THROW(proxy.createProxy(ServiceHandle{DeploymentType::UNKNOWN, 2U, 0U}, MyServiceCfg),
                 ara::com::ComException);
    EXPECT_THROW(proxy.createProxy(ServiceHandle{static_cast<DeploymentType>(42U), 2U, 0U}, MyServiceCfg),
                 ara::com::ComException);
}

/** @test Call to StopFindService. */
TEST_F(Proxy_UT, StopFindService)
{
    EXPECT_CALL(com::sd::Runtime::GetInstance(), stopFindService(_));

    proxy.StopFindService(FindServiceHandle{});
}

} // namespace testing
} // namespace com
