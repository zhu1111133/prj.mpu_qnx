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

// COM Mockins
#include "mockins/com/e2e/IE2EProtector.hpp"
#include "mockins/com/serializer/ISerializer.hpp"
// PIPC Mockins
#include "mockins/pipc/loan/SamplePtr.hpp"
#include "mockins/pipc/pub_sub/LoanPublisher.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

// Common config
#include "Configs.hpp"

// COM Mocks
#include "pipc/ReturnCode.hpp"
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
/// @defgroup EventPublisherSerialized_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: EventPublisherSerialized_UT
///     :id: TS_UT_EVENTPUBLISHERSERIALIZED
///     :status: accepted
///     :tests: SWS_CM_EXT_00162_1, SWS_CM_EXT_10360, SWS_CM_EXT_90401, SWS_CM_EXT_90437_1, SWS_CM_EXT_90437_2,
///             SWS_CM_EXT_90438_1, PRS_E2E_EXT_00319_00002
///     :tags: test_interface, test_req_based, test_equi_class, test_boundary
///
///     **Test Method Rationale**
///
///     - equivalence class testing: applicable, classes exists due to additional behaviour for IPC/SOMEIP events.
///     - boundary testing: applicable, we are checking right boundaries for the sample size in case of wrap/data loss.
///     - requirements testing: applicable, we are testing SWS_CM requirements.
///     - interface testing: applicable, all EventPublisherSerialized methods are fully tested.
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          EventPublisherSerialized class.
///
///      **Test Design**
///
///          Create an instance of EventPublisherSerialized with a single 32 bit
///          wide unsigned integer sample type and an IPC context and call
///          various member functions on it.
///
///     .. doxygengroup:: EventPublisherSerialized_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class EventPublisherSerialized_UT : public ::testing::Test
{
public:
    using SampleType         = uint32_t;
    using SampleAllocateePtr = ara::com::SampleAllocateePtr<SampleType>;

    EventPublisherSerialized_UT()
    {
        commonExpects();
        serializedSample = new (serializedBuffer) binding::SerializedSample();
        UniquePtr<ISerializer<SampleType>> tmpSerializer{new ISerializer<SampleType>{}};
        UniquePtr<IE2EProtector> tmpE2EProtector{new IE2EProtector{}};

        testPublisher = std::make_unique<EventPublisherSerialized<1, SampleType>>(contextIpc,
                                                                                  eventCfgIpc,
                                                                                  std::move(tmpSerializer),
                                                                                  std::move(tmpE2EProtector));
    }

public:
    // Unit under test
    std::unique_ptr<EventPublisherSerialized<1, SampleType>> testPublisher;
    // samples
    SampleType sampleBuffer[1]{0};
    uint8_t serializedBuffer[128]{0};
    binding::SerializedSample* serializedSample;
};

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Constructor with different deployment**
///
/// **Test Steps**
///
///  1. Create an EventPublisherSerialized with an IPC event.
///  2. Create an EventPublisherSerialized with an IMPLICIT event.
///
/// **Expected Result**
///
///  Constructor calls succeed.
///
/// @endverbatim
TEST_F(EventPublisherSerialized_UT, Constructor)
{
    // IPC checked during UT creation

    testPublisher = std::make_unique<EventPublisherSerialized<1, SampleType>>(contextImplicit,
                                                                              eventCfgImplicit,
                                                                              nullptr,
                                                                              nullptr);
}

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call init() and deinit()**
///
/// **Test Steps**
///
///  1. Call init().
///  2. Call deinit().
///
/// **Expected Result**
///
///  1. doRegistration() of the internal publisher was called during the
///     execution of init().
///  2. doUnregistration() of the internal publisher was called during the
///     execution of deinit().
///
/// @endverbatim
TEST_F(EventPublisherSerialized_UT, init_deinit)
{
    EXPECT_CALL(testPublisher->publisher_, doRegistration);
    testPublisher->init();

    EXPECT_CALL(testPublisher->publisher_, doUnregistration);
    testPublisher->deinit();
}

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that offer returns correct value when successful**
///
/// **Test Steps**
///
///  1. Mock startOffer() of the internal publisher to return kOk.
///  2. Call Offer().
///
/// **Expected Result**
///
///  1. startOffer() of the internal publisher was called.
///  2. The returned result has a value.
///
/// @endverbatim
TEST_F(EventPublisherSerialized_UT, OfferOk)
{
    EXPECT_CALL(testPublisher->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));

    auto offer = testPublisher->Offer();
    EXPECT_TRUE(offer.HasValue());
}

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that offer returns correct value on failure**
///
/// **Test Steps**
///
///  1. Mock startOffer() of the internal publisher to return kGeneralError.
///  2. Call Offer().
///
/// **Expected Result**
///
///  1. startOffer() of the internal publisher was called.
///  2. The returned result indicates a kCommunicationStackError.
///
/// @endverbatim
TEST_F(EventPublisherSerialized_UT, OfferFailed)
{
    EXPECT_CALL(testPublisher->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto offer = testPublisher->Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the behaviour of stopOffer**
///
/// **Test Steps**
///
///  1. Call StopOffer().
///
/// **Expected Result**
///
///  1. stopOffer() of the internal publisher was called.
///
/// @endverbatim
TEST_F(EventPublisherSerialized_UT, StopOffer)
{
    EXPECT_CALL(testPublisher->publisher_, stopOffer).Times(1);
    testPublisher->StopOffer();
}

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that allocate returns correct value when successful**
///
/// **Test Steps**
///
///  1. Mock allocate() of the internal publisher to return a valid sample
///     pointer.
///  2. Call Allocate().
///
/// **Expected Result**
///
///  1. allocate() of the internal publisher was called.
///  2. The returned result has a value.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90438_1 ]}
TEST_F(EventPublisherSerialized_UT, AllocateOk)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample(sampleBuffer);
    EXPECT_CALL(testPublisher->objectStorage_, getSampleAllocateePtr).WillOnce(Return(sample));

    auto comSample = testPublisher->Allocate();
    EXPECT_TRUE(comSample.HasValue());
}

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that allocate returns correct value on failure**
///
/// **Test Steps**
///
///  1. Mock allocate() of the internal publisher to return an empty sample
///     pointer.
///  2. Call Allocate().
///
/// **Expected Result**
///
///  1. allocate() of the internal publisher was called.
///  2. The returned result indicates a kSampleAllocationFailure.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90438_1]}
TEST_F(EventPublisherSerialized_UT, AllocateFailed)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample;
    EXPECT_CALL(testPublisher->objectStorage_, getSampleAllocateePtr).WillOnce(Return(sample));

    auto comSample = testPublisher->Allocate();
    EXPECT_FALSE(comSample.HasValue());
    EXPECT_EQ(comSample.Error(), ara::com::ComErrc::kSampleAllocationFailure);
}

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that an error is returned when sending types which have
/// serialization larger than the configured max size**
///
/// **Test Steps**
///
///  1. Mock computeSerializedSize() of the internal serializer to return 10300.
///  2. Mock getE2EHeaderLength() of the internal protector to return 8.
///  3. Call Send() with the value 99.
///
/// **Expected Result**
///
///  1. The returned result indicates a kCommunicationStackError.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_00162_1]}
TEST_F(EventPublisherSerialized_UT, SendSampleTypeInsufficientSizeConfiguredForSerialization)
{
    EXPECT_CALL(testPublisher->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testPublisher->Offer().HasValue());

    EXPECT_CALL(*testPublisher->serializer_.get(), computeSerializedSize).WillOnce(Return(10300));
    EXPECT_CALL(*testPublisher->protector_.get(), getE2EHeaderLength).WillOnce(Return(8));

    auto send = testPublisher->Send(99);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that an error is returned when sending types and the pipc
/// allocation fails**
///
/// **Test Steps**
///
///  1. Mock computeSerializedSize() of the internal serializer to return 100.
///  2. Mock getE2EHeaderLength() of the internal protector to return 8.
///  3. Mock allocate() of the internal publisher to return an empty sample
///     pointer.
///  4. Call Send() with the value 99.
///
/// **Expected Result**
///
///  1. computeSerializedSize() of the internal serializer was called.
///  2. getE2EHeaderLength() of the internal protector was called.
///  3. allocate() of the internal publisher was called.
///  4. The returned result indicates a kSampleAllocationFailure.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90437_1]}
TEST_F(EventPublisherSerialized_UT, SendSampleTypeFailedToAllocate)
{
    EXPECT_CALL(testPublisher->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testPublisher->Offer().HasValue());

    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> serializePtr;
    EXPECT_CALL(*testPublisher->serializer_.get(), computeSerializedSize).WillOnce(Return(100));
    EXPECT_CALL(*testPublisher->protector_.get(), getE2EHeaderLength).WillOnce(Return(8));
    EXPECT_CALL(testPublisher->publisher_, allocate).WillOnce(Return(serializePtr));

    auto send = testPublisher->Send(99);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kSampleAllocationFailure);
}

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that an error is returned when sending types and the
/// serialization fails**
///
/// **Test Steps**
///
///  1. Mock computeSerializedSize() of the internal serializer to return 100.
///  2. Mock serialize() of the internal serializer to return false.
///  3. Mock getE2EHeaderLength() of the internal protector to return 8.
///  4. Mock allocate() of the internal publisher to return a valid sample
///     pointer.
///  5. Call Send() with the value 99.
///
/// **Expected Result**
///
///  1. computeSerializedSize() of the internal serializer was called.
///  2. serialize() of the internal serializer was called.
///  3. getE2EHeaderLength() of the internal protector was called.
///  4. allocate() of the internal publisher was called.
///  5. The returned result indicates a kCommunicationStackError.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_00162_1]}
TEST_F(EventPublisherSerialized_UT, SendSampleTypeSerializationFail)
{
    EXPECT_CALL(testPublisher->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testPublisher->Offer().HasValue());

    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> serializePtr(serializedSample);
    EXPECT_CALL(*testPublisher->serializer_.get(), computeSerializedSize).WillOnce(Return(100));
    EXPECT_CALL(*testPublisher->serializer_.get(), serialize).WillOnce(Return(false));
    EXPECT_CALL(*testPublisher->protector_.get(), getE2EHeaderLength).WillOnce(Return(8));
    EXPECT_CALL(testPublisher->publisher_, allocate).WillOnce(Return(serializePtr));

    auto send = testPublisher->Send(99);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that an error is returned when sending types and the e2e
/// protect fails**
///
/// **Test Steps**
///
///  1. Mock computeSerializedSize() of the internal serializer to return 100.
///  2. Mock serialize() of the internal serializer to return true.
///  3. Mock getE2EHeaderLength() of the internal protector to return 8.
///  4. Mock protect() of the internal protector to return kError.
///  5. Mock allocate() of the internal publisher to return a valid sample
///     pointer.
///  6. Call Send() with the value 99.
///
/// **Expected Result**
///
///  1. computeSerializedSize() of the internal serializer was called.
///  2. serialize() of the internal serializer was called.
///  3. getE2EHeaderLength() of the internal protector was called.
///  4. protect() of the internal protector was called.
///  5. allocate() of the internal publisher was called.
///  6. The returned result indicates a kCommunicationStackError.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_00162_1]}
/// @ID{[SWS_CM_EXT_90401]}
/// @ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(EventPublisherSerialized_UT, SendSampleTypeProtectFail)
{
    EXPECT_CALL(testPublisher->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testPublisher->Offer().HasValue());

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

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that Send() returns an error if the return value of getE2EHeaderLength() is invalid**
///
/// **Test Steps**
///
///  1. Mock computeSerializedSize() of the internal serializer to return 100.
///  2. Mock getE2EHeaderLength() of the internal protector to return (max value of uint32_t) + 1.
///  3. Call Send() with the value 99.
///  4. Mock computeSerializedSize() of the internal serializer to return 100.
///  5. Mock getE2EHeaderLength() of the internal protector to return (max value of uint32_t - serializedSize) + 1.
///  6. Call Send() with the value 99.
///
/// **Expected Result**
///
///  1. computeSerializedSize() of the internal serializer was called twice.
///  2. getE2EHeaderLength() of the internal protector was called twice.
///  3. The returned result indicates a kCommunicationStackError twice.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_00162_1]}
TEST_F(EventPublisherSerialized_UT, SendE2EHeaderLengthFail)
{
    EXPECT_CALL(testPublisher->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testPublisher->Offer().HasValue());

    uint32_t serializedSize = 100;
    EXPECT_CALL(*testPublisher->serializer_.get(), computeSerializedSize).WillRepeatedly(Return(serializedSize));

    // First Check
    // Set the return value to be greater than the maximum value of uint32_t
    size_t length = static_cast<size_t>(std::numeric_limits<uint32_t>::max()) + 1;
    EXPECT_CALL(*testPublisher->protector_.get(), getE2EHeaderLength).WillOnce(Return(length));

    auto send = testPublisher->Send(99);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);

    // Secondary Check
    // Set the return value to be greater than (the maximum value of uint32_t - serializedSize)
    length = static_cast<size_t>(std::numeric_limits<uint32_t>::max()) - serializedSize + 1;
    EXPECT_CALL(*testPublisher->protector_.get(), getE2EHeaderLength).WillOnce(Return(length));

    send = testPublisher->Send(99);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that Send() returns an error if the return value of getE2EHeaderLength() is greater than the
/// maximum value of uint32_t**
///
/// **Test Steps**
///
///  1. Mock getE2EHeaderLength() of the internal protector to return (max value of uint32_t -
///     binding::SomeipHeaderGen::HEADER_SIZE).
///  2. Mock computeSerializedSize() of the internal serializer to return 1.
///  3. Call Send() with the value 99.
///  4. Mock getE2EHeaderLength() of the internal protector to return (max value of uint32_t -
///     binding::SomeipHeaderGen::HEADER_SIZE) + 1.
///  5. Mock computeSerializedSize() of the internal serializer to return 1.
///  6. Call Send() with the value 99.
///
/// **Expected Result**
///
///  1. getE2EHeaderLength() of the internal protector was called twice.
///  2. computeSerializedSize() of the internal serializer was called twice.
///  3. The returned result indicates a kCommunicationStackError twice.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_00162_1]}
TEST_F(EventPublisherSerialized_UT, SendSizeFail)
{
    std::unique_ptr<EventPublisherSerialized<1, SampleType>> testSomeIpPublisher_;

    UniquePtr<IE2EProtector> tmpE2EProtector{new IE2EProtector{}};

    EXPECT_CALL(*tmpE2EProtector.get(), setOffset(binding::SomeipHeaderGen::HEADER_SIZE));
    testSomeIpPublisher_
        = std::make_unique<EventPublisherSerialized<1, SampleType>>(contextSomeIp,
                                                                    eventCfgSomeIp,
                                                                    std::move(UniquePtr<ISerializer<SampleType>>{
                                                                        new ISerializer<SampleType>{}}),
                                                                    std::move(tmpE2EProtector));

    EXPECT_CALL(testSomeIpPublisher_->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testSomeIpPublisher_->Offer().HasValue());

    ASSERT_EQ(testSomeIpPublisher_->ctxSomeIp_->majorVer, contextSomeIp.majorVer);
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> serializePtr(serializedSample);
    ISerializer<SampleType>* mockedSerializer = static_cast<ISerializer<SampleType>*>(
        testSomeIpPublisher_->serializer_.get());
    IE2EProtector* mockedProtector = static_cast<IE2EProtector*>(testSomeIpPublisher_->protector_.get());

    // First Check
    size_t length = static_cast<size_t>(std::numeric_limits<uint32_t>::max()) - binding::SomeipHeaderGen::HEADER_SIZE;
    EXPECT_CALL(*mockedSerializer, computeSerializedSize).WillOnce(Return(1));
    EXPECT_CALL(*mockedProtector, getE2EHeaderLength).WillOnce(Return(length));

    auto send = testSomeIpPublisher_->Send(99);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);

    // Secondary Check
    length = static_cast<size_t>(std::numeric_limits<uint32_t>::max()) - binding::SomeipHeaderGen::HEADER_SIZE + 1;
    EXPECT_CALL(*mockedSerializer, computeSerializedSize).WillOnce(Return(1));
    EXPECT_CALL(*mockedProtector, getE2EHeaderLength).WillOnce(Return(length));

    send = testSomeIpPublisher_->Send(99);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}
/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that sending types returns correct value when
/// successful**
///
/// **Test Steps**
///
///  1. Mock computeSerializedSize() of the internal serializer to return 100.
///  2. Mock serialize() of the internal serializer to return true.
///  3. Mock getE2EHeaderLength() of the internal protector to return 8.
///  4. Mock protect() of the internal protector to return kOk.
///  5. Mock allocate() of the internal publisher to return a valid sample
///     pointer.
///  6. Call Send() with the value 99.
///
/// **Expected Result**
///
///  1. computeSerializedSize() of the internal serializer was called.
///  2. serialize() of the internal serializer was called.
///  3. getE2EHeaderLength() of the internal protector was called.
///  4. protect() of the internal protector was called.
///  5. allocate() of the internal publisher was called.
///  6. send() of the internal publisher was called.
///  7. The returned result has a value.
///  8. The serialized sample has a size of 108 bytes.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90401]}
/// @ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(EventPublisherSerialized_UT, SendSampleTypeOk)
{
    EXPECT_CALL(testPublisher->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testPublisher->Offer().HasValue());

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

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that sending SamplePtr returns correct value when empty**
///
/// **Test Steps**
///
///  1. Call Send() with an empty pointer.
///
/// **Expected Result**
///
///  1. The returned result has a value.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90437_2]}
TEST_F(EventPublisherSerialized_UT, SendEmptySamplePtr)
{
    EXPECT_CALL(testPublisher->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testPublisher->Offer().HasValue());

    EXPECT_CALL(*testPublisher->serializer_.get(), computeSerializedSize).Times(0);
    EXPECT_CALL(*testPublisher->serializer_.get(), serialize).Times(0);
    pipc::loan::mock::Mock_SamplePtr<SampleType> emptyPtr;

    auto send = testPublisher->Send(std::move(emptyPtr));
    EXPECT_TRUE(send.HasValue());
}

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that sending SamplePtr returns correct value**
///
/// **Test Steps**
///
///  1. Mock computeSerializedSize() of the internal serializer to return 91.
///  2. Mock serialize() of the internal serializer to return true.
///  3. Mock getE2EHeaderLength() of the internal protector to return 8.
///  4. Mock protect() of the internal protector to return kOk.
///  5. Mock allocate() of the internal publisher to return a valid sample
///     pointer.
///  6. Call Send() with the value 99.
///
/// **Expected Result**
///
///  1. computeSerializedSize() of the internal serializer was called.
///  2. serialize() of the internal serializer was called.
///  3. getE2EHeaderLength() of the internal protector was called.
///  4. protect() of the internal protector was called.
///  5. allocate() of the internal publisher was called.
///  6. send() of the internal publisher was called.
///  7. The returned result has a value.
///  8. The serialized sample has a size of 99 bytes.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90401]}
/// @ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(EventPublisherSerialized_UT, SendSamplePtrOk)
{
    EXPECT_CALL(testPublisher->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testPublisher->Offer().HasValue());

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

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test Send() for SomeIp events**
///
/// **Test Steps**
///
///  1. Create a new EventPublisherSerialized instance with a SomeIp context.
///  2. Mock computeSerializedSize() of the internal serializer to return 100.
///  3. Mock getE2EHeaderLength() of the internal protector to return 8.
///  4. Mock protect() of the internal protector to return kOk.
///  5. Mock allocate() of the internal publisher to return a valid sample
///     pointer.
///  6. Mock addHeader() of the SomeIpHeaderGen to return true.
///  7. Mock serialize() of the internal serializer to return true.
///  8. Call Send() with the value 99.
///
/// **Expected Result**
///
///  1. computeSerializedSize() of the internal serializer was called.
///  2. serialize() of the internal serializer was called.
///  3. getE2EHeaderLength() of the internal protector was called.
///  4. protect() of the internal protector was called.
///  5. allocate() of the internal publisher was called.
///  6. send() of the internal publisher was called.
///  7. The returned result has a value.
///  8. The serialized sample has a size of 116 bytes.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90401]}
/// @ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(EventPublisherSerialized_UT, SendSomeip)
{
    std::unique_ptr<EventPublisherSerialized<1, SampleType>> testSomeIpPublisher_;

    UniquePtr<IE2EProtector> tmpE2EProtector{new IE2EProtector{}};

    EXPECT_CALL(*tmpE2EProtector.get(), setOffset(binding::SomeipHeaderGen::HEADER_SIZE));
    testSomeIpPublisher_
        = std::make_unique<EventPublisherSerialized<1, SampleType>>(contextSomeIp,
                                                                    eventCfgSomeIp,
                                                                    std::move(UniquePtr<ISerializer<SampleType>>{
                                                                        new ISerializer<SampleType>{}}),
                                                                    std::move(tmpE2EProtector));

    EXPECT_CALL(testSomeIpPublisher_->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testSomeIpPublisher_->Offer().HasValue());

    ASSERT_EQ(testSomeIpPublisher_->ctxSomeIp_->majorVer, contextSomeIp.majorVer);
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

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test addHeader() failure in Send() call (SomeIp Event)**
///
/// **Test Steps**
///
///  1. Create a new EventPublisherSerialized instance with a SomeIp context.
///  2. Mock computeSerializedSize() of the internal serializer to return 100.
///  3. Mock getE2EHeaderLength() of the internal protector to return 8.
///  4. Mock allocate() of the internal publisher to return a valid sample
///     pointer.
///  5. Mock addHeader() of the SomeIpHeaderGen to return false.
///  6. Call Send() with the value 99.
///
/// **Expected Result**
///
///  1. computeSerializedSize() of the internal serializer was called.
///  2. getE2EHeaderLength() of the internal protector was called.
///  3. allocate() of the internal publisher was called.
///  4. The returned result indicates a kCommunicationStackError.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_00162_1, SWS_CM_EXT_10360]}
TEST_F(EventPublisherSerialized_UT, SendSomeip_addHeader_fail)
{
    std::unique_ptr<EventPublisherSerialized<1, SampleType>> testSomeIpPublisher_;

    UniquePtr<IE2EProtector> tmpE2EProtector{new IE2EProtector{}};

    EXPECT_CALL(*tmpE2EProtector.get(), setOffset(binding::SomeipHeaderGen::HEADER_SIZE));
    testSomeIpPublisher_
        = std::make_unique<EventPublisherSerialized<1, SampleType>>(contextSomeIp,
                                                                    eventCfgSomeIp,
                                                                    std::move(UniquePtr<ISerializer<SampleType>>{
                                                                        new ISerializer<SampleType>{}}),
                                                                    std::move(tmpE2EProtector));

    EXPECT_CALL(testSomeIpPublisher_->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testSomeIpPublisher_->Offer().HasValue());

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

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Check that ``Send`` with a sample returns the error ``kServiceNotOffered`` if no offering
///
/// **Test Steps**
///
///  1. Mock computeSerializedSize() of the internal serializer to return 100.
///  2. Mock getE2EHeaderLength() of the internal protector to return 8.
///  3. Mock allocate() of the internal publisher to return a valid sample
///     pointer.
///  4. Mock send() of the internal publisher to return kServiceNotOffered.
///  5. Call Send() with the value 99.
///
/// **Expected Result**
///
///  1. computeSerializedSize() of the internal serializer was called.
///  2. getE2EHeaderLength() of the internal protector was called.
///  3. allocate() of the internal publisher was called.
///  4. The returned result indicates a kServiceNotOffered.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00162_1]}
//@ID{[SWS_CM_EXT_90401]}
//@ID{[SWS_CM_EXT_90437_1]}
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(EventPublisherSerialized_UT, SendType_ErrorNotOffering)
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
        .WillOnce(Return(pipc::ReturnCode::kServiceNotOffered));

    auto send = testPublisher->Send(99);
    ASSERT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kServiceNotOffered);
}

/// @addtogroup EventPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Check that ``Send`` with a sample returns the error ``kServiceNotOffered`` if no offering
///
/// **Test Steps**
///
///  1. Mock computeSerializedSize() of the internal serializer to return 91.
///  2. Mock getE2EHeaderLength() of the internal protector to return 8.
///  3. Mock allocate() of the internal publisher to return a valid sample
///     pointer.
///  4. Mock send() of the internal publisher to return kServiceNotOffered.
///  5. Call Send() with with an sample pointer.
///
/// **Expected Result**
///
///  1. computeSerializedSize() of the internal serializer was called.
///  2. getE2EHeaderLength() of the internal protector was called.
///  3. allocate() of the internal publisher was called.
///  4. The returned result indicates a kServiceNotOffered.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90401]}
//@ID{[SWS_CM_EXT_90437_1]}
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(EventPublisherSerialized_UT, SendSamplePtrWithValue_ErrorNotOffering)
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
        .WillOnce(Return(pipc::ReturnCode::kServiceNotOffered));
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample(sampleBuffer);

    auto send = testPublisher->Send(std::move(sample));
    ASSERT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kServiceNotOffered);
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
