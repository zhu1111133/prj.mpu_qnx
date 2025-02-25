/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 *its contents to others without explicit authorization is prohibited. Offenders will be held liable
 *for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 *model or design.
 *
 **********************************************************************************************************************
 */

#include <thread>
#include <csignal>
#include <ara/core/initialization.h>
#include <ara/runtime.h>
#include "DvDiagService.hpp"
#include <ara/log/logger.h>
#include <ara/exec/execution_client.h>
#include "IComponentSwc.hpp"
#include <atomic>
namespace Executable
{
static std::atomic<bool> stopMain{false};
static void signalHandler(std::int32_t signal)
{
    static_cast<void>(signal);
    Executable::stopMain = true;
}
}    // namespace Executable
using namespace rb::vrte;
using namespace com::bosch::wave3::dvdiag;
int main()
{
    const std::string APP_NAME{"/DvDiagService"};    // unique identifier

    /* Initalize adaptive AUTOSAR middleware components */
    ara::core::Result<void> rt{ara::core::Initialize()};
    ara::log::Logger &cmplogstream_{
        ara::log::CreateLogger("DVDIAG", "Exe_DvDiagService main", ara::log::LogLevel::kVerbose)};

    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec{rt.Error()};
        cmplogstream_.LogError() << "ara::core could not be initialized. Error: " << ec.Message() << "["
                                 << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    ara::exec::ExecutionClient exec_client;

    cmplogstream_.LogInfo() << "DvDiagService executable's main: create instance";
    std::array<std::unique_ptr<rb::pt::interfaces::IComponentSwc>, 1> components;

    // The following function initializes COM-Runtime
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

    // Create the components and store them in the array
    ara::com::InstanceIdentifier l_instance_test("1");

    components[0ULL] =
        std::unique_ptr<rb::pt::interfaces::IComponentSwc>(new ComDvDiagService(l_instance_test));

    std::signal(SIGINT, &Executable::signalHandler);
    std::signal(SIGTERM, &Executable::signalHandler);

    // Initialize the components
    cmplogstream_.LogInfo() << "Main:Startup";

    for (auto &component : components)
    {
        if (component->Init() != 0)
        {
            cmplogstream_.LogError() << "Components could not be initialized";
            return -1;
        }
    }

    cmplogstream_.LogInfo() << "Main: Run";

    for (auto &component : components)
    {
        if (component->Run() != 0)
        {
            cmplogstream_.LogError() << "Components are not running";
            return -1;
        }
    }

    // Report running state of the executable as running
    if (exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning))
    {
        cmplogstream_.LogInfo() << "[EXM] Successfully reported execution state RUNNING";
    }
    else
    {
        cmplogstream_.LogError() << "[EXM] Could not report execution state RUNNING";
    }

#if 0 //jwei_debug
//class LoadUtilsImpl;
    auto test = new LoadUtils();
    test->SetBpuLoad(6);
#endif

    // Wait for someone to stop the executable via a SIGINT (ctrl+C)
    while (Executable::stopMain == false)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    cmplogstream_.LogInfo() << "Main: Stopped!";

    for (auto &component : components)
    {
        if (component->Shutdown() != 0)
        {
            cmplogstream_.LogError() << "Components could not be shutdown";
            return -1;
        }
    }

    cmplogstream_.LogInfo() << "Main: Return";
    ara::core::Deinitialize();
    return 0;
}
