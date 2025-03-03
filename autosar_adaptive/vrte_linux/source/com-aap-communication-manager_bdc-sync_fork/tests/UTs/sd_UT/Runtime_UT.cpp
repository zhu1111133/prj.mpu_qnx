/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM mockins
// runtime mockin first
#include "mockins/ara/com/runtime/runtime_Static.h"
// ServiceHandleFilter stub second
#include "stubs/com/sd/ServiceHandleFilter.hpp"
//
#include "fakes/com/someip/logger/someip_log.hpp"
#include "mockins/com/sd/Client.hpp"
#include "mockins/com/sd/FindServiceDispatcher.hpp"
#include "mockins/com/sd/GatewayClient.hpp"
#include "stubs/ara/com/runtime/runtime.h"

// Unit Under Test
#define private public
#define protected public
#include "Runtime.cpp"
#undef private
#undef protected

// Other includes
#include "Config.hpp"
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com;
using namespace com::sd;

static constexpr FindServiceHandle findServiceHandleIpc{ara::com::DeploymentType::IPC, 45};
static constexpr FindServiceHandle findServiceHandleSomeIp{ara::com::DeploymentType::SOME_IP, 45};
static constexpr FindServiceHandle findServiceHandleUNKNOWN{ara::com::DeploymentType::UNKNOWN, 45};
static constexpr FindServiceHandle findServiceHandleInvalid{static_cast<ara::com::DeploymentType>(42U), 45};

static InstanceIdentifier InstanceIdentifierIpc{CreateInstanceIdentifier(DeploymentType::IPC, 1U)};
static InstanceIdentifier InstanceIdentifierSomeIpValid{CreateInstanceIdentifier(DeploymentType::SOME_IP, 1U)};
static InstanceIdentifier InstanceIdentifierSomeIpInvalid{CreateInstanceIdentifier(DeploymentType::SOME_IP, 2U)};
static InstanceIdentifier InstanceIdentifierUnknown{"1"};
static InstanceIdentifier InstanceIdentifierInvalid{CreateInstanceIdentifier(static_cast<DeploymentType>(42U), 1U)};
static InstanceSpecifier InstanceSpecifierAbc{"Abc"};

ServiceHandleContainer ServiceHandleFilter::FoundServiceHandles{ServiceHandle{DeploymentType::SOME_IP, 1234U, 0U}};

namespace test
{
namespace sd_ut
{
/// @defgroup service_discovery_runtime_tests SD_Runtime UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Sd_Runtime_UT_Test
///     :id: TS_UT_Sd_Runtime
///     :status: accepted
///     :tests: SWS_CM_00103, SWS_CM_00123, SWS_CM_00125, SWS_CM_00623, SWS_CM_00622, SWS_CM_00122, SC_COM_SD
///
///         **Test Design**
///
///            Tests, that the Registration of Skeletons and Proxies works as specified.
///            If relevant, the supported deployment types are considered by each test.
///
///         .. doxygengroup:: SD_Runtime_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class Runtime_UT : public Test
{
public:
    Runtime_UT()
    {
        EXPECT_CALL(pipcRuntime, getSdSocket).WillRepeatedly(ReturnRef(socket));
        testRuntimeOptional.emplace();

        ara::com::runtime::mockin::MockRuntime = &araComRuntime;
    }

    ~Runtime_UT()
    {
        // Respect the call order of deinits & threadsync
        InSequence s;

        EXPECT_CALL(testRuntime.ipcClient_, doUnregistration);
        EXPECT_CALL(testRuntime.someIpClient_, doUnregistration);
        EXPECT_CALL(pipcRuntime, threadSync);
    }

    /** @brief Expectations required when destroying the Runtime singleton. */
    static void TearDownTestSuite()
    {
        // Respect the call order of deinits & threadsync
        InSequence s;

        EXPECT_CALL(Runtime::GetInstance().ipcClient_, doUnregistration);
        EXPECT_CALL(Runtime::GetInstance().someIpClient_, doUnregistration);
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync);
    }

    /** @brief Mocked(-in) (sd) socket. */
    pipc::network::Socket socket;

    /** @brief The mocked(-in) PIPC SD Runtime. */
    pipc::sd::Runtime& pipcRuntime = pipc::sd::Runtime::GetInstance();

    /** @brief Mocked(-in) runtime namespace functions. */
    NiceMock<ara::com::runtime::testing::Mock_runtime> araComRuntime;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<Runtime> testRuntimeOptional;
    Runtime& testRuntime = *testRuntimeOptional;
};

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Call to GetInstance.
///
/// **Expected Result:**
///
///  Call to GetInstance without error.
///
/// @endverbatim
TEST_F(Runtime_UT, GetInstance)
{
    static_cast<void>(Runtime::GetInstance());
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Calls to registerSkeleton().
///
/// **Expected Result:**
///
///  An ara::core::Result which has a Value or an Error.
///
/// @endverbatim
TEST_F(Runtime_UT, registerSkeleton)
{
    // IPC deployment
    EXPECT_CALL(testRuntime.ipcClient_, registerSkeleton).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_TRUE(testRuntime.registerSkeleton(InstanceIdentifierIpc, MyServiceCfg).HasValue());

    // Invalid SOME/IP deployment
    EXPECT_FALSE(testRuntime.registerSkeleton(InstanceIdentifierSomeIpInvalid, MyServiceCfg).HasValue());

    // Valid SOME/IP deployment
    EXPECT_CALL(testRuntime.someIpClient_, registerSkeleton).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_TRUE(testRuntime.registerSkeleton(InstanceIdentifierSomeIpValid, MyServiceCfg).HasValue());

    // Unknown deployment
    EXPECT_FALSE(testRuntime.registerSkeleton(InstanceIdentifierUnknown, MyServiceCfg).HasValue());

    // Invalid deployment
    EXPECT_FALSE(testRuntime.registerSkeleton(InstanceIdentifierInvalid, MyServiceCfg).HasValue());
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Calls to unregisterSkeleton().
///
/// **Expected Result:**
///
///  A call to the deployments unregisterSkeleton function.
///
/// @endverbatim
TEST_F(Runtime_UT, unregisterSkeleton)
{
    // IPC deployment
    EXPECT_CALL(testRuntime.ipcClient_, unregisterSkeleton);
    testRuntime.unregisterSkeleton(InstanceIdentifierIpc, MyServiceCfg);

    // SOME/IP deployment
    EXPECT_CALL(testRuntime.someIpClient_, unregisterSkeleton);
    testRuntime.unregisterSkeleton(InstanceIdentifierSomeIpValid, MyServiceCfg);

    // Unknown deployment
    testRuntime.unregisterSkeleton(InstanceIdentifierUnknown, MyServiceCfg);

    // Invalid deployment
    testRuntime.unregisterSkeleton(InstanceIdentifierInvalid, MyServiceCfg);
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Calls to registerProxy().
///
/// **Expected Result:**
///
///  An ara::core::Result which has a Value.
///
/// @endverbatim
TEST_F(Runtime_UT, registerProxy)
{
    ASSERT_TRUE(testRuntime.registerProxy(InstanceIdentifierIpc, MyServiceCfg).HasValue());
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Calls to offerService() according to SWS_CM_00103.
///
/// **Expected Result:**
///
///  Calls to the deployments specific proxies member functions which enable OfferService().
///
/// @endverbatim
//@ID{[SWS_CM_00103]}
TEST_F(Runtime_UT, offerService)
{
    // IPC deployment
    EXPECT_CALL(testRuntime.ipcClient_, offerService);
    EXPECT_CALL(testRuntime.ipcClient_, sdSync);
    testRuntime.offerService(InstanceIdentifierIpc, MyServiceCfg);

    // SOME/IP deployment
    EXPECT_CALL(testRuntime.someIpClient_, offerService);
    EXPECT_CALL(pipcRuntime, sdSync);
    EXPECT_CALL(testRuntime.someIpClient_, sdSync);
    testRuntime.offerService(InstanceIdentifierSomeIpValid, MyServiceCfg);

    // Unknown deployment
    testRuntime.offerService(InstanceIdentifierUnknown, MyServiceCfg);

    // Invalid deployment
    testRuntime.offerService(InstanceIdentifierInvalid, MyServiceCfg);
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to stopOfferService.**
///
///  Calls to stopOfferService() according to SWS_CM_00104.
///
/// **Expected Result:**
///
///  Calls to the deployments specific proxies member functions which enable StopOfferService().
///
/// @endverbatim
TEST_F(Runtime_UT, stopOfferService)
{
    // IPC deployment
    EXPECT_CALL(testRuntime.ipcClient_, stopOfferService);
    EXPECT_CALL(testRuntime.ipcClient_, sdSync);
    testRuntime.stopOfferService(InstanceIdentifierIpc, MyServiceCfg);

    // SOME/IP deployment
    EXPECT_CALL(testRuntime.someIpClient_, stopOfferService);
    EXPECT_CALL(pipcRuntime, sdSync);
    EXPECT_CALL(testRuntime.someIpClient_, sdSync);
    testRuntime.stopOfferService(InstanceIdentifierSomeIpValid, MyServiceCfg);

    // Unknown deployment
    testRuntime.stopOfferService(InstanceIdentifierUnknown, MyServiceCfg);

    // Invalid deployment
    testRuntime.stopOfferService(InstanceIdentifierInvalid, MyServiceCfg);
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Calls to findService() with an InstanceIdentifier according to SWS_CM_00122.
///
/// **Expected Result:**
///
///  - findService of the corresponding client is called if instance is valid
///  - error is returned if InstanceIdentifier has no configuration
///  - in case of SOME/IP the ServiceHandleFilter is used to filter the result
///
/// @endverbatim
TEST_F(Runtime_UT, findService_InstanceIdentifier)
{
    // IPC deployment
    EXPECT_CALL(testRuntime.ipcClient_, findService).WillOnce(Return(Result<ServiceHandleContainer>::FromValue()));
    ASSERT_TRUE(testRuntime.findService(InstanceIdentifierIpc, MyServiceCfg).HasValue());

    // Invalid SOME/IP deployment
    ASSERT_FALSE(testRuntime.findService(InstanceIdentifierSomeIpInvalid, MyServiceCfg).HasValue());

    // Valid SOME/IP deployment, error returned from client
    EXPECT_CALL(testRuntime.someIpClient_, findService)
        .WillOnce(Return(Result<ServiceHandleContainer>::FromError(ComErrc::kNetworkBindingFailure)));
    ASSERT_FALSE(testRuntime.findService(InstanceIdentifierSomeIpValid, MyServiceCfg).HasValue());

    // Valid SOME/IP deployment
    EXPECT_CALL(testRuntime.someIpClient_, findService).WillOnce(Return(Result<ServiceHandleContainer>::FromValue()));
    auto serviceHandleResult = testRuntime.findService(InstanceIdentifierSomeIpValid, MyServiceCfg);
    ASSERT_TRUE(serviceHandleResult.HasValue());
    ASSERT_EQ(serviceHandleResult.Value(), ServiceHandleFilter::FoundServiceHandles);

    // Unknown deployment
    ASSERT_FALSE(testRuntime.findService(InstanceIdentifierUnknown, MyServiceCfg).HasValue());
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Calls findService with an InstanceSpecifier.
///
/// **Expected Result:**
///
///  - startFindService of the corresponding client is called if instance is valid
///  - error is returned if InstanceIdentifier has no configuration
///  - in case of SOME/IP the ServiceHandleFilter is used to filter the result
///
/// @endverbatim
TEST_F(Runtime_UT, findService_InstanceSpecifier)
{
    // No resolved instance ids
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromError(ComErrc::kInstanceIDCouldNotBeResolved)));
    ASSERT_FALSE(testRuntime.findService(InstanceSpecifierAbc, MyServiceCfg).HasValue());

    // Some resolved instance ids, erro returned from client
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue(InstanceIdentifierSomeIpValid)));
    EXPECT_CALL(testRuntime.someIpClient_, findService)
        .WillOnce(Return(Result<ServiceHandleContainer>::FromError(ComErrc::kNetworkBindingFailure)));
    ASSERT_FALSE(testRuntime.findService(InstanceSpecifierAbc, MyServiceCfg).HasValue());

    // Some resolved instance ids
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue(InstanceIdentifierSomeIpValid)));
    EXPECT_CALL(testRuntime.someIpClient_, findService).WillOnce(Return(Result<ServiceHandleContainer>::FromValue()));
    auto serviceHandleResult = testRuntime.findService(InstanceSpecifierAbc, MyServiceCfg);
    ASSERT_TRUE(serviceHandleResult.HasValue());
    ASSERT_EQ(serviceHandleResult.Value(), ServiceHandleFilter::FoundServiceHandles);
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Calls to startFindService() with an InstanceId according to SWS_CM_00123.
///
/// **Expected Result:**
///
///  - startFindService of the corresponding client is called if instance is valid
///  - error is returned if InstanceIdentifier has no configuration
///  - in case of SOME/IP the ServiceHandleFilter is used to filter the result
///
/// @endverbatim
TEST_F(Runtime_UT, startFindService_InstanceId)
{
    MockFunction<void(ServiceHandleContainer, FindServiceHandle)> findServiceHandler;
    auto mockFunctionCaller = [&findServiceHandler](auto... args) { findServiceHandler.Call(args...); };

    // IPC deployment
    EXPECT_CALL(testRuntime.ipcClient_, startFindService).WillOnce(Return(Result<FindServiceHandle>::FromValue()));
    ASSERT_TRUE(testRuntime.startFindService({}, InstanceIdentifierIpc, MyServiceCfg).HasValue());

    // Invalid SOME/IP deployment
    ASSERT_FALSE(testRuntime.startFindService({}, InstanceIdentifierSomeIpInvalid, MyServiceCfg).HasValue());

    // Valid SOME/IP deployment
    EXPECT_CALL(testRuntime.someIpClient_, startFindService).WillOnce([](auto findServiceHandler, auto...) {
        findServiceHandler({}, findServiceHandleIpc);
        return Result<FindServiceHandle>::FromValue();
    });
    EXPECT_CALL(findServiceHandler, Call(ServiceHandleFilter::FoundServiceHandles, _));
    ASSERT_TRUE(
        testRuntime.startFindService(mockFunctionCaller, InstanceIdentifierSomeIpValid, MyServiceCfg).HasValue());

    // Unknown or invalid deployment
    ASSERT_FALSE(testRuntime.startFindService({}, InstanceIdentifierUnknown, MyServiceCfg).HasValue());
    ASSERT_FALSE(testRuntime.startFindService({}, InstanceIdentifierInvalid, MyServiceCfg).HasValue());
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Calls startFindService with an InstanceSpecifier.
///
/// **Expected Result:**
///
///  - startFindService of the corresponding client is called if instance is valid
///  - error is returned if InstanceIdentifier has no configuration
///  - in case of SOME/IP the ServiceHandleFilter is used to filter the result
///
/// @endverbatim
TEST_F(Runtime_UT, startFindService_InstanceSpecifier)
{
    MockFunction<void(ServiceHandleContainer, FindServiceHandle)> findServiceHandler;
    auto mockFunctionCaller = [&findServiceHandler](auto... args) { findServiceHandler.Call(args...); };

    // No resolved instance ids
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromError(ComErrc::kInstanceIDCouldNotBeResolved)));
    ASSERT_FALSE(testRuntime.startFindService({}, InstanceSpecifierAbc, MyServiceCfg).HasValue());

    // Some resolved instance ids
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue(InstanceIdentifierSomeIpValid)));
    EXPECT_CALL(testRuntime.someIpClient_, startFindService).WillOnce([](auto findServiceHandler, auto...) {
        findServiceHandler({}, findServiceHandleIpc);
        return Result<FindServiceHandle>::FromValue();
    });
    EXPECT_CALL(findServiceHandler, Call(ServiceHandleFilter::FoundServiceHandles, _));
    ASSERT_TRUE(testRuntime.startFindService(mockFunctionCaller, InstanceSpecifierAbc, MyServiceCfg).HasValue());
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Calls to stopFindService() according to SWS_CM_00125.
///
/// **Expected Result:**
///
///  Call to the proxys stopFindService() function according to its deployment.
///
/// @endverbatim
TEST_F(Runtime_UT, stopFindService)
{
    EXPECT_CALL(testRuntime.ipcClient_, stopFindService);
    testRuntime.stopFindService(findServiceHandleIpc);

    EXPECT_CALL(testRuntime.someIpClient_, stopFindService);
    testRuntime.stopFindService(findServiceHandleSomeIp);

    testRuntime.stopFindService(findServiceHandleUNKNOWN);
    testRuntime.stopFindService(findServiceHandleInvalid);
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to GetSomeIpRequiredServiceInstances**
///
///  **Test Steps:**
///    1. Call GetSomeIpRequiredServiceInstances with different arguments.
///
/// **Expected Result:**
///    1. The results are as specified in the test code.
///
/// @endverbatim
TEST_F(Runtime_UT, GetSomeIpRequiredServiceInstances)
{
    // Error returned by ResolveInstanceIDs
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromError(ComErrc::kInstanceIDCouldNotBeResolved)));
    ASSERT_FALSE(Runtime::GetSomeIpRequiredServiceInstances(InstanceSpecifierAbc, MyServiceCfg).HasValue());

    // No resolved instance ids
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs).WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue()));
    ASSERT_FALSE(Runtime::GetSomeIpRequiredServiceInstances(InstanceSpecifierAbc, MyServiceCfg).HasValue());

    // Instance id without config
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue(InstanceIdentifierSomeIpInvalid)));
    ASSERT_FALSE(Runtime::GetSomeIpRequiredServiceInstances(InstanceSpecifierAbc, MyServiceCfg).HasValue());

    // Instance id with config
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue(InstanceIdentifierSomeIpValid)));
    ASSERT_TRUE(Runtime::GetSomeIpRequiredServiceInstances(InstanceSpecifierAbc, MyServiceCfg).HasValue());

    // ANY instance
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue(
            CreateInstanceIdentifier(DeploymentType::SOME_IP, config::ALL_INSTANCE_IDS_SOMEIP))));
    ASSERT_TRUE(Runtime::GetSomeIpRequiredServiceInstances(InstanceSpecifierAbc, MyServiceCfg).HasValue());
}

} // namespace sd_ut
} // namespace test
