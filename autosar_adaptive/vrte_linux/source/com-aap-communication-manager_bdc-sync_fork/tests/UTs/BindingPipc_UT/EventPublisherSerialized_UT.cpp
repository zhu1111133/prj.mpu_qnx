/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// COM Mockins
#include "mockins/com/e2e/IE2EProtector.hpp"
#include "mockins/com/serializer/ISerializer.hpp"
// PIPC Mockins
#include "mockins/pipc/loan/SamplePtr.hpp"
#include "mockins/pipc/pub_sub/LoanPublisher.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

// COM Mocks
#include "stubs/binding/SomeipHeaderGen.hpp"
#include "stubs/com/utils/ObjectStorage.hpp"

#define private public
#define protected public
#include "binding_pipc/EventPublisherSerialized.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace ::ara::com;
using namespace ::com::serializer;
using namespace ::com::e2e;
using namespace ::testing;

namespace com
{
namespace binding_pipc
{
namespace testing
{
class EventPublisherSerialized_UT : public ::testing::Test
{
public:
    using SampleType         = uint32_t;
    using SampleAllocateePtr = ara::com::SampleAllocateePtr<SampleType>;

    EventPublisherSerialized_UT()
    {
        serializedSample = new (serializedBuffer) binding::SerializedSample();
        UniquePtr<ISerializer<SampleType>> tmpSerializer{new ISerializer<SampleType>{}};
        UniquePtr<IE2EProtector> tmpE2EProtector{new IE2EProtector{}};

        testPublisher = std::make_unique<EventPublisherSerialized<1, SampleType>>(contextIpc,
                                                                                  eventCfgIpc_,
                                                                                  std::move(tmpSerializer),
                                                                                  std::move(tmpE2EProtector));
    }

public:
    // testing configs
    /** @brief context config. */
    config::ipc::DeploymentContext contextIpc{"testServiceIPC", 2, 0x2};
    config::someip::DeploymentContext contextSoIp{"testServiceSOMEIP", 4, 0x4, 1};
    const com::config::ipc::Event eventCfgIpc_{"event1", 1, false, 1024};
    const com::config::someip::Event eventCfgSomeIp_{"event1", 1u, 255u, false, TransportLayerProtocolEnum::UDP, 1024u};
    // Unit under test
    std::unique_ptr<EventPublisherSerialized<1, SampleType>> testPublisher;
    // samples
    SampleType sampleBuffer[1]{0};
    uint8_t serializedBuffer[128]{0};
    binding::SerializedSample* serializedSample;
};

/** @test Call init and deinit. */
TEST_F(EventPublisherSerialized_UT, init_deinit)
{
    EXPECT_CALL(testPublisher->publisher_, doRegistration);
    testPublisher->init();

    EXPECT_CALL(testPublisher->publisher_, doUnregistration);
    testPublisher->deinit();
}

/**
 * @test Check that offer returns correct value when successful.
 *
 */
TEST_F(EventPublisherSerialized_UT, OfferOk)
{
    EXPECT_CALL(testPublisher->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));

    auto offer = testPublisher->Offer();
    EXPECT_TRUE(offer.HasValue());
}

/**
 * @test Check that offer returns correct value when fails.
 *
 */
TEST_F(EventPublisherSerialized_UT, OfferFailed)
{
    EXPECT_CALL(testPublisher->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto offer = testPublisher->Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/**
 * @test Check the behaviour of stopOffer.
 *
 */
TEST_F(EventPublisherSerialized_UT, StopOffer)
{
    EXPECT_CALL(testPublisher->publisher_, stopOffer).Times(1);
    testPublisher->StopOffer();
}

/**
 * @test Check that allocate returns correct value when successful.
 *
 */
TEST_F(EventPublisherSerialized_UT, AllocateOk)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample(sampleBuffer);
    EXPECT_CALL(testPublisher->objectStorage_, getSampleAllocateePtr).WillOnce(Return(sample));

    auto comSample = testPublisher->Allocate();
    EXPECT_TRUE(comSample.HasValue());
}

/**
 * @test Check that allocate returns correct value when fails.
 *
 */
TEST_F(EventPublisherSerialized_UT, AllocateFailed)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample;
    EXPECT_CALL(testPublisher->objectStorage_, getSampleAllocateePtr).WillOnce(Return(sample));

    auto comSample = testPublisher->Allocate();
    EXPECT_FALSE(comSample.HasValue());
    EXPECT_EQ(comSample.Error(), ara::com::ComErrc::kSampleAllocationFailure);
}

/**
 * @test Check that error is returned when sending types which have serialization larger than the configured max size.
 *
 */
TEST_F(EventPublisherSerialized_UT, SendSampleTypeInsufficientSizeConfiguredForSerialization)
{
    EXPECT_CALL(*testPublisher->serializer_.get(), computeSerializedSize).WillOnce(Return(10300));
    EXPECT_CALL(*testPublisher->protector_.get(), getE2EHeaderLength).WillOnce(Return(8));

    auto send = testPublisher->Send(99);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/**
 * @test Check that error is returned when sending types and the pipc allocation fails.
 *
 */
TEST_F(EventPublisherSerialized_UT, SendSampleTypeFailedToAllocate)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> serializePtr;
    EXPECT_CALL(*testPublisher->serializer_.get(), computeSerializedSize).WillOnce(Return(100));
    EXPECT_CALL(*testPublisher->protector_.get(), getE2EHeaderLength).WillOnce(Return(8));
    EXPECT_CALL(testPublisher->publisher_, allocate).WillOnce(Return(serializePtr));

    auto send = testPublisher->Send(99);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kSampleAllocationFailure);
}

/**
 * @test Check that error is returned when sending types and the serialization fails.
 *
 */
TEST_F(EventPublisherSerialized_UT, SendSampleTypeSerializationFail)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> serializePtr(serializedSample);
    EXPECT_CALL(*testPublisher->serializer_.get(), computeSerializedSize).WillOnce(Return(100));
    EXPECT_CALL(*testPublisher->serializer_.get(), serialize).WillOnce(Return(false));
    EXPECT_CALL(*testPublisher->protector_.get(), getE2EHeaderLength).WillOnce(Return(8));
    EXPECT_CALL(testPublisher->publisher_, allocate).WillOnce(Return(serializePtr));

    auto send = testPublisher->Send(99);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/**
 * @test Check that error is returned when sending types and the e2e protect fails.
 *
 */
TEST_F(EventPublisherSerialized_UT, SendSampleTypeProtectFail)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> serializePtr(serializedSample);
    EXPECT_CALL(*testPublisher->serializer_.get(), computeSerializedSize).WillOnce(Return(100));
    EXPECT_CALL(*testPublisher->serializer_.get(), serialize).WillOnce(Return(true));
    EXPECT_CALL(*testPublisher->protector_.get(), getE2EHeaderLength).WillOnce(Return(8));
    EXPECT_CALL(*testPublisher->protector_.get(), protect(_, _, _, _)).WillOnce(Return(e2e::ProtectStatus::kError));
    EXPECT_CALL(testPublisher->publisher_, allocate).WillOnce(Return(serializePtr));

    auto send = testPublisher->Send(99);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/**
 * @test Check that sending types returns correct value when successful.
 *
 */
TEST_F(EventPublisherSerialized_UT, SendSampleTypeOk)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> serializePtr(serializedSample);
    EXPECT_CALL(*testPublisher->serializer_.get(), computeSerializedSize).WillOnce(Return(100));
    EXPECT_CALL(*testPublisher->serializer_.get(),
                serialize(&serializedBuffer[8 + binding::SerializedSample::GetHeaderSize()], 100, _))
        .WillOnce(Return(true));
    EXPECT_CALL(*testPublisher->protector_.get(), getE2EHeaderLength).WillOnce(Return(8));
    EXPECT_CALL(*testPublisher->protector_.get(),
                protect(&serializedBuffer[binding::SerializedSample::GetHeaderSize()], 108, nullptr, 0))
        .WillOnce(Return(e2e::ProtectStatus::kOk));
    EXPECT_CALL(testPublisher->publisher_, allocate).WillOnce(Return(serializePtr));
    EXPECT_CALL(testPublisher->publisher_,
                send(Matcher<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>(_)))
        .Times(1);

    auto send = testPublisher->Send(99);
    EXPECT_TRUE(send.HasValue());
    EXPECT_EQ(serializedSample->size(), 108);
}

/**
 * @test Check that sending SamplePtr returns correct value when empty.
 *
 */
TEST_F(EventPublisherSerialized_UT, SendEmptySamplePtr)
{
    EXPECT_CALL(*testPublisher->serializer_.get(), computeSerializedSize).Times(0);
    EXPECT_CALL(*testPublisher->serializer_.get(), serialize).Times(0);
    pipc::loan::mock::Mock_SamplePtr<SampleType> emptyPtr;

    auto send = testPublisher->Send(std::move(emptyPtr));
    EXPECT_TRUE(send.HasValue());
}

/**
 * @test Check that sending SamplePtr returns correct value.
 *
 */
TEST_F(EventPublisherSerialized_UT, SendSamplePtrOk)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> serializePtr(serializedSample);
    EXPECT_CALL(*testPublisher->serializer_.get(), computeSerializedSize).WillOnce(Return(91));
    EXPECT_CALL(*testPublisher->serializer_.get(),
                serialize(&serializedBuffer[8 + binding::SerializedSample::GetHeaderSize()], 91, _))
        .WillOnce(Return(true));
    EXPECT_CALL(*testPublisher->protector_.get(), getE2EHeaderLength).WillOnce(Return(8));
    EXPECT_CALL(*testPublisher->protector_.get(),
                protect(&serializedBuffer[binding::SerializedSample::GetHeaderSize()], 99, nullptr, 0))
        .WillOnce(Return(e2e::ProtectStatus::kOk));
    EXPECT_CALL(testPublisher->publisher_, allocate).WillOnce(Return(serializePtr));
    EXPECT_CALL(testPublisher->publisher_,
                send(Matcher<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>(_)))
        .Times(1);
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample(sampleBuffer);

    auto send = testPublisher->Send(std::move(sample));
    EXPECT_TRUE(send.HasValue());
    EXPECT_EQ(serializedSample->size(), 99);
}

/**
 * @test Test Send() for Someip Event
 *
 */
TEST_F(EventPublisherSerialized_UT, SendSomeip)
{
    std::unique_ptr<EventPublisherSerialized<1, SampleType>> testSomeIpPublisher_;

    UniquePtr<IE2EProtector> tmpE2EProtector{new IE2EProtector{}};

    EXPECT_CALL(*tmpE2EProtector.get(), setOffset(binding::SomeipHeaderGen::HEADER_SIZE));
    testSomeIpPublisher_
        = std::make_unique<EventPublisherSerialized<1, SampleType>>(contextSoIp,
                                                                    eventCfgSomeIp_,
                                                                    std::move(UniquePtr<ISerializer<SampleType>>{
                                                                        new ISerializer<SampleType>{}}),
                                                                    std::move(tmpE2EProtector));

    ASSERT_EQ(testSomeIpPublisher_->ctxSomeIp_->majorVer, contextSoIp.majorVer);
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> serializePtr(serializedSample);
    ISerializer<SampleType>* mockedSerializer = static_cast<ISerializer<SampleType>*>(
        testSomeIpPublisher_->serializer_.get());
    IE2EProtector* mockedProtector = static_cast<IE2EProtector*>(testSomeIpPublisher_->protector_.get());
    EXPECT_CALL(*mockedSerializer, computeSerializedSize).WillOnce(Return(100));

    EXPECT_CALL(*mockedProtector, getE2EHeaderLength).WillOnce(Return(8));
    EXPECT_CALL(*mockedProtector,
                protect(&serializedBuffer[binding::SerializedSample::GetHeaderSize()],
                        108 + binding::SomeipHeaderGen::HEADER_SIZE,
                        nullptr,
                        0))
        .WillOnce(Return(e2e::ProtectStatus::kOk));
    EXPECT_CALL(testSomeIpPublisher_->publisher_, allocate).WillOnce(Return(serializePtr));
    EXPECT_CALL(binding::Mock_SomeipHeaderGen::getInstance(), addHeader).WillOnce(Return(true));
    EXPECT_CALL(*mockedSerializer,
                serialize(&serializedBuffer[8 + binding::SerializedSample::GetHeaderSize()
                                            + binding::SomeipHeaderGen::HEADER_SIZE],
                          100,
                          _))
        .WillOnce(Return(true));

    EXPECT_CALL(testSomeIpPublisher_->publisher_,
                send(Matcher<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>(_)))
        .Times(1);

    auto send = testSomeIpPublisher_->Send(99);
    EXPECT_TRUE(send.HasValue());
    EXPECT_EQ(serializedSample->size(), 108 + binding::SomeipHeaderGen::HEADER_SIZE);
}

/**
 * @test Test addHeader() failure in Send() call (Someip Event)
 *
 */
TEST_F(EventPublisherSerialized_UT, SendSomeip_addHeader_fail)
{
    std::unique_ptr<EventPublisherSerialized<1, SampleType>> testSomeIpPublisher_;

    UniquePtr<IE2EProtector> tmpE2EProtector{new IE2EProtector{}};

    EXPECT_CALL(*tmpE2EProtector.get(), setOffset(binding::SomeipHeaderGen::HEADER_SIZE));
    testSomeIpPublisher_
        = std::make_unique<EventPublisherSerialized<1, SampleType>>(contextSoIp,
                                                                    eventCfgSomeIp_,
                                                                    std::move(UniquePtr<ISerializer<SampleType>>{
                                                                        new ISerializer<SampleType>{}}),
                                                                    std::move(tmpE2EProtector));
    // prepare mocks
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> serializePtr(serializedSample);
    ISerializer<SampleType>* mockedSerializer = static_cast<ISerializer<SampleType>*>(
        testSomeIpPublisher_->serializer_.get());
    IE2EProtector* mockedProtector = static_cast<IE2EProtector*>(testSomeIpPublisher_->protector_.get());

    EXPECT_CALL(*mockedSerializer, computeSerializedSize).WillOnce(Return(100));
    EXPECT_CALL(*mockedProtector, getE2EHeaderLength).WillOnce(Return(8));
    EXPECT_CALL(testSomeIpPublisher_->publisher_, allocate).WillOnce(Return(serializePtr));
    // addHeader will fail (returns false) , error will be returned
    EXPECT_CALL(binding::Mock_SomeipHeaderGen::getInstance(), addHeader).WillOnce(Return(false));
    EXPECT_CALL(*mockedSerializer, serialize).Times(0);
    EXPECT_CALL(testSomeIpPublisher_->publisher_,
                send(Matcher<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>(_)))
        .Times(0);

    auto send = testSomeIpPublisher_->Send(99);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
