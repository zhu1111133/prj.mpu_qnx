//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#include "MethodSkeletonImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/core/exception.h"
#include "ara/core/initialization.h"
#include "client_sock_utils.h"
#include "com/testing/bt/methods/imethods_proxy.h"
#include "utils_new.h"

using namespace com::testing::bt::methods;
using namespace com::testing::bt::methods::proxy;
using SMState = ara::com::e2e::SMState;
using E2EErrc = ara::com::e2e::E2EErrorDomain::Errc;

#define MQ_APP_NAME "/BT_Method_app1" // unique identifier

enum RequestType : uint8_t
{
    WAIT_FOR_OFFER_SERVICE                        = 1,
    WAIT_FOR_STOP_OFFER                           = 2,
    OFFER_SERVICE                                 = 3,
    PERFORM_E2E_METHOD_CALLS                      = 4,
    PERFORM_METHOD_MULTI_ARGS_CALLS               = 5,
    EXPECT_E2E_METHOD_RESPONDE_OK                 = 6,
    EXPECT_E2E_METHOD_CALL_RESPONDE_WRONG_COUNTER = 7,
    EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_1       = 8,
    EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_2       = 9,
    EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_3       = 10,
    EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_4       = 11,
    EXPECT_E2E_METHOD_FF_CALL                     = 12,
    EXPECT_METHOD_MULTI_ARGS_CALL                 = 13,
    EXPECT_METHOD_FF_MULTI_ARGS_CALL              = 14,
    EXPECT_E2E_METHOD_FF_VOIDINPUT_CALL           = 15
};

std::unique_ptr<sock_utils::ClientSock> controlSocket;

/// @defgroup BT_Methods_Scapy_tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_Methods_Scapy
///     :id: TS_BT_Methods_Scapy
///     :status: accepted
///     :tests: SWS_CM_90458, SWS_CM_90465, SWS_CM_90467, SWS_CM_90470, SWS_CM_90477,
///             SWS_CM_90482, SWS_CM_10464, SWS_CM_10465, SWS_CM_10471,
///             PRS_E2E_00742, PRS_E2E_00744, PRS_E2E_00745, PRS_E2E_00747, PRS_E2E_00750, PRS_E2E_00752, PRS_E2E_00753,
///             PRS_SOMEIP_00920, PRS_SOMEIP_00921, PRS_SOMEIP_00923, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR,
///             BP_DEP_ARA_SOMEIP
///
///         **Test Design**
///             Test methods using scapy. Test setup consists of starting two machines. One which will contain adaptive
///             applications, and one which will run python scripts which uses Scapy for SOMEIP message creation. Once
///             the adaptive test application is ready, it will use the controlSocket as a syncronization mechanism to
///             perform the test cases. This test will verify requirements, related to methods, that cannot be verified
///             using adaptive to adaptive tests, eg:
///                 - correct message structure on the network
///                 - correct message information on the network
///                 - simulation of e2e errors
///
///             !Note: Skeleton tests should come first then the proxy ones, and the first proxy test should be
///             TestE2EProxy. This is because of how the session id is created and allocated. If the tests are mixed,
///             the tests will fail at the session id check in scapy.
///
///         .. doxygengroup:: BT_Methods_Scapy_Test_Cases
///             :project: VRTE
/// @endverbatim
class BT_Methods_Scapy : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(MQ_APP_NAME);

        controlSocket.reset(new sock_utils::ClientSock("192.168.111.11", 5200));
        controlSocket->set_timeout(5);
    }

    template<typename ProxyMethod>
    void callE2EMethod(ProxyMethod& Method, bool hasValue, E2EErrc errc, SMState state)
    {
        noOfMethodCalls++;
        uint32_t stringSize = noOfMethodCalls;
        string proxyArg(stringSize, 'A');
        ara::core::Future<OutputMethodE2E> future = Method(proxyArg);
        ASSERT_EQ(future.wait_for(10s), ara::core::future_status::kReady) << "Method call timed out.";

        auto result = future.GetResult();
        ASSERT_EQ(result.HasValue(), hasValue);
        if (hasValue)
        {
            ASSERT_EQ(stringSize, result.Value().StringSize);
        }
        else
        {
            ASSERT_EQ(result.Error(), errc);
        }
        ASSERT_EQ(Method.GetE2EStateMachineState(), state);
    }

    uint32_t noOfMethodCalls{0};
};

/// @addtogroup BT_Methods_Scapy_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test E2E protected methods with kPoll Skeleton.**
///
/// **Test Steps**
///     1. Create skeleton with kPoll.
///     2. Call ProcessNextMethodCall while there are no requests.
///     3. Notify the scapy machine to perform the e2e method requests(normal and fire and forget).
///     3. Call ProcessNextMethodCall to process the requests.
///     4. Wait for the requests to be processed.
///     5. Verify that we got the correct number of errors with correct information.
///
/// **Expected Result:**
///     1. E2EErrorHandler is called with correct information.
///     2. List of kNoNewData contains one element(with correct information).
///        if ProcessNextMethodCall is called while there are no requests.
///     3. Error list contains four elements with correct information (errorCode, dataID, messageCounter).
///     4. Sample lists contains one element each.
///     5. Request and Response message format on scapy side is as expected.
///
/// ** Tests requirements:**
///     SWS_CM_90465, SWS_CM_90467, SWS_CM_90470, SWS_CM_10465,
///     SWS_CM_10471, PRS_E2E_00742, PRS_E2E_00744, PRS_E2E_00745, PRS_E2E_00750, PRS_E2E_00752,
///     PRS_E2E_00753
///
/// @endverbatim
TEST_F(BT_Methods_Scapy, TestE2ESkeletonInPollMode)
{
    INFO_PRINTF("Create Skeleton with the processing mode kPoll");
    MethodSkeleton methodPublisher(ara::com::InstanceIdentifier("1111"), ara::com::MethodCallProcessingMode::kPoll);

    controlSocket->send_message(RequestType{WAIT_FOR_OFFER_SERVICE});
    methodPublisher.OfferService();

    // In case no new request message is available, E2EErrorHandler shall be called
    methodPublisher.ProcessNextMethodCall();

    ASSERT_TRUE(methodPublisher.e2eNoNewDataCalled);

    controlSocket->send_message(RequestType{PERFORM_E2E_METHOD_CALLS});

    bool stopThread = false;
    std::thread t([&]() {
        while (!stopThread)
        {
            methodPublisher.ProcessNextMethodCall();
            std::this_thread::sleep_for(10ms);
        }
    });

    // Wait for correct and wrong requests (normal and ff methods).
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));

    stopThread = true;
    t.join();

    ASSERT_EQ(methodPublisher.listOfE2EError.size(), 3);
    // Normal methods
    ASSERT_EQ(methodPublisher.listOfE2EError[2120].size(), 2);
    EXPECT_EQ(methodPublisher.listOfE2EError[2120][0], std::make_tuple(E2EErrc::kError, 1));
    EXPECT_EQ(methodPublisher.listOfE2EError[2120][1], std::make_tuple(E2EErrc::kError, 2));
    // FF methods
    ASSERT_EQ(methodPublisher.listOfE2EError[2121].size(), 2);
    EXPECT_EQ(methodPublisher.listOfE2EError[2121][0], std::make_tuple(E2EErrc::kError, 1));
    EXPECT_EQ(methodPublisher.listOfE2EError[2121][1], std::make_tuple(E2EErrc::kError, 2));
    // FF void input methods
    ASSERT_EQ(methodPublisher.listOfE2EError[2122].size(), 2);
    EXPECT_EQ(methodPublisher.listOfE2EError[2122][0], std::make_tuple(E2EErrc::kError, 1));
    EXPECT_EQ(methodPublisher.listOfE2EError[2122][1], std::make_tuple(E2EErrc::kError, 2));

    ASSERT_EQ(methodPublisher.listOfMethodData.size(), 1);
    EXPECT_EQ(methodPublisher.listOfMethodData[0], "A");

    ASSERT_EQ(methodPublisher.listOfMethodFFData.size(), 1);
    EXPECT_EQ(methodPublisher.listOfMethodFFData[0], "A");

    ASSERT_EQ(methodPublisher.MethodFFE2EVoidInputCalls, 1);

    controlSocket->send_message(RequestType{WAIT_FOR_STOP_OFFER});
}

/// @addtogroup BT_Methods_Scapy_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test E2E protected methods with kEventSingleThread Skeleton.**
///
/// **Test Steps**
///     1. Create skeleton with kEventSingleThread.
///     2. Notify the scapy machine to perform the e2e method requests.
///     3. Wait for the requests to be processed.
///     4. Verify that we got the correct number of errors with correct information.
///
/// **Expected Result:**
///     1. E2EErrorHandler is called with correct information.
///     2. List of kNoNewData contains no data.
///     3. Error list contains four elements with correct information (errorCode, dataID, messageCounter).
///     4. Sample lists contains one element each.
///     5. Request and Response message format on scapy side is as expected.
///
/// ** Tests requirements:**
///     SWS_CM_90465, SWS_CM_90467, SWS_CM_90470, SWS_CM_10465,
///     SWS_CM_10471, PRS_E2E_00742, PRS_E2E_00744, PRS_E2E_00745, PRS_E2E_00750, PRS_E2E_00752,
///     PRS_E2E_00753
///
/// @endverbatim
TEST_F(BT_Methods_Scapy, TestE2ESkeletonInSingleThread)
{
    INFO_PRINTF("Create Skeleton with the processing mode kEventSingleThread");
    MethodSkeleton methodPublisher(ara::com::InstanceIdentifier("1111"),
                                   ara::com::MethodCallProcessingMode::kEventSingleThread);

    controlSocket->send_message(RequestType{WAIT_FOR_OFFER_SERVICE});
    methodPublisher.OfferService();

    controlSocket->send_message(RequestType{PERFORM_E2E_METHOD_CALLS});

    // Wait for correct and wrong requests (normal and ff methods).
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));

    ASSERT_FALSE(methodPublisher.e2eNoNewDataCalled);
    ASSERT_EQ(methodPublisher.listOfE2EError.size(), 3);
    // Normal methods
    ASSERT_EQ(methodPublisher.listOfE2EError[2120].size(), 2);
    EXPECT_EQ(methodPublisher.listOfE2EError[2120][0], std::make_tuple(E2EErrc::kError, 1));
    EXPECT_EQ(methodPublisher.listOfE2EError[2120][1], std::make_tuple(E2EErrc::kError, 2));
    // FF methods
    ASSERT_EQ(methodPublisher.listOfE2EError[2121].size(), 2);
    EXPECT_EQ(methodPublisher.listOfE2EError[2121][0], std::make_tuple(E2EErrc::kError, 1));
    EXPECT_EQ(methodPublisher.listOfE2EError[2121][1], std::make_tuple(E2EErrc::kError, 2));
    // FF void input methods
    ASSERT_EQ(methodPublisher.listOfE2EError[2122].size(), 2);
    EXPECT_EQ(methodPublisher.listOfE2EError[2122][0], std::make_tuple(E2EErrc::kError, 1));
    EXPECT_EQ(methodPublisher.listOfE2EError[2122][1], std::make_tuple(E2EErrc::kError, 2));

    ASSERT_EQ(methodPublisher.listOfMethodData.size(), 1);
    EXPECT_EQ(methodPublisher.listOfMethodData[0], "A");

    ASSERT_EQ(methodPublisher.listOfMethodFFData.size(), 1);
    EXPECT_EQ(methodPublisher.listOfMethodFFData[0], "A");

    ASSERT_EQ(methodPublisher.MethodFFE2EVoidInputCalls, 1);

    controlSocket->send_message(RequestType{WAIT_FOR_STOP_OFFER});
}

/// @addtogroup BT_Methods_Scapy_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test methods with multi arguments on skeleton side.**
///
/// **Test Steps**
///     1. Create skeleton with kEventSingleThread.
///     2. Notify the scapy machine to perform the method requests with multiple arguments.
///     3. Wait for the requests to be processed.
///     4. Verify that the arguments are in the correct order.
///
/// **Expected Result:**
///     1. Sample lists contain one element each.
///     2. Sample lists contain correct infomarion.
///     5. Request and Response message format on scapy side is as expected.
///
/// ** Tests requirements:**
///     PRS_SOMEIP_00923, SWS_CM_10312
///
/// @endverbatim
TEST_F(BT_Methods_Scapy, TestSkeletonMultiArgs)
{
    INFO_PRINTF("Create Skeleton with the processing mode kEventSingleThread");
    MethodSkeleton methodPublisher(ara::com::InstanceIdentifier("1111"),
                                   ara::com::MethodCallProcessingMode::kEventSingleThread);

    controlSocket->send_message(RequestType{WAIT_FOR_OFFER_SERVICE});
    methodPublisher.OfferService();

    controlSocket->send_message(RequestType{PERFORM_METHOD_MULTI_ARGS_CALLS});

    // Wait for method calls
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    ASSERT_TRUE(methodPublisher.sem.waitFor(1s));

    ASSERT_EQ(methodPublisher.listOfMultiArgsData.size(), 1);
    ASSERT_EQ(methodPublisher.listOfMultiArgsFFData.size(), 1);

    EXPECT_EQ(methodPublisher.listOfMultiArgsData[0], std::make_tuple("ABC", 1U, 2U));
    EXPECT_EQ(methodPublisher.listOfMultiArgsFFData[0], std::make_tuple("ABC", 1U, 2U));

    controlSocket->send_message(RequestType{WAIT_FOR_STOP_OFFER});
}

/// @addtogroup BT_Methods_Scapy_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test E2E methods on proxy side.**
///
/// **Test Steps**
///     1. Find service provided by scapy.
///     2. Call e2e method and notify scapy to send correct response.
///     3. Call e2e method and notify scapy to send response with kWrongSequence.
///     4. Call e2e method and notify scapy to send response with kkError.
///     5. Call e2e method fire and forget and verify payload on scapy side.
///
/// **Expected Result:**
///     1. Verify that GetE2EStateMachineState() returns the correct state.
///     2. Verify that the e2e result of the response is the expected one.
///     3. Verify on the scapy machine that the request message has the correct format.
///
/// ** Tests requirements:**
///     SWS_CM_90458, SWS_CM_90477, SWS_CM_90482, SWS_CM_10464, PRS_E2E_00742, SWS_CM_10465
///     PRS_E2E_00744, PRS_E2E_00745, PRS_E2E_00747, PRS_E2E_00753
///
/// @endverbatim
TEST_F(BT_Methods_Scapy, TestE2EProxy)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});

    INFO_PRINTF("IMethodsProxy - GetProxy");
    auto proxy = GetProxy<IMethodsProxy>(ara::com::InstanceIdentifier("1112"));
    ASSERT_TRUE(proxy);

    EXPECT_EQ(proxy->MethodE2E.GetE2EStateMachineState(), SMState::kNoData);

    // Successful E2E check
    controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_RESPONDE_OK});
    callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kInit);

    // Failed E2E check(WrongSequence)
    controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_CALL_RESPONDE_WRONG_COUNTER});
    callE2EMethod(proxy->MethodE2E, false, E2EErrc::kWrongSequence, SMState::kInit);

    // Failed E2E check(WrongCRC)
    controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_1});
    callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kInit);
    controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_2});
    callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kInit);
    controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_3});
    callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kInit);
    controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_4});
    callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kInvalid);

    // Check e2e for ff
    controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_FF_CALL});
    proxy->MethodFFE2E("A");

    // Check the feedback from the scapy machine
    bool methodE2EFFCallOk = false;
    controlSocket->get_message(methodE2EFFCallOk);
    ASSERT_TRUE(methodE2EFFCallOk);

    // Check e2e for ff with void input
    controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_FF_VOIDINPUT_CALL});
    proxy->MethodFFE2EVoidInput();

    // Check the feedback from the scapy machine
    bool MethodFFE2EVoidInputOk = false;
    controlSocket->get_message(MethodFFE2EVoidInputOk);
    ASSERT_TRUE(MethodFFE2EVoidInputOk);
}

/// @addtogroup BT_Methods_Scapy_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test methods with multi arguments on proxy side.**
///
/// **Test Steps**
///     1. Find service provided by scapy.
///     2. Call normal method and expect reply.
///     3. Call fire and forget method.
///
/// **Expected Result:**
///     1. Verify on the scapy side that method arguments are in the correct order.
///     2. Verify that the reply of the normal method is correct.
///
/// ** Tests requirements:**
///     PRS_SOMEIP_00920, PRS_SOMEIP_00921, SWS_CM_10312
///
/// @endverbatim
TEST_F(BT_Methods_Scapy, TestProxyMultiArgs)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});
    INFO_PRINTF("IMethodsProxy - GetProxy");
    auto proxy = GetProxy<IMethodsProxy>(ara::com::InstanceIdentifier("1112"));
    ASSERT_TRUE(proxy);

    controlSocket->send_message(RequestType{EXPECT_METHOD_MULTI_ARGS_CALL});
    auto future = proxy->MethodMultiArgs("ABC", 1U, 2U);
    ASSERT_EQ(future.wait_for(10s), ara::core::future_status::kReady) << "Method call timed out.";

    auto result = future.GetResult();
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(result.Value().StringSize, 3);
    ASSERT_EQ(result.Value().ErrorCode, 1);

    controlSocket->send_message(RequestType{EXPECT_METHOD_FF_MULTI_ARGS_CALL});
    proxy->MethodFFMultiArgs("ABC", 1U, 2U);

    // Check the feedback from the scapy machine
    bool methodFFCallOk = false;
    controlSocket->get_message(methodFFCallOk);
    ASSERT_TRUE(methodFFCallOk);
}
