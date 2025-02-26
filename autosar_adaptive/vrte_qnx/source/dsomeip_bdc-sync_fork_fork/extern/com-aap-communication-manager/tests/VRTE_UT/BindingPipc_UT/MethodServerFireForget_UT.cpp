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
#include "mockins/pipc/rpc/LoanServerFireAndForget.hpp"
#include "mockins/pipc/rpc/ServerFireAndForget.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// Common config
#include "Configs.hpp"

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

#include "utils/MockFunctionWrapper.hpp"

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
/// @defgroup MethodServerFireForget_UT_Tests MethodServerFireForget tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodServerFireForget_UT
///     :id: TS_MethodServerFireForget_UT
///     :status: accepted
///     :tests: SWS_CM_EXT_90480_1, SWS_CM_EXT_90490_1, SWS_CM_EXT_90491_1, 
///             PRS_E2E_EXT_00319_00001
///     :tags: test_req_based
///
///     **Test Scope**
///
///         This unit test cases verify the functionality of Method Request on E2E_check fire and forget methods.
///
///     **Test Design**
///
///         Check the creation of a new MethodServerFireForget instance and call various
///         member functions.
///
///         .. doxygengroup:: MethodServerFireForget_UT_Test_Cases
///             :project:  VRTE
/// @endverbatim
class MethodServerFireForget_UT : public ::testing::Test
{
public:
    using E2EResult = com::e2e::InternalResult;

    MethodServerFireForget_UT()
    {
        commonExpects();
    }

    /** @brief Limit of the methods for the capacity calculation of the command queue. */
    static constexpr size_t Methods{100};
    /** @brief The mocked-in method queue. */
    MethodQueue<Methods> methodQueue{MethodCallProcessingMode::kEvent};
    /** @brief Mocked E2E checker. */
    UniquePtr<Mock_IE2EChecker> argsChecker_{std::make_unique<Mock_IE2EChecker>()};
    Mock_IE2EChecker& argsChecker{*reinterpret_cast<Mock_IE2EChecker*>(argsChecker_.get())};
};

/// @addtogroup MethodServerFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Constructor with different deployment**
///
/// **Test Steps**
///
///  1. Create a MethodServerFireForget with an IPC method.
///  2. Create a MethodServerFireForget with an IMPLICIT method.
///
/// **Expected Result**
///
///  Constructor calls succeed.
///
/// @endverbatim
TEST_F(MethodServerFireForget_UT, Constructor)
{
    // IPC
    {
        MethodServerFireForget<MethodQueue<Methods>> testServer{contextIpc,
                                                                methodCfgIpc,
                                                                methodQueue,
                                                                std::move(argsChecker_)};
    }

    // Implicit
    {
        MethodServerFireForget<MethodQueue<Methods>> testServer{contextImplicit,
                                                                methodCfgImplicit,
                                                                methodQueue,
                                                                std::move(argsChecker_)};
    }
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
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
TEST_F(MethodServerFireForget_UT, init_deinit)
{
    MethodServerFireForget<MethodQueue<Methods>> testServer{contextIpc,
                                                            methodCfgIpc,
                                                            methodQueue,
                                                            std::move(argsChecker_)};

    EXPECT_CALL(testServer.pipcServer_, doRegistration);
    testServer.init();

    EXPECT_CALL(testServer.pipcServer_, doUnregistration);
    testServer.deinit();
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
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
TEST_F(MethodServerFireForget_UT, Offer_Ok)
{
    MethodServerFireForget<MethodQueue<Methods>> testServer{contextIpc,
                                                            methodCfgIpc,
                                                            methodQueue,
                                                            std::move(argsChecker_)};

    EXPECT_CALL(testServer.pipcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));

    auto offer = testServer.Offer();
    EXPECT_TRUE(offer.HasValue());
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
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
TEST_F(MethodServerFireForget_UT, Offer_Err)
{
    MethodServerFireForget<MethodQueue<Methods>> testServer{contextIpc,
                                                            methodCfgIpc,
                                                            methodQueue,
                                                            std::move(argsChecker_)};

    EXPECT_CALL(testServer.pipcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto offer = testServer.Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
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
TEST_F(MethodServerFireForget_UT, StopOffer)
{
    MethodServerFireForget<MethodQueue<Methods>> testServer{contextIpc,
                                                            methodCfgIpc,
                                                            methodQueue,
                                                            std::move(argsChecker_)};

    EXPECT_CALL(testServer.pipcServer_, stopOffer).Times(1);
    testServer.StopOffer();
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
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
TEST_F(MethodServerFireForget_UT, processNextRequest_SomeIp)
{
    MethodServerFireForget<MethodQueue<Methods>> testServer{contextSomeIp,
                                                            methodCfgSomeIp,
                                                            methodQueue,
                                                            std::move(argsChecker_)};

    MockFunctionWrapper<void()> processingFunction;
    testServer.RegisterProcessingFunction(processingFunction.asCommand());

    // Call ProcessNext through the receive callback once for coverage
    ON_CALL(testServer.methodQueue_, addMethodInvocation(_))
        .WillByDefault(::testing::Invoke([](MethodQueue<Methods>::Command cmd) { cmd(); }));
    EXPECT_CALL(testServer.methodQueue_, addMethodInvocation(_)).Times(1);

    EXPECT_CALL(testServer.pipcServer_, processNextRequest());

    testServer.pipcServer_.requestReceivedCbk();
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct & invocate processNextRequest with input args**
///
/// **Test Steps**
///  1. Construct & invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
TEST_F(MethodServerFireForget_UT, processNextRequest_WithArgs)
{
    MethodServerFireForget<MethodQueue<Methods>, uint32_t> testServer{contextIpc,
                                                                      methodCfgIpc,
                                                                      methodQueue,
                                                                      std::move(argsChecker_)};
    MockFunctionWrapper<void(uint32_t)> processingFunction;
    testServer.RegisterProcessingFunction(processingFunction.asCommand());
    EXPECT_CALL(testServer.pipcServer_, processNextRequest());
    testServer.processNextRequest();

    // Cover lambda in registerExecutor
    std::tuple<uint32_t> args{0U};
    EXPECT_CALL(processingFunction, Call(std::get<0>(args)));
    testServer.pipcServer_.registeredExecutor(args);

    // Also call ProcessNext through the receive callback once for coverage
    ON_CALL(testServer.methodQueue_, addMethodInvocation(_))
        .WillByDefault(::testing::Invoke([](MethodQueue<Methods>::Command cmd) { cmd(); }));
    EXPECT_CALL(testServer.methodQueue_, addMethodInvocation(_)).Times(1);

    EXPECT_CALL(testServer.pipcServer_, processNextRequest());

    testServer.pipcServer_.requestReceivedCbk();
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct & invocate processNextRequest without input args**
///
/// **Test Steps**
///  1. Construct & invocate processNextRequest.
///
/// **Expected Result**
///  Expected calls are successful.
///
/// @endverbatim
TEST_F(MethodServerFireForget_UT, processNextRequest_WithoutArgs)
{
    MethodServerFireForget<MethodQueue<Methods>> testServer{contextIpc,
                                                            methodCfgIpc,
                                                            methodQueue,
                                                            std::move(argsChecker_)};
    MockFunctionWrapper<void()> processingFunction;
    testServer.RegisterProcessingFunction(processingFunction.asCommand());
    EXPECT_CALL(testServer.pipcServer_, processNextRequest());
    testServer.processNextRequest();
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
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
//@ID{[SWS_CM_EXT_90480_1]}
//@ID{[SWS_CM_EXT_90490_1]}
//@ID{[SWS_CM_EXT_90491_1]}
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(MethodServerFireForget_UT, execute_Ok)
{
    InSequence s;
    MethodServerFireForget<MethodQueue<Methods>> testServer{contextIpc,
                                                            methodCfgIpc,
                                                            methodQueue,
                                                            std::move(argsChecker_)};
    MockFunctionWrapper<void()> processingFunction;
    utils::FixedCapacityData<MAX_E2E_PAYLOAD_SIZE> requestData;
    testServer.RegisterProcessingFunction(processingFunction.asCommand());
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      requestData.data(),
                      requestData.size()))
        .Times(1);
    EXPECT_CALL(processingFunction, Call).Times(1);

    // Call execute through lambda in registerExecutor
    testServer.pipcServer_.registeredExecutor(requestData);
}

/// @addtogroup MethodServerFireForget_UT_Test_Cases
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
TEST_F(MethodServerFireForget_UT, execute_Err_e2e)
{
    InSequence s;
    MethodServerFireForget<MethodQueue<Methods>> testServer{contextIpc,
                                                            methodCfgIpc,
                                                            methodQueue,
                                                            std::move(argsChecker_)};
    MockFunctionWrapper<void()> processingFunction;
    utils::FixedCapacityData<MAX_E2E_PAYLOAD_SIZE> requestData;
    uint32_t dataId  = 7U;
    uint32_t counter = 5U;
    testServer.RegisterProcessingFunction(processingFunction.asCommand());
    EXPECT_CALL(argsChecker,
                check(::com::e2e::MessageType::kRequest,
                      ::com::e2e::MessageResult::kOk,
                      _,
                      _,
                      _,
                      requestData.data(),
                      requestData.size()))
        .WillOnce(DoAll(SetArgReferee<2>(dataId),
                        SetArgReferee<4>(counter),
                        Return(E2EResult{com::e2e::InternalProfileCheckStatus::kError, {}})));
    EXPECT_CALL(methodQueue, invokeE2EErrorHandler(_, dataId, counter));
    testServer.execute(requestData);
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
