
//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "NmMain.h"

#include <LogManager.h>
#include <NetworkManagement.h>
#include <ara/core/initialization.h>
#include <ara/core/string.h>
#include <ara/exec/execution_client.h>
#include <ara/runtime.h>
#include <config_manager.h>
/* RULECHECKER_comment(1, 1, check_include_signal, "csignal is used for signal handling", true) */
#include <csignal>
#include <thread>

#define NM_CONFIG_ENV_VAR_NAME "NM_CONFIGURATION"

namespace nm
{
std::atomic<bool> s_killSwitch{false};

static void signalHandler(int f_signal)
{
    if ((f_signal == SIGINT) || (f_signal == SIGTERM))
    {
        s_killSwitch = true;
    }
    else
    {
        {
            // code
        }
    }
}

static ara::core::String registerSignal()
{
    /* RULECHECKER_comment(1, 1, check_union_object, "struct sigaction is internally having union type from the standard header signal.h", true) */
    struct sigaction signalAction;
    static_cast<void>(sigemptyset(&signalAction.sa_mask));
    signalAction.sa_handler = signalHandler;
    signalAction.sa_flags   = 0;
    ara::core::String
        errorReturn; // Variable that will contain the error log in case registration of signal handlers fails.
    if (-1 == sigaction(SIGINT, &signalAction, NULL))
    {
        errorReturn = "Cannot register SIGINT";
    }
    if (-1 == sigaction(SIGTERM, &signalAction, NULL))
    {
        if (!errorReturn.empty())
        {
            errorReturn += " & SIGTERM";
        }
        else
        {
            errorReturn = "Cannot register SIGTERM";
        }
    }
    return errorReturn;
}

static bool loadNmConfiguration()
{
    bool isSucceeded = false;
    /* RULECHECKER_comment(1, 1, check_stdlib_use_getenv, "getenv is safely used to load configuration file, see #31732.", true) */
    char* configPath_p = getenv(NM_CONFIG_ENV_VAR_NAME);
    if ((NULL == configPath_p) || !s_configManager.loadConfigFile(ara::core::String(configPath_p)))
    {
        isSucceeded = false;
    }
    else
    {
        isSucceeded = true;
    }
    return isSucceeded;
}
} // namespace nm

int main()
{
    // Registration of signal handlers are still performed before other processes to ensure that
    // signals can be received by NM as soon as it is raised.
    ara::core::String registrationErrorLog = nm::registerSignal();

    std::string araInstance = "/UdpNm";

    // ara::core::Initialize() SHALL be called before all other ARA APIs,
    // according to the ADAPTIVE AUTOSAR specification.
    ara::core::Result<void> returnValue = ara::core::Initialize();

    if (!returnValue.HasValue())
    {
        ara::core::ErrorCode errorCodeValue = returnValue.Error();
        // An error in Initialize is according to specification not
        // recoverable, we are in an undefined state and ARA APIs SHALL not be
        // called.
        std::cerr << "init error: " << errorCodeValue.Message() << "[" << errorCodeValue.SupportData() << "]\n";
        return 1;
    }
    // Logging of signal handler was moved here to ensure that ara::core::Initialize() is called before logging.
    if (!registrationErrorLog.empty())
    {
        nm::s_logManager.getLogger()->LogError()
            << nm::CLogPrefix{__func__, __FILE__, __LINE__} << registrationErrorLog;
    }

    static_cast<void>(ara::Runtime::GetInstance(araInstance));

    int result = 0;
    if (nm::loadNmConfiguration())
    {
        // Thread for handling NM service.
        /* RULECHECKER_comment(3, 1, check_base_destructor, "Since it is not Destructor of a base class.", false) */
        /* RULECHECKER_comment(2, 1, check_copyable_base_class, "Since it is not Copyable base class.", false) */
        /* RULECHECKER_comment(1, 1, check_movable_base_class, "Since it is not Movable base class.", false) */
        std::thread threadMainLoop{[]() {
            nm::CNmMain nmMain;
            nmMain.mainLoop();
        }};

        ara::exec::ExecutionClient client;
        returnValue = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);

        if (false == returnValue.HasValue())
        {
            nm::s_logManager.getLogger()->LogError()
                << nm::CLogPrefix{__func__, __FILE__, __LINE__} << "Error reporting state to ExM!";
        }
        else
        {
            nm::s_logManager.getLogger()->LogDebug()
                << nm::CLogPrefix{__func__, __FILE__, __LINE__} << "Reported state running to ExM";
        }

        while (!nm::s_killSwitch)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        while (!threadMainLoop.joinable())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        threadMainLoop.join();
        result = 0;
    }
    else
    {
        nm::s_logManager.getLogger()->LogFatal()
            << nm::CLogPrefix{__func__, __FILE__, __LINE__}
            << "Failed to load the NM configuration file. Check the setting of the" << NM_CONFIG_ENV_VAR_NAME
            << "environment variable and configuration file contents.";
        result = 1;
    }
    nm::s_logManager.Sync();

    returnValue = ara::core::Deinitialize();
    if (!returnValue.HasValue())
    {
        ara::core::ErrorCode errorCodeValue = returnValue.Error();
        std::cerr << "deinit error: " << errorCodeValue.Message() << "[" << errorCodeValue.SupportData() << "]\n";
        return 1;
    }

    return result;
}
