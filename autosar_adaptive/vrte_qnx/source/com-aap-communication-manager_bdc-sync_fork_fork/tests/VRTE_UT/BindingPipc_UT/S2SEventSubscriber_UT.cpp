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

// Common config
#include "Configs.hpp"

// COM Mockins
#include "mockins/com/s2s/s2s_translation.hpp"
#include "mockins/com/s2s/s2s_utils.hpp"

// COM Mocks
#include "mocks/com/e2e/Mock_IE2EChecker.hpp"
#include "mocks/com/serializer/Mock_IS2SDeserializer.hpp"
#include "stubs/com/utils/ObjectStorage.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

// Unit Under Test
#define private public
#define protected public
#include "binding_pipc/S2SEventSubscriber.hpp"
#undef protected
#undef private

#include "MockFunctionWrapper.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace binding_pipc
{
namespace testing
{
using namespace ::testing;
using namespace ::com::s2s;
using namespace ::com::s2s::testing;
using namespace ::com::e2e::testing;
using namespace COMCLIENTFlatBuffer;

/// @defgroup S2SEventSubscriber_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: S2SEventSubscriber_UT
///     :id: TS_UT_S2SEventSubscriber
///     :status: accepted
///     :tests: SWS_CM_EXT_00141_1, SWS_CM_EXT_00706_1,
///             PRS_E2E_EXT_00319_00001
///     :tags: test_req_based
///
///     **Test Scope**
///
///         These unit test cases verify the functionalities of the
///         S2SEventSubscriber class.
///
///     **Test Design**
///
///         Check the creation of a new S2SEventSubscriber instance with
///         maximum 10 32 bit wide unsigned integer samples and call various
///         member functions.
///
///     .. doxygengroup:: S2SEventSubscriber_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class S2SEventSubscriber_UT : public ::testing::Test
{
public:
    using ComErrc               = ara::com::ComErrc;
    using E2EProfileCheckStatus = ara::com::e2e::ProfileCheckStatus;
    using E2ESMState            = ara::com::e2e::SMState;
    using e2eResult             = com::e2e::InternalResult;
    using SampleType            = uint32_t;
    using SubscriberPublicState = pipc::pub_sub::SubscriberPublicState;
    using SubscriberType        = S2SEventSubscriber<10, SampleType>;
    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    virtual void SetUp() override
    {
        commonExpects();
        serializedSample_ = new (receiveBuffer_) binding::SerializedSample();

        deserializerIntf_.reset(new Mock_IS2SDeserializer<SampleType>());
        mock::MockS2STranslation = &s2sTranslation;
    }

    virtual void TearDown() override
    {
        Mock::VerifyAndClearExpectations(&s2sTranslation);
    }

    /** \brief Utility function to initialize the test subscriber */
    void initializeTestSubscriber(uint32_t pduLength                                  = 0,
                                  std::vector<ISignalConfig> iSignalConfigs           = {},
                                  bool isConfigurationValid                           = true,
                                  std::vector<com::s2s::S2SE2ECheckerConfig> checkers = {})
    {
        EXPECT_CALL(s2sTranslation, getByteSignalSize).Times(static_cast<int>(iSignalConfigs.size()));
        S2SEventConfig s2sConfig{pduLength, 0, iSignalConfigs, isConfigurationValid};
        testSubscriber_.reset(new SubscriberType(contextSomeIp,
                                                 eventCfgSomeIp,
                                                 std::move(deserializerIntf_),
                                                 std::move(s2sConfig),
                                                 std::move(checkers)));
    }

    /** \brief Utility function to perform subscription */
    void subscribe(size_t maxSampleCount)
    {
        EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionMaxSampleCount).WillOnce(Return(maxSampleCount));
        EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionState)
            .WillOnce(Return(SubscriberPublicState::kNotSubscribed));
        EXPECT_CALL(testSubscriber_->subscriber_, subscribe).Times(1);

        auto subscribe = testSubscriber_->Subscribe(maxSampleCount);
        ASSERT_TRUE(subscribe.HasValue());
    }

    /** \brief Return the mock deserializer contained in testSubscriber_. */
    Mock_IS2SDeserializer<SampleType>* getDeserializer()
    {
        return static_cast<Mock_IS2SDeserializer<SampleType>*>(testSubscriber_->deserializer_.get());
    }

    /** \brief Return a Loan Ptr used in ObjectStorage getLoanedPtr mock function. */
    pipc::loan::LoanedSamplePtr<SampleType> getObjectStorageLoanPtr()
    {
        pipc::loan::LoanedSamplePtr<SampleType>::deleter_type deleter{&S2SEventSubscriber_UT::ResetLoanedObject,
                                                                      this,
                                                                      0};
        return pipc::loan::LoanedSamplePtr<SampleType>{objectStorageBuffer_, deleter};
    }

    /** \brief Return a Loan Ptr used in tryReceive mock function. */
    pipc::loan::LoanedSamplePtr<const binding::SerializedSample> getReceivePtr()
    {
        pipc::loan::LoanedSamplePtr<const binding::SerializedSample>::deleter_type
            deleter{&S2SEventSubscriber_UT::ResetLoanedObject, this, 0};
        return pipc::loan::LoanedSamplePtr<const binding::SerializedSample>{serializedSample_, deleter};
    }

    /** \brief Loan Ptr deleter. */
    static void ResetLoanedObject(S2SEventSubscriber_UT*, pipc::loan::LoanId)
    {
    }

    /** \brief Mock s2s translation. */
    mock::Mock_S2S_Translation s2sTranslation;
    /** \brief Mock s2s deserializer. */
    UniquePtr<Mock_IS2SDeserializer<uint32_t>> deserializerIntf_;
    /** \brief Test subscriber. */
    UniquePtr<SubscriberType> testSubscriber_;
    /** \brief Memory buffer used by the serializedSample_. */
    uint8_t receiveBuffer_[128];
    /** \brief Memory buffer used by the ObjectStorage Loan Ptr. */
    SampleType objectStorageBuffer_[1];
    /** \brief Serializd Sample returned by tryReceive. */
    binding::SerializedSample* serializedSample_;
};

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Subscribe returns an error if its requested to store more samples than possible**
///
/// **Test Steps**
///  1. Call Subscribe with a higher value than possible.
///
/// **Expected Result**
///  The Subscribe call returns ComErrc::kMaxSampleCountNotRealizable.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00141_1]}
TEST_F(S2SEventSubscriber_UT, SubscribeWithMoreSamples)
{
    initializeTestSubscriber();
    auto subscribe = testSubscriber_->Subscribe(12);
    ASSERT_FALSE(subscribe.HasValue());
    ASSERT_EQ(subscribe.Error(), ComErrc::kMaxSampleCountNotRealizable);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Subscribe returns an error if the s2s configuration is invalid**
///
/// **Test Steps**
///  1. Call Subscribe with an invalid configuration.
///
/// **Expected Result**
///  The Subscribe call returns ComErrc::kCommunicationStackError.
///
/// @endverbatim
TEST_F(S2SEventSubscriber_UT, SubscribeWithInvalidConfiguration)
{
    initializeTestSubscriber(0, {}, false);
    auto subscribe = testSubscriber_->Subscribe(1);
    ASSERT_FALSE(subscribe.HasValue());
    ASSERT_EQ(subscribe.Error(), ComErrc::kCommunicationStackError);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Subscribe returns no error in good case**
///
/// **Test Steps**
///  1. Call Subscribe with a valid configuration.
///
/// **Expected Result**
///  The Subscribe call succeeds.
///
/// @endverbatim
TEST_F(S2SEventSubscriber_UT, Subscribe)
{
    initializeTestSubscriber();
    subscribe(1);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetFreeSampleCount works as expected**
///
/// **Test Steps**
///  1. Check the initial free sample count (when the object storage contains no samples).
///  2. Check the free sample count when the object storage contains two samples.
///  3. Check the free sample count when the value returned by getUsed() is greater than the value returned by
///     getSubscriptionMaxSampleCount().
///
/// **Expected Result**
///  1. The initial free sample count is equal to 10.
///  2. The free sample count with two samples is equal to 8.
///  3. The free sample count is equal to 0.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00706_1]}
TEST_F(S2SEventSubscriber_UT, GetFreeSampleCount)
{
    initializeTestSubscriber();
    subscribe(10);
    EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(10));

    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillRepeatedly(Return(0));
    EXPECT_EQ(testSubscriber_->GetFreeSampleCount(), 10);

    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillRepeatedly(Return(2));
    EXPECT_EQ(testSubscriber_->GetFreeSampleCount(), 8);

    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillRepeatedly(Return(11));
    EXPECT_EQ(testSubscriber_->GetFreeSampleCount(), 0);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the Ok scenario of GetSample with no E2E configuration and a single signal configuration**
///
/// **Test Steps**
///  1. Initialize the subscriber with a single signal configuration.
///  2. Call Subscribe with a valid configuration and a maximum sample count of
///     1.
///  3. Mock the object storage to return 0 objects.
///  4. Mock the subscriber's tryReceive() to return a pointer to 4 bytes.
///  5. Mock the deserializer to succeed and return a sample with value 1234.
///  6. Call GetSample() with isFirstCall set to true.
///
/// **Expected Result**
///  1. The GetSample() call returned the value 1234 and the profile check
///     status kCheckDisabled.
///  2. The subscriber's e2e state is kStateMDisabled.
///
/// @endverbatim
TEST_F(S2SEventSubscriber_UT, GetSample)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"config1", 2, 3, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config1);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);
    EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(testSubscriber_->objectStorage_, getLoanedPtr).WillOnce([&]() { return getObjectStorageLoanPtr(); });

    EXPECT_CALL(s2sTranslation, getISignalDataFromPdu(&receiveBuffer_[binding::SerializedSample::GetHeaderSize()], _, _))
        .WillOnce([&](const uint8_t*, std::vector<uint8_t>&, const ISignalConfig& config) {
            EXPECT_EQ(config.iSignalName, config1.iSignalName);
            return true;
        });
    EXPECT_CALL(*getDeserializer(), SetISignalData(_, objectStorageBuffer_, "config1", 3))
        .WillOnce([&](const std::vector<uint8_t>&, SampleType* sample, const std::string&, const uint32_t) {
            *sample = 1234;
            return true;
        });

    auto sample = testSubscriber_->GetSample(true);
    ASSERT_TRUE(sample.HasValue());
    ASSERT_EQ(*(sample.Value().Get()), 1234);
    ASSERT_EQ(sample.Value().GetProfileCheckStatus(), E2EProfileCheckStatus::kCheckDisabled);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kStateMDisabled);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the Ok scenario of GetSample with no E2E configuration and multiple signal configurations**
///
/// **Test Steps**
///  1. Initialize the subscriber with 3 signal configurations.
///  2. Call Subscribe with a valid configuration and a maximum sample count of
///     1.
///  3. Mock the object storage to return 0 objects.
///  4. Mock the subscriber's tryReceive() to return a pointer to 4 bytes.
///  5. Call GetSample() with isFirstCall set to true.
///
/// **Expected Result**
///  1. The GetSample() call returned a value and the profile check
///     status kCheckDisabled.
///  2. The deserializer was called with all 3 signal configurations.
///  3. The subscriber's e2e state is kStateMDisabled.
///
/// @endverbatim
TEST_F(S2SEventSubscriber_UT, GetSampleMultiSignals)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"SignalA1", 12, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config1);
    ISignalConfig config2 = {"SignalA2", 13, 2, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config2);
    ISignalConfig config3 = {"SignalB1", 27, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config3);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);
    EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(testSubscriber_->objectStorage_, getLoanedPtr).WillOnce([&]() { return getObjectStorageLoanPtr(); });

    EXPECT_CALL(s2sTranslation, getISignalDataFromPdu(&receiveBuffer_[binding::SerializedSample::GetHeaderSize()], _, _))
        .WillOnce([&](const uint8_t*, std::vector<uint8_t>&, const ISignalConfig& config) {
            EXPECT_EQ(config.iSignalName, config1.iSignalName);
            return true;
        })
        .WillOnce([&](const uint8_t*, std::vector<uint8_t>&, const ISignalConfig& config) {
            EXPECT_EQ(config.iSignalName, config2.iSignalName);
            return true;
        })
        .WillOnce([&](const uint8_t*, std::vector<uint8_t>&, const ISignalConfig& config) {
            EXPECT_EQ(config.iSignalName, config3.iSignalName);
            return true;
        });

    EXPECT_CALL(*getDeserializer(), SetISignalData(_, objectStorageBuffer_, _, _))
        .WillOnce(
            [&](const std::vector<uint8_t>&, SampleType*, const std::string& signalName, const uint32_t signalLenght) {
                EXPECT_EQ(signalName, config1.iSignalName);
                EXPECT_EQ(signalLenght, config1.length);
                return true;
            })
        .WillOnce(
            [&](const std::vector<uint8_t>&, SampleType*, const std::string& signalName, const uint32_t signalLenght) {
                EXPECT_EQ(signalName, config2.iSignalName);
                EXPECT_EQ(signalLenght, config2.length);
                return true;
            })
        .WillOnce(
            [&](const std::vector<uint8_t>&, SampleType*, const std::string& signalName, const uint32_t signalLenght) {
                EXPECT_EQ(signalName, config3.iSignalName);
                EXPECT_EQ(signalLenght, config3.length);
                return true;
            });

    auto sample = testSubscriber_->GetSample(true);
    ASSERT_TRUE(sample.HasValue());
    ASSERT_EQ(sample.Value().GetProfileCheckStatus(), E2EProfileCheckStatus::kCheckDisabled);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kStateMDisabled);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns an error in case there are no free samples**
///
/// **Test Steps**
///  1. Call Subscribe with a valid configuration and a maximum sample count of 1.
///  2. Mock the object storage to return 1 object.
///  3. Call GetSample() with isFirstCall set to true.
///
/// **Expected Result**
///  1. The GetSample() call returned a kMaxSamplesReached error.
///  2. The subscriber's e2e state is kNoData.
///
/// @endverbatim
TEST_F(S2SEventSubscriber_UT, GetSampleNoMoreStorage)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"config1", 2, 3, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config1);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);
    EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(1));

    auto sample = testSubscriber_->GetSample(true);

    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kMaxSamplesReached);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kNoData);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns error in case there is nothing to receive**
///
/// **Test Steps**
///  1. Call Subscribe with a valid configuration and a maximum sample count of
///     1.
///  2. Mock the object storage to return 0 objects.
///  3. Mock the subscriber's tryReceive() to return false.
///  4. Call GetSample() with isFirstCall set to true.
///
/// **Expected Result**
///  1. The GetSample() call returned a kNoSample error.
///  2. The subscriber's e2e state is kNoData.
///
/// @endverbatim
TEST_F(S2SEventSubscriber_UT, GetSampleNoMoreSamples)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"config1", 2, 3, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config1);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);
    EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_)).WillOnce(Return(false));

    auto sample = testSubscriber_->GetSample(true);

    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kNoSample);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kNoData);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns error in case the length of the
/// received sample does not match the s2s configuration length**
///
/// **Test Steps**
///  1. Call Subscribe with a valid configuration and a maximum sample count of
///     1.
///  2. Mock the object storage to return 0 objects.
///  3. Mock the subscriber's tryReceive() to return true and a pointer to 5
///     data bytes.
///  4. Call GetSample() with isFirstCall set to true.
///
/// **Expected Result**
///  1. The GetSample() call returned a kIpcTransportError error.
///  2. The subscriber's e2e state is kNoData.
///
/// @endverbatim
TEST_F(S2SEventSubscriber_UT, GetSampleIncorrectSampleSize)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"config1", 2, 3, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config1);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);
    EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    serializedSample_->resize(5);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    auto sample = testSubscriber_->GetSample(true);

    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kIpcTransportError);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kNoData);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns error in case GetISignalDataFromPdu fails**
///
/// **Test Steps**
///  1. Call Subscribe with a valid configuration and a maximum sample count of
///     1.
///  2. Mock the object storage to return 0 objects.
///  3. Mock the subscriber's tryReceive() to return true and a pointer to 4
///     data bytes.
///  4. Mock getISignalDataFromPdu() to return false.
///  5. Call GetSample() with isFirstCall set to true.
///
/// **Expected Result**
///  1. The GetSample() call returned a kSerializerError error.
///  2. The subscriber's e2e state is kNoData.
///
/// @endverbatim
TEST_F(S2SEventSubscriber_UT, GetSampleGetISignalDataFromPduFail)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"config1", 2, 3, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config1);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);
    EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(testSubscriber_->objectStorage_, getLoanedPtr).WillOnce([&]() { return getObjectStorageLoanPtr(); });

    EXPECT_CALL(s2sTranslation, getISignalDataFromPdu(&receiveBuffer_[binding::SerializedSample::GetHeaderSize()], _, _))
        .WillOnce([&](const uint8_t*, std::vector<uint8_t>&, const ISignalConfig& config) {
            EXPECT_EQ(config.iSignalName, config1.iSignalName);
            return false;
        });

    EXPECT_CALL(*getDeserializer(), SetISignalData(_, _, _, _)).Times(0);

    auto sample = testSubscriber_->GetSample(true);

    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kSerializerError);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kStateMDisabled);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns error in case SetISignalData fails**
///
/// **Test Steps**
///  1. Call Subscribe with a valid configuration and a maximum sample count of
///     1.
///  2. Mock the object storage to return 0 objects.
///  3. Mock the subscriber's tryReceive() to return true and a pointer to 4
///     data bytes.
///  4. Mock getISignalDataFromPdu() to return true.
///  5. Mock the deserializer's SetISignalData() to return false.
///  6. Call GetSample() with isFirstCall set to true.
///
/// **Expected Result**
///  1. The GetSample() call returned a kSerializerError error.
///  2. The subscriber's e2e state is kStateMDisabled.
///
/// @endverbatim
TEST_F(S2SEventSubscriber_UT, GetSampleSetISignalDataFail)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"config1", 2, 3, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config1);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);
    EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(testSubscriber_->objectStorage_, getLoanedPtr).WillOnce([&]() { return getObjectStorageLoanPtr(); });

    EXPECT_CALL(s2sTranslation, getISignalDataFromPdu(&receiveBuffer_[binding::SerializedSample::GetHeaderSize()], _, _))
        .WillOnce([&](const uint8_t*, std::vector<uint8_t>&, const ISignalConfig& config) {
            EXPECT_EQ(config.iSignalName, config1.iSignalName);
            return true;
        });

    EXPECT_CALL(*getDeserializer(), SetISignalData(_, _, _, _))
        .WillOnce(
            [&](const std::vector<uint8_t>&, SampleType*, const std::string& signalName, const uint32_t signalLenght) {
                EXPECT_EQ(signalName, config1.iSignalName);
                EXPECT_EQ(signalLenght, config1.length);
                return false;
            });

    auto sample = testSubscriber_->GetSample(true);

    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kSerializerError);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kStateMDisabled);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns an error in case there is nothing
/// to receive with E2E configuration - first call**
///
/// **Test Steps**
///  1. Initialize the subscriber with 3 signal configurations and 2 e2e
///     checkers that will return repeatedly report errors.
///  2. Call Subscribe with a valid configuration and a maximum sample count of
///     1.
///  3. Mock the object storage to return 0 objects.
///  4. Mock the subscriber's tryReceive() to return false.
///  5. Call GetSample() with isFirstCall set to true.
///
/// **Expected Result**
///  1. The GetSample() call returned a kNoSample error.
///  2. The subscriber's e2e state is kInvalid.
///  3. The e2e checkers were called once.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(S2SEventSubscriber_UT, GetSampleNoMoreSamplesWithE2EFirstCall)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"SignalA1", 12, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config1);
    ISignalConfig config2 = {"SignalA2", 13, 2, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config2);
    ISignalConfig config3 = {"SignalB1", 27, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config3);

    e2eResult result{com::e2e::InternalProfileCheckStatus::kError, ara::com::e2e::SMState::kInvalid};
    ara::com::UniquePtr<com::e2e::testing::Mock_IE2EChecker> e2eChecker1{new com::e2e::testing::Mock_IE2EChecker{}};
    ara::com::UniquePtr<com::e2e::testing::Mock_IE2EChecker> e2eChecker2{new com::e2e::testing::Mock_IE2EChecker{}};
    EXPECT_CALL(*e2eChecker1.get(), check(nullptr, 0, nullptr, 0)).Times(1).WillRepeatedly(Return(result));
    EXPECT_CALL(*e2eChecker2.get(), check(nullptr, 0, nullptr, 0)).Times(1).WillRepeatedly(Return(result));

    std::vector<com::s2s::S2SE2ECheckerConfig> e2eCheckers;
    com::s2s::S2SE2ECheckerConfig iChecker1 = {12, 1, std::move(e2eChecker1)};
    e2eCheckers.push_back(std::move(iChecker1));
    com::s2s::S2SE2ECheckerConfig iChecker2 = {27, 1, std::move(e2eChecker2)};
    e2eCheckers.push_back(std::move(iChecker2));

    initializeTestSubscriber(4, iSignalConfigs, true, std::move(e2eCheckers));
    subscribe(1);
    EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_)).WillOnce(Return(false));

    auto sample = testSubscriber_->GetSample(true);

    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kNoSample);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kInvalid);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns error in case there is nothing to
/// receive with E2E configuration - not first call**
///
/// **Test Steps**
///  1. Initialize the subscriber with 3 signal configurations and 2 e2e
///     checkers.
///  2. Call Subscribe with a valid configuration and a maximum sample count of
///     1.
///  3. Mock the object storage to return 0 objects.
///  4. Mock the subscriber's tryReceive() to return false.
///  5. Call GetSample() with isFirstCall set to false.
///
/// **Expected Result**
///  1. The GetSample() call returned a kNoSample error.
///  2. The subscriber's e2e state is kNoData.
///  3. The e2e checkers were never called.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(S2SEventSubscriber_UT, GetSampleNoMoreSamplesWithE2ENotFirstCall)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"SignalA1", 12, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config1);
    ISignalConfig config2 = {"SignalA2", 13, 2, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config2);
    ISignalConfig config3 = {"SignalB1", 27, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config3);

    ara::com::UniquePtr<com::e2e::testing::Mock_IE2EChecker> e2eChecker1{new com::e2e::testing::Mock_IE2EChecker{}};
    ara::com::UniquePtr<com::e2e::testing::Mock_IE2EChecker> e2eChecker2{new com::e2e::testing::Mock_IE2EChecker{}};
    EXPECT_CALL(*e2eChecker1.get(), check(nullptr, 0, nullptr, 0)).Times(0);
    EXPECT_CALL(*e2eChecker2.get(), check(nullptr, 0, nullptr, 0)).Times(0);

    std::vector<com::s2s::S2SE2ECheckerConfig> e2eCheckers;
    com::s2s::S2SE2ECheckerConfig iChecker1 = {12, 1, std::move(e2eChecker1)};
    e2eCheckers.push_back(std::move(iChecker1));
    com::s2s::S2SE2ECheckerConfig iChecker2 = {27, 1, std::move(e2eChecker2)};
    e2eCheckers.push_back(std::move(iChecker2));

    initializeTestSubscriber(4, iSignalConfigs, true, std::move(e2eCheckers));
    subscribe(1);
    EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_)).WillOnce(Return(false));

    auto sample = testSubscriber_->GetSample(false);

    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kNoSample);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kNoData);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the Ok scenario of GetSample with E2E configuration**
///
/// **Test Steps**
///  1. Initialize the subscriber with 3 signal configurations and 2 e2e
///     checkers returning repeatedly success.
///  2. Call Subscribe with a valid configuration and a maximum sample count of
///     1.
///  3. Mock the object storage to return 0 objects.
///  4. Mock the subscriber's tryReceive() to return true and a pointer to 4
///     data bytes.
///  5. Mock the deserializer to return true.
///  6. Call GetSample() with isFirstCall set to true.
///
/// **Expected Result**
///  1. The GetSample() call returned a value and the profile check
///     status kOk.
///  2. The subscriber's e2e state is kValid.
///  3. The e2e checkers were called once.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(S2SEventSubscriber_UT, GetSampleMultiSignalsWithE2EOk)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"SignalA1", 12, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config1);
    ISignalConfig config2 = {"SignalA2", 13, 2, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config2);
    ISignalConfig config3 = {"SignalB1", 27, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config3);

    e2eResult result{com::e2e::InternalProfileCheckStatus::kOk, ara::com::e2e::SMState::kValid};
    ara::com::UniquePtr<com::e2e::testing::Mock_IE2EChecker> e2eChecker1{new com::e2e::testing::Mock_IE2EChecker{}};
    ara::com::UniquePtr<com::e2e::testing::Mock_IE2EChecker> e2eChecker2{new com::e2e::testing::Mock_IE2EChecker{}};
    EXPECT_CALL(*e2eChecker1.get(), check(_, _, _, _)).Times(1).WillRepeatedly(Return(result));
    EXPECT_CALL(*e2eChecker2.get(), check(_, _, _, _)).Times(1).WillRepeatedly(Return(result));

    std::vector<com::s2s::S2SE2ECheckerConfig> e2eCheckers;
    com::s2s::S2SE2ECheckerConfig iChecker1 = {12, 1, std::move(e2eChecker1)};
    e2eCheckers.push_back(std::move(iChecker1));
    com::s2s::S2SE2ECheckerConfig iChecker2 = {27, 1, std::move(e2eChecker2)};
    e2eCheckers.push_back(std::move(iChecker2));

    initializeTestSubscriber(4, iSignalConfigs, true, std::move(e2eCheckers));
    subscribe(1);
    EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(testSubscriber_->objectStorage_, getLoanedPtr).WillOnce([&]() { return getObjectStorageLoanPtr(); });

    EXPECT_CALL(s2sTranslation, getISignalDataFromPdu(&receiveBuffer_[binding::SerializedSample::GetHeaderSize()], _, _))
        .WillOnce([&](const uint8_t*, std::vector<uint8_t>&, const ISignalConfig& config) {
            EXPECT_EQ(config.iSignalName, config1.iSignalName);
            return true;
        })
        .WillOnce([&](const uint8_t*, std::vector<uint8_t>&, const ISignalConfig& config) {
            EXPECT_EQ(config.iSignalName, config2.iSignalName);
            return true;
        })
        .WillOnce([&](const uint8_t*, std::vector<uint8_t>&, const ISignalConfig& config) {
            EXPECT_EQ(config.iSignalName, config3.iSignalName);
            return true;
        });

    EXPECT_CALL(*getDeserializer(), SetISignalData(_, objectStorageBuffer_, _, _))
        .WillOnce(
            [&](const std::vector<uint8_t>&, SampleType*, const std::string& signalName, const uint32_t signalLenght) {
                EXPECT_EQ(signalName, config1.iSignalName);
                EXPECT_EQ(signalLenght, config1.length);
                return true;
            })
        .WillOnce(
            [&](const std::vector<uint8_t>&, SampleType*, const std::string& signalName, const uint32_t signalLenght) {
                EXPECT_EQ(signalName, config2.iSignalName);
                EXPECT_EQ(signalLenght, config2.length);
                return true;
            })
        .WillOnce(
            [&](const std::vector<uint8_t>&, SampleType*, const std::string& signalName, const uint32_t signalLenght) {
                EXPECT_EQ(signalName, config3.iSignalName);
                EXPECT_EQ(signalLenght, config3.length);
                return true;
            });

    auto sample = testSubscriber_->GetSample(true);
    ASSERT_TRUE(sample.HasValue());

    ASSERT_EQ(sample.Value().GetProfileCheckStatus(), ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kValid);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns empty sample in case of e2e error**
///
/// **Test Steps**
///  1. Initialize the subscriber with 3 signal configurations and 3 e2e
///     checkers where the first 2 will repeatedly fail and the last one
///     succeed.
///  2. Call Subscribe with a valid configuration and a maximum sample count of
///     1.
///  3. Mock the object storage to return 0 objects.
///  4. Mock the subscriber's tryReceive() to return true and a pointer to 4
///     data bytes.
///  5. Call GetSample() with isFirstCall set to true.
///
/// **Expected Result**
///  1. The GetSample() call returned a value and the profile check
///     status kError.
///  2. The subscriber's e2e state is kValid.
///  3. The e2e checkers were called once.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(S2SEventSubscriber_UT, GetSampleMultiSignalsWithE2EFail)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"SignalA1", 12, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config1);
    ISignalConfig config2 = {"SignalA2", 13, 2, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config2);
    ISignalConfig config3 = {"SignalB1", 27, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config3);

    e2eResult resultFail{com::e2e::InternalProfileCheckStatus::kError, ara::com::e2e::SMState::kValid};
    e2eResult resultOk{com::e2e::InternalProfileCheckStatus::kOk, ara::com::e2e::SMState::kValid};
    ara::com::UniquePtr<com::e2e::testing::Mock_IE2EChecker> e2eChecker1{new com::e2e::testing::Mock_IE2EChecker{}};
    ara::com::UniquePtr<com::e2e::testing::Mock_IE2EChecker> e2eChecker2{new com::e2e::testing::Mock_IE2EChecker{}};
    ara::com::UniquePtr<com::e2e::testing::Mock_IE2EChecker> e2eChecker3{new com::e2e::testing::Mock_IE2EChecker{}};
    EXPECT_CALL(*e2eChecker1.get(), check(_, _, _, _)).Times(1).WillRepeatedly(Return(resultFail));
    EXPECT_CALL(*e2eChecker2.get(), check(_, _, _, _)).Times(1).WillRepeatedly(Return(resultFail));
    EXPECT_CALL(*e2eChecker3.get(), check(_, _, _, _)).Times(1).WillRepeatedly(Return(resultOk));

    std::vector<com::s2s::S2SE2ECheckerConfig> e2eCheckers;
    com::s2s::S2SE2ECheckerConfig iChecker1 = {12, 1, std::move(e2eChecker1)};
    e2eCheckers.push_back(std::move(iChecker1));
    com::s2s::S2SE2ECheckerConfig iChecker2 = {27, 1, std::move(e2eChecker2)};
    e2eCheckers.push_back(std::move(iChecker2));
    com::s2s::S2SE2ECheckerConfig iChecker3 = {27, 1, std::move(e2eChecker3)};
    e2eCheckers.push_back(std::move(iChecker3));

    initializeTestSubscriber(4, iSignalConfigs, true, std::move(e2eCheckers));
    subscribe(1);
    EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(testSubscriber_->objectStorage_, getLoanedPtr).Times(0);

    auto sample = testSubscriber_->GetSample(true);
    ASSERT_TRUE(sample.HasValue());
    ASSERT_EQ(sample.Value().GetProfileCheckStatus(), E2EProfileCheckStatus::kError);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kValid);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSample returns error in case the value of sample size is greater than the maximum value
/// of uint32_t**
///
/// **Test Steps**
///  1. Call Subscribe with a valid configuration and a maximum sample count of 1.
///  2. Mock the object storage to return 0 objects.
///  3. Mock the subscriber's tryReceive() to return true and a pointer to maximum value of uint32_t data bytes.
///  4. Call GetSample() with isFirstCall set to true.
///
/// **Expected Result**
///  1. The GetSample() call returned a kSerializerError error.
///
/// @endverbatim
TEST_F(S2SEventSubscriber_UT, GetSampleSampleSizeFail)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"config1", 2, 3, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    iSignalConfigs.push_back(config1);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);
    EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    // Set the sample size to be greater than the maximum value of uint32_t
    size_t sampleSize = static_cast<size_t>(std::numeric_limits<uint32_t>::max()) + 1;
    serializedSample_->resize(sampleSize);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    auto sample = testSubscriber_->GetSample(true);

    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kSerializerError);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that a registered receiver is called when new data is available**
///
/// **Test Steps**
///  1. Initialize the subscriber without signal configurations.
///  2. Register a mock function via SetReceiveHandler().
///  3. Mock the subscriber's getAppLayer() to return a reference to a
///     LoanSubscriberPtpLayer with one item in its mailbox.
///  4. Call registeredCallback() of the dispatcher.
///
/// **Expected Result**
///  1. The dispatcher's start() is called once.
///  2. The mocked receive handler is called once.
///
/// @endverbatim
TEST_F(S2SEventSubscriber_UT, RegisteredReceiverCalledOnNewData)
{
    initializeTestSubscriber();

    EXPECT_CALL(testSubscriber_->dispatcher_, start()).Times(1);

    MockFunctionWrapper<void()> receiveCbk;
    testSubscriber_->SetReceiveHandler(receiveCbk.asCommand());

    pipc::pub_sub::LoanSubscriberPtpLayer loanSubscriberPtpLayer{};
    ASSERT_EQ(loanSubscriberPtpLayer.getMailbox().try_emplace(), pipc::ReturnCode::kOk);

    EXPECT_CALL(testSubscriber_->subscriber_, getAppLayer()).WillOnce(ReturnRef(loanSubscriberPtpLayer));
    EXPECT_CALL(receiveCbk, Call()).Times(1);
    testSubscriber_->dispatcher_.registeredCallback();
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
