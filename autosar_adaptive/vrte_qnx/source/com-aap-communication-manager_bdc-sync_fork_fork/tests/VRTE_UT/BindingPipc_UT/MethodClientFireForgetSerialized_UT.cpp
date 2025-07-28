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

// PIPC mockins
#include "mockins/pipc/loan/SamplePtr.hpp"
#include "mockins/pipc/rpc/Client.hpp"
#include "mockins/pipc/rpc/LoanClientFireAndForgetUntyped.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

// Common config
#include "Configs.hpp"

// Unit Under Test
#define protected public
#include "binding_pipc/MethodClientFireForgetSerialized.hpp"
#undef protected

// Other includes

#include "mocks/com/e2e/Mock_IE2EProtector.hpp"
#include "mocks/com/serializer/Mock_ISerializer.hpp"

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <array>
#include <functional>
#include <memory>
#include <string.h>

namespace com
{
namespace binding_pipc
{
namespace tests
{
using namespace ::testing;
using namespace ::ara::com;
using namespace ::com::e2e::testing;
using namespace ::com::serializer::testing;

/// @defgroup MethodClientFireForgetSerialized_UT_Tests MethodClientSerialized tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodClientFireForgetSerialized_UT
///     :id: TS_MethodClientFireForgetSerialized_UT
///     :status: accepted
///     :tests: SWS_CM_EXT_10462_1, SWS_CM_EXT_90001, SWS_CM_EXT_90479_1, SWS_CM_EXT_90487_1, SWS_CM_EXT_90488_1,
///             PRS_E2E_EXT_00319_00002
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing the MethodClientFireForget Request sending is working correctly.
///
///     **Test Design**
///
///         Check the various member functions without output of MethodClientFireForgetSerialized.
///
///         .. doxygengroup:: MethodClientFireForgetSerialized_UT_Test_Cases
///             :project:  VRTE
/// @endverbatim
class MethodClientFireForgetSerialized_UT : public testing::Test
{
public:
    using Arg0Type    = bool;
    using Arg1Type    = uint32_t;
    using Placeholder = pipc::utils::Placeholder;

    MethodClientFireForgetSerialized_UT()
    {
        commonExpects();
        std::unique_ptr<Mock_ISerializer<Arg1Type>> iser1{new Mock_ISerializer<Arg1Type>{}};

        std::unique_ptr<Mock_ISerializer<Arg0Type>> iser2{new Mock_ISerializer<Arg0Type>{}};
        std::unique_ptr<serializer::ArgumentSerializerCarrier<0>> asc0{new serializer::ArgumentSerializerCarrier<0>{}};
        std::unique_ptr<serializer::ArgumentSerializerCarrier<1, Arg1Type>> asc1{
            new serializer::ArgumentSerializerCarrier<1, Arg1Type>{std::move(iser1), std::move(asc0)}};
        std::unique_ptr<serializer::ArgumentSerializerCarrier<2, Arg0Type, Arg1Type>> asc2{
            new serializer::ArgumentSerializerCarrier<2, Arg0Type, Arg1Type>{std::move(iser2), std::move(asc1)}};

        std::unique_ptr<Mock_IE2EProtector> tmpE2EProtector{new Mock_IE2EProtector{}};

        EXPECT_CALL(*tmpE2EProtector.get(), getE2EHeaderLength()).WillRepeatedly(Return(0));
        // Called once in ctor.
        clientUnderTest = std::make_unique<MethodClientFireForgetSerialized<Arg0Type, Arg1Type>>(contextIpc,
                                                                                                 methodCfgIpc,
                                                                                                 std::move(asc2),
                                                                                                 std::move(
                                                                                                     tmpE2EProtector));
        EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillRepeatedly(Return(true));
    }

    pipc::session::ProviderId baseId = {1, 2, 0};
    std::unique_ptr<MethodClientFireForgetSerialized<Arg0Type, Arg1Type>> clientUnderTest;

    Mock_IE2EProtector* getE2eProtector()
    {
        return static_cast<Mock_IE2EProtector*>(clientUnderTest->protector_.get());
    }

    Mock_ISerializer<Arg0Type>* getSerializer0()
    {
        return static_cast<Mock_ISerializer<Arg0Type>*>(clientUnderTest->serializerCarrier_.get()->serp.get());
    }

    Mock_ISerializer<Arg1Type>* getSerializer1()
    {
        return static_cast<Mock_ISerializer<Arg1Type>*>(
            clientUnderTest->serializerCarrier_.get()->next.get()->serp.get());
    }

    void successfulSerializerExpectations()
    {
        // Expectations for serializer / deserializer
        EXPECT_CALL(*getSerializer1(), serialize(_, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(*getSerializer0(), serialize(_, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(*getSerializer1(), computeSerializedSize(_)).WillRepeatedly(Return(sizeof(Arg1Type)));
        EXPECT_CALL(*getSerializer0(), computeSerializedSize(_)).WillRepeatedly(Return(sizeof(Arg0Type)));
        EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).WillRepeatedly(Return(0));
        EXPECT_CALL(*getE2eProtector(),
                    protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
            .WillRepeatedly(Return(com::e2e::ProtectStatus::kProtectDisabled));
    }
};

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Constructor with different deployment**
///
/// **Test Steps**
///
///  1. Create a MethodClientFireForgetSerialized with an IPC method.
///  2. Create a MethodClientFireForgetSerialized with an IMPLICIT method.
///
/// **Expected Result**
///
///  Constructor calls succeed.
///
/// @endverbatim
TEST_F(MethodClientFireForgetSerialized_UT, Constructor)
{
    // IPC checked during UT creation

    clientUnderTest = std::make_unique<MethodClientFireForgetSerialized<Arg0Type, Arg1Type>>(contextImplicit,
                                                                                             methodCfgImplicit,
                                                                                             nullptr,
                                                                                             nullptr);
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: For Serialized Fire&Forget - existing input, Method invokes E2E protect() upon request sending**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///
/// **Expected Result**
///  1. protect() is invoked within operator() execution with the following: messageType kRequest (0) & messageResult
///     kOk (0) & the to-be-protected serialized data.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10462_1]}
//@ID{[SWS_CM_EXT_90479_1]}
//@ID{[SWS_CM_EXT_90487_1]}
//@ID{[SWS_CM_EXT_90488_1]}
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(MethodClientFireForgetSerialized_UT, SendProtect)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isGrantDenied).WillOnce(Return(false));

    const std::size_t e2eHeaderLen = 16U;
    binding::SerializedSample serializedRequestArray(e2eHeaderLen + sizeof(Arg0Type) + sizeof(Arg1Type));
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(&serializedRequestArray));

    // Expectations for serializer / deserializer
    EXPECT_CALL(*getSerializer1(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
    EXPECT_CALL(*getSerializer0(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));
    EXPECT_CALL(*getSerializer1(), serialize(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*getSerializer0(), serialize(_, _, _)).WillOnce(Return(true));

    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).WillRepeatedly(Return(e2eHeaderLen));

    // SWS_CM_EXT_10462_1, SWS_CM_EXT_90487_1 & SWS_CM_EXT_90488_1 & SWS_CM_EXT_90479_1
    EXPECT_CALL(*getE2eProtector(),
                protect(::com::e2e::MessageType::kRequest,
                        ::com::e2e::MessageResult::kOk,
                        _,
                        reinterpret_cast<uint8_t*>(serializedRequestArray.data()),
                        e2eHeaderLen + sizeof(Arg0Type) + sizeof(Arg1Type)))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kOk));

    // The pipc app layer shall be invoked on method call
    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kOk));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(true));
    clientUnderTest->operator()(false, 13U);
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check init and deinit**
///
/// **Test Steps**
///  1. Call init.
///  2. Call deinit.
///
/// **Expected Result**
///  1. doRegistration is called.
///  2. doUnregistration is called.
///
/// @endverbatim
TEST_F(MethodClientFireForgetSerialized_UT, init_deinit)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, doRegistration);
    clientUnderTest->init();

    EXPECT_CALL(clientUnderTest->methodClientImpl_, doUnregistration);
    clientUnderTest->deinit();
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call with input**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///
/// **Expected Result**
///  Expected calls succeed.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(MethodClientFireForgetSerialized_UT, MethodCallSucceeds)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isGrantDenied).WillOnce(Return(false));

    EXPECT_CALL(*getSerializer1(), serialize(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*getSerializer0(), serialize(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*getSerializer1(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
    EXPECT_CALL(*getSerializer0(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));

    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*getE2eProtector(), protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kProtectDisabled));

    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kOk));
    clientUnderTest->operator()(false, 42);
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the () operator buffers data if the PIPC client is not connected**
///
/// **Test Steps**
///  1. Mock serialize() of the serializers to return true and
///     computeSerializedSize() to compute the correct sizes.
///  2. Mock getE2EHeaderLength() of the E2E protector to return 0 and
///     protect() to return kProtectDisabled.
///  3. Mock the PIPC client to allocate a sample of 10000 bytes and
///     isConnected() to return false.
///  4. Call the () operator.
///  5. Verify that sendRequest() of the PIPC client was not called.
///  6. Verify that the stored ``bufferedSamplePtr_`` points to the allocated
///     sample.
///  7. Execute all previous steps once more.
///
/// **Expected Result**
///  Expected calls succeed and the stored ``bufferedSamplePtr_`` points to the allocated
///  sample.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(MethodClientFireForgetSerialized_UT, MethodCallBuffersData)
{
    // Execute twice to overwrite bufferedSamplePtr_
    for (int i = 0; i < 2; ++i)
    {
        EXPECT_CALL(clientUnderTest->methodClientImpl_, isGrantDenied).WillOnce(Return(false));

        EXPECT_CALL(*getSerializer1(), serialize(_, _, _)).WillOnce(Return(true));
        EXPECT_CALL(*getSerializer0(), serialize(_, _, _)).WillOnce(Return(true));
        EXPECT_CALL(*getSerializer1(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
        EXPECT_CALL(*getSerializer0(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));

        EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).WillOnce(Return(0));
        EXPECT_CALL(*getE2eProtector(),
                    protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
            .WillOnce(Return(com::e2e::ProtectStatus::kProtectDisabled));

        uint8_t serializedRequestArray[10000];
        pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));
        EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));

        EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(false));

        EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, _)).Times(0);
        clientUnderTest->operator()(false, 42);

        EXPECT_EQ(clientUnderTest->bufferedSamplePtr_.get(), reinterpret_cast<Placeholder*>(serializedRequestArray));
    }
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call with input and E2EProtect**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///
/// **Expected Result**
///  Expected calls succeed.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(MethodClientFireForgetSerialized_UT, MethodCallWithE2EProtectSucceeds)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isGrantDenied).WillOnce(Return(false));

    // Expectations for serializer / deserializer
    EXPECT_CALL(*getSerializer1(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
    EXPECT_CALL(*getSerializer0(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));
    EXPECT_CALL(*getSerializer1(), serialize(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*getSerializer0(), serialize(_, _, _)).WillOnce(Return(true));

    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(1).WillOnce(Return(16));
    EXPECT_CALL(*getE2eProtector(), protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kOk));

    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kOk));

    clientUnderTest->operator()(false, 42);
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call with input and implementation failure**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///
/// **Expected Result**
///  Expected calls succeed.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(MethodClientFireForgetSerialized_UT, SendFailsImplementationFailure)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isGrantDenied).WillOnce(Return(false));

    EXPECT_CALL(*getSerializer1(), serialize(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*getSerializer0(), serialize(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*getSerializer1(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
    EXPECT_CALL(*getSerializer0(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));

    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*getE2eProtector(), protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kProtectDisabled));

    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kTransportError));
    clientUnderTest->operator()(true, 43);
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call with input and too large serialization**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///
/// **Expected Result**
///  Expected calls succeed.
///
/// @endverbatim
TEST_F(MethodClientFireForgetSerialized_UT, SendFailsSerializationTooLarge)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isGrantDenied).WillOnce(Return(false));

    ON_CALL(clientUnderTest->methodClientImpl_, getProviderId()).WillByDefault(ReturnRef(baseId));
    // Expectations for serializer / deserializer
    EXPECT_CALL(*getSerializer1(), computeSerializedSize(_)).WillOnce(Return(5000));
    EXPECT_CALL(*getSerializer0(), computeSerializedSize(_)).WillOnce(Return(5000));

    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(1).WillOnce(Return(8));

    clientUnderTest->operator()(false, 13U);
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call with input and allocation failure**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///
/// **Expected Result**
///  Expected calls succeed.
///
/// @endverbatim
TEST_F(MethodClientFireForgetSerialized_UT, SendFailsAllocationFails)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isGrantDenied).WillOnce(Return(false));

    ON_CALL(clientUnderTest->methodClientImpl_, getProviderId()).WillByDefault(ReturnRef(baseId));
    // Expectations for serializer / deserializer
    EXPECT_CALL(*getSerializer1(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
    EXPECT_CALL(*getSerializer0(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));

    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(1).WillOnce(Return(0));

    pipc::loan::SamplePtr<Placeholder> requestSample;

    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, MaxSamples()).WillOnce(Return(5));

    clientUnderTest->operator()(false, 13U);
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call with input and serialization failure**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///
/// **Expected Result**
///  Expected calls succeed.
///
/// @endverbatim
TEST_F(MethodClientFireForgetSerialized_UT, SendFailsSerializationFailure)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isGrantDenied).WillOnce(Return(false));

    ON_CALL(clientUnderTest->methodClientImpl_, getProviderId()).WillByDefault(ReturnRef(baseId));
    // Expectations for serializer / deserializer
    EXPECT_CALL(*getSerializer1(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
    EXPECT_CALL(*getSerializer0(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));
    EXPECT_CALL(*getSerializer0(), serialize(_, _, _)).WillOnce(Return(false));

    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(1).WillOnce(Return(0));

    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));

    clientUnderTest->operator()(false, 13U);
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call with input and protection failure**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///
/// **Expected Result**
///  Expected calls succeed.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(MethodClientFireForgetSerialized_UT, SendFailsProtectionFailure)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isGrantDenied).WillOnce(Return(false));

    ON_CALL(clientUnderTest->methodClientImpl_, getProviderId()).WillByDefault(ReturnRef(baseId));
    // Expectations for serializer / deserializer
    EXPECT_CALL(*getSerializer1(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
    EXPECT_CALL(*getSerializer0(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));
    EXPECT_CALL(*getSerializer1(), serialize(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*getSerializer0(), serialize(_, _, _)).WillOnce(Return(true));

    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(1).WillOnce(Return(0));

    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));

    EXPECT_CALL(*getE2eProtector(), protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kError));

    clientUnderTest->operator()(true, 10U);
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if sendRequest is called when no buffered sample is available**
///
/// **Test Steps**
///  1. Client sets server availability to true.
///
/// **Expected Result**
///  sendRequest is not called.
///
/// @endverbatim
TEST_F(MethodClientFireForgetSerialized_UT, availableNoBufferedSample)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{})).Times(0);
    clientUnderTest->onServerAvailabilityChange(true);
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: sendRequest is called with failure when buffered sample is available**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///  2. Client sets server availability to true.
///
/// **Expected Result**
///  sendRequest is called.
///
/// @endverbatim
TEST_F(MethodClientFireForgetSerialized_UT, availableSendBufferFail)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isGrantDenied).WillOnce(Return(false));

    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));
    successfulSerializerExpectations();

    // buffer a request
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(false));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));
    clientUnderTest->operator()(false, 13U);

    // available but sendRequest not ok
    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kNotConnected));
    clientUnderTest->onServerAvailabilityChange(true);
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: sendRequest is called without failure when buffered sample is available**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///  2. Client sets server availability to true.
///
/// **Expected Result**
///  sendRequest is called.
///
/// @endverbatim
TEST_F(MethodClientFireForgetSerialized_UT, availableSendBufferSuccess)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isGrantDenied).WillOnce(Return(false));

    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));
    successfulSerializerExpectations();

    // buffer a request
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(false));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));
    clientUnderTest->operator()(false, 13U);

    // available and sendRequest is ok
    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kOk));
    clientUnderTest->onServerAvailabilityChange(true);
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: sendRequest is not called when buffered sample is available but server is not**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///  2. Client sets server availability to true.
///
/// **Expected Result**
///  sendRequest is not called.
///
/// @endverbatim
TEST_F(MethodClientFireForgetSerialized_UT, notAvailableNoSend)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isGrantDenied).WillOnce(Return(false));

    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));
    successfulSerializerExpectations();

    // buffer a request
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(false));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));
    clientUnderTest->operator()(false, 13U);

    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{})).Times(0);
    clientUnderTest->onServerAvailabilityChange(false);
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Method call with input after connection loss**
///
/// **Test Steps**
///
///  1. Set the server availability to true.
///  2. Simulate a disconnect by setting the server availability to false.
///  3. Perform a method call via the client.
///
/// **Expected Result**
///
///  1. If server is not available, send_request should not be called.
///  2. The internal buffer of the client does not store a sample.
///
/// @endverbatim
TEST_F(MethodClientFireForgetSerialized_UT, discardCallAfterDisconnect)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isGrantDenied).WillOnce(Return(false));

    // Make the server available
    clientUnderTest->onServerAvailabilityChange(true);

    // Disconnect
    clientUnderTest->onServerAvailabilityChange(false);

    // Call the method
    uint8_t serializedRequestArray[100];
    pipc::loan::SamplePtr<Placeholder> samplePtr(reinterpret_cast<Placeholder*>(serializedRequestArray));
    successfulSerializerExpectations();

    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(ByMove(std::move(samplePtr))));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_)).Times(0);
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(false));
    clientUnderTest->operator()(false, 11u);

    EXPECT_EQ(clientUnderTest->bufferedSamplePtr_.get(), nullptr);
}

/// @addtogroup MethodClientFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call with input and IAM grant deny**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///
/// **Expected Result**
///  Call is discarded since grant was denied.
///
/// @endverbatim
TEST_F(MethodClientFireForgetSerialized_UT, iamDeny)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isGrantDenied).WillOnce(Return(true));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).Times(0);
    clientUnderTest->operator()(false, 1337U);
}

} // namespace tests
} // namespace binding_pipc
} // namespace com
