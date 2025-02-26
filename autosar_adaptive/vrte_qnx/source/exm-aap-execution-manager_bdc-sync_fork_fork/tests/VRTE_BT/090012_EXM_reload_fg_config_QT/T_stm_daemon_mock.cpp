//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      T_stm_daemon_mock.cpp
/// @brief     State Manager daemon mock
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Hiroki Seki
//====================================================================================

#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "ara/exec/state_client.h"
#include "dirent.h"
#include <STM_App.hpp>
#include <ucm/ipc/ipc_client.h>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include <sys/stat.h>
#include <fstream>
#include <stdio.h>
#include <vector>
#include <ucm_trigger.hpp>
#include "test_support.hpp"
#include <mutex>
#include <condition_variable>

std::mutex mtx;
std::condition_variable cv;
std::atomic<bool> terminate{false};

void signal_handler(int signal)
{
    static_cast<void>(signal);
    terminate.store(true);
    cv.notify_one();
}

volatile bool g_stateClientCallbackFlag;

void MoveFile(const char* from_file_path, const char* to_file_path)
{
    chmod(from_file_path, static_cast<mode_t>(511));
    remove(to_file_path);
    std::ifstream ifs(from_file_path, std::ios::in | std::ios::binary);
    std::ofstream ofs(to_file_path, std::ios::out | std::ios::binary);

    ofs << ifs.rdbuf();
    ofs.close();
    chmod(to_file_path, static_cast<mode_t>(511));
    remove(from_file_path);
}

bool checkIfRunning(std::string processName)
{
    // we open "/proc" directory which contains data about all running processes
    DIR* directory = opendir("/proc");
    struct dirent* entry;

    if (directory != NULL)
    {
        // we check all the entries of "/proc" directory
        while ((entry = readdir(directory)) != NULL)
        {
            std::string pid(entry->d_name);

            // here we check if the string "pid" contains only digits
            //"pid" should contains only digits because those are the entries we look for
            if (std::all_of(pid.begin(), pid.end(), ::isdigit))
            {
                // here we just load the first line of the /proc/(pid)/status (for Linux) or /proc/(pid)/exefile(for QNX)
                // because that is the line that contains the name of the process(for Linux) or the absolute path of the
                // process(for QNX)
#ifdef __QNX__
                std::ifstream status("/proc/" + pid + "/exefile");
#else  // Linux
                std::ifstream status("/proc/" + pid + "/status");
#endif // __QNX__
                std::string name;
                std::getline(status, name);
                status.close();
                if (name.find(processName) != std::string::npos)
                {
                    return true;
                }
            }
        }
    }
    else
    {
        printf("opendir() failed");
    }
    return false;
}

void stateclient_handler(const ara::exec::ExecutionErrorEvent& event)
{
    // Consume unused parameters
    static_cast<void>(event);

    g_stateClientCallbackFlag = true;
}

int main(int argc, char* argv[])
{
    CONSUME_ARGC_AND_ARGV_PARAM;

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    // initialize ara::core
    auto rez = ara::core::Initialize();
    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        /**
         * An error in Initialize is according to specification not
         * recoverable, we are in an undefined state and ARA APIs SHALL not be
         * called.
         **/
        std::cout << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    // create an ara::log::Logger
    ara::log::Logger& logger = ara::log::CreateLogger("STMM", "stm_daemon_mock");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    std::function<void(const ara::exec::ExecutionErrorEvent&)> stateCallback = stateclient_handler;
    ara::exec::StateClient state_client(stateCallback);
    {
        // /FunctionGroups/DefaultFG create
        ara::exec::FunctionGroup defaultfg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG")).Value();

        // /FunctionGroups/DefaultFG/On state create
        ara::exec::FunctionGroupState defaultfgon =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/On")).Value();

        // Request a state transition to /FunctionGroups/DefaultFG/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On...";
        auto setstate_future = state_client.SetState(defaultfgon);
        setstate_future.wait();
        auto defaultfgon_result = setstate_future.GetResult();
        if (defaultfgon_result.HasValue())
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/On succeeded";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/On failed";
        }

        if (true == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_A is running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_A is not running";
        }

        // /FunctionGroups/DefaultFG/Verify state create
        ara::exec::FunctionGroupState defaultfgverify =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify")).Value();

        // Request a state transition to /FunctionGroups/DefaultFG/Verify
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify...";
        setstate_future = state_client.SetState(defaultfgverify);
        setstate_future.wait();
        auto defaultfgverify_result = setstate_future.GetResult();
        if (defaultfgverify_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/Verify "
                                "succeeded";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/Verify failed";
        }

        if (true == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_A is still running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_A is not running";
        }

        // /FunctionGroups/DefaultFG/TestFGS1 state create
        ara::exec::FunctionGroupState defaultfgtestfgs1 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/TestFGS1")).Value();

        // Request a state transition to /FunctionGroups/DefaultFG/TestFGS1
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/TestFGS1...";
        setstate_future = state_client.SetState(defaultfgtestfgs1);
        setstate_future.wait();
        auto defaultfgtestfgs1_result = setstate_future.GetResult();
        if (defaultfgtestfgs1_result.HasValue())
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/TestFGS1 "
                       "succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/TestFGS1 failed";
        }

        if (false == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_A is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_A is still running";
        }

        if (true == checkIfRunning("process_B"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_B is running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_B is not running";
        }

        // /FunctionGroups/DefaultFG/TestFGS2 state create
        auto fgscreate_result = ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/TestFGS2");

        if (!fgscreate_result.HasValue())
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> create /FunctionGroups/DefaultFG/TestFGS2 failed";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> create /FunctionGroups/DefaultFG/TestFGS2 "
                                 "successful";
        }

        // /FunctionGroups/TestFG1 create
        ara::exec::FunctionGroup testfg1 = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/TestFG1")).Value();

        // /FunctionGroups/TestFG1/On state create
        ara::exec::FunctionGroupState testfg1on =
                std::move(ara::exec::FunctionGroupState::Create(testfg1, "/FunctionGroups/TestFG1/On")).Value();

        // Request a state transition to /FunctionGroups/TestFG1/On
        logger.LogInfo() << "Requesting /FunctionGroups/TestFG1/On...";
        setstate_future = state_client.SetState(testfg1on);
        setstate_future.wait();
        auto testfg1on_result = setstate_future.GetResult();
        if (testfg1on_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> SetState to /FunctionGroups/TestFG1/On "
                                "succeeded";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/TestFG1/On failed";
        }

        if (true == checkIfRunning("process_C"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_C is running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_C is not running";
        }

        // /FunctionGroups/TestFG2 create
        auto fgcreate_result = ara::exec::FunctionGroup::Create("/FunctionGroups/TestFG2");

        if (!fgcreate_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> create /FunctionGroups/TestFG2 failed";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> create /FunctionGroups/TestFG2 successful";
        }

        // /FunctionGroups/DefaultFG/Off state create
        ara::exec::FunctionGroupState defaultfgoff =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Off")).Value();

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";
        setstate_future = state_client.SetState(defaultfgoff);
        setstate_future.wait();
        auto defaultfgoff_result = setstate_future.GetResult();
        if (defaultfgoff_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/Off "
                                "succeeded";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/Off failed";
        }

        if (false == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_A is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_A is still running";
        }

        if (false == checkIfRunning("process_B"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_B is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_B is still running";
        }

        // /FunctionGroups/TestFG1/Off state create
        ara::exec::FunctionGroupState testfg1off =
                std::move(ara::exec::FunctionGroupState::Create(testfg1, "/FunctionGroups/TestFG1/Off")).Value();

        // Request a state transition to /FunctionGroups/TestFG1/Off
        logger.LogInfo() << "Requesting /FunctionGroups/TestFG1/Off...";
        setstate_future = state_client.SetState(testfg1off);
        setstate_future.wait();
        auto testfg1off_result = setstate_future.GetResult();
        if (testfg1off_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> SetState to /FunctionGroups/TestFG1/Off "
                                "succeeded";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/TestFG1/Off failed";
        }

        if (false == checkIfRunning("process_C"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_C is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_C is still running";
        }

        // Replaced by After Reload Configuration
        MoveFile(
                "/opt/vrte/tests/VRTE_BT/090012_EXM_reload_fg_config_QT/reload_090012/daemons/exm/etc/ecu-cfg/ar-21-11/"
                "exm__SWCL_ExM_QT_flatcfg.bin",
                "/opt/vrte/tests/VRTE_BT/090012_EXM_reload_fg_config_QT/daemons/exm/etc/ecu-cfg/ar-21-11/exm__SWCL_ExM_QT_flatcfg.bin");

        // UCM trigger execution
        exm_client(logger);

        // check reload arxml
        // Request a state transition to /FunctionGroups/DefaultFG/On
        setstate_future = state_client.SetState(defaultfgon);
        setstate_future.wait();
        defaultfgon_result = setstate_future.GetResult();
        if (defaultfgon_result.HasValue())
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/On succeeded";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/On failed";
        }

        if (true == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_A is running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_A is not running";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Verify
        setstate_future = state_client.SetState(defaultfgverify);
        setstate_future.wait();
        defaultfgverify_result = setstate_future.GetResult();
        if (defaultfgverify_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/Verify "
                                "succeeded";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/Verify failed";
        }

        if (true == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_A is still running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_A is not running";
        }

        // DefaultFG::TestFGS1 state create
        fgscreate_result = ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/TestFGS1");

        if (!fgcreate_result.HasValue())
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> create /FunctionGroups/DefaultFG/TestFGS1 failed";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> create /FunctionGroups/DefaultFG/TestFGS1 "
                                 "successful";
        }

        // DefaultFG::TestFGS2 state create
        ara::exec::FunctionGroupState defaultfgtestfgs2 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/TestFGS2")).Value();

        // Request a state transition to DefaultFG::TestFGS2
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/TestFGS2...";
        setstate_future = state_client.SetState(defaultfgtestfgs2);
        setstate_future.wait();
        auto defaultfgtestfgs2_result = setstate_future.GetResult();
        if (defaultfgtestfgs2_result.HasValue())
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/TestFGS2 "
                       "succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/TestFGS2 failed";
        }

        if (false == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_A is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_A is running";
        }

        if (true == checkIfRunning("process_D"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_D is running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_D is not running";
        }

        // TestFG1 create
        fgcreate_result = ara::exec::FunctionGroup::Create("/FunctionGroups/TestFG1");

        if (!fgcreate_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> create /FunctionGroups/TestFG1 failed";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> create /FunctionGroups/TestFG1 successful";
        }

        // TestFG2 create
        ara::exec::FunctionGroup testfg2 = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/TestFG2")).Value();

        // /FunctionGroups/TestFG2/On state create
        ara::exec::FunctionGroupState testfg2on =
                std::move(ara::exec::FunctionGroupState::Create(testfg2, "/FunctionGroups/TestFG2/On")).Value();

        // Request a state transition to /FunctionGroups/TestFG2/On
        logger.LogInfo() << "Requesting /FunctionGroups/TestFG2/On...";
        setstate_future = state_client.SetState(testfg2on);
        setstate_future.wait();
        auto testfg2on_result = setstate_future.GetResult();
        if (testfg2on_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> SetState to /FunctionGroups/TestFG2/On"
                                "succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/TestFG2/On failed";
        }

        if (true == checkIfRunning("process_E"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_E is running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_E is not running";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";
        setstate_future = state_client.SetState(defaultfgoff);
        setstate_future.wait();
        defaultfgoff_result = setstate_future.GetResult();
        if (defaultfgoff_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/Off"
                                "succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Off failed";
        }

        if (false == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_A is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_A is still running";
        }

        if (false == checkIfRunning("process_D"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_D is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_D is still running";
        }

        // /FunctionGroups/TestFG2/Off state create
        ara::exec::FunctionGroupState testfg2off =
                std::move(ara::exec::FunctionGroupState::Create(testfg2, "/FunctionGroups/TestFG2/Off")).Value();

        // Request a state transition to /FunctionGroups/TestFG2/Off
        logger.LogInfo() << "Requesting /FunctionGroups/TestFG2/Off...";
        setstate_future = state_client.SetState(testfg2off);
        setstate_future.wait();
        auto testfg2off_result = setstate_future.GetResult();
        if (testfg2off_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> SetState to /FunctionGroups/TestFG2/Off"
                                "succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/TestFG2/Off failed";
        }

        if (false == checkIfRunning("process_E"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=PASS --> process_E is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090001 : TEST_RESULT=FAILED --> process_E is still running";
        }

        // Request a state transition to /FunctionGroups/MachineFG/Shutdown
        ara::exec::MyStateClient machinefg_client("/FunctionGroups/MachineFG", logger);
        machinefg_client.ChangeStateTo("/FunctionGroups/MachineFG/Shutdown");
    }

    // wait until we got a signal
    std::unique_lock<std::mutex> lk(mtx);
    cv.wait(lk, [] { return terminate.load(); });

    logger.LogInfo() << "SIGTERM sent. About to terminate...";
    logger.LogInfo() << "Cleanup...";

    // deinitialize ara::core
    rez = ara::core::Deinitialize();
    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    return 0;
}
