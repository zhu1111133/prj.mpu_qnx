//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "SkeletonImpls.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/runtime.h"
#include "client_sock_utils.h"
#include "com/testing/bt/app_error/testmethodssomeip_proxy.h"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <memory>

#define APP_NAME "/app1" /* unique identifier */

using namespace std::chrono_literals;
using namespace com::testing::bt::app_error;
using namespace com::testing::bt::app_error2;
using namespace com::testing::bt::app_error::proxy;

std::unique_ptr<sock_utils::ClientSock> controlSocket;
std::unique_ptr<TestMethodsSomeipSkeletonImpl> methodSkeleton;
std::unique_ptr<TestMethodsSomeipProxy> methodProxy;

/// @brief Binary tests for  Application error
///
/// @page BT_App_error_Scapy
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_App_error_scapy
///     :id: TS_BT_App_error_scapy
///     :status: accepted
///     :tests: SWS_CM_EXT_90467_1, SWS_CM_EXT_90476_1, SWS_CM_EXT_90477_2, SWS_CM_EXT_10308_2, SWS_CM_EXT_10312_1,
///             SWS_CM_EXT_10316_1, SWS_CM_EXT_10317_1, SWS_CM_EXT_10357_1, SWS_CM_EXT_10358, SWS_CM_EXT_10362_1,
///             SWS_CM_EXT_10428_1, SWS_CM_EXT_10429_1, SWS_CM_EXT_10430_2, SWS_CM_EXT_10473_2, PRS_E2E_EXT_00318_00001,
///             PRS_E2E_EXT_00746_00001, PRS_E2E_EXT_00748_00001, PRS_E2E_EXT_00749_00001, PRS_E2E_EXT_00751_00001,
///             PRS_SOMEIP_00901__COM, PRS_SOMEIP_00904__COM, PRS_SOMEIP_00905__COM, PRS_SOMEIP_00190__COM,
///             PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that Method communication with user defined application errors over SOMEIP is working
///             correctly.
///
///             Test consists os starting two machines. On the first machine the COM binaries and test application
///             are installed. On the second machine the scapy python files are installed, which will simulate a
///             skeleton and a proxy, and will check the network packets. The test application contains a skeleton and a
///             proxy, so that requests and returns can be verified.
///
///             FMEA_REF: 5_Failures_Mitigation
///                   Function 12: Call, invoke and execute a method.
///                   Failure: User Error
///                   Description: Service interface mismatch between caller and provider.
///
///         .. doxygenpage:: BT_App_errors_Scapy_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}
class BT_App_error_scapy : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(APP_NAME);

        controlSocket.reset(new sock_utils::ClientSock("192.168.111.11", 5200));
        controlSocket->send_message(RequestType{WAIT_FOR_OFFER_SERVICE});
        methodSkeleton.reset(new TestMethodsSomeipSkeletonImpl(ara::com::InstanceIdentifier("SOMEIP:19")));
        methodSkeleton->OfferService();
        controlSocket->send_message(RequestType{OFFER_SERVICE});
        methodProxy = GetProxy<TestMethodsSomeipProxy>(ara::com::InstanceIdentifier("SOMEIP:20"));
    }

    static void TearDownTestSuite()
    {
        methodSkeleton.reset();
        methodProxy.reset();
        controlSocket.reset();
    }
};

/// @page BT_App_errors_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Proxy single domain**
///
/// **Test Steps**
///     #. Signal scapy to expect a method call and to return value.
///     #. Signal scapy to expect a method call and to return AppErrc::kErrorBad.
///     #. Signal scapy to expect a method call and to return AppErrc::kErrorWorse.
///     #. Signal scapy to expect a method call and to return an Unmodelled error.
///     #. Signal scapy to expect a method call and to return an invalid application error format.
///
/// **Expected Result:**
///     #. Future contains value.
///     #. Future contains AppErrc::kErrorBad.
///     #. Future contains AppErrc::kErrorWorse.
///     #. Future contains ComErrc::kCommunicationStackError due to Unmodelled error.
///     #. Future contains ComErrc::kCommunicationStackError due to invalid application error format.
/// @endverbatim
/// tests: SWS_CM_EXT_10316_1, SWS_CM_EXT_10317_1, SWS_CM_EXT_10357_1, SWS_CM_EXT_10428_1, SWS_CM_EXT_10429_1,
/// SWS_CM_EXT_10430_2, PRS_SOMEIP_00901__COM, PRS_SOMEIP_00904__COM, PRS_SOMEIP_00905__COM
/// @}
TEST_F(BT_App_error_scapy, ProxySingleDomain)
{
    // Shall not create an error
    {
        controlSocket->send_message(RequestType{EXPECT_SINGLE_DOMAIN_METHOD_REPLY_VALUE});
        auto future = methodProxy->SingleErrorDomainSomeip(0xAB);
        ASSERT_EQ(future.get().output, 0xCD);
    }

    // Method call returns an application error.
    {
        controlSocket->send_message(RequestType{EXPECT_SINGLE_DOMAIN_METHOD_REPLY_BAD});
        auto future = methodProxy->SingleErrorDomainSomeip(0xAB);
        ASSERT_TRUE(future.GetResult().CheckError(AppErrc::kErrorBad));
    }

    // Method call returns another application error from the same error domain.
    {
        controlSocket->send_message(RequestType{EXPECT_SINGLE_DOMAIN_METHOD_REPLY_WORSE});
        auto future = methodProxy->SingleErrorDomainSomeip(0xAB);
        ASSERT_TRUE(future.GetResult().CheckError(AppErrc::kErrorWorse));
    }

    // Unmodelled error
    {
        controlSocket->send_message(RequestType{EXPECT_SINGLE_DOMAIN_METHOD_REPLY_UNMODELLED});
        auto future = methodProxy->SingleErrorDomainSomeip(0xAB);
        ASSERT_TRUE(future.GetResult().CheckError(com::ComErrc::kCommunicationStackError));
    }

    // Invalid app error format
    {
        controlSocket->send_message(RequestType{EXPECT_SINGLE_DOMAIN_METHOD_REPLY_INVALID});
        auto future = methodProxy->SingleErrorDomainSomeip(0xAB);
        ASSERT_TRUE(future.GetResult().CheckError(com::ComErrc::kCommunicationStackError));
    }
}

/// @page BT_App_errors_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Proxy multi domain**
///
/// **Test Steps**
///     #. Signal scapy to expect a method call and to return value.
///     #. Signal scapy to expect a method call and to return AppErrc::kErrorBad.
///     #. Signal scapy to expect a method call and to return AppErrc::kErrorExtWorse.
///     #. Signal scapy to expect a method call and to return an Unmodelled error.
///
///     Note: It relates to the FMEA function 12: Call, invoke and execute a method.
///
/// **Expected Result:**
///     #. Future contains value.
///     #. Future contains AppErrc::kErrorBad.
///     #. Future contains AppErrc::kErrorExtWorse.
///     #. Future contains ComErrc::kCommunicationStackError due to Unmodelled error.
/// @endverbatim
/// tests: SWS_CM_EXT_10316_1, SWS_CM_EXT_10317_1, SWS_CM_EXT_10357_1, SWS_CM_EXT_10428_1, SWS_CM_EXT_10429_1,
/// SWS_CM_EXT_10430_2, PRS_SOMEIP_00901__COM, PRS_SOMEIP_00904__COM, PRS_SOMEIP_00905__COM
/// @}
TEST_F(BT_App_error_scapy, ProxyMultiDomain)
{
    // Shall not create an error
    {
        controlSocket->send_message(RequestType{EXPECT_MULTI_DOMAIN_METHOD_REPLY_VALUE});
        auto future = methodProxy->MultiErrorDomainSomeip(0xAB);
        ASSERT_EQ(future.get().output, 0xCD);
    }

    // Method call returns an application error.
    {
        controlSocket->send_message(RequestType{EXPECT_MULTI_DOMAIN_METHOD_REPLY_BAD});
        auto future = methodProxy->MultiErrorDomainSomeip(0xAB);
        ASSERT_TRUE(future.GetResult().CheckError(AppErrc::kErrorBad));
    }

    // Method call returns another application error from the other error domain.
    {
        controlSocket->send_message(RequestType{EXPECT_MULTI_DOMAIN_METHOD_REPLY_WORSE});
        auto future = methodProxy->MultiErrorDomainSomeip(0xAB);
        ASSERT_TRUE(future.GetResult().CheckError(AppExtErrc::kErrorExtWorse));
    }

    // Unmodelled error
    {
        controlSocket->send_message(RequestType{EXPECT_MULTI_DOMAIN_METHOD_REPLY_UNMODELLED});
        auto future = methodProxy->MultiErrorDomainSomeip(0xAB);
        ASSERT_TRUE(future.GetResult().CheckError(com::ComErrc::kCommunicationStackError));
    }
}

/// @page BT_App_errors_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Proxy Old style app error**
///
/// **Test Steps**
///     #. Signal scapy to expect a method call and to return app error with old style SOME/IP header.
///
/// **Expected Result:**
///     #. Future contains AppErrc::kErrorBad.
/// @endverbatim
/// tests: SWS_CM_EXT_10358, SWS_CM_EXT_10428_1, PRS_SOMEIP_00901__COM, PRS_SOMEIP_00904__COM, PRS_SOMEIP_00905__COM
/// @}
TEST_F(BT_App_error_scapy, ProxyOldStyleAppError)
{
    // Method call returns an application error.
    {
        controlSocket->send_message(RequestType{EXPECT_MULTI_DOMAIN_METHOD_REPLY_OLD_STYLE});
        auto future = methodProxy->MultiErrorDomainSomeip(0xAB);
        ASSERT_TRUE(future.GetResult().CheckError(AppErrc::kErrorBad));
    }
}

/// @page BT_App_errors_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Proxy e2e app error**
///
/// **Test Steps**
///     #. Signal scapy to expect a method call and to return value.
///     #. Signal scapy to expect a method call and to return AppErrc::kErrorBad.
///     #. Signal scapy to expect a method call and to return an Unmodelled error.
///     #. Signal scapy to expect a method call and to return an invalid crc.
///
/// **Expected Result:**
///     #. Future contains value.
///     #. Future contains AppErrc::kErrorBad.
///     #. Future contains ComErrc::kCommunicationStackError due to Unmodelled error.
///     #. Future contains E2EErrc::kError due to CRC error.
/// @endverbatim
/// tests: SWS_CM_EXT_90467_1, SWS_CM_EXT_90476_1, SWS_CM_EXT_90477_2, SWS_CM_EXT_10357_1, SWS_CM_EXT_10428_1,
/// SWS_CM_EXT_10429_1, SWS_CM_EXT_10430_2, SWS_CM_EXT_10473_2, PRS_E2E_EXT_00318_00001, PRS_E2E_EXT_00746_00001,
/// PRS_E2E_EXT_00749_00001, PRS_SOMEIP_00901__COM, PRS_SOMEIP_00904__COM, PRS_SOMEIP_00905__COM
/// @}
TEST_F(BT_App_error_scapy, ProxyE2EAppError)
{
    // Shall not create an error
    {
        controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_REPLY_VALUE});
        auto future = methodProxy->MethodE2E("A");
        ASSERT_EQ(future.get().StringSize, 1);
    }

    // Method call returns an application error.
    {
        controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_REPLY_BAD});
        auto future = methodProxy->MethodE2E("A");
        ASSERT_TRUE(future.GetResult().CheckError(AppErrc::kErrorBad));
    }

    // Unmodelled error
    {
        controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_REPLY_UNMODELLED});
        auto future = methodProxy->MethodE2E("A");
        ASSERT_TRUE(future.GetResult().CheckError(com::ComErrc::kCommunicationStackError));
    }

    // CRC error
    {
        controlSocket->send_message(RequestType{EXPECT_E2E_METHOD_REPLY_CRC_ERROR});
        auto future = methodProxy->MethodE2E("A");
        auto result = future.GetResult();

        ASSERT_FALSE(result.HasValue());
        ASSERT_EQ(methodProxy->MethodE2E.GetE2EStateMachineState(), ara::com::e2e::SMState::kInit);
        ASSERT_TRUE(result.CheckError(ara::com::e2e::E2EErrc::kError));
    }
}

/// @page BT_App_errors_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Skeleton single domain**
///
/// **Test Steps**
///     #. Signal scapy to perform a method call and expect back a value.
///     #. Signal scapy to perform a method call and expect back AppErrc::kErrorBad.
///     #. Signal scapy to perform a method call and expect back AppErrc::kErrorWorse.
///
/// **Expected Result:**
///     #. Scapy replies with True for all cases.
/// @endverbatim
/// tests: SWS_CM_EXT_10308_2, SWS_CM_EXT_10312_1, SWS_CM_EXT_10362_1, SWS_CM_EXT_10428_1, PRS_SOMEIP_00190__COM
/// @}
TEST_F(BT_App_error_scapy, SkeletonSingleDomain)
{
    {
        methodSkeleton->behaviour = PromiseType::Promise_Value;
        controlSocket->send_message(RequestType{CALL_SINGLE_DOMAIN_METHO_EXPECT_VALUE});
        bool ok = false;
        controlSocket->get_message(ok);
        EXPECT_TRUE(ok);
    }

    {
        methodSkeleton->behaviour = PromiseType::Promise_ErrorBad;
        controlSocket->send_message(RequestType{CALL_SINGLE_DOMAIN_METHO_EXPECT_BAD});
        bool ok = false;
        controlSocket->get_message(ok);
        EXPECT_TRUE(ok);
    }

    {
        methodSkeleton->behaviour = PromiseType::Promise_ErrorWorse;
        controlSocket->send_message(RequestType{CALL_SINGLE_DOMAIN_METHO_EXPECT_WORSE});
        bool ok = false;
        controlSocket->get_message(ok);
        EXPECT_TRUE(ok);
    }
}

/// @page BT_App_errors_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Skeleton multi domain**
///
/// **Test Steps**
///     #. Signal scapy to perform a method call and expect back a value.
///     #. Signal scapy to perform a method call and expect back AppErrc::kErrorBad.
///     #. Signal scapy to perform a method call and expect back AppErrc::kErrorExtWorse.
///
/// **Expected Result:**
///     #. Scapy replies with True for all cases.
/// @endverbatim
/// tests: SWS_CM_EXT_10308_2, SWS_CM_EXT_10312_1, SWS_CM_EXT_10362_1, SWS_CM_EXT_10428_1, PRS_SOMEIP_00190__COM
/// @}
TEST_F(BT_App_error_scapy, SkeletonMultiDomain)
{
    {
        methodSkeleton->behaviour = PromiseType::Promise_Value;
        controlSocket->send_message(RequestType{CALL_MULTI_DOMAIN_METHOD_EXPECT_VALUE});
        bool ok = false;
        controlSocket->get_message(ok);
        EXPECT_TRUE(ok);
    }

    {
        methodSkeleton->behaviour = PromiseType::Promise_ErrorBad;
        controlSocket->send_message(RequestType{CALL_MULTI_DOMAIN_METHOD_EXPECT_BAD});
        bool ok = false;
        controlSocket->get_message(ok);
        EXPECT_TRUE(ok);
    }

    {
        methodSkeleton->behaviour = PromiseType::Promise_ErrorWorse;
        controlSocket->send_message(RequestType{CALL_MULTI_DOMAIN_METHOD_EXPECT_WORSE});
        bool ok = false;
        controlSocket->get_message(ok);
        EXPECT_TRUE(ok);
    }
}

/// @page BT_App_errors_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Skeleton e2e app error**
///
/// **Test Steps**
///     #. Signal scapy to perform a method call and expect back a value.
///     #. Signal scapy to perform a method call and expect back AppErrc::kErrorBad.
///
/// **Expected Result:**
///     #. Scapy replies with True for all cases.
/// @endverbatim
/// tests: SWS_CM_EXT_90467_1, SWS_CM_EXT_90476_1, SWS_CM_EXT_90477_2, SWS_CM_EXT_10362_1,
/// SWS_CM_EXT_10428_1, SWS_CM_EXT_10473_2, PRS_E2E_EXT_00318_00001, PRS_E2E_EXT_00746_00001, PRS_E2E_EXT_00748_00001,
/// PRS_E2E_EXT_00749_00001, PRS_E2E_EXT_00751_00001, PRS_SOMEIP_00190__COM
/// @}
TEST_F(BT_App_error_scapy, SkeletonE2EAppError)
{
    {
        methodSkeleton->behaviour = PromiseType::Promise_Value;
        controlSocket->send_message(RequestType{CALL_E2E_METHOD_EXPECT_VALUE});
        bool ok = false;
        controlSocket->get_message(ok);
        EXPECT_TRUE(ok);
    }

    {
        methodSkeleton->behaviour = PromiseType::Promise_ErrorBad;
        controlSocket->send_message(RequestType{CALL_E2E_METHOD_EXPECT_BAD});
        bool ok = false;
        controlSocket->get_message(ok);
        EXPECT_TRUE(ok);
    }
}
