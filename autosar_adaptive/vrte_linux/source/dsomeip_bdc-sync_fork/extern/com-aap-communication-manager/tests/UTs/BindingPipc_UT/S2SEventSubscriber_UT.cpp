/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC Mockins
#include "mockins/com/utils/CallbackDispatcher.hpp"
#include "mockins/pipc/pub_sub/LoanSubscriber.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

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

/// @defgroup S2SEventSubscriber_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: S2SEventSubscriber_UT
///     :id: TS_UT_S2SEventSubscriber
///     :status: accepted
///     :tests: SWS_CM_00141, SWS_CM_00706
///
///         **Test Design**
///
///            Unit tests for S2SEventSubscriber.
///
///         .. doxygengroup:: S2SEventSubscriber_UT_Test_Cases
///             :project: VRTE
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
        serializedSample_ = new (receiveBuffer_) binding::SerializedSample();

        deserializerIntf_.reset(new Mock_IS2SDeserializer<SampleType>());
        mockedGetISignalDataFromPdu_
            = std::make_unique<MockFunction<bool(const uint8_t*, std::vector<uint8_t>&, const ISignalConfig&)>>();
    }

    virtual void TearDown() override
    {
        Mock::VerifyAndClearExpectations(&mockedGetISignalDataFromPdu_);
    }

    /** \brief Utility function to initialize the test subscriber */
    void initializeTestSubscriber(uint32_t pduLength                                  = 0,
                                  std::vector<ISignalConfig> iSignalConfigs           = {},
                                  bool isConfigurationValid                           = true,
                                  std::vector<com::s2s::S2SE2ECheckerConfig> checkers = {})
    {
        S2SEventConfig s2sConfig{pduLength, 0, iSignalConfigs, isConfigurationValid};
        config::someip::DeploymentContext contextSoIp{"testServiceSOIP", 4, 0x4, 1};
        com::config::someip::Event eventCfg{"event1", 1, 1024, false, ara::com::TransportLayerProtocolEnum::UDP, 1392};
        testSubscriber_.reset(new SubscriberType(contextSoIp,
                                                 eventCfg,
                                                 std::move(deserializerIntf_),
                                                 std::move(s2sConfig),
                                                 std::move(checkers)));
    }

    /** \brief Utility function to perform subscription */
    void subscribe(size_t maxSampleCount)
    {
        EXPECT_CALL(testSubscriber_->subscriber_, getMailboxMaxSize).WillOnce(Return(16));
        EXPECT_CALL(testSubscriber_->subscriber_, getSubscriptionState)
            .WillOnce(Return(SubscriberPublicState::kNotSubscribed));
        EXPECT_CALL(testSubscriber_->subscriber_, subscribe).Times(1);

        testSubscriber_->Subscribe(maxSampleCount);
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
TEST_F(S2SEventSubscriber_UT, SubscribeWithMoreSamples)
{
    initializeTestSubscriber();
    auto subscribe = testSubscriber_->Subscribe(12);
    ASSERT_FALSE(subscribe.HasValue());
    ASSERT_EQ(subscribe.Error(), ComErrc::kMaxSampleCountNotRealizable);
}

/**
 * @test Check that Subscribe returns error if the s2s configuration is invalid.
 *
 */
TEST_F(S2SEventSubscriber_UT, SubscribeWithInvalidConfiguration)
{
    initializeTestSubscriber(0, {}, false);
    auto subscribe = testSubscriber_->Subscribe(1);
    ASSERT_FALSE(subscribe.HasValue());
    ASSERT_EQ(subscribe.Error(), ComErrc::kCommunicationStackError);
}

/**
 * @test Check Subscribe ok.
 *
 */
TEST_F(S2SEventSubscriber_UT, Subscribe)
{
    initializeTestSubscriber();
    subscribe(1);
}

/// @addtogroup S2SEventSubscriber_UT_Test_Cases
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
TEST_F(S2SEventSubscriber_UT, GetFreeSampleCount)
{
    initializeTestSubscriber();
    subscribe(10);

    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_EQ(testSubscriber_->GetFreeSampleCount(), 10);

    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(2));
    EXPECT_EQ(testSubscriber_->GetFreeSampleCount(), 8);
}

/**
 * @test Check the Ok scenario of GetSample with no E2E configuration.
 *
 */
TEST_F(S2SEventSubscriber_UT, GetSample)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"config1", 2, 3, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config1);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(testSubscriber_->objectStorage_, getLoanedPtr).WillOnce([&]() { return getObjectStorageLoanPtr(); });

    EXPECT_CALL(*mockedGetISignalDataFromPdu_, Call(&receiveBuffer_[binding::SerializedSample::GetHeaderSize()], _, _))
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

/**
 * @test Check the Ok scenario of GetSample with no E2E configuration.
 *
 */
TEST_F(S2SEventSubscriber_UT, GetSampleMultiSignals)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"SignalA1", 12, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config1);
    ISignalConfig config2 = {"SignalA2", 13, 2, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config2);
    ISignalConfig config3 = {"SignalB1", 27, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config3);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(testSubscriber_->objectStorage_, getLoanedPtr).WillOnce([&]() { return getObjectStorageLoanPtr(); });

    EXPECT_CALL(*mockedGetISignalDataFromPdu_, Call(&receiveBuffer_[binding::SerializedSample::GetHeaderSize()], _, _))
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

/**
 * @test Check that GetSample returns error in case there are no free samples.
 *
 */
TEST_F(S2SEventSubscriber_UT, GetSampleNoMoreStorage)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"config1", 2, 3, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config1);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(1));

    auto sample = testSubscriber_->GetSample(true);

    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kMaxSamplesReached);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kNoData);
}

/**
 * @test Check that GetSample returns error in case there is nothing to receive.
 *
 */
TEST_F(S2SEventSubscriber_UT, GetSampleNoMoreSamples)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"config1", 2, 3, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config1);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_)).WillOnce(Return(false));

    auto sample = testSubscriber_->GetSample(true);

    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kNoSample);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kNoData);
}

/**
 * @test Check that GetSample returns error in case the length of the received sample does not match the s2s
 * configuration length.
 *
 */
TEST_F(S2SEventSubscriber_UT, GetSampleIncorrectSampleSize)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"config1", 2, 3, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config1);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);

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

/**
 * @test Check that GetSample returns error in case GetISignalDataFromPdu fails.
 *
 */
TEST_F(S2SEventSubscriber_UT, GetSampleGetISignalDataFromPduFail)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"config1", 2, 3, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config1);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(testSubscriber_->objectStorage_, getLoanedPtr).WillOnce([&]() { return getObjectStorageLoanPtr(); });

    EXPECT_CALL(*mockedGetISignalDataFromPdu_, Call(&receiveBuffer_[binding::SerializedSample::GetHeaderSize()], _, _))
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

/**
 * @test Check that GetSample returns error in case SetISignalData fails.
 *
 */
TEST_F(S2SEventSubscriber_UT, GetSampleSetISignalDataFail)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"config1", 2, 3, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config1);

    initializeTestSubscriber(4, iSignalConfigs, true);
    subscribe(1);

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(testSubscriber_->objectStorage_, getLoanedPtr).WillOnce([&]() { return getObjectStorageLoanPtr(); });

    EXPECT_CALL(*mockedGetISignalDataFromPdu_, Call(&receiveBuffer_[binding::SerializedSample::GetHeaderSize()], _, _))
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

/**
 * @test Check that GetSample returns error in case there is nothing to receive with E2E configuration - first call.
 *
 */
TEST_F(S2SEventSubscriber_UT, GetSampleNoMoreSamplesWithE2EFirstCall)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"SignalA1", 12, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config1);
    ISignalConfig config2 = {"SignalA2", 13, 2, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config2);
    ISignalConfig config3 = {"SignalB1", 27, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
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

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_)).WillOnce(Return(false));

    auto sample = testSubscriber_->GetSample(true);

    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kNoSample);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kInvalid);
}

/**
 * @test Check that GetSample returns error in case there is nothing to receive with E2E configuration - not first call.
 *
 */
TEST_F(S2SEventSubscriber_UT, GetSampleNoMoreSamplesWithE2ENotFirstCall)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"SignalA1", 12, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config1);
    ISignalConfig config2 = {"SignalA2", 13, 2, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config2);
    ISignalConfig config3 = {"SignalB1", 27, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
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

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_)).WillOnce(Return(false));

    auto sample = testSubscriber_->GetSample(false);

    EXPECT_FALSE(sample.HasValue());
    EXPECT_EQ(sample.Error(), SubscriberType::GetSampleReturnCode::kNoSample);
    EXPECT_EQ(testSubscriber_->GetE2EStateMachineState(), E2ESMState::kNoData);
}

/**
 * @test Check the Ok scenario of GetSample with E2E configuration.
 *
 */
TEST_F(S2SEventSubscriber_UT, GetSampleMultiSignalsWithE2EOk)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"SignalA1", 12, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config1);
    ISignalConfig config2 = {"SignalA2", 13, 2, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config2);
    ISignalConfig config3 = {"SignalB1", 27, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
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

    serializedSample_->resize(4);
    EXPECT_CALL(testSubscriber_->objectStorage_, getUsed).WillOnce(Return(0));
    EXPECT_CALL(testSubscriber_->subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(testSubscriber_->objectStorage_, getLoanedPtr).WillOnce([&]() { return getObjectStorageLoanPtr(); });

    EXPECT_CALL(*mockedGetISignalDataFromPdu_, Call(&receiveBuffer_[binding::SerializedSample::GetHeaderSize()], _, _))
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

/**
 * @test Check that GetSample returns empty sample in case of e2e error.
 *
 */
TEST_F(S2SEventSubscriber_UT, GetSampleMultiSignalsWithE2EFail)
{
    std::vector<ISignalConfig> iSignalConfigs;
    ISignalConfig config1 = {"SignalA1", 12, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config1);
    ISignalConfig config2 = {"SignalA2", 13, 2, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config2);
    ISignalConfig config3 = {"SignalB1", 27, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    iSignalConfigs.push_back(config3);

    e2eResult resultFail{com::e2e::InternalProfileCheckStatus::kError, ara::com::e2e::SMState::kValid};
    e2eResult resultOk{com::e2e::InternalProfileCheckStatus::kOk, ara::com::e2e::SMState::kValid};
    ara::com::UniquePtr<com::e2e::testing::Mock_IE2EChecker> e2eChecker1{new com::e2e::testing::Mock_IE2EChecker{}};
    ara::com::UniquePtr<com::e2e::testing::Mock_IE2EChecker> e2eChecker2{new com::e2e::testing::Mock_IE2EChecker{}};
    EXPECT_CALL(*e2eChecker1.get(), check(_, _, _, _)).Times(1).WillRepeatedly(Return(resultFail));
    EXPECT_CALL(*e2eChecker2.get(), check(_, _, _, _)).Times(1).WillRepeatedly(Return(resultOk));

    std::vector<com::s2s::S2SE2ECheckerConfig> e2eCheckers;
    com::s2s::S2SE2ECheckerConfig iChecker1 = {12, 1, std::move(e2eChecker1)};
    e2eCheckers.push_back(std::move(iChecker1));
    com::s2s::S2SE2ECheckerConfig iChecker2 = {27, 1, std::move(e2eChecker2)};
    e2eCheckers.push_back(std::move(iChecker2));

    initializeTestSubscriber(4, iSignalConfigs, true, std::move(e2eCheckers));
    subscribe(1);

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

} // namespace testing
} // namespace binding_pipc
} // namespace com
