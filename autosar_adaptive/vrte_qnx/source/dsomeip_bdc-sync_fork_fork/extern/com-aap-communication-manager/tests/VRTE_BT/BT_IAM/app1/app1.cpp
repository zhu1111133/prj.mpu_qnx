//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024 ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Definitions.hpp"
#include "RootlessExecution.hpp"
#include "ara/com/com_error_domain.h"
#include "ara/runtime.h"
#include "com/testing/bt/iam/testdummyinterface_proxy.h"
#include "com/testing/bt/iam/testevent_proxy.h"
#include "com/testing/bt/iam/testevent_skeleton.h"
#include "com/testing/bt/iam/testeventmixed_proxy.h"
#include "com/testing/bt/iam/testfieldsmixed_proxy.h"
#include "com/testing/bt/iam/testmethodsmixed_proxy.h"
#include "utils_new.h"

#include "gtest/gtest.h"

#define APP_NAME "/app1" /* unique identifier */
using namespace com::testing::bt::iam::skeleton;
using namespace com::testing::bt::iam::proxy;
using namespace com::testing::bt::iam;
using namespace ara::com;

namespace tests
{
namespace binarytests
{
namespace bt_iam
{
/// @brief Binary tests for IAM functionalities
/// @page BT_IAM
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_IAM
///     :id: TS_BT_IAM
///     :status: accepted
///     :tests: SWS_CM_EXT_10601, SWS_CM_EXT_10604, SWS_CM_EXT_90001, SWS_CM_EXT_90003, SWS_CM_EXT_90005_1,
///             SWS_CM_EXT_90006_1, SB_LIB_COM_MNGR, SB_EXE_ARAPIPCD, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Scope**
///             Testing Local IAM functionalities.
///             Specifically the possibility to define grants for certain communication elements.
///
///         **Test Design**
///             Local IAM is enabled via configuration in two ways:
///                - There is a IamModuleInstantiation and LocalComAccessControlEnabled is set to 'true'
///                - There is a IamModuleInstantiation and LocalComAccessControlEnabled is not defined
///
///             The UID of app1 is changed according to the configuration, also for which grants exist.
///             Check that instances with grants offer full functionality whereas instances without
///             the necessary grants are prohibited.
///
///
///         .. doxygenpage:: BT_IAM_Test_Cases
///             :project:  VRTE
/// @endverbatim
/// @}
class BT_IAM : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        // Change UID according to the process configuration
        SwitchToNonRoot(101);
        ara::Runtime::GetInstance(APP_NAME);

        // Wait for initialising the last skeleton instance from app2
        StartFindServiceCheck(testEventFindGrantedInstance_03, 1);
    }

    static void TearDownTestSuite()
    {
        // Root privileges still needed to write test result file
        SwitchToRootUser();
    }

    template<typename TInstance>
    static void StartFindServiceCheck(TInstance instance,
                                      size_t expectedInstanceCount,
                                      ara::com::ComErrc expectedError = ara::com::ComErrc::kOk)
    {
        std::chrono::seconds timeout = 100s;
        size_t foundHandleCount      = 0;
        pipc::utils::Semaphore sem{0, false};

        auto handle = TestEventProxy::StartFindService(
            [&](ara::com::ServiceHandleContainer<typename TestEventProxy::HandleType> handles,
                ara::com::FindServiceHandle) {
                if (handles.size() > 0)
                {
                    foundHandleCount = handles.size();
                    sem.post();
                }
            },
            instance);

        if (expectedError != ara::com::ComErrc::kOk)
        {
            ASSERT_FALSE(handle.HasValue());
            ASSERT_TRUE(handle.CheckError(expectedError));
        }
        else
        {
            ASSERT_TRUE(handle.HasValue());
            sem.waitFor(timeout);
            TestEventProxy::StopFindService(handle.Value());
        }
        ASSERT_EQ(foundHandleCount, expectedInstanceCount);
    }
};

/// @page BT_IAM_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Skeleton Construction - OfferService grant check**
///
/// **Test Steps**
///     #. Construct a Skeleton for which an OfferService grant is configured
///     #. Construct a Skeleton without OfferService grant
///
/// **Expected Result:**
///     #. The Skeleton can be constructed and a subsequent OfferService() call is successful
///     #. The Skeleton construction for the instance without grant fails.
///        A ComException is thrown from a kGrantEnforcementError
/// @endverbatim
/// @ID{[SWS_CM_EXT_10604, SWS_CM_EXT_90005_1]}
/// @}
TEST_F(BT_IAM, OfferServiceGrant)
{
    // Construct Skeleton with OfferService grant configured
    {
        TestEventSkeleton skeleton(testEventOfferGrantedInstance);
        auto offerResult = skeleton.OfferService();
        EXPECT_TRUE(offerResult.HasValue());
        skeleton.StopOfferService();
    }

    // Try constructing a Skeleton without OfferService grant
    {
        try
        {
            TestEventSkeleton skeleton(testEventNotOfferGrantedInstance);
            FAIL() << "Skeleton construction without OfferService must throw";
        }
        catch (ara::com::ComException& e)
        {
            ASSERT_EQ(e.Error(), ara::com::ComErrc::kGrantEnforcementError);
        }
        catch (...)
        {
            FAIL() << "Some unexpected exception was caught";
        }
    }
}

/// @page BT_IAM_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event Receiver - Subscribe grant check**
///
/// **Test Steps**
///     #. App2 offers TestEventMixed service.
///     #. App1 constructs an EventSubscriber with grants configured just for event1Granted.
///     #. EventSubscriber from app1 tries to subscribe to the service events.
///
/// **Expected Result:**
///     #. Subscription to the event with grant is working ok.
///     #. Subscription to the event without grant returns a kGrantEnforcementError.
/// @endverbatim
/// @ID{[SWS_CM_EXT_90003]}
/// @}
TEST_F(BT_IAM, EventReceiver)
{
    auto eventProxy = GetProxy<TestEventMixedProxy>(testEventMixedInstance);
    ASSERT_TRUE(eventProxy != nullptr);

    // Subscribe to the event with grant and verify if the operation was successful
    auto result1                = eventProxy->event1Granted.Subscribe(10U);
    bool subscriptionSuccessful = WaitForEventSubscription(eventProxy->event1Granted);

    ASSERT_TRUE(result1.HasValue());
    ASSERT_TRUE(subscriptionSuccessful);

    // Subscribe to the event without grant and verifiy if kGrantEnforcementError is returned
    auto result2 = eventProxy->event2NotGranted.Subscribe(10U);
    ASSERT_FALSE(result2.HasValue());
    ASSERT_TRUE(result2.CheckError(ComErrc::kGrantEnforcementError));
}

/// @page BT_IAM_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method Caller - operator() grant check**
///
/// **Test Steps**
///     #. App2 offers TestMethodsMixed service.
///     #. App1 constructs a MethodClient with grants configured just for inOutGranted method.
///     #. MethodClient from app1 tries to invoke the methods from the service.
///
/// **Expected Result:**
///     #. Calling the method with grant is working ok.
///     #. Calling the method without grant returns a kGrantEnforcementError.
/// @endverbatim
/// @ID{[SWS_CM_EXT_90001]}
/// @}
TEST_F(BT_IAM, MethodCaller)
{
    auto methodsProxy = GetProxy<TestMethodsMixedProxy>(testMethodsMixedInstance);
    ASSERT_TRUE(methodsProxy != nullptr);

    DataMessage inMsg;
    FillContainer(inMsg.data);

    // Call the method with grant and verify the return value
    auto methodGrantedFuture = methodsProxy->inOutGranted(inMsg);
    auto resultGranted       = methodGrantedFuture.GetResult();

    ASSERT_TRUE(resultGranted.HasValue());
    auto outMsg = resultGranted.Value();
    ASSERT_TRUE(CheckPayload(outMsg.outData.data, true));

    // Call the method without grant and verifiy if kGrantEnforcementError is returned
    auto methodNotGrantedFuture = methodsProxy->inOutNotGranted(inMsg);
    auto resultNotGranted       = methodNotGrantedFuture.GetResult();

    ASSERT_FALSE(resultNotGranted.HasValue());
    ASSERT_TRUE(resultNotGranted.CheckError(ComErrc::kGrantEnforcementError));
}

/// @page BT_IAM_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Field Subscriber - Subscribe, Get() and Set() grant check**
///
/// **Test Steps**
///     #. App2 offers TestFieldsMixed service.
///     #. App1 constructs a FieldSubscriber with grants configured just for fieldGranted element.
///     #. FieldSubscriber from app1 tries to subscribe to the service fields.
///     #. FieldSubscriber from app1 tries to invoke Get() and Set() of the service fields.
///
/// **Expected Result:**
///     #. Subscription to the field with grant is working ok.
///     #. Subscription to the field without grant returns a kGrantEnforcementError.
///     #. Calling Get() and Set() on the field with grant is working ok.
///     #. Calling Get() and Set() on the field without grant returns a kGrantEnforcementError.
/// @endverbatim
/// @ID{[SWS_CM_EXT_90001, SWS_CM_EXT_90003]}
/// @}
TEST_F(BT_IAM, FieldSubscriber)
{
    auto fieldsProxy = GetProxy<TestFieldsMixedProxy>(testFieldsMixedInstance);
    ASSERT_TRUE(fieldsProxy != nullptr);

    DataMessage fieldData;

    // Field with grant
    {
        // Subscribe to the field with grant and verify if the operation was successful
        auto subscribeResultGranted = fieldsProxy->fieldGranted.Subscribe(10U);
        bool subscriptionSuccessful = WaitForEventSubscription(fieldsProxy->fieldGranted);

        ASSERT_TRUE(subscribeResultGranted.HasValue());
        ASSERT_TRUE(subscriptionSuccessful);

        // Call Get() on the field with grant and verifiy if is working ok
        auto fieldGrantedFuture = fieldsProxy->fieldGranted.Get();

        // Wait for the future to have data and check is valid
        fieldGrantedFuture.wait();
        ASSERT_TRUE(fieldGrantedFuture.is_ready());

        // Get the data
        auto result = fieldGrantedFuture.GetResult();
        ASSERT_TRUE(result.HasValue());
        fieldData = result.Value();

        // Check if the received value equals the default data
        ASSERT_TRUE(CheckPayload(fieldData.data));

        // Call Set() on the field with grant and verifiy if is working ok
        FillContainer(fieldData.data, true);
        fieldGrantedFuture = fieldsProxy->fieldGranted.Set(fieldData);

        // Wait for the future to have data and check is valid
        fieldGrantedFuture.wait();
        ASSERT_TRUE(fieldGrantedFuture.is_ready());

        // Get the data
        result = fieldGrantedFuture.GetResult();
        ASSERT_TRUE(result.HasValue());
        fieldData = result.Value();

        // Check if the received value equals the set data
        ASSERT_TRUE(CheckPayload(fieldData.data, true));
    }

    // Field without grant
    {
        // Subscribe to the field without grant and verifiy if kGrantEnforcementError is returned
        auto subscribeResultNotGranted = fieldsProxy->fieldNotGranted.Subscribe(10U);
        ASSERT_FALSE(subscribeResultNotGranted.HasValue());
        ASSERT_TRUE(subscribeResultNotGranted.CheckError(ComErrc::kGrantEnforcementError));

        // Call Get() on the field without grant and verifiy if kGrantEnforcementError is returned
        auto fieldNotGrantedFuture = fieldsProxy->fieldNotGranted.Get();
        auto result                = fieldNotGrantedFuture.GetResult();
        ASSERT_FALSE(result.HasValue());
        ASSERT_TRUE(result.CheckError(ComErrc::kGrantEnforcementError));

        // Call Set() on the field without grant and verifiy if kGrantEnforcementError is returned
        fieldNotGrantedFuture = fieldsProxy->fieldNotGranted.Set(fieldData);
        result                = fieldNotGrantedFuture.GetResult();
        ASSERT_FALSE(result.HasValue());
        ASSERT_TRUE(result.CheckError(ComErrc::kGrantEnforcementError));
    }
}

/// @page BT_IAM_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: FindService grant check**
///
/// **Test Steps**
///     #. Call the FindService function for a granted service instance.
///     #. Call the FindService function for a not granted service instance.
///
/// **Expected Result:**
///     #. The result of the FindService function has a value.
///     #. The result of the FindService function has no value and the Error-value is set to kGrantEnforcementError.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10601]}
/// @}
TEST_F(BT_IAM, FindServiceGrantOneInstance)
{
    // Try to find a single service instance with grant
    {
        auto findServiceResult = TestEventProxy::FindService(testEventFindGrantedInstance_01);
        EXPECT_TRUE(findServiceResult.HasValue());
    }

    // Try to find a single service instance without grant
    {
        auto findServiceResult = TestEventProxy::FindService(testEventNotFindGrantedInstance);
        EXPECT_FALSE(findServiceResult.HasValue());
        ASSERT_TRUE(findServiceResult.CheckError(ara::com::ComErrc::kGrantEnforcementError));
    }
}

/// @page BT_IAM_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: FindService grant check**
///
/// **Test Steps**
///     #. Call the FindService function with an InstanceSpecifier for multiple granted service instances. (3 instances
///     with grants mapped to port prototype).
///     #. Call the FindService function with an InstanceSpecifier for multiple service instances where one instance
///     does not have the necessary grant. (3 instances with grants, 1 instance without grant mapped to port prototype).
///
/// **Expected Result:**
///     #. The result of the FindService function has a value and the size of the value is 3.
///     #. The result of the FindService function has no value and the Error-value is set to kGrantEnforcementError.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10601]}
/// @}
TEST_F(BT_IAM, FindServiceGrantMultipleInstances)
{
    // Try to find several service instances with grant
    {
        ara::core::InstanceSpecifier specifier("app1/app1RootSwComp/rp_app1_TestEvent_Granted");
        auto findServiceResult = TestEventProxy::FindService(specifier);
        ASSERT_TRUE(findServiceResult.HasValue());
        ASSERT_EQ(findServiceResult.Value().size(), 3);
    }

    // Try to find several service instances where one instance is not granted
    {
        ara::core::InstanceSpecifier specifier("app1/app1RootSwComp/rp_app1_TestEvent_NotGranted");
        auto findServiceResult = TestEventProxy::FindService(specifier);
        ASSERT_TRUE(findServiceResult.CheckError(ara::com::ComErrc::kGrantEnforcementError));
    }
}

/// @page BT_IAM_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: StartFindService grant check**
///
/// **Test Steps**
///     #. Call the StartFindService function for a granted service instance.
///     #. Call the StartFindService function for a not granted service instance.
///
/// **Expected Result:**
///     #. The result of the StartFindService function has a value.
///     #. The result of the StartFindService function has no value and the Error-value is set to kGrantEnforcementError.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10601]}
/// @}
TEST_F(BT_IAM, StartFindServiceGrantOneInstance)
{
    // Try to find a single service instance with grant
    {
        StartFindServiceCheck(testEventFindGrantedInstance_01, 1);
    }

    // Try to find a single service instance without grant
    {
        StartFindServiceCheck(testEventNotFindGrantedInstance, 0, ara::com::ComErrc::kGrantEnforcementError);
    }
}

/// @page BT_IAM_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: StartFindService grant check**
///
/// **Test Steps**
///     #. Call the StartFindService function with an InstanceSpecifier for multiple granted service instances. (3
///     instances with grants mapped to port prototype).
///     #. Call the StartFindService function with an InstanceSpecifier for multiple service instances where one
///     instance does not have the necessary grant. (3 instances with grants, 1 instance without grant mapped to port
///     prototype).
///
/// **Expected Result:**
///     #. The result of the StartFindService function has a value and the size of the value is 3.
///     #. The result of the StartFindService function has no value and the Error-value is set to
///     kGrantEnforcementError.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10601]}
/// @}
TEST_F(BT_IAM, StartFindServiceGrantMultipleInstances)
{
    // Try to find several service instances with grant
    {
        ara::core::InstanceSpecifier specifier("app1/app1RootSwComp/rp_app1_TestEvent_Granted");
        StartFindServiceCheck(specifier, 3);
    }

    // Try to find several service instances where one instance is not granted
    {
        ara::core::InstanceSpecifier specifier("app1/app1RootSwComp/rp_app1_TestEvent_NotGranted");
        StartFindServiceCheck(specifier, 0, ara::com::ComErrc::kGrantEnforcementError);
    }
}

/// @page BT_IAM_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Proxy Construction - FindService grant check**
///
/// **Test Steps**
///     #. Construct a proxy for which a proxy creation grant is configured.
///     #. Construct a proxy without proxy creation grant.
///
/// **Expected Result:**
///     #. The proxy can be constructed.
///     #. The proxy construction for the instance without FindService grant fails.
///        A ComException is thrown from a kGrantEnforcementError
/// @endverbatim
/// @ID{[SWS_CM_EXT_10604, SWS_CM_EXT_90006_1]}
/// @}
TEST_F(BT_IAM, ProxyConstructionGrant)
{
    // Construct Proxy with FindService grant configured
    {
        std::unique_ptr<TestEventProxy> proxy;
        com::ServiceHandle handle{ara::com::DeploymentType::IPC, 807, 10, 0};
        proxy.reset(new TestEventProxy(handle));
        ASSERT_TRUE(proxy != nullptr);
    }
    // Try constructing a Proxy without FindService grant
    {
        try
        {
            std::unique_ptr<TestEventProxy> proxy;
            com::ServiceHandle handle{ara::com::DeploymentType::IPC, 810, 10, 0};
            proxy.reset(new TestEventProxy(handle));
            FAIL() << "Proxy construction without FindService grant must throw";
        }
        catch (ara::com::ComException& e)
        {
            ASSERT_EQ(e.Error(), ara::com::ComErrc::kGrantEnforcementError);
        }
        catch (...)
        {
            FAIL() << "Some unexpected exception was caught";
        }
    }
}

/// @page BT_IAM_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Arapipcd register provider with no IAM**
///
/// **Test Steps**
///     #. app2 offers a skeleton only if a fake IApp was successfully registered, passing the IAM check
///     #. app1 finds the offered service
///     #. app1 creates another fake IApp which has the same provider Id but there are no IAM grant configured for it
///     #. app1 registers the IApp to pipcd
///
/// **Expected Result:**
///     #. Dummy service is found
///     #. Registration failed with Iam grant deny
///     #. Provider has grant denied flag set
/// @endverbatim
/// @}
TEST_F(BT_IAM, RegisterProviderComponentIAMGrantFail)
{
    auto dummyProxy = GetProxy<TestDummyInterfaceProxy>(testDummyInterfaceInstance);
    EXPECT_TRUE(dummyProxy != nullptr) << "Register provider failed on the other app!";

    FakeProvider provider{fakeProviderId};
    auto retCode = ::pipc::sd::Runtime::GetInstance().registerProvider(provider);

    EXPECT_EQ(retCode, pipc::ReturnCode::kSdIamGrantDenied);
    EXPECT_TRUE(provider.isGrantDenied());
}

} // namespace bt_iam
} // namespace binarytests
} // namespace tests
