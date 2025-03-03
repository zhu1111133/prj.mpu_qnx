/// © 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#include "SomeipMockClient.hpp"
#include "ara/core/initialization.h"
#include "com/testing/bt/testproxyinterface_proxy.h"
#include "com/testing/bt/testskeletoninterface_skeleton.h"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <thread>

#define MQ_APP_NAME "/app1" // unique identifier

using namespace com::testing::bt::proxy;
using namespace com::testing::bt::skeleton;
using namespace someip_mock;

namespace tests
{
namespace binarytests
{
namespace bt_gw_someip_mock
{
/// @brief Binary tests for gateway.
/// @page BT_GW_someip_mock
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_GW_someip_mock
///     :id: TS_BT_GW_someip_mock
///     :status: accepted
///     :tests: SWS_CM_EXT_00101, SWS_CM_EXT_00103, SWS_CM_EXT_00105, SWS_CM_EXT_00107, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Scope**
///             Test that the gateway calls the SomeIP API correctly.
///
///         **Test Design**
///             The test cases are done with a mocked SomeIP lib in the Gateway, check that the
///             Gateway calls the correct APIs.
///
///         .. doxygenpage:: BT_GW_someip_mock_test_cases
///             :project: VRTE
/// @endverbatim
/// @}
namespace fixture
{
class BT_GW_someip_mock : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(MQ_APP_NAME);
    }

    /** @brief Someip mock client. */
    SomeipMockClient mockClient;
};
} // namespace fixture

using fixture::BT_GW_someip_mock;

/// @page BT_GW_someip_mock_test_cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test that subscribe/unsubscribe calls the someip API correctly.**
///
/// **Test Steps**
///     1. Create SomeipMockClient and setup triggers and expectations.
///     2. Call GetProxy.
///     3. Call proxy event subscribe().
///     4. Simulate that the skeleton event has gone away.
///     5. Call proxy event unsubscribe().
///
/// **Expected Result:**
///     1. All handlers are called with the correct information.
///     2. Proxies are valid.
///     3. Subscribe is performed ok.
///     4. proxy events enter kSubscriptionPending when skeleton event has gone away.
///     5. Unsubscribe is performed ok.
/// @endverbatim
/// @ID{[SWS_CM_EXT_00101]}
/// @}
TEST_F(BT_GW_someip_mock, TestSubscribeUnsubscribe)
{
    pipc::utils::Semaphore unsubscribeSem{0, false};
    uint16_t expectedEventId = 0x8000 + 101;

    // Setup triggers
    mockClient.triggerServiceAvailabilityChange(10, 11, 1, 0, true);
    mockClient.triggerSubscriptionStateChange(10, 11, 1, expectedEventId, true);

    // Setup expectations
    EXPECT_CALL(mockClient.subscribe, Call(10, 11, 1, expectedEventId)).Times(1);
    EXPECT_CALL(mockClient.unsubscribe, Call(10, 11, 1, expectedEventId)).WillOnce([&]() { unsubscribeSem.post(); });

    // Get proxies.
    auto proxy1 = GetProxy<TestProxyInterfaceProxy>(ara::com::InstanceIdentifier("SOMEIP:11"), 10s);
    ASSERT_TRUE(proxy1);
    auto proxy2 = GetProxy<TestProxyInterfaceProxy>(ara::com::InstanceIdentifier("SOMEIP:11"), 10s);
    ASSERT_TRUE(proxy2);

    // subscribe and wait for subscription ok.
    proxy1->testEvent.Subscribe(10);
    ASSERT_TRUE(WaitForEventSubscription(proxy1->testEvent, 10s));
    proxy2->testEvent.Subscribe(10);
    ASSERT_TRUE(WaitForEventSubscription(proxy2->testEvent, 10s));

    // skeleton event has gone away.
    mockClient.triggerSubscriptionStateChange(10, 11, 1, expectedEventId, false);
    ASSERT_TRUE(WaitForEventSubscriptionPending(proxy1->testEvent, 10s));
    ASSERT_TRUE(WaitForEventSubscriptionPending(proxy2->testEvent, 10s));

    // unsubscribe and wait for someip call to be done in gateway.
    proxy1->testEvent.Unsubscribe();
    proxy2->testEvent.Unsubscribe();
    ASSERT_TRUE(unsubscribeSem.waitFor(10s));
    ASSERT_EQ(proxy1->testEvent.GetSubscriptionState(), ara::com::SubscriptionState::kNotSubscribed);
    ASSERT_EQ(proxy2->testEvent.GetSubscriptionState(), ara::com::SubscriptionState::kNotSubscribed);
}

/// @page BT_GW_someip_mock_test_cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test that Update/SetHandler's future calls the someip API correctly.**
///
/// **Test Steps**
///     1. Create a skeleton which has a field (set notify).
///     2. Offer skeleton.
///     3. Update the value of the field.
///     4. Simulate that the field's set is called.
///
/// **Expected Result:**
///     1. Offer service is called in someip mock with the correct information.
///     2. Send message is called in someip mock with the correct someip header and update value.
///     3. Send message is called in someip mock with the correct someip header and set value.
///     4. Stop offer service is called in someip mock with the correct information on skeleton destruction.
/// @endverbatim
/// @ID{[SWS_CM_EXT_00105]}
/// @}
TEST_F(BT_GW_someip_mock, TestFieldUpdateSetHandler)
{
    service_id_t serviceId     = 11;
    instance_id_t instanceId   = 12;
    method_id_t notifyEventId  = 102;
    uint16_t sipNotifyEventId  = static_cast<uint16_t>(0x8000 + notifyEventId);
    method_id_t setMethodId    = 232;
    SomeipHeader notifyHeader  = {serviceId,
                                 instanceId,
                                 sipNotifyEventId,
                                 8 + 1,
                                 0,
                                 0,
                                 1,
                                 1,
                                 ara::com::someip::e_message_type::NOTIFICATION,
                                 ara::com::someip::e_return_code::E_OK};
    SomeipHeader setHeader     = {serviceId,
                              instanceId,
                              setMethodId,
                              8 + 1,
                              0,
                              0,
                              1,
                              1,
                              ara::com::someip::e_message_type::RESPONSE,
                              ara::com::someip::e_return_code::E_OK};
    uint8_t updatePayloadValue = 228U;
    uint8_t fieldInitialValue  = 12U;
    uint8_t setPayloadValue    = 24U;

    pipc::utils::Semaphore isStopOffered{0, false};
    EXPECT_CALL(mockClient.stop_offer_service, Call(serviceId, instanceId, 1, 0)).WillOnce([&]() {
        isStopOffered.post();
    });
    // Create skeleton
    {
        TestSkeletonInterfaceSkeleton skeleton(ara::com::InstanceIdentifier("SOMEIP:12"));
        skeleton.testField.RegisterSetHandler([&](uint8_t x) {
            ara::core::Promise<uint8_t> promise;
            promise.set_value(x);
            return promise.get_future();
        });
        skeleton.testField.Update(fieldInitialValue);

        // Offer skeleton
        {
            pipc::utils::Semaphore isOffered{0, false};
            EXPECT_CALL(mockClient.offer_service, Call(serviceId, instanceId, 1, 0)).WillOnce([&]() {
                isOffered.post();
            });

            // Catch initial notification
            pipc::utils::Semaphore isUpdated{0, false};
            EXPECT_CALL(mockClient.send_message, Call(notifyHeader, _)).WillOnce([&](auto, auto payload) {
                EXPECT_EQ(payload[0], fieldInitialValue);
                isUpdated.post();
            });

            skeleton.OfferService();
            ASSERT_TRUE(isOffered.waitFor(10s));
            EXPECT_TRUE(isUpdated.waitFor(10s));
        }

        // Update field
        {
            pipc::utils::Semaphore isUpdated{0, false};
            EXPECT_CALL(mockClient.send_message, Call(notifyHeader, _)).WillOnce([&](auto, auto payload) {
                EXPECT_EQ(payload[0], updatePayloadValue);
                isUpdated.post();
            });

            // PWI 45001
            std::this_thread::sleep_for(100ms);

            skeleton.testField.Update(updatePayloadValue);
            EXPECT_TRUE(isUpdated.waitFor(10s));

            Mock::VerifyAndClearExpectations(&mockClient.send_message);
        }

        // Simulate message receive for Set
        {
            SomeipHeader setMessageHeader{serviceId,
                                          instanceId,
                                          setMethodId,
                                          1,
                                          0,
                                          0,
                                          1,
                                          1,
                                          ara::com::someip::e_message_type::REQUEST,
                                          ara::com::someip::e_return_code::E_OK};
            std::array<uint8_t, 128> setMessagePayload;
            setMessagePayload[0] = setPayloadValue;

            EXPECT_CALL(mockClient.send_message, Call(notifyHeader, _)).WillOnce([&](auto, auto payload) {
                EXPECT_EQ(payload[0], setPayloadValue);
            });

            pipc::utils::Semaphore isSet{0, false};
            EXPECT_CALL(mockClient.send_message, Call(setHeader, _)).WillOnce([&](auto, auto payload) {
                EXPECT_EQ(payload[0], setPayloadValue);
                isSet.post();
            });

            mockClient.triggerMessageReceive(setMessageHeader, setMessagePayload);
            EXPECT_TRUE(isSet.waitFor(10s));
        }
    }

    EXPECT_TRUE(isStopOffered.waitFor(10s));
}

/// @page embed:rst:leading-slashes
/// @{
/// @addtogroup BT_GW_someip_mock_test_cases
/// **Test Case: Test that Send calls the someip send_message API correctly.**
///
/// **Test Steps**
///     1. Create a skeleton which has an event.
///     2. Offer skeleton.
///     3. Send the event.
///
/// **Expected Result:**
///     1. Offer service is called in someip mock with the correct information.
///     2. Send message is called in someip mock with the correct someip header and value.
///     3. Stop offer service is called in someip mock with the correct information on skeleton destruction.
/// @endverbatim
/// @ID{[SWS_CM_EXT_00103]}
/// @}
TEST_F(BT_GW_someip_mock, TestSend)
{
    service_id_t serviceId      = 11;
    instance_id_t instanceId    = 12;
    method_id_t eventId         = 103;
    SomeipHeader expectedHeader = {serviceId,
                                   instanceId,
                                   static_cast<uint16_t>(0x8000 + eventId),
                                   8 + 1,
                                   0,
                                   0,
                                   1,
                                   1,
                                   ara::com::someip::e_message_type::NOTIFICATION,
                                   ara::com::someip::e_return_code::E_OK};
    uint8_t data                = 42u;

    pipc::utils::Semaphore isStopOffered{0, false};
    EXPECT_CALL(mockClient.stop_offer_service, Call(serviceId, instanceId, 1, 0)).WillOnce([&]() {
        isStopOffered.post();
    });

    // Create skeleton and make field valid
    {
        TestSkeletonInterfaceSkeleton skeleton(ara::com::InstanceIdentifier("SOMEIP:12"));
        EXPECT_TRUE(skeleton.testField
                        .RegisterSetHandler([](const uint8_t& value) -> ara::core::Future<uint8_t> {
                            ara::core::Promise<uint8_t> promise;
                            promise.set_value(value);
                            return promise.get_future();
                        })
                        .HasValue());
        skeleton.testField.Update(0U);

        // Offer skeleton
        {
            pipc::utils::Semaphore isOffered{0, false};
            EXPECT_CALL(mockClient.offer_service, Call(serviceId, instanceId, 1, 0)).WillOnce([&]() {
                isOffered.post();
            });

            skeleton.OfferService();
            ASSERT_TRUE(isOffered.waitFor(10s));
            // PWI 45001
            std::this_thread::sleep_for(100ms);
        }

        // Send event
        {
            pipc::utils::Semaphore isSent{0, false};
            EXPECT_CALL(mockClient.send_message, Call(expectedHeader, _)).WillOnce([&](auto, auto payload) {
                EXPECT_EQ(payload[0], data);
                isSent.post();
            });

            // PWI 45001
            std::this_thread::sleep_for(100ms);

            skeleton.testEvent.Send(data);
            ASSERT_TRUE(isSent.waitFor(10s));
        }
    }
    EXPECT_TRUE(isStopOffered.waitFor(10s));
}

/// @page embed:rst:leading-slashes
/// @{
/// @addtogroup BT_GW_someip_mock_test_cases
/// **Test Case: Test that sending SOME/IP Field requests (Get/Set) work properly .**
///
/// **Test Steps**
///     1. Create a proxy with a field configured (get and set).
///     2. Call StartFindService for the required proxy.
///     3. Trigger an availability update for the skeleton delegate.
///     4. Create the proxy.
///     5. Call set.
///     6. Call get
///
/// **Expected Result:**
///     1. StartFindService is called.
///     2. After triggering an availabily update for the skeleton delegate,
///        verify the service is found before creating the proxy.
///     3. Verify that send_message in SOME/IP lib has been called when calling set.
///     4. Verify that send_message in SOME/IP lib has been called when calling get.
/// @endverbatim
/// @ID{[SWS_CM_EXT_00107]}
/// @}
TEST_F(BT_GW_someip_mock, TestFieldGetSet)
{
    pipc::utils::Semaphore unsubscribeSem{0, false};

    service_id_t serviceId       = 10;
    instance_id_t instanceId     = 11;
    major_version_t majorVersion = 1;
    minor_version_t minorVersion = 0;
    uint16_t expectedEventId     = 0x8000 + 202;

    method_id_t getMethodId = 331;
    method_id_t setMethodId = 332;
    uint8_t setPayloadValue = 24;

    SomeipHeader setHeader = {serviceId,
                              instanceId,
                              setMethodId,
                              8 + 1,
                              0,
                              0,
                              1,
                              1,
                              ara::com::someip::e_message_type::REQUEST,
                              ara::com::someip::e_return_code::E_OK};

    SomeipHeader getHeader = {serviceId,
                              instanceId,
                              getMethodId,
                              8,
                              0,
                              0,
                              1,
                              1,
                              ara::com::someip::e_message_type::REQUEST,
                              ara::com::someip::e_return_code::E_OK};

    // Trigger an availability update for the skeleton delegate
    // Create skeleton and offer subscription
    mockClient.triggerServiceAvailabilityChange(serviceId, instanceId, majorVersion, minorVersion, true);
    mockClient.triggerSubscriptionStateChange(serviceId, instanceId, majorVersion, expectedEventId, true);

    // Subscribe/unsubscribe expectations
    EXPECT_CALL(mockClient.subscribe, Call(serviceId, instanceId, majorVersion, expectedEventId)).Times(1);
    EXPECT_CALL(mockClient.unsubscribe, Call(serviceId, instanceId, majorVersion, expectedEventId)).WillOnce([&]() {
        unsubscribeSem.post();
    });

    // StartFindService is called
    INFO_PRINTF("Send StartFindService");
    auto proxyField = GetProxy<TestProxyInterfaceProxy>(ara::com::InstanceIdentifier("SOMEIP:11"), 10s);
    ASSERT_TRUE(proxyField);

    // Subscribe and wait for Subscription Ok.
    proxyField->testField.Subscribe(10);
    ASSERT_TRUE(WaitForEventSubscription(proxyField->testField, 10s));

    // Verify that send_message in SOME/IP lib has been called when calling Set method
    pipc::utils::Semaphore isSet{0, false};
    EXPECT_CALL(mockClient.send_message, Call(setHeader, _)).WillOnce([&](auto, auto payload) {
        EXPECT_EQ(payload[0], setPayloadValue);
        isSet.post();
    });

    // PWI 45001
    std::this_thread::sleep_for(100ms);

    proxyField->testField.Set(setPayloadValue);
    EXPECT_TRUE(isSet.waitFor(10s));

    // Verify that send_message in SOME/IP lib has been called when calling Get method
    pipc::utils::Semaphore isGet{0, false};
    EXPECT_CALL(mockClient.send_message, Call(getHeader, _)).WillOnce([&](auto, auto) { isGet.post(); });

    // PWI 45001
    std::this_thread::sleep_for(100ms);

    auto future = proxyField->testField.Get();
    EXPECT_TRUE(isGet.waitFor(10s));

    // Unsubscribe
    proxyField->testField.Unsubscribe();
    ASSERT_TRUE(unsubscribeSem.waitFor(10s));
}

} // namespace bt_gw_someip_mock
} // namespace binarytests
} // namespace tests
