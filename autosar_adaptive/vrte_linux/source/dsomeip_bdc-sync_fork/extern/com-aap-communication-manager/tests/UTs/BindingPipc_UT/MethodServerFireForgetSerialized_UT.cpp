/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "mockins/pipc/rpc/LoanServerFireAndForgetUntyped.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM mockins
#include "mockins/com/binding/CallerClassFireForgetSerialized_Static.hpp"
#include "mockins/com/binding/MethodQueue.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

// Mocks
#include "mocks/com/e2e/Mock_IE2EChecker.hpp"

// Unit Under Test
#define private public
#define protected public
#include "binding_pipc/MethodServerFireForgetSerialized.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace ::testing;
using namespace ara::com;
using namespace ara::com::e2e;
using namespace com::binding;
using namespace com::binding::testing;
using namespace com::e2e::testing;

// Global pointer for static direction in the mocked-in CallerClassSerialized
using MyCallerClass     = CallerClassFireForgetSerialized<uint32_t>;
using MyMockCallerClass = Mock_CallerClassFireForgetSerialized<uint32_t>;
template<>
MyMockCallerClass* MyCallerClass::MockCallerClass = nullptr;

namespace com
{
namespace binding_pipc
{
namespace testing
{
///
/// @defgroup MethodServerFireForgetSerialized_UT_tests MethodServerFireForgetSerialized tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodServerFireForgetSerialized_UT
///     :id: TS_MethodServerFireForgetSerialized_UT
///     :status: accepted
///     :tests: SWS_CM_90462, SWS_CM_90480
///
///         **Test Design**
///             Testing the following is working correctly:
///                 1. Method Request serialization on E2E_check fire and forget methods.
///                 3. E2E protection header removal from the serialized data.
///
///         .. doxygengroup:: MethodServerFireForgetSerialized_UT_Test_Cases
///             :project:  VRTE
/// @endverbatim
class MethodServerFireForgetSerialized_UT : public ::testing::Test
{
public:
    using TestServer = MethodServerFireForgetSerialized<uint32_t>;
    using E2EResult  = com::e2e::InternalResult;

    MethodServerFireForgetSerialized_UT()
    {
        MyCallerClass::MockCallerClass = &callerClassSerialized;
        EXPECT_CALL(argsChecker, getE2EHeaderLength()).WillRepeatedly(Return(0U));

        testServer = std::make_unique<TestServer>(contextIpc,
                                                  methodCfgIpc,
                                                  methodQueue,
                                                  nullptr,
                                                  std::move(argsChecker_));

        testServer->RegisterProcessingFunction(processingFunction.AsStdFunction());
    }

    /** @brief The mocked-in method queue. */
    MethodQueue methodQueue{MethodCallProcessingMode::kEvent};
    /** @brief context configs. */
    config::ipc::DeploymentContext contextIpc{"testServiceIPC", 2, 0x2};
    config::someip::DeploymentContext contextSoIp{"testServiceSOIP", 4, 0x4, 1};
    /** @brief The method configuration (IPC deployment). */
    com::config::ipc::Method methodCfgIpc{"method1", 1, true, 42U, 42U};
    /** @brief The method configuration (Some/Ip deployment). */
    com::config::someip::Method methodCfgSomeIp{"method1", 1, 42U, 42U};
    /** @brief Mocked processing function. */
    MockFunction<void(uint32_t)> processingFunction;
    /** @brief Mocked E2E checker. */
    UniquePtr<Mock_IE2EChecker> argsChecker_{std::make_unique<Mock_IE2EChecker>()};
    Mock_IE2EChecker& argsChecker{*reinterpret_cast<Mock_IE2EChecker*>(argsChecker_.get())};
    /** @brief Unit under test. */
    std::unique_ptr<TestServer> testServer;
    /** @brief Mocked caller class serialized. */
    MyMockCallerClass callerClassSerialized;
};

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call init and deinit**
///
/// @endverbatim
TEST_F(MethodServerFireForgetSerialized_UT, init_deinit)
{
    EXPECT_CALL(testServer->pipcServer_, doRegistration);
    testServer->init();

    EXPECT_CALL(testServer->pipcServer_, doUnregistration);
    testServer->deinit();
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call to Offer succeeds**
///
/// @endverbatim
TEST_F(MethodServerFireForgetSerialized_UT, Offer_Ok)
{
    EXPECT_CALL(testServer->pipcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));

    auto offer = testServer->Offer();
    EXPECT_TRUE(offer.HasValue());
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call to Offer returns correct value when fails**
///
/// @endverbatim
TEST_F(MethodServerFireForgetSerialized_UT, Offer_Err)
{
    EXPECT_CALL(testServer->pipcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto offer = testServer->Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call to StopOffer**
///
/// @endverbatim
TEST_F(MethodServerFireForgetSerialized_UT, StopOffer)
{
    EXPECT_CALL(testServer->pipcServer_, stopOffer).Times(1);
    testServer->StopOffer();
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of ProcessNextRequest**
///
/// @endverbatim
TEST_F(MethodServerFireForgetSerialized_UT, ProcessNextRequest)
{
    EXPECT_CALL(testServer->pipcServer_, processNextRequest());
    TestServer::ProcessNextRequest(testServer.get());
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of execute, good case**
///
/// @endverbatim
//@ID{[SWS_CM_90480, SWS_CM_90462]}
TEST_F(MethodServerFireForgetSerialized_UT, execute_Ok)
{
    InSequence s;
    pipc::utils::Placeholder requestData;
    uint32_t deserializeStart                      = 1U;
    const binding::SerializedSample& requestSample = *reinterpret_cast<const binding::SerializedSample*>(&requestData);
    // Invoking E2E_check on the protected serialized data
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, requestSample.data(), _))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
    EXPECT_CALL(argsChecker, getE2EHeaderLength()).WillRepeatedly(Return(deserializeStart));
    // Removing E2E header from serialized data
    EXPECT_CALL(callerClassSerialized, callerfunction(_, deserializeStart, _, _));
    testServer->execute(requestData);
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Invocation of execute, e2e error**
///
/// @endverbatim
//@ID{[SWS_CM_90480]}
TEST_F(MethodServerFireForgetSerialized_UT, execute_Err_e2e)
{
    InSequence s;
    pipc::utils::Placeholder requestData;
    uint32_t dataId                                = 7U;
    uint32_t counter                               = 5U;
    const binding::SerializedSample& requestSample = *reinterpret_cast<const binding::SerializedSample*>(&requestData);
    // Invoking E2E_check on the protected serialized data
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, requestSample.data(), _))
        .WillOnce(DoAll(SetArgReferee<2>(dataId),
                        SetArgReferee<4>(counter),
                        Return(E2EResult{com::e2e::InternalProfileCheckStatus::kError, {}})));
    EXPECT_CALL(methodQueue, invokeE2EErrorHandler(_, dataId, counter));
    testServer->execute(requestData);
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Construct a method server with Some/Ip config**
///
/// @endverbatim
TEST_F(MethodServerFireForgetSerialized_UT, Constructor_SomeIpConfig)
{
    MethodServerFireForgetSerialized<uint32_t> someIpServer{contextSoIp,
                                                            methodCfgSomeIp,
                                                            methodQueue,
                                                            nullptr,
                                                            std::move(testServer->argsChecker_)};
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
