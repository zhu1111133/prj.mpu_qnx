//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/runtime.h"
#include "com/testing/bt/app_error/testmethodsipc_proxy.h"
#include "com/testing/bt/app_error/testmethodssomeip_proxy.h"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <memory>

#define APP_NAME "/app1" /* unique identifier */

using namespace std::chrono_literals;
using namespace com::testing::bt::app_error;
using namespace com::testing::bt::app_error2;
using namespace com::testing::bt::app_error::proxy;

std::unique_ptr<TestMethodsIpcProxy> methodProxyIpc;
std::unique_ptr<TestMethodsSomeipProxy> methodProxySomeip;

/// @brief Binary tests for Application error
///
/// @page BT_App_error
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_App_error
///     :id: TS_BT_App_error
///     :status: accepted
///     :tests: SWS_CM_EXT_10308_1, SWS_CM_EXT_10308_2, SWS_CM_EXT_10362_1, SWS_CM_EXT_10371_1, SWS_CM_EXT_10430_1,
///             SWS_CM_EXT_10414_1, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that Method communication with user defined application errors over IPC and SOMEIP is working
///             correctly.
///
///             There are two methods defined for the two interfaces TestMethodsIpc and TestMethodsSomeIp.
///             Both of them have two methods defined with two input arguments, one DataMessage and a uint8_t value.
///             Depending on this uint8_t value different referenced application errors are sent back to the method
///             caller. These application errors can reference the same or different error domains.
///
///         .. doxygenpage:: BT_App_errors_Test_Cases
///             :project: VRTE
/// @endverbatim
class BT_App_error : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::Runtime::GetInstance(APP_NAME);

        INFO_PRINTF("TestMethodsIpcProxy - GetProxy");
        methodProxyIpc = GetProxy<TestMethodsIpcProxy>(app2MethodInstance);
        ASSERT_TRUE(methodProxyIpc != nullptr);

        INFO_PRINTF("TestMethodsSomeIpProxy - GetProxy");
        methodProxySomeip = GetProxy<TestMethodsSomeipProxy>(app3MethodInstance);
        ASSERT_TRUE(methodProxySomeip != nullptr);
    }

    static void TearDownTestSuite()
    {
        methodProxyIpc.reset();
        methodProxySomeip.reset();
    }
};

namespace ErrCodesSingleDomain
{
/// @page BT_App_errors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method Communication over IPC. Method returns errors from a single error domain.**
///
/// **Test Steps**
///     #. Call a method provided by app2 via IPC with some data and a uint8_t value of 0 --> error
///     #. Call a method provided by app2 via IPC with some data and a uint8_t value of 50 --> error
///     #. Call a method provided by app2 via IPC with some data and a uint8_t value of 150 --> error
///
/// **Expected Result:**
///     #. The provided data as input argument to the method is returned as result.
///     #. The method returned the referenced app error "kErrorBad" from the error domain "App"
///     #. The method returned the referenced app error "kErrorWorse" from the same error domain "App"
/// @endverbatim
/// @ID{[SWS_CM_EXT_10308_1, SWS_CM_EXT_10371_1, SWS_CM_EXT_10430_1]}
TEST_F(BT_App_error, IpcErrorsFromSingleDomain)
{
    uint8_t errorRisk;
    // Shall not create an error
    {
        errorRisk = 0U; // No error
        DataMessage inMsg;
        FillContainer(inMsg.data);
        auto future = methodProxyIpc->SingleErrorDomainIpc(inMsg, errorRisk);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(CheckPayload(future.get().output.data));
    }

    // Method call returns void, no error is set.
    {
        errorRisk   = 0; // No Error
        auto future = methodProxyIpc->SingleErrorDomainIpcVoidRet(errorRisk);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(future.GetResult().HasValue());
    }

    // Method call returns an application error.
    {
        errorRisk = 50; // Bad Error
        DataMessage inMsg;
        FillContainer(inMsg.data);
        auto future = methodProxyIpc->SingleErrorDomainIpc(inMsg, errorRisk);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(future.GetResult().CheckError(AppErrc::kErrorBad));
    }

    // Method call returns void, but error kErrorBad is set.
    {
        errorRisk   = 50; // Bad Error
        auto future = methodProxyIpc->SingleErrorDomainIpcVoidRet(errorRisk);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(future.GetResult().CheckError(AppErrc::kErrorBad));
    }

    // Method call returns another application error from the same error domain.
    {
        errorRisk = 150; // Worse Error
        DataMessage inMsg;
        FillContainer(inMsg.data);
        auto future = methodProxyIpc->SingleErrorDomainIpc(inMsg, errorRisk);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(future.GetResult().CheckError(AppErrc::kErrorWorse));
    }
}

/// @page BT_App_errors_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method Communication over SOMEIP. Method returns errors from a single error domain.**
///
/// **Test Steps**
///     #. Call a method provided by app3 via SOMEIP with some data and a uint8_t value of 0 --> error
///     #. Call a method provided by app3 via SOMEIP with some data and a uint8_t value of 50 --> error
///     #. Call a method provided by app3 via SOMEIP with some data and a uint8_t value of 150 --> error
///
/// **Expected Result:**
///     #. The provided data as input argument to the method is returned as result.
///     #. The method returned the referenced app error "kErrorBad" from the error domain "App"
///     #. The method returned the referenced app error "kErrorWorse" from the same error domain "App"
/// @endverbatim
/// @ID{[SWS_CM_EXT_10308_2, SWS_CM_EXT_10371_1]}
/// @}
TEST_F(BT_App_error, SomeipErrorsFromSingleDomain)
{
    uint8_t errorRisk;
    // Shall not create an error
    {
        errorRisk = 0U;
        DataMessage inMsg;
        FillContainer(inMsg.data);
        auto future = methodProxySomeip->SingleErrorDomainSomeip(inMsg, errorRisk);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(CheckPayload(future.get().output.data));
    }

    // Method call returns void, no error is set.
    {
        errorRisk   = 0; // No Error
        auto future = methodProxySomeip->SingleErrorDomainSomeipVoidRet(errorRisk);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(future.GetResult().HasValue());
    }

    // Method call returns void, but error kErrorBad is set.
    {
        errorRisk   = 50; // Bad Error
        auto future = methodProxySomeip->SingleErrorDomainSomeipVoidRet(errorRisk);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(future.GetResult().CheckError(AppErrc::kErrorBad));
    }

    // Method call returns an application error.
    {
        errorRisk = 50U;
        DataMessage inMsg;
        FillContainer(inMsg.data);
        auto future = methodProxySomeip->SingleErrorDomainSomeip(inMsg, errorRisk);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(future.GetResult().CheckError(AppErrc::kErrorBad));
    }

    // Method call returns another application error from the same error domain.
    {
        errorRisk = 150U;
        DataMessage inMsg;
        FillContainer(inMsg.data);
        auto future = methodProxySomeip->SingleErrorDomainSomeip(inMsg, errorRisk);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(future.GetResult().CheckError(AppErrc::kErrorWorse));
    }
}

} // namespace ErrCodesSingleDomain
namespace ErrCodesMultiDomain
{
/// @page BT_App_errors_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method Communication over IPC. Method returns errors from multiple error domains.**
///
/// **Test Steps**
///     #. Call a method provided by app2 via IPC with some data and a uint8_t value of 0 --> error
///     #. Call a method provided by app2 via IPC with some data and a uint8_t value of 50 --> error
///     #. Call a method provided by app2 via IPC with some data and a uint8_t value of 150 --> error
///
/// **Expected Result:**
///     #. The provided data as input argument to the method is returned as result.
///     #. The method returned the referenced app error "kErrorBad" from the error domain "App"
///     #. The method returned the referenced app error "kErrorExtBad" from another error domain "AppExt"
/// @endverbatim
/// @ID{[SWS_CM_EXT_10308_1, SWS_CM_EXT_10371_1, SWS_CM_EXT_10430_1]}
/// @}
TEST_F(BT_App_error, IpcErrorsFromMultiDomain)
{
    uint8_t errorKind;
    // No error, normal data transfer
    {
        errorKind = 0U;
        DataMessage inMsg;
        FillContainer(inMsg.data);
        auto future = methodProxyIpc->MultiErrorDomainIpc(inMsg, errorKind);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(CheckPayload(future.get().output.data));
    }

    // Error from AppErrorDomain
    {
        errorKind = 50U;
        DataMessage inMsg;
        FillContainer(inMsg.data);
        auto future = methodProxyIpc->MultiErrorDomainIpc(inMsg, errorKind);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(future.GetResult().CheckError(AppErrc::kErrorBad));
    }

    // Error from AppExtErrorDomain
    {
        errorKind = 150U;
        DataMessage inMsg;
        FillContainer(inMsg.data);
        auto future = methodProxyIpc->MultiErrorDomainIpc(inMsg, errorKind);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(future.GetResult().CheckError(AppExtErrc::kErrorExtBad));
    }
}

/// @page BT_App_errors_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method Communication over SOMEIP. Method returns errors from multiple error domains.**
///
/// **Test Steps**
///     #. Call a method provided by app3 via SOMEIP with some data and a uint8_t value of 0 --> error
///     #. Call a method provided by app3 via SOMEIP with some data and a uint8_t value of 50 --> error
///     #. Call a method provided by app3 via SOMEIP with some data and a uint8_t value of 150 --> error
///
/// **Expected Result:**
///     #. The provided data as input argument to the method is returned as result.
///     #. The method returned the referenced app error "kErrorBad" from the error domain "App"
///     #. The method returned the referenced app error "kErrorExtBad" from another error domain "AppExt"
/// @endverbatim
/// @ID{[SWS_CM_EXT_10308_2, SWS_CM_EXT_10371_1]}
/// @}
TEST_F(BT_App_error, SomeipErrorsFromMultiDomain)
{
    uint8_t errorKind;
    // No error, normal data transfer
    {
        errorKind = 0U;
        DataMessage inMsg;
        FillContainer(inMsg.data);
        auto future = methodProxySomeip->MultiErrorDomainSomeip(inMsg, errorKind);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(CheckPayload(future.get().output.data));
    }

    // Error from AppErrorDomain
    {
        errorKind = 50U;
        DataMessage inMsg;
        FillContainer(inMsg.data);
        auto future = methodProxySomeip->MultiErrorDomainSomeip(inMsg, errorKind);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(future.GetResult().CheckError(AppErrc::kErrorBad));
    }

    // Error from AppExtErrorDomain
    {
        errorKind = 150U;
        DataMessage inMsg;
        FillContainer(inMsg.data);
        auto future = methodProxySomeip->MultiErrorDomainSomeip(inMsg, errorKind);
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_TRUE(future.GetResult().CheckError(AppExtErrc::kErrorExtBad));
    }
}
} // namespace ErrCodesMultiDomain
namespace E2EAppError
{
/// @page BT_App_errors_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method Communication over SOMEIP. Method has E2E header.**
///
/// **Test Steps**
///     #. Call a method provided by app3 via SOMEIP with a string value of "A" --> not error
///     #. Call a method provided by app3 via SOMEIP with a string value of "Z" --> error
///
/// **Expected Result:**
///     #. The provided data as input argument to the method is returned as result.
///     #. The method returned the referenced app error "kErrorBad" from the error domain "App".
/// @endverbatim
/// @}
TEST_F(BT_App_error, SomeipE2EAppError)
{
    // Shall not create an error
    {
        auto future = methodProxySomeip->MethodE2ESomeip("A");
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        ASSERT_EQ(future.get().StringSize, 1);
        ASSERT_EQ(methodProxySomeip->MethodE2ESomeip.GetE2EStateMachineState(), ara::com::e2e::SMState::kInit);
    }

    // Method call returns an application error.
    {
        auto future = methodProxySomeip->MethodE2ESomeip("Z");
        ASSERT_EQ(future.wait_for(5s), ara::core::future_status::kReady) << "Method call timed out.";
        auto result = future.GetResult();

        ASSERT_FALSE(result.HasValue());
        ASSERT_EQ(methodProxySomeip->MethodE2ESomeip.GetE2EStateMachineState(), ara::com::e2e::SMState::kInit);
        ASSERT_TRUE(result.CheckError(AppErrc::kErrorBad));
    }
}
} // namespace E2EAppError
