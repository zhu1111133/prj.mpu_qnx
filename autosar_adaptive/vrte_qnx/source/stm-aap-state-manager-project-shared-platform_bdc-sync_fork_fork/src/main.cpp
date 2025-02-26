//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/main.cpp
/// @brief     Main process of State Management
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT ALL
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/semaphore.hpp"
#include "bosch/vrte/stm/version.hpp"

#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "ara/log/logger.h"
#ifdef STM_SAFE_MEMORY_ALLOCATOR
#include "ara/core/pmr/safe_memory_resource.h"
#endif

#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eventconstants.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#include "bosch/vrte/stm/heap/tracer.hpp"
#include "bosch/vrte/stm/persistency/persistencyhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/idebugplugin.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/sh/supervisionhandlerproject.hpp"
#include "bosch/vrte/stm/smm/statemachinemanagerproject.hpp"
#include "bosch/vrte/stm/timeoutmain.hpp"
#include "bosch/vrte/stm/types.hpp"

#ifdef CM_ACTIVATED
#include "bosch/vrte/stm/cm/componentmanagerproject.hpp"
#endif

#ifdef STM_USES_STATIC_LINKING
#include "plugins/cm/fsmexamplecomponent/fsmexamplecomponentimpl.hpp"
#include "plugins/cm/lookupdefault/lookupdefaultimpl.hpp"
#include "plugins/external_interfaces/component_state_request/componentstaterequestplugin.hpp"
#include "plugins/external_interfaces/component_state_status/componentstatestatusplugin.hpp"
#include "plugins/external_interfaces/diagnostic_monitor/diagnosticmonitorplugin.hpp"
#include "plugins/external_interfaces/network_state/network_state_plugin.hpp"
#include "plugins/external_interfaces/trigger_internal_states/triggerinternalstatesplugin.hpp"
#include "plugins/phm/phmsupervision/phmreporterplugin.hpp"
#endif

#include <atomic>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
// RULECHECKER_comment(1, 1, check_include_signal, "needed for using sigaction, analyzed by PWI #31496", true);
#include <csignal>
#include <ctime>
#include <exception>
#include <ostream>
#include <sstream>
#include <thread>
#include <unistd.h>
#include <unordered_map>

#include "ara/runtime.h"
// ara ::phm header files
#include <ara/core/string_view.h>
// Include the header files which contain the definition of PHM library functions and classes
#include "ara/phm/supervised_entity.h"
// Include the generated header files for the Supervised Entities and Health Channels
#include "ara/phm/supervised_entities/se0_stm_main.h"

#ifndef _GIT_HASH_
#define _GIT_HASH_ "UNTRACKED_RELEASE"
#endif

#define LOGFILE_PATH "/tmp/STM.traces"

#ifndef CLOCK_BOOTTIME
// if "CLOCK_BOOTTIME" is not defined, use "CLOCK_MONOTONIC" instead
#define CLOCK_BOOTTIME CLOCK_MONOTONIC
#endif

namespace stm          = bosch::vrte::stm;
namespace phm          = ara::phm;
namespace phm_entities = ara::phm::supervised_entities;


// set this semaphore to 1. If diagnostic plugin is not loaded, "main" is not blocked.
/* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization,
"static object as global, analyzed by PWI #64957", true); */
bosch::vrte::stm::Semaphore g_diagnostic_startup_sync_semaphore{1};

namespace
{

std::atomic<bool> g_stop{false};
std::atomic<bool> g_isReceivedShutdownRequest{false};
class CLogToFile  final
{
public:
    static const unsigned        TimeStringBufferSize{51U};
    constexpr static const char* BootTimeMessage{"boottime %09ld.%06lu "};
    static CLogToFile&           getInstance()
    {
        /* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization,
        "static variable in singleton pattern, analyzed by PWI #35645", true); */
        static CLogToFile instance{};
        return instance;
    }

    void setOutputFile()
    {
        m_ostream = &m_fileStream;
    }

    static void getTimeString(char buffer[TimeStringBufferSize])
    {
        timespec tv;
        clock_gettime(CLOCK_BOOTTIME, &tv);
        static_cast<void>(snprintf(buffer, TimeStringBufferSize - 1U, BootTimeMessage, tv.tv_sec, tv.tv_nsec / 1000));
        buffer[TimeStringBufferSize - 1U] = 0;
    }

    void writeLog(stm::CLogger::Context f_context, stm::CLogger::LogLevel f_level, const char* f_message)
    {
        char timeString[TimeStringBufferSize];
        getTimeString(timeString);
        constexpr const std::array<const char*, 8> contextNames{{"[STM] [ALL] ", "[STM] [CM ] ", "[STM] [EH ] ", "[STM] [FGM] ",
                                                                 "[STM] [PLG] ", "[STM] [CFG] ", "[STM] [SH ] ", "[STM] [SMM] "}};
        size_t contextIdx{static_cast<size_t>(f_context)};
        const char* contextString{nullptr};
        if (contextIdx < static_cast<size_t>(contextNames.size()))
        {
            contextString = contextNames[contextIdx];
        }
        else
        {
            contextString = "[STM] [???] ";
        }
        const char* levelString{nullptr};
        switch (f_level)
        {
        case stm::CLogger::LogLevel::Fatal:
            levelString = "FATAL:   ";
            break;
        case stm::CLogger::LogLevel::Error:
            levelString = "ERROR:   ";
            break;
        case stm::CLogger::LogLevel::Warn:
            levelString = "WARNING: ";
            break;
        case stm::CLogger::LogLevel::Info:
            levelString = "INFO:    ";
            break;
        case stm::CLogger::LogLevel::Debug:
            levelString = "DEBUG:   ";
            break;
        case stm::CLogger::LogLevel::Verbose:
            levelString = "VERBOSE: ";
            break;
        default:
            levelString = "unknown: ";
            break;
        }

        std::lock_guard<std::mutex> guard{m_mutex};
        *m_ostream << timeString << contextString << levelString << f_message << std::endl;
        static_cast<void>(m_ostream->flush());
    }

private:
    CLogToFile() {}
    std::ostream* m_ostream{&std::cout};
    std::ofstream m_fileStream{std::ofstream(LOGFILE_PATH, std::ios::out | std::ios::trunc)};
    std::mutex    m_mutex{};
};

static void s_signal_action_handler(int signal_value, siginfo_t* siginfo, void* /*context*/)
{
    if (signal_value == SIGTERM)
    {
        LOG_INFO() << "Receiving SIGTERM signal";
        if (siginfo == nullptr)
        {
            LOG_ERROR() << "Receving invalid siginfo";
            return;
        }

        if (!g_isReceivedShutdownRequest)
        {
            LOG_ERROR() << "Ignoring SIGTERM signal because request shutdown has been not received yet";
            return;
        }

        // Get the PID of the parent process / exmd
        pid_t ppid{getppid()};
        pid_t senderPid{siginfo->si_pid};
        if (senderPid == ppid)
        {
            LOG_INFO() << "Receiving SIGTERM signal from parent process";
            g_stop = true;
        }
        else
        {
            LOG_WARN() << "SIGTERM not come from parent process";
        }
    }
}

int s_catch_signals(void)
{
    /* RULECHECKER_comment(2, 1, check_union_object,
     "sigaction is required for signal handling, analyzed by PWI #34869", true); */
    struct sigaction action
    {
    };
    action.sa_sigaction = *s_signal_action_handler;
    // get detail info
    action.sa_flags |= SA_SIGINFO;

    if (sigemptyset(&action.sa_mask) < 0)
    {
        LOG_FATAL() << "sigemptyset";
        return EXIT_FAILURE;
    }

    if (sigaction(SIGTERM, &action, NULL) < 0)
    {
        LOG_FATAL() << "sigaction";
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

void log_callback(stm::CLogger::Context f_context, stm::CLogger::LogLevel f_level, const char* f_message)
{
    CLogToFile::getInstance().writeLog(f_context, f_level, f_message);
}

/* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization,
"true but not defect - std::unordered_map c'tor is not a constexpr and noexcept", true_no_defect);*/
static std::unordered_map<stm::CLogger::Context, ara::log::Logger&> g_loggers{};

static void init_loggers()
{
    g_loggers.insert(std::pair<stm::CLogger::Context, ara::log::Logger&>(
        stm::CLogger::Context::CM, ara::log::CreateLogger("CM", "State Management - Component Manager")));
    g_loggers.insert(std::pair<stm::CLogger::Context, ara::log::Logger&>(
        stm::CLogger::Context::EH, ara::log::CreateLogger("EH", "State Management - Event Handler")));
    g_loggers.insert(std::pair<stm::CLogger::Context, ara::log::Logger&>(
        stm::CLogger::Context::FGM, ara::log::CreateLogger("FGM", "State Management - Function Group Manager")));
    g_loggers.insert(std::pair<stm::CLogger::Context, ara::log::Logger&>(
        stm::CLogger::Context::SH, ara::log::CreateLogger("SH", "State Management - Supervision Handler")));
    g_loggers.insert(std::pair<stm::CLogger::Context, ara::log::Logger&>(
        stm::CLogger::Context::PLG, ara::log::CreateLogger("PLG", "State Management - Plugin Manager")));
    g_loggers.insert(std::pair<stm::CLogger::Context, ara::log::Logger&>(
        stm::CLogger::Context::SMM, ara::log::CreateLogger("SMM", "State Management - State Machine Manager")));
    g_loggers.insert(std::pair<stm::CLogger::Context, ara::log::Logger&>(
        stm::CLogger::Context::ALL, ara::log::CreateLogger("ALL", "State Management")));
}

ara::log::Logger& get_logger(stm::CLogger::Context f_context)
{
    auto iterator{g_loggers.find(f_context)};
    if (iterator == g_loggers.end())
    {
        return g_loggers.at(stm::CLogger::Context::ALL);
    }
    return iterator->second;
}

/// @brief Callback function to be registered at CLogger.
/// @param f_context        log context
/// @param f_level          log level
/// @param f_message        log message
void log_callback_aralog(stm::CLogger::Context f_context, stm::CLogger::LogLevel f_level, const char* f_message)
{
    ara::log::Logger& logger{get_logger(f_context)};

    switch (f_level)
    {
    case stm::CLogger::LogLevel::Fatal:
    {
        logger.LogFatal() << f_message;
    }
    break;
    case stm::CLogger::LogLevel::Error:
    {
        logger.LogError() << f_message;
    }
    break;
    case stm::CLogger::LogLevel::Warn:
    {
        logger.LogWarn() << f_message;
    }
    break;
    case stm::CLogger::LogLevel::Info:
    {
        logger.LogInfo() << f_message;
    }
    break;
    case stm::CLogger::LogLevel::Debug:
    {
        logger.LogDebug() << f_message;
    }
    break;
    case stm::CLogger::LogLevel::Verbose:
    default:  // Just in case we missed a log level.
    {
        logger.LogVerbose() << f_message;
    }
    break;
    }

    log_callback(f_context, f_level, f_message);
}

ara::core::Result<ara::core::InstanceSpecifier> create_instance_specifier()
{
    std::string instanceSpecifierPath{std::string(stm::STM_EXECUTABLE_SHORT_NAME) + "/" +
                                      std::string(stm::ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME) + "/" +
                                      std::string(stm::SW_COMPONENT_PROTOTYPE_PHM_SHORT_NAME) + "/" + "Prototype0"};
    auto        isRet{ara::core::InstanceSpecifier::Create(ara::core::String(instanceSpecifierPath))};
    if (!isRet)
    {
        ara::core::ErrorCode ec{isRet.Error()};
        LOG_ERROR() << "ara::core::InstanceSpecifier::Create(" << instanceSpecifierPath << ") failed: " << ec.Message()
                    << " [" << ec.SupportData() << "]\n";
    }
    return isRet;
}

int init_ara_core()
{
    int                     returnCode{EXIT_SUCCESS};
    ara::core::Result<void> rt{};
    rt = ara::core::Initialize();
    if (!rt)
    {
        ara::core::ErrorCode ec{rt.Error()};
        LOG_ERROR() << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        returnCode = EXIT_FAILURE;
    }

    return returnCode;
}

void init_log(const stm::ecucfg::CConfigManagerProject& ecucfg)
{
    init_loggers();
    stm::CLogger::LogLevel stmLogLevel{stm::CLogger::LogLevel::Verbose};
    bool                   returnValue{false};
    returnValue = ecucfg.getStmLogLevel(stmLogLevel);

    // RULECHECKER_comment(1, 1, check_stdlib_use_getenv, "analyzed by PWI #31732", true);
    char* envLogStdout{::getenv("STM_LOG_TO_STDOUT")};
    if (envLogStdout != nullptr)
    {
        stm::CLogger::Init(stm::CLogger::callback_t(log_callback), stmLogLevel);
    }
    else
    {
        CLogToFile::getInstance().setOutputFile();
        stm::CLogger::Init(stm::CLogger::callback_t(log_callback_aralog), stmLogLevel);
    }

    if (true == returnValue)
    {
        LOG_INFO() << "Read log-level from configuration: " << static_cast<int>(stmLogLevel);
    }
    else
    {
        LOG_WARN() << "Reading log-level from configuration failed. Using default value: "
                   << static_cast<int>(stmLogLevel);
    }
}

void load_plugins(stm::pluginmanager::CPluginManager& f_pluginManager)
{
#ifdef STM_USES_STATIC_LINKING
    f_pluginManager.loadPluginStatic(std::make_shared<stm::cm::CLookUpDefaultImpl>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::eh::CComponentStateRequestPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::eh::CComponentStateStatusPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::eh::CTriggerInternalStatesPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::eh::NetworkStatePlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::eh::StateMachineServicePlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::eh::CTriggerOutStateMachinePlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::eh::CDiagnosticMonitorPlugin>());
    f_pluginManager.loadPluginStatic(std::make_shared<stm::eh::CPhmReporterPlugin>());
#else
    // RULECHECKER_comment(1, 1, check_stdlib_use_getenv, "analyzed by PWI #31732", true);
    const char* envPluginsPath{::getenv("LOAD_STM_PLUGINS_PATH")};
    if (envPluginsPath != nullptr)
    {
        LOG_INFO() << "Plugins will be loaded in: " << envPluginsPath << " (LOAD_STM_PLUGINS_PATH)";
        f_pluginManager.load(envPluginsPath);
    }
    else
    {
        LOG_INFO() << "Plugins will be loaded in: " << stm::pluginmanager::DEFAULT_LOAD_PLUGINS_PATH << " (default)";
        f_pluginManager.load(stm::pluginmanager::DEFAULT_LOAD_PLUGINS_PATH);
    }
#endif
}

int deinitialize_ara_core()
{
    int                     returnCode{EXIT_SUCCESS};
    ara::core::Result<void> rt{};
    rt = ara::core::Deinitialize();
    if (!rt.HasValue())
    {
        ara::core::ErrorCode ec{rt.Error()};
        LOG_ERROR() << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        returnCode = EXIT_FAILURE;
    }

    return returnCode;
}

}  // end of anonymous namespace

void set_received_shutdown_request_flag(bool isReceivedRequest)
{
    LOG_INFO() << "Set received shutdown request: " << isReceivedRequest;
    g_isReceivedShutdownRequest = isReceivedRequest;
}

// RULECHECKER_comment(9,1,check_max_instructions,"startup cannot be done with fewer instructions - see PWI #74190",true)
// RULECHECKER_comment(8,1,check_max_maintainable_code_lines,"startup cannot be done with fewer instructions - see PWI #74190",true)
// RULECHECKER_comment(7,1,check_max_number_of_called_functions,"all function calls are necessary - see PWI #74190",true)
// RULECHECKER_comment(6,1,check_definition_duplicate,"false positive - see PWI #29943",false)
// #58889: adding try-catch doesn't make sense without exception handling design
// coverity[autosar_cpp14_a15_3_3_violation]
// coverity[autosar_cpp14_a15_5_2_violation]
// coverity[autosar_cpp14_a15_5_3_violation]
// coverity[UNCAUGHT_EXCEPT]
int main(int argc, char** argv)
{
    const auto DIAGNOSTIC_TIMOUT{std::chrono::seconds(10)};
    static_cast<void>(argc);
    stm::ecucfg::CConfigManagerProject ecucfg{};
    init_log(ecucfg);

    int returnCode{EXIT_FAILURE};
    returnCode = init_ara_core();
    if (returnCode != EXIT_SUCCESS)
    {
        return returnCode;
    }
    auto isRet{create_instance_specifier()};
    if (!isRet)
    {
        (void)deinitialize_ara_core();
        return EXIT_FAILURE;
    }

    // sigterm handler
    if (s_catch_signals() != EXIT_SUCCESS)
    {
        (void)deinitialize_ara_core();
        return EXIT_FAILURE;
    }

#ifdef STM_SAFE_MEMORY_ALLOCATOR
    if (!bosch::vrte::stm::StmMemoryPool::get().is_initialized())
    {
        const auto safeMemoryInMB{ecucfg.getStmSafeMemoryPoolSize()};
        // coverity[autosar_cpp14_a4_7_1_violation] cannot exceed the maximum range of size_t in 64-bit system
        const size_t safeMemoryInBytes{static_cast<size_t>(safeMemoryInMB * 1024UL * 1024UL)};
        bosch::vrte::stm::StmMemoryPool::get().initialize(safeMemoryInBytes);
        LOG_INFO() << "Size of safe memory will be allocated is " << safeMemoryInBytes << " bytes";
    }
#endif
    bosch::vrte::stm::CTimeoutMain::init("main", "timeoutThreadMain");
    // Scope for all the created objects. This ensures the destruction of all the objects before
    // ara::core::Deinitialize is called and eventually exit of main
    {
        auto                                                           instanceSpecifierObj{isRet.Value()};
        phm::SupervisedEntity<phm_entities::se0_stm_main::Checkpoints> se0StmMainPrototype0{instanceSpecifierObj};
        se0StmMainPrototype0.ReportCheckpoint(phm_entities::se0_stm_main::Checkpoints::se0_stm_main_start);
        LOG_INFO() << "Report Checkpoint se0_stm_main::Checkpoints::se0_stm_main_start";

        LOG_INFO() << "Instance Specifier metamodel path of se0_stm_main : " << instanceSpecifierObj.ToString().data();
        LOG_INFO() << "rb-stm-aap-state-manager-generic - GIT-HASH:" << bosch::vrte::stm::GitHash();
        LOG_INFO() << "rb-stm-aap-state-manager-project - GIT-HASH:" << _GIT_HASH_; /** \note Log used for BT */

        // Load configuration from ecucfg
        bool isEcuCfgLoaded{false};
        isEcuCfgLoaded = ecucfg.reloadEcuCfg();

        stm::pluginmanager::CPluginManager pluginManager{};
        load_plugins(pluginManager);

        // Initialize the ara::com runtime. This should be done before plugins containing ara::com
        // interfaces are used by the plugin manager
        bosch::vrte::stm::String stmInstanceName{"/rb-stm"};
        static_cast<void>(ara::Runtime::GetInstance(stmInstanceName.c_str()));

        stm::persistency::CPersistencyHandler persistency{(stm::PER_RPORT_NAME)};

        const auto eventLoopTimeout{ecucfg.getDuration(stm::ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME,
                                                       stm::ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE)};
        const std::chrono::milliseconds heartbeatPeriod{ecucfg.getAliveReferenceCycle() /
                                                        ecucfg.getExpectedAliveIndications()};

        stm::eh::CEventNames                eventnames{stm::g_eventNameMap};
        stm::eh::CEventHandlerProject       eh{pluginManager, ecucfg, eventnames, persistency};
        stm::sh::CSupervisionHandlerProject sh{eh, heartbeatPeriod, 40, se0StmMainPrototype0, eventLoopTimeout};
#ifdef CM_ACTIVATED
        stm::cm::CComponentManagerProject cm(eh, pluginManager, ecucfg, "CM");
#endif
        stm::fgm::CFunctionGroupManagerProject fgm{eh, ecucfg, "FGM"};
        fgm.setReceivedShutdownFlagCallback(set_received_shutdown_request_flag);
        stm::smm::CStateMachineManagerProject smm{eh, ecucfg, persistency, "SMM"};

        eh.registerClient(&sh);  // SH must be registered before all other clients
#ifdef CM_ACTIVATED
        eh.registerClient(&cm, cm.getSubsystemName(), true);
#endif

        eh.registerClient(&fgm, fgm.getSubsystemName(), true);
        eh.registerClient(&smm, smm.getSubsystemName(), true);

        if (eh.run())
        {
            if (isEcuCfgLoaded)
            {
                // "runExternalInterfaces" needs configuration, further investigation needed
                eh.runExternalInterfaces();
            }
#ifdef CM_ACTIVATED
            cm.run();
#endif
            fgm.run();
            smm.run();
            // Alive supervision is started now via sh.run()
            // Shall be started BEFORE kRunning is reported to ExM
            sh.run();

            for (auto base :
                 pluginManager.getAll(stm::pluginmanager::EServerPlugin::stm, stm::pluginmanager::EPluginType::debug))
            {
                // #51870, wrong detect, saved shared_ptr into auto variable.
                // coverity[autosar_cpp14_a18_5_8_violation:FALSE]
                auto baseLocked{base.lock()};
                if (baseLocked != nullptr)
                {
                    // #51870, wrong detect, saved shared_ptr into auto variable.
                    // coverity[autosar_cpp14_a18_5_8_violation:FALSE]
                    auto plugin{std::dynamic_pointer_cast<stm::pluginmanager::CIDebugPlugin>(baseLocked)};
                    if (plugin)
                    {
#ifdef CM_ACTIVATED
                        plugin->run(eh, cm, fgm, smm);
#else
                        plugin->run(eh, fgm, smm);
#endif
                    }
                    else
                    {
                        LOG_ERROR() << "Could not convert Debug plugin to CIDebugPlugin.";
                    }
                }
            }
            
            if (isEcuCfgLoaded)
            {
                if (!g_diagnostic_startup_sync_semaphore.acquire(DIAGNOSTIC_TIMOUT))
                {
                    LOG_ERROR() << "wait for diagmonitor runs into timeout";
                }
            }
            bosch::vrte::stm::heap::Tracer::Enable();
            if (isEcuCfgLoaded)
            {
                // Reporting Running State to ExM
                ara::exec::ExecutionClient client{};
                auto                       rvRunning{client.ReportExecutionState(ara::exec::ExecutionState::kRunning)};
                if (false == rvRunning.HasValue())
                {
                    LOG_ERROR() << argv[0] << ": ExecutionState::kRunning FAILED";
                }
                else
                {
                    /** \note Log used for BT */
                    LOG_INFO() << argv[0] << ": ExecutionState::kRunning successfully";
                }
#ifdef STM_SAFE_MEMORY_ALLOCATOR
                LOG_INFO() << "Memory pool stats (used: " << bosch::vrte::stm::StmMemoryPool::get().memory_in_use()
                           << ", free: " << bosch::vrte::stm::StmMemoryPool::get().unused_memory() << ")";
#endif
            }
            else
            {
                LOG_ERROR() << argv[0] << ": ExecutionState::kRunning not reported because config cannot be loaded";
            }
            se0StmMainPrototype0.ReportCheckpoint(phm_entities::se0_stm_main::Checkpoints::se0_stm_main_final);
            LOG_INFO() << "Report Checkpoint se0_stm_main::Checkpoints::se0_stm_main_final";

            const std::chrono::milliseconds mainLoopSleep{1000};
            while (!g_stop)
            {
                std::this_thread::sleep_for(mainLoopSleep);
            }

            // The alive supervision must be stopped right before the stop of the EH.
            // This is necessary as the core supervision mechanism of
            // the alive supervision relies on a working event routing.
            sh.stop();

            eh.stop();

            // Stop the external interfaces. The interface register themselves with eh. eh is
            // destroyed before plugin manager. This means that at some point the plugins shall hold
            // undefined references to eh. Therefore, the de-registration of plugins with eh are done before
            // eh is destroyed.
            eh.destroyExternalInterfaces();
        }
        else
        {
            LOG_FATAL() << "Some sub-components are not registered";
            returnCode = EXIT_FAILURE;
        }

        bosch::vrte::stm::CTimeoutMain::finish();
#ifdef STM_SAFE_MEMORY_ALLOCATOR
        ara::core::pmr::destroy_default_memory_resource();
#endif
        size_t maxUseMemorySize{bosch::vrte::stm::heap::Tracer::GetMaxUsedMemory()};
        // if "maxUseMemorySize" is 0, then the heap tracer is not preloaded
        if (maxUseMemorySize)
        {
            LOG_WARN() << "maximum allocated memory: " << maxUseMemorySize;
        }
        LOG_INFO() << "All the objects are destroyed and plugins are unloaded";
    }  // End of scope.

#ifdef STM_SAFE_MEMORY_ALLOCATOR
    bosch::vrte::stm::StmMemoryPool::get().deinitialize();
#endif

    if (EXIT_SUCCESS == returnCode)
    {
        LOG_INFO() << argv[0] << " process terminate";
        returnCode = deinitialize_ara_core();
    }

    return returnCode;
}
