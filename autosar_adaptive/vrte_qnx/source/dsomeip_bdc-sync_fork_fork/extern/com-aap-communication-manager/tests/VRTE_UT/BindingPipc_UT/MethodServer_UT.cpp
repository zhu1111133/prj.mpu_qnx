/// @copyright : 2022 Robert Bosch GmbH/ETAS GmbH. All rights reserved.

// PIPC mockins
#include "mockins/pipc/rpc/LoanServerBase.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// Common config
#include "Configs.hpp"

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
#include "pipc/utils/Optional.hpp"
#include "utils/MockFunctionWrapper.hpp"

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com::binding;

namespace com
{
namespace binding_pipc
{
namespace testing
{
/// @defgroup MethodServer_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MethodServer_UT
///     :id: TS_UT_METHODSERVER
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          MethodServer class.
///
///      **Test Design**
///
///          Creates a MethodServer instance with a 32 bit wide unsigned integer
///          as output and a single 32 bit wide unsigned integer as input. Then
///          a mocked function is registered as processing function and various
///          member functions are called.
///
///     .. doxygengroup:: MethodServer_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class MethodServer_UT : public ::testing::Test
{
public:
    /** @brief Limit of the methods for the capacity calculation of the command queue. */
    static constexpr size_t Methods{100};

    using TestServer  = MethodServer<MethodQueue<Methods>, uint32_t, uint32_t>;
    using RpcRequest  = pipc::rpc::RequestMsg<pipc::loan::LoanId>;
    using Placeholder = pipc::utils::Placeholder;

    MethodServer_UT()
    {
        commonExpects();
        testServerOptional.emplace(contextIpc, methodCfgIpc, methodQueue);
        testServer.RegisterProcessingFunction(processingFunction.asCommand());
    }
    /** @brief The mocked-in method queue. */
    MethodQueue<Methods> methodQueue{MethodCallProcessingMode::kEvent};
    /** @brief Mocked processing function. */
    MockFunctionWrapper<ara::core::Future<uint32_t>(uint32_t)> processingFunction;
    /** @brief Unit under test. */
    pipc::utils::Optional<TestServer> testServerOptional;
    TestServer& testServer = *testServerOptional;
    /** @brief Some storage for method args & output. */
    std::pair<uint32_t, uint32_t> data;
};

/// @addtogroup MethodServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Constructor with different deployment**
///
/// **Test Steps**
///
///  1. Create a MethodServer with an IPC method.
///  2. Create a MethodServer with an IMPLICIT method.
///
/// **Expected Result**
///
///  Constructor calls succeed.
///
/// @endverbatim
TEST_F(MethodServer_UT, Constructor)
{
    // IPC checked during UT creation

    testServerOptional.emplace(contextIpc, methodCfgIpc, methodQueue);
}

/// @addtogroup MethodServer_UT_Test_Cases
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
///  1. doRegistration() of the internal PIPC server was called during the
///     execution of init().
///  2. doUnregistration() of the internal PIPC server was called during the
///     execution of deinit().
///
/// @endverbatim
TEST_F(MethodServer_UT, init_deinit)
{
    EXPECT_CALL(testServer.pipcServer_, doRegistration);
    testServer.init();

    EXPECT_CALL(testServer.pipcServer_, doUnregistration);
    testServer.deinit();
}

/// @addtogroup MethodServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that offer returns correct value when successful**
///
/// **Test Steps**
///
///  1. Mock startOffer() of the internal PIPC server to return kOk.
///  2. Call Offer().
///
/// **Expected Result**
///
///  1. startOffer() of the internal PIPC server was called.
///  2. The returned result has a value.
///
/// @endverbatim
TEST_F(MethodServer_UT, Offer_Ok)
{
    EXPECT_CALL(testServer.pipcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));

    auto offer = testServer.Offer();
    EXPECT_TRUE(offer.HasValue());
}

/// @addtogroup MethodServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that offer returns correct value on failure**
///
/// **Test Steps**
///
///  1. Mock startOffer() of the internal PIPC server to return kGeneralError.
///  2. Call Offer().
///
/// **Expected Result**
///
///  1. startOffer() of the internal PIPC server was called.
///  2. The returned result indicates a kCommunicationStackError.
///
/// @endverbatim
TEST_F(MethodServer_UT, Offer_Err)
{
    EXPECT_CALL(testServer.pipcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto offer = testServer.Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup MethodServer_UT_Test_Cases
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
///  1. stopOffer() of the internal PIPC server was called.
///
/// @endverbatim
TEST_F(MethodServer_UT, StopOffer)
{
    EXPECT_CALL(testServer.pipcServer_, stopOffer).Times(1);
    testServer.StopOffer();
}

/// @addtogroup MethodServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the behaviour of processPendingReply**
///
/// **Test Steps**
///
///  1. Add a pending reply with a future resolving to a kNetworkBindingFailure.
///  2. Add a pending reply with a future resolving to the value 43.
///  3. Call processPendingReply() with the back of the pending replies list.
///  4. Call processPendingReply() with the back of the pending replies list.
///
/// **Expected Result**
///
///  1. The first call to processPendingReply() sets the output data to 43.
///  2. The number of pending replies must be 1.
///  3. The reply function of the internal PIPC server was called with valid set
///     to true.
///  4. The second call to processPendingReply() did not modify the output data.
///  5. The reply function of the internal PIPC server was called with valid set
///     to false.
///  6. The number of pending replies must be 0.
///
/// @endverbatim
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

    // Process the second element (value in future)
    EXPECT_CALL(testServer.pipcServer_, reply(_, true, false));
    testServer.processPendingReply(future1, RpcRequest{}, &outputData1);
    ASSERT_EQ(outputData1, 43U);

    // Process the first element (error in future)
    EXPECT_CALL(testServer.pipcServer_, reply(_, false, false));
    testServer.processPendingReply(future0, RpcRequest{}, &outputData0);
    ASSERT_EQ(outputData0, 0U);
}

/// @addtogroup MethodServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest through the registered
/// callback, no request available**
///
/// **Test Steps**
///
///  1. Mock addMethodInvocation() of the internal method queue to execute the
///     passed command.
///  2. Mock getNextPendingRequest() of the internal PIPC server to return
///     kQueueEmpty.
///  3. Call requestReceivedCbk().
///
/// **Expected Result**
///
///  1. addMethodInvocation() of the internal method queue was called once.
///  2. reply() of the internal PIPC server was not called.
///  3. The internal list of pending replies is empty.
///
/// @endverbatim
TEST_F(MethodServer_UT, ProcessNextRequest_ViaCallbackNoRequest)
{
    ON_CALL(testServer.methodQueue_, addMethodInvocation(_))
        .WillByDefault(::testing::Invoke([](MethodQueue<Methods>::Command cmd) { cmd(); }));
    EXPECT_CALL(testServer.methodQueue_, addMethodInvocation(_)).Times(1);

    EXPECT_CALL(testServer.pipcServer_, getNextPendingRequest(_, _))
        .WillOnce([](const auto&, std::pair<Placeholder*, Placeholder*>&) { return pipc::ReturnCode::kQueueEmpty; });

    EXPECT_CALL(testServer.pipcServer_, reply(_, _, _)).Times(0);

    // Call ProcessNextRequest via the registered callback
    testServer.pipcServer_.requestReceivedCbk();
}

/// @addtogroup MethodServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, future not ready**
///
/// **Test Steps**
///
///  1. Mock getNextPendingRequest() of the internal PIPC server to set the data
///     pointers to valid values and return kOk.
///  2. Mock Call() of the processing function to return a pending future.
///  3. Call ProcessNextRequest().
///
/// **Expected Result**
///
///  1. The internal list of pending replies has one element.
///
/// @endverbatim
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

    testServer.processNextRequest();
}

/// @addtogroup MethodServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, exception raised**
///
/// **Test Steps**
///
///  1. Mock getNextPendingRequest() of the internal PIPC server to set the data
///     pointers to valid values and return kOk.
///  2. Mock Call() of the processing function to return a
///     kNetworkBindingFailure.
///  3. Call ProcessNextRequest().
///
/// **Expected Result**
///
///  1. reply() of the internal PIPC server was called with valid set to false.
///
/// @endverbatim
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
    EXPECT_CALL(testServer.pipcServer_, reply(_, false, false));

    testServer.processNextRequest();
}

/// @addtogroup MethodServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, good case**
///
/// **Test Steps**
///
///  1. Mock getNextPendingRequest() of the internal PIPC server to set the data
///     pointers to valid values and return kOk.
///  2. Mock Call() of the processing function to return a future holding the
///     value 42.
///  3. Call ProcessNextRequest().
///
/// **Expected Result**
///
///  1. The second data pointed by getNextPendingRequest() is equal to 42.
///
/// @endverbatim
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
    EXPECT_CALL(testServer.pipcServer_, reply(_, true, false));

    testServer.processNextRequest();
    ASSERT_EQ(data.second, 42U);
}

/// @addtogroup MethodServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of processNextRequest, future ready after some
/// delay**
///
/// **Test Steps**
///
///  1. Mock getNextPendingRequest() of the internal PIPC server to set the data
///     pointers to valid values and return kOk.
///  2. Mock Call() of the processing function to return a pending future.
///  3. Call processNextRequest().
///  4. Set the underlying value of the future to 42.
///
/// **Expected Result**
///
///  1. Before setting the future's value reply() of the internal PIPC server
///     is called with valid = true.
///  2. After the future's value was set the list of pending replies is empty.
///  3. The second data pointed by getNextPendingRequest() is equal to 42.
///
/// @endverbatim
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
    EXPECT_CALL(testServer.pipcServer_, reply(_, true, false));
    promise.set_value(42U);
    ASSERT_EQ(data.second, 42U);
}

/// @addtogroup MethodServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of execute with a MethodServer of void input**
///
/// **Test Steps**
///
///  1. Create a MethodServer without arguments.
///  2. Register a processing function.
///  3. Call execute().
///
/// **Expected Result**
///
///  1. Call() of the processing function was executed.
///
/// @endverbatim
TEST_F(MethodServer_UT, execute_voidInput)
{
    MethodServer<MethodQueue<Methods>, uint32_t> voidServer{contextIpc, methodCfgIpc, methodQueue};
    MockFunctionWrapper<ara::core::Future<uint32_t>()> voidProcessingFunction;
    EXPECT_CALL(voidProcessingFunction, Call);
    voidServer.RegisterProcessingFunction(voidProcessingFunction.asCommand());
    std::pair<std::tuple<>*, uint32_t*> castDataPtrs;
    voidServer.execute(castDataPtrs);
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
