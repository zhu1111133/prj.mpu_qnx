//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// COM stubs
#include "stubs/COMClientFlatBuffer/comclient_flatcfg_generated.h"
#include "stubs/com/sd/Config.hpp"

// PIPC mockins
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM mockins
// runtime mockin first
#include "mockins/ara/com/runtime/runtime_Static.h"
// client flatcfg mockin second
#include "mockins/com/config/ClientFlatConfig.hpp"
// ServiceHandleFilter stub third
#include "stubs/com/sd/ServiceHandleFilter.hpp"
//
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
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com;
using namespace com::sd;

static const FindServiceHandle findServiceHandleIpc{DeploymentType::IPC, 45};
static const FindServiceHandle findServiceHandleImplicit{DeploymentType::IMPLICIT, 45};
static const FindServiceHandle findServiceHandleSomeIp{DeploymentType::SOME_IP, 45};

static InstanceIdentifier ipcId{"IPC:1"};
static InstanceIdentifier someipId{"SOMEIP:2"};
static InstanceIdentifier implicitId{"3"};
static InstanceSpecifier InstanceSpecifierAbc{"Abc"};

ServiceHandle ipcServiceHandle{DeploymentType::IPC, 123U, 1U, 0U};
ServiceHandle someipServiceHandle{DeploymentType::SOME_IP, 1234U, 1U, 0U};
ServiceHandleContainer ServiceHandleFilter::FoundServiceHandles{someipServiceHandle};

static ProvidedInstance providedIpcInstance;
static RequiredInstance requiredIpcInstance;
static ipc::ProvidedServiceInstance providedIpcServiceInstance;
static ipc::RequiredServiceInstance requiredIpcServiceInstance;
static COMCLIENTFlatBuffer::IpcDeployment ipcDeployment;

static implicit::Deployment implicitDeployment{"name", 1U, nullptr, nullptr, nullptr};
static ProvidedInstance providedImplicitInstance;
static RequiredInstance requiredImplicitInstance;
static implicit::ProvidedServiceInstance providedImplicitServiceInstance{&implicitDeployment, 3U};
static implicit::RequiredServiceInstance requiredImplicitServiceInstance{&implicitDeployment, 3U};

static ProvidedInstance providedSomeipInstance;
static RequiredInstance requiredSomeipInstance;
static someip::ProvidedServiceInstance providedSomeipServiceInstance;
static someip::RequiredServiceInstance requiredSomeipServiceInstance;
static COMCLIENTFlatBuffer::SomeipDeployment someipDeployment;

static ProvidedInstance providedIpcNullInstance;
static RequiredInstance requiredIpcNullInstance;
static RequiredInstance requiredSomeipNullInstance;

namespace test
{
namespace sd_ut
{
/// @defgroup service_discovery_runtime_tests SD_Runtime UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SD_Runtime_UT
///     :id: TS_UT_Sd_Runtime
///     :status: accepted
///     :tests: SWS_CM_ARA_EXT_00103, SWS_CM_EXT_00123, SWS_CM_EXT_00125_1, SWS_CM_EXT_00623, SWS_CM_EXT_00622_1,
///             SWS_CM_EXT_00122, SWS_CM_EXT_00110, SWS_CM_EXT_00111, SWS_CM_EXT_00220, SC_COM_SD
///     :tags: test_req_based, test_interface
///
///     **Test Scope**
///
///         Tests, that the Registration of Skeletons and Proxies works as specified.
///         If relevant, the supported deployment types are considered by each test.
///
///     **Test Design**
///
///         Check the creation of a new Runtime instance and call the various member functions.
///
///         .. doxygengroup:: SD_Runtime_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class SD_Runtime_UT : public Test
{
public:
    SD_Runtime_UT()
    {
        EXPECT_CALL(pipcRuntime, getSdSocket).WillRepeatedly(ReturnRef(socket));
        testRuntimeOptional.emplace();

        ara::com::runtime::mockin::MockRuntime = &araComRuntime;
    }

    ~SD_Runtime_UT()
    {
        // Respect the call order of deinits & threadsync
        InSequence s;

        EXPECT_CALL(testRuntime.implicitIpcClient_, doUnregistration);
        EXPECT_CALL(testRuntime.explicitIpcClient_, doUnregistration);
        EXPECT_CALL(testRuntime.someIpClient_, doUnregistration);
        EXPECT_CALL(pipcRuntime, threadSync);
    }

    static void SetUpTestSuite()
    {
        // IPC deployment
        {
            EXPECT_CALL(ipcDeployment, serviceId).Times(AnyNumber()).WillRepeatedly(Return(1));
            EXPECT_CALL(ipcDeployment, majorVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
            EXPECT_CALL(ipcDeployment, minorVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
        }

        // Provided IPC
        {
            providedIpcInstance.emplace<const ipc::ProvidedServiceInstance*>(&providedIpcServiceInstance);
            EXPECT_CALL(providedIpcServiceInstance, instanceId).Times(AnyNumber()).WillRepeatedly(Return(1));
            EXPECT_CALL(providedIpcServiceInstance, deployment).Times(AnyNumber()).WillRepeatedly(Return(&ipcDeployment));
        }

        // Required IPC
        {
            requiredIpcInstance.emplace<const ipc::RequiredServiceInstance*>(&requiredIpcServiceInstance);
            EXPECT_CALL(requiredIpcServiceInstance, instanceId).Times(AnyNumber()).WillRepeatedly(Return(1));
            EXPECT_CALL(requiredIpcServiceInstance, deployment).Times(AnyNumber()).WillRepeatedly(Return(&ipcDeployment));
            EXPECT_CALL(requiredIpcServiceInstance, requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
            EXPECT_CALL(requiredIpcServiceInstance, minimumMinorVersionFlag)
                .Times(AnyNumber())
                .WillRepeatedly(Return(false));
        }

        // Provided Implicit
        {
            providedImplicitInstance.emplace<const implicit::ProvidedServiceInstance*>(&providedImplicitServiceInstance);
        }

        // Required Implicit
        {
            requiredImplicitInstance.emplace<const implicit::RequiredServiceInstance*>(&requiredImplicitServiceInstance);
        }

        // SOMEIP deployment
        {
            flatbuffers::String name = "name";
            EXPECT_CALL(someipDeployment, serviceInterfaceName).Times(AnyNumber()).WillRepeatedly(Return(&name));
            EXPECT_CALL(someipDeployment, serviceId).Times(AnyNumber()).WillRepeatedly(Return(10));
            EXPECT_CALL(someipDeployment, majorVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
            EXPECT_CALL(someipDeployment, minorVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
        }

        // Provided SOMEIP
        {
            providedSomeipInstance.emplace<const someip::ProvidedServiceInstance*>(&providedSomeipServiceInstance);
            EXPECT_CALL(providedSomeipServiceInstance, instanceId).Times(AnyNumber()).WillRepeatedly(Return(2));
            EXPECT_CALL(providedSomeipServiceInstance, deployment)
                .Times(AnyNumber())
                .WillRepeatedly(Return(&someipDeployment));
        }

        // Required SOMEIP
        {
            requiredSomeipInstance.emplace<const someip::RequiredServiceInstance*>(&requiredSomeipServiceInstance);
            EXPECT_CALL(requiredSomeipServiceInstance, instanceId).Times(AnyNumber()).WillRepeatedly(Return(2));
            EXPECT_CALL(requiredSomeipServiceInstance, requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
            EXPECT_CALL(requiredSomeipServiceInstance, minimumMinorVersionFlag)
                .Times(AnyNumber())
                .WillRepeatedly(Return(false));
            EXPECT_CALL(requiredSomeipServiceInstance, deployment)
                .Times(AnyNumber())
                .WillRepeatedly(Return(&someipDeployment));
        }

        // Provided IPC nullptr
        {
            providedIpcNullInstance.emplace<const ipc::ProvidedServiceInstance*>(nullptr);
        }

        // Required IPC nullptr
        {
            requiredIpcNullInstance.emplace<const ipc::RequiredServiceInstance*>(nullptr);
        }

        // Required SOMEIP nullptr
        {
            requiredSomeipNullInstance.emplace<const someip::RequiredServiceInstance*>(nullptr);
        }
    }

    /** @brief Expectations required when destroying the Runtime singleton. */
    static void TearDownTestSuite()
    {
        // Respect the call order of deinits & threadsync
        InSequence s;

        EXPECT_CALL(Runtime::GetInstance().implicitIpcClient_, doUnregistration);
        EXPECT_CALL(Runtime::GetInstance().explicitIpcClient_, doUnregistration);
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
/// **Test Case: Check GetInstance**
///
/// **Test Steps**
///  1. Call GetInstance.
///
/// **Expected Result**
///  Call to GetInstance without error.
///
/// @endverbatim
TEST_F(SD_Runtime_UT, GetInstance)
{
    static_cast<void>(Runtime::GetInstance());
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check registerSkeleton**
///
/// **Test Steps**
///  1. Call registerSkeleton.
///
/// **Expected Result**
///  An ara::core::Result which has a value or an error.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00622_1]}
TEST_F(SD_Runtime_UT, registerSkeleton)
{
    // IPC deployment
    EXPECT_CALL(testRuntime.explicitIpcClient_, registerSkeleton).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_TRUE(testRuntime.registerSkeleton(providedIpcInstance).HasValue());

    // Implicit deployment
    EXPECT_CALL(testRuntime.implicitIpcClient_, registerSkeleton).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_TRUE(testRuntime.registerSkeleton(providedImplicitInstance).HasValue());

    // SOME/IP deployment
    EXPECT_CALL(testRuntime.someIpClient_, registerSkeleton).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_TRUE(testRuntime.registerSkeleton(providedSomeipInstance).HasValue());

    // IPC deployment - null
    EXPECT_CALL(testRuntime.explicitIpcClient_, registerSkeleton).Times(0);
    EXPECT_TRUE(testRuntime.registerSkeleton(providedIpcNullInstance).CheckError(ComErrc::kNetworkBindingFailure));

    // No deployment
    config::ProvidedInstance instance;
    EXPECT_TRUE(testRuntime.registerSkeleton(instance).CheckError(ComErrc::kInvalidInstanceIdentifierString));
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check unregisterSkeleton**
///
/// **Test Steps**
///  1. Call unregisterSkeleton.
///
/// **Expected Result**
///  A call to the deployments unregisterSkeleton function.
///
/// @endverbatim
TEST_F(SD_Runtime_UT, unregisterSkeleton)
{
    // IPC deployment
    EXPECT_CALL(testRuntime.explicitIpcClient_, unregisterSkeleton);
    testRuntime.unregisterSkeleton(providedIpcInstance);

    // Implicit deployment
    EXPECT_CALL(testRuntime.implicitIpcClient_, unregisterSkeleton);
    testRuntime.unregisterSkeleton(providedImplicitInstance);

    // SOME/IP deployment
    EXPECT_CALL(testRuntime.someIpClient_, unregisterSkeleton);
    testRuntime.unregisterSkeleton(providedSomeipInstance);

    // No deployment
    config::ProvidedInstance instance;
    testRuntime.unregisterSkeleton(instance);
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check registerProxy**
///
/// **Test Steps**
///  1. Call registerProxy.
///
/// **Expected Result**
///  An ara::core::Result which has a value.
///
/// @endverbatim
TEST_F(SD_Runtime_UT, registerProxy)
{
    config::RequiredInstance instance;
    ASSERT_TRUE(testRuntime.registerProxy(instance).HasValue());
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check offerService according to SWS_CM_ARA_EXT_00103**
///
///
/// **Test Steps**
///  1. Call offerService.
///
/// **Expected Result**
///  Calls to the deployments specific proxies member functions which enable offerService.
///
/// @endverbatim
//@ID{[SWS_CM_ARA_EXT_00103]}
TEST_F(SD_Runtime_UT, offerService)
{
    // IPC deployment
    EXPECT_CALL(testRuntime.explicitIpcClient_, offerService);
    EXPECT_CALL(testRuntime.explicitIpcClient_, sdSync);
    testRuntime.offerService(providedIpcInstance);

    // Implicit deployment
    EXPECT_CALL(testRuntime.implicitIpcClient_, offerService);
    EXPECT_CALL(testRuntime.implicitIpcClient_, sdSync);
    testRuntime.offerService(providedImplicitInstance);

    // SOME/IP deployment
    EXPECT_CALL(testRuntime.someIpClient_, offerService);
    EXPECT_CALL(pipcRuntime, sdSync);
    EXPECT_CALL(testRuntime.someIpClient_, sdSync);
    testRuntime.offerService(providedSomeipInstance);

    // No deployment
    config::ProvidedInstance instance;
    testRuntime.offerService(instance);
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check stopOfferService according to SWS_CM_EXT_00104**
///
///
/// **Test Steps**
///  1. Call stopOfferService.
///
/// **Expected Result**
///  Calls to the deployments specific proxies member functions which enable stopOfferService.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00104]}
TEST_F(SD_Runtime_UT, stopOfferService)
{
    // IPC deployment
    EXPECT_CALL(testRuntime.explicitIpcClient_, stopOfferService);
    EXPECT_CALL(testRuntime.explicitIpcClient_, sdSync);
    testRuntime.stopOfferService(providedIpcInstance);

    // Implicit deployment
    EXPECT_CALL(testRuntime.implicitIpcClient_, stopOfferService);
    EXPECT_CALL(testRuntime.implicitIpcClient_, sdSync);
    testRuntime.stopOfferService(providedImplicitInstance);

    // SOME/IP deployment
    EXPECT_CALL(testRuntime.someIpClient_, stopOfferService);
    EXPECT_CALL(pipcRuntime, sdSync);
    EXPECT_CALL(testRuntime.someIpClient_, sdSync);
    testRuntime.stopOfferService(providedSomeipInstance);

    // No deployment
    config::ProvidedInstance instance;
    testRuntime.stopOfferService(instance);
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check findService with an InstanceIdentifier according to SWS_CM_EXT_00122 and SWS_CM_EXT_00220**
///
/// **Test Steps**
///  1. Call findService.
///
/// **Expected Result**
///  1. findService of the corresponding client is called if instance is valid.
///  2. Error is returned if InstanceIdentifier has no configuration.
///  3. In case of SOME/IP the ServiceHandleFilter is used to filter the result.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00122, SWS_CM_EXT_00220, SWS_CM_EXT_00622_1]}
TEST_F(SD_Runtime_UT, findService_InstanceIdentifier)
{
    // IPC deployment
    EXPECT_CALL(testRuntime.explicitIpcClient_, findService)
        .WillOnce(Return(Result<ServiceHandleContainer>::FromValue()));
    ASSERT_TRUE(testRuntime.findService(requiredIpcInstance).HasValue());

    // Implicit deployment
    EXPECT_CALL(testRuntime.implicitIpcClient_, findService)
        .WillOnce(Return(Result<ServiceHandleContainer>::FromValue()));
    EXPECT_TRUE(testRuntime.findService(requiredImplicitInstance).HasValue());

    // Valid SOME/IP deployment, error returned from client
    EXPECT_CALL(testRuntime.someIpClient_, findService)
        .WillOnce(Return(Result<ServiceHandleContainer>::FromError(ComErrc::kNetworkBindingFailure)));
    ASSERT_FALSE(testRuntime.findService(requiredSomeipInstance).HasValue());

    // Valid SOME/IP deployment
    EXPECT_CALL(testRuntime.someIpClient_, findService).WillOnce(Return(Result<ServiceHandleContainer>::FromValue()));
    auto serviceHandleResult = testRuntime.findService(requiredSomeipInstance);
    ASSERT_TRUE(serviceHandleResult.HasValue());
    ASSERT_EQ(serviceHandleResult.Value(), ServiceHandleFilter::FoundServiceHandles);

    // IPC deployment - null
    EXPECT_CALL(testRuntime.explicitIpcClient_, findService).Times(0);
    EXPECT_TRUE(testRuntime.findService(requiredIpcNullInstance).CheckError(ComErrc::kNetworkBindingFailure));

    // No deployment
    config::RequiredInstance instance;
    EXPECT_TRUE(testRuntime.findService(instance).CheckError(ComErrc::kNetworkBindingFailure));
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check findService with an InstanceSpecifier**
///
/// **Test Steps**
///  1. Call findService.
///
/// **Expected Result**
///  1. findService of the corresponding client is called if instance is valid.
///  2. Error is returned if InstanceSpecifier has no configuration.
///  3. In case of SOME/IP the ServiceHandleFilter is used to filter the result.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00622_1]}
TEST_F(SD_Runtime_UT, findService_InstanceSpecifier)
{
    // No resolved instance ids
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromError(ComErrc::kInstanceIDCouldNotBeResolved)));
    EXPECT_TRUE(testRuntime.findService(InstanceSpecifierAbc, "abc").CheckError(ComErrc::kInstanceIDCouldNotBeResolved));

    // Some resolved instance ids but none configured
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue({someipId, ipcId})));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getSomeipRequiredInstance).WillOnce(Return(nullptr));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getIpcRequiredInstance).WillOnce(Return(nullptr));
    EXPECT_TRUE(testRuntime.findService(InstanceSpecifierAbc, "abc").CheckError(ComErrc::kInstanceIDCouldNotBeResolved));

    // Some resolved instance ids, error returned from someip client
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue({someipId, ipcId})));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getSomeipRequiredInstance)
        .WillOnce(Return(&requiredSomeipServiceInstance));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getIpcRequiredInstance)
        .WillOnce(Return(&requiredIpcServiceInstance));
    EXPECT_CALL(testRuntime.someIpClient_, findService)
        .WillOnce(Return(Result<ServiceHandleContainer>::FromError(ComErrc::kNetworkBindingFailure)));
    EXPECT_TRUE(testRuntime.findService(InstanceSpecifierAbc, "abc").CheckError(ComErrc::kNetworkBindingFailure));

    // Some resolved instance ids, error returned from ipc client
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue({someipId, ipcId})));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getSomeipRequiredInstance)
        .WillOnce(Return(&requiredSomeipServiceInstance));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getIpcRequiredInstance)
        .WillOnce(Return(&requiredIpcServiceInstance));
    EXPECT_CALL(testRuntime.someIpClient_, findService).WillOnce(Return(Result<ServiceHandleContainer>::FromValue()));
    EXPECT_CALL(testRuntime.explicitIpcClient_, findService)
        .WillOnce(Return(Result<ServiceHandleContainer>::FromError(ComErrc::kNetworkBindingFailure)));
    EXPECT_TRUE(testRuntime.findService(InstanceSpecifierAbc, "abc").CheckError(ComErrc::kNetworkBindingFailure));

    // Some resolved instance ids but neither someip nor ipc
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue({implicitId})));
    auto serviceHandleResult = testRuntime.findService(InstanceSpecifierAbc, "abc");
    ASSERT_TRUE(serviceHandleResult.HasValue());
    auto handleContainer = serviceHandleResult.Value();
    EXPECT_TRUE(handleContainer.empty());

    // Some resolved instance ids
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue({someipId, ipcId})));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getSomeipRequiredInstance)
        .WillOnce(Return(&requiredSomeipServiceInstance));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getIpcRequiredInstance)
        .WillOnce(Return(&requiredIpcServiceInstance));
    EXPECT_CALL(testRuntime.someIpClient_, findService).WillOnce(Return(Result<ServiceHandleContainer>::FromValue()));
    EXPECT_CALL(testRuntime.explicitIpcClient_, findService)
        .WillOnce(Return(Result<ServiceHandleContainer>::FromValue(ServiceHandleContainer{ipcServiceHandle})));
    serviceHandleResult = testRuntime.findService(InstanceSpecifierAbc, "abc");
    ASSERT_TRUE(serviceHandleResult.HasValue());
    handleContainer = serviceHandleResult.Value();
    ASSERT_EQ(handleContainer.size(), 2);
    EXPECT_EQ(handleContainer[0], someipServiceHandle);
    EXPECT_EQ(handleContainer[1], ipcServiceHandle);

    // Some resolved instance ids but someip got filtered
    ServiceHandleFilter::FoundServiceHandles = {};
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue({someipId, ipcId})));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getSomeipRequiredInstance)
        .WillOnce(Return(&requiredSomeipServiceInstance));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getIpcRequiredInstance)
        .WillOnce(Return(&requiredIpcServiceInstance));
    EXPECT_CALL(testRuntime.someIpClient_, findService).WillOnce(Return(Result<ServiceHandleContainer>::FromValue()));
    EXPECT_CALL(testRuntime.explicitIpcClient_, findService)
        .WillOnce(Return(Result<ServiceHandleContainer>::FromValue(ServiceHandleContainer{ipcServiceHandle})));
    serviceHandleResult = testRuntime.findService(InstanceSpecifierAbc, "abc");
    ASSERT_TRUE(serviceHandleResult.HasValue());
    handleContainer = serviceHandleResult.Value();
    ASSERT_EQ(handleContainer.size(), 1);
    EXPECT_EQ(handleContainer[0], ipcServiceHandle);
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check startFindService with an InstanceIdentifier according to SWS_CM_EXT_00123**
///
/// **Test Steps**
///  1. Call startFindService.
///
/// **Expected Result**
///  1. startFindService of the corresponding client is called if instance is valid.
///  2. Error is returned if InstanceIdentifier has no configuration.
///  3. On case of SOME/IP the ServiceHandleFilter is used to filter the result.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00123]}
TEST_F(SD_Runtime_UT, startFindService_InstanceId)
{
    MockFunction<void(ServiceHandleContainer, FindServiceHandle)> findServiceHandler;
    auto mockFunctionCaller = [&findServiceHandler](auto... args) { findServiceHandler.Call(args...); };

    // IPC deployment
    {
        // Ok case
        EXPECT_CALL(testRuntime.explicitIpcClient_, startFindService)
            .WillOnce(Return(Result<FindServiceId>::FromValue()));
        EXPECT_TRUE(testRuntime.startFindService({}, requiredIpcInstance).HasValue());

        // Error from client
        EXPECT_CALL(testRuntime.explicitIpcClient_, startFindService)
            .WillOnce(Return(Result<FindServiceId>::FromError(ComErrc::kServiceNotAvailable)));
        EXPECT_TRUE(testRuntime.startFindService({}, requiredIpcInstance).CheckError(ComErrc::kServiceNotAvailable));
    }

    // Implicit deployment
    {
        // Ok case
        EXPECT_CALL(testRuntime.implicitIpcClient_, startFindService)
            .WillOnce(Return(Result<FindServiceId>::FromValue()));
        EXPECT_TRUE(testRuntime.startFindService({}, requiredImplicitInstance).HasValue());

        // Error from client
        EXPECT_CALL(testRuntime.implicitIpcClient_, startFindService)
            .WillOnce(Return(Result<FindServiceId>::FromError(ComErrc::kServiceNotAvailable)));
        EXPECT_TRUE(
            testRuntime.startFindService({}, requiredImplicitInstance).CheckError(ComErrc::kServiceNotAvailable));
    }

    // SOME/IP deployment
    {
        // Ok case
        EXPECT_CALL(testRuntime.someIpClient_, startFindService).WillOnce([](auto findServiceHandler, auto...) {
            findServiceHandler({}, findServiceHandleIpc);
            return Result<FindServiceId>::FromValue();
        });
        EXPECT_CALL(findServiceHandler, Call(ServiceHandleFilter::FoundServiceHandles, _));
        EXPECT_TRUE(testRuntime.startFindService(mockFunctionCaller, requiredSomeipInstance).HasValue());

        // Null instance
        EXPECT_CALL(testRuntime.someIpClient_, startFindService).Times(0);
        EXPECT_TRUE(
            testRuntime.startFindService({}, requiredSomeipNullInstance).CheckError(ComErrc::kNetworkBindingFailure));

        // Error from client
        EXPECT_CALL(testRuntime.someIpClient_, startFindService)
            .WillOnce(Return(Result<FindServiceId>::FromError(ComErrc::kServiceNotAvailable)));
        EXPECT_TRUE(testRuntime.startFindService({}, requiredSomeipInstance).CheckError(ComErrc::kServiceNotAvailable));
    }

    // No deployment
    config::RequiredInstance instance;
    EXPECT_TRUE(testRuntime.startFindService({}, instance).CheckError(ComErrc::kNetworkBindingFailure));
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check startFindService with an invalid InstanceIdentifier**
///
/// **Test Steps**
///  1. Call startFindService with a nullptr implicit InstanceIdentifier.
///  2. Call startFindService with a nullptr IPC InstanceIdentifier.
///  3. Call startFindService with a nullptr someip InstanceIdentifier.
///
/// **Expected Result**
///  1. startFindService returned in all three cases a kNetworkBindingFailure
///     error.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00622_1]}
TEST_F(SD_Runtime_UT, startFindService_InvalidInstanceId)
{
    for (auto& instanceId : std::initializer_list<RequiredInstance>{{ara::core::in_place_index_t<0>{}, nullptr},
                                                                    {ara::core::in_place_index_t<1>{}, nullptr},
                                                                    {ara::core::in_place_index_t<2>{}, nullptr}})
    {
        auto result = testRuntime.startFindService({}, instanceId);
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ComErrc::kNetworkBindingFailure);
    }
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check startFindService with an InstanceSpecifier**
///
/// **Test Steps**
///  1. Call startFindService.
///
/// **Expected Result**
///  1. startFindService of the corresponding client is called if instance is valid.
///  2. Error is returned if InstanceSpecifier has no configuration.
///  3. On case of SOME/IP the ServiceHandleFilter is used to filter the result.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00622_1]}
TEST_F(SD_Runtime_UT, startFindService_InstanceSpecifier)
{
    MockFunction<void(ServiceHandleContainer, FindServiceHandle)> findServiceHandler;
    auto mockFunctionCaller = [&findServiceHandler](auto... args) { findServiceHandler.Call(args...); };

    // No resolved instance ids
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromError(ComErrc::kInstanceIDCouldNotBeResolved)));
    EXPECT_TRUE(testRuntime.startFindService({}, InstanceSpecifierAbc, "hello")
                    .CheckError(ComErrc::kInstanceIDCouldNotBeResolved));

    // Some resolved instance ids but none configured
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue({someipId, ipcId})));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getSomeipRequiredInstance).WillOnce(Return(nullptr));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getIpcRequiredInstance).WillOnce(Return(nullptr));
    EXPECT_TRUE(testRuntime.startFindService({}, InstanceSpecifierAbc, "abc")
                    .CheckError(ComErrc::kInstanceIDCouldNotBeResolved));

    // Some resolved instance ids, error from someip client
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue({someipId, ipcId})));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getSomeipRequiredInstance)
        .WillOnce(Return(&requiredSomeipServiceInstance));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getIpcRequiredInstance)
        .WillOnce(Return(&requiredIpcServiceInstance));
    EXPECT_CALL(testRuntime.someIpClient_, startFindService).WillOnce([](auto...) {
        return Result<FindServiceId>::FromError(ComErrc::kNetworkBindingFailure);
    });
    EXPECT_TRUE(
        testRuntime.startFindService({}, InstanceSpecifierAbc, "abc").CheckError(ComErrc::kNetworkBindingFailure));

    // Some resolved instance ids, error from ipc client
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue({someipId, ipcId})));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getSomeipRequiredInstance)
        .WillOnce(Return(&requiredSomeipServiceInstance));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getIpcRequiredInstance)
        .WillOnce(Return(&requiredIpcServiceInstance));
    EXPECT_CALL(testRuntime.someIpClient_, startFindService).WillOnce(Return(Result<FindServiceId>::FromValue()));
    EXPECT_CALL(testRuntime.explicitIpcClient_, startFindService)
        .WillOnce(Return(Result<FindServiceId>::FromError(ComErrc::kNetworkBindingFailure)));
    EXPECT_TRUE(
        testRuntime.startFindService({}, InstanceSpecifierAbc, "abc").CheckError(ComErrc::kNetworkBindingFailure));

    // Some resolved instance ids but neither someip nor ipc
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue({implicitId})));
    auto findServiceHandleResult = testRuntime.startFindService(mockFunctionCaller, InstanceSpecifierAbc, "abc");
    ASSERT_TRUE(findServiceHandleResult.HasValue());
    auto findServiceHandle = findServiceHandleResult.Value();
    EXPECT_FALSE(findServiceHandle.hasSomeipBinding());
    EXPECT_FALSE(findServiceHandle.hasIpcBinding());

    // Some resolved instance ids
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue({someipId, ipcId})));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getSomeipRequiredInstance)
        .WillOnce(Return(&requiredSomeipServiceInstance));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getIpcRequiredInstance)
        .WillOnce(Return(&requiredIpcServiceInstance));
    EXPECT_CALL(testRuntime.someIpClient_, startFindService).WillOnce([](auto findServiceHandler, auto...) {
        findServiceHandler({}, findServiceHandleIpc);
        return Result<FindServiceId>::FromValue();
    });
    EXPECT_CALL(findServiceHandler, Call(ServiceHandleFilter::FoundServiceHandles, _));
    EXPECT_CALL(testRuntime.explicitIpcClient_, startFindService).WillOnce(Return(Result<FindServiceId>::FromValue()));
    findServiceHandleResult = testRuntime.startFindService(mockFunctionCaller, InstanceSpecifierAbc, "abc");
    ASSERT_TRUE(findServiceHandleResult.HasValue());
    findServiceHandle = findServiceHandleResult.Value();
    EXPECT_TRUE(findServiceHandle.hasSomeipBinding());
    EXPECT_TRUE(findServiceHandle.hasIpcBinding());
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check stopFindService according to SWS_CM_EXT_00125_1**
///
/// **Test Steps**
///  1. Call stopFindService.
///
/// **Expected Result**
///  Call to the proxys stopFindService function according to its deployment.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00125_1]}
TEST_F(SD_Runtime_UT, stopFindService)
{
    // IPC deployment
    EXPECT_CALL(testRuntime.explicitIpcClient_, stopFindService);
    testRuntime.stopFindService(findServiceHandleIpc);

    // Implicit deployment
    EXPECT_CALL(testRuntime.implicitIpcClient_, stopFindService);
    testRuntime.stopFindService(findServiceHandleImplicit);

    // SOME/IP deployment
    EXPECT_CALL(testRuntime.someIpClient_, stopFindService);
    testRuntime.stopFindService(findServiceHandleSomeIp);
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check GetSomeIpRequiredServiceInstances**
///
/// **Test Steps**
///  1. Call GetSomeIpRequiredServiceInstances with different arguments.
///
/// **Expected Result**
///  The results are as specified in the test code.
///
/// @endverbatim
TEST_F(SD_Runtime_UT, GetSomeIpRequiredServiceInstances)
{
    // Error returned by ResolveInstanceIDs
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromError(ComErrc::kInstanceIDCouldNotBeResolved)));
    ASSERT_FALSE(Runtime::GetAllInstanceIdentifiers(InstanceSpecifierAbc).HasValue());

    // No resolved instance ids
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs).WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue()));
    ASSERT_FALSE(Runtime::GetAllInstanceIdentifiers(InstanceSpecifierAbc).HasValue());

    // Instance id without config
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue({someipId})));
    auto instanceIdentifiers = Runtime::GetAllInstanceIdentifiers(InstanceSpecifierAbc);
    ASSERT_TRUE(instanceIdentifiers.HasValue());
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getSomeipRequiredInstance).WillOnce(Return(nullptr));
    ASSERT_FALSE(Runtime::GetSomeIpRequiredServiceInstances(instanceIdentifiers.Value(), "1337"));

    // Instance id with config
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue({someipId})));
    instanceIdentifiers = Runtime::GetAllInstanceIdentifiers(InstanceSpecifierAbc);
    ASSERT_TRUE(instanceIdentifiers.HasValue());
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getSomeipRequiredInstance)
        .WillOnce(Return(&requiredSomeipServiceInstance));
    ASSERT_TRUE(Runtime::GetSomeIpRequiredServiceInstances(instanceIdentifiers.Value(), "228").HasValue());

    // ANY instance
    EXPECT_CALL(araComRuntime, ResolveInstanceIDs)
        .WillOnce(Return(Result<InstanceIdentifierContainer>::FromValue({someipId})));
    instanceIdentifiers = Runtime::GetAllInstanceIdentifiers(InstanceSpecifierAbc);
    ASSERT_TRUE(instanceIdentifiers.HasValue());
    EXPECT_CALL(requiredSomeipServiceInstance, instanceId)
        .Times(AnyNumber())
        .WillRepeatedly(Return(::com::ALL_INSTANCE_IDS));
    EXPECT_CALL(config::ClientFlatConfig::GetInstance(), getSomeipRequiredInstance)
        .WillOnce(Return(&requiredSomeipServiceInstance));
    ASSERT_TRUE(Runtime::GetSomeIpRequiredServiceInstances(instanceIdentifiers.Value(), "404").HasValue());
}

/// @addtogroup SD_Runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call checkProxyGrant with an InstanceIdentifier**
///
/// **Test Steps**
///  1. Call checkProxyGrant.
///
/// **Expected Result**
///  1. checkProxyGrant of the corresponding client is called if instance is valid.
///  2. kGrantEnforcementError is returned if InstanceIdentifier has no IAM Grant Access.
///  3. kNetworkBindingFailure is returned in case of null instance or no deployment.
///
///
//@ID{[SWS_CM_90006, SWS_CM_EXT_00622_1]}
TEST_F(SD_Runtime_UT, CheckProxyGrant)
{
    // Valid deployment
    EXPECT_CALL(testRuntime.explicitIpcClient_, checkProxyGrant).WillOnce(Return(Result<void>::FromValue()));
    ASSERT_TRUE(testRuntime.checkProxyGrant(requiredIpcInstance).HasValue());

    // Implicit deployment
    EXPECT_CALL(testRuntime.implicitIpcClient_, checkProxyGrant).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_TRUE(testRuntime.checkProxyGrant(requiredImplicitInstance).HasValue());

    // Valid SOME/IP deployment
    EXPECT_CALL(testRuntime.someIpClient_, checkProxyGrant).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_TRUE(testRuntime.checkProxyGrant(requiredSomeipInstance).HasValue());

    // kGrantEnforcementError returned from different client types
    EXPECT_CALL(testRuntime.implicitIpcClient_, checkProxyGrant)
        .WillOnce(Return(Result<void>::FromError(ComErrc::kGrantEnforcementError)));
    EXPECT_TRUE(testRuntime.checkProxyGrant(requiredImplicitInstance).CheckError(ComErrc::kGrantEnforcementError));

    EXPECT_CALL(testRuntime.explicitIpcClient_, checkProxyGrant)
        .WillOnce(Return(Result<void>::FromError(ComErrc::kGrantEnforcementError)));
    EXPECT_TRUE(testRuntime.checkProxyGrant(requiredIpcInstance).CheckError(ComErrc::kGrantEnforcementError));

    EXPECT_CALL(testRuntime.someIpClient_, checkProxyGrant)
        .WillOnce(Return(Result<void>::FromError(ComErrc::kGrantEnforcementError)));
    EXPECT_TRUE(testRuntime.checkProxyGrant(requiredSomeipInstance).CheckError(ComErrc::kGrantEnforcementError));

    // IPC deployment - null
    EXPECT_CALL(testRuntime.someIpClient_, checkProxyGrant).Times(0);
    EXPECT_TRUE(testRuntime.checkProxyGrant(requiredIpcNullInstance).CheckError(ComErrc::kNetworkBindingFailure));

    // No deployment
    config::RequiredInstance instance;
    EXPECT_TRUE(testRuntime.checkProxyGrant(instance).CheckError(ComErrc::kNetworkBindingFailure));
}

} // namespace sd_ut
} // namespace test
