/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// COM mockins & co
// First
#include "mockins/com/ErrorHandler.hpp"
// Second
#include "fakes/com/someip/logger/someip_log.hpp"
#include "fakes/com/utils/Logger.hpp"
#include "mockins/com/sd/FindServiceDispatcher.hpp"
// Last
#include "mockins/com/sd/Client.hpp"

// Unit Under Test
#define private public
#define protected public
#include "GatewayClient.cpp"
#undef private
#undef protected

// Other includes
#include "mocks/pipc/rte/Mock_IRuntime.hpp"
#include "pipc/rte/ProviderId.hpp"
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com;
using namespace com::sd;

static pipc::rte::CustomProviderId<pipc::rte::ProviderIdFormat, 0U> providerId{1U, 0U, static_cast<uint16_t>(0U)};
static constexpr VersionedServiceId versionedServiceId = {42, 1};
static VersionedInstanceId versionedInstanceId{42U, 1U};
static const RequiredVersionedInstanceId requiredVersionedInstanceId{42U, 0U, false};
static constexpr FindServiceId findServiceId               = 44;
static constexpr FindServiceHandle findServiceHandleSomeIp = {ara::com::DeploymentType::SOME_IP, findServiceId};
static constexpr pipc::transport::Port port = pipc::transport::MakePort(static_cast<pipc::transport::Port>(0U));

namespace test
{
namespace sd_ut
{
class GatewayClient_UT : public Test
{
public:
    GatewayClient_UT()
    {
        com::mock::ErrorHandler = &errorHandler;
        testClientOptional.emplace(findServiceDispatcher, NetworkBindingEnum::SOME_IP, providerId, port, pipcRuntime);

        // Default use case is a connected client
        testClient.connected_ = true;
        testClient.socket_    = &socket;
    }

    ~GatewayClient_UT()
    {
        if (testClient.connected_)
        {
            EXPECT_CALL(pipcRuntime, unregisterUser).WillOnce(Return());
            EXPECT_CALL(testClientBase, doUnregistration);
        }
        testClient.doUnregistration();
    }

    /** @brief The mocked(-in) findServiceDispatcher. */
    FindServiceDispatcher findServiceDispatcher;

    /** @brief The mocked PIPC Runtime. */
    pipc::rte::mock::Mock_IRuntime pipcRuntime;

    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;

    /** @brief The mocked(-in) PIMP Socket. */
    pipc::network::Socket socket;

    /** @brief Mocked error handler. */
    com::mock::Mock_ErrorHandler errorHandler;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<GatewayClient> testClientOptional;
    GatewayClient& testClient = *testClientOptional;
    Client& testClientBase    = *testClientOptional;
};

/** @test Calls to registerSkeleton. */
TEST_F(GatewayClient_UT, registerSkeleton)
{
    EXPECT_CALL(testClientBase, registerSkeleton).Times(2).WillRepeatedly(Return(Result<void>::FromValue()));
    testClient.registerSkeleton(versionedServiceId, versionedInstanceId);
    testClient.registerSkeleton(versionedServiceId, versionedInstanceId);
}

/** @test Calls to registerProxy. */
TEST_F(GatewayClient_UT, registerProxy)
{
    EXPECT_CALL(testClientBase, registerProxy).Times(2).WillRepeatedly(Return(Result<void>::FromValue()));
    testClient.registerProxy(versionedServiceId, versionedInstanceId);
    testClient.registerProxy(versionedServiceId, versionedInstanceId);
}

/**
 * @test Calls to findService with an InstanceIdContainer.
 */
TEST_F(GatewayClient_UT, findService_InstanceIdContainer)
{
    EXPECT_CALL(testClientBase, findService).Times(2).WillRepeatedly(Return(Result<ServiceHandleContainer>::FromValue()));
    testClient.findService(versionedServiceId, {requiredVersionedInstanceId});
    testClient.findService(versionedServiceId, {requiredVersionedInstanceId});
}

/**
 * @test Calls to startFindService with an InstanceIdContainer.
 */
TEST_F(GatewayClient_UT, startFindService_InstanceIdContainer)
{
    FindServiceHandler findServiceHandler;
    EXPECT_CALL(testClientBase, startFindService).Times(2).WillRepeatedly(Return(Result<FindServiceHandle>::FromValue()));
    testClient.startFindService(findServiceHandler, versionedServiceId, {requiredVersionedInstanceId});
    testClient.startFindService(findServiceHandler, versionedServiceId, {requiredVersionedInstanceId});
}

/**
 * @test Calls to getProviderId.
 */
TEST_F(GatewayClient_UT, getProviderId)
{
    ASSERT_EQ(testClient.getProviderId(), providerId);
}

/**
 * @test Calls to getPort.
 */
TEST_F(GatewayClient_UT, getPort)
{
    ASSERT_EQ(testClient.getPort(), port);
}

/**
 * @test Calls to isProvider.
 */
TEST_F(GatewayClient_UT, isProvider)
{
    ASSERT_FALSE(testClient.isProvider());
}

/**
 * @test Calls to init.
 */
TEST_F(GatewayClient_UT, init)
{
    // Nothing to test
    testClient.init();
}

/**
 * @test Calls to onProviderOnline.
 */
TEST_F(GatewayClient_UT, onProviderOnline)
{
    testClient.socket_ = &socket;
    EXPECT_CALL(testClient.replyReceivedSignal_, post);
    testClient.onProviderOnline(socket, port);
    ASSERT_EQ(testClient.socket_, &socket);
}

/**
 * @test Calls to onProviderOffline.
 */
TEST_F(GatewayClient_UT, onProviderOffline)
{
    ASSERT_TRUE(testClient.connected_);

    // Client was not used yet
    testClient.onProviderOffline();
    ASSERT_FALSE(testClient.connected_);

    // Client has already been used
    testClient.used_ = true;
    EXPECT_CALL(errorHandler, CriticalError);
    testClient.onProviderOffline();
    ASSERT_FALSE(testClient.connected_);
}

/**
 * @test Calls to onProviderOffline.
 */
TEST_F(GatewayClient_UT, onSocketOffline)
{
    ASSERT_TRUE(testClient.connected_);

    // Client was not used yet
    testClient.onSocketOffline(socket);
    ASSERT_FALSE(testClient.connected_);

    // Client has already been used
    testClient.used_ = true;
    EXPECT_CALL(errorHandler, CriticalError);
    testClient.onSocketOffline(socket);
    ASSERT_FALSE(testClient.connected_);

    // Call with a different socket
    pipc::network::Socket otherSocket;
    testClient.onSocketOffline(otherSocket);
}

/**
 * @test Calls to waitForConnection.
 */
TEST_F(GatewayClient_UT, waitForConnection)
{
    EXPECT_CALL(testClientBase, doRegistration).WillRepeatedly(Return());
    EXPECT_CALL(pipcRuntime, registerUser).WillRepeatedly(Return(pipc::ReturnCode::kOk));
    testClient.connected_ = false;

    // The server does not come online
    {
        EXPECT_CALL(testClient.replyReceivedSignal_, waitFor_).WillOnce(Return(false));
        EXPECT_CALL(errorHandler, CriticalError);
        testClient.waitForConnection();
    }

    // The server goes online immediately
    {
        EXPECT_CALL(testClient.replyReceivedSignal_, waitFor_).WillOnce(Return(true));
        testClient.waitForConnection();
        testClient.connected_ = false;
    }

    // The server goes online after a long time
    {
        EXPECT_CALL(testClient.replyReceivedSignal_, waitFor_).WillOnce([]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(6000));
            return true;
        });
        testClient.waitForConnection();
        testClient.connected_ = false;
    }
}

} // namespace sd_ut
} // namespace test
