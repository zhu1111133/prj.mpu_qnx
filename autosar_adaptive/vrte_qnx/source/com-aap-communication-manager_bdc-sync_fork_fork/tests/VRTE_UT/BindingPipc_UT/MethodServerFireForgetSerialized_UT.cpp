//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// PIPC mockins
#include "mockins/pipc/rpc/LoanServerFireAndForgetUntyped.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// Common config
#include "Configs.hpp"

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

#include "utils/MockFunctionWrapper.hpp"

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
/// @defgroup MethodServerFireForgetSerialized_UT_Tests MethodServerFireForgetSerialized tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodServerFireForgetSerialized_UT
///     :id: TS_MethodServerFireForgetSerialized_UT
///     :status: accepted
///     :tests: SWS_CM_EXT_90462_1, SWS_CM_EXT_90480_1, SWS_CM_EXT_90490_1, SWS_CM_EXT_90491_1,
///             PRS_E2E_EXT_00319_00001
///     :tags: test_req_based
///
///     **Test Scope**
///
///          This unit test cases verify the functionality of Method Request serialization on E2E_check fire
///          and forget methods as well as the E2E protection header removal from the serialized data.
///
///      **Test Design**
///
///          Check the creation of a new MethodServerFireForgetSerialized instance and call various
///          member functions.
///
///         .. doxygengroup:: MethodServerFireForgetSerialized_UT_Test_Cases
///             :project:  VRTE
/// @endverbatim
class MethodServerFireForgetSerialized_UT : public ::testing::Test
{
public:
    /** @brief Limit of the methods for the capacity calculation of the command queue. */
    static constexpr size_t Methods{100};

    using TestServer = MethodServerFireForgetSerialized<MethodQueue<Methods>, uint32_t>;
    using E2EResult  = com::e2e::InternalResult;

    MethodServerFireForgetSerialized_UT()
    {
        commonExpects();
        MyCallerClass::MockCallerClass = &callerClassSerialized;
        EXPECT_CALL(argsChecker, getE2EHeaderLength()).WillRepeatedly(Return(0U));

        testServer = std::make_unique<TestServer>(contextIpc,
                                                  methodCfgIpc,
                                                  methodQueue,
                                                  nullptr,
                                                  std::move(argsChecker_));

        testServer->RegisterProcessingFunction(processingFunction.asCommand());
    }

    /** @brief The mocked-in method queue. */
    MethodQueue<Methods> methodQueue{MethodCallProcessingMode::kEvent};
    /** @brief Mocked processing function. */
    MockFunctionWrapper<void(uint32_t)> processingFunction;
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
/// **Test Case: Constructor with different deployment**
///
/// **Test Steps**
///
///  1. Create a MethodServerFireForgetSerialized with an IPC method.
///  2. Create a MethodServerFireForgetSerialized with an IMPLICIT method.
///
/// **Expected Result**
///
///  Constructor calls succeed.
///
/// @endverbatim
TEST_F(MethodServerFireForgetSerialized_UT, Constructor)
{
    // IPC checked during UT creation

    testServer = std::make_unique<TestServer>(contextImplicit,
                                              methodCfgImplicit,
                                              methodQueue,
                                              nullptr,
                                              std::move(argsChecker_));
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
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
TEST_F(MethodServerFireForgetSerialized_UT, init_deinit)
{
    EXPECT_CALL(testServer->pipcServer_, doRegistration);
    testServer->init();

    EXPECT_CALL(testServer->pipcServer_, doUnregistration);
    testServer->deinit();
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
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
TEST_F(MethodServerFireForgetSerialized_UT, Offer_Ok)
{
    EXPECT_CALL(testServer->pipcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));

    auto offer = testServer->Offer();
    EXPECT_TRUE(offer.HasValue());
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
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
TEST_F(MethodServerFireForgetSerialized_UT, Offer_Err)
{
    EXPECT_CALL(testServer->pipcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto offer = testServer->Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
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
TEST_F(MethodServerFireForgetSerialized_UT, StopOffer)
{
    EXPECT_CALL(testServer->pipcServer_, stopOffer).Times(1);
    testServer->StopOffer();
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of ProcessNextRequest**
///
/// **Test Steps**
///  1. Invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
TEST_F(MethodServerFireForgetSerialized_UT, ProcessNextRequest)
{
    EXPECT_CALL(testServer->pipcServer_, processNextRequest());

    EXPECT_CALL(testServer->methodQueue_, addMethodInvocation(_))
        .WillOnce(::testing::Invoke([](MethodQueue<Methods>::Command cmd) { cmd(); }));

    // Call ProcessNextRequest via the registered callback
    testServer->pipcServer_.requestReceivedCbk();
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct & invocate processNextRequest for SomeIp deployment**
///
/// **Test Steps**
///  1. Construct & invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
TEST_F(MethodServerFireForgetSerialized_UT, ProcessNextRequest_SomeIp)
{
    auto someIpArgsChecker = std::make_unique<Mock_IE2EChecker>();

    MethodServerFireForgetSerialized<MethodQueue<Methods>, uint32_t> someIpServer{contextSomeIp,
                                                                                  methodCfgSomeIp,
                                                                                  methodQueue,
                                                                                  nullptr,
                                                                                  std::move(someIpArgsChecker)};

    EXPECT_CALL(someIpServer.pipcServer_, processNextRequest());

    ON_CALL(someIpServer.methodQueue_, addMethodInvocation(_))
        .WillByDefault(::testing::Invoke([](MethodQueue<Methods>::Command cmd) { cmd(); }));

    EXPECT_CALL(someIpServer.methodQueue_, addMethodInvocation(_)).Times(1);

    // Call ProcessNextRequest via the registered callback
    someIpServer.pipcServer_.requestReceivedCbk();
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of execute, good case**
///
/// **Test Steps**
///  1. Invocate execute.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90480_1, SWS_CM_EXT_90462_1, SWS_CM_EXT_90490_1, SWS_CM_EXT_90491_1]}
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerFireForgetSerialized_UT, execute_Ok)
{
    InSequence s;
    uint8_t requestBuffer[64];
    pipc::utils::Placeholder* requestData          = reinterpret_cast<pipc::utils::Placeholder*>(requestBuffer);
    uint32_t deserializeStart                      = 1U;
    const binding::SerializedSample& requestSample = *reinterpret_cast<const binding::SerializedSample*>(requestBuffer);
    // Invoking E2E_check on the protected serialized data
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, requestSample.data(), _))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));
    EXPECT_CALL(argsChecker, getE2EHeaderLength()).WillRepeatedly(Return(deserializeStart));
    // Removing E2E header from serialized data
    EXPECT_CALL(callerClassSerialized, callerfunction(_, deserializeStart, _, _));

    // Call execute through lambda in registerExecutor
    testServer->pipcServer_.registeredExecutor(*requestData);
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of execute with SomeIp deployment, good case**
///
/// **Test Steps**
///  1. Invocate execute.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerFireForgetSerialized_UT, execute_SomeIpOk)
{
    uint8_t requestBuffer[64];
    pipc::utils::Placeholder* requestData          = reinterpret_cast<pipc::utils::Placeholder*>(requestBuffer);
    uint32_t deserializeStart                      = 1U;
    const binding::SerializedSample& requestSample = *reinterpret_cast<const binding::SerializedSample*>(requestBuffer);

    auto someIpArgsChecker = std::make_unique<Mock_IE2EChecker>();
    EXPECT_CALL(*someIpArgsChecker,
                check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, requestSample.data(), _))
        .WillOnce(Return(E2EResult{com::e2e::InternalProfileCheckStatus::kOk, {}}));

    // Invoking E2E_check on the protected serialized data
    EXPECT_CALL(*someIpArgsChecker, getE2EHeaderLength()).WillRepeatedly(Return(deserializeStart));

    // Removing E2E header from serialized data
    EXPECT_CALL(callerClassSerialized, callerfunction(_, deserializeStart, _, _));

    MethodServerFireForgetSerialized<MethodQueue<Methods>, uint32_t> someIpServer{contextSomeIp,
                                                                                  methodCfgSomeIp,
                                                                                  methodQueue,
                                                                                  nullptr,
                                                                                  std::move(someIpArgsChecker)};

    // Call execute through lambda in registerExecutor
    someIpServer.pipcServer_.registeredExecutor(*requestData);
}

/// @addtogroup MethodServerFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of execute, e2e error**
///
/// **Test Steps**
///  1. Invocate execute.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90480_1]}
//@ID{[SWS_CM_EXT_90490_1]}
//@ID{[SWS_CM_EXT_90491_1]}
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerFireForgetSerialized_UT, execute_Err_e2e)
{
    InSequence s;
    uint8_t requestBuffer[64];
    pipc::utils::Placeholder* requestData          = reinterpret_cast<pipc::utils::Placeholder*>(requestBuffer);
    uint32_t dataId                                = 7U;
    uint32_t counter                               = 5U;
    const binding::SerializedSample& requestSample = *reinterpret_cast<const binding::SerializedSample*>(requestBuffer);
    // Invoking E2E_check on the protected serialized data
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _, requestSample.data(), _))
        .WillOnce(DoAll(SetArgReferee<2>(dataId),
                        SetArgReferee<4>(counter),
                        Return(E2EResult{com::e2e::InternalProfileCheckStatus::kError, {}})));
    EXPECT_CALL(methodQueue, invokeE2EErrorHandler(_, dataId, counter));
    testServer->execute(*requestData);
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
