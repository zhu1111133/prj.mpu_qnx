//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// PIPC Mockins
#include "mockins/pipc/loan/SamplePtr.hpp"

// Common config
#include "Configs.hpp"

// Mocks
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
using namespace COMCLIENTFlatBuffer;

namespace com
{
namespace binding_pipc
{
namespace testing
{
/// @defgroup S2SEventPublisher_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: S2SEventPublisher_UT
///     :id: TS_UT_S2SEVENTPUBLISHER
///     :status: accepted
///     :tests: SWS_CM_EXT_90437_1, SWS_CM_EXT_90437_2, SWS_CM_EXT_90438_1,
///             PRS_E2E_EXT_00319_00002
///     :tags: test_interface, test_req_based
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          S2SEventPublisher class.
///
///      **Test Design**
///
///          Call the various member functions of the S2SEventPublisher class.
///
///     .. doxygengroup:: S2SEventPublisher_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class S2SEventPublisher_UT : public ::testing::Test
{
public:
    using SampleType = uint32_t;
    void SetUp()
    {
        commonExpects();
        serializedSample_        = new (serializedBuffer_) binding::SerializedSample();
        mock::MockS2STranslation = &s2sTranslation;
    }
    void TearDown()
    {
        Mock::VerifyAndClearExpectations(&s2sTranslation);
    }

    // initialization function must be called before using testPublisher_ in test cases
    void initialize_event_sender(uint32_t pduLength,
                                 std::vector<ISignalConfig> iSignalConfigs,
                                 bool isConfigurationValid,
                                 std::vector<com::s2s::S2SE2EProtectorConfig> e2eProtectorsCfg = {})
    {
        S2SEventConfig s2sCfg = {pduLength, 0, iSignalConfigs, isConfigurationValid};
        UniquePtr<IS2SSerializer<SampleType>> serializerMock{new IS2SSerializer<SampleType>{}};

        testPublisher_ = std::make_unique<S2SEventPublisher<1, SampleType>>(contextSomeIp,
                                                                            eventCfgSomeIp,
                                                                            s2sCfg,
                                                                            std::move(serializerMock),
                                                                            std::move(e2eProtectorsCfg));
    }

    // Mock s2s translation
    mock::Mock_S2S_Translation s2sTranslation;
    // Signals config
    ISignalConfig config1_ = {"Fire", 0, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    ISignalConfig config2_ = {"Clean", 2, 3, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    std::vector<ISignalConfig> iSignalConfigs_{config1_, config2_};
    // unit under test
    std::unique_ptr<S2SEventPublisher<1, SampleType>> testPublisher_;
    // samples
    SampleType sampleBuffer_[1]{0};
    uint8_t serializedBuffer_[128]{0};
    binding::SerializedSample* serializedSample_;
};

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that offer returns correct value when successful**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with a valid configuration.
///  2. Mock startOffer() of the internal publisher to return kOk.
///  3. Call Offer().
///
/// **Expected Result**
///
///  1. The returned result has a value.
///
/// @endverbatim
TEST_F(S2SEventPublisher_UT, OfferOk)
{
    initialize_event_sender(4, {}, true);
    EXPECT_CALL(testPublisher_->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));

    auto offer = testPublisher_->Offer();
    EXPECT_TRUE(offer.HasValue());
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that offer returns correct error when configuration is
/// invalid**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with an invalid
///     configuration.
///  2. Call Offer().
///
/// **Expected Result**
///
///  1. The returned result indicates a kCommunicationStackError.
///
/// @endverbatim
TEST_F(S2SEventPublisher_UT, Offer_InvalidS2SConfig)
{
    initialize_event_sender(4, {}, false);
    EXPECT_CALL(testPublisher_->publisher_, startOffer).Times(0);

    auto offer = testPublisher_->Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that offer returns correct value on failure**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with a valid configuration.
///  2. Mock startOffer() of the internal publisher to return kGeneralError.
///  3. Call Offer().
///
/// **Expected Result**
///
///  1. The returned result indicates a kCommunicationStackError.
///
/// @endverbatim
TEST_F(S2SEventPublisher_UT, OfferFailed)
{
    initialize_event_sender(4, {}, true);
    EXPECT_CALL(testPublisher_->publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto offer = testPublisher_->Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the behaviour of stopOffer**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with a valid configuration.
///  2. Call StopOffer().
///
/// **Expected Result**
///
///  1. stopOffer() of the internal publisher was called.
///
/// @endverbatim
TEST_F(S2SEventPublisher_UT, StopOffer)
{
    initialize_event_sender(4, {}, true);
    EXPECT_CALL(testPublisher_->publisher_, stopOffer).Times(1);
    testPublisher_->StopOffer();
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that allocate returns a correct value when successful**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with a valid configuration.
///  2. Mock getSampleAllocateePtr() of the internal object storage to return
///     a valid pointer.
///  3. Call Allocate().
///
/// **Expected Result**
///
///  1. The returned result has a value.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90438_1]}
TEST_F(S2SEventPublisher_UT, AllocateOk)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample(sampleBuffer_);

    initialize_event_sender(4, iSignalConfigs_, true);
    EXPECT_CALL(testPublisher_->objectStorage_, getSampleAllocateePtr).WillOnce(Return(sample));

    auto comSample = testPublisher_->Allocate();
    EXPECT_TRUE(comSample.HasValue());
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that allocate returns the correct error on failure**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with a valid configuration.
///  2. Mock getSampleAllocateePtr() of the internal object storage to return
///     an empty pointer.
///  3. Call Allocate().
///
/// **Expected Result**
///
///  1. The returned result indicates a kSampleAllocationFailure.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90438_1 ]}
TEST_F(S2SEventPublisher_UT, AllocateFailed)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample;

    initialize_event_sender(4, iSignalConfigs_, true);
    EXPECT_CALL(testPublisher_->objectStorage_, getSampleAllocateePtr).WillOnce(Return(sample));

    auto comSample = testPublisher_->Allocate();
    EXPECT_FALSE(comSample.HasValue());
    EXPECT_EQ(comSample.Error(), ara::com::ComErrc::kSampleAllocationFailure);
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: S2S invalid configuration - do not send**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with an invalid
///     configuration.
///  2. Call Send().
///
/// **Expected Result**
///
///  1. The returned result indicates a kCommunicationStackError.
///  2. allocate() of the internal publisher was never called.
///  3. send() of the internal publisher was never called.
///
/// @endverbatim
TEST_F(S2SEventPublisher_UT, S2sInvalidConfiguration)
{
    initialize_event_sender(4, {config1_}, false);
    EXPECT_CALL(testPublisher_->publisher_, allocate).Times(0);
    EXPECT_CALL(s2sTranslation, putISignalDataToPdu).Times(0);
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).Times(0);
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(0);

    auto sendRet = testPublisher_->Send(10);
    EXPECT_FALSE(sendRet.HasValue());
    EXPECT_EQ(sendRet.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Error is returned when sending a signal which has a length
/// larger than the configured max serialization size**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with a configuration where
///     the PDU length is larger than the maxSerializationSize.
///  2. Call Send().
///
/// **Expected Result**
///
///  1. The returned result indicates a kCommunicationStackError.
///  2. allocate() of the internal publisher was never called.
///  3. putISignalDataToPdu() was never called.
///  4. GetISignalData() of the internal serializer was never called.
///  5. send() of the internal publisher was never called.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90437_1]}
TEST_F(S2SEventPublisher_UT, SendSampleTypeInsufficientSizeConfiguredForSerialization)
{
    // pduLength is 300 & maxSerializationSize is initialized here with 255
    initialize_event_sender(300u, {config1_}, true);
    EXPECT_CALL(testPublisher_->publisher_, allocate).Times(0);
    EXPECT_CALL(s2sTranslation, putISignalDataToPdu).Times(0);
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).Times(0);
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(0);

    auto send = testPublisher_->Send(*sampleBuffer_);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check correct detection of allocation failure due to not enough
/// free memory**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with a valid configuration.
///  2. Mock allocate() of the internal publisher to return a nullptr.
///  3. Call Send().
///
/// **Expected Result**
///
///  1. The returned result indicates a kSampleAllocationFailure.
///  2. allocate() of the internal publisher was called once.
///  3. putISignalDataToPdu() was never called.
///  4. GetISignalData() of the internal serializer was never called.
///  5. send() of the internal publisher was never called.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90437_1]}
TEST_F(S2SEventPublisher_UT, MemoryFull_allocateFailed)
{
    initialize_event_sender(4, iSignalConfigs_, true);
    EXPECT_CALL(testPublisher_->publisher_, allocate).Times(1).WillOnce(Return(nullptr));
    EXPECT_CALL(s2sTranslation, putISignalDataToPdu).Times(0);
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).Times(0);
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(0);

    auto send = testPublisher_->Send(*sampleBuffer_);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kSampleAllocationFailure);
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check correct detection of GetISignalData failure**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with a valid configuration.
///  2. Mock allocate() of the internal publisher to return a valid pointer.
///  3. Mock GetISignalData() of the internal serializer to return false.
///  4. Call Send().
///
/// **Expected Result**
///
///  1. The returned result indicates a kCommunicationStackError.
///  2. allocate() of the internal publisher was called once.
///  3. putISignalDataToPdu() was never called.
///  4. GetISignalData() of the internal serializer was called once.
///  5. send() of the internal publisher was never called.
///
/// @endverbatim
TEST_F(S2SEventPublisher_UT, GetISignalData_Failed)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> mockedSamplePtr(serializedSample_);

    initialize_event_sender(4, iSignalConfigs_, true);
    EXPECT_CALL(testPublisher_->publisher_, allocate).Times(1).WillOnce(Return(mockedSamplePtr));
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).Times(1).WillOnce(Return(false));
    EXPECT_CALL(s2sTranslation, putISignalDataToPdu).Times(0);
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(0);

    auto send = testPublisher_->Send(*sampleBuffer_);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check correct detection of putISignalDataToPdu failure**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with a valid configuration.
///  2. Mock allocate() of the internal publisher to return a valid pointer.
///  3. Mock GetISignalData() of the internal serializer to return true.
///  4. Mock putISignalDataToPdu() to return false.
///  5. Call Send().
///
/// **Expected Result**
///
///  1. The returned result indicates a kCommunicationStackError.
///  2. allocate() of the internal publisher was called once.
///  3. putISignalDataToPdu() was called once.
///  4. GetISignalData() of the internal serializer was called once.
///  5. send() of the internal publisher was never called.
///
/// @endverbatim
TEST_F(S2SEventPublisher_UT, putISignalDataToPdu_Failed)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> mockedSamplePtr(serializedSample_);

    initialize_event_sender(4, iSignalConfigs_, true);
    EXPECT_CALL(testPublisher_->publisher_, allocate).Times(1).WillOnce(Return(mockedSamplePtr));
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).Times(1).WillOnce(Return(true));
    EXPECT_CALL(s2sTranslation, putISignalDataToPdu).Times(1).WillOnce(Return(false));
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(0);

    auto send = testPublisher_->Send(*sampleBuffer_);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check correct detection of protect failure**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with a valid configuration
///     and one protector.
///  2. Mock allocate() of the internal publisher to return a valid pointer.
///  3. Mock GetISignalData() of the internal serializer to return true.
///  4. Mock putISignalDataToPdu() to return true.
///  5. Mock protect() of the internal protector to return kIncorrectLength.
///  6. Call Send().
///
/// **Expected Result**
///
///  1. The returned result indicates a kCommunicationStackError.
///  2. allocate() of the internal publisher was called once.
///  3. send() of the internal publisher was never called.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(S2SEventPublisher_UT, e2eProtector_kIncorrectLength)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> mockedSamplePtr(serializedSample_);
    std::vector<com::s2s::S2SE2EProtectorConfig> iProtects;
    UniquePtr<e2e::IE2EProtector> mockedProtector{new e2e::IE2EProtector{}};
    com::s2s::S2SE2EProtectorConfig iProtect1 = {0, 15, std::move(mockedProtector)};
    iProtects.push_back(std::move(iProtect1));

    initialize_event_sender(4, iSignalConfigs_, true, std::move(iProtects));
    EXPECT_CALL(testPublisher_->publisher_, allocate).Times(1).WillOnce(Return(mockedSamplePtr));
    EXPECT_CALL(s2sTranslation, putISignalDataToPdu).WillRepeatedly(Return(true));
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).WillRepeatedly(Return(true));
    EXPECT_CALL(*(testPublisher_->e2eProtectorsCfg_.begin()->protector), protect(_, _, _, _))
        .WillRepeatedly(Return(e2e::ProtectStatus::kIncorrectLength));
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(0);

    auto send = testPublisher_->Send(*sampleBuffer_);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check sending one signal with protection**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with a valid configuration
///     and one protector.
///  2. Mock allocate() of the internal publisher to return a valid pointer.
///  3. Mock GetISignalData() of the internal serializer to return true.
///  4. Mock putISignalDataToPdu() to return true.
///  5. Mock protect() of the internal protector to return kOk.
///  6. Call Send().
///
/// **Expected Result**
///
///  1. The returned result has a value.
///  2. allocate() of the internal publisher was called once.
///  3. send() of the internal publisher was called once.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(S2SEventPublisher_UT, e2eProtector_kOk)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> mockedSamplePtr(serializedSample_);
    std::vector<com::s2s::S2SE2EProtectorConfig> iProtects;
    UniquePtr<e2e::IE2EProtector> mockedProtector{new e2e::IE2EProtector{}};
    com::s2s::S2SE2EProtectorConfig iProtect1 = {0, 15, std::move(mockedProtector)};
    iProtects.push_back(std::move(iProtect1));

    initialize_event_sender(4, iSignalConfigs_, true, std::move(iProtects));
    EXPECT_CALL(testPublisher_->publisher_, allocate).Times(1).WillOnce(Return(mockedSamplePtr));
    EXPECT_CALL(s2sTranslation, putISignalDataToPdu).WillRepeatedly(Return(true));
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).WillRepeatedly(Return(true));
    EXPECT_CALL(*(testPublisher_->e2eProtectorsCfg_.begin()->protector), protect(_, _, _, _))
        .WillRepeatedly(Return(e2e::ProtectStatus::kOk));
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(1);

    auto send = testPublisher_->Send(*sampleBuffer_);
    EXPECT_TRUE(send.HasValue());
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check sending one signal**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with one signal
///     configuration.
///  2. Mock allocate() of the internal publisher to return a valid pointer.
///  3. Mock GetISignalData() of the internal serializer to return true.
///  4. Mock putISignalDataToPdu() to return true.
///  5. Call Send().
///
/// **Expected Result**
///
///  1. The returned result has a value.
///  2. allocate() of the internal publisher was called once.
///  3. send() of the internal publisher was called.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90437_1]}
TEST_F(S2SEventPublisher_UT, SendSimpleType)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> mockedSamplePtr(serializedSample_);

    initialize_event_sender(4, {config1_}, true);
    EXPECT_CALL(testPublisher_->publisher_, allocate).WillOnce(Return(mockedSamplePtr));
    EXPECT_CALL(s2sTranslation, putISignalDataToPdu).WillRepeatedly(Return(true));
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).WillRepeatedly(Return(true));
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()));

    auto sendRet = testPublisher_->Send(10);
    EXPECT_TRUE(sendRet.HasValue());
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check sending two signals**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with two signal
///     configurations.
///  2. Mock allocate() of the internal publisher to return a valid pointer.
///  3. Mock GetISignalData() of the internal serializer to return true.
///  4. Mock putISignalDataToPdu() to return true.
///  5. Call Send().
///
/// **Expected Result**
///
///  1. The returned result has a value.
///  2. allocate() of the internal publisher was called once.
///  3. putISignalDataToPdu() was called twice.
///  4. GetISignalData() of the internal serializer was called twice.
///  5. send() of the internal publisher was called.
///
/// @endverbatim
TEST_F(S2SEventPublisher_UT, SendTwoSignals)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> mockedSamplePtr(serializedSample_);

    initialize_event_sender(4, iSignalConfigs_, true);
    EXPECT_CALL(testPublisher_->publisher_, allocate).WillOnce(Return(mockedSamplePtr));
    EXPECT_CALL(s2sTranslation, putISignalDataToPdu).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()));

    auto send = testPublisher_->Send(*sampleBuffer_);
    EXPECT_TRUE(send.HasValue());
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check sending an empty sample pointer**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with a valid configuration.
///  2. Call Send() with an empty sample pointer.
///
/// **Expected Result**
///
///  1. The returned result has a value.
///  2. send() of the internal publisher was never called.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90437_2]}
TEST_F(S2SEventPublisher_UT, SendEmptySamplePtr)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> emptyPtr;
    initialize_event_sender(4, iSignalConfigs_, true);

    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()))
        .Times(0);

    auto send = testPublisher_->Send(std::move(emptyPtr));
    EXPECT_TRUE(send.HasValue());
}

/// @addtogroup S2SEventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that sending a sample pointer returns correct value**
///
/// **Test Steps**
///
///  1. Initialize a new S2SEventPublisher instance with a valid configuration.
///  2. Mock allocate() of the internal publisher to return a valid pointer.
///  3. Mock GetISignalData() of the internal serializer to return true.
///  4. Mock putISignalDataToPdu() to return true.
///  5. Call Send() with a sample pointer.
///
/// **Expected Result**
///
///  1. The returned result has a value.
///  2. send() of the internal publisher was called.
///
/// @endverbatim
TEST_F(S2SEventPublisher_UT, SendSamplePtrOk)
{
    pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample> mockedSerializedSamplePtr(serializedSample_);
    pipc::loan::mock::Mock_SamplePtr<SampleType> mockedSamplePtr(sampleBuffer_);

    initialize_event_sender(4, {config1_}, true);
    EXPECT_CALL(testPublisher_->publisher_, allocate).WillOnce(Return(mockedSerializedSamplePtr));
    EXPECT_CALL(s2sTranslation, putISignalDataToPdu).WillRepeatedly(Return(true));
    EXPECT_CALL(*testPublisher_->s2sSerializer_.get(), GetISignalData).WillRepeatedly(Return(true));
    EXPECT_CALL(testPublisher_->publisher_, send(An<pipc::loan::mock::Mock_SamplePtr<binding::SerializedSample>&&>()));

    auto send = testPublisher_->Send(std::move(mockedSamplePtr));
    EXPECT_TRUE(send.HasValue());
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
