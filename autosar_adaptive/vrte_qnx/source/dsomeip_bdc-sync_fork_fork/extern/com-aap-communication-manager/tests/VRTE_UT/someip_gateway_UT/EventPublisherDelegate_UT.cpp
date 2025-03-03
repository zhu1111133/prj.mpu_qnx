//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//===============================================================================================

// PIPC mockins
#include "fakes/pipc/loan/SamplePtr.hpp"
//
#include "mockins/pipc/pub_sub/LoanPublisher.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// ara log mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "pipc/ReturnCode.hpp"
#include "stubs/ara/log/logger.h"

// COM mockins
#include "mockins/ara/com/secoc/impl_type_overridestatus.h"
#include "mockins/ara/com/secoc/impl_type_verificationstatuscontainer.h"
#include "mockins/ara/com/secoc/verificationstatus_skeleton.h"
#include "mockins/ara/com/secoc/verificationstatusconfigurationbydataid_skeleton.h"
#include "mockins/ara/com/secoc/verificationstatusconfigurationbyfreshnessid_skeleton.h"
#include "mockins/com/someip/Runtime.hpp"
#include "mockins/secoc/SecOCAuthenticate.hpp"
#include "mockins/secoc/SecOCVerify.hpp"

// COM stubs
#include "stubs/COMClientFlatBuffer/comclient_flatcfg_generated.h"
#include "stubs/COMFlatBuffer/com_flatcfg_generated.h"

// Unit Under Test
#define private public
#define protected public
#include "EventPublisherDelegate.hpp"
#undef private
#undef protected

// Other includes
#include "mocks/ara/com/someip/Mock_message.hpp"
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace someip
{
namespace testing
{
using namespace ara::com::someip;
using namespace ara::com::secoc;
using namespace com::someip;
using namespace ::testing;

/// @defgroup EventPublisherDelegate_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: EventPublisherDelegate_UT
///     :id: TS_UT_EventPublisherDelegate
///     :status: accepted
///     :tests: SC_COM_SIPGW_GATEWAY, SWS_CM_EXT_11285, SWS_CM_EXT_90408_1
///     :tags: test_req_based, test_interface
///
///     **Test Scope**
///
///         Testing of EventPublisherDelegate.
///
///     **Test Design**
///
///         Construct a new EventPublisherDelegate instance and call the various member functions.
///
///     .. doxygengroup:: EventPublisherDelegate_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class EventPublisherDelegate_UT : public ::testing::Test
{
public:
    using SecOCVerify     = bosch::vrte::sec::secoc::SecOCVerify;
    using SendMatcherType = decltype(EventPublisherDelegate::pipcPublisher_.allocate());

    EventPublisherDelegate_UT()
    {
        secOCVerify = std::make_unique<SecOCVerify>();
        EXPECT_CALL(someIpRuntime, registerEventSubscriber).WillOnce(Return(true));
        testDelegateOptional.emplace(baseProviderId, eventCfg, someIpRuntime, verificationStatusSkeleton);
    }

    ~EventPublisherDelegate_UT()
    {
        EXPECT_CALL(someIpRuntime, unregisterEventSubscriber);
        testDelegateOptional->deinit();
    }

    /** @brief Mocked(-in) some/ip runtime. */
    Mock_Runtime someIpRuntime;

    /** @brief Mocked subscription state handler. */
    MockFunction<void(bool)> subscriptionStateHandler;

    /** @brief Mocked message handler. */
    MockFunction<void(const std::shared_ptr<ara::com::someip::message>&)> messageHandler;

    /** @brief SecOC Verify. */
    std::unique_ptr<SecOCVerify> secOCVerify;

    /** @brief verificationStatusSkeleton. */
    VerificationStatus verificationStatusSkeleton;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<EventPublisherDelegate> testDelegateOptional;
    EventPublisherDelegate& testDelegate = *testDelegateOptional;

    /** @brief Some example configs. */
    ServiceId serviceId   = 1;
    InstanceId instanceId = 2;
    EventId eventId       = 3;
    PipcProviderId baseProviderId{serviceId, instanceId, eventId};
    const uint16_t secOcConfigDataID           = 4;
    const uint16_t secOcConfigFreshnessValueId = 5;
    ElementSecOcConfig secOcConfig{ara::core::InstanceSpecifier{ara::core::StringView{"unused"}},
                                   "unused",
                                   secOcConfigDataID,
                                   secOcConfigFreshnessValueId};
    EventDefinition eventCfg{"MyEvent",
                             eventId,
                             10240,
                             20,
                             20,
                             false,
                             COMFlatBuffer::TransportLayerProtocolEnum::Udp,
                             1392,
                             secOcConfig};
};

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct instances of EventPublisherDelegate with different constructors.**
///
/// **Test Steps**
///  1. Use constructor with EventDefinition (tested by Fixture setup).
///  2. Use constructor with EventDefinition which has SecOC set.
///  3. Use constructor with FieldDefinition
///  4. Deinit is called on constructed instance.
///
/// **Expected Result**
///  1. Constructor calls succeed (no crash nor exception)
///  2. Constructor expects registerEventSubscriber to be called
///  3. Deinit expects unregisterEventSubscriber to be called
///
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, Constructors)
{
    // EventDefinition constructor is tested by Fixture setup.

    // EventDefinition constructor with SecOC config.
    {
        Mock_Runtime runtime;
        EventDefinition eventCfgSecOC{"SecOCEvent",
                                      41,
                                      10240,
                                      20,
                                      10,
                                      false,
                                      COMFlatBuffer::TransportLayerProtocolEnum::Tcp,
                                      1404,
                                      {ara::core::InstanceSpecifier{ara::core::StringView{"my/crypto/specifier"}},
                                       "CMAC/AES-128",
                                       1,
                                       1,
                                       32,
                                       16,
                                       16,
                                       5,
                                       7,
                                       static_cast<uint8_t>(SecOCState::kSomeipOk)}};
        PipcProviderId baseId{serviceId, instanceId, static_cast<uint16_t>(0)};

        EXPECT_CALL(runtime, registerEventSubscriber).WillOnce(Return(true));
        EXPECT_CALL(runtime, unregisterEventSubscriber);

        EventPublisherDelegate(baseId, eventCfgSecOC, runtime, verificationStatusSkeleton).deinit();
    }

    // Test constructor with FieldDefinition.
    {
        Mock_Runtime runtime;
        FieldDefinition fieldCfg{"MyField", 9U, 0xFFFF, 0xFFFF, 1U, 10240U, 20U, 20U, 20U};
        PipcProviderId baseId{serviceId, instanceId, static_cast<uint16_t>(0)};

        EXPECT_CALL(runtime, registerEventSubscriber).WillOnce(Return(true));
        EXPECT_CALL(runtime, unregisterEventSubscriber);

        EventPublisherDelegate(baseId, fieldCfg, runtime, verificationStatusSkeleton).deinit();
    }
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to initialize, fail at registering a subscriber at the someip runtime.**
///
/// **Test Steps**
///  1. Mock someIpRuntime registerEventSubscriber to return false
///  2. Call init
///
/// **Expected Result**
///  1. An error is logged.
///
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, initialize_Err_registerEventSubscriber)
{
    EXPECT_CALL(someIpRuntime, registerEventSubscriber).WillOnce(Return(false));
    // TODO: EXPECT_CALL to Logger::LogError
    testDelegate.init();
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to initialize, fail at pipc publisher to start offering.**
///
/// **Test Steps**
///  1. Mock someIpRuntime registerEventSubscriber to return false
///  2. Mock ``pipcPublisher_`` startOffer to return a general error
///  3. Call init
///
/// **Expected Result**
///  1. An error is logged.
///
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, initialize_Err_startOffer)
{
    EXPECT_CALL(someIpRuntime, registerEventSubscriber).WillOnce(Return(true));
    EXPECT_CALL(testDelegate.pipcPublisher_, startOffer()).WillOnce(Return(pipc::ReturnCode::kGeneralError));
    // TODO: EXPECT_CALL to Logger::LogError
    testDelegate.init();
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to onPipcHasSubscribers.**
///
/// **Test Steps**
///  1. Call onPipcHasSubscribers with false
///  2. Call onPipcHasSubscribers with true
///
/// **Expected Result**
///  1. Expect someIpRuntime unsubscribe to be called
///  2. Expect someIpRuntime subscribe to be called
///
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, onPipcHasSubscribers)
{
    EXPECT_CALL(someIpRuntime, unsubscribe);
    testDelegate.onPipcHasSubscribers(false);

    EXPECT_CALL(someIpRuntime, subscribe);
    testDelegate.onPipcHasSubscribers(true);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to onSomeIpSubscriptionStateChange.**
///
/// **Test Steps**
///  1. Call from a different context
///
///     1. Call onSomeIpSubscriptionStateChange with false
///     2. Call onSomeIpSubscriptionStateChange with true
///     3. Call onSomeIpSubscriptionStateChange with false
///
///  2. Call from the same context
///
///     1. Set the Subscriber id to the current id
///     2. Call onSomeIpSubscriptionStateChange with false
///     3. Call onSomeIpSubscriptionStateChange with true
///     4. Call onSomeIpSubscriptionStateChange with false
///
/// **Expected Result**
///  1. startOfferSubscription is called when onSomeIpSubscriptionStateChange is called with true
///  2. stopOfferSubscription is called when onSomeIpSubscriptionStateChange is called with false
///
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, onSomeIpSubscriptionStateChange)
{
    // Call from a different context
    {
        EXPECT_CALL(testDelegate.pipcPublisher_, stopOfferSubscription());
        testDelegate.onSomeIpSubscriptionStateChange(false);

        EXPECT_CALL(testDelegate.pipcPublisher_, startOfferSubscription());
        testDelegate.onSomeIpSubscriptionStateChange(true);

        EXPECT_CALL(testDelegate.pipcPublisher_, stopOfferSubscription());
        testDelegate.onSomeIpSubscriptionStateChange(false);
    }

    // Call from the same context
    {
        testDelegate.onPipcHasSubscribersTid_ = gettid();

        EXPECT_CALL(testDelegate.pipcPublisher_, stopOfferSubscription(pipc::utils::NoLock{}));
        testDelegate.onSomeIpSubscriptionStateChange(false);

        EXPECT_CALL(testDelegate.pipcPublisher_, startOfferSubscription(pipc::utils::NoLock{}));
        testDelegate.onSomeIpSubscriptionStateChange(true);

        EXPECT_CALL(testDelegate.pipcPublisher_, stopOfferSubscription(pipc::utils::NoLock{}));
        testDelegate.onSomeIpSubscriptionStateChange(false);
    }
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpSubscriptionStateChange, cannot allocate pipc sample.**
///
/// **Test Steps**
///  1. Mock ``pipcPublisher_`` allocate to return a nullptr (meaning a pipc sample cannot be allocated)
///  2. Call onSomeIpEventReceive
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_Err_Allocate)
{
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(nullptr));
    testDelegate.onSomeIpEventReceive({});
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpSubscriptionStateChange, the message is too big.**
///
/// **Test Steps**
///  1. Mock ``pipcPublisher_`` allocate to return a sample
///  2. Mock a message to a payload with size 1
///  3. Set the maximum sample size of the testDelegate to the header size
///  4. Call onSomeIpEventReceive with the message
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_Err_MessageTooBig)
{
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 1)));
    testDelegate.maxSampleSize_ = binding::SerializedSample::GetHeaderSize();
    testDelegate.onSomeIpEventReceive(msg);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpSubscriptionStateChange, good case.**
///
/// **Test Steps**
///  1. Mock ``pipcPublisher_`` allocate to return a sample
///  2. Mock a message to a payload with size 1
///  3. Call onSomeIpEventReceive with the message
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_Ok)
{
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 1)));
    testDelegate.onSomeIpEventReceive(msg);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpEventReceive for checking the process of non-E2E protected header.**
///
/// **Test Steps**
///  1. Mock ``pipcPublisher_`` allocate to return a sample
///  2. Mock a msg of 16bytes(someip header) + 4bytes(Profile4 E2E header) + 1byte(payload)
///  3. Mock ``pipcPublisher_`` send to return kOk
///  4. Call onSomeIpEventReceive with the msg
///
/// **Expected Result**
///  1. Expect ``pipcPublisher_`` calls send with a sample of size 13
///
/// @ID{[SWS_CM_EXT_90408_1]}
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_NonE2EProtectedHeaderIsProcessed)
{
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();

    // Get msg size is 16bytes(someip header) + 4bytes(Profile4 E2E header) + 1byte(payload)
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(21)));

    // Send data size is 8bytes(someip header) + 4bytes(Profile4 E2E header) + 1byte(payload)
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 13);
            return pipc::ReturnCode::kOk;
        });
    testDelegate.onSomeIpEventReceive(msg);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpSubscriptionStateChange, with 0 size message.**
///
/// **Test Steps**
///  1. Mock ``pipcPublisher_`` allocate to return a sample
///  2. Mock a message with 0
///  3. Call onSomeIpEventReceive with the message
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_0_size)
{
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>()));
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_))).Times(0);
    testDelegate.onSomeIpEventReceive(msg);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpSubscriptionStateChange, good case for S2S events.**
///
/// **Test Steps**
///  1. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///  2. Mock a message to a payload with size 1
///  3. Set the testDelegate to be signal based
///  4. Call onSomeIpEventReceive with the message
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_Ok_S2S)
{
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 1)));
    testDelegate.signalBased_ = true;
    testDelegate.onSomeIpEventReceive(msg);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpEventReceive with SecOC cfg, fail GetAuthenticationLen.**
///
/// **Test Steps**
///  1. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///  2. Mock a message to a payload with size 16
///  3. Mock ``secOC_.verify_`` SecOCGetAuthenticationLen to return 0
///  4. Call onSomeIpEventReceive with the message
///
/// **Expected Result**
///  1. Expect ``pipcPublisher_`` send not to be called
///
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_GetAuthenticationLen_Fail)
{
    testDelegate.secOC_.verify_ = std::move(secOCVerify);
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(0));
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_))).Times(0);

    testDelegate.onSomeIpEventReceive(msg);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpEventReceive with SecOC cfg, fail VerifyMessage.**
///
/// **Test Steps**
///  1. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///  2. Mock a message to a payload with size 16
///  3. Mock ``secOC_.verify_`` SecOCGetAuthenticationLen to return 8
///  4. Mock ``secOC_.verify_`` SecOCVerifyMessage to return a verification failure error
///  5. Call onSomeIpEventReceive with the message
///
/// **Expected Result**
///  1. Expect ``pipcPublisher_`` send not to be sent
///
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_VerifyMessage_Fail)
{
    testDelegate.secOC_.verify_ = std::move(secOCVerify);
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(8));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(SecOcStatusResult::kSecOcVerificationFailure));
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_))).Times(0);

    testDelegate.onSomeIpEventReceive(msg);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpEventReceive with SecOC cfg, good case.**
///
/// **Test Steps**
///  1. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///  2. Mock a message to a payload with size 16
///  3. Mock ``secOC_.verify_`` SecOCGetAuthenticationLen to return 10
///  4. Mock ``secOC_.verify_`` SecOCVerifyMessage to return success
///  5. Call onSomeIpEventReceive with the message
///
/// **Expected Result**
///  1. Expect ``pipcPublisher_`` calls send with a sample of size 14
///
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_SecOC_Ok)
{
    testDelegate.secOC_.verify_ = std::move(secOCVerify);
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(SecOcStatusResult::kSecOcVerificationSuccess));
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
            return pipc::ReturnCode::kOk;
        });

    testDelegate.onSomeIpEventReceive(msg);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpEventReceive with SecOC cfg and with OverrideDropUntilNotice.**
///
/// **Test Steps**
///  1. Part 1: Check message is dropped when overridden status is drop until notice
///
///     1. Override status with kSecOcOverrideDropUntilNotice
///     2. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///     3. Mock a message to a payload with size 16
///     4. Call onSomeIpEventReceive with the message
///
///  2. Part 2: cancel override and check good use-case with SecOC config
///
///     1. Cancel the override status
///     2. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///     3. Mock a message to a payload with size 16
///     4. Call onSomeIpEventReceive with the message
///
/// **Expected Result**
///  1. Part 1
///
///     1. Expect ``secOC_.verify_`` SecOCGetAuthenticationLen not to be called
///     2. Expect ``secOC_.verify_`` SecOCVerifyMessage not to be called
///     3. Expect ``secOC_.verificationStatusSkeleton_.VerificationStatus`` calls Send with a container having the right
///        values and a verification status kSecOcNoVerification
///
///  2. Part 2: after override status has been cancelled
///
///     1. Expect ``secOC_.verificationStatusSkeleton_.VerificationStatus`` calls Send with a container having the right
///        values and a verification status kSecOcVerificationSuccess
///     2. Expect ``pipcPublisher_`` calls send with a sample of size 14
///
/// @ID{[SWS_CM_EXT_11285]}
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_SecOC_OverrideDropUntilNotice)
{
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideDropUntilNotice, 0U);

    testDelegate.secOC_.dataId_      = 1;
    testDelegate.secOC_.freshnessId_ = 2;
    testDelegate.secOC_.verify_      = std::move(secOCVerify);
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));

    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).Times(0);
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage).Times(0);
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcNoVerification);
        });

    testDelegate.onSomeIpEventReceive(msg);

    // Cancel override
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideCancel, 0U);

    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(SecOcStatusResult::kSecOcVerificationSuccess));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationSuccess);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
            return pipc::ReturnCode::kOk;
        });

    testDelegate.onSomeIpEventReceive(msg);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpEventReceive with SecOC cfg and with OverrideDropUntilLimit.**
///
/// **Test Steps**
///  1. Part 1: Check message is dropped when overridden status is drop until limit
///
///     1. Override status with kSecOcOverrideDropUntilLimit set to 1
///     2. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///     3. Mock a message to a payload with size 16
///     4. Call onSomeIpEventReceive with the message
///
///  2. Part 2: limit has been reached and check good use-case with SecOC config
///
///     1. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///     2. Mock a message to a payload with size 16
///     3. Call onSomeIpEventReceive with the message
///
/// **Expected Result**
///  1. Part 1
///
///     1. Expect ``secOC_.verify_`` SecOCGetAuthenticationLen not to be called
///     2. Expect ``secOC_.verify_`` SecOCVerifyMessage not to be called
///     3. Expect ``secOC_.verificationStatusSkeleton_.VerificationStatus`` calls Send with a container having the right
///        values and a verification status kSecOcNoVerification
///
///  2. Part 2: after limit has been reached
///
///     1. Expect ``secOC_.verificationStatusSkeleton_.VerificationStatus`` calls Send with a container having the right
///        values and a verification status kSecOcVerificationSuccess
///     2. Expect ``pipcPublisher_`` calls send with a sample of size 14
///
/// @ID{[SWS_CM_EXT_11285]}
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_SecOC_OverrideDroppUntilLimit)
{
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideDropUntilLimit, 1U);

    testDelegate.secOC_.dataId_      = 1;
    testDelegate.secOC_.freshnessId_ = 2;
    testDelegate.secOC_.verify_      = std::move(secOCVerify);
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));

    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).Times(0);
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage).Times(0);
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcNoVerification);
        });

    testDelegate.onSomeIpEventReceive(msg);

    // Limit expired
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(SecOcStatusResult::kSecOcVerificationSuccess));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationSuccess);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
            return pipc::ReturnCode::kOk;
        });

    testDelegate.onSomeIpEventReceive(msg);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpEventReceive with SecOC cfg and with OverrideSkipUntilNotice.**
///
/// **Test Steps**
///  1. Part 1: Check message is not verified when overridden status is skip until notice
///
///     1. Override status with kSecOcOverrideDropUntilLimit set to 1
///     2. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///     3. Mock a message to a payload with size 16
///     4. Call onSomeIpEventReceive with the message
///
///  2. Part 2: cancel override and check good use-case with SecOC config
///
///     1. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///     2. Mock a message to a payload with size 16
///     3. Call onSomeIpEventReceive with the message
///
/// **Expected Result**
///  1. Part 1
///
///     1. Expect ``secOC_.verify_`` SecOCGetAuthenticationLen not to be called
///     2. Expect ``secOC_.verify_`` SecOCVerifyMessage not to be called
///     3. Expect ``secOC_.verificationStatusSkeleton_.VerificationStatus`` calls Send with a container having the right
///        values and a verification status kSecOcNoVerification
///     4. Expect ``pipcPublisher_`` calls send with a sample of size 14
///
///  2. Part 2: after cancel override
///
///     1. Expect ``secOC_.verificationStatusSkeleton_.VerificationStatus`` calls Send with a container having the right
///        values and a verification status kSecOcVerificationSuccess
///     2. Expect ``pipcPublisher_`` calls send with a sample of size 14
///
/// @ID{[SWS_CM_EXT_11285]}
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_SecOC_OverrideSkipUntilNotice)
{
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideSkipUntilNotice, 0U);

    testDelegate.secOC_.dataId_      = 1;
    testDelegate.secOC_.freshnessId_ = 2;
    testDelegate.secOC_.verify_      = std::move(secOCVerify);
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));

    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage).Times(0);
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcNoVerification);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
            return pipc::ReturnCode::kOk;
        });

    testDelegate.onSomeIpEventReceive(msg);

    // Cancel override
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideCancel, 0U);

    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(SecOcStatusResult::kSecOcVerificationSuccess));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationSuccess);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
            return pipc::ReturnCode::kOk;
        });

    testDelegate.onSomeIpEventReceive(msg);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpEventReceive with SecOC cfg and with OverrideSkipUntilLimit.**
///
/// **Test Steps**
///  1. Part 1: Check message is not verified when overridden status is skip until limit
///
///     1. Override status with kSecOcOverrideSkipUntilLimit set to 1
///     2. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///     3. Mock a message to a payload with size 16
///     4. Call onSomeIpEventReceive with the message
///
///  2. Part 2: cancel override and check good use-case with SecOC config
///
///     1. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///     2. Mock a message to a payload with size 16
///     3. Call onSomeIpEventReceive with the message
///
/// **Expected Result**
///  1. Part 1
///
///     1. Expect ``secOC_.verify_`` SecOCGetAuthenticationLen not to be called
///     2. Expect ``secOC_.verify_`` SecOCVerifyMessage not to be called
///     3. Expect ``secOC_.verificationStatusSkeleton_.VerificationStatus`` calls Send with a container having the right
///        values and a verification status kSecOcNoVerification
///     4. Expect ``pipcPublisher_`` calls send with a sample of size 14
///
///  2. Part 2: after limit has been reached
///
///     1. Expect ``secOC_.verificationStatusSkeleton_.VerificationStatus`` calls Send with a container having the right
///        values and a verification status kSecOcVerificationSuccess
///     2. Expect ``pipcPublisher_`` calls send with a sample of size 14
///
/// @ID{[SWS_CM_EXT_11285]}
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_SecOC_OverrideSkipUntilLimit)
{
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideSkipUntilLimit, 1U);

    testDelegate.secOC_.dataId_      = 1;
    testDelegate.secOC_.freshnessId_ = 2;
    testDelegate.secOC_.verify_      = std::move(secOCVerify);
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));

    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage).Times(0);
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcNoVerification);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
            return pipc::ReturnCode::kOk;
        });

    testDelegate.onSomeIpEventReceive(msg);

    // Limit expired
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(SecOcStatusResult::kSecOcVerificationSuccess));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationSuccess);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
            return pipc::ReturnCode::kOk;
        });

    testDelegate.onSomeIpEventReceive(msg);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpEventReceive with SecOC cfg and with OverridePassUntilNotice.**
///
/// **Test Steps**
///  1. Part 1: Check message is not verified when overridden status is pass until notice
///
///     1. Override status with kSecOcOverridePassUntilNotice
///     2. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///     3. Mock a message to a payload with size 16
///     4. Mock ``secOC_.verify_`` SecOCGetAuthenticationLen to return 10
///     5. Mock ``secOC_.verify_`` SecOCVerifyMessage to return a verification failure error
///     6. Call onSomeIpEventReceive with the message
///
///  2. Part 2: Check message is verified when overridden status is pass until notice
///
///     1. Override status with kSecOcOverridePassUntilNotice
///     2. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///     3. Mock a message to a payload with size 16
///     4. Mock ``secOC_.verify_`` SecOCGetAuthenticationLen to return 10
///     5. Mock ``secOC_.verify_`` SecOCVerifyMessage to return a verification success
///     6. Call onSomeIpEventReceive with the message
///
///  3. Part 3: cancel override and check good use-case with SecOC config
///
///     1. Override status with kSecOcOverrideCancel
///     2. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///     3. Mock a message to a payload with size 16
///     4. Call onSomeIpEventReceive with the message
///
/// **Expected Result**
///  1. Part 1
///
///     1. Expect ``secOC_.verify_`` SecOCGetAuthenticationLen to be called
///     2. Expect ``secOC_.verify_`` SecOCVerifyMessage to be called
///     3. Expect ``secOC_.verificationStatusSkeleton_.VerificationStatus`` calls Send with a container having the right
///        values and a verification status kSecOcVerificationFailureOverwritten
///     4. Expect ``pipcPublisher_`` calls send with a sample of size 14
///
///  2. Part 2
///
///     1. Expect ``secOC_.verify_`` SecOCGetAuthenticationLen to be called
///     2. Expect ``secOC_.verify_`` SecOCVerifyMessage to be called
///     3. Expect ``secOC_.verificationStatusSkeleton_.VerificationStatus`` calls Send with a container having the right
///        values and a verification status kSecOcVerificationSuccess
///     4. Expect ``pipcPublisher_`` send to be called
///
///  3. Part 3: after cancel override
///
///     1. Expect ``secOC_.verificationStatusSkeleton_.VerificationStatus`` calls Send with a container having the right
///        values and a verification status kSecOcVerificationFailure
///     2. Expect ``pipcPublisher_`` send not to be called
///
/// @ID{[SWS_CM_EXT_11285]}
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_SecOC_OverridePassUntilNotice)
{
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverridePassUntilNotice, 0U);

    testDelegate.secOC_.dataId_      = 1;
    testDelegate.secOC_.freshnessId_ = 2;
    testDelegate.secOC_.verify_      = std::move(secOCVerify);
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));

    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(SecOcStatusResult::kSecOcVerificationFailure));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationFailureOverwritten);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
            return pipc::ReturnCode::kOk;
        });

    testDelegate.onSomeIpEventReceive(msg);

    // SecOCVerifyMessage verificationSuccess
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverridePassUntilNotice, 0U);

    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(SecOcStatusResult::kSecOcVerificationSuccess));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationSuccess);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)));

    testDelegate.onSomeIpEventReceive(msg);

    // Cancel override
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideCancel, 0U);

    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(SecOcStatusResult::kSecOcVerificationFailure));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationFailure);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_))).Times(0);

    testDelegate.onSomeIpEventReceive(msg);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeIpEventReceive with SecOC cfg and with OverridePassUntilLimit.**
///
/// **Test Steps**
///  1. Part 1: Check message is not verified when overridden status is pass until limit
///
///     1. Override status with kSecOcOverridePassUntilLimit set to 1
///     2. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///     3. Mock a message to a payload with size 16
///     4. Mock ``secOC_.verify_`` SecOCGetAuthenticationLen to return 10
///     5. Mock ``secOC_.verify_`` SecOCVerifyMessage to return a verification failure error
///     6. Call onSomeIpEventReceive with the message
///
///  2. Part 2: cancel override and check good use-case with SecOC config
///
///     1. Mock ``pipcPublisher_`` allocate to return a sample with 128 uint64
///     2. Mock a message to a payload with size 16
///     3. Call onSomeIpEventReceive with the message
///
/// **Expected Result**
///  1. Part 1
///
///     1. Expect ``secOC_.verify_`` SecOCGetAuthenticationLen not to be called
///     2. Expect ``secOC_.verify_`` SecOCVerifyMessage not to be called
///     3. Expect ``secOC_.verificationStatusSkeleton_.VerificationStatus`` calls Send with a container having the right
///        values and a verification status kSecOcVerificationFailureOverwritten
///     4. Expect ``pipcPublisher_`` calls send with a sample of size 14
///
///  2. Part 2: after limit has been reached
///
///     1. Expect ``secOC_.verificationStatusSkeleton_.VerificationStatus`` calls Send with a container having the right
///        values and a verification status kSecOcVerificationSuccess
///     2. Expect ``pipcPublisher_`` calls send with a sample of size 14
///
/// @ID{[SWS_CM_EXT_11285]}
/// @endverbatim

TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_SecOC_OverridePassUntilLimit)
{
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverridePassUntilLimit, 1U);

    testDelegate.secOC_.dataId_      = 1;
    testDelegate.secOC_.freshnessId_ = 2;
    testDelegate.secOC_.verify_      = std::move(secOCVerify);
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));

    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(SecOcStatusResult::kSecOcVerificationFailure));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationFailureOverwritten);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
            return pipc::ReturnCode::kOk;
        });

    testDelegate.onSomeIpEventReceive(msg);

    // Limit expired
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideCancel, 0U);

    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(SecOcStatusResult::kSecOcVerificationSuccess));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationSuccess);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
            return pipc::ReturnCode::kOk;
        });

    testDelegate.onSomeIpEventReceive(msg);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to getDataID.**
///
/// **Test Steps**
///  1. Call getDataID.
///
/// **Expected Result**
///  1. Returned DataID is equal to the configured DataID.
///
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, getDataID)
{
    EXPECT_EQ(testDelegate.getDataID(), secOcConfigDataID);
}

/// @addtogroup EventPublisherDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to getFreshnessID.**
///
/// **Test Steps**
///  1. Call getFreshnessID.
///
/// **Expected Result**
///  1. Returned DataID is equal to the configured FreshnessValueId.
///
/// @endverbatim
TEST_F(EventPublisherDelegate_UT, getFreshnessID)
{
    EXPECT_EQ(testDelegate.getFreshnessID(), secOcConfigFreshnessValueId);
}

} // namespace testing
} // namespace someip
} // namespace com
