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
#include "binding_pipc/MethodClientSerializedBase.hpp"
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
using namespace ::ara::com::e2e;
using namespace ::com::e2e::testing;
using namespace ::com::serializer::testing;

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
///     :tests: SWS_CM_EXT_00200
///
///         **Test Design**
///
///            Unit tests for MethodClientSerializedBase.
///
///         .. doxygengroup:: MethodClientSerializedBase_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class MethodClientSerializedBase_UT : public Test
{
public:
    using OutputType            = int;
    using Arg0Type              = bool;
    using Placeholder           = pipc::utils::Placeholder;
    using TestClient            = TestMethodClientSerializedBase<OutputType, Arg0Type>;
    using E2EResult             = com::e2e::InternalResult;
    using E2EProfileCheckStatus = com::e2e::InternalProfileCheckStatus;

    MethodClientSerializedBase_UT()
    {
        std::unique_ptr<Mock_IDeserializer<OutputType>> tmpOutputDeserializer{new Mock_IDeserializer<OutputType>{}};
        outputDeserializer = tmpOutputDeserializer.get();
        
        std::unique_ptr<Mock_IE2EProtector> tmpArgsProtector{new Mock_IE2EProtector{}};
        argsProtector = tmpArgsProtector.get();
        
        std::unique_ptr<Mock_IE2EChecker> tmpOutputChecker{new Mock_IE2EChecker{}};
        outputChecker = tmpOutputChecker.get();

        EXPECT_CALL(*outputChecker, getE2EHeaderLength()).WillRepeatedly(Return(0));

        testClient = std::make_unique<TestMethodClientSerializedBase<OutputType, Arg0Type>>(contextIpc,
                                                                                            methodConfig,
                                                                                            std::move(
                                                                                                tmpOutputDeserializer),
                                                                                            std::move(tmpArgsProtector),
                                                                                            std::move(tmpOutputChecker));
    }

    /** @brief Helper function to test E2E errors in onPipcReplyReceived. */
    void onPipcReplyReceivedE2EFailure(E2EResult e2eResult, ara::com::e2e::E2EErrc expectedReturnError)
    {
        // Set up a request info
        auto future = testClient->requestMap_[0].promise.get_future();

        // Set expectations for the mocks
        EXPECT_CALL(*outputChecker, getE2EHeaderLength()).WillRepeatedly(Return(0));
        EXPECT_CALL(*outputChecker, check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, _))
            .Times(1)
            .WillOnce(Return(e2eResult));

        // Now trigger the callback
        uint8_t outputArray[1 + sizeof(uint64_t)];
        pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(outputArray));
        testClient->onPipcReplyReceived(std::move(replySample), 0);

        EXPECT_EQ(testClient->GetE2EStateMachineState(), e2eResult.smStatus);
        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), expectedReturnError);
    }

    /** @brief Method config. */
    config::ipc::Method methodConfig = {"TestMethod", 1, true, 10000, 10000};
    /** @brief Deployment context. */
    config::ipc::DeploymentContext contextIpc{"testServiceIPC", 2, 2};
    /** @brief Input protector. */
    Mock_IE2EProtector* argsProtector;
    /** @brief Output checker. */
    Mock_IE2EChecker* outputChecker;
    /** @brief Output serializer. */
    Mock_IDeserializer<OutputType>* outputDeserializer;
    /** @brief Unit Under Test. */
    std::unique_ptr<TestMethodClientSerializedBase<OutputType, Arg0Type>> testClient;
};

/** @test Constructors. */
TEST_F(MethodClientSerializedBase_UT, Constructors)
{
    // Construct without an E2E checker
    TestMethodClientSerializedBase<OutputType, Arg0Type> tmp0{contextIpc, methodConfig, nullptr, nullptr, nullptr};

    // Construct with an E2E checker
    std::unique_ptr<Mock_IE2EChecker> tmpOutputChecker{new Mock_IE2EChecker{}};
    EXPECT_CALL(*tmpOutputChecker, getE2EHeaderLength()).WillOnce(Return(16));
    TestMethodClientSerializedBase<OutputType, Arg0Type> tmp1{contextIpc,
                                                              methodConfig,
                                                              nullptr,
                                                              nullptr,
                                                              std::move(tmpOutputChecker)};
}

/** @test Call init and deinit. */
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
/// **Test Steps:**
///
///     1. Receive a reply with unknown request id.
///
///         **Expected Result:**
///         The future is not ready.
/// @endverbatim
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_Err_UnknownRequestId)
{
    auto future = testClient->requestMap_[1].promise.get_future();
    testClient->onPipcReplyReceived(nullptr, 0);
    ASSERT_FALSE(future.is_ready());
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Reply reception with invalid sample pointer**
///
/// **Test Steps:**
///
///     1. Receive a reply with invalid sample pointer.
///
///         **Expected Result:**
///         The future is ready and contains an error.
/// @endverbatim
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_Err_InvalidSamplePtr)
{
    auto future = testClient->requestMap_[0].promise.get_future();
    testClient->onPipcReplyReceived(nullptr, 0);
    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Reply reception with E2E failures**
///
/// **Test Steps:**
///
///     1. Receive various replies with E2E failures.
///
///         **Expected Result:**
///         For each reply, the future is ready and contains an error.
/// @endverbatim
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_Err_E2E)
{
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kError, ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(e2eResult, ara::com::e2e::E2EErrc::kError);
    }
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kNotAvailable, ara::com::e2e::SMState::kNoData};
        onPipcReplyReceivedE2EFailure(e2eResult, ara::com::e2e::E2EErrc::kNotAvailable);
    }
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kNoNewData, ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(e2eResult, ara::com::e2e::E2EErrc::kNoNewData);
    }
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kRepeated, ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(e2eResult, ara::com::e2e::E2EErrc::kRepeated);
    }
    {
        E2EResult e2eResult{E2EProfileCheckStatus::kWrongSequence, ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(e2eResult, ara::com::e2e::E2EErrc::kWrongSequence);
    }
    {
        E2EResult e2eResult{static_cast<E2EProfileCheckStatus>(42), ara::com::e2e::SMState::kInvalid};
        onPipcReplyReceivedE2EFailure(e2eResult, ara::com::e2e::E2EErrc::kError);
    }
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Reply reception with deserialization errors**
///
/// **Test Steps:**
///
///     1. Receive a reply with a failure during deserialization.
///
///         **Expected Result:**
///         The future is ready and contains an error.
/// @endverbatim
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_Err_Deserializer)
{
    uint8_t outputArray[1 + sizeof(uint64_t)];
    pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(outputArray));
    auto future = testClient->requestMap_[0].promise.get_future();
    E2EResult e2eOk{E2EProfileCheckStatus::kOk, SMState::kValid};

    EXPECT_CALL(*outputChecker, check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, _))
        .WillOnce(Return(e2eOk));
    EXPECT_CALL(*outputDeserializer, deserialize).WillOnce(Return(false));
    testClient->onPipcReplyReceived(std::move(replySample), 0);

    ASSERT_TRUE(future.is_ready());
    auto result = future.GetResult();
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup MethodClientSerializedBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Reply reception without failures**
///
/// **Test Steps:**
///
///     1. Receive a valid reply with E2E disabled.
///
///         **Expected Result:**
///         The future is ready and contains a value.
///
///     2. Receive a valid reply with E2E enabled.
///
///         **Expected Result:**
///         The future is ready and contains a value.
/// @endverbatim
TEST_F(MethodClientSerializedBase_UT, onPipcReplyReceived_Ok)
{
    // Call with E2E disabled
    {
        uint8_t outputArray[1 + sizeof(uint64_t)];
        pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(outputArray));
        auto future = testClient->requestMap_[0].promise.get_future();
        E2EResult e2eDisabled{E2EProfileCheckStatus::kCheckDisabled, SMState::kValid};

        EXPECT_CALL(*outputChecker, check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, _))
            .WillOnce(Return(e2eDisabled));
        EXPECT_CALL(*outputDeserializer, deserialize).WillOnce(Return(true));
        testClient->onPipcReplyReceived(std::move(replySample), 0);

        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_TRUE(result.HasValue());
    }

    // Call with E2E ok
    {
        uint8_t outputArray[1 + sizeof(uint64_t)];
        pipc::loan::SamplePtr<Placeholder> replySample(reinterpret_cast<Placeholder*>(outputArray));
        auto future = testClient->requestMap_[0].promise.get_future();
        E2EResult e2eOk{E2EProfileCheckStatus::kOk, SMState::kValid};

        EXPECT_CALL(*outputChecker, check(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, _))
            .WillOnce(Return(e2eOk));
        EXPECT_CALL(*outputDeserializer, deserialize).WillOnce(Return(true));
        testClient->onPipcReplyReceived(std::move(replySample), 0);

        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        EXPECT_TRUE(result.HasValue());
    }
}

/** @test Calls to onServerAvailabilityChange with available==true. */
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

/** @test Calls to onServerAvailabilityChange with available==false. */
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

} // namespace tests
} // namespace binding_pipc
} // namespace com
