/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "mockins/pipc/rpc/LoanServerBase.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM mockins
#include "mockins/com/binding/CallerClassSerialized_Static.hpp"
#include "mockins/com/binding/MethodQueue.hpp"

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
#include "gtest/gtest.h"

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

namespace com
{
namespace binding_pipc
{
namespace testing
{
///
/// @defgroup MethodServerSerialized_UT_tests MethodServerSerialized tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodServerSerialized_UT
///     :id: TS_MethodServerSerialized_UT
///     :status: accepted
///     :tests: SWS_CM_90462, SWS_CM_90468, SWS_CM_90469, SWS_CM_90480, SWS_CM_90481, SWS_CM_90492, SWS_CM_90493,
///             SWS_CM_90494
///
///         **Test Design**
///             Testing the following is working correctly:
///                 1. Method Request/Response serialization on E2E_check and E2E_protect methods.
///                 2. Message type responses in E2E_protect.
///                 3. E2E protection header removal from the serialized data.
///                 4. E2E counter used in the response.
///                 5. E2E protection of response message done after execution or invocation of E2E Error Handler.
///
///         .. doxygengroup:: MethodServerSerialized_UT_Test_Cases
///             :project:  VRTE
/// @endverbatim
class MethodServerSerialized_UT : public ::testing::Test
{
public:
    using TestServer  = MethodServerSerialized<uint32_t, uint32_t>;
    using RpcRequest  = pipc::rpc::RequestMsg<pipc::loan::LoanId>;
    using Placeholder = pipc::utils::Placeholder;
    using E2EResult   = com::e2e::InternalResult;
    using Storage     = std::aligned_storage<64U>::type;

    MethodServerSerialized_UT()
    {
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

        testServer->RegisterProcessingFunction(processingFunction.AsStdFunction());
    }

    /** @brief The mocked-in method queue. */
    MethodQueue methodQueue{MethodCallProcessingMode::kEvent};
    /** @brief context configs. */
    config::ipc::DeploymentContext contextIpc{"testServiceIPC", 2, 0x2};
    config::someip::DeploymentContext contextSoIp{"testServiceSOIP", 4, 0x4, 1};
    /** @brief The method configuration (IPC deployment). */
    com::config::ipc::Method methodCfgIpc{"method1", 1, true, 42U, 42U};
    /** @brief The method configuration (IPC deployment). */
    com::config::someip::Method methodCfgSomeIp{"method1", 1, 42U, 42U};
    /** @brief Mocked processing function. */
    MockFunction<ara::core::Future<uint32_t>(uint32_t)> processingFunction;
    /** @brief Mocked E2E checker. */
    UniquePtr<Mock_IE2EChecker> argsChecker_{std::make_unique<Mock_IE2EChecker>()};
    Mock_IE2EChecker& argsChecker{*reinterpret_cast<Mock_IE2EChecker*>(argsChecker_.get())};
    /** @brief Mocked serializer. */
    UniquePtr<Mock_ISerializer<uint32_t>> outputSerializer_{std::make_unique<Mock_ISerializer<uint32_t>>()};
    Mock_ISerializer<uint32_t>& outputSerializer{
        *reinterpret_cast<Mock_ISerializer<uint32_t>*>(outputSerializer_.get())};
    /** @brief Mocked E2E protector. */
    UniquePtr<Mock_IE2EProtector> outputProtector_{std::make_unique<Mock_IE2EProtector>()};
    Mock_IE2EProtector& outputProtector{*reinterpret_cast<Mock_IE2EProtector*>(outputProtector_.get())};
    /** @brief Unit under test. */
    std::unique_ptr<TestServer> testServer;
    /** @brief Some storage for method args & output. */
    std::pair<Storage, Storage> data;
    /** @brief Mocked caller class serialized. */
    MyMockCallerClass callerClassSerialized;
     /** @brief E2E Check and Protect Arguments. */
    std::pair<SerializedSample*, SerializedSample*> dataPtrs;    
};

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call init and deinit**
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
///
/// **Test Case: Call to Offer succeeds**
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
///
/// **Test Case: Call to Offer returns correct value when fails**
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
///
/// **Test Case: Call to StopOffer**
/// 
/// @endverbatim
TEST_F(MethodServerSerialized_UT, StopOffer)
{
    EXPECT_CALL(testServer->pipcServer_, stopOffer).Times(1);
    testServer->StopOffer();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to processPendingReply**
/// 
/// @endverbatim
TEST_F(MethodServerSerialized_UT, processPendingReply)
{
    uint32_t outputData0;
    uint32_t outputData1;
    ara::core::Promise<uint32_t> promise0;
    ara::core::Promise<uint32_t> promise1;
    promise0.SetError(ComErrc::kNetworkBindingFailure);
    promise1.set_value(43U);
    auto future0 = promise0.get_future();
    auto future1 = promise1.get_future();

    // Queue with two elements
    auto& pendingReply0 = testServer->addPendingReply(std::move(future0), RpcRequest{}, &outputData0);
    auto& pendingReply1 = testServer->addPendingReply(std::move(future1), RpcRequest{}, &outputData1);

    // Process the second element (value in future, make it fail by making the reply too big)
    EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1024U));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillOnce(Return(1024U));
    EXPECT_CALL(testServer->pipcServer_, reply(_, false));
    testServer->processPendingReply(testServer->pendingReplies_.back().future, pendingReply1, 0U, 0U);
    ASSERT_EQ(testServer->pendingReplies_.size(), 1U);

    // Process the first element (error in future)
    EXPECT_CALL(testServer->pipcServer_, reply(_, false));
    testServer->processPendingReply(testServer->pendingReplies_.back().future, pendingReply0, 0U, 0U);
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, no request available**
/// 
/// @endverbatim
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_NoRequest)
{
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([](const auto&, std::pair<Placeholder*, Placeholder*>&) { return pipc::ReturnCode::kQueueEmpty; });

    TestServer::ProcessNextRequest(testServer.get());
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, e2e check error**
/// 
/// @endverbatim
//@ID{[SWS_CM_90480]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_Err_E2ECheck)
{
    InSequence s;
    uint32_t dataId                                = 7U;
    uint32_t counter                               = 5U;
    dataPtrs.first  = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(argsChecker, check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, dataPtrs.first->data(), dataPtrs.first->size()))
        .WillOnce(DoAll(SetArgReferee<2>(dataId),
                        SetArgReferee<4>(counter),
                        Return(E2EResult{com::e2e::InternalProfileCheckStatus::kError, {}})));
    EXPECT_CALL(methodQueue, invokeE2EErrorHandler(_, dataId, counter));
    EXPECT_CALL(testServer->pipcServer_, reply(_, false));

    testServer->processNextRequest();
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, future not ready**
/// 
/// @endverbatim
//@ID{[SWS_CM_90480]}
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
    EXPECT_CALL(argsChecker, check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, dataPtrs.first->data(), dataPtrs.first->size()))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));

    EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        return promise.get_future();
    })));

    TestServer::ProcessNextRequest(testServer.get());
    ASSERT_EQ(testServer->pendingReplies_.size(), 1U);
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, serialized size is too big**
/// 
/// @endverbatim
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
    EXPECT_CALL(argsChecker, check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, dataPtrs.first->data(), dataPtrs.first->size()))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
    EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        promise.set_value(42U);
        return promise.get_future();
    })));
    EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1024U));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillOnce(Return(1024U));
    EXPECT_CALL(testServer->pipcServer_, reply(_, false));

    TestServer::ProcessNextRequest(testServer.get());
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, serialization fails**
/// 
/// @endverbatim
//@ID{[SWS_CM_90480]}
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
    EXPECT_CALL(argsChecker, check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, dataPtrs.first->data(), dataPtrs.first->size()))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
    EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        promise.set_value(42U);
        return promise.get_future();
    })));
    EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1U));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillOnce(Return(1U));
    EXPECT_CALL(outputSerializer, serialize).WillOnce(Return(false));
    EXPECT_CALL(testServer->pipcServer_, reply(_, false));

    TestServer::ProcessNextRequest(testServer.get());
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, e2e protection fails**
/// 
/// @endverbatim
//@ID{[SWS_CM_90468, SWS_CM_90480, SWS_CM_90481, SWS_CM_90493, SWS_CM_90494]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_Err_Protect)
{
    // InSequence class tests that the response message is done after
    // execution of E2E Error handler
    InSequence s;
    ara::core::Promise<uint32_t> promise;
    std::size_t sizeProtect = 2U;
    dataPtrs.first  = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second = reinterpret_cast<SerializedSample*>(&data.second);   
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    // Invoking E2E_check on the protected serialized data
    EXPECT_CALL(argsChecker, check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, dataPtrs.first->data(), dataPtrs.first->size()))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
    EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        promise.set_value(42U);
        return promise.get_future();
    })));
    EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1U));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(1U));
    EXPECT_CALL(outputSerializer, serialize).WillOnce(Return(true));    
    EXPECT_CALL(outputProtector, protect(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, dataPtrs.second->data(), sizeProtect)).WillOnce(Return(e2e::ProtectStatus::kError));
    EXPECT_CALL(testServer->pipcServer_, reply(_, false));

    TestServer::ProcessNextRequest(testServer.get());
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, good case**
///
/// @endverbatim
//@ID{[SWS_CM_90468, SWS_CM_90469, SWS_CM_90480, SWS_CM_90492, SWS_CM_90493, SWS_CM_90494]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_Ok)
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
    // Applying E2E protection on the to-be-protected serialzed data
    // Passing messageType and messageResult to E2E_protect
    EXPECT_CALL(outputProtector,
                protect(::com::e2e::MessageType::kResponse,
                        ::com::e2e::MessageResult::kOk,
                        requestSourceId,
                        newCounter,
                        dataPtrs.second->data(),
                        sizeProtect))
        .WillOnce(Return(e2e::ProtectStatus::kOk));
    EXPECT_CALL(testServer->pipcServer_, reply(_, true));

    TestServer::ProcessNextRequest(testServer.get());
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, removing the E2E header from serialized data**
/// 
/// @endverbatim
//@ID{[SWS_CM_90462, SWS_CM_90480, SWS_CM_90493, SWS_CM_90494]}
TEST_F(MethodServerSerialized_UT, HeaderRemovedFromSerializedData)
{
    InSequence s;
    ara::core::Promise<uint32_t> promise;
    dataPtrs.first  = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second = reinterpret_cast<SerializedSample*>(&data.second);
    uint32_t deserializeStart = 1U;
    std::size_t sizeProtect = 2U;
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });  
    EXPECT_CALL(argsChecker, check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, dataPtrs.first->data(), dataPtrs.first->size()))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
    EXPECT_CALL(argsChecker, getE2EHeaderLength()).WillRepeatedly(Return(deserializeStart));
    // Removing E2E header from serialized data
    EXPECT_CALL(callerClassSerialized, callerfunction(_, deserializeStart, _, _)).WillOnce(InvokeWithoutArgs(([&promise]() {
        promise.set_value(42U);
        return promise.get_future();
    })));
    EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1U));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(1U));
    EXPECT_CALL(outputSerializer, serialize).WillOnce(Return(true));
    EXPECT_CALL(outputProtector, protect(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, dataPtrs.second->data(), sizeProtect)).WillOnce(Return(e2e::ProtectStatus::kOk));
    EXPECT_CALL(testServer->pipcServer_, reply(_, true));

    TestServer::ProcessNextRequest(testServer.get());
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, good case with delayed future**
///
/// @todo Timing dependency in test, should be resolved by implementing pendingReplies queue.
/// 
/// @endverbatim
//@ID{[SWS_CM_90468, SWS_CM_90480, SWS_CM_90493, SWS_CM_90494]}
TEST_F(MethodServerSerialized_UT, ProcessNextRequest_Ok_FutureDelayed)
{
    InSequence s;
    ara::core::Promise<uint32_t> promise;
    std::size_t sizeProtect = 2U;
    dataPtrs.first  = reinterpret_cast<SerializedSample*>(&data.first);
    dataPtrs.second = reinterpret_cast<SerializedSample*>(&data.second);
    EXPECT_CALL(testServer->pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(argsChecker, check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, dataPtrs.first->data(), dataPtrs.first->size()))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
    EXPECT_CALL(callerClassSerialized, callerfunction).WillOnce(InvokeWithoutArgs(([&promise]() {
        return promise.get_future();
    })));
    EXPECT_CALL(outputSerializer, computeSerializedSize).WillOnce(Return(1U));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(1U));
    EXPECT_CALL(outputSerializer, serialize).WillOnce(Return(true));
    EXPECT_CALL(outputProtector, protect(::com::e2e::MessageType::kResponse, ::com::e2e::MessageResult::kOk, _, _, dataPtrs.second->data(), sizeProtect)).WillOnce(Return(e2e::ProtectStatus::kOk));

    testServer->processNextRequest();
    EXPECT_CALL(testServer->pipcServer_, reply(_, true));
    promise.set_value(42U);
    ASSERT_TRUE(testServer->pendingReplies_.empty());
}

/// @addtogroup MethodServerSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Constructor with Some/Ip deployment**
/// 
/// @endverbatim
TEST_F(MethodServerSerialized_UT, Constructor_SomeIp)
{
    MockFunction<ara::core::Future<uint32_t>(uint32_t)> processingFunction;
    MethodServerSerialized<uint32_t, uint32_t> someIpServer{contextSoIp,
                                                            methodCfgSomeIp,
                                                            methodQueue,
                                                            nullptr,
                                                            std::move(testServer->argsChecker_),
                                                            std::move(outputSerializer_),
                                                            std::move(testServer->outputProtector_)};
    someIpServer.RegisterProcessingFunction(processingFunction.AsStdFunction());
}

///
/// @defgroup MethodServerSerializedNoInput_UT_tests MethodServerSerializedNoInput tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodServerSerializedNoInput_UT
///     :id: TS_MethodServerSerializedNoInput_UT
///     :status: accepted
///     :tests: SWS_CM_90469, SWS_CM_90480
///
///         **Test Design**
///             Testing the Method Response serialization are working correctly when no input is provided.
///
///         .. doxygengroup:: MethodServerSerializedNoInput_UT_Test_Cases
///             :project:  VRTE
/// @endverbatim
class MethodServerSerializedNoInput_UT : public ::testing::Test
{
public:
    using TestNoInputServer     = MethodServerSerialized<uint32_t>;
    using RpcRequest            = pipc::rpc::RequestMsg<pipc::loan::LoanId>;
    using Placeholder           = pipc::utils::Placeholder;
    using E2EResult             = com::e2e::InternalResult;
    using E2EProfileCheckStatus = com::e2e::InternalProfileCheckStatus;
    using Storage               = std::aligned_storage<64U>::type;

    MethodServerSerializedNoInput_UT()
    {
        EXPECT_CALL(argsChecker, getE2EHeaderLength()).WillRepeatedly(Return(0U));
        EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(0U));

        testServer = std::make_unique<TestNoInputServer>(contextIpc,
                                                         methodCfgIpc,
                                                         methodQueue,
                                                         std::move(argsChecker_),
                                                         std::move(outputSerializer_),
                                                         std::move(outputProtector_));
        testServer->RegisterProcessingFunction(processNoInputFunction.AsStdFunction());
    }

    ~MethodServerSerializedNoInput_UT()
    {
    }

    /** @brief The mocked-in method queue. */
    MethodQueue methodQueue{MethodCallProcessingMode::kEvent};
    /** @brief context configs. */
    config::ipc::DeploymentContext contextIpc{"testServiceIPC", 2, 0x2};
    /** @brief The method configuration (IPC deployment). */
    com::config::ipc::Method methodCfgIpc{"method1", 1, true, 42U, 42U};
    /** @brief Mocked processing function. */
    MockFunction<ara::core::Future<uint32_t>()> processNoInputFunction;
    /** @brief Mocked E2E checker. */
    UniquePtr<Mock_IE2EChecker> argsChecker_{std::make_unique<Mock_IE2EChecker>()};
    Mock_IE2EChecker& argsChecker{*reinterpret_cast<Mock_IE2EChecker*>(argsChecker_.get())};
    /** @brief Mocked serializer. */
    UniquePtr<Mock_ISerializer<uint32_t>> outputSerializer_{std::make_unique<Mock_ISerializer<uint32_t>>()};
    Mock_ISerializer<uint32_t>& outputSerializer{
        *reinterpret_cast<Mock_ISerializer<uint32_t>*>(outputSerializer_.get())};
    /** @brief Mocked E2E protector. */
    UniquePtr<Mock_IE2EProtector> outputProtector_{std::make_unique<Mock_IE2EProtector>()};
    Mock_IE2EProtector& outputProtector{*reinterpret_cast<Mock_IE2EProtector*>(outputProtector_.get())};
    /** @brief Unit under test. */
    std::unique_ptr<TestNoInputServer> testServer;
    /** @brief Some storage for method args & output. */
    std::pair<Storage, Storage> data;
    /** @brief E2E Check and Protect Arguments. */
    std::pair<SerializedSample*, SerializedSample*> dataPtrs;
};

/// @addtogroup MethodServerSerializedNoInput_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, invalid future case**
/// 
/// @endverbatim
//@ID{[SWS_CM_90480]}
TEST_F(MethodServerSerializedNoInput_UT, ProcessNextRequest_InvalidFuture)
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
    EXPECT_CALL(argsChecker, check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, dataPtrs.first->data(), dataPtrs.first->size())).WillOnce(Return(E2EResult{E2EProfileCheckStatus::kOk, {}}));
    EXPECT_CALL(processNoInputFunction, Call()).WillOnce(InvokeWithoutArgs(([&promise]() {
        ara::core::Future<uint32_t> future;
        return future;
    })));
    EXPECT_CALL(outputProtector, getE2EHeaderLength()).WillRepeatedly(Return(1U));
    EXPECT_CALL(testServer->pipcServer_, reply(_, false));

    testServer->processNextRequest();
}
} // namespace testing
} // namespace binding_pipc
} // namespace com
