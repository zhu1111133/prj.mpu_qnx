/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC Mockins
#include "mockins/com/utils/CallbackDispatcher.hpp"
#include "mockins/pipc/pub_sub/LoanSubscriber.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

// COM Mocks
#include "mocks/com/e2e/Mock_IE2EChecker.hpp"
#include "mocks/com/serializer/Mock_IDeserializer.hpp"
#include "stubs/binding/SomeipHeaderGen.hpp"
#include "stubs/com/utils/ObjectStorage.hpp"

// Unit Under Test
#define private public
#define protected public
#include "binding_pipc/EventSubscriberSerialized.hpp"
#undef protected
#undef private

#include "gtest/gtest.h"

namespace com
{
namespace binding_pipc
{
namespace testing
{
using namespace ::testing;
using namespace ::com::serializer::testing;
using namespace ::com::e2e::testing;

/// @defgroup EventSubscriberSerialized_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: EventSubscriberSerialized_UT
///     :id: TS_UT_EventSubscriberSerialized
///     :status: accepted
///     :tests: SWS_CM_00141, SWS_CM_00706
///
///         **Test Design**
///
///            Unit tests for EventSubscriberSerialized.
///
///         .. doxygengroup:: EventSubscriberSerialized_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class EventSubscriberSerialized_UT : public ::testing::Test
{
public:
    using ComErrc               = ara::com::ComErrc;
    using E2EProfileCheckStatus = com::e2e::InternalProfileCheckStatus;
    using E2ESMState            = ara::com::e2e::SMState;
    using e2eResult             = com::e2e::InternalResult;
    using SampleType            = uint32_t;
    using SubscriberPublicState = pipc::pub_sub::SubscriberPublicState;
    using SubscriptionState     = ara::com::SubscriptionState;
    using SubscriberType        = EventSubscriberSerialized<10, SampleType>;

    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    EventSubscriberSerialized_UT()
    {
        serializedSample = new (receiveBuffer) binding::SerializedSample();
        UniquePtr<Mock_IDeserializer<SampleType>> deserializer{new Mock_IDeserializer<SampleType>{}};
        UniquePtr<Mock_IE2EChecker> e2eChecker{new Mock_IE2EChecker{}};

        testSubscriber = std::make_unique<SubscriberType>(contextIpc,
                                                          eventCfg,
                                                          std::move(deserializer),
                                                          std::move(e2eChecker));
    }

    ~EventSubscriberSerialized_UT()
    {
    }

    /** \brief Return the mock deserializer contained in testSubscriber_. */
    Mock_IDeserializer<SampleType>* getDeserializer()
    {
        return static_cast<Mock_IDeserializer<SampleType>*>(testSubscriber->deserializer_.get());
    }

    /** \brief Return the mock e2eCheckerPtr contained in testSubscriber_. */
    Mock_IE2EChecker* getE2eChecker()
    {
        return static_cast<Mock_IE2EChecker*>(testSubscriber->checker_.get());
    }

    void subscribe(size_t maxSampleCount)
    {
        EXPECT_CALL(testSubscriber->subscriber_, getMailboxMaxSize).WillOnce(Return(16));
        EXPECT_CALL(testSubscriber->subscriber_, getSubscriptionState)
            .WillOnce(Return(SubscriberPublicState::kNotSubscribed));
        EXPECT_CALL(testSubscriber->subscriber_, subscribe).Times(1);

        testSubscriber->Subscribe(maxSampleCount);
    }

    pipc::loan::LoanedSamplePtr<SampleType> getObjectStorageLoanPtr()
    {
        pipc::loan::LoanedSamplePtr<SampleType>::deleter_type
            deleter{&EventSubscriberSerialized_UT::ResetLoanedObject, this, 0};
        return pipc::loan::LoanedSamplePtr<SampleType>{objectStorageBuffer, deleter};
    }

    pipc::loan::LoanedSamplePtr<const binding::SerializedSample> getReceivePtr()
    {
        pipc::loan::LoanedSamplePtr<const binding::SerializedSample>::deleter_type
            deleter{&EventSubscriberSerialized_UT::ResetLoanedObject, this, 0};
        return pipc::loan::LoanedSamplePtr<const binding::SerializedSample>{serializedSample, deleter};
    }

    static void ResetLoanedObject(EventSubscriberSerialized_UT*, pipc::loan::LoanId)
    {
    }

    /** @brief context configs. */
    config::ipc::DeploymentContext contextIpc{"testServiceIPC", 2, 0x2};
    com::config::ipc::Event eventCfg{"event1", 1, false, 1024};
    config::someip::DeploymentContext contextSomeIp{"testServiceSomeIp", 2, 0x2, 1};
    com::config::someip::Event eventCfgSomeIp{"event1", 1, 2, 0, ara::com::TransportLayerProtocolEnum::TCP, 1024};

    std::unique_ptr<SubscriberType> testSubscriber;
    SampleType objectStorageBuffer[1];
    uint8_t receiveBuffer[128];
    binding::SerializedSample* serializedSample;
};

/** @test Constructors. */
TEST_F(EventSubscriberSerialized_UT, Constructors)
{
    // Some/Ip
    UniquePtr<Mock_IDeserializer<SampleType>> deserializer{new Mock_IDeserializer<SampleType>{}};
    UniquePtr<Mock_IE2EChecker> e2eChecker{new Mock_IE2EChecker{}};
    SubscriberType{contextSomeIp, eventCfgSomeIp, std::move(deserializer), std::move(e2eChecker)};
}

/// @addtogroup EventSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Subscribe returns error if its requested to store more samples than possible**
///
/// **Test Steps:**
///
///   1. Call Subscribe with a higher value than possible.
///
///   **Expected Result:**
///   The Subscribe call returns ComErrc::kMaxSampleCountNotRealizable.
///
/// @ID{[SWS_CM_00141]}
/// @endverbatim
TEST_F(EventSubscriberSerialized_UT, Subscribe_MaxSampleCountGreaterThanObjectStorage)
{
    auto subscribe = testSubscriber->Subscribe(12);
    ASSERT_FALSE(subscribe.HasValue());
    ASSERT_EQ(subscribe.Error(), ComErrc::kMaxSampleCountNotRealizable);
}

/// @addtogroup EventSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetFreeSampleCount works as expected**
///
/// This test case uses a subscribed unit under test with maxSampleCount = 10.
///
/// **Test Steps:**
///
///   1. Check the initial free sample count (when the object storage contains no samples).
///
///   **Expected Result:**
///   The initial free sample count is equal to 10.
///
///   2. Check the free sample count when the object storage contains two samples.
///
///   **Expected Result:**
///   The free sample count is equal to 8.
///
/// @ID{[SWS_CM_00706]}
TEST_F(EventSubscriberSerialized_UT, GetFreeSampleCount)
{
    subscribe(10);

    EXPECT_CALL(testSubscriber->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_EQ(testSubscriber->GetFreeSampleCount(), 10);

    EXPECT_CALL(testSubscriber->objectStorage_, getUsed).WillOnce(Return(2));
    EXPECT_EQ(testSubscriber->GetFreeSampleCount(), 8);
}

/**
 * @test Check the Ok scenario of GetSample.
 *
 */
TEST_F(EventSubscriberSerialized_UT, GetSample_Ok)
{
    subscribe(1);

    // Used 12 because = 8(e2e header) + 4(SampleType uint32_t)
    serializedSample->resize(12);

    EXPECT_CALL(testSubscriber->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });
    EXPECT_CALL(*getE2eChecker(), getE2EHeaderLength).WillOnce(Return(8));
    EXPECT_CALL(*getE2eChecker(), check(&receiveBuffer[binding::SerializedSample::GetHeaderSize()], 12, nullptr, 0))
        .WillOnce(Return(e2eResult{E2EProfileCheckStatus::kOk, E2ESMState::kValid}));

    EXPECT_CALL(testSubscriber->objectStorage_, getLoanedPtr).WillOnce([&]() { return getObjectStorageLoanPtr(); });
    // Deserialization should start after the e2e header
    EXPECT_CALL(*getDeserializer(),
                deserialize(&receiveBuffer[binding::SerializedSample::GetHeaderSize() + 8], 4, objectStorageBuffer, _))
        .WillOnce([&](const uint8_t*, size_t, SampleType* sample, uint32_t*) {
            *sample = 1234;
            return true;
        });

    auto sample = testSubscriber->GetSample(true);
    ASSERT_TRUE(sample.HasValue());
    ASSERT_EQ(*(sample.Value().Get()), 1234);

    ASSERT_EQ(sample.Value().GetProfileCheckStatus(), ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(testSubscriber->GetE2EStateMachineState(), E2ESMState::kValid);
}

/**
 * @test Check that GetSample returns error in case there is nothing to receive.
 *
 */
TEST_F(EventSubscriberSerialized_UT, GetSample_Fail_NoMoreSamples)
{
    subscribe(1);

    EXPECT_CALL(testSubscriber->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber->subscriber_, tryReceive(_)).WillOnce(Return(false));
    EXPECT_CALL(*getE2eChecker(), check(nullptr, 0, nullptr, 0))
        .WillOnce(Return(e2eResult{E2EProfileCheckStatus::kError, E2ESMState::kNoData}));

    auto sample = testSubscriber->GetSample(true);

    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kNoSample);
    EXPECT_EQ(testSubscriber->GetE2EStateMachineState(), E2ESMState::kNoData);
}

/**
 * @test Check that GetSample returns error in case there are no free samples.
 *
 */
TEST_F(EventSubscriberSerialized_UT, GetSample_Fail_TooManySamples)
{
    subscribe(1);

    EXPECT_CALL(testSubscriber->objectStorage_, getUsed).WillOnce(Return(1));

    auto sample = testSubscriber->GetSample(true);
    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kMaxSamplesReached);
}

/**
 * @test Check that GetSample is setting correctly the E2E error.
 *
 */
TEST_F(EventSubscriberSerialized_UT, GetSample_Fail_E2ECheck)
{
    subscribe(1);

    // Used 12 because = 8(e2e header) + 4(SampleType uint32_t)
    serializedSample->resize(12);

    EXPECT_CALL(testSubscriber->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(*getE2eChecker(), getE2EHeaderLength).WillOnce(Return(8));
    EXPECT_CALL(*getE2eChecker(), check(&receiveBuffer[binding::SerializedSample::GetHeaderSize()], 12, nullptr, 0))
        .WillOnce(Return(e2eResult{E2EProfileCheckStatus::kError, E2ESMState::kInvalid}));

    // Deserialized will not be called
    EXPECT_CALL(*getDeserializer(), deserialize).Times(0);

    auto sample = testSubscriber->GetSample(true);
    EXPECT_TRUE(sample.HasValue());
    ASSERT_EQ(sample.Value().GetProfileCheckStatus(), ara::com::e2e::ProfileCheckStatus::kError);
    EXPECT_EQ(testSubscriber->GetE2EStateMachineState(), E2ESMState::kInvalid);
}

/**
 * @test Check that GetSample returns error in case deserializations fails.
 *
 */
TEST_F(EventSubscriberSerialized_UT, GetSample_Fail_Deserialization)
{
    subscribe(1);

    // Used 12 because = 8(e2e header) + 4(SampleType uint32_t)
    serializedSample->resize(12);

    EXPECT_CALL(testSubscriber->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(*getE2eChecker(), getE2EHeaderLength).WillOnce(Return(8));
    EXPECT_CALL(*getE2eChecker(), check(&receiveBuffer[binding::SerializedSample::GetHeaderSize()], 12, nullptr, 0))
        .WillOnce(Return(e2eResult{E2EProfileCheckStatus::kOk, E2ESMState::kValid}));

    EXPECT_CALL(testSubscriber->objectStorage_, getLoanedPtr).WillOnce([&]() { return getObjectStorageLoanPtr(); });
    // Deserialization should start after the e2e header
    EXPECT_CALL(*getDeserializer(),
                deserialize(&receiveBuffer[binding::SerializedSample::GetHeaderSize() + 8], 4, objectStorageBuffer, _))
        .WillOnce(Return(false));

    auto sample = testSubscriber->GetSample(true);
    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kSerializerError);
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
