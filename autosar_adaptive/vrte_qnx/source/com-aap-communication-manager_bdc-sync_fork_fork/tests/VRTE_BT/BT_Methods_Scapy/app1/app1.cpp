//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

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

#define MQ_APP_NAME "/app1" // unique identifier

namespace tests
{
namespace binarytests
{
namespace bt_methods_scapy
{
namespace
{
// WindowSize = OkCount + ErrorCount + others(kRepeated, kWrongSequence) (PRS_E2E_00466)
// WindowSize >= MinOkState + MaxErrorState (PRS_E2E_CONSTR_03179, PRS_E2E_CONSTR_03180, PRS_E2E_CONSTR_03181)
// WindowSizeValid >= WindowSizeInvalid (PRS_E2E_CONSTR_06301)
// WindowSizeValid >= WindowSizeInit (PRS_E2E_CONSTR_06302)
// MinOkStateInvalid >= MinOkStateInit >= MinOkStateValid >= 1 (PRS_E2E_CONSTR_03178)
// MaxErrorStateValid >= MaxErrorStateInit >= MaxErrorStateInvalid >= 0 (PRS_E2E_CONSTR_03177)
// !!! Current implement: WindowSize = OkCount + ErrorCount (SWS_CM_10465)
// !!! WindowSizeInit can not be test. Because:
// !!! To test WindowSizeInit, we need WindowSizeInit = OkCount + ErrorCount and SMState = kInit. However
// !!! if OkCount >= MinOkStateInit
// !!!     then SMState = kValid
// !!! else ErrorCount = WindowSizeInit - OkCount > (WindowSizeInit - MinOkStateInit) >= MaxErrorStateInit
// !!!     then SMState = kInvalid
// !!! MinOkStateValid can not be test. Because:
// !!! To test MinOkStateValid, we start with OkCount >= MinOkStateValid and need to decrease OkCount to
// !!! OkCount < MinOkStateValid and ErrorCount <= MaxErrorStateValid. However
// !!! if OkCount < MinOkStateValid
// !!!     then ErrorCount = WindowSizeValid - OkCount > (WindowSizeValid - MinOkStateValid) >= MaxErrorStateValid
const uint32_t WindowSizeValid      = 9;
const uint32_t WindowSizeInit       = 8;
const uint32_t WindowSizeInvalid    = 7;
const uint32_t MinOkStateInvalid    = 4;
const uint32_t MinOkStateInit       = 3;
const uint32_t MinOkStateValid      = 2;
const uint32_t MaxErrorStateValid   = 4;
const uint32_t MaxErrorStateInit    = 3;
const uint32_t MaxErrorStateInvalid = 2;

enum RequestType : uint32_t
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
    EXPECT_E2E_METHOD_FF_VOIDINPUT_CALL           = 15,
    EXPECT_E2E_METHOD_VOID_RET_RESPONDE_OK        = 16,
    EXPECT_E2E_METHOD_RESET_SESSION_ID            = 17,
    // XXX_C needs a counter from the request side
    EXPECT_E2E_METHOD_RESPONDE_OK_C                 = 18,
    EXPECT_E2E_METHOD_CALL_RESPONDE_WRONG_COUNTER_C = 19,
    EXPECT_E2E_METHOD_CALL_RESPONDE_REPEATED_C      = 20,
    EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C         = 21,
    EXPECT_E2E_METHOD_VOID_RET_RESPONDE_OK_C        = 22,
    EXPECT_E2E_METHOD_VOID_RET_RESPONDE_ERROR_C     = 23,
    PERFORM_E2E_METHOD_MAX_DELTA_COUNTER            = 24
};

std::unique_ptr<sock_utils::ClientSock> controlSocket;
} // namespace

/// @brief Binary scapy tests for COM Methods
/// @page BT_Methods_Scapy
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_Methods_Scapy
///     :id: TS_BT_Methods_Scapy
///     :status: accepted
///     :tests: SWS_CM_EXT_10312_1, SWS_CM_EXT_90458_1, SWS_CM_EXT_90465_1, SWS_CM_EXT_90467_1, SWS_CM_EXT_90470_1,
///             SWS_CM_EXT_90477_1, SWS_CM_EXT_90477_4, SWS_CM_EXT_90482_1, SWS_CM_EXT_10303_1, SWS_CM_EXT_10371_1,
///             SWS_CM_EXT_10464_1, SWS_CM_EXT_10465_1, SWS_CM_EXT_10471_1, SWS_CM_EXT_10473_1, PRS_E2E_00668,
///             PRS_E2E_00742, PRS_E2E_00744, PRS_E2E_00745, PRS_E2E_00747, PRS_E2E_00750, PRS_E2E_00752, PRS_E2E_00753,
///             PRS_SOMEIP_00920, PRS_SOMEIP_00921__COM, PRS_SOMEIP_00923__COM, PRS_E2E_EXT_00320_00001,
///             PRS_E2E_UC_EXT_00606_00001, PRS_E2E_CONSTR_EXT_06300_00001, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR,
///             SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Scope**
///             Testing that the COM Methods APIs are working properly between different machines using scapy python
///             lib.
///
///         **Test Design**
///             Test methods using scapy. Test setup consists of starting two machines. One which will contain adaptive
///             applications, and one which will run python scripts which uses Scapy for SOMEIP message creation. Once
///             the adaptive test application is ready, it will use the controlSocket as a syncronization mechanism to
///             perform the test cases. This test will verify requirements, related to methods, that cannot be verified
///             using adaptive to adaptive tests, eg:
///             * correct message structure on the network
///             * correct message information on the network
///             * simulation of e2e errors
///
///             !Note: Skeleton tests should come first then the proxy ones, and the first proxy test should be
///             TestE2EProxy. This is because of how the session id is created and allocated. If the tests are mixed,
///             the tests will fail at the session id check in scapy.
///
///         .. doxygenpage:: BT_Methods_Scapy_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}
namespace fixture
{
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

    template<typename ProxyMethod>
    void callE2EMethodVoidRet(ProxyMethod& Method, bool hasValue, E2EErrc errc, SMState state)
    {
        noOfMethodCalls++;
        ara::core::Future<void> future = Method();
        ASSERT_EQ(future.wait_for(10s), ara::core::future_status::kReady) << "Method call timed out.";
        auto result = future.GetResult();
        ASSERT_EQ(result.HasValue(), hasValue);
        if (!hasValue)
        {
            ASSERT_EQ(result.Error(), errc);
        }
        EXPECT_EQ(Method.GetE2EStateMachineState(), state);
    }

    template<typename ProxyMethod>
    void changeStateNodataToInit(ProxyMethod& Method)
    {
        EXPECT_EQ(Method.GetE2EStateMachineState(), SMState::kNoData);
        controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_RESET_SESSION_ID});
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
        callE2EMethod(Method, true, E2EErrc::kOk, SMState::kInit);
    }

    template<typename ProxyMethod>
    void changeStateInitToValid(ProxyMethod& Method)
    {
        EXPECT_EQ(Method.GetE2EStateMachineState(), SMState::kInit);
        for (uint32_t i = 0; i < MinOkStateInit - 1; i++)
        {
            controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
            callE2EMethod(Method, true, E2EErrc::kOk, SMState::kInit);
        }
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
        callE2EMethod(Method, true, E2EErrc::kOk, SMState::kValid);
    }

    template<typename ProxyMethod>
    void changeStateInitToInvalid(ProxyMethod& Method)
    {
        EXPECT_EQ(Method.GetE2EStateMachineState(), SMState::kInit);
        for (uint32_t i = 0; i < MaxErrorStateInit; i++)
        {
            controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C));
            callE2EMethod(Method, false, E2EErrc::kError, SMState::kInit);
        }
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C));
        callE2EMethod(Method, false, E2EErrc::kError, SMState::kInvalid);
    }

    template<typename ProxyMethod>
    void changeStateNodataToInitNotClearStatus(ProxyMethod& Method)
    {
        EXPECT_EQ(Method.GetE2EStateMachineState(), SMState::kNoData);
        controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_RESET_SESSION_ID});
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_VOID_RET_RESPONDE_OK_C));
        callE2EMethodVoidRet(Method, true, E2EErrc::kOk, SMState::kInit);
    }

    template<typename ProxyMethod>
    void changeStateInitToInvalidNotClearStatus(ProxyMethod& Method)
    {
        EXPECT_EQ(Method.GetE2EStateMachineState(), SMState::kInit);
        for (uint32_t i = 0; i < MaxErrorStateInit; i++)
        {
            controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_VOID_RET_RESPONDE_ERROR_C));
            callE2EMethodVoidRet(Method, false, E2EErrc::kError, SMState::kInit);
        }
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_VOID_RET_RESPONDE_ERROR_C));
        callE2EMethodVoidRet(Method, false, E2EErrc::kError, SMState::kInvalid);
    }

    template<typename ProxyMethod>
    void changeStateInitToValidNotClearStatus(ProxyMethod& Method)
    {
        EXPECT_EQ(Method.GetE2EStateMachineState(), SMState::kInit);
        for (uint32_t i = 0; i < MinOkStateInit - 1; i++)
        {
            controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_VOID_RET_RESPONDE_OK_C));
            callE2EMethodVoidRet(Method, true, E2EErrc::kOk, SMState::kInit);
        }
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_VOID_RET_RESPONDE_OK_C));
        callE2EMethodVoidRet(Method, true, E2EErrc::kOk, SMState::kValid);
    }

    inline uint32_t createMsg(RequestType requestType)
    {
        return (static_cast<uint32_t>(requestType) | static_cast<uint32_t>(counter++) << 8);
    }
    uint32_t noOfMethodCalls{0};
    uint16_t counter{0};
};
} // namespace fixture

using fixture::BT_Methods_Scapy;

/// @page BT_Methods_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test E2E protected methods with kPoll Skeleton.**
///
/// **Test Steps**
///     1. Create skeleton with kPoll.
///     2. Call ProcessNextMethodCall while there are no requests.
///     3. Notify the scapy machine to perform the e2e method requests(normal and fire and forget).
///     4. Call ProcessNextMethodCall to process the requests.
///     5. Wait for the requests to be processed.
///     6. Verify that we got the correct number of errors with correct information.
///
/// **Expected Result:**
///     1. E2EErrorHandler is called with correct information.
///     2. List of kNoNewData contains one element(with correct information), if ProcessNextMethodCall is called while
///        there are no requests.
///     3. Error list contains four elements with correct information (errorCode, dataID, messageCounter).
///     4. Sample lists contains one element each.
///     5. Request and Response message format on scapy side is as expected.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90465_1, SWS_CM_EXT_90467_1, SWS_CM_EXT_90470_1, SWS_CM_EXT_10303_1, SWS_CM_EXT_10465_1,
/// SWS_CM_EXT_10471_1, PRS_E2E_00742, PRS_E2E_00744, PRS_E2E_00745, PRS_E2E_00750, PRS_E2E_00752,
/// PRS_E2E_00753, PRS_E2E_UC_EXT_00606_00001]}
/// @}
namespace Skeleton
{
TEST_F(BT_Methods_Scapy, TestE2ESkeletonInPollMode)
{
    INFO_PRINTF("Create Skeleton with the processing mode kPoll");
    MethodSkeleton methodPublisher(ara::com::InstanceIdentifier("SOMEIP:1111"),
                                   ara::com::MethodCallProcessingMode::kPoll);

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

    // void future return methods
    ASSERT_EQ(methodPublisher.listOfE2EError[2125].size(), 0);

    ASSERT_EQ(methodPublisher.listOfMethodData.size(), 1);
    EXPECT_EQ(methodPublisher.listOfMethodData[0], "A");

    ASSERT_EQ(methodPublisher.listOfMethodFFData.size(), 1);
    EXPECT_EQ(methodPublisher.listOfMethodFFData[0], "A");

    ASSERT_EQ(methodPublisher.MethodFFE2EVoidInputCalls, 1);

    controlSocket->send_message(RequestType{WAIT_FOR_STOP_OFFER});
}

/// @page BT_Methods_Scapy_Test_Cases
/// @{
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
/// @endverbatim
/// @ID{[SWS_CM_EXT_10371_1, SWS_CM_EXT_10465_1, SWS_CM_EXT_10471_1, SWS_CM_EXT_90465_1, SWS_CM_EXT_90467_1,
/// SWS_CM_EXT_90470_1, PRS_E2E_00742, PRS_E2E_00744, PRS_E2E_00745, PRS_E2E_00750, PRS_E2E_00752,
/// PRS_E2E_00753, PRS_E2E_UC_EXT_00606_00001]}
/// @}
TEST_F(BT_Methods_Scapy, TestE2ESkeletonInSingleThread)
{
    INFO_PRINTF("Create Skeleton with the processing mode kEventSingleThread");
    MethodSkeleton methodPublisher(ara::com::InstanceIdentifier("SOMEIP:1111"),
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

    // void future return methods
    ASSERT_EQ(methodPublisher.listOfE2EError[2125].size(), 0);

    ASSERT_EQ(methodPublisher.listOfMethodData.size(), 1);
    EXPECT_EQ(methodPublisher.listOfMethodData[0], "A");

    ASSERT_EQ(methodPublisher.listOfMethodFFData.size(), 1);
    EXPECT_EQ(methodPublisher.listOfMethodFFData[0], "A");

    ASSERT_EQ(methodPublisher.MethodFFE2EVoidInputCalls, 1);

    controlSocket->send_message(RequestType{WAIT_FOR_STOP_OFFER});
}

/// @page BT_Methods_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test WrongSequence and Repeat error does not occur on server side.**
///
/// **Test Steps**
///     1. Create skeleton with kEventSingleThread.
///     2. Notify the scapy machine to perform the e2e method requests.
///     3. Wait for the requests to be processed.
///
/// **Expected Result:**
///     1. E2EErrorHandler is not called.
///     2. Sample lists contains one element each.
///     3. Request and Response message format on scapy side is as expected.
///
/// @endverbatim
/// @ID{[PRS_E2E_CONSTR_EXT_06300_00001]}
/// @}
TEST_F(BT_Methods_Scapy, TestE2ESkeletonWrongSequenceAndRepeatNotOccur)
{
    INFO_PRINTF("Create Skeleton with the processing mode kEventSingleThread");
    MethodSkeleton methodPublisher(ara::com::InstanceIdentifier("SOMEIP:1111"),
                                   ara::com::MethodCallProcessingMode::kEventSingleThread);

    controlSocket->send_message(RequestType{WAIT_FOR_OFFER_SERVICE});
    methodPublisher.OfferService();

    controlSocket->send_message(RequestType{PERFORM_E2E_METHOD_MAX_DELTA_COUNTER});

    // Wait for method calls
    for (uint8_t i = 0; i < 5; i++)
    {
        ASSERT_TRUE(methodPublisher.sem.waitFor(1s));
    }

    ASSERT_FALSE(methodPublisher.e2eNoNewDataCalled);
    ASSERT_EQ(methodPublisher.listOfE2EError.size(), 0);

    ASSERT_EQ(methodPublisher.listOfMethodData.size(), 5);
    for (uint8_t i = 0; i < 5; i++)
    {
        EXPECT_EQ(methodPublisher.listOfMethodData[i], "A");
    }

    controlSocket->send_message(RequestType{WAIT_FOR_STOP_OFFER});
}

/// @page BT_Methods_Scapy_Test_Cases
/// @{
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
///     2. Sample lists contain correct information.
///     3. Request and Response message format on scapy side is as expected.
///
/// **Tests requirements:**
///     PRS_SOMEIP_00923__COM, SWS_CM_EXT_10312_1
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10312_1, PRS_SOMEIP_00923__COM]}
/// @}
TEST_F(BT_Methods_Scapy, TestSkeletonMultiArgs)
{
    INFO_PRINTF("Create Skeleton with the processing mode kEventSingleThread");
    MethodSkeleton methodPublisher(ara::com::InstanceIdentifier("SOMEIP:1111"),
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
} // namespace Skeleton

/// @page BT_Methods_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test E2E methods on proxy side.**
///
/// **Test Steps**
///     1. Find service provided by scapy.
///     2. Call e2e method and notify scapy to send correct response.
///     3. Call e2e method and notify scapy to send response with kWrongSequence.
///     4. Call e2e method and notify scapy to send response with kkError.
///     5. Call e2e method fire and forget and verify payload on scapy side.
///     6. Call e2e method with void return and notify scapy to send correct response.
///
/// **Expected Result:**
///     1. Verify that GetE2EStateMachineState() returns the correct state.
///     2. Verify that the e2e result of the response is the expected one.
///     3. Verify on the scapy machine that the request message has the correct format.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10371_1, SWS_CM_EXT_10464_1, SWS_CM_EXT_10465_1, SWS_CM_EXT_90458_1, SWS_CM_EXT_90477_1,
///      SWS_CM_EXT_90477_4, SWS_CM_EXT_90482_1, SWS_CM_EXT_10473_1, PRS_E2E_00742, PRS_E2E_00744, PRS_E2E_00745,
///      PRS_E2E_00747, PRS_E2E_00753, PRS_E2E_EXT_00320_00001]}
/// @}
namespace Proxy
{
TEST_F(BT_Methods_Scapy, TestE2EProxy)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});

    INFO_PRINTF("IMethodsProxy - GetProxy");
    auto proxy = GetProxy<IMethodsProxy>(ara::com::InstanceIdentifier("SOMEIP:1112"));
    ASSERT_TRUE(proxy);

    EXPECT_EQ(proxy->MethodE2E.GetE2EStateMachineState(), SMState::kNoData);
    EXPECT_EQ(proxy->MethodE2EVoidRet.GetE2EStateMachineState(), SMState::kNoData);

    // Successful E2E check
    controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_RESET_SESSION_ID});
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

    // Successful E2E check, Void return
    controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_VOID_RET_RESPONDE_OK});
    callE2EMethodVoidRet(proxy->MethodE2EVoidRet, true, E2EErrc::kOk, SMState::kInit);
}

/// @page BT_Methods_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test WrongSequence and Repeated that does not affect the state machines on kInit state.**
///
/// **Test Steps**
///     1. Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
///     2. Receive the kOk response once.
///     3. Receive the kWrongSequence response (WindowSizeInit - MinOkStateInit + 1) times
///        (In the current implementation, kWrongSequence is not monitored by WindowSize).
///     4. Receive the kOk response (MinOkStateInit - 2) times.
///     5. Receive the kOk response twice.
///     6. Receive the kRepeated response (WindowSizeValid - MinOkStateValid) times.
///
/// **Expected Result:**
///     1. In step 5, if we were based on PRS_E2E_00466, it would be kInit on the first kOk and kValid on the second
///        kOk, but since we are implementing it based on SWS_CM_10465, it will be kValid on the first kOk.
///     2. The SMState is expected to remain kValid based on SWS_CM_10465 instead of changing to
///        kInvalid based on PRS_E2E_00466 in step 6.
///
/// **Tests requirements:**
///     PRS_E2E_00668
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Methods_Scapy, WrongSequenceAndRepeatedNotAffectState)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});
    INFO_PRINTF("IMethodsProxy - GetProxy");

    auto proxy = GetProxy<IMethodsProxy>(ara::com::InstanceIdentifier("SOMEIP:1112"));
    ASSERT_TRUE(proxy);

    // Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
    changeStateNodataToInit(proxy->MethodE2E);

    // Receive the kOk response once.
    controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
    callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kInit);

    // To make WindowSizeInit = kOk(1) + kWrongSequence(x) + kOk(MinOkStateInit - 2)
    // Receive the kWrongSequence response (WindowSizeInit - MinOkStateInit + 1) times
    // (In the current implementation, kWrongSequence is not monitored by WindowSize).
    // x = WindowSizeInit - 1 - (MinOkStateInit - 2) = WindowSizeInit - MinOkStateInit + 1
    for (uint32_t i = 0; i < WindowSizeInit - MinOkStateInit + 1; i++)
    {
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_WRONG_COUNTER_C));
        callE2EMethod(proxy->MethodE2E, false, E2EErrc::kWrongSequence, SMState::kInit);
    }

    // Receive the kOk response (MinOkStateInit - 2) times.
    for (uint32_t i = 0; i < MinOkStateInit - 2; i++)
    {
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
        callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kInit);
    }

    // Receive the kOk response twice.
    // If it were based on PRS_E2E_00466, it would be kInit on the first kOk and kValid on the second kOk,
    // but since it's implemented based on SWS_CM_10465, it will be kValid on the first kOk.
    controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
    callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kValid);
    controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
    callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kValid);

    // Receive the kRepeated response (WindowSizeValid - MinOkStateValid)) times
    // (In the current implementation, kRepeated is not monitored by WindowSize).
    // The SMState remains kValid based on SWS_CM_10465 instead of changing to
    // kInvalid based on PRS_E2E_00466.
    for (uint32_t i = 0; i < (WindowSizeValid - MinOkStateValid - 1); i++)
    {
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_REPEATED_C));
        callE2EMethod(proxy->MethodE2E, false, E2EErrc::kRepeated, SMState::kValid);
    }
    controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_REPEATED_C));
    callE2EMethod(proxy->MethodE2E, false, E2EErrc::kRepeated, SMState::kValid);
}

/// @page BT_Methods_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test MinOkStateInit by checking the state after receiving as many kOk response as MinOkStateInit on
/// kInit state.**
///
/// **Test Steps**
///     1. Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
///     2. Receive the kOk response MinOkStateInit times.
///
/// **Expected Result:**
///     1. The SMState is expected to change to kValid.
///
/// **Tests requirements:**
///     PRS_E2E_00668
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Methods_Scapy, ConfigMinOkStateInit)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});
    INFO_PRINTF("IMethodsProxy - GetProxy");

    auto proxy = GetProxy<IMethodsProxy>(ara::com::InstanceIdentifier("SOMEIP:1112"));
    ASSERT_TRUE(proxy);

    // Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
    changeStateNodataToInit(proxy->MethodE2E);

    // Receive the kOk response MinOkStateInit times, the SMState is expected to change to kValid.
    for (uint32_t i = 0; i < MinOkStateInit - 1; i++)
    {
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
        callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kInit);
    }
    controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
    callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kValid);
}

/// @page BT_Methods_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test MaxErrorStateInit by checking the state after receiving as many kError response as
/// MaxErrorStateInit on kInit state.**
///
/// **Test Steps**
///     1. Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
///     2. Receive the kError response (MaxErrorStateInit + 1) times.
///
/// **Expected Result:**
///     1. The SMState is expected to change to kInvalid.
///
/// **Tests requirements:**
///     PRS_E2E_00668
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Methods_Scapy, ConfigMaxErrorStateInit)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});
    INFO_PRINTF("IMethodsProxy - GetProxy");

    auto proxy = GetProxy<IMethodsProxy>(ara::com::InstanceIdentifier("SOMEIP:1112"));
    ASSERT_TRUE(proxy);

    // Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
    changeStateNodataToInit(proxy->MethodE2E);

    // Receive the kError response (MaxErrorStateInit + 1) times, the SMState is expected to change to kInvalid.
    for (uint32_t i = 0; i < MaxErrorStateInit; i++)
    {
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C));
        callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kInit);
    }
    controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C));
    callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kInvalid);
}

/// @page BT_Methods_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test WindowSizeValid by checking the state by checking that OkCount and ErrorCount are derived from as
/// many responses as WindowSizeValid.**
///
/// **Test Steps**
///     1. Change the SMState to kInit.
///     2. Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
///     3. Receive the kError response once(the first kError).
///     4. Receive the kOk response (WindowSizeValid - MaxErrorStateValid) times.
///     5. Receive the kError response MaxErrorStateValid times.
///     6. Receive the kError response once SMState change to kInvalid.
///
/// **Expected Result:**
///     1. The first kError is outside the WindowSizeValid range, so SMState remains kValid in step 5.
///     2. The SMState change to kInvalid in step 6.
///
/// **Tests requirements:**
///     PRS_E2E_00668
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Methods_Scapy, ConfigWindowSizeValid)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});
    INFO_PRINTF("IMethodsProxy - GetProxy");

    auto proxy = GetProxy<IMethodsProxy>(ara::com::InstanceIdentifier("SOMEIP:1112"));
    ASSERT_TRUE(proxy);

    // Change the SMState to kInit.
    changeStateNodataToInit(proxy->MethodE2E);

    // Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
    changeStateInitToValid(proxy->MethodE2E);

    // Receive the kError response once(the first kError).
    controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C));
    callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kValid);

    // To make WindowSizeValid = kError(1) + kOk(x) + kError(MaxErrorStateValid - 1)
    // x = WindowSizeValid - 1 - (MaxErrorStateValid - 1) =  WindowSizeValid - MaxErrorStateValid
    // Receive the kOk response (WindowSizeValid - MaxErrorStateValid) times.
    for (uint32_t i = 0; i < WindowSizeValid - MaxErrorStateValid; i++)
    {
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
        callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kValid);
    }

    // Receive the kError response MaxErrorStateValid times.
    // The first kError is outside the WindowSizeValid range, so SMState remains kValid.
    for (uint32_t i = 0; i < MaxErrorStateValid; i++)
    {
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C));
        callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kValid);
    }

    // Receive the kError response once SMState change to kInvalid.
    controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C));
    callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kInvalid);
}

/// @page BT_Methods_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test MaxErrorStateValid by checking the state after receiving as many kError response as
/// MaxErrorStateValid+1 on kValid state.**
///
/// **Test Steps**
///     1. Change the SMState to kInit.
///     2. Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
///     3. Receive the kError response until ErrorCount > MaxErrorStateValid.
///
/// **Expected Result:**
///     1. The SMState is expected to change to kInvalid.
///
/// **Tests requirements:**
///     PRS_E2E_00668
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Methods_Scapy, ConfigMaxErrorStateValid)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});
    INFO_PRINTF("IMethodsProxy - GetProxy");

    auto proxy = GetProxy<IMethodsProxy>(ara::com::InstanceIdentifier("SOMEIP:1112"));
    ASSERT_TRUE(proxy);

    // Change the SMState to kInit.
    changeStateNodataToInit(proxy->MethodE2E);

    // Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
    changeStateInitToValid(proxy->MethodE2E);

    // Receive the kError response until ErrorCount > MaxErrorStateValid.
    // The SMState is expected to change to kInvalid.
    for (uint32_t i = 0; i < MaxErrorStateValid; i++)
    {
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C));
        callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kValid);
    }
    controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C));
    callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kInvalid);
}

/// @page BT_Methods_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test WindowSizeInvalid by checking the state by checking that OkCount and ErrorCount are derived from
/// as many responses as WindowSizeInvalid.**
///
/// **Test Steps**
///     1. Change the SMState to kInit.
///     2. Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
///     3. Receive the kError response (MaxErrorStateInvalid + 1) times.
///     4. Receive the kOk response (WindowSizeInvalid - MaxErrorStateInvalid - 1) times.
///     5. Receive the kOk response once.
///     6. Receive the kError response once.
///
/// **Expected Result:**
///     1. The SMState remains kInvalid step 4
///     2. Because the first kError is out of WindowSizeInvalid, the SMState change to Valid in step 5.
///     3. Because the first kError is out of WindowSizeInvalid, the SMState remains to Valid in step 6.
///
/// **Tests requirements:**
///     PRS_E2E_00668
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Methods_Scapy, ConfigWindowSizeInvalid)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});
    INFO_PRINTF("IMethodsProxy - GetProxy");

    auto proxy = GetProxy<IMethodsProxy>(ara::com::InstanceIdentifier("SOMEIP:1112"));
    ASSERT_TRUE(proxy);

    // Change the SMState to kInit.
    changeStateNodataToInit(proxy->MethodE2E);

    // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
    changeStateInitToInvalid(proxy->MethodE2E);

    // To make WindowSizeInvalid = kError(MaxErrorStateInvalid + 1) + kOk(WindowSizeInvalid - MaxErrorStateInvalid - 1)
    // Receive the kError response (MaxErrorStateInvalid + 1) times.
    for (uint32_t i = 0; i < MaxErrorStateInvalid + 1; i++)
    {
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C));
        callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kInvalid);
    }

    // Receive the kOk response (WindowSizeInvalid - MaxErrorStateInvalid - 1) times.
    // The SMState remains kInvalid.
    for (uint32_t i = 0; i < WindowSizeInvalid - MaxErrorStateInvalid - 1; i++)
    {
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
        callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kInvalid);
    }

    // Receive the kOk response once.
    // Because the first kError is out of WindowSizeInvalid, the SMState change to Valid.
    controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
    callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kValid);

    // Receive the kError response once.
    // Because the first kError is out of WindowSizeInvalid, the SMState remains Valid.
    controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C));
    callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kValid);
}

/// @page BT_Methods_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test MinOkStateInvalid by checking the state after receiving as many kOk response as MinOkStateInvalid
/// on kInvalid state.**
///
/// **Test Steps**
///     1. Change the SMState to kInit.
///     2. Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
///     3. Receive the kOk response MinOkStateInvalid times.
///
/// **Expected Result:**
///     1. The SMState is expected change to kValid.
///
/// **Tests requirements:**
///     PRS_E2E_00668
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Methods_Scapy, ConfigMinOkStateInvalid)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});
    INFO_PRINTF("IMethodsProxy - GetProxy");

    auto proxy = GetProxy<IMethodsProxy>(ara::com::InstanceIdentifier("SOMEIP:1112"));
    ASSERT_TRUE(proxy);

    // Change the SMState to kInit.
    changeStateNodataToInit(proxy->MethodE2E);

    // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
    changeStateInitToInvalid(proxy->MethodE2E);

    // Receive the kOk response MinOkStateInvalid times.
    // The SMState is expected change to kValid.
    for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
    {
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
        callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kInvalid);
    }
    controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
    callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kValid);
}

/// @page BT_Methods_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test MaxErrorStateInvalid by checking the state after ErrorCount decreases to the number of
/// MaxErrorStateInvalid.**
///
/// **Test Steps**
///     1. Change the SMState to kInit.
///     2. Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
///     3. Receive the kError response WindowSizeInvalid times.
///     4. Receive the kOk response until ErrorCount <= MaxErrorStateInvalid.
///
/// **Expected Result:**
///     1. The SMState is expected change to kValid.
///
/// **Tests requirements:**
///     PRS_E2E_00668
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Methods_Scapy, ConfigMaxErrorStateInvalid)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});
    INFO_PRINTF("IMethodsProxy - GetProxy");

    auto proxy = GetProxy<IMethodsProxy>(ara::com::InstanceIdentifier("SOMEIP:1112"));
    ASSERT_TRUE(proxy);

    // Change the SMState to kInit.
    changeStateNodataToInit(proxy->MethodE2E);

    // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
    changeStateInitToInvalid(proxy->MethodE2E);

    // Receive the kError response WindowSizeInvalid times.
    for (uint32_t i = 0; i < WindowSizeInvalid; i++)
    {
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C));
        callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kInvalid);
    }

    // Receive the kOk response until ErrorCount <= MaxErrorStateInvalid.
    for (uint32_t i = 0; i < WindowSizeInvalid - MaxErrorStateInvalid - 1; i++)
    {
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
        callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kInvalid);
    }
    controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
    callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kValid);
}

/// @page BT_Methods_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:Test ClearToInvalid by checking whether count is cleared when the state is
/// changed from kInit to kInvalid.**
///
/// **Test Steps**
///     1. Change the SMState of MethodE2EVoidRet to kInit.
///     2. Change the SMState of MethodE2EVoidRet to kInvalid(OkCount = 0, ErrorCount = MaxErrorStateInit + 1).
///     3. Receive the kOk response until OkCount of MethodE2EVoidRet is equal to MinOkStateInvalid.
///     4. Check the SMState of MethodE2EVoidRet.
///     5. Change the SMState of MethodE2E to kInit.
///     6. Change the SMState of MethodE2E to kInvalid(OkCount = 0, ErrorCount = 0).
///     7. Receive the kOk response until OkCount of MethodE2E is equal to MinOkStateInvalid.
///     8. Check the SMState of MethodE2E.
///
/// **Expected Result:**
///     1. The SMState of MethodE2EVoidRet remains kInvalid in step 4.
///     2. The SMState of MethodE2E is expected change to kValid in step 8.
///
/// **Tests requirements:**
///     PRS_E2E_00668
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Methods_Scapy, ConfigClearInitToInvalid)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});
    INFO_PRINTF("IMethodsProxy - GetProxy");

    auto proxy = GetProxy<IMethodsProxy>(ara::com::InstanceIdentifier("SOMEIP:1112"));
    ASSERT_TRUE(proxy);

    // Test not clear.
    {
        // Change the SMState to kInit.
        changeStateNodataToInitNotClearStatus(proxy->MethodE2EVoidRet);

        // Change the SMState to kInvalid(OkCount = 0, ErrorCount = MaxErrorStateInit + 1).
        changeStateInitToInvalidNotClearStatus(proxy->MethodE2EVoidRet);
        ASSERT_EQ(counter, 1 + MaxErrorStateInit + 1);

        // note: MaxErrorStateInit >= MaxErrorStateInvalid
        // Receive the kOk response until OkCount is equal to MinOkStateInvalid.
        // Because kErrors are not cleared in state kInvalid and ErrorCount should
        // be greater than MaxErrorStateInvalid + 1, the SMState remains kInvalid.
        for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
        {
            controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_VOID_RET_RESPONDE_OK_C));
            callE2EMethodVoidRet(proxy->MethodE2EVoidRet, true, E2EErrc::kOk, SMState::kInvalid);
        }
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_VOID_RET_RESPONDE_OK_C));
        callE2EMethodVoidRet(proxy->MethodE2EVoidRet, true, E2EErrc::kOk, SMState::kInvalid);
    }

    // Test clear.
    {
        counter         = 0;
        noOfMethodCalls = 0;
        // Change the SMState to kInit.
        changeStateNodataToInit(proxy->MethodE2E);

        // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
        changeStateInitToInvalid(proxy->MethodE2E);
        ASSERT_EQ(counter, 1 + MaxErrorStateInit + 1);

        // note: MaxErrorStateInit >= MaxErrorStateInvalid
        // Receive the kOk response until OkCount is equal to MinOkStateInvalid.
        // The SMState is expect to change to kValid.
        for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
        {
            controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
            callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kInvalid);
        }
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
        callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kValid);
    }
}

/// @page BT_Methods_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test ClearToInvalid by checking whether count is cleared when the state is changed from kValid to
/// kInvalid.**
///
/// **Test Steps**
///     1. Change the SMState of MethodE2EVoidRet to kInit.
///     2. Change the SMState of MethodE2EVoidRet to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
///     3. Change the SMState of MethodE2EVoidRet to kInvalid
///        (OkCount = MinOkStateInit, ErrorCount = MaxErrorStateValid + 1).
///     4. Receive the kOk response until OkCount of MethodE2EVoidRet is equal to MinOkStateInvalid.
///     5. Check the SMState of MethodE2EVoidRet.
///     6. Change the SMState of MethodE2E to kInit.
///     7. Change the SMState of MethodE2E to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
///     8. Change the SMState of MethodE2E to kInvalid(OkCount = 0, ErrorCount = 0).
///     9. Receive the kOk response until OkCount of MethodE2E is equal to MinOkStateInvalid.
///     10. Check the SMState of MethodE2E.
///
/// **Expected Result:**
///     1. The SMState of MethodE2EVoidRet remains kInvalid in step 5.
///     2. The SMState of MethodE2E is expected change to kValid in step 10.
///
/// **Tests requirements:**
///     PRS_E2E_00668
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Methods_Scapy, ConfigClearValidToInvalid)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});
    INFO_PRINTF("IMethodsProxy - GetProxy");

    auto proxy = GetProxy<IMethodsProxy>(ara::com::InstanceIdentifier("SOMEIP:1112"));
    ASSERT_TRUE(proxy);

    // Test not clear.
    {
        // Change the SMState to kInit.
        changeStateNodataToInitNotClearStatus(proxy->MethodE2EVoidRet);

        // Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
        changeStateInitToValidNotClearStatus(proxy->MethodE2EVoidRet);
        ASSERT_EQ(counter, 1 + MinOkStateInit);

        // Change the SMState to kInvalid(OkCount = MinOkStateInit, ErrorCount = MaxErrorStateValid + 1).
        // note: MinOkStateInit > MinOkStateValid
        for (uint32_t i = 0; i < MaxErrorStateValid; i++)
        {
            controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_VOID_RET_RESPONDE_ERROR_C));
            callE2EMethodVoidRet(proxy->MethodE2EVoidRet, false, E2EErrc::kError, SMState::kValid);
        }
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_VOID_RET_RESPONDE_ERROR_C));
        callE2EMethodVoidRet(proxy->MethodE2EVoidRet, false, E2EErrc::kError, SMState::kInvalid);

        // Receive the kOk response until OkCount is equal to MinOkStateInvalid.
        // Because kErrors are not cleared in state kInvalid and ErrorCount should
        // be greater than MaxErrorStateInvalid + 1, the SMState remains kInvalid.
        for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
        {
            controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_VOID_RET_RESPONDE_OK_C));
            callE2EMethodVoidRet(proxy->MethodE2EVoidRet, true, E2EErrc::kOk, SMState::kInvalid);
        }
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_VOID_RET_RESPONDE_OK_C));
        callE2EMethodVoidRet(proxy->MethodE2EVoidRet, true, E2EErrc::kOk, SMState::kInvalid);
    }

    // Test clear.
    {
        counter         = 0;
        noOfMethodCalls = 0;
        // Change the SMState to kInit.
        changeStateNodataToInit(proxy->MethodE2E);

        // Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
        changeStateInitToValid(proxy->MethodE2E);
        ASSERT_EQ(counter, 1 + MinOkStateInit);

        // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
        // note: MinOkStateInit > MinOkStateValid
        for (uint32_t i = 0; i < MaxErrorStateValid; i++)
        {
            controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C));
            callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kValid);
        }
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C));
        callE2EMethod(proxy->MethodE2E, false, E2EErrc::kError, SMState::kInvalid);

        // Receive the kOk response until OkCount is equal to MinOkStateInvalid.
        // The SMState is expect to change to kValid.
        for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
        {
            controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
            callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kInvalid);
        }
        controlSocket->send_message(createMsg(EXPECT_E2E_METHOD_RESPONDE_OK_C));
        callE2EMethod(proxy->MethodE2E, true, E2EErrc::kOk, SMState::kValid);
    }
}

/// @page BT_Methods_Scapy_Test_Cases
/// @{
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
/// **Tests requirements:**
///     PRS_SOMEIP_00920, PRS_SOMEIP_00921__COM, SWS_CM_EXT_10312_1
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10312_1, PRS_SOMEIP_00920, PRS_SOMEIP_00921__COM]}
/// @}
TEST_F(BT_Methods_Scapy, TestProxyMultiArgs)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});
    INFO_PRINTF("IMethodsProxy - GetProxy");
    auto proxy = GetProxy<IMethodsProxy>(ara::com::InstanceIdentifier("SOMEIP:1112"));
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
} // namespace Proxy

} // namespace bt_methods_scapy
} // namespace binarytests
} // namespace tests
