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
#include "mockins/pipc/rpc/LoanServerBase.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// Common config
#include "Configs.hpp"

// COM mockins
#include "mockins/com/binding/CallerClassSerialized_Static.hpp"
#include "mockins/com/binding/MethodQueue.hpp"
#include "mockins/com/serializer/AppErrorSerializers.hpp"

// Mocks
#include "mocks/com/e2e/Mock_IE2EChecker.hpp"
#include "mocks/com/e2e/Mock_IE2EProtector.hpp"
#include "mocks/com/serializer/Mock_ISerializer.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

// Unit Under Test
#define private public
#define protected public
#include "binding_pipc/MethodServerSerialized.hpp"
#undef private
#undef protected

// Other includes
#include "ara/core/error_code.h"
#include "utils/MockFunctionWrapper.hpp"

#include "gtest/gtest.h"
#include <limits>

using namespace ::testing;
using namespace ara::com;
using namespace ara::com::e2e;
using namespace com::binding;
using namespace com::binding::testing;
using namespace com::e2e::testing;
using namespace com::serializer::testing;

// Global pointer for static direction in the mocked-in CallerClassSerialized
using MyCallerClass     = CallerClassSerialized<uint32_t, uint32_t>;
using MyMockCallerClass = Mock_CallerClassSerialized<uint32_t, uint32_t>;
template<>
MyMockCallerClass* MyCallerClass::MockCallerClass = nullptr;

using MyCallerClass1     = CallerClassSerialized<void, uint32_t>;
using MyMockCallerClass1 = Mock_CallerClassSerialized<void, uint32_t>;
template<>
MyMockCallerClass1* MyCallerClass1::MockCallerClass = nullptr;

namespace com
{
namespace binding_pipc
{
namespace testing
{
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

/** @brief Stubbed function for error checks to avoid ara::core::Abort. */
void stubFunction(const ara::core::ErrorCode&)
{
    return;
}

/// @defgroup MethodServerSerialized_UT_Tests MethodServerSerialized tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodServerSerialized_UT
///     :id: TS_MethodServerSerialized_UT
///     :status: accepted
///     :tests: SWS_CM_EXT_90462_1, SWS_CM_EXT_90468_1, SWS_CM_EXT_90469_1, SWS_CM_EXT_90480_1, SWS_CM_EXT_90481_1,
///             SWS_CM_EXT_90492_1, SWS_CM_EXT_90493_1, SWS_CM_EXT_90494_1, SWS_CM_EXT_10414_1, SWS_CM_EXT_90490_1,
///             SWS_CM_EXT_90491_1,
///             PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002
///     :tags: test_req_based
///
///     **Test Scope**
///
///          This unit test cases check if the following is working correctly:
///                 1. Method Request/Response serialization on E2E_check and E2E_protect methods.
///                 2. Message type responses in E2E_protect.
///                 3. E2E protection header removal from the serialized data.
///                 4. E2E counter used in the response.
///                 5. E2E protection of response message done after execution or invocation of E2E Error Handler.
///
///      **Test Design**
///
///          Check the creation of a new MethodServerSerialized instance and call various
///          member functions.
///
///         .. doxygengroup:: MethodServerSerialized_UT_Test_Cases
///             :project:  VRTE
/// @endverbatim
class MethodServerSerialized_UT : public ::testing::Test
{
public:
    /** @brief Limit of the methods for the capacity calculation of the command queue. */
    static constexpr size_t Methods{100};

    using TestServer            = MethodServerSerialized<MethodQueue<Methods>, uint32_t, uint32_t>;
    using TestServer1           = MethodServerSerialized<MethodQueue<Methods>, void, uint32_t>;
    using TestNoInputServer     = MethodServerSerialized<MethodQueue<Methods>, uint32_t>;
    using RpcRequest            = pipc::rpc::RequestMsg<pipc::loan::LoanId>;
    using Placeholder           = pipc::utils::Placeholder;
    using E2EResult             = com::e2e::InternalResult;
    using E2EProfileCheckStatus = com::e2e::InternalProfileCheckStatus;
    using Storage               = std::aligned_storage<64U>::type;

    MethodServerSerialized_UT()
    {
        commonExpects();
        MyCallerClass::MockCallerClass = &callerClassSerialized;
        EXPECT_CALL(argsChecker, getE2EHeaderLength()).WillRepeatedly(Return(0U));
        EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(0U));

        testServer = std::make_unique<TestServer>(contextIpc,
                                                  methodCfgIpc,
                                                  methodQueue,
                                                  nullptr,
                                                  std::move(argsChecker_),
                                                  std::move(outputSerializer_),
                                                  std::move(outputProtector_));

        MyCallerClass1::MockCallerClass = &callerClassSerialized1;
        EXPECT_CALL(argsChecker1, getE2EHeaderLength()).WillRepeatedly(Return(0U));
        EXPECT_CALL(outputProtector1, getE2EHeaderLength()).WillRepeatedly(Return(0U));

        testServer1 = std::make_unique<TestServer1>(contextIpc,
                                                    methodCfgIpc,
                                                    methodQueue,
                                                    nullptr,
                                                    std::move(argsChecker1_),
                                                    std::move(outputSerializer1_),
                                                    std::move(outputProtector1_));

        testServer->RegisterProcessingFunction(processingFunction.asCommand());
        testServer->abortIfInvalidErrorCode_ = stubFunction;

        testServer1->RegisterProcessingFunction(processingFunction1.asCommand());
        testServer1->abortIfInvalidErrorCode_ = stubFunction;

        com::serializer::mock::MockAppErrorSerializers = &appErrorSerializerMock;
    }
    /** @brief The mocked-in method queue. */
    MethodQueue<Methods> methodQueue{MethodCallProcessingMode::kEvent};
    /** @brief Mocked processing function. */
    MockFunctionWrapper<ara::core::Future<uint32_t>(uint32_t)> processingFunction;
    /** @brief Mocked processing function. */
    MockFunctionWrapper<ara::core::Future<void>(uint32_t)> processingFunction1;
    /** @brief Mocked processing function. */
    MockFunctionWrapper<ara::core::Future<uint32_t>()> processNoInputFunction;
    /** @brief Mocked E2E checker. */
    UniquePtr<Mock_IE2EChecker> argsChecker_{std::make_unique<Mock_IE2EChecker>()};
    Mock_IE2EChecker& argsChecker{*reinterpret_cast<Mock_IE2EChecker*>(argsChecker_.get())};
    /** @brief Mocked E2E checker for void-return method. */
    UniquePtr<Mock_IE2EChecker> argsChecker1_{std::make_unique<Mock_IE2EChecker>()};
    Mock_IE2EChecker& argsChecker1{*reinterpret_cast<Mock_IE2EChecker*>(argsChecker1_.get())};
    /** @brief Mocked serializer. */
    UniquePtr<Mock_ISerializer<uint32_t>> outputSerializer_{std::make_unique<Mock_ISerializer<uint32_t>>()};
    Mock_ISerializer<uint32_t>& outputSerializer{
        *reinterpret_cast<Mock_ISerializer<uint32_t>*>(outputSerializer_.get())};
    /** @brief Mocked serializer for void-return method. */
    UniquePtr<Mock_ISerializer<void>> outputSerializer1_{std::make_unique<Mock_ISerializer<void>>()};
    Mock_ISerializer<void>& outputSerializer1{*reinterpret_cast<Mock_ISerializer<void>*>(outputSerializer1_.get())};
    /** @brief Mocked E2E protector. */
    UniquePtr<Mock_IE2EProtector> outputProtector_{std::make_unique<Mock_IE2EProtector>()};
    Mock_IE2EProtector& outputProtector{*reinterpret_cast<Mock_IE2EProtector*>(outputProtector_.get())};
    /** @brief Mocked E2E protector for void-output. */
    UniquePtr<Mock_IE2EProtector> outputProtector1_{std::make_unique<Mock_IE2EProtector>()};
    Mock_IE2EProtector& outputProtector1{*reinterpret_cast<Mock_IE2EProtector*>(outputProtector1_.get())};
    /** @brief Mocked app error serializer */
    com::serializer::mock::Mock_AppErrorSerializers appErrorSerializerMock;
    /** @brief Unit under test. */
    std::unique_ptr<TestServer> testServer;
    /** @brief Unit under test. */
    std::unique_ptr<TestServer1> testServer1;
    /** @brief Some storage for method args & output. */
    std::pair<Storage, Storage> data;
    /** @brief Mocked caller class serialized. */
    MyMockCallerClass callerClassSerialized;
    /** @brief Mocked caller class serialized. */
    MyMockCallerClass1 callerClassSerialized1;
    /** @brief E2E Check and Protect Arguments. */
    std::pair<SerializedSample*, SerializedSample*> dataPtrs;
};

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Constructor with different deployment**
///
/// **Test Steps**
///
///  1. Create a MethodServerSerialized with an IPC method.
///  2. Create a MethodServerSerialized with an IMPLICIT method.
///
/// **Expected Result**
///
///  Constructor calls succeed.
///
/// @endverbatim
TEST_F(MethodServerSerialized_UT, Constructor)
{
    // IPC checked during UT creation

    testServer = std::make_unique<TestServer>(contextImplicit,
                                              methodCfgImplicit,
                                              methodQueue,
                                              nullptr,
                                              std::move(argsChecker_),
                                              std::move(outputSerializer_),
                                              std::move(outputProtector_));

    // For void-return method
    testServer1 = std::make_unique<TestServer1>(contextImplicit,
                                                methodCfgImplicit,
                                                methodQueue,
                                                nullptr,
                                                std::move(argsChecker1_),
                                                std::move(outputSerializer1_),
                                                std::move(outputProtector1_));
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call init and deinit**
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
TEST_F(MethodServerSerialized_UT, init_deinit)
{
    EXPECT_CALL(testServer->pipcServer_, doRegistration);
    testServer->init();

    EXPECT_CALL(testServer->pipcServer_, doUnregistration);
    testServer->deinit();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to Offer succeeds**
///
/// **Test Steps**
///  1. Call Offer.
///
/// **Expected Result**
///  The returned offer has a value.
///
/// @endverbatim
TEST_F(MethodServerSerialized_UT, Offer_Ok)
{
    EXPECT_CALL(testServer->pipcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));

    auto offer = testServer->Offer();
    EXPECT_TRUE(offer.HasValue());
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to Offer returns correct value when fails**
///
/// **Test Steps**
///  1. Call Offer.
///
/// **Expected Result**
///  The returned offer has no value and the error ara::com::ComErrc::kCommunicationStackError.
///
/// @endverbatim
TEST_F(MethodServerSerialized_UT, Offer_Err)
{
    EXPECT_CALL(testServer->pipcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto offer = testServer->Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to StopOffer**
///
/// **Test Steps**
///  1. Call StopOffer.
///
/// **Expected Result**
///  The call was successful.
///
/// @endverbatim
TEST_F(MethodServerSerialized_UT, StopOffer)
{
    EXPECT_CALL(testServer->pipcServer_, stopOffer).Times(1);
    testServer->StopOffer();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to processPendingReply**
///
/// **Test Steps**
///  1. Add pending replies with values to test server.
///  2. Call processPendingReply.
///
/// **Expected Result**
///  The calls were successful.
///
/// @endverbatim
TEST_F(MethodServerSerialized_UT, processPendingReply)
{
    uint32_t outputData0;
    uint32_t outputData1;
    ara::core::Promise<uint32_t> promise0;
    ara::core::Promise<uint32_t> promise1;
    promise0.set_value(24U);
    promise1.set_value(43U);
    auto future0 = promise0.get_future();
    auto future1 = promise1.get_future();

    // Process the second element (value in future, make it fail by making the reply too big)
    EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1024U));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillOnce(Return(1024U));
    EXPECT_CALL(testServer->pipcServer_, reply(_, false, false));
    testServer->processPendingReply(future1, RpcRequest{}, &outputData1, 0U, 0U);

    // Process the first element (value)
    EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1024U));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillOnce(Return(1024U));
    EXPECT_CALL(testServer->pipcServer_, reply(_, false, false));
    testServer->processPendingReply(future0, RpcRequest{}, &outputData0, 0U, 0U);
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to processPendingReply for void-return method**
///
/// **Test Steps**
///  1. Add pending replies with values to test server.
///  2. Call processPendingReply.
///
/// **Expected Result**
///  The calls were successful.
///
/// @endverbatim
TEST_F(MethodServerSerialized_UT, processPendingReply_VoidRet)
{
    uint32_t outputData0;
    uint32_t outputData1;
    ara::core::Promise<void> promise0;
    ara::core::Promise<void> promise1;
    promise0.set_value();
    promise1.set_value();
    auto future0 = promise0.get_future();
    auto future1 = promise1.get_future();

    // Process the second element (value in future, make it fail by making the reply too big)
    EXPECT_CALL(outputSerializer1, computeSerializedSize).Times(0);
    EXPECT_CALL(outputProtector1, getE2EHeaderLength()).WillOnce(Return(1024U));
    EXPECT_CALL(testServer1->pipcServer_, reply(_, false, false));
    testServer1->processPendingReply(future1, RpcRequest{}, &outputData1, 0U, 0U);

    // Process the first element (value)
    EXPECT_CALL(outputSerializer1, computeSerializedSize).Times(0);
    EXPECT_CALL(outputProtector1, getE2EHeaderLength()).WillOnce(Return(1024U));
    EXPECT_CALL(testServer1->pipcServer_, reply(_, false, false));
    testServer1->processPendingReply(future0, RpcRequest{}, &outputData0, 0U, 0U);
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest, no request available**
///
/// **Test Steps**
///  1. Call ProcessNextRequest via the registered callback.
///
/// **Expected Result**
///  The call was successful.
///
/// @endverbatim
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_NoRequest)
{
    ON_CALL(testServer->methodQueue_, addMethodInvocation(_))
        .WillByDefault(::testing::Invoke([](MethodQueue<Methods>::Command cmd) { cmd(); }));
    EXPECT_CALL(testServer->methodQueue_, addMethodInvocation(_)).Times(1);

    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([](const auto&, std::pair<Placeholder*, Placeholder*>&) { return pipc::ReturnCode::kQueueEmpty; });

    // Call ProcessNextRequest via the registered callback
    testServer->pipcServer_.requestReceivedCbk();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest, e2e check error**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90480_1]}
//@ID{[SWS_CM_EXT_90490_1]}
//@ID{[SWS_CM_EXT_90491_1]}
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_Err_E2ECheck)
{
    InSequence s;
    uint32_t dataId  = 7U;
    uint32_t counter = 5U;
    dataPtrs.first   = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second  = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(DoAll(SetArgReferee<2>(dataId),
                        SetArgReferee<4>(counter),
                        Return(E2EResult{com::e2e::InternalProfileCheckStatus::kError, {}})));
    EXPECT_CALL(methodQueue, invokeE2EErrorHandler(_, dataId, counter));
    EXPECT_CALL(testServer->pipcServer_, reply(_, false, false));

    testServer->processNextRequest();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest, future not ready**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90480_1]}
//@ID{[SWS_CM_EXT_90490_1]}
//@ID{[SWS_CM_EXT_90491_1]}
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_FutureNotReady)
{
    InSequence s;
    ara::core::Promise<uint32_t> promise;
    dataPtrs.first  = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second = reinterpret_cast<SerializedSample*>(&data.second);

    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));

    EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        return promise.get_future();
    })));

    testServer->processNextRequest();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest for void return, future not ready**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90480_1]}
//@ID{[SWS_CM_EXT_90490_1]}
//@ID{[SWS_CM_EXT_90491_1]}
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_FutureNotReady_VoidRet)
{
    InSequence s;
    ara::core::Promise<void> promise;
    dataPtrs.first  = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(testServer1->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(argsChecker1,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));

    EXPECT_CALL(callerClassSerialized1, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        return promise.get_future();
    })));

    testServer1->processNextRequest();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest, serialized size is too big**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_Err_ComputeSerializedSize)
{
    InSequence s;
    ara::core::Promise<uint32_t> promise;
    dataPtrs.first  = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
    EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        promise.set_value(42U);
        return promise.get_future();
    })));
    EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1024U));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillOnce(Return(1024U));
    EXPECT_CALL(testServer->pipcServer_, reply(_, false, false));

    testServer->processNextRequest();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest, serialization fails**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90480_1]}
//@ID{[SWS_CM_EXT_90490_1]}
//@ID{[SWS_CM_EXT_90491_1]}
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_Err_Serialize)
{
    InSequence s;
    ara::core::Promise<uint32_t> promise;
    dataPtrs.first  = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    // Invoking E2E_check on the protected serialized data
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
    EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        promise.set_value(42U);
        return promise.get_future();
    })));
    EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1U));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillOnce(Return(1U));
    EXPECT_CALL(outputSerializer, serialize).WillOnce(Return(false));
    EXPECT_CALL(testServer->pipcServer_, reply(_, false, false));

    testServer->processNextRequest();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest, e2e protection fails**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful, e2e::ProtectStatus are handled accordingly.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90468_1, SWS_CM_EXT_90480_1, SWS_CM_EXT_90481_1, SWS_CM_EXT_90493_1, SWS_CM_EXT_90494_1,
//SWS_CM_EXT_90490_1, SWS_CM_EXT_90491_1]}
//@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_Err_Protect)
{
    auto testCases = {e2e::ProtectStatus::kNullBuffer,
                      e2e::ProtectStatus::kIncorrectLength,
                      e2e::ProtectStatus::kIncorrectMessageType,
                      e2e::ProtectStatus::kIncorrectMessageResult,
                      e2e::ProtectStatus::kIncorrectSourceId,
                      e2e::ProtectStatus::kIncorrectCounter,
                      e2e::ProtectStatus::kError,
                      static_cast<e2e::ProtectStatus>(static_cast<uint8_t>(e2e::ProtectStatus::kProtectDisabled) + 1),
                      static_cast<e2e::ProtectStatus>(255U)};
    for (auto testCase : testCases)
    {
        // InSequence class tests that the response message is done after
        // execution of E2E Error handler
        InSequence s;
        ara::core::Promise<uint32_t> promise;
        std::size_t sizeProtect = 2U;
        dataPtrs.first          = reinterpret_cast<SerializedSample*>(&data.first);
        dataPtrs.second         = reinterpret_cast<SerializedSample*>(&data.second);
        EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
            .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
                dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
                dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
                return pipc::ReturnCode::kOk;
            });
        // Invoking E2E_check on the protected serialized data
        EXPECT_CALL(argsChecker,
                    check(::com::e2e::MessageType::kRequest,
                          ::com::e2e::MessageResult::kOk,
                          _,
                          _,
                          _,
                          dataPtrs.first->data(),
                          dataPtrs.first->size()))
            .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
        EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
            promise.set_value(42U);
            return promise.get_future();
        })));
        EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1U));
        EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(1U));
        EXPECT_CALL(outputSerializer, serialize).WillOnce(Return(true));
        EXPECT_CALL(outputProtector,
                    protect(::com::e2e::MessageType::kResponse,
                            ::com::e2e::MessageResult::kOk,
                            _,
                            _,
                            dataPtrs.second->data(),
                            sizeProtect))
            .WillOnce(Return(testCase));
        EXPECT_CALL(testServer->pipcServer_, reply(_, false, false));

        testServer->processNextRequest();
    }
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest for void return, e2e protection fails**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful, e2e::ProtectStatus are handled accordingly.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90468_1, SWS_CM_EXT_90480_1, SWS_CM_EXT_90481_1, SWS_CM_EXT_90493_1, SWS_CM_EXT_90494_1,
// SWS_CM_EXT_90490_1, SWS_CM_EXT_90491_1]}
//@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_Err_Protect_VoidRet)
{
    auto testCases = {e2e::ProtectStatus::kNullBuffer,
                      e2e::ProtectStatus::kIncorrectLength,
                      e2e::ProtectStatus::kIncorrectMessageType,
                      e2e::ProtectStatus::kIncorrectMessageResult,
                      e2e::ProtectStatus::kIncorrectSourceId,
                      e2e::ProtectStatus::kIncorrectCounter,
                      e2e::ProtectStatus::kError,
                      static_cast<e2e::ProtectStatus>(static_cast<uint8_t>(e2e::ProtectStatus::kProtectDisabled) + 1),
                      static_cast<e2e::ProtectStatus>(255U)};
    for (auto testCase : testCases)
    {
        // InSequence class tests that the response message is done after
        // execution of E2E Error handler
        InSequence s;
        ara::core::Promise<void> promise;
        std::size_t sizeProtect = 1U;
        dataPtrs.first          = reinterpret_cast<SerializedSample*>(&data.first);
        dataPtrs.second         = reinterpret_cast<SerializedSample*>(&data.second);
        EXPECT_CALL(testServer1->pipcServer_, getNextPendingRequest(_, _))
            .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
                dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
                dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
                return pipc::ReturnCode::kOk;
            });
        // Invoking E2E_check on the protected serialized data
        EXPECT_CALL(argsChecker1,
                    check(::com::e2e::MessageType::kRequest,
                          ::com::e2e::MessageResult::kOk,
                          _,
                          _,
                          _,
                          dataPtrs.first->data(),
                          dataPtrs.first->size()))
            .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
        EXPECT_CALL(callerClassSerialized1, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
            promise.set_value();
            return promise.get_future();
        })));
        EXPECT_CALL(outputSerializer1, computeSerializedSize).Times(0);
        EXPECT_CALL(outputProtector1, getE2EHeaderLength()).WillRepeatedly(Return(1U));
        EXPECT_CALL(outputSerializer1, serialize).Times(0);
        EXPECT_CALL(outputProtector1,
                    protect(::com::e2e::MessageType::kResponse,
                            ::com::e2e::MessageResult::kOk,
                            _,
                            _,
                            dataPtrs.second->data(),
                            sizeProtect))
            .WillOnce(Return(testCase));
        EXPECT_CALL(testServer1->pipcServer_, reply(_, false, false));

        testServer1->processNextRequest();
    }
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest, good case**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90468_1, SWS_CM_EXT_90469_1, SWS_CM_EXT_90480_1, SWS_CM_EXT_90492_1, SWS_CM_EXT_90493_1,
// SWS_CM_EXT_90494_1, SWS_CM_EXT_90481_1]}
//@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_Ok)
{
    auto testCases = {e2e::ProtectStatus::kOk, e2e::ProtectStatus::kProtectDisabled};
    for (auto testCase : testCases)
    {
        InSequence s;
        ara::core::Promise<uint32_t> promise;
        uint32_t newCounter      = 7U;
        std::size_t sizeProtect  = 2U;
        uint32_t requestSourceId = 0x98765432;
        dataPtrs.first           = reinterpret_cast<SerializedSample*>(&data.first);
        dataPtrs.second          = reinterpret_cast<SerializedSample*>(&data.second);
        EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
            .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
                dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
                dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
                return pipc::ReturnCode::kOk;
            });
        // Setting counter to newCounter in E2E_check and expecting the same value in E2E_protect
        // Invoking E2E_check on the protected serialized data
        EXPECT_CALL(argsChecker,
                    check(::com::e2e::MessageType::kRequest,
                          ::com::e2e::MessageResult::kOk,
                          _,
                          _,
                          _,
                          dataPtrs.first->data(),
                          dataPtrs.first->size()))
            .WillOnce(DoAll(SetArgReferee<3>(requestSourceId),
                            SetArgReferee<4>(newCounter),
                            Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}})));
        EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
            promise.set_value(42U);
            return promise.get_future();
        })));
        EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1U));
        EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(1U));
        EXPECT_CALL(outputSerializer, serialize).WillOnce(Return(true));
        // Checking the counter in E2E_protect matches the counter set in E2E_check
        // Applying E2E protection on the to-be-protected serialized data
        // Passing messageType and messageResult to E2E_protect
        EXPECT_CALL(outputProtector,
                    protect(::com::e2e::MessageType::kResponse,
                            ::com::e2e::MessageResult::kOk,
                            requestSourceId,
                            newCounter,
                            dataPtrs.second->data(),
                            sizeProtect))
            .WillOnce(Return(testCase));
        EXPECT_CALL(testServer->pipcServer_, reply(_, true, false));

        testServer->processNextRequest();
    }
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest for void return, good case**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90468_1, SWS_CM_EXT_90469_1, SWS_CM_EXT_90480_1, SWS_CM_EXT_90492_1, SWS_CM_EXT_90493_1,
// SWS_CM_EXT_90494_1, SWS_CM_EXT_90490_1, SWS_CM_EXT_90491_1]}
//@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_Ok_VoidRet)
{
    auto testCases = {e2e::ProtectStatus::kOk, e2e::ProtectStatus::kProtectDisabled};
    for (auto testCase : testCases)
    {
        InSequence s;
        ara::core::Promise<void> promise;
        uint32_t newCounter      = 7U;
        std::size_t sizeProtect  = 1U;
        uint32_t requestSourceId = 0x98765432;
        dataPtrs.first           = reinterpret_cast<SerializedSample*>(&data.first);
        dataPtrs.second          = reinterpret_cast<SerializedSample*>(&data.second);
        EXPECT_CALL(testServer1->pipcServer_, getNextPendingRequest(_, _))
            .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
                dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
                dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
                return pipc::ReturnCode::kOk;
            });
        // Setting counter to newCounter in E2E_check and expecting the same value in E2E_protect
        // Invoking E2E_check on the protected serialized data
        EXPECT_CALL(argsChecker1,
                    check(::com::e2e::MessageType::kRequest,
                          ::com::e2e::MessageResult::kOk,
                          _,
                          _,
                          _,
                          dataPtrs.first->data(),
                          dataPtrs.first->size()))
            .WillOnce(DoAll(SetArgReferee<3>(requestSourceId),
                            SetArgReferee<4>(newCounter),
                            Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}})));
        EXPECT_CALL(callerClassSerialized1, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
            promise.set_value();
            return promise.get_future();
        })));
        EXPECT_CALL(outputSerializer1, computeSerializedSize).Times(0);
        EXPECT_CALL(outputProtector1, getE2EHeaderLength()).WillRepeatedly(Return(1U));
        EXPECT_CALL(outputSerializer1, serialize).Times(0);
        // Checking the counter in E2E_protect matches the counter set in E2E_check
        // Applying E2E protection on the to-be-protected serialized data
        // Passing messageType and messageResult to E2E_protect
        EXPECT_CALL(outputProtector1,
                    protect(::com::e2e::MessageType::kResponse,
                            ::com::e2e::MessageResult::kOk,
                            requestSourceId,
                            newCounter,
                            dataPtrs.second->data(),
                            sizeProtect))
            .WillOnce(Return(testCase));
        EXPECT_CALL(testServer1->pipcServer_, reply(_, true, false));

        testServer1->processNextRequest();
    }
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest, error is raised and abortIfInvalidErrorCode function is nullptr**
///
/// **Test Steps**
///  1. Set abortIfInvalidErrorCode to nullptr.
///  2. Invocate processNextRequest.
///
/// **Expected Result**
///  PipcServer calls reply with valid = false & isAppError = false
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_AppErrorAbortIfInvalidErrorCodeNullptr)
{
    InSequence s;

    testServer->abortIfInvalidErrorCode_ = nullptr;

    ara::core::Promise<uint32_t> promise;
    uint32_t newCounter      = 7U;
    uint32_t requestSourceId = 0x98765432;
    dataPtrs.first           = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second          = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    // Setting counter to newCounter in E2E_check and expecting the same value in E2E_protect
    // Invoking E2E_check on the protected serialized data
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(DoAll(SetArgReferee<3>(requestSourceId),
                        SetArgReferee<4>(newCounter),
                        Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}})));
    EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        promise.SetError(ara::core::ErrorCode(1, ted));
        return promise.get_future();
    })));

    EXPECT_CALL(appErrorSerializerMock, appErrorSerialize).Times(0);
    EXPECT_CALL(testServer->pipcServer_, reply(_, false, false));

    testServer->processNextRequest();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest, application error serialization OK**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  PipcServer calls reply with valid = true & isAppError = true
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_AppErrorSerializationOk)
{
    InSequence s;
    ara::core::Promise<uint32_t> promise;
    uint32_t newCounter      = 7U;
    uint32_t requestSourceId = 0x98765432;
    dataPtrs.first           = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second          = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    // Setting counter to newCounter in E2E_check and expecting the same value in E2E_protect
    // Invoking E2E_check on the protected serialized data
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(DoAll(SetArgReferee<3>(requestSourceId),
                        SetArgReferee<4>(newCounter),
                        Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}})));
    EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        promise.SetError(ara::core::ErrorCode(1, ted));
        return promise.get_future();
    })));

    EXPECT_CALL(appErrorSerializerMock, appErrorSerialize).WillOnce(Return(true));
    EXPECT_CALL(outputProtector, protect(_, _, _, _, _, _)).WillOnce(Return(e2e::ProtectStatus::kOk));
    EXPECT_CALL(testServer->pipcServer_, reply(_, true, true));

    testServer->processNextRequest();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest for void return, application error serialization OK**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  PipcServer calls reply with valid = true & isAppError = true
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_AppErrorSerializationOk_VoidRet)
{
    InSequence s;
    ara::core::Promise<void> promise;
    uint32_t newCounter      = 7U;
    uint32_t requestSourceId = 0x98765432;
    dataPtrs.first           = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second          = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(testServer1->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    // Setting counter to newCounter in E2E_check and expecting the same value in E2E_protect
    // Invoking E2E_check on the protected serialized data
    EXPECT_CALL(argsChecker1,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(DoAll(SetArgReferee<3>(requestSourceId),
                        SetArgReferee<4>(newCounter),
                        Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}})));
    EXPECT_CALL(callerClassSerialized1, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        promise.SetError(ara::core::ErrorCode(1, ted));
        return promise.get_future();
    })));

    EXPECT_CALL(appErrorSerializerMock, appErrorSerialize).WillOnce(Return(true));
    EXPECT_CALL(outputProtector1, protect(_, _, _, _, _, _)).WillOnce(Return(e2e::ProtectStatus::kOk));
    EXPECT_CALL(testServer1->pipcServer_, reply(_, true, true));

    testServer1->processNextRequest();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest, application error case serialization Not Ok**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  PipcServer calls reply with valid = false & isApError = true
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_AppErrorSerializationNotOk)
{
    InSequence s;
    ara::core::Promise<uint32_t> promise;
    uint32_t newCounter      = 7U;
    uint32_t requestSourceId = 0x98765432;
    dataPtrs.first           = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second          = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    // Setting counter to newCounter in E2E_check and expecting the same value in E2E_protect
    // Invoking E2E_check on the protected serialized data
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(DoAll(SetArgReferee<3>(requestSourceId),
                        SetArgReferee<4>(newCounter),
                        Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}})));
    EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        promise.SetError(ara::core::ErrorCode(1, ted));
        return promise.get_future();
    })));

    EXPECT_CALL(appErrorSerializerMock, appErrorSerialize).WillOnce(Return(false));
    EXPECT_CALL(testServer->pipcServer_, reply(_, false, true));

    testServer->processNextRequest();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest for void return, application error case serialization Not Ok**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  PipcServer calls reply with valid = false & isApError = true
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_AppErrorSerializationNotOk_VoidRet)
{
    InSequence s;
    ara::core::Promise<void> promise;
    uint32_t newCounter      = 7U;
    uint32_t requestSourceId = 0x98765432;
    dataPtrs.first           = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second          = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(testServer1->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    // Setting counter to newCounter in E2E_check and expecting the same value in E2E_protect
    // Invoking E2E_check on the protected serialized data
    EXPECT_CALL(argsChecker1,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(DoAll(SetArgReferee<3>(requestSourceId),
                        SetArgReferee<4>(newCounter),
                        Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}})));
    EXPECT_CALL(callerClassSerialized1, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        promise.SetError(ara::core::ErrorCode(1, ted));
        return promise.get_future();
    })));

    EXPECT_CALL(appErrorSerializerMock, appErrorSerialize).WillOnce(Return(false));
    EXPECT_CALL(testServer1->pipcServer_, reply(_, false, true));

    testServer1->processNextRequest();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest, application error e2e protection OK**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful, e2e::ProtectStatus are handled accordingly.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90492_1, SWS_CM_EXT_90493_1]}
/// @ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_AppErrorProtectOk)
{
    auto testCases = {e2e::ProtectStatus::kOk, e2e::ProtectStatus::kProtectDisabled};
    for (auto testCase : testCases)
    {
        InSequence s;
        ara::core::Promise<uint32_t> promise;
        uint32_t newCounter      = 7U;
        std::size_t sizeProtect  = 19U;
        uint32_t requestSourceId = 0x98765432;
        dataPtrs.first           = reinterpret_cast<SerializedSample*>(&data.first);
        dataPtrs.second          = reinterpret_cast<SerializedSample*>(&data.second);
        EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
            .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
                dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
                dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
                return pipc::ReturnCode::kOk;
            });
        // Setting counter to newCounter in E2E_check and expecting the same value in E2E_protect
        // Invoking E2E_check on the protected serialized data
        EXPECT_CALL(argsChecker,
                    check(::com::e2e::MessageType::kRequest,
                          ::com::e2e::MessageResult::kOk,
                          _,
                          _,
                          _,
                          dataPtrs.first->data(),
                          dataPtrs.first->size()))
            .WillOnce(DoAll(SetArgReferee<3>(requestSourceId),
                            SetArgReferee<4>(newCounter),
                            Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}})));
        EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
            promise.SetError(ara::core::ErrorCode(1, ted));
            return promise.get_future();
        })));

        EXPECT_CALL(appErrorSerializerMock, appErrorSerialize).WillOnce(Return(true));
        EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(1U));
        EXPECT_CALL(outputProtector,
                    protect(::com::e2e::MessageType::kResponse,
                            ::com::e2e::MessageResult::kError,
                            requestSourceId,
                            newCounter,
                            dataPtrs.second->data(),
                            sizeProtect))
            .WillOnce(Return(testCase));
        EXPECT_CALL(testServer->pipcServer_, reply(_, true, true));

        testServer->processNextRequest();
    }
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest for void return, application error e2e protection OK**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful, e2e::ProtectStatus are handled accordingly.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90492_1. SWS_CM_EXT_90493_1]}
/// @ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_AppErrorProtectOk_VoidRet)
{
    auto testCases = {e2e::ProtectStatus::kOk, e2e::ProtectStatus::kProtectDisabled};
    for (auto testCase : testCases)
    {
        InSequence s;
        ara::core::Promise<void> promise;
        uint32_t newCounter      = 7U;
        std::size_t sizeProtect  = 19U;
        uint32_t requestSourceId = 0x98765432;
        dataPtrs.first           = reinterpret_cast<SerializedSample*>(&data.first);
        dataPtrs.second          = reinterpret_cast<SerializedSample*>(&data.second);
        EXPECT_CALL(testServer1->pipcServer_, getNextPendingRequest(_, _))
            .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
                dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
                dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
                return pipc::ReturnCode::kOk;
            });
        // Setting counter to newCounter in E2E_check and expecting the same value in E2E_protect
        // Invoking E2E_check on the protected serialized data
        EXPECT_CALL(argsChecker1,
                    check(::com::e2e::MessageType::kRequest,
                          ::com::e2e::MessageResult::kOk,
                          _,
                          _,
                          _,
                          dataPtrs.first->data(),
                          dataPtrs.first->size()))
            .WillOnce(DoAll(SetArgReferee<3>(requestSourceId),
                            SetArgReferee<4>(newCounter),
                            Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}})));
        EXPECT_CALL(callerClassSerialized1, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
            promise.SetError(ara::core::ErrorCode(1, ted));
            return promise.get_future();
        })));

        EXPECT_CALL(appErrorSerializerMock, appErrorSerialize).WillOnce(Return(true));
        EXPECT_CALL(outputProtector1, getE2EHeaderLength()).WillRepeatedly(Return(1U));
        EXPECT_CALL(outputProtector1,
                    protect(::com::e2e::MessageType::kResponse,
                            ::com::e2e::MessageResult::kError,
                            requestSourceId,
                            newCounter,
                            dataPtrs.second->data(),
                            sizeProtect))
            .WillOnce(Return(testCase));
        EXPECT_CALL(testServer1->pipcServer_, reply(_, true, true));

        testServer1->processNextRequest();
    }
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest, application error e2e protection Not Ok**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful, e2e::ProtectStatus are handled accordingly.
///
/// @endverbatim
///@ID{[SWS_CM_EXT_90493_1]}
///@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_AppErrorProtectNotOk)
{
    auto testCases = {e2e::ProtectStatus::kNullBuffer,
                      e2e::ProtectStatus::kIncorrectLength,
                      e2e::ProtectStatus::kIncorrectMessageType,
                      e2e::ProtectStatus::kIncorrectMessageResult,
                      e2e::ProtectStatus::kIncorrectSourceId,
                      e2e::ProtectStatus::kIncorrectCounter,
                      e2e::ProtectStatus::kError,
                      static_cast<e2e::ProtectStatus>(static_cast<uint8_t>(e2e::ProtectStatus::kProtectDisabled) + 1),
                      static_cast<e2e::ProtectStatus>(255U)};
    for (auto testCase : testCases)
    {
        InSequence s;
        ara::core::Promise<uint32_t> promise;
        uint32_t newCounter      = 7U;
        std::size_t sizeProtect  = 19U;
        uint32_t requestSourceId = 0x98765432;
        dataPtrs.first           = reinterpret_cast<SerializedSample*>(&data.first);
        dataPtrs.second          = reinterpret_cast<SerializedSample*>(&data.second);
        EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
            .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
                dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
                dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
                return pipc::ReturnCode::kOk;
            });
        // Setting counter to newCounter in E2E_check and expecting the same value in E2E_protect
        // Invoking E2E_check on the protected serialized data
        EXPECT_CALL(argsChecker,
                    check(::com::e2e::MessageType::kRequest,
                          ::com::e2e::MessageResult::kOk,
                          _,
                          _,
                          _,
                          dataPtrs.first->data(),
                          dataPtrs.first->size()))
            .WillOnce(DoAll(SetArgReferee<3>(requestSourceId),
                            SetArgReferee<4>(newCounter),
                            Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}})));
        EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
            promise.SetError(ara::core::ErrorCode(1, ted));
            return promise.get_future();
        })));

        EXPECT_CALL(appErrorSerializerMock, appErrorSerialize).WillOnce(Return(true));
        EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(1U));
        EXPECT_CALL(outputProtector,
                    protect(::com::e2e::MessageType::kResponse,
                            ::com::e2e::MessageResult::kError,
                            _,
                            _,
                            dataPtrs.second->data(),
                            sizeProtect))
            .WillOnce(Return(testCase));
        EXPECT_CALL(testServer->pipcServer_, reply(_, false, true));

        testServer->processNextRequest();
    }
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest for void return, application error e2e protection Not Ok**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful, e2e::ProtectStatus are handled accordingly.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_AppErrorProtectNotOk_VoidRet)
{
    auto testCases = {e2e::ProtectStatus::kNullBuffer,
                      e2e::ProtectStatus::kIncorrectLength,
                      e2e::ProtectStatus::kIncorrectMessageType,
                      e2e::ProtectStatus::kIncorrectMessageResult,
                      e2e::ProtectStatus::kIncorrectSourceId,
                      e2e::ProtectStatus::kIncorrectCounter,
                      e2e::ProtectStatus::kError,
                      static_cast<e2e::ProtectStatus>(static_cast<uint8_t>(e2e::ProtectStatus::kProtectDisabled) + 1),
                      static_cast<e2e::ProtectStatus>(255U)};
    for (auto testCase : testCases)
    {
        InSequence s;
        ara::core::Promise<void> promise;
        uint32_t newCounter      = 7U;
        std::size_t sizeProtect  = 19U;
        uint32_t requestSourceId = 0x98765432;
        dataPtrs.first           = reinterpret_cast<SerializedSample*>(&data.first);
        dataPtrs.second          = reinterpret_cast<SerializedSample*>(&data.second);
        EXPECT_CALL(testServer1->pipcServer_, getNextPendingRequest(_, _))
            .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
                dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
                dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
                return pipc::ReturnCode::kOk;
            });
        // Setting counter to newCounter in E2E_check and expecting the same value in E2E_protect
        // Invoking E2E_check on the protected serialized data
        EXPECT_CALL(argsChecker1,
                    check(::com::e2e::MessageType::kRequest,
                          ::com::e2e::MessageResult::kOk,
                          _,
                          _,
                          _,
                          dataPtrs.first->data(),
                          dataPtrs.first->size()))
            .WillOnce(DoAll(SetArgReferee<3>(requestSourceId),
                            SetArgReferee<4>(newCounter),
                            Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}})));
        EXPECT_CALL(callerClassSerialized1, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
            promise.SetError(ara::core::ErrorCode(1, ted));
            return promise.get_future();
        })));

        EXPECT_CALL(appErrorSerializerMock, appErrorSerialize).WillOnce(Return(true));
        EXPECT_CALL(outputProtector1, getE2EHeaderLength()).WillRepeatedly(Return(1U));
        EXPECT_CALL(outputProtector1,
                    protect(::com::e2e::MessageType::kResponse,
                            ::com::e2e::MessageResult::kError,
                            _,
                            _,
                            dataPtrs.second->data(),
                            sizeProtect))
            .WillOnce(Return(testCase));
        EXPECT_CALL(testServer1->pipcServer_, reply(_, false, true));

        testServer1->processNextRequest();
    }
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest, application error serialization Not Ok due to resize**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  PipcServer calls reply with valid = false & isApError = true
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_AppErrorSizeNotOk)
{
    InSequence s;
    ara::core::Promise<uint32_t> promise;
    uint32_t newCounter      = 7U;
    uint32_t requestSourceId = 0x98765432;
    dataPtrs.first           = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second          = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    // Setting counter to newCounter in E2E_check and expecting the same value in E2E_protect
    // Invoking E2E_check on the protected serialized data
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(DoAll(SetArgReferee<3>(requestSourceId),
                        SetArgReferee<4>(newCounter),
                        Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}})));
    EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        promise.SetError(ara::core::ErrorCode(1, ted));
        return promise.get_future();
    })));

    EXPECT_CALL(testServer->pipcServer_, reply(_, false, true));
    // reduce maxReplySize to get the resize() to fail
    testServer->maxReplySize_ = static_cast<size_t>(10U);
    testServer->processNextRequest();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, removing the E2E header from serialized data**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90462_1, SWS_CM_EXT_90480_1, SWS_CM_EXT_90493_1, SWS_CM_EXT_90494_1, SWS_CM_EXT_90490_1, SWS_CM_EXT_90491_1]}
//@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(MethodServerSerialized_UT, HeaderRemovedFromSerializedData)
{
    InSequence s;
    ara::core::Promise<uint32_t> promise;
    dataPtrs.first            = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second           = reinterpret_cast<SerializedSample*>(&data.second);
    uint32_t deserializeStart = 1U;
    std::size_t sizeProtect   = 2U;
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
    EXPECT_CALL(argsChecker, getE2EHeaderLength()).WillRepeatedly(Return(deserializeStart));
    // Removing E2E header from serialized data
    EXPECT_CALL(callerClassSerialized, callerfunction(_, deserializeStart, _, _))
        .WillOnce(InvokeWithoutArgs(([&promise]() {
            promise.set_value(42U);
            return promise.get_future();
        })));
    EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1U));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(1U));
    EXPECT_CALL(outputSerializer, serialize).WillOnce(Return(true));
    EXPECT_CALL(outputProtector,
                protect(::com::e2e::MessageType::kResponse,
                        ::com::e2e::MessageResult::kOk,
                        _,
                        _,
                        dataPtrs.second->data(),
                        sizeProtect))
        .WillOnce(Return(e2e::ProtectStatus::kOk));
    EXPECT_CALL(testServer->pipcServer_, reply(_, true, false));

    testServer->processNextRequest();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of processNextRequest, good case with delayed future**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @todo Timing dependency in test, should be resolved by implementing pendingReplies queue.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90468_1, SWS_CM_EXT_90480_1, SWS_CM_EXT_90493_1, SWS_CM_EXT_90494_1, SWS_CM_EXT_90490_1, SWS_CM_EXT_90491_1]}
//@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_Ok_FutureDelayed)
{
    InSequence s;
    ara::core::Promise<uint32_t> promise;
    std::size_t sizeProtect = 2U;
    dataPtrs.first          = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second         = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
    EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        return promise.get_future();
    })));
    EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1U));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(1U));
    EXPECT_CALL(outputSerializer, serialize).WillOnce(Return(true));
    EXPECT_CALL(outputProtector,
                protect(::com::e2e::MessageType::kResponse,
                        ::com::e2e::MessageResult::kOk,
                        _,
                        _,
                        dataPtrs.second->data(),
                        sizeProtect))
        .WillOnce(Return(e2e::ProtectStatus::kOk));

    testServer->processNextRequest();
    std::thread([&]() {
        EXPECT_CALL(testServer->pipcServer_, reply(_, true, false));
        promise.set_value(42U);
    }).join();
}

// TODO: what are we testing here?
/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Constructor with Some/Ip deployment**
///
/// **Test Steps**
///  1. Construct a Method server with SOMEIP deployment context.
///
/// **Expected Result**
///  Construction of the Method server is successful
///
/// @endverbatim
TEST_F(MethodServerSerialized_UT, Constructor_SomeIp)
{
    MockFunction<ara::core::Future<uint32_t>(uint32_t)> processingFunction;
    MethodServerSerialized<MethodQueue<Methods>, uint32_t, uint32_t> someIpServer{contextSomeIp,
                                                                                  methodCfgSomeIp,
                                                                                  methodQueue,
                                                                                  nullptr,
                                                                                  std::move(testServer->argsChecker_),
                                                                                  std::move(outputSerializer_),
                                                                                  std::move(
                                                                                      testServer->outputProtector_)};
    someIpServer.RegisterProcessingFunction(processingFunction.AsStdFunction());
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Testing the Method Response serialization is working correctly when no input is provided.
/// Invocation of processNextRequest, invalid future case**
///
/// **Test Steps**
///  1. Invoke processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90480_1]}
//@ID{[SWS_CM_EXT_90490_1]}
//@ID{[SWS_CM_EXT_90491_1]}
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_InvalidFuture)
{
    std::unique_ptr<TestNoInputServer> noInputTestServer
        = std::make_unique<TestNoInputServer>(contextIpc,
                                              methodCfgIpc,
                                              methodQueue,
                                              std::move(testServer->argsChecker_),
                                              std::move(outputSerializer_),
                                              std::move(testServer->outputProtector_));
    noInputTestServer->RegisterProcessingFunction(processNoInputFunction.asCommand());

    InSequence s;
    ara::core::Promise<uint32_t> promise;
    dataPtrs.first  = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(noInputTestServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    // Invoking E2E_check on the protected serialized data
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(Return(E2EResult{E2EProfileCheckStatus::kOk, {}}));
    EXPECT_CALL(processNoInputFunction, Call()).WillOnce(InvokeWithoutArgs(([]() {
        ara::core::Future<uint32_t> future;
        return future;
    })));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(1U));
    EXPECT_CALL(noInputTestServer->pipcServer_, reply(_, false, false));

    noInputTestServer->processNextRequest();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check for case of variable may wrap in writeValueOutput()**
///
/// **Test Steps**
///  1. Set value that error occur.
///  2. Call writeValueOutput() from processPendingReply().
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
TEST_F(MethodServerSerialized_UT, processPendingReply_Variable_Wrap)
{
    uint32_t outputData;
    ara::core::Promise<uint32_t> promise;
    promise.set_value(24U);
    auto future = promise.get_future();

    EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1024U));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillOnce(Return(std::numeric_limits<uint32_t>::max()));
    EXPECT_CALL(testServer->pipcServer_, reply(_, false, false));
    testServer->processPendingReply(future, RpcRequest{}, &outputData, 0U, 0U);
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check processNextRequest with no more memory available**
///
/// **Test Steps**
///  1. Call processNextRequest() as often as defined in pipc::PIPC_MAX_CONCURRENT_CLIENT_REQUESTS and store promises
///  2. Call processNextRequest() more times without deleting promises
///  3. Delete promises and call processNextRequest() again.
///
/// **Expected Result**
///  1. Expected calls are successful
///  1. Expected calls are successful, the pipcServer reply indicates that the reply is not valid
///  1. Expected calls are successful
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerSerialized_UT, processPendingReply_MemoryResourceOccupied)
{
    std::vector<ara::core::Promise<uint32_t>> promiseList;

    // Calling processNextRequest with unready feature works fine for pipc::PIPC_MAX_CONCURRENT_CLIENT_REQUESTS requests
    for (uint8_t i = 0; i < pipc::PIPC_MAX_CONCURRENT_CLIENT_REQUESTS; i++)
    {
        ara::core::Promise<uint32_t> promise;
        dataPtrs.first  = reinterpret_cast<SerializedSample*>(&data.first);
        dataPtrs.second = reinterpret_cast<SerializedSample*>(&data.second);
        EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
            .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
                dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
                dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
                return pipc::ReturnCode::kOk;
            });
        EXPECT_CALL(argsChecker,
                    check(::com::e2e::MessageType::kRequest,
                          ::com::e2e::MessageResult::kOk,
                          _,
                          _,
                          _,
                          dataPtrs.first->data(),
                          dataPtrs.first->size()))
            .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
        EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
            return promise.get_future();
        })));
        EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(1U));
        EXPECT_CALL(testServer->pipcServer_, reply(_, false, false)).Times(0);
        testServer->processNextRequest();
        promiseList.emplace_back(std::move(promise));
    }

    // The memory resource should not have any more free space
    for (uint8_t i = 0; i < 3; i++)
    {
        ara::core::Promise<uint32_t> promise;
        dataPtrs.first  = reinterpret_cast<SerializedSample*>(&data.first);
        dataPtrs.second = reinterpret_cast<SerializedSample*>(&data.second);
        EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
            .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
                dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
                dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
                return pipc::ReturnCode::kOk;
            });
        EXPECT_CALL(argsChecker,
                    check(::com::e2e::MessageType::kRequest,
                          ::com::e2e::MessageResult::kOk,
                          _,
                          _,
                          _,
                          dataPtrs.first->data(),
                          dataPtrs.first->size()))
            .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
        EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
            return promise.get_future();
        })));
        EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(1U));
        // Reply call indicates error
        EXPECT_CALL(testServer->pipcServer_, reply(_, false, false));
        testServer->processNextRequest();
        promiseList.emplace_back(std::move(promise));
    }
    // free space in memory resource
    promiseList.clear();

    // Calling processNextRequest works again
    ara::core::Promise<uint32_t> promise;
    dataPtrs.first  = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      dataPtrs.first->data(),
                      dataPtrs.first->size()))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
    EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        return promise.get_future();
    })));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(1U));
    testServer->processNextRequest();
    promiseList.emplace_back(std::move(promise));
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
