//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Definitions.hpp"
#include "SkeletonImpls.hpp"
#include "com/testing/bt/listenerthread_pool/bt_threadpool_serviceinterface_proxy.h"
#include "utils_new.h"

#include "gtest/gtest.h"

#define APP_NAME "/app1"
using namespace com::testing::bt::listenerthread_pool::proxy;
using namespace com::testing::bt::listenerthread_pool;

/// @brief Binary tests for listener threads pool
/// @page BT_ListenerThreadPool_Implicit
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_ListenerThreadPool_Implicit
///     :id: TS_BT_ListenerThreadPool_Implicit
///     :status: accepted
///     :tests: SWS_CM_EXT_00211, SWS_CM_EXT_00219, SB_EXE_ARAPIPCD, SB_LIB_PIPC, SB_LIB_COM_MNGR
///     :tags: test_fault_inj, test_boundary, test_req_based
///
///         **Test Scope**
///             Test the error reaction in case the number of connections threads is exceeded.
///
///         **Test Design**
///             Three error scenarios are tested:
///             1. An user process is violating the threads limit of the connection partner.
///             2. An user process is violating the threads limit of itself when connecting to another user process.
///
///         .. doxygenpage:: BT_ListenerThreadPool_Implicit_Test_Cases
///             :project:  VRTE
/// @endverbatim
/// @}
namespace fixture
{
class BT_ListenerThreadPool_Implicit : public testing::Test
{
public:
    using TestProxy = BT_ThreadPool_ServiceInterfaceProxy;

    /**
     * @brief The processes created in test case ProviderThreadPoolFull will run this function.
     *
     * Register the process to the runtime and connects it to the process app3_0.
     */
    static void testProviderThreadPoolFull(uint8_t process_index)
    {
        // create the app name based on the process index
        std::string app_name = APP_NAME;
        app_name.append("_");
        app_name.append(std::to_string(process_index));
        ara::Runtime::GetInstance(app_name);
        auto testProxy = GetProxy<TestProxy>(app3SkeletonInstance1);
        if (testProxy == nullptr)
        {
            LOG_ERR("Could not find proxy");
            exit(EXIT_FAILURE);
        }
        else
        {
            INFO_PRINTF("Found proxy %s", app3SkeletonInstance1.ToString().data());
            auto l_future = testProxy->testConnection(process_index);
            OutputtestConnection l_output = l_future.get();
            EXPECT_EQ(l_output.outData, process_index);
        }
        exit(EXIT_SUCCESS);
    }

    /**
     * @brief The process created in test case ClientThreadPoolFull will run this function.
     *
     * Register the process to the runtime and connects it to the processes app3_1 and app3_2.
     */
    static void testClientThreadPoolFull(uint8_t process_index)
    {
        // create the app name based on the process index
        std::string app_name = APP_NAME;
        app_name.append("_");
        app_name.append(std::to_string(process_index));
        ara::Runtime::GetInstance(app_name);
        auto testProxy1 = GetProxy<TestProxy>(app3SkeletonInstance2);
        if (testProxy1 == nullptr)
        {
            LOG_ERR("Could not find proxy");
            exit(EXIT_FAILURE);
        }
        else
        {
            INFO_PRINTF("Found proxy %s", app3SkeletonInstance2.ToString().data());
            auto l_future                 = testProxy1->testConnection(process_index);
            OutputtestConnection l_output = l_future.get();
            EXPECT_EQ(l_output.outData, process_index);
        }

        auto testProxy2 = GetProxy<TestProxy>(app3SkeletonInstance3);
        if (testProxy2 == nullptr)
        {
            LOG_ERR("Could not find proxy");
            exit(EXIT_FAILURE);
        }
        else
        {
            INFO_PRINTF("Found proxy %s", app3SkeletonInstance3.ToString().data());
            auto l_future                 = testProxy2->testConnection(process_index);
            OutputtestConnection l_output = l_future.get();
            EXPECT_EQ(l_output.outData, process_index);
        }

        exit(0);
    }

    /**
     * @brief Helper function used to create a child process.
     *
     * @param child_func The function that will be executed by the created process.
     * @param process_index Input provided to the child_func.
     */
    pid_t createChildProcess(void (*child_func)(uint8_t), uint8_t process_index)
    {
        pid_t c_pid = fork();
        if (c_pid == -1)
        {
            ERR_PRINTF("fork() failed: %d", errno);
        }
        else if (c_pid == 0)
        {
            child_func(process_index);
        }
        // Parent process
        return c_pid;
    }
};
} // namespace fixture

using fixture::BT_ListenerThreadPool_Implicit;

/// @page BT_ListenerThreadPool_Implicit_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: A process is violating the threads limit of the connection partner **
///
/// **Test Steps**
///     #. Offer BT_ThreadPool_ServiceInterface service from process app3_0 which have a connectionThreadpoolSize equal
///     with 2.
///     #. Connect 3 processes to app3_0.
///
/// **Expected Result:**
///     #. The first 2 connections request will work ok.
///     #. The 3rd connection request will be refused and the process will terminate with a critical error.
/// @endverbatim
TEST_F(BT_ListenerThreadPool_Implicit, ProviderThreadPoolFull)
{
    pid_t children_procs[3] = {};

    for (uint8_t i = 0; i <= 2; i++)
    {
        children_procs[i] = createChildProcess(&testProviderThreadPoolFull, i);
    }

    int returnStatus;
    uint8_t successfulConnections = 0U;
    uint8_t failedConnections = 0U;

    // Wait for the child processes status
    for (uint8_t i = 0; i <= 2; i++)
    {
        waitpid(children_procs[i], &returnStatus, 0);
        if (returnStatus == 0)
        {
            successfulConnections++;
        }
        else
        {
            failedConnections++;
        }
    }

    // 2 connections should succeed and 1 it should fail
    EXPECT_EQ(successfulConnections, 2U);
    EXPECT_EQ(failedConnections, 1U);
}

/// @page BT_ListenerThreadPool_Implicit_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: A process is violating the threads limit of itself **
///
/// **Test Steps**
///     #. Offer BT_ThreadPool_ServiceInterface service from processes app3_1 and app3_2.
///     #. The process app1_3 has connectionThreadpoolSize set to 1 and tries to connect to both processes.
///
/// **Expected Result:**
///     #. The first connection request will work ok.
///     #. The 2nd connection request will be refused and the process app1_3 will terminate with a critical error.
/// @endverbatim
TEST_F(BT_ListenerThreadPool_Implicit, ClientThreadPoolFull)
{
    pid_t child_proc{};
    child_proc = createChildProcess(&testClientThreadPoolFull, 3U);

    // Wait for the child process status
    int returnStatus;
    waitpid(child_proc, &returnStatus, 0);

    EXPECT_FALSE(returnStatus == 0);
}