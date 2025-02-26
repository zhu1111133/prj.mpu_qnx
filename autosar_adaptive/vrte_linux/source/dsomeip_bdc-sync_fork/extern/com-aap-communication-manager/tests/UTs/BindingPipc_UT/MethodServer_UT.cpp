/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "mockins/pipc/rpc/LoanServerBase.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM mockins
#include "mockins/com/binding/MethodQueue.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

// Unit Under Test
#define private public
#define protected public
#include "binding_pipc/MethodServer.hpp"
#undef private
#undef protected

// Other includes
#include "gtest/gtest.h"

using namespace ::testing;
using namespace com::binding;

namespace com
{
namespace binding_pipc
{
namespace testing
{
class MethodServer_UT : public ::testing::Test
{
public:
    using TestServer  = MethodServer<uint32_t, uint32_t>;
    using RpcRequest  = pipc::rpc::RequestMsg<pipc::loan::LoanId>;
    using Placeholder = pipc::utils::Placeholder;

    MethodServer_UT()
    {
        testServer.RegisterProcessingFunction(processingFunction.AsStdFunction());
    }

    ~MethodServer_UT()
    {
    }

    /** @brief The mocked-in method queue. */
    MethodQueue methodQueue{MethodCallProcessingMode::kEvent};
    /** @brief context configs. */
    config::ipc::DeploymentContext contextIpc{"testServiceIPC", 2, 0x2};
    /** @brief The method configuration (IPC deployment). */
    com::config::ipc::Method methodCfgIpc{"method1", 1, true, 42U, 42U};
    /** @brief Mocked processing function. */
    MockFunction<ara::core::Future<uint32_t>(uint32_t)> processingFunction;
    /** @brief Unit under test. */
    TestServer testServer{contextIpc, methodCfgIpc, methodQueue};
    /** @brief Some storage for method args & output. */
    std::pair<uint32_t, uint32_t> data;
};

/** @test Call init and deinit. */
TEST_F(MethodServer_UT, init_deinit)
{
    EXPECT_CALL(testServer.pipcServer_, doRegistration);
    testServer.init();

    EXPECT_CALL(testServer.pipcServer_, doUnregistration);
    testServer.deinit();
}

/**
 * @test Call to Offer succeeds.
 */
TEST_F(MethodServer_UT, Offer_Ok)
{
    EXPECT_CALL(testServer.pipcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));

    auto offer = testServer.Offer();
    EXPECT_TRUE(offer.HasValue());
}

/**
 * @test Call to Offer returns correct value when fails.
 */
TEST_F(MethodServer_UT, Offer_Err)
{
    EXPECT_CALL(testServer.pipcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto offer = testServer.Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/**
 * @test Call to StopOffer.
 */
TEST_F(MethodServer_UT, StopOffer)
{
    EXPECT_CALL(testServer.pipcServer_, stopOffer).Times(1);
    testServer.StopOffer();
}

/**
 * @test Calls to processPendingReply.
 */
TEST_F(MethodServer_UT, processPendingReply)
{
    uint32_t outputData0 = 0U;
    uint32_t outputData1 = 0U;
    ara::core::Promise<uint32_t> promise0;
    ara::core::Promise<uint32_t> promise1;
    promise0.SetError(ComErrc::kNetworkBindingFailure);
    promise1.set_value(43U);
    auto future0 = promise0.get_future();
    auto future1 = promise1.get_future();

    // Queue with two elements
    auto& pendingReply0 = testServer.addPendingReply(std::move(future0), RpcRequest{}, &outputData0);
    auto& pendingReply1 = testServer.addPendingReply(std::move(future1), RpcRequest{}, &outputData1);

    // Process the second element (value in future)
    EXPECT_CALL(testServer.pipcServer_, reply(_, true));
    testServer.processPendingReply(testServer.pendingReplies_.back().future, pendingReply1);
    ASSERT_EQ(outputData1, 43U);
    ASSERT_EQ(testServer.pendingReplies_.size(), 1U);

    // Process the first element (error in future)
    EXPECT_CALL(testServer.pipcServer_, reply(_, false));
    testServer.processPendingReply(testServer.pendingReplies_.back().future, pendingReply0);
    ASSERT_EQ(outputData0, 0U);
    ASSERT_EQ(testServer.pendingReplies_.size(), 0U);
}

/**
 * @test Invocation of processNextRequest, no request available.
 */
TEST_F(MethodServer_UT, ProcessNextRequest_NoRequest)
{
    EXPECT_CALL(testServer.pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([](const auto&, std::pair<Placeholder*, Placeholder*>&) { return pipc::ReturnCode::kQueueEmpty; });

    TestServer::ProcessNextRequest(&testServer);
}

/**
 * @test Invocation of processNextRequest, future not ready.
 */
TEST_F(MethodServer_UT, ProcessNextRequest_FutureNotReady)
{
    ara::core::Promise<uint32_t> promise;
    EXPECT_CALL(testServer.pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(processingFunction, Call).WillOnce([&promise](uint32_t) { return promise.get_future(); });

    TestServer::ProcessNextRequest(&testServer);
    ASSERT_EQ(testServer.pendingReplies_.size(), 1U);
}

/**
 * @test Invocation of processNextRequest, exception raised.
 */
TEST_F(MethodServer_UT, ProcessNextRequest_ErrorInFuture)
{
    ara::core::Promise<uint32_t> promise;
    EXPECT_CALL(testServer.pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(processingFunction, Call).WillOnce([&promise](uint32_t) {
        promise.SetError(ComErrc::kNetworkBindingFailure);
        return promise.get_future();
    });
    EXPECT_CALL(testServer.pipcServer_, reply(_, false));

    TestServer::ProcessNextRequest(&testServer);
}

/**
 * @test Invocation of processNextRequest, good case.
 *
 * Also checks that the method output is set correctly.
 */
TEST_F(MethodServer_UT, ProcessNextRequest_Ok)
{
    // Also set the method arg once to be checked
    data.first = 1U;
    EXPECT_CALL(testServer.pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(processingFunction, Call(1U)).WillOnce([](uint32_t) {
        ara::core::Promise<uint32_t> promise;
        promise.set_value(42U);
        return promise.get_future();
    });
    EXPECT_CALL(testServer.pipcServer_, reply(_, true));

    TestServer::ProcessNextRequest(&testServer);
    ASSERT_EQ(data.second, 42U);
}

/**
 * @test Invocation of processNextRequest, future ready after some delay.
 *
 * Also checks that the method output is set correctly.
 */
TEST_F(MethodServer_UT, ProcessNextRequest_Ok_FutureDelayed)
{
    ara::core::Promise<uint32_t> promise;
    EXPECT_CALL(testServer.pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(processingFunction, Call).WillOnce([&promise](uint32_t) { return promise.get_future(); });

    testServer.processNextRequest();
    EXPECT_CALL(testServer.pipcServer_, reply(_, true));
    promise.set_value(42U);
    ASSERT_TRUE(testServer.pendingReplies_.empty());
    ASSERT_EQ(data.second, 42U);
}

/**
 * @test Invocation of execute with a MethodServer of void input.
 */
TEST_F(MethodServer_UT, execute_voidInput)
{
    MethodServer<uint32_t> voidServer{contextIpc, methodCfgIpc, methodQueue};
    MockFunction<ara::core::Future<uint32_t>()> voidProcessingFunction;
    EXPECT_CALL(voidProcessingFunction, Call);
    voidServer.RegisterProcessingFunction(voidProcessingFunction.AsStdFunction());
    std::pair<std::tuple<>*, uint32_t*> castDataPtrs;
    voidServer.execute(castDataPtrs);
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
