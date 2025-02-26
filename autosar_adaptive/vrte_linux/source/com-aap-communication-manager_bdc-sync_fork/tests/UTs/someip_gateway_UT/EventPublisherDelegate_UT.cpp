/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "fakes/pipc/loan/SamplePtr.hpp"
//
#include "mockins/pipc/pub_sub/LoanPublisher.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// ara log mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "stubs/ara/log/logger.h"

// COM mockins
#include "mockins/ara/com/secoc/impl_type_overridestatus.h"
#include "mockins/ara/com/secoc/impl_type_verificationstatuscontainer.h"
#include "mockins/ara/com/secoc/impl_type_verificationstatusresult.h"
#include "mockins/ara/com/secoc/verificationstatus_skeleton.h"
#include "mockins/ara/com/secoc/verificationstatusconfigurationbydataid_skeleton.h"
#include "mockins/ara/com/secoc/verificationstatusconfigurationbyfreshnessid_skeleton.h"
#include "mockins/com/someip/Runtime.hpp"
#include "mockins/secoc/SecOCAuthenticate.hpp"
#include "mockins/secoc/SecOCVerify.hpp"

// COM stubs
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
using namespace com::someip;
using namespace ::testing;

class EventPublisherDelegate_UT : public ::testing::Test
{
public:
    using SecOCVerify     = bosch::vrte::sec::secoc::SecOCVerify;
    using SendMatcherType = decltype(EventPublisherDelegate::pipcPublisher_.allocate());

    EventPublisherDelegate_UT()
    {
        secOCVerify = std::make_unique<SecOCVerify>();
        EXPECT_CALL(someIpRuntime, registerEventSubscriber).WillOnce(Return(true));
        testDelegateOptional
            .emplace(baseProviderId, eventCfg, someIpRuntime, nullptr, secOCMutex, verificationStatusSkeleton);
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

    /** @brief SecOC Mutex. */
    std::mutex secOCMutex;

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
    EventDefinition eventCfg{"MyEvent", eventId, 10240, false, COMFlatBuffer::TransportLayerProtocolEnum_Udp, 1392, {}};
};

/** @test Constructors. */
TEST_F(EventPublisherDelegate_UT, Constructors)
{
    // EventDefinition constructor is tested by Fixture setup.

    // Test constructor with FieldDefinition.
    Mock_Runtime runtime;
    FieldDefinition fieldCfg{"MyField", 9U, 0xFFFF, 0xFFFF, 1U, 10240U};
    PipcProviderId baseId{serviceId, instanceId, static_cast<uint16_t>(0)};

    EXPECT_CALL(runtime, registerEventSubscriber).WillOnce(Return(true));
    EXPECT_CALL(runtime, unregisterEventSubscriber);

    EventPublisherDelegate(baseId, fieldCfg, runtime, secOCMutex, verificationStatusSkeleton).deinit();
}

/** @test Call to initialize, fail at registering a subscriber at the someip runtime. */
TEST_F(EventPublisherDelegate_UT, initialize_Err_registerEventSubscriber)
{
    EXPECT_CALL(someIpRuntime, registerEventSubscriber).WillOnce(Return(false));
    testDelegate.init();
}

/** @test Calls to onPipcHasSubscribers. */
TEST_F(EventPublisherDelegate_UT, onPipcHasSubscribers)
{
    EXPECT_CALL(someIpRuntime, unsubscribe);
    testDelegate.onPipcHasSubscribers(false);

    EXPECT_CALL(someIpRuntime, subscribe);
    testDelegate.onPipcHasSubscribers(true);
}

/** @test Calls to onSomeIpSubscriptionStateChange. */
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

/** @test Call to onSomeIpSubscriptionStateChange, cannot allocate pipc sample. */
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_Err_Allocate)
{
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate);
    testDelegate.onSomeIpEventReceive({});
}

/** @test Call to onSomeIpSubscriptionStateChange, the message is too big. */
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_Err_MessageTooBig)
{
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>{1}));
    testDelegate.maxSampleSize_ = binding::SerializedSample::GetHeaderSize();
    testDelegate.onSomeIpEventReceive(msg);
}

/** @test Call to onSomeIpSubscriptionStateChange, good case. */
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_Ok)
{
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>{1}));
    testDelegate.onSomeIpEventReceive(msg);
}

/** @test Call to onSomeIpSubscriptionStateChange, good case for S2S events. */
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_Ok_S2S)
{
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>{1}));
    testDelegate.signalBased_ = true;
    testDelegate.onSomeIpEventReceive(msg);
}

/** @test Call to onSomeIpEventReceive with secoc cfg, fail GetAuthenticationLen. */
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_GetAuthenticationLen_Fail)
{
    testDelegate.secOC_.verify_ = secOCVerify.get();
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(0));
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_))).Times(0);

    testDelegate.onSomeIpEventReceive(msg);
}

/** @test Call to onSomeIpEventReceive with secoc cfg, fail VerifyMessage. */
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_VerifyMessage_Fail)
{
    testDelegate.secOC_.verify_ = secOCVerify.get();
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(8));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure));
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_))).Times(0);

    testDelegate.onSomeIpEventReceive(msg);
}

/** @test Call to onSomeIpEventReceive with secoc cfg, good case. */
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_SecOC_Ok)
{
    testDelegate.secOC_.verify_ = secOCVerify.get();
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess));
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
        });

    testDelegate.onSomeIpEventReceive(msg);
}

/** @test Call to onSomeIpEventReceive with secoc cfg and with OverrideDropUntilNotice. */
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_SecOC_OverrideDropUntilNotice)
{
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideDropUntilNotice, 0U);

    testDelegate.secOC_.dataId_      = 1;
    testDelegate.secOC_.freshnessId_ = 2;
    testDelegate.secOC_.verify_      = secOCVerify.get();
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));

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
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationSuccess);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
        });

    testDelegate.onSomeIpEventReceive(msg);
}

/** @test Call to onSomeIpEventReceive with secoc cfg and with OverrideDropUntilLimit. */
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_SecOC_OverrideDroppUntilLimit)
{
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideDropUntilLimit, 1U);

    testDelegate.secOC_.dataId_      = 1;
    testDelegate.secOC_.freshnessId_ = 2;
    testDelegate.secOC_.verify_      = secOCVerify.get();
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));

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
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationSuccess);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
        });

    testDelegate.onSomeIpEventReceive(msg);
}

/** @test Call to onSomeIpEventReceive with secoc cfg and with OverrideSkipUntilNotice. */
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_SecOC_OverrideSkipUntilNotice)
{
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideSkipUntilNotice, 0U);

    testDelegate.secOC_.dataId_      = 1;
    testDelegate.secOC_.freshnessId_ = 2;
    testDelegate.secOC_.verify_      = secOCVerify.get();
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));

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
        });

    testDelegate.onSomeIpEventReceive(msg);

    // Cancel override
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideCancel, 0U);

    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationSuccess);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
        });

    testDelegate.onSomeIpEventReceive(msg);
}

/** @test Call to onSomeIpEventReceive with secoc cfg and with OverrideSkipUntilLimit. */
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_SecOC_OverrideSkipUntilLimit)
{
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideSkipUntilLimit, 1U);

    testDelegate.secOC_.dataId_      = 1;
    testDelegate.secOC_.freshnessId_ = 2;
    testDelegate.secOC_.verify_      = secOCVerify.get();
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));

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
        });

    testDelegate.onSomeIpEventReceive(msg);

    // Limit expired
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationSuccess);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
        });

    testDelegate.onSomeIpEventReceive(msg);
}

/** @test Call to onSomeIpEventReceive with secoc cfg and with OverridePassUntilNotice. */
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_SecOC_OverridePassUntilNotice)
{
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverridePassUntilNotice, 0U);

    testDelegate.secOC_.dataId_      = 1;
    testDelegate.secOC_.freshnessId_ = 2;
    testDelegate.secOC_.verify_      = secOCVerify.get();
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));

    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationFailureOverwritten);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
        });

    testDelegate.onSomeIpEventReceive(msg);

    // Cancel override
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideCancel, 0U);

    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationFailure);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_))).Times(0);

    testDelegate.onSomeIpEventReceive(msg);
}

/** @test Call to onSomeIpEventReceive with secoc cfg and with OverridePassUntilLimit. */
TEST_F(EventPublisherDelegate_UT, onSomeIpEventReceive_SecOC_OverridePassUntilLimit)
{
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverridePassUntilLimit, 1U);

    testDelegate.secOC_.dataId_      = 1;
    testDelegate.secOC_.freshnessId_ = 2;
    testDelegate.secOC_.verify_      = secOCVerify.get();
    uint64_t data[128];
    binding::SerializedSample& sample = *reinterpret_cast<binding::SerializedSample*>(data);
    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    std::shared_ptr<NiceMock<Mock_message>> msg = std::make_shared<NiceMock<Mock_message>>();
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));

    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationSuccess);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
        });

    testDelegate.onSomeIpEventReceive(msg);

    // Limit expired
    testDelegate.overrideStatus(OverrideStatus::kSecOcOverrideCancel, 0U);

    EXPECT_CALL(testDelegate.pipcPublisher_, allocate).WillOnce(Return(&sample));
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCGetAuthenticationLen).WillOnce(Return(10));
    EXPECT_CALL(*(testDelegate.secOC_.verify_), SecOCVerifyMessage)
        .WillOnce(Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess));
    EXPECT_CALL(testDelegate.secOC_.verificationStatusSkeleton_.VerificationStatus, Send)
        .WillOnce([&](const VerificationStatusContainer& container) {
            EXPECT_EQ(container.secOCDataId, 1);
            EXPECT_EQ(container.freshnessValueID, 2);
            EXPECT_EQ(container.verificationStatus, VerificationStatusResult::kSecOcVerificationSuccess);
        });
    EXPECT_CALL(testDelegate.pipcPublisher_, send(Matcher<SendMatcherType&&>(_)))
        .WillOnce([&](SendMatcherType&& serializedSample) {
            EXPECT_EQ(serializedSample->size(), 14); // Payload (16) + someip header (8) - SecOC Len (10)
        });

    testDelegate.onSomeIpEventReceive(msg);
}

/** @test Call to getDataID. */
TEST_F(EventPublisherDelegate_UT, getDataID)
{
    EXPECT_EQ(testDelegate.getDataID(), 0xFFFF);
}

/** @test Call to getFreshnessID. */
TEST_F(EventPublisherDelegate_UT, getFreshnessID)
{
    EXPECT_EQ(testDelegate.getFreshnessID(), 0xFFFF);
}

} // namespace testing
} // namespace someip
} // namespace com
