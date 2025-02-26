/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC Mockins
#include "mockins/pipc/loan/SamplePtr.hpp"
//
#include "mockins/com/e2e/IE2EProtector.hpp"
#include "mockins/com/s2s/s2s_translation.hpp"
#include "mockins/com/s2s/s2s_utils.hpp"
#include "mockins/com/serializer/IS2SSerializer.hpp"
#include "mockins/pipc/pub_sub/LoanPublisher.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// Stubs
#include "stubs/binding/SomeipHeaderGen.hpp"
#include "stubs/com/utils/ObjectStorage.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

#define private public
#define protected public
#include "binding_pipc/S2SEventPublisher.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace ::ara::com;
using namespace ::com::serializer;
using namespace ::testing;
using namespace ::com::s2s;
using namespace ::com::binding;

namespace com
{
namespace binding_pipc
{
namespace testing
{
class S2SEventPublisher_UT : public ::testing::Test
{
public:
    using SampleType = uint32_t;
    void SetUp()
    {
        serializedSample_          = new (serializedBuffer_) binding::SerializedSample();
        mockedPutISignalDataToPdu_ = std::make_unique<MockFunction<bool()>>();
    }
    void TearDown()
    {
        Mock::VerifyAndClearExpectations(&mockedPutISignalDataToPdu_);
        mockedPutISignalDataToPdu_.reset();
    }

    // initialization function must be called before using testPublisher_ in test cases
    void initialize_event_sender(uint32_t pduLength,
                                 std::vector<ISignalConfig> iSignalConfigs,
                                 bool isConfigurationValid,
                                 std::vector<com::s2s::S2SE2EProtectorConfig> e2eProtectorsCfg = {})
    {
        S2SEventConfig s2sCfg = {pduLength, 0, iSignalConfigs, isConfigurationValid};
        UniquePtr<IS2SSerializer<SampleType>> serializerMock{new IS2SSerializer<SampleType>{}};

        testPublisher_ = std::make_unique<S2SEventPublisher<1, SampleType>>(contextSoIp,
                                                                            eventCfg_,
                                                                            s2sCfg,
                                                                            std::move(serializerMock),
                                                                            std::move(e2eProtectorsCfg));
    }

    // Event and signals config
    config::someip::DeploymentContext contextSoIp{"testServiceSOIP", 4, 0x4, 1};
    com::config::someip::Event eventCfg_{"event1", 1u, 255u, false, TransportLayerProtocolEnum::UDP, 1024u};
    ISignalConfig config1_ = {"Fire", 0, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig config2_ = {"Clean", 2, 3, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    std::vector<ISignalConfig> iSignalConfigs_{config1_, config2_};
    // unit under test
    std::unique_ptr<S2SEventPublisher<1, SampleType>> testPublisher_;
    // samples
    SampleType sampleBuffer_[1]{0};
    uint8_t serializedBuffer_[128]{0};
    binding::SerializedSample* serializedSample_;
};

/**
 * @test Check that offer returns correct value when successful.
 *
 */
TEST_F(S2SEventPublisher_UT, OfferOk)
{
    initialize_event_sender(4, {}, true);
    EXPECT_CALL(testPublisher_->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));

    auto offer = testPublisher_->Offer();
    EXPECT_TRUE(offer.HasValue());
}

/**
 * @test Check that offer returns correct value when successful.
 *
 */
TEST_F(S2SEventPublisher_UT, Offer_InvalidS2SConfig)
{
    initialize_event_sender(4, {}, false);
    EXPECT_CALL(testPublisher_->publisher_, startOffer).Times(0);

    auto offer = testPublisher_->Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/**
 * @test Check that offer returns correct value when fails.
 *
 */
TEST_F(S2SEventPublisher_UT, OfferFailed)
{
    initialize_event_sender(4, {}, true);
    EXPECT_CALL(testPublisher_->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto offer = testPublisher_->Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/**
 * @test Check the behaviour of stopOffer.
 *
 */
TEST_F(S2SEventPublisher_UT, StopOffer)
{
    initialize_event_sender(4, {}, true);
    EXPECT_CALL(testPublisher_->publisher_, stopOffer).Times(1);
    testPublisher_->StopOffer();
}

/**
 * @test Check that allocate returns correct value when successful.
 *
 */
TEST_F(S2SEventPublisher_UT, AllocateOk)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample(sampleBuffer_);

    initialize_event_sender(4, iSignalConfigs_, true);
    EXPECT_CALL(testPublisher_->objectStorage_, getSampleAllocateePtr).WillOnce(Return(sample));

    auto comSample = testPublisher_->Allocate();
    EXPECT_TRUE(comSample.HasValue());
}

/**
 * @test Check that allocate returns correct value when fails.
 *
 */
TEST_F(S2SEventPublisher_UT, AllocateFailed)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample;

    initialize_event_sender(4, iSignalConfigs_, true);
    EXPECT_CALL(testPublisher_->objectStorage_, getSampleAllocateePtr).WillOnce(Return(sample));

    auto comSample = testPublisher_->Allocate();
    EXPECT_FALSE(comSample.HasValue());
    EXPECT_EQ(comSample.Error(), ara::com::ComErrc::kSampleAllocationFailure);
}

/**
 * @test S2S Invalid Configuration - do not send.
 *
 */
TEST_F(S2SEventPublisher_UT, S2sInvalidConfiguration)
{
    initialize_event_sender(4, {config1_}, false);
    EXPECT_CALL(testPublisher_->publisher_, allocate).Times(0);
    EXPECT_CALL(*mockedPutISignalDataToPdu_, Call).Times(0);
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).Times(0);
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(0);

    auto sendRet = testPublisher_->Send(10);
    EXPECT_FALSE(sendRet.HasValue());
    EXPECT_EQ(sendRet.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/**
 * @test Error is returned when sending a Signal which has a length larger than the configured max serialization size.
 *
 */
TEST_F(S2SEventPublisher_UT, SendSampleTypeInsufficientSizeConfiguredForSerialization)
{
    // pduLength is 300 & maxSerializationSize is initialized here with 255
    initialize_event_sender(300u, {config1_}, true);
    EXPECT_CALL(testPublisher_->publisher_, allocate).Times(0);
    EXPECT_CALL(*mockedPutISignalDataToPdu_, Call).Times(0);
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).Times(0);
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(0);

    auto send = testPublisher_->Send(*sampleBuffer_);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/**
 * @test Memory Full --> allocate() fails --> kSampleAllocationFailure.
 *
 */
TEST_F(S2SEventPublisher_UT, MemoryFull_allocateFailed)
{
    initialize_event_sender(4, iSignalConfigs_, true);
    EXPECT_CALL(testPublisher_->publisher_, allocate).Times(1).WillOnce(Return(nullptr));
    EXPECT_CALL(*mockedPutISignalDataToPdu_, Call).Times(0);
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).Times(0);
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(0);

    auto send = testPublisher_->Send(*sampleBuffer_);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kSampleAllocationFailure);
}

/**
 * @test GetISignalData() fails --> kCommunicationStackError.
 *
 */
TEST_F(S2SEventPublisher_UT, GetISignalData_Failed)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> mockedSamplePtr(serializedSample_);

    initialize_event_sender(4, iSignalConfigs_, true);
    EXPECT_CALL(testPublisher_->publisher_, allocate).Times(1).WillOnce(Return(mockedSamplePtr));
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*mockedPutISignalDataToPdu_, Call).Times(0);
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(0);

    auto send = testPublisher_->Send(*sampleBuffer_);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/**
 * @test putISignalDataToPdu() fails --> kCommunicationStackError.
 *
 */
TEST_F(S2SEventPublisher_UT, putISignalDataToPdu_Failed)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> mockedSamplePtr(serializedSample_);

    initialize_event_sender(4, iSignalConfigs_, true);
    EXPECT_CALL(testPublisher_->publisher_, allocate).Times(1).WillOnce(Return(mockedSamplePtr));
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockedPutISignalDataToPdu_, Call).Times(1).WillOnce(Return(false));
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(0);

    auto send = testPublisher_->Send(*sampleBuffer_);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/**
 * @test e2eProtector is configured - ProtectStatus::kIncorrectLength.
 *
 */
TEST_F(S2SEventPublisher_UT, e2eProtector_kIncorrectLength)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> mockedSamplePtr(serializedSample_);
    std::vector<com::s2s::S2SE2EProtectorConfig> iProtects;
    UniquePtr<e2e::IE2EProtector> mockedProtector{new e2e::IE2EProtector{}};
    com::s2s::S2SE2EProtectorConfig iProtect1 = {0, 15, std::move(mockedProtector)};
    iProtects.push_back(std::move(iProtect1));

    initialize_event_sender(4, iSignalConfigs_, true, std::move(iProtects));
    EXPECT_CALL(testPublisher_->publisher_, allocate).Times(1).WillOnce(Return(mockedSamplePtr));
    EXPECT_CALL(*mockedPutISignalDataToPdu_, Call).WillRepeatedly(Return(true));
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).WillRepeatedly(Return(true));
    EXPECT_CALL(*(testPublisher_->e2eProtectorsCfg_.begin()->protector), protect(_, _, _, _))
        .WillRepeatedly(Return(e2e::ProtectStatus::kIncorrectLength));
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(0);

    auto send = testPublisher_->Send(*sampleBuffer_);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/**
 * @test e2eProtector is configured - ProtectStatus::kOk.
 *
 */
TEST_F(S2SEventPublisher_UT, e2eProtector_kOk)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> mockedSamplePtr(serializedSample_);
    std::vector<com::s2s::S2SE2EProtectorConfig> iProtects;
    UniquePtr<e2e::IE2EProtector> mockedProtector{new e2e::IE2EProtector{}};
    com::s2s::S2SE2EProtectorConfig iProtect1 = {0, 15, std::move(mockedProtector)};
    iProtects.push_back(std::move(iProtect1));

    initialize_event_sender(4, iSignalConfigs_, true, std::move(iProtects));
    EXPECT_CALL(testPublisher_->publisher_, allocate).Times(1).WillOnce(Return(mockedSamplePtr));
    EXPECT_CALL(*mockedPutISignalDataToPdu_, Call).WillRepeatedly(Return(true));
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).WillRepeatedly(Return(true));
    EXPECT_CALL(*(testPublisher_->e2eProtectorsCfg_.begin()->protector), protect(_, _, _, _))
        .WillRepeatedly(Return(e2e::ProtectStatus::kOk));
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(1);

    auto send = testPublisher_->Send(*sampleBuffer_);
    EXPECT_TRUE(send.HasValue());
}

/**
 * @test Check sending one signal.
 *
 */
TEST_F(S2SEventPublisher_UT, SendSimpleType)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> mockedSamplePtr(serializedSample_);

    initialize_event_sender(4, {config1_}, true);
    EXPECT_CALL(testPublisher_->publisher_, allocate).WillOnce(Return(mockedSamplePtr));
    EXPECT_CALL(*mockedPutISignalDataToPdu_, Call).WillRepeatedly(Return(true));
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).WillRepeatedly(Return(true));
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()));

    auto sendRet = testPublisher_->Send(10);
    EXPECT_TRUE(sendRet.HasValue());
}

/**
 * @test TODO
 *
 */
TEST_F(S2SEventPublisher_UT, SendTwoSignals)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> mockedSamplePtr(serializedSample_);

    initialize_event_sender(4, iSignalConfigs_, true);
    EXPECT_CALL(testPublisher_->publisher_, allocate).WillOnce(Return(mockedSamplePtr));
    EXPECT_CALL(*mockedPutISignalDataToPdu_, Call).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()));

    auto send = testPublisher_->Send(*sampleBuffer_);
    EXPECT_TRUE(send.HasValue());
}

/**
 * @test sending SamplePtr returns correct value when empty but no send is called.
 *
 */
TEST_F(S2SEventPublisher_UT, SendEmptySamplePtr)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> emptyPtr;
    initialize_event_sender(4, iSignalConfigs_, true);

    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(0);

    auto send = testPublisher_->Send(std::move(emptyPtr));
    EXPECT_TRUE(send.HasValue());
}

/**
 * @test Check that sending SamplePtr returns correct value.
 *
 */
TEST_F(S2SEventPublisher_UT, SendSamplePtrOk)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> mockedSerializedSamplePtr(serializedSample_);
    pipc::loan::mock::Mock_SamplePtr<SampleType> mockedSamplePtr(sampleBuffer_);

    initialize_event_sender(4, {config1_}, true);
    EXPECT_CALL(testPublisher_->publisher_, allocate).WillOnce(Return(mockedSerializedSamplePtr));
    EXPECT_CALL(*mockedPutISignalDataToPdu_, Call).WillRepeatedly(Return(true));
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).WillRepeatedly(Return(true));
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()));

    auto send = testPublisher_->Send(std::move(mockedSamplePtr));
    EXPECT_TRUE(send.HasValue());
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
