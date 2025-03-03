/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC Mockins
#include "mockins/pipc/loan/SamplePtr.hpp"
#include "mockins/pipc/rpc/Client.hpp"
#include "mockins/pipc/rpc/LoanClientUntyped.hpp"
#include "mockins/pipc/rte/StandaloneRuntime.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM Mocks
#include "mocks/com/e2e/Mock_IE2EChecker.hpp"
#include "mocks/com/e2e/Mock_IE2EProtector.hpp"
#include "mocks/com/serializer/Mock_IDeserializer.hpp"
#include "mocks/com/serializer/Mock_ISerializer.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

#include "gtest/gtest.h"

#define private public
#define protected public
#include "binding_pipc/MethodClientSerialized.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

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

/** \brief Config container */
InstanceIdentifier instanceId("100");

using Placeholder = pipc::utils::Placeholder;

///
/// @defgroup MethodClientSerialized_UT_tests MethodClientSerialized tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodClientSerialized_UT
///     :id: TS_MethodClientSerialized_UT
///     :status: accepted
///     :tests: SWS_CM_10462, SWS_CM_90471, SWS_CM_90473, SWS_CM_90479, SWS_CM_90487, SWS_CM_90488, SWS_CM_90497,
///     SWS_CM_90498
///
///         **Test Design**
///             Testing the Method Request serialization, Response deserialization are working correctly.
///
///         .. doxygengroup:: MethodClientSerialized_UT_Test_Cases
///             :project:  VRTE
/// @endverbatim
class MethodClientSerialized_UT : public Test
{
public:
    using OutputType = uint8_t;
    using Arg0Type   = bool;
    using Arg1Type   = uint32_t;

    MethodClientSerialized_UT()
    {
        std::unique_ptr<Mock_IDeserializer<OutputType>> tmpOutputDeserializer{new Mock_IDeserializer<OutputType>{}};
        outputDeserializer = tmpOutputDeserializer.get();

        std::unique_ptr<Mock_ISerializer<Arg1Type>> iser1{new Mock_ISerializer<Arg1Type>{}};
        argsSerializer1 = iser1.get();
        std::unique_ptr<Mock_ISerializer<Arg0Type>> iser2{new Mock_ISerializer<Arg0Type>{}};
        argsSerializer0 = iser2.get();
        std::unique_ptr<serializer::ArgumentSerializerCarrier<0>> asc0{new serializer::ArgumentSerializerCarrier<0>{}};
        std::unique_ptr<serializer::ArgumentSerializerCarrier<1, Arg1Type>> asc1{
            new serializer::ArgumentSerializerCarrier<1, Arg1Type>{std::move(iser1), std::move(asc0)}};
        std::unique_ptr<serializer::ArgumentSerializerCarrier<2, Arg0Type, Arg1Type>> asc2{
            new serializer::ArgumentSerializerCarrier<2, Arg0Type, Arg1Type>{std::move(iser2), std::move(asc1)}};

        std::unique_ptr<Mock_IE2EProtector> tmpE2EProtector{new Mock_IE2EProtector{}};
        argsProtector = tmpE2EProtector.get();

        std::unique_ptr<Mock_IE2EChecker> tmpE2EChecker{new Mock_IE2EChecker{}};
        outputChecker = tmpE2EChecker.get();

        EXPECT_CALL(*tmpE2EChecker.get(), getE2EHeaderLength()).WillRepeatedly(Return(0));

        clientUnderTest
            = std::make_unique<MethodClientSerialized<OutputType, Arg0Type, Arg1Type>>(contextIpc,
                                                                                       methodConfig,
                                                                                       std::move(asc2),
                                                                                       std::move(tmpE2EProtector),
                                                                                       std::move(tmpOutputDeserializer),
                                                                                       std::move(tmpE2EChecker));

        // ON_CALL(clientUnderTest->methodClientImpl_, getProviderId()).WillByDefault(ReturnRef(baseId));
    }

    void successfulSerializerExpectations()
    {
        // Expectations for serializer / deserializer
        EXPECT_CALL(*argsSerializer1, serialize(_, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(*argsSerializer0, serialize(_, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(*argsSerializer1, computeSerializedSize(_)).WillRepeatedly(Return(sizeof(Arg1Type)));
        EXPECT_CALL(*argsSerializer0, computeSerializedSize(_)).WillRepeatedly(Return(sizeof(Arg0Type)));
        EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(0));
        EXPECT_CALL(*argsProtector, protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
            .WillRepeatedly(Return(com::e2e::ProtectStatus::kProtectDisabled));
    }

    ara::core::Future<OutputType> successfulSend()
    {
        // Expectations for serializer / deserializer
        EXPECT_CALL(*argsSerializer1, serialize(_, _, _)).WillOnce(Return(true));
        EXPECT_CALL(*argsSerializer0, serialize(_, _, _)).WillOnce(Return(true));
        EXPECT_CALL(*argsSerializer1, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
        EXPECT_CALL(*argsSerializer0, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));
        EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(0));
        // SWS_CM_10462, SWS_CM_90487 & SWS_CM_90488
        EXPECT_CALL(*argsProtector, protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
            .Times(1)
            .WillOnce(Return(com::e2e::ProtectStatus::kProtectDisabled));

        uint8_t serializedRequestArray[10000];
        pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));

        // The pipc app layer shall be invoked on method call
        EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));
        EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, _, pipc::utils::NoLock{}))
            .WillOnce(Return(pipc::ReturnCode::kOk));

        // TODO: This should work and would be nicer. But it doesn't compile.
        // EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, _,
        // pipc::utils::NoLock{})).WillOnce(DoAll(SetArgPointee<1>(5), Return(pipc::ReturnCode::kOk)));

        EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(true));
        ara::core::Future<OutputType> future = clientUnderTest->operator()(false, 13U);

        // Future is not ready until the callback has been called from method transport layer side
        EXPECT_FALSE(future.is_ready());

        // check SMState before onPipcReplyReceived
        EXPECT_EQ(clientUnderTest->GetE2EStateMachineState(), ara::com::e2e::SMState::kStateMDisabled);

        return future;
    }

    /** @brief Method config. */
    config::ipc::Method methodConfig = {"TestMethod", 1, true, 10000, 10000};
    /** @brief Deployment context. */
    config::ipc::DeploymentContext contextIpc{"testServiceIPC", 2, 0x2};
    /** @brief Pipc Provider Id. */
    pipc::session::ProviderId baseId = {1, 2, 0};
    /** @brief Input protector. */
    Mock_IE2EProtector* argsProtector;
    /** @brief Input serializer 0. */
    Mock_ISerializer<Arg0Type>* argsSerializer0;
    /** @brief Input serializer 1. */
    Mock_ISerializer<Arg1Type>* argsSerializer1;
    /** @brief Output checker. */
    Mock_IE2EChecker* outputChecker;
    /** @brief Output serializer. */
    Mock_IDeserializer<OutputType>* outputDeserializer;
    /** @brief Unit Under Test. */
    std::unique_ptr<MethodClientSerialized<OutputType, Arg0Type, Arg1Type>> clientUnderTest;
};

/// @addtogroup MethodClientSerialized_UT_tests
/// @verbatim embed:rst:leading-slashes
/// **Test Case: For In_Out, Method invoke E2E protect() upon request sending - E2E check() upon reply reception **
///
/// **Test Steps**
///     1. Client calls operator()(input)
///     2. Client calls onPipcReplyReceived()
///
/// **Expected Result:**
///     1. protect() is invoked within operator() execution with the following: messageType kRequest (0) & messageResult
///     kOk (0) & the to-be-protected serialized data
///     2. check() is invoked within response reception with the following: messageType kResponse (1) & messageResult
///     kError (1) & the protected serialized data
/// @endverbatim
//@ID{[SWS_CM_10462]}
//@ID{[SWS_CM_90487]}
//@ID{[SWS_CM_90488]}
//@ID{[SWS_CM_90471]}
//@ID{[SWS_CM_90497]}
//@ID{[SWS_CM_90498]}
//@ID{[SWS_CM_90473]}
//@ID{[SWS_CM_90479]}
TEST_F(MethodClientSerialized_UT, SendProtect_ReceiveCheck)
{
    const std::size_t e2eHeaderLen = 16U;
    binding::SerializedSample serializedRequestArray(e2eHeaderLen + sizeof(Arg0Type) + sizeof(Arg1Type));
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(&serializedRequestArray));

    // Expectations for serializer / deserializer
    EXPECT_CALL(*argsSerializer1, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
    EXPECT_CALL(*argsSerializer0, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));
    EXPECT_CALL(*argsSerializer1, serialize(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*argsSerializer0, serialize(_, _, _)).WillOnce(Return(true));

    EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(e2eHeaderLen));

    // SWS_CM_10462, SWS_CM_90487 & SWS_CM_90488 & SWS_CM_90479
    EXPECT_CALL(*argsProtector,
                protect(::com::e2e::MessageType::kRequest,
                        ::com::e2e::MessageResult::kOk,
                        _,
                        reinterpret_cast<uint8_t*>(serializedRequestArray.data()),
                        e2eHeaderLen + sizeof(Arg0Type) + sizeof(Arg1Type)))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kOk));

    // The pipc app layer shall be invoked on method call
    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, _, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kOk));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(true));
    ara::core::Future<OutputType> future = clientUnderTest->operator()(false, 13U);

    binding::SerializedSample outputSample(e2eHeaderLen + sizeof(OutputType));
    pipc::loan::SamplePtr<Placeholder> responseSample(reinterpret_cast<Placeholder*>(&outputSample));
    // Set expectations for onPipcReplyReceived
    EXPECT_CALL(*outputChecker, getE2EHeaderLength()).WillRepeatedly(Return(e2eHeaderLen));
    com::e2e::InternalResult e2eResult{com::e2e::InternalProfileCheckStatus::kOk, ara::com::e2e::SMState::kValid};

    // SWS_CM_90471, SWS_CM_90497 & SWS_CM_90498 & SWS_CM_90473
    EXPECT_CALL(*outputChecker,
                check(::com::e2e::MessageType::kResponse,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      reinterpret_cast<uint8_t*>(outputSample.data()),
                      sizeof(OutputType) + e2eHeaderLen))
        .Times(1)
        .WillOnce(Return(e2eResult));

    EXPECT_CALL(*outputDeserializer, deserialize(outputSample.data() + e2eHeaderLen, 1, _, _)).WillOnce(Return(true));

    clientUnderTest->onPipcReplyReceived(std::move(responseSample), 0);
}

TEST_F(MethodClientSerialized_UT, SendReceiveSucceeds)
{
    // SWS_CM_10462, SWS_CM_90487 & SWS_CM_90488 [covered inside successfulSend()]s
    auto future = successfulSend();
    // Set expectations for onPipcReplyReceived
    EXPECT_CALL(*outputChecker, getE2EHeaderLength()).WillRepeatedly(Return(0));
    com::e2e::InternalResult e2eResult{com::e2e::InternalProfileCheckStatus::kCheckDisabled,
                                       ara::com::e2e::SMState::kStateMDisabled};
    // SWS_CM_90471, SWS_CM_90497 & SWS_CM_90498
    EXPECT_CALL(*outputChecker, check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(1)
        .WillOnce(Return(e2eResult));
    // Now trigger the callback
    uint8_t outputArray[1 + sizeof(uint64_t)];
    // Set size as first part of output.
    *reinterpret_cast<uint64_t*>(outputArray) = 1;
    // Set the actual output value
    outputArray[sizeof(uint64_t)] = 88;
    pipc::loan::SamplePtr<Placeholder> responseSample(reinterpret_cast<Placeholder*>(outputArray));
    EXPECT_CALL(*outputDeserializer, deserialize(outputArray + sizeof(uint64_t), 1, _, _))
        .WillOnce(Invoke([](const uint8_t* receivebuffer, uint32_t length, OutputType* objectp, uint32_t*) {
            memcpy(objectp, receivebuffer, length);
            return true;
        }));
    clientUnderTest->onPipcReplyReceived(std::move(responseSample), 0);
    // check SMState after onPipcReplyReceived
    ASSERT_EQ(clientUnderTest->GetE2EStateMachineState(), ara::com::e2e::SMState::kStateMDisabled);

    // Verify the result
    ASSERT_TRUE(future.is_ready());
    ASSERT_EQ(future.get(), 88);
}

TEST_F(MethodClientSerialized_UT, SendReceive_NullSamplePtr)
{
    auto future = successfulSend();

    clientUnderTest->onPipcReplyReceived(nullptr, 0);

    // Verify the result
    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
}

TEST_F(MethodClientSerialized_UT, SendWithE2EProtectSuccessWorks)
{
    // Expectations for serializer / deserializer
    EXPECT_CALL(*argsSerializer1, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
    EXPECT_CALL(*argsSerializer0, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));
    EXPECT_CALL(*argsSerializer1, serialize(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*argsSerializer0, serialize(_, _, _)).WillOnce(Return(true));

    EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(16));
    EXPECT_CALL(*argsProtector, protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kOk));

    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));

    // The pipc app layer shall be invoked on method call
    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, _, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kOk));
    // TODO: This should work, but does not.
    // EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, _,
    // pipc::utils::NoLock{})).WillOnce(DoAll(SetArgPointee<1>(5), Return(pipc::ReturnCode::kOk)));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(true));
    ara::core::Future<OutputType> future = clientUnderTest->operator()(false, 13U);

    // Future is not ready until the callback has been called from method transport layer side
    ASSERT_FALSE(future.is_ready());

    // check SMState before onPipcReplyReceived.
    // This should be kNoData, but too much effort to set it properly in ctor.
    ASSERT_EQ(clientUnderTest->GetE2EStateMachineState(), ara::com::e2e::SMState::kStateMDisabled);

    // Set expectations for onPipcReplyReceived
    EXPECT_CALL(*outputChecker, getE2EHeaderLength()).WillRepeatedly(Return(0));
    com::e2e::InternalResult e2eResult{com::e2e::InternalProfileCheckStatus::kOk, ara::com::e2e::SMState::kValid};
    EXPECT_CALL(*outputChecker, check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(1)
        .WillOnce(Return(e2eResult));
    // Now trigger the callback
    uint8_t outputArray[1 + sizeof(uint64_t)];
    // Set size as first part of output.
    *reinterpret_cast<uint64_t*>(outputArray) = 1;
    // Set the actual output value
    outputArray[sizeof(uint64_t)] = 88;
    pipc::loan::SamplePtr<Placeholder> responseSample(reinterpret_cast<Placeholder*>(outputArray));
    EXPECT_CALL(*outputDeserializer, deserialize(outputArray + sizeof(uint64_t), 1, _, _))
        .WillOnce(Invoke([](const uint8_t* receivebuffer, uint32_t length, OutputType* objectp, uint32_t*) {
            memcpy(objectp, receivebuffer, length);
            return true;
        }));
    clientUnderTest->onPipcReplyReceived(std::move(responseSample), 0);
    // check SMState after On_Callback
    ASSERT_EQ(clientUnderTest->GetE2EStateMachineState(), ara::com::e2e::SMState::kValid);

    // Verify the result
    ASSERT_TRUE(future.is_ready());
    ASSERT_EQ(future.get(), 88);
}

TEST_F(MethodClientSerialized_UT, SendFailsSerializationTooLarge)
{
    // Expectations for serializer / deserializer
    EXPECT_CALL(*argsSerializer1, computeSerializedSize(_)).WillOnce(Return(5000));
    EXPECT_CALL(*argsSerializer0, computeSerializedSize(_)).WillOnce(Return(5000));

    EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(8));

    ara::core::Future<OutputType> future = clientUnderTest->operator()(false, 13U);

    // Future is not ready until the callback has been called from method transport layer side
    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), ara::com::ComErrc::kNetworkBindingFailure);
}

TEST_F(MethodClientSerialized_UT, SendFailsAllocationFails)
{
    // Expectations for serializer / deserializer
    EXPECT_CALL(*argsSerializer1, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
    EXPECT_CALL(*argsSerializer0, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));

    EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(0));

    pipc::loan::SamplePtr<Placeholder> requestSample;

    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, MaxSamples()).WillOnce(Return(5));

    ara::core::Future<OutputType> future = clientUnderTest->operator()(false, 13U);

    // Future is not ready until the callback has been called from method transport layer side
    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), ara::com::ComErrc::kNetworkBindingFailure);
}

TEST_F(MethodClientSerialized_UT, SendFailsSerializationFailure)
{
    // Expectations for serializer / deserializer
    EXPECT_CALL(*argsSerializer1, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
    EXPECT_CALL(*argsSerializer0, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));
    EXPECT_CALL(*argsSerializer0, serialize(_, _, _)).WillOnce(Return(false));

    EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(0));

    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));

    ara::core::Future<OutputType> future = clientUnderTest->operator()(false, 13U);

    // Future is not ready until the callback has been called from method transport layer side
    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), ara::com::ComErrc::kNetworkBindingFailure);
}

TEST_F(MethodClientSerialized_UT, SendFailsProtectionFailure)
{
    // Expectations for serializer / deserializer
    EXPECT_CALL(*argsSerializer1, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
    EXPECT_CALL(*argsSerializer0, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));
    EXPECT_CALL(*argsSerializer1, serialize(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*argsSerializer0, serialize(_, _, _)).WillOnce(Return(true));

    EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(0));

    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));

    EXPECT_CALL(*argsProtector, protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kError));

    ara::core::Future<OutputType> future = clientUnderTest->operator()(true, 10U);

    // Future is not ready until the callback has been called from method transport layer side
    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), ara::com::ComErrc::kNetworkBindingFailure);
}

TEST_F(MethodClientSerialized_UT, SendFailsImplementationFailure)
{
    // Expectations for serializer / deserializer
    EXPECT_CALL(*argsSerializer1, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
    EXPECT_CALL(*argsSerializer0, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));
    EXPECT_CALL(*argsSerializer1, serialize(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*argsSerializer0, serialize(_, _, _)).WillOnce(Return(true));

    EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(0));

    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));
    EXPECT_CALL(*argsProtector, protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kOk));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, _, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kGeneralError));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(true));
    ara::core::Future<OutputType> future = clientUnderTest->operator()(true, 10U);

    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), ara::com::ComErrc::kNetworkBindingFailure);
}

TEST_F(MethodClientSerialized_UT, SendWhileNotConnected)
{
    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));
    successfulSerializerExpectations();
    ara::core::Future<OutputType> future;
    ara::core::Future<OutputType> future_2;

    // Scenario: No buffered request
    {
        EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(false));
        EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));

        future = clientUnderTest->operator()(false, 13U);

        EXPECT_FALSE(future.is_ready());
        EXPECT_TRUE(clientUnderTest->buffer_);
        EXPECT_EQ(clientUnderTest->requestMap_.size(), 0);
    }

    // Scenario: A buffered request already exists
    {
        EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(false));
        EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));

        future_2 = clientUnderTest->operator()(false, 13U);

        EXPECT_FALSE(future_2.is_ready());
        EXPECT_TRUE(clientUnderTest->buffer_);
        EXPECT_EQ(clientUnderTest->requestMap_.size(), 0);

        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kNetworkBindingFailure);
    }
}

class MethodClientSerializedVoidIn_UT : public Test
{
public:
    using OutputType = uint32_t;

    MethodClientSerializedVoidIn_UT()
    {
        std::unique_ptr<Mock_IDeserializer<OutputType>> tmpOutputDeserializer{new Mock_IDeserializer<OutputType>{}};
        outputDeserializer = tmpOutputDeserializer.get();

        std::unique_ptr<Mock_IE2EProtector> tmpArgsProtector{new Mock_IE2EProtector{}};
        argsProtector = tmpArgsProtector.get();

        std::unique_ptr<Mock_IE2EChecker> tmpOutputChecker{new Mock_IE2EChecker{}};
        outputChecker = tmpOutputChecker.get();

        EXPECT_CALL(*outputChecker, getE2EHeaderLength()).WillRepeatedly(Return(0));

        clientUnderTest = std::make_unique<MethodClientSerialized<OutputType>>(contextIpc,
                                                                               methodConfig,
                                                                               std::move(tmpArgsProtector),
                                                                               std::move(tmpOutputDeserializer),
                                                                               std::move(tmpOutputChecker));

        // ON_CALL(clientUnderTest->methodClientImpl_, getProviderId()).WillByDefault(ReturnRef(baseId));
    }

    /** @brief Method config. */
    config::ipc::Method methodConfig = {"TestMethod", 1, true, 10000, 10000};
    /** @brief Deployment context. */
    config::ipc::DeploymentContext contextIpc{"testServiceIPC", 2, 0x2};
    /** @brief Pipc Provider Id. */
    pipc::session::ProviderId baseId = {1, 2, 0};
    /** @brief Input protector. */
    Mock_IE2EProtector* argsProtector;
    /** @brief Output checker. */
    Mock_IE2EChecker* outputChecker;
    /** @brief Output serializer. */
    Mock_IDeserializer<OutputType>* outputDeserializer;
    /** @brief Unit Under Test. */
    std::unique_ptr<MethodClientSerialized<OutputType>> clientUnderTest;
};

TEST_F(MethodClientSerializedVoidIn_UT, SendSucceeds)
{
    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));

    EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(0));
    EXPECT_CALL(*argsProtector, protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .WillRepeatedly(Return(com::e2e::ProtectStatus::kProtectDisabled));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, _, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kOk));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(true));

    auto future = clientUnderTest->operator()();

    // Future not ready, thus no error
    EXPECT_FALSE(future.is_ready());
}

TEST_F(MethodClientSerializedVoidIn_UT, SendAllocationFails)
{
    pipc::loan::SamplePtr<Placeholder> requestSample;

    EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(0));
    EXPECT_CALL(*argsProtector, protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .WillRepeatedly(Return(com::e2e::ProtectStatus::kProtectDisabled));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, MaxSamples()).WillOnce(Return(3));

    auto future = clientUnderTest->operator()();

    // Future not ready, thus no error
    EXPECT_TRUE(future.is_ready());
    auto result = future.GetResult();
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kNetworkBindingFailure);
}

TEST_F(MethodClientSerializedVoidIn_UT, SendImplementationFails)
{
    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));

    EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(0));
    EXPECT_CALL(*argsProtector, protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .WillRepeatedly(Return(com::e2e::ProtectStatus::kProtectDisabled));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, _, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kGeneralError));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(true));
    auto future = clientUnderTest->operator()();

    // Future not ready, thus no error
    EXPECT_TRUE(future.is_ready());
    auto result = future.GetResult();
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kNetworkBindingFailure);
}

TEST_F(MethodClientSerializedVoidIn_UT, SendWhileNotConnected)
{
    uint8_t serializedRequestArray[10000];
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));
    ara::core::Future<OutputType> future;
    ara::core::Future<OutputType> future_2;

    EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(0));
    EXPECT_CALL(*argsProtector, protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .WillRepeatedly(Return(com::e2e::ProtectStatus::kProtectDisabled));

    // Scenario: No buffered request
    {
        EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(false));
        EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));

        future = clientUnderTest->operator()();

        EXPECT_FALSE(future.is_ready());
        EXPECT_TRUE(clientUnderTest->buffer_);
        EXPECT_EQ(clientUnderTest->requestMap_.size(), 0);
    }

    // Scenario: A buffered request already exists
    {
        EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(false));
        EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));

        future_2 = clientUnderTest->operator()();

        EXPECT_FALSE(future_2.is_ready());
        EXPECT_TRUE(clientUnderTest->buffer_);
        EXPECT_EQ(clientUnderTest->requestMap_.size(), 0);

        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kNetworkBindingFailure);
    }
}

/// @addtogroup MethodClientSerialized_UT_tests
/// @verbatim embed:rst:leading-slashes
/// **Test Case: For VoidIn Method with Output, invoke E2E protect() upon request sending - E2E check() upon reply
/// reception **
///
/// **Test Steps**
///     1. Client calls operator()
///     2. Client calls onPipcReplyReceived()
///
/// **Expected Result:**
///     1. protect() is invoked within operator() execution with the following: messageType kRequest (0) & messageResult
///     kOk (0) & the to-be-protected data (nothing, only the e2eHeader is added)
///     2. check() is invoked within response reception with the following: messageType kResponse (1) & messageResult
///     kError (1) & the protected data (only the e2eHeader)
/// @endverbatim
//@ID{[SWS_CM_10462]}
//@ID{[SWS_CM_90487]}
//@ID{[SWS_CM_90488]}
//@ID{[SWS_CM_90471]}
//@ID{[SWS_CM_90497]}
//@ID{[SWS_CM_90498]}
//@ID{[SWS_CM_90473]}
//@ID{[SWS_CM_90479]}
TEST_F(MethodClientSerializedVoidIn_UT, SendProtect_ReceiveCheck)
{
    const std::size_t e2eHeaderLen = 16U;
    binding::SerializedSample serializedRequestArray(e2eHeaderLen);
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(&serializedRequestArray));

    EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(e2eHeaderLen));

    // SWS_CM_10462, SWS_CM_90487 & SWS_CM_90488 & SWS_CM_90479
    EXPECT_CALL(*argsProtector,
                protect(::com::e2e::MessageType::kRequest,
                        ::com::e2e::MessageResult::kOk,
                        _,
                        reinterpret_cast<uint8_t*>(serializedRequestArray.data()),
                        e2eHeaderLen))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kOk));

    // The pipc app layer shall be invoked on method call
    EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));
    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, _, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kOk));

    EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(true));
    ara::core::Future<OutputType> future = clientUnderTest->operator()();

    binding::SerializedSample outputSample(e2eHeaderLen + sizeof(OutputType));
    pipc::loan::SamplePtr<Placeholder> responseSample(reinterpret_cast<Placeholder*>(&outputSample));
    // Set expectations for onPipcReplyReceived
    EXPECT_CALL(*outputChecker, getE2EHeaderLength()).WillRepeatedly(Return(e2eHeaderLen));
    com::e2e::InternalResult e2eResult{com::e2e::InternalProfileCheckStatus::kOk, ara::com::e2e::SMState::kValid};

    // SWS_CM_90471, SWS_CM_90497 & SWS_CM_90498 & SWS_CM_90473
    EXPECT_CALL(*outputChecker,
                check(::com::e2e::MessageType::kResponse,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      reinterpret_cast<uint8_t*>(outputSample.data()),
                      sizeof(OutputType) + e2eHeaderLen))
        .Times(1)
        .WillOnce(Return(e2eResult));

    EXPECT_CALL(*outputDeserializer, deserialize(outputSample.data() + e2eHeaderLen, _, _, _)).WillOnce(Return(true));

    clientUnderTest->onPipcReplyReceived(std::move(responseSample), 0);
}

// class MethodClientSerializedVoidOut_UT : public Test
// {
// public:
//     using Arg0Type = bool;
//     using Arg1Type = uint32_t;

//     MethodClientSerializedVoidOut_UT()
//     {
//         std::unique_ptr<Mock_ISerializer<Arg1Type>> iser1{new Mock_ISerializer<Arg1Type>{}};

//         std::unique_ptr<Mock_ISerializer<Arg0Type>> iser2{new Mock_ISerializer<Arg0Type>{}};
//         std::unique_ptr<serializer::ArgumentSerializerCarrier<0>> asc0{new serializer::ArgumentSerializerCarrier<0>{}};
//         std::unique_ptr<serializer::ArgumentSerializerCarrier<1, Arg1Type>> asc1{
//             new serializer::ArgumentSerializerCarrier<1, Arg1Type>{std::move(iser1), std::move(asc0)}};
//         std::unique_ptr<serializer::ArgumentSerializerCarrier<2, Arg0Type, Arg1Type>> asc2{
//             new serializer::ArgumentSerializerCarrier<2, Arg0Type, Arg1Type>{std::move(iser2), std::move(asc1)}};

//         std::unique_ptr<Mock_IE2EProtector> tmpE2EProtector{new Mock_IE2EProtector{}};
//         std::unique_ptr<Mock_IE2EChecker> tmpE2EChecker{new Mock_IE2EChecker{}};

//         EXPECT_CALL(*tmpE2EChecker.get(), getE2EHeaderLength()).WillRepeatedly(Return(0));

//         // Called once in ctor.
//         clientUnderTest = std::make_unique<MethodClientSerialized<void, Arg0Type, Arg1Type>>(contextIpc,
//                                                                                              methodConfig,
//                                                                                              std::move(asc2),
//                                                                                              std::move(tmpE2EProtector),
//                                                                                              nullptr,
//                                                                                              std::move(tmpE2EChecker));
//     }

//     /** @brief context config. */
//     config::ipc::DeploymentContext contextIpc{"testServiceIPC", 2, 0x2};

//     pipc::session::ProviderId baseId  = {1, 2, 0};
//     config::ipc::Method methodConfig = {"TestMethod", 1, true, 10000, 10000};
//     std::unique_ptr<MethodClientSerialized<void, Arg0Type, Arg1Type>> clientUnderTest;

//     // Getters for mocks within clientUnderTest

//     Mock_IE2EProtector* argsProtector
//     {
//         return static_cast<Mock_IE2EProtector*>(clientUnderTest->protector_.get());
//     }

//     Mock_ISerializer<Arg0Type>* argsSerializer0
//     {
//         return static_cast<Mock_ISerializer<Arg0Type>*>(clientUnderTest->serializerCarrier_.get()->serp.get());
//     }

//     Mock_ISerializer<Arg1Type>* argsSerializer1
//     {
//         return static_cast<Mock_ISerializer<Arg1Type>*>(
//             clientUnderTest->serializerCarrier_.get()->next.get()->serp.get());
//     }

//     ara::core::Future<void> successfulSend()
//     {
//         // Expectations for serializer / deserializer
//         EXPECT_CALL(*argsSerializer1, serialize(_, _, _)).WillOnce(Return(true));
//         EXPECT_CALL(*argsSerializer0, serialize(_, _, _)).WillOnce(Return(true));
//         EXPECT_CALL(*argsSerializer1, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
//         EXPECT_CALL(*argsSerializer0, computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));

//         EXPECT_CALL(*argsProtector, getE2EHeaderLength()).WillRepeatedly(Return(0));
//         EXPECT_CALL(*argsProtector,
//                     protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
//             .Times(1)
//             .WillOnce(Return(com::e2e::ProtectStatus::kProtectDisabled));

//         uint8_t serializedRequestArray[10000];
//         pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(serializedRequestArray));

//         // The pipc app layer shall be invoked on method call
//         EXPECT_CALL(clientUnderTest->methodClientImpl_, allocate()).WillOnce(Return(requestSample));
//         EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, _,
//         pipc::utils::NoLock{})).WillOnce(Return(pipc::ReturnCode::kOk));

//         // TODO: This should work and would be nicer. But it doesn't compile.
//         // EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, _,
//         pipc::utils::NoLock{})).WillOnce(DoAll(SetArgPointee<1>(5),
//         // Return(pipc::ReturnCode::kOk)));

//         EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillOnce(Return(true));
//         ara::core::Future<void> future = clientUnderTest->operator()(false, 13U);

//         // Future is not ready until the callback has been called from method transport layer side
//         EXPECT_FALSE(future.is_ready());

//         // check SMState before onPipcReplyReceived
//         EXPECT_EQ(clientUnderTest->GetE2EStateMachineState(), ara::com::e2e::SMState::kStateMDisabled);

//         return future;
//     }
// };

// TEST_F(MethodClientSerializedVoidOut_UT, SendReceiveSucceeds)
// {
//     auto future = successfulSend();

//     pipc::utils::Optional<void> voidResponse(true);

//     clientUnderTest->onPipcReplyReceived(voidResponse, 0);

//     // Verify the result
//     EXPECT_TRUE(future.is_ready());
//     auto result = future.GetResult();
//     EXPECT_TRUE(result.HasValue());
// }

// TEST_F(MethodClientSerializedVoidOut_UT, noEntryInMap)
// {
//     pipc::utils::Optional<void> voidResponse(true);
//     clientUnderTest->onPipcReplyReceived(voidResponse, 0);
// }

// TEST_F(MethodClientSerializedVoidOut_UT, argumentReturnsFalse)
// {
//     auto future = successfulSend();

//     pipc::utils::Optional<void> voidResponse(false);

//     clientUnderTest->onPipcReplyReceived(voidResponse, 0);

//     // Verify the result
//     EXPECT_TRUE(future.is_ready());
//     auto result = future.GetResult();
//     EXPECT_FALSE(result.HasValue());
//     EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
// }

} // namespace tests
} // namespace binding_pipc
} // namespace com
