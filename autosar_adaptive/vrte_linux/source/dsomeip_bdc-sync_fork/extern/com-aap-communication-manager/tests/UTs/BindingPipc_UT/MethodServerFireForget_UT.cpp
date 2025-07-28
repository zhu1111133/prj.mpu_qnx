/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "mockins/pipc/rpc/LoanServerFireAndForget.hpp"
#include "mockins/pipc/rpc/ServerFireAndForget.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM mockins
#include "mockins/com/binding/MethodQueue.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

// Mocks
#include "mocks/com/e2e/Mock_IE2EChecker.hpp"

// Unit Under Test
#define private public
#define protected public
#include "binding_pipc/MethodServerFireForget.hpp"
#include "utils/FixedCapacityData.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com::binding;
using namespace com::e2e::testing;

namespace com
{
namespace binding_pipc
{
namespace testing
{
///
/// @defgroup MethodServerFireForget_UT_tests MethodServerFireForget tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodServerFireForget_UT
///     :id: TS_MethodServerFireForget_UT
///     :status: accepted
///     :tests: SWS_CM_90480
///
///         **Test Design**
///             Testing the following is working correctly:
///                 1. Method Request on E2E_check fire and forget methods.
///
///         .. doxygengroup:: MethodServerFireForget_UT_Test_Cases
///             :project:  VRTE
/// @endverbatim
class MethodServerFireForget_UT : public ::testing::Test
{
public:
    using E2EResult = com::e2e::InternalResult;

    /** @brief The mocked-in method queue. */
    MethodQueue methodQueue{MethodCallProcessingMode::kEvent};
    /** @brief Mocked E2E checker. */
    UniquePtr<Mock_IE2EChecker> argsChecker_{std::make_unique<Mock_IE2EChecker>()};
    Mock_IE2EChecker& argsChecker{*reinterpret_cast<Mock_IE2EChecker*>(argsChecker_.get())};
    /** @brief context configs. */
    config::ipc::DeploymentContext contextIpc{"testServiceIPC", 2, 0x2};
    /** @brief The method configuration (IPC deployment). */
    com::config::ipc::Method methodCfg{"method1", 1, true, 42U, 42U};
};

/// @addtogroup MethodServerFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call init and deinit**
/// 
/// @endverbatim
TEST_F(MethodServerFireForget_UT, init_deinit)
{
    MethodServerFireForget<> testServer{contextIpc, methodCfg, methodQueue, std::move(argsChecker_)};

    EXPECT_CALL(testServer.pipcServer_, doRegistration);
    testServer.init();

    EXPECT_CALL(testServer.pipcServer_, doUnregistration);
    testServer.deinit();
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call to Offer succeeds**
/// 
/// @endverbatim
TEST_F(MethodServerFireForget_UT, Offer_Ok)
{
    MethodServerFireForget<> testServer{contextIpc, methodCfg, methodQueue, std::move(argsChecker_)};

    EXPECT_CALL(testServer.pipcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));

    auto offer = testServer.Offer();
    EXPECT_TRUE(offer.HasValue());
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call to Offer returns correct value when fails**
/// 
/// @endverbatim
TEST_F(MethodServerFireForget_UT, Offer_Err)
{
    MethodServerFireForget<> testServer{contextIpc, methodCfg, methodQueue, std::move(argsChecker_)};

    EXPECT_CALL(testServer.pipcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto offer = testServer.Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call to StopOffer**
/// 
/// @endverbatim
TEST_F(MethodServerFireForget_UT, StopOffer)
{
    MethodServerFireForget<> testServer{contextIpc, methodCfg, methodQueue, std::move(argsChecker_)};

    EXPECT_CALL(testServer.pipcServer_, stopOffer).Times(1);
    testServer.StopOffer();
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Constructor for someip deployment and void input**
/// 
/// @endverbatim
TEST_F(MethodServerFireForget_UT, ConstructorVoid_Someip)
{
    /** @brief context configs. */
    config::someip::DeploymentContext contextSomeip{"testServiceSomeip", 2, 0x2, 1};
    /** @brief The method configuration (IPC deployment). */
    com::config::someip::Method methodCfgSomeip{"method1", 1, 42U, 42U};

    MethodServerFireForget<> testServer{contextSomeip, methodCfgSomeip, methodQueue, std::move(argsChecker_)};
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Construct & invocate processNextRequest with input args**
/// 
/// @endverbatim
TEST_F(MethodServerFireForget_UT, processNextRequest_WithArgs)
{
    MethodServerFireForget<uint32_t> testServer{contextIpc, methodCfg, methodQueue, std::move(argsChecker_)};
    MockFunction<void(uint32_t)> processingFunction;
    testServer.RegisterProcessingFunction(processingFunction.AsStdFunction());
    EXPECT_CALL(testServer.pipcServer_, processNextRequest());
    testServer.processNextRequest();

    // Also call ProcessNext once for coverage
    EXPECT_CALL(testServer.pipcServer_, processNextRequest());
    MethodServerFireForget<uint32_t>::ProcessNextRequest(&testServer);
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Construct & invocate processNextRequest without input args**
/// 
/// @endverbatim
TEST_F(MethodServerFireForget_UT, processNextRequest_WithoutArgs)
{
    MethodServerFireForget<> testServer{contextIpc, methodCfg, methodQueue, std::move(argsChecker_)};
    MockFunction<void()> processingFunction;
    testServer.RegisterProcessingFunction(processingFunction.AsStdFunction());
    EXPECT_CALL(testServer.pipcServer_, processNextRequest());
    testServer.processNextRequest();
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of execute, good case**
/// 
/// @endverbatim
//@ID{[SWS_CM_90480]}
TEST_F(MethodServerFireForget_UT, execute_Ok)
{
    InSequence s;
    MethodServerFireForget<> testServer{contextIpc, methodCfg, methodQueue, std::move(argsChecker_)};
    MockFunction<void()> processingFunction;
    utils::FixedCapacityData<MAX_E2E_PAYLOAD_SIZE> requestData;
    testServer.RegisterProcessingFunction(processingFunction.AsStdFunction());
    EXPECT_CALL(argsChecker, check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, requestData.data(), requestData.size())).Times(1);
    EXPECT_CALL(processingFunction, Call).Times(1);
    testServer.execute(requestData);
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of execute, e2e error**
/// 
/// @endverbatim
//@ID{[SWS_CM_90480]}
TEST_F(MethodServerFireForget_UT, execute_Err_e2e)
{
    InSequence s;
    MethodServerFireForget<> testServer{contextIpc, methodCfg, methodQueue, std::move(argsChecker_)};
    MockFunction<void()> processingFunction;
    utils::FixedCapacityData<MAX_E2E_PAYLOAD_SIZE> requestData;
    uint32_t dataId = 7U;
    uint32_t counter = 5U;
    testServer.RegisterProcessingFunction(processingFunction.AsStdFunction());
    EXPECT_CALL(argsChecker, check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, requestData.data(), requestData.size()))
        .WillOnce(DoAll(SetArgReferee<2>(dataId),
                        SetArgReferee<4>(counter),
                        Return(E2EResult{com::e2e::InternalProfileCheckStatus::kError, {}})));
    EXPECT_CALL(methodQueue, invokeE2EErrorHandler(_, dataId, counter));
    testServer.execute(requestData);
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
