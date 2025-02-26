/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "SharedBarrier.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/bt/multi_processes/bt_multiprocesses_serviceinterface_proxy.h"
#include "com/testing/bt/multi_processes/bt_multiprocesses_serviceinterface_skeleton.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <sys/resource.h>

#define APP_NAME "/BT_MultiProcess_app1"                       // unique identifier
#define MAX_PROC 254                                           // number of procs
SharedBarrier endTestBarrier{"end_barrier_n_procs", MAX_PROC}; // Barrier for synchronization

using namespace com::testing::bt::multi_processes::proxy;

class TestSkeletonImpl : public com::testing::bt::multi_processes::skeleton::BT_MultiProcesses_ServiceInterfaceSkeleton
{
public:
    using BaseClass = com::testing::bt::multi_processes::skeleton::BT_MultiProcesses_ServiceInterfaceSkeleton;

    TestSkeletonImpl(const ara::com::InstanceIdentifier& f_instance) : BaseClass(f_instance)
    {
    }

    void sendEvent(const uint8_t clientId)
    {
        eventUint8.Send(clientId);
    }
};

/// @brief Binary tests for max number of ara::com processes supported.
/// @page BT_MultiProcesses
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_MultiProcesses
///     :id: TS_BT_MultiProcesses
///     :status: accepted
///     :tests: SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_interface
///
///         **Test Scope**
///             Test the maximum number of ara::com processes supported in the same machine.
///
///         **Test Design**
///             Create multiple ara::com processes in the same machine and check that they communicate ok with each other.
///
///         .. doxygenpage:: BT_MultiProcesses_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}
class BT_MultiProcesses : public testing::Test
{
public:
    using TestProxy = BT_MultiProcesses_ServiceInterfaceProxy;

    // Function called from the processes containing an Skeleton
    void publisher_routine(uint8_t process_index)
    {
        // create the app name based on the process index
        std::string app_name = APP_NAME;
        app_name.append("_");
        app_name.append(std::to_string(process_index));
        ara::Runtime::GetInstance(app_name);
        {
            TestSkeletonImpl testSkeleton(ara::com::InstanceIdentifier{std::to_string(process_index)});
            testSkeleton.OfferService();
            endTestBarrier.wait();
        }
        exit(0);
    }

    // Function called from the processes containing an Proxy
    void subscriber_routine(uint8_t process_index)
    {
        pipc::utils::Semaphore sem{0, false};
        std::unique_ptr<TestProxy> testProxy;

        // create the app name based on the process index
        std::string app_name = APP_NAME;
        app_name.append("_");
        app_name.append(std::to_string(process_index));
        ara::Runtime::GetInstance(app_name);

        uint8_t skeletonId = static_cast<uint8_t>(process_index - (MAX_PROC / 2));
        testProxy          = GetProxy<TestProxy>(ara::com::InstanceIdentifier{std::to_string(skeletonId)});
        if (testProxy == nullptr)
        {
            ERR_PRINTF("Could not find test proxy!");
            std::abort();
        }

        // Setup event handlers and subscribe
        testProxy->eventUint8.SetReceiveHandler([&]() {
            testProxy->eventUint8.GetNewSamples([&](ara::com::SamplePtr<uint8_t> sample) {
                ASSERT_EQ(*sample, process_index);
                sem.post();
            });
        });
        testProxy->eventUint8.Subscribe(1);
        ASSERT_TRUE(WaitForEventSubscription(testProxy->eventUint8));

        // When this method is called, the skeleton will send back an event with the index received
        testProxy->sendEvent(process_index);

        // Check that we didnt timeout and we got the correct values
        EXPECT_TRUE(sem.waitFor(timeout));

        endTestBarrier.wait();
        testProxy.reset();
        exit(0);
    }

#ifdef __linux
    // Utility function used to execute a shell command
    void execute_command(const char* command)
    {
        int returnCode = system(command);
        // checking if the command was executed successfully
        if (returnCode == 0)
        {
            INFO_PRINTF("Shell command executed successfully");
        }
        else
        {
            ERR_PRINTF("Shell command execution failed or returned non-zero");
            exit(EXIT_FAILURE);   
        }
    }

    // On Linux some limits are hit by this test and needs to be increased
    void increase_system_limits()
    {
        execute_command("echo 31850 > /proc/sys/kernel/threads-max");
        execute_command("systemctl set-property user-0.slice TasksMax=31850");
    }
#endif

    // The general timeout used throughout the whole test for sem_wait or future_wait.
    const std::chrono::seconds timeout{100};
};

/// @page BT_MultiProcesses_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  Run 254 ara::com processes in the same machine**
///
/// **Test Steps**
///     1. 254 children processes are created.
///     2. Each process register to ara::Runtime with an unique identifier.
///     3. 127 processes creates instances of TestSkeletonImpl and start offering the services.
///     4. The other 127 processes creates Proxies that will connect to the TestSkeletonImpl instances.
///     5. Each Proxy calls sendEvent with input argument the process index.
///     6. When the Skeletons receive the method call, they will send an event with the process index received.
///     7. The Proxies will wait for the event and verify if they received the process index sent in the method call.
///
/// **Expected Result:**
///     1. Clients receive the correct event data and all the children processes terminate succesfully.
/// @endverbatim
/// @}
TEST_F(BT_MultiProcesses, MultiProcesses)
{
    pid_t children_procs[MAX_PROC];

#ifdef __QNX__
    setenv("LISTENER_THREAD_STK_SIZE","16384",1);
#else
    increase_system_limits();
#endif

    INFO_PRINTF("Create %d children processes", MAX_PROC);

    // MAX_PROC/2 skeletons, MAX_PROC/2 proxy
    for (uint8_t i = 1; i <= MAX_PROC; i++)
    {
        // First half of processes will contain skeletons
        if (i <= (MAX_PROC / 2))
        {
            pid_t c_pid = fork();
            if (c_pid == -1)
            {
                ERR_PRINTF("fork() failed: %d", errno);
            }
            else if (c_pid == 0)
            {
                publisher_routine(i);
                break;
            }
            else
            {
                children_procs[i - 1] = c_pid;
            }
        }
        // Second half of processes will contain proxies
        else if (i > (MAX_PROC / 2))
        {
            pid_t c_pid = fork();

            if (c_pid == -1)
            {
                ERR_PRINTF("fork() failed: %d", errno);
            }
            else if (c_pid == 0)
            {
                subscriber_routine(i);
                break;
            }
            else
            {
                children_procs[i - 1] = c_pid;
            }
        }
    }

    INFO_PRINTF("Check the return status for all the children processes");
    int returnStatus;
    for (uint8_t i = 0; i < MAX_PROC; i++)
    {
        waitpid(children_procs[i], &returnStatus, 0);
        ASSERT_EQ(returnStatus, 0);
    }
}
