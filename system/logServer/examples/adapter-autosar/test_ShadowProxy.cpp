/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/adapter-autosar/test_ShadowProxy.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       xqu7sgh
/// @version
/// @remarks
#include <atomic>
#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>

#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <ara/runtime.h>

#include "shadow/mode/log/shadowmodelogtransfer_proxy.h"
#include "shadow/mode/log/shadowmodelogtransfer_common.h"

using namespace ara::exec;
using namespace ara::core;
using namespace ara::log;
using namespace shadow::mode::log;

namespace Executable
{
static std::atomic<bool> stopMain { false };
static void signalHandler(std::int32_t signal)
{
    static_cast<void>(signal);
    Executable::stopMain = true;
}
}    // namespace Executable

/*Create the Logger "myLogger" */
ara::log::Logger myLogger { ara::log::CreateLogger("LGSV", "PROC_EXEC_SHADOW_Client",
                                                 ara::log::LogLevel::kVerbose) };

class shadowClient
{
private:
    std::unique_ptr<proxy::ShadowmodelogtransferProxy> m_TqDem_Proxy;
public:
    void Init();
};


void shadowClient::Init()
{
    // initialize m_TqDem_Proxy, if it hasn't been done before
    if (m_TqDem_Proxy == nullptr)
    {
        myLogger.LogInfo() << "[shadowClient Fld_tq] Init(): Create instance";
        ara::com::InstanceIdentifier l_instance("1");

        /* The required service might not  have been offered by the application
        running on another domain, the while loop is busy waiting for Find Service
        to return a handle.
        */
        auto serviceHandlesResult = proxy::ShadowmodelogtransferProxy::FindService(l_instance);
        while (!serviceHandlesResult.HasValue())
        {
            myLogger.LogInfo() << "[shadowClient] Init():Busy waiting for find Service";
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
        auto serviceHandles = serviceHandlesResult.Value();
        if (0 != serviceHandles.size())
        {
            m_TqDem_Proxy = std::unique_ptr<proxy::ShadowmodelogtransferProxy>(
                new proxy::ShadowmodelogtransferProxy(serviceHandles[0U]));
            {
                auto result = m_TqDem_Proxy->getShadowLogInfo("140002");
                auto res = result.get();
                //myLogger.LogInfo() << "data is: " << res.data;
                std::cout << "data is " << res.data << std::endl;
            }
        }
        else
        {
            myLogger.LogInfo() << "[shadowClient Fld_tq] size:" << serviceHandles.size();
        }
    }
    else
    {
        myLogger.LogInfo() << "[ShadowClient] Init(): already instantiated";
    }


}

int main()
{
    /* Initalize adaptive AUTOSAR middleware components */
    /* the Persistency shall read in the manifest information and prepare the access structures to
       all Key- Value Storages and File Storages that are defined in the manifest */
    ara::core::Result<void> rt { ara::core::Initialize() };
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec { rt.Error() };
        myLogger.LogError() << "ara::core could not be initialized. Error: " << ec.Message() << "["
                            << ec.SupportData() << "]";
        return EXIT_FAILURE;
    }

    const std::string APP_NAME { "/Exe_Proc_shadowLog" };    // unique identifier
    // This function initialises COM-Runtime
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

    std::signal(SIGINT, &Executable::signalHandler);
    std::signal(SIGTERM, &Executable::signalHandler);

    myLogger.LogDebug() << "hello shadowClient v2.1 OK?";
    shadowClient t_client;
    t_client.Init();

    ExecutionClient exec_client;
    exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);

    // Shutdown the components
    // For apps which are not started by the ExM (EcuCfg) it is not possible to report the state to
    // ExM exec_client.ReportExecutionState(ara::exec::ExecutionState::kTerminating);

    // while (Executable::stopMain == 0)
    // {
    //     std::this_thread::sleep_for(std::chrono::milliseconds(5000));
    // }

    // Shutdown the components
    myLogger.LogInfo() << "component shutdown";

    /* all File Storages are persisted, and that not persisted
       values in all Key-Value Storages are dropped */
    ara::core::Deinitialize();

    return EXIT_SUCCESS;
}
