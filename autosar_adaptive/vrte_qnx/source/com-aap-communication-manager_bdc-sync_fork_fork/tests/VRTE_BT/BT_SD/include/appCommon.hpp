//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, Robert Bosch GmbH ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerImpl.hpp"
#include "ara/core/initialization.h"
#include "com/testing/bt/sd/testinterface_proxy.h"
#include "com/testing/bt/sd/testinterface_skeleton.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <string>

using namespace com::testing::proxy;
using namespace com::testing::bt::sd::proxy;
using namespace com::testing::bt::sd::skeleton;
using ServiceHandleContainer = ara::com::ServiceHandleContainer<TestInterfaceProxy::HandleType>;
namespace tests
{
namespace binarytests
{
namespace bt_sd
{
namespace
{
/*
 * The testController proxy instance to control the test.
 */
std::unique_ptr<TestControllerProxyImpl> testController;
} // namespace

/// @brief Binary tests for Service Discovery
/// @page BT_SD
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_SD
///     :id: TS_BT_SD
///     :status: accepted
///     :tests: SWS_CM_EXT_00124, SWS_CM_EXT_00125_1, SWS_CM_EXT_10382, SWS_CM_EXT_10410, SWS_CM_EXT_10600, SWS_CM_EXT_10458_1,
///             BP_DEP_ARA_SOMEIP, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC, SC_COM_SD
///     :tags: test_req_based, test_interface
///
///         **Test Scope**
///             Testing that service discovery is working correctly.
///
///         **Test Design**
///             App1 and App2 - 2 client application located on different machines.
///             App3 - server application
///
///             FMEA_REF: 5_Failures_MitigationFunction 2:
///                   Function 2: Offering a service instance for Some/IP / S2S.
///                   Failure: Configuration Error
///                   Description: - user has provided identical instance identifier more than once.
///
///         .. doxygenpage:: BT_SD_Test_Cases
///             :project: VRTE
///
/// @endverbatim
/// @}

namespace fixture
{
class BT_SD : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(APP_NAME);

        testController = GetProxy<TestControllerProxyImpl>(testControllerInstance);
        if (testController == nullptr)
        {
            std::cerr << "Could not find test controller proxy" << std::endl;
            std::abort();
        }
    }

    static void TearDownTestSuite()
    {
        testController.reset();
    }

    void WaitForServiceAvailable(InstanceIdentifier instance)
    {
        auto testInstance = GetProxy<TestInterfaceProxy>(instance);
        ASSERT_TRUE(testInstance != nullptr) << "Couldn't start service id: " << instance.ToString();
    }

    void checkServiceHandleContainer(ServiceHandleContainer serviceHandles,
                                     std::vector<InstanceIdentifier> expectedIdentifiers)
    {
        ASSERT_EQ(serviceHandles.size(), expectedIdentifiers.size()) << "Wrong number of started services";

        for (auto& handle : serviceHandles)
            if (std::find(expectedIdentifiers.begin(), expectedIdentifiers.end(), handle.GetInstanceId())
                == expectedIdentifiers.end())
            {
                ASSERT_TRUE(false) << "Unexpected service id: " << handle.GetInstanceId().ToString();
            }
    }

    void checkFindService(InstanceIdentifier instance, std::vector<InstanceIdentifier> expectedIdentifiers)
    {
        auto serviceHandlesResult = TestInterfaceProxy::FindService(instance);
        ASSERT_TRUE(serviceHandlesResult.HasValue());

        checkServiceHandleContainer(serviceHandlesResult.Value(), expectedIdentifiers);
    }

    // The general timeout used throughout the whole test for sem_wait.
    const std::chrono::seconds timeout{2s};
};
} // namespace fixture

using fixture::BT_SD;

/// @page BT_SD_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: FindService call on any instance id**
///
/// **Test Steps**
///     1. App1 and App2 check the available services with anyInstance id
///     2. App3 calls offer service after both apps request this
///     3. App1 and App2 check the available services with anyInstance id
///     4. App3 calls stop offer service after both apps request this
///     5. App1 and App2 check the available services with anyInstance id
///
/// **Expected Result:**
///     1. No available services initially
///     2. appInstance is available after both App1 and App2 call offer service
///     3. No available services after both App1 and App2 call stop offer service
/// @endverbatim
/// @}
namespace findservice
{
TEST_F(BT_SD, FindServiceAnyInstance)
{
    // No service instances
    {
        checkFindService(anyInstance, {});
    }

    // Start offering the service instance
    {
        testController->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{kInstance1});
        WaitForServiceAvailable(appInstance);
        checkFindService(anyInstance, {appInstance});
    }

    // Stop offering the service instance
    {
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{kInstance1});
        ASSERT_TRUE(WaitForServiceUnavailable<TestInterfaceProxy>(appInstance)) << "Service didn't stop offer";
        checkFindService(anyInstance, {});
    }
}

/// @page BT_SD_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: FindService call on specific instance id**
///
/// **Test Steps**
///     1. App1 and App2 check the available services with appInstance id
///     2. App3 calls offer service after both apps request this
///     3. App1 and App2 check the available services with appInstance id
///     4. App3 calls stop offer service after both apps request this
///     5. App1 and App2 check the available services with appInstance id
///
/// **Expected Result:**
///     1. No available services initially
///     2. appInstance is available after both App1 and App2 call offer service
///     3. No available services after both App1 and App2 call stop offer service
/// @endverbatim
/// @}

TEST_F(BT_SD, FindServiceSpecificInstance)
{
    // No service instances
    {
        checkFindService(appInstance, {});
    }

    // Start offering the service instance
    {
        testController->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{kInstance1});
        WaitForServiceAvailable(appInstance);
        checkFindService(appInstance, {appInstance});
    }

    // Stop offering the service instance
    {
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{kInstance1});
        ASSERT_TRUE(WaitForServiceUnavailable<TestInterfaceProxy>(appInstance)) << "Service didn't stop offer";
        checkFindService(appInstance, {});
    }
}
} // namespace findservice

/// @page BT_SD_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: StartFindService call on any instance id**
///
/// **Test Steps**
///     1. App1 and App2 call start find service and register a service handler with anyInstance id
///     2. App3 calls offer service after both apps request this
///     3. App3 calls stop offer service after both apps request this
///     4. App1 and App2 call stop find service
///
/// **Expected Result:**
///     1. No available services initially
///     2. appInstance is available after both App1 and App2 call offer service
///     3. No available services after both App1 and App2 call stop offer service
/// @endverbatim
/// @ID{[SWS_CM_EXT_00125_1]}
/// @}
namespace startfindservice
{
TEST_F(BT_SD, StartFindServiceAnyInstance)
{
    pipc::utils::Semaphore sem{0, false};
    std::vector<InstanceIdentifier> expectedIdentifiers{};

    auto handle = TestInterfaceProxy::StartFindService(
        [&](ara::com::ServiceHandleContainer<TestInterfaceProxy::HandleType> handles, ara::com::FindServiceHandle) {
            checkServiceHandleContainer(handles, expectedIdentifiers);
            sem.post();
        },
        anyInstance);

    // No service instances
    {
        ASSERT_TRUE(sem.waitFor(timeout)) << "Handle couldn't register";
    }

    // Start offering the service instance
    {
        expectedIdentifiers = {appInstance};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{kInstance1});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't offer";
    }

    // Stop offering the service instance
    {
        expectedIdentifiers = {};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{kInstance1});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't stop offer";
    }

    TestInterfaceProxy::StopFindService(handle.Value());
}

/// @page BT_SD_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: FindService call on specific instance id**
///
/// **Test Steps**
///     1. App1 and App2 call start find service and register a service handler with appInstance id
///     2. App3 calls offer service after both apps request this
///     3. App3 calls stop offer service after both apps request this
///     4. App1 and App2 call stop find service
///     5. App1 and App2 call stop find service again
///
/// **Expected Result:**
///     1. No available services initially
///     2. appInstance is available after both App1 and App2 call offer service
///     3. No available services after both App1 and App2 call stop offer service
///     4. StopFindService for a Find that has already been stopped has no adverse effect
/// @endverbatim
/// @ID{[SWS_CM_EXT_00125_1, SWS_CM_EXT_10382]}
/// @}

TEST_F(BT_SD, StartFindServiceSpecificInstance)
{
    pipc::utils::Semaphore sem{0, false};
    std::vector<InstanceIdentifier> expectedIdentifiers{};

    auto handle = TestInterfaceProxy::StartFindService(
        [&](ara::com::ServiceHandleContainer<TestInterfaceProxy::HandleType> handles, ara::com::FindServiceHandle) {
            checkServiceHandleContainer(handles, expectedIdentifiers);
            sem.post();
        },
        appInstance);

    // No service instances
    {
        ASSERT_TRUE(sem.waitFor(timeout)) << "Handle couldn't register";
    }

    // Start offering the service instance
    {
        expectedIdentifiers = {appInstance};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{kInstance1});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't offer";
    }

    // Stop offering the service instance
    {
        expectedIdentifiers = {};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{kInstance1});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't stop offer";
    }
    // Call StopFindService twice because calling StopFindService for already stopped find
    TestInterfaceProxy::StopFindService(handle.Value());
    TestInterfaceProxy::StopFindService(handle.Value());
}
} // namespace startfindservice

/// @page BT_SD_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct a proxy with valid and invalid service handles**
///
/// **Test Steps**
///     1. Try to construct the proxy with SOMEIP deployment with a service handle with IPC deployment type
///     2. Try to construct the proxy with SOMEIP deployment with a service handle with IMPLICIT deployment type
///     3. Try to construct the proxy with SOMEIP deployment with a service handle with SOMEIP deployment type and wrong
///        ID configuration
///     4. Try to construct the proxy with SOMEIP deployment with a service handle with SOMEIP deployment type
///
/// **Expected Result:**
///     1. Point 1 - 3 shall throw an exception
///     2. Point 4 shall not throw
/// @endverbatim
/// @}
namespace proxyConstruction
{
TEST_F(BT_SD, proxyConstructionInvalidHandle)
{
    {
        TestInterfaceProxy::HandleType handleIpc{ara::com::DeploymentType::IPC, 1, 1, 1};
        try
        {
            TestInterfaceProxy proxy{handleIpc};
            FAIL() << "Proxy construction with invalid handle should throw";
        }
        catch (ara::com::ComException& e)
        {
            ASSERT_EQ(e.Error(), ara::com::ComErrc::kErroneousFileHandle);
        }
        catch (...)
        {
            FAIL();
        };
    }
    {
        // Implicit is always generated and therewith it is always possible to construct a proxy with it.
        TestInterfaceProxy::HandleType handleImplicit{ara::com::DeploymentType::IMPLICIT, 0, 0, 0};
        EXPECT_NO_THROW(TestInterfaceProxy proxy{handleImplicit});
    }
    {
        TestInterfaceProxy::HandleType handleSomeIp{ara::com::DeploymentType::SOME_IP, 0, 1, 0};
        try
        {
            TestInterfaceProxy proxy{handleSomeIp};
            FAIL() << "Proxy construction with invalid handle should throw";
        }
        catch (ara::com::ComException& e)
        {
            ASSERT_EQ(e.Error(), ara::com::ComErrc::kErroneousFileHandle);
        }
        catch (...)
        {
            FAIL();
        };
    }
    {
        TestInterfaceProxy::HandleType handleSomeIp{ara::com::DeploymentType::SOME_IP, 4919, 3, 0};
        EXPECT_NO_THROW(TestInterfaceProxy proxy{handleSomeIp});
    }
}
} // namespace proxyConstruction

/// @page BT_SD_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct 2 skeletons with same instance ID**
///
/// **Test Steps**
///     1. Try to construct a skeleton with SOMEIP deployment with a configured instance ID.
///     2. Try to construct another skeleton with SOMEIP deployment with the same instance ID.
///
/// **Expected Result:**
///     1. First Skeleton construction passes.
///     2. Second Skeleton construction failed.
///
///     Note: The configuration is not complete, but it fulfills the test purpose.
///           App1 and App2 have provided interface which is used to provide the skeleton but it
///           is configure in a way to just handle the construction of the skeleton, which is
///           the scope of this test, any other used of these skeletons might not work properly.
///
///     Note: It relates to the FMEA Function 2: Offering a service instance for Some/IP / S2S.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10410]}
/// @}
namespace skeletonConstruction
{
TEST_F(BT_SD, DuplicatedSkeletonConstructionWithSameID)
{
    TestInterfaceSkeleton skeleton(appInstance3);
    try
    {
        TestInterfaceSkeleton skeleton3(appInstance3);
        FAIL() << "Constructing the same skeleton twice must throw";
    }
    catch (ara::com::ComException& e)
    {
        ASSERT_EQ(e.Error(), ara::com::ComErrc::kNetworkBindingFailure);
    }
    catch (...)
    {
        FAIL() << "Some unexpected exception was caught";
    }
}
} // namespace skeletonConstruction

/// @page BT_SD_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invoke StartFindService handler when calling StartFindService before receiving OfferService**
///
/// **Test Steps**
///     1. App1 and App2 call start find service and register a service handler with anyInstance id
///     2. App3 calls offer service for two instances after both apps request
///     3. App3 calls stop offer service for two instances after both apps request
///     4. App1 and App2 call stop find service
///
/// **Expected Result:**
///     1. No available services initially
///     2. appInstance and appInstance2 are available after App3 call offer service
///     3. No available services after App3 call stop offer service
/// @endverbatim
/// @ID{[SWS_CM_EXT_00124]}
/// @}
namespace findServiceHandler
{
TEST_F(BT_SD, InvokeStartFindServiceHandlerWhenFindBeforeOffer)
{
    pipc::utils::Semaphore sem{0, false};
    std::vector<InstanceIdentifier> expectedIdentifiers{};

    auto handle = TestInterfaceProxy::StartFindService(
        [&](ara::com::ServiceHandleContainer<TestInterfaceProxy::HandleType> handles, ara::com::FindServiceHandle) {
            checkServiceHandleContainer(handles, expectedIdentifiers);
            sem.post();
        },
        anyInstance);

    // No service instances
    {
        ASSERT_TRUE(sem.waitFor(timeout)) << "Handle couldn't register";
    }

    // Start offering the service instance
    {
        expectedIdentifiers = {appInstance};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{kInstance1});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't offer";
    }

    // Start offering the service instance2
    {
        expectedIdentifiers = {appInstance, appInstance2};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{kInstance2});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't offer";
    }

    // Stop offering the service instance
    {
        expectedIdentifiers = {appInstance2};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{kInstance1});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't stop offer";
    }

    // Stop offering the service instance2
    {
        expectedIdentifiers = {};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{kInstance2});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't stop offer";
    }

    TestInterfaceProxy::StopFindService(handle.Value());
}

/// @page BT_SD_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invoke StartFindService handler when calling StartFindService after receiving OfferService**
///
/// **Test Steps**
///     1. App3 calls offer service for two instances after both apps request
///     2. App1 and App2 call start find service and register a service handler with anyInstance id
///     3. App3 calls stop offer service for appInstance after both apps request
///     4. App3 calls stop offer service for appInstance2 after both apps request
///     5. App3 calls offer service for appInstance after both apps request
///     6. App3 calls offer service for appInstance2 after both apps request
///     7. App1 and App2 call stop find service
///     8. App3 calls stop offer service for two instances after both apps request
///
/// **Expected Result:**
///     1. appInstance and appInstance2 are available after App3 call offer service
///     2. appInstance2 is available for appInstance after App3 call stop offer service
///     3. No available services for appInstance2 after App3 call stop offer service
///     4. appInstance is available for appInstance after App3 call offer service
///     5. appInstance and appInstance2 are available for appInstance2 after App3
///        call offer service
///     6. No available services after App3 call stop offer service
/// @endverbatim
/// @ID{[SWS_CM_EXT_00124]}
/// @}
TEST_F(BT_SD, InvokeStartFindServiceHandlerWhenFindAfterOffer)
{
    pipc::utils::Semaphore sem{0, false};
    std::vector<InstanceIdentifier> expectedIdentifiers{};

    // Start offering the service instance
    {
        testController->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{kInstance1});
        WaitForServiceAvailable(appInstance);
    }

    // Start offering the service instance2
    {
        testController->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{kInstance2});
        WaitForServiceAvailable(appInstance2);
    }

    expectedIdentifiers = {appInstance, appInstance2};
    auto handle         = TestInterfaceProxy::StartFindService(
        [&](ara::com::ServiceHandleContainer<TestInterfaceProxy::HandleType> handles, ara::com::FindServiceHandle) {
            checkServiceHandleContainer(handles, expectedIdentifiers);
            sem.post();
        },
        anyInstance);
    // No service instances
    {
        ASSERT_TRUE(sem.waitFor(timeout)) << "Handle couldn't register";
    }

    // Stop offering the service instance
    {
        expectedIdentifiers = {appInstance2};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{kInstance1});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't stop offer";
    }

    // Stop offering the service instance2
    {
        expectedIdentifiers = {};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{kInstance2});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't stop offer";
    }

    // Start offering the service instance
    {
        expectedIdentifiers = {appInstance};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{kInstance1});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't offer";
    }

    // Start offering the service instance2
    {
        expectedIdentifiers = {appInstance, appInstance2};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{kInstance2});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't offer";
    }

    // Stop offering the service instance
    {
        expectedIdentifiers = {appInstance2};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{kInstance1});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't stop offer";
    }

    // Stop offering the service instance2
    {
        expectedIdentifiers = {};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{kInstance2});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't stop offer";
    }

    TestInterfaceProxy::StopFindService(handle.Value());
}
} // namespace findServiceHandler
} // namespace bt_sd
} // namespace binarytests
} // namespace tests
