//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//============================================================================================

// PIPC Mockins
#include "mockins/pipc/loan/SamplePtr.hpp"
#include "mockins/pipc/rpc/Client.hpp"
#include "mockins/pipc/rpc/LoanClientUntyped.hpp"
#include "mockins/pipc/rte/StandaloneRuntime.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// Common config
#include "Configs.hpp"

// COM Mockins
#include "mockins/com/serializer/AppErrorSerializers.hpp"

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
#include "binding_pipc/MethodClientSerializedBase.hpp"
#undef private
#undef protected

// other includes
#include "ara/core/error_code.h"

#include "gtest/gtest.h"
#include <limits>

namespace com
{
namespace binding_pipc
{
namespace tests
{
using namespace ::testing;
using namespace ::ara::com;
using namespace ::ara::com::e2e;
using namespace ::com::e2e::testing;
using namespace ::com::serializer::testing;

/** @brief Test error domain to create error codes*/
class TestErrorDomain final : public ara::core::ErrorDomain
{
public:
    TestErrorDomain(ara::core::ErrorDomain::IdType kId) noexcept : ara::core::ErrorDomain(kId)
    {
    }

    char const* Name() const noexcept override
    {
        return "TestErrorDomain";
    }

    /// @traceid{SWS_CORE_00443}
    char const* Message(ara::core::ErrorDomain::CodeType) const noexcept override
    {
        return "error";
    }

    void ThrowAsException(ara::core::ErrorCode const&) const noexcept(false) override
    {
    }
};

/** @brief Global test error domain */
TestErrorDomain ted{42};

/** @brief Stubbed function for app error resolution */
ara::core::ErrorCode stubResolveAppError(uint64_t, uint32_t)
{
    return (ara::core::ErrorCode(1, ted));
}

/** @brief MethodClientSerializedBase with stubbed operator(). */
template<typename TOutput, typename... TArgs>
class TestMethodClientSerializedBase : public MethodClientSerializedBase<TOutput, TArgs...>
{
    using BaseClass = MethodClientSerializedBase<TOutput, TArgs...>;

public:
    using BaseClass::BaseClass;

    ara::core::Future<TOutput> operator()(const TArgs...)
    {
        return ara::core::Future<TOutput>{};
    }
};

/// @defgroup MethodClientSerializedBase_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodClientSerializedBase_UT
///     :id: TS_UT_MethodClientSerializedBase
///     :status: accepted
///     :tests: SWS_CM_EXT_00200, SWS_CM_EXT_10371_1, SWS_CM_EXT_90472_1, SWS_CM_EXT_90472_2, SWS_CM_EXT_10444,
///             PRS_E2E_EXT_00319_00001
///     :tags: test_req_based, test_equi_class, test_boundary, test_interface
///
///     **Test Method Rationale**
///
///     - equivalence class testing: applicable, 2 method clients are used (non-void and void return).
///     - boundary testing: applicable, we are checking right boundaries for the sample size in case of wrap/data loss.
///     - requirements testing: applicable, we are testing SWS_CM requirements.
///     - interface testing: applicable, all MethodClientSerializedBase methods are fully tested.
///
///      **Test Scope**
///
///          This unit test cases verify the functionality of MethodClientSerializedBase.
///
///      **Test Design**
///
///          Check the creation of a new MethodClientSerializedBase instance and call various
///          member functions.
///
///         .. doxygengroup:: MethodClientSerializedBase_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class MethodClientSerializedBase_UT : public Test
{
public:
    using OutputType            = int;
    using VoidOutput            = void;
    using Arg0Type              = bool;
    using Placeholder           = pipc::utils::Placeholder;
    using TestClient            = TestMethodClientSerializedBase<OutputType, Arg0Type>;
    using TestClient1           = TestMethodClientSerializedBase<VoidOutput, Arg0Type>;
    using E2EResult             = com::e2e::InternalResult;
    using E2EProfileCheckStatus = com::e2e::InternalProfileCheckStatus;

    MethodClientSerializedBase_UT()
    {
        commonExpects();
        std::unique_ptr<Mock_IDeserializer<OutputType>> tmpOutputDeserializer{new Mock_IDeserializer<OutputType>{}};
        outputDeserializer = tmpOutputDeserializer.get();

        std::unique_ptr<Mock_IDeserializer<VoidOutput>> tmpOutputDeserializer1{new Mock_IDeserializer<VoidOutput>{}};
        outputDeserializer1 = tmpOutputDeserializer1.get();

        std::unique_ptr<Mock_IE2EProtector> tmpArgsProtector{new Mock_IE2EProtector{}};
        argsProtector = tmpArgsProtector.get();

        std::unique_ptr<Mock_IE2EChecker> tmpOutputChecker{new Mock_IE2EChecker{}};
        outputChecker = tmpOutputChecker.get();

        EXPECT_CALL(*outputChecker, getE2EHeaderLength()).WillRepeatedly(Return(0));

        com::serializer::mock::MockAppErrorSerializers = &appErrorSerializerMock;

        testClient = std::make_unique<TestMethodClientSerializedBase<OutputType, Arg0Type>>(contextIpc,
                                                                                            methodCfgIpc,
                                                                                            std::move(
                                                                                                tmpOutputDeserializer),
                                                                                            std::move(tmpArgsProtector),
                                                                                            std::move(tmpOutputChecker),
                                                                                            stubResolveAppError);
        // For void return method
        std::unique_ptr<Mock_IE2EChecker> tmpOutputChecker1{new Mock_IE2EChecker{}};
        outputChecker1 = tmpOutputChecker1.get();

        EXPECT_CALL(*outputChecker1, getE2EHeaderLength()).WillRepeatedly(Return(0));

        testClient1
            = std::make_unique<TestMethodClientSerializedBase<VoidOutput, Arg0Type>>(contextIpc,
                                                                                     methodCfgIpc,
                                                                                     std::move(tmpOutputDeserializer1),
                                                                                     std::move(tmpArgsProtector),
                                                                                     std::move(tmpOutputChecker1),
                                                                                     stubResolveAppError);
    }

    /** @brief Helper function to test E2E errors in onPipcReplyReceived. */
    void onPipcReplyReceivedE2EFailure(::com::e2e::MessageResult msgResult,
                                       E2EResult e2eResult,
                                       bool isAppError,
                                       ara::com::e2e::E2EErrc expectedReturnError)
    {
        // Set up a request info
        auto future = testClient->requestMap_[0].promise.get_future();

        // Set expectations for the mocks
        EXPECT_CALL(*outputChecker, getE2EHeaderLength()).WillRepeatedly(Return(0));
        EXPECT_CALL(*outputChecker, check(::com::e2e::MessageType::kResponse, msgResult, _, _, _))
            .Times(1)
            .WillOnce(Return(e2eResult));

        // Now trigger the callback
        uint8_t outputArray[1 + sizeof(uint64_t)];
        pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(outputArray));
        testClient->onPipcReplyReceived(std::move(replySample), 0, isAppError);

        EXPECT_EQ(testClient->GetE2EStateMachineState(), e2eResult.smStatus);
        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), expectedReturnError);
    }

    /** @brief E2E Header length used in some of the testcases. */
    const std::size_t e2eHeaderLen = 16U;
    /** @brief Input protector. */
    Mock_IE2EProtector* argsProtector;
    /** @brief Output checker. */
    Mock_IE2EChecker* outputChecker;
    /** @brief Output checker for void output. */
    Mock_IE2EChecker* outputChecker1;
    /** @brief Output serializer. */
    Mock_IDeserializer<OutputType>* outputDeserializer;
    /** @brief Output serializer for void-return method. */
    Mock_IDeserializer<VoidOutput>* outputDeserializer1;
    /** @brief Mocked app error serializer */
    com::serializer::mock::Mock_AppErrorSerializers appErrorSerializerMock;
    /** @brief Unit Under Test. */
    std::unique_ptr<TestMethodClientSerializedBase<OutputType, Arg0Type>> testClient;
    /** @brief Unit Under Test for void-return method. */
    std::unique_ptr<TestMethodClientSerializedBase<VoidOutput, Arg0Type>> testClient1;
};

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check constructors**
///
/// **Test Steps**
///  1. Call constructor with and without E2E checker for IPC deployment.
///  2. Call constructor with and without E2E checker for IMPLICIT deployment.
///
/// **Expected Result**
///  getE2EHeaderLength is called once.
///
/// @endverbatim
TEST_F(MethodClientSerializedBase_UT, Constructors)
{
    // IPC
    {
        // Construct without an E2E checker
        TestMethodClientSerializedBase<OutputType, Arg0Type> tmp0{contextIpc,
                                                                  methodCfgIpc,
                                                                  nullptr,
                                                                  nullptr,
                                                                  nullptr,
                                                                  nullptr};

        // Construct without an E2E checker for void output
        TestMethodClientSerializedBase<VoidOutput, Arg0Type> tmp01{contextIpc,
                                                                   methodCfgIpc,
                                                                   nullptr,
                                                                   nullptr,
                                                                   nullptr,
                                                                   nullptr};

        // Construct with an E2E checker
        std::unique_ptr<Mock_IE2EChecker> tmpOutputChecker{new Mock_IE2EChecker{}};
        EXPECT_CALL(*tmpOutputChecker, getE2EHeaderLength()).WillOnce(Return(16));
        TestMethodClientSerializedBase<OutputType, Arg0Type> tmp1{contextIpc,
                                                                  methodCfgIpc,
                                                                  nullptr,
                                                                  nullptr,
                                                                  std::move(tmpOutputChecker),
                                                                  nullptr};

        // Construct with an E2E checker for void output
        std::unique_ptr<Mock_IE2EChecker> tmpOutputChecker1{new Mock_IE2EChecker{}};
        EXPECT_CALL(*tmpOutputChecker1, getE2EHeaderLength()).WillOnce(Return(16));
        TestMethodClientSerializedBase<VoidOutput, Arg0Type> tmp11{contextIpc,
                                                                   methodCfgIpc,
                                                                   nullptr,
                                                                   nullptr,
                                                                   std::move(tmpOutputChecker1),
                                                                   nullptr};
    }

    // Implicit
    {
        // Construct without an E2E checker
        TestMethodClientSerializedBase<OutputType, Arg0Type> tmp0{contextImplicit,
                                                                  methodCfgImplicit,
                                                                  nullptr,
                                                                  nullptr,
                                                                  nullptr,
                                                                  nullptr};

        // Construct without an E2E checker for void output
        TestMethodClientSerializedBase<VoidOutput, Arg0Type> tmp01{contextImplicit,
                                                                   methodCfgImplicit,
                                                                   nullptr,
                                                                   nullptr,
                                                                   nullptr,
                                                                   nullptr};

        // Construct with an E2E checker
        std::unique_ptr<Mock_IE2EChecker> tmpOutputChecker{new Mock_IE2EChecker{}};
        EXPECT_CALL(*tmpOutputChecker, getE2EHeaderLength()).WillOnce(Return(16));
        TestMethodClientSerializedBase<OutputType, Arg0Type> tmp1{contextImplicit,
                                                                  methodCfgImplicit,
                                                                  nullptr,
                                                                  nullptr,
                                                                  std::move(tmpOutputChecker),
                                                                  nullptr};

        // Construct with an E2E checker for void output
        std::unique_ptr<Mock_IE2EChecker> tmpOutputChecker1{new Mock_IE2EChecker{}};
        EXPECT_CALL(*tmpOutputChecker1, getE2EHeaderLength()).WillOnce(Return(16));
        TestMethodClientSerializedBase<VoidOutput, Arg0Type> tmp11{contextImplicit,
                                                                   methodCfgImplicit,
                                                                   nullptr,
                                                                   nullptr,
                                                                   std::move(tmpOutputChecker1),
                                                                   nullptr};
    }
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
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
TEST_F(MethodClientSerializedBase_UT, init_deinit)
{
    EXPECT_CALL(testClient->methodClientImpl_, doRegistration);
    testClient->init();

    EXPECT_CALL(testClient->methodClientImpl_, doUnregistration);
    testClient->deinit();
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Reply reception with unknown request id**
///
/// **Test Steps**
///  1. Receive a reply with unknown request id.
///
/// **Expected Result**
///   The future is not ready.
///
/// @endverbatim
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_Err_UnknownRequestId)
{
    auto future = testClient->requestMap_[1].promise.get_future();
    testClient->onPipcReplyReceived(nullptr, 0, false);
    ASSERT_FALSE(future.is_ready());
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Reply reception with unknown request id for void-return method**
///
/// **Test Steps**
///  1. Receive a reply with unknown request id.
///
/// **Expected Result**
///   The future is not ready.
///
/// @endverbatim
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_Err_UnknownRequestId_VoidRet)
{
    auto future = testClient1->requestMap_[1].promise.get_future();
    testClient1->onPipcReplyReceived(nullptr, 0, false);
    ASSERT_FALSE(future.is_ready());
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Reply reception with invalid sample pointer**
///
/// **Test Steps**
///  1. Receive a reply with invalid sample pointer.
///
/// **Expected Result**
///  The future is ready and contains the error ara::com::ComErrc::kCommunicationStackError.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10371_1]}
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_Err_InvalidSamplePtr)
{
    auto future = testClient->requestMap_[0].promise.get_future();
    testClient->onPipcReplyReceived(nullptr, 0, false);
    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Reply reception with invalid sample pointer for void-return method**
///
/// **Test Steps**
///  1. Receive a reply with invalid sample pointer.
///
/// **Expected Result**
///  The future is ready and contains the error ara::com::ComErrc::kCommunicationStackError.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10371_1]}
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_Err_InvalidSamplePtr_VoidRet)
{
    auto future = testClient1->requestMap_[0].promise.get_future();
    testClient1->onPipcReplyReceived(nullptr, 0, false);
    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Reply reception with E2E failures**
///
/// **Test Steps**
///  1. Receive various replies with E2E failures.
///
/// **Expected Result**
///  For each reply, the future is ready and contains the according error.
///
/// @endverbatim
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_Err_E2E)
{
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kError, ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(::com::e2e::MessageResult::kOk, e2eResult, false, ara::com::e2e::E2EErrc::kError);
    }
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kNotAvailable, ara::com::e2e::SMState::kNoData};
        onPipcReplyReceivedE2EFailure(::com::e2e::MessageResult::kOk,
                                      e2eResult,
                                      false,
                                      ara::com::e2e::E2EErrc::kNotAvailable);
    }
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kNoNewData, ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(::com::e2e::MessageResult::kOk,
                                      e2eResult,
                                      false,
                                      ara::com::e2e::E2EErrc::kNoNewData);
    }
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kRepeated, ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(::com::e2e::MessageResult::kOk,
                                      e2eResult,
                                      false,
                                      ara::com::e2e::E2EErrc::kRepeated);
    }
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kWrongSequence, ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(::com::e2e::MessageResult::kOk,
                                      e2eResult,
                                      false,
                                      ara::com::e2e::E2EErrc::kWrongSequence);
    }
    {
        E2EResult e2eResult{static_cast<E2EProfileCheckStatus>(42), ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(::com::e2e::MessageResult::kOk, e2eResult, false, ara::com::e2e::E2EErrc::kError);
    }

    // Application Error
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kError, ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(::com::e2e::MessageResult::kError,
                                      e2eResult,
                                      true,
                                      ara::com::e2e::E2EErrc::kError);
    }
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kNotAvailable, ara::com::e2e::SMState::kNoData};
        onPipcReplyReceivedE2EFailure(::com::e2e::MessageResult::kError,
                                      e2eResult,
                                      true,
                                      ara::com::e2e::E2EErrc::kNotAvailable);
    }
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kNoNewData, ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(::com::e2e::MessageResult::kError,
                                      e2eResult,
                                      true,
                                      ara::com::e2e::E2EErrc::kNoNewData);
    }
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kRepeated, ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(::com::e2e::MessageResult::kError,
                                      e2eResult,
                                      true,
                                      ara::com::e2e::E2EErrc::kRepeated);
    }
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kWrongSequence, ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(::com::e2e::MessageResult::kError,
                                      e2eResult,
                                      true,
                                      ara::com::e2e::E2EErrc::kWrongSequence);
    }
    {
        E2EResult e2eResult{static_cast<E2EProfileCheckStatus>(42), ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(::com::e2e::MessageResult::kError,
                                      e2eResult,
                                      true,
                                      ara::com::e2e::E2EErrc::kError);
    }
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Reply reception with deserialization errors**
///
/// **Test Steps**
///  1. Receive a reply with a failure during deserialization.
///
/// **Expected Result**
///  The future is ready and contains the error ara::com::ComErrc::kCommunicationStackError.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10444]}
/// @ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_Err_Deserializer)
{
    uint8_t outputArray[1 + sizeof(uint64_t)];
    auto& sample = *reinterpret_cast<binding::SerializedSample*>(outputArray);
    sample.resize(sizeof(sample));
    pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(outputArray));
    auto future = testClient->requestMap_[0].promise.get_future();
    E2EResult e2eOk{E2EProfileCheckStatus::kOk, SMState::kValid};

    EXPECT_CALL(*outputChecker, check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, _))
        .WillOnce(Return(e2eOk));
    EXPECT_CALL(*outputDeserializer, deserialize).WillOnce(Return(false));
    testClient->onPipcReplyReceived(std::move(replySample), 0, false);

    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kNetworkBindingFailure);
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Reply reception without failures**
///
/// **Test Steps**
///  1. Receive a valid reply with E2E disabled.
///  2. Receive a valid reply with E2E enabled.
///
/// **Expected Result**
///  The futures are ready and contain a value.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90472_1]}
/// @ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_Ok)
{
    EXPECT_CALL(*outputChecker, getE2EHeaderLength()).WillRepeatedly(Return(e2eHeaderLen));
    binding::SerializedSample outputSample(e2eHeaderLen + sizeof(OutputType));

    // Call with E2E disabled
    {
        pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(&outputSample));
        auto future = testClient->requestMap_[0].promise.get_future();
        E2EResult e2eDisabled{E2EProfileCheckStatus::kCheckDisabled, SMState::kValid};

        EXPECT_CALL(*outputChecker, check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, _))
            .WillOnce(Return(e2eDisabled));
        EXPECT_CALL(*outputDeserializer, deserialize(outputSample.data() + e2eHeaderLen, _, _, _))
            .WillOnce([](auto, auto, OutputType* value, auto) {
                *value = 1337;
                return true;
            });
        testClient->onPipcReplyReceived(std::move(replySample), 0, false);

        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_TRUE(result.HasValue());
        EXPECT_EQ(result.Value(), 1337);
    }

    // Call with E2E ok
    {
        pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(&outputSample));
        auto future = testClient->requestMap_[0].promise.get_future();
        E2EResult e2eOk{E2EProfileCheckStatus::kOk, SMState::kValid};

        EXPECT_CALL(*outputChecker, check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, _))
            .WillOnce(Return(e2eOk));
        EXPECT_CALL(*outputDeserializer, deserialize(outputSample.data() + e2eHeaderLen, _, _, _))
            .WillOnce([](auto, auto, OutputType* value, auto) {
                *value = 1337;
                return true;
            });
        testClient->onPipcReplyReceived(std::move(replySample), 0, false);

        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_TRUE(result.HasValue());
        EXPECT_EQ(result.Value(), 1337);
    }
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Reply reception without failures for void-return method**
///
/// **Test Steps**
///  1. Receive a valid reply with E2E disabled.
///  2. Receive a valid reply with E2E enabled.
///
/// **Expected Result**
///  The futures are ready and contain a value.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90472_1]}
/// @ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_Ok_VoidRet)
{
    EXPECT_CALL(*outputChecker1, getE2EHeaderLength()).WillRepeatedly(Return(e2eHeaderLen));
    binding::SerializedSample outputSample(e2eHeaderLen);

    // Call with E2E disabled
    {
        uint8_t outputArray[1 + sizeof(uint64_t)];
        pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(outputArray));
        auto future = testClient1->requestMap_[0].promise.get_future();
        E2EResult e2eDisabled{E2EProfileCheckStatus::kCheckDisabled, SMState::kValid};

        EXPECT_CALL(*outputChecker1, check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, _))
            .WillOnce(Return(e2eDisabled));
        EXPECT_CALL(*outputDeserializer1, deserialize(outputSample.data() + e2eHeaderLen, _, _, _)).Times(0);
        testClient1->onPipcReplyReceived(std::move(replySample), 0, false);

        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_TRUE(result.HasValue());
    }

    // Call with E2E ok
    {
        uint8_t outputArray[1 + sizeof(uint64_t)];
        pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(outputArray));
        auto future = testClient1->requestMap_[0].promise.get_future();
        E2EResult e2eOk{E2EProfileCheckStatus::kOk, SMState::kValid};

        EXPECT_CALL(*outputChecker1, check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, _))
            .WillOnce(Return(e2eOk));
        EXPECT_CALL(*outputDeserializer1, deserialize(outputSample.data() + e2eHeaderLen, _, _, _)).Times(0);
        testClient1->onPipcReplyReceived(std::move(replySample), 0, false);

        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_TRUE(result.HasValue());
    }
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Reply reception containing an application error**
///
/// **Test Steps**
///  1. Call check() in E2E ok. Receive a valid reply containing an app error which can be deserialized.
///  2. Call check() in E2E disabled. Receive a valid reply containing an app error which can be deserialized.
///  3. Receive a valid reply containing an app error which could not be deserialized.
///
/// **Expected Result**
///  1. check() returns E2E ok. The future is ready and contains the known ErrorCode.
///  2. check() returns E2E disabled. The future is ready and contains the known ErrorCode.
///  3. The future is ready and contains a general kCommunicationStackError.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10371_1, SWS_CM_EXT_90472_2]}
/// @ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_AppError)
{
    EXPECT_CALL(*outputChecker, getE2EHeaderLength()).WillRepeatedly(Return(e2eHeaderLen));
    binding::SerializedSample outputSample(e2eHeaderLen + sizeof(OutputType));

    // Deserialization of application error succeeds (Call with E2E ok)
    {
        pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(&outputSample));
        auto future = testClient->requestMap_[0].promise.get_future();
        E2EResult e2eOk{E2EProfileCheckStatus::kOk, SMState::kValid};
        EXPECT_CALL(*outputChecker,
                    check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kError, _, _, _))
            .WillOnce(Return(e2eOk));
        // Deserialization succeeds
        EXPECT_CALL(appErrorSerializerMock, appErrorDeserialize(_, outputSample.data() + e2eHeaderLen, _, _))
            .WillOnce(Return(true));

        testClient->onPipcReplyReceived(std::move(replySample), 0, true);

        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::core::ErrorCode(1, ted));
    }

    // Deserialization of application error succeeds (Call with E2E disabled)
    {
        pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(&outputSample));
        auto future = testClient->requestMap_[0].promise.get_future();
        E2EResult e2eDisabled{E2EProfileCheckStatus::kCheckDisabled, SMState::kValid};
        EXPECT_CALL(*outputChecker,
                    check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kError, _, _, _))
            .WillOnce(Return(e2eDisabled));
        // Deserialization succeeds
        EXPECT_CALL(appErrorSerializerMock, appErrorDeserialize(_, outputSample.data() + e2eHeaderLen, _, _))
            .WillOnce(Return(true));

        testClient->onPipcReplyReceived(std::move(replySample), 0, true);

        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::core::ErrorCode(1, ted));
    }

    // Deserialization of application error fails
    {
        pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(&outputSample));
        auto future = testClient->requestMap_[0].promise.get_future();
        E2EResult e2eOk{E2EProfileCheckStatus::kOk, SMState::kValid};
        EXPECT_CALL(*outputChecker,
                    check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kError, _, _, _))
            .WillOnce(Return(e2eOk));
        // Deserialization fails
        EXPECT_CALL(appErrorSerializerMock, appErrorDeserialize(_, outputSample.data() + e2eHeaderLen, _, _))
            .WillOnce(Return(false));

        testClient->onPipcReplyReceived(std::move(replySample), 0, true);

        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError));
    }
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Reply reception containing an application error for void-return method**
///
/// **Test Steps**
///  1. Call check() in E2E ok. Receive a valid reply containing an app error which can be deserialized.
///  2. Call check() in E2E disabled. Receive a valid reply containing an app error which can be deserialized.
///  3. Receive a valid reply containing an app error which could not be deserialized.
///
/// **Expected Result**
///  1. check() returns E2E ok. The future is ready and contains the known ErrorCode.
///  2. check() returns E2E disabled. The future is ready and contains the known ErrorCode.
///  3. The future is ready and contains a general kCommunicationStackError.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10371_1, SWS_CM_EXT_90472_2]}
/// @ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_AppError_VoidRet)
{
    EXPECT_CALL(*outputChecker1, getE2EHeaderLength()).WillRepeatedly(Return(e2eHeaderLen));
    binding::SerializedSample outputSample(e2eHeaderLen);

    // Deserialization of application error succeeds (Call with E2E ok)
    {
        pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(&outputSample));
        auto future = testClient1->requestMap_[0].promise.get_future();
        E2EResult e2eOk{E2EProfileCheckStatus::kOk, SMState::kValid};
        EXPECT_CALL(*outputChecker1,
                    check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kError, _, _, _))
            .WillOnce(Return(e2eOk));
        // Deserialization succeeds
        EXPECT_CALL(appErrorSerializerMock, appErrorDeserialize(_, outputSample.data() + e2eHeaderLen, _, _))
            .WillOnce(Return(true));

        testClient1->onPipcReplyReceived(std::move(replySample), 0, true);

        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::core::ErrorCode(1, ted));
    }

    // Deserialization of application error succeeds (Call with E2E disabled)
    {
        pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(&outputSample));
        auto future = testClient1->requestMap_[0].promise.get_future();
        E2EResult e2eDisabled{E2EProfileCheckStatus::kCheckDisabled, SMState::kValid};
        EXPECT_CALL(*outputChecker1,
                    check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kError, _, _, _))
            .WillOnce(Return(e2eDisabled));
        // Deserialization succeeds
        EXPECT_CALL(appErrorSerializerMock, appErrorDeserialize(_, outputSample.data() + e2eHeaderLen, _, _))
            .WillOnce(Return(true));

        testClient1->onPipcReplyReceived(std::move(replySample), 0, true);

        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::core::ErrorCode(1, ted));
    }

    // Deserialization of application error fails
    {
        pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(&outputSample));
        auto future = testClient1->requestMap_[0].promise.get_future();
        E2EResult e2eOk{E2EProfileCheckStatus::kOk, SMState::kValid};
        EXPECT_CALL(*outputChecker1,
                    check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kError, _, _, _))
            .WillOnce(Return(e2eOk));
        // Deserialization fails
        EXPECT_CALL(appErrorSerializerMock, appErrorDeserialize(_, outputSample.data() + e2eHeaderLen, _, _))
            .WillOnce(Return(false));

        testClient1->onPipcReplyReceived(std::move(replySample), 0, true);

        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError));
    }
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check onServerAvailabilityChange with available set to true**
///
/// **Test Steps**
///  1. Call onServerAvailabilityChange with different scenarios.
///
/// **Expected Result**
///  If sending message fails, the result has no value and returns the error ara::com::ComErrc::kNetworkBindingFailure.
///  Otherwise the message will be inside the client´s requestMap.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10371_1]}
TEST_F(MethodClientSerializedBase_UT, onServerAvailabilityChange_true)
{
    // Call without request in buffer
    testClient->onServerAvailabilityChange(true);

    // Call with request in buffer, call to sendRequest fails
    {
        testClient->buffer_.emplace(nullptr, TestClient::RequestInfo{});
        auto future = testClient->buffer_->requestInfo.promise.get_future();
        EXPECT_CALL(testClient->methodClientImpl_, sendRequest(_, _, pipc::utils::NoLock{}))
            .WillOnce(Return(pipc::ReturnCode::kNotConnected));
        testClient->onServerAvailabilityChange(true);
        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kNetworkBindingFailure);
    }

    // Call with request in buffer, call to sendRequest succeeds
    {
        testClient->buffer_.emplace(nullptr, TestClient::RequestInfo{});
        auto future = testClient->buffer_->requestInfo.promise.get_future();
        EXPECT_CALL(testClient->methodClientImpl_, sendRequest(_, _, pipc::utils::NoLock{}))
            .WillOnce(Return(pipc::ReturnCode::kOk));
        testClient->onServerAvailabilityChange(true);
        EXPECT_FALSE(future.is_ready());
        EXPECT_EQ(testClient->requestMap_.size(), 1);
    }
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check onServerAvailabilityChange with available set to false**
///
/// **Test Steps**
///  1. Call onServerAvailabilityChange.
///
/// **Expected Result**
///  Sending message fails, the result has no value and returns the ara::com::ComErrc::kCommunicationLinkError.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10371_1]}
TEST_F(MethodClientSerializedBase_UT, onServerAvailabilityChange_false_clearRequests)
{
    // Call with one pending request
    auto future = testClient->requestMap_[0].promise.get_future();
    testClient->onServerAvailabilityChange(false);
    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationLinkError);
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check for case of variable may wrap in receivedValue()**
///
/// **Test Steps**
///  1. Set value that error occur.
///  2. Call receivedValue() from onPipcReplyReceived().
///
/// **Expected Result**
///  The result has no value and returns the ara::com::ComErrc::kCommunicationStackError.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodClientSerializedBase_UT, receivedValue_Variable_Wrap)
{
    uint8_t outputArray[1 + sizeof(uint64_t)];
    pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(outputArray));
    auto future = testClient->requestMap_[0].promise.get_future();
    E2EResult e2eOk{E2EProfileCheckStatus::kOk, SMState::kValid};
    EXPECT_CALL(*outputChecker, getE2EHeaderLength()).WillRepeatedly(Return(std::numeric_limits<size_t>::max()));
    EXPECT_CALL(*outputChecker, check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, _))
        .WillOnce(Return(e2eOk));
    testClient->onPipcReplyReceived(std::move(replySample), 0, false);
    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check for case of data may loss in receivedValue()**
///
/// **Test Steps**
///  1. Set value that error occur.
///  2. Call receivedValue() from onPipcReplyReceived().
///
/// **Expected Result**
///  The result has no value and returns the ara::com::ComErrc::kCommunicationStackError.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodClientSerializedBase_UT, receivedValue_Data_Loss_By_Static_Cast)
{
    uint32_t outputArray[1 + sizeof(uint64_t)];
    pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(outputArray));
    auto future = testClient->requestMap_[0].promise.get_future();
    E2EResult e2eOk{E2EProfileCheckStatus::kOk, SMState::kValid};
    EXPECT_CALL(*outputChecker, check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, _))
        .WillOnce(Return(e2eOk));
    testClient->onPipcReplyReceived(std::move(replySample), 0, false);
    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check for case of data may loss in receivedAppError()**
///
/// **Test Steps**
///  1. Set value that error occur.
///  2. Call receivedAppError() from onPipcReplyReceived().
///
/// **Expected Result**
///  The result has no value and returns the ara::com::ComErrc::kCommunicationStackError.
///
/// @endverbatim
TEST_F(MethodClientSerializedBase_UT, receivedAppError_Data_Loss_By_Static_Cast)
{
    uint32_t outputArray[1 + sizeof(uint64_t)];
    pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(outputArray));
    auto future = testClient->requestMap_[0].promise.get_future();
    testClient->onPipcReplyReceived(std::move(replySample), 0, true);
    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
}

} // namespace tests
} // namespace binding_pipc
} // namespace com
