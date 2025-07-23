//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/core/initialization.h"
#include "com/testing/bt/service_versioning/blacklistng_proxy.h"
#include "com/testing/bt/service_versioning/emptyfindserviceconfig_proxy.h"
#include "com/testing/bt/service_versioning/findbehaviorexactng_proxy.h"
#include "com/testing/bt/service_versioning/findbehaviorexactok_proxy.h"
#include "com/testing/bt/service_versioning/findbehaviorminng_proxy.h"
#include "com/testing/bt/service_versioning/findbehaviorminok_proxy.h"
#include "com/testing/bt/service_versioning/findbehaviorotherminok_proxy.h"
#include "com/testing/bt/service_versioning/instanceallok_proxy.h"
#include "com/testing/bt/service_versioning/minorallok_proxy.h"
#include "com/testing/bt/service_versioning/othermajordiffng_proxy.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include "gtest/gtest.h"

using namespace com::testing::bt::service_versioning::proxy;
using namespace com::testing::bt::service_versioning;
using namespace TestControllerMsgs;
template<typename SampleType>
using SampleContainer = std::vector<ara::com::SamplePtr<SampleType>>;

namespace tests
{
namespace binarytests
{
namespace bt_serviceversioning
{
namespace
{
/*
 * The testController proxy instance to control the tests.
 */
std::unique_ptr<TestControllerProxyImpl> testControllerProxy;
} // namespace
/// @brief Binary tests for Service Versioning
/// @page BT_ServiceVersioning
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_ServiceVersioning
///     :id: TS_ServiceVersioning
///     :status: accepted
///     :tests: SWS_CM_EXT_99003_1, SWS_CM_EXT_10202_1,
///             SC_COM_BINDING, SC_COM_SERVICE_DEPLOYMENT, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that the communication using major version, minor version, find behavior and blacklist are
///             working correctly.
///             App1 is a server application.
///             App2 is a client application on the same machine as App1.
///             App3 is a client application on a different machine from App1 .
///
///         .. doxygenpage:: BT_ServiceVersioning_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}

namespace fixture
{
class BT_ServiceVersioning : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(APP_NAME);

        testControllerProxy = GetProxy<TestControllerProxyImpl>(testControllerInstance);
        if (testControllerProxy == nullptr)
        {
            ERR_PRINTF("Could not find test controller proxy!");
            std::abort();
        }
    }

    static void TearDownTestSuite()
    {
        testControllerProxy.reset();
        ara::core::Deinitialize();
    }

protected:
    template<typename Field, typename S2SEvent>
    void getAndVerifyData(Field& field, S2SEvent& s2sEvent, uint8_t serviceType)
    {
        const size_t nrOfExpectedEvents = 2;
        pipc::utils::Semaphore semField{0, false};
        SampleContainer<typename Field::FieldType> samplesField;
        pipc::utils::Semaphore semEvent{0, false};
        SampleContainer<typename S2SEvent::SampleType> samplesEvent;

        // Setup event handlers and subscribe
        SetEventHandlerToStoreReceivedData(field,
                                           samplesField,
                                           semField,
                                           (nrOfExpectedEvents + fieldSubscriptionNotification));
        SetEventHandlerToStoreReceivedData(s2sEvent, samplesEvent, semEvent, nrOfExpectedEvents);

        ASSERT_TRUE(SubscribeEvents(field, s2sEvent)) << "Subscriptions did not complete";

        // Notify the other app to send data.
        ASSERT_NO_FATAL_FAILURE(
            testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kSendData, serviceType}, timeout));

        // Check that we didn't timeout and we got the correct values.
        EXPECT_NO_FATAL_FAILURE(
            verifyFieldSamples(semField, samplesField, (nrOfExpectedEvents + fieldSubscriptionNotification)));
        EXPECT_NO_FATAL_FAILURE(verifyEventSamples(semEvent, samplesEvent, nrOfExpectedEvents));

        auto future = field.Get();
        EXPECT_NO_FATAL_FAILURE(verifyGetterData(future));
    }

    template<typename Field, typename S2SEvent, typename Field2, typename S2SEvent2>
    void getAndVerifyData(Field& field, S2SEvent& s2sEvent, Field2& field2, S2SEvent2& s2sEvent2, uint8_t serviceType)
    {
        const size_t nrOfExpectedEvents = 2;
        pipc::utils::Semaphore semField{0, false};
        SampleContainer<typename Field::FieldType> samplesField;
        pipc::utils::Semaphore semField2{0, false};
        SampleContainer<typename Field2::FieldType> samplesField2;
        pipc::utils::Semaphore semEvent{0, false};
        SampleContainer<typename S2SEvent::SampleType> samplesEvent;
        pipc::utils::Semaphore semEvent2{0, false};
        SampleContainer<typename S2SEvent2::SampleType> samplesEvent2;

        // Setup event handlers and subscribe
        SetEventHandlerToStoreReceivedData(field,
                                           samplesField,
                                           semField,
                                           (nrOfExpectedEvents + fieldSubscriptionNotification));
        SetEventHandlerToStoreReceivedData(field2,
                                           samplesField2,
                                           semField2,
                                           (nrOfExpectedEvents + fieldSubscriptionNotification));
        SetEventHandlerToStoreReceivedData(s2sEvent, samplesEvent, semEvent, nrOfExpectedEvents);
        SetEventHandlerToStoreReceivedData(s2sEvent2, samplesEvent2, semEvent2, nrOfExpectedEvents);

        ASSERT_TRUE(SubscribeEvents(field, s2sEvent, field2, s2sEvent2)) << "Subscriptions did not complete";

        // Notify the other app to send data.
        ASSERT_NO_FATAL_FAILURE(
            testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kSendData, serviceType}, timeout));

        // Check that we didn't timeout and we got the correct values.
        EXPECT_NO_FATAL_FAILURE(
            verifyFieldSamples(semField, samplesField, (nrOfExpectedEvents + fieldSubscriptionNotification)));
        EXPECT_NO_FATAL_FAILURE(
            verifyFieldSamples(semField2, samplesField2, (nrOfExpectedEvents + fieldSubscriptionNotification)));
        EXPECT_NO_FATAL_FAILURE(verifyEventSamples(semEvent, samplesEvent, nrOfExpectedEvents));
        EXPECT_NO_FATAL_FAILURE(verifyEventSamples(semEvent2, samplesEvent2, nrOfExpectedEvents));

        auto future  = field.Get();
        auto future2 = field2.Get();
        EXPECT_NO_FATAL_FAILURE(verifyGetterData(future));
        EXPECT_NO_FATAL_FAILURE(verifyGetterData(future2));
    }

    template<typename SampleType>
    void verifyEventSamples(pipc::utils::Semaphore& sem, SampleContainer<SampleType>& samples, size_t nrOfExpectedEvents)
    {
        sem.waitFor(timeout);
        ASSERT_EQ(samples.size(), nrOfExpectedEvents);
        for (auto& sample : samples)
        {
            ASSERT_EQ(*sample, 12345678);
        }
    }

    template<typename SampleType>
    void verifyFieldSamples(pipc::utils::Semaphore& sem, SampleContainer<SampleType>& samples, size_t nrOfExpectedEvents)
    {
        sem.waitFor(timeout);
        ASSERT_EQ(samples.size(), nrOfExpectedEvents);
        for (auto& sample : samples)
        {
            ASSERT_NO_FATAL_FAILURE(verifyFieldData(*sample));
        }
    }

    template<typename SampleType>
    void verifyGetterData(ara::core::Future<SampleType>& future)
    {
        ASSERT_EQ(future.wait_for(timeout), ara::core::future_status::kReady) << "Future wait timed out";
        auto result = future.GetResult();
        ASSERT_TRUE(result.HasValue()) << "Future result has an error:" << result.Error();
        ASSERT_NO_FATAL_FAILURE(verifyFieldData(result.Value()));
    }

    void verifyFieldData(const uint32_t& data)
    {
        ASSERT_EQ(data, 1111);
    }

    void verifyFieldData(const NestStructData& data)
    {
        ASSERT_EQ(data.Data1, 1111);
        ASSERT_EQ(data.Data2, 2222);
        ASSERT_EQ(data.Data3, 3333);
        ASSERT_EQ(data.Struct1.Data4, 4444);
        ASSERT_EQ(data.Struct1.Data5, 5555);
    }

    void verifyFieldData(const OtherNestStructData& data)
    {
        ASSERT_EQ(data.Data1, 1111);
        ASSERT_EQ(data.Data2, 2222);
        ASSERT_EQ(data.Struct1.Data4, 4444);
    }

    // The general timeout used throughout the whole test for sem_wait or future_wait.
    const std::chrono::seconds timeout{30};
    const std::chrono::seconds expected_timeout{1};

    const size_t fieldSubscriptionNotification = 1;
};
} // namespace fixture

using fixture::BT_ServiceVersioning;

/// @page BT_ServiceVersioning_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The communication that versionDrivenFindBehavior is set to exactOrAnyMinorVersion (OK case)**
///
/// **Test Steps**
///     #. App1 calls OfferService for FindBehaviorExactOK service.
///     #. App2,3 call FindService for FindBehaviorExactOK service.
///     #. App2,3 send Subscribe.
///     #. App1 sends the field notification and the s2s event to App2,3.
///     #. App2,3 call the field getter.
///     #. App2,3 verify received data.
///
/// **Expected Result:**
///     #. App2,3 receive the field notification and the received data is correct.
///     #. App2,3 receive the field getter result and the received data is correct.
///     #. App2,3 receive the s2s event and the received data is correct.
/// @endverbatim
/// @}
namespace findbehavior
{
TEST_F(BT_ServiceVersioning, FindBehaviorExactOK)
{
    const uint8_t serviceType = kFindBehaviorExactOK;

    // Notify the other app to offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kOfferService, serviceType}, timeout));

    // Start finding service.
    std::unique_ptr<FindBehaviorExactOKProxy> serviceProxy
        = GetProxy<FindBehaviorExactOKProxy>(FindBehaviorExactOKInstance, timeout);
    ASSERT_NE(serviceProxy, nullptr);

    ASSERT_NO_FATAL_FAILURE(
        getAndVerifyData(serviceProxy->FindBehaviorExactOKField, serviceProxy->S2SEvent, serviceType));

    // Notify the other app to stop offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kStopOfferService, serviceType}, timeout));
    EXPECT_TRUE(WaitForServiceUnavailable<FindBehaviorExactOKProxy>(FindBehaviorExactOKInstance, timeout));
}

/// @page BT_ServiceVersioning_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The communication that versionDrivenFindBehavior is set to minimumMinorVersion (OK case)**
///
/// **Test Steps**
///     #. App1 calls OfferService for FindBehaviorMinOK service.
///     #. App2,3 call FindService for FindBehaviorOtherMinOK service (minorVersion=0).
///     #. App2,3 call FindService for FindBehaviorMinOK service (minorVersion=1).
///     #. App2,3 send Subscribe.
///     #. App1 sends the field notification and the s2s event to App2,3.
///     #. App2,3 call the field getter.
///     #. App2,3 verify received data.
///
/// **Expected Result:**
///     #. App2,3 receive the field notification and the received data is correct.
///     #. App2,3 receive the field getter result and the received data is correct.
///     #. App2,3 receive the s2s event and the received data is correct.
/// @endverbatim
/// @}
TEST_F(BT_ServiceVersioning, FindBehaviorMinOK)
{
    const uint8_t serviceType = kFindBehaviorMinOK;

    // Notify the other app to offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kOfferService, serviceType}, timeout));

    // Start finding service.
    std::unique_ptr<FindBehaviorMinOKProxy> serviceProxy = GetProxy<FindBehaviorMinOKProxy>(FindBehaviorMinOKInstance,
                                                                                            timeout);
    ASSERT_NE(serviceProxy, nullptr);

    std::unique_ptr<FindBehaviorOtherMinOKProxy> serviceProxy2
        = GetProxy<FindBehaviorOtherMinOKProxy>(FindBehaviorMinOKInstance, timeout);
    ASSERT_NE(serviceProxy2, nullptr);

    ASSERT_NO_FATAL_FAILURE(getAndVerifyData(serviceProxy->FindBehaviorMinOKField,
                                             serviceProxy->S2SEvent,
                                             serviceProxy2->FindBehaviorOtherMinOKField,
                                             serviceProxy2->S2SEvent,
                                             serviceType));

    // Notify the other app to stop offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kStopOfferService, serviceType}, timeout));
    EXPECT_TRUE(WaitForServiceUnavailable<FindBehaviorMinOKProxy>(FindBehaviorMinOKInstance, timeout));
}

/// @page BT_ServiceVersioning_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The communication that versionDrivenFindBehavior is set to exactOrAnyMinorVersion (NG case)**
///
/// **Test Steps**
///     #. App1 calls OfferService for FindBehaviorExactNG service.
///     #. App2,3 call FindService for FindBehaviorExactNG service.
///
/// **Expected Result:**
///     #. App2,3 do not find a available service.
/// @endverbatim
/// @}
TEST_F(BT_ServiceVersioning, FindBehaviorExactNG)
{
    const uint8_t serviceType = kFindBehaviorExactNG;
    // Notify the other app to offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kOfferService, serviceType}, timeout));

    // Start finding service.
    std::unique_ptr<FindBehaviorExactNGProxy> serviceProxy
        = GetProxy<FindBehaviorExactNGProxy>(FindBehaviorExactNGInstance, expected_timeout);
    EXPECT_EQ(serviceProxy, nullptr);

    // Notify the other app to stop offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kStopOfferService, serviceType}, timeout));
}

/// @page BT_ServiceVersioning_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The communication that versionDrivenFindBehavior is set to minimumMinorVersion (NG case)**
///
/// **Test Steps**
///     #. App1 calls OfferService for FindBehaviorMinNG service.
///     #. App2,3 call FindService for FindBehaviorMinNG service.
///     #. App2,3 send the test result as event to App1.
///
/// **Expected Result:**
///     #. App2,3 do not find a available service.
/// @endverbatim
/// @}
TEST_F(BT_ServiceVersioning, FindBehaviorMinNG)
{
    const uint8_t serviceType = kFindBehaviorMinNG;
    // Notify the other app to offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kOfferService, serviceType}, timeout));

    // Start finding service.
    std::unique_ptr<FindBehaviorMinNGProxy> serviceProxy = GetProxy<FindBehaviorMinNGProxy>(FindBehaviorMinNGInstance,
                                                                                            expected_timeout);
    EXPECT_EQ(serviceProxy, nullptr);

    // Notify the other app to stop offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kStopOfferService, serviceType}, timeout));
}
} // namespace findbehavior

/// @page BT_ServiceVersioning_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The communication that requiredMinorVersion is set to ANY (OK case)**
///
/// **Test Steps**
///     #. App1 calls OfferService for MinorAllOK service.
///     #. App2,3 call FindService for MinorAllOK service.
///     #. App2,3 send Subscribe.
///     #. App1 sends the field notification and the s2s event to App2,3.
///     #. App2,3 call the field getter.
///     #. App2,3 verify received data.
///
/// **Expected Result:**
///     #. App2,3 receive the field notification and the received data is correct.
///     #. App2,3 receive the field getter result and the received data is correct.
///     #. App2,3 receive the s2s event and the received data is correct.
/// @endverbatim
/// @}
TEST_F(BT_ServiceVersioning, MinorAllOK)
{
    const uint8_t serviceType = kMinorAllOK;

    // Notify the other app to offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kOfferService, serviceType}, timeout));

    // Start finding service.
    std::unique_ptr<MinorAllOKProxy> serviceProxy = GetProxy<MinorAllOKProxy>(MinorAllOKInstance, timeout);
    ASSERT_NE(serviceProxy, nullptr);

    ASSERT_NO_FATAL_FAILURE(getAndVerifyData(serviceProxy->MinorAllOKField, serviceProxy->S2SEvent, serviceType));

    // Notify the other app to stop offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kStopOfferService, serviceType}, timeout));
    EXPECT_TRUE(WaitForServiceUnavailable<MinorAllOKProxy>(MinorAllOKInstance, timeout));
}

/// @page BT_ServiceVersioning_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The communication that requiredServiceInstanceId is set to ANY (OK case)**
///
/// **Test Steps**
///     #. App1 calls OfferService for InstanceAllOK service.
///     #. App2,3 call FindService for InstanceAllOK service with InstanceId=ANY.
///     #. App2,3 send Subscribe.
///     #. App1 sends the field notification and the s2s event to App2,3.
///     #. App2,3 call the field getter.
///     #. App2,3 verify received data.
///
/// **Expected Result:**
///     #. App2,3 receive the field notification and the received data is correct.
///     #. App2,3 receive the field getter result and the received data is correct.
///     #. App2,3 receive the s2s event and the received data is correct.
/// @endverbatim
/// @}
TEST_F(BT_ServiceVersioning, InstanceAllOK)
{
    const uint8_t serviceType = kInstanceAllOK;

    // Notify the other app to offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kOfferService, serviceType}, timeout));

    // Start finding service.
    std::unique_ptr<InstanceAllOKProxy> serviceProxy = GetProxy<InstanceAllOKProxy>(InstanceAllOKInstanceAll, timeout);
    ASSERT_NE(serviceProxy, nullptr);

    ASSERT_NO_FATAL_FAILURE(getAndVerifyData(serviceProxy->InstanceAllOKField, serviceProxy->S2SEvent, serviceType));

    // Notify the other app to stop offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kStopOfferService, serviceType}, timeout));
    EXPECT_TRUE(WaitForServiceUnavailable<InstanceAllOKProxy>(InstanceAllOKInstanceAll, timeout));
}

/// @page BT_ServiceVersioning_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The communication that majorVersion of server and client are different (NG case)**
///
/// **Test Steps**
///     #. App1 calls OfferService for MajorDiffNG service (majorVersion=2).
///     #. App2,3 call FindService for OtherMajorDiffNG service (majorVersion=1).
///
/// **Expected Result:**
///     #. App2,3 do not find a available service.
/// @endverbatim
/// @}
TEST_F(BT_ServiceVersioning, MajorDiffNG)
{
    const uint8_t serviceType = kMajorDiffNG;
    // Notify the other app to offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kOfferService, serviceType}, timeout));

    // Start finding service.
    std::unique_ptr<OtherMajorDiffNGProxy> serviceProxy = GetProxy<OtherMajorDiffNGProxy>(MajorDiffNGInstance,
                                                                                          expected_timeout);
    EXPECT_EQ(serviceProxy, nullptr);

    // Notify the other app to stop offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kStopOfferService, serviceType}, timeout));
}

/// @page BT_ServiceVersioning_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The communication that blacklistedVersion is configured (NG case)**
///
/// **Test Steps**
///     #. App1 calls OfferService for BlacklistNG service.
///     #. App2,3 call FindService for BlacklistNG service.
///
/// **Expected Result:**
///     #. App2,3 do not find an available service.
/// @endverbatim
/// @}
TEST_F(BT_ServiceVersioning, BlacklistNG)
{
    const uint8_t serviceType = kBlacklistNG;
    // Notify the other app to offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kOfferService, serviceType}, timeout));

    // Start finding service.
    std::unique_ptr<BlacklistNGProxy> serviceProxy = GetProxy<BlacklistNGProxy>(BlacklistNGInstance, expected_timeout);
    EXPECT_EQ(serviceProxy, nullptr);

    // Notify the other app to stop offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kStopOfferService, serviceType}, timeout));
}

/// @page BT_ServiceVersioning_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Find Service with an empty find service behavior configuration**
///
/// **Test Steps**
///     #. App1 calls OfferService for EmptyFindServiceConfig service.
///     #. App2,3 call FindService for EmptyFindServiceConfig service.
///
/// **Expected Result:**
///     #. App2,3 find an available service.
/// @endverbatim
/// @}
TEST_F(BT_ServiceVersioning, EmptyFindServiceBehaviorConfig)
{
    const uint8_t serviceType = kEmptyFindServiceBehaviorConfig;
    // Notify the other app to offer service.
    ASSERT_NO_FATAL_FAILURE(
        testControllerProxy->callAction<TestControllerMsg>(MsgRequest{kOfferService, serviceType}, timeout));

    // Start finding service.
    std::unique_ptr<EmptyFindServiceConfigProxy> serviceProxy = GetProxy<EmptyFindServiceConfigProxy>(
        EmptyFindServiceConfigInstance);
    EXPECT_NE(serviceProxy, nullptr);
}

} // namespace bt_serviceversioning
} // namespace binarytests
} // namespace tests
