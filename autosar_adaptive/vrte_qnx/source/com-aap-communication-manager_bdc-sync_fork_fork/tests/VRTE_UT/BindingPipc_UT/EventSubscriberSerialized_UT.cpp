//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//===============================================================================================

// PIPC Mockins
#include "mockins/com/utils/CallbackDispatcher.hpp"
#include "mockins/pipc/pub_sub/LoanSubscriber.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

// Common config
#include "Configs.hpp"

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
///     :tests: SWS_CM_EXT_00141_1, SWS_CM_EXT_00706_1, SWS_CM_EXT_90003,
///             PRS_E2E_EXT_00319_00001
///     :tags: test_req_based
///
///     **Test Scope**
///
///         This unit test case is to verify the functionalities of EventSubscriberSerialized.
///
///     **Test Design**
///
///         Check the various member functions of EventSubscriberSerialized.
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
        commonExpects();
        serializedSample = new (receiveBuffer) binding::SerializedSample();
        UniquePtr<Mock_IDeserializer<SampleType>> deserializer{new Mock_IDeserializer<SampleType>{}};
        UniquePtr<Mock_IE2EChecker> e2eChecker{new Mock_IE2EChecker{}};

        testSubscriber = std::make_unique<SubscriberType>(contextIpc,
                                                          eventCfgIpc,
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

    void subscribe(SubscriberType& subscriber, size_t maxSampleCount)
    {
        EXPECT_CALL(subscriber.subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(maxSampleCount));
        EXPECT_CALL(subscriber.subscriber_, getSubscriptionState).WillOnce(Return(SubscriberPublicState::kNotSubscribed));
        EXPECT_CALL(subscriber.subscriber_, subscribe).Times(1);

        subscriber.Subscribe(maxSampleCount);
    }

    void subscribe(size_t maxSampleCount)
    {
        subscribe(*testSubscriber, maxSampleCount);
    }

    pipc::loan::LoanedSamplePtr<SampleType> getObjectStorageLoanPtr()
    {
        pipc::loan::LoanedSamplePtr<SampleType>::deleter_type deleter{&EventSubscriberSerialized_UT::ResetLoanedObject,
                                                                      this,
                                                                      0};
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

    std::unique_ptr<SubscriberType> testSubscriber;
    SampleType objectStorageBuffer[1];
    uint8_t receiveBuffer[128];
    binding::SerializedSample* serializedSample;
};

/// @addtogroup EventSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Constructor with different deployment**
///
/// **Test Steps**
///
///  1. Create an EventSubscriberSerialized with an IPC event.
///  2. Create an EventSubscriberSerialized with an IMPLICIT event.
///
/// **Expected Result**
///
///  Constructor calls succeed.
///
/// @endverbatim
TEST_F(EventSubscriberSerialized_UT, Constructor)
{
    // IPC checked during UT creation

    testSubscriber = std::make_unique<SubscriberType>(contextImplicit, eventCfgImplicit, nullptr, nullptr);
}

/// @addtogroup EventSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Subscribe returns error if its requested to store more samples than possible**
///
/// **Test Steps**
///  1. Call Subscribe with a higher value than possible.
///
/// **Expected Result**
///  The Subscribe call returns ComErrc::kMaxSampleCountNotRealizable.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00141_1]}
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
/// **Test Steps**
///  1. Check the initial free sample count (when the object storage contains no samples).
///  2. Check the free sample count when the object storage contains two samples.
///  3. Check the free sample count when the value returned by getUsed() is greater than the value returned by
///     getSubscriptionMaxSampleCount().
///
/// **Expected Result**
///  1. The initial free sample count is equal to 10.
///  2. The free sample count is equal to 8.
///  3. The free sample count is equal to 0.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00706_1]}
TEST_F(EventSubscriberSerialized_UT, GetFreeSampleCount)
{
    subscribe(10);
    EXPECT_CALL(testSubscriber->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(10));

    EXPECT_CALL(testSubscriber->objectStorage_, getUsed).WillRepeatedly(Return(0));
    EXPECT_EQ(testSubscriber->GetFreeSampleCount(), 10);

    EXPECT_CALL(testSubscriber->objectStorage_, getUsed).WillRepeatedly(Return(2));
    EXPECT_EQ(testSubscriber->GetFreeSampleCount(), 8);

    EXPECT_CALL(testSubscriber->objectStorage_, getUsed).WillRepeatedly(Return(11));
    EXPECT_EQ(testSubscriber->GetFreeSampleCount(), 0);
}

/// @addtogroup EventSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: GetFreeSampleCount when IAM grant is denied*
///
/// **Test Steps**
///  1. Call GetFreeSampleCount when IAM grant is denied.
///
/// **Expected Result**
///  1. The free sample count returned is 0.
///  2. getSubscriptionMaxSampleCount is not called on the intern subscriber.
///
/// @endverbatim
TEST_F(EventSubscriberSerialized_UT, GetFreeSampleCount_Fail_IAMGrantDenied)
{
    EXPECT_CALL(testSubscriber->subscriber_, isGrantDenied).WillOnce(Return(true));
    EXPECT_CALL(testSubscriber->subscriber_, getSubscriptionMaxSampleCount).Times(0);

    EXPECT_EQ(testSubscriber->GetFreeSampleCount(), 0);
}

/// @addtogroup EventSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the Ok scenario of GetSample**
///
/// **Test Steps**
///  1. Call subscribe with maxSampleCount set to 1.
///  2. Call GetSample on testSubscriber.
///
/// **Expected Result**
///  1. The ProfileCheckStatus from the GetSample call is ara::com::e2e::ProfileCheckStatus::kOk.
///  2. The E2EStateMachineState of testSubsciber is E2ESMState::kValid.
///
/// @endverbatim
/// @ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(EventSubscriberSerialized_UT, GetSample_Ok)
{
    subscribe(1);
    EXPECT_CALL(testSubscriber->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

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
        .WillOnce([&](const uint8_t*, size_t, SampleType* sample, uint32_t&) {
            *sample = 1234;
            return true;
        });

    auto sample = testSubscriber->GetSample(true);
    ASSERT_TRUE(sample.HasValue());
    ASSERT_EQ(*(sample.Value().Get()), 1234);

    ASSERT_EQ(sample.Value().GetProfileCheckStatus(), ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(testSubscriber->GetE2EStateMachineState(), E2ESMState::kValid);
}

/// @addtogroup EventSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the Ok scenario of GetSample with a SomeIp context**
///
/// **Test Steps**
///  1. Call subscribe with SomeIp subscriber type and maxSampleCount 1.
///  2. Call GetSample on testSubscriber.
///
/// **Expected Result**
///  1. The ProfileCheckStatus from the GetSample call is ara::com::e2e::ProfileCheckStatus::kOk.
///  2. The E2EStateMachineState of testSubsciber is E2ESMState::kValid.
///
/// @endverbatim
/// @ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(EventSubscriberSerialized_UT, GetSample_Ok_SomeIp)
{
    const uint32_t e2eHeaderSize    = 8;
    const uint32_t someIpHeaderSize = 8;

    UniquePtr<Mock_IE2EChecker> uniqueE2eChecker{new Mock_IE2EChecker{}};
    EXPECT_CALL(*uniqueE2eChecker, setOffset(someIpHeaderSize)).Times(1);

    SubscriberType testSubscriberSomeIp{contextSomeIp,
                                        eventCfgSomeIp,
                                        UniquePtr<Mock_IDeserializer<SampleType>>{new Mock_IDeserializer<SampleType>{}},
                                        std::move(uniqueE2eChecker)};
    auto& e2eChecker = static_cast<Mock_IE2EChecker&>(*testSubscriberSomeIp.checker_);

    subscribe(testSubscriberSomeIp, 1);
    EXPECT_CALL(testSubscriberSomeIp.subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    uint32_t dataSize = e2eHeaderSize + someIpHeaderSize + static_cast<uint32_t>(sizeof(SampleType));
    serializedSample->resize(dataSize);

    EXPECT_CALL(testSubscriberSomeIp.objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriberSomeIp.subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });
    EXPECT_CALL(e2eChecker, getE2EHeaderLength).WillOnce(Return(e2eHeaderSize));
    EXPECT_CALL(e2eChecker, check(&receiveBuffer[binding::SerializedSample::GetHeaderSize()], dataSize, nullptr, 0))
        .WillOnce(Return(e2eResult{E2EProfileCheckStatus::kOk, E2ESMState::kValid}));

    EXPECT_CALL(::com::binding::Mock_SomeipHeaderGen::getInstance(),
                checkHeader(&receiveBuffer[binding::SerializedSample::GetHeaderSize()], dataSize, _))
        .WillOnce(Return(true));

    EXPECT_CALL(testSubscriberSomeIp.objectStorage_, getLoanedPtr).WillOnce([&]() { return getObjectStorageLoanPtr(); });

    // Deserialization should start after the SomeIp header
    const SampleType sampleValue = 1234;
    EXPECT_CALL(static_cast<Mock_IDeserializer<SampleType>&>(*testSubscriberSomeIp.deserializer_),
                deserialize(&receiveBuffer[binding::SerializedSample::GetHeaderSize() + e2eHeaderSize + someIpHeaderSize],
                            static_cast<uint32_t>(sizeof(SampleType)),
                            objectStorageBuffer,
                            _))
        .WillOnce([&](const uint8_t*, size_t, SampleType* sample, uint32_t&) {
            *sample = sampleValue;
            return true;
        });

    auto sample = testSubscriberSomeIp.GetSample(true);
    ASSERT_TRUE(sample.HasValue());
    ASSERT_EQ(*(sample.Value().Get()), sampleValue);

    ASSERT_EQ(sample.Value().GetProfileCheckStatus(), ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(testSubscriberSomeIp.GetE2EStateMachineState(), E2ESMState::kValid);
}

/// @addtogroup EventSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns error in case there is nothing to receive**
///
/// **Test Steps**
///  1. Call subscribe with maxSampleCount set to 1.
///  2. Call GetSample on testSubscriber.
///
/// **Expected Result**
///  1. The GetSample call returns the error SubscriberType::GetSampleReturnCode::kNoSample.
///  2. The E2EStateMachineState of testSubsciber is E2ESMState::kNoData.
///
/// @endverbatim
/// @ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(EventSubscriberSerialized_UT, GetSample_Fail_NoMoreSamples)
{
    subscribe(1);
    EXPECT_CALL(testSubscriber->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    for (auto isFirstCall : std::initializer_list<bool>{true, false})
    {
        EXPECT_CALL(testSubscriber->objectStorage_, getUsed).WillOnce(Return(0));
        EXPECT_CALL(testSubscriber->subscriber_, tryReceive(_)).WillOnce(Return(false));

        if (isFirstCall)
        {
            EXPECT_CALL(*getE2eChecker(), check(nullptr, 0, nullptr, 0))
                .WillOnce(Return(e2eResult{E2EProfileCheckStatus::kError, E2ESMState::kNoData}));
        }

        auto sample = testSubscriber->GetSample(isFirstCall);

        EXPECT_FALSE(sample.HasValue());
        EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kNoSample);
        EXPECT_EQ(testSubscriber->GetE2EStateMachineState(), E2ESMState::kNoData);
    }
}

/// @addtogroup EventSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns error in case there are no free samples**
///
/// **Test Steps**
///  1. Call subscribe with maxSampleCount set to 1.
///  2. Call GetSample on testSubscriber.
///
/// **Expected Result**
///  The GetSample call returns the error SubscriberType::GetSampleReturnCode::kMaxSamplesReached.
///
/// @endverbatim
TEST_F(EventSubscriberSerialized_UT, GetSample_Fail_TooManySamples)
{
    subscribe(1);

    EXPECT_CALL(testSubscriber->objectStorage_, getUsed).WillOnce(Return(1));

    auto sample = testSubscriber->GetSample(true);
    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kMaxSamplesReached);
}

/// @addtogroup EventSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample is setting correctly the E2E error**
///
/// **Test Steps**
///  1. Call subscribe with maxSampleCount set to 1.
///  2. Call GetSample on testSubscriber.
///
/// **Expected Result**
///  1. The ProfileCheckStatus from the GetSample call is ara::com::e2e::ProfileCheckStatus::kError.
///  2. The E2EStateMachineState of testSubsciber is E2ESMState::kInvalid.
///
/// @endverbatim
/// @ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(EventSubscriberSerialized_UT, GetSample_Fail_E2ECheck)
{
    subscribe(1);
    EXPECT_CALL(testSubscriber->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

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
    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kE2EError);
}

/// @addtogroup EventSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns error in case deserializations fails**
///
/// **Test Steps**
///  1. Call subscribe with maxSampleCount set to 1.
///  2. Call GetSample on testSubscriber.
///
/// **Expected Result**
///  The GetSample call returns the error SubscriberType::GetSampleReturnCode::kSerializerError.
///
/// @endverbatim
/// @ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(EventSubscriberSerialized_UT, GetSample_Fail_Deserialization)
{
    subscribe(1);
    EXPECT_CALL(testSubscriber->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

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

/// @addtogroup EventSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns error in case the value of sample size is greater than the maximum value
/// of uint32_t**
///
/// **Test Steps**
///  1. Call subscribe with maxSampleCount set to 1.
///  2. Call GetSample on testSubscriber.
///
/// **Expected Result**
///  The GetSample call returns the error SubscriberType::GetSampleReturnCode::kSerializerError.
///
/// @endverbatim
TEST_F(EventSubscriberSerialized_UT, GetSample_Fail_Sample_Size)
{
    subscribe(1);
    EXPECT_CALL(testSubscriber->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    // Set the sample size to be greater than the maximum value of uint32_t
    size_t sampleSize = static_cast<size_t>(std::numeric_limits<uint32_t>::max()) + 1;
    serializedSample->resize(sampleSize);

    EXPECT_CALL(testSubscriber->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    auto sample = testSubscriber->GetSample(true);
    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kSerializerError);
}

/// @addtogroup EventSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns error in case the return value of getE2EHeaderLength() is greater than the
/// sample size**
///
/// **Test Steps**
///  1. Call subscribe with maxSampleCount set to 1.
///  2. Call GetSample on testSubscriber.
///
/// **Expected Result**
///  The GetSample call returns the error SubscriberType::GetSampleReturnCode::kSerializerError.
///
/// @endverbatim
/// @ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(EventSubscriberSerialized_UT, GetSample_Fail_E2EHeader_Length)
{
    subscribe(1);
    EXPECT_CALL(testSubscriber->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    // Used 12 because = 8(e2e header) + 4(SampleType uint32_t)
    serializedSample->resize(12);

    EXPECT_CALL(testSubscriber->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    // Set the return value to be greater than the sample size
    EXPECT_CALL(*getE2eChecker(), getE2EHeaderLength).WillOnce(Return(13));
    EXPECT_CALL(*getE2eChecker(), check(&receiveBuffer[binding::SerializedSample::GetHeaderSize()], 12, nullptr, 0))
        .WillOnce(Return(e2eResult{E2EProfileCheckStatus::kOk, E2ESMState::kValid}));

    EXPECT_CALL(testSubscriber->objectStorage_, getLoanedPtr).WillOnce([&]() { return getObjectStorageLoanPtr(); });

    // Deserialized will not be called
    EXPECT_CALL(*getDeserializer(), deserialize).Times(0);

    auto sample = testSubscriber->GetSample(true);
    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kSerializerError);
}

/// @addtogroup EventSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns an error in case the SomeIp header is invalid**
///
/// **Test Steps**
///  1. Call subscribe with maxSampleCount set to 1.
///  2. Mock checkHeader() to return false.
///  3. Call GetSample on testSubscriber.
///  4. Mock getE2EHeaderLength() to return (max value of uint32_t - binding::SomeipHeaderGen::HEADER_SIZE) + 1.
///  5. Call GetSample on testSubscriber.
///
/// **Expected Result**
///  1. The GetSample call returns the error SubscriberType::GetSampleReturnCode::kSomeIpHeaderBroken.
///  2. The GetSample call returns the error SubscriberType::GetSampleReturnCode::kSerializerError.
///
/// @endverbatim
/// @ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(EventSubscriberSerialized_UT, GetSample_InvalidSomeIpHeader)
{
    uint32_t e2eHeaderSize          = 8;
    const uint32_t someIpHeaderSize = 8;

    UniquePtr<Mock_IE2EChecker> uniqueE2eChecker{new Mock_IE2EChecker{}};
    EXPECT_CALL(*uniqueE2eChecker, setOffset(someIpHeaderSize)).Times(1);

    SubscriberType testSubscriberSomeIp{contextSomeIp,
                                        eventCfgSomeIp,
                                        UniquePtr<Mock_IDeserializer<SampleType>>{new Mock_IDeserializer<SampleType>{}},
                                        std::move(uniqueE2eChecker)};
    auto& e2eChecker = static_cast<Mock_IE2EChecker&>(*testSubscriberSomeIp.checker_);

    subscribe(testSubscriberSomeIp, 1);
    EXPECT_CALL(testSubscriberSomeIp.subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    uint32_t dataSize = e2eHeaderSize + someIpHeaderSize + static_cast<uint32_t>(sizeof(SampleType));
    serializedSample->resize(dataSize);

    EXPECT_CALL(testSubscriberSomeIp.objectStorage_, getUsed).WillRepeatedly(Return(0));
    EXPECT_CALL(testSubscriberSomeIp.subscriber_, tryReceive(_))
        .WillRepeatedly([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(e2eChecker, check(&receiveBuffer[binding::SerializedSample::GetHeaderSize()], dataSize, nullptr, 0))
        .WillRepeatedly(Return(e2eResult{E2EProfileCheckStatus::kOk, E2ESMState::kValid}));

    // Deserialized will not be called
    EXPECT_CALL(static_cast<Mock_IDeserializer<SampleType>&>(*testSubscriberSomeIp.deserializer_), deserialize).Times(0);

    // First Check
    EXPECT_CALL(e2eChecker, getE2EHeaderLength).WillOnce(Return(e2eHeaderSize));
    EXPECT_CALL(::com::binding::Mock_SomeipHeaderGen::getInstance(),
                checkHeader(&receiveBuffer[binding::SerializedSample::GetHeaderSize()], dataSize, _))
        .WillOnce(Return(false));

    auto sample = testSubscriberSomeIp.GetSample(true);
    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kSomeIpHeaderBroken);

    // Secondary Check
    e2eHeaderSize = std::numeric_limits<uint32_t>::max() - binding::SomeipHeaderGen::HEADER_SIZE + 1;
    EXPECT_CALL(e2eChecker, getE2EHeaderLength).WillOnce(Return(e2eHeaderSize));

    // Deserialized will not be called
    EXPECT_CALL(static_cast<Mock_IDeserializer<SampleType>&>(*testSubscriberSomeIp.deserializer_), deserialize).Times(0);

    sample = testSubscriberSomeIp.GetSample(true);
    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kSerializerError);
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
