//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
#include "pipc/utils/Semaphore.hpp"

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com;
using namespace com::sd;

static pipc::rte::CustomProviderId<pipc::rte::ProviderIdFormat, 0U> providerId{1U, 0U, static_cast<uint16_t>(0U)};
static constexpr VersionedServiceId versionedServiceId = {42, 1};
static VersionedInstanceId versionedInstanceId{42U, 1U};
static const RequiredVersionedInstanceId requiredVersionedInstanceId{42U, 0U, false};
static constexpr FindServiceId findServiceId           = 44;
static const FindServiceHandle findServiceHandleSomeIp = {ara::com::DeploymentType::SOME_IP, static_cast<uint16_t>(findServiceId)};
static constexpr pipc::transport::Port port = pipc::transport::MakePort(static_cast<pipc::transport::Port>(0U));

namespace test
{
namespace sd_ut
{
/// @defgroup GatewayClient_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: GatewayClient_UT
///     :id: TS_UT_GATEWAYCLIENT
///     :status: accepted
///     :tests: SC_COM_SD
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          GatewayClient class.
///
///      **Test Design**
///
///          Create an instance with a mocked socket, mark it as connected and
///          call the various member functions.
///
///          .. doxygengroup:: GatewayClient_UT_Test_Cases
///              :project: VRTE
/// @endverbatim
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

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls doRegistration() when registerUser returns Error**
///
/// **Test Steps**
///
///  1. Call doRegistration().
///
/// **Expected Result**
///
///  1. CriticalError() of the error handler was called.
///
/// @endverbatim
TEST_F(GatewayClient_UT, doRegistration_Error)
{
    EXPECT_CALL(testClientBase, doRegistration).WillOnce(Return());
    EXPECT_CALL(pipcRuntime, registerUser).WillOnce(Return(pipc::ReturnCode::kNotAvailable));
    EXPECT_CALL(errorHandler, CriticalError).WillOnce(Return());
    testClient.doRegistration();
}

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to registerSkeleton()**
///
/// **Test Steps**
///
///  1. Call registerSkeleton() twice.
///
/// **Expected Result**
///
///  1. registerSkeleton() of the base class was called twice.
///
/// @endverbatim
TEST_F(GatewayClient_UT, registerSkeleton)
{
    EXPECT_CALL(testClientBase, registerSkeleton).Times(2).WillRepeatedly(Return(com::Result<void>::FromValue()));
    testClient.registerSkeleton(versionedServiceId, versionedInstanceId);
    testClient.registerSkeleton(versionedServiceId, versionedInstanceId);
}

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to registerProxy()**
///
/// **Test Steps**
///
///  1. Call registerProxy() twice.
///
/// **Expected Result**
///
///  1. registerProxy() of the base class was called twice.
///
/// @endverbatim
TEST_F(GatewayClient_UT, registerProxy)
{
    EXPECT_CALL(testClientBase, registerProxy).Times(2).WillRepeatedly(Return(com::Result<void>::FromValue()));
    testClient.registerProxy(versionedServiceId, versionedInstanceId);
    testClient.registerProxy(versionedServiceId, versionedInstanceId);
}

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to findService() with an InstanceIdContainer**
///
/// **Test Steps**
///
///  1. Call findService() twice.
///
/// **Expected Result**
///
///  1. findService() of the base class was called twice.
///
/// @endverbatim
TEST_F(GatewayClient_UT, findService_InstanceIdContainer)
{
    EXPECT_CALL(testClientBase, findService)
        .Times(2)
        .WillRepeatedly(Return(com::Result<ServiceHandleContainer>::FromValue()));
    testClient.findService(versionedServiceId, {requiredVersionedInstanceId});
    testClient.findService(versionedServiceId, {requiredVersionedInstanceId});
}

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to startFindService() with an InstanceIdContainer**
///
/// **Test Steps**
///
///  1. Call startFindService() twice.
///
/// **Expected Result**
///
///  1. startFindService() of the base class was called twice.
///
/// @endverbatim
TEST_F(GatewayClient_UT, startFindService_InstanceIdContainer)
{
    FindServiceHandler findServiceHandler;
    EXPECT_CALL(testClientBase, startFindService)
        .Times(2)
        .WillRepeatedly(Return(com::Result<FindServiceId>::FromValue()));
    testClient.startFindService(findServiceHandler, versionedServiceId, {requiredVersionedInstanceId});
    testClient.startFindService(findServiceHandler, versionedServiceId, {requiredVersionedInstanceId});
}

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to getProviderId()**
///
/// **Test Steps**
///
///  1. Call getProviderId().
///
/// **Expected Result**
///
///  1. The returned value is equal to the id the client was constructed with.
///
/// @endverbatim
TEST_F(GatewayClient_UT, getProviderId)
{
    ASSERT_EQ(testClient.getProviderId(), providerId);
}

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to getPort()**
///
/// **Test Steps**
///
///  1. Call getPort().
///
/// **Expected Result**
///
///  1. The returned value is equal to the port the client was constructed with.
///
/// @endverbatim
TEST_F(GatewayClient_UT, getPort)
{
    ASSERT_EQ(testClient.getPort(), port);
}

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to getSegmentSize()**
///
/// **Test Steps**
///
///  1. Call getSegmentSize().
///
/// **Expected Result**
///
///  1. The returned value is equal to 0UL.
///
/// @endverbatim
TEST_F(GatewayClient_UT, getSegmentSize)
{
    ASSERT_EQ(testClient.getSegmentSize(), 0UL);
}

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to isProvider()**
///
/// **Test Steps**
///
///  1. Call isProvider().
///
/// **Expected Result**
///
///  1. The returned value equals false.
///
/// @endverbatim
TEST_F(GatewayClient_UT, isProvider)
{
    ASSERT_FALSE(testClient.isProvider());
}

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to init()**
///
/// **Test Steps**
///
///  1. Call init().
///
/// **Expected Result**
///
///  1. ???
///
/// @endverbatim
// TODO: This test doesn't verify
TEST_F(GatewayClient_UT, init)
{
    // Nothing to test
    testClient.init();
}

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to onProviderOnline()**
///
/// **Test Steps**
///
///  1. Call onProviderOnline().
///
/// **Expected Result**
///
///  1. post() of the internal reply received signal was called.
///
/// @endverbatim
TEST_F(GatewayClient_UT, onProviderOnline)
{
    testClient.socket_ = &socket;
    EXPECT_CALL(testClient.replyReceivedSignal_, post);
    testClient.onProviderOnline(socket, port);
    ASSERT_EQ(testClient.socket_, &socket);
}

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to onProviderOffline()**
///
/// **Test Steps**
///
///  1. Call onProviderOffline().
///  2. Set ``used_`` to true.
///  3. Call onProviderOffline().
///
/// **Expected Result**
///
///  1. ``connected_`` was set to false after each call.
///  2. CriticalError() of the error handler was called during the second call.
///
/// @endverbatim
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

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to onSocketOffline()**
///
/// **Test Steps**
///
///  1. Call onSocketOffline().
///  2. Set ``used_`` to true.
///  3. Call onSocketOffline().
///  4. Call onSocketOffline() with a different socket.
///
/// **Expected Result**
///
///  1. ``connected_`` was set to false after the two first calls.
///  2. CriticalError() of the error handler was called during the second call.
///
/// @endverbatim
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

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to waitForConnection()**
///
/// **Test Steps**
///
///  1. Mock registerUser() of the PIPC runtime to return kOk.
///  2. Set ``connected_`` to false.
///  3. Mock waitFor_() of the internal reply received signal to return false.
///  4. Call waitForConnection().
///  5. Mock waitFor_() of the internal reply received signal to return true.
///  6. Call waitForConnection().
///  7. Set ``connected_`` to false.
///  8. Mock waitFor_() of the internal reply received signal to sleep for 6
///     seconds and return true.
///  9. Call waitForConnection().
///  10. Call waitForConnection() after getting lock and waitForConnection() does not finish.
///  11. waitForConnection() finishes after the status becomes connected and releases lock.
///
/// **Expected Result**
///
///  1. waitFor_() of the reply received signal was called on each call.
///  2. CriticalError() of the error handler was called after the first call.
///  3. doRegistration() is not called when the status becomes connected during getting lock.
///
/// @endverbatim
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

    // Second connected_ check in waitForConnection() is false
    {
        EXPECT_CALL(testClientBase, doRegistration).Times(0);

        pipc::utils::Semaphore semaphore{0, 0};
        testClient.connected_ = false;

        // Get lock for preventing to get lock in waitForConnection()
        testClient.transactionMutex_.lock();

        // Activate thread
        std::thread t1([&] {
            // Post semaphore of indicating that this thread is running
            semaphore.post();

            // Call waitForConnection()
            testClient.waitForConnection();
        });

        // Wait that the thread is running
        semaphore.wait();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        // Change the connected variable used in waitForConnection()
        testClient.connected_ = true;

        // Unlock
        testClient.transactionMutex_.unlock();

        // Join the thread
        t1.join();
    }
}

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that isGrantDenied returns the value of grantDenied_**
///
/// **Test Steps**
///  Call isGrantDenied function.
///
/// **Expected Result**
///  The result will be the same as ``grantDenied_``.
///
/// @endverbatim
TEST_F(GatewayClient_UT, isGrantDenied)
{
    EXPECT_EQ(testClient.isGrantDenied(), testClient.grantDenied_);
}

/// @addtogroup GatewayClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that setGrantDenied set grantDenied_ true**
///
/// **Test Steps**
///  Call setGrantDenied function.
///
/// **Expected Result**
///  ``grantDenied_`` will be set to true.
///
/// @endverbatim
TEST_F(GatewayClient_UT, setGrantDenied)
{
    testClient.setGrantDenied();
    EXPECT_TRUE(testClient.grantDenied_);
}

} // namespace sd_ut
} // namespace test
