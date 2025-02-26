/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "mockins/pipc/loan/SamplePtr.hpp"
#include "mockins/pipc/rpc/Client.hpp"
#include "mockins/pipc/rpc/LoanClientFireAndForgetUntyped.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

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

///
/// @defgroup MethodClientFireForgetSerialized_UT_tests MethodClientSerialized tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodClientFireForgetSerialized_UT
///     :id: TS_MethodClientFireForgetSerialized_UT
///     :status: accepted
///     :tests: SWS_CM_10462, SWS_CM_90479, SWS_CM_90487, SWS_CM_90488
///
///         **Test Design**
///             Testing the MethodClientFireForgetSerialized Request serialization is working correctly.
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
                                                                                                 methodConfig,
                                                                                                 std::move(asc2),
                                                                                                 std::move(
                                                                                                     tmpE2EProtector));
        EXPECT_CALL(clientUnderTest->methodClientImpl_, isConnected()).WillRepeatedly(Return(true));
    }

    /** @brief context config. */
    config::ipc::DeploymentContext contextIpc{"testServiceIPC", 2, 0x2};

    pipc::session::ProviderId baseId = {1, 2, 0};
    config::ipc::Method methodConfig = {"TestMethod", 1, true, 10000, 10000};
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

/// @addtogroup MethodClientFireForgetSerialized_UT_tests
/// @verbatim embed:rst:leading-slashes
/// **Test Case: For Serialized Fire&Forget - existing input, Method invokes E2E protect() upon request sending **
///
/// **Test Steps**
///     1. Client calls operator()(input)
///
/// **Expected Result:**
///     1. protect() is invoked within operator() execution with the following: messageType kRequest (0) & messageResult
///     kOk (0) & the to-be-protected serialized data
/// @endverbatim
//@ID{[SWS_CM_10462]}
//@ID{[SWS_CM_90479]}
//@ID{[SWS_CM_90487]}
//@ID{[SWS_CM_90488]}
TEST_F(MethodClientFireForgetSerialized_UT, SendProtect)
{
    const std::size_t e2eHeaderLen = 16U;
    binding::SerializedSample serializedRequestArray(e2eHeaderLen + sizeof(Arg0Type) + sizeof(Arg1Type));
    pipc::loan::SamplePtr<Placeholder> requestSample(reinterpret_cast<Placeholder*>(&serializedRequestArray));

    // Expectations for serializer / deserializer
    EXPECT_CALL(*getSerializer1(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg1Type)));
    EXPECT_CALL(*getSerializer0(), computeSerializedSize(_)).WillOnce(Return(sizeof(Arg0Type)));
    EXPECT_CALL(*getSerializer1(), serialize(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*getSerializer0(), serialize(_, _, _)).WillOnce(Return(true));

    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).WillRepeatedly(Return(e2eHeaderLen));

    // SWS_CM_10462, SWS_CM_90487 & SWS_CM_90488 & SWS_CM_90479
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

/** @test Call init and deinit. */
TEST_F(MethodClientFireForgetSerialized_UT, init_deinit)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, doRegistration);
    clientUnderTest->init();

    EXPECT_CALL(clientUnderTest->methodClientImpl_, doUnregistration);
    clientUnderTest->deinit();
}

TEST_F(MethodClientFireForgetSerialized_UT, MethodCallSucceeds)
{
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

TEST_F(MethodClientFireForgetSerialized_UT, MethodCallWithE2EProtectSucceeds)
{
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

TEST_F(MethodClientFireForgetSerialized_UT, SendFailsImplementationFailure)
{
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

TEST_F(MethodClientFireForgetSerialized_UT, SendFailsSerializationTooLarge)
{
    ON_CALL(clientUnderTest->methodClientImpl_, getProviderId()).WillByDefault(ReturnRef(baseId));
    // Expectations for serializer / deserializer
    EXPECT_CALL(*getSerializer1(), computeSerializedSize(_)).WillOnce(Return(5000));
    EXPECT_CALL(*getSerializer0(), computeSerializedSize(_)).WillOnce(Return(5000));

    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(1).WillOnce(Return(8));

    clientUnderTest->operator()(false, 13U);
}

TEST_F(MethodClientFireForgetSerialized_UT, SendFailsAllocationFails)
{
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

TEST_F(MethodClientFireForgetSerialized_UT, SendFailsSerializationFailure)
{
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

TEST_F(MethodClientFireForgetSerialized_UT, SendFailsProtectionFailure)
{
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

TEST_F(MethodClientFireForgetSerialized_UT, availableNoBufferedSample)
{
    EXPECT_CALL(clientUnderTest->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{})).Times(0);
    clientUnderTest->onServerAvailabilityChange(true);
}

TEST_F(MethodClientFireForgetSerialized_UT, availableSendBufferFail)
{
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

TEST_F(MethodClientFireForgetSerialized_UT, availableSendBufferSuccess)
{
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

TEST_F(MethodClientFireForgetSerialized_UT, notAvailableNoSend)
{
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
} // namespace tests
} // namespace binding_pipc
} // namespace com
