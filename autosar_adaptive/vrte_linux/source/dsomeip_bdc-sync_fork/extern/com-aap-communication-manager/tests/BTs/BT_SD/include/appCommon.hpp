/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerImpl.hpp"
#include "ara/core/initialization.h"
#include "com/testing/bt/sd/testinterface_proxy.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <string>

using namespace com::testing::proxy;
using namespace com::testing::bt::sd::proxy;
using ServiceHandleContainer = ara::com::ServiceHandleContainer<TestInterfaceProxy::HandleType>;

/*
 * The testController proxy instance to control the test.
 */
std::unique_ptr<TestControllerProxyImpl> testController;

///
/// @defgroup BT_SD_tests BT SD tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_SD
///     :id: TS_BT_SD
///     :status: accepted
///     :tests: SWS_CM_00125, SC_COM_BINDING, BP_DEP_ARA_SOMEIP, 
///             PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR
///
///         **Test Design**
///             Testing that service discovery is working correctly.
///             App1 and App2 - 2 client application located on different machines.
///             App3 - server application
///
///         .. doxygengroup:: BT_SD_Test_Cases
///             :project: VRTE
///
/// @endverbatim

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
        ASSERT_TRUE(testInstance != nullptr) << "Couldn't start service id: " << instance;
    }

    void checkServiceHandleContainer(ServiceHandleContainer serviceHandles, std::vector<InstanceIdentifier> expectedIdentifiers)
    {
        ASSERT_EQ(serviceHandles.size(), expectedIdentifiers.size()) << "Wrong number of started services";

        for(auto &handle: serviceHandles)
            if(std::find(expectedIdentifiers.begin(), expectedIdentifiers.end(), handle.GetInstanceId()) 
                == expectedIdentifiers.end())
            {
                ASSERT_TRUE(false) << "Unexpected service id: " << handle.GetInstanceId();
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

/// @addtogroup BT_SD_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: FindService call on any instance id**
///
/// **Test Steps**
///     1. App1 and App2 check the avaiable services with anyInstance id
///     2. App3 calls offer service after both apps request this
///     3. App1 and App2 check the avaiable services with anyInstance id
///     4. App3 calls stop offer service after both apps request this
///     5. App1 and App2 check the avaiable services with anyInstance id
///
/// **Expected Result:**
///     1. No available services initially
///     2. appInstance is available after both App1 and App2 call offer service
///     3. No available services after both App1 and App2 call stop offer service
/// @endverbatim
TEST_F(BT_SD, FindServiceAnyInstance)
{   
    // No service instances
    {
        checkFindService(anyInstance, {});
    }

    // Start offering the service instance
    {
        testController->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{});
        WaitForServiceAvailable(appInstance);
        checkFindService(anyInstance, {appInstance});
    }

    // Stop offering the service instance
    {
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{});
        ASSERT_TRUE(WaitForServiceUnavailable<TestInterfaceProxy>(appInstance)) << "Service didn't stop offer";
        checkFindService(anyInstance, {});
    }
}

/// @addtogroup BT_SD_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: FindService call on specific instance id**
///
/// **Test Steps**
///     1. App1 and App2 check the avaiable services with appInstance id
///     2. App3 calls offer service after both apps request this
///     3. App1 and App2 check the avaiable services with appInstance id
///     4. App3 calls stop offer service after both apps request this
///     5. App1 and App2 check the avaiable services with appInstance id
///
/// **Expected Result:**
///     1. No available services initially
///     2. appInstance is available after both App1 and App2 call offer service
///     3. No available services after both App1 and App2 call stop offer service
/// @endverbatim
TEST_F(BT_SD, FindServiceSpecificInstance)
{
    // No service instances
    {
        checkFindService(appInstance, {});
    }

    // Start offering the service instance
    {
        testController->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{});
        WaitForServiceAvailable(appInstance);
        checkFindService(appInstance, {appInstance});
    }

    // Stop offering the service instance
    {
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{});
        ASSERT_TRUE(WaitForServiceUnavailable<TestInterfaceProxy>(appInstance)) << "Service didn't stop offer";
        checkFindService(appInstance, {});
    }
}

/// @addtogroup BT_SD_Test_Cases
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
//@ID{[SWS_CM_00125]}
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
        testController->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't offer";
    }

    // Stop offering the service instance
    {
        expectedIdentifiers = {};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't stop offer";
    }

    TestInterfaceProxy::StopFindService(handle.Value());
}

/// @addtogroup BT_SD_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: FindService call on specific instance id**
///
/// **Test Steps**
///     1. App1 and App2 call start find service and register a service handler with appInstance id
///     2. App3 calls offer service after both apps request this
///     3. App3 calls stop offer service after both apps request this
///     4. App1 and App2 call stop find service
///
/// **Expected Result:**
///     1. No available services initially
///     2. appInstance is available after both App1 and App2 call offer service
///     3. No available services after both App1 and App2 call stop offer service
/// @endverbatim
//@ID{[SWS_CM_00125]}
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
        testController->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't offer";
    }

    // Stop offering the service instance
    {
        expectedIdentifiers = {};
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{});
        ASSERT_TRUE(sem.waitFor(timeout)) << "Service didn't stop offer";
    }

    TestInterfaceProxy::StopFindService(handle.Value());
}